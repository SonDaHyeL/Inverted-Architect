#include "Misc/AutomationTest.h"

#include "Puzzle/PuzzleOrientation.h"
#include "Puzzle/PuzzleSession.h"
#include "Puzzle/PuzzleSolver.h"

#if WITH_DEV_AUTOMATION_TESTS

namespace PuzzleTests
{
	constexpr EAutomationTestFlags Flags = EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter;

	constexpr FPuzzleMove Cube(EPuzzleDir Dir) { return {EPuzzleMoveKind::RotateCube, Dir}; }
	constexpr FPuzzleMove Bias(EPuzzleDir Dir) { return {EPuzzleMoveKind::RotateBias, Dir}; }

	/** 기획서 4장의 정답 예시. */
	TArray<TArray<FPuzzleMove>> DemoSolution()
	{
		using enum EPuzzleDir;
		return {
			{Cube(NegX)},
			{Cube(NegZ), Cube(PosY), Bias(PosY), Bias(PosX)},
			{Cube(NegX), Bias(NegZ), Bias(NegX), Bias(PosZ), Bias(NegY), Bias(PosX)}
		};
	}

	uint64 MakeKey(const FPuzzleLevel& Level, const FPuzzleState& State)
	{
		uint64 Key = static_cast<uint64>(State.FloorDir) * 6 + static_cast<uint64>(State.BiasDir);
		for (int32 Index = 0; Index < State.PartCells.Num(); ++Index)
		{
			const FIntVector Cell = State.PartCells[Index];
			Key = Key * 125 + (Cell.X * 5 + Cell.Y) * 5 + Cell.Z;
			Key = Key * 2 + (State.Assembled[Index] ? 1 : 0);
		}
		return Key;
	}

