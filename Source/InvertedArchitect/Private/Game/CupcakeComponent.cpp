#include "Game/CupcakeComponent.h"

namespace
{
	/** 장치의 번호는 이 순서이다. */
	const FCubeMechanismInfo Infos[] = {
		{TEXT("Flower"), TEXT("SM_Cupcake_PartFlower"), TEXT("Flower")},
		{TEXT("Nozzle"), TEXT("SM_Cupcake_PartNozzle"), TEXT("Nozzle")},
		{TEXT("Sprinkle"), TEXT("SM_Cupcake_PartSprinkle"), TEXT("Sprinkle")},
		{TEXT("Strawberry"), TEXT("SM_Cupcake_PartStrawberry"), TEXT("Strawberry")},
		{TEXT("Cherry"), TEXT("SM_Cupcake_PartCherry"), TEXT("Cherry")},
		{TEXT("Candle"), TEXT("SM_Cupcake_PartCandle"), TEXT("Candle")}
	};
	constexpr double BeatSeconds = 60.0 / 112.0;	// Tools/make_cupcake_music.js의 BPM

	const FLinearColor CreamColor(0.88f, 0.8f, 0.68f);
	const FLinearColor PinkColor(0.85f, 0.25f, 0.36f);
	const FLinearColor YolkColor(0.95f, 0.5f, 0.05f);
	const FLinearColor BerryColor(0.75f, 0.03f, 0.04f);
	const FLinearColor LeafColor(0.12f, 0.4f, 0.05f);
	const FLinearColor SkyColor(0.1f, 0.45f, 0.8f);
	const FLinearColor MintColor(0.2f, 0.65f, 0.35f);
	const FLinearColor FlameColor(1.f, 0.5f, 0.12f);
	const FPuzzleFinish CreamFinish{0.f, 0.5f, 0.05f};
	const FPuzzleFinish IcingFinish{0.f, 0.24f, 0.05f};
	const FPuzzleFinish FlameFinish{0.f, 0.3f, 1.6f};
}

UCupcakeComponent::UCupcakeComponent()
{
	using enum ENatureMotion;
	LoadAssets(TEXT("Cupcake"), Infos, {TEXT("Collar"), TEXT("Daisy"), TEXT("DaisyEye"), TEXT("Kiss"), TEXT("Bead"), TEXT("Berry"), TEXT("BerryLeaf"), TEXT("Stick"), TEXT("Flame")}, BeatSeconds);
	PartMotions = {Turn, Spin, Turn, Nod, Sway, Still};
	Grounds = {{TEXT("Collar"), CreamColor, CreamFinish}};
	Rings = {
		{0, 6, 18.6, 1.0, Spin, 0.25, {{TEXT("Daisy"), CreamColor, PinkColor, CreamFinish}, {TEXT("DaisyEye"), YolkColor, YolkColor, CreamFinish}}},
		{1, 10, 18.4, 1.0, Hop, 0.3, {{TEXT("Kiss"), PinkColor, CreamColor, CreamFinish}}},
		{2, 12, 18.8, 1.0, Turn, 1.0, {{TEXT("Bead"), SkyColor, YolkColor, IcingFinish}}},
		{2, 6, 18.8, 0.7, Twinkle, 0.3, {{TEXT("Bead"), PinkColor, MintColor, IcingFinish}}},
		{3, 7, 16.4, 1.0, Nod, 1.0, {{TEXT("Berry"), BerryColor, BerryColor, IcingFinish}, {TEXT("BerryLeaf"), LeafColor, LeafColor, CreamFinish}}},
		{4, 8, 18.6, 1.35, Hop, 0.3, {{TEXT("Bead"), BerryColor, BerryColor, IcingFinish}}},
		{5, 8, 16.0, 1.0, Sway, 0.5, {{TEXT("Stick"), PinkColor, SkyColor, IcingFinish}}},
		{5, 8, 21.0, 1.0, Twinkle, 0.35, {{TEXT("Flame"), FlameColor, FlameColor, FlameFinish}}}
	};
}
