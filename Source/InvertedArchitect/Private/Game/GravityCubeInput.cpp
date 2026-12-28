// AGravityCubeManager: 끌어서 돌리기와 화면에서 고르기
#include "Game/GravityCubeManager.h"

#include "Components/StaticMeshComponent.h"
#include "Game/GravityCubeShared.h"

using namespace GravityCube;

namespace
{
	constexpr double DragCommitDegrees = 30.0;	// 여기를 넘으면 큐브가 다음 자세로 끌려가고, 놓으면 확정된다.
	constexpr double DragReleaseDegrees = 20.0;	// 넘었다가 이만큼 되돌리면 확정이 풀린다.
	constexpr double DragPull = 0.45;		// 확정되면 남은 각도 중 이만큼을 미리 돌아간다.
	constexpr double DragFollowSpeed = 14.0;	// 큐브가 손을 따라잡는 빠르기
	constexpr double DragMaxDegrees = 220.0;	// 아무리 빨리 끌어도 1초에 이만큼만 돈다. 무게가 느껴지게 한다.
	constexpr double TraceLength = 10000.0;
	constexpr double ArrowLength = 32.0;	// 유리 면에서 화살표 끝까지
	constexpr double ArrowGrabRadius = 11.0;	// 화살표보다 조금 넉넉하게 잡힌다.

	/** 목표를 부드럽게 따라가되, 정해진 빠르기를 넘지 않는다. */
	FQuat FollowHeavily(const FQuat& Current, const FQuat& Goal, float DeltaSeconds)
	{
		const double Angle = Current.AngularDistance(Goal);
		if (Angle < 1.e-4)
		{
			return Goal;
		}
		const double Step = FMath::Min(Angle * (1.0 - FMath::Exp(-DragFollowSpeed * DeltaSeconds)), FMath::DegreesToRadians(DragMaxDegrees) * DeltaSeconds);
		return FQuat::Slerp(Current, Goal, Step / Angle);
	}
}

bool AGravityCubeManager::BeginDrag(EPuzzleTurn Turn, bool bTurnBias, double CameraYawDegrees)
{
	const bool bChangeTurn = Stage == EStage::Dragging;
	if ((!bChangeTurn && !IsIdle()) || Session.IsCleared())
	{
		return false;
	}
	NoticeUntil = 0;
	if (bTurnBias && !CheckBiasUsable())
	{
		return false;
	}
	Drag = {ERequestType::Turn, Turn, bTurnBias, CameraYawDegrees};
	DragAngle = 0;
	DragSpeed = 0;
	bDragCommitted = false;
	if (!bChangeTurn)
	{
		TurnStart = CubeRotation;
		BiasStart = BiasRotation;
	}
	Stage = EStage::Dragging;
	return true;
}

void AGravityCubeManager::SetDragAngle(double Degrees)
{
	if (Stage != EStage::Dragging)
	{
		return;
	}
	DragAngle = FMath::Clamp(Degrees, -90.0, 90.0);
	bDragCommitted = FMath::Abs(DragAngle) >= (bDragCommitted ? DragReleaseDegrees : DragCommitDegrees);
}

void AGravityCubeManager::TickDrag(float DeltaSeconds)
{
	const double Shown = bDragCommitted ? FMath::Lerp(DragAngle, FMath::Sign(DragAngle) * 90.0, DragPull) : DragAngle;
	const FVector Axis = FPuzzleOrientation::MakeTurn(Drag.Turn, Drag.CameraYawDegrees).GetRotationAxis();
	const FQuat Turned(Axis, FMath::DegreesToRadians(Shown));
	// 편향 자세는 큐브 기준이다.
	const FQuat CubeGoal = Drag.bTurnBias ? TurnStart : Turned * TurnStart;
	const FQuat BiasGoal = Drag.bTurnBias ? TurnStart.Inverse() * Turned * TurnStart * BiasStart : BiasStart;
	const double Before = GetDraggedRadians();
	CubeRotation = FollowHeavily(CubeRotation, CubeGoal, DeltaSeconds);
	BiasRotation = FollowHeavily(BiasRotation, BiasGoal, DeltaSeconds);
	DragSpeed = DeltaSeconds > 0 ? FMath::Max(GetDraggedRadians() - Before, 0.0) / DeltaSeconds : 0;
}

