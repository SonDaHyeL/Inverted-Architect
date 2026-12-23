#include "Game/CubeDeviceComponent.h"

#include "Components/AudioComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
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
}

const FLinearColor UCubeDeviceComponent::Metal(0.6f, 0.33f, 0.1f);
const FLinearColor UCubeDeviceComponent::DarkMetal(0.1f, 0.075f, 0.05f);
const FLinearColor UCubeDeviceComponent::Ivory(0.75f, 0.62f, 0.42f);
const FLinearColor UCubeDeviceComponent::GoldColor(1.f, 0.6f, 0.05f);
const FPuzzleFinish UCubeDeviceComponent::MetalFinish{0.95f, 0.32f, 0.05f};

UCubeDeviceComponent::UCubeDeviceComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> BallFinder(TEXT("/Game/Meshes/SM_Ball.SM_Ball"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> SurfaceFinder(TEXT("/Game/Materials/M_Surface.M_Surface"));
	Pieces.Add(TEXT("Ball"), BallFinder.Object);
	SurfaceMaterial = SurfaceFinder.Object;
}

void UCubeDeviceComponent::LoadAssets(const TCHAR* Prefix, TConstArrayView<FCubeMechanismInfo> Infos, TConstArrayView<const TCHAR*> PieceNames, double NewBeatSeconds)
{
	SecondsPerBeat = NewBeatSeconds;
	const auto FindMesh = [](const FString& Name) { return ConstructorHelpers::FObjectFinder<UStaticMesh>(*FString::Printf(TEXT("/Game/Meshes/%s.%s"), *Name, *Name)).Object; };
	const auto FindSound = [Prefix](const TCHAR* Name) { return ConstructorHelpers::FObjectFinder<USoundBase>(*FString::Printf(TEXT("/Game/Audio/S_%s_%s.S_%s_%s"), Prefix, Name, Prefix, Name)).Object; };
	for (const TCHAR* Name : PieceNames)
	{
		Pieces.Add(Name, FindMesh(FString::Printf(TEXT("SM_%s_%s"), Prefix, Name)));
	}
	for (const FCubeMechanismInfo& Info : Infos)
	{
		PartIds.Add(Info.PartId);
		PartMeshes.Add(FindMesh(Info.PartMesh));
		Layers.Add(FindSound(Info.Sound));
	}
	ChimeSound = FindSound(TEXT("Chime"));
	Mechanisms.SetNum(Infos.Num());
}

int32 UCubeDeviceComponent::FindMechanism(FName PartId) const
{
	return PartIds.IndexOfByKey(PartId);
}

UStaticMeshComponent* UCubeDeviceComponent::AddPiece(FMechanism& Mechanism, const TCHAR* Piece, const FVector& Location, const FLinearColor& Color, bool bMoves, const FPuzzleFinish& Finish)
{
	UStaticMeshComponent* Made = PuzzleVisuals::AddMesh(Pieces[Piece], Mechanism.Root, FTransform(Location), SurfaceMaterial, Color, Finish);
	Made->SetCastShadow(false);	// 면에 거의 붙어 있어 그림자가 보이지 않는다.
	Mechanism.Meshes.Add(Made);
	if (bMoves)
	{
		Mechanism.Movers.Add(Made);
	}
	return Made;
}

void UCubeDeviceComponent::AddMechanism(int32 Mechanism, EPuzzleDir Out, double FaceDistance, const FVector& Up)
{
	const FVector Normal(PuzzleDirToVector(Out));
	const bool bHasUp = !Up.IsNearlyZero() && FMath::IsNearlyZero(FVector::DotProduct(Up, Normal));
	FMechanism& Made = Mechanisms[Mechanism];
	Made.Root = NewObject<USceneComponent>(GetOwner());
	Made.Root->SetupAttachment(this);
	Made.Root->SetRelativeLocationAndRotation(Normal * FaceDistance, bHasUp ? FRotationMatrix::MakeFromZY(Normal, -Up).ToQuat() : FPuzzleOrientation::Align(FVector::UpVector, Normal));
	Made.Root->RegisterComponent();
	BuildMechanism(Mechanism, Made);
	Made.Root->SetVisibility(false, true);
}

void UCubeDeviceComponent::SetColor(UStaticMeshComponent* Mesh, const FLinearColor& Color)
{
	CastChecked<UMaterialInstanceDynamic>(Mesh->GetMaterial(0))->SetVectorParameterValue(TEXT("Color"), Color);
}

double UCubeDeviceComponent::StepOnBeat(double Beat) const
{
	const double Time = FMath::Frac(Beat) * SecondsPerBeat;
	return FMath::Floor(Beat) - FMath::Exp(-Time * 30.0) * FMath::Cos(Time * 60.0);
}

void UCubeDeviceComponent::SetShowcase(double NewCaseSteps, double NewOpen)
{
	CaseSteps = NewCaseSteps;
	Open = NewOpen;
}

void UCubeDeviceComponent::SetAwake(int32 Mechanism, bool bAwake)
{
	Mechanisms[Mechanism].bAwake = bAwake;
	if (bAwake && !bPlaying)
	{
		StartMusic();
	}
}

void UCubeDeviceComponent::StartMusic()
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

void UCubeDeviceComponent::StopMusic()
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

void UCubeDeviceComponent::EndPlay(const EEndPlayReason::Type Reason)
{
	StopMusic();
	Super::EndPlay(Reason);
}

double UCubeDeviceComponent::GetBeat() const
{
	return bPlaying ? (FPlatformTime::Seconds() - MusicStart) / SecondsPerBeat : 0;
}

float UCubeDeviceComponent::GetSecondsToBeat(float MinSeconds) const
{
	const double Earliest = GetBeat() + MinSeconds / SecondsPerBeat;
	return MinSeconds + (FMath::CeilToDouble(Earliest) - Earliest) * SecondsPerBeat;
}

void UCubeDeviceComponent::SetFinale(float NewWind, float NewGold)
{
	if (NewWind >= 1.f && Wind < 1.f)
	{
		WoundBeat = FMath::RoundToDouble(GetBeat());
	}
	Wind = NewWind;
	Gold = NewGold;
}

void UCubeDeviceComponent::PlayChime() const
{
	UGameplayStatics::PlaySound2D(this, ChimeSound, Volume);
}

void UCubeDeviceComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	bool bAnyAwake = false;
	const double Beat = GetBeat();
	for (int32 Index = 0; Index < Mechanisms.Num(); ++Index)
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
		Animate(Index, Mechanism, Beat);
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
