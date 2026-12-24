#include "Game/WatermillComponent.h"

namespace
{
	/** 장치의 번호는 이 순서이다. */
	const FCubeMechanismInfo Infos[] = {
		{TEXT("Swallow"), TEXT("SM_Watermill_PartSwallow"), TEXT("Chirp")},
		{TEXT("Frog"), TEXT("SM_Watermill_PartFrog"), TEXT("Croak")},
		{TEXT("Duck"), TEXT("SM_Watermill_PartDuck"), TEXT("Paddle")},
		{TEXT("Wheat"), TEXT("SM_Watermill_PartWheat"), TEXT("Field")},
		{TEXT("Pinwheel"), TEXT("SM_Watermill_PartPinwheel"), TEXT("Whirl")},
		{TEXT("Wheel"), TEXT("SM_Watermill_PartWheel"), TEXT("Song")}
	};
	const TCHAR* const PieceNames[] = {TEXT("Grass"), TEXT("Clover"), TEXT("Pebbles"), TEXT("SwallowBody"), TEXT("SwallowBelly"), TEXT("SwallowWing"), TEXT("FrogBody"), TEXT("FrogEyes"),
		TEXT("Ripple"), TEXT("DuckBody"), TEXT("DuckWing"), TEXT("DuckBill"), TEXT("WheatStalk"), TEXT("WheatEar"), TEXT("PinA"), TEXT("PinB"),
		TEXT("PinHub"), TEXT("Paddle"), TEXT("WheelRims")};
	constexpr double BeatSeconds = 60.0 / 100.0;	// Tools/make_watermill_music.js의 BPM

	const FPuzzleFinish LeafFinish{0.f, 0.62f, 0.04f};
	const FPuzzleFinish PetalFinish{0.f, 0.5f, 0.06f};
	const FPuzzleFinish StoneFinish{0.f, 0.8f, 0.02f};
	const FPuzzleFinish GlossFinish{0.f, 0.22f, 0.06f};
}

UWatermillComponent::UWatermillComponent()
{
	using enum ENatureMotion;
	LoadAssets(TEXT("Watermill"), Infos, PieceNames, BeatSeconds);

	Grounds = {
		{TEXT("Grass"), {0.1f, 0.22f, 0.025f}, LeafFinish},
		{TEXT("Clover"), {0.05f, 0.26f, 0.06f}, LeafFinish},
		{TEXT("Pebbles"), {0.36f, 0.33f, 0.28f}, StoneFinish}
	};
	Rings = {
		// 둥글게 나는 제비
		{0, 4, 20.5, 1, Fly, 1.0, {
			{TEXT("SwallowBody"), {0.02f, 0.05f, 0.16f}, {0.02f, 0.05f, 0.16f}, GlossFinish},
			{TEXT("SwallowBelly"), {0.8f, 0.6f, 0.45f}, {0.8f, 0.6f, 0.45f}, PetalFinish},
			{TEXT("SwallowWing"), {0.025f, 0.07f, 0.2f}, {0.025f, 0.07f, 0.2f}, GlossFinish, true}
		}},
		// 통통 뛰는 개구리
		{1, 8, 14.5, 0.95, Hop, 1.0, {
			{TEXT("FrogBody"), {0.13f, 0.42f, 0.04f}, {0.3f, 0.42f, 0.05f}, GlossFinish},
			{TEXT("FrogEyes"), {0.85f, 0.6f, 0.05f}, {0.85f, 0.6f, 0.05f}, GlossFinish}
		}},
		// 오리가 일으키는 물결
		{2, 2, 0.0, 1, Ripple, 1.0, {
			{TEXT("Ripple"), {0.2f, 0.5f, 0.55f}, {0.2f, 0.5f, 0.55f}, GlossFinish}
		}},
		// 줄지어 헤엄치는 오리
		{2, 5, 20.5, 0.95, Orbit, 1.0, {
			{TEXT("DuckBody"), {0.85f, 0.8f, 0.66f}, {0.85f, 0.55f, 0.1f}, PetalFinish},
			{TEXT("DuckWing"), {0.72f, 0.66f, 0.52f}, {0.7f, 0.4f, 0.06f}, PetalFinish},
			{TEXT("DuckBill"), {0.9f, 0.4f, 0.03f}, {0.9f, 0.4f, 0.03f}, PetalFinish}
		}},
		// 바람에 눕는 밀밭
		{3, 16, 12.4, 1, Sway, 1.0, {
			{TEXT("WheatStalk"), {0.35f, 0.32f, 0.06f}, {0.28f, 0.32f, 0.05f}, LeafFinish},
			{TEXT("WheatEar"), {0.8f, 0.5f, 0.09f}, {0.72f, 0.42f, 0.06f}, PetalFinish}
		}},
		// 제자리에서 도는 바람개비
		{4, 6, 20.5, 1, Spin, 1.0, {
			{TEXT("PinA"), {0.8f, 0.1f, 0.06f}, {0.08f, 0.35f, 0.65f}, PetalFinish},
			{TEXT("PinB"), {0.85f, 0.83f, 0.76f}, {0.85f, 0.83f, 0.76f}, PetalFinish},
			{TEXT("PinHub"), {0.9f, 0.6f, 0.08f}, {0.9f, 0.6f, 0.08f}, PetalFinish}
		}},
		// 박자마다 한 칸씩 도는 물받이
		{5, 12, 12.0, 1, Turn, 1.0, {
			{TEXT("Paddle"), {0.3f, 0.15f, 0.055f}, {0.24f, 0.11f, 0.04f}, StoneFinish}
		}},
		// 바퀴의 테
		{5, 1, 0.0, 1, Still, 1.0, {
			{TEXT("WheelRims"), {0.2f, 0.095f, 0.035f}, {0.2f, 0.095f, 0.035f}, StoneFinish}
		}}
	};
	PartMotions = {Still, Still, Still, Sway, Spin, Turn};
}
