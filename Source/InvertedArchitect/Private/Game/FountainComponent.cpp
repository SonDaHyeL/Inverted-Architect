#include "Game/FountainComponent.h"

namespace
{
	/** 장치의 번호는 이 순서이다. */
	const FCubeMechanismInfo Infos[] = {
		{TEXT("Skewer"), TEXT("SM_Fountain_PartSkewer"), TEXT("Skewer")},
		{TEXT("Marshmallow"), TEXT("SM_Fountain_PartMarshmallow"), TEXT("Marshmallow")},
		{TEXT("Banana"), TEXT("SM_Fountain_PartBanana"), TEXT("Banana")},
		{TEXT("Whisk"), TEXT("SM_Fountain_PartWhisk"), TEXT("Whisk")},
		{TEXT("Drop"), TEXT("SM_Fountain_PartDrop"), TEXT("Drop")},
		{TEXT("Pearl"), TEXT("SM_Fountain_PartPearl"), TEXT("Pearl")}
	};
	constexpr double BeatSeconds = 60.0 / 108.0;	// Tools/make_fountain_music.js의 BPM

	const FLinearColor CreamColor(0.9f, 0.82f, 0.7f);
	const FLinearColor ChocoColor(0.17f, 0.055f, 0.02f);
	const FLinearColor PinkColor(0.9f, 0.4f, 0.48f);
	const FLinearColor BananaColor(0.95f, 0.68f, 0.2f);
	const FLinearColor BerryColor(0.9f, 0.1f, 0.22f);
	const FLinearColor WoodColor(0.62f, 0.36f, 0.14f);
	const FLinearColor GoldColor(0.95f, 0.55f, 0.08f);
	const FPuzzleFinish CreamFinish{0.f, 0.5f, 0.05f};
	const FPuzzleFinish GlossFinish{0.f, 0.16f, 0.05f};
	const FPuzzleFinish GoldFinish{0.95f, 0.26f, 0.05f};
}

UFountainComponent::UFountainComponent()
{
	using enum ENatureMotion;
	LoadAssets(TEXT("Fountain"), Infos, {TEXT("Collar"), TEXT("Bead"), TEXT("Kiss"), TEXT("Drop"), TEXT("Pillow"), TEXT("Slice"), TEXT("Stick")}, BeatSeconds);
	PartMotions = {Sway, Nod, Sway, Spin, Nod, Spin};
	Grounds = {{TEXT("Collar"), CreamColor, CreamFinish}};
	Rings = {
		{0, 8, 16.2, 0.85, Sway, 0.6, {{TEXT("Stick"), WoodColor, WoodColor, CreamFinish}}},
		{0, 8, 20.8, 1.2, Hop, 0.3, {{TEXT("Bead"), BerryColor, PinkColor, GlossFinish}}},
		{1, 9, 18.8, 1.0, Hop, 0.35, {{TEXT("Pillow"), CreamColor, PinkColor, CreamFinish}}},
		{2, 9, 18.8, 0.95, Turn, 1.0, {{TEXT("Slice"), BananaColor, CreamColor, CreamFinish}}},
		{3, 10, 18.8, 1.0, Spin, 0.4, {{TEXT("Kiss"), CreamColor, PinkColor, CreamFinish}}},
		{4, 8, 17.2, 0.95, Bloom, 0.6, {{TEXT("Drop"), ChocoColor, ChocoColor, GlossFinish}}},
		{5, 12, 18.8, 1.1, Turn, 1.0, {{TEXT("Bead"), GoldColor, CreamColor, GoldFinish}}}
	};
}
