#include "Game/GumballCaseComponent.h"

#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
	constexpr double TableTop = -82.0;
	constexpr double BallRadius = 8.3;
	constexpr double RollBeats = 12.0;	// 껌볼 하나가 나와서 사라질 때까지
	constexpr double GlobeHeight = 85.0;
	const FVector HandlePlace(51, 0, -47);
	const FVector LollyPlace(62, 58, -72);

	const FLinearColor RedColor(0.72f, 0.025f, 0.035f);
	const FLinearColor CreamColor(0.88f, 0.8f, 0.68f);
	const FLinearColor GoldColor(0.95f, 0.55f, 0.1f);
	const FLinearColor DarkColor(0.07f, 0.02f, 0.02f);
	const FLinearColor SkyColor(0.06f, 0.38f, 0.8f);
	const FLinearColor YolkColor(0.97f, 0.56f, 0.04f);
	const FLinearColor MintColor(0.16f, 0.62f, 0.34f);
	const FLinearColor PinkColor(0.88f, 0.24f, 0.42f);
	const FPuzzleFinish PaintFinish{0.f, 0.16f, 0.04f};
	const FPuzzleFinish GoldFinish{0.95f, 0.24f, 0.04f};
	const FPuzzleFinish CandyFinish{0.f, 0.12f, 0.06f};
	const FPuzzleFinish DarkFinish{0.f, 0.8f, 0.f};
}

UGumballCaseComponent::UGumballCaseComponent()
{
	LoadMeshes({TEXT("SM_Gumball_CaseBase"), TEXT("SM_Gumball_CaseTray"), TEXT("SM_Gumball_CaseMouth"), TEXT("SM_Gumball_CaseLip"), TEXT("SM_Gumball_CaseHandle"), TEXT("SM_Gumball_CaseNeck"), 
		TEXT("SM_Gumball_CaseGlobe"), TEXT("SM_Gumball_CaseCap"), TEXT("SM_Gumball_CaseBallsA"), TEXT("SM_Gumball_CaseBallsB"), TEXT("SM_Gumball_CaseBallsC"), TEXT("SM_Gumball_CaseBallsD"), 
		TEXT("SM_Gumball_CaseBall"), TEXT("SM_Gumball_CaseSweet"), TEXT("SM_Gumball_CaseWrapper"), TEXT("SM_Gumball_CaseLolly"), TEXT("SM_Gumball_CaseStick")});
	GlassMaterial = ConstructorHelpers::FObjectFinder<UMaterialInterface>(TEXT("/Game/Materials/M_Bubble.M_Bubble")).Object;
}

void UGumballCaseComponent::Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance)
{
	SetStanding(FVector(PuzzleDirToVector(Faces[TEXT("Coin")])), FVector(PuzzleDirToVector(Faces[TEXT("Lolly")])));
	const FVector Up = FVector::UpVector;

	AddBody(0, TEXT("SM_Gumball_CaseBase"), -Up, RedColor, PaintFinish);
	AddBody(0, TEXT("SM_Gumball_CaseTray"), FVector::ForwardVector, GoldColor, GoldFinish);
	AddBody(0, TEXT("SM_Gumball_CaseMouth"), FVector::ForwardVector, DarkColor, DarkFinish);
	AddBody(0, TEXT("SM_Gumball_CaseLip"), FVector::ForwardVector, GoldColor, GoldFinish);
	Handle = AddPivot(HandlePlace);
	AddPart(1, TEXT("SM_Gumball_CaseHandle"), Handle, GoldColor, GoldFinish);
	AddBody(1, TEXT("SM_Gumball_CaseNeck"), Up, RedColor, PaintFinish);
	const TTuple<const TCHAR*, FLinearColor> Balls[] = {{TEXT("SM_Gumball_CaseBallsA"), RedColor}, {TEXT("SM_Gumball_CaseBallsB"), YolkColor}, {TEXT("SM_Gumball_CaseBallsC"), SkyColor}, {TEXT("SM_Gumball_CaseBallsD"), CreamColor}};
	for (const auto& [Mesh, Color] : Balls)
	{
		Pile.Add(AddPivot(FVector(0, 0, GlobeHeight)));
		AddPart(2, Mesh, Pile.Last(), Color, CandyFinish, FTransform(FVector(0, 0, -GlobeHeight)));
	}
	UStaticMeshComponent* Globe = AddBody(3, TEXT("SM_Gumball_CaseGlobe"), Up, FLinearColor::White, {});
	UMaterialInstanceDynamic* Glass = Globe->CreateDynamicMaterialInstance(0, GlassMaterial);
	Glass->SetVectorParameterValue(TEXT("Color"), FLinearColor(0.7f, 0.8f, 0.9f));
	Glass->SetScalarParameterValue(TEXT("Film"), 0.06f);
	Globe->SetCastShadow(false);
	AddBody(4, TEXT("SM_Gumball_CaseCap"), Up, RedColor, PaintFinish);

	// 탁자에 놓인 사탕
	const TTuple<FVector, double, FLinearColor> Sweets[] = {{FVector(56, -62, TableTop + 7), 35.0, PinkColor}, {FVector(34, 78, TableTop + 7), -20.0, MintColor}, {FVector(22, -76, TableTop + 7), 80.0, YolkColor}};
	for (const auto& [Place, Yaw, Color] : Sweets)
	{
		USceneComponent* Pivot = AddPivot(Place, FRotator(0, Yaw, 0));
		AddPart(5, TEXT("SM_Gumball_CaseSweet"), Pivot, Color, CandyFinish);
		AddPart(5, TEXT("SM_Gumball_CaseWrapper"), Pivot, Color, CandyFinish);
	}
	Lolly = AddPivot(LollyPlace, FRotator(-12, 118, 0));
	AddPart(5, TEXT("SM_Gumball_CaseLolly"), Lolly, RedColor, CandyFinish);
	AddPart(5, TEXT("SM_Gumball_CaseStick"), Lolly, CreamColor, PaintFinish);
	for (const FLinearColor& Color : {SkyColor, YolkColor, PinkColor})
	{
		Rolling.Add(AddPivot(FVector::ZeroVector));
		AddPart(5, TEXT("SM_Gumball_CaseBall"), Rolling.Last(), Color, CandyFinish);
	}
	Animate(0, 0, 0);
}

