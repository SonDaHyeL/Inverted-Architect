#include "Game/SteamTrainComponent.h"

#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"

namespace
{
	enum class ETrainMechanism : uint8
	{
		Gauge,		// 압력계
		Wheel,		// 동륜
		Pistons,	// 차례로 밀고 당기는 피스톤 네 개
		Whistles,	// 김을 뿜는 호루라기
		Fire,		// 화덕의 불
		Lamp		// 전조등
	};

	/** ETrainMechanism 순서. */
	const FCubeMechanismInfo Infos[] = {
		{TEXT("Gauge"), TEXT("SM_Train_PartGauge"), TEXT("Banjo")},
		{TEXT("Wheel"), TEXT("SM_Train_PartWheel"), TEXT("Clack")},
		{TEXT("Piston"), TEXT("SM_Train_PartPiston"), TEXT("Chuff")},
		{TEXT("Whistle"), TEXT("SM_Train_PartWhistle"), TEXT("Organ")},
		{TEXT("Coal"), TEXT("SM_Train_PartCoal"), TEXT("Tune")},
		{TEXT("Lamp"), TEXT("SM_Train_PartLamp"), TEXT("Bass")}
	};
	const TCHAR* const PieceNames[] = {TEXT("Gauge"), TEXT("Needle"), TEXT("Wheel"), TEXT("Cylinder"), TEXT("PistonRod"), TEXT("Cam"), TEXT("Whistle"), TEXT("WhistleRing"),
		TEXT("Grate"), TEXT("Flame"), TEXT("Reflector"), TEXT("Ray"), TEXT("Lens")};
	constexpr double BeatSeconds = 60.0 / 126.0;	// Tools/make_train_music.js의 BPM

	constexpr int32 NumPistons = 4;
	constexpr int32 NumWhistles = 6;
	constexpr int32 NumFlames = 14;
	constexpr int32 NumRays = 12;
	constexpr double FaceDistance = 30.0;	// 큐브 중심에서 면까지
	constexpr double LampForward = 41.0;	// 보일러 앞 끝까지 전조등이 나가는 거리
	constexpr float HeadLightIntensity = 12.f;