double AGravityCubeManager::GetDraggedRadians() const
{
	return Drag.bTurnBias ? BiasStart.AngularDistance(BiasRotation) : TurnStart.AngularDistance(CubeRotation);
}

void AGravityCubeManager::EndDrag()
{
	if (Stage != EStage::Dragging)
	{
		return;
	}
	Stage = EStage::Idle;
	if (bDragCommitted)
	{
		const double Shown = GetDraggedRadians();
		if (DragAngle < 0)
		{
			Drag.Turn = FPuzzleOrientation::Opposite(Drag.Turn);
		}
		CubeRotation = TurnStart;
		BiasRotation = BiasStart;
		Execute(Drag);
		if (Stage == EStage::Turning)
		{
			TurnProgress = FMath::Min(Shown / UE_DOUBLE_HALF_PI, 1.0);
			StageDuration = FitTurnToBeat(TurnSeconds * FMath::Lerp(1.f, 0.5f, TurnProgress));
			// 놓는 순간의 빠르기를 이어받아 멈칫하지 않게 한다.
			TurnLaunch = FMath::Clamp(DragSpeed * StageDuration * LatchPoint / FMath::Max(UE_DOUBLE_HALF_PI - Shown, 0.01), 0.0, 3.0);
		}
		return;
	}
	Events.Reset();
	NextEvent = 0;
	TurnDelta = TurnStart * CubeRotation.Inverse();
	BiasDelta = BiasStart * BiasRotation.Inverse();
	StartTurning(RestoreSeconds);
}

bool AGravityCubeManager::TraceCube(const FVector& Origin, const FVector& Direction, FVector& OutNormal) const
{
	// 유리 상자보다 안쪽에 보이는 몸통이 먼저다. 몸통을 비껴가면 유리 면으로 본다.
	for (const double Shell : {CellSize * 1.0, 0.0})
	{
		const FVector Half = CubeRotation.RotateVector(GetHalfSize() - Shell).GetAbs();
		FVector Point;
		float Time = 0;
		if (FMath::LineExtentBoxIntersection(FBox(GetActorLocation() - Half, GetActorLocation() + Half), Origin, Origin + Direction * TraceLength, FVector::ZeroVector, Point, OutNormal, Time))
		{
			return true;
		}
	}
	return false;
}

FVector AGravityCubeManager::GetFaceCenter(const FVector& Normal) const
{
	return Normal * FVector::DotProduct(CubeRotation.UnrotateVector(Normal).GetAbs(), GetHalfSize());
}

FVector AGravityCubeManager::GetHalfSize() const
{
	return FVector(Session.GetLevel().GridSize) * CellSize * 0.5;
}

FVector AGravityCubeManager::GetBiasAxis() const
{
	return CubeRotation.RotateVector(DirVector(Session.GetState().BiasDir));
}

bool AGravityCubeManager::TraceBiasArrow(const FVector& Origin, const FVector& Direction) const
{
	if (!Session.GetLevel().NeedsBias(ShownPhase, ShownAssembled))
	{
		return false;
	}
	const FVector Axis = GetBiasAxis();
	const FVector Base = GetActorLocation() + GetFaceCenter(Axis);
	FVector OnRay, OnArrow;
	FMath::SegmentDistToSegmentSafe(Origin, Origin + Direction * TraceLength, Base, Base + Axis * ArrowLength, OnRay, OnArrow);
	if (FVector::Dist(OnRay, OnArrow) > ArrowGrabRadius)
	{
		return false;
	}
	// 몸통 뒤에 가려진 화살표는 잡히지 않는다.
	const FVector Half = CubeRotation.RotateVector(GetHalfSize() - CellSize).GetAbs();
	FVector Point, Normal;
	float Time = 0;
	return !FMath::LineExtentBoxIntersection(FBox(GetActorLocation() - Half, GetActorLocation() + Half), Origin, OnRay, FVector::ZeroVector, Point, Normal, Time);
}
