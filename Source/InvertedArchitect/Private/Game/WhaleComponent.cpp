#include "Game/WhaleComponent.h"

namespace
{
	/** 장치의 번호는 이 순서이다. */
	const FCubeMechanismInfo Infos[] = {
		{TEXT("Turtle"), TEXT("SM_Whale_PartTurtle"), TEXT("Harp")},
		{TEXT("Dolphin"), TEXT("SM_Whale_PartDolphin"), TEXT("Deep")},
		{TEXT("Puffer"), TEXT("SM_Whale_PartPuffer"), TEXT("Bells")},
		{TEXT("Ray"), TEXT("SM_Whale_PartRay"), TEXT("Pulse")},
		{TEXT("Calf"), TEXT("SM_Whale_PartCalf"), TEXT("Choir")},
		{TEXT("Narwhal"), TEXT("SM_Whale_PartNarwhal"), TEXT("Song")}
	};
	constexpr double BeatSeconds = 60.0 / 72.0;	// Tools/make_whale_music.js의 BPM
}

UWhaleComponent::UWhaleComponent()
{
	using enum ENatureMotion;
	LoadAssets(TEXT("Whale"), Infos, {}, BeatSeconds);
	PartMotions = {Sway, Nod, Nod, Sway, Sway, Nod};
}
