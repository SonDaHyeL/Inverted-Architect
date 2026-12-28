#include "Game/SaucerComponent.h"

namespace
{
	/** 장치의 번호는 이 순서이다. */
	const FCubeMechanismInfo Infos[] = {
		{TEXT("Antenna"), TEXT("SM_Saucer_PartAntenna"), TEXT("Wave")},
		{TEXT("Lever"), TEXT("SM_Saucer_PartLever"), TEXT("Tick")},
		{TEXT("Leg"), TEXT("SM_Saucer_PartLeg"), TEXT("Bass")},
		{TEXT("Alien"), TEXT("SM_Saucer_PartAlien"), TEXT("Chatter")},
		{TEXT("Dome"), TEXT("SM_Saucer_PartDome"), TEXT("Pad")},
		{TEXT("Lens"), TEXT("SM_Saucer_PartLens"), TEXT("Song")}
	};
	constexpr double BeatSeconds = 60.0 / 108.0;	// Tools/make_saucer_music.js의 BPM

	const FLinearColor CollarColor(0.03f, 0.42f, 0.42f);
	const FLinearColor LampColor(0.25f, 0.95f, 0.7f);
	const FPuzzleFinish CollarFinish{0.6f, 0.3f, 0.04f};
	const FPuzzleFinish LampFinish{0.f, 0.3f, 1.2f};
}

USaucerComponent::USaucerComponent()
{
	using enum ENatureMotion;
	LoadAssets(TEXT("Saucer"), Infos, {TEXT("Collar"), TEXT("Lamp")}, BeatSeconds);
	PartMotions = {Still, Still, Still, Nod, Still, Still};
	Grounds = {{TEXT("Collar"), CollarColor, CollarFinish}};
	for (int32 Index = 0; Index < static_cast<int32>(UE_ARRAY_COUNT(Infos)); ++Index)
	{
		// 접시 둘레의 등처럼 여섯 개가 돌아가며 켜진다.
		Rings.Add({Index, 6, 19.4, 1.0, Twinkle, 0.5, {{TEXT("Lamp"), LampColor * 0.35f, LampColor * 0.35f, LampFinish}}});
	}
}
