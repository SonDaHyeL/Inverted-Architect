#include "Game/ShipwreckComponent.h"

namespace
{
	/** 장치의 번호는 이 순서이다. */
	const FCubeMechanismInfo Infos[] = {
		{TEXT("Helm"), TEXT("SM_Wreck_PartHelm"), TEXT("Strings")},
		{TEXT("Anchor"), TEXT("SM_Wreck_PartAnchor"), TEXT("Deep")},
		{TEXT("Barrel"), TEXT("SM_Wreck_PartBarrel"), TEXT("Wood")},
		{TEXT("Bell"), TEXT("SM_Wreck_PartBell"), TEXT("Bell")},
		{TEXT("Key"), TEXT("SM_Wreck_PartKey"), TEXT("Squeeze")},
		{TEXT("Chest"), TEXT("SM_Wreck_PartChest"), TEXT("Song")}
	};
	constexpr double BeatSeconds = 60.0 / 84.0;	// Tools/make_wreck_music.js의 BPM
}

UShipwreckComponent::UShipwreckComponent()
{
	using enum ENatureMotion;
	LoadAssets(TEXT("Wreck"), Infos, {}, BeatSeconds);
	PartMotions = {Turn, Sway, Nod, Sway, Nod, Still};
}
