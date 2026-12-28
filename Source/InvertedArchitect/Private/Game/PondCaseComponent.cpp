#include "Game/PondCaseComponent.h"

#include "Components/StaticMeshComponent.h"

namespace
{
	constexpr int32 PetalsPerRing = 8;
	constexpr int32 NumRings = 3;
	/** 겹마다 꽃잎의 밑이 놓인 반지름, 오므렸을 때와 피었을 때 바깥으로 누운 각도, 크기. 바깥 겹부터이다. */
	constexpr double RingRadius[] = {10.0, 8.0, 5.5};
	constexpr double ShutDegrees[] = {-6.0, -9.0, -10.0};
	constexpr double OpenDegrees[] = {68.0, 52.0, 34.0};
	constexpr double RingSize[] = {1.12, 1.05, 0.88};
	constexpr double FlowerHeight = 57.0;
	constexpr double WaterHeight = -26.6;
	constexpr int32 NumFish = 4;
	constexpr double FishRadius = 49.0;

	const FLinearColor StoneColor(0.26f, 0.26f, 0.23f);
	const FLinearColor RockColor(0.33f, 0.36f, 0.36f);
	const FLinearColor WaterColor(0.015f, 0.24f, 0.27f);
	const FLinearColor PadColor(0.12f, 0.36f, 0.06f);
	const FLinearColor ReedColor(0.12f, 0.28f, 0.05f);
	const FLinearColor HeadColor(0.16f, 0.06f, 0.02f);
	const FLinearColor BambooColor(0.42f, 0.4f, 0.09f);
	const FLinearColor PetalColors[] = {{0.88f, 0.2f, 0.36f}, {0.92f, 0.34f, 0.46f}, {0.95f, 0.54f, 0.6f}};
	const FLinearColor TieColor(0.3f, 0.17f, 0.07f);
	const FLinearColor LampColor(1.f, 0.55f, 0.16f);
	const FLinearColor EyeColor(0.01f, 0.01f, 0.012f);
	const FLinearColor DragonflyColor(0.02f, 0.26f, 0.5f);
	const FLinearColor WingColor(0.62f, 0.82f, 0.9f);
	const FLinearColor SeedpodColor(0.5f, 0.55f, 0.1f);
	const FLinearColor StamenColor(0.95f, 0.6f, 0.08f);
	const FLinearColor KoiColors[] = {{0.85f, 0.82f, 0.74f}, {0.9f, 0.45f, 0.06f}};
	const FLinearColor MarkColors[] = {{0.8f, 0.12f, 0.03f}, {0.85f, 0.8f, 0.7f}};
	const FPuzzleFinish StoneFinish{0.f, 0.85f, 0.02f};
	const FPuzzleFinish WaterFinish{0.f, 0.06f, 0.15f};
	const FPuzzleFinish LeafFinish{0.f, 0.5f, 0.03f};
	const FPuzzleFinish PetalFinish{0.f, 0.45f, 0.1f};
	const FPuzzleFinish LampFinish{0.f, 0.4f, 0.9f};
	const FPuzzleFinish FishFinish{0.f, 0.25f, 0.1f};
}

UPondCaseComponent::UPondCaseComponent()
{
	const TCHAR* const Names[] = {TEXT("SM_Pond_CaseBasin"), TEXT("SM_Pond_CaseRocks"), TEXT("SM_Pond_CaseWater"), TEXT("SM_Pond_CasePads"), TEXT("SM_Pond_CaseReeds"), TEXT("SM_Pond_CaseHeads"), TEXT("SM_Pond_CaseBamboo"),
		TEXT("SM_Pond_CasePetal"), TEXT("SM_Pond_CaseSeedpod"), TEXT("SM_Pond_CaseStamens"), TEXT("SM_Pond_CaseLeaves"), TEXT("SM_Pond_CaseKoi"), TEXT("SM_Pond_CaseKoiMarks"),
		TEXT("SM_Pond_CaseKoiEyes"), TEXT("SM_Pond_CaseTies"), TEXT("SM_Pond_CaseLantern"), TEXT("SM_Pond_CaseLamp"), TEXT("SM_Pond_CaseDragonfly"), TEXT("SM_Pond_CaseDragonWing")};
	LoadMeshes(Names);
}

