#include "Game/GreatTreeComponent.h"

namespace
{
	/** 장치의 번호는 이 순서이다. */
	const FCubeMechanismInfo Infos[] = {
		{TEXT("Acorn"), TEXT("SM_Tree_PartAcorn"), TEXT("Acorn")},
		{TEXT("Leaf"), TEXT("SM_Tree_PartLeaf"), TEXT("Rustle")},
		{TEXT("Ladybug"), TEXT("SM_Tree_PartLadybug"), TEXT("March")},
		{TEXT("Woodpecker"), TEXT("SM_Tree_PartWoodpecker"), TEXT("Knock")},
		{TEXT("Blossom"), TEXT("SM_Tree_PartBlossom"), TEXT("Bloom")},
		{TEXT("Apple"), TEXT("SM_Tree_PartApple"), TEXT("Song")}
	};
	const TCHAR* const PieceNames[] = {TEXT("Grass"), TEXT("Litter"), TEXT("Pebbles"), TEXT("AcornLeaf"), TEXT("AcornNut"), TEXT("AcornCap"), TEXT("Twig"), TEXT("TwigLeaves"),
		TEXT("BugShell"), TEXT("BugSpots"), TEXT("PeckerBody"), TEXT("PeckerHead"), TEXT("PeckerBeak"), TEXT("BlossomStem"), TEXT("BlossomPetals"),
		TEXT("BlossomHeart"), TEXT("AppleLeaf"), TEXT("AppleBody"), TEXT("AppleShine")};
	constexpr double BeatSeconds = 60.0 / 88.0;	// Tools/make_tree_music.js의 BPM

	const FPuzzleFinish LeafFinish{0.f, 0.62f, 0.04f};
	const FPuzzleFinish PetalFinish{0.f, 0.5f, 0.06f};
	const FPuzzleFinish StoneFinish{0.f, 0.8f, 0.02f};
	const FPuzzleFinish GlossFinish{0.f, 0.22f, 0.06f};
}

UGreatTreeComponent::UGreatTreeComponent()
{
	using enum ENatureMotion;
	LoadAssets(TEXT("Tree"), Infos, PieceNames, BeatSeconds);

	Grounds = {
		{TEXT("Grass"), {0.05f, 0.19f, 0.03f}, LeafFinish},
		{TEXT("Litter"), {0.6f, 0.24f, 0.04f}, LeafFinish},
		{TEXT("Pebbles"), {0.3f, 0.26f, 0.2f}, StoneFinish}
	};
	Rings = {
		// 까딱이는 도토리
		{0, 8, 13.0, 1.1, Nod, 1.0, {
			{TEXT("AcornLeaf"), {0.1f, 0.32f, 0.05f}, {0.16f, 0.36f, 0.05f}, LeafFinish},
			{TEXT("AcornNut"), {0.45f, 0.2f, 0.05f}, {0.52f, 0.27f, 0.07f}, GlossFinish},
			{TEXT("AcornCap"), {0.2f, 0.1f, 0.04f}, {0.2f, 0.1f, 0.04f}, StoneFinish}
		}},
		// 새잎이 돋은 가지
		{1, 10, 12.4, 1.05, Sway, 1.0, {
			{TEXT("Twig"), {0.2f, 0.11f, 0.05f}, {0.2f, 0.11f, 0.05f}, StoneFinish},
			{TEXT("TwigLeaves"), {0.22f, 0.52f, 0.06f}, {0.34f, 0.56f, 0.07f}, LeafFinish}
		}},
		// 줄지어 걷는 무당벌레
		{2, 6, 20.5, 1.05, Orbit, 0.6, {
			{TEXT("BugShell"), {0.75f, 0.06f, 0.025f}, {0.85f, 0.3f, 0.03f}, GlossFinish},
			{TEXT("BugSpots"), {0.03f, 0.02f, 0.015f}, {0.03f, 0.02f, 0.015f}, GlossFinish}
		}},
		// 구멍을 쪼는 딱따구리
		{3, 6, 14.2, 1, Peck, 1.0, {
			{TEXT("PeckerBody"), {0.06f, 0.07f, 0.09f}, {0.2f, 0.3f, 0.08f}, PetalFinish},
			{TEXT("PeckerHead"), {0.8f, 0.05f, 0.03f}, {0.8f, 0.05f, 0.03f}, PetalFinish},
			{TEXT("PeckerBeak"), {0.5f, 0.45f, 0.35f}, {0.5f, 0.45f, 0.35f}, GlossFinish}
		}},
		// 차례로 벌어지는 꽃
		{4, 8, 12.4, 1.1, Bloom, 0.8, {
			{TEXT("BlossomStem"), {0.16f, 0.24f, 0.05f}, {0.16f, 0.24f, 0.05f}, LeafFinish},
			{TEXT("BlossomPetals"), {0.93f, 0.52f, 0.6f}, {0.94f, 0.72f, 0.76f}, PetalFinish},
			{TEXT("BlossomHeart"), {0.85f, 0.3f, 0.12f}, {0.85f, 0.3f, 0.12f}, PetalFinish}
		}},
		// 흔들리는 열매
		{5, 7, 12.6, 1.12, Nod, 1.1, {
			{TEXT("AppleLeaf"), {0.09f, 0.3f, 0.05f}, {0.09f, 0.3f, 0.05f}, LeafFinish},
			{TEXT("AppleBody"), {0.75f, 0.05f, 0.03f}, {0.82f, 0.34f, 0.05f}, GlossFinish},
			{TEXT("AppleShine"), {0.95f, 0.6f, 0.5f}, {0.95f, 0.8f, 0.5f}, GlossFinish}
		}}
	};
	PartMotions = {Nod, Sway, Still, Still, Nod, Nod};
}
