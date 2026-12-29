#include "Game/RobotComponent.h"

namespace
{
	/** 장치의 번호는 이 순서이다. */
	const FCubeMechanismInfo Infos[] = {
		{TEXT("Hand"), TEXT("SM_Robot_PartHand"), TEXT("Hand")},
		{TEXT("Wrench"), TEXT("SM_Robot_PartWrench"), TEXT("Wrench")},
		{TEXT("Antenna"), TEXT("SM_Robot_PartAntenna"), TEXT("Antenna")},
		{TEXT("Heart"), TEXT("SM_Robot_PartHeart"), TEXT("Heart")},
		{TEXT("Key"), TEXT("SM_Robot_PartKey"), TEXT("Key")},
		{TEXT("Eye"), TEXT("SM_Robot_PartEye"), TEXT("Eye")}
	};
	constexpr double BeatSeconds = 60.0 / 88.0;	// Tools/make_robot_music.js의 BPM

	const FLinearColor CollarColor(0.72f, 0.16f, 0.16f);
	const FLinearColor LampColor(0.25f, 0.95f, 0.6f);
	const FPuzzleFinish CollarFinish{0.6f, 0.3f, 0.04f};
	const FPuzzleFinish LampFinish{0.f, 0.3f, 1.2f};
}

URobotComponent::URobotComponent()
{
	using enum ENatureMotion;
	LoadAssets(TEXT("Robot"), Infos, {TEXT("Collar"), TEXT("Lamp")}, BeatSeconds);
	PartMotions = {Nod, Nod, Sway, Still, Turn, Still};
	Grounds = {{TEXT("Collar"), CollarColor, CollarFinish}};
	for (int32 Index = 0; Index < static_cast<int32>(UE_ARRAY_COUNT(Infos)); ++Index)
	{
		// 등이 심장처럼 차례로 두근거린다.
		Rings.Add({Index, 6, 19.2, 1.0, Bloom, 0.6, {{TEXT("Lamp"), LampColor * 0.35f, LampColor * 0.35f, LampFinish}}});
	}
}
