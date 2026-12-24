#include "Game/PondComponent.h"

namespace
{
	/** 장치의 번호는 이 순서이다. */
	const FCubeMechanismInfo Infos[] = {
		{TEXT("LilyPad"), TEXT("SM_Pond_PartLilyPad"), TEXT("Dew")},
		{TEXT("Cattail"), TEXT("SM_Pond_PartCattail"), TEXT("Reeds")},
		{TEXT("Snail"), TEXT("SM_Pond_PartSnail"), TEXT("Stroll")},
		{TEXT("Koi"), TEXT("SM_Pond_PartKoi"), TEXT("Shoal")},
		{TEXT("Dragonfly"), TEXT("SM_Pond_PartDragonfly"), TEXT("Skim")},
		{TEXT("Lotus"), TEXT("SM_Pond_PartLotus"), TEXT("Song")}
	};
	const TCHAR* const PieceNames[] = {TEXT("Moss"), TEXT("Duckweed"), TEXT("Pebbles"), TEXT("Pad"), TEXT("PadVeins"), TEXT("Bud"), TEXT("ReedStem"), TEXT("ReedHead"), TEXT("SnailBody"),
		TEXT("SnailShell"), TEXT("Ripple"), TEXT("KoiBody"), TEXT("KoiMarks"), TEXT("FlyBody"), TEXT("FlyWing"), TEXT("PetalOut"), TEXT("PetalIn"),
		TEXT("Stamens")};
	constexpr double BeatSeconds = 60.0 / 76.0;	// Tools/make_pond_music.js의 BPM

	const FPuzzleFinish LeafFinish{0.f, 0.62f, 0.04f};
	const FPuzzleFinish PetalFinish{0.f, 0.5f, 0.06f};
	const FPuzzleFinish StoneFinish{0.f, 0.8f, 0.02f};
	const FPuzzleFinish GlossFinish{0.f, 0.22f, 0.06f};
}

UPondComponent::UPondComponent()
{
	using enum ENatureMotion;
	LoadAssets(TEXT("Pond"), Infos, PieceNames, BeatSeconds);

	Grounds = {
		{TEXT("Moss"), {0.035f, 0.17f, 0.07f}, LeafFinish},
		{TEXT("Duckweed"), {0.2f, 0.42f, 0.06f}, LeafFinish},
		{TEXT("Pebbles"), {0.24f, 0.27f, 0.27f}, StoneFinish}
	};
	Rings = {
		// 물방울에 흔들리는 연잎
		{0, 7, 12.4, 1.05, Nod, 0.7, {
			{TEXT("Pad"), {0.06f, 0.3f, 0.07f}, {0.1f, 0.36f, 0.08f}, GlossFinish},
			{TEXT("PadVeins"), {0.24f, 0.5f, 0.14f}, {0.24f, 0.5f, 0.14f}, LeafFinish},
			{TEXT("Bud"), {0.9f, 0.4f, 0.52f}, {0.92f, 0.75f, 0.75f}, PetalFinish}
		}},
		// 바람에 눕는 부들
		{1, 14, 12.2, 1, Sway, 1.2, {
			{TEXT("ReedStem"), {0.12f, 0.3f, 0.05f}, {0.16f, 0.34f, 0.06f}, LeafFinish},
			{TEXT("ReedHead"), {0.2f, 0.08f, 0.025f}, {0.26f, 0.11f, 0.035f}, StoneFinish}
		}},
		// 느릿느릿 도는 달팽이
		{2, 5, 20.0, 1.05, Orbit, 0.3, {
			{TEXT("SnailBody"), {0.5f, 0.38f, 0.22f}, {0.36f, 0.3f, 0.2f}, GlossFinish},
			{TEXT("SnailShell"), {0.55f, 0.26f, 0.08f}, {0.62f, 0.46f, 0.2f}, GlossFinish}
		}},
		// 잉어가 일으키는 물결
		{3, 3, 0.0, 1, Ripple, 1.0, {
			{TEXT("Ripple"), {0.12f, 0.45f, 0.48f}, {0.12f, 0.45f, 0.48f}, GlossFinish}
		}},
		// 둥글게 헤엄치는 잉어
		{3, 6, 20.5, 1, Orbit, 1.2, {
			{TEXT("KoiBody"), {0.88f, 0.84f, 0.76f}, {0.9f, 0.38f, 0.05f}, GlossFinish},
			{TEXT("KoiMarks"), {0.82f, 0.12f, 0.03f}, {0.88f, 0.82f, 0.7f}, GlossFinish}
		}},
		// 물 위를 스치는 잠자리
		{4, 5, 20.5, 1, Fly, -1.3, {
			{TEXT("FlyBody"), {0.05f, 0.32f, 0.45f}, {0.6f, 0.1f, 0.04f}, GlossFinish},
			{TEXT("FlyWing"), {0.5f, 0.72f, 0.78f}, {0.8f, 0.62f, 0.45f}, GlossFinish, true}
		}},
		// 바깥 꽃잎
		{5, 10, 12.6, 1, Bloom, 1.0, {
			{TEXT("PetalOut"), {0.85f, 0.28f, 0.42f}, {0.9f, 0.42f, 0.54f}, PetalFinish}
		}},
		// 안쪽 꽃잎
		{5, 10, 12.0, 1, Bloom, 1.0, {
			{TEXT("PetalIn"), {0.93f, 0.62f, 0.68f}, {0.95f, 0.75f, 0.78f}, PetalFinish}
		}},
		// 꽃술
		{5, 1, 0.0, 1, Still, 1.0, {
			{TEXT("Stamens"), {0.95f, 0.6f, 0.08f}, {0.95f, 0.6f, 0.08f}, PetalFinish}
		}}
	};
	PartMotions = {Nod, Sway, Still, Still, Still, Sway};
}
