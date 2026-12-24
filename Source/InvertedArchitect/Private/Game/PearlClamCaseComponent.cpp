#include "Game/PearlClamCaseComponent.h"

#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Game/ReefClumps.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
	/** 장식의 자리. 뚜껑 위의 것은 조개가 붙은 뒤에, 바닥의 것은 유리보다 먼저 놓인다. Tilt는 바깥으로 기운 각도이다. */
	struct FPlace
	{
		EReefClump Kind;
		bool bTop;
		double X;
		double Y;
		double Size;
		double Yaw;
		double Tilt;
	};
	using enum EReefClump;
	constexpr FPlace Places[] = {
		{PinkBush, true, -19, -33, 2.4, 90, 14}, {PinkBush, true, -14, 35, 2.1, 70, 15}, {PinkLowBush, true, 20, 32, 1.25, 0, 9}, {PinkLowBush, true, 12, -35, 1.35, 90, 10},
		{VioletLowBush, true, 26, -33, 0.8, 200, 5}, {VioletLowBush, true, 35, 14, 0.62, 30, 8}, {VioletBush, true, 36, -13, 0.6, 250, 8}, {VioletBush, true, -31, 18, 0.9, 60, 5},
		{Pearls, true, 38, -5, 1.45, 20, 0}, {Pearls, true, 36, -22, 1.15, 140, 0}, {Pearls, true, 27, 30, 1.2, 230, 0},
		{VioletLowBush, false, 23, -33, 0.62, 215, 0}, {VioletLowBush, false, 35, 21, 0.62, 300, 0}, {VioletLowBush, false, 13, 38, 0.62, 340, 0}, {VioletLowBush, false, -35, -20, 0.62, 120, 0},
		{Pearls, false, 39, -6, 1.7, 0, 0}, {Pearls, false, 38, 10, 1.3, 80, 0}, {Pearls, false, 6, 40, 1.5, 150, 0}, {Pearls, false, -8, -40, 1.5, 40, 0}
	};
	constexpr double TopHeight = 39.6;
	constexpr double SandHeight = -31.4;
	const FVector Hinge(-30, 0, 58);
	constexpr double WideOpen = 68.0;
	constexpr double HalfOpen = 40.0;
	constexpr double PearlRadius = 12.0;
	constexpr int32 NumBubbles = 7;

	const FLinearColor SandColor(0.4f, 0.29f, 0.16f);
	const FLinearColor GoldColor(0.83f, 0.47f, 0.11f);
	const FLinearColor GlassColor(0.6f, 0.88f, 0.92f);
	const FLinearColor ShellColor(0.5f, 0.16f, 0.34f);
	const FLinearColor LipColor(0.66f, 0.3f, 0.42f);
	const FLinearColor InnerColor(0.46f, 0.33f, 0.42f);
	const FLinearColor BedColor(0.6f, 0.17f, 0.21f);
	const FLinearColor PearlColor(0.62f, 0.54f, 0.5f);
	const FPuzzleFinish SandFinish{0.f, 0.9f, 0.03f};
	const FPuzzleFinish GoldFinish{1.f, 0.24f, 0.05f};
	const FPuzzleFinish DarkFinish{0.f, 0.9f, 0.f};
	const FPuzzleFinish ShellFinish{0.f, 0.34f, 0.05f};
	const FPuzzleFinish InnerFinish{0.f, 0.22f, 0.02f};
	const FPuzzleFinish BedFinish{0.f, 0.55f, 0.06f};
	const FPuzzleFinish PearlFinish{0.f, 0.14f, 0.05f};
}

