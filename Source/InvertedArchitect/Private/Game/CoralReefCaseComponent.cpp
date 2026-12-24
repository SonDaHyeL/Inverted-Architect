#include "Game/CoralReefCaseComponent.h"

#include "Components/StaticMeshComponent.h"
#include "Game/ReefClumps.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
	/** 큰 장식의 자리. 꼭대기의 것은 Open을 따라 차례로 자라고, 모래 위의 것은 외장과 함께 붙는다. */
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
		{PinkBush, true, -6, 4, 1.7, 20}, {VioletTubes, true, 8, 16, 1.4, 0}, {Fan, true, -20, 8, 1.1, 30}, {Weed, true, 2, -5, 0.95, 0}, {Weed, true, -8, 18, 0.8, 90}, {OrangeTubes, true, 9, -15, 1.55, 60}, {OrangeBush, true, -17, -15, 1.35, 90},
		{Leaf, true, 19, 2, 0.95, -20}, {Starfish, true, 21, -21, 0.95, 15}, {Scallop, true, 22, 20, 0.95, 200}, {RoseStarfish, true, -20, 21, 0.95, 40},
		{PinkBush, false, 38, 30, 1.0, 0}, {VioletTubes, false, 27, -40, 1.0, 45}, {OrangeTubes, false, -24, 41, 1.05, 80}, {OrangeBush, false, -30, -37, 1.05, 10}, {Leaf, false, -12, -47, 0.85, 130},
		{Fan, false, -8, 46, 1.4, 95}, {Fan, false, -40, -26, 1.3, 40}, {Fan, false, 47, -12, 1.2, 160},
		{Starfish, false, 46, 2, 0.95, 30}, {Scallop, false, 43, 17, 0.9, 80}, {Snail, false, 11, 47, 0.95, 0}, {RoseStarfish, false, -46, 6, 0.95, 70}, {Snail, false, 7, -48, 0.85, 200}
	};
	constexpr double TopHeight = 30.0;
	constexpr double SandHeight = -42.0;
	constexpr int32 NumJellies = 3;
	constexpr int32 NumFish = 6;
	constexpr int32 NumBubbles = 16;
	/** 해초가 난 자리: 방향과 크기. */
	constexpr double KelpPlaces[][2] = {{18.0, 1.0}, {135.0, 1.12}, {198.0, 0.9}, {250.0, 1.05}};

	const FLinearColor SandColor(0.62f, 0.5f, 0.33f);
	const FLinearColor RockColor(0.12f, 0.17f, 0.19f);
	const FLinearColor KelpColor(0.1f, 0.34f, 0.08f);
	const FLinearColor GlassColor(0.55f, 0.85f, 0.9f);
	const FLinearColor JellyColors[] = {{0.15f, 0.75f, 1.f}, {0.5f, 0.5f, 1.f}, {0.15f, 0.9f, 0.9f}};
	const FLinearColor FishColors[] = {{0.95f, 0.27f, 0.02f}, {0.04f, 0.2f, 0.75f}, {0.95f, 0.66f, 0.05f}};
	const FLinearColor BandColors[] = {{0.92f, 0.92f, 0.88f}, {0.95f, 0.75f, 0.05f}, {0.05f, 0.05f, 0.08f}};
	const FPuzzleFinish SandFinish{0.f, 0.9f, 0.03f};
	const FPuzzleFinish StoneFinish{0.f, 0.5f, 0.03f};
	const FPuzzleFinish CoralFinish{0.f, 0.5f, 0.12f};
	const FPuzzleFinish GlowFinish{0.f, 0.4f, 1.6f};
	const FPuzzleFinish FishFinish{0.f, 0.22f, 0.15f};
	const FPuzzleFinish RimFinish{0.f, 0.08f, 0.12f};
}

UCoralReefCaseComponent::UCoralReefCaseComponent()
{
	TArray<const TCHAR*> Names = ReefClumps::GetMeshNames();
	Names.Append({TEXT("SM_Reef_CaseBowl"), TEXT("SM_Reef_CaseRim"), TEXT("SM_Reef_CaseSand"), TEXT("SM_Reef_CaseRocks"), TEXT("SM_Reef_CaseKelp"), TEXT("SM_Reef_CaseFish"), TEXT("SM_Reef_CaseFishBands"),
		TEXT("SM_Reef_CaseBubble"), TEXT("SM_Reef_CaseMound"), TEXT("SM_Reef_JellyBell"), TEXT("SM_Reef_JellyHeart"), TEXT("SM_Reef_JellyArms")});
	LoadMeshes(Names);
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> BubbleFinder(TEXT("/Game/Materials/M_Bubble.M_Bubble"));
	BubbleMaterial = BubbleFinder.Object;
}

