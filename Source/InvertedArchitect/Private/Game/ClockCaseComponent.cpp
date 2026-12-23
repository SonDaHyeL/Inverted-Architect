#include "Game/ClockCaseComponent.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Game/PuzzleVisuals.h"
#include "Puzzle/PuzzleOrientation.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
	constexpr double MeshScale = 0.2;	// Tools/make_clock_meshes.js에서 다섯 배로 저장한다.
	constexpr double FlyDistance = 70.0;

	const FLinearColor WoodColor(0.085f, 0.028f, 0.01f);
	const FLinearColor BrassColor(0.75f, 0.42f, 0.12f);
	const FLinearColor FaceColor(0.62f, 0.53f, 0.38f);
	const FLinearColor InkColor(0.012f, 0.009f, 0.008f);
	const FPuzzleFinish WoodFinish{0.f, 0.28f, 0.f};
	const FPuzzleFinish BrassFinish{0.95f, 0.26f, 0.03f};
	const FPuzzleFinish FaceFinish{0.f, 0.45f, 0.08f};
	const FPuzzleFinish InkFinish{0.f, 0.5f, 0.f};
}

UClockCaseComponent::UClockCaseComponent()
{
	for (const TCHAR* Name : {TEXT("Base"), TEXT("Feet"), TEXT("Side"), TEXT("Window"), TEXT("Columns"), TEXT("Front"), TEXT("Face"),
		TEXT("Numerals"), TEXT("Bezel"), TEXT("Cornice"), TEXT("Arch"), TEXT("Trim")})
	{
		const ConstructorHelpers::FObjectFinder<UStaticMesh> Finder(*FString::Printf(TEXT("/Game/Meshes/SM_Case_%s.SM_Case_%s"), Name, Name));
		Meshes.Add(Name, Finder.Object);
	}
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> SurfaceFinder(TEXT("/Game/Materials/M_Surface.M_Surface"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> WoodFinder(TEXT("/Game/Materials/M_Case.M_Case"));
	SurfaceMaterial = SurfaceFinder.Object;
	WoodMaterial = WoodFinder.Object;
}

void UClockCaseComponent::AddPiece(int32 Step, const TCHAR* Mesh, const FTransform& Transform, const FVector& From, const FLinearColor& Color, const FPuzzleFinish& Finish, bool bWood)
{
	FTransform Scaled = Transform;
	Scaled.SetScale3D(FVector(MeshScale));
	FPiece& Piece = Pieces.AddDefaulted_GetRef();
	Piece.Mesh = PuzzleVisuals::AddMesh(Meshes[Mesh], this, Scaled, bWood ? WoodMaterial : SurfaceMaterial, Color, Finish);
	Piece.Mesh->SetVisibility(false);
	Piece.Location = Transform.GetLocation();
	Piece.From = From;
	Piece.Step = Step;
}

void UClockCaseComponent::Build(EPuzzleDir Front, double FaceDistance)
{
	const FVector FrontAxis(PuzzleDirToVector(Front));
	const FQuat Facing = FPuzzleOrientation::Align(FVector::UpVector, FrontAxis);
	const FVector Up = Facing.RotateVector(-FVector::YAxisVector);	// 시계판의 12시 쪽
	LocalStanding = FRotationMatrix::MakeFromXZ(FrontAxis, Up).ToQuat();

	const FTransform Body(LocalStanding);
	AddPiece(0, TEXT("Base"), Body, -Up, WoodColor, WoodFinish, true);
	AddPiece(0, TEXT("Feet"), Body, -Up, BrassColor, BrassFinish);
	for (const EPuzzleDir Dir : AllPuzzleDirs)
	{
		// 옆과 뒤에는 조립한 장치가 보이는 창을 낸다.
		const FVector Out(PuzzleDirToVector(Dir));
		if (FMath::Abs(FVector::DotProduct(Out, Up)) < 0.5 && Dir != Front)
		{
			const FTransform Panel(FPuzzleOrientation::Align(FVector::UpVector, Out), Out * FaceDistance);
			AddPiece(1, TEXT("Side"), Panel, Out, WoodColor, WoodFinish, true);
			AddPiece(1, TEXT("Window"), Panel, Out, BrassColor, BrassFinish);
		}
	}
	AddPiece(2, TEXT("Columns"), Body, Up, BrassColor, BrassFinish);
	const FTransform Plate(Facing, FrontAxis * FaceDistance);
	AddPiece(3, TEXT("Front"), Plate, FrontAxis, WoodColor, WoodFinish, true);
	AddPiece(3, TEXT("Face"), Plate, FrontAxis, FaceColor, FaceFinish);
	AddPiece(3, TEXT("Numerals"), Plate, FrontAxis, InkColor, InkFinish);
	AddPiece(3, TEXT("Bezel"), Plate, FrontAxis, BrassColor, BrassFinish);
	AddPiece(4, TEXT("Cornice"), Body, Up, WoodColor, WoodFinish, true);
	AddPiece(4, TEXT("Arch"), Body, Up, WoodColor, WoodFinish, true);
	AddPiece(5, TEXT("Trim"), Body, Up, BrassColor, BrassFinish);
}

void UClockCaseComponent::SetSteps(double Steps)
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
		Piece.Mesh->SetRelativeLocation(Piece.Location + Piece.From * FlyDistance * (1.0 - FMath::Pow(Alpha, 2.5)));
		Piece.Mesh->SetRelativeScale3D(FVector(MeshScale * FMath::Lerp(0.05, 1.0, FMath::Min(Alpha * 2.5, 1.0))));
	}
}

FQuat UClockCaseComponent::GetStandingRotation(const FVector& FrontDirection) const
{
	return FRotationMatrix::MakeFromXZ(FrontDirection, FVector::UpVector).ToQuat() * LocalStanding.Inverse();
}