	const FLinearColor RedPaint(0.32f, 0.02f, 0.012f);
	const FLinearColor SteamColor(0.75f, 0.78f, 0.8f);
	const FLinearColor EmberColor(0.9f, 0.13f, 0.01f);
	const FLinearColor FlameColor(4.5f, 1.6f, 0.15f);
	const FLinearColor RayColor(0.5f, 0.33f, 0.13f);
	const FLinearColor LightColor(6.f, 4.2f, 2.f);
	const FPuzzleFinish PaintFinish{0.f, 0.3f, 0.04f};
	const FPuzzleFinish SteamFinish{0.f, 1.f, 0.25f};
	const FPuzzleFinish FireFinish{0.f, 0.9f, 1.f};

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

USteamTrainComponent::USteamTrainComponent()
{
	LoadAssets(TEXT("Train"), Infos, PieceNames, BeatSeconds);
}

void USteamTrainComponent::BuildMechanism(int32 Index, FMechanism& Mechanism)
{
	const auto AddAround = [this, &Mechanism](const TCHAR* Piece, int32 Count, double Radius, const FLinearColor& Color, const FPuzzleFinish& Finish, double Offset = 0, bool bMoves = true)
	{
		for (int32 Each = 0; Each < Count; ++Each)
		{
			const double Degrees = 360.0 * Each / Count + Offset;
			AddPiece(Mechanism, Piece, Around(Radius, Degrees), Color, bMoves, Finish)->SetRelativeRotation(FRotator(0, Degrees, 0));
		}
	};
	switch (static_cast<ETrainMechanism>(Index))
	{
	case ETrainMechanism::Gauge:
		AddPiece(Mechanism, TEXT("Gauge"), FVector::ZeroVector, Ivory, false);
		AddPiece(Mechanism, TEXT("Needle"), FVector::ZeroVector, RedPaint, true, PaintFinish);
		break;
	case ETrainMechanism::Wheel:
		AddPiece(Mechanism, TEXT("Wheel"), FVector::ZeroVector, RedPaint, true, PaintFinish);
		break;
	case ETrainMechanism::Pistons:
		AddPiece(Mechanism, TEXT("Cam"), FVector::ZeroVector, Metal, true);
		AddAround(TEXT("PistonRod"), NumPistons, 0, Ivory, MetalFinish, 45);
		AddAround(TEXT("Cylinder"), NumPistons, 0, DarkMetal * 2.f, MetalFinish, 45);
		break;
	case ETrainMechanism::Whistles:
		AddPiece(Mechanism, TEXT("WhistleRing"), FVector::ZeroVector, DarkMetal * 2.f, false);
		AddAround(TEXT("Whistle"), NumWhistles, 12.6, Metal, MetalFinish, 30);
		AddAround(TEXT("Ball"), NumWhistles, 26, SteamColor, SteamFinish, 30);
		break;
	case ETrainMechanism::Fire:
		AddAround(TEXT("Flame"), NumFlames, 12, EmberColor, FireFinish);
		AddPiece(Mechanism, TEXT("Grate"), FVector::ZeroVector, DarkMetal, false);
		break;
	case ETrainMechanism::Lamp:
		AddAround(TEXT("Ray"), NumRays, 0, RayColor, MetalFinish);
		AddPiece(Mechanism, TEXT("Lens"), FVector::ZeroVector, LightColor, true, FireFinish);
		AddPiece(Mechanism, TEXT("Reflector"), FVector::ZeroVector, Metal, false);
		HeadLight = NewObject<UPointLightComponent>(GetOwner());
		HeadLight->SetMobility(EComponentMobility::Movable);
		HeadLight->SetupAttachment(Mechanism.Root);
		HeadLight->SetRelativeLocation(FVector(0, 0, 26));
		HeadLight->SetAttenuationRadius(120);
		HeadLight->SetCastShadows(false);
		HeadLight->SetLightColor(FLinearColor(1.f, 0.75f, 0.42f));
		HeadLight->SetIntensity(0);
		HeadLight->RegisterComponent();
		break;
	}
}

double USteamTrainComponent::GetSpinDegrees(int32 Index, double Beat) const
{
	switch (static_cast<ETrainMechanism>(Index))
	{
	case ETrainMechanism::Wheel:
	case ETrainMechanism::Pistons: return Beat * 90.0;	// 네 번 칙칙거리면 한 바퀴이다.
	case ETrainMechanism::Fire: return FMath::Sin(Beat * 0.7) * 6.0;
	default: return 0;
	}
}

void USteamTrainComponent::Animate(int32 Index, FMechanism& Mechanism, double Beat)
{
	const TArray<UStaticMeshComponent*>& Movers = Mechanism.Movers;
	switch (static_cast<ETrainMechanism>(Index))
	{
	case ETrainMechanism::Gauge:
	{
		// 밴조가 튕길 때마다 바늘이 튀고, 네 마디에 걸쳐 압력이 오르내린다.
		const double Pressure = 0.5 - 0.5 * FMath::Cos(Beat * UE_DOUBLE_PI / 8.0);
		const double Jump = Ring(FMath::Frac(Beat * 2.0) * 0.5 * GetBeatSeconds(), 9.0) * (FMath::Frac(Beat * 0.5) < 0.25 ? 16.0 : 8.0);
		Movers[0]->SetRelativeRotation(FRotator(0, 150.0 + 200.0 * Pressure + Jump, 0));
		break;
	}

	case ETrainMechanism::Wheel:
		Movers[0]->SetRelativeRotation(FRotator(0, GetSpinDegrees(Index, Beat), 0));
		break;

	case ETrainMechanism::Pistons:
		Movers[0]->SetRelativeRotation(FRotator(0, GetSpinDegrees(Index, Beat) + 45.0, 0));
		for (int32 Piston = 0; Piston < NumPistons; ++Piston)
		{
			// 캠의 볼록한 쪽이 지나갈 때 밀려나고, 그때마다 칙 하고 빛난다.
			const double Push = 0.5 + 0.5 * FMath::Cos((Beat - Piston) * UE_DOUBLE_PI * 0.5);
			const double Loud = Ring(Since(Beat, Piston, NumPistons) * GetBeatSeconds(), 6.0);
			Movers[Piston + 1]->SetRelativeLocation(Around(1.0 + 3.0 * Push, 45.0 + 90.0 * Piston));
			SetColor(Movers[Piston + 1 + NumPistons], FMath::Lerp(DarkMetal * 2.f, GoldColor * 4.f, static_cast<float>(Loud)));
		}
		break;

	case ETrainMechanism::Whistles:
		for (int32 Whistle = 0; Whistle < NumWhistles; ++Whistle)
		{
			// 화음을 누를 때마다 세 개씩 번갈아 김을 뿜는다. 김은 밖으로 밀려나며 부풀었다 사라진다.
			const double Age = Since(Beat, Whistle % 2 ? 2.5 : 0.0, 4.0);
			const double Life = FMath::Clamp(Age / 1.6, 0.0, 1.0);
			const double Degrees = 30.0 + 60.0 * Whistle;
			SetColor(Movers[Whistle], FMath::Lerp(Metal, GoldColor * 6.f, static_cast<float>(Ring(Age * GetBeatSeconds(), 2.5))));
			UStaticMeshComponent* Puff = Movers[Whistle + NumWhistles];
			Puff->SetRelativeLocation(Around(FMath::Lerp(20.0, 27.5, FMath::Sqrt(Life)), Degrees) + FVector(0, 0, 1.2));
			Puff->SetRelativeScale3D(FVector(0.05, 0.05, 0.03) * FMath::Max(FMath::Sin(Life * UE_DOUBLE_PI), 0.01));
		}
		break;

	case ETrainMechanism::Fire:
		for (int32 Flame = 0; Flame < NumFlames; ++Flame)
		{
			// 불꽃마다 다르게 일렁이고, 박자에 맞춰 다 함께 타오른다.
			const double Flicker = 0.5 + 0.3 * FMath::Sin(Beat * 7.3 + Flame * 2.4) + 0.2 * FMath::Sin(Beat * 12.1 + Flame * 4.1);
			const double Size = 0.62 + 0.34 * Flicker + 0.16 * Ring(FMath::Frac(Beat) * GetBeatSeconds(), 5.0);
			const double Side = Flame % 2 ? 1.0 : -1.0;
			Movers[Flame]->SetRelativeScale3D(FVector(Size, Side * (1.15 - 0.3 * Flicker), 1));
			Movers[Flame]->SetRelativeRotation(FRotator(0, 360.0 * Flame / NumFlames + 9.0 * FMath::Sin(Beat * 3.1 + Flame), 0));
			SetColor(Movers[Flame], FMath::Lerp(EmberColor, FlameColor, static_cast<float>(Flicker)));
		}
		break;

	case ETrainMechanism::Lamp:
	{
		// 보일러가 붙으면(네 번째) 그 앞 끝으로 나가고, 가운데는 렌즈가 막는다.
		const double Forward = FMath::Clamp(CaseSteps - 3.0, 0.0, 1.0);
		Mechanism.Root->SetRelativeLocation(Mechanism.Root->GetRelativeRotation().RotateVector(FVector(0, 0, FaceDistance + LampForward * Forward)));
		for (int32 Ray = 0; Ray < NumRays; ++Ray)
		{
			// 빛이 한 마디에 한 바퀴 돈다. 달리는 동안에는 모두 켜진다.
			const double Loud = FMath::Max(Ring(Since(Beat, Ray / 3.0, 4.0) * GetBeatSeconds(), 2.2), 0.55 * Open);
			SetColor(Movers[Ray], FMath::Lerp(RayColor, LightColor, static_cast<float>(Loud)));
		}
		UStaticMeshComponent* Lens = Movers[NumRays];
		Lens->SetVisibility(Forward > 0);
		Lens->SetRelativeScale3D(FVector(FMath::Max(Forward, 0.01)));
		SetColor(Lens, LightColor * static_cast<float>(0.25 + 0.75 * Open));
		HeadLight->SetIntensity(HeadLightIntensity * Open);
		break;
	}
	}
}