void UCoralReefCaseComponent::Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance)
{
	SetStanding(FVector(PuzzleDirToVector(Faces[TEXT("Clownfish")])), FVector(PuzzleDirToVector(Faces[TEXT("Coral")])));
	const auto MakeClear = [this](UStaticMeshComponent* Piece, const FLinearColor& Color, float Film)
	{
		UMaterialInstanceDynamic* Clear = Piece->CreateDynamicMaterialInstance(0, BubbleMaterial);
		Clear->SetVectorParameterValue(TEXT("Color"), Color);
		Clear->SetScalarParameterValue(TEXT("Film"), Film);
		Piece->SetCastShadow(false);
	};

	const FVector Down = -FVector::UpVector;
	AddBody(0, TEXT("SM_Reef_CaseSand"), Down, SandColor, SandFinish);
	AddBody(0, TEXT("SM_Reef_CaseRocks"), Down, RockColor, StoneFinish);
	for (const FPlace& Place : Places)
	{
		Clumps.Add(AddPivot(FVector(Place.X, Place.Y, Place.bTop ? TopHeight : SandHeight), FRotator(0, Place.Yaw, 0)));
		for (const FReefClumpPiece& Piece : ReefClumps::GetPieces(Place.Kind))
		{
			AddPart(Place.bTop ? 4 : 1, Piece.Mesh, Clumps.Last(), Piece.Color, Piece.Finish);
		}
	}
	AddPart(4, TEXT("SM_Reef_CaseMound"), AddPivot(FVector(0, 0, TopHeight - 0.5)), SandColor, SandFinish);
	for (const auto& Place : KelpPlaces)
	{
		Kelps.Add(AddPivot(FRotator(0, Place[0], 0).RotateVector(FVector(50, 0, 0)) + FVector(0, 0, SandHeight), FRotator(0, Place[0], 0)));
		AddPart(2, TEXT("SM_Reef_CaseKelp"), Kelps.Last(), KelpColor, CoralFinish);
	}
	for (int32 Index = 0; Index < NumFish; ++Index)
	{
		Fish.Add(AddPivot(FVector::ZeroVector));
		AddPart(3, TEXT("SM_Reef_CaseFish"), Fish.Last(), FishColors[Index % 3], FishFinish);
		AddPart(3, TEXT("SM_Reef_CaseFishBands"), Fish.Last(), BandColors[Index % 3], FishFinish);
	}
	for (int32 Index = 0; Index < NumBubbles; ++Index)
	{
		Bubbles.Add(AddPivot(FVector::ZeroVector));
		MakeClear(AddPart(5, TEXT("SM_Reef_CaseBubble"), Bubbles.Last(), GlassColor, {}), FLinearColor(0.6f, 0.95f, 1.f), 0.5f);
	}
	for (int32 Index = 0; Index < NumJellies; ++Index)
	{
		Jellies.Add(AddPivot(FVector::ZeroVector));
		MakeClear(AddPart(5, TEXT("SM_Reef_JellyBell"), Jellies.Last(), JellyColors[Index], {}), JellyColors[Index] * 1.6f, 0.1f);
		AddPart(5, TEXT("SM_Reef_JellyHeart"), Jellies.Last(), JellyColors[Index], GlowFinish)->SetCastShadow(false);
		AddPart(5, TEXT("SM_Reef_JellyArms"), Jellies.Last(), JellyColors[Index] * 0.8f, GlowFinish)->SetCastShadow(false);
	}
	MakeClear(AddBody(5, TEXT("SM_Reef_CaseBowl"), Down * 0.6, GlassColor, {}), GlassColor * 0.6f, 0.12f);
	MakeClear(AddBody(5, TEXT("SM_Reef_CaseRim"), FVector::UpVector * 0.6, GlassColor, RimFinish), GlassColor, 0.1f);
}

