#include "Game/CubeBody.h"

namespace
{
	const FCubeBody& GetSea(ESeaStyle Style)
	{
		const FPuzzleFinish Wet{0.f, 0.42f, 0.03f};
		const FPuzzleFinish Iron{0.85f, 0.5f, 0.02f};
		const FPuzzleFinish Gold{1.f, 0.3f, 0.04f};
		static const TMap<ESeaStyle, FCubeBody> Bodies = {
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

	const FCubeBody& GetAlien(EAlienStyle Style)
	{
		using enum ECubeTrim;
		const FPuzzleFinish Paint{0.3f, 0.36f, 0.03f};
		const FPuzzleFinish Steel{0.85f, 0.32f, 0.03f};
		const FPuzzleFinish Light{0.f, 0.3f, 1.1f};
		const FLinearColor Dusk(0.075f, 0.06f, 0.2f);	// 밝은 몸통 위에서 도드라지는 남보라
		static const TMap<EAlienStyle, FCubeBody> Bodies = {
			{EAlienStyle::Rocket, {TEXT("SM_Rocket_Core"), TEXT("SM_Rocket_Block"), TEXT("M_Metal"), {0.6f, 0.4f, 0.03f}, Dusk, false, false, false,
				{{TEXT("SM_Rocket_Frame"), {0.62f, 0.1f, 0.14f}, Paint}, {TEXT("SM_Rocket_FaceSteel"), {0.2f, 0.19f, 0.28f}, Steel, Faces}, {TEXT("SM_Rocket_FaceGlow"), {1.f, 0.46f, 0.26f}, Light, Lights}}}},
			{EAlienStyle::Saucer, {TEXT("SM_Saucer_Core"), TEXT("SM_Saucer_Block"), TEXT("M_Nacre"), {0.5f, 0.2f, 0.03f}, Dusk, false, false, false,
				{{TEXT("SM_Saucer_FaceChrome"), {0.75f, 0.75f, 0.85f}, {1.f, 0.14f, 0.02f}, Faces}, {TEXT("SM_Saucer_FaceGlow"), {0.72f, 0.8f, 1.f}, Light, Lights}}}},
			{EAlienStyle::Rover, {TEXT("SM_Rover_Core"), TEXT("SM_Rover_Block"), TEXT("M_Metal"), {0.5f, 0.4f, 0.03f}, {0.27f, 0.1f, 0.08f}, false, false, false,
				{{TEXT("SM_Rover_FaceOrange"), {0.8f, 0.28f, 0.035f}, Paint, Faces}, {TEXT("SM_Rover_FaceDark"), {0.035f, 0.03f, 0.05f}, {0.f, 0.7f, 0.02f}, Faces}, {TEXT("SM_Rover_FaceSteel"), {0.28f, 0.27f, 0.34f}, Steel, Faces},
					{TEXT("SM_Rover_FaceGlow"), {1.f, 0.24f, 0.62f}, Light, Lights}}, TEXT("M_Stone")}},
			{EAlienStyle::Robot, {TEXT("SM_Robot_Core"), TEXT("SM_Robot_Block"), TEXT("M_Metal"), {0.4f, 0.4f, 0.03f}, Dusk, false, false, false,
				{{TEXT("SM_Robot_Frame"), {0.62f, 0.52f, 0.7f}, Steel}, {TEXT("SM_Robot_FacePlate"), {0.08f, 0.055f, 0.12f}, Paint, Faces}, {TEXT("SM_Robot_FaceCoral"), {0.8f, 0.17f, 0.13f}, Paint, Faces},
					{TEXT("SM_Robot_FaceGlow"), {1.f, 0.76f, 0.42f}, Light, Lights}}}},
			{EAlienStyle::Station, {TEXT("SM_Station_Core"), TEXT("SM_Station_Block"), TEXT("M_Metal"), {0.35f, 0.4f, 0.03f}, Dusk, false, false, false,
				{{TEXT("SM_Station_Frame"), {0.34f, 0.38f, 0.5f}, Steel}, {TEXT("SM_Station_FaceSteel"), {0.28f, 0.31f, 0.4f}, Steel, Faces}, {TEXT("SM_Station_FaceSolar"), {0.012f, 0.04f, 0.19f}, {0.6f, 0.18f, 0.04f}, Faces},
					{TEXT("SM_Station_FaceGlow"), {1.f, 0.7f, 0.38f}, Light, Lights}}}},
			{EAlienStyle::Wormhole, {TEXT("SM_Wormhole_Core"), TEXT("SM_Wormhole_Block"), TEXT("M_Cosmos"), {0.2f, 0.25f, 0.03f}, {0.25f, 0.2f, 0.46f}, false, false, false,
				{{TEXT("SM_Wormhole_Frame"), {0.8f, 0.45f, 0.1f}, {0.95f, 0.28f, 0.06f}}, {TEXT("SM_Wormhole_FaceGold"), {0.8f, 0.45f, 0.1f}, {0.95f, 0.28f, 0.06f}, Faces}, {TEXT("SM_Wormhole_FaceGlow"), {0.86f, 0.9f, 1.f}, Light, Lights}},
				TEXT("M_Metal")}}
		};
		return Bodies[Style];
	}

	/** 모든 모습의 몸통 */
	TArray<const FCubeBody*> GetAll()
	{
		TArray<const FCubeBody*> Bodies;
		for (const ESeaStyle Style : AllSeaStyles)
		{
			Bodies.Add(&GetSea(Style));
		}
		for (const EAlienStyle Style : AllAlienStyles)
		{
			Bodies.Add(&GetAlien(Style));
		}
		return Bodies;
	}
}

const FCubeBody* CubeBody::Find(const FPuzzleCube& Cube)
{
	return Cube.Theme == EPuzzleTheme::Sea ? &GetSea(Cube.Sea) : Cube.Theme == EPuzzleTheme::Space ? &GetAlien(Cube.Alien) : nullptr;
}

FLinearColor CubeBody::GetColor(const FPuzzleCube& Cube, const FIntVector& Cell)
{
	if (Cube.Theme != EPuzzleTheme::Sea)
	{
		return Cube.Color;
	}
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

FQuat CubeBody::GetFacing(const FPuzzleCube& Cube, const FIntVector& Cell)
{
	if (const FCubeBody* Body = Find(Cube); !Body || !Body->bTurnsBlocks)
	{
		return FQuat::Identity;
	}
	const FRotator Turns[] = {FRotator::ZeroRotator, FRotator(0, 90, 0), FRotator(90, 0, 0)};
	return Turns[(Cell.X + Cell.Y * 2 + Cell.Z) % 3].Quaternion();
}

TArray<const TCHAR*> CubeBody::GetMeshNames()
{
	TArray<const TCHAR*> Names;
	for (const FCubeBody* Body : GetAll())
	{
		Names.AddUnique(Body->CoreMesh);
		Names.AddUnique(Body->BlockMesh);
		for (const FCubeTrim& Trim : Body->Trims)
		{
			Names.AddUnique(Trim.Mesh);
		}
	}
	return Names;
}

TArray<const TCHAR*> CubeBody::GetMaterialNames()
{
	TArray<const TCHAR*> Names;
	for (const FCubeBody* Body : GetAll())
	{
		Names.AddUnique(Body->Material);
		if (Body->BlockMaterial)
		{
			Names.AddUnique(Body->BlockMaterial);
		}
	}
	return Names;
}
