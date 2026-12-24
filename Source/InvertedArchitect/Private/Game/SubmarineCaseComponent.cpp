#include "Game/SubmarineCaseComponent.h"

#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
	const FVector Shaft(-103, 0, 0);
	const FVector ScopeFoot(0, 0, 70);
	const FVector Chimney(-34, -14, 66);
	constexpr int32 NumPuffs = 7;
	constexpr double PuffBeats = 4.0;		// 연기 한 덩이가 사라지기까지
	constexpr double PuffSize = 1.1;
	constexpr double BigTeeth = 16.0;
	constexpr double SmallTeeth = 11.0;

	const FLinearColor HullColor(0.028f, 0.135f, 0.14f);
	const FLinearColor BronzeColor(0.5f, 0.25f, 0.075f);
	const FLinearColor BladeColor(0.63f, 0.35f, 0.08f);
	const FLinearColor LampColor(1.f, 0.56f, 0.17f);
	const FLinearColor LensColor(0.3f, 0.75f, 0.9f);
	const FLinearColor SmokeColor(0.62f, 0.66f, 0.7f);
	const FPuzzleFinish HullFinish{0.45f, 0.4f, 0.03f};
	const FPuzzleFinish BronzeFinish{1.f, 0.3f, 0.04f};
	const FPuzzleFinish LampFinish{0.f, 0.3f, 1.6f};
	const FPuzzleFinish LensFinish{0.f, 0.1f, 0.6f};
	const FPuzzleFinish SmokeFinish{0.f, 1.f, 0.12f};
}

USubmarineCaseComponent::USubmarineCaseComponent()
{
	LoadMeshes({TEXT("SM_Sub_CaseHull"), TEXT("SM_Sub_CaseBronze"), TEXT("SM_Sub_CaseGlass"), TEXT("SM_Sub_CaseLights"), TEXT("SM_Sub_CaseGearBig"), TEXT("SM_Sub_CaseGearSmall"),
		TEXT("SM_Sub_CaseScope"), TEXT("SM_Sub_CaseScopeLens"), TEXT("SM_Sub_CasePropeller"), TEXT("SM_Reef_CaseBubble")});
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> BubbleFinder(TEXT("/Game/Materials/M_Bubble.M_Bubble"));
	BubbleMaterial = BubbleFinder.Object;
}

void USubmarineCaseComponent::Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance)
{
	SetStanding(FVector(PuzzleDirToVector(Faces[TEXT("Drill")])), FVector(PuzzleDirToVector(Faces[TEXT("Valve")])));
	const FVector Back = -FVector::ForwardVector;
	AddBody(0, TEXT("SM_Sub_CaseHull"), Back, HullColor, HullFinish);
	AddBody(1, TEXT("SM_Sub_CaseBronze"), Back, BronzeColor, BronzeFinish);
	AddBody(2, TEXT("SM_Sub_CaseLights"), Back, LampColor, LampFinish);
	for (const double Side : {1.0, -1.0})
	{
		for (const bool bBig : {true, false})
		{
			const FVector Out = FVector(0, Side, bBig ? -0.42 : -0.5).GetSafeNormal();
			Gears.Add(AddPivot(bBig ? FVector(4, Side * 44.6, -21) : FVector(23.6, Side * 43.6, -24), FRotationMatrix::MakeFromZX(Out, FVector::ForwardVector).Rotator()));
			AddPart(3, bBig ? TEXT("SM_Sub_CaseGearBig") : TEXT("SM_Sub_CaseGearSmall"), Gears.Last(), BronzeColor, BronzeFinish);
		}
	}
	Propeller = AddPivot(Shaft);
	AddPart(3, TEXT("SM_Sub_CasePropeller"), Propeller, BladeColor, BronzeFinish);
	Scope = AddPivot(ScopeFoot);
	AddPart(4, TEXT("SM_Sub_CaseScope"), Scope, BronzeColor, BronzeFinish);
	AddPart(4, TEXT("SM_Sub_CaseScopeLens"), Scope, LensColor, LensFinish);
	UStaticMeshComponent* Glass = AddBody(5, TEXT("SM_Sub_CaseGlass"), FVector::ForwardVector, FLinearColor::White, {});
	UMaterialInstanceDynamic* Clear = Glass->CreateDynamicMaterialInstance(0, BubbleMaterial);
	Clear->SetVectorParameterValue(TEXT("Color"), FLinearColor(0.32f, 0.62f, 0.7f));
	Clear->SetScalarParameterValue(TEXT("Film"), 0.1f);
	Glass->SetCastShadow(false);
	for (int32 Index = 0; Index < NumPuffs; ++Index)
	{
		Puffs.Add(AddProp(TEXT("SM_Reef_CaseBubble"), SmokeColor, SmokeFinish));
		Puffs.Last()->SetCastShadow(false);
		Puffs.Last()->SetVisibility(false);
	}
	Cabin = NewObject<UPointLightComponent>(GetOwner());
	Cabin->SetupAttachment(Scope->GetAttachParent());
	Cabin->SetRelativeLocation(FVector(58, 0, 14));
	Cabin->SetLightColor(FLinearColor(1.f, 0.75f, 0.45f));
	Cabin->SetAttenuationRadius(110.f);
	Cabin->SetCastShadows(false);
	Cabin->SetSpecularScale(0.2f);
	Cabin->SetIntensity(0);
	Cabin->RegisterComponent();
}

void USubmarineCaseComponent::Animate(double DeltaSeconds, double Beat, double Open)
{
	Turned = Open > 0 ? Turned + Open * DeltaSeconds : 0;
	Propeller->SetRelativeRotation(FQuat(FVector::ForwardVector, FMath::Fmod(Turned * 2.4, UE_DOUBLE_TWO_PI)));
	for (int32 Index = 0; Index < Gears.Num(); Index += 2)
	{
		const double Turn = Turned * 0.7;
		Gears[Index]->GetChildComponent(0)->SetRelativeRotation(FQuat(FVector::UpVector, FMath::Fmod(Turn, UE_DOUBLE_TWO_PI)));
		Gears[Index + 1]->GetChildComponent(0)->SetRelativeRotation(FQuat(FVector::UpVector, FMath::Fmod(-Turn * BigTeeth / SmallTeeth, UE_DOUBLE_TWO_PI)));
	}
	// 네 마디에 한 번 좌우를 둘러본다.
	Scope->SetRelativeRotation(FRotator(0, Open * 62.0 * FMath::Sin(Beat * UE_DOUBLE_PI / 8.0), 0));
	Cabin->SetIntensity(static_cast<float>(260.0 * Open));
	for (int32 Index = 0; Index < Puffs.Num(); ++Index)
	{
		const double Life = FMath::Frac((Beat - Index * PuffBeats / NumPuffs) / PuffBeats);
		const FVector Drift(-34.0 * Life * Life, 5.0 * FMath::Sin(Index * 2.4) * Life, 40.0 * Life);
		const double Size = Open * PuffSize * FMath::Sin(FMath::Pow(Life, 0.6) * UE_DOUBLE_PI) * (Index % 2 ? 0.75 : 1.0);
		Puffs[Index]->SetVisibility(Open > 0);
		Puffs[Index]->SetRelativeLocation(GetStanding().RotateVector(Chimney + Drift));
		Puffs[Index]->SetRelativeScale3D(FVector(FMath::Max(Size, 0.001)));
	}
}
