#include "Puzzle/PuzzleOrientation.h"

namespace
{
	FVector NearestAxis(const FVector& Vector)
	{
		const FVector Abs = Vector.GetAbs();
		if (Abs.X >= Abs.Y && Abs.X >= Abs.Z)
		{
			return FVector(FMath::Sign(Vector.X), 0, 0);
		}
		return Abs.Y >= Abs.Z ? FVector(0, FMath::Sign(Vector.Y), 0) : FVector(0, 0, FMath::Sign(Vector.Z));
	}
}

FQuat FPuzzleOrientation::MakeTurn(EPuzzleTurn Turn, double CameraYawDegrees)
{
	const FVector Up = FVector::UpVector;
	const FVector Forward = NearestAxis(FRotator(0, CameraYawDegrees, 0).Vector());
	const FVector Right = FVector::CrossProduct(Up, Forward);
	switch (Turn)
	{
	case EPuzzleTurn::RollForward: return Align(Up, Forward);
	case EPuzzleTurn::RollBack: return Align(Up, -Forward);
	case EPuzzleTurn::RollLeft: return Align(Up, -Right);
	case EPuzzleTurn::RollRight: return Align(Up, Right);
	case EPuzzleTurn::TurnLeft: return Align(-Forward, -Right);
	case EPuzzleTurn::TurnRight: return Align(-Forward, Right);
	}
	checkNoEntry();
	return FQuat::Identity;
}

EPuzzleDir FPuzzleOrientation::ToLocalDir(const FQuat& CubeRotation, const FVector& WorldDir)
{
	const FVector Local = NearestAxis(CubeRotation.UnrotateVector(WorldDir));
	for (const EPuzzleDir Dir : AllPuzzleDirs)
	{
		if (FVector::DotProduct(Local, FVector(PuzzleDirToVector(Dir))) > 0.5)
		{
			return Dir;
		}
	}
	checkNoEntry();
	return EPuzzleDir::NegZ;
}

TOptional<EPuzzleTurn> FPuzzleOrientation::FindTurn(const FPuzzleMove& Move, EPuzzleDir CurrentBias, const FQuat& CubeRotation, double CameraYawDegrees)
{
	using enum EPuzzleTurn;
	const FVector BiasWorld = CubeRotation.RotateVector(FVector(PuzzleDirToVector(CurrentBias)));
	for (const EPuzzleTurn Turn : {RollForward, RollBack, RollLeft, RollRight, TurnLeft, TurnRight})
	{
		const FQuat Rotation = MakeTurn(Turn, CameraYawDegrees);
		const EPuzzleDir Result = Move.Kind == EPuzzleMoveKind::RotateBias
			? ToLocalDir(CubeRotation, Rotation.RotateVector(BiasWorld))
			: ToLocalDir(Rotation * CubeRotation, FVector::DownVector);
		if (Result == Move.NewDir)
		{
			return Turn;
		}
	}
	return {};
}

EPuzzleTurn FPuzzleOrientation::Opposite(EPuzzleTurn Turn)
{
	return static_cast<EPuzzleTurn>(static_cast<uint8>(Turn) ^ 1);	// 반대 회전끼리 나란히 선언되어 있다.
}

TOptional<FPuzzleDragTurn> FPuzzleOrientation::FindDragTurn(const FVector& Grab, const FVector2D& Drag, double CameraYawDegrees, TConstArrayView<FVector> SkippedAxes, TFunctionRef<FVector2D(const FVector&)> Project, double Strictness)
{
	using enum EPuzzleTurn;
	constexpr double Step = 0.01;
	const double MaxAngle = Strictness > 0 ? 60.0 : 85.0;	// 이보다 어긋난 방향으로는 돌리지 않는다.
	constexpr double MaxMargin = 16.0;	// 두 방향이 이만큼도 차이 나지 않으면 고르지 않는다.
	constexpr double MarginRatio = 0.35;	// 낮은 시점처럼 두 방향이 화면에서 가까우면 그만큼 너그럽게 본다.
	constexpr double SameDirection = 15.0;	// 이만큼 겹쳐 보이는 두 방향은 화면에서 크게 움직이는 쪽을 고른다.
	const auto AngleBetween = [](const FVector2D& A, const FVector2D& B)
	{
		return FMath::RadiansToDegrees(FMath::Acos(FMath::Clamp(FVector2D::DotProduct(A.GetSafeNormal(), B.GetSafeNormal()), -1.0, 1.0)));
	};
	double Best = 180.0;
	double Second = 180.0;
	TOptional<FPuzzleDragTurn> SecondTurn;
	TOptional<FPuzzleDragTurn> Result;
	for (const EPuzzleTurn Turn : {RollForward, RollBack, RollLeft, RollRight, TurnLeft, TurnRight})
	{
		const FVector Axis = MakeTurn(Turn, CameraYawDegrees).GetRotationAxis();
		if (SkippedAxes.ContainsByPredicate([&Axis](const FVector& Skipped) { return FMath::Abs(FVector::DotProduct(Axis, Skipped)) > 0.5; }))
		{
			continue;
		}
		const FVector2D PerRadian = (Project(Grab + FVector::CrossProduct(Axis, Grab) * Step) - Project(Grab)) / Step;
		const double Angle = AngleBetween(PerRadian, Drag);
		if (Angle < Best)
		{
			Second = Best;
			SecondTurn = Result;
			Best = Angle;
			Result = FPuzzleDragTurn{Turn, PerRadian};
		}
		else if (Angle < Second)
		{
			Second = Angle;
			SecondTurn = FPuzzleDragTurn{Turn, PerRadian};
		}
	}
	if (!Result || Best > MaxAngle)
	{
		return {};
	}
	if (SecondTurn)
	{
		const double Spread = AngleBetween(Result->ScreenPerRadian, SecondTurn->ScreenPerRadian);
		if (Spread < SameDirection && SecondTurn->ScreenPerRadian.Size() > Result->ScreenPerRadian.Size() * 1.5)
		{
			return SecondTurn;
		}
		const bool bClearWinner = Spread < SameDirection && Result->ScreenPerRadian.Size() > SecondTurn->ScreenPerRadian.Size() * 1.5;
		if (!bClearWinner && Second - Best < FMath::Min(MaxMargin, MarginRatio * Spread) * Strictness)
		{
			return {};
		}
	}
	return Result;
}

FQuat FPuzzleOrientation::Align(const FVector& From, const FVector& To)
{
	const double Dot = FVector::DotProduct(From, To);
	if (Dot > 0.5)
	{
		return FQuat::Identity;
	}
	if (Dot < -0.5)
	{
		// 180도는 축이 정해지지 않으므로 From과 직각인 축을 하나 고른다.
		return FQuat(FMath::Abs(From.X) > 0.5 ? FVector::YAxisVector : FVector::XAxisVector, UE_DOUBLE_PI);
	}
	return FQuat(FVector::CrossProduct(From, To).GetSafeNormal(), UE_DOUBLE_HALF_PI);
}

FQuat FPuzzleOrientation::Snap(const FQuat& Rotation)
{
	return FRotationMatrix::MakeFromXZ(NearestAxis(Rotation.GetAxisX()), NearestAxis(Rotation.GetAxisZ())).ToQuat();
}
