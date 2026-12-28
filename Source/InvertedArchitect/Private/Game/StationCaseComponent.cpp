#include "Game/StationCaseComponent.h"

#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Game/PuzzleVisuals.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
	constexpr double RingRadius = 62.0;
	constexpr double WindowX = 7.9;
	constexpr int32 NumWindows = 16;
	constexpr double PanelY = 76.0;
	constexpr double HoverHeight = 9.0;
	constexpr double BobHeight = 1.5;
	constexpr double OrbitBeats = 16.0;		// 셔틀이 한 바퀴 도는 박자

	const FLinearColor ShellColor(0.78f, 0.68f, 0.52f);
	const FLinearColor SteelColor(0.5f, 0.49f, 0.56f);
	const FLinearColor LampColor(0.05f, 0.75f, 0.38f);
	const FLinearColor WindowColor(1.f, 0.6f, 0.2f);
	const FLinearColor PanelColor(0.04f, 0.23f, 0.7f);
	const FLinearColor SoilColor(0.09f, 0.045f, 0.025f);
	const FLinearColor LeafColor(0.13f, 0.42f, 0.04f);
	const FLinearColor ShuttleColor(0.85f, 0.85f, 0.88f);
	const FLinearColor DarkColor(0.05f, 0.05f, 0.08f);
	const FLinearColor FlameColor(0.5f, 0.2f, 1.f);
	const FLinearColor BaseColor(0.05f, 0.045f, 0.16f);
	const FPuzzleFinish PaintFinish{0.05f, 0.34f, 0.03f};
	const FPuzzleFinish SteelFinish{0.85f, 0.32f, 0.03f};
	const FPuzzleFinish PanelFinish{0.3f, 0.2f, 0.12f};
	const FPuzzleFinish SoftFinish{0.f, 0.9f, 0.02f};
	const FPuzzleFinish LeafFinish{0.f, 0.45f, 0.06f};
	const FPuzzleFinish LampFinish{0.f, 0.3f, 1.2f};
}

UStationCaseComponent::UStationCaseComponent()
{
	LoadMeshes({TEXT("SM_Station_CaseRing"), TEXT("SM_Station_CaseSteel"), TEXT("SM_Station_CaseLamps"), TEXT("SM_Station_CaseWindow"), TEXT("SM_Station_CaseWindowRims"), TEXT("SM_Station_CasePanel"),
		TEXT("SM_Station_CasePanelFrame"), TEXT("SM_Station_CaseSoil"), TEXT("SM_Station_CaseSprout"), TEXT("SM_Station_CaseGlass"), TEXT("SM_Station_CaseShuttle"), TEXT("SM_Station_CaseShuttleDark"),
		TEXT("SM_Station_CaseFlame"), TEXT("SM_Station_CaseBase"), TEXT("SM_Station_CaseBaseGlow")});
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> BubbleFinder(TEXT("/Game/Materials/M_Bubble.M_Bubble"));
	BubbleMaterial = BubbleFinder.Object;
}

void UStationCaseComponent::Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance)
{
	SetStanding(FVector(PuzzleDirToVector(Faces[TEXT("Shuttle")])), FVector(PuzzleDirToVector(Faces[TEXT("Sprout")])));
	const FVector Up = FVector::UpVector;
	const FVector Front = FVector::ForwardVector;

	Base = AddPivot(FVector::ZeroVector);
	AddPart(0, TEXT("SM_Station_CaseBase"), Base, BaseColor, PaintFinish);
	BaseGlow = AddPart(0, TEXT("SM_Station_CaseBaseGlow"), Base, LampColor, LampFinish);
	AddBody(1, TEXT("SM_Station_CaseRing"), Front, ShellColor, PaintFinish);
	AddBody(2, TEXT("SM_Station_CaseSteel"), Front, SteelColor, SteelFinish);
	AddBody(2, TEXT("SM_Station_CaseWindowRims"), Front, SteelColor, SteelFinish);
	for (int32 Index = 0; Index < NumWindows; ++Index)
	{
		const double Angle = (Index + 0.5) * UE_DOUBLE_TWO_PI / NumWindows;
		Windows.Add(AddPart(2, TEXT("SM_Station_CaseWindow"), AddPivot(FVector(WindowX, RingRadius * FMath::Sin(Angle), RingRadius * FMath::Cos(Angle))), WindowColor, LampFinish));
	}
	Lamps = AddBody(3, TEXT("SM_Station_CaseLamps"), Up, LampColor, LampFinish);
	for (const double Y : {-PanelY, PanelY})
	{
		Panels.Add(AddPivot(FVector(0, Y, 0), FRotator(0, Y > 0 ? 180 : 0, 0)));
		AddPart(3, TEXT("SM_Station_CasePanelFrame"), Panels.Last(), SteelColor, SteelFinish);
		AddPart(3, TEXT("SM_Station_CasePanel"), Panels.Last(), PanelColor, PanelFinish);
	}
	AddBody(4, TEXT("SM_Station_CaseSoil"), Up, SoilColor, SoftFinish);
	AddBody(4, TEXT("SM_Station_CaseSprout"), Up, LeafColor, LeafFinish);
	UStaticMeshComponent* Glass = AddBody(5, TEXT("SM_Station_CaseGlass"), Up, FLinearColor::White, {});
	UMaterialInstanceDynamic* Clear = Glass->CreateDynamicMaterialInstance(0, BubbleMaterial);
	Clear->SetVectorParameterValue(TEXT("Color"), FLinearColor(0.4f, 0.55f, 0.75f));
	Clear->SetScalarParameterValue(TEXT("Film"), 0.1f);
	Glass->SetCastShadow(false);
	Shuttle = AddPivot(FVector::ZeroVector);
	AddPart(5, TEXT("SM_Station_CaseShuttle"), Shuttle, ShuttleColor, PaintFinish);
	AddPart(5, TEXT("SM_Station_CaseShuttleDark"), Shuttle, DarkColor, PaintFinish);
	Flame = AddPart(5, TEXT("SM_Station_CaseFlame"), Shuttle, FlameColor, LampFinish);
	Flame->SetCastShadow(false);
	BaseLight = PuzzleVisuals::AddLight(Base, FVector(0, 0, -66), LampColor * 1.3f, 60.f);
	Animate(0, 0, 0);
}

