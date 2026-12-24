#include "Game/WaterfallIslandCaseComponent.h"

#include "Components/StaticMeshComponent.h"

namespace
{
	constexpr double BeachHeight = 35.0;
	constexpr double TrunkLength = 42.0;
	constexpr double TrunkLean = 9.0;		// 꼭대기가 밑동에서 벗어난 거리. Tools/make_island_meshes.js의 CaseTrunk와 같다.
	constexpr double FallDistance = 57.0;	// 가운데에서 귀퉁이의 물길 끝까지
	constexpr int32 NumFronds = 9;
	constexpr int32 NumGulls = 3;

	const FLinearColor RockColor(0.2f, 0.15f, 0.11f);
	const FLinearColor TurfColor(0.08f, 0.26f, 0.04f);
	const FLinearColor SandColor(0.68f, 0.52f, 0.3f);
	const FLinearColor BarkColor(0.28f, 0.17f, 0.08f);
	const FLinearColor FrondColor(0.08f, 0.32f, 0.04f);
	const FLinearColor CoconutColor(0.16f, 0.07f, 0.025f);
	const FLinearColor CloudColor(0.8f, 0.84f, 0.9f);
	const FLinearColor GullColor(0.85f, 0.85f, 0.83f);
	const FPuzzleFinish RockFinish{0.f, 0.88f, 0.02f};
	const FPuzzleFinish SandFinish{0.f, 0.9f, 0.03f};
	const FPuzzleFinish LeafFinish{0.f, 0.55f, 0.05f};
	const FPuzzleFinish CloudFinish{0.f, 1.f, 0.12f};
	const FPuzzleFinish GullFinish{0.f, 0.6f, 0.08f};
}

UWaterfallIslandCaseComponent::UWaterfallIslandCaseComponent()
{
	const TCHAR* const Names[] = {TEXT("SM_Island_CaseRock"), TEXT("SM_Island_CaseTurf"), TEXT("SM_Island_CasePillars"), TEXT("SM_Island_CaseBeach"), TEXT("SM_Island_CaseScrub"), TEXT("SM_Island_CaseFall"), TEXT("SM_Island_CaseCloud"),
		TEXT("SM_Island_CaseTrunk"), TEXT("SM_Island_CaseFrond"), TEXT("SM_Island_CaseCoconuts"), TEXT("SM_Island_CaseGull"), TEXT("SM_Island_CaseGullWing")};
	LoadMeshes(Names);
}

void UWaterfallIslandCaseComponent::Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance)
{
	SetStanding(FVector(PuzzleDirToVector(Faces[TEXT("Hibiscus")])), FVector(PuzzleDirToVector(Faces[TEXT("Palm")])));

	AddBody(0, TEXT("SM_Island_CaseCloud"), -FVector::UpVector, CloudColor, CloudFinish);
	AddBody(1, TEXT("SM_Island_CaseRock"), -FVector::UpVector, RockColor, RockFinish);
	AddBody(2, TEXT("SM_Island_CaseTurf"), -FVector::UpVector, TurfColor, LeafFinish);
	AddBody(3, TEXT("SM_Island_CasePillars"), FVector::UpVector, RockColor, RockFinish);
	AddBody(4, TEXT("SM_Island_CaseBeach"), FVector::UpVector, SandColor, SandFinish);
	AddBody(5, TEXT("SM_Island_CaseScrub"), FVector::UpVector, TurfColor, LeafFinish);
	for (int32 Corner = 0; Corner < 4; ++Corner)
	{
		const FRotator Out(0, 45.0 + 90.0 * Corner, 0);
		Falls.Add(AddPart(5, TEXT("SM_Island_CaseFall"), AddPivot(Out.RotateVector(FVector(FallDistance, 0, 0)) + FVector(0, 0, BeachHeight + 0.6), Out), FLinearColor::White, {}));
		MakeWater(Falls.Last(), 5.2f);
	}

	Palm = AddPivot(FVector(0, 0, BeachHeight - 1.0));
	AddPart(5, TEXT("SM_Island_CaseTrunk"), Palm, BarkColor, RockFinish);
	AddPart(5, TEXT("SM_Island_CaseCoconuts"), Palm, CoconutColor, RockFinish, FTransform(FVector(TrunkLean, 0, TrunkLength)));
	for (int32 Index = 0; Index < NumFronds; ++Index)
	{
		Fronds.Add(AddPivot(FVector(TrunkLean, 0, TrunkLength), FRotator::ZeroRotator, Palm));
		AddPart(5, TEXT("SM_Island_CaseFrond"), Fronds.Last(), FrondColor, LeafFinish);
	}
	for (int32 Index = 0; Index < NumGulls; ++Index)
	{
		USceneComponent* Body = AddPivot(FVector::ZeroVector);
		Gulls.Add(Body);
		AddPart(5, TEXT("SM_Island_CaseGull"), Body, GullColor, GullFinish);
		for (const double Side : {1.0, -1.0})
		{
			Gulls.Add(AddPivot(FVector::ZeroVector, FRotator::ZeroRotator, Body));
			Gulls.Last()->SetRelativeScale3D(FVector(1, Side, 1));
			AddPart(5, TEXT("SM_Island_CaseGullWing"), Gulls.Last(), GullColor, GullFinish);
		}
	}
}

