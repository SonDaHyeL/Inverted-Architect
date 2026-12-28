#include "Game/SeaSceneComponent.h"

#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Game/PuzzleVisuals.h"
#include "Game/ReefClumps.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
	/** 면마다 귀퉁이에 무리 지어 놓는 장식. 자리는 면의 가운데에서 잰 cm이고, Tilt는 옆의 것에 기대어 선 각도이다. 구멍 둘레에 같은 간격으로 두르지 않는다. */
	struct FPlace
	{
		int32 Face;
		EReefClump Kind;
		double X;
		double Y;
		double Size;
		double Yaw;
		double Tilt;
		bool bLate;
	};
	using enum EReefClump;
	constexpr FPlace ReefPlaces[] = {
		// 불가사리가 있는 면
		{0, PinkBush, 23, 22, 0.95, 20, 0, false}, {0, RoseStarfish, -21, -21, 0.95, 25, 0, false},
		{0, Rock, -24, 21, 1.0, 40, 0, true}, {0, Starfish, -18, 19, 0.8, 100, 28, true}, {0, Weed, -26, 11, 0.7, 0, 0, true}, {0, OrangeTubes, 25, 10, 0.75, 60, 0, true}, {0, Starfish, 14, 25, 0.55, 10, 12, true}, {0, Leaf, 23, -22, 0.8, 0, 0, true},
		// 산호가 있는 면
		{1, VioletTubes, -23, 22, 0.95, 40, 0, false}, {1, RoseStarfish, 22, -21, 0.9, 25, 0, false},
		{1, PinkBush, 23, 23, 1.1, 150, 0, true}, {1, OrangeBush, 13, 25, 0.75, 80, 0, true}, {1, Leaf, 25, 12, 0.7, 30, 0, true}, {1, Fan, -24, -23, 1.0, 8, 0, true}, {1, RoseBush, -13, -25, 0.7, 10, 0, true}, {1, Rock, -25, -12, 0.65, 200, 0, true},
		// 흰동가리가 있는 면
		{2, Leaf, 23, -22, 0.95, 60, 0, false}, {2, Snail, -22, 22, 0.9, 200, 0, false},
		{2, Fan, -23, -23, 1.05, 97, 0, true}, {2, OrangeTubes, -13, -25, 0.8, 0, 0, true}, {2, Rock, -25, -12, 0.65, 90, 0, true}, {2, RoseBush, 24, 21, 0.95, 140, 0, true}, {2, Weed, 15, 26, 0.7, 40, 0, true}, {2, Scallop, 25, 9, 0.65, 100, 25, true},
		// 해마가 있는 면
		{3, OrangeBush, -23, -23, 0.95, 0, 0, false}, {3, Starfish, -21, 22, 0.85, 50, 0, false},
		{3, Rock, -13, -25, 0.75, 20, 0, true}, {3, Weed, -25, -12, 0.95, 0, 0, true}, {3, Weed, 24, 21, 1.0, 70, 0, true}, {3, Weed, 15, 25, 0.75, 160, 0, true}, {3, Rock, 25, 11, 0.6, 130, 0, true}, {3, Fan, 24, -23, 0.9, 5, 0, true}, {3, Snail, 13, -25, 0.7, 20, 0, true},
		// 조개가 있는 면
		{4, VioletTubes, 23, -23, 0.95, 0, 0, false}, {4, Rock, 14, -25, 0.75, 60, 0, false}, {4, Starfish, -22, 22, 0.8, 50, 0, false},
		{4, Weed, 26, -13, 0.8, 30, 0, true}, {4, Scallop, 17, -17, 0.9, 30, 35, true}, {4, Snail, 24, -4, 0.65, 90, 0, true}, {4, PinkBush, -24, -23, 1.0, 70, 0, true}, {4, Scallop, -16, -17, 0.8, -40, 30, true}, {4, Leaf, 23, 23, 0.85, 0, 0, true}, {4, Scallop, 14, 25, 0.65, 160, 15, true},
		// 해파리가 있는 면
		{5, Scallop, 22, 22, 0.9, 220, 0, false}, {5, OrangeTubes, -23, 22, 0.9, 90, 0, false},
		{5, Leaf, -23, -22, 1.0, 20, 0, true}, {5, Leaf, -12, -25, 0.65, 80, 0, true}, {5, RoseBush, 23, -22, 0.95, 200, 0, true}, {5, Weed, 26, -11, 0.75, 0, 0, true}, {5, Snail, 14, -25, 0.7, 10, 0, true}, {5, Rock, -26, 11, 0.6, 0, 0, true}
	};

	/** 면이 채워지면 찾아오는 것. 해파리는 Num으로 적는다. */
	struct FVisitor
	{
		int32 Face;
		EReefClump Kind;
		bool bRoams;
		double X;
		double Y;
		double Size;
		bool bSilver = false;
	};
	constexpr EReefClump Clownfish = EReefClump::Num;
	constexpr FVisitor ReefVisitors[] = {
		{0, Turtle, true, 0, 0, 0.95},
		{2, Clownfish, true, 0, 0, 0.62}, {2, Clownfish, true, 0.45, 0, 0.5}, {2, Clownfish, true, 0.8, 0, 0.55}, {2, Clownfish, true, 3.4, 0, 0.62},
		{3, Seahorse, false, 19, -9, 0.95}, {3, Seahorse, false, -17, 14, 0.8}, {3, Seahorse, false, 12, 19, 0.65}
	};
	constexpr FVisitor ReefJellies[] = {{5, Clownfish, false, 18, 9, 0.85}, {5, Clownfish, false, -19, -4, 0.65}, {5, Clownfish, false, -9, 20, 0.5}};

	// 진주조개: 모서리마다 도톰한 조가비가 붙고, 면이 채워지면 보라 산호와 진주가 더해진다. 산호초보다 훨씬 성기게 둔다.
	constexpr FPlace PearlPlaces[] = {
		{0, CreamShell, 22, -9, 0.5, 60, 20, false}, {0, Pearls, -23, 9, 1.0, 0, 0, false}, {0, VioletLowBush, -22, 22, 0.85, 30, 0, true}, {0, Pearls, 11, 24, 0.8, 120, 0, true},
		{1, Pearls, 22, 12, 0.9, 40, 0, false}, {1, VioletBush, -23, -22, 0.85, 10, 0, true}, {1, CreamShell, -11, 23, 0.45, 200, 18, true},
		{2, CreamShell, -23, -8, 0.5, 100, 20, false}, {2, VioletLowBush, 22, 22, 0.9, 80, 0, true}, {2, Pearls, 24, -10, 0.9, 200, 0, true}, {2, RoseStarfish, -12, 24, 0.6, 20, 0, true},
		{3, Pearls, -11, -24, 0.9, 90, 0, false}, {3, VioletBush, 23, -22, 0.8, 140, 0, true}, {3, CreamShell, 23, 9, 0.45, -60, 18, true},
		{4, VioletBush, -23, 22, 0.9, 0, 0, false}, {4, Pearls, 23, 11, 1.0, 20, 0, false}, {4, CreamShell, -23, -8, 0.6, 80, 20, true}, {4, VioletLowBush, 21, -23, 0.75, 60, 0, true}, {4, Pearls, -10, -24, 0.8, 0, 0, true},
		{5, Pearls, -24, -10, 0.9, 0, 0, false}, {5, VioletLowBush, 22, 23, 0.85, 200, 0, true}, {5, RoseStarfish, 23, -11, 0.6, 60, 0, true}
	};
	constexpr FVisitor PearlVisitors[] = {
		{0, Clownfish, true, 0, 0, 0.5, true}, {0, Clownfish, true, 0.5, 0, 0.42, true}, {0, Clownfish, true, 0.9, 0, 0.46, true},
		{3, Seahorse, false, 18, -10, 0.8}, {4, Clownfish, true, 2.0, 0, 0.5, true}, {4, Clownfish, true, 2.5, 0, 0.42, true}
	};
	constexpr FVisitor PearlJellies[] = {{5, Clownfish, false, 17, 10, 0.7}, {5, Clownfish, false, -18, -6, 0.55}};

	// 난파선: 톱니바퀴와 밧줄이 먼저 있고, 면이 채워지면 산호와 해초가 배를 뒤덮는다.
	constexpr FPlace WreckPlaces[] = {
		{0, Gear, 21, 21, 1.0, 10, 0, false}, {0, Weed, -24, 22, 0.95, 40, 0, true}, {0, PinkBush, 23, -23, 0.9, 0, 0, true}, {0, Starfish, -20, -21, 0.85, 30, 0, true},
		{1, Rope, -21, -20, 1.0, 60, 0, false}, {1, Barrel, 22, 22, 1.0, 0, 0, true}, {1, RoseBush, -23, 22, 0.85, 80, 0, true}, {1, Scallop, 21, -22, 0.8, 200, 15, true},
		{2, Gear, -21, 20, 0.95, 40, 0, false}, {2, Gear, 23, -13, 0.6, 25, 0, false}, {2, Weed, 24, 23, 1.0, 0, 0, true}, {2, OrangeBush, -23, -22, 0.9, 120, 0, true},
		{3, Anchor, 20, 21, 1.0, 45, 0, false}, {3, Rock, -23, -22, 0.9, 30, 0, true}, {3, Weed, -24, -13, 0.9, 90, 0, true}, {3, PinkBush, -23, 22, 0.85, 10, 0, true}, {3, Snail, 22, -21, 0.8, 70, 0, true},
		{4, Rope, 21, -21, 0.95, 0, 0, false}, {4, Barrel, -22, 22, 1.05, 0, 0, true}, {4, Barrel, -13, 24, 0.75, 30, 0, true}, {4, Fan, -24, -22, 0.95, 15, 0, true}, {4, Starfish, 22, 21, 0.8, 80, 0, true},
		{5, Gear, 21, -21, 1.0, 5, 0, false}, {5, OrangeTubes, -23, -23, 0.9, 0, 0, true}, {5, Weed, 24, 22, 0.9, 30, 0, true}, {5, RoseStarfish, -20, 21, 0.85, 0, 0, true}
	};
	constexpr FVisitor WreckVisitors[] = {
		{0, Clownfish, true, 0, 0, 0.55, true}, {0, Clownfish, true, 0.5, 0, 0.46, true}, {2, Clownfish, true, 1.2, 0, 0.55}, {2, Clownfish, true, 1.7, 0, 0.45},
		{3, Seahorse, false, 17, -11, 0.85}, {4, Turtle, true, 0, 0, 0.8}
	};
	constexpr FVisitor WreckJellies[] = {{5, Clownfish, false, 17, 10, 0.75}, {1, Clownfish, false, -17, -8, 0.6}};

	// 잠수함: 둥근 창과 관이 붙은 철판이라 산호는 거의 없다.
	constexpr FPlace SubPlaces[] = {
		{0, Porthole, 20, 20, 1.0, 0, 0, false}, {0, Pipe, -21, -20, 1.0, 45, 0, false}, {0, Valve, -21, 21, 0.95, 0, 0, true}, {0, Starfish, 21, -21, 0.75, 40, 0, true},
		{1, Porthole, -20, 20, 1.0, 0, 0, false}, {1, Valve, 21, -21, 1.0, 20, 0, false}, {1, Stack, 22, 22, 0.95, 0, 0, true}, {1, Pipe, -21, -21, 0.95, -45, 0, true},
		{2, Porthole, -20, -20, 1.0, 0, 0, false}, {2, Pipe, 21, 20, 1.0, -45, 0, false}, {2, Weed, -24, 23, 0.8, 0, 0, true}, {2, Valve, 21, -21, 0.9, 50, 0, true},
		{3, Porthole, 20, -20, 1.0, 0, 0, false}, {3, Porthole, -20, 20, 0.85, 0, 0, false}, {3, Pipe, -21, -21, 1.0, 45, 0, true}, {3, Snail, 21, 21, 0.7, 0, 0, true},
		{4, Valve, 21, 21, 1.0, 10, 0, false}, {4, Porthole, -20, -20, 1.0, 0, 0, false}, {4, Stack, -22, 22, 1.05, 0, 0, true}, {4, Stack, -12, 23, 0.75, 0, 0, true}, {4, Pipe, 21, -21, 0.95, 45, 0, true},
		{5, Porthole, 20, 20, 1.0, 0, 0, false}, {5, Pipe, -21, 21, 1.0, -45, 0, false}, {5, Porthole, -20, -20, 0.85, 0, 0, true}, {5, Weed, 24, -23, 0.75, 0, 0, true}
	};
	constexpr FVisitor SubVisitors[] = {
		{0, Clownfish, true, 0, 0, 0.55}, {0, Clownfish, true, 0.45, 0, 0.45}, {3, Clownfish, true, 1.0, 0, 0.5, true}, {3, Clownfish, true, 1.5, 0, 0.45, true}, {3, Clownfish, true, 2.0, 0, 0.5, true}, {4, Turtle, true, 0, 0, 0.75}
	};
	constexpr FVisitor SubJellies[] = {{1, Clownfish, false, 17, 9, 0.7}, {5, Clownfish, false, -17, -8, 0.6}};

	// 해저 신전: 항아리와 조개가 귀퉁이에 놓이고, 면이 채워지면 산호가 더해진다. 돌기가 기둥 모양이므로 기둥 장식은 두지 않는다.
	constexpr FPlace TemplePlaces[] = {
		{0, Scallop, 21, 21, 0.75, 20, 12, false}, {0, PinkBush, -22, 22, 0.85, 0, 0, true}, {0, Starfish, 21, -21, 0.75, 30, 0, true},
		{1, Urn, -21, 21, 0.8, 40, 0, false}, {1, OrangeTubes, 22, 22, 0.85, 0, 0, true}, {1, Weed, -23, -22, 0.9, 60, 0, true},
		{2, Urn, -21, -21, 0.8, 200, 0, false}, {2, RoseBush, 22, 22, 0.85, 120, 0, true}, {2, Starfish, -21, 21, 0.75, 60, 0, true},
		{3, RoseStarfish, 21, -21, 0.75, 90, 0, false}, {3, Weed, -23, 22, 0.95, 0, 0, true}, {3, PinkBush, -22, -22, 0.8, 200, 0, true},
		{4, Snail, -21, 21, 0.75, 300, 0, false}, {4, Urn, 21, 21, 0.8, 0, 0, false}, {4, OrangeBush, 22, -22, 0.85, 40, 0, true}, {4, RoseStarfish, -21, -21, 0.75, 80, 0, true},
		{5, Urn, 21, -21, 0.75, 120, 0, false}, {5, PinkBush, -22, -22, 0.85, 80, 0, true}, {5, OrangeTubes, -22, 22, 0.8, 200, 0, true}
	};
	constexpr FVisitor TempleVisitors[] = {
		{0, Clownfish, true, 0, 0, 0.55}, {0, Clownfish, true, 0.45, 0, 0.45}, {2, Seahorse, false, 18, -10, 0.85}, {2, Seahorse, false, -17, 12, 0.7},
		{3, Clownfish, true, 1.0, 0, 0.5, true}, {3, Clownfish, true, 1.5, 0, 0.45, true}, {4, Turtle, true, 0, 0, 0.75}
	};
	constexpr FVisitor TempleJellies[] = {{1, Clownfish, false, 17, 9, 0.75}, {5, Clownfish, false, -17, -8, 0.7}, {5, Clownfish, false, 10, 18, 0.5}};

	// 고래: 옆으로 긴 면은 X가 길이이다. 구멍이 한쪽으로 치우쳐 있어 반대쪽이 넓게 빈다.
	constexpr FPlace WhalePlaces[] = {
		{0, Barnacles, 20, 20, 0.95, 0, 0, false}, {0, Weed, -23, 22, 1.0, 0, 0, true}, {0, Scallop, 21, -21, 0.8, 30, 10, true},
		{1, Barnacles, -20, -20, 1.0, 60, 0, false}, {1, VioletBush, 22, 22, 0.9, 0, 0, true}, {1, Snail, -21, 21, 0.75, 0, 0, true},
		{2, Barnacles, 41, 20, 1.0, 20, 0, false}, {2, Rock, 20, -20, 1.0, 0, 0, false}, {2, Weed, 13, -23, 1.1, 40, 0, true}, {2, PinkBush, 42, -20, 1.0, 0, 0, true}, {2, Starfish, -43, 20, 0.85, 0, 0, true},
		{3, Barnacles, 20, -19, 1.0, 0, 0, false}, {3, Barnacles, -43, 20, 0.8, 90, 0, false}, {3, RoseStarfish, 24, 19, 0.95, 0, 0, true}, {3, Leaf, 43, 20, 0.95, 0, 0, true}, {3, Weed, -44, -22, 1.0, 0, 0, true},
		{4, Rock, 42, 20, 1.05, 0, 0, false}, {4, Weed, 34, 23, 1.05, 0, 0, true}, {4, PinkBush, 20, -21, 1.05, 0, 0, true}, {4, Barnacles, -44, -19, 0.9, 0, 0, false}, {4, Fan, -44, 20, 0.95, 90, 0, true}, {4, Scallop, 42, -20, 0.8, 100, 15, true},
		{5, Barnacles, -20, 19, 1.0, 0, 0, false}, {5, VioletLowBush, -42, -20, 1.0, 0, 0, true}, {5, Weed, -20, -23, 1.0, 0, 0, true}, {5, Starfish, 43, 20, 0.85, 0, 0, true}
	};
	constexpr FVisitor WhaleVisitors[] = {
		{4, Turtle, true, 0, 0, 0.9}, {2, Clownfish, true, 0, 0, 0.55, true}, {2, Clownfish, true, 0.3, 0, 0.45, true}, {2, Clownfish, true, 0.6, 0, 0.5, true}, {2, Clownfish, true, 0.9, 0, 0.45, true},
		{3, Clownfish, true, 1.4, 0, 0.55}, {3, Clownfish, true, 1.8, 0, 0.5}, {0, Seahorse, false, -18, -9, 0.8}
	};
	constexpr FVisitor WhaleJellies[] = {{5, Clownfish, false, -30, 8, 0.8}, {5, Clownfish, false, -8, -14, 0.6}, {1, Clownfish, false, 17, 6, 0.6}};

	/** 큐브의 모서리. 면 셋이 만나는 쪽과 크기이다. */
	struct FCorner
	{
		FVector Way;
		double Size;
	};

	/** 바다 큐브 하나를 꾸미는 표. */
	struct FSeaTable
	{
		TConstArrayView<FPlace> Places;
		TConstArrayView<FVisitor> Visitors;
		TConstArrayView<FVisitor> Jellies;
		TArray<FCorner> Corners;
		/** 돌 블록의 바깥 면에 차례로 붙는 것과 그 크기. 비어 있으면 붙이지 않는다. */
		TArray<EReefClump> Tops;
		double TopSize = 1;
		TArray<const TCHAR*> Carvings;
		FLinearColor CarveColor = FLinearColor::White;
	};

	FSeaTable GetSeaTable(ESeaStyle Style)
	{
		if (Style == ESeaStyle::Pearl)
		{
			return {PearlPlaces, PearlVisitors, PearlJellies,
				{{{1, 1, 1}, 1.0}, {{-1, 1, 1}, 0.86}, {{1, -1, 1}, 0.88}, {{1, 1, -1}, 0.92}, {{-1, 1, -1}, 0.8}, {{1, -1, -1}, 0.82}, {{-1, -1, -1}, 0.9}},
				{CreamShell, Pearls, PinkShell}, 0.6, {TEXT("SM_Pearl_CarveShell"), TEXT("SM_Reef_CarveScallop")}, {0.48f, 0.35f, 0.21f}};
		}
		if (Style == ESeaStyle::Wreck)
		{
			return {WreckPlaces, WreckVisitors, WreckJellies, {}, {Starfish, Scallop, Snail}, 0.8};
		}
		if (Style == ESeaStyle::Submarine)
		{
			return {SubPlaces, SubVisitors, SubJellies};
		}
		if (Style == ESeaStyle::Temple)
		{
			return {TemplePlaces, TempleVisitors, TempleJellies};
		}
		if (Style == ESeaStyle::Whale)
		{
			return {WhalePlaces, WhaleVisitors, WhaleJellies, {}, {Barnacles, Starfish}, 0.9, {TEXT("SM_Reef_CarveScallop"), TEXT("SM_Reef_CarveSnail")}, {0.14f, 0.23f, 0.37f}};
		}
		return {ReefPlaces, ReefVisitors, ReefJellies, {}, {Starfish, Scallop, RoseStarfish, Snail}, 1.0, {TEXT("SM_Reef_CarveSnail"), TEXT("SM_Reef_CarveScallop"), TEXT("SM_Reef_CarveStar")}, {0.17f, 0.22f, 0.21f}};
	}

	constexpr double SwimHeight = 9.5;
	constexpr double PartReach = 14.0;		// 부품의 가운데가 이만큼 다가오면 움츠린다.
	constexpr double PartHeight = 19.0;
	constexpr double CornerReach = 24.5;	// 모서리에 닿는 칸의 부품까지
	constexpr float DuckSpeed = 9.f;
	constexpr float GrowSpeed = 1.6f;
	constexpr double JellyCorner = 41.0;	// 유리 상자의 세로 모서리 안쪽
	constexpr int32 NumBubbles = 9;
	constexpr double RiseSeconds = 9.0;

	const FLinearColor JellyColors[] = {{0.15f, 0.75f, 1.f}, {0.4f, 0.5f, 1.f}, {0.15f, 0.9f, 0.9f}, {0.6f, 0.45f, 1.f}};
	const FPuzzleFinish CarveFinish{0.f, 0.6f, 0.02f};
	const FPuzzleFinish FishFinish{0.f, 0.22f, 0.15f};
	const FPuzzleFinish GlowFinish{0.f, 0.4f, 1.6f};
}

