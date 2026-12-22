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