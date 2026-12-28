#include "Game/SaucerCaseComponent.h"

#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Game/PuzzleVisuals.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
	constexpr double GrassTop = -57.0;
	constexpr double BeamTop = -41.0;
	constexpr double HoverHeight = 50.0;
	constexpr double BobHeight = 2.2;		// 두 박에 한 번 오르내리는 폭
	constexpr double LambSize = 1.25;
	constexpr double LambFeet = 15.4 * LambSize;	// 양의 배에서 발끝까지
	constexpr double LambRise = 9.0;
	const FVector Shoulder(0, -8.6, 54.8);	// 모델은 가져올 때 y가 뒤집힌다.

	const FLinearColor HullColor(0.3f, 0.18f, 0.48f);
	const FLinearColor LiningColor(0.045f, 0.035f, 0.14f);
	const FLinearColor SteelColor(0.5f, 0.49f, 0.56f);
	const FLinearColor SeatColor(0.11f, 0.1f, 0.19f);
	const FLinearColor PanelColor(0.13f, 0.12f, 0.22f);
	const FLinearColor LampColor(0.05f, 0.62f, 0.34f);
	const FLinearColor AlienColor(0.16f, 0.46f, 0.05f);
	const FLinearColor TipColor(0.42f, 0.85f, 0.2f);
	const FLinearColor InkColor(0.012f, 0.01f, 0.015f);
	const FLinearColor BaseColor(0.05f, 0.045f, 0.16f);
	const FLinearColor TurfColor(0.13f, 0.34f, 0.045f);
	const FLinearColor TuftColor(0.07f, 0.27f, 0.035f);
	const FLinearColor BushColor(0.05f, 0.23f, 0.05f);
	const FLinearColor PetalColor(0.85f, 0.83f, 0.78f);
	const FLinearColor HeartColor(0.9f, 0.45f, 0.03f);
	const FLinearColor WoolColor(0.82f, 0.78f, 0.7f);
	const FLinearColor LambColor(0.72f, 0.42f, 0.32f);
	const FLinearColor BeamColor(0.12f, 0.75f, 0.8f);
	const FPuzzleFinish PaintFinish{0.1f, 0.3f, 0.03f};
	const FPuzzleFinish SteelFinish{0.85f, 0.32f, 0.03f};
	const FPuzzleFinish SoftFinish{0.f, 0.9f, 0.02f};
	const FPuzzleFinish SkinFinish{0.f, 0.42f, 0.06f};
	const FPuzzleFinish InkFinish{0.f, 0.12f, 0.f};
	const FPuzzleFinish LampFinish{0.f, 0.3f, 1.3f};
}

USaucerCaseComponent::USaucerCaseComponent()
{
	LoadMeshes({TEXT("SM_Saucer_CaseHull"), TEXT("SM_Saucer_CaseLining"), TEXT("SM_Saucer_CaseSteel"), TEXT("SM_Saucer_CaseFeet"), TEXT("SM_Saucer_CaseLamps"), TEXT("SM_Saucer_CaseGlass"),
		TEXT("SM_Saucer_CaseSeat"), TEXT("SM_Saucer_CasePanel"), TEXT("SM_Saucer_CaseScreens"), TEXT("SM_Saucer_CaseAlien"), TEXT("SM_Saucer_CaseAlienTips"), TEXT("SM_Saucer_CaseAlienArm"),
		TEXT("SM_Saucer_CaseAlienEyes"), TEXT("SM_Saucer_CaseAlienShine"), TEXT("SM_Saucer_CaseBase"), TEXT("SM_Saucer_CaseTurf"), TEXT("SM_Saucer_CaseTufts"), TEXT("SM_Saucer_CaseBush"),
		TEXT("SM_Saucer_CasePetals"), TEXT("SM_Saucer_CaseHearts"), TEXT("SM_Saucer_CaseWool"), TEXT("SM_Saucer_CaseLamb"), TEXT("SM_Saucer_CaseLambDark"), TEXT("SM_Saucer_CaseBeam"),
		TEXT("SM_Saucer_CaseSpot"), TEXT("SM_Saucer_CaseEmitter")});
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> BubbleFinder(TEXT("/Game/Materials/M_Bubble.M_Bubble"));
	BubbleMaterial = BubbleFinder.Object;
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> BeamFinder(TEXT("/Game/Materials/M_Beam.M_Beam"));
	BeamMaterial = BeamFinder.Object;
}

