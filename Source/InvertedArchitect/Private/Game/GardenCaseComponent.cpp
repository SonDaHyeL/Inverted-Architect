#include "Game/GardenCaseComponent.h"

#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
	constexpr double OpenDegrees = 57.0;
	constexpr double EaveDistance = 38.0;	// Tools/make_garden_meshes.js의 POST
	constexpr double EaveHeight = 42.6;

	const FLinearColor WalnutColor(0.17f, 0.07f, 0.028f);
	const FLinearColor PaintColor(0.76f, 0.7f, 0.56f);
	const FLinearColor BrassColor(0.85f, 0.5f, 0.15f);
	const FLinearColor MossColor(0.13f, 0.27f, 0.03f);
	const FLinearColor VineColor(0.06f, 0.2f, 0.03f);
	const FLinearColor RoseColor(0.72f, 0.03f, 0.05f);
	const FLinearColor DaisyColor(0.88f, 0.86f, 0.78f);
	const FLinearColor HeartColor(0.95f, 0.5f, 0.04f);
	const FPuzzleFinish WalnutFinish{0.f, 0.4f, 0.03f};
	const FPuzzleFinish PaintFinish{0.05f, 0.35f, 0.04f};
	const FPuzzleFinish BrassFinish{0.95f, 0.24f, 0.03f};
	const FPuzzleFinish LeafFinish{0.f, 0.6f, 0.04f};
	const FPuzzleFinish PetalFinish{0.f, 0.5f, 0.06f};
}

UGardenCaseComponent::UGardenCaseComponent()
{
	const TCHAR* const Names[] = {TEXT("SM_Garden_CaseBase"), TEXT("SM_Garden_CasePosts"), TEXT("SM_Garden_CaseArches"), TEXT("SM_Garden_CaseEaves"), TEXT("SM_Garden_CaseBrass"), TEXT("SM_Garden_CaseGlass"),
		TEXT("SM_Garden_CaseMoss"), TEXT("SM_Garden_CaseDaisies"), TEXT("SM_Garden_CaseHearts"), TEXT("SM_Garden_CaseVine"), TEXT("SM_Garden_CaseRoses"),
		TEXT("SM_Garden_CaseRoofFrame"), TEXT("SM_Garden_CaseRoofBars"), TEXT("SM_Garden_CaseRoofPane")};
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
	AddPiece(0, TEXT("SM_Garden_CaseBase"), Body, -Up, WalnutColor, WalnutFinish, true);
	AddPiece(1, TEXT("SM_Garden_CasePosts"), Body, Up, PaintColor, PaintFinish);
	AddPiece(2, TEXT("SM_Garden_CaseArches"), Body, Up, PaintColor, PaintFinish);
	AddPiece(2, TEXT("SM_Garden_CaseBrass"), Body, Up, BrassColor, BrassFinish);
	AddGlass(2, TEXT("SM_Garden_CaseGlass"), Body, Up, nullptr);
	AddPiece(3, TEXT("SM_Garden_CaseEaves"), Body, Up, PaintColor, PaintFinish);
	AddPiece(3, TEXT("SM_Garden_CaseMoss"), Body, Up, MossColor, LeafFinish);
	AddPiece(5, TEXT("SM_Garden_CaseDaisies"), Body, FVector::ZeroVector, DaisyColor, PetalFinish);
	AddPiece(5, TEXT("SM_Garden_CaseHearts"), Body, FVector::ZeroVector, HeartColor, PetalFinish);
	AddPiece(5, TEXT("SM_Garden_CaseVine"), Body, FVector::ZeroVector, VineColor, LeafFinish);
	AddPiece(5, TEXT("SM_Garden_CaseRoses"), Body, FVector::ZeroVector, RoseColor, PetalFinish);
	for (const EPuzzleDir Dir : AllPuzzleDirs)
	{
		const FVector Out(PuzzleDirToVector(Dir));
		if (FMath::Abs(FVector::DotProduct(Out, Up)) < 0.5)
		{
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
			AddPiece(4, TEXT("SM_Garden_CaseRoofBars"), FTransform::Identity, FVector(0.5, 0, 0.7), BrassColor, BrassFinish, false, Leaf);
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
