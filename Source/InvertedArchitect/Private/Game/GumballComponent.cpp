#include "Game/GumballComponent.h"

namespace
{
	/** 장치의 번호는 이 순서이다. */
	const FCubeMechanismInfo Infos[] = {
		{TEXT("Candy"), TEXT("SM_Gumball_PartCandy"), TEXT("Candy")},
		{TEXT("Ball"), TEXT("SM_Gumball_PartBall"), TEXT("Ball")},
		{TEXT("Coin"), TEXT("SM_Gumball_PartCoin"), TEXT("Coin")},
		{TEXT("Key"), TEXT("SM_Gumball_PartKey"), TEXT("Key")},
		{TEXT("Dial"), TEXT("SM_Gumball_PartDial"), TEXT("Dial")},
		{TEXT("Lolly"), TEXT("SM_Gumball_PartLolly"), TEXT("Lolly")}
	};
	constexpr double BeatSeconds = 60.0 / 120.0;	// Tools/make_gumball_music.js의 BPM

	const FLinearColor RedColor(0.75f, 0.03f, 0.05f);
	const FLinearColor CreamColor(0.88f, 0.8f, 0.68f);
	const FLinearColor GoldColor(0.95f, 0.55f, 0.08f);
	const FLinearColor SkyColor(0.08f, 0.42f, 0.8f);
	const FLinearColor MintColor(0.15f, 0.62f, 0.35f);
	const FLinearColor PinkColor(0.85f, 0.25f, 0.4f);
	const FPuzzleFinish GlossFinish{0.f, 0.14f, 0.05f};
	const FPuzzleFinish GoldFinish{0.95f, 0.26f, 0.05f};
}

UGumballComponent::UGumballComponent()
{
	using enum ENatureMotion;
	LoadAssets(TEXT("Gumball"), Infos, {TEXT("Band"), TEXT("Bead"), TEXT("Star"), TEXT("Sweet"), TEXT("Stick")}, BeatSeconds);
	PartMotions = {Sway, Hop, Spin, Turn, Turn, Nod};
	Grounds = {{TEXT("Band"), GoldColor, GoldFinish}};
	Rings = {
		{0, 6, 19.4, 1.1, Sway, 0.6, {{TEXT("Sweet"), RedColor, CreamColor, GlossFinish}}},
		{1, 10, 18.8, 1.25, Hop, 0.35, {{TEXT("Bead"), SkyColor, PinkColor, GlossFinish}}},
		{1, 10, 20.8, 0.7, Twinkle, 0.3, {{TEXT("Bead"), GoldColor, MintColor, GlossFinish}}},
		{2, 8, 18.8, 1.0, Spin, 0.6, {{TEXT("Star"), GoldColor, GoldColor, GoldFinish}}},
		{3, 12, 16.6, 0.95, Turn, 1.0, {{TEXT("Stick"), RedColor, CreamColor, GlossFinish}}},
		{4, 12, 18.8, 1.0, Turn, 1.0, {{TEXT("Bead"), RedColor, GoldColor, GlossFinish}}},
		{4, 6, 20.6, 0.7, Spin, 0.6, {{TEXT("Star"), CreamColor, CreamColor, GlossFinish}}},
		{5, 8, 16.2, 0.9, Nod, 0.8, {{TEXT("Stick"), CreamColor, CreamColor, GlossFinish}}},
		{5, 8, 21.0, 1.35, Nod, 0.8, {{TEXT("Bead"), PinkColor, MintColor, GlossFinish}}}
	};
}
