#include "Game/CelestialGlobeComponent.h"

#include "Components/StaticMeshComponent.h"

namespace
{
	enum class EGlobeMechanism : uint8
	{
		Stars,		// 번갈아 반짝이는 별
		Sun,		// 일렁이는 햇살
		Comets,		// 꼬리를 끌고 도는 혜성
		Saturn,		// 기울어 도는 고리와 위성
		Arrows,		// 차례로 쏘는 화살
		Moons		// 차고 기우는 달
	};

	/** EGlobeMechanism 순서. */
	const FCubeMechanismInfo Infos[] = {
		{TEXT("Star"), TEXT("SM_Globe_PartStar"), TEXT("Stars")},
		{TEXT("Sun"), TEXT("SM_Globe_PartSun"), TEXT("Sun")},
		{TEXT("Comet"), TEXT("SM_Globe_PartComet"), TEXT("Comet")},
		{TEXT("Saturn"), TEXT("SM_Globe_PartSaturn"), TEXT("Saturn")},
		{TEXT("Archer"), TEXT("SM_Globe_PartArcher"), TEXT("Archer")},
		{TEXT("Moon"), TEXT("SM_Globe_PartMoon"), TEXT("Moon")}
	};
	const TCHAR* const PieceNames[] = {TEXT("Twinkle"), TEXT("StarRing"), TEXT("Ray"), TEXT("SunRing"), TEXT("Comet"), TEXT("CometRing"), TEXT("BandInner"), TEXT("BandMiddle"), TEXT("BandOuter"),
		TEXT("Satellite"), TEXT("SaturnRing"), TEXT("Arrow"), TEXT("ZodiacRing"), TEXT("Crescent"), TEXT("HalfMoon"), TEXT("Gibbous"), TEXT("FullMoon"), TEXT("MoonDial"), TEXT("MoonRing")};
	constexpr double BeatSeconds = 60.0 / 84.0;	// Tools/make_globe_music.js의 BPM
	constexpr double BarBeats = 4.0;

	constexpr int32 NumBigStars = 5;
	constexpr int32 NumSmallStars = 10;
	constexpr int32 NumRays = 16;
	constexpr double CometSizes[] = {1.0, 0.8, 0.64};	// 모델의 반지름이 24라서 크기가 곧 도는 길이 된다.
	constexpr double CometSpeeds[] = {22.0, 31.0, 43.0};
	const TCHAR* const Bands[] = {TEXT("BandInner"), TEXT("BandMiddle"), TEXT("BandOuter")};
	constexpr int32 NumBands = UE_ARRAY_COUNT(Bands);
	constexpr int32 NumSatellites = 3;
	constexpr int32 NumArrows = 8;
	constexpr int32 NumMoons = 8;
	/** 위에서부터 시계 방향으로 삭, 초승, 상현, 상현망, 보름, 하현망, 하현, 그믐. 기우는 달은 모델을 반 바퀴 돌려 쓴다. */
	const TCHAR* const MoonPieces[] = {nullptr, TEXT("Crescent"), TEXT("HalfMoon"), TEXT("Gibbous"), TEXT("FullMoon"), TEXT("Gibbous"), TEXT("HalfMoon"), TEXT("Crescent")};
	constexpr double MoonRadius = 20.0;

	const FLinearColor StarColor(0.5f, 0.45f, 0.3f);
	const FLinearColor StarBright(5.f, 4.4f, 3.f);
	const FLinearColor RayColor(0.75f, 0.28f, 0.03f);
	const FLinearColor RayBright(4.5f, 2.f, 0.35f);
	const FLinearColor CometColors[] = {{0.7f, 1.5f, 2.2f}, {0.35f, 0.9f, 1.5f}, {0.8f, 1.f, 1.3f}};
	const FLinearColor BandColors[] = {{0.42f, 0.25f, 0.12f}, {0.72f, 0.52f, 0.28f}, {0.5f, 0.38f, 0.28f}};
	const FLinearColor MoonDark(0.12f, 0.13f, 0.17f);
	const FLinearColor MoonBright(2.2f, 2.3f, 2.6f);
	const FPuzzleFinish GlowFinish{0.2f, 0.3f, 0.3f};

	/** Seconds 전에 시작한 울림이 남은 정도. */
	double Ring(double Seconds, double Decay)
	{
		return Seconds < 0 ? 0 : FMath::Exp(-Seconds * Decay);
	}

	/** Length박마다 되풀이되는 At박째 이후로 흐른 박자 수. */
	double Since(double Beat, double At, double Length)
	{
		return FMath::Frac((Beat - At) / Length) * Length;
	}

	FVector Around(double Radius, double Degrees)
	{
		return FRotator(0, Degrees, 0).RotateVector(FVector(Radius, 0, 0));
	}
}

UCelestialGlobeComponent::UCelestialGlobeComponent()
{
	LoadAssets(TEXT("Globe"), Infos, PieceNames, BeatSeconds);
}

