#include "Game/HouseComponent.h"

namespace
{
	/** 장치의 번호는 이 순서이다. */
	const FCubeMechanismInfo Infos[] = {
		{TEXT("Gumdrop"), TEXT("SM_House_PartGumdrop"), TEXT("Gumdrop")},
		{TEXT("Cane"), TEXT("SM_House_PartCane"), TEXT("Cane")},
		{TEXT("Window"), TEXT("SM_House_PartWindow"), TEXT("Window")},
		{TEXT("Icicle"), TEXT("SM_House_PartIcicle"), TEXT("Icicle")},
		{TEXT("HeartCookie"), TEXT("SM_House_PartHeartCookie"), TEXT("HeartCookie")},
		{TEXT("Star"), TEXT("SM_House_PartStar"), TEXT("Star")}
	};
	constexpr double BeatSeconds = 60.0 / 104.0;	// Tools/make_house_music.js의 BPM

	const FLinearColor SnowColor(0.92f, 0.88f, 0.84f);
	const FLinearColor RedColor(0.8f, 0.04f, 0.07f);
	const FLinearColor MintColor(0.2f, 0.65f, 0.35f);
	const FLinearColor GoldColor(0.98f, 0.58f, 0.1f);
	const FLinearColor PinkColor(0.88f, 0.28f, 0.42f);
	const FLinearColor BiscuitColor(0.55f, 0.26f, 0.08f);
	const FLinearColor LampColor(1.f, 0.55f, 0.16f);
	const FPuzzleFinish IcingFinish{0.f, 0.4f, 0.06f};
	const FPuzzleFinish GlossFinish{0.f, 0.18f, 0.05f};
	const FPuzzleFinish LampFinish{0.f, 0.3f, 1.4f};
}

UHouseComponent::UHouseComponent()
{
	using enum ENatureMotion;
	LoadAssets(TEXT("House"), Infos, {TEXT("Collar"), TEXT("Bead"), TEXT("Heart"), TEXT("Star"), TEXT("Stick"), TEXT("Cookie"), TEXT("Sweet"), TEXT("Kiss")}, BeatSeconds);
	PartMotions = {Nod, Sway, Still, Still, Nod, Spin};
	Grounds = {{TEXT("Collar"), SnowColor, IcingFinish}};
	Rings = {
		{0, 10, 18.8, 1.35, Hop, 0.35, {{TEXT("Bead"), MintColor, PinkColor, GlossFinish}}},
		{1, 12, 16.4, 0.95, Turn, 1.0, {{TEXT("Stick"), RedColor, SnowColor, GlossFinish}}},
		{2, 10, 18.8, 1.0, Twinkle, 0.35, {{TEXT("Bead"), LampColor, LampColor, LampFinish}}},
		{2, 10, 20.9, 0.65, Still, 1.0, {{TEXT("Bead"), SnowColor, SnowColor, IcingFinish}}},
		{3, 10, 18.8, 1.0, Bloom, 0.5, {{TEXT("Kiss"), SnowColor, SnowColor, IcingFinish}}},
		{4, 8, 18.9, 1.0, Nod, 0.8, {{TEXT("Heart"), PinkColor, RedColor, GlossFinish}}},
		{5, 8, 18.9, 1.0, Spin, 0.5, {{TEXT("Star"), GoldColor, SnowColor, GlossFinish}}},
		{5, 8, 21.0, 0.6, Twinkle, 0.35, {{TEXT("Bead"), LampColor, LampColor, LampFinish}}}
	};
}
