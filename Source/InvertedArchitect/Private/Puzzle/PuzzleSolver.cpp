#include "Puzzle/PuzzleSolver.h"

namespace
{
	int32 Dot(const FIntVector& A, const FIntVector& B)
	{
		return A.X * B.X + A.Y * B.Y + A.Z * B.Z;
	}

	bool HasBump(const FPuzzleLevel& Level, const FPuzzleState& State, const FIntVector& Cell)
	{
		for (int32 Index = 0; Index < Level.Bumps.Num(); ++Index)
		{
			if (Level.Bumps[Index].Cell == Cell && Level.IsBumpUp(Index, State.CurrentPhase, State.Assembled, State.Grown, State.bHatchesTurned))
			{
				return true;
			}
		}
		return false;
	}

	bool HasPart(const FPuzzleLevel& Level, const FPuzzleState& State, const FIntVector& Cell)
	{
		for (int32 Index = 0; Index < Level.Parts.Num(); ++Index)
		{
			if (Level.IsActive(Index, State.CurrentPhase) && State.PartCells[Index] == Cell)
			{
				return true;
			}
		}
		return false;
	}

	/** 부품이 From에서 Dir 쪽 이웃 칸으로 가지 못하는지. */
	bool IsBlocked(const FPuzzleLevel& Level, const FPuzzleState& State, int32 MovingPart, const FIntVector& From, const FIntVector& Dir)
	{
		const FIntVector Cell = From + Dir;
		const bool bIntoTunnel = Level.IsTunnelCell(Cell, State.CurrentPhase);
		if ((bIntoTunnel || Level.IsTunnelCell(From, State.CurrentPhase)) && Dot(Dir, PuzzleDirToVector(Level.FindTunnel(State.CurrentPhase)->Axis)) == 0)
		{
			return true;	// 통로의 옆은 벽이다.
		}
		const FPuzzlePart& Moving = Level.Parts[MovingPart];
		const bool bPassable = bIntoTunnel && Level.IsTunnelOpen(State.CurrentPhase, State.PartCells, State.Assembled);
		if (Level.IsCore(Cell) && !bPassable && (Moving.Slot != Cell || !Level.IsSlotOpen(MovingPart, State.CurrentPhase, State.Assembled)))
		{
			return true;
		}
		return HasPart(Level, State, Cell)
			|| !Level.IsInside(Cell)
			|| Level.Walls.Contains(Cell)
			|| HasBump(Level, State, Cell);
	}

	bool HasUrchin(const FPuzzleLevel& Level, const FPuzzleState& State, const FIntVector& Cell)
	{
		return Level.Bumps.ContainsByPredicate([&](const FPuzzleBump& Bump) { return Bump.bUrchin && Bump.Phase == State.CurrentPhase && Bump.Cell == Cell; });
	}

	/** 물이 들어가지 못하는 칸. */
	bool IsDry(const FPuzzleLevel& Level, const FPuzzleState& State, const FIntVector& Cell)
	{
		if (!Level.IsInside(Cell) || Level.IsCore(Cell) || Level.Walls.Contains(Cell) || HasBump(Level, State, Cell))
		{
			return true;
		}
		for (int32 Index = 0; Index < Level.Parts.Num(); ++Index)
		{
			if (Level.IsActive(Index, State.CurrentPhase) && State.PartCells[Index] == Cell && Level.GetGravity(Index, State.Assembled) == EPuzzleGravity::Biased)
			{
				return true;
			}
		}
		return false;
	}

