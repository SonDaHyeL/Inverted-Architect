#include "Game/CelestialGlobeComponent.h"

#include "Components/StaticMeshComponent.h"
#include "Game/PuzzleVisuals.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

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
	const TCHAR* const PieceNames[] = {TEXT("Twinkle"), TEXT("StarRing"), TEXT("Ray"), TEXT("SunRing"), TEXT("CometTrail"), TEXT("CometRing"), TEXT("Halo"), TEXT("BandInner"), TEXT("BandMiddle"), TEXT("BandOuter"),
		TEXT("Satellite"), TEXT("SaturnRing"), TEXT("Arrow"), TEXT("ZodiacRing"), TEXT("Crescent"), TEXT("HalfMoon"), TEXT("Gibbous"), TEXT("FullMoon"), TEXT("MoonDial"), TEXT("MoonRing")};
	constexpr double BeatSeconds = 60.0 / 84.0;	// Tools/make_globe_music.js의 BPM
	constexpr double BarBeats = 4.0;

	constexpr int32 NumBigStars = 5;
	constexpr int32 NumSmallStars = 10;
	constexpr int32 NumRays = 16;
	constexpr int32 NumComets = 3;
	constexpr double CometPaths[NumComets] = {24.0, 19.2, 15.0};
	constexpr double CometSizes[NumComets] = {3.6, 2.9, 2.3};
	constexpr double CometSpeeds[NumComets] = {30.0, 41.0, 56.0};
	constexpr double CometHeight = 2.6;
	constexpr double TrailRadius = 24.0;	// 꼬리 모델이 휘어진 반지름
	constexpr int32 NumSparks = 9;			// 혜성마다 흩날리는 불티
	constexpr double SparkSeconds = 1.5;
	constexpr int32 CometPieces = 3 + NumSparks;	// 머리, 빛, 꼬리, 불티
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
	const FLinearColor CometColors[] = {{0.35f, 0.85f, 1.8f}, {0.6f, 0.5f, 1.7f}, {0.3f, 1.3f, 1.3f}};
	const FLinearColor CometHead(9.f, 11.f, 14.f);
	const FLinearColor SunGlow(1.1f, 0.42f, 0.06f);
	const FLinearColor MoonGlow(0.35f, 0.42f, 0.65f);
	const FLinearColor StarGlow(0.9f, 0.7f, 0.35f);
	const FLinearColor ArrowGlow(1.8f, 1.f, 0.25f);
	const FLinearColor SatelliteGlow(1.2f, 0.8f, 0.4f);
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
}