UPearlClamCaseComponent::UPearlClamCaseComponent()
{
	TArray<const TCHAR*> Names = ReefClumps::GetMeshNames();
	Names.Append({TEXT("SM_Pearl_CaseSand"), TEXT("SM_Pearl_CaseGold"), TEXT("SM_Pearl_CaseKeyhole"), TEXT("SM_Pearl_CaseGlass"), TEXT("SM_Pearl_ClamUpper"), TEXT("SM_Pearl_ClamUpperInner"), TEXT("SM_Pearl_ClamUpperLip"),
		TEXT("SM_Pearl_ClamLower"), TEXT("SM_Pearl_ClamLowerInner"), TEXT("SM_Pearl_ClamLowerLip"), TEXT("SM_Pearl_ClamHinge"), TEXT("SM_Pearl_ClamBed"), TEXT("SM_Pearl_OnePearl"), TEXT("SM_Reef_CaseBubble")});
	LoadMeshes(Names);
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> BubbleFinder(TEXT("/Game/Materials/M_Bubble.M_Bubble"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> NacreFinder(TEXT("/Game/Materials/M_Nacre.M_Nacre"));
	BubbleMaterial = BubbleFinder.Object;
	NacreMaterial = NacreFinder.Object;
}

void UPearlClamCaseComponent::Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance)
{
	SetStanding(FVector(PuzzleDirToVector(Faces[TEXT("Nautilus")])), FVector(PuzzleDirToVector(Faces[TEXT("SandDollar")])));
	const auto MakeClear = [this](UStaticMeshComponent* Piece, const FLinearColor& Color, float Film)
	{
		UMaterialInstanceDynamic* Clear = Piece->CreateDynamicMaterialInstance(0, BubbleMaterial);
		Clear->SetVectorParameterValue(TEXT("Color"), Color);
		Clear->SetScalarParameterValue(TEXT("Film"), Film);
		Piece->SetCastShadow(false);
	};
	const auto MakeNacre = [this](UStaticMeshComponent* Piece, const FLinearColor& Color, const FPuzzleFinish& Finish)
	{
		UMaterialInstanceDynamic* Nacre = Piece->CreateDynamicMaterialInstance(0, NacreMaterial);
		Nacre->SetVectorParameterValue(TEXT("Color"), Color);
		Nacre->SetScalarParameterValue(TEXT("Roughness"), Finish.Roughness);
		Nacre->SetScalarParameterValue(TEXT("Glow"), Finish.Glow);
		return Piece;
	};

	const FVector Down = -FVector::UpVector;
	AddBody(0, TEXT("SM_Pearl_CaseSand"), Down, SandColor, SandFinish);
	for (const FPlace& Place : Places)
	{
		const FQuat Outward(FVector::CrossProduct(FVector::UpVector, FVector(Place.X, Place.Y, 0).GetSafeNormal()), FMath::DegreesToRadians(Place.Tilt));
		Clumps.Add(AddPivot(FVector(Place.X, Place.Y, Place.bTop ? TopHeight : SandHeight), (Outward * FRotator(0, Place.Yaw, 0).Quaternion()).Rotator()));
		for (const FReefClumpPiece& Piece : ReefClumps::GetPieces(Place.Kind))
		{
			UStaticMeshComponent* Mesh = AddPart(Place.bTop ? 4 : 1, Piece.Mesh, Clumps.Last(), Piece.Color, Piece.Finish);
			if (Piece.bNacre)
			{
				MakeNacre(Mesh, Piece.Color, Piece.Finish);
			}
		}
	}
	AddBody(2, TEXT("SM_Pearl_CaseGold"), Down, GoldColor, GoldFinish);
	AddBody(2, TEXT("SM_Pearl_CaseKeyhole"), Down, GoldColor * 0.08f, DarkFinish);
	MakeClear(AddBody(2, TEXT("SM_Pearl_CaseGlass"), Down * 0.6, GlassColor, {}), GlassColor * 0.5f, 0.1f);

	// 조개는 다문 채로 뚜껑에 내려앉는다.
	USceneComponent* Bowl = AddPivot(Hinge - FVector(0, 0, 1), FRotator(-4, 0, 0));
	AddPart(3, TEXT("SM_Pearl_ClamLower"), Bowl, ShellColor, ShellFinish);
	MakeNacre(AddPart(3, TEXT("SM_Pearl_ClamLowerInner"), Bowl, InnerColor, InnerFinish), InnerColor, InnerFinish);
	AddPart(3, TEXT("SM_Pearl_ClamLowerLip"), Bowl, LipColor, ShellFinish);
	AddPart(3, TEXT("SM_Pearl_ClamBed"), Bowl, BedColor, BedFinish);
	AddPart(3, TEXT("SM_Pearl_ClamHinge"), Bowl, ShellColor * 0.85f, ShellFinish);
	Lid = AddPivot(Hinge);
	AddPart(3, TEXT("SM_Pearl_ClamUpper"), Lid, ShellColor, ShellFinish);
	MakeNacre(AddPart(3, TEXT("SM_Pearl_ClamUpperInner"), Lid, InnerColor, InnerFinish), InnerColor, InnerFinish);
	AddPart(3, TEXT("SM_Pearl_ClamUpperLip"), Lid, LipColor, ShellFinish);

	Pearl = AddPivot(FVector(6, 0, 61.5));
	SetSize(Pearl, PearlRadius);
	PearlMesh = MakeNacre(AddPart(3, TEXT("SM_Pearl_OnePearl"), Pearl, PearlColor, PearlFinish), PearlColor, PearlFinish);
	PearlLight = NewObject<UPointLightComponent>(GetOwner());
	PearlLight->SetupAttachment(Pearl);
	PearlLight->SetAbsolute(false, false, true);
	PearlLight->SetRelativeLocation(FVector(0.9, 0, 1.5));
	PearlLight->SetLightColor(FLinearColor(1.f, 0.82f, 0.78f));
	PearlLight->SetAttenuationRadius(90.f);
	PearlLight->SetCastShadows(false);
	PearlLight->SetSpecularScale(0.2f);
	PearlLight->SetIntensity(0);
	PearlLight->RegisterComponent();

	for (int32 Index = 0; Index < NumBubbles; ++Index)
	{
		Bubbles.Add(AddPivot(FVector::ZeroVector));
		MakeClear(AddPart(5, TEXT("SM_Reef_CaseBubble"), Bubbles.Last(), GlassColor, {}), FLinearColor(0.75f, 0.9f, 1.f), 0.7f);
	}
}

void UPearlClamCaseComponent::Animate(double DeltaSeconds, double Beat, double Open)
{
	for (int32 Index = 0; Index < Clumps.Num(); ++Index)
	{
		SetSize(Clumps[Index], Places[Index].Size);
	}
	// 처음에 활짝 열린 뒤로는 네 마디에 한 번씩 반쯤 다물었다 연다.
	const double Opened = Grow(Open, 0.05, 0.95);
	const double Breath = 0.5 + 0.5 * FMath::Cos(Beat * UE_DOUBLE_PI / 8.0);
	const double Degrees = Opened * FMath::Lerp(HalfOpen, WideOpen, FMath::Lerp(1.0, Breath, Opened));
	Lid->SetRelativeRotation(FRotator(Degrees, 0, 0));
	const double Shine = FMath::Clamp(Degrees / WideOpen, 0.0, 1.0) * (0.85 + 0.15 * FMath::Cos(Beat * UE_DOUBLE_PI));
	PearlLight->SetIntensity(static_cast<float>(130.0 * Shine));
	CastChecked<UMaterialInstanceDynamic>(PearlMesh->GetMaterial(0))->SetScalarParameterValue(TEXT("Glow"), static_cast<float>(PearlFinish.Glow + 0.32 * Shine));
	for (int32 Index = 0; Index < Bubbles.Num(); ++Index)
	{
		// 벌어진 껍데기 사이에서 드문드문 피어오른다.
		const double Share = FMath::Frac(Beat / 16.0 + Index * 0.618);
		const double Way = 137.5 * Index;
		const FVector Drift = FRotator(0, Way + 40.0 * Share, 0).RotateVector(FVector(9.0 + 5.0 * Share, 0, 0));
		Bubbles[Index]->SetRelativeLocation(FVector(16, 0, 62.0 + 66.0 * Share) + Drift);
		SetSize(Bubbles[Index], Opened * (0.8 + 0.45 * (Index % 3)) * FMath::Clamp(FMath::Min(Share * 8.0, (1.0 - Share) * 10.0), 0.0, 1.0));
	}
}
