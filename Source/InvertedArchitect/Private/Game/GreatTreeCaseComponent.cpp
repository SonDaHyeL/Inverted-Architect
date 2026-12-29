#include "Game/GreatTreeCaseComponent.h"

#include "Components/StaticMeshComponent.h"

namespace
{
	/** 잎 뭉치의 자리와 크기. 아래에서 위로 차례로 돋는다. Tools/make_tree_meshes.js의 가지 끝과 같고 Y만 뒤집혔다. */
	const FVector CanopyPlaces[] = {{6, -37, 116}, {-33, 12, 116}, {28, 22, 117}, {31, -14, 121}, {-27, -22, 121}, {-5, 37, 121}, {15, -4, 139}, {-14, 5, 142}};
	constexpr double CanopySizes[] = {1.05, 1.05, 1.08, 1.12, 1.1, 1.05, 1.1, 1.12};

	/** 잎 뭉치에 달린 꽃과 열매. 뭉치의 번호와 겉에서의 방향이다. */
	struct FBloom
	{
		int32 Canopy;
		double Yaw;
		double Pitch;
		bool bFruit;
	};
	const FBloom BloomPlaces[] = {
		{3, -20, 22, false}, {2, 30, 30, false}, {6, 5, 25, false}, {0, -60, 28, false}, {5, 80, 25, false}, {4, 200, 25, false}, {1, 170, 35, false}, {7, 60, 40, false}, {6, -70, 45, false},
		{3, 15, -28, true}, {2, 5, -22, true}, {0, -30, -30, true}, {5, 45, -30, true}, {4, 240, -25, true}, {1, 140, -28, true}
	};
	const FVector CanopySize(24, 24, 18);

	constexpr double BirdYaw = 18.0;
	constexpr double BirdRadius = 15.5;
	constexpr double BirdHeight = 80.0;

	const FLinearColor SoilColor(0.12f, 0.055f, 0.025f);
	const FLinearColor TurfColor(0.14f, 0.29f, 0.035f);
	const FLinearColor BarkColor(0.22f, 0.105f, 0.045f);
	const FLinearColor DoorColor(0.32f, 0.13f, 0.04f);
	const FLinearColor StoneColor(0.4f, 0.37f, 0.31f);
	const FLinearColor BrassColor(0.85f, 0.5f, 0.15f);
	const FLinearColor LampColor(1.f, 0.55f, 0.16f);
	const FLinearColor BirdColor(0.07f, 0.09f, 0.12f);
	const FLinearColor BellyColor(0.85f, 0.8f, 0.7f);
	const FLinearColor BeakColor(0.05f, 0.035f, 0.025f);
	const FLinearColor LeafColors[] = {{0.13f, 0.33f, 0.04f}, {0.18f, 0.39f, 0.05f}, {0.1f, 0.28f, 0.045f}};
	const FLinearColor BlossomColor(0.92f, 0.82f, 0.8f);
	const FLinearColor HeartColor(0.95f, 0.5f, 0.05f);
	const FLinearColor AppleColor(0.75f, 0.05f, 0.03f);
	const FPuzzleFinish SoilFinish{0.f, 0.9f, 0.02f};
	const FPuzzleFinish BarkFinish{0.f, 0.8f, 0.02f};
	const FPuzzleFinish LeafFinish{0.f, 0.6f, 0.05f};
	const FPuzzleFinish BlossomFinish{0.f, 0.5f, 0.12f};
	const FPuzzleFinish BrassFinish{0.95f, 0.24f, 0.03f};
	const FPuzzleFinish LampFinish{0.f, 0.4f, 0.9f};
	const FPuzzleFinish AppleFinish{0.f, 0.25f, 0.08f};
}

UGreatTreeCaseComponent::UGreatTreeCaseComponent()
{
	const TCHAR* const Names[] = {TEXT("SM_Tree_CaseMound"), TEXT("SM_Tree_CaseTurf"), TEXT("SM_Tree_CaseRoots"), TEXT("SM_Tree_CaseTrunk"), TEXT("SM_Tree_CaseDoor"), TEXT("SM_Tree_CaseDoorway"), TEXT("SM_Tree_CaseBrass"), TEXT("SM_Tree_CaseLamp"),
		TEXT("SM_Tree_CaseCanopy"), TEXT("SM_Tree_CaseBlossom"), TEXT("SM_Tree_CaseHeart"), TEXT("SM_Tree_CaseApple"), TEXT("SM_Tree_CaseStalk"), TEXT("SM_Tree_CaseBird"), TEXT("SM_Tree_CaseBelly"), TEXT("SM_Tree_CaseCrest"), TEXT("SM_Tree_CaseBeak")};
	LoadMeshes(Names);
}

