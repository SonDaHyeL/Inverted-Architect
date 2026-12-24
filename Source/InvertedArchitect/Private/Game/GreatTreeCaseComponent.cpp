#include "Game/GreatTreeCaseComponent.h"

#include "Components/StaticMeshComponent.h"

namespace
{
	/** 잎 뭉치의 자리와 크기. 아래에서 위로 차례로 돋는다. */
	const FVector CanopyPlaces[] = {{40, 30, 72}, {40, -30, 74}, {-40, 32, 75}, {-40, -32, 71}, {0, 46, 82}, {0, -46, 84}, {46, 0, 84}, {-46, 0, 86}, {20, 20, 98}, {-20, 22, 100}, {20, -22, 101}, {-22, -20, 97}, {0, 0, 110}};
	constexpr double CanopySizes[] = {1.05, 1.0, 1.05, 1.1, 1.1, 1.05, 1.1, 1.05, 1.2, 1.15, 1.15, 1.2, 1.15};

	const FLinearColor SoilColor(0.07f, 0.04f, 0.02f);
	const FLinearColor TurfColor(0.07f, 0.22f, 0.03f);
	const FLinearColor BarkColor(0.15f, 0.08f, 0.04f);
	const FLinearColor IvyColor(0.05f, 0.17f, 0.03f);
	const FLinearColor LeafColors[] = {{0.09f, 0.3f, 0.04f}, {0.14f, 0.36f, 0.05f}, {0.06f, 0.24f, 0.05f}};
	const FLinearColor BlossomColor(0.95f, 0.55f, 0.62f);
	const FLinearColor AppleColor(0.75f, 0.05f, 0.03f);
	const FPuzzleFinish SoilFinish{0.f, 0.9f, 0.02f};
	const FPuzzleFinish BarkFinish{0.f, 0.8f, 0.02f};
	const FPuzzleFinish LeafFinish{0.f, 0.6f, 0.05f};
	const FPuzzleFinish BlossomFinish{0.f, 0.5f, 0.12f};
	const FPuzzleFinish AppleFinish{0.f, 0.25f, 0.08f};
}

UGreatTreeCaseComponent::UGreatTreeCaseComponent()
{
	const TCHAR* const Names[] = {TEXT("SM_Tree_CaseMound"), TEXT("SM_Tree_CaseTurf"), TEXT("SM_Tree_CaseTrunk"), TEXT("SM_Tree_CaseCrown"), TEXT("SM_Tree_CaseIvy"), TEXT("SM_Tree_CaseCanopy"), TEXT("SM_Tree_CaseBlossoms"), TEXT("SM_Tree_CaseApples")};
	LoadMeshes(Names);
}

void UGreatTreeCaseComponent::Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance)
{
	SetStanding(FVector(PuzzleDirToVector(Faces[TEXT("Apple")])), FVector(PuzzleDirToVector(Faces[TEXT("Leaf")])));

	AddBody(0, TEXT("SM_Tree_CaseMound"), -FVector::UpVector, SoilColor, SoilFinish);
	AddBody(1, TEXT("SM_Tree_CaseTurf"), -FVector::UpVector, TurfColor, LeafFinish);
	AddBody(2, TEXT("SM_Tree_CaseTrunk"), -FVector::UpVector, BarkColor, BarkFinish);
	AddBody(3, TEXT("SM_Tree_CaseCrown"), FVector::UpVector, BarkColor, BarkFinish);
	AddBody(4, TEXT("SM_Tree_CaseIvy"), FVector::ZeroVector, IvyColor, LeafFinish);
	for (int32 Index = 0; Index < UE_ARRAY_COUNT(CanopyPlaces); ++Index)
	{
		const FRotator Turned(0, 137.5 * Index, 0);
		Canopies.Add(AddPivot(CanopyPlaces[Index], Turned));
		AddPart(5, TEXT("SM_Tree_CaseCanopy"), Canopies.Last(), LeafColors[Index % UE_ARRAY_COUNT(LeafColors)], LeafFinish);
		Blooms.Add(AddPivot(FVector::ZeroVector, FRotator::ZeroRotator, Canopies.Last()));
		// 낮은 뭉치에는 열매가 달리고, 높은 뭉치에는 꽃이 핀다.
		const bool bFruit = Index < 4;
		AddPart(5, bFruit ? TEXT("SM_Tree_CaseApples") : TEXT("SM_Tree_CaseBlossoms"), Blooms.Last(), bFruit ? AppleColor : BlossomColor, bFruit ? AppleFinish : BlossomFinish);
	}
}

void UGreatTreeCaseComponent::Animate(double DeltaSeconds, double Beat, double Open)
{
	for (int32 Index = 0; Index < Canopies.Num(); ++Index)
	{
		// 가지 끝에 작은 잎눈으로 있다가 아래에서 위로 펼쳐지고, 바람에 천천히 흔들린다.
		const double Late = 0.45 * Index / Canopies.Num();
		const double Grown = Grow(Open, Late, 0.4);
		const double Sway = FMath::Sin(Beat * UE_DOUBLE_PI / 4.0 - CanopyPlaces[Index].Y * 0.03);
		SetSize(Canopies[Index], CanopySizes[Index] * FMath::Lerp(0.22, 1.0, Grown) * (1.0 + 0.012 * Sway));
		Canopies[Index]->SetRelativeLocation(CanopyPlaces[Index] * FVector(FMath::Lerp(0.7, 1.0, Grown), FMath::Lerp(0.7, 1.0, Grown), 1) + FVector(0, 1.3 * Sway, FMath::Lerp(-12.0, 0.0, Grown)));
		SetSize(Blooms[Index], Grow(Open, 0.45 + Late * 0.6, 0.28));
	}
}
