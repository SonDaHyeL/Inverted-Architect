#pragma once

#include "CoreMinimal.h"
#include "Game/CubeCaseComponent.h"
#include "Game/PuzzleCube.h"
#include "Game/PuzzleVisuals.h"
#include "Puzzle/PuzzleTypes.h"

/** AGravityCubeManager를 나누어 적은 파일들이 함께 쓰는 값. 한 파일만 쓰는 값은 그 파일에 있다. */
namespace GravityCube
{
	inline constexpr float CellSize = 20.f;
	inline constexpr float TurnSeconds = 0.75f;
	inline constexpr float RestoreSeconds = 0.45f;
	inline constexpr float LatchPoint = 0.88f;		// 회전 시간 중 딱 걸리는 시점
	inline constexpr float OpenSeconds = 1.6f;		// 탁자에 놓인 뒤 뚜껑이 열리는 시간
	inline constexpr float ExhibitSettle = 4.f;	// 모형의 물이 다 흐르고 장식이 다 자랄 때까지
	inline constexpr float FloorMarkWidth = 2.5f;
	inline constexpr float BiasMarkWidth = 2.f;
	inline constexpr int32 NumTrailGlows = 14;		// 빛 부품의 꼬리를 이루는 빛의 수
	inline constexpr int32 NumTrailSparks = 26;
	inline const FLinearColor Brass(0.95f, 0.42f, 0.03f);
	inline const FLinearColor Blue(0.02f, 0.35f, 1.f);
	inline const FLinearColor Assembled(0.3f, 0.27f, 0.22f);
	inline const FLinearColor SinksColor(0.05f, 0.75f, 0.25f);	// 다음 수에 들어갈 해치의 등
	inline const FLinearColor FrameColor(0.2f, 0.17f, 0.13f);
	inline const FLinearColor SeaFrameColor(0.5f, 0.3f, 0.12f);	// 바다 묶음의 유리 상자는 놋쇠로 둘렀다.
	inline const FLinearColor SpaceFrameColor(0.3f, 0.28f, 0.42f);
	inline const FLinearColor CandyFrameColor(0.62f, 0.3f, 0.3f);	// 과자 묶음은 분홍빛이 도는 구리로 둘렀다.
	inline const FLinearColor& GetFrameColor(const FPuzzleCube& Cube)
	{
		switch (Cube.Theme)
		{
		case EPuzzleTheme::Sea: return SeaFrameColor;
		case EPuzzleTheme::Space: return SpaceFrameColor;
		case EPuzzleTheme::Candy: return CandyFrameColor;
		default: return FrameColor;
		}
	}

	inline const FLinearColor& GravityColor(EPuzzleGravity Gravity)
	{
		return Gravity == EPuzzleGravity::Normal ? Brass : Blue;
	}

	inline FVector DirVector(EPuzzleDir Dir)
	{
		return FVector(PuzzleDirToVector(Dir));
	}
}
