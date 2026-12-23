#include "Puzzle/PuzzleSolver.h"

namespace
{
	int32 Dot(const FIntVector& A, const FIntVector& B)
	{
		return A.X * B.X + A.Y * B.Y + A.Z * B.Z;
	}

	bool IsBlocked(const FPuzzleLevel& Level, const FPuzzleState& State, int32 MovingPart, const FIntVector& Cell)
	{
		const FPuzzlePart& Moving = Level.Parts[MovingPart];
		if (Level.IsCore(Cell) && (Moving.Slot != Cell || Moving.GetSlotPhase() > State.CurrentPhase))
		{
			return true;
		}
		for (int32 Index = 0; Index < Level.Parts.Num(); ++Index)
		{
			if (Level.IsActive(Index, State.CurrentPhase) && State.PartCells[Index] == Cell)
			{
				return true;
			}
		}
		const auto IsOutside = [&Level](int32 Value) { return Value < 0 || Value >= Level.GridSize; };
		return IsOutside(Cell.X) || IsOutside(Cell.Y) || IsOutside(Cell.Z)
			|| Level.Walls.Contains(Cell)
			|| Level.Bumps.ContainsByPredicate([&](const FPuzzleBump& Bump) { return Bump.Cell == Cell && Level.IsBumpUp(Bump, State.CurrentPhase, State.Assembled); });
	}

	/** 같은 Phase 안의 상태를 정수 하나로 줄인다. 앞 단계의 부품은 이미 조립되어 움직이지 않으므로 뺀다. 한 단계에 부품 7개까지 겹치지 않는다. */
	uint64 MakeKey(const FPuzzleLevel& Level, const FPuzzleState& State)
	{
		const int32 Size = Level.GridSize;
		check(Size == 5);
		uint64 Key = static_cast<uint64>(State.FloorDir) * 6 + static_cast<uint64>(State.BiasDir);
		for (int32 Index = 0; Index < State.PartCells.Num(); ++Index)
		{
			const FPuzzlePart& Part = Level.Parts[Index];
			if (!Level.IsActive(Index, State.CurrentPhase) || (Part.Slot.IsSet() && Part.GetSlotPhase() < State.CurrentPhase))
			{
				continue;
			}
			const FIntVector Cell = State.PartCells[Index];
			Key = Key * (Size * Size * Size) + (Cell.X * Size + Cell.Y) * Size + Cell.Z;
			Key = Key * 2 + (State.Assembled[Index] ? 1 : 0);
		}
		return Key;
	}
	/** 한 종류의 부품을 모두 끝까지 떨어뜨린다. 하나라도 움직이면 true. */
	bool DropParts(const FPuzzleLevel& Level, FPuzzleState& State, EPuzzleGravity Gravity, TArray<FPuzzleEvent>* OutEvents)
	{
		const FIntVector Dir = PuzzleDirToVector(Gravity == EPuzzleGravity::Normal ? State.FloorDir : State.BiasDir);

		TArray<int32, TInlineAllocator<8>> Order;
		for (int32 Index = 0; Index < Level.Parts.Num(); ++Index)
		{
			const FPuzzlePart& Part = Level.Parts[Index];
			if (Part.Gravity == Gravity && Level.IsActive(Index, State.CurrentPhase) && !State.Assembled[Index])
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
			while (!IsBlocked(Level, State, Index, To + Dir))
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
			bool bAssembled = false;
			for (int32 Index = 0; Index < Level.Parts.Num(); ++Index)
			{
				const FPuzzlePart& Part = Level.Parts[Index];
				if (!Part.Slot.IsSet() || Part.GetSlotPhase() > State.CurrentPhase || State.Assembled[Index])
				{
					continue;
				}
				const FIntVector Cell = State.PartCells[Index];
				if (Cell == Part.Slot.GetValue())
				{
					State.Assembled[Index] = true;
					bAssembled = true;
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
				if (bAssembled)
				{
					continue;	// 차단기가 내려가 다른 부품이 움직일 수 있다.
				}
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

TOptional<TArray<FPuzzleMove>> FPuzzleSolver::FindSolution(const FPuzzleLevel& Level, const FPuzzleState& Start)
{
	if (IsCleared(Level, Start))
	{
		return {};
	}

	struct FNode
	{
		FPuzzleState State;
		FPuzzleMove Move;
		int32 Parent = INDEX_NONE;
	};
	TArray<FNode> Nodes = {{Start}};
	TSet<uint64> Seen = {MakeKey(Level, Start)};

	for (int32 Index = 0; Index < Nodes.Num(); ++Index)
	{
		for (const EPuzzleMoveKind Kind : {EPuzzleMoveKind::RotateCube, EPuzzleMoveKind::RotateBias})
		{
			for (const EPuzzleDir Dir : AllPuzzleDirs)
			{
				FNode Next{Nodes[Index].State, {Kind, Dir}, Index};
				if (!ApplyMove(Level, Next.State, Next.Move))
				{
					continue;
				}
				if (Next.State.CurrentPhase > Start.CurrentPhase)
				{
					TArray<FPuzzleMove> Moves = {Next.Move};
					for (int32 Step = Index; Nodes[Step].Parent != INDEX_NONE; Step = Nodes[Step].Parent)
					{
						Moves.Insert(Nodes[Step].Move, 0);
					}
					return Moves;
				}
				bool bAlreadySeen = false;
				Seen.Add(MakeKey(Level, Next.State), &bAlreadySeen);
				if (!bAlreadySeen)
				{
					Nodes.Add(MoveTemp(Next));
				}
			}
		}
	}
	return {};
}
