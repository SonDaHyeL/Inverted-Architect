#include "Game/ChocolateComponent.h"

namespace
{
	/** 장치의 번호는 이 순서이다. */
	const FCubeMechanismInfo Infos[] = {
		{TEXT("Hazelnut"), TEXT("SM_Chocolate_PartHazelnut"), TEXT("Hazelnut")},
		{TEXT("Almond"), TEXT("SM_Chocolate_PartAlmond"), TEXT("Almond")},
		{TEXT("Heart"), TEXT("SM_Chocolate_PartHeart"), TEXT("Heart")},
		{TEXT("Cone"), TEXT("SM_Chocolate_PartCone"), TEXT("Cone")},
		{TEXT("Truffle"), TEXT("SM_Chocolate_PartTruffle"), TEXT("Truffle")},
		{TEXT("Ribbon"), TEXT("SM_Chocolate_PartRibbon"), TEXT("Ribbon")}
	};
	constexpr double BeatSeconds = 60.0 / 96.0;	// Tools/make_chocolate_music.js의 BPM

	const FLinearColor GoldColor(0.95f, 0.55f, 0.1f);
	const FLinearColor MilkColor(0.36f, 0.13f, 0.045f);
	const FLinearColor DarkColor(0.09f, 0.03f, 0.014f);
	const FLinearColor WhiteColor(0.88f, 0.76f, 0.58f);
	const FLinearColor PinkColor(0.85f, 0.22f, 0.34f);
	const FLinearColor AlmondColor(0.66f, 0.32f, 0.1f);
	const FLinearColor NutColor(0.7f, 0.38f, 0.12f);
	const FPuzzleFinish GlossFinish{0.f, 0.22f, 0.05f};
	const FPuzzleFinish GoldFinish{0.95f, 0.28f, 0.05f};
}

UChocolateComponent::UChocolateComponent()
{
	using enum ENatureMotion;
	LoadAssets(TEXT("Chocolate"), Infos, {TEXT("Collar"), TEXT("Bead"), TEXT("Almond"), TEXT("Heart"), TEXT("Kiss"), TEXT("Drop"), TEXT("Pillow")}, BeatSeconds);
	PartMotions = {Spin, Sway, Nod, Turn, Spin, Sway};
	Grounds = {{TEXT("Collar"), GoldColor, GoldFinish}};
	Rings = {
		{0, 12, 18.6, 1.2, Hop, 0.3, {{TEXT("Bead"), NutColor, WhiteColor, GlossFinish}}},
		{1, 9, 16.8, 0.95, Sway, 0.7, {{TEXT("Almond"), AlmondColor, AlmondColor, GlossFinish}}},
		{2, 8, 18.8, 1.0, Nod, 0.8, {{TEXT("Heart"), PinkColor, WhiteColor, GlossFinish}}},
		{3, 10, 18.8, 1.0, Hop, 0.3, {{TEXT("Kiss"), WhiteColor, MilkColor, GlossFinish}}},
		{4, 10, 18.8, 0.95, Turn, 1.0, {{TEXT("Pillow"), DarkColor, MilkColor, GlossFinish}}},
		{4, 10, 21.2, 0.6, Twinkle, 0.3, {{TEXT("Bead"), GoldColor, GoldColor, GoldFinish}}},
		{5, 8, 17.4, 0.9, Bloom, 0.6, {{TEXT("Drop"), PinkColor, GoldColor, GlossFinish}}}
	};
}
