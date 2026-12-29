#include "Game/ChocolateCaseComponent.h"

#include "Components/StaticMeshComponent.h"

namespace
{
	const FVector HingePlace(-40, 0, -14);
	const FVector BowPlace(87, 0, -30);
	constexpr double LidOpen = 108.0;
	constexpr double FloorTop = -24.5;

	const FLinearColor BoxColor(0.62f, 0.13f, 0.2f);
	const FLinearColor LinerColor(0.9f, 0.62f, 0.6f);
	const FLinearColor FloorColor(0.86f, 0.52f, 0.52f);
	const FLinearColor RibbonColor(0.95f, 0.56f, 0.14f);
	const FLinearColor PaperColor(0.72f, 0.4f, 0.14f);
	const FLinearColor DarkColor(0.075f, 0.024f, 0.011f);
	const FLinearColor MilkColor(0.24f, 0.085f, 0.03f);
	const FLinearColor WhiteColor(0.88f, 0.74f, 0.54f);
	const FLinearColor PinkColor(0.85f, 0.24f, 0.36f);
	const FLinearColor NutColor(0.5f, 0.22f, 0.06f);
	const FLinearColor ShellColor(0.62f, 0.4f, 0.2f);
	const FPuzzleFinish PaperFinish{0.f, 0.45f, 0.04f};
	const FPuzzleFinish SatinFinish{0.4f, 0.32f, 0.05f};
	const FPuzzleFinish GoldFinish{0.85f, 0.36f, 0.05f};
	const FPuzzleFinish ChocoFinish{0.f, 0.24f, 0.04f};
}

UChocolateCaseComponent::UChocolateCaseComponent()
{
	LoadMeshes({TEXT("SM_Chocolate_CaseBox"), TEXT("SM_Chocolate_CaseLiner"), TEXT("SM_Chocolate_CaseFloor"), TEXT("SM_Chocolate_CaseLid"), TEXT("SM_Chocolate_CaseLidInside"), TEXT("SM_Chocolate_CaseLidRibbon"), 
		TEXT("SM_Chocolate_CaseRibbon"), TEXT("SM_Chocolate_CaseBow"), TEXT("SM_Chocolate_CaseCup"), TEXT("SM_Chocolate_CaseChocHeart"), TEXT("SM_Chocolate_CaseChocBall"), TEXT("SM_Chocolate_CaseChocShell"), 
		TEXT("SM_Chocolate_CaseChocSquare"), TEXT("SM_Chocolate_CaseChocSwirl"), TEXT("SM_Chocolate_CaseChocEgg"), TEXT("SM_Chocolate_CaseNut"), TEXT("SM_Chocolate_CaseNutCap")});
}