USeaSceneComponent::USeaSceneComponent()
{
	TArray<const TCHAR*> Names = ReefClumps::GetMeshNames();
	for (const ESeaStyle Style : AllSeaStyles)
	{
		for (const TCHAR* Name : GetSeaTable(Style).Carvings)
		{
			Names.AddUnique(Name);
		}
	}
	Names.Append({TEXT("SM_Reef_JellyBell"), TEXT("SM_Reef_JellyHeart"), TEXT("SM_Reef_JellyArms"), TEXT("SM_Reef_CaseBubble"), TEXT("SM_Reef_CaseFish"), TEXT("SM_Reef_CaseFishBands")});
	for (const TCHAR* Name : Names)
	{
		Meshes.Add(Name, ConstructorHelpers::FObjectFinder<UStaticMesh>(*FString::Printf(TEXT("/Game/Meshes/%s.%s"), Name, Name)).Object);
	}
	const auto FindMaterial = [](const TCHAR* Path) { return ConstructorHelpers::FObjectFinder<UMaterialInterface>(Path).Object; };
	SurfaceMaterial = FindMaterial(TEXT("/Game/Materials/M_Surface.M_Surface"));
	NacreMaterial = FindMaterial(TEXT("/Game/Materials/M_Nacre.M_Nacre"));
	BubbleMaterial = FindMaterial(TEXT("/Game/Materials/M_Bubble.M_Bubble"));
}

