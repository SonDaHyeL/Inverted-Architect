#include "Game/IcecreamCaseComponent.h"

#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Game/PuzzleVisuals.h"

namespace
{
	// 모델은 가져올 때 y가 뒤집힌다. 여기는 뒤집힌 뒤의 자리이고, 운전석은 +y 쪽이다.
	constexpr double RoofTop = 51.0;
	constexpr double ConeLength = 44.0;
	constexpr double WheelHeight = -46.0;
	constexpr double RoadMiddle = 18.0;
	constexpr double RoadHalf = 116.0;
	constexpr int32 NumDashes = 6;
	const FVector ConePlace(-4, -8, RoofTop - 4.0);
	const FVector BellPlace(26, 62, RoofTop + 13.0);
	const FVector TablePlace(84, -74, -63.4);

	const FLinearColor BodyColor(0.86f, 0.36f, 0.45f);
	const FLinearColor CreamColor(0.9f, 0.82f, 0.68f);
	const FLinearColor InsideColor(0.9f, 0.72f, 0.5f);
	const FLinearColor GlassColor(0.2f, 0.45f, 0.6f);
	const FLinearColor MetalColor(0.55f, 0.5f, 0.5f);
	const FLinearColor CookieColor(0.4f, 0.17f, 0.05f);
	const FLinearColor WaffleColor(0.72f, 0.36f, 0.1f);
	const FLinearColor ScoopColor(0.9f, 0.4f, 0.5f);
	const FLinearColor GoldColor(0.95f, 0.55f, 0.1f);
	const FLinearColor MintColor(0.32f, 0.7f, 0.5f);
	const FLinearColor RoadColor(0.62f, 0.5f, 0.5f);
	const FLinearColor LampColor(1.f, 0.72f, 0.35f);
	const FPuzzleFinish PaintFinish{0.f, 0.22f, 0.04f};
	const FPuzzleFinish SoftFinish{0.f, 0.6f, 0.05f};
	const FPuzzleFinish GlassFinish{0.2f, 0.1f, 0.08f};
	const FPuzzleFinish GoldFinish{0.95f, 0.26f, 0.05f};
	const FPuzzleFinish LampFinish{0.f, 0.3f, 1.2f};
}

UIcecreamCaseComponent::UIcecreamCaseComponent()
{
	LoadMeshes({TEXT("SM_Icecream_CaseBody"), TEXT("SM_Icecream_CaseInside"), TEXT("SM_Icecream_CaseTrim"), TEXT("SM_Icecream_CaseWindows"), TEXT("SM_Icecream_CaseGrille"), TEXT("SM_Icecream_CaseHeadlights"), 
		TEXT("SM_Icecream_CaseWheel"), TEXT("SM_Icecream_CaseAwning"), TEXT("SM_Icecream_CaseAwningWhite"), TEXT("SM_Icecream_CaseCone"), TEXT("SM_Icecream_CaseScoop"), TEXT("SM_Icecream_CaseBell"), 
		TEXT("SM_Icecream_CaseTable"), TEXT("SM_Icecream_CaseParasol"), TEXT("SM_Icecream_CaseParasolWhite"), TEXT("SM_Icecream_CaseLawn"), TEXT("SM_Icecream_CaseRoad"), TEXT("SM_Icecream_CaseDash")});
}

