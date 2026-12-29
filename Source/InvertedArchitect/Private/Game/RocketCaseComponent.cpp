#include "Game/RocketCaseComponent.h"

#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Game/PuzzleVisuals.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
	constexpr double Nozzle = -60.0;		// 분사구의 끝
	constexpr double PadTop = -80.0;
	constexpr double HoverHeight = 34.0;
	constexpr double BobHeight = 2.4;		// 두 박에 한 번 오르내리는 폭
	constexpr double CabinPower = 60.0;
	constexpr int32 NumPuffs = 12;
	constexpr double PuffBeats = 4.0;		// 연기 한 덩이가 사라지기까지

	const FLinearColor HullColor(0.8f, 0.76f, 0.7f);
	const FLinearColor RedColor(0.72f, 0.075f, 0.05f);
	const FLinearColor SteelColor(0.34f, 0.33f, 0.42f);
	const FLinearColor CabinColor(0.05f, 0.12f, 0.3f);
	const FLinearColor SuitColor(0.85f, 0.83f, 0.8f);
	const FLinearColor VisorColor(1.f, 0.5f, 0.08f);
	const FLinearColor PadColor(0.1f, 0.085f, 0.2f);
	const FLinearColor LampColor(0.35f, 0.95f, 0.75f);
	const FLinearColor FlameColor(1.f, 0.13f, 0.005f);
	const FLinearColor CoreColor(1.f, 0.5f, 0.04f);
	const FLinearColor SmokeColor(0.6f, 0.56f, 0.66f);
	const FPuzzleFinish PaintFinish{0.f, 0.28f, 0.03f};
	const FPuzzleFinish SteelFinish{0.85f, 0.32f, 0.03f};
	const FPuzzleFinish VisorFinish{0.8f, 0.15f, 0.35f};
	const FPuzzleFinish LampFinish{0.f, 0.3f, 1.4f};
	const FPuzzleFinish FlameFinish{0.f, 0.8f, 1.1f};
	const FPuzzleFinish SmokeFinish{0.f, 1.f, 0.1f};
}

URocketCaseComponent::URocketCaseComponent()
{
	LoadMeshes({TEXT("SM_Rocket_CaseHull"), TEXT("SM_Rocket_CaseRed"), TEXT("SM_Rocket_CaseSteel"), TEXT("SM_Rocket_CaseCabin"), TEXT("SM_Rocket_CaseSeat"), TEXT("SM_Rocket_CaseScreens"), TEXT("SM_Rocket_CaseSuit"), TEXT("SM_Rocket_CaseVisor"), TEXT("SM_Rocket_CaseGlass"),
		TEXT("SM_Rocket_CasePad"), TEXT("SM_Rocket_CasePadLamps"), TEXT("SM_Rocket_CaseFins"), TEXT("SM_Rocket_CaseFlame"), TEXT("SM_Rocket_CaseFlameCore"), TEXT("SM_Rocket_CasePuff")});
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> BubbleFinder(TEXT("/Game/Materials/M_Bubble.M_Bubble"));
	BubbleMaterial = BubbleFinder.Object;
}

