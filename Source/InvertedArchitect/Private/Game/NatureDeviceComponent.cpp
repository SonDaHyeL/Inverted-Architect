#include "Game/NatureDeviceComponent.h"

#include "Components/StaticMeshComponent.h"

namespace
{
	constexpr double BarBeats = 4.0;
	constexpr double HalfCell = 10.0;
	constexpr double PlantReach = 6.0;		// 뿌리에서 포기의 가운데까지
	constexpr float ShrinkSpeed = 5.f;		// 물이 닿을 때 움츠리는 빠르기
	constexpr float RegrowSpeed = 1.4f;
	constexpr double WaterLift = 4.0;		// 물 위로 떠오르는 높이

	/** 울린 뒤 Seconds가 지났을 때 남은 떨림. */
	double Ring(double Seconds, double Decay)
	{
		return FMath::Exp(-Seconds * Decay);
	}

	FVector Around(double Radius, double Degrees)
	{
		return FRotator(0, Degrees, 0).RotateVector(FVector(Radius, 0, 0));
	}

	/** 돌아다녀서 뿌리가 없는 것. */
	bool Roams(ENatureMotion Motion)
	{
		return Motion == ENatureMotion::Orbit || Motion == ENatureMotion::Fly;
	}
}

void UNatureDeviceComponent::BuildMechanism(int32 Index, FMechanism& Mechanism)
{
	// 돌려 놓아 면마다 달라 보이게 한다.
	const FRotator Turned(0, 90.0 * Index, 0);
	for (const FNatureGround& Ground : Grounds)
	{
		if (Ground.Mechanism == INDEX_NONE || Ground.Mechanism == Index)
		{
			AddPiece(Mechanism, Ground.Mesh, FVector::ZeroVector, Ground.Color, false, Ground.Finish)->SetRelativeRotation(Turned);
		}
	}
	Shrunk.SetNum(Rings.Num());
	for (int32 RingIndex = 0; RingIndex < Rings.Num(); ++RingIndex)
	{
		const FNatureRing& Plants = Rings[RingIndex];
		if (Plants.Mechanism != Index)
		{
			continue;
		}
		Shrunk[RingIndex].Init(0, Plants.Count);
		for (int32 Plant = 0; Plant < Plants.Count; ++Plant)
		{
			for (const FNaturePiece& Piece : Plants.Pieces)
			{
				for (int32 Side = 0; Side < (Piece.bWing ? 2 : 1); ++Side)
				{
					AddPiece(Mechanism, Piece.Mesh, FVector::ZeroVector, Plant % 2 ? Piece.OtherColor : Piece.Color, true, Piece.Finish);
				}
			}
		}
	}
}

double UNatureDeviceComponent::StayDry(const FMechanism& Mechanism, float& Amount, const FVector& Place) const
{
	const FTransform Root = Mechanism.Root->GetRelativeTransform();
	const bool bWet = WetCells.ContainsByPredicate([&Root, &Place](const FVector& Cell)
	{
		const FVector Local = Root.InverseTransformPositionNoScale(Cell);
		return FMath::Abs(Local.Z - HalfCell) < HalfCell * 0.5 && FMath::Max(FMath::Abs(Local.X - Place.X), FMath::Abs(Local.Y - Place.Y)) < HalfCell * 0.95;
	});
	Amount = FMath::FInterpConstantTo(Amount, bWet ? 1.f : 0.f, GetWorld()->GetDeltaSeconds(), bWet ? ShrinkSpeed : RegrowSpeed);
	return 1.0 - FMath::SmoothStep(0.f, 1.f, Amount);
}

