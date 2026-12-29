#include "Game/IcecreamComponent.h"

namespace
{
	/** 장치의 번호는 이 순서이다. */
	const FCubeMechanismInfo Infos[] = {
		{TEXT("Wheel"), TEXT("SM_Icecream_PartWheel"), TEXT("Wheel")},
		{TEXT("Scoop"), TEXT("SM_Icecream_PartScoop"), TEXT("Scoop")},
		{TEXT("Cone"), TEXT("SM_Icecream_PartCone"), TEXT("Cone")},
		{TEXT("Popsicle"), TEXT("SM_Icecream_PartPopsicle"), TEXT("Popsicle")},
		{TEXT("Bell"), TEXT("SM_Icecream_PartBell"), TEXT("Bell")},
		{TEXT("Parasol"), TEXT("SM_Icecream_PartParasol"), TEXT("Parasol")}
	};
	constexpr double BeatSeconds = 60.0 / 126.0;	// Tools/make_icecream_music.js의 BPM

	const FLinearColor CreamColor(0.9f, 0.82f, 0.68f);
	const FLinearColor CookieColor(0.5f, 0.24f, 0.08f);
	const FLinearColor PinkColor(0.88f, 0.3f, 0.42f);
	const FLinearColor MintColor(0.3f, 0.75f, 0.55f);
	const FLinearColor SkyColor(0.12f, 0.5f, 0.85f);
	const FLinearColor GoldColor(0.95f, 0.55f, 0.08f);
	const FPuzzleFinish CreamFinish{0.f, 0.45f, 0.05f};
	const FPuzzleFinish GlossFinish{0.f, 0.18f, 0.05f};
	const FPuzzleFinish GoldFinish{0.95f, 0.26f, 0.05f};
}

UIcecreamComponent::UIcecreamComponent()
{
	using enum ENatureMotion;
	LoadAssets(TEXT("Icecream"), Infos, {TEXT("Band"), TEXT("Cookie"), TEXT("Bead"), TEXT("Stick"), TEXT("Drop"), TEXT("Star")}, BeatSeconds);
	PartMotions = {Turn, Nod, Sway, Sway, Nod, Turn};
	Grounds = {{TEXT("Band"), CreamColor, CreamFinish}};
	Rings = {
		{0, 9, 18.8, 1.0, Turn, 1.0, {{TEXT("Cookie"), CookieColor, CookieColor, CreamFinish}}},
		{1, 8, 17.0, 0.95, Bloom, 0.6, {{TEXT("Drop"), PinkColor, CreamColor, GlossFinish}}},
		{2, 12, 16.6, 0.9, Turn, 1.0, {{TEXT("Stick"), PinkColor, MintColor, GlossFinish}}},
		{3, 8, 16.4, 0.85, Sway, 0.7, {{TEXT("Stick"), SkyColor, GoldColor, GlossFinish}}},
		{3, 8, 20.8, 0.9, Hop, 0.3, {{TEXT("Bead"), MintColor, PinkColor, GlossFinish}}},
		{4, 9, 18.8, 1.0, Twinkle, 0.35, {{TEXT("Star"), GoldColor, GoldColor, GoldFinish}}},
		{5, 10, 18.8, 1.25, Hop, 0.35, {{TEXT("Bead"), PinkColor, CreamColor, GlossFinish}}},
		{5, 10, 20.9, 0.65, Turn, 1.0, {{TEXT("Star"), SkyColor, GoldColor, GlossFinish}}}
	};
}