	/** 같은 Phase 안의 상태를 정수 하나로 줄인다. 앞 단계의 부품은 이미 조립되어 움직이지 않으므로 뺀다. 한 단계에 부품 6개와 씨앗 2개까지 겹치지 않는다. */
	uint64 MakeKey(const FPuzzleLevel& Level, const FPuzzleState& State)
	{
		const FIntVector Size = Level.GridSize;
		const uint64 NumCells = Size.X * Size.Y * Size.Z;
		check(NumCells <= 175);
		uint64 Key = (static_cast<uint64>(State.FloorDir) * 6 + static_cast<uint64>(State.BiasDir)) * 2 + (State.bHatchesTurned ? 1 : 0);
		for (int32 Index = 0; Index < State.PartCells.Num(); ++Index)
		{
			const FPuzzlePart& Part = Level.Parts[Index];
			if (!Level.IsActive(Index, State.CurrentPhase) || (Part.Slot.IsSet() && Part.GetSlotPhase() < State.CurrentPhase))
			{
				continue;
			}
			const FIntVector Cell = State.PartCells[Index];
			Key = Key * NumCells + (Cell.X * Size.Y + Cell.Y) * Size.Z + Cell.Z;
			Key = Key * 2 + (State.Assembled[Index] ? 1 : 0);
			if (!Level.Vents.IsEmpty())
			{
				Key = Key * 2 + (State.Wrapped[Index] ? 1 : 0);
			}
		}
		for (int32 Index = 0; Index < Level.Bumps.Num(); ++Index)
		{
			if (Level.Bumps[Index].bSeed && Level.Bumps[Index].Phase == State.CurrentPhase)
			{
				Key = Key * 2 + (State.Grown[Index] ? 1 : 0);
			}
		}
		return Key;
	}

	/** 부품이 움직이는 까닭. */
	enum class EPull : uint8 { Floor, Bias, Bubble };

