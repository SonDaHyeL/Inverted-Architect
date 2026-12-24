#include "Game/ShipwreckCaseComponent.h"

#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Game/ReefClumps.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
	/** 장식의 자리. 지붕의 것은 배보다 먼저, 바닥의 것은 유리보다 먼저 놓인다. */
	struct FPlace
	{
		EReefClump Kind;
		bool bTop;
		double X;
		double Y;
		double Size;
		double Yaw;
	};
	using enum EReefClump;
	constexpr FPlace Places[] = {
		{Rock, true, -14, 26, 2.5, 20}, {Rock, true, -22, 2, 2.7, 140}, {Rock, true, -24, -19, 2.3, 250}, {Rock, true, 4, 37, 1.5, 60}, {Rock, true, -6, -4, 1.9, 10},
		{PinkBush, true, -30, 38, 1.5, 0}, {OrangeBush, true, -8, -38, 1.05, 90}, {Weed, true, -10, 40, 1.15, 0}, {Weed, true, -34, -37, 1.3, 90}, {RoseStarfish, true, 37, 12, 0.85, 0}, {Scallop, true, 36, -7, 0.8, 150},
		{Weed, false, 36, -36, 1.7, 0}, {Weed, false, 36, 36, 1.3, 90}, {PinkLowBush, false, -36, 36, 1.0, 0}, {Starfish, false, 38, -12, 0.8, 30}, {Rock, false, 37, 14, 0.9, 0}
	};
	constexpr double TopHeight = 49.0;
	constexpr double SandHeight = -33.6;
	const FVector Hinge(19.1, -22.13, 59.4);
	const FVector HingeWay(0.342, 0.94, 0);	// 상자가 비스듬히 놓인 쪽
	const FVector LockHook(55.6, 0, 36);

	/** 움직이지 않는 조각과 붙는 차례. */
	struct FBody
	{
		int32 Step;
		const TCHAR* Mesh;
		FLinearColor Color;
		FPuzzleFinish Finish;
		bool bWood = false;
	};
	const FPuzzleFinish WoodFinish{0.f, 0.6f, 0.03f};
	const FPuzzleFinish BrassFinish{1.f, 0.28f, 0.04f};
	const FPuzzleFinish GoldFinish{1.f, 0.2f, 0.12f};
	const FPuzzleFinish SandFinish{0.f, 0.95f, 0.f};
	const FPuzzleFinish ClothFinish{0.f, 0.95f, 0.05f};
	const FPuzzleFinish GemFinish{0.f, 0.1f, 0.35f};
	const FPuzzleFinish DarkFinish{0.f, 0.9f, 0.f};
	const FLinearColor BrassColor(0.485f, 0.254f, 0.048f);
	const FBody Bodies[] = {
		{0, TEXT("SM_Wreck_CaseWood"), {0.144f, 0.047f, 0.016f}, {0.f, 0.42f, 0.03f}, true},
		{0, TEXT("SM_Wreck_CaseSand"), {0.3f, 0.21f, 0.105f}, SandFinish},
		{1, TEXT("SM_Wreck_CaseBrass"), {0.485f, 0.254f, 0.048f}, BrassFinish},
		{3, TEXT("SM_Wreck_ShipHull"), {0.195f, 0.074f, 0.024f}, WoodFinish, true},
		{3, TEXT("SM_Wreck_ShipDeck"), {0.323f, 0.144f, 0.047f}, WoodFinish, true},
		{3, TEXT("SM_Wreck_ShipWindows"), {1.f, 0.624f, 0.195f}, {0.f, 0.4f, 2.5f}},
		{4, TEXT("SM_Wreck_ShipSpars"), {0.089f, 0.033f, 0.012f}, WoodFinish, true},
		{4, TEXT("SM_Wreck_ShipSails"), {0.61f, 0.445f, 0.238f}, ClothFinish},
		{4, TEXT("SM_Wreck_ShipRopes"), {0.045f, 0.023f, 0.012f}, DarkFinish},
		{4, TEXT("SM_Wreck_ShipFlag"), {0.089f, 0.117f, 0.156f}, ClothFinish},
		{4, TEXT("SM_Wreck_CaseAnchor"), {0.147f, 0.122f, 0.107f}, {0.8f, 0.45f, 0.03f}},
		{4, TEXT("SM_Wreck_ChestBox"), {0.195f, 0.065f, 0.019f}, WoodFinish, true},
		{4, TEXT("SM_Wreck_ChestBands"), {0.527f, 0.287f, 0.05f}, BrassFinish},
		{4, TEXT("SM_Wreck_ChestCoins"), {0.871f, 0.462f, 0.027f}, GoldFinish},
		{4, TEXT("SM_Wreck_ChestGemRed"), {0.651f, 0.037f, 0.068f}, GemFinish},
		{4, TEXT("SM_Wreck_ChestGemGreen"), {0.027f, 0.342f, 0.195f}, GemFinish},
		{4, TEXT("SM_Wreck_ChestGemBlue"), {0.102f, 0.078f, 0.631f}, GemFinish}
	};
	constexpr double LidOpen = 62.0;
}

