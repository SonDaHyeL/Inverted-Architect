#include "Game/WaterfallIslandCaseComponent.h"

#include "Components/StaticMeshComponent.h"

namespace
{
	// 자리는 Tools/make_island_meshes.js와 같고 Y만 뒤집혔다.
	const FVector PalmPlace(-49, 9, 34);
	const FVector FallPlace(-10, 40, 31.4);		// 초승달 모양 섬의 양 끝
	constexpr double TrunkLength = 40.0;
	constexpr double TrunkLean = 9.0;		// 꼭대기가 밑동에서 벗어난 거리. CaseTrunk와 같다.
	constexpr int32 NumFronds = 8;
	constexpr int32 NumGulls = 2;

	const FLinearColor RockColor(0.33f, 0.14f, 0.075f);
	const FLinearColor LeafColor(0.12f, 0.32f, 0.04f);
	const FLinearColor SandColor(0.8f, 0.58f, 0.32f);
	const FLinearColor BarkColor(0.4f, 0.22f, 0.09f);
	const FLinearColor FrondColor(0.12f, 0.36f, 0.04f);
	const FLinearColor CoconutColor(0.16f, 0.07f, 0.025f);
	const FLinearColor CloudColor(0.8f, 0.84f, 0.9f);
	const FLinearColor BandColor(0.85f, 0.5f, 0.15f);
	const FLinearColor LagoonColor(0.02f, 0.38f, 0.4f);
	const FLinearColor BoulderColor(0.42f, 0.22f, 0.12f);
	const FLinearColor FlowerColor(0.88f, 0.1f, 0.07f);
	const FLinearColor StamenColor(0.95f, 0.6f, 0.08f);
	const FLinearColor BeakColor(0.95f, 0.45f, 0.05f);
	const FLinearColor GullColor(0.85f, 0.85f, 0.83f);
	const FPuzzleFinish RockFinish{0.f, 0.88f, 0.02f};
	const FPuzzleFinish SandFinish{0.f, 0.9f, 0.03f};
	const FPuzzleFinish BandFinish{0.95f, 0.24f, 0.03f};
	const FPuzzleFinish LagoonFinish{0.f, 0.06f, 0.15f};
	const FPuzzleFinish LeafFinish{0.f, 0.55f, 0.05f};
	const FPuzzleFinish CloudFinish{0.f, 1.f, 0.12f};
	const FPuzzleFinish GullFinish{0.f, 0.6f, 0.08f};
}

UWaterfallIslandCaseComponent::UWaterfallIslandCaseComponent()
{
	const TCHAR* const Names[] = {TEXT("SM_Island_CaseRock"), TEXT("SM_Island_CaseBand"), TEXT("SM_Island_CaseSand"), TEXT("SM_Island_CaseLagoon"), TEXT("SM_Island_CaseBoulders"), TEXT("SM_Island_CaseLeaves"), TEXT("SM_Island_CaseFlowers"), TEXT("SM_Island_CaseStamens"),
		TEXT("SM_Island_CaseFall"), TEXT("SM_Island_CaseCloud"), TEXT("SM_Island_CaseMist"), TEXT("SM_Island_CaseTrunk"), TEXT("SM_Island_CaseFrond"), TEXT("SM_Island_CaseCoconuts"), TEXT("SM_Island_CaseGull"), TEXT("SM_Island_CaseGullWing"), TEXT("SM_Island_CaseGullBeak")};
	LoadMeshes(Names);
}

