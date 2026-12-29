#include "Puzzle/PuzzleTypes.h"

FIntVector PuzzleDirToVector(EPuzzleDir Dir)
{
	switch (Dir)
	{
	case EPuzzleDir::PosX: return FIntVector(1, 0, 0);
	case EPuzzleDir::NegX: return FIntVector(-1, 0, 0);
	case EPuzzleDir::PosY: return FIntVector(0, 1, 0);
	case EPuzzleDir::NegY: return FIntVector(0, -1, 0);
	case EPuzzleDir::PosZ: return FIntVector(0, 0, 1);
	case EPuzzleDir::NegZ: return FIntVector(0, 0, -1);
	}
	checkNoEntry();
	return FIntVector::ZeroValue;
}

void FPuzzleLevel::AddPart(FName Id, EPuzzleGravity Gravity, FIntVector Start, TOptional<FIntVector> Slot, int32 Phase, int32 SlotPhase)
{
	FPuzzlePart& Part = Parts.AddDefaulted_GetRef();
	Part.Id = Id;
	Part.Gravity = Gravity;
	Part.Start = Start;
	Part.Slot = Slot;
	Part.Phase = Phase;
	Part.SlotPhase = SlotPhase;
}

bool FPuzzleLevel::HasTurned(int32 PartIndex, const TArray<bool>& Assembled) const
{
	const FName Key = Parts[PartIndex].TurnedBy;
	return !Key.IsNone() && Assembled[Parts.IndexOfByPredicate([Key](const FPuzzlePart& Part) { return Part.Id == Key; })];
}

bool FPuzzleLevel::NeedsBias(int32 Phase, const TArray<bool>& Assembled) const
{
	if (Phase < BiasUnlockPhase || Phase >= NumPhases)
	{
		return false;
	}
	for (int32 Index = 0; Index < Parts.Num(); ++Index)
	{
		const bool bBiased = Parts[Index].Gravity == EPuzzleGravity::Biased || Parts[Index].GetSlotGravity() == EPuzzleGravity::Biased;
		if (bBiased && IsActive(Index, Phase) && !Assembled[Index])
		{
			return true;
		}
	}
	return false;
}

bool FPuzzleLevel::IsOpen(const FPuzzleSpring& Spring, const TArray<bool>& Assembled) const
{
	return Spring.OpenedBy.IsNone() || Assembled[Parts.IndexOfByPredicate([&Spring](const FPuzzlePart& Part) { return Part.Id == Spring.OpenedBy; })];
}

bool FPuzzleLevel::IsTunnelCell(const FIntVector& Cell, int32 Phase) const
{
	const FPuzzleTunnel* Tunnel = FindTunnel(Phase);
	if (!Tunnel || !IsCore(Cell))
	{
		return false;
	}
	const FIntVector Axis = PuzzleDirToVector(Tunnel->Axis);
	for (int32 Index = 0; Index < 3; ++Index)
	{
		if (Axis[Index] == 0 && Cell[Index] != GridSize[Index] / 2)
		{
			return false;
		}
	}
	return true;
}

bool FPuzzleLevel::IsTunnelOpen(int32 Phase, const TArray<FIntVector>& PartCells, const TArray<bool>& Assembled) const
{
	if (!FindTunnel(Phase))
	{
		return false;
	}
	bool bPlugged = false;
	for (int32 Index = 0; Index < Parts.Num(); ++Index)
	{
		if (IsActive(Index, Phase) && IsTunnelCell(PartCells[Index], Phase))
		{
			if (Assembled[Index])
			{
				bPlugged = true;
			}
			else if (Parts[Index].Slot != PartCells[Index])
			{
				return true;	// 제 구멍에 막 들어와 끼워지기를 기다리는 부품은 막힌 통로를 다시 열지 않는다.
			}
		}
	}
	return !bPlugged;
}

bool FPuzzleLevel::IsBumpUp(int32 BumpIndex, int32 Phase, const TArray<bool>& Assembled, const TArray<bool>& Grown, bool bHatchesTurned) const
{
	const FPuzzleBump& Bump = Bumps[BumpIndex];
	if (Bump.Phase != Phase)
	{
		return false;
	}
	if (Bump.bSeed)
	{
		return Grown[BumpIndex];
	}
	if (Bump.bHatch)
	{
		return Bump.bSunk == bHatchesTurned;
	}
	if (Bump.GetKey().IsNone())
	{
		return true;
	}
	const int32 Key = Parts.IndexOfByPredicate([&Bump](const FPuzzlePart& Part) { return Part.Id == Bump.GetKey(); });
	return Assembled[Key] == Bump.OpenedBy.IsNone();
}

FPuzzleLevel FPuzzleLevel::MakeDemo()
{
	FPuzzleLevel Level;
	Level.NumPhases = 5;
	Level.BiasUnlockPhase = 2;
	Level.bSolidCore = true;
	Level.Bumps = {
		{{4, 2, 1}, 0}, {{0, 3, 0}, 0},
		{{2, 0, 3}, 1}, {{1, 0, 0}, 1}, {{1, 1, 0}, 1},
		{{2, 1, 4}, 2}, {{1, 4, 4}, 2},
		{{0, 3, 2}, 3}, {{1, 2, 0}, 3}, {{0, 0, 3}, 3},
		{{2, 4, 1}, 4}
	};
	Level.AddPart(TEXT("Ball"), EPuzzleGravity::Normal, {4, 2, 2}, FIntVector(3, 2, 2), 0);
	Level.AddPart(TEXT("Roller"), EPuzzleGravity::Normal, {3, 0, 0}, FIntVector(2, 1, 2), 1);
	Level.AddPart(TEXT("Pin"), EPuzzleGravity::Biased, {2, 3, 4}, FIntVector(2, 2, 3), 2);
	Level.AddPart(TEXT("Gear"), EPuzzleGravity::Normal, {0, 0, 2}, FIntVector(1, 2, 2), 3);
	Level.AddPart(TEXT("Weight"), EPuzzleGravity::Biased, {2, 2, 0}, FIntVector(2, 2, 1), 3);
	Level.AddPart(TEXT("Core"), EPuzzleGravity::Biased, {4, 4, 4}, FIntVector(2, 3, 2), 4);
	Level.AddPart(TEXT("Block"), EPuzzleGravity::Normal, {1, 4, 1}, {}, 4);
	return Level;
}

FPuzzleLevel FPuzzleLevel::MakeMusicBox()
{
	FPuzzleLevel Level;
	Level.NumPhases = 5;
	Level.bSolidCore = true;
	Level.Bumps = {
		{{2, 1, 4}, 0}, {{0, 0, 0}, 0}, {{4, 0, 4}, 0}, {{3, 0, 0}, 0},
		{{3, 0, 2}, 1}, {{0, 0, 1}, 1}, {{3, 0, 0}, 1},
		{{4, 1, 2}, 2}, {{0, 2, 1}, 2}, {{0, 0, 0}, 2}, {{0, 1, 3}, 2},
		{{3, 2, 0}, 3}, {{0, 1, 1}, 3},
		{{3, 4, 2}, 4}
	};
	Level.AddPart(TEXT("Clapper"), EPuzzleGravity::Biased, {2, 3, 4}, FIntVector(2, 2, 3), 0);
	Level.AddPart(TEXT("Barrel"), EPuzzleGravity::Normal, {0, 0, 2}, FIntVector(2, 1, 2), 1);
	Level.AddPart(TEXT("Drum"), EPuzzleGravity::Normal, {1, 4, 2}, FIntVector(3, 2, 2), 2);
	Level.AddPart(TEXT("Fan"), EPuzzleGravity::Biased, {0, 2, 3}, FIntVector(1, 2, 2), 2);
	Level.AddPart(TEXT("Gear"), EPuzzleGravity::Normal, {3, 1, 0}, FIntVector(2, 2, 1), 3);
	Level.AddPart(TEXT("BiasedBlock"), EPuzzleGravity::Biased, {3, 3, 4}, {}, 3);
	Level.AddPart(TEXT("Jewel"), EPuzzleGravity::Biased, {3, 3, 4}, FIntVector(2, 3, 2), 4);
	Level.AddPart(TEXT("Block"), EPuzzleGravity::Normal, {3, 4, 1}, {}, 4);
	return Level;
}