void UCelestialGlobeComponent::BuildMechanism(int32 Index, FMechanism& Mechanism)
{
	switch (static_cast<EGlobeMechanism>(Index))
	{
	case EGlobeMechanism::Stars:
		for (int32 Star = 0; Star < NumBigStars + NumSmallStars; ++Star)
		{
			AddPiece(Mechanism, TEXT("Twinkle"), FVector::ZeroVector, StarColor, true, GlowFinish);
		}
		AddPiece(Mechanism, TEXT("StarRing"), FVector::ZeroVector, Metal, false);
		break;
	case EGlobeMechanism::Sun:
		for (int32 Ray = 0; Ray < NumRays; ++Ray)
		{
			AddPiece(Mechanism, TEXT("Ray"), FVector::ZeroVector, RayColor, true, GlowFinish);
		}
		AddPiece(Mechanism, TEXT("SunRing"), FVector::ZeroVector, Metal, false);
		break;
	case EGlobeMechanism::Comets:
		for (const FLinearColor& Color : CometColors)
		{
			AddPiece(Mechanism, TEXT("Comet"), FVector::ZeroVector, Color, true, GlowFinish);
		}
		AddPiece(Mechanism, TEXT("CometRing"), FVector::ZeroVector, Metal, false);
		break;
	case EGlobeMechanism::Saturn:
		for (int32 Band = 0; Band < NumBands; ++Band)
		{
			AddPiece(Mechanism, Bands[Band], FVector::ZeroVector, BandColors[Band], true);
		}
		for (int32 Satellite = 0; Satellite < NumSatellites; ++Satellite)
		{
			AddPiece(Mechanism, TEXT("Satellite"), FVector::ZeroVector, Ivory, true);
		}
		AddPiece(Mechanism, TEXT("SaturnRing"), FVector::ZeroVector, Metal, false);
		break;
	case EGlobeMechanism::Arrows:
		for (int32 Arrow = 0; Arrow < NumArrows; ++Arrow)
		{
			AddPiece(Mechanism, TEXT("Arrow"), FVector::ZeroVector, Ivory, true)->SetRelativeRotation(FRotator(0, 360.0 * Arrow / NumArrows, 0));
		}
		AddPiece(Mechanism, TEXT("ZodiacRing"), FVector::ZeroVector, Metal, false);
		break;
	case EGlobeMechanism::Moons:
		for (int32 Moon = 0; Moon < NumMoons; ++Moon)
		{
			const FVector Location = Around(MoonRadius, 360.0 * Moon / NumMoons - 90.0);
			AddPiece(Mechanism, TEXT("MoonDial"), Location, Metal, false);
			if (MoonPieces[Moon])
			{
				AddPiece(Mechanism, MoonPieces[Moon], Location, MoonDark, true, GlowFinish)->SetRelativeRotation(FRotator(0, Moon > NumMoons / 2 ? 180 : 0, 0));
			}
		}
		AddPiece(Mechanism, TEXT("MoonRing"), FVector::ZeroVector, Metal, false);
		break;
	}
}

double UCelestialGlobeComponent::GetSpinDegrees(int32 Index, double Beat) const
{
	switch (static_cast<EGlobeMechanism>(Index))
	{
	case EGlobeMechanism::Stars: return Beat * 6.0;
	case EGlobeMechanism::Sun: return Beat * 9.0;
	case EGlobeMechanism::Comets: return Beat * -CometSpeeds[0];
	case EGlobeMechanism::Saturn: return Beat * 15.0;
	case EGlobeMechanism::Arrows: return 45.0 * StepOnBeat(Beat);
	default: return 0;
	}
}

