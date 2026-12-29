#include "Game/CupcakeCaseComponent.h"

#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Game/PuzzleVisuals.h"

namespace
{
	constexpr double CreamBottom = 30.0;
	constexpr double PlateTop = -33.0;
	// 모델은 가져올 때 y가 뒤집힌다. 여기는 뒤집힌 뒤의 자리이다.
	const FVector CherryPlace(-3, 0, 72);
	const FVector FlamePlace(-15, 21, 97);

	const FLinearColor PlateColor(0.8f, 0.76f, 0.7f);
	const FLinearColor NapkinColor(0.75f, 0.62f, 0.45f);
	const FLinearColor CupColor(0.8f, 0.2f, 0.32f);
	const FLinearColor CreamColor(0.88f, 0.78f, 0.62f);
	const FLinearColor CherryColor(0.55f, 0.006f, 0.02f);
	const FLinearColor StemColor(0.16f, 0.2f, 0.03f);
	const FLinearColor BerryColor(0.72f, 0.025f, 0.03f);
	const FLinearColor SeedColor(0.9f, 0.6f, 0.2f);
	const FLinearColor LeafColor(0.12f, 0.36f, 0.04f);
	const FLinearColor CandleColor(0.85f, 0.8f, 0.75f);
	const FLinearColor StripeColor(0.85f, 0.16f, 0.28f);
	const FLinearColor FlameColor(1.f, 0.55f, 0.14f);
	const FPuzzleFinish PlateFinish{0.f, 0.12f, 0.03f};
	const FPuzzleFinish PaperFinish{0.f, 0.7f, 0.03f};
	const FPuzzleFinish CreamFinish{0.f, 0.42f, 0.05f};
	const FPuzzleFinish GlossFinish{0.f, 0.1f, 0.06f};
	const FPuzzleFinish FlameFinish{0.f, 0.3f, 2.2f};
}

UCupcakeCaseComponent::UCupcakeCaseComponent()
{
	LoadMeshes({TEXT("SM_Cupcake_CasePlate"), TEXT("SM_Cupcake_CaseNapkin"), TEXT("SM_Cupcake_CaseCup"), TEXT("SM_Cupcake_CaseCream"), TEXT("SM_Cupcake_CaseCherry"), TEXT("SM_Cupcake_CaseStem"),
		TEXT("SM_Cupcake_CaseBerries"), TEXT("SM_Cupcake_CaseSeeds"), TEXT("SM_Cupcake_CaseLeaves"), TEXT("SM_Cupcake_CaseCandle"), TEXT("SM_Cupcake_CaseStripe"), TEXT("SM_Cupcake_CaseFlame"),
		TEXT("SM_Cupcake_CaseGumball"), TEXT("SM_Cupcake_CaseDrop")});
}