UCelestialGlobeComponent::UCelestialGlobeComponent()
{
	LoadAssets(TEXT("Globe"), Infos, PieceNames, BeatSeconds);
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> GlowFinder(TEXT("/Game/Materials/M_Glow.M_Glow"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> HaloFinder(TEXT("/Game/Materials/M_Halo.M_Halo"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> TrailFinder(TEXT("/Game/Materials/M_Trail.M_Trail"));
	GlowMaterial = GlowFinder.Object;
	HaloMaterial = HaloFinder.Object;
	TrailMaterial = TrailFinder.Object;
}

bool UCelestialGlobeComponent::IsLightPart(FName PartId) const
{
	return PartId == TEXT("Comet") || PartId == TEXT("Star");
}

void UCelestialGlobeComponent::AddLight(FMechanism& Mechanism, const TCHAR* Piece, UMaterialInterface* Material, double Size)
{
	UStaticMeshComponent* Light = AddPiece(Mechanism, Piece, FVector(0, 0, 0.35), FLinearColor::Black, true);
	Light->SetRelativeScale3D(FVector(Size / 100.0));
	Light->SetMaterial(0, UMaterialInstanceDynamic::Create(Material, this));
	PuzzleVisuals::SetColor(Light, FLinearColor::Black);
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
		for (int32 Star = 0; Star < NumBigStars + NumSmallStars; ++Star)
		{
			AddLight(Mechanism, TEXT("Halo"), HaloMaterial, Star < NumBigStars ? 13.0 : 7.0);
		}
		AddPiece(Mechanism, TEXT("StarRing"), FVector::ZeroVector, Metal, false);
		break;
	case EGlobeMechanism::Sun:
		for (int32 Ray = 0; Ray < NumRays; ++Ray)
		{
			AddPiece(Mechanism, TEXT("Ray"), FVector::ZeroVector, RayColor, true, GlowFinish);
		}
		AddLight(Mechanism, TEXT("Halo"), HaloMaterial, 60.0);
		AddPiece(Mechanism, TEXT("SunRing"), FVector::ZeroVector, Metal, false);
		break;
	case EGlobeMechanism::Comets:
		for (int32 Comet = 0; Comet < NumComets; ++Comet)
		{
			const double Size = CometSizes[Comet];
			AddPiece(Mechanism, TEXT("Ball"), FVector::ZeroVector, CometHead, true, GlowFinish)->SetRelativeScale3D(FVector(Size * 0.62 / 100.0));
			AddLight(Mechanism, TEXT("Ball"), GlowMaterial, Size * 2.6);
			AddLight(Mechanism, TEXT("CometTrail"), TrailMaterial, 100.0);
			for (int32 Spark = 0; Spark < NumSparks; ++Spark)
			{
				AddLight(Mechanism, TEXT("Ball"), GlowMaterial, 1.0);
			}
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
		for (int32 Satellite = 0; Satellite < NumSatellites; ++Satellite)
		{
			AddLight(Mechanism, TEXT("Ball"), GlowMaterial, 7.0);
		}
		AddPiece(Mechanism, TEXT("SaturnRing"), FVector::ZeroVector, Metal, false);
		break;
	case EGlobeMechanism::Arrows:
		for (int32 Arrow = 0; Arrow < NumArrows; ++Arrow)
		{
			AddPiece(Mechanism, TEXT("Arrow"), FVector::ZeroVector, Ivory, true)->SetRelativeRotation(FRotator(0, 360.0 * Arrow / NumArrows, 0));
		}
		for (int32 Arrow = 0; Arrow < NumArrows; ++Arrow)
		{
			AddLight(Mechanism, TEXT("Ball"), GlowMaterial, 6.0);
		}
		AddPiece(Mechanism, TEXT("ZodiacRing"), FVector::ZeroVector, Metal, false);
		break;
	case EGlobeMechanism::Moons:
		for (int32 Moon = 0; Moon < NumMoons; ++Moon)
		{
			const FVector Location = PuzzleVisuals::Around(MoonRadius, 360.0 * Moon / NumMoons - 90.0);
			AddPiece(Mechanism, TEXT("MoonDial"), Location, Metal, false);
			if (MoonPieces[Moon])
			{
				AddPiece(Mechanism, MoonPieces[Moon], Location, MoonDark, true, GlowFinish)->SetRelativeRotation(FRotator(0, Moon > NumMoons / 2 ? 180 : 0, 0));
			}
		}
		for (int32 Moon = 1; Moon < NumMoons; ++Moon)
		{
			AddLight(Mechanism, TEXT("Halo"), HaloMaterial, 17.0);
			Mechanism.Movers.Last()->SetRelativeLocation(PuzzleVisuals::Around(MoonRadius, 360.0 * Moon / NumMoons - 90.0) + FVector(0, 0, 0.35));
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
		for (int32 Star = 0; Star < NumBigStars + NumSmallStars; ++Star)
		{
			// 큰 별은 음이 울리는 첫 박과 한 박 반에, 작은 별은 사이사이에 반짝인다.
			const bool bBig = Star < NumBigStars;
			const int32 Each = bBig ? Star : Star - NumBigStars;
			const double At = bBig ? (Each % 2 ? 1.5 : 0.0) : Each * 0.8;
			const double Bright = Ring(Since(Beat, At, bBig ? BarBeats : BarBeats * 2.0) * BeatSeconds, 1.8);
			const double Degrees = bBig ? 72.0 * Each - 90.0 + Beat * 6.0 : 36.0 * Each - Beat * 3.0;
			Movers[Star]->SetRelativeLocationAndRotation(PuzzleVisuals::Around(bBig ? 17.0 : 24.0, Degrees), FRotator(0, Degrees, 0));
			Movers[Star]->SetRelativeScale3D(FVector(FVector2D((bBig ? 0.95 : 0.5) * (0.75 + 0.45 * Bright)), 1));
			PuzzleVisuals::SetColor(Movers[Star], FMath::Lerp(StarColor, StarBright, static_cast<float>(Bright)));
			UStaticMeshComponent* Halo = Movers[NumBigStars + NumSmallStars + Star];
			Halo->SetRelativeLocation(Movers[Star]->GetRelativeLocation() + FVector(0, 0, 0.35));
			PuzzleVisuals::SetColor(Halo, StarGlow * static_cast<float>(0.12 + Bright));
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
			PuzzleVisuals::SetColor(Movers[Ray], FMath::Lerp(RayColor, RayBright, static_cast<float>(0.12 + (Ray % 2 ? 0.35 : 0.6) * Swell)));
		}
		PuzzleVisuals::SetColor(Movers[NumRays], SunGlow * static_cast<float>(0.35 + 0.9 * Swell));
		break;
	}

	case EGlobeMechanism::Comets:
		AnimateComets(Movers, Beat);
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
			Movers[NumBands + Satellite]->SetRelativeLocation(PuzzleVisuals::Around(26.0, Degrees));
			Movers[NumBands + Satellite]->SetRelativeScale3D(FVector(1.0 - 0.2 * Satellite + 0.35 * Beaten));
			UStaticMeshComponent* Glow = Movers[NumBands + NumSatellites + Satellite];
			Glow->SetRelativeLocation(PuzzleVisuals::Around(26.0, Degrees) + FVector(0, 0, 1.6));
			PuzzleVisuals::SetColor(Glow, SatelliteGlow * static_cast<float>(0.35 + Beaten));
		}
		break;

	case EGlobeMechanism::Arrows:
		for (int32 Arrow = 0; Arrow < NumArrows; ++Arrow)
		{
			// 여덟 음에 맞춰 시위를 떠났다가 천천히 돌아온다.
			const double Time = Since(Beat, Arrow * 0.5, BarBeats) * BeatSeconds;
			const double Shot = FMath::Min(Time / 0.06, 1.0) * Ring(Time - 0.06, 1.7) * (Time < 0.06 ? 0.0 : 1.0) + (Time < 0.06 ? Time / 0.06 : 0.0);
			Movers[Arrow]->SetRelativeLocation(PuzzleVisuals::Around(3.4 * Shot, 360.0 * Arrow / NumArrows));
			PuzzleVisuals::SetColor(Movers[Arrow], FMath::Lerp(Ivory * 0.6f, GoldColor * 4.f, static_cast<float>(Shot)));
			// 화살촉에 맺힌 빛
			UStaticMeshComponent* Glow = Movers[NumArrows + Arrow];
			Glow->SetRelativeLocation(PuzzleVisuals::Around(23.4 + 3.4 * Shot, 360.0 * Arrow / NumArrows) + FVector(0, 0, 1.2));
			PuzzleVisuals::SetColor(Glow, ArrowGlow * static_cast<float>(Shot * Shot));
		}
		break;

	case EGlobeMechanism::Moons:
		for (int32 Moon = 0; Moon < NumMoons - 1; ++Moon)
		{
			// 한 박마다 다음 달로 빛이 넘어가고, 보름에서 가장 밝다. 삭에는 빛이 없다.
			const double Away = FMath::Abs(Since(Beat, Moon + 1.0 - NumMoons * 0.5, NumMoons) - NumMoons * 0.5);
			const double Lit = FMath::SmoothStep(0.0, 1.0, FMath::Max(1.0 - Away / 1.6, 0.0));
			PuzzleVisuals::SetColor(Movers[Moon], FMath::Lerp(MoonDark, MoonBright, static_cast<float>(Lit * (Moon == 3 ? 1.0 : 0.65))));
			PuzzleVisuals::SetColor(Movers[NumMoons - 1 + Moon], MoonGlow * static_cast<float>(0.08 + Lit * (Moon == 3 ? 1.3 : 0.8)));
		}
		break;
	}
}

void UCelestialGlobeComponent::AnimateComets(const TArray<UStaticMeshComponent*>& Movers, double Beat)
{
	const double Time = Beat * BeatSeconds;
	for (int32 Comet = 0; Comet < NumComets; ++Comet)
	{
		const int32 First = Comet * CometPieces;
		const double Path = CometPaths[Comet];
		const auto DegreesAt = [Comet](double At) { return 120.0 * Comet - At / BeatSeconds * CometSpeeds[Comet]; };
		const double Degrees = DegreesAt(Time);
		const double Falling = Since(Beat, BarBeats, BarBeats * 2.0);	// 하프가 쏟아질 때 밝아진다.
		const float Bright = static_cast<float>(0.75 + 1.1 * Ring(FMath::Max(Falling - 0.5 * Comet, 0.0) * BeatSeconds, 1.0));

		const FVector Head = PuzzleVisuals::Around(Path, Degrees) + FVector(0, 0, CometHeight);
		Movers[First]->SetRelativeLocation(Head);
		Movers[First + 1]->SetRelativeLocation(Head);
		PuzzleVisuals::SetColor(Movers[First + 1], CometColors[Comet] * (1.3f * Bright));

		// 가져올 때 모델이 뒤집혀서, 음수로 돌면 꼬리가 뒤에 온다.
		UStaticMeshComponent* Trail = Movers[First + 2];
		Trail->SetRelativeLocationAndRotation(FVector(0, 0, CometHeight), FRotator(0, Degrees, 0));
		Trail->SetRelativeScale3D(FVector(Path / TrailRadius));
		PuzzleVisuals::SetColor(Trail, CometColors[Comet] * (1.6f * Bright));

		// 불티는 머리가 지나간 자리에서 태어나 길 밖으로 흩어지며 꺼진다.
		for (int32 Spark = 0; Spark < NumSparks; ++Spark)
		{
			const double Turn = Time / SparkSeconds + static_cast<double>(Spark) / NumSparks;
			const double Age = FMath::Frac(Turn);
			const double Chance = FMath::Frac(FMath::Sin(FMath::Fmod(FMath::Floor(Turn), 1000.0) * 12.99 + Spark * 78.23 + Comet * 37.7) * 43758.5);
			const double Born = DegreesAt(Time - Age * SparkSeconds);
			UStaticMeshComponent* Mesh = Movers[First + 3 + Spark];
			Mesh->SetRelativeLocation(PuzzleVisuals::Around(Path + (Chance - 0.5) * (1.5 + 5.0 * Age), Born - 5.0 * Age) + FVector(0, 0, CometHeight + (1.0 + 2.5 * FMath::Frac(Chance * 7.0)) * Age));
			Mesh->SetRelativeScale3D(FVector((1.0 + 0.9 * Chance) * (1.0 - 0.6 * Age) / 100.0));
			const double Twinkle = 0.65 + 0.35 * FMath::Sin(Time * 19.0 + Spark * 2.1);
			PuzzleVisuals::SetColor(Mesh, FMath::Lerp(FLinearColor(2.5f, 2.6f, 2.8f), CometColors[Comet] * 2.f, static_cast<float>(Age)) * static_cast<float>(FMath::Square(1.0 - Age) * Twinkle));
		}
	}
}
