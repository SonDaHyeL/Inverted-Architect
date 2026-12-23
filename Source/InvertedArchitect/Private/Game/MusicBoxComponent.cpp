#include "Game/MusicBoxComponent.h"

#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"

namespace
{
	enum class EBoxMechanism : uint8
	{
		Bells,	// 네 귀퉁이의 종
		Key,	// 한 칸씩 풀리는 태엽 손잡이
		Comb,	// 차례로 튕기는 빗살
		Fan,	// 바람개비
		Disc,	// 돌기가 박힌 원판
		Dancer	// 춤추는 인형
	};

	/** EBoxMechanism 순서. */
	const FCubeMechanismInfo Infos[] = {
		{TEXT("Clapper"), TEXT("SM_Part_Bob"), TEXT("Bells")},
		{TEXT("Barrel"), TEXT("SM_Part_Barrel"), TEXT("Key")},
		{TEXT("Drum"), TEXT("SM_Part_Drum"), TEXT("Comb")},
		{TEXT("Fan"), TEXT("SM_Crystal"), TEXT("Pad")},
		{TEXT("Gear"), TEXT("SM_Gear"), TEXT("Bass")},
		{TEXT("Jewel"), TEXT("SM_Part_Jewel"), TEXT("Melody")}
	};
	const TCHAR* const PieceNames[] = {TEXT("Bell"), TEXT("BellRing"), TEXT("Key"), TEXT("Ratchet"), TEXT("Comb"), TEXT("Tine"), TEXT("Fan"), TEXT("FanRing"),
		TEXT("Disc"), TEXT("Studs"), TEXT("Turntable"), TEXT("DancerSkin"), TEXT("DancerDress"), TEXT("DancerHair")};
	constexpr double BeatSeconds = 60.0 / 100.0;	// Tools/make_box_music.js의 BPM

	constexpr int32 NumBells = 4;
	constexpr int32 TinesPerSide = 6;
	constexpr double StageLift = 6.0;		// 외장의 무대까지 인형이 올라가는 높이
	constexpr double FoldedSize = 0.36;		// 뚜껑 안에 접혀 있을 때의 키
	constexpr double DancerFeet = 0.9;		// 회전판의 두께
	constexpr float StageLightIntensity = 14.f;

	const FLinearColor Skin(0.42f, 0.24f, 0.16f);
	const FLinearColor Dress(0.5f, 0.09f, 0.13f);
	const FLinearColor Hair(0.05f, 0.022f, 0.012f);
	const FPuzzleFinish PorcelainFinish{0.f, 0.25f, 0.05f};

	/** 때린 뒤 Seconds가 지났을 때 남은 울림. */
	double Ring(double Seconds, double Decay)
	{
		return Seconds < 0 ? 0 : FMath::Exp(-Seconds * Decay);
	}
}

UMusicBoxComponent::UMusicBoxComponent()
{
	LoadAssets(TEXT("Box"), Infos, PieceNames, BeatSeconds);
}

void UMusicBoxComponent::BuildMechanism(int32 Index, FMechanism& Mechanism)
{
	switch (static_cast<EBoxMechanism>(Index))
	{
	case EBoxMechanism::Bells:
		AddPiece(Mechanism, TEXT("BellRing"), FVector::ZeroVector, DarkMetal * 2.f, false);
		for (int32 Bell = 0; Bell < NumBells; ++Bell)
		{
			AddPiece(Mechanism, TEXT("Bell"), FRotator(0, 45 + 90 * Bell, 0).RotateVector(FVector(19.2, 0, 0)), Metal, true);
		}
		break;
	case EBoxMechanism::Key:
		AddPiece(Mechanism, TEXT("Ratchet"), FVector::ZeroVector, Ivory * 0.6f, true);
		AddPiece(Mechanism, TEXT("Key"), FVector::ZeroVector, Metal, true);
		break;
	case EBoxMechanism::Comb:
		AddPiece(Mechanism, TEXT("Comb"), FVector::ZeroVector, DarkMetal * 2.f, false);
		for (int32 Tine = 0; Tine < TinesPerSide * 2; ++Tine)
		{
			// 위쪽 빗은 아래로, 아래쪽 빗은 위로 뻗는다.
			const bool bTop = Tine < TinesPerSide;
			const double Across = (Tine % TinesPerSide - (TinesPerSide - 1) * 0.5) * 5.0;
			UStaticMeshComponent* Made = AddPiece(Mechanism, TEXT("Tine"), FVector(Across, bTop ? -24 : 24, 0), Ivory, true);
			Made->SetRelativeScale3D(FVector(1, 0.72 + 0.045 * (bTop ? Tine : TinesPerSide * 2 - 1 - Tine), 1));
		}
		break;
	case EBoxMechanism::Fan:
		AddPiece(Mechanism, TEXT("FanRing"), FVector::ZeroVector, DarkMetal * 2.f, false);
		AddPiece(Mechanism, TEXT("Fan"), FVector::ZeroVector, Metal, true);
		break;
	case EBoxMechanism::Disc:
		AddPiece(Mechanism, TEXT("Disc"), FVector::ZeroVector, DarkMetal, true);
		AddPiece(Mechanism, TEXT("Studs"), FVector::ZeroVector, Ivory, true);
		break;
	case EBoxMechanism::Dancer:
		AddPiece(Mechanism, TEXT("Turntable"), FVector::ZeroVector, Metal, true);
		AddPiece(Mechanism, TEXT("DancerSkin"), FVector::ZeroVector, Skin, true, PorcelainFinish)->SetCastShadow(true);
		AddPiece(Mechanism, TEXT("DancerDress"), FVector::ZeroVector, Dress, true, PorcelainFinish)->SetCastShadow(true);
		AddPiece(Mechanism, TEXT("DancerHair"), FVector::ZeroVector, Hair, true, PorcelainFinish);
		StageLight = NewObject<UPointLightComponent>(GetOwner());
		StageLight->SetMobility(EComponentMobility::Movable);
		StageLight->SetupAttachment(Mechanism.Root);
		StageLight->SetRelativeLocation(FVector(22, 0, 40));
		StageLight->SetAttenuationRadius(90);
		StageLight->SetCastShadows(false);
		StageLight->SetLightColor(FLinearColor(1.f, 0.72f, 0.42f));
		StageLight->SetIntensity(0);
		StageLight->RegisterComponent();
		break;
	}
}