FPuzzleLevel FPuzzleLevel::MakeClockworkBird()
{
	FPuzzleLevel Level;
	Level.NumPhases = 5;
	Level.bSolidCore = true;
	Level.Bumps = {
		{{2, 1, 4}, 0}, {{4, 1, 2}, 0}, {{4, 2, 1}, 0}, {{3, 4, 0}, 0},
		{{1, 4, 2}, 1}, {{4, 4, 1}, 1},
		{{0, 2, 3}, 2}, {{1, 4, 2}, 2}, {{2, 4, 3}, 2}, {{3, 0, 4}, 2},
		{{1, 0, 2}, 3},
		{{1, 2, 0}, 4}, {{4, 2, 3}, 4}, {{0, 2, 4}, 4}, {{4, 3, 0}, 4}
	};
	Level.AddPart(TEXT("Reed"), EPuzzleGravity::Biased, {2, 3, 4}, FIntVector(2, 2, 3), 0);
	Level.AddPart(TEXT("Valve"), EPuzzleGravity::Normal, {4, 4, 2}, FIntVector(2, 3, 2), 1);
	Level.AddPart(TEXT("Acorn"), EPuzzleGravity::Biased, {0, 0, 3}, FIntVector(1, 2, 2), 2);
	Level.AddPart(TEXT("Block"), EPuzzleGravity::Normal, {0, 3, 3}, {}, 2);
	Level.AddPart(TEXT("Berry"), EPuzzleGravity::Normal, {2, 0, 0}, FIntVector(2, 1, 2), 3);
	Level.AddPart(TEXT("Egg"), EPuzzleGravity::Biased, {4, 2, 3}, FIntVector(3, 2, 2), 3, 4);	// 4단계의 받침이 5단계의 부품이 된다.
	Level.AddPart(TEXT("Blossom"), EPuzzleGravity::Normal, {4, 2, 0}, FIntVector(2, 2, 1), 4);
	return Level;
}

FPuzzleLevel FPuzzleLevel::MakeSteamTrain()
{
	FPuzzleLevel Level;
	Level.NumPhases = 4;
	Level.BiasUnlockPhase = 1;
	Level.bSolidCore = true;
	Level.Bumps = {
		{{0, 2, 3}, 0}, {{1, 3, 4}, 0}, {{2, 4, 4}, 0},
		{{3, 4, 2}, 1}, {{0, 4, 3}, 1}, {{1, 4, 4}, 1}, {{2, 0, 1}, 1}, {{2, 0, 2}, 1, TEXT("Gauge")},
		{{4, 1, 2}, 2}, {{4, 1, 3}, 2},
		{{2, 1, 0}, 3}, {{2, 1, 4}, 3}, {{3, 0, 3}, 3}, {{1, 4, 4}, 3}, {{1, 4, 2}, 3}, {{2, 2, 0}, 3, TEXT("Lamp")}
	};
	Level.AddPart(TEXT("Wheel"), EPuzzleGravity::Normal, {2, 2, 0}, FIntVector(1, 2, 2), 0);
	Level.AddPart(TEXT("Gauge"), EPuzzleGravity::Normal, {4, 1, 1}, FIntVector(2, 3, 2), 1);
	Level.AddPart(TEXT("Piston"), EPuzzleGravity::Biased, {2, 0, 3}, FIntVector(2, 1, 2), 1);
	Level.AddPart(TEXT("Whistle"), EPuzzleGravity::Biased, {3, 4, 3}, FIntVector(3, 2, 2), 2);
	Level.AddPart(TEXT("Coal"), EPuzzleGravity::Normal, {0, 2, 1}, FIntVector(2, 2, 1), 2, 3);	// 3단계의 받침이 4단계의 부품이 된다.
	Level.AddPart(TEXT("Lamp"), EPuzzleGravity::Biased, {3, 1, 4}, FIntVector(2, 2, 3), 3);
	return Level;
}

FPuzzleLevel FPuzzleLevel::MakeLighthouse()
{
	FPuzzleLevel Level;
	Level.GridSize = FIntVector(5, 5, 7);
	Level.NumPhases = 4;
	Level.bSolidCore = true;
	Level.Bumps = {
		{{1, 0, 2}, 0}, {{2, 2, 0}, 0}, {{2, 0, 3}, 0}, {{4, 0, 3}, 0},
		{{0, 2, 5}, 1}, {{0, 3, 4}, 1}, {{4, 4, 5}, 1}, {{4, 1, 4}, 1, NAME_None, TEXT("Compass")},
		{{0, 2, 0}, 2}, {{0, 0, 4}, 2}, {{1, 4, 2}, 2}, {{0, 1, 3}, 2},
		{{1, 0, 6}, 3}, {{2, 3, 0}, 3}, {{2, 2, 6}, 3, TEXT("Fish")}, {{2, 3, 6}, 3, NAME_None, TEXT("Fish")}
	};
	Level.AddPart(TEXT("Shell"), EPuzzleGravity::Biased, {2, 1, 0}, FIntVector(2, 1, 2), 0);
	Level.AddPart(TEXT("Compass"), EPuzzleGravity::Normal, {0, 2, 3}, FIntVector(1, 2, 4), 1);
	Level.AddPart(TEXT("Bell"), EPuzzleGravity::Biased, {0, 4, 2}, FIntVector(3, 2, 4), 1);
	Level.AddPart(TEXT("Helm"), EPuzzleGravity::Normal, {2, 4, 5}, FIntVector(2, 3, 2), 2);
	Level.AddPart(TEXT("BiasedBlock"), EPuzzleGravity::Biased, {0, 4, 1}, {}, 2);
	Level.AddPart(TEXT("Fish"), EPuzzleGravity::Biased, {4, 2, 1}, FIntVector(2, 2, 1), 3);
	Level.AddPart(TEXT("Beacon"), EPuzzleGravity::Normal, {4, 3, 1}, FIntVector(2, 2, 5), 3);
	return Level;
}

FPuzzleLevel FPuzzleLevel::MakeCelestialGlobe()
{
	FPuzzleLevel Level;
	Level.NumPhases = 4;
	Level.bSolidCore = true;
	Level.Bumps = {
		{{1, 0, 2}, 0}, {{4, 0, 1}, 0}, {{0, 1, 1}, 0}, {{2, 0, 3}, 0},
		{{4, 4, 3}, 1}, {{3, 2, 4}, 1}, {{2, 1, 4}, 1}, {{4, 1, 2}, 1},
		{{0, 2, 1}, 2}, {{2, 0, 2}, 2},
		{{3, 4, 4}, 3}, {{0, 3, 2}, 3}, {{2, 4, 1}, 3}, {{1, 2, 0}, 3}, {{3, 4, 2}, 3, NAME_None, TEXT("Archer")}
	};
	Level.AddPart(TEXT("Star"), EPuzzleGravity::Biased, {2, 0, 1}, FIntVector(2, 1, 2), 0);
	Level.AddPart(TEXT("Sun"), EPuzzleGravity::Normal, {2, 2, 0}, FIntVector(2, 2, 3), 1);
	Level.AddPart(TEXT("Comet"), EPuzzleGravity::Normal, {2, 0, 0}, FIntVector(3, 2, 2), 1);
	Level.Parts.Last().TurnedBy = TEXT("Sun");
	Level.AddPart(TEXT("Saturn"), EPuzzleGravity::Biased, {3, 0, 1}, FIntVector(1, 2, 2), 2);
	Level.AddPart(TEXT("Moon"), EPuzzleGravity::Normal, {0, 3, 3}, FIntVector(2, 3, 2), 2, 3);
	Level.Parts.Last().TurnedBy = TEXT("Archer");
	Level.AddPart(TEXT("Archer"), EPuzzleGravity::Biased, {3, 0, 2}, FIntVector(2, 2, 1), 3);
	return Level;
}

FPuzzleLevel FPuzzleLevel::MakeGarden()
{
	FPuzzleLevel Level;
	Level.NumPhases = 4;
	Level.bSolidCore = true;
	Level.Bumps = {
		{{2, 0, 4}, 0}, {{3, 0, 0}, 0},
		{{2, 3, 4}, 1}, {{2, 4, 0}, 1}, {{1, 0, 4}, 1}, {{2, 2, 0}, 1, TEXT("Tulip")},
		{{0, 1, 4}, 2}, {{4, 3, 2}, 2},
		{{2, 4, 0}, 3}, {{0, 1, 2}, 3}, {{3, 4, 3}, 3}, {{0, 0, 2}, 3}, {{2, 4, 2}, 3, TEXT("Chrysalis")}
	};
	Level.Springs = {
		{{2, 0, 3}, EPuzzleDir::NegZ, 0},
		{{2, 3, 0}, EPuzzleDir::NegY, 1},
		{{2, 1, 0}, EPuzzleDir::NegX, 2},
		{{2, 4, 1}, EPuzzleDir::PosZ, 3}
	};
	Level.AddPart(TEXT("Seed"), EPuzzleGravity::Normal, {2, 4, 0}, FIntVector(2, 1, 2), 0);
	Level.AddPart(TEXT("Mushroom"), EPuzzleGravity::Normal, {2, 1, 0}, FIntVector(2, 2, 1), 1);
	Level.AddPart(TEXT("Tulip"), EPuzzleGravity::Biased, {3, 4, 0}, FIntVector(2, 2, 3), 1);
	Level.AddPart(TEXT("Fern"), EPuzzleGravity::Biased, {0, 1, 0}, FIntVector(3, 2, 2), 2);
	Level.AddPart(TEXT("Sunflower"), EPuzzleGravity::Normal, {1, 1, 0}, FIntVector(2, 3, 2), 2, 3);	// 3단계의 받침이 4단계의 부품이 된다.
	Level.AddPart(TEXT("Chrysalis"), EPuzzleGravity::Biased, {0, 3, 0}, FIntVector(1, 2, 2), 3);
	return Level;
}

