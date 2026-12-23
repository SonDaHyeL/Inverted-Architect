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

/** 끌고 있는 방향에 맞는 회전. */
struct FPuzzleDragTurn
{
	EPuzzleTurn Turn = EPuzzleTurn::RollForward;

	/** 1라디안 돌 때 잡은 지점이 화면에서 움직이는 양. */
	FVector2D ScreenPerRadian = FVector2D::ZeroVector;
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

	/** 끌어서 돌릴 때 반대로 끌면 되는 회전. */
	static EPuzzleTurn Opposite(EPuzzleTurn Turn);

	/**
	 * 큐브 겉면의 한 점을 잡고 Drag만큼 끌 때, 그 점이 손을 가장 잘 따라오는 회전을 찾는다.
	 * 두 회전이 화면에서 비슷한 방향이라 어느 쪽인지 애매하면 비어 있다.
	 * @param Grab 큐브 중심에서 잡은 지점까지
	 * @param SkippedAxes 이 축으로 도는 회전은 고르지 않는다. 잡은 면의 방향을 넣으면 면이 제자리에서 맴돌지 않는다.
	 * @param Project 큐브 중심 기준 위치를 화면 위치로 바꾼다.
	 * @param Strictness 애매하다고 볼 범위의 배율. 0이면 애매해도 가까운 쪽을 고른다.
	 */
	static TOptional<FPuzzleDragTurn> FindDragTurn(const FVector& Grab, const FVector2D& Drag, double CameraYawDegrees, TConstArrayView<FVector> SkippedAxes, TFunctionRef<FVector2D(const FVector&)> Project, double Strictness = 1.0);

	/** 축 방향 From을 To로 보내는, 축에 나란한 회전. */
	static FQuat Align(const FVector& From, const FVector& To);

	/** 누적 오차를 없애고 정확한 90도 단위 자세로 맞춘다. */
	static FQuat Snap(const FQuat& Rotation);
};