	/** 까닭이 같은 부품을 모두 끝까지 떨어뜨리거나 띄운다. Held는 이번 조작에서 방울에 막 싸였거나 캐러멜에 붙어 멈춘 부품이고, Warped는 이미 웜홀을 지난 부품, Bounced는 이미 젤리에 튕긴 부품이다. 하나라도 움직이면 true. */
	bool DropParts(const FPuzzleLevel& Level, FPuzzleState& State, EPull Pull, TArray<bool>& Held, TArray<bool>& Warped, TArray<bool>& Bounced, TArray<FPuzzleEvent>* OutEvents)
	{
		const EPuzzleGravity Gravity = Pull == EPull::Bias ? EPuzzleGravity::Biased : EPuzzleGravity::Normal;
		const bool bFloats = Pull == EPull::Bubble;
		const FIntVector Dir = PuzzleDirToVector(Pull == EPull::Bias ? State.BiasDir : State.FloorDir) * (bFloats ? -1 : 1);

		TArray<int32, TInlineAllocator<8>> Order;
		for (int32 Index = 0; Index < Level.Parts.Num(); ++Index)
		{
			if (Level.GetGravity(Index, State.Assembled) == Gravity && Level.IsActive(Index, State.CurrentPhase) && !State.Assembled[Index] && State.Wrapped[Index] == bFloats && !Held[Index])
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
		TArray<int32, TInlineAllocator<8>> Caught;
		TArray<int32, TInlineAllocator<8>> Popped;
		for (const int32 Index : Order)
		{
			FIntVector From = State.PartCells[Index];
			FIntVector To = From;
			bool bCaught = false;
			while (!bCaught && !Held[Index] && !IsBlocked(Level, State, Index, To, Dir))
			{
				To += Dir;
				bCaught = Pull == EPull::Floor && Level.HasVent(To, State.CurrentPhase);
				const TOptional<FIntVector> Exit = Warped[Index] ? TOptional<FIntVector>() : Level.FindWormholeExit(To, State.CurrentPhase);
				if (Exit)
				{
					State.PartCells[Index] = To;	// 떠나온 칸은 비어 있다.
				}
				if (Exit && !HasPart(Level, State, *Exit))
				{
					if (OutEvents)
					{
						OutEvents->Add({bFloats ? EPuzzleEventType::PartFloated : EPuzzleEventType::PartFell, Index, From, To});
						OutEvents->Add({EPuzzleEventType::PartWarped, Index, To, *Exit});
					}
					Warped[Index] = true;
					bAnyMoved = true;
					From = To = State.PartCells[Index] = *Exit;
				}
				Held[Index] = Level.HasCaramel(To, State.CurrentPhase);
				const FPuzzleJelly* Jelly = Bounced[Index] ? nullptr : Level.FindJelly(To, State.CurrentPhase);
				if (!Jelly)
				{
					continue;
				}
				const FIntVector Kick = PuzzleDirToVector(Jelly->Kick);
				FIntVector End = To;
				while (!Held[Index] && !IsBlocked(Level, State, Index, End, Kick))
				{
					End += Kick;
					Held[Index] = Level.HasCaramel(End, State.CurrentPhase);
				}
				if (End != To)
				{
					if (OutEvents)
					{
						OutEvents->Add({EPuzzleEventType::PartFell, Index, From, To});
						OutEvents->Add({EPuzzleEventType::PartBounced, Index, To, End});
					}
					Bounced[Index] = true;
					bAnyMoved = true;
					From = To = State.PartCells[Index] = End;
				}
			}
			if (bCaught)
			{
				Caught.Add(Index);
			}
			const bool bPopped = bFloats && HasUrchin(Level, State, To + Dir);
			if (bPopped)
			{
				State.Wrapped[Index] = false;
				Popped.Add(Index);
				bAnyMoved = true;	// 방울이 터졌으니 다시 떨어져야 한다.
			}
			if (To != From)
			{
				State.PartCells[Index] = To;
				bAnyMoved = true;
				if (OutEvents)
				{
					OutEvents->Add({bFloats ? EPuzzleEventType::PartFloated : EPuzzleEventType::PartFell, Index, From, To});
				}
			}
		}
		for (const int32 Index : Caught)
		{
			State.Wrapped[Index] = true;
			Held[Index] = true;
			if (OutEvents)
			{
				OutEvents->Add({EPuzzleEventType::PartWrapped, Index, State.PartCells[Index], State.PartCells[Index]});
			}
		}
		if (OutEvents)
		{
			for (const int32 Index : Popped)
			{
				OutEvents->Add({EPuzzleEventType::PartPopped, Index, State.PartCells[Index], State.PartCells[Index] + Dir});
			}
		}
		return bAnyMoved;
	}

	/** 옆으로 흐르는 물에 잠긴 일반 부품을 물길을 따라 민다. 아래로 떨어질 수 있는 자리에 오면 거기서 놓아 준다. 하나라도 움직이면 true. */
	bool SweepParts(const FPuzzleLevel& Level, FPuzzleState& State, TArray<FPuzzleEvent>* OutEvents)
	{
		const TArray<FIntVector> Water = FPuzzleSolver::FindWater(Level, State);
		if (Water.IsEmpty() || !ArePerpendicular(Level.FindSpring(State.CurrentPhase)->Spout, State.FloorDir))
		{
			return false;
		}
		const FIntVector Down = PuzzleDirToVector(State.FloorDir);
		const FIntVector Dir = PuzzleDirToVector(Level.FindSpring(State.CurrentPhase)->Spout);

		bool bAnyMoved = false;
		// 물길의 끝에서부터 밀어야 뒤따르는 부품이 앞의 빈자리까지 간다.
		for (int32 Step = Water.Num() - 1; Step >= 0; --Step)
		{
			int32 Index = 0;
			while (Index < Level.Parts.Num() && (State.PartCells[Index] != Water[Step] || !Level.IsActive(Index, State.CurrentPhase)))
			{
				++Index;
			}
			if (Index == Level.Parts.Num())
			{
				continue;
			}
			const FIntVector From = Water[Step];
			FIntVector To = From;
			while (Water.Contains(To) && IsDry(Level, State, To + Down) && IsBlocked(Level, State, Index, To, Down) && !IsBlocked(Level, State, Index, To, Dir))
			{
				To += Dir;
			}
			if (To != From)
			{
				State.PartCells[Index] = To;
				bAnyMoved = true;
				if (OutEvents)
				{
					OutEvents->Add({EPuzzleEventType::PartSwept, Index, From, To});
				}
			}
		}
		return bAnyMoved;
	}

	/** 물이 가장 먼저 닿는 씨앗 하나를 키운다. 자라면 물길이 바뀌므로 하나씩만 키운다. */
	bool GrowSeed(const FPuzzleLevel& Level, FPuzzleState& State, TArray<FPuzzleEvent>* OutEvents)
	{
		for (const FIntVector& Cell : FPuzzleSolver::FindWater(Level, State))
		{
			const int32 Seed = Level.Bumps.IndexOfByPredicate([&](const FPuzzleBump& Bump) { return Bump.bSeed && Bump.Phase == State.CurrentPhase && Bump.Cell == Cell; });
			if (Seed == INDEX_NONE || State.Grown[Seed])
			{
				continue;
			}
			if (!HasPart(Level, State, Cell))
			{
				State.Grown[Seed] = true;
				if (OutEvents)
				{
					OutEvents->Add({EPuzzleEventType::SeedGrown, Seed, Cell, Cell});
				}
				return true;
			}
		}
		return false;
	}

	/**
	 * 모든 부품이 멈출 때까지 떨어뜨린 뒤 조립하고, Phase가 끝나면 다음 부품을 풀어 반복한다.
	 * 부품은 서로 밀지 않고, 자기 중력 방향과 물이 꺾이는 방향으로만 움직이므로 반드시 끝난다. 방울에 싸인 부품은 떠오르기만 하고, 성게에 닿아 터지면 다시 가라앉는다. 한 조작에서 두 번 떠오르거나, 웜홀을 두 번 지나거나, 젤리에 두 번 튕기지는 않는다.
	 */
	void Settle(const FPuzzleLevel& Level, FPuzzleState& State, TArray<FPuzzleEvent>* OutEvents)
	{
		TArray<bool> Held;
		Held.Init(false, Level.Parts.Num());
		TArray<bool> Warped = Held;
		TArray<bool> Bounced = Held;
		while (!FPuzzleSolver::IsCleared(Level, State))
		{
			bool bMoved;
			do
			{
				bMoved = DropParts(Level, State, EPull::Floor, Held, Warped, Bounced, OutEvents);
				bMoved |= DropParts(Level, State, EPull::Bubble, Held, Warped, Bounced, OutEvents);
				bMoved |= DropParts(Level, State, EPull::Bias, Held, Warped, Bounced, OutEvents);
				if (!bMoved)
				{
					bMoved = SweepParts(Level, State, OutEvents) || GrowSeed(Level, State, OutEvents);	// 물길은 떨어지던 부품이 모두 멈춘 뒤에 정해진다.
				}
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
					State.Wrapped[Index] = false;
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
					continue;	// 차단기가 내려가거나 중력이 바뀌어 다른 부품이 움직일 수 있다.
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
			State.bHatchesTurned = false;
		}
	}
}

TArray<FIntVector> FPuzzleSolver::FindWater(const FPuzzleLevel& Level, const FPuzzleState& State)
{
	TArray<FIntVector> Water;
	const FPuzzleSpring* Spring = Level.FindSpring(State.CurrentPhase);
	if (!Spring || !Level.IsOpen(*Spring, State.Assembled) || IsDry(Level, State, Spring->Cell))
	{
		return Water;
	}
	const FIntVector Down = PuzzleDirToVector(State.FloorDir);
	const FIntVector Side = PuzzleDirToVector(Spring->Spout);
	FIntVector Cell = Spring->Cell;
	while (true)
	{
		Water.Add(Cell);
		if (!IsDry(Level, State, Cell + Down))
		{
			Cell += Down;
		}
		else if (ArePerpendicular(Spring->Spout, State.FloorDir) && !IsDry(Level, State, Cell + Side))
		{
			Cell += Side;
		}
		else
		{
			return Water;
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
	State.Grown.Init(false, Level.Bumps.Num());
	State.Wrapped.Init(false, Level.Parts.Num());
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
	if (Level.StirsOnAnyMove(State.CurrentPhase) && !Level.NeedsBias(State.CurrentPhase, State.Assembled))
	{
		return false;	// 움직일 파란 부품도 없이 해치만 여닫거나 캐러멜에 붙은 부품만 떼어 낼 수는 없다.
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
	State.bHatchesTurned = Level.HasHatch(State.CurrentPhase) && !State.bHatchesTurned;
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
