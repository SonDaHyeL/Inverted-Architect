#include "Game/LighthouseComponent.h"

#include "Components/SpotLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
	enum class ELighthouseMechanism : uint8
	{
		Waves,		// 밀려왔다 물러나는 파도
		Compass,	// 바늘판이 흔들리는 나침반
		Bells,		// 차례로 치는 종
		Helm,		// 좌우로 꺾는 조타륜
		Fishes,		// 둥글게 헤엄치는 물고기
		Lens		// 등불을 둘러싼 렌즈
	};

	/** ELighthouseMechanism 순서. */
	const FCubeMechanismInfo Infos[] = {
		{TEXT("Shell"), TEXT("SM_Lighthouse_PartShell"), TEXT("Surf")},
		{TEXT("Compass"), TEXT("SM_Lighthouse_PartCompass"), TEXT("Harp")},
		{TEXT("Bell"), TEXT("SM_Lighthouse_PartBell"), TEXT("Bell")},
		{TEXT("Helm"), TEXT("SM_Lighthouse_PartHelm"), TEXT("Concertina")},
		{TEXT("Fish"), TEXT("SM_Lighthouse_PartFish"), TEXT("Bass")},
		{TEXT("Beacon"), TEXT("SM_Lighthouse_PartBeacon"), TEXT("Whistle")}
	};
	const TCHAR* const PieceNames[] = {TEXT("Wave"), TEXT("WaveFoam"), TEXT("WaveSpray"), TEXT("WaveSea"), TEXT("WaveRing"), TEXT("Dial"), TEXT("Rose"), TEXT("Needle"), TEXT("Bell"), TEXT("BellRing"), TEXT("Helm"),
		TEXT("Fish"), TEXT("Reef"), TEXT("LensRing"), TEXT("Prism"), TEXT("Lens"), TEXT("Beam")};
	constexpr double BeatSeconds = 60.0 / 132.0;	// Tools/make_lighthouse_music.js의 BPM
	constexpr double BarBeats = 3.0;

	constexpr int32 NumWaves = 8;
	constexpr int32 NumNeedles = 4;
	constexpr int32 NumBells = 6;
	constexpr int32 NumFishes = 7;
	constexpr int32 NumPrisms = 6;
	constexpr double FishRadius = 20.0;
	// 꼭대기 면에서 등실까지. Tools/make_lighthouse_meshes.js의 전망대와 같은 높이이다.
	constexpr double LensHeight = 22.0;
	constexpr double LensCenter = 15.0;
	constexpr double BeamDegreesPerBeat = 30.0;	// 네 마디에 한 바퀴
	constexpr double BeamLength = 2.3;
	constexpr float SpotIntensity = 900.f;

	const FLinearColor SeaBlue(0.015f, 0.12f, 0.22f);
	const FLinearColor DeepBlue(0.008f, 0.05f, 0.1f);
	const FLinearColor CrestBlue(0.05f, 0.34f, 0.5f);
	const FLinearColor FoamColor(0.72f, 0.86f, 0.9f);
	const FLinearColor RedPaint(0.32f, 0.02f, 0.012f);
	const FLinearColor WoodColor(0.16f, 0.06f, 0.02f);
	const FLinearColor GlassColor(0.3f, 0.36f, 0.34f);
	const FLinearColor LightColor(6.f, 4.4f, 2.2f);
	const FLinearColor BeamColor(1.f, 0.72f, 0.36f);
	const FLinearColor FishColors[] = {{0.7f, 0.2f, 0.03f}, {0.75f, 0.5f, 0.12f}, {0.08f, 0.35f, 0.5f}};
	const FPuzzleFinish PaintFinish{0.f, 0.3f, 0.04f};
	const FPuzzleFinish WaterFinish{0.35f, 0.18f, 0.06f};
	const FPuzzleFinish FoamFinish{0.f, 0.45f, 0.1f};
	const FPuzzleFinish GlassFinish{0.f, 0.08f, 0.1f};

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

ULighthouseComponent::ULighthouseComponent()
{
	LoadAssets(TEXT("Lighthouse"), Infos, PieceNames, BeatSeconds);
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> BeamFinder(TEXT("/Game/Materials/M_Beam.M_Beam"));
	BeamMaterial = BeamFinder.Object;
}

