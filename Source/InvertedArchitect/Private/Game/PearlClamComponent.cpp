#include "Game/PearlClamComponent.h"

namespace
{
	/** 장치의 번호는 이 순서이다. */
	const FCubeMechanismInfo Infos[] = {
		{TEXT("SandDollar"), TEXT("SM_Pearl_PartSandDollar"), TEXT("Harp")},
		{TEXT("Angelfish"), TEXT("SM_Pearl_PartAngelfish"), TEXT("Depth")},
		{TEXT("Nautilus"), TEXT("SM_Pearl_PartNautilus"), TEXT("Glimmer")},
		{TEXT("Crystal"), TEXT("SM_Pearl_PartCrystal"), TEXT("Beads")},
		{TEXT("Pearl"), TEXT("SM_Pearl_PartPearl"), TEXT("Choir")},
		{TEXT("Conch"), TEXT("SM_Pearl_PartConch"), TEXT("Song")}
	};
	constexpr double BeatSeconds = 60.0 / 92.0;	// Tools/make_pearl_music.js의 BPM
}

UPearlClamComponent::UPearlClamComponent()
{
	using enum ENatureMotion;
	LoadAssets(TEXT("Pearl"), Infos, {}, BeatSeconds);
	PartMotions = {Sway, Nod, Turn, Still, Sway, Turn};
}