void UWaterfallIslandCaseComponent::Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance)
{
	SetStanding(FVector(PuzzleDirToVector(Faces[TEXT("Hibiscus")])), FVector(PuzzleDirToVector(Faces[TEXT("Palm")])));

	AddBody(0, TEXT("SM_Island_CaseCloud"), -FVector::UpVector, CloudColor, CloudFinish);
	AddBody(1, TEXT("SM_Island_CaseRock"), -FVector::UpVector, RockColor, RockFinish);
	AddBody(2, TEXT("SM_Island_CaseBand"), -FVector::UpVector, BandColor, BandFinish);
	AddBody(3, TEXT("SM_Island_CaseSand"), FVector::UpVector, SandColor, SandFinish);
	AddBody(3, TEXT("SM_Island_CaseBoulders"), FVector::UpVector, BoulderColor, RockFinish);
	AddBody(4, TEXT("SM_Island_CaseLagoon"), FVector::UpVector * 0.1, LagoonColor, LagoonFinish);
	AddBody(4, TEXT("SM_Island_CaseLeaves"), FVector::UpVector, LeafColor, LeafFinish);
	AddBody(5, TEXT("SM_Island_CaseFlowers"), FVector::UpVector, FlowerColor, LeafFinish);
	AddBody(5, TEXT("SM_Island_CaseStamens"), FVector::UpVector, StamenColor, LeafFinish);
	for (const double Side : {1.0, -1.0})
	{
		Falls.Add(AddPart(5, TEXT("SM_Island_CaseFall"), AddPivot(FallPlace * FVector(1, Side, 1)), FLinearColor::White, {}));
		MakeWater(Falls.Last(), 6.2f);
	}
	Mist = AddPivot(FVector::ZeroVector);
	AddPart(5, TEXT("SM_Island_CaseMist"), Mist, CloudColor, CloudFinish)->SetCastShadow(false);

	Palm = AddPivot(PalmPlace);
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
		AddPart(5, TEXT("SM_Island_CaseGullBeak"), Body, BeakColor, GullFinish);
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
	for (int32 Side = 0; Side < Falls.Num(); ++Side)
	{
		SetFlow(Falls[Side], Grow(Open, 0.1 * Side, 0.45));
	}
	// 물이 닿은 자리에서 물안개가 피어오른다.
	const double Risen = Grow(Open, 0.35, 0.3);
	Mist->SetRelativeScale3D(FVector(1, 1, FMath::Lerp(0.8, 1.0, Risen)));
	Mist->SetRelativeLocation(FVector(0, 0, FMath::Lerp(-24.0, 0.0, Risen) + 1.2 * FMath::Sin(Beat * UE_DOUBLE_PI / 2.0)));
	const double Grown = Grow(Open, 0.2, 0.6);
	const double Wind = FMath::Sin(Beat * UE_DOUBLE_PI / 4.0);
	Palm->SetRelativeScale3D(FVector(FMath::Lerp(0.25, 1.25, Grown), FMath::Lerp(0.25, 1.25, Grown), FMath::Lerp(0.12, 1.2, Grown)));
	Palm->SetRelativeRotation(FQuat(FVector::YAxisVector, FMath::DegreesToRadians(2.0 * Wind)));
	for (int32 Index = 0; Index < Fronds.Num(); ++Index)
	{
		// 말려 서 있던 잎이 펴지며 둥글게 늘어진다.
		const double Lean = FMath::Lerp(72.0, Index % 2 ? 26.0 : 6.0, Grown) + 3.0 * FMath::Sin(Beat * UE_DOUBLE_PI / 2.0 + Index * 1.7);
		Fronds[Index]->SetRelativeRotation(FRotator(Lean, 360.0 * Index / NumFronds, 0));
	}
	const double Flown = Grow(Open, 0.5, 0.5);
	for (int32 Index = 0; Index < NumGulls; ++Index)
	{
		const double Degrees = Beat * (8.0 + Index) + 180.0 * Index;
		const FRotator Along(0, Degrees, 0);
		USceneComponent* Body = Gulls[Index * 3];
		Body->SetRelativeLocationAndRotation(Along.RotateVector(FVector(FMath::Lerp(20.0, 56.0 + 8.0 * Index, Flown), 0, 0)) + FVector(0, 0, FMath::Lerp(40.0, 58.0 + 38.0 * Index + 5.0 * FMath::Sin(Beat * 0.4 + Index), Flown)), FRotator(0, Degrees + 90.0, 14.0));
		SetSize(Body, 1.7 * Flown);
		for (int32 Side = 0; Side < 2; ++Side)
		{
			// 몇 번 젓고는 바람을 타고 미끄러진다.
			const double Flap = 8.0 + 26.0 * FMath::Sin(Beat * UE_DOUBLE_TWO_PI + Index) * FMath::Max(FMath::Sin(Beat * 0.8 + Index * 2.0), 0.0);
			Gulls[Index * 3 + 1 + Side]->SetRelativeRotation(FQuat(FVector::XAxisVector, FMath::DegreesToRadians(Side ? -Flap : Flap)));
		}
	}
}