void USaucerCaseComponent::Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance)
{
	SetStanding(FVector(PuzzleDirToVector(Faces[TEXT("Alien")])), FVector(PuzzleDirToVector(Faces[TEXT("Dome")])));
	const FVector Up = FVector::UpVector;

	Meadow = AddPivot(FVector::ZeroVector);
	AddPart(0, TEXT("SM_Saucer_CaseBase"), Meadow, BaseColor, PaintFinish);
	AddPart(0, TEXT("SM_Saucer_CaseTurf"), Meadow, TurfColor, SoftFinish);
	AddPart(1, TEXT("SM_Saucer_CaseTufts"), Meadow, TuftColor, SoftFinish);
	AddPart(1, TEXT("SM_Saucer_CaseBush"), Meadow, BushColor, SoftFinish);
	AddPart(1, TEXT("SM_Saucer_CasePetals"), Meadow, PetalColor, SoftFinish);
	AddPart(1, TEXT("SM_Saucer_CaseHearts"), Meadow, HeartColor, SoftFinish);
	Spot = AddPart(5, TEXT("SM_Saucer_CaseSpot"), Meadow, FLinearColor::Black, LampFinish);
	Spot->SetCastShadow(false);
	// 양은 접시가 떠오른 뒤에 빛 속에서 자라나므로 붙는 차례에는 보이지 않는다.
	Lamb = AddPivot(FVector::ZeroVector, FRotator::ZeroRotator, Meadow);
	AddPart(5, TEXT("SM_Saucer_CaseWool"), Lamb, WoolColor, SoftFinish);
	AddPart(5, TEXT("SM_Saucer_CaseLamb"), Lamb, LambColor, SkinFinish);
	AddPart(5, TEXT("SM_Saucer_CaseLambDark"), Lamb, InkColor, InkFinish);

	AddBody(1, TEXT("SM_Saucer_CaseFeet"), -Up, SteelColor, SteelFinish);
	AddBody(1, TEXT("SM_Saucer_CaseSteel"), -Up, SteelColor, SteelFinish);
	Emitter = AddBody(1, TEXT("SM_Saucer_CaseEmitter"), -Up, BeamColor, LampFinish);
	AddBody(2, TEXT("SM_Saucer_CaseLining"), Up, LiningColor, PaintFinish);
	AddBody(2, TEXT("SM_Saucer_CaseHull"), Up, HullColor, PaintFinish);
	Lamps = AddBody(3, TEXT("SM_Saucer_CaseLamps"), Up, LampColor, LampFinish);
	AddBody(3, TEXT("SM_Saucer_CaseSeat"), Up, SeatColor, SkinFinish);
	AddBody(3, TEXT("SM_Saucer_CasePanel"), Up, PanelColor, PaintFinish);
	AddBody(3, TEXT("SM_Saucer_CaseScreens"), Up, LampColor, LampFinish);
	AddBody(4, TEXT("SM_Saucer_CaseAlien"), Up, AlienColor, SkinFinish);
	AddBody(4, TEXT("SM_Saucer_CaseAlienTips"), Up, TipColor, SkinFinish);
	AddBody(4, TEXT("SM_Saucer_CaseAlienEyes"), Up, InkColor, InkFinish);
	AddBody(4, TEXT("SM_Saucer_CaseAlienShine"), Up, FLinearColor::White, SkinFinish);
	Arm = AddPivot(Shoulder);
	AddPart(4, TEXT("SM_Saucer_CaseAlienArm"), Arm, AlienColor, SkinFinish);
	UStaticMeshComponent* Glass = AddBody(5, TEXT("SM_Saucer_CaseGlass"), Up, FLinearColor::White, {});
	UMaterialInstanceDynamic* Clear = Glass->CreateDynamicMaterialInstance(0, BubbleMaterial);
	Clear->SetVectorParameterValue(TEXT("Color"), FLinearColor(0.4f, 0.55f, 0.75f));
	Clear->SetScalarParameterValue(TEXT("Film"), 0.1f);
	Glass->SetCastShadow(false);

	Shaft = AddPivot(FVector(0, 0, BeamTop), FRotator(-90, 0, 0));
	Beam = AddPart(5, TEXT("SM_Saucer_CaseBeam"), Shaft, BeamColor, {});
	Beam->CreateDynamicMaterialInstance(0, BeamMaterial)->SetVectorParameterValue(TEXT("Color"), FLinearColor::Black);
	Beam->SetCastShadow(false);

	const auto AddLight = [this](const FVector& Place, const FLinearColor& Color, float Radius)
	{
		UPointLightComponent* Light = PuzzleVisuals::AddLight(this, GetStanding().RotateVector(Place), Color, Radius);
		return Light;
	};
	BeamLight = AddLight(FVector(0, 0, BeamTop - 12), FLinearColor(0.35f, 0.95f, 1.f), 90.f);
	CabinLight = AddLight(FVector(26, 0, 84), FLinearColor(1.f, 0.9f, 0.75f), 55.f);
	CubeLight = AddLight(FVector(62, 0, 20), FLinearColor(0.85f, 0.85f, 1.f), 60.f);	// 접시의 그늘에 든 큐브의 앞면
	Animate(0, 0, 0);
}