double UMusicBoxComponent::GetSpinDegrees(int32 Index, double Beat) const
{
	switch (static_cast<EBoxMechanism>(Index))
	{
	case EBoxMechanism::Key: return StepOnBeat(Beat) * 30.0;
	case EBoxMechanism::Comb: return Beat * 60.0;
	case EBoxMechanism::Fan: return Beat * 200.0;
	case EBoxMechanism::Disc: return Beat * 30.0;
	case EBoxMechanism::Dancer: return Beat * 60.0;	// 두 마디에 한 바퀴
	default: return 0;
	}
}

void UMusicBoxComponent::Animate(int32 Index, FMechanism& Mechanism, double Beat)
{
	const TArray<UStaticMeshComponent*>& Movers = Mechanism.Movers;
	const double Spin = GetSpinDegrees(Index, Beat);
	const auto Turn = [&Movers](int32 Mover, double Degrees) { Movers[Mover]->SetRelativeRotation(FRotator(0, Degrees, 0)); };
	switch (static_cast<EBoxMechanism>(Index))
	{
	case EBoxMechanism::Bells:
		for (int32 Bell = 0; Bell < NumBells; ++Bell)
		{
			// 음악에서는 두 마디(여섯 박)에 0, 3, 5박째에 울린다. 귀퉁이를 돌아가며 친다.
			constexpr double Strikes[] = {0, 3, 5};
			double Loud = 0;
			for (int32 Strike = 0; Strike < UE_ARRAY_COUNT(Strikes); ++Strike)
			{
				for (int32 Round = 0; Round < NumBells; ++Round)
				{
					if ((Round * UE_ARRAY_COUNT(Strikes) + Strike) % NumBells == Bell)
					{
						Loud = FMath::Max(Loud, Ring(FMath::Fmod(Beat - Strikes[Strike] - Round * 6.0 + 24.0 * 2, 24.0) * GetBeatSeconds(), 4.0));
					}
				}
			}
			Movers[Bell]->SetRelativeScale3D(FVector(1.0 + 0.14 * Loud));
			SetColor(Movers[Bell], FMath::Lerp(Metal, GoldColor * 7.f, static_cast<float>(Loud)));
		}
		break;

	case EBoxMechanism::Key:
		Turn(0, -Spin * 0.5);	// 톱니 24개라 한 박에 한 칸이다.
		Turn(1, Spin);
		break;

	case EBoxMechanism::Comb:
		for (int32 Tine = 0; Tine < Movers.Num(); ++Tine)
		{
			// 반박마다 하나씩, 위쪽을 다 튕기면 아래쪽으로 넘어간다.
			const double Age = FMath::Frac((Beat * 2.0 - Tine) / Movers.Num()) * Movers.Num() * 0.5 * GetBeatSeconds();
			const double Loud = Ring(Age, 6.0);
			Turn(Tine, (Tine < TinesPerSide ? 0.0 : 180.0) + 5.0 * Loud * FMath::Sin(Age * 90.0));
			SetColor(Movers[Tine], FMath::Lerp(Ivory * 0.6f, GoldColor * 9.f, static_cast<float>(Loud)));
		}
		break;

	case EBoxMechanism::Fan:
		Turn(0, Spin);
		break;

	case EBoxMechanism::Disc:
		Turn(0, Spin);
		Turn(1, Spin);
		break;

	case EBoxMechanism::Dancer:
	{
		// 무대는 다섯 번째로 붙는다. 뚜껑이 열리면 접혀 있던 인형이 일어선다.
		const double Lift = StageLift * FMath::Clamp(CaseSteps - 4.0, 0.0, 1.0);
		const double Rise = FMath::Clamp((Open - 0.35) / 0.65, 0.0, 1.0);
		const double Size = FMath::Lerp(FoldedSize, 1.0, FMath::SmoothStep(0.0, 1.0, Rise) + 0.12 * FMath::Sin(Rise * UE_DOUBLE_PI) * Rise);
		for (int32 Mover = 0; Mover < Movers.Num(); ++Mover)
		{
			Turn(Mover, Spin);
			Movers[Mover]->SetRelativeLocation(FVector(0, 0, Lift + (Mover > 0 ? DancerFeet : 0)));
			if (Mover > 0)
			{
				Movers[Mover]->SetRelativeScale3D(FVector(Size));
			}
		}
		StageLight->SetIntensity(StageLightIntensity * Open);
		break;
	}
	}
}