	/** 다음 Phase로 넘어가는 최소 조작 수. 풀 수 없으면 INDEX_NONE. */
	int32 FindMinimumMoves(const FPuzzleLevel& Level, const FPuzzleState& Start)
	{
		TSet<uint64> Seen = {MakeKey(Level, Start)};
		TArray<FPuzzleState> Frontier = {Start};
		for (int32 Depth = 1; !Frontier.IsEmpty(); ++Depth)
		{
			TArray<FPuzzleState> Next;
			for (const FPuzzleState& State : Frontier)
			{
				for (const EPuzzleMoveKind Kind : {EPuzzleMoveKind::RotateCube, EPuzzleMoveKind::RotateBias})
				{
					for (const EPuzzleDir Dir : AllPuzzleDirs)
					{
						FPuzzleState Result = State;
						if (!FPuzzleSolver::ApplyMove(Level, Result, {Kind, Dir}))
						{
							continue;
						}
						if (Result.CurrentPhase > Start.CurrentPhase)
						{
							return Depth;
						}
						bool bAlreadySeen = false;
						Seen.Add(MakeKey(Level, Result), &bAlreadySeen);
						if (!bAlreadySeen)
						{
							Next.Add(MoveTemp(Result));
						}
					}
				}
			}
			Frontier = MoveTemp(Next);
		}
		return INDEX_NONE;
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPuzzleDemoSolutionTest, "InvertedArchitect.Puzzle.DemoSolution", PuzzleTests::Flags)
bool FPuzzleDemoSolutionTest::RunTest(const FString&)
{
	FPuzzleSession Session(FPuzzleLevel::MakeDemo());
	const TArray<TArray<FPuzzleMove>> Solution = PuzzleTests::DemoSolution();
	for (int32 Phase = 0; Phase < Solution.Num(); ++Phase)
	{
		TestEqual(FString::Printf(TEXT("Phase %d minimum moves"), Phase + 1),
			PuzzleTests::FindMinimumMoves(Session.GetLevel(), Session.GetState()), Solution[Phase].Num());

		for (const FPuzzleMove& Move : Solution[Phase])
		{
			TestEqual(TEXT("Phase does not end early"), Session.GetState().CurrentPhase, Phase);
			TestTrue(TEXT("Move is legal"), Session.TryMove(Move));
		}
		TestEqual(TEXT("Phase completed"), Session.GetState().CurrentPhase, Phase + 1);
	}
	TestTrue(TEXT("Cleared"), Session.IsCleared());
	TestFalse(TEXT("No move after clear"), Session.TryMove(PuzzleTests::Cube(EPuzzleDir::PosY)));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPuzzleUndoResetTest, "InvertedArchitect.Puzzle.UndoAndReset", PuzzleTests::Flags)
bool FPuzzleUndoResetTest::RunTest(const FString&)
{
	FPuzzleSession Session(FPuzzleLevel::MakeDemo());
	TestFalse(TEXT("Nothing to undo at start"), Session.Undo());
	TestFalse(TEXT("Nothing to reset at start"), Session.ResetPhase());

	TArray<FPuzzleState> Expected;
	for (const TArray<FPuzzleMove>& Moves : PuzzleTests::DemoSolution())
	{
		const FPuzzleState PhaseStart = Session.GetState();
		for (int32 Index = 0; Index < Moves.Num(); ++Index)
		{
			Expected.Add(Session.GetState());
			Session.TryMove(Moves[Index]);
			if (Index + 1 < Moves.Num())
			{
				const FPuzzleState BeforeReset = Session.GetState();
				TestTrue(TEXT("Reset"), Session.ResetPhase());
				TestTrue(TEXT("Reset returns to phase start"), Session.GetState() == PhaseStart);
				TestTrue(TEXT("Undo reset"), Session.Undo());
				TestTrue(TEXT("Undo restores state before reset"), Session.GetState() == BeforeReset);
			}
		}
	}
	while (!Expected.IsEmpty())
	{
		TestTrue(TEXT("Undo"), Session.Undo());
		TestTrue(TEXT("Undo restores the exact state"), Session.GetState() == Expected.Pop());
	}
	TestFalse(TEXT("History is empty"), Session.Undo());
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPuzzleRulesTest, "InvertedArchitect.Puzzle.Rules", PuzzleTests::Flags)
bool FPuzzleRulesTest::RunTest(const FString&)
{
	using namespace PuzzleTests;
	using enum EPuzzleDir;

	{
		const FPuzzleLevel Demo = FPuzzleLevel::MakeDemo();
		FPuzzleState State = FPuzzleSolver::MakeInitialState(Demo);
		const FPuzzleState Before = State;
		TestFalse(TEXT("Same floor is rejected"), FPuzzleSolver::ApplyMove(Demo, State, Cube(NegZ)));
		TestFalse(TEXT("180 degree turn is rejected"), FPuzzleSolver::ApplyMove(Demo, State, Cube(PosZ)));
		TestFalse(TEXT("Bias is locked in phase 1"), FPuzzleSolver::ApplyMove(Demo, State, Bias(PosX)));
		TestTrue(TEXT("Rejected moves change nothing"), State == Before);
	}

	// 슬롯은 도달할 수 없는 벽 안에 두어 Phase가 끝나지 않게 한다.
	const FIntVector Unreachable(4, 4, 4);
	auto MakePart = [&Unreachable](EPuzzleGravity Gravity, FIntVector Start)
	{
		FPuzzlePart Part;
		Part.Gravity = Gravity;
		Part.Start = Start;
		Part.Slot = Unreachable;
		return Part;
	};

	{
		FPuzzleLevel Level;
		Level.Walls = {Unreachable};
		Level.Parts = {MakePart(EPuzzleGravity::Normal, {0, 0, 0}), MakePart(EPuzzleGravity::Biased, {2, 2, 0})};
		FPuzzleState State = FPuzzleSolver::MakeInitialState(Level);
		FPuzzleSolver::ApplyMove(Level, State, Cube(PosX));
		TestEqual(TEXT("Cube turn moves the normal part"), State.PartCells[0], FIntVector(4, 0, 0));
		TestEqual(TEXT("Cube turn keeps the biased part"), State.PartCells[1], FIntVector(2, 2, 0));
		FPuzzleSolver::ApplyMove(Level, State, Bias(PosY));
		TestEqual(TEXT("Bias turn keeps the normal part"), State.PartCells[0], FIntVector(4, 0, 0));
		TestEqual(TEXT("Bias turn moves the biased part"), State.PartCells[1], FIntVector(2, 4, 0));
	}

	{
		// 편향 부품이 일반 부품을 받치다가 빠지면 일반 부품도 떨어진다.
		FPuzzleLevel Level;
		Level.Walls = {Unreachable};
		Level.Parts = {MakePart(EPuzzleGravity::Normal, {0, 0, 3}), MakePart(EPuzzleGravity::Biased, {0, 0, 0})};
		FPuzzleState State = FPuzzleSolver::MakeInitialState(Level);
		TestEqual(TEXT("Normal part rests on the biased part"), State.PartCells[0], FIntVector(0, 0, 1));
		TArray<FPuzzleEvent> Events;
		FPuzzleSolver::ApplyMove(Level, State, Bias(PosX), &Events);
		TestEqual(TEXT("Support left"), State.PartCells[1], FIntVector(4, 0, 0));
		TestEqual(TEXT("Unsupported part fell"), State.PartCells[0], FIntVector(0, 0, 0));
		if (TestEqual(TEXT("Two falls were recorded"), Events.Num(), 2))
		{
			TestEqual(TEXT("Support moved first"), Events[0].PartIndex, 1);
			TestEqual(TEXT("Then the unsupported part"), Events[1].PartIndex, 0);
		}
	}

	{
		// 슬롯을 지나가기만 하면 조립되지 않는다.
		FPuzzleLevel Level;
		FPuzzlePart Part = MakePart(EPuzzleGravity::Normal, {0, 0, 0});
		Part.Slot = FIntVector(2, 0, 0);
		Level.Parts = {Part};
		FPuzzleState State = FPuzzleSolver::MakeInitialState(Level);
		FPuzzleSolver::ApplyMove(Level, State, Cube(PosX));
		TestEqual(TEXT("Part passed the slot"), State.PartCells[0], FIntVector(4, 0, 0));
		TestFalse(TEXT("Passing does not assemble"), State.Assembled[0]);
	}
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPuzzleOrientationTest, "InvertedArchitect.Puzzle.Orientation", PuzzleTests::Flags)
bool FPuzzleOrientationTest::RunTest(const FString&)
{
	using enum EPuzzleTurn;

	// 카메라가 +X를 볼 때 앞으로 굴리면 큐브의 +X 면이 바닥이 된다.
	const FQuat Forward = FPuzzleOrientation::MakeTurn(RollForward, 10);
	TestEqual(TEXT("Roll forward"), FPuzzleOrientation::ToLocalDir(Forward, FVector::DownVector), EPuzzleDir::PosX);
	const FQuat Right = FPuzzleOrientation::MakeTurn(RollRight, 10);
	TestEqual(TEXT("Roll right"), FPuzzleOrientation::ToLocalDir(Right, FVector::DownVector), EPuzzleDir::PosY);

	FRandomStream Random(7);
	FQuat Rotation = FQuat::Identity;
	for (int32 Step = 0; Step < 200; ++Step)
	{
		const double Yaw = Random.FRandRange(-180.f, 180.f);
		const EPuzzleDir Floor = FPuzzleOrientation::ToLocalDir(Rotation, FVector::DownVector);
		for (const EPuzzleTurn Turn : {TurnLeft, TurnRight})
		{
			TestEqual(TEXT("Turning keeps the floor"), FPuzzleOrientation::ToLocalDir(FPuzzleOrientation::MakeTurn(Turn, Yaw) * Rotation, FVector::DownVector), Floor);
		}
		TSet<EPuzzleDir> Reached;
		for (const EPuzzleTurn Turn : {RollForward, RollBack, RollLeft, RollRight})
		{
			const EPuzzleDir NewFloor = FPuzzleOrientation::ToLocalDir(FPuzzleOrientation::MakeTurn(Turn, Yaw) * Rotation, FVector::DownVector);
			TestTrue(TEXT("Roll is a 90 degree move"), ArePerpendicular(Floor, NewFloor));
			Reached.Add(NewFloor);
		}
		TestEqual(TEXT("Four rolls reach four floors"), Reached.Num(), 4);

		const FQuat Next = FPuzzleOrientation::MakeTurn(static_cast<EPuzzleTurn>(Random.RandRange(0, 5)), Yaw) * Rotation;
		Rotation = FPuzzleOrientation::Snap(Next);
		TestTrue(TEXT("Snap keeps the orientation"), Rotation.AngularDistance(Next) < 1.e-3);
	}
	return true;
}

#endif