FPuzzleLevel FPuzzleLevel::MakeWatermill()
{
	FPuzzleLevel Level;
	Level.NumPhases = 4;
	Level.bSolidCore = true;
	Level.Bumps = {
		{{0, 2, 1}, 0}, {{3, 3, 0}, 0}, {{4, 2, 4}, 0}, {{0, 3, 4}, 0},
		{{0, 0, 2}, 1},
		{{2, 4, 0}, 2}, {{1, 2, 0}, 2}, {{2, 4, 4}, 2}, {{1, 4, 2}, 2},
		{{2, 4, 1}, 3}, {{4, 2, 4}, 3}, {{1, 0, 0}, 3}, {{2, 4, 4}, 3}, {{0, 3, 4}, 3}, {{2, 2, 4}, 3, TEXT("Pinwheel")}
	};
	Level.Springs = {
		{{4, 2, 3}, EPuzzleDir::NegZ, 0, TEXT("Swallow")},
		{{1, 0, 2}, EPuzzleDir::PosX, 1},
		{{2, 4, 3}, EPuzzleDir::NegX, 2},
		{{2, 3, 4}, EPuzzleDir::NegY, 3, TEXT("Pinwheel")}
	};
	Level.AddPart(TEXT("Swallow"), EPuzzleGravity::Biased, {2, 2, 4}, FIntVector(1, 2, 2), 0);
	Level.AddPart(TEXT("Frog"), EPuzzleGravity::Normal, {3, 0, 0}, FIntVector(3, 2, 2), 0);
	Level.AddPart(TEXT("BiasedBlock"), EPuzzleGravity::Biased, {4, 3, 3}, {}, 1);
	Level.AddPart(TEXT("Duck"), EPuzzleGravity::Normal, {0, 0, 1}, FIntVector(2, 1, 2), 1);
	Level.AddPart(TEXT("Wheat"), EPuzzleGravity::Biased, {3, 0, 0}, FIntVector(2, 2, 1), 2);
	Level.AddPart(TEXT("Block"), EPuzzleGravity::Normal, {2, 4, 2}, {}, 2);
	Level.AddPart(TEXT("Pinwheel"), EPuzzleGravity::Biased, {2, 4, 3}, FIntVector(2, 3, 2), 3);
	Level.AddPart(TEXT("Wheel"), EPuzzleGravity::Normal, {4, 2, 3}, FIntVector(2, 2, 3), 3);
	return Level;
}

FPuzzleLevel FPuzzleLevel::MakePond()
{
	FPuzzleLevel Level;
	Level.NumPhases = 4;
	Level.bSolidCore = true;
	Level.Bumps = {
		{{2, 4, 3}, 0}, {{0, 2, 3}, 0}, {{0, 0, 1}, 0}, {{1, 4, 2}, 0},
		{{2, 4, 3}, 1}, {{3, 4, 0}, 1}, {{4, 2, 4}, 1}, {{0, 1, 0}, 1},
		{{2, 0, 4}, 2}, {{4, 3, 4}, 2}, {{1, 0, 2}, 2}, {{2, 0, 0}, 2},
		{{2, 1, 0}, 3}, {{4, 4, 1}, 3}, {{4, 0, 2}, 3}, {{4, 2, 2}, 3, TEXT("Dragonfly")}
	};
	Level.Springs = {
		{{0, 3, 2}, EPuzzleDir::NegY, 0},
		{{3, 2, 4}, EPuzzleDir::NegX, 1},
		{{2, 0, 1}, EPuzzleDir::PosZ, 2},
		{{4, 1, 2}, EPuzzleDir::PosY, 3}
	};
	Level.AddPart(TEXT("BiasedBlock"), EPuzzleGravity::Biased, {0, 3, 0}, {}, 0);
	Level.AddPart(TEXT("LilyPad"), EPuzzleGravity::Normal, {1, 4, 3}, FIntVector(1, 2, 2), 0);
	Level.AddPart(TEXT("Cattail"), EPuzzleGravity::Biased, {3, 3, 4}, FIntVector(2, 3, 2), 1);
	Level.AddPart(TEXT("Snail"), EPuzzleGravity::Normal, {0, 2, 3}, FIntVector(2, 2, 3), 1);
	Level.AddPart(TEXT("BiasedBlock"), EPuzzleGravity::Biased, {4, 0, 1}, {}, 2);
	Level.AddPart(TEXT("Koi"), EPuzzleGravity::Normal, {0, 0, 0}, FIntVector(2, 1, 2), 2);
	Level.AddPart(TEXT("Dragonfly"), EPuzzleGravity::Biased, {0, 0, 3}, FIntVector(2, 2, 1), 3);
	Level.AddPart(TEXT("Lotus"), EPuzzleGravity::Normal, {3, 4, 0}, FIntVector(3, 2, 2), 3);
	return Level;
}

FPuzzleLevel FPuzzleLevel::MakeGreatTree()
{
	FPuzzleLevel Level;
	Level.GridSize = FIntVector(5, 5, 7);
	Level.NumPhases = 4;
	Level.BiasUnlockPhase = 1;
	Level.bSolidCore = true;
	Level.Bumps = {
		{{3, 4, 0}, 0}, {.Cell = {2, 0, 5}, .Phase = 0, .bSeed = true},
		{{2, 1, 6}, 1}, {{1, 4, 6}, 1}, {.Cell = {2, 1, 0}, .Phase = 1, .bSeed = true},
		{{4, 1, 4}, 2}, {.Cell = {1, 4, 5}, .Phase = 2, .bSeed = true},
		{{1, 4, 0}, 3}, {{0, 2, 3}, 3}, {{2, 4, 2}, 3, TEXT("Blossom")}, {.Cell = {2, 4, 3}, .Phase = 3, .bSeed = true}, {.Cell = {1, 4, 4}, .Phase = 3, .bSeed = true}
	};
	Level.Springs = {
		{{2, 0, 3}, EPuzzleDir::PosZ, 0},
		{{2, 3, 0}, EPuzzleDir::NegY, 1},
		{{3, 4, 5}, EPuzzleDir::PosX, 2},
		{{3, 4, 4}, EPuzzleDir::NegZ, 3}
	};
	Level.AddPart(TEXT("Acorn"), EPuzzleGravity::Normal, {2, 1, 6}, FIntVector(2, 1, 4), 0);
	Level.AddPart(TEXT("Leaf"), EPuzzleGravity::Biased, {4, 3, 3}, FIntVector(2, 2, 5), 1);
	Level.AddPart(TEXT("Ladybug"), EPuzzleGravity::Normal, {4, 4, 6}, FIntVector(2, 2, 1), 1);
	Level.AddPart(TEXT("Woodpecker"), EPuzzleGravity::Biased, {2, 4, 0}, FIntVector(3, 2, 4), 2);
	Level.AddPart(TEXT("Block"), EPuzzleGravity::Normal, {0, 3, 6}, {}, 2);
	Level.AddPart(TEXT("Blossom"), EPuzzleGravity::Biased, {4, 3, 3}, FIntVector(1, 2, 4), 3);
	Level.AddPart(TEXT("Apple"), EPuzzleGravity::Normal, {0, 1, 0}, FIntVector(2, 3, 2), 3);
	return Level;
}

FPuzzleLevel FPuzzleLevel::MakeWaterfallIsland()
{
	FPuzzleLevel Level;
	Level.NumPhases = 4;
	Level.bSolidCore = true;
	Level.Bumps = {
		{{3, 2, 4}, 0}, {{2, 0, 4}, 0}, {{1, 3, 4}, 0}, {{1, 0, 0}, 0},
		{{0, 4, 4}, 1}, {.Cell = {0, 1, 2}, .Phase = 1, .bSeed = true},
		{{2, 4, 4}, 2}, {{4, 4, 2}, 2}, {{4, 4, 1}, 2}, {{0, 4, 3}, 2}, {{2, 4, 1}, 2},
		{{2, 3, 0}, 3}, {{4, 4, 2}, 3}, {{1, 0, 3}, 3}, {{4, 3, 4}, 3}, {.Cell = {4, 2, 1}, .Phase = 3, .bSeed = true}
	};
	Level.Springs = {
		{{2, 0, 3}, EPuzzleDir::NegZ, 0, TEXT("Conch")},
		{{0, 3, 2}, EPuzzleDir::PosY, 1},
		{{4, 1, 1}, EPuzzleDir::PosZ, 2},
		{{4, 3, 1}, EPuzzleDir::NegY, 3, TEXT("Hibiscus")}
	};
	Level.AddPart(TEXT("Conch"), EPuzzleGravity::Biased, {0, 2, 0}, FIntVector(2, 2, 3), 0);
	Level.AddPart(TEXT("Crab"), EPuzzleGravity::Normal, {2, 4, 0}, FIntVector(2, 1, 2), 0);
	Level.AddPart(TEXT("BiasedBlock"), EPuzzleGravity::Biased, {3, 4, 0}, {}, 1);
	Level.AddPart(TEXT("Turtle"), EPuzzleGravity::Normal, {1, 4, 3}, FIntVector(1, 2, 2), 1);
	Level.AddPart(TEXT("Gull"), EPuzzleGravity::Biased, {0, 1, 4}, FIntVector(2, 3, 2), 2);
	Level.AddPart(TEXT("Block"), EPuzzleGravity::Normal, {4, 0, 1}, {}, 2);
	Level.AddPart(TEXT("Hibiscus"), EPuzzleGravity::Biased, {0, 0, 0}, FIntVector(2, 2, 1), 3);
	Level.AddPart(TEXT("Palm"), EPuzzleGravity::Normal, {0, 2, 4}, FIntVector(3, 2, 2), 3);
	return Level;
}

