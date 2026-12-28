#include "Game/PuzzleVisuals.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"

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