void ULighthouseComponent::BuildMechanism(int32 Index, FMechanism& Mechanism)
{
	const auto AddAround = [this, &Mechanism](const TCHAR* Piece, int32 Count, double Radius, const FLinearColor& Color, const FPuzzleFinish& Finish)
	{
		for (int32 Each = 0; Each < Count; ++Each)
		{
			const double Degrees = 360.0 * Each / Count;
			AddPiece(Mechanism, Piece, Around(Radius, Degrees), Color, true, Finish)->SetRelativeRotation(FRotator(0, Degrees, 0));
		}
	};
	switch (static_cast<ELighthouseMechanism>(Index))
	{
	case ELighthouseMechanism::Waves:
		AddAround(TEXT("Wave"), NumWaves, 0, SeaBlue, WaterFinish);
		AddAround(TEXT("WaveFoam"), NumWaves, 0, FoamColor, FoamFinish);
		AddAround(TEXT("WaveSpray"), NumWaves, 0, FoamColor, FoamFinish);
		AddPiece(Mechanism, TEXT("WaveSea"), FVector::ZeroVector, DeepBlue, true, WaterFinish);
		AddPiece(Mechanism, TEXT("WaveRing"), FVector::ZeroVector, Metal, false);
		break;
	case ELighthouseMechanism::Compass:
		AddPiece(Mechanism, TEXT("Rose"), FVector::ZeroVector, Metal, true);
		AddAround(TEXT("Needle"), NumNeedles, 0, Ivory, MetalFinish);
		AddPiece(Mechanism, TEXT("Dial"), FVector::ZeroVector, Ivory, false);
		break;
	case ELighthouseMechanism::Bells:
		AddAround(TEXT("Bell"), NumBells, 13.2, Metal, MetalFinish);
		AddPiece(Mechanism, TEXT("BellRing"), FVector::ZeroVector, DarkMetal * 2.f, false);
		break;
	case ELighthouseMechanism::Helm:
		AddPiece(Mechanism, TEXT("Helm"), FVector::ZeroVector, WoodColor * 2.f, true, PaintFinish);
		break;
	case ELighthouseMechanism::Fishes:
		for (int32 Fish = 0; Fish < NumFishes; ++Fish)
		{
			AddPiece(Mechanism, TEXT("Fish"), FVector::ZeroVector, FishColors[Fish % UE_ARRAY_COUNT(FishColors)], true, MetalFinish);
		}
		AddPiece(Mechanism, TEXT("Reef"), FVector::ZeroVector, SeaBlue, false, WaterFinish);
		break;
	case ELighthouseMechanism::Lens:
		AddAround(TEXT("Prism"), NumPrisms, 0, GlassColor, GlassFinish);
		AddPiece(Mechanism, TEXT("LensRing"), FVector::ZeroVector, Metal, false);

		Lantern = NewObject<USceneComponent>(GetOwner());
		Lantern->SetupAttachment(Mechanism.Root);
		Lantern->RegisterComponent();
		Lens = AddPiece(Mechanism, TEXT("Lens"), FVector::ZeroVector, LightColor, true, GlassFinish);
		Lens->AttachToComponent(Lantern, FAttachmentTransformRules::KeepRelativeTransform);
		for (int32 Side = 0; Side < 2; ++Side)
		{
			const FRotator Out(0, 180.0 * Side, 0);
			UStaticMeshComponent* Beam = AddPiece(Mechanism, TEXT("Beam"), FVector(0, 0, LensCenter), BeamColor, true);
			Beam->AttachToComponent(Lantern, FAttachmentTransformRules::KeepRelativeTransform);
			Beam->SetRelativeRotation(Out);
			Beam->SetRelativeScale3D(FVector(BeamLength, 1, 1));
			Beam->SetMaterial(0, UMaterialInstanceDynamic::Create(BeamMaterial, this));
			Beams.Add(Beam);

			USpotLightComponent* Light = NewObject<USpotLightComponent>(GetOwner());
			Light->SetMobility(EComponentMobility::Movable);
			Light->SetupAttachment(Lantern);
			Light->SetRelativeLocationAndRotation(FVector(0, 0, LensCenter) + Out.RotateVector(FVector(22, 0, 0)), FRotator(-6, Out.Yaw, 0));
			Light->SetIntensityUnits(ELightUnits::Candelas);
			Light->SetIntensity(0);
			Light->SetAttenuationRadius(1100);
			Light->SetInnerConeAngle(7);
			Light->SetOuterConeAngle(15);
			Light->SetCastShadows(false);
			Light->SetLightColor(BeamColor);
			Light->RegisterComponent();
			SpotLights.Add(Light);
		}
		break;
	}
}