void UCoralReefCaseComponent::Animate(double DeltaSeconds, double Beat, double Open)
{
	const double Turn = Beat * UE_DOUBLE_PI;
	for (int32 Index = 0; Index < Clumps.Num(); ++Index)
	{
		const FPlace& Place = Places[Index];
		// 꼭대기의 산호는 가운데부터 차례로 돋아 살짝 부풀었다 돌아온다.
		const double Bloom = Place.bTop ? Grow(Open, 0.07 * Index, 0.45) : 1.0;
		// 가운데는 모래 언덕만큼 높다.
		const double Mound = Place.bTop ? 4.5 * FMath::Max(1.0 - (Place.X * Place.X + Place.Y * Place.Y) / (24.0 * 24.0), 0.0) : 0.0;
		const double Sway = ReefClumps::IsTall(Place.Kind) ? 3.0 * FMath::Sin(Turn / 4.0 + Index * 1.3) : 0.0;
		Clumps[Index]->SetRelativeLocationAndRotation(FVector(Place.X, Place.Y, (Place.bTop ? TopHeight - 0.8 : SandHeight) + Mound), FRotator(Sway, Place.Yaw, 0));
		SetSize(Clumps[Index], Place.Size * (Bloom + 0.12 * FMath::Sin(Bloom * UE_DOUBLE_PI)));
	}
	for (int32 Index = 0; Index < Jellies.Num(); ++Index)
	{
		const double Pulse = FMath::Sin(Turn + Index * 1.6);
		const double Degrees = 360.0 * Index / NumJellies + 35.0 - Beat * 2.0;
		Jellies[Index]->SetRelativeLocationAndRotation(FRotator(0, Degrees, 0).RotateVector(FVector(51, 0, 0)) + FVector(0, 0, 14.0 - 11.0 * Index + 2.5 * FMath::Sin(Turn * 0.5 + Index)), FRotator(5.0 * FMath::Sin(Beat * 0.4 + Index), Beat * 5.0, 0));
		Jellies[Index]->SetRelativeScale3D(FVector(1.0 + 0.06 * Pulse, 1.0 + 0.06 * Pulse, 1.0 - 0.08 * Pulse) * FMath::Max(Open, 0.001) * 1.1);
	}
	for (int32 Index = 0; Index < Kelps.Num(); ++Index)
	{
		const double Wave = FMath::Sin(Turn / 4.0 + Index * 1.3);
		Kelps[Index]->SetRelativeRotation(FRotator(4.0 * Wave, KelpPlaces[Index][0] + 10.0 * Wave, 3.0 * FMath::Sin(Turn / 8.0 + Index)));
		SetSize(Kelps[Index], KelpPlaces[Index][1]);
	}
	for (int32 Index = 0; Index < Fish.Num(); ++Index)
	{
		// 떼 지어 큐브를 돌고, 한 마리 걸러 한 마리는 반대로 돈다. 꼬리는 박자에 맞춰 친다.
		const double Way = Index % 3 == 1 ? -1.0 : 1.0;
		const double Degrees = Way * Beat * (9.0 + Index % 3 * 1.5) + 360.0 * Index / NumFish;
		const double Height = -22.0 + 46.0 * FMath::Frac(Index * 0.382) + 4.0 * FMath::Sin(Beat * 0.5 + Index * 2.0);
		const FRotator Along(0, Degrees, 0);
		Fish[Index]->SetRelativeLocationAndRotation(Along.RotateVector(FVector(51.0 + 2.0 * FMath::Sin(Beat * 0.4 + Index), 0, 0)) + FVector(0, 0, Height), FRotator(6.0 * FMath::Cos(Beat * 0.5 + Index * 2.0), Degrees + 90.0 * Way + 8.0 * FMath::Sin(Turn + Index), 0));
	}
	for (int32 Index = 0; Index < Bubbles.Num(); ++Index)
	{
		// 모래에서 솟아 물 위까지 오르며 커진다.
		const double Share = FMath::Frac(Beat / 12.0 + Index * 0.618);
		const FRotator Around(0, 137.5 * Index + 20.0 * FMath::Sin(Beat * 0.3 + Index), 0);
		Bubbles[Index]->SetRelativeLocation(Around.RotateVector(FVector(49.0 - 6.0 * Share * Share, 0, 0)) + FVector(1.2 * FMath::Sin(Beat * 1.7 + Index), 0, FMath::Lerp(-40.0, 46.0, Share)));
		SetSize(Bubbles[Index], Open * (0.6 + 0.9 * Share + 0.5 * (Index % 3)) * FMath::Min((1.0 - Share) * 12.0, 1.0));
	}
}
