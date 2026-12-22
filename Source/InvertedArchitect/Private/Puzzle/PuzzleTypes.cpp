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

	auto AddPart = [&Level](const TCHAR* Id, EPuzzleGravity Gravity, FIntVector Start, TOptional<FIntVector> Slot, int32 Phase)
	{
		FPuzzlePart& Part = Level.Parts.AddDefaulted_GetRef();
		Part.Id = Id;
		Part.Gravity = Gravity;
		Part.Start = Start;
		Part.Slot = Slot;
		Part.Phase = Phase;
	};
	AddPart(TEXT("Ball"), EPuzzleGravity::Normal, {4, 2, 2}, FIntVector(3, 2, 2), 0);
	AddPart(TEXT("Roller"), EPuzzleGravity::Normal, {3, 0, 0}, FIntVector(2, 1, 2), 1);
	AddPart(TEXT("Pin"), EPuzzleGravity::Biased, {2, 3, 4}, FIntVector(2, 2, 3), 2);
	AddPart(TEXT("Gear"), EPuzzleGravity::Normal, {0, 0, 2}, FIntVector(1, 2, 2), 3);
	AddPart(TEXT("Weight"), EPuzzleGravity::Biased, {2, 2, 0}, FIntVector(2, 2, 1), 3);
	AddPart(TEXT("Core"), EPuzzleGravity::Biased, {4, 4, 4}, FIntVector(2, 3, 2), 4);
	AddPart(TEXT("Block"), EPuzzleGravity::Normal, {1, 4, 1}, {}, 4);
	return Level;
}