void UChocolateCaseComponent::Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance)
{
	SetStanding(FVector(PuzzleDirToVector(Faces[TEXT("Cone")])), FVector(PuzzleDirToVector(Faces[TEXT("Heart")])));
	const FVector Up = FVector::UpVector;

	AddBody(0, TEXT("SM_Chocolate_CaseBox"), -Up, BoxColor, PaperFinish);
	AddBody(0, TEXT("SM_Chocolate_CaseFloor"), -Up, FloorColor, PaperFinish);
	AddBody(1, TEXT("SM_Chocolate_CaseLiner"), Up, LinerColor, PaperFinish);
	const TTuple<const TCHAR*, FVector, FLinearColor> Sweets[] = {
		{TEXT("SM_Chocolate_CaseChocHeart"), FVector(66, 45, FloorTop), PinkColor}, {TEXT("SM_Chocolate_CaseChocSwirl"), FVector(66, 15, FloorTop), DarkColor},
		{TEXT("SM_Chocolate_CaseChocBall"), FVector(66, -15, FloorTop), MilkColor}, {TEXT("SM_Chocolate_CaseChocShell"), FVector(66, -45, FloorTop), WhiteColor},
		{TEXT("SM_Chocolate_CaseChocSquare"), FVector(30, 48, FloorTop), DarkColor}, {TEXT("SM_Chocolate_CaseChocEgg"), FVector(0, 48, FloorTop), WhiteColor},
		{TEXT("SM_Chocolate_CaseChocEgg"), FVector(30, -48, FloorTop), PinkColor}, {TEXT("SM_Chocolate_CaseChocSquare"), FVector(0, -48, FloorTop), MilkColor}};
	for (const auto& [Mesh, Place, Color] : Sweets)
	{
		const int32 Index = Choices.Num();
		AddPart(2, TEXT("SM_Chocolate_CaseCup"), AddPivot(Place), PaperColor, GoldFinish);
		Choices.Add({AddPivot(Place + FVector(0, 0, 1)), Place + FVector(0, 0, 1), Index * 0.5});
		AddPart(Index < 4 ? 3 : 2, Mesh, Choices.Last().Pivot, Color, ChocoFinish);
	}
	Lid = AddPivot(HingePlace);
	AddPart(4, TEXT("SM_Chocolate_CaseLid"), Lid, BoxColor, PaperFinish);
	AddPart(4, TEXT("SM_Chocolate_CaseLidInside"), Lid, LinerColor, PaperFinish);
	AddPart(4, TEXT("SM_Chocolate_CaseLidRibbon"), Lid, RibbonColor, SatinFinish);
	AddBody(5, TEXT("SM_Chocolate_CaseRibbon"), -Up, RibbonColor, SatinFinish);
	Bow = AddPivot(BowPlace);
	AddPart(5, TEXT("SM_Chocolate_CaseBow"), Bow, RibbonColor, SatinFinish);
	// 탁자에 굴러 나온 헤이즐넛
	for (const FVector& Place : {FVector(98, 48, -50), FVector(108, 31, -50), FVector(100, -50, -50)})
	{
		USceneComponent* Pivot = AddPivot(Place, FRotator(0, Place.Y * 7.0, 0));
		AddPart(5, TEXT("SM_Chocolate_CaseNut"), Pivot, NutColor, ChocoFinish);
		AddPart(5, TEXT("SM_Chocolate_CaseNutCap"), Pivot, ShellColor, PaperFinish);
	}
	Animate(0, 0, 0);
}

void UChocolateCaseComponent::Animate(double DeltaSeconds, double Beat, double Open)
{
	const double Move = Grow(Open, 0.3, 0.7);
	// 뚜껑은 큐브에 닿지 않게 처음부터 조금 열려 있다가 활짝 젖혀지고, 끝에서 살짝 흔들린다.
	const double Swing = Grow(Open, 0.0, 0.8);
	Lid->SetRelativeRotation(FRotator(LidOpen * FMath::Lerp(0.78, 1.0, Swing) + 1.2 * Move * FMath::Sin(Beat * UE_DOUBLE_PI / 2.0), 0, 0));
	for (const FChoice& Choice : Choices)
	{
		const double Air = FMath::Clamp(FMath::Frac((Beat - Choice.Late) / 4.0) * 4.0 / 0.8, 0.0, 1.0);
		const double Squash = 0.1 * Move * FMath::Sin(Air * UE_DOUBLE_TWO_PI);
		Choice.Pivot->SetRelativeLocation(Choice.Home + FVector(0, 0, 11.0 * Move * FMath::Sin(Air * UE_DOUBLE_PI)));
		Choice.Pivot->SetRelativeScale3D(FVector(1.0 - 0.5 * Squash, 1.0 - 0.5 * Squash, 1.0 + Squash));
	}
	const double Flutter = Move * FMath::Exp(-3.0 * FMath::Frac(Beat / 2.0)) * FMath::Sin(FMath::Frac(Beat / 2.0) * 12.0);
	Bow->SetRelativeScale3D(FVector(1.0, 1.0 + 0.05 * Flutter, 1.0 - 0.05 * Flutter));
}
