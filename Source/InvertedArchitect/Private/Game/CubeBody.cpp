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

	const FCubeBody& GetCandy(ECandyStyle Style)
	{
		using enum ECubeTrim;
		const FPuzzleFinish Icing{0.f, 0.24f, 0.05f};
		const FPuzzleFinish Cream{0.f, 0.5f, 0.05f};
		const FPuzzleFinish Glossy{0.f, 0.14f, 0.05f};
		const FPuzzleFinish Gold{0.95f, 0.28f, 0.05f};
		const FPuzzleFinish Lamp{0.f, 0.3f, 1.4f};
		static const TMap<ECandyStyle, FCubeBody> Bodies = {
			// 반죽이 노릇하게 구워지며 꽃, 분홍 크림, 사탕 구슬, 작은 딸기, 생크림, 촛불이 차례로 더해진다.
			{ECandyStyle::Cupcake, {TEXT("SM_Cupcake_Core"), TEXT("SM_Cupcake_Block"), TEXT("M_Sponge"), {0.f, 0.8f, 0.03f}, {0.85f, 0.32f, 0.42f}, false, false, false,
				{{TEXT("SM_Cupcake_Petals"), {0.85f, 0.8f, 0.72f}, Cream, Corners, TEXT("Flower")}, {TEXT("SM_Cupcake_Pollen"), {0.95f, 0.5f, 0.05f}, Cream, Corners, TEXT("Flower")},
					{TEXT("SM_Cupcake_Icing"), {0.85f, 0.25f, 0.36f}, Icing, Whole, TEXT("Nozzle"), true},
					{TEXT("SM_Cupcake_Pearl"), {1.f, 1.f, 1.f}, Icing, Corners, TEXT("Sprinkle"), false, {{0.1f, 0.45f, 0.8f}, {0.9f, 0.5f, 0.04f}, {0.8f, 0.1f, 0.2f}, {0.2f, 0.65f, 0.35f}}},
					{TEXT("SM_Cupcake_Puff"), {0.92f, 0.62f, 0.64f}, Cream, Faces, TEXT("Strawberry")}, {TEXT("SM_Cupcake_Berries"), {0.9f, 0.09f, 0.12f}, Icing, Faces, TEXT("Strawberry")},
						{TEXT("SM_Cupcake_Tops"), {0.16f, 0.5f, 0.07f}, Cream, Faces, TEXT("Strawberry")},
					{TEXT("SM_Cupcake_Piping"), {0.88f, 0.8f, 0.68f}, Cream, Whole, TEXT("Cherry"), true},
					{TEXT("SM_Cupcake_Lights"), {1.f, 0.5f, 0.12f}, {0.f, 0.3f, 1.6f}, Corners, TEXT("Candle")}},
				TEXT("M_Marshmallow"), {1.2f, 1.85f, 4.2f}}},
			// 크림색 자기에 빨간 타일이 늘어나고, 껌볼 창과 동전, 사탕 줄무늬, 금테, 전구가 차례로 더해진다.
			{ECandyStyle::Gumball, {TEXT("SM_Gumball_Core"), TEXT("SM_Gumball_Block"), TEXT("M_Surface"), {0.f, 0.2f, 0.03f}, {0.72f, 0.04f, 0.06f}, false, false, false,
				{{TEXT("SM_Gumball_CornerTile"), {0.72f, 0.03f, 0.045f}, Glossy, Corners},
					{TEXT("SM_Gumball_EdgeTiles"), {0.72f, 0.03f, 0.045f}, Glossy, Faces, TEXT("Candy")},
					{TEXT("SM_Gumball_WindowBack"), {0.12f, 0.3f, 0.45f}, Glossy, Faces, TEXT("Ball")},
					{TEXT("SM_Gumball_Windows"), {0.95f, 0.55f, 0.1f}, Gold, Faces, TEXT("Ball")},
					{TEXT("SM_Gumball_WindowBallsA"), {0.95f, 0.55f, 0.05f}, Glossy, Faces, TEXT("Ball")},
					{TEXT("SM_Gumball_WindowBallsB"), {0.2f, 0.65f, 0.35f}, Glossy, Faces, TEXT("Ball")},
					{TEXT("SM_Gumball_WindowBallsC"), {0.9f, 0.3f, 0.45f}, Glossy, Faces, TEXT("Ball")},
					{TEXT("SM_Gumball_Coins"), {0.95f, 0.55f, 0.1f}, Gold, Faces, TEXT("Coin")},
					{TEXT("SM_Gumball_Stripes"), {0.92f, 0.86f, 0.78f}, Glossy, Faces, TEXT("Key")},
					{TEXT("SM_Gumball_Piping"), {0.95f, 0.55f, 0.1f}, Gold, Faces, TEXT("Dial")},
					{TEXT("SM_Gumball_Bulb"), {1.f, 0.66f, 0.25f}, Lamp, Corners, TEXT("Lolly")}},
				nullptr, {0.92f, 0.92f, 0.92f}}},
			// 밀크초콜릿이 진해지며 견과, 아몬드, 분홍 하트, 하얀 줄, 금박, 비단 끈이 차례로 더해진다.
			{ECandyStyle::Chocolate, {TEXT("SM_Chocolate_Core"), TEXT("SM_Chocolate_Block"), TEXT("M_Surface"), {0.f, 0.26f, 0.03f}, {0.085f, 0.03f, 0.014f}, false, false, false,
				{{TEXT("SM_Chocolate_Nuts"), {0.72f, 0.42f, 0.14f}, Cream, Corners, TEXT("Hazelnut")},
					{TEXT("SM_Chocolate_Almonds"), {0.7f, 0.35f, 0.12f}, Cream, Faces, TEXT("Almond")},
					{TEXT("SM_Chocolate_Hearts"), {0.88f, 0.26f, 0.38f}, Icing, Faces, TEXT("Heart")},
					{TEXT("SM_Chocolate_Drizzle"), {0.9f, 0.78f, 0.6f}, Icing, Whole, TEXT("Cone"), true},
					{TEXT("SM_Chocolate_Foil"), {0.95f, 0.55f, 0.1f}, Gold, Corners, TEXT("Truffle")},
					{TEXT("SM_Chocolate_Edging"), {0.9f, 0.5f, 0.5f}, Icing, Whole, TEXT("Ribbon")}},
				nullptr, {1.22f, 1.24f, 1.26f}}},
			// 와플이 구워지며 쿠키, 사탕 가루, 딸기와 박하 아이스크림, 전구, 차양이 차례로 더해진다.
			{ECandyStyle::Icecream, {TEXT("SM_Icecream_Core"), TEXT("SM_Icecream_Block"), TEXT("M_Surface"), {0.f, 0.6f, 0.03f}, {0.3f, 0.12f, 0.035f}, false, false, false,
				{{TEXT("SM_Icecream_Cookies"), {0.62f, 0.32f, 0.11f}, Cream, Corners, TEXT("Wheel")},
					{TEXT("SM_Icecream_Chips"), {0.09f, 0.03f, 0.014f}, Icing, Corners, TEXT("Wheel")},
					{TEXT("SM_Icecream_SprinklesA"), {0.88f, 0.12f, 0.24f}, Icing, Faces, TEXT("Scoop")},
					{TEXT("SM_Icecream_SprinklesB"), {0.12f, 0.5f, 0.88f}, Icing, Faces, TEXT("Scoop")},
					{TEXT("SM_Icecream_SprinklesC"), {0.95f, 0.6f, 0.06f}, Icing, Faces, TEXT("Scoop")},
					{TEXT("SM_Icecream_Pink"), {0.9f, 0.38f, 0.48f}, Icing, Whole, TEXT("Cone"), true},
					{TEXT("SM_Icecream_Mint"), {0.36f, 0.78f, 0.58f}, Icing, Whole, TEXT("Popsicle"), true},
					{TEXT("SM_Icecream_Bulb"), {1.f, 0.66f, 0.25f}, Lamp, Corners, TEXT("Bell")},
					{TEXT("SM_Icecream_Awning"), {0.88f, 0.3f, 0.42f}, Cream, Whole, TEXT("Parasol"), true},
					{TEXT("SM_Icecream_AwningWhite"), {0.92f, 0.87f, 0.8f}, Cream, Whole, TEXT("Parasol"), true}},
				TEXT("M_Sandwich"), {1.3f, 1.6f, 2.4f}}},
			// 쇼트케이크에 산딸기, 생크림 테, 바나나, 크림 장미, 흐르는 초콜릿, 금구슬이 차례로 더해진다.
			{ECandyStyle::Fountain, {TEXT("SM_Fountain_Core"), TEXT("SM_Fountain_Block"), TEXT("M_Shortcake"), {0.f, 0.7f, 0.03f}, {0.17f, 0.065f, 0.025f}, false, false, false,
				{{TEXT("SM_Fountain_Berries"), {0.9f, 0.1f, 0.22f}, Icing, Corners, TEXT("Skewer")},
					{TEXT("SM_Fountain_BerryLeaves"), {0.25f, 0.62f, 0.22f}, Cream, Corners, TEXT("Skewer")},
					{TEXT("SM_Fountain_Border"), {0.92f, 0.85f, 0.76f}, Cream, Whole, TEXT("Marshmallow"), true},
					{TEXT("SM_Fountain_Slices"), {0.95f, 0.72f, 0.28f}, Cream, Faces, TEXT("Banana")},
					{TEXT("SM_Fountain_SliceSeeds"), {0.45f, 0.22f, 0.05f}, Cream, Faces, TEXT("Banana")},
					{TEXT("SM_Fountain_Rosettes"), {0.92f, 0.55f, 0.6f}, Cream, Faces, TEXT("Whisk")},
					{TEXT("SM_Fountain_Skirt"), {0.92f, 0.62f, 0.66f}, Cream, Whole, TEXT("Whisk"), true},
					{TEXT("SM_Fountain_Flow"), {0.16f, 0.05f, 0.018f}, Glossy, Whole, TEXT("Drop"), true},
					{TEXT("SM_Fountain_Pearls"), {0.95f, 0.56f, 0.1f}, Gold, Corners, TEXT("Pearl")}},
				TEXT("M_Brownie"), {1.15f, 1.4f, 1.9f}}},
			// 진저브레드에 젤리, 지팡이 사탕, 불 켜진 창, 흘러내린 눈, 하트, 별이 차례로 더해진다.
			{ECandyStyle::House, {TEXT("SM_House_Core"), TEXT("SM_House_Block"), TEXT("M_Sponge"), {0.f, 0.75f, 0.03f}, {0.85f, 0.3f, 0.4f}, false, false, false,
				{{TEXT("SM_House_Gumdrop"), {1.f, 1.f, 1.f}, Glossy, Corners, TEXT("Gumdrop"), false, {{0.8f, 0.04f, 0.07f}, {0.15f, 0.6f, 0.3f}, {0.95f, 0.55f, 0.06f}, {0.12f, 0.45f, 0.85f}, {0.55f, 0.25f, 0.8f}, {0.9f, 0.3f, 0.45f}}},
					{TEXT("SM_House_Canes"), {0.92f, 0.88f, 0.84f}, Glossy, Whole, TEXT("Cane")},
					{TEXT("SM_House_CaneStripes"), {0.82f, 0.05f, 0.09f}, Glossy, Whole, TEXT("Cane")},
					{TEXT("SM_House_Panes"), {1.f, 0.55f, 0.16f}, Lamp, Faces, TEXT("Window")},
					{TEXT("SM_House_Frames"), {0.94f, 0.9f, 0.86f}, Cream, Faces, TEXT("Window")},
					{TEXT("SM_House_Icing"), {0.94f, 0.9f, 0.88f}, Cream, Whole, TEXT("Icicle"), true},
					{TEXT("SM_House_Hearts"), {0.9f, 0.32f, 0.45f}, Icing, Corners, TEXT("HeartCookie")},
					{TEXT("SM_House_Stars"), {1.f, 0.62f, 0.2f}, Lamp, Corners, TEXT("Star")}},
				TEXT("M_Sugar"), {1.25f, 1.5f, 2.2f}}}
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
		for (const ECandyStyle Style : AllCandyStyles)
		{
			Bodies.Add(&GetCandy(Style));
		}
		return Bodies;
	}
}

const FCubeBody* CubeBody::Find(const FPuzzleCube& Cube)
{
	switch (Cube.Theme)
	{
	case EPuzzleTheme::Sea: return &GetSea(Cube.Sea);
	case EPuzzleTheme::Space: return &GetAlien(Cube.Alien);
	case EPuzzleTheme::Candy: return &GetCandy(Cube.Candy);
	default: return nullptr;
	}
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
