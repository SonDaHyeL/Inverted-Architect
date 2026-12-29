#include "Game/SeasonsComponent.h"

namespace
{
	/** 장치의 번호는 이 순서이다. */
	const FCubeMechanismInfo Infos[] = {
		{TEXT("Blossom"), TEXT("SM_Seasons_PartBlossom"), TEXT("Petal")},
		{TEXT("Firefly"), TEXT("SM_Seasons_PartFirefly"), TEXT("Glow")},
		{TEXT("Maple"), TEXT("SM_Seasons_PartMaple"), TEXT("Rustle")},
		{TEXT("Bear"), TEXT("SM_Seasons_PartBear"), TEXT("Doze")},
		{TEXT("Snowflake"), TEXT("SM_Seasons_PartSnowflake"), TEXT("Frost")},
		{TEXT("Deer"), TEXT("SM_Seasons_PartDeer"), TEXT("Song")}
	};
	const TCHAR* const PieceNames[] = {TEXT("Grass"), TEXT("Collar"), TEXT("BlossomTwig"), TEXT("BlossomPetals"), TEXT("BlossomHeart"), TEXT("Blade"), TEXT("FlyBody"), TEXT("FlyGlow"), TEXT("FlyWing"),
		TEXT("MapleRing"), TEXT("CubFace"), TEXT("CubMuzzle"), TEXT("CubNose"), TEXT("Acorn"), TEXT("AcornCap"), TEXT("FlakeRing"), TEXT("Ice"), TEXT("DeerFace"), TEXT("DeerNose"), TEXT("Antler"), TEXT("Fir"), TEXT("Berry")};
	constexpr double BeatSeconds = 60.0 / 92.0;	// Tools/make_seasons_music.js의 BPM

	const FPuzzleFinish LeafFinish{0.f, 0.62f, 0.04f};
	const FPuzzleFinish PetalFinish{0.f, 0.5f, 0.08f};
	const FPuzzleFinish FurFinish{0.f, 0.75f, 0.04f};
	const FPuzzleFinish GlossFinish{0.f, 0.25f, 0.05f};
	const FPuzzleFinish IceFinish{0.1f, 0.15f, 0.25f};
	const FPuzzleFinish LampFinish{0.f, 0.4f, 1.6f};
	const FPuzzleFinish BrassFinish{0.9f, 0.3f, 0.04f};
	const FLinearColor Dark(0.03f, 0.018f, 0.012f);
}

USeasonsComponent::USeasonsComponent()
{
	using enum ENatureMotion;
	LoadAssets(TEXT("Seasons"), Infos, PieceNames, BeatSeconds);

	Grounds = {
		{TEXT("Collar"), {0.75f, 0.45f, 0.14f}, BrassFinish},
		{TEXT("Grass"), {0.3f, 0.5f, 0.1f}, LeafFinish, 0},
		{TEXT("Grass"), {0.09f, 0.32f, 0.04f}, LeafFinish, 1},
		{TEXT("Grass"), {0.72f, 0.32f, 0.04f}, LeafFinish, 2},
		{TEXT("Grass"), {0.5f, 0.16f, 0.03f}, LeafFinish, 3},
		{TEXT("Grass"), {0.75f, 0.84f, 0.95f}, PetalFinish, 4},
		{TEXT("Grass"), {0.85f, 0.88f, 0.92f}, PetalFinish, 5}
	};
	Rings = {
		// 봄: 차례로 벌어지는 벚꽃
		{0, 7, 12.4, 1.1, Bloom, 0.6, {
			{TEXT("BlossomTwig"), {0.2f, 0.38f, 0.07f}, {0.2f, 0.38f, 0.07f}, LeafFinish},
			{TEXT("BlossomPetals"), {0.92f, 0.42f, 0.54f}, {0.95f, 0.66f, 0.72f}, PetalFinish},
			{TEXT("BlossomHeart"), {0.95f, 0.62f, 0.1f}, {0.95f, 0.62f, 0.1f}, PetalFinish}
		}},
		// 여름: 풀잎 위를 나는 반딧불이
		{1, 9, 12.6, 1, Sway, 0.9, {
			{TEXT("Blade"), {0.1f, 0.36f, 0.04f}, {0.17f, 0.44f, 0.06f}, LeafFinish}
		}},
		{1, 4, 21, 1.05, Fly, 0.9, {
			{TEXT("FlyBody"), {0.12f, 0.06f, 0.03f}, {0.12f, 0.06f, 0.03f}, GlossFinish},
			{TEXT("FlyGlow"), {1.f, 0.72f, 0.12f}, {0.85f, 0.95f, 0.2f}, LampFinish},
			{TEXT("FlyWing"), {0.7f, 0.82f, 0.85f}, {0.7f, 0.82f, 0.85f}, GlossFinish, true}
		}},
		// 가을: 바람에 까딱이는 단풍잎
		{2, 8, 12.8, 1.05, Nod, 0.8, {
			{TEXT("MapleRing"), {0.78f, 0.13f, 0.02f}, {0.92f, 0.42f, 0.03f}, LeafFinish}
		}},
		// 겨울잠을 자는 새끼 곰과 모아 둔 도토리
		{3, 5, 20.2, 1.12, Bloom, 0.22, {
			{TEXT("CubFace"), {0.34f, 0.15f, 0.065f}, {0.42f, 0.2f, 0.085f}, FurFinish},
			{TEXT("CubMuzzle"), {0.82f, 0.6f, 0.4f}, {0.82f, 0.6f, 0.4f}, FurFinish},
			{TEXT("CubNose"), Dark, Dark, GlossFinish}
		}},
		{3, 10, 12.4, 0.9, Hop, 0.2, {
			{TEXT("Acorn"), {0.55f, 0.27f, 0.07f}, {0.62f, 0.34f, 0.1f}, GlossFinish},
			{TEXT("AcornCap"), {0.2f, 0.1f, 0.04f}, {0.2f, 0.1f, 0.04f}, FurFinish}
		}},
		// 겨울: 도는 눈꽃과 얼음 기둥
		{4, 6, 21, 1.05, Spin, 0.35, {
			{TEXT("FlakeRing"), {0.8f, 0.93f, 1.f}, {0.5f, 0.76f, 1.f}, IceFinish}
		}},
		{4, 9, 12.4, 0.95, Twinkle, 0.12, {
			{TEXT("Ice"), {0.45f, 0.75f, 0.95f}, {0.65f, 0.86f, 1.f}, IceFinish}
		}},
		// 전나무 가지 사이의 흰 사슴
		{5, 8, 12.4, 0.95, Sway, 0.6, {
			{TEXT("Fir"), {0.04f, 0.2f, 0.09f}, {0.06f, 0.26f, 0.11f}, LeafFinish},
			{TEXT("Berry"), {0.75f, 0.03f, 0.03f}, {0.75f, 0.03f, 0.03f}, GlossFinish}
		}},
		{5, 4, 21.4, 1.15, Nod, 0.45, {
			{TEXT("DeerFace"), {0.92f, 0.88f, 0.82f}, {0.92f, 0.88f, 0.82f}, FurFinish},
			{TEXT("DeerNose"), Dark, Dark, GlossFinish},
			{TEXT("Antler"), {0.85f, 0.52f, 0.16f}, {0.85f, 0.52f, 0.16f}, BrassFinish}
		}}
	};
	PartMotions = {Turn, Still, Sway, Nod, Turn, Nod};
}