USceneComponent* USeaSceneComponent::AddPivot(USceneComponent* Parent)
{
	USceneComponent* Pivot = NewObject<USceneComponent>(GetOwner());
	Pivot->SetupAttachment(Parent);
	Pivot->RegisterComponent();
	return Pivot;
}

void USeaSceneComponent::Build(ESeaStyle Style, const FPuzzleLevel& Level, double NewCellSize, const TArray<UStaticMeshComponent*>& Blocks)
{
	CellSize = NewCellSize;
	const FSeaTable Table = GetSeaTable(Style);
	bCaseCovers = Style == ESeaStyle::Submarine || Style == ESeaStyle::Whale;
	Reach = (Level.GridSize.GetMax() - 1) / 4.0;
	// 긴 면은 X가 긴 쪽이다.
	const auto GetFace = [&Level](const FVector& Out)
	{
		return Level.GridSize.X > Level.GridSize.Y && FMath::Abs(Out.X) < 0.5 ? FRotationMatrix::MakeFromZX(Out, FVector::XAxisVector).ToQuat() : FRotationMatrix::MakeFromZ(Out).ToQuat();
	};
	const FTransform Scaled(FQuat::Identity, FVector::ZeroVector, FVector(ReefClumps::MeshScale));
	const FVector Half = (FVector(Level.GridSize) - 2.0) * 0.5 * CellSize;	// 몸통의 절반
	const auto AddPiece = [this](const FReefClumpPiece& Piece, USceneComponent* Parent, const FTransform& Transform)
	{
		return PuzzleVisuals::AddMesh(Meshes[Piece.Mesh], Parent, Transform, Piece.bNacre ? NacreMaterial : SurfaceMaterial, Piece.Color, Piece.Finish);
	};
	for (const FCorner& Corner : Table.Corners)
	{
		// 부채의 끝이 큐브의 위쪽으로 벌어진다.
		FClump& Clump = Clumps.AddDefaulted_GetRef();
		Clump.bCorner = true;
		Clump.Out = Corner.Way.GetSafeNormal();
		Clump.Root = Corner.Way * (Half - 3.4);
		Clump.Facing = FRotationMatrix::MakeFromZY(Clump.Out, FVector::UpVector).ToQuat();
		Clump.Size = Corner.Size;
		Clump.Pivot = AddPivot(this);
		Clump.Pivot->SetRelativeLocation(Clump.Root);
		for (const FReefClumpPiece& Piece : ReefClumps::GetPieces(PinkShell))
		{
			AddPiece(Piece, Clump.Pivot, Scaled);
		}
	}
	for (const FPlace& Place : Table.Places)
	{
		FClump& Clump = Clumps.AddDefaulted_GetRef();
		Clump.Out = FVector(PuzzleDirToVector(AllPuzzleDirs[Place.Face]));
		const FQuat Face = GetFace(Clump.Out);
		Clump.Root = Clump.Out * Half + Face.RotateVector(FVector(Place.X, Place.Y, Place.Tilt > 0 ? 1.0 : 0.0));
		Clump.Facing = Face * FRotator(0, Place.Yaw, 0).Quaternion() * FQuat(FVector::XAxisVector, FMath::DegreesToRadians(Place.Tilt));
		Clump.Size = Place.Size * (ReefClumps::IsTall(Place.Kind) ? 1.15 : 1.0);
		Clump.Lean = Place.Kind == EReefClump::Weed ? 0.5 : ReefClumps::IsTall(Place.Kind) ? 0.2 : 0.0;
		Clump.bLate = Place.bLate;
		Clump.Pivot = AddPivot(this);
		Clump.Pivot->SetRelativeLocation(Clump.Root);
		for (const FReefClumpPiece& Piece : ReefClumps::GetPieces(Place.Kind))
		{
			AddPiece(Piece, Clump.Pivot, Scaled);
		}
	}

	for (int32 Index = 0; Index < Blocks.Num(); ++Index)
	{
		if (!Blocks[Index])
		{
			continue;
		}
		// 블록의 크기에 맞춰 함께 커지도록 블록에 붙인다. 블록의 모델은 한 변이 100이다.
		const double Unit = 100.0 / (CellSize * 0.9);
		const FVector Cell = FVector(Level.Bumps[Index].Cell) - (FVector(Level.GridSize) - 1.0) * 0.5;
		bool bTopped = false;
		for (int32 Face = 0; Face < UE_ARRAY_COUNT(AllPuzzleDirs); ++Face)
		{
			const FVector Out(PuzzleDirToVector(AllPuzzleDirs[Face]));
			// 유리에 닿는 바깥 면 하나에는 불가사리나 조개가 붙는다. 부품이 지나지 않는 면이다.
			const bool bOuter = !bTopped && !Table.Tops.IsEmpty() && FVector::DotProduct(Cell, Out) > (FVector(Level.GridSize) * Out.GetAbs()).GetMax() * 0.5 - 0.6;
			const FTransform Transform(FRotationMatrix::MakeFromZ(Out).ToQuat() * FRotator(0, 37.0 * (Index + Face), 0).Quaternion(), Out * 50.0, FVector(ReefClumps::MeshScale * Unit));
			if (bOuter)
			{
				bTopped = true;
				FTransform Top = Transform;
				Top.MultiplyScale3D(FVector(Table.TopSize));
				for (const FReefClumpPiece& Piece : ReefClumps::GetPieces(Table.Tops[Index % Table.Tops.Num()]))
				{
					Carvings.Add({Blocks[Index], AddPiece(Piece, Blocks[Index], Top)});
				}
			}
			else if (!Table.Carvings.IsEmpty())
			{
				Carvings.Add({Blocks[Index], PuzzleVisuals::AddMesh(Meshes[Table.Carvings[(Index + Face) % Table.Carvings.Num()]], Blocks[Index], Transform, SurfaceMaterial, Table.CarveColor, CarveFinish)});
			}
		}
	}

	USceneComponent* World = GetOwner()->GetRootComponent();
	const auto MakeClear = [this, &Scaled](const TCHAR* Mesh, USceneComponent* Parent, const FLinearColor& Color, float Film)
	{
		UStaticMeshComponent* Clear = PuzzleVisuals::AddMesh(Meshes[Mesh], Parent, Scaled, BubbleMaterial, Color, {});
		CastChecked<UMaterialInstanceDynamic>(Clear->GetMaterial(0))->SetScalarParameterValue(TEXT("Film"), Film);
		Clear->SetCastShadow(false);
		return Clear;
	};
	const auto AddJelly = [&](USceneComponent* Pivot, const FLinearColor& Color)
	{
		PuzzleVisuals::AddMesh(Meshes[TEXT("SM_Reef_JellyHeart")], Pivot, Scaled, SurfaceMaterial, Color, GlowFinish)->SetCastShadow(false);
		UStaticMeshComponent* Arms = PuzzleVisuals::AddMesh(Meshes[TEXT("SM_Reef_JellyArms")], Pivot, Scaled, SurfaceMaterial, Color * 0.8f, GlowFinish);
		Arms->SetCastShadow(false);
		return TPair<UStaticMeshComponent*, UStaticMeshComponent*>(MakeClear(TEXT("SM_Reef_JellyBell"), Pivot, Color * 1.6f, 0.1f), Arms);
	};
	const auto AddSwimmer = [&](const FVisitor& Visitor)
	{
		FSwimmer& Swimmer = Swimmers.AddDefaulted_GetRef();
		const FVector Out(PuzzleDirToVector(AllPuzzleDirs[Visitor.Face]));
		Swimmer.Index = Swimmers.Num();
		Swimmer.Center = Out * (Half + SwimHeight);
		Swimmer.Face = GetFace(Out);
		Swimmer.Stretch = FMath::Abs(Swimmer.Face.UnrotateVector(Half).X) / (CellSize * 1.5);
		Swimmer.bRoams = Visitor.bRoams;
		Swimmer.Home = FVector2D(Visitor.X, Visitor.Y);
		Swimmer.Size = Visitor.Size;
		Swimmer.Pivot = AddPivot(this);
		return Swimmer.Pivot;
	};
	for (const FVisitor& Visitor : Table.Visitors)
	{
		USceneComponent* Pivot = AddSwimmer(Visitor);
		if (Visitor.Kind == Clownfish)
		{
			PuzzleVisuals::AddMesh(Meshes[TEXT("SM_Reef_CaseFish")], Pivot, Scaled, SurfaceMaterial, Visitor.bSilver ? FLinearColor(0.62f, 0.7f, 0.85f) : FLinearColor(0.95f, 0.27f, 0.02f), FishFinish);
			PuzzleVisuals::AddMesh(Meshes[TEXT("SM_Reef_CaseFishBands")], Pivot, Scaled, SurfaceMaterial, Visitor.bSilver ? FLinearColor(0.85f, 0.45f, 0.55f) : FLinearColor(0.92f, 0.92f, 0.88f), FishFinish);
			continue;
		}
		for (const FReefClumpPiece& Piece : ReefClumps::GetPieces(Visitor.Kind))
		{
			AddPiece(Piece, Pivot, Scaled);
		}
	}
	for (const FVisitor& Visitor : Table.Jellies)
	{
		AddJelly(AddSwimmer(Visitor), JellyColors[Swimmers.Num() % 4]);
	}
	for (int32 Index = 0; Index < 4; ++Index)
	{
		FJelly& Jelly = Jellies.AddDefaulted_GetRef();
		Jelly.Corner = FVector2D(Index & 1 ? 1 : -1, Index & 2 ? 1 : -1) * JellyCorner * Reach;
		Jelly.Height = Index % 2 ? 24.0 : -4.0;
		Jelly.Pivot = AddPivot(World);
		const TPair<UStaticMeshComponent*, UStaticMeshComponent*> Made = AddJelly(Jelly.Pivot, JellyColors[Index]);
		Jelly.Bell = Made.Key;
		Jelly.Arms = Made.Value;
	}
	// 위아래에서 푸른 물빛이 든다.
	for (const double Height : {72.0, -72.0})
	{
		UPointLightComponent* Light = NewObject<UPointLightComponent>(GetOwner());
		Light->SetupAttachment(World);
		Light->SetRelativeLocation(FVector(0, 0, Height * Reach));
		Light->SetIntensity(Height > 0 ? 420.f : 260.f);
		Light->SetLightColor(FLinearColor(0.2f, 0.85f, 1.f));
		Light->SetAttenuationRadius(170.f * static_cast<float>(Reach));
		Light->SetCastShadows(false);
		Light->SetSpecularScale(0.f);	// 유리와 틀에 번쩍이지 않게 한다.
		Light->RegisterComponent();
		Lights.Add(Light);
	}
	for (int32 Index = 0; Index < NumBubbles; ++Index)
	{
		Bubbles.Add(MakeClear(TEXT("SM_Reef_CaseBubble"), World, FLinearColor(0.6f, 0.95f, 1.f), 0.4f));
	}
}

