#include "Game/WaterfallIslandComponent.h"

namespace
{
	/** 장치의 번호는 이 순서이다. */
	const FCubeMechanismInfo Infos[] = {
		{TEXT("Conch"), TEXT("SM_Island_PartConch"), TEXT("Pan")},
		{TEXT("Crab"), TEXT("SM_Island_PartCrab"), TEXT("Scuttle")},
		{TEXT("Turtle"), TEXT("SM_Island_PartTurtle"), TEXT("Drift")},
		{TEXT("Gull"), TEXT("SM_Island_PartGull"), TEXT("Breeze")},
		{TEXT("Hibiscus"), TEXT("SM_Island_PartHibiscus"), TEXT("Strum")},
		{TEXT("Palm"), TEXT("SM_Island_PartPalm"), TEXT("Song")}
	};
	const TCHAR* const PieceNames[] = {TEXT("Sand"), TEXT("Tufts"), TEXT("Shells"), TEXT("Scallop"), TEXT("ScallopRim"), TEXT("CrabBody"), TEXT("CrabEyes"), TEXT("TurtleSkin"),
		TEXT("TurtleShell"), TEXT("GullBody"), TEXT("GullBeak"), TEXT("GullWing"), TEXT("GullTip"), TEXT("HibiscusLeaf"), TEXT("HibiscusPetals"),
		TEXT("HibiscusHeart"), TEXT("Frond"), TEXT("Coconut")};
	constexpr double BeatSeconds = 60.0 / 112.0;	// Tools/make_island_music.js의 BPM

	const FPuzzleFinish LeafFinish{0.f, 0.62f, 0.04f};
	const FPuzzleFinish PetalFinish{0.f, 0.5f, 0.06f};
	const FPuzzleFinish StoneFinish{0.f, 0.8f, 0.02f};
	const FPuzzleFinish GlossFinish{0.f, 0.22f, 0.06f};
}

UWaterfallIslandComponent::UWaterfallIslandComponent()
{
	using enum ENatureMotion;
	LoadAssets(TEXT("Island"), Infos, PieceNames, BeatSeconds);

	Grounds = {
		{TEXT("Sand"), {0.72f, 0.55f, 0.32f}, StoneFinish},
		{TEXT("Tufts"), {0.13f, 0.34f, 0.05f}, LeafFinish},
		{TEXT("Shells"), {0.85f, 0.68f, 0.55f}, GlossFinish}
	};
	Rings = {
		// 까딱이는 조개
		{0, 9, 13.4, 1.15, Nod, 1.0, {
			{TEXT("Scallop"), {0.9f, 0.5f, 0.38f}, {0.9f, 0.78f, 0.62f}, GlossFinish},
			{TEXT("ScallopRim"), {0.75f, 0.34f, 0.26f}, {0.72f, 0.52f, 0.36f}, GlossFinish}
		}},
		// 옆으로 걷는 게
		{1, 6, 20.5, 1.05, Orbit, -0.8, {
			{TEXT("CrabBody"), {0.82f, 0.14f, 0.03f}, {0.85f, 0.32f, 0.05f}, GlossFinish},
			{TEXT("CrabEyes"), {0.03f, 0.02f, 0.015f}, {0.03f, 0.02f, 0.015f}, GlossFinish}
		}},
		// 모래를 기는 거북
		{2, 5, 20.5, 1.1, Orbit, 0.5, {
			{TEXT("TurtleSkin"), {0.32f, 0.42f, 0.14f}, {0.32f, 0.42f, 0.14f}, PetalFinish},
			{TEXT("TurtleShell"), {0.12f, 0.27f, 0.09f}, {0.3f, 0.2f, 0.07f}, GlossFinish}
		}},
		// 둥글게 나는 갈매기
		{3, 4, 20.5, 1, Fly, 1.1, {
			{TEXT("GullBody"), {0.88f, 0.88f, 0.85f}, {0.88f, 0.88f, 0.85f}, PetalFinish},
			{TEXT("GullBeak"), {0.92f, 0.5f, 0.05f}, {0.92f, 0.5f, 0.05f}, PetalFinish},
			{TEXT("GullWing"), {0.62f, 0.65f, 0.68f}, {0.62f, 0.65f, 0.68f}, PetalFinish, true},
			{TEXT("GullTip"), {0.05f, 0.05f, 0.06f}, {0.05f, 0.05f, 0.06f}, PetalFinish, true}
		}},
		// 차례로 벌어지는 히비스커스
		{4, 7, 12.4, 1.15, Bloom, 0.7, {
			{TEXT("HibiscusLeaf"), {0.05f, 0.26f, 0.05f}, {0.05f, 0.26f, 0.05f}, LeafFinish},
			{TEXT("HibiscusPetals"), {0.85f, 0.07f, 0.12f}, {0.92f, 0.42f, 0.06f}, PetalFinish},
			{TEXT("HibiscusHeart"), {0.95f, 0.75f, 0.2f}, {0.95f, 0.75f, 0.2f}, PetalFinish}
		}},
		// 바람에 흔들리는 야자 잎
		{5, 11, 12.6, 1, Sway, 0.8, {
			{TEXT("Frond"), {0.08f, 0.34f, 0.05f}, {0.13f, 0.4f, 0.06f}, LeafFinish}
		}},
		// 구멍을 두른 열매
		{5, 11, 12.8, 0.8, Hop, 0.3, {
			{TEXT("Coconut"), {0.2f, 0.09f, 0.035f}, {0.26f, 0.13f, 0.05f}, StoneFinish}
		}}
	};
	PartMotions = {Nod, Still, Still, Still, Sway, Sway};
}
