#include "Game/SeaTempleComponent.h"

namespace
{
	/** 장치의 번호는 이 순서이다. */
	const FCubeMechanismInfo Infos[] = {
		{TEXT("Amphora"), TEXT("SM_Temple_PartAmphora"), TEXT("Lyre")},
		{TEXT("Laurel"), TEXT("SM_Temple_PartLaurel"), TEXT("Deep")},
		{TEXT("StoneFish"), TEXT("SM_Temple_PartStoneFish"), TEXT("Bells")},
		{TEXT("Medal"), TEXT("SM_Temple_PartMedal"), TEXT("Drum")},
		{TEXT("Trident"), TEXT("SM_Temple_PartTrident"), TEXT("Choir")},
		{TEXT("Orb"), TEXT("SM_Temple_PartOrb"), TEXT("Song")}
	};
	constexpr double BeatSeconds = 60.0 / 80.0;	// Tools/make_temple_music.js의 BPM
}

USeaTempleComponent::USeaTempleComponent()
{
	using enum ENatureMotion;
	LoadAssets(TEXT("Temple"), Infos, {}, BeatSeconds);
	PartMotions = {Nod, Sway, Sway, Turn, Nod, Still};
}