void UGumballCaseComponent::Animate(double DeltaSeconds, double Beat, double Open)
{
	const double Move = Grow(Open, 0.1, 0.9);
	const double Count = RollBeats / Rolling.Num();
	// 네 박마다 손잡이가 두 박에 걸쳐 반 바퀴 돌고, 통 속의 껌볼이 덜컥 흔들린다.
	const double Bar = Beat / Count;
	const double Crank = FMath::SmoothStep(0.0, 1.0, FMath::Clamp(FMath::Frac(Bar) * Count / 2.0, 0.0, 1.0));
	if (Open <= 0)
	{
		FirstBar = FMath::CeilToDouble(Bar);	// 완성된 뒤의 첫 마디부터 센다.
	}
	Handle->SetRelativeRotation(FRotator(0, 0, 180.0 * FMath::Max(FMath::Floor(Bar) + Crank - FirstBar, 0.0)));
	for (int32 Index = 0; Index < Pile.Num(); ++Index)
	{
		const double Shake = Move * FMath::Exp(-3.0 * FMath::Frac(Beat)) * FMath::Sin(FMath::Frac(Beat) * 14.0 + Index * 1.6);
		Pile[Index]->SetRelativeRotation(FRotator(1.2 * Shake, 0, 1.2 * FMath::Cos(Index * 1.6) * Shake));
	}
	const FVector Mouth(48, 0, -61), Dish(57, 0, -68.5);
	for (int32 Index = 0; Index < Rolling.Num(); ++Index)
	{
		const double Since = FMath::Frac(Beat / RollBeats - static_cast<double>(Index) / Rolling.Num()) * RollBeats - 0.75;
		const double Side = Index % 2 ? 1.0 : -1.0;
		const FVector Floor(90, 16.0 * Side, TableTop + BallRadius);
		const FVector Away(72 - 14.0 * Index, (86.0 + 6.0 * Index) * Side, TableTop + BallRadius);
		const double Drop = FMath::Clamp(Since / 0.5, 0.0, 1.0), Hop = FMath::Clamp((Since - 1.25) / 0.75, 0.0, 1.0), Roll = FMath::Clamp((Since - 2.0) / 3.5, 0.0, 1.0);
		FVector Place = FMath::Lerp(Mouth, Dish, Drop);
		Place = FMath::Lerp(Place, Floor, Hop) + FVector(0, 0, 22.0 * FMath::Sin(Hop * UE_DOUBLE_PI));
		const double Slow = 1.0 - (1.0 - Roll) * (1.0 - Roll);
		Place = FMath::Lerp(Place, Away, Slow);
		Rolling[Index]->SetRelativeLocation(Place);
		SetSize(Rolling[Index], 0.92 * Move * FMath::Clamp(FMath::Min(Since * 6.0, (RollBeats - 1.5 - Since) * 1.5), 0.0, 1.0));
	}
	Lolly->SetRelativeRotation(FRotator(-12, 118.0 + 6.0 * Move * FMath::Sin(Beat * UE_DOUBLE_PI / 2.0), 0));
}