void USaucerCaseComponent::Animate(double DeltaSeconds, double Beat, double Open)
{
	// 떠오르고, 빛이 켜지고, 양이 딸려 올라온다.
	const double Rise = Grow(Open, 0.0, 0.6);
	const double Shine = Grow(Open, 0.45, 0.25);
	const double Pull = Grow(Open, 0.6, 0.4);
	const double Pulse = FMath::Exp(-3.0 * FMath::Frac(Beat));
	Lift = Rise * (HoverHeight + BobHeight * FMath::Sin(Beat * UE_DOUBLE_PI * 0.5));
	Meadow->SetRelativeLocation(FVector(0, 0, -Lift));

	PuzzleVisuals::SetColor(Lamps, LampColor * static_cast<float>(0.55 + 0.6 * Pulse));
	PuzzleVisuals::SetColor(Emitter, BeamColor * static_cast<float>(0.12 + 1.1 * Shine));
	PuzzleVisuals::SetColor(Spot, BeamColor * static_cast<float>(Shine * (0.8 + 0.4 * Pulse)));
	// 빛은 끝에서 사라지므로 풀밭보다 조금 더 길게 뻗는다. 조각은 다섯 배로 저장한 것으로 보고 줄어든다.
	Shaft->SetRelativeScale3D(FVector((BeamTop - GrassTop + Lift) * 1.5 / 20.0, 5.0, 5.0));
	CastChecked<UMaterialInstanceDynamic>(Beam->GetMaterial(0))->SetVectorParameterValue(TEXT("Color"), BeamColor * static_cast<float>(Shine * (0.2 + 0.05 * Pulse)));
	Beam->SetVisibility(Shine > 0);
	BeamLight->SetIntensity(static_cast<float>(60.0 * Shine));
	CabinLight->SetIntensity(static_cast<float>(14.0 * Rise));
	CubeLight->SetIntensity(static_cast<float>(60.0 * Rise));

	SetSize(Lamb, Pull * LambSize);
	Lamb->SetVisibility(Pull > 0, true);
	Lamb->SetRelativeLocation(FVector(0, 0, GrassTop + LambFeet * Pull + Pull * (LambRise + 2.0 * FMath::Sin(Beat * UE_DOUBLE_PI * 0.5 - 0.9))));
	Lamb->SetRelativeRotation(FRotator(5.0 * FMath::Sin(Beat * UE_DOUBLE_PI * 0.25), 24.0 + 22.0 * FMath::Sin(Beat * UE_DOUBLE_PI * 0.125), 5.0 * FMath::Sin(Beat * UE_DOUBLE_PI * 0.25 + 1.2)));

	// 두 마디마다 한 마디씩 손을 흔든다.
	const double Bar = FMath::Frac(Beat / 8.0) * 8.0;
	const double Wave = Open * FMath::SmoothStep(0.0, 0.5, Bar) * (1.0 - FMath::SmoothStep(3.5, 4.0, Bar));
	Arm->SetRelativeRotation(FRotator(0, 0, 24.0 * Wave * FMath::Sin(Beat * UE_DOUBLE_TWO_PI)));
}
