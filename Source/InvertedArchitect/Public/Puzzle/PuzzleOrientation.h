#pragma once

#include "Puzzle/PuzzleTypes.h"

/** 플레이어가 보는 방향을 기준으로 한 90도 회전. 큐브와 편향 화살표가 함께 쓴다. */
enum class EPuzzleTurn : uint8
{
	RollForward,	// 윗면이 카메라에서 먼 쪽으로
	RollBack,
	RollLeft,
	RollRight,
	TurnLeft,		// 수직축. 앞면이 왼쪽으로
	TurnRight
};

/** 화면 기준 회전과 큐브 기준 방향을 서로 바꾼다. */
struct INVERTEDARCHITECT_API FPuzzleOrientation
{
	/** 카메라에 가장 가까운 월드 축으로 맞춘 90도 회전. */
	static FQuat MakeTurn(EPuzzleTurn Turn, double CameraYawDegrees);

	/** 월드 방향이 큐브 기준으로 어느 축에 가장 가까운지 구한다. */
	static EPuzzleDir ToLocalDir(const FQuat& CubeRotation, const FVector& WorldDir);

	/** 이 시점에서 Move를 실행하는 회전을 찾는다. 바로 갈 수 없는 방향이면 비어 있다. */
	static TOptional<EPuzzleTurn> FindTurn(const FPuzzleMove& Move, EPuzzleDir CurrentBias, const FQuat& CubeRotation, double CameraYawDegrees);

	/** 축 방향 From을 To로 보내는, 축에 나란한 회전. */
	static FQuat Align(const FVector& From, const FVector& To);

	/** 누적 오차를 없애고 정확한 90도 단위 자세로 맞춘다. */
	static FQuat Snap(const FQuat& Rotation);
};
