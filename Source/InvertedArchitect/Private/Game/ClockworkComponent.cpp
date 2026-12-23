#include "Game/ClockworkComponent.h"

#include "Components/AudioComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Game/PuzzleVisuals.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Puzzle/PuzzleOrientation.h"
#include "Sound/SoundBase.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
	constexpr float RevealSeconds = 0.6f;
	constexpr float FadeInSpeed = 2.5f;
	constexpr float FadeOutSpeed = 6.f;
	constexpr double PinRadius = 20.0;
	constexpr double HandLift = 3.5;		// 외장 시계판의 두께
	constexpr double FinaleTurns = 3.0;		// 완성할 때 긴바늘이 도는 바퀴 수
	constexpr double StartMinutes = 7.0;	// 시계판이 깨어날 때 긴바늘 자리

	const FLinearColor Metal(0.6f, 0.33f, 0.1f);
	const FLinearColor DarkMetal(0.1f, 0.075f, 0.05f);
	const FLinearColor Ivory(0.75f, 0.62f, 0.42f);
	const FLinearColor GoldColor(1.f, 0.6f, 0.05f);
	const FLinearColor HandInk(0.012f, 0.009f, 0.008f);
	const FPuzzleFinish MetalFinish{0.95f, 0.32f, 0.05f};

	/** 박자마다 한 칸씩 튀듯이 넘어간다. 살짝 지나쳤다가 돌아온다. */
	double Step(double Beat)
	{
		const double Time = FMath::Frac(Beat) * UClockworkComponent::BeatSeconds;
		return FMath::Floor(Beat) - FMath::Exp(-Time * 30.0) * FMath::Cos(Time * 60.0);
	}
}

