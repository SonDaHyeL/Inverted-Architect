#include "Game/SeaTempleCaseComponent.h"

#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Game/ReefClumps.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
	/** 장식의 자리. 높이는 가운데에서 떨어진 거리에 맞는 계단이나 모래이다. */
	struct FPlace
	{
		EReefClump Kind;
		double X;
		double Y;
		double Size;
		double Yaw;
	};
	using enum EReefClump;
	constexpr FPlace Places[] = {
		{PinkBush, 57, -20, 0.95, 20}, {RoseBush, 57, -41, 0.9, 80}, {Weed, 37, -60, 1.25, 0}, {Starfish, 67, -10, 0.85, 15}, {Rock, 66, -29, 0.7, 40},
		{OrangeTubes, 55, 23, 1.0, 60}, {PinkLowBush, 52, 46, 0.95, 200}, {Weed, 33, 63, 1.35, 90}, {Scallop, 67, 12, 0.8, 100}, {Urn, 65, 31, 0.8, 30},
		{Weed, -38, 58, 1.2, 40}, {OrangeBush, -56, 36, 1.0, 0}, {PinkBush, -44, -53, 1.05, 120}, {Weed, -64, -20, 1.2, 10}, {RoseStarfish, -8, 68, 0.8, 0}, {Rock, 4, -68, 0.8, 0}
	};
	/** 해파리가 떠 있는 자리와 크기. */
	const FVector JellyPlaces[] = {{14, -86, 38}, {22, 84, 24}, {-46, -72, 6}};
	constexpr double JellySizes[] = {1.7, 1.45, 1.1};
	constexpr int32 NumBubbles = 12;
	const FVector CrownTop(0, 0, 94.4);
	const FVector OrbCenter(0, 0, 116.5);
	const FVector BeamTop(0, 0, 86);
	const FVector BeamEnd(0, 0, -44);

	/** 움직이지 않는 조각과 붙는 차례. */
	struct FBody
	{
		int32 Step;
		const TCHAR* Mesh;
		FLinearColor Color;
		FPuzzleFinish Finish;
	};
	const FLinearColor MarbleColor(0.42f, 0.345f, 0.24f);
	const FLinearColor JointColor(0.2f, 0.155f, 0.1f);
	const FLinearColor GoldColor(0.8f, 0.42f, 0.07f);
	const FLinearColor WaterColor(0.12f, 0.9f, 0.85f);
	const FPuzzleFinish MarbleFinish{0.f, 0.55f, 0.02f};
	const FPuzzleFinish SandFinish{0.f, 0.95f, 0.f};
	const FPuzzleFinish GoldFinish{1.f, 0.25f, 0.06f};
	const FPuzzleFinish JellyFinish{0.f, 0.4f, 1.6f};
	const FPuzzleFinish OrbFinish{0.f, 0.15f, 1.2f};
	const FBody Bodies[] = {
		{0, TEXT("SM_Temple_CaseSteps"), MarbleColor, MarbleFinish},
		{0, TEXT("SM_Temple_CaseJoints"), JointColor, SandFinish},
		{0, TEXT("SM_Temple_CaseSand"), {0.6f, 0.44f, 0.24f}, SandFinish},
		{0, TEXT("SM_Temple_CasePebbles"), {0.3f, 0.26f, 0.22f}, MarbleFinish},
		{1, TEXT("SM_Temple_CasePillars"), MarbleColor, MarbleFinish},
		{3, TEXT("SM_Temple_CaseEave"), MarbleColor, MarbleFinish},
		{4, TEXT("SM_Temple_CaseDome"), MarbleColor, MarbleFinish},
		{4, TEXT("SM_Temple_CaseRibs"), JointColor, SandFinish},
		{4, TEXT("SM_Temple_CaseCrown"), MarbleColor, MarbleFinish}
	};
	const FLinearColor JellyColors[] = {{0.3f, 0.4f, 1.f}, {0.2f, 0.6f, 1.f}, {0.45f, 0.4f, 1.f}};

	double GetGround(double X, double Y)
	{
		const double Radius = FMath::Sqrt(X * X + Y * Y);
		return Radius < 46.0 ? -43.6 : Radius < 65.0 ? -45.2 : Radius < 72.0 ? -50.9 : -56.7;
	}
}

