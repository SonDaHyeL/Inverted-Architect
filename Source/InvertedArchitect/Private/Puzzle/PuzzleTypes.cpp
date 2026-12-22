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
	Level.NumPhases = 3;
	Level.BiasUnlockPhase = 1;
	Level.bSolidCore = true;
	Level.Walls = {{3, 0, 2}, {2, 3, 4}, {1, 2, 0}, {0, 1, 2}, {0, 0, 1}, {2, 4, 4}};

	auto AddPart = [&Level](const TCHAR* Id, EPuzzleGravity Gravity, FIntVector Start, TOptional<FIntVector> Slot, int32 Phase)
	{
		FPuzzlePart& Part = Level.Parts.AddDefaulted_GetRef();
		Part.Id = Id;
		Part.Gravity = Gravity;
		Part.Start = Start;
		Part.Slot = Slot;
		Part.Phase = Phase;
	};
	AddPart(TEXT("Ball"), EPuzzleGravity::Normal, {0, 0, 4}, FIntVector(2, 1, 2), 0);
	AddPart(TEXT("Gear"), EPuzzleGravity::Normal, {2, 1, 4}, FIntVector(2, 2, 3), 1);
	AddPart(TEXT("Weight"), EPuzzleGravity::Biased, {3, 2, 0}, FIntVector(2, 2, 1), 1);
	AddPart(TEXT("Core"), EPuzzleGravity::Biased, {4, 1, 0}, FIntVector(1, 2, 2), 2);
	AddPart(TEXT("Block"), EPuzzleGravity::Normal, {4, 1, 4}, {}, 2);
	return Level;
}