double UNatureDeviceComponent::GetSpinDegrees(int32 Index, double Beat) const
{
	switch (PartMotions.IsValidIndex(Index) ? PartMotions[Index] : ENatureMotion::Still)
	{
	case ENatureMotion::Sway: return 14.0 * FMath::Sin(Beat * UE_DOUBLE_PI / BarBeats * 2.0);
	case ENatureMotion::Nod: return 10.0 * FMath::Sin(Beat * UE_DOUBLE_PI * 0.5);
	case ENatureMotion::Spin: return Beat * 90.0;
	case ENatureMotion::Turn: return Beat * 22.5;
	case ENatureMotion::Orbit: return Beat * 11.0;
	default: return 0;
	}
}

void UNatureDeviceComponent::Animate(int32 Index, FMechanism& Mechanism, double Beat)
{
	int32 Mover = 0;
	for (int32 RingIndex = 0; RingIndex < Rings.Num(); ++RingIndex)
	{
		const FNatureRing& Plants = Rings[RingIndex];
		if (Plants.Mechanism != Index)
		{
			continue;
		}
		for (int32 Plant = 0; Plant < Plants.Count; ++Plant)
		{
			const double Share = static_cast<double>(Plant) / Plants.Count;
			// 둘씩 번갈아 제 박자를 맡는다. 홀짝이 이어지지 않게 셋째마다 반 박 늦춘다.
			const double Late = (Plant % 2) + (Plant % 3 == 2 ? 0.5 : 0.0);
			const double Time = FMath::Frac((Beat - Late) / 2.0) * 2.0 * GetBeatSeconds();
			const double Home = 360.0 * Share - 90.0;	// 첫째가 위에 온다.
			double Degrees = Home;
			double Heading = Home;
			double Radius = Plants.Radius;
			double Height = 0;
			double Flap = 0;
			double Light = 0;
			FVector Scale(1.0);
			switch (Plants.Motion)
			{
			case ENatureMotion::Sway:
			{
				const double Breeze = FMath::Sin((Beat / BarBeats - 0.07 * Plant) * UE_DOUBLE_TWO_PI);
				Heading += 9.0 * Breeze * Plants.Strength;
				Scale = FVector(0.98 + 0.04 * Breeze, 1, 1);
				break;
			}
			case ENatureMotion::Nod:
				Heading += Plants.Strength * (13.0 * Ring(Time, 3.2) * FMath::Sin(Time * 13.0) + 3.0 * FMath::Sin(Beat * 0.9 + Plant));
				Light = 0.6 * Ring(Time, 5.0);
				break;
			case ENatureMotion::Hop:
			{
				const double Air = FMath::Clamp(Time / 0.34, 0.0, 1.0);
				Radius += 4.2 * Plants.Strength * FMath::Sin(Air * UE_DOUBLE_PI);
				const double Squash = 0.14 * Ring(FMath::Max(Time - 0.34, 0.0), 9.0) * (Air >= 1.0 ? 1.0 : 0.0);
				Scale = FVector(1.0 - Squash + 0.12 * FMath::Sin(Air * UE_DOUBLE_PI), 1.0 + Squash, 1);
				break;
			}
			case ENatureMotion::Bloom:
			{
				const double Wave = FMath::Pow(0.5 + 0.5 * FMath::Cos((Beat / BarBeats - Share) * UE_DOUBLE_TWO_PI), 2.0);
				Scale = FVector(0.94 + 0.08 * Wave, 0.8 + 0.35 * Plants.Strength * Wave, 1);
				Light = 0.35 * Wave;
				break;
			}
			case ENatureMotion::Peck:
			{
				const double Knock = Ring(FMath::Frac(Time / 0.17) * 0.17, 16.0) * (Time < 0.51 ? 1.0 : 0.0);
				Radius -= 2.6 * Plants.Strength * Knock;
				Heading += 4.0 * FMath::Sin(Beat * 0.7 + Plant * 2.0) * (1.0 - Knock);
				break;
			}
			case ENatureMotion::Orbit:
				Degrees += Beat * 11.0 * Plants.Strength;
				Radius += 1.2 * FMath::Sin(Beat * 0.9 + Plant * 2.1);
				Heading = Degrees + (Plants.Strength < 0 ? -90.0 : 90.0) + 9.0 * FMath::Sin(Beat * UE_DOUBLE_PI + Plant * 1.7);
				break;
			case ENatureMotion::Fly:
				Degrees += Beat * 13.0 * Plants.Strength;
				Radius += 1.6 * FMath::Sin(Beat * 0.9 + Plant * 2.1);
				Heading = Degrees + (Plants.Strength < 0 ? -90.0 : 90.0) + 12.0 * FMath::Sin(Beat * 1.3 + Plant);
				Height = 1.9;	// 지나가는 부품에 닿지 않게 낮게 편다.
				Flap = 13.0 + 12.0 * FMath::Sin((Beat * 2.0 + Plant * 0.3) * UE_DOUBLE_TWO_PI);
				break;
			case ENatureMotion::Spin:
				Heading += Beat * 90.0 * Plants.Strength * (Plant % 2 ? -1.0 : 1.0);
				break;
			case ENatureMotion::Turn:
				Degrees += 360.0 / Plants.Count * StepOnBeat(Beat) * Plants.Strength;
				Heading = Degrees;
				break;
			case ENatureMotion::Twinkle:
			{
				const double Wave = FMath::Pow(FMath::Max(FMath::Sin((Beat / BarBeats + Share * 3.0) * UE_DOUBLE_TWO_PI), 0.0), 2.0);
				Scale = FVector(0.85 + 0.25 * Wave);
				Light = 4.0 * Wave * Plants.Strength;
				break;
			}
			case ENatureMotion::Ripple:
			{
				// 모델이 이미 반지름 1의 고리이다. 멀리 갈수록 납작해진다.
				const double Out = FMath::Frac(Beat / BarBeats + Share);
				Radius = 0;
				Scale = FVector(FMath::Lerp(12.0, 28.0, Out), FMath::Lerp(12.0, 28.0, Out), FMath::Sin(Out * UE_DOUBLE_PI) + 0.01);
				break;
			}
			default:
				break;
			}

			double Dry = 1.0;
			const FVector Place = Around(Radius, Degrees);
			if (Roams(Plants.Motion))
			{
				Height += WaterLift * (1.0 - StayDry(Mechanism, Shrunk[RingIndex][Plant], Place));
			}
			else if (Plants.Motion != ENatureMotion::Ripple)
			{
				Dry = FMath::Max(StayDry(Mechanism, Shrunk[RingIndex][Plant], Around(Plants.Radius + (Plants.Motion == ENatureMotion::Spin ? 0.0 : PlantReach), Degrees)), 0.01);
			}
			const FQuat Facing = FRotator(0, Heading, 0).Quaternion();
			const FVector Root = Around(Plants.Radius, Degrees);
			const FVector Location = Roams(Plants.Motion) || Plants.Motion == ENatureMotion::Ripple ? Place + FVector(0, 0, Height) : Root + (Place - Root) * Dry;
			const bool bFlat = Plants.Motion == ENatureMotion::Ripple;
			for (const FNaturePiece& Piece : Plants.Pieces)
			{
				for (int32 Side = 0; Side < (Piece.bWing ? 2 : 1); ++Side)
				{
					UStaticMeshComponent* Mesh = Mechanism.Movers[Mover++];
					const double Mirror = Side ? -1.0 : 1.0;
					Mesh->SetRelativeLocationAndRotation(Location, Piece.bWing ? Facing * FQuat(FVector::XAxisVector, FMath::DegreesToRadians(Flap * Mirror)) : Facing);
					Mesh->SetRelativeScale3D(Scale * FVector(1, Piece.bWing ? Mirror : 1.0, 1) * (bFlat ? 1.0 : Plants.Size * Dry));
					if (Light > 0 || Plants.Motion == ENatureMotion::Twinkle)
					{
						SetColor(Mesh, (Plant % 2 ? Piece.OtherColor : Piece.Color) * static_cast<float>(1.0 + Light));
					}
				}
			}
		}
	}
}
