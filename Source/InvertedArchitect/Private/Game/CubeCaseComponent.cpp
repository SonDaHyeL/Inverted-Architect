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

void UCubeCaseComponent::SetSky(UStaticMeshComponent& Dome, double Radius)
{
	const bool bAppears = SkyRadius <= 0 && Radius > 0 && !IsExhibit();
	SkyRadius = IsExhibit() ? 0 : Radius;
	// 숨겨 두면 처음 나타나는 순간 셰이더가 준비되지 않아 한 프레임이 까맣다. 큐브 속에 점만 하게 두고 미리 그려 둔다.
	Dome.SetVisibility(!IsExhibit());
	Dome.SetRelativeScale3D(FVector(FMath::Max(SkyRadius, 0.05) / 100.0));	// 모델의 반지름은 100이다.
	if (bAppears)
	{
		Dome.MarkRenderStateDirty();	// 점만 할 때의 크기로 등록되어 있으면 하늘빛이 땅을 비추지 않는다.
	}
}

void UCubeCaseComponent::SetScenery(USceneComponent& Root, bool bShown, double Scale)
{
	const bool bWarms = !bShown && !IsExhibit() && ShownSteps > 0;
	if (bShown != ShownScenery.Contains(&Root))
	{
		// 숨겼다가 보이면 제 크기로 다시 등록되어 빛을 제대로 받는다.
		Root.SetVisibility(false, true);
		bShown ? (void)ShownScenery.Add(&Root) : (void)ShownScenery.Remove(&Root);
	}
	Root.SetRelativeScale3D(FVector(bShown ? Scale : 0.0005));
	Root.SetVisibility(bShown || bWarms, true);
}

double UCubeCaseComponent::FlowBeats(double Beat, double Move)
{
	Flowed = Move > 0 ? Flowed + Move * FMath::Clamp(Beat - LastBeat, 0.0, 1.0) : 0;
	LastBeat = Beat;
	return Flowed;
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
