#include "Game/GardenCaseComponent.h"

#include "Components/StaticMeshComponent.h"
#include "Puzzle/PuzzleOrientation.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
	constexpr double OpenDegrees = 66.0;
	constexpr double EaveDistance = 35.6;	// Tools/make_garden_meshes.js의 EAVE
	constexpr double EaveHeight = 40.2;

	const FLinearColor StoneColor(0.3f, 0.27f, 0.22f);
	const FLinearColor PaintColor(0.62f, 0.7f, 0.62f);
	const FLinearColor BrassColor(0.85f, 0.5f, 0.15f);
	const FLinearColor SoilColor(0.045f, 0.022f, 0.01f);
	const FLinearColor MeadowColor(0.07f, 0.24f, 0.03f);
	const FLinearColor VineColor(0.04f, 0.15f, 0.025f);
	const FLinearColor RoseColor(0.75f, 0.12f, 0.2f);
	const FPuzzleFinish StoneFinish{0.f, 0.85f, 0.02f};
	const FPuzzleFinish PaintFinish{0.1f, 0.35f, 0.03f};
	const FPuzzleFinish BrassFinish{0.95f, 0.24f, 0.03f};
	const FPuzzleFinish LeafFinish{0.f, 0.65f, 0.03f};
	const FPuzzleFinish RoseFinish{0.f, 0.5f, 0.05f};
}

UGardenCaseComponent::UGardenCaseComponent()
{
	const TCHAR* const Names[] = {TEXT("SM_Case_Base"), TEXT("SM_Case_Feet"), TEXT("SM_Case_Columns"), TEXT("SM_Box_CaseRim"), TEXT("SM_Garden_CaseFrame"), TEXT("SM_Garden_CasePane"), TEXT("SM_Garden_CaseSoil"),
		TEXT("SM_Garden_CaseMeadow"), TEXT("SM_Garden_CaseRoofFrame"), TEXT("SM_Garden_CaseRoofPane"), TEXT("SM_Garden_CaseVine"), TEXT("SM_Garden_CaseRoses")};
	LoadMeshes(Names);
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> GlassFinder(TEXT("/Game/Materials/M_Glass.M_Glass"));
	GlassMaterial = GlassFinder.Object;
}

void UGardenCaseComponent::Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance)
{
	const FVector Up(PuzzleDirToVector(Faces[TEXT("Sunflower")]));
	SetStanding(FVector(PuzzleDirToVector(Faces[TEXT("Tulip")])), Up);

	const auto AddGlass = [this](int32 Step, const TCHAR* Mesh, const FTransform& Transform, const FVector& From, USceneComponent* Parent)
	{
		UStaticMeshComponent* Pane = AddPiece(Step, Mesh, Transform, From, FLinearColor::White, {}, false, Parent);
		Pane->SetMaterial(0, GlassMaterial);
		Pane->SetCastShadow(false);
	};

	const FTransform Body(GetStanding());
	AddPiece(0, TEXT("SM_Case_Base"), Body, -Up, StoneColor, StoneFinish);
	AddPiece(0, TEXT("SM_Case_Feet"), Body, -Up, BrassColor, BrassFinish);
	AddPiece(2, TEXT("SM_Case_Columns"), Body, Up, PaintColor, PaintFinish);
	AddPiece(3, TEXT("SM_Box_CaseRim"), Body, Up, PaintColor, PaintFinish);
	AddPiece(3, TEXT("SM_Garden_CaseSoil"), Body, Up, SoilColor, LeafFinish);
	AddPiece(3, TEXT("SM_Garden_CaseMeadow"), Body, Up, MeadowColor, LeafFinish);
	AddPiece(5, TEXT("SM_Garden_CaseVine"), Body, FVector::ZeroVector, VineColor, LeafFinish);
	AddPiece(5, TEXT("SM_Garden_CaseRoses"), Body, FVector::ZeroVector, RoseColor, RoseFinish);
	for (const EPuzzleDir Dir : AllPuzzleDirs)
	{
		const FVector Out(PuzzleDirToVector(Dir));
		if (FMath::Abs(FVector::DotProduct(Out, Up)) < 0.5)
		{
			const FTransform Panel(FPuzzleOrientation::Align(FVector::UpVector, Out), Out * FaceDistance);
			AddPiece(1, TEXT("SM_Garden_CaseFrame"), Panel, Out, PaintColor, PaintFinish);
			AddGlass(1, TEXT("SM_Garden_CasePane"), Panel, Out, nullptr);

			// 경첩의 +X가 바깥, +Z가 위이다.
			USceneComponent* Hinge = NewObject<USceneComponent>(GetOwner());
			Hinge->SetupAttachment(this);
			Hinge->SetRelativeLocationAndRotation(Out * EaveDistance + Up * EaveHeight, FRotationMatrix::MakeFromXZ(Out, Up).ToQuat());
			Hinge->RegisterComponent();
			USceneComponent* Leaf = NewObject<USceneComponent>(GetOwner());
			Leaf->SetupAttachment(Hinge);
			Leaf->RegisterComponent();
			Hinges.Add(Leaf);
			AddPiece(4, TEXT("SM_Garden_CaseRoofFrame"), FTransform::Identity, FVector(0.5, 0, 0.7), PaintColor, PaintFinish, false, Leaf);
			AddGlass(4, TEXT("SM_Garden_CaseRoofPane"), FTransform::Identity, FVector(0.5, 0, 0.7), Leaf);
		}
	}
	SetOpen(0);
}

FVector UGardenCaseComponent::GetMechanismUp(const FVector& Out) const
{
	// 윗면의 해바라기는 앞을 보도록, 뒤쪽을 위로 놓는다.
	const FVector Up = GetStanding().GetAxisZ();
	return FMath::Abs(FVector::DotProduct(Out, Up)) > 0.5 ? -GetStanding().GetAxisX() : Up;
}

void UGardenCaseComponent::SetOpen(double Open)
{
	const double Degrees = OpenDegrees * FMath::SmoothStep(0.0, 1.0, FMath::Min(Open / 0.8, 1.0));
	for (USceneComponent* Hinge : Hinges)
	{
		Hinge->SetRelativeRotation(FRotator(-Degrees, 0, 0));
	}
}