void UGreatTreeCaseComponent::Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance)
{
	SetStanding(FVector(PuzzleDirToVector(Faces[TEXT("Apple")])), FVector(PuzzleDirToVector(Faces[TEXT("Leaf")])));

	AddBody(0, TEXT("SM_Tree_CaseMound"), -FVector::UpVector, SoilColor, SoilFinish);
	AddBody(1, TEXT("SM_Tree_CaseTurf"), -FVector::UpVector, TurfColor, LeafFinish);
	AddBody(2, TEXT("SM_Tree_CaseRoots"), -FVector::UpVector, BarkColor, BarkFinish);
	AddBody(3, TEXT("SM_Tree_CaseTrunk"), FVector::UpVector, BarkColor, BarkFinish);
	AddBody(4, TEXT("SM_Tree_CaseDoor"), FVector::XAxisVector * 0.3, DoorColor, BarkFinish);
	AddBody(4, TEXT("SM_Tree_CaseDoorway"), FVector::XAxisVector * 0.3, StoneColor, BarkFinish);
	AddBody(4, TEXT("SM_Tree_CaseBrass"), FVector::XAxisVector * 0.3, BrassColor, BrassFinish);
	AddBody(4, TEXT("SM_Tree_CaseLamp"), FVector::XAxisVector * 0.3, LampColor, LampFinish);
	for (int32 Index = 0; Index < UE_ARRAY_COUNT(CanopyPlaces); ++Index)
	{
		Canopies.Add(AddPivot(CanopyPlaces[Index]));
		AddPart(5, TEXT("SM_Tree_CaseCanopy"), Canopies.Last(), LeafColors[Index % UE_ARRAY_COUNT(LeafColors)], LeafFinish, FTransform(FRotator(0, 47.0 * Index, 0)));
	}
	for (const FBloom& Bloom : BloomPlaces)
	{
		const FVector Way = FRotator(Bloom.Pitch, Bloom.Yaw, 0).Vector();
		const FVector Out = (Way / CanopySize).GetSafeNormal();
		if (Bloom.bFruit)
		{
			// 사과는 늘 꼭지를 위로 하고 매달린다.
			Blooms.Add(AddPivot(Way * CanopySize * 1.08, FRotator(0, Bloom.Yaw, 0), Canopies[Bloom.Canopy]));
			AddPart(5, TEXT("SM_Tree_CaseApple"), Blooms.Last(), AppleColor, AppleFinish);
			AddPart(5, TEXT("SM_Tree_CaseStalk"), Blooms.Last(), BarkColor, BarkFinish);
		}
		else
		{
			Blooms.Add(AddPivot(Way * CanopySize * 1.1, FRotationMatrix::MakeFromZ(Out).Rotator(), Canopies[Bloom.Canopy]));
			AddPart(5, TEXT("SM_Tree_CaseBlossom"), Blooms.Last(), BlossomColor, BlossomFinish);
			AddPart(5, TEXT("SM_Tree_CaseHeart"), Blooms.Last(), HeartColor, BlossomFinish);
		}
	}
	// 부리가 줄기를 보게 붙는다.
	Bird = AddPivot(FRotator(0, BirdYaw, 0).RotateVector(FVector(BirdRadius, 0, BirdHeight)), FRotator(0, BirdYaw + 90.0, 0));
	BirdBody = AddPivot(FVector::ZeroVector, FRotator::ZeroRotator, Bird);
	AddPart(5, TEXT("SM_Tree_CaseBird"), BirdBody, BirdColor, LeafFinish);
	AddPart(5, TEXT("SM_Tree_CaseBelly"), BirdBody, BellyColor, LeafFinish);
	AddPart(5, TEXT("SM_Tree_CaseCrest"), BirdBody, AppleColor, LeafFinish);
	AddPart(5, TEXT("SM_Tree_CaseBeak"), BirdBody, BeakColor, AppleFinish);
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
	}
	for (int32 Index = 0; Index < Blooms.Num(); ++Index)
	{
		SetSize(Blooms[Index], Grow(Open, 0.45 + 0.27 * Index / Blooms.Num(), 0.28));
	}
	// 두 마디에 한 번, 반 박씩 네 번 줄기를 쫀다.
	const double Time = FMath::Fmod(Beat, 8.0);
	const double Peck = Time < 2.0 ? FMath::Pow(FMath::Max(FMath::Cos(Time * UE_DOUBLE_TWO_PI * 2.0), 0.0), 2.0) : 0.0;
	BirdBody->SetRelativeRotation(FQuat(FVector::XAxisVector, FMath::DegreesToRadians(30.0 - 18.0 * Peck)));
	SetSize(Bird, Grow(Open, 0.6, 0.3));
}