UClockworkComponent::UClockworkComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

	for (const TCHAR* Name : {TEXT("Escape"), TEXT("Anchor"), TEXT("Comb"), TEXT("Balance"), TEXT("Spring"), TEXT("GearBig"), TEXT("GearSmall"),
		TEXT("Pendulum"), TEXT("Scale"), TEXT("Dial"), TEXT("HandLong"), TEXT("HandShort")})
	{
		const ConstructorHelpers::FObjectFinder<UStaticMesh> Finder(*FString::Printf(TEXT("/Game/Meshes/SM_Clock_%s.SM_Clock_%s"), Name, Name));
		Pieces.Add(Name, Finder.Object);
	}
	for (const TCHAR* Name : {TEXT("Tick"), TEXT("MusicBox"), TEXT("Balance"), TEXT("Gears"), TEXT("Pendulum"), TEXT("Melody")})
	{
		const ConstructorHelpers::FObjectFinder<USoundBase> Finder(*FString::Printf(TEXT("/Game/Audio/S_Clock_%s.S_Clock_%s"), Name, Name));
		Layers.Add(Finder.Object);
	}
	static ConstructorHelpers::FObjectFinder<USoundBase> ChimeFinder(TEXT("/Game/Audio/S_Clock_Chime.S_Clock_Chime"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> BallFinder(TEXT("/Game/Meshes/SM_Ball.SM_Ball"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> SurfaceFinder(TEXT("/Game/Materials/M_Surface.M_Surface"));
	ChimeSound = ChimeFinder.Object;
	Pieces.Add(TEXT("Ball"), BallFinder.Object);
	SurfaceMaterial = SurfaceFinder.Object;
}

UStaticMeshComponent* UClockworkComponent::AddPiece(FMechanism& Mechanism, const TCHAR* Mesh, const FVector& Location, const FLinearColor& Color, bool bMoves)
{
	UStaticMeshComponent* Piece = PuzzleVisuals::AddMesh(Pieces[Mesh], Mechanism.Root, FTransform(Location), SurfaceMaterial, Color, MetalFinish);
	Piece->SetCastShadow(false);	// 면에 거의 붙어 있어 그림자가 보이지 않는다.
	Mechanism.Meshes.Add(Piece);
	if (bMoves)
	{
		Mechanism.Movers.Add(Piece);
	}
	return Piece;
}

void UClockworkComponent::AddMechanism(EClockMechanism Mechanism, EPuzzleDir Out, double FaceDistance)
{
	const FVector Normal(PuzzleDirToVector(Out));
	FMechanism& Made = Mechanisms[static_cast<int32>(Mechanism)];
	Made.Root = NewObject<USceneComponent>(GetOwner());
	Made.Root->SetupAttachment(this);
	Made.Root->SetRelativeLocationAndRotation(Normal * FaceDistance, FPuzzleOrientation::Align(FVector::UpVector, Normal));
	Made.Root->RegisterComponent();

	// 조각은 밖에서 볼 때 -Y가 위이고, 양수로 돌리면 시계 방향이다.
	switch (Mechanism)
	{
	case EClockMechanism::Escapement:
		AddPiece(Made, TEXT("Escape"), FVector::ZeroVector, Metal, true);
		AddPiece(Made, TEXT("Anchor"), FVector(0, -26, 0.3), Ivory, true);
		break;
	case EClockMechanism::MusicBox:
		AddPiece(Made, TEXT("Comb"), FVector::ZeroVector, DarkMetal, false);
		for (int32 Pin = 0; Pin < 8; ++Pin)
		{
			AddPiece(Made, TEXT("Ball"), FVector::ZeroVector, Ivory, true);
		}
		break;
	case EClockMechanism::Balance:
		AddPiece(Made, TEXT("Balance"), FVector::ZeroVector, Metal, true);
		AddPiece(Made, TEXT("Spring"), FVector(0, 0, 0.4), Ivory, true);
		break;
	case EClockMechanism::GearTrain:
		AddPiece(Made, TEXT("GearBig"), FVector::ZeroVector, Metal, true);
		for (int32 Corner = 0; Corner < 4; ++Corner)
		{
			AddPiece(Made, TEXT("GearSmall"), FVector(Corner & 1 ? 19.2 : -19.2, Corner & 2 ? 19.2 : -19.2, 0), Ivory * 0.6f, true);
		}
		break;
	case EClockMechanism::Pendulum:
		AddPiece(Made, TEXT("Scale"), FVector(0, -25, 0), DarkMetal * 2.f, false);
		AddPiece(Made, TEXT("Pendulum"), FVector(0, -25, 0), Metal, true);
		break;
	case EClockMechanism::Dial:
		AddPiece(Made, TEXT("Dial"), FVector::ZeroVector, Ivory, false);
		AddPiece(Made, TEXT("HandShort"), FVector(0, 0, 1.2), Metal, true);
		AddPiece(Made, TEXT("HandLong"), FVector(0, 0, 1.9), Metal, true);
		break;
	case EClockMechanism::Count:
		checkNoEntry();
	}
	Made.Root->SetVisibility(false, true);
}

void UClockworkComponent::SetAwake(EClockMechanism Mechanism, bool bAwake)
{
	Mechanisms[static_cast<int32>(Mechanism)].bAwake = bAwake;
	if (bAwake && !bPlaying)
	{
		StartMusic();
	}
}

void UClockworkComponent::StartMusic()
{
	bPlaying = true;
	MusicStart = FPlatformTime::Seconds();
	if (Voices.IsEmpty())
	{
		for (USoundBase* Layer : Layers)
		{
			Voices.Add(UGameplayStatics::CreateSound2D(this, Layer, 1.f, 1.f, 0.f, nullptr, false, false));
		}
	}
	// 같은 프레임에 모두 틀어야 박자가 맞는다. 아직 잠든 겹은 소리 없이 함께 돈다.
	for (int32 Index = 0; Index < Voices.Num(); ++Index)
	{
		if (Voices[Index])
		{
			Voices[Index]->SetVolumeMultiplier(Mechanisms[Index].bAwake ? Volume : 0.f);
			Voices[Index]->Play();
		}
	}
}

void UClockworkComponent::StopMusic()
{
	bPlaying = false;
	for (UAudioComponent* Voice : Voices)
	{
		if (Voice)
		{
			Voice->Stop();
		}
	}
}

void UClockworkComponent::EndPlay(const EEndPlayReason::Type Reason)
{
	StopMusic();
	Super::EndPlay(Reason);
}

double UClockworkComponent::GetBeat() const
{
	return bPlaying ? (FPlatformTime::Seconds() - MusicStart) / BeatSeconds : 0;
}

float UClockworkComponent::GetSecondsToBeat(float MinSeconds) const
{
	const double Earliest = GetBeat() + MinSeconds / BeatSeconds;
	return MinSeconds + (FMath::CeilToDouble(Earliest) - Earliest) * BeatSeconds;
}

void UClockworkComponent::SetFinale(float WindAlpha, float NewGoldAlpha)
{
	if (WindAlpha >= 1.f && Wind < 1.f)
	{
		WoundBeat = FMath::RoundToDouble(GetBeat());
	}
	Wind = WindAlpha;
	Gold = NewGoldAlpha;
}

void UClockworkComponent::PlayChime() const
{
	UGameplayStatics::PlaySound2D(this, ChimeSound, Volume);
}

double UClockworkComponent::GetPartSpinDegrees(EClockMechanism Mechanism) const
{
	const double Beat = GetBeat();
	const FMechanism& Made = Mechanisms[static_cast<int32>(Mechanism)];
	if (!Made.bAwake)
	{
		return 0;
	}
	switch (Mechanism)
	{
	case EClockMechanism::Escapement: return Step(Beat) * 24.0;
	case EClockMechanism::MusicBox: return Beat * 45.0;
	case EClockMechanism::Balance: return 70.0 * FMath::Sin(Beat * UE_DOUBLE_PI);
	case EClockMechanism::GearTrain: return Beat * 15.0;
	default: return 0;
	}
}

void UClockworkComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	bool bAnyAwake = false;
	const double Beat = GetBeat();
	for (int32 Index = 0; Index < NumMechanisms; ++Index)
	{
		FMechanism& Mechanism = Mechanisms[Index];
		if (!Mechanism.Root)
		{
			continue;
		}
		const float Goal = Mechanism.bAwake ? 1.f : 0.f;
		const bool bWasShown = Mechanism.Reveal > 0;
		Mechanism.Reveal = FMath::FInterpConstantTo(Mechanism.Reveal, Goal, DeltaTime, 1.f / RevealSeconds);
		const bool bShown = Mechanism.Reveal > 0;
		bAnyAwake |= bShown;
		if (bShown != bWasShown)
		{
			Mechanism.Root->SetVisibility(bShown, true);
		}
		if (bPlaying && Voices[Index])
		{
			const float Target = Goal * Volume;
			const float Now = Voices[Index]->VolumeMultiplier;
			Voices[Index]->SetVolumeMultiplier(FMath::FInterpTo(Now, Target, DeltaTime, Target > Now ? FadeInSpeed : FadeOutSpeed));
		}
		if (!bShown)
		{
			continue;
		}
		// 구멍에서 돌며 펼쳐지고, 다 펼쳐질 때 살짝 커졌다가 앉는다.
		const float Left = 1.f - Mechanism.Reveal;
		const float Size = 1.f - Left * Left * Left + 0.12f * FMath::Sin(Mechanism.Reveal * UE_PI) * Mechanism.Reveal;
		Mechanism.Root->SetRelativeScale3D(FVector(FMath::Max(Size, 0.01f), FMath::Max(Size, 0.01f), 1.f));
		Animate(static_cast<EClockMechanism>(Index), Beat);
		for (UStaticMeshComponent* Mesh : Mechanism.Meshes)
		{
			CastChecked<UMaterialInstanceDynamic>(Mesh->GetMaterial(0))->SetScalarParameterValue(TEXT("Glow"), MetalFinish.Glow + 0.12f * Gold + 1.5f * Left);
		}
	}
	if (bPlaying && !bAnyAwake)
	{
		StopMusic();	// 모두 되돌렸으면 다음에는 다시 처음부터 들려준다.
	}
}

void UClockworkComponent::Animate(EClockMechanism Mechanism, double Beat)
{
	const TArray<UStaticMeshComponent*>& Movers = Mechanisms[static_cast<int32>(Mechanism)].Movers;
	const auto Turn = [&Movers](int32 Index, double Degrees) { Movers[Index]->SetRelativeRotation(FRotator(0, Degrees, 0)); };
	switch (Mechanism)
	{
	case EClockMechanism::Escapement:
		Turn(0, GetPartSpinDegrees(Mechanism));	// 톱니 15개라 한 박에 한 칸이다.
		// 닻은 박자마다 반대쪽으로 넘어간다.
		Turn(1, 7.0 * (FMath::Frac(Beat * 0.5) < 0.5 ? 1.0 : -1.0) * (1.0 - 2.0 * FMath::Exp(-FMath::Frac(Beat) * 14.0)));
		break;

	case EClockMechanism::MusicBox:
		for (int32 Pin = 0; Pin < Movers.Num(); ++Pin)
		{
			// 반주의 여덟 음에 맞춰 차례로 튀어 오른다.
			const double Age = FMath::Frac((Beat * 2.0 - Pin) / 8.0) * 4.0 * BeatSeconds;
			const double Pop = FMath::Exp(-Age * 7.0);
			const double Angle = UE_DOUBLE_TWO_PI * Pin / Movers.Num();
			Movers[Pin]->SetRelativeLocation(FVector(PinRadius * FMath::Cos(Angle), PinRadius * FMath::Sin(Angle), 0.7));
			Movers[Pin]->SetRelativeScale3D(FVector(0.055 + 0.035 * Pop, 0.055 + 0.035 * Pop, 0.02));
			CastChecked<UMaterialInstanceDynamic>(Movers[Pin]->GetMaterial(0))->SetVectorParameterValue(TEXT("Color"), FMath::Lerp(Ivory * 0.5f, GoldColor * 12.f, static_cast<float>(Pop)));
		}
		break;

	case EClockMechanism::Balance:
		Turn(0, GetPartSpinDegrees(Mechanism));
		Turn(1, GetPartSpinDegrees(Mechanism) * 0.5);
		break;

	case EClockMechanism::GearTrain:
		Turn(0, GetPartSpinDegrees(Mechanism));
		for (int32 Small = 1; Small < Movers.Num(); ++Small)
		{
			// 가운데 톱니의 골에 이가 하나씩 들어가게 맞춘다.
			const double Mesh = (Small == 1 || Small == 4 ? 0.25 : 0.75) * 360.0 / 14.0;
			Turn(Small, Mesh - GetPartSpinDegrees(Mechanism) * 24.0 / 14.0);
		}
		break;

	case EClockMechanism::Pendulum:
		Turn(0, 20.0 * FMath::Cos(Beat * UE_DOUBLE_HALF_PI));	// 두 박에 한 번 끝에서 끝으로 간다.
		break;

	case EClockMechanism::Dial:
	{
		// 한 박에 1분씩 간다. 완성할 때는 지금 자리에서 여러 바퀴를 감아 12시를 가리키고, 거기서부터 다시 간다.
		const double Minutes = StartMinutes + Step(Wind < 1.f ? Beat : WoundBeat);
		const double Since = Wind < 1.f ? 0 : Step(Beat) - Step(WoundBeat);
		const double Hours = 10.0 + Minutes / 60.0;
		const double Alpha = FMath::InterpEaseInOut(0.0, 1.0, static_cast<double>(Wind), 2.0);
		const double LongGoal = (FMath::CeilToDouble(Minutes / 60.0) + FinaleTurns) * 60.0;
		Turn(1, (FMath::Lerp(Minutes, LongGoal, Alpha) + Since) * 6.0);
		Turn(0, FMath::Lerp(Hours, FMath::CeilToDouble(Hours / 12.0) * 12.0, Alpha) * 30.0 + Since * 0.5);
		for (int32 Hand = 0; Hand < Movers.Num(); ++Hand)
		{
			Movers[Hand]->SetRelativeLocation(FVector(0, 0, 1.2 + 0.7 * Hand + HandLift * Covered));
			CastChecked<UMaterialInstanceDynamic>(Movers[Hand]->GetMaterial(0))->SetVectorParameterValue(TEXT("Color"), FMath::Lerp(Metal, HandInk, Covered));
		}
		break;
	}

	case EClockMechanism::Count:
		break;
	}
}