void URocketCaseComponent::Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance)
{
	SetStanding(FVector(PuzzleDirToVector(Faces[TEXT("Window")])), FVector(PuzzleDirToVector(Faces[TEXT("Nose")])));
	const FVector Down = -FVector::UpVector;
	Pad = AddPivot(FVector::ZeroVector);
	AddPart(0, TEXT("SM_Rocket_CasePad"), Pad, PadColor, SteelFinish);
	Lamps = AddPart(0, TEXT("SM_Rocket_CasePadLamps"), Pad, LampColor, LampFinish);
	AddBody(1, TEXT("SM_Rocket_CaseSteel"), Down, SteelColor, SteelFinish);
	AddBody(2, TEXT("SM_Rocket_CaseHull"), FVector::UpVector, HullColor, PaintFinish);
	AddBody(3, TEXT("SM_Rocket_CaseFins"), Down, RedColor, PaintFinish);
	AddBody(4, TEXT("SM_Rocket_CaseRed"), FVector::UpVector, RedColor, PaintFinish);
	// 머리까지 덮여 큐브가 치워진 다음에 조종실이 앞에서 들어온다.
	AddBody(5, TEXT("SM_Rocket_CaseCabin"), FVector::ForwardVector, CabinColor, PaintFinish);
	AddBody(5, TEXT("SM_Rocket_CaseSeat"), FVector::ForwardVector, RedColor, PaintFinish);
	AddBody(5, TEXT("SM_Rocket_CaseScreens"), FVector::ForwardVector, LampColor, LampFinish);
	AddBody(5, TEXT("SM_Rocket_CaseSuit"), FVector::ForwardVector, SuitColor, PaintFinish);
	AddBody(5, TEXT("SM_Rocket_CaseVisor"), FVector::ForwardVector, VisorColor, VisorFinish);
	UStaticMeshComponent* Glass = AddBody(5, TEXT("SM_Rocket_CaseGlass"), FVector::ForwardVector, FLinearColor::White, {});
	UMaterialInstanceDynamic* Clear = Glass->CreateDynamicMaterialInstance(0, BubbleMaterial);
	Clear->SetVectorParameterValue(TEXT("Color"), FLinearColor(0.35f, 0.55f, 0.75f));
	Clear->SetScalarParameterValue(TEXT("Film"), 0.1f);
	Glass->SetCastShadow(false);

	CabinLight = PuzzleVisuals::AddLight(this, GetStanding().RotateVector(FVector(35, 0, 32)), FLinearColor(1.f, 0.82f, 0.6f), 42.f);	// 방 밖으로 새지 않을 만큼만

	Flame = AddPivot(FVector(0, 0, Nozzle));
	for (const bool bCore : {false, true})
	{
		// 불꽃은 조각이 날아와 붙는 차례에 들지 않고, 떠오를 때 자란다.
		UStaticMeshComponent* Fire = AddProp(bCore ? TEXT("SM_Rocket_CaseFlameCore") : TEXT("SM_Rocket_CaseFlame"), bCore ? CoreColor : FlameColor, FlameFinish);
		Fire->AttachToComponent(Flame, FAttachmentTransformRules::KeepRelativeTransform);
		Fire->SetRelativeScale3D(FVector(0.2));	// 다섯 배로 저장한다.
		Fire->SetCastShadow(false);
	}
	for (int32 Index = 0; Index < NumPuffs; ++Index)
	{
		Puffs.Add(AddProp(TEXT("SM_Rocket_CasePuff"), SmokeColor, SmokeFinish));
		Puffs.Last()->SetCastShadow(false);
	}
	FlameLight = PuzzleVisuals::AddLight(Flame, FVector(0, 0, -12), FLinearColor(1.f, 0.5f, 0.18f), 190.f);
	Animate(0, 0, 0);
}

void URocketCaseComponent::Animate(double DeltaSeconds, double Beat, double Open)
{
	// 불꽃이 먼저 붙고, 조금 뒤에 천천히 떠오른다.
	const double Fire = Grow(Open, 0.0, 0.3);
	const double Rise = Grow(Open, 0.2, 0.8);
	Lift = Rise * (HoverHeight + BobHeight * FMath::Sin(Beat * UE_DOUBLE_PI * 0.5));
	Pad->SetRelativeLocation(FVector(0, 0, -Lift));
	PuzzleVisuals::SetColor(Lamps, LampColor * static_cast<float>(0.5 + 0.7 * FMath::Exp(-3.0 * FMath::Frac(Beat))));

	CabinLight->SetIntensity(static_cast<float>(CabinPower * Fire));

	const double Flicker = 1.0 + 0.1 * FMath::Exp(-4.0 * FMath::Frac(Beat)) + 0.04 * FMath::Sin(Beat * 23.0) + 0.03 * FMath::Sin(Beat * 37.0);
	Flame->SetVisibility(Fire > 0, true);
	Flame->SetRelativeScale3D(FVector(FMath::Max(Fire, 0.01) * (1.0 + 0.3 * (1.0 - Rise)), FMath::Max(Fire, 0.01) * (1.0 + 0.3 * (1.0 - Rise)), FMath::Max(Fire * Flicker * FMath::Lerp(0.55, 1.0, Rise), 0.01)));
	FlameLight->SetIntensity(static_cast<float>(420.0 * Fire * Flicker));

	for (int32 Index = 0; Index < Puffs.Num(); ++Index)
	{
		// 발사대에 부딪혀 둘레로 뭉게뭉게 퍼진다.
		const double Life = FMath::Frac(Beat / PuffBeats - static_cast<double>(Index * 5 % NumPuffs) / NumPuffs);
		const double Angle = UE_DOUBLE_TWO_PI * Index / NumPuffs;
		const double Out = FMath::Lerp(16.0, 62.0, 1.0 - FMath::Square(1.0 - Life));
		const FVector Place(Out * FMath::Cos(Angle), Out * FMath::Sin(Angle), PadTop - Lift + 6.0 + 12.0 * Life * Life);
		const double Size = Fire * FMath::Sin(FMath::Pow(Life, 0.55) * UE_DOUBLE_PI) * (Index % 2 ? 0.8 : 1.0);
		Puffs[Index]->SetVisibility(Fire > 0);
		Puffs[Index]->SetRelativeLocation(GetStanding().RotateVector(Place));
		Puffs[Index]->SetRelativeScale3D(FVector(0.2 * FMath::Max(Size, 0.001)));
	}
}
