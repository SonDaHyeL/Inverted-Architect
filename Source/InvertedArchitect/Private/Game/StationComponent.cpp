#include "Game/StationComponent.h"

namespace
{
	/** 장치의 번호는 이 순서이다. */
	const FCubeMechanismInfo Infos[] = {
		{TEXT("Panel"), TEXT("SM_Station_PartPanel"), TEXT("Panel")},
		{TEXT("Sprout"), TEXT("SM_Station_PartSprout"), TEXT("Sprout")},
		{TEXT("Porthole"), TEXT("SM_Station_PartPorthole"), TEXT("Porthole")},
		{TEXT("Arm"), TEXT("SM_Station_PartArm"), TEXT("Arm")},
		{TEXT("Shuttle"), TEXT("SM_Station_PartShuttle"), TEXT("Shuttle")},
		{TEXT("Dock"), TEXT("SM_Station_PartDock"), TEXT("Dock")}
	};
	constexpr double BeatSeconds = 60.0 / 76.0;	// Tools/make_station_music.js의 BPM

	const FLinearColor CollarColor(0.05f, 0.25f, 0.62f);
	const FLinearColor LampColor(1.f, 0.72f, 0.3f);
	const FPuzzleFinish CollarFinish{0.6f, 0.3f, 0.04f};
	const FPuzzleFinish LampFinish{0.f, 0.3f, 1.2f};
}

UStationComponent::UStationComponent()
{
	using enum ENatureMotion;
	LoadAssets(TEXT("Station"), Infos, {TEXT("Collar"), TEXT("Lamp")}, BeatSeconds);
	PartMotions = {Nod, Sway, Still, Nod, Still, Turn};
	Grounds = {{TEXT("Collar"), CollarColor, CollarFinish}};
	for (int32 Index = 0; Index < static_cast<int32>(UE_ARRAY_COUNT(Infos)); ++Index)
	{
		// 정거장의 창처럼 돌아가며 켜진다.
		Rings.Add({Index, 8, 19.2, 0.9, Twinkle, 0.6, {{TEXT("Lamp"), LampColor * 0.35f, LampColor * 0.35f, LampFinish}}});
	}
}