FPuzzleLevel FPuzzleLevel::MakeSeasons()
{
	FPuzzleLevel Level;
	Level.NumPhases = 4;
	Level.bSolidCore = true;
	Level.Bumps = {
		{{0, 3, 2}, 0}, {{0, 2, 3}, 0}, {.Cell = {0, 1, 3}, .Phase = 0, .bSeed = true},
		{{4, 2, 0}, 1}, {.Cell = {1, 1, 0}, .Phase = 1, .bSeed = true},
		{{2, 4, 0}, 2}, {{2, 0, 1}, 2}, {{1, 0, 4}, 2}, {{2, 4, 2}, 2, TEXT("Maple")},
		{{4, 2, 1}, 3}, {{4, 1, 2}, 3}, {{2, 3, 4}, 3}, {{2, 2, 0}, 3}, {{4, 4, 0}, 3}, {{2, 2, 4}, 3, TEXT("Snowflake")}, {.Cell = {3, 1, 4}, .Phase = 3, .bSeed = true}
	};
	Level.Springs = {
		{{0, 1, 2}, EPuzzleDir::PosY, 0},
		{{2, 1, 0}, EPuzzleDir::NegX, 1},
		{{2, 4, 1}, EPuzzleDir::PosZ, 2, TEXT("Maple")},
		{{3, 3, 4}, EPuzzleDir::PosY, 3, TEXT("Snowflake")}
	};
	Level.AddPart(TEXT("Blossom"), EPuzzleGravity::Normal, {4, 3, 0}, FIntVector(1, 2, 2), 0);
	Level.AddPart(TEXT("BiasedBlock"), EPuzzleGravity::Biased, {0, 4, 0}, {}, 0);
	Level.AddPart(TEXT("Firefly"), EPuzzleGravity::Biased, {3, 0, 0}, FIntVector(2, 2, 1), 1);
	Level.AddPart(TEXT("Block"), EPuzzleGravity::Normal, {4, 0, 2}, {}, 1);
	Level.AddPart(TEXT("Maple"), EPuzzleGravity::Biased, {3, 0, 4}, FIntVector(2, 1, 2), 2);
	Level.AddPart(TEXT("Bear"), EPuzzleGravity::Normal, {0, 1, 2}, FIntVector(2, 3, 2), 2);
	Level.AddPart(TEXT("Snowflake"), EPuzzleGravity::Biased, {4, 4, 2}, FIntVector(3, 2, 2), 3);
	Level.AddPart(TEXT("Deer"), EPuzzleGravity::Normal, {2, 4, 1}, FIntVector(2, 2, 3), 3);
	return Level;
}

FPuzzleLevel FPuzzleLevel::MakeCoralReef()
{
	FPuzzleLevel Level;
	Level.NumPhases = 4;
	Level.bSolidCore = true;
	Level.Bumps = {
		{{2, 1, 4}, 0}, {{3, 0, 0}, 0},
		{{4, 3, 2}, 1}, {{2, 0, 3}, 1}, {{3, 0, 4}, 1}, {{0, 3, 4}, 1},
		{{2, 4, 3}, 2}, {{1, 4, 4}, 2},
		{{0, 1, 2}, 3}, {{3, 2, 0}, 3}, {{2, 4, 0}, 3}, {{4, 1, 4}, 3}, {{2, 2, 0}, 3, TEXT("Coral")}
	};
	Level.Vents = {{{2, 3, 4}, 0}, {{4, 1, 2}, 1}, {{2, 3, 0}, 2}, {{1, 2, 0}, 3}};
	Level.AddPart(TEXT("Scallop"), EPuzzleGravity::Normal, {3, 3, 4}, FIntVector(2, 2, 3), 0);
	Level.AddPart(TEXT("Seahorse"), EPuzzleGravity::Biased, {2, 4, 0}, FIntVector(2, 1, 2), 1);
	Level.AddPart(TEXT("Starfish"), EPuzzleGravity::Normal, {3, 1, 0}, FIntVector(3, 2, 2), 1);
	Level.AddPart(TEXT("Clownfish"), EPuzzleGravity::Normal, {4, 0, 3}, FIntVector(2, 3, 2), 2);
	Level.AddPart(TEXT("Block"), EPuzzleGravity::Normal, {4, 1, 0}, {}, 2);
	Level.AddPart(TEXT("Coral"), EPuzzleGravity::Biased, {4, 4, 3}, FIntVector(1, 2, 2), 3);
	Level.AddPart(TEXT("Jellyfish"), EPuzzleGravity::Normal, {0, 4, 1}, FIntVector(2, 2, 1), 3);
	return Level;
}

FPuzzleLevel FPuzzleLevel::MakePearlClam()
{
	FPuzzleLevel Level;
	Level.NumPhases = 4;
	Level.bSolidCore = true;
	Level.Bumps = {
		{{4, 1, 0}, 0},
		{{1, 4, 2}, 1}, {{4, 3, 1}, 1}, {{4, 2, 1}, 1}, {{0, 1, 0}, 1},
		{{2, 3, 0}, 2},
		{{3, 0, 2}, 3}, {{0, 2, 4}, 3}, {{0, 1, 1}, 3}, {{2, 0, 2}, 3, TEXT("Pearl")}
	};
	Level.Vents = {{{2, 3, 0}, 0}, {{3, 0, 2}, 1}, {{3, 1, 0}, 2}, {{0, 3, 2}, 3}};
	Level.AddPart(TEXT("SandDollar"), EPuzzleGravity::Normal, {4, 3, 0}, FIntVector(2, 2, 3), 0);
	Level.AddPart(TEXT("BiasedBlock"), EPuzzleGravity::Biased, {2, 1, 4}, {}, 0);
	Level.AddPart(TEXT("Angelfish"), EPuzzleGravity::Biased, {4, 3, 2}, FIntVector(2, 3, 2), 1);
	Level.AddPart(TEXT("Nautilus"), EPuzzleGravity::Normal, {3, 4, 4}, FIntVector(3, 2, 2), 1);
	Level.AddPart(TEXT("Crystal"), EPuzzleGravity::Biased, {4, 0, 0}, FIntVector(2, 2, 1), 2);
	Level.AddPart(TEXT("Block"), EPuzzleGravity::Normal, {4, 1, 0}, {}, 2);
	Level.AddPart(TEXT("Pearl"), EPuzzleGravity::Normal, {0, 4, 3}, FIntVector(1, 2, 2), 3);
	Level.AddPart(TEXT("Conch"), EPuzzleGravity::Biased, {0, 2, 3}, FIntVector(2, 1, 2), 3);
	return Level;
}

FPuzzleLevel FPuzzleLevel::MakeShipwreck()
{
	FPuzzleLevel Level;
	Level.NumPhases = 4;
	Level.bSolidCore = true;
	Level.Bumps = {
		{{4, 3, 2}, 0}, {{4, 4, 4}, 0}, {.Cell = {3, 2, 0}, .Phase = 0, .bUrchin = true},
		{{1, 4, 0}, 1}, {{2, 0, 1}, 1}, {{2, 1, 0}, 1}, {.Cell = {0, 2, 3}, .Phase = 1, .bUrchin = true},
		{{2, 1, 4}, 2}, {{4, 2, 4}, 2}, {.Cell = {0, 2, 3}, .Phase = 2, .bUrchin = true},
		{{0, 2, 3}, 3}, {{4, 3, 0}, 3}, {.Cell = {2, 4, 1}, .Phase = 3, .bUrchin = true}, {{0, 2, 2}, 3, TEXT("Key")}
	};
	Level.Vents = {{{3, 0, 2}, 0}, {{3, 1, 0}, 0}, {{0, 3, 3}, 1}, {{2, 4, 3}, 1}, {{0, 3, 3}, 2}, {{2, 4, 3}, 2}, {{0, 2, 1}, 3}, {{1, 4, 1}, 3}};
	Level.AddPart(TEXT("Helm"), EPuzzleGravity::Normal, {2, 1, 0}, FIntVector(3, 2, 2), 0);
	Level.AddPart(TEXT("Anchor"), EPuzzleGravity::Biased, {2, 4, 0}, FIntVector(2, 2, 1), 1);
	Level.AddPart(TEXT("Barrel"), EPuzzleGravity::Normal, {0, 3, 2}, FIntVector(2, 1, 2), 1);
	Level.AddPart(TEXT("Bell"), EPuzzleGravity::Normal, {0, 0, 2}, FIntVector(2, 2, 3), 2);
	Level.AddPart(TEXT("Block"), EPuzzleGravity::Normal, {0, 1, 2}, {}, 2);
	Level.AddPart(TEXT("Key"), EPuzzleGravity::Biased, {4, 4, 4}, FIntVector(2, 3, 2), 3);
	Level.AddPart(TEXT("Chest"), EPuzzleGravity::Normal, {1, 4, 4}, FIntVector(1, 2, 2), 3);
	return Level;
}