void USeaSceneComponent::UpdateScene(const FSeaView& View, double Beat, float DeltaSeconds)
{
	Time += DeltaSeconds;
	const FVector Up = View.CubeRotation.UnrotateVector(FVector::UpVector);
	Upward = FMath::VInterpTo(Upward, Up, DeltaSeconds, 2.5f);	// 큐브가 돌면 물결에 쓸리듯 늦게 따라 선다.
	UpdateSwimmers(View, Beat, DeltaSeconds);
	for (int32 Index = 0; Index < Clumps.Num(); ++Index)
	{
		FClump& Clump = Clumps[Index];
		const bool bGrown = !Clump.bLate || View.FilledOuts.ContainsByPredicate([&Clump](const FVector& Out) { return FVector::DotProduct(Out, Clump.Out) > 0.9; });
		const bool bBlocked = View.Occupied.ContainsByPredicate([&Clump](const FVector& Place)
		{
			const FVector Away = Place - Clump.Root;
			if (Clump.bCorner)
			{
				return Away.SizeSquared() < CornerReach * CornerReach;
			}
			const double Height = FVector::DotProduct(Away, Clump.Out);
			return Height > -4.0 && Height < PartHeight && (Away - Clump.Out * Height).GetAbsMax() < PartReach;
		});
		// 완성품의 위아래 면에는 외장의 장식이 놓인다.
		const bool bCovered = View.bCleared && (bCaseCovers || FMath::Abs(FVector::DotProduct(Clump.Out, Up)) > 0.7);
		const bool bShown = bGrown && !bBlocked && !bCovered;
		Clump.Shown = FMath::FInterpConstantTo(Clump.Shown, bShown ? 1.f : 0.f, DeltaSeconds, bShown ? GrowSpeed * (0.6f + 0.15f * (Index % 5)) : DuckSpeed);
		Clump.Pivot->SetVisibility(Clump.Shown > 0.02f, true);
		// 다 자랄 때 살짝 부풀었다 돌아온다.
		const double Size = Clump.Size * (FMath::SmoothStep(0.f, 1.f, Clump.Shown) + 0.14 * FMath::Sin(Clump.Shown * UE_DOUBLE_PI));
		Clump.Pivot->SetRelativeScale3D(FVector(FMath::Max(Size, 0.01)));
		const double Sway = Clump.Lean > 0 ? FMath::DegreesToRadians(3.0 + 6.0 * Clump.Lean) * FMath::Sin(Beat * UE_DOUBLE_PI / 4.0 + Index * 1.3) : 0.0;
		const FQuat Lean = FQuat::FindBetweenVectors(Clump.Out, Clump.Out + Upward * Clump.Lean);
		Clump.Pivot->SetRelativeRotation(Lean * Clump.Facing * FQuat(FVector::YAxisVector, Sway));
	}

	for (const FCarving& Carving : Carvings)
	{
		Carving.Mesh->SetVisibility(Carving.Block->IsVisible());
	}

	for (UPointLightComponent* Light : Lights)
	{
		Light->SetVisibility(!View.bCleared);
	}

	const FVector2D Near = FVector2D(View.ToCamera).GetSafeNormal();
	for (int32 Index = 0; Index < Jellies.Num(); ++Index)
	{
		FJelly& Jelly = Jellies[Index];
		// 부품과 가장 먼 높이로 천천히 옮겨 간다.
		const auto GetRoom = [&](double Height)
		{
			double Room = 60.0;
			for (const FVector& Place : View.Occupied)
			{
				Room = FMath::Min(Room, FVector::Dist(View.CubeRotation.RotateVector(Place), FVector(Jelly.Corner, Height - 3.0)));
			}
			return Room;
		};
		double Best = Jelly.Height;
		double BestRoom = GetRoom(Best) + 6.0;	// 자리를 자꾸 바꾸지 않는다.
		for (const double Height : {-30.0, -4.0, 24.0})
		{
			if (const double Room = GetRoom(Height); Room > BestRoom)
			{
				Best = Height;
				BestRoom = Room;
			}
		}
		Jelly.Height = FMath::FInterpConstantTo(Jelly.Height, Best, DeltaSeconds, 16.f);
		// 카메라 바로 앞의 모서리에서는 큐브를 가리지 않게 사라진다.
		const bool bShown = !View.bCleared && !View.bBare && FVector2D::DotProduct(Jelly.Corner.GetSafeNormal(), Near) < 0.75 && GetRoom(Jelly.Height) > 15.0;
		Jelly.Shown = FMath::FInterpConstantTo(Jelly.Shown, bShown ? 1.f : 0.f, DeltaSeconds, bShown ? 1.2f : 4.f);
		Jelly.Pivot->SetVisibility(Jelly.Shown > 0.02f, true);
		// 두 박마다 갓을 오므리며 조금씩 떠오른다.
		const double Pulse = FMath::Sin(Beat * UE_DOUBLE_PI + Index * 1.6);
		Jelly.Pivot->SetRelativeLocation(FVector(Jelly.Corner + FVector2D(FMath::Sin(Time * 0.5 + Index), FMath::Cos(Time * 0.43 + Index * 2.0)) * 1.8, Jelly.Height + 2.2 * FMath::Sin(Beat * UE_DOUBLE_PI * 0.5 + Index)));
		Jelly.Pivot->SetRelativeRotation(FRotator(6.0 * FMath::Sin(Time * 0.6 + Index), Time * 9.0, 5.0 * FMath::Cos(Time * 0.5 + Index)));
		Jelly.Pivot->SetRelativeScale3D(FVector(FMath::Max(FMath::SmoothStep(0.f, 1.f, Jelly.Shown), 0.01f)));
		Jelly.Bell->SetRelativeScale3D(FVector(1.0 + 0.07 * Pulse, 1.0 + 0.07 * Pulse, 1.0 - 0.08 * Pulse) * ReefClumps::MeshScale);
		Jelly.Arms->SetRelativeScale3D(FVector(1.0 + 0.05 * Pulse, 1.0 + 0.05 * Pulse, 1.0 - 0.12 * Pulse) * ReefClumps::MeshScale);
	}

	for (int32 Index = 0; Index < Bubbles.Num(); ++Index)
	{
		// 유리 상자의 가장자리를 따라 드문드문 오른다.
		const double Whole = Time / RiseSeconds + Index * 0.618;
		const double Share = FMath::Frac(Whole);
		const double Degrees = 137.5 * (Index + FMath::FloorToDouble(Whole) * 5.0);
		const FVector2D Way = FVector2D(FRotator(0, Degrees, 0).Vector());
		const FVector2D Side = Way / Way.GetAbsMax() * 42.0 * Reach;
		Bubbles[Index]->SetVisibility(!View.bCleared && !View.bBare);
		Bubbles[Index]->SetRelativeLocation(FVector(Side + FVector2D(FMath::Sin(Time * 1.4 + Index), FMath::Cos(Time * 1.1 + Index)) * 1.2, FMath::Lerp(-46.0, 46.0, Share) * Reach));
		Bubbles[Index]->SetRelativeScale3D(FVector(ReefClumps::MeshScale * (0.7 + 0.35 * (Index % 4)) * FMath::Clamp(FMath::Min(Share, 1.0 - Share) * 12.0, 0.01, 1.0)));
	}
}