void UStationCaseComponent::Animate(double DeltaSeconds, double Beat, double Open)
{
	const double Rise = Grow(Open, 0.0, 0.6);
	const double Fly = Grow(Open, 0.3, 0.5);
	Lift = Rise * (HoverHeight + BobHeight * FMath::Sin(Beat * UE_DOUBLE_PI * 0.25));
	Base->SetRelativeLocation(FVector(0, 0, -Lift));

	// 불빛이 창을 따라 고리를 돈다. 두 박에 한 바퀴의 넷째이다.
	for (int32 Index = 0; Index < Windows.Num(); ++Index)
	{
		const double Behind = FMath::Frac(Beat / 8.0 - static_cast<double>(Index) / Windows.Num());
		const double Second = FMath::Frac(Behind + 0.5);
		PuzzleVisuals::SetColor(Windows[Index], WindowColor * static_cast<float>(0.3 + Rise * 0.95 * (FMath::Exp(-9.0 * Behind) + FMath::Exp(-9.0 * Second))));
	}
	const float Pulse = static_cast<float>(FMath::Exp(-3.0 * FMath::Frac(Beat)));
	PuzzleVisuals::SetColor(Lamps, LampColor * (0.5f + 0.7f * Pulse));
	PuzzleVisuals::SetColor(BaseGlow, LampColor * static_cast<float>(0.2 + Rise * (0.7 + 0.3 * Pulse)));
	BaseLight->SetIntensity(static_cast<float>(40.0 * Rise));
	for (USceneComponent* Panel : Panels)
	{
		const bool bRight = Panel->GetRelativeLocation().Y > 0;
		const double Tilt = 24.0 + Rise * 22.0 * FMath::Sin(Beat * UE_DOUBLE_PI / 16.0);
		Panel->SetRelativeRotation(FQuat(FRotator(0, bRight ? 180 : 0, 0)) * FQuat(FRotator(bRight ? -Tilt : Tilt, 0, 0)));
	}

	// 셔틀은 고리의 앞뒤로 기울어진 길을 돈다. 전지판을 피해 한쪽은 위, 한쪽은 아래로 지난다.
	const auto Path = [](double Turn) { return FVector(88.0 * FMath::Cos(Turn), 100.0 * FMath::Sin(Turn), 42.0 * FMath::Sin(Turn) + 8.0 * FMath::Sin(Turn * 2.0)); };
	const double Turn = Beat * UE_DOUBLE_TWO_PI / OrbitBeats;
	const FVector Ahead = (Path(Turn + 0.02) - Path(Turn)).GetSafeNormal();
	Shuttle->SetRelativeLocationAndRotation(Path(Turn), FRotationMatrix::MakeFromXZ(Ahead, FVector::UpVector).ToQuat() * FQuat(FRotator(0, 0, 24)));
	SetSize(Shuttle, Fly);
	Shuttle->SetVisibility(Fly > 0, true);
	PuzzleVisuals::SetColor(Flame, FlameColor * static_cast<float>(0.9 + 0.35 * FMath::Sin(Beat * UE_DOUBLE_PI * 6.0)));
}