void UPondCaseComponent::Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance)
{
	SetStanding(FVector(PuzzleDirToVector(Faces[TEXT("Koi")])), FVector(PuzzleDirToVector(Faces[TEXT("Lotus")])));

	AddBody(0, TEXT("SM_Pond_CaseBasin"), -FVector::UpVector, StoneColor, StoneFinish);
	AddBody(1, TEXT("SM_Pond_CaseRocks"), -FVector::UpVector, RockColor, StoneFinish);
	AddBody(1, TEXT("SM_Pond_CaseBamboo"), FVector::UpVector, BambooColor, LeafFinish);
	AddBody(1, TEXT("SM_Pond_CaseTies"), FVector::UpVector, TieColor, LeafFinish);
	AddBody(3, TEXT("SM_Pond_CaseLantern"), -FVector::UpVector, RockColor, StoneFinish);
	AddBody(3, TEXT("SM_Pond_CaseLamp"), -FVector::UpVector, LampColor, LampFinish);
	AddBody(2, TEXT("SM_Pond_CaseWater"), -FVector::UpVector * 0.1, WaterColor, WaterFinish);
	AddBody(3, TEXT("SM_Pond_CasePads"), FVector::UpVector * 0.3, PadColor, LeafFinish);
	AddBody(3, TEXT("SM_Pond_CaseReeds"), -FVector::UpVector * 0.5, ReedColor, LeafFinish);
	AddBody(3, TEXT("SM_Pond_CaseHeads"), -FVector::UpVector * 0.5, HeadColor, LeafFinish);
	AddBody(4, TEXT("SM_Pond_CaseLeaves"), FVector::UpVector, PadColor, LeafFinish);

	for (int32 Ring = 0; Ring < NumRings; ++Ring)
	{
		for (int32 Petal = 0; Petal < PetalsPerRing; ++Petal)
		{
			const FRotator Turn(0, 360.0 * (Petal + 0.5 * (Ring % 2)) / PetalsPerRing, 0);
			Petals.Add(AddPivot(Turn.RotateVector(FVector(RingRadius[Ring], 0, 0)) + FVector(0, 0, FlowerHeight), Turn));
			AddPart(5, TEXT("SM_Pond_CasePetal"), Petals.Last(), PetalColors[Ring], PetalFinish);
		}
	}
	Heart = AddPivot(FVector(0, 0, FlowerHeight));
	AddPart(5, TEXT("SM_Pond_CaseSeedpod"), Heart, SeedpodColor, PetalFinish);
	AddPart(5, TEXT("SM_Pond_CaseStamens"), Heart, StamenColor, PetalFinish);
	for (int32 Index = 0; Index < NumFish; ++Index)
	{
		Fish.Add(AddPivot(FVector::ZeroVector));
		AddPart(4, TEXT("SM_Pond_CaseKoi"), Fish.Last(), KoiColors[Index % 2], FishFinish);
		AddPart(4, TEXT("SM_Pond_CaseKoiMarks"), Fish.Last(), MarkColors[Index % 2], FishFinish);
		AddPart(4, TEXT("SM_Pond_CaseKoiEyes"), Fish.Last(), EyeColor, FishFinish);
	}
	Dragonfly = AddPivot(FVector::ZeroVector);
	AddPart(5, TEXT("SM_Pond_CaseDragonfly"), Dragonfly, DragonflyColor, FishFinish);
	for (const double Side : {1.0, -1.0})
	{
		Wings.Add(AddPivot(FVector::ZeroVector, FRotator::ZeroRotator, Dragonfly));
		Wings.Last()->SetRelativeScale3D(FVector(1, Side, 1));
		AddPart(5, TEXT("SM_Pond_CaseDragonWing"), Wings.Last(), WingColor, FishFinish);
	}
}

void UPondCaseComponent::Animate(double DeltaSeconds, double Beat, double Open)
{
	for (int32 Index = 0; Index < Petals.Num(); ++Index)
	{
		// 바깥 겹부터 벌어지고, 핀 뒤에는 숨 쉬듯 살짝 움직인다.
		const int32 Ring = Index / PetalsPerRing;
		const double Bloom = Grow(Open, 0.18 * Ring, 0.6);
		const double Lean = FMath::Lerp(ShutDegrees[Ring], OpenDegrees[Ring], Bloom) + 2.0 * Bloom * FMath::Sin(Beat * UE_DOUBLE_PI / 4.0 - Ring * 0.6);
		Petals[Index]->SetRelativeRotation(FRotator(0, 360.0 * (Index % PetalsPerRing + 0.5 * (Ring % 2)) / PetalsPerRing, 0).Quaternion() * FQuat(FVector::YAxisVector, FMath::DegreesToRadians(Lean)));
		SetSize(Petals[Index], RingSize[Ring] * FMath::Lerp(0.62, 1.0, Bloom));
	}
	SetSize(Heart, FMath::Lerp(0.5, 1.0, Grow(Open, 0.3)));
	for (int32 Index = 0; Index < Fish.Num(); ++Index)
	{
		// 큐브와 기둥 사이를 줄지어 돌며 꼬리를 친다.
		const double Degrees = Beat * 9.0 + 90.0 * Index + 9.0 * FMath::Sin(Beat * 0.3 + Index * 2.0);
		Fish[Index]->SetRelativeLocationAndRotation(FRotator(0, Degrees, 0).RotateVector(FVector(FishRadius, 0, 0)) + FVector(0, 0, WaterHeight), FRotator(0, Degrees + 90.0 + 8.0 * FMath::Sin(Beat * UE_DOUBLE_PI + Index), 0));
	}
	// 오른쪽 앞의 물 위를 맴돌다가 이따금 제자리에 멈춘다.
	const double Hover = Beat * 0.35 + 0.8 * FMath::Sin(Beat * 0.35);
	Dragonfly->SetRelativeLocationAndRotation(FVector(56.0 + 5.0 * FMath::Cos(Hover), -24.0 + 9.0 * FMath::Sin(Hover), -4.0 + 2.5 * FMath::Sin(Beat * 0.5)), FRotator(0, FMath::RadiansToDegrees(Hover) + 90.0, 0));
	for (int32 Side = 0; Side < Wings.Num(); ++Side)
	{
		const double Flap = 16.0 * FMath::Sin(Beat * UE_DOUBLE_TWO_PI * 4.0);
		Wings[Side]->SetRelativeRotation(FQuat(FVector::XAxisVector, FMath::DegreesToRadians(Side ? -Flap : Flap)));
	}
	SetSize(Dragonfly, 0.85 * Grow(Open, 0.4));
}