FPuzzleLevel FPuzzleLevel::MakeSubmarine()
{
	FPuzzleLevel Level;
	Level.NumPhases = 4;
	Level.bSolidCore = true;
	Level.Bumps = {
		{{1, 0, 4}, 0}, {{3, 2, 4}, 0}, {{3, 4, 4}, 0}, {.Cell = {2, 1, 4}, .Phase = 0, .bHatch = true, .bSunk = true},
		{{2, 4, 1}, 1}, {{3, 4, 4}, 1}, {.Cell = {2, 0, 1}, .Phase = 1, .bHatch = true},
		{.Cell = {0, 1, 2}, .Phase = 2, .bHatch = true},
		{{1, 2, 0}, 3}, {{4, 3, 2}, 3}, {{4, 4, 1}, 3}, {.Cell = {4, 1, 2}, .Phase = 3, .bHatch = true, .bSunk = true}, {{2, 2, 0}, 3, TEXT("Drill")}
	};
	Level.Vents = {{{0, 3, 2}, 2}, {{4, 2, 3}, 3}};
	Level.AddPart(TEXT("Valve"), EPuzzleGravity::Normal, {3, 1, 4}, FIntVector(2, 2, 3), 0);
	Level.AddPart(TEXT("Torpedo"), EPuzzleGravity::Biased, {2, 0, 0}, FIntVector(2, 1, 2), 1);
	Level.AddPart(TEXT("Porthole"), EPuzzleGravity::Normal, {2, 3, 4}, FIntVector(2, 3, 2), 1);
	Level.AddPart(TEXT("Gauge"), EPuzzleGravity::Normal, {4, 0, 0}, FIntVector(1, 2, 2), 2);
	Level.AddPart(TEXT("BiasedBlock"), EPuzzleGravity::Biased, {2, 0, 1}, {}, 2);
	Level.AddPart(TEXT("Drill"), EPuzzleGravity::Biased, {2, 0, 2}, FIntVector(3, 2, 2), 3);
	Level.AddPart(TEXT("Propeller"), EPuzzleGravity::Normal, {0, 1, 0}, FIntVector(2, 2, 1), 3);
	return Level;
}

FPuzzleLevel FPuzzleLevel::MakeSeaTemple()
{
	FPuzzleLevel Level;
	Level.NumPhases = 4;
	Level.bSolidCore = true;
	Level.Bumps = {
		{{4, 2, 4}, 0}, {{4, 3, 2}, 0}, {.Cell = {3, 3, 0}, .Phase = 0, .bUrchin = true},
		{{2, 1, 0}, 1}, {{3, 2, 4}, 1}, {{4, 3, 0}, 1}, {.Cell = {2, 3, 4}, .Phase = 1, .RaisedBy = TEXT("Laurel")},
		{{4, 0, 2}, 2}, {.Cell = {1, 0, 2}, .Phase = 2, .bHatch = true},
		{{0, 2, 1}, 3}, {{2, 4, 1}, 3}, {{3, 3, 4}, 3}, {{4, 4, 2}, 3}, {.Cell = {4, 3, 1}, .Phase = 3, .bHatch = true, .bSunk = true}, {{2, 4, 2}, 3, TEXT("Trident")}
	};
	Level.Vents = {{{0, 3, 2}, 0}, {{2, 3, 0}, 0}, {{2, 1, 4}, 1}, {{3, 4, 2}, 2}, {{2, 4, 3}, 3}};
	Level.AddPart(TEXT("Amphora"), EPuzzleGravity::Normal, {2, 0, 0}, FIntVector(3, 2, 2), 0);
	Level.AddPart(TEXT("Laurel"), EPuzzleGravity::Biased, {2, 0, 0}, FIntVector(2, 2, 1), 1);
	Level.AddPart(TEXT("StoneFish"), EPuzzleGravity::Normal, {4, 1, 4}, FIntVector(2, 2, 3), 1);
	Level.AddPart(TEXT("Medal"), EPuzzleGravity::Normal, {3, 1, 0}, FIntVector(2, 1, 2), 2);
	Level.AddPart(TEXT("BiasedBlock"), EPuzzleGravity::Biased, {1, 0, 4}, {}, 2);
	Level.AddPart(TEXT("Trident"), EPuzzleGravity::Biased, {4, 4, 1}, FIntVector(1, 2, 2), 3);
	Level.AddPart(TEXT("Orb"), EPuzzleGravity::Normal, {4, 0, 4}, FIntVector(2, 3, 2), 3);
	return Level;
}

FPuzzleLevel FPuzzleLevel::MakeWhale()
{
	FPuzzleLevel Level;
	Level.GridSize = FIntVector(7, 5, 5);
	Level.NumPhases = 4;
	Level.bSolidCore = true;
	Level.Bumps = {
		{{1, 1, 4}, 0}, {{2, 0, 4}, 0}, {.Cell = {1, 2, 4}, .Phase = 0, .bHatch = true, .bSunk = true},
		{{1, 1, 4}, 1}, {{4, 1, 0}, 1}, {{6, 0, 0}, 1}, {.Cell = {2, 4, 1}, .Phase = 1, .bUrchin = true},
		{{0, 2, 0}, 2}, {.Cell = {0, 2, 3}, .Phase = 2, .bHatch = true},
		{{0, 0, 1}, 3}, {{1, 0, 2}, 3}, {{2, 4, 2}, 3}, {{3, 1, 4}, 3}, {.Cell = {2, 0, 3}, .Phase = 3, .bUrchin = true}, {.Cell = {6, 2, 1}, .Phase = 3, .bHatch = true, .bSunk = true}, {{6, 2, 2}, 3, TEXT("Calf")}
	};
	Level.Vents = {{{1, 3, 4}, 0}, {{3, 4, 1}, 1}, {{4, 4, 1}, 1}, {{1, 2, 0}, 2}, {{3, 0, 2}, 3}, {{6, 3, 3}, 3}};
	Level.AddPart(TEXT("Turtle"), EPuzzleGravity::Normal, {0, 3, 0}, FIntVector(2, 2, 3), 0);
	Level.AddPart(TEXT("Dolphin"), EPuzzleGravity::Biased, {4, 1, 4}, FIntVector(2, 3, 2), 1);
	Level.AddPart(TEXT("Puffer"), EPuzzleGravity::Normal, {5, 4, 4}, FIntVector(4, 2, 1), 1);
	Level.AddPart(TEXT("Ray"), EPuzzleGravity::Normal, {1, 3, 0}, FIntVector(1, 2, 2), 2);
	Level.AddPart(TEXT("BiasedBlock"), EPuzzleGravity::Biased, {0, 0, 4}, {}, 2);
	Level.AddPart(TEXT("Calf"), EPuzzleGravity::Normal, {0, 3, 0}, FIntVector(2, 1, 2), 3);
	Level.AddPart(TEXT("Narwhal"), EPuzzleGravity::Biased, {6, 2, 0}, FIntVector(5, 2, 2), 3);
	return Level;
}

FPuzzleLevel FPuzzleLevel::MakeRocket()
{
	FPuzzleLevel Level;
	Level.NumPhases = 5;
	Level.bSolidCore = true;
	Level.Bumps = {
		{{1, 2, 4}, 0}, {{1, 4, 3}, 0}, {{2, 0, 0}, 0}, {{2, 4, 3}, 0}, {{4, 3, 2}, 0},
		{{0, 3, 4}, 1}, {{2, 0, 3}, 1}, {{2, 4, 1}, 1}, {{3, 2, 4}, 1},
		{{0, 2, 3}, 2}, {{1, 0, 0}, 2}, {{2, 1, 0}, 2}, {{2, 3, 4}, 2}, {{4, 2, 3}, 2},
		{{2, 1, 0}, 3}, {{2, 2, 4}, 3},	// 머리의 구멍은 바깥이 막혀 있어 통로 안쪽에서만 끼울 수 있다.
		{{3, 2, 0}, 4}
	};
	Level.Tunnels = {{EPuzzleDir::PosZ, 0}, {EPuzzleDir::PosZ, 1}, {EPuzzleDir::PosZ, 2}, {EPuzzleDir::PosZ, 3}};
	Level.AddPart(TEXT("Antenna"), EPuzzleGravity::Biased, {0, 2, 0}, FIntVector(2, 3, 2), 0);
	Level.AddPart(TEXT("Window"), EPuzzleGravity::Normal, {4, 0, 0}, FIntVector(2, 1, 2), 1);
	Level.AddPart(TEXT("Booster"), EPuzzleGravity::Biased, {2, 2, 0}, FIntVector(1, 2, 2), 2);
	Level.AddPart(TEXT("Astronaut"), EPuzzleGravity::Normal, {2, 0, 3}, FIntVector(3, 2, 2), 2);
	Level.AddPart(TEXT("Nose"), EPuzzleGravity::Biased, {4, 0, 4}, FIntVector(2, 2, 3), 3);
	Level.AddPart(TEXT("Block"), EPuzzleGravity::Normal, {4, 3, 2}, {}, 3);
	Level.AddPart(TEXT("Engine"), EPuzzleGravity::Normal, {4, 4, 0}, FIntVector(2, 2, 1), 4);
	Level.AddPart(TEXT("BiasedBlock"), EPuzzleGravity::Biased, {4, 3, 4}, {}, 4);
	return Level;
}