void USeaSceneComponent::UpdateSwimmers(const FSeaView& View, double Beat, float DeltaSeconds)
{
	for (FSwimmer& Swimmer : Swimmers)
	{
		const FVector Out = Swimmer.Face.GetAxisZ();
		// 면의 귀퉁이를 이리저리 도는 길. 같은 간격으로 늘어서지 않고 떼를 짓는다.
		const auto GetPlace = [&](double At)
		{
			const double Turn = At * 0.26 - Swimmer.Home.X;
			const FVector Loop(20.0 * Swimmer.Stretch * FMath::Cos(Turn), 17.0 * FMath::Sin(Turn) + 4.0 * FMath::Sin(Turn * 2.0), 2.5 * FMath::Sin(Turn * 1.5 + Swimmer.Index));
			const FVector Stay(Swimmer.Home.X + 1.6 * FMath::Sin(At * 0.35 + Swimmer.Index * 2.0), Swimmer.Home.Y + 1.6 * FMath::Cos(At * 0.28 + Swimmer.Index), 1.5 * FMath::Sin(At * 0.4 + Swimmer.Index));
			return Swimmer.Center + Swimmer.Face.RotateVector(Swimmer.bRoams ? Loop : Stay);
		};
		// 떠 있는 것은 반 마디마다 오르내린다.
		const FVector Place = GetPlace(Beat) + (Swimmer.bRoams ? FVector::ZeroVector : Upward * 1.3 * FMath::Sin(Beat * UE_DOUBLE_PI * 0.5 + Swimmer.Index));
		const bool bFilled = View.FilledOuts.ContainsByPredicate([&Out](const FVector& Filled) { return FVector::DotProduct(Filled, Out) > 0.9; });
		const bool bBlocked = View.Occupied.ContainsByPredicate([&Place](const FVector& Part) { return FVector::Dist(Part, Place) < 15.5; });
		const bool bCovered = View.bCleared && (bCaseCovers || FMath::Abs(FVector::DotProduct(Out, Upward)) > 0.7);
		const bool bShown = bFilled && !bBlocked && !bCovered;
		Swimmer.Shown = FMath::FInterpConstantTo(Swimmer.Shown, bShown ? 1.f : 0.f, DeltaSeconds, bShown ? 2.f : 7.f);
		Swimmer.Pivot->SetVisibility(Swimmer.Shown > 0.02f, true);
		Swimmer.Pivot->SetRelativeLocation(Place);
		Swimmer.Pivot->SetRelativeScale3D(FVector(FMath::Max(Swimmer.Size * FMath::SmoothStep(0.f, 1.f, Swimmer.Shown), 0.01)));

		const FQuat Now = Swimmer.Pivot->GetRelativeRotation().Quaternion();
		FQuat Goal;
		if (Swimmer.bRoams)
		{
			// 나아가는 쪽을 보고, 등은 되도록 위로 둔다. 곧장 위아래로 갈 때는 지금의 등을 따른다.
			Goal = FRotationMatrix::MakeFromXZ(GetPlace(Beat + 0.2) - GetPlace(Beat), Upward + Now.GetAxisZ() * 0.6).ToQuat() * FRotator(0, 7.0 * FMath::Sin(Beat * UE_DOUBLE_PI + Swimmer.Index), 0).Quaternion();
		}
		else
		{
			const FVector Side = FMath::Abs(FVector::DotProduct(Swimmer.Face.GetAxisX(), Upward)) < 0.7 ? Swimmer.Face.GetAxisX() : Swimmer.Face.GetAxisY();
			Goal = FRotationMatrix::MakeFromZX(Upward, Swimmer.Index % 2 ? Side : -Side).ToQuat() * FRotator(5.0 * FMath::Sin(Beat * UE_DOUBLE_PI * 0.5 + Swimmer.Index), 0, 0).Quaternion();
		}
		Swimmer.Pivot->SetRelativeRotation(FQuat::Slerp(Now, Goal, FMath::Min(DeltaSeconds * 5.0, 1.0)));
	}
}