UShipwreckCaseComponent::UShipwreckCaseComponent()
{
	TArray<const TCHAR*> Names = ReefClumps::GetMeshNames();
	for (const FBody& Body : Bodies)
	{
		Names.Add(Body.Mesh);
	}
	Names.Append({TEXT("SM_Wreck_CaseGlass"), TEXT("SM_Wreck_ChestLid"), TEXT("SM_Wreck_ChestLidBands"), TEXT("SM_Wreck_LockShackle"), TEXT("SM_Wreck_LockBody"), TEXT("SM_Wreck_LockKeyhole")});
	LoadMeshes(Names);
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> BubbleFinder(TEXT("/Game/Materials/M_Bubble.M_Bubble"));
	BubbleMaterial = BubbleFinder.Object;
}

void UShipwreckCaseComponent::Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance)
{
	SetStanding(FVector(PuzzleDirToVector(Faces[TEXT("Chest")])), FVector(PuzzleDirToVector(Faces[TEXT("Bell")])));
	for (const FBody& Body : Bodies)
	{
		// 진열장은 아래에서, 지붕의 것은 위에서 온다.
		AddBody(Body.Step, Body.Mesh, Body.Step < 3 ? -FVector::UpVector : FVector::UpVector, Body.Color, Body.Finish, Body.bWood);
	}
	UStaticMeshComponent* Glass = AddBody(2, TEXT("SM_Wreck_CaseGlass"), -FVector::UpVector * 0.6, FLinearColor::White, {});
	UMaterialInstanceDynamic* Clear = Glass->CreateDynamicMaterialInstance(0, BubbleMaterial);
	Clear->SetVectorParameterValue(TEXT("Color"), FLinearColor(0.3f, 0.44f, 0.46f));
	Clear->SetScalarParameterValue(TEXT("Film"), 0.1f);
	Glass->SetCastShadow(false);
	for (const FPlace& Place : Places)
	{
		Clumps.Add(AddPivot(FVector(Place.X, Place.Y, Place.bTop ? TopHeight : SandHeight), FRotator(0, Place.Yaw, 0)));
		for (const FReefClumpPiece& Piece : ReefClumps::GetPieces(Place.Kind))
		{
			AddPart(Place.bTop ? 2 : 1, Piece.Mesh, Clumps.Last(), Piece.Color, Piece.Finish);
		}
	}

	Lid = AddPivot(Hinge);
	AddPart(4, TEXT("SM_Wreck_ChestLid"), Lid, FLinearColor(0.195f, 0.065f, 0.019f), WoodFinish, FTransform::Identity, true);
	AddPart(4, TEXT("SM_Wreck_ChestLidBands"), Lid, FLinearColor(0.527f, 0.287f, 0.05f), BrassFinish);
	Lock = AddPivot(LockHook);
	AddPart(5, TEXT("SM_Wreck_LockShackle"), Lock, FLinearColor(0.266f, 0.275f, 0.305f), {0.9f, 0.3f, 0.03f});
	AddPart(5, TEXT("SM_Wreck_LockBody"), Lock, FLinearColor(0.533f, 0.279f, 0.028f), GoldFinish);
	AddPart(5, TEXT("SM_Wreck_LockKeyhole"), Lock, BrassColor * 0.04f, DarkFinish);
	Gleam = NewObject<UPointLightComponent>(GetOwner());
	Gleam->SetupAttachment(Lid->GetAttachParent());
	Gleam->SetRelativeLocation(Hinge + FVector(9, -3, 9));
	Gleam->SetLightColor(FLinearColor(1.f, 0.72f, 0.3f));
	Gleam->SetAttenuationRadius(70.f);
	Gleam->SetCastShadows(false);
	Gleam->SetSpecularScale(0.2f);
	Gleam->SetIntensity(0);
	Gleam->RegisterComponent();
}

void UShipwreckCaseComponent::Animate(double DeltaSeconds, double Beat, double Open)
{
	for (int32 Index = 0; Index < Clumps.Num(); ++Index)
	{
		SetSize(Clumps[Index], Places[Index].Size);
	}
	// 활짝 열린 뒤로는 네 마디에 한 번씩 조금 닫혔다 열리고, 금빛이 새어 나온다.
	const double Opened = Grow(Open, 0.1, 0.9);
	const double Degrees = Opened * (LidOpen + 5.0 * FMath::Cos(Beat * UE_DOUBLE_PI / 8.0));
	Lid->SetRelativeRotation(FQuat(HingeWay, FMath::DegreesToRadians(-Degrees)));
	Gleam->SetIntensity(static_cast<float>(90.0 * Opened * (0.85 + 0.15 * FMath::Cos(Beat * UE_DOUBLE_PI))));
	// 자물쇠는 한 마디에 한 번 왔다 갔다 흔들린다.
	Lock->SetRelativeRotation(FQuat(FVector::XAxisVector, FMath::DegreesToRadians(Opened * 6.0 * FMath::Sin(Beat * UE_DOUBLE_PI / 2.0))));
}
