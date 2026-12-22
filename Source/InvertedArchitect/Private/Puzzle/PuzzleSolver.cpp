#include "Puzzle/PuzzleSolver.h"

namespace
{
	int32 Dot(const FIntVector& A, const FIntVector& B)
	{
		return A.X * B.X + A.Y * B.Y + A.Z * B.Z;
	}

	bool IsBlocked(const FPuzzleLevel& Level, const FPuzzleState& State, const FIntVector& Cell)
	{
		const auto IsOutside = [&Level](int32 Value) { return Value < 0 || Value >= Level.GridSize; };
		return IsOutside(Cell.X) || IsOutside(Cell.Y) || IsOutside(Cell.Z)
			|| Level.Walls.Contains(Cell)
			|| State.PartCells.Contains(Cell);
	}

	/** 한 종류의 부품을 모두 끝까지 떨어뜨린다. 하나라도 움직이면 true. */
	bool DropParts(const FPuzzleLevel& Level, FPuzzleState& State, EPuzzleGravity Gravity, TArray<FPuzzleEvent>* OutEvents)
	{
		const FIntVector Dir = PuzzleDirToVector(Gravity == EPuzzleGravity::Normal ? State.FloorDir : State.BiasDir);

		TArray<int32, TInlineAllocator<8>> Order;
		for (int32 Index = 0; Index < Level.Parts.Num(); ++Index)
		{
			const FPuzzlePart& Part = Level.Parts[Index];
			if (Part.Gravity == Gravity && Part.Phase <= State.CurrentPhase && !State.Assembled[Index])
			{
				Order.Add(Index);
			}
		}
		// 진행 방향의 앞쪽부터 움직여야 뒤쪽 부품이 빈자리까지 내려온다.
		Order.StableSort([&State, &Dir](int32 A, int32 B)
		{
			return Dot(State.PartCells[A], Dir) > Dot(State.PartCells[B], Dir);
		});

		bool bAnyMoved = false;
		for (const int32 Index : Order)
		{
			const FIntVector From = State.PartCells[Index];
			FIntVector To = From;
			while (!IsBlocked(Level, State, To + Dir))
			{
				To += Dir;
			}
			if (To != From)
			{
				State.PartCells[Index] = To;
				bAnyMoved = true;
				if (OutEvents)
				{
					OutEvents->Add({EPuzzleEventType::PartFell, Index, From, To});
				}
			}
		}
		return bAnyMoved;
	}

	/**
	 * 모든 부품이 멈출 때까지 떨어뜨린 뒤 조립하고, Phase가 끝나면 다음 부품을 풀어 반복한다.
	 * 부품은 서로 밀지 않고 자기 중력 방향으로만 움직이므로 반드시 끝난다.
	 */
	void Settle(const FPuzzleLevel& Level, FPuzzleState& State, TArray<FPuzzleEvent>* OutEvents)
	{
		while (!FPuzzleSolver::IsCleared(Level, State))
		{
			bool bMoved;
			do
			{
				bMoved = DropParts(Level, State, EPuzzleGravity::Normal, OutEvents);
				bMoved |= DropParts(Level, State, EPuzzleGravity::Biased, OutEvents);
			}
			while (bMoved);

			bool bPhaseDone = true;
			for (int32 Index = 0; Index < Level.Parts.Num(); ++Index)
			{
				const FPuzzlePart& Part = Level.Parts[Index];
				if (!Part.Slot.IsSet() || Part.Phase > State.CurrentPhase || State.Assembled[Index])
				{
					continue;
				}
				const FIntVector Cell = State.PartCells[Index];
				if (Cell == Part.Slot.GetValue())
				{
					State.Assembled[Index] = true;
					if (OutEvents)
					{
						OutEvents->Add({EPuzzleEventType::PartAssembled, Index, Cell, Cell});
					}
				}
				else
				{
					bPhaseDone = false;
				}
			}
			if (!bPhaseDone)
			{
				return;
			}

			if (OutEvents)
			{
				FPuzzleEvent& Event = OutEvents->AddDefaulted_GetRef();
				Event.Type = EPuzzleEventType::PhaseCompleted;
				Event.Phase = State.CurrentPhase;
			}
			++State.CurrentPhase;
		}
	}
}

FPuzzleState FPuzzleSolver::MakeInitialState(const FPuzzleLevel& Level, TArray<FPuzzleEvent>* OutEvents)
{
	FPuzzleState State;
	State.FloorDir = Level.StartFloor;
	State.BiasDir = Level.StartBias;
	for (const FPuzzlePart& Part : Level.Parts)
	{
		State.PartCells.Add(Part.Start);
	}
	State.Assembled.Init(false, Level.Parts.Num());
	Settle(Level, State, OutEvents);
	return State;
}

bool FPuzzleSolver::CanApplyMove(const FPuzzleLevel& Level, const FPuzzleState& State, const FPuzzleMove& Move)
{
	if (IsCleared(Level, State))
	{
		return false;
	}
	if (Move.Kind == EPuzzleMoveKind::RotateCube)
	{
		return ArePerpendicular(State.FloorDir, Move.NewDir);
	}
	return State.CurrentPhase >= Level.BiasUnlockPhase && ArePerpendicular(State.BiasDir, Move.NewDir);
}

bool FPuzzleSolver::ApplyMove(const FPuzzleLevel& Level, FPuzzleState& State, const FPuzzleMove& Move, TArray<FPuzzleEvent>* OutEvents)
{
	if (!CanApplyMove(Level, State, Move))
	{
		return false;
	}
	(Move.Kind == EPuzzleMoveKind::RotateCube ? State.FloorDir : State.BiasDir) = Move.NewDir;
	Settle(Level, State, OutEvents);
	return true;
}