double ULighthouseComponent::GetSpinDegrees(int32 Index, double Beat) const
{
	switch (static_cast<ELighthouseMechanism>(Index))
	{
	case ELighthouseMechanism::Compass:
	{
		// 마디의 첫 박마다 새 쪽을 가리키고, 흔들리다가 멈춘다.
		const double Bar = FMath::Floor(Beat / BarBeats);
		const auto Heading = [](double At) { return 55.0 * FMath::Sin(At * 1.9) + 25.0 * FMath::Sin(At * 0.7); };
		const double Time = FMath::Frac(Beat / BarBeats) * BarBeats * BeatSeconds;
		return FMath::Lerp(Heading(Bar - 1.0), Heading(Bar), 1.0 - FMath::Exp(-Time * 5.0) * FMath::Cos(Time * 12.0));
	}
	case ELighthouseMechanism::Helm:
		// 왈츠에 맞춰 두 마디씩 좌우로 꺾는다.
		return 62.0 * FMath::Sin(Beat * UE_DOUBLE_PI / (BarBeats * 2.0)) + 4.0 * FMath::Sin(Beat * UE_DOUBLE_TWO_PI);
	case ELighthouseMechanism::Lens: return Beat * BeamDegreesPerBeat;
	default: return 0;
	}
}

void ULighthouseComponent::Animate(int32 Index, FMechanism& Mechanism, double Beat)
{
	const TArray<UStaticMeshComponent*>& Movers = Mechanism.Movers;
	switch (static_cast<ELighthouseMechanism>(Index))
	{
	case ELighthouseMechanism::Waves:
		for (int32 Wave = 0; Wave < NumWaves; ++Wave)
		{
			// 두 마디마다 밀려오며 솟았다가 물러난다. 옆의 파도가 조금씩 뒤따른다.
			const double Time = FMath::Frac((Beat - 0.8 - 0.3 * (Wave % 4)) / (BarBeats * 2.0));
			const double Swell = 0.5 - 0.5 * FMath::Cos(Time * UE_DOUBLE_TWO_PI);
			const double Degrees = 360.0 * Wave / NumWaves + Beat * 4.0 + 13.0 * Swell;
			const FVector Size(FVector2D(0.88 + 0.13 * Swell), 0.45 + 0.75 * Swell);
			for (const int32 Piece : {Wave, NumWaves + Wave})
			{
				Movers[Piece]->SetRelativeRotation(FRotator(0, Degrees, 0));
				Movers[Piece]->SetRelativeScale3D(Size);
			}
			SetColor(Movers[Wave], FMath::Lerp(SeaBlue, CrestBlue, static_cast<float>(Swell)));
			SetColor(Movers[NumWaves + Wave], FMath::Lerp(CrestBlue, FoamColor, static_cast<float>(FMath::SmoothStep(0.15, 0.75, Swell))));

			// 가장 높이 솟을 때 물방울이 앞으로 튀었다가 물속으로 가라앉는다.
			const double Burst = FMath::Clamp((Time - 0.36) / 0.34, 0.0, 1.0);
			UStaticMeshComponent* Spray = Movers[NumWaves * 2 + Wave];
			Spray->SetVisibility(Burst > 0 && Burst < 1);
			Spray->SetRelativeRotation(FRotator(0, Degrees - 5.0 + 9.0 * Burst, 0));
			Spray->SetRelativeScale3D(FVector(FVector2D(0.94 + 0.08 * Burst), FMath::Max(1.5 * FMath::Sin(Burst * UE_DOUBLE_PI), 0.01)));
		}
		Movers[NumWaves * 3]->SetRelativeRotation(FRotator(0, Beat * -2.5, 0));
		break;

	case ELighthouseMechanism::Compass:
		for (int32 Piece = 0; Piece <= NumNeedles; ++Piece)
		{
			Movers[Piece]->SetRelativeRotation(FRotator(0, GetSpinDegrees(Index, Beat) + 90.0 * (Piece - 2), 0));	// 첫 바늘이 위를 본다.
		}
		SetColor(Movers[1], RedPaint * static_cast<float>(1.0 + 4.0 * Ring(FMath::Frac(Beat * 2.0) * 0.5 * BeatSeconds, 7.0)));
		break;

	case ELighthouseMechanism::Bells:
		for (int32 Bell = 0; Bell < NumBells; ++Bell)
		{
			// 마디마다 마주 보는 두 개씩 친다.
			const double Time = Since(Beat, Bell % 3 * BarBeats, BarBeats * 3.0) * BeatSeconds;
			const double Swing = 17.0 * Ring(Time, 0.9) * FMath::Sin(Time * 8.0);
			Movers[Bell]->SetRelativeRotation(FRotator(0, 360.0 * Bell / NumBells + Swing, 0));
			SetColor(Movers[Bell], FMath::Lerp(Metal, GoldColor * 7.f, static_cast<float>(Ring(Time, 2.2))));
		}
		break;

	case ELighthouseMechanism::Helm:
		Movers[0]->SetRelativeRotation(FRotator(0, GetSpinDegrees(Index, Beat), 0));
		break;

	case ELighthouseMechanism::Fishes:
		for (int32 Fish = 0; Fish < NumFishes; ++Fish)
		{
			const double Degrees = 360.0 * Fish / NumFishes + Beat * 14.0;
			const double Wag = FMath::Sin(Beat * UE_DOUBLE_PI + Fish * 1.7);
			Movers[Fish]->SetRelativeLocation(Around(FishRadius + 2.6 * FMath::Sin(Beat * 0.7 + Fish * 2.3), Degrees));
			Movers[Fish]->SetRelativeRotation(FRotator(0, Degrees + 13.0 * Wag, 0));
			Movers[Fish]->SetRelativeScale3D(FVector(1.0 + 0.16 * Ring(FMath::Frac(Beat / BarBeats) * BarBeats * BeatSeconds, 5.0)));
		}
		break;

	case ELighthouseMechanism::Lens:
	{
		const double Spin = GetSpinDegrees(Index, Beat);
		for (int32 Prism = 0; Prism < NumPrisms; ++Prism)
		{
			const double Degrees = 360.0 * Prism / NumPrisms + Spin;
			Movers[Prism]->SetRelativeRotation(FRotator(0, Degrees, 0));
			const double Bright = FMath::Pow(0.5 + 0.5 * FMath::Cos(FMath::DegreesToRadians(Degrees * 2.0 - Spin * 4.0)), 3.0);
			SetColor(Movers[Prism], FMath::Lerp(GlassColor, LightColor, static_cast<float>(Bright * 0.8)));
		}
		// 전망대가 놓이면(다섯 번째) 등명기가 등실로 올라가고, 다 되면 빛줄기가 뻗는다.
		const double Rise = FMath::SmoothStep(0.0, 1.0, FMath::Clamp(CaseSteps - 4.0, 0.0, 1.0));
		const double Lit = FMath::SmoothStep(0.0, 1.0, Open);
		Lantern->SetRelativeLocationAndRotation(FVector(0, 0, LensHeight * Rise), FRotator(0, Spin, 0));
		Lens->SetVisibility(Rise > 0);
		Lens->SetRelativeScale3D(FVector(FMath::Max(Rise, 0.01)));
		SetColor(Lens, FMath::Lerp(GlassColor, LightColor, static_cast<float>(0.15 * Rise + 0.85 * Lit)));
		for (int32 Side = 0; Side < Beams.Num(); ++Side)
		{
			Beams[Side]->SetVisibility(Lit > 0);
			Beams[Side]->SetRelativeScale3D(FVector(BeamLength * FMath::Max(Lit, 0.01), 1, 1));
			SetColor(Beams[Side], BeamColor * static_cast<float>(Lit));
			SpotLights[Side]->SetIntensity(SpotIntensity * Lit);
		}
		break;
	}
	}
}
