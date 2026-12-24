#include "Game/CoralReefComponent.h"

namespace
{
	/** 장치의 번호는 이 순서이다. */
	const FCubeMechanismInfo Infos[] = {
		{TEXT("Scallop"), TEXT("SM_Reef_PartScallop"), TEXT("Sway")},
		{TEXT("Seahorse"), TEXT("SM_Reef_PartSeahorse"), TEXT("Drift")},
		{TEXT("Starfish"), TEXT("SM_Reef_PartStarfish"), TEXT("Glint")},
		{TEXT("Clownfish"), TEXT("SM_Reef_PartClownfish"), TEXT("Dart")},
		{TEXT("Coral"), TEXT("SM_Reef_PartCoral"), TEXT("Swell")},
		{TEXT("Jellyfish"), TEXT("SM_Reef_PartJellyfish"), TEXT("Song")}
	};
	constexpr double BeatSeconds = 60.0 / 84.0;	// Tools/make_reef_music.js의 BPM
}

UCoralReefComponent::UCoralReefComponent()
{
	using enum ENatureMotion;
	LoadAssets(TEXT("Reef"), Infos, {}, BeatSeconds);
	// 면을 꾸미는 것은 USeaSceneComponent가 맡는다. 구멍 둘레에 고리로 두르면 손이나 촉수처럼 보인다.
	PartMotions = {Sway, Still, Spin, Nod, Still, Nod};
}