void UCupcakeCaseComponent::Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance)
{
	SetStanding(FVector(PuzzleDirToVector(Faces[TEXT("Flower")])), FVector(PuzzleDirToVector(Faces[TEXT("Candle")])));
	const FVector Up = FVector::UpVector;

	AddBody(0, TEXT("SM_Cupcake_CasePlate"), -Up, PlateColor, PlateFinish);
	AddBody(0, TEXT("SM_Cupcake_CaseNapkin"), Up, NapkinColor, PaperFinish);
	AddBody(1, TEXT("SM_Cupcake_CaseCup"), -Up, CupColor, PaperFinish);
	Cream = AddPivot(FVector(0, 0, CreamBottom));
	AddPart(2, TEXT("SM_Cupcake_CaseCream"), Cream, CreamColor, CreamFinish);
	AddBody(3, TEXT("SM_Cupcake_CaseBerries"), Up, BerryColor, GlossFinish);
	AddBody(3, TEXT("SM_Cupcake_CaseSeeds"), Up, SeedColor, PaperFinish);
	AddBody(3, TEXT("SM_Cupcake_CaseLeaves"), Up, LeafColor, PaperFinish);
	const TTuple<const TCHAR*, FVector, FLinearColor> Candies[] = {
		{TEXT("SM_Cupcake_CaseGumball"), FVector(38, 54, PlateTop), FLinearColor(0.75f, 0.08f, 0.14f)},
		{TEXT("SM_Cupcake_CaseGumball"), FVector(51, 43, PlateTop), FLinearColor(0.05f, 0.35f, 0.7f)},
		{TEXT("SM_Cupcake_CaseGumball"), FVector(61, 28, PlateTop), FLinearColor(0.95f, 0.5f, 0.03f)},
		{TEXT("SM_Cupcake_CaseDrop"), FVector(66, 9, PlateTop), FLinearColor(0.85f, 0.2f, 0.35f)}};
	for (const auto& [Mesh, Place, Color] : Candies)
	{
		Hoppers.Add({AddPivot(Place), Place, Hoppers.Num() * 1.0});
		AddPart(3, Mesh, Hoppers.Last().Pivot, Color, GlossFinish);
	}
	Cherry = AddPivot(CherryPlace);
	AddPart(4, TEXT("SM_Cupcake_CaseCherry"), Cherry, CherryColor, GlossFinish);
	AddPart(4, TEXT("SM_Cupcake_CaseStem"), Cherry, StemColor, PaperFinish);
	AddBody(5, TEXT("SM_Cupcake_CaseCandle"), Up, CandleColor, CreamFinish);
	AddBody(5, TEXT("SM_Cupcake_CaseStripe"), Up, StripeColor, CreamFinish);
	Flame = AddPivot(FlamePlace);
	AddPart(5, TEXT("SM_Cupcake_CaseFlame"), Flame, FlameColor, FlameFinish)->SetCastShadow(false);
	FlameLight = PuzzleVisuals::AddLight(this, GetStanding().RotateVector(FlamePlace + FVector(6, 0, 8)), FlameColor, 260.f);
	Animate(0, 0, 0);
}

void UCupcakeCaseComponent::Animate(double DeltaSeconds, double Beat, double Open)
{
	const double Lit = Grow(Open, 0.45, 0.35);
	const double Bounce = Grow(Open, 0.1, 0.9);
	const double Time = FMath::Frac(Beat);
	// 박자마다 크림이 말랑하게 눌렸다 돌아오고, 체리가 그 위에서 따라 움직인다.
	const double Squash = 0.035 * Bounce * FMath::Exp(-3.5 * Time) * FMath::Cos(Time * 11.0);
	Cream->SetRelativeScale3D(FVector(1.0 + 0.6 * Squash, 1.0 + 0.6 * Squash, 1.0 - Squash));
	Cherry->SetRelativeLocationAndRotation(CherryPlace - FVector(0, 0, 40.0 * Squash), FRotator(3.0 * Bounce * FMath::Sin(Beat * UE_DOUBLE_PI * 0.5), 0, 0));
	for (const FHopper& Hopper : Hoppers)
	{
		const double Air = FMath::Clamp(FMath::Frac((Beat - Hopper.Late) / 4.0) * 4.0 / 0.7, 0.0, 1.0);
		Hopper.Pivot->SetRelativeLocation(Hopper.Home + FVector(0, 0, 8.0 * Bounce * FMath::Sin(Air * UE_DOUBLE_PI)));
	}
	const double Flicker = 0.06 * FMath::Sin(Beat * 7.3) + 0.04 * FMath::Sin(Beat * 17.1);
	Flame->SetRelativeScale3D(FVector(1.0 - Flicker, 1.0 - Flicker, 1.0 + 2.0 * Flicker) * FMath::Max(Lit, 0.001));
	Flame->SetRelativeRotation(FRotator(5.0 * FMath::Sin(Beat * 2.1), 0, 4.0 * FMath::Sin(Beat * 2.9)));
	FlameLight->SetIntensity(static_cast<float>(95.0 * Lit * (1.0 + 2.0 * Flicker)));
}