void UCelestialGlobeComponent::Animate(int32 Index, FMechanism& Mechanism, double Beat)
{
	const TArray<UStaticMeshComponent*>& Movers = Mechanism.Movers;
	switch (static_cast<EGlobeMechanism>(Index))
	{
	case EGlobeMechanism::Stars:
		for (int32 Star = 0; Star < Movers.Num(); ++Star)
		{
			// 큰 별은 음이 울리는 첫 박과 한 박 반에, 작은 별은 사이사이에 반짝인다.
			const bool bBig = Star < NumBigStars;
			const int32 Each = bBig ? Star : Star - NumBigStars;
			const double At = bBig ? (Each % 2 ? 1.5 : 0.0) : Each * 0.8;
			const double Bright = Ring(Since(Beat, At, bBig ? BarBeats : BarBeats * 2.0) * BeatSeconds, 1.8);
			const double Degrees = bBig ? 72.0 * Each - 90.0 + Beat * 6.0 : 36.0 * Each - Beat * 3.0;
			Movers[Star]->SetRelativeLocationAndRotation(Around(bBig ? 17.0 : 24.0, Degrees), FRotator(0, Degrees, 0));
			Movers[Star]->SetRelativeScale3D(FVector(FVector2D((bBig ? 0.95 : 0.5) * (0.75 + 0.45 * Bright)), 1));
			SetColor(Movers[Star], FMath::Lerp(StarColor, StarBright, static_cast<float>(Bright)));
		}
		break;

	case EGlobeMechanism::Sun:
	{
		// 화음이 부푸는 마디 가운데에서 햇살이 가장 길다.
		const double Swell = 0.5 - 0.5 * FMath::Cos((Beat - 0.4) / BarBeats * UE_DOUBLE_TWO_PI);
		for (int32 Ray = 0; Ray < NumRays; ++Ray)
		{
			const double Flicker = FMath::Sin(Beat * 2.3 + Ray * 2.1);
			Movers[Ray]->SetRelativeRotation(FRotator(0, 360.0 * Ray / NumRays + GetSpinDegrees(Index, Beat), 0));
			Movers[Ray]->SetRelativeScale3D(FVector((Ray % 2 ? 0.76 : 0.9) + 0.12 * Swell + 0.025 * Flicker, 1, 1));
			SetColor(Movers[Ray], FMath::Lerp(RayColor, RayBright, static_cast<float>(0.12 + (Ray % 2 ? 0.35 : 0.6) * Swell)));
		}
		break;
	}

	case EGlobeMechanism::Comets:
		for (int32 Comet = 0; Comet < Movers.Num(); ++Comet)
		{
			// 모델은 가져올 때 뒤집혀서 음수로 돌아야 머리가 앞선다.
			Movers[Comet]->SetRelativeRotation(FRotator(0, 120.0 * Comet - Beat * CometSpeeds[Comet], 0));
			Movers[Comet]->SetRelativeScale3D(FVector(CometSizes[Comet], CometSizes[Comet], 1));
			const double Falling = Since(Beat, BarBeats, BarBeats * 2.0);	// 하프가 쏟아질 때 밝아진다.
			SetColor(Movers[Comet], CometColors[Comet] * static_cast<float>(0.5 + 1.6 * Ring(FMath::Max(Falling - 0.5 * Comet, 0.0) * BeatSeconds, 1.0)));
		}
		break;

	case EGlobeMechanism::Saturn:
		for (int32 Band = 0; Band < NumBands; ++Band)
		{
			// 고리마다 조금씩 늦게 기울기가 돌아간다.
			const FQuat Lean(FRotator(0, Beat * 30.0 - 25.0 * Band, 0));
			Movers[Band]->SetRelativeLocation(FVector(0, 0, 2.4));
			Movers[Band]->SetRelativeRotation(Lean * FQuat(FRotator(4.5, 0, 0)) * Lean.Inverse());
		}
		for (int32 Satellite = 0; Satellite < NumSatellites; ++Satellite)
		{
			const double Degrees = 120.0 * Satellite + Beat * (18.0 + 7.0 * Satellite);
			const double Beaten = Ring(FMath::Frac(Beat / BarBeats) * BarBeats * BeatSeconds, 3.0);
			Movers[NumBands + Satellite]->SetRelativeLocation(Around(26.0, Degrees));
			Movers[NumBands + Satellite]->SetRelativeScale3D(FVector(1.0 - 0.2 * Satellite + 0.35 * Beaten));
		}
		break;

	case EGlobeMechanism::Arrows:
		for (int32 Arrow = 0; Arrow < NumArrows; ++Arrow)
		{
			// 여덟 음에 맞춰 시위를 떠났다가 천천히 돌아온다.
			const double Time = Since(Beat, Arrow * 0.5, BarBeats) * BeatSeconds;
			const double Shot = FMath::Min(Time / 0.06, 1.0) * Ring(Time - 0.06, 1.7) * (Time < 0.06 ? 0.0 : 1.0) + (Time < 0.06 ? Time / 0.06 : 0.0);
			Movers[Arrow]->SetRelativeLocation(Around(3.4 * Shot, 360.0 * Arrow / NumArrows));
			SetColor(Movers[Arrow], FMath::Lerp(Ivory * 0.6f, GoldColor * 4.f, static_cast<float>(Shot)));
		}
		break;

	case EGlobeMechanism::Moons:
		for (int32 Moon = 0; Moon < Movers.Num(); ++Moon)
		{
			// 한 박마다 다음 달로 빛이 넘어가고, 보름에서 가장 밝다. 삭에는 빛이 없다.
			const double Away = FMath::Abs(Since(Beat, Moon + 1.0 - NumMoons * 0.5, NumMoons) - NumMoons * 0.5);
			const double Lit = FMath::SmoothStep(0.0, 1.0, FMath::Max(1.0 - Away / 1.6, 0.0));
			SetColor(Movers[Moon], FMath::Lerp(MoonDark, MoonBright, static_cast<float>(Lit * (Moon == 3 ? 1.0 : 0.65))));
		}
		break;
	}
}
