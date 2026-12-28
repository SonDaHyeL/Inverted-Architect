#include "Game/RoverComponent.h"

namespace
{
	/** 장치의 번호는 이 순서이다. */
	const FCubeMechanismInfo Infos[] = {
		{TEXT("Drill"), TEXT("SM_Rover_PartDrill"), TEXT("Drill")},
		{TEXT("Wheel"), TEXT("SM_Rover_PartWheel"), TEXT("Wheel")},
		{TEXT("Flag"), TEXT("SM_Rover_PartFlag"), TEXT("Flag")},
		{TEXT("Crystal"), TEXT("SM_Rover_PartCrystal"), TEXT("Crystal")},
		{TEXT("Dish"), TEXT("SM_Rover_PartDish"), TEXT("Dish")},
		{TEXT("Headlight"), TEXT("SM_Rover_PartHeadlight"), TEXT("Headlight")}
	};
	constexpr double BeatSeconds = 60.0 / 108.0;	// Tools/make_rover_music.js의 BPM

	const FLinearColor CollarColor(0.75f, 0.3f, 0.03f);
	const FLinearColor LampColor(1.f, 0.5f, 0.12f);
	const FPuzzleFinish CollarFinish{0.6f, 0.3f, 0.04f};
	const FPuzzleFinish LampFinish{0.f, 0.3f, 1.2f};
}

URoverComponent::URoverComponent()
{
	using enum ENatureMotion;
	LoadAssets(TEXT("Rover"), Infos, {TEXT("Collar"), TEXT("Lamp")}, BeatSeconds);
	PartMotions = {Spin, Turn, Sway, Still, Nod, Still};
	Grounds = {{TEXT("Collar"), CollarColor, CollarFinish}};
	for (int32 Index = 0; Index < static_cast<int32>(UE_ARRAY_COUNT(Infos)); ++Index)
	{
		// 등이 바퀴처럼 한 마디에 한 칸씩 돈다.
		Rings.Add({Index, 8, 19.2, 0.9, Turn, 0.5, {{TEXT("Lamp"), LampColor * 0.35f, LampColor * 0.35f, LampFinish}}});
	}
}
