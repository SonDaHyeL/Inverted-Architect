#include "Game/RocketComponent.h"

namespace
{
	/** 장치의 번호는 이 순서이다. */
	const FCubeMechanismInfo Infos[] = {
		{TEXT("Antenna"), TEXT("SM_Rocket_PartAntenna"), TEXT("Signal")},
		{TEXT("Window"), TEXT("SM_Rocket_PartWindow"), TEXT("Bass")},
		{TEXT("Booster"), TEXT("SM_Rocket_PartBooster"), TEXT("Pulse")},
		{TEXT("Astronaut"), TEXT("SM_Rocket_PartAstronaut"), TEXT("Stars")},
		{TEXT("Nose"), TEXT("SM_Rocket_PartNose"), TEXT("Pad")},
		{TEXT("Engine"), TEXT("SM_Rocket_PartEngine"), TEXT("Song")}
	};
	constexpr double BeatSeconds = 60.0 / 104.0;	// Tools/make_rocket_music.js의 BPM

	const FLinearColor CollarColor(0.13f, 0.08f, 0.36f);
	const FLinearColor LampColor(0.25f, 0.95f, 0.7f);
	const FPuzzleFinish CollarFinish{0.6f, 0.3f, 0.04f};
	const FPuzzleFinish LampFinish{0.f, 0.3f, 1.2f};
}

URocketComponent::URocketComponent()
{
	using enum ENatureMotion;
	LoadAssets(TEXT("Rocket"), Infos, {TEXT("Collar"), TEXT("Lamp")}, BeatSeconds);
	PartMotions = {Sway, Still, Still, Nod, Still, Still};
	Grounds = {{TEXT("Collar"), CollarColor, CollarFinish}};
	for (int32 Index = 0; Index < static_cast<int32>(UE_ARRAY_COUNT(Infos)); ++Index)
	{
		// 구멍 둘레의 큰 등 넷이 차례로 켜진다.
		Rings.Add({Index, 4, 13.4, 1.0, Twinkle, 0.5, {{TEXT("Lamp"), LampColor * 0.35f, LampColor * 0.35f, LampFinish}}});
	}
}