USeaTempleCaseComponent::USeaTempleCaseComponent()
{
	TArray<const TCHAR*> Names = ReefClumps::GetMeshNames();
	for (const FBody& Body : Bodies)
	{
		Names.Add(Body.Mesh);
	}
	Names.Append({TEXT("SM_Temple_CaseStump"), TEXT("SM_Temple_CaseStumpLow"), TEXT("SM_Temple_CaseTrident"), TEXT("SM_Temple_CaseOrb"), TEXT("SM_Temple_CaseBeam"),
		TEXT("SM_Reef_CaseBubble"), TEXT("SM_Reef_JellyBell"), TEXT("SM_Reef_JellyHeart"), TEXT("SM_Reef_JellyArms")});
	LoadMeshes(Names);
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> BubbleFinder(TEXT("/Game/Materials/M_Bubble.M_Bubble"));
	BubbleMaterial = BubbleFinder.Object;
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> BeamFinder(TEXT("/Game/Materials/M_Beam.M_Beam"));
	BeamMaterial = BeamFinder.Object;
}

UPointLightComponent* USeaTempleCaseComponent::AddLight(const FVector& Location, float Radius) const
{
	UPointLightComponent* Light = NewObject<UPointLightComponent>(GetOwner());
	Light->SetupAttachment(Clumps[0]->GetAttachParent());
	Light->SetRelativeLocation(Location);
	Light->SetLightColor(FLinearColor(0.25f, 0.95f, 0.9f));
	Light->SetAttenuationRadius(Radius);
	Light->SetCastShadows(false);
	Light->SetSpecularScale(0.2f);
	Light->SetIntensity(0);
	Light->RegisterComponent();
	return Light;
}

void USeaTempleCaseComponent::Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance)
{
	SetStanding(FVector(PuzzleDirToVector(Faces[TEXT("Orb")])), FVector(PuzzleDirToVector(Faces[TEXT("StoneFish")])));
	for (const FBody& Body : Bodies)
	{
		AddBody(Body.Step, Body.Mesh, Body.Step < 3 ? -FVector::UpVector : FVector::UpVector, Body.Color, Body.Finish);
	}
	AddPart(1, TEXT("SM_Temple_CaseStump"), AddPivot(FVector(43, -34, -45.2)), MarbleColor, MarbleFinish);
	AddPart(1, TEXT("SM_Temple_CaseStumpLow"), AddPivot(FVector(43, 34, -45.2)), MarbleColor, MarbleFinish);
	for (const FPlace& Place : Places)
	{
		Clumps.Add(AddPivot(FVector(Place.X, Place.Y, GetGround(Place.X, Place.Y)), FRotator(0, Place.Yaw, 0)));
		for (const FReefClumpPiece& Piece : ReefClumps::GetPieces(Place.Kind))
		{
			AddPart(2, Piece.Mesh, Clumps.Last(), Piece.Color, Piece.Finish);
		}
	}
	AddPart(5, TEXT("SM_Temple_CaseTrident"), AddPivot(CrownTop), GoldColor, GoldFinish);
	Orb = AddPart(5, TEXT("SM_Temple_CaseOrb"), AddPivot(OrbCenter), WaterColor, OrbFinish);

	const auto MakeClear = [this](UStaticMeshComponent* Piece, const FLinearColor& Color, float Film)
	{
		UMaterialInstanceDynamic* Clear = Piece->CreateDynamicMaterialInstance(0, BubbleMaterial);
		Clear->SetVectorParameterValue(TEXT("Color"), Color);
		Clear->SetScalarParameterValue(TEXT("Film"), Film);
		Piece->SetCastShadow(false);
	};
	for (int32 Index = 0; Index < UE_ARRAY_COUNT(JellyPlaces); ++Index)
	{
		Jellies.Add(AddPivot(JellyPlaces[Index]));
		MakeClear(AddPart(5, TEXT("SM_Reef_JellyBell"), Jellies.Last(), JellyColors[Index], {}), JellyColors[Index] * 1.6f, 0.1f);
		AddPart(5, TEXT("SM_Reef_JellyHeart"), Jellies.Last(), JellyColors[Index], JellyFinish)->SetCastShadow(false);
		AddPart(5, TEXT("SM_Reef_JellyArms"), Jellies.Last(), JellyColors[Index] * 0.8f, JellyFinish)->SetCastShadow(false);
	}
	for (int32 Index = 0; Index < NumBubbles; ++Index)
	{
		Bubbles.Add(AddPivot(FVector::ZeroVector));
		MakeClear(AddPart(5, TEXT("SM_Reef_CaseBubble"), Bubbles.Last(), FLinearColor::White, {}), FLinearColor(0.6f, 0.95f, 1.f), 0.5f);
	}

	// 빛줄기의 모델은 +X로 100만큼 뻗는다.
	const FVector Along = BeamEnd - BeamTop;
	USceneComponent* Shaft = AddPivot(BeamTop, Along.Rotation());
	Beam = AddPart(5, TEXT("SM_Temple_CaseBeam"), Shaft, WaterColor, {});
	Beam->CreateDynamicMaterialInstance(0, BeamMaterial)->SetVectorParameterValue(TEXT("Color"), FLinearColor::Black);
	Beam->SetCastShadow(false);
	Shaft->SetRelativeScale3D(FVector(Along.Size() / 20.0, 5.0, 5.0));	// 조각은 다섯 배로 저장한 것으로 보고 줄어든다.
	OrbLight = AddLight(OrbCenter, 90.f);
	BeamLight = AddLight(FVector(46, 0, 40), 130.f);
}

