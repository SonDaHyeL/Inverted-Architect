#include "Game/PuzzleVisuals.h"

#include "Components/AudioComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/Scene.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/WorldSettings.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"

USceneComponent* PuzzleVisuals::AddPivot(USceneComponent* Parent, const FTransform& Transform)
{
	USceneComponent* Pivot = NewObject<USceneComponent>(Parent->GetOwner());
	Pivot->SetupAttachment(Parent);
	Pivot->SetRelativeTransform(Transform);
	Pivot->RegisterComponent();
	return Pivot;
}

UPointLightComponent* PuzzleVisuals::AddLight(USceneComponent* Parent, const FVector& Location, const FLinearColor& Color, float Radius, float Intensity)
{
	UPointLightComponent* Light = NewObject<UPointLightComponent>(Parent->GetOwner());
	Light->SetMobility(EComponentMobility::Movable);
	Light->SetupAttachment(Parent);
	Light->SetRelativeLocation(Location);
	Light->SetLightColor(Color);
	Light->SetAttenuationRadius(Radius);
	Light->SetIntensity(Intensity);
	Light->SetCastShadows(false);
	Light->RegisterComponent();
	return Light;
}

void PuzzleVisuals::SetColor(UStaticMeshComponent* Mesh, const FLinearColor& Color)
{
	CastChecked<UMaterialInstanceDynamic>(Mesh->GetMaterial(0))->SetVectorParameterValue(TEXT("Color"), Color);
}

void PuzzleVisuals::LockExposure(FPostProcessSettings& Settings)
{
	Settings.bOverride_AutoExposureMinBrightness = true;
	Settings.bOverride_AutoExposureMaxBrightness = true;
	Settings.AutoExposureMinBrightness = 1.f;
	Settings.AutoExposureMaxBrightness = 1.f;
}

UStaticMeshComponent* PuzzleVisuals::AddMesh(UStaticMesh* Mesh, USceneComponent* Parent, const FTransform& Transform, UMaterialInterface* Material)
{
	UStaticMeshComponent* Component = NewObject<UStaticMeshComponent>(Parent->GetOwner());
	Component->SetStaticMesh(Mesh);
	Component->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Component->SetupAttachment(Parent);
	Component->SetRelativeTransform(Transform);
	Component->SetMaterial(0, Material);
	Component->RegisterComponent();
	return Component;
}

UStaticMeshComponent* PuzzleVisuals::AddMesh(UStaticMesh* Mesh, USceneComponent* Parent, const FTransform& Transform, UMaterialInterface* Surface, const FLinearColor& Color, const FPuzzleFinish& Finish)
{
	UMaterialInstanceDynamic* Material = UMaterialInstanceDynamic::Create(Surface, Parent->GetOwner());
	Material->SetVectorParameterValue(TEXT("Color"), Color);
	Material->SetScalarParameterValue(TEXT("Metallic"), Finish.Metallic);
	Material->SetScalarParameterValue(TEXT("Roughness"), Finish.Roughness);
	Material->SetScalarParameterValue(TEXT("Glow"), Finish.Glow);
	return AddMesh(Mesh, Parent, Transform, Material);
}

UMaterialInterface* PuzzleVisuals::MakeWood(UMaterialInterface* Wood, UObject* Outer, const FVector& Across, const FVector& Along, float PlankWidth, float Brightness)
{
	const FVector Grain = FVector(0.25) - Along * 0.238;	// 결을 따라서는 무늬가 천천히 바뀐다.
	UMaterialInstanceDynamic* Made = UMaterialInstanceDynamic::Create(Wood, Outer);
	Made->SetVectorParameterValue(TEXT("Across"), FLinearColor(Across));
	Made->SetVectorParameterValue(TEXT("Grain"), FLinearColor(Grain));
	Made->SetScalarParameterValue(TEXT("PlankWidth"), PlankWidth);
	Made->SetVectorParameterValue(TEXT("Dark"), FLinearColor(0.018f, 0.008f, 0.004f) * Brightness);
	Made->SetVectorParameterValue(TEXT("Light"), FLinearColor(0.12f, 0.05f, 0.02f) * Brightness);
	return Made;
}

UAudioComponent* PuzzleVisuals::MakeVoice(const UObject* Context, USoundBase* Sound)
{
	return UGameplayStatics::CreateSound2D(Context->GetWorld()->GetWorldSettings(), Sound, 1.f, 1.f, 0.f, nullptr, false, false);
}

void PuzzleVisuals::FadeAway(UAudioComponent* Voice, float Seconds)
{
	if (!IsValid(Voice) || Voice->GetPlayState() == EAudioComponentPlayState::FadingOut)
	{
		return;
	}
	if (!Voice->IsActive())
	{
		Voice->DestroyComponent();
		return;
	}
	Voice->bAutoDestroy = true;
	Voice->FadeOut(Seconds, 0.f, EAudioFaderCurve::SCurve);
}
