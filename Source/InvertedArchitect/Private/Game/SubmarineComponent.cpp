#include "Game/SubmarineComponent.h"

namespace
{
	/** 장치의 번호는 이 순서이다. */
	const FCubeMechanismInfo Infos[] = {
		{TEXT("Valve"), TEXT("SM_Sub_PartValve"), TEXT("Ping")},
		{TEXT("Torpedo"), TEXT("SM_Sub_PartTorpedo"), TEXT("Bass")},
		{TEXT("Porthole"), TEXT("SM_Sub_PartPorthole"), TEXT("Vibes")},
		{TEXT("Gauge"), TEXT("SM_Sub_PartGauge"), TEXT("Gears")},
		{TEXT("Drill"), TEXT("SM_Sub_PartDrill"), TEXT("Pad")},
		{TEXT("Propeller"), TEXT("SM_Sub_PartPropeller"), TEXT("Song")}
	};
	constexpr double BeatSeconds = 60.0 / 100.0;	// Tools/make_sub_music.js의 BPM
}

USubmarineComponent::USubmarineComponent()
{
	using enum ENatureMotion;
	LoadAssets(TEXT("Sub"), Infos, {}, BeatSeconds);
	PartMotions = {Turn, Still, Still, Nod, Spin, Spin};
}
