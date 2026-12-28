#include "Game/WormholeComponent.h"

namespace
{
	/** 장치의 번호는 이 순서이다. */
	const FCubeMechanismInfo Infos[] = {
		{TEXT("Ring"), TEXT("SM_Wormhole_PartRing"), TEXT("Ring")},
		{TEXT("Crystal"), TEXT("SM_Wormhole_PartCrystal"), TEXT("Crystal")},
		{TEXT("Helmet"), TEXT("SM_Wormhole_PartHelmet"), TEXT("Helmet")},
		{TEXT("Sphere"), TEXT("SM_Wormhole_PartSphere"), TEXT("Sphere")},
		{TEXT("Needle"), TEXT("SM_Wormhole_PartNeedle"), TEXT("Needle")},
		{TEXT("Lens"), TEXT("SM_Wormhole_PartLens"), TEXT("Lens")}
	};
	constexpr double BeatSeconds = 60.0 / 84.0;	// Tools/make_wormhole_music.js의 BPM

	const FLinearColor CollarColor(0.75f, 0.45f, 0.1f);
	const FLinearColor LampColor(0.75f, 0.3f, 1.f);
	const FPuzzleFinish CollarFinish{0.6f, 0.3f, 0.04f};
	const FPuzzleFinish LampFinish{0.f, 0.3f, 1.2f};
}

UWormholeComponent::UWormholeComponent()
{
	using enum ENatureMotion;
	LoadAssets(TEXT("Wormhole"), Infos, {TEXT("Collar"), TEXT("Lamp")}, BeatSeconds);
	PartMotions = {Turn, Still, Nod, Orbit, Spin, Still};
	Grounds = {{TEXT("Collar"), CollarColor, CollarFinish}};
	for (int32 Index = 0; Index < static_cast<int32>(UE_ARRAY_COUNT(Infos)); ++Index)
	{
		// 빛이 구멍을 둘러 헤엄친다.
		Rings.Add({Index, 5, 19.2, 1.1, Orbit, 0.7, {{TEXT("Lamp"), LampColor * 0.35f, LampColor * 0.35f, LampFinish}}});
	}
}