FPuzzleLevel FPuzzleLevel::MakeSaucer()
{
	FPuzzleLevel Level;
	Level.NumPhases = 4;
	Level.bSolidCore = true;
	Level.Bumps = {
		{{0, 3, 0}, 0}, {{2, 1, 0}, 0}, {{2, 4, 1}, 0}, {{3, 2, 0}, 0},
		{{0, 1, 2}, 1}, {{0, 4, 3}, 1}, {{2, 0, 1}, 1}, {{2, 4, 0}, 1}, {{3, 2, 0}, 1}, {{4, 0, 2}, 1}, {{2, 2, 4}, 1, TEXT("Lever")},	// 레버를 끼우면 열리는 통로의 뚜껑
		{{0, 3, 0}, 2}, {{3, 2, 0}, 2}, {{3, 4, 3}, 2}, {{4, 1, 2}, 2},
		{{2, 2, 4}, 2}, {{2, 2, 0}, 2, TEXT("Alien")},	// 돔의 구멍은 바깥이 막혀 있고, 반대편 뚜껑은 외계인이 타야 열린다.
		{{1, 2, 0}, 3}, {{2, 1, 0}, 3}, {{2, 4, 0}, 3}
	};
	Level.Tunnels = {{EPuzzleDir::PosZ, 0}, {EPuzzleDir::PosZ, 1}, {EPuzzleDir::PosZ, 2}};
	Level.AddPart(TEXT("Antenna"), EPuzzleGravity::Biased, {4, 0, 0}, FIntVector(2, 3, 2), 0);
	Level.AddPart(TEXT("Lever"), EPuzzleGravity::Biased, {0, 0, 4}, FIntVector(1, 2, 2), 1);
	Level.AddPart(TEXT("Leg"), EPuzzleGravity::Biased, {0, 2, 2}, FIntVector(2, 1, 2), 1);
	Level.Parts.Last().WaitsFor = TEXT("Lever");
	Level.AddPart(TEXT("Alien"), EPuzzleGravity::Normal, {1, 1, 4}, FIntVector(3, 2, 2), 2);
	Level.AddPart(TEXT("Dome"), EPuzzleGravity::Normal, {2, 4, 0}, FIntVector(2, 2, 3), 2);
	Level.Parts.Last().WaitsFor = TEXT("Alien");
	Level.AddPart(TEXT("Lens"), EPuzzleGravity::Normal, {0, 0, 4}, FIntVector(2, 2, 1), 3);
	Level.AddPart(TEXT("BiasedBlock"), EPuzzleGravity::Biased, {3, 4, 0}, {}, 3);
	return Level;
}

FPuzzleLevel FPuzzleLevel::MakeRover()
{
	FPuzzleLevel Level;
	Level.NumPhases = 4;
	Level.bSolidCore = true;
	Level.Bumps = {
		{{0, 4, 0}, 0}, {{3, 0, 2}, 0},
		{{0, 0, 4}, 1}, {{2, 4, 1}, 1},
		{{1, 2, 0}, 2}, {{3, 2, 4}, 2}, {{4, 1, 0}, 2}, {{2, 2, 0}, 2, TEXT("Flag")},
		{{0, 2, 3}, 3}, {{4, 2, 0}, 3}, {{4, 2, 3}, 3}, {{0, 1, 0}, 3, NAME_None, TEXT("Dish")}
	};
	Level.Wormholes = {{{0, 3, 2}, {3, 1, 4}, 0}, {{0, 2, 3}, {2, 0, 3}, 1}, {{3, 0, 1}, {1, 2, 4}, 2}, {{4, 2, 1}, {1, 1, 0}, 3}};
	Level.AddPart(TEXT("Drill"), EPuzzleGravity::Biased, {3, 4, 0}, FIntVector(2, 1, 2), 0);
	Level.AddPart(TEXT("Wheel"), EPuzzleGravity::Normal, {1, 2, 4}, FIntVector(2, 3, 2), 1);
	Level.AddPart(TEXT("Flag"), EPuzzleGravity::Biased, {1, 0, 2}, FIntVector(2, 2, 3), 2);
	Level.AddPart(TEXT("Crystal"), EPuzzleGravity::Biased, {3, 4, 4}, FIntVector(2, 2, 1), 2);
	Level.Parts.Last().WaitsFor = TEXT("Flag");
	Level.AddPart(TEXT("Dish"), EPuzzleGravity::Normal, {1, 4, 3}, FIntVector(3, 2, 2), 3);
	Level.AddPart(TEXT("Headlight"), EPuzzleGravity::Normal, {0, 0, 2}, FIntVector(1, 2, 2), 3);
	Level.Parts.Last().WaitsFor = TEXT("Dish");
	return Level;
}

FPuzzleLevel FPuzzleLevel::MakeRobot()
{
	FPuzzleLevel Level;
	Level.NumPhases = 5;
	Level.bSolidCore = true;
	Level.Bumps = {
		{{0, 0, 0}, 0}, {{0, 4, 0}, 0}, {{2, 1, 4}, 0}, {{2, 4, 3}, 0},
		{{0, 2, 3}, 1}, {{2, 0, 0}, 1}, {{3, 2, 0}, 1}, {{4, 2, 1}, 1}, {{2, 2, 4}, 1, TEXT("Wrench")},
		{{0, 4, 2}, 2}, {{2, 2, 4}, 2}, {{2, 3, 0}, 2},
		{{0, 4, 4}, 3},
		{{0, 0, 2}, 4}
	};
	Level.Tunnels = {{EPuzzleDir::PosZ, 0}, {EPuzzleDir::PosZ, 1}, {EPuzzleDir::PosZ, 2}};
	Level.Wormholes = {{{0, 3, 1}, {2, 3, 4}, 0}, {{0, 1, 3}, {1, 2, 0}, 1}, {{4, 3, 3}, {2, 1, 4}, 2}, {{1, 0, 3}, {2, 1, 0}, 3}, {{1, 4, 1}, {1, 0, 2}, 4}};
	Level.AddPart(TEXT("Hand"), EPuzzleGravity::Normal, {3, 0, 0}, FIntVector(2, 3, 2), 0);
	Level.AddPart(TEXT("Wrench"), EPuzzleGravity::Biased, {0, 1, 1}, FIntVector(1, 2, 2), 1);
	Level.AddPart(TEXT("Antenna"), EPuzzleGravity::Biased, {0, 1, 0}, FIntVector(3, 2, 2), 1);
	Level.Parts.Last().WaitsFor = TEXT("Wrench");
	Level.AddPart(TEXT("Heart"), EPuzzleGravity::Normal, {1, 0, 0}, FIntVector(2, 2, 3), 2);
	Level.AddPart(TEXT("Key"), EPuzzleGravity::Biased, {0, 2, 0}, FIntVector(2, 2, 1), 3);
	Level.AddPart(TEXT("Block"), EPuzzleGravity::Normal, {0, 4, 3}, {}, 3);
	Level.AddPart(TEXT("Eye"), EPuzzleGravity::Normal, {2, 0, 0}, FIntVector(2, 1, 2), 4);
	Level.AddPart(TEXT("BiasedBlock"), EPuzzleGravity::Biased, {4, 2, 4}, {}, 4);
	return Level;
}