void UIcecreamCaseComponent::Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance)
{
	SetStanding(FVector(PuzzleDirToVector(Faces[TEXT("Cone")])), FVector(PuzzleDirToVector(Faces[TEXT("Parasol")])));
	const FVector Up = FVector::UpVector;

	AddBody(0, TEXT("SM_Icecream_CaseLawn"), -Up, MintColor, SoftFinish);
	AddBody(0, TEXT("SM_Icecream_CaseRoad"), -Up, RoadColor, SoftFinish);
	for (int32 Index = 0; Index < NumDashes; ++Index)
	{
		Dashes.Add(AddPivot(FVector(51, 0, -61.9)));
		AddPart(0, TEXT("SM_Icecream_CaseDash"), Dashes.Last(), CreamColor, SoftFinish);
	}
	AddBody(1, TEXT("SM_Icecream_CaseBody"), -FVector::ForwardVector, BodyColor, PaintFinish);
	AddBody(1, TEXT("SM_Icecream_CaseInside"), -FVector::ForwardVector, InsideColor, SoftFinish);
	AddBody(2, TEXT("SM_Icecream_CaseTrim"), Up, CreamColor, PaintFinish);
	AddBody(2, TEXT("SM_Icecream_CaseWindows"), Up, GlassColor, GlassFinish);
	AddBody(2, TEXT("SM_Icecream_CaseGrille"), FVector::RightVector, MetalColor, GoldFinish);
	AddBody(2, TEXT("SM_Icecream_CaseHeadlights"), FVector::RightVector, LampColor, LampFinish);
	for (const FVector& Place : {FVector(43, 78, WheelHeight), FVector(43, -30, WheelHeight), FVector(-43, 78, WheelHeight), FVector(-43, -30, WheelHeight)})
	{
		Wheels.Add(AddPivot(Place));
		AddPart(2, TEXT("SM_Icecream_CaseWheel"), Wheels.Last(), CookieColor, SoftFinish);
	}
	AddBody(3, TEXT("SM_Icecream_CaseAwning"), FVector::ForwardVector, BodyColor, SoftFinish);
	AddBody(3, TEXT("SM_Icecream_CaseAwningWhite"), FVector::ForwardVector, CreamColor, SoftFinish);
	// 지붕의 콘은 뒤집어 세우고, 그 위에 한 덩이를 얹는다.
	RoofCone = AddPivot(ConePlace);
	AddPart(4, TEXT("SM_Icecream_CaseCone"), RoofCone, WaffleColor, SoftFinish, FTransform(FRotator(0, 0, 180), FVector(0, 0, ConeLength)));
	AddPart(4, TEXT("SM_Icecream_CaseScoop"), RoofCone, ScoopColor, SoftFinish, FTransform(FVector(0, 0, ConeLength + 7.0)));
	Bell = AddPivot(BellPlace);
	AddPart(4, TEXT("SM_Icecream_CaseBell"), Bell, GoldColor, GoldFinish, FTransform(FVector(0, 0, -7.0)));
	AddPart(5, TEXT("SM_Icecream_CaseTable"), AddPivot(TablePlace), CreamColor, PaintFinish);
	Parasol = AddPivot(TablePlace + FVector(0, 0, 50));
	AddPart(5, TEXT("SM_Icecream_CaseParasol"), Parasol, ScoopColor, SoftFinish);
	AddPart(5, TEXT("SM_Icecream_CaseParasolWhite"), Parasol, CreamColor, SoftFinish);
	Lamps.Add(PuzzleVisuals::AddLight(this, GetStanding().RotateVector(FVector(30, 0, 34)), LampColor, 110.f));
	for (const double Side : {28.0, -28.0})
	{
		Lamps.Add(PuzzleVisuals::AddLight(this, GetStanding().RotateVector(FVector(Side, 130, -30)), LampColor, 90.f));
	}
	Animate(0, 0, 0);
}

void UIcecreamCaseComponent::Animate(double DeltaSeconds, double Beat, double Open)
{
	const double Move = Grow(Open, 0.1, 0.9);
	const double Way = 0.5 * FlowBeats(Beat, Move);	// 바퀴와 길이 함께 느긋하게 흐른다.
	for (int32 Index = 0; Index < Wheels.Num(); ++Index)
	{
		Wheels[Index]->SetRelativeRotation(FRotator(0, 0, 100.0 * Way));	// 운전석(+y) 쪽으로 굴러간다.
		Wheels[Index]->SetRelativeScale3D(FVector(1.0, 1.0, 1.0 - 0.03 * Move * FMath::Abs(FMath::Sin((Beat + 0.25 * Index) * UE_DOUBLE_PI))));
	}
	// 길의 하얀 줄이 뒤로 흘러간다. 끝에서는 작아져 사라진다.
	for (int32 Index = 0; Index < Dashes.Num(); ++Index)
	{
		const double Share = FMath::Frac((Index + 0.5) / Dashes.Num() - Way * 0.12);
		Dashes[Index]->SetRelativeLocation(FVector(51, RoadMiddle + RoadHalf * (2.0 * Share - 1.0), -61.9));
		SetSize(Dashes[Index], FMath::Clamp(FMath::Min(Share, 1.0 - Share) * 12.0, 0.0, 1.0));
	}
	// 박자마다 지붕의 아이스크림이 말랑하게 흔들리고, 종이 울린다.
	const double Time = FMath::Frac(Beat);
	const double Squash = 0.05 * Move * FMath::Exp(-3.5 * Time) * FMath::Cos(Time * 11.0);
	RoofCone->SetRelativeScale3D(FVector(1.0 + 0.6 * Squash, 1.0 + 0.6 * Squash, 1.0 - Squash));
	RoofCone->SetRelativeRotation(FRotator(0, 0, 3.0 * Move * FMath::Sin(Beat * UE_DOUBLE_PI / 2.0)));
	Bell->SetRelativeRotation(FRotator(0, 0, 24.0 * Move * FMath::Exp(-1.2 * FMath::Frac(Beat / 2.0) * 2.0) * FMath::Sin(Beat * UE_DOUBLE_PI * 2.0)));
	Parasol->SetRelativeRotation(FRotator(4.0 * Move * FMath::Sin(Beat * UE_DOUBLE_PI / 4.0), 12.0 * Way, 0));
	const double Lit = Grow(Open, 0.3, 0.3);
	for (int32 Index = 0; Index < Lamps.Num(); ++Index)
	{
		Lamps[Index]->SetIntensity(static_cast<float>((Index ? 60.0 : 130.0) * Lit));
	}
}
