#include "Game/CubeCaseComponent.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
	constexpr double MeshScale = 0.2;	// 나뭇결 크기를 맞추려고 모델을 다섯 배로 저장한다.
	constexpr double FlyDistance = 70.0;
}

UCubeCaseComponent::UCubeCaseComponent()
{
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> SurfaceFinder(TEXT("/Game/Materials/M_Surface.M_Surface"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> WoodFinder(TEXT("/Game/Materials/M_Case.M_Case"));
	SurfaceMaterial = SurfaceFinder.Object;
	WoodMaterial = WoodFinder.Object;
}

void UCubeCaseComponent::LoadMeshes(TConstArrayView<const TCHAR*> Names)
{
	for (const TCHAR* Name : Names)
	{
		const ConstructorHelpers::FObjectFinder<UStaticMesh> Finder(*FString::Printf(TEXT("/Game/Meshes/%s.%s"), Name, Name));
		Meshes.Add(Name, Finder.Object);
	}
}

void UCubeCaseComponent::SetStanding(const FVector& Front, const FVector& Up)
{
	LocalStanding = FRotationMatrix::MakeFromXZ(Front, Up).ToQuat();
}

UStaticMeshComponent* UCubeCaseComponent::AddPiece(int32 Step, const TCHAR* Mesh, const FTransform& Transform, const FVector& From, const FLinearColor& Color, const FPuzzleFinish& Finish, bool bWood, USceneComponent* Parent)
{
	FTransform Scaled = Transform;
	Scaled.SetScale3D(FVector(MeshScale));
	FPiece& Piece = Pieces.AddDefaulted_GetRef();
	Piece.Mesh = PuzzleVisuals::AddMesh(Meshes[Mesh], Parent ? Parent : this, Scaled, bWood ? WoodMaterial : SurfaceMaterial, Color, Finish);
	Piece.Mesh->SetVisibility(false);
	Piece.Location = Transform.GetLocation();
	Piece.From = From;
	Piece.Step = Step;
	return Piece.Mesh;
}

UStaticMeshComponent* UCubeCaseComponent::AddProp(const TCHAR* Mesh, const FLinearColor& Color, const FPuzzleFinish& Finish)
{
	return PuzzleVisuals::AddMesh(Meshes[Mesh], this, FTransform::Identity, SurfaceMaterial, Color, Finish);
}

void UCubeCaseComponent::SetSteps(double Steps)
{
	Steps = FMath::Clamp(Steps, 0.0, static_cast<double>(NumSteps));
	if (Steps == ShownSteps)
	{
		return;
	}
	ShownSteps = Steps;
	for (const FPiece& Piece : Pieces)
	{
		const double Alpha = FMath::Clamp(Steps - Piece.Step, 0.0, 1.0);
		Piece.Mesh->SetVisibility(Alpha > 0);
		// 작게 나타났다가 점점 빨라지며 붙는다.
		Piece.Mesh->SetRelativeLocation(Piece.Location + Piece.From * FlyDistance * (bExhibit ? 0.35 : 1.0) * (1.0 - FMath::Pow(Alpha, 2.5)));
		Piece.Mesh->SetRelativeScale3D(FVector(MeshScale * FMath::Lerp(0.05, 1.0, FMath::Min(Alpha * 2.5, 1.0))));
	}
}

FBox UCubeCaseComponent::GetPieceBox(const UStaticMeshComponent& Piece, const FQuat& Turn) const
{
	return Piece.GetStaticMesh()->GetBoundingBox().TransformBy(Piece.GetComponentTransform().GetRelativeTransform(GetComponentTransform()) * FTransform(Turn));
}

FBox UCubeCaseComponent::GetExhibitBox(const FQuat& Turn) const
{
	FBox Box(ForceInit);
	for (const FPiece& Piece : Pieces)
	{
		Box += GetPieceBox(*Piece.Mesh, Turn);
	}
	return Box;
}

FQuat UCubeCaseComponent::GetStandingRotation(const FVector& FrontDirection) const
{
	return FRotationMatrix::MakeFromXZ(FrontDirection, FVector::UpVector).ToQuat() * LocalStanding.Inverse();
}