FPuzzleLevel FPuzzleLevel::MakeStation()
{
	FPuzzleLevel Level;
	Level.NumPhases = 4;
	Level.bSolidCore = true;
	Level.Bumps = {
		{{0, 2, 0}, 0}, {{1, 2, 0}, 0}, {{4, 2, 1}, 0},
		{{2, 0, 1}, 1}, {{3, 2, 0}, 1}, {{4, 4, 2}, 1}, {{0, 2, 1}, 1, NAME_None, TEXT("Sprout")},
		{{1, 2, 4}, 2}, {{2, 0, 2}, 2}, {{2, 2, 0}, 2}, {{3, 4, 2}, 2}, {{4, 1, 4}, 2}, {{2, 2, 4}, 2, TEXT("Arm")},
		{{4, 4, 4}, 3}
	};
	Level.Tunnels = {{EPuzzleDir::PosZ, 0}, {EPuzzleDir::PosZ, 1}, {EPuzzleDir::PosZ, 2}};
	Level.Wormholes = {{{3, 2, 0}, {4, 1, 2}, 0}, {{1, 2, 0}, {3, 0, 3}, 1}, {{1, 0, 2}, {1, 3, 4}, 2}, {{2, 4, 3}, {1, 2, 4}, 3}};
	Level.AddPart(TEXT("Panel"), EPuzzleGravity::Biased, {0, 1, 0}, FIntVector(3, 2, 2), 0);
	Level.AddPart(TEXT("Sprout"), EPuzzleGravity::Normal, {2, 3, 4}, FIntVector(2, 1, 2), 1);
	Level.AddPart(TEXT("Porthole"), EPuzzleGravity::Normal, {1, 4, 0}, FIntVector(1, 2, 2), 1);
	Level.Parts.Last().WaitsFor = TEXT("Sprout");
	Level.AddPart(TEXT("Arm"), EPuzzleGravity::Biased, {0, 1, 0}, FIntVector(2, 3, 2), 2);
	Level.AddPart(TEXT("Shuttle"), EPuzzleGravity::Biased, {0, 0, 0}, FIntVector(2, 2, 1), 2);
	Level.Parts.Last().WaitsFor = TEXT("Arm");
	Level.AddPart(TEXT("Dock"), EPuzzleGravity::Normal, {4, 4, 3}, FIntVector(2, 2, 3), 3);
	Level.AddPart(TEXT("BiasedBlock"), EPuzzleGravity::Biased, {4, 3, 0}, {}, 3);
	return Level;
}

FPuzzleLevel FPuzzleLevel::MakeWormhole()
{
	FPuzzleLevel Level;
	Level.NumPhases = 4;
	Level.bSolidCore = true;
	Level.Bumps = {
		{{1, 0, 3}, 0}, {{2, 0, 1}, 0}, {{2, 1, 4}, 0}, {{2, 4, 1}, 0}, {{3, 2, 0}, 0}, {{4, 4, 2}, 0}, {{2, 2, 0}, 0, TEXT("Ring")},
		{{0, 2, 1}, 1}, {{3, 2, 4}, 1}, {{4, 0, 1}, 1}, {{4, 2, 3}, 1, NAME_None, TEXT("Helmet")},
		{{0, 2, 4}, 2}, {{2, 2, 0}, 2}
	};
	Level.Tunnels = {{EPuzzleDir::PosZ, 0}, {EPuzzleDir::PosZ, 1}, {EPuzzleDir::PosZ, 2}};
	Level.Wormholes = {{{3, 3, 0}, {3, 2, 4}, 0}, {{3, 0, 2}, {0, 2, 3}, 1}, {{1, 2, 4}, {0, 3, 2}, 2}, {{3, 2, 4}, {0, 1, 3}, 3}};
	Level.AddPart(TEXT("Ring"), EPuzzleGravity::Biased, {2, 0, 2}, FIntVector(2, 1, 2), 0);
	Level.AddPart(TEXT("Crystal"), EPuzzleGravity::Biased, {3, 3, 4}, FIntVector(2, 3, 2), 0);
	Level.Parts.Last().WaitsFor = TEXT("Ring");
	Level.AddPart(TEXT("Helmet"), EPuzzleGravity::Normal, {4, 1, 1}, FIntVector(1, 2, 2), 1);
	Level.AddPart(TEXT("Sphere"), EPuzzleGravity::Normal, {4, 1, 0}, FIntVector(3, 2, 2), 1);
	Level.Parts.Last().WaitsFor = TEXT("Helmet");
	Level.AddPart(TEXT("Needle"), EPuzzleGravity::Biased, {3, 0, 3}, FIntVector(2, 2, 1), 2);
	Level.AddPart(TEXT("Block"), EPuzzleGravity::Normal, {0, 4, 2}, {}, 2);
	Level.AddPart(TEXT("Lens"), EPuzzleGravity::Normal, {3, 4, 0}, FIntVector(2, 2, 3), 3);
	Level.AddPart(TEXT("BiasedBlock"), EPuzzleGravity::Biased, {4, 0, 0}, {}, 3);
	return Level;
}

FPuzzleLevel FPuzzleLevel::MakeCupcake()
{
	FPuzzleLevel Level;
	Level.NumPhases = 4;
	Level.bSolidCore = true;
	Level.Bumps = {
		{{0, 3, 2}, 0}, {{0, 4, 0}, 0},
		{{0, 4, 4}, 1}, {{1, 0, 2}, 1},
		{{0, 1, 3}, 2}, {{1, 2, 0}, 2}, {{3, 1, 0}, 2}, {{3, 2, 4}, 2}, {{4, 2, 4}, 2},
		{{1, 4, 2}, 3}, {{4, 2, 0}, 3}, {{4, 2, 1}, 3}, {{2, 4, 2}, 3, TEXT("Cherry")}
	};
	Level.Caramels = {{{1, 0, 2}, 0}, {{4, 3, 2}, 1}, {{3, 3, 4}, 2}, {{4, 1, 2}, 3}};
	Level.AddPart(TEXT("Flower"), EPuzzleGravity::Normal, {0, 0, 0}, FIntVector(1, 2, 2), 0);
	Level.AddPart(TEXT("Nozzle"), EPuzzleGravity::Biased, {4, 4, 0}, FIntVector(2, 1, 2), 1);
	Level.AddPart(TEXT("Sprinkle"), EPuzzleGravity::Normal, {0, 2, 3}, FIntVector(2, 2, 3), 2);
	Level.AddPart(TEXT("Strawberry"), EPuzzleGravity::Biased, {4, 4, 0}, FIntVector(2, 2, 1), 2);
	Level.AddPart(TEXT("Cherry"), EPuzzleGravity::Normal, {4, 4, 0}, FIntVector(3, 2, 2), 3);
	Level.AddPart(TEXT("Candle"), EPuzzleGravity::Biased, {2, 0, 4}, FIntVector(2, 3, 2), 3);
	Level.Parts.Last().WaitsFor = TEXT("Cherry");
	return Level;
}

FPuzzleLevel FPuzzleLevel::MakeGumball()
{
	FPuzzleLevel Level;
	Level.NumPhases = 4;
	Level.bSolidCore = true;
	Level.Bumps = {
		{{0, 0, 2}, 0}, {{0, 1, 4}, 0}, {{0, 3, 4}, 0}, {{1, 2, 4}, 0},
		{{1, 4, 2}, 1}, {{2, 4, 0}, 1}, {{2, 4, 3}, 1},
		{{0, 0, 0}, 2}, {{0, 2, 1}, 2}, {{1, 4, 4}, 2}, {{4, 2, 1}, 2}, {{4, 3, 2}, 2},
		{{1, 2, 0}, 3}, {{2, 0, 1}, 3}, {{2, 1, 0}, 3}, {{4, 2, 0}, 3}, {{2, 0, 2}, 3, TEXT("Dial")}
	};
	Level.Jellies = {{{0, 2, 3}, EPuzzleDir::PosZ, 0}, {{2, 4, 1}, EPuzzleDir::PosZ, 1}, {{4, 1, 2}, EPuzzleDir::PosY, 2}, {{3, 2, 0}, EPuzzleDir::NegX, 3}};
	Level.AddPart(TEXT("Candy"), EPuzzleGravity::Biased, {0, 3, 0}, FIntVector(2, 2, 3), 0);
	Level.AddPart(TEXT("Ball"), EPuzzleGravity::Normal, {1, 4, 3}, FIntVector(2, 3, 2), 1);
	Level.AddPart(TEXT("Coin"), EPuzzleGravity::Normal, {4, 0, 4}, FIntVector(3, 2, 2), 2);
	Level.AddPart(TEXT("Key"), EPuzzleGravity::Biased, {3, 4, 0}, FIntVector(1, 2, 2), 2);
	Level.AddPart(TEXT("Dial"), EPuzzleGravity::Normal, {4, 1, 2}, FIntVector(2, 2, 1), 3);
	Level.AddPart(TEXT("Lolly"), EPuzzleGravity::Biased, {4, 4, 4}, FIntVector(2, 1, 2), 3);
	Level.Parts.Last().WaitsFor = TEXT("Dial");
	return Level;
}

FPuzzleLevel FPuzzleLevel::MakeChocolate()
{
	FPuzzleLevel Level;
	Level.NumPhases = 5;
	Level.bSolidCore = true;
	Level.Bumps = {
		{{0, 4, 4}, 0}, {{4, 1, 2}, 0}, {{4, 2, 3}, 0},
		{{1, 0, 2}, 1}, {{2, 0, 3}, 1}, {{4, 0, 2}, 1},
		{{2, 3, 4}, 2}, {{3, 4, 2}, 2}, {{4, 4, 2}, 2}, {{2, 2, 4}, 2, TEXT("Heart")},
		{{0, 2, 1}, 3}, {{0, 2, 3}, 3},
		{{1, 1, 4}, 4}, {{1, 2, 0}, 4}, {{2, 3, 0}, 4}, {{4, 0, 2}, 4}
	};
	Level.Caramels = {{{0, 2, 3}, 0}, {{3, 0, 2}, 1}, {{2, 0, 3}, 2}, {{0, 1, 2}, 3}, {{1, 0, 1}, 4}};
	Level.AddPart(TEXT("Hazelnut"), EPuzzleGravity::Normal, {4, 1, 3}, FIntVector(3, 2, 2), 0);
	Level.AddPart(TEXT("Almond"), EPuzzleGravity::Biased, {0, 1, 0}, FIntVector(2, 1, 2), 1);
	Level.AddPart(TEXT("Heart"), EPuzzleGravity::Normal, {0, 1, 0}, FIntVector(2, 3, 2), 2);
	Level.AddPart(TEXT("Cone"), EPuzzleGravity::Biased, {3, 0, 3}, FIntVector(2, 2, 3), 2);
	Level.Parts.Last().WaitsFor = TEXT("Heart");
	Level.AddPart(TEXT("Truffle"), EPuzzleGravity::Normal, {1, 0, 1}, FIntVector(1, 2, 2), 3);
	Level.AddPart(TEXT("BiasedBlock"), EPuzzleGravity::Biased, {1, 4, 0}, {}, 3);
	Level.AddPart(TEXT("Ribbon"), EPuzzleGravity::Biased, {4, 4, 1}, FIntVector(2, 2, 1), 4);
	return Level;
}

FPuzzleLevel FPuzzleLevel::MakeIcecream()
{
	FPuzzleLevel Level;
	Level.NumPhases = 4;
	Level.bSolidCore = true;
	Level.Bumps = {
		{{0, 2, 2}, 0}, {{4, 0, 2}, 0}, {{4, 1, 2}, 0}, {{4, 2, 3}, 0},
		{{2, 0, 1}, 1}, {{3, 4, 2}, 1}, {{4, 0, 4}, 1},
		{{1, 2, 4}, 2}, {{2, 1, 4}, 2}, {{4, 2, 4}, 2},
		{{0, 0, 0}, 3}, {{0, 2, 1}, 3}, {{1, 2, 0}, 3}, {{2, 3, 0}, 3}, {{2, 2, 0}, 3, TEXT("Bell")}
	};
	Level.Jellies = {{{4, 2, 1}, EPuzzleDir::PosZ, 0}, {{1, 4, 2}, EPuzzleDir::PosX, 1}, {{3, 2, 4}, EPuzzleDir::NegX, 2}, {{2, 1, 0}, EPuzzleDir::PosY, 3}};
	Level.AddPart(TEXT("Wheel"), EPuzzleGravity::Normal, {0, 2, 3}, FIntVector(3, 2, 2), 0);
	Level.AddPart(TEXT("Scoop"), EPuzzleGravity::Normal, {0, 4, 1}, FIntVector(2, 1, 2), 1);
	Level.AddPart(TEXT("Cone"), EPuzzleGravity::Biased, {2, 0, 0}, FIntVector(2, 3, 2), 1);
	Level.AddPart(TEXT("Popsicle"), EPuzzleGravity::Biased, {1, 4, 3}, FIntVector(2, 2, 3), 2);
	Level.AddPart(TEXT("Bell"), EPuzzleGravity::Normal, {1, 4, 2}, FIntVector(1, 2, 2), 3);
	Level.AddPart(TEXT("Parasol"), EPuzzleGravity::Biased, {4, 2, 0}, FIntVector(2, 2, 1), 3);
	Level.Parts.Last().WaitsFor = TEXT("Bell");
	return Level;
}

FPuzzleLevel FPuzzleLevel::MakeFountain()
{
	FPuzzleLevel Level;
	Level.NumPhases = 5;
	Level.bSolidCore = true;
	Level.Bumps = {
		{{0, 1, 2}, 0}, {{0, 2, 1}, 0}, {{0, 2, 3}, 0}, {{2, 0, 1}, 0}, {{4, 0, 0}, 0}, {{4, 0, 3}, 0}, {{4, 2, 2}, 0},
		{{0, 4, 1}, 1}, {{3, 0, 2}, 1}, {{3, 2, 4}, 1},
		{{0, 0, 2}, 2}, {{4, 2, 3}, 2}, {{4, 3, 2}, 2}, {{4, 2, 2}, 2, TEXT("Banana")},
		{{0, 0, 4}, 3}, {{0, 3, 4}, 3}, {{3, 4, 2}, 3},
		{{1, 2, 0}, 4}, {{4, 2, 0}, 4}
	};
	Level.Caramels = {{{4, 1, 2}, 0}, {{1, 2, 0}, 1}, {{4, 1, 2}, 2}, {{4, 1, 2}, 3}};
	Level.Jellies = {{{0, 3, 2}, EPuzzleDir::NegY, 0}, {{2, 4, 1}, EPuzzleDir::NegX, 1}, {{0, 1, 3}, EPuzzleDir::PosZ, 3}, {{3, 2, 0}, EPuzzleDir::NegX, 4}};
	Level.AddPart(TEXT("Skewer"), EPuzzleGravity::Biased, {1, 0, 0}, FIntVector(1, 2, 2), 0);
	Level.AddPart(TEXT("Marshmallow"), EPuzzleGravity::Normal, {2, 0, 0}, FIntVector(2, 2, 3), 1);
	Level.AddPart(TEXT("Banana"), EPuzzleGravity::Normal, {1, 1, 0}, FIntVector(2, 1, 2), 2);
	Level.AddPart(TEXT("Whisk"), EPuzzleGravity::Biased, {4, 1, 0}, FIntVector(3, 2, 2), 2);
	Level.Parts.Last().WaitsFor = TEXT("Banana");
	Level.AddPart(TEXT("Drop"), EPuzzleGravity::Biased, {0, 4, 3}, FIntVector(2, 3, 2), 3);
	Level.AddPart(TEXT("Pearl"), EPuzzleGravity::Normal, {4, 4, 3}, FIntVector(2, 2, 1), 4);
	Level.AddPart(TEXT("BiasedBlock"), EPuzzleGravity::Biased, {2, 4, 3}, {}, 4);
	return Level;
}

FPuzzleLevel FPuzzleLevel::MakeHouse()
{
	FPuzzleLevel Level;
	Level.NumPhases = 4;
	Level.bSolidCore = true;
	Level.Bumps = {
		{{0, 2, 2}, 0}, {{1, 0, 3}, 0}, {{3, 0, 3}, 0}, {{3, 2, 0}, 0}, {{4, 1, 2}, 0}, {{4, 2, 3}, 0}, {{4, 4, 4}, 0},
		{{0, 3, 1}, 1}, {{1, 2, 0}, 1}, {{2, 3, 0}, 1}, {{4, 1, 4}, 1}, {{4, 2, 4}, 1},
		{{2, 4, 1}, 2}, {{4, 0, 2}, 2}, {{2, 4, 2}, 2, TEXT("Window")},
		{{0, 1, 2}, 3}, {{0, 2, 1}, 3}, {{0, 3, 2}, 3}, {{2, 1, 4}, 3}, {{2, 3, 4}, 3}, {{3, 2, 4}, 3}, {{3, 4, 4}, 3}, {{4, 2, 0}, 3}, {{0, 2, 2}, 3, TEXT("HeartCookie")}
	};
	Level.Caramels = {{{1, 3, 0}, 0}, {{3, 1, 4}, 1}, {{2, 0, 1}, 2}};
	Level.Jellies = {{{4, 2, 1}, EPuzzleDir::PosZ, 0}, {{2, 1, 0}, EPuzzleDir::PosY, 1}, {{0, 2, 3}, EPuzzleDir::NegZ, 3}};
	Level.AddPart(TEXT("Gumdrop"), EPuzzleGravity::Normal, {4, 3, 0}, FIntVector(3, 2, 2), 0);
	Level.AddPart(TEXT("Cane"), EPuzzleGravity::Biased, {3, 0, 0}, FIntVector(2, 2, 1), 1);
	Level.AddPart(TEXT("Window"), EPuzzleGravity::Normal, {0, 0, 1}, FIntVector(2, 1, 2), 2);
	Level.AddPart(TEXT("Icicle"), EPuzzleGravity::Biased, {4, 0, 1}, FIntVector(2, 3, 2), 2);
	Level.Parts.Last().WaitsFor = TEXT("Window");
	Level.AddPart(TEXT("HeartCookie"), EPuzzleGravity::Normal, {4, 4, 2}, FIntVector(2, 2, 3), 3);
	Level.AddPart(TEXT("Star"), EPuzzleGravity::Biased, {0, 0, 4}, FIntVector(1, 2, 2), 3);
	Level.Parts.Last().WaitsFor = TEXT("HeartCookie");
	return Level;
}
