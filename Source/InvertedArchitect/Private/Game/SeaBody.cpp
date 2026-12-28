#include "Game/SeaBody.h"

const FSeaBody& SeaBody::Get(ESeaStyle Style)
{
	const FPuzzleFinish Wet{0.f, 0.42f, 0.03f};
	const FPuzzleFinish Iron{0.85f, 0.5f, 0.02f};
	const FPuzzleFinish Gold{1.f, 0.3f, 0.04f};
	static const TMap<ESeaStyle, FSeaBody> Bodies = {
		{ESeaStyle::Reef, {TEXT("SM_CoreBlock"), TEXT("SM_Block"), TEXT("M_SeaStone"), Wet, {0.14f, 0.185f, 0.175f}}},
		{ESeaStyle::Pearl, {TEXT("SM_CoreBlock"), TEXT("SM_Block"), TEXT("M_SeaStone"), Wet, {0.4f, 0.3f, 0.18f}, true}},
		{ESeaStyle::Wreck, {TEXT("SM_Wreck_Core"), TEXT("SM_Wreck_Crate"), TEXT("M_Case"), {0.f, 0.7f, 0.f}, {0.16f, 0.075f, 0.033f}, false, true,
			false,
			{{TEXT("SM_Wreck_Irons"), {0.13f, 0.1f, 0.09f}, Iron}}}},
		{ESeaStyle::Submarine, {TEXT("SM_Sub_Core"), TEXT("SM_Sub_Plate"), TEXT("M_Metal"), {0.75f, 0.42f, 0.03f}, {0.42f, 0.24f, 0.09f}}},
		{ESeaStyle::Temple, {TEXT("SM_Temple_Core"), TEXT("SM_Temple_Block"), TEXT("M_SeaStone"), {0.f, 0.3f, 0.02f}, {0.035f, 0.23f, 0.22f}, false, false, true,
			{{TEXT("SM_Temple_Gold"), {0.8f, 0.42f, 0.07f}, Gold}}}},
		{ESeaStyle::Whale, {TEXT("SM_CoreBlock"), TEXT("SM_Block"), TEXT("M_SeaStone"), Wet, {0.12f, 0.2f, 0.33f}}}
	};
	return Bodies[Style];
}

FLinearColor SeaBody::GetColor(const FPuzzleCube& Cube, const FIntVector& Cell)
{
	if (Cube.Sea == ESeaStyle::Wreck)
	{
		// 널빤지는 칸마다 조금씩 다르게 바랬다.
		constexpr float Tones[] = {1.f, 1.22f, 0.8f};
		return Cube.Color * Tones[(Cell.X * 5 + Cell.Y * 3 + Cell.Z * 7) % 3];
	}
	const FIntVector Size = Cube.Level.GridSize;
	const bool bCorner = (Cell.X == 1 || Cell.X == Size.X - 2) && (Cell.Y == 1 || Cell.Y == Size.Y - 2) && (Cell.Z == 1 || Cell.Z == Size.Z - 2);
	return Cube.Sea == ESeaStyle::Submarine && bCorner ? FLinearColor(0.4f, 0.2f, 0.06f) : Cube.Color;
}

FQuat SeaBody::GetFacing(ESeaStyle Style, const FIntVector& Cell)
{
	if (!Get(Style).bTurnsBlocks)
	{
		return FQuat::Identity;
	}
	const FRotator Turns[] = {FRotator::ZeroRotator, FRotator(0, 90, 0), FRotator(90, 0, 0)};
	return Turns[(Cell.X + Cell.Y * 2 + Cell.Z) % 3].Quaternion();
}

TArray<const TCHAR*> SeaBody::GetMeshNames()
{
	TArray<const TCHAR*> Names;
	for (const ESeaStyle Style : AllSeaStyles)
	{
		Names.AddUnique(Get(Style).CoreMesh);
		Names.AddUnique(Get(Style).BlockMesh);
		for (const FSeaTrim& Trim : Get(Style).Trims)
		{
			Names.AddUnique(Trim.Mesh);
		}
	}
	return Names;
}

TArray<const TCHAR*> SeaBody::GetMaterialNames()
{
	TArray<const TCHAR*> Names;
	for (const ESeaStyle Style : AllSeaStyles)
	{
		Names.AddUnique(Get(Style).Material);
	}
	return Names;
}