void USeaTempleCaseComponent::Animate(double DeltaSeconds, double Beat, double Open)
{
	const double Turn = Beat * UE_DOUBLE_PI;
	for (int32 Index = 0; Index < Clumps.Num(); ++Index)
	{
		const double Sway = ReefClumps::IsTall(Places[Index].Kind) ? 3.0 * FMath::Sin(Turn / 4.0 + Index * 1.3) : 0.0;
		Clumps[Index]->SetRelativeRotation(FRotator(Sway, Places[Index].Yaw, 0));
		SetSize(Clumps[Index], Places[Index].Size);
	}

	// 보주는 한 마디에 한 번 숨 쉬듯 밝아진다.
	const double Lit = Grow(Open, 0.05, 0.5);
	const double Breath = 0.85 + 0.15 * FMath::Cos(Turn / 2.0);
	CastChecked<UMaterialInstanceDynamic>(Orb->GetMaterial(0))->SetVectorParameterValue(TEXT("Color"), WaterColor * static_cast<float>(0.25 + 0.75 * Lit * Breath));
	OrbLight->SetIntensity(static_cast<float>(150.0 * Lit * Breath));
	const double Shine = Grow(Open, 0.25, 0.75) * (0.92 + 0.08 * FMath::Sin(Turn / 4.0));
	CastChecked<UMaterialInstanceDynamic>(Beam->GetMaterial(0))->SetVectorParameterValue(TEXT("Color"), WaterColor * static_cast<float>(0.26 * Shine));
	Beam->SetVisibility(Shine > 0);
	BeamLight->SetIntensity(static_cast<float>(200.0 * Shine));

	for (int32 Index = 0; Index < Jellies.Num(); ++Index)
	{
		// 두 박마다 갓을 오므리며 떠 있다. 진열장에서는 신전 가까이 붙는다.
		const double Pulse = FMath::Sin(Turn + Index * 1.6);
		const FVector Near = IsExhibit() ? FVector(0.8, 0.8, 1.0) : FVector::OneVector;
		Jellies[Index]->SetRelativeLocationAndRotation(JellyPlaces[Index] * Near + FVector(3.0 * FMath::Sin(Beat * 0.3 + Index), 0, 4.0 * FMath::Sin(Turn / 4.0 + Index * 2.0)), FRotator(6.0 * FMath::Sin(Beat * 0.4 + Index), Beat * 5.0, 0));
		Jellies[Index]->SetRelativeScale3D(FVector(1.0 + 0.06 * Pulse, 1.0 + 0.06 * Pulse, 1.0 - 0.08 * Pulse) * FMath::Max(Grow(Open, 0.15 * Index, 0.6), 0.001) * JellySizes[Index]);
	}
	for (int32 Index = 0; Index < Bubbles.Num(); ++Index)
	{
		// 계단에서 솟아 기둥 바깥을 따라 오른다.
		const double Share = FMath::Frac(Beat / 14.0 + Index * 0.618);
		const FRotator Around(0, 137.5 * Index + 12.0 * FMath::Sin(Beat * 0.3 + Index), 0);
		Bubbles[Index]->SetRelativeLocation(Around.RotateVector(FVector(70, 0, 0)) + FVector(1.2 * FMath::Sin(Beat * 1.7 + Index), 0, FMath::Lerp(-46.0, 86.0, Share)));
		SetSize(Bubbles[Index], Open * (0.8 + 1.1 * Share + 0.6 * (Index % 3)) * FMath::Min((1.0 - Share) * 12.0, 1.0));
	}
}