void UWaterfallIslandCaseComponent::Animate(double DeltaSeconds, double Beat, double Open)
{
	for (int32 Corner = 0; Corner < Falls.Num(); ++Corner)
	{
		SetFlow(Falls[Corner], Grow(Open, 0.06 * Corner, 0.45));
	}
	const double Grown = Grow(Open, 0.2, 0.6);
	const double Wind = FMath::Sin(Beat * UE_DOUBLE_PI / 4.0);
	Palm->SetRelativeScale3D(FVector(FMath::Lerp(0.25, 1.0, Grown), FMath::Lerp(0.25, 1.0, Grown), FMath::Lerp(0.12, 1.0, Grown)));
	Palm->SetRelativeRotation(FQuat(FVector::YAxisVector, FMath::DegreesToRadians(2.0 * Wind)));
	for (int32 Index = 0; Index < Fronds.Num(); ++Index)
	{
		// 말려 서 있던 잎이 펴지며 둥글게 늘어진다.
		const double Lean = FMath::Lerp(72.0, Index % 2 ? 24.0 : 2.0, Grown) + 3.0 * FMath::Sin(Beat * UE_DOUBLE_PI / 2.0 + Index * 1.7);
		Fronds[Index]->SetRelativeRotation(FRotator(Lean, 360.0 * Index / NumFronds, 0));
	}
	const double Flown = Grow(Open, 0.5, 0.5);
	for (int32 Index = 0; Index < NumGulls; ++Index)
	{
		const double Degrees = Beat * (8.0 + Index) + 120.0 * Index;
		const FRotator Along(0, Degrees, 0);
		USceneComponent* Body = Gulls[Index * 3];
		Body->SetRelativeLocationAndRotation(Along.RotateVector(FVector(FMath::Lerp(20.0, 58.0 + 6.0 * Index, Flown), 0, 0)) + FVector(0, 0, FMath::Lerp(40.0, 66.0 + 14.0 * Index + 5.0 * FMath::Sin(Beat * 0.4 + Index), Flown)), FRotator(0, Degrees + 90.0, 14.0));
		SetSize(Body, 1.5 * Flown);
		for (int32 Side = 0; Side < 2; ++Side)
		{
			// 몇 번 젓고는 바람을 타고 미끄러진다.
			const double Flap = 8.0 + 26.0 * FMath::Sin(Beat * UE_DOUBLE_TWO_PI + Index) * FMath::Max(FMath::Sin(Beat * 0.8 + Index * 2.0), 0.0);
			Gulls[Index * 3 + 1 + Side]->SetRelativeRotation(FQuat(FVector::XAxisVector, FMath::DegreesToRadians(Side ? -Flap : Flap)));
		}
	}
}
