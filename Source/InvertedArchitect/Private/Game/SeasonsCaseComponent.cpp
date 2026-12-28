#include "Game/SeasonsCaseComponent.h"

#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
	enum ESeason : int32 { Spring, Summer, Autumn, Winter, NumSeasons };

	/** 받침에서 자란 나무. 자리는 Tools/make_seasons_meshes.js가 알려 준다. */
	struct FTree
	{
		const TCHAR* Mesh;
		FVector Foot;
		/** 잎 뭉치가 달리는 가지 끝. */
		FVector Tips[4];
	};
	const FTree TreePlaces[NumSeasons] = {
		{TEXT("SM_Seasons_CaseSpringTree"), {26.5, 42.4, -62}, {{35.5, 56.8, 10}, {5.4, 61.8, 34}, {16.1, 49.5, 57}, {-3.6, 25.7, 58}}},
		{TEXT("SM_Seasons_CaseSummerTree"), {-30.8, 39.4, -62}, {{-41.2, 52.8, 10}, {-11.8, 60.9, 34}, {-21.2, 47.5, 65}, {0.9, 26, 66}}},
		{TEXT("SM_Seasons_CaseAutumnTree"), {-30.8, -39.4, -62}, {{-41.2, -52.8, 10}, {-11.8, -60.9, 34}, {-21.2, -47.5, 65}, {0.9, -26, 66}}},
		{TEXT("SM_Seasons_CaseWinterTree"), {26.5, -42.4, -62}, {{35.5, -56.8, 9}, {5.4, -61.8, 33}, {16.1, -49.5, 56}, {-3.6, -25.7, 57}}}
	};
	constexpr double CrownSizes[] = {1.0, 0.92, 1.05, 0.85};
	/** 잎 뭉치에 달린 꽃과 잎이 보는 쪽. 앞에서 잘 보이게 앞쪽으로 모은다. */
	const FRotator CrownBlooms[] = {FRotator(28, 8, 0), FRotator(8, 62, 0), FRotator(12, -52, 0)};
	const FVector CrownHalf(13.0, 12.5, 9.0);

	/** 들판의 나무. Angle은 화면의 가운데에서 오른쪽으로 잰 각도이고, 높이는 모델 스크립트에서 옮겨 적었다. */
	struct FGrove
	{
		int32 Season;
		FVector Place;
		double Size;
	};
	const FGrove GrovePlaces[] = {
		{Spring, {-283.7, 221.6, -51.6}, 1.15}, {Spring, {-378.2, 295.5, -19.9}, 1.25}, {Spring, {-150, 259.8, -69.7}, 0.95}, {Spring, {-162.7, 365.4, -70}, 1.15}, {Spring, {-334.2, 398.3, 3.1}, 1.35},
		{Summer, {-359.3, 123.7, -44.1}, 1.1}, {Summer, {-469.8, 171, -54}, 1.35}, {Summer, {-435.7, 61.2, -35.1}, 1.15}, {Summer, {-555.4, 128.2, -46}, 1.4}, {Summer, {-519.3, 27.2, -32.7}, 1.3},
		{Autumn, {-397, -48.7, -54.4}, 1.05}, {Autumn, {-485.1, -121, -3.1}, 1.3}, {Autumn, {-366.5, -133.4, -41.3}, 1.05}, {Autumn, {-484.2, -215.6, -33.1}, 1.4}, {Autumn, {-568.6, -39.8, -35.6}, 1.4},
		{Winter, {-360, -216.3, 16.8}, 1.2}, {Winter, {-260, -203.2, -37}, 1}, {Winter, {-311.1, -311.1, 13.4}, 1.35}, {Winter, {-420.7, -305.6, 69.5}, 1.6}, {Winter, {-194, -267, -47.2}, 1.05}, {Winter, {-340.7, -406, 61.6}, 1.6}, {Winter, {-175.3, -359.5, -54.9}, 1.3}
	};
	const FVector DriftPlaces[] = {{-141.8, -110.8, -76.8}, {-132.4, -169.4, -80}, {-54.1, -166.4, -78.2}};
	const FVector DoePlace(-213.8, -109, -69.9);
	const FVector FawnPlace(-191.2, -124.2, -73);

	constexpr double DomeStart = 98.0;
	constexpr double DomeRadius = 640.0;
	constexpr double SwallowRadius = 400.0;	// 하늘의 겉면이 카메라를 지나는 크기
	constexpr double LandRise = 260.0;
	constexpr double SeasonGap = 0.95;		// 한 계절이 피고 다음 계절이 시작될 때까지(초)
	constexpr double TumbleSpeed = 7.0;		// 초마다 도는 각도
	constexpr double GroundHeight = -74.0;
	constexpr double SkyHeight = 170.0;
	constexpr double FallSeconds = 11.0;
	constexpr int32 NumFireflies = 14;
	constexpr double CaseScale = 0.2;		// 외장의 모델은 다섯 배로 저장되어 있다.

	const FLinearColor SkyLight(0.6f, 0.6f, 0.6f);
	const FLinearColor BedColor(0.05f, 0.3f, 0.42f);	// 비치는 물 아래의 바닥
	const FLinearColor WalnutColor(0.13f, 0.05f, 0.02f);
	const FLinearColor BrassColor(0.85f, 0.5f, 0.15f);
	const FLinearColor BarkColors[] = {{0.24f, 0.11f, 0.055f}, {0.2f, 0.1f, 0.04f}, {0.17f, 0.075f, 0.035f}, {0.16f, 0.09f, 0.06f}};
	const FLinearColor GroundColors[] = {{0.34f, 0.55f, 0.12f}, {0.1f, 0.33f, 0.04f}, {0.72f, 0.33f, 0.05f}, {0.7f, 0.79f, 0.9f}};
	const FLinearColor CrownColors[] = {{0.92f, 0.45f, 0.56f}, {0.16f, 0.42f, 0.05f}, {0.85f, 0.26f, 0.03f}, {0.05f, 0.2f, 0.1f}};
	const FLinearColor OtherCrowns[] = {{0.95f, 0.62f, 0.7f}, {0.27f, 0.52f, 0.07f}, {0.92f, 0.45f, 0.04f}, {0.06f, 0.24f, 0.13f}};
	const FLinearColor BloomColors[] = {{0.97f, 0.76f, 0.82f}, {0.36f, 0.62f, 0.1f}, {0.75f, 0.09f, 0.02f}, {0.8f, 0.93f, 1.f}};
	const FLinearColor HeartColor(0.95f, 0.55f, 0.08f);
	const FLinearColor SnowColor(0.72f, 0.8f, 0.9f);
	const FLinearColor IceColor(0.5f, 0.8f, 0.98f);
	const FLinearColor StoneColor(0.36f, 0.35f, 0.34f);
	const FLinearColor BearColor(0.34f, 0.15f, 0.065f);
	const FLinearColor MuzzleColor(0.72f, 0.48f, 0.28f);
	const FLinearColor DeerColor(0.92f, 0.88f, 0.82f);
	const FLinearColor DarkColor(0.03f, 0.018f, 0.012f);
	const FLinearColor FireflyColor(1.f, 0.85f, 0.25f);
	const FPuzzleFinish WoodFinish{0.f, 0.4f, 0.03f};
	const FPuzzleFinish BarkFinish{0.f, 0.8f, 0.04f};
	const FPuzzleFinish LeafFinish{0.f, 0.65f, 0.08f};
	const FPuzzleFinish PetalFinish{0.f, 0.5f, 0.14f};
	const FPuzzleFinish FurFinish{0.f, 0.75f, 0.06f};
	const FPuzzleFinish GlossFinish{0.f, 0.25f, 0.f};
	const FPuzzleFinish BrassFinish{0.95f, 0.24f, 0.03f};
	const FPuzzleFinish IceFinish{0.1f, 0.12f, 0.2f};
	const FPuzzleFinish FarFinish{0.f, 0.8f, 0.24f};	// 멀리 있는 나무는 하늘빛을 받아 그늘도 밝다.

	double Smooth(double From, double To, double Value)
	{
		return FMath::SmoothStep(From, To, Value);
	}

	/** 늘 같은 자리에서 나오는 0~1의 어지러운 값. */
	double Scatter(int32 Index, double Seed)
	{
		return FMath::Frac(FMath::Abs(FMath::Sin(Index * Seed) * 43758.5453));
	}

	/** 화면의 가운데에서 오른쪽으로 Angle만큼 떨어진 들판의 자리. */
	FVector Around(double Angle, double Radius, double Height)
	{
		const double Way = FMath::DegreesToRadians(Angle);
		return FVector(-Radius * FMath::Cos(Way), -Radius * FMath::Sin(Way), Height);
	}
}

USeasonsCaseComponent::USeasonsCaseComponent()
{
	const TCHAR* const Names[] = {TEXT("SM_Seasons_CaseBase"), TEXT("SM_Seasons_CaseBrass"), TEXT("SM_Seasons_CaseSpring"), TEXT("SM_Seasons_CaseSummer"), TEXT("SM_Seasons_CaseAutumn"), TEXT("SM_Seasons_CaseWinter"),
		TEXT("SM_Seasons_CaseStream"), TEXT("SM_Seasons_CaseStones"), TEXT("SM_Seasons_CaseSpringTree"), TEXT("SM_Seasons_CaseSummerTree"), TEXT("SM_Seasons_CaseAutumnTree"), TEXT("SM_Seasons_CaseWinterTree"),
		TEXT("SM_Seasons_CaseSnow"), TEXT("SM_Seasons_CaseIcicles"), TEXT("SM_Seasons_CaseCrown"), TEXT("SM_Seasons_CaseBlossom"), TEXT("SM_Seasons_CaseHeart"), TEXT("SM_Seasons_CaseLeaf"), TEXT("SM_Seasons_CaseMaple"), TEXT("SM_Seasons_CaseFlake"),
		TEXT("SM_Seasons_CaseBear"), TEXT("SM_Seasons_CaseBearMuzzle"), TEXT("SM_Seasons_CaseBearFace"), TEXT("SM_Seasons_CaseDeer"), TEXT("SM_Seasons_CaseAntlers"), TEXT("SM_Seasons_CaseDeerFace")};
	LoadMeshes(Names);
	for (const TCHAR* Name : {TEXT("SM_Whale_SeaDome"), TEXT("SM_Ball"), TEXT("SM_Seasons_LandGround"), TEXT("SM_Seasons_LandStream"), TEXT("SM_Seasons_LandTrunk"), TEXT("SM_Seasons_LandCrown"), TEXT("SM_Seasons_LandFir"), TEXT("SM_Seasons_LandFirSnow"),
		TEXT("SM_Seasons_LandTuft"), TEXT("SM_Seasons_LandDrift"), TEXT("SM_Seasons_CasePetal"), TEXT("SM_Seasons_CaseBlossom"), TEXT("SM_Seasons_CaseHeart"), TEXT("SM_Seasons_CaseLeaf"), TEXT("SM_Seasons_CaseMaple"), TEXT("SM_Seasons_CaseFlake"),
		TEXT("SM_Seasons_CaseDeer"), TEXT("SM_Seasons_CaseAntlers"), TEXT("SM_Seasons_CaseDeerFace")})
	{
		Things.Add(Name, ConstructorHelpers::FObjectFinder<UStaticMesh>(*FString::Printf(TEXT("/Game/Meshes/%s.%s"), Name, Name)).Object);
	}
	for (const TCHAR* Name : {TEXT("M_Surface"), TEXT("M_Glow"), TEXT("M_SeasonSky"), TEXT("M_SeasonLand")})
	{
		Materials.Add(Name, ConstructorHelpers::FObjectFinder<UMaterialInterface>(*FString::Printf(TEXT("/Game/Materials/%s.%s"), Name, Name)).Object);
	}
}

USceneComponent* USeasonsCaseComponent::AddRoot(USceneComponent* Parent, const FVector& Location, double Yaw)
{
	return AddPivot(Location, FRotator(0, Yaw, 0), Parent);
}

UStaticMeshComponent* USeasonsCaseComponent::AddThing(const TCHAR* Mesh, USceneComponent* Parent, UMaterialInterface* Material, const FLinearColor& Color, const FPuzzleFinish& Finish, double Size)
{
	UStaticMeshComponent* Made = PuzzleVisuals::AddMesh(Things[Mesh], Parent, FTransform(FQuat::Identity, FVector::ZeroVector, FVector(Size)), Material, Color, Finish);
	Made->SetCastShadow(false);
	return Made;
}

void USeasonsCaseComponent::Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance)
{
	SetStanding(FVector(PuzzleDirToVector(Faces[TEXT("Blossom")])), FVector(PuzzleDirToVector(Faces[TEXT("Deer")])));
	Still = AddPivot(FVector::ZeroVector);
	const FVector Down = -FVector::UpVector;
	const FTransform Here = FTransform::Identity;
	AddPiece(0, TEXT("SM_Seasons_CaseBase"), Here, Down, WalnutColor, WoodFinish, false, Still);
	AddPiece(0, TEXT("SM_Seasons_CaseBrass"), Here, Down, BrassColor, BrassFinish, false, Still);
	const TCHAR* const Quarters[] = {TEXT("SM_Seasons_CaseSpring"), TEXT("SM_Seasons_CaseSummer"), TEXT("SM_Seasons_CaseAutumn"), TEXT("SM_Seasons_CaseWinter")};
	for (int32 Season = 0; Season < NumSeasons; ++Season)
	{
		AddPiece(1, Quarters[Season], Here, Down, GroundColors[Season], Season == Winter ? PetalFinish : LeafFinish, false, Still);
	}
	AddPiece(1, TEXT("SM_Seasons_CaseStones"), Here, Down, StoneColor, BarkFinish, false, Still);
	AddPiece(1, TEXT("SM_Seasons_CaseStream"), FTransform(FVector(0, 0, -0.5)), Down, BedColor, GlossFinish, false, Still);
	Stream = AddPiece(1, TEXT("SM_Seasons_CaseStream"), Here, Down, FLinearColor::White, {}, false, Still);
	MakeWater(Stream, 3.f);
	BuildTrees();

	// 눈밭에서 자는 새끼 곰과, 봄의 물가에 선 흰 사슴
	Bear = AddRoot(Still, FVector(46, -29, -57.4), 24);
	AddPart(4, TEXT("SM_Seasons_CaseBear"), Bear, BearColor, FurFinish);
	AddPart(4, TEXT("SM_Seasons_CaseBearMuzzle"), Bear, MuzzleColor, FurFinish);
	AddPart(4, TEXT("SM_Seasons_CaseBearFace"), Bear, DarkColor, GlossFinish);
	Deer = AddRoot(Still, FVector(49, 27, -59.4), -32);
	AddPart(4, TEXT("SM_Seasons_CaseDeer"), Deer, DeerColor, FurFinish);
	AddPart(4, TEXT("SM_Seasons_CaseAntlers"), Deer, BrassColor, BrassFinish);
	AddPart(4, TEXT("SM_Seasons_CaseDeerFace"), Deer, DarkColor, GlossFinish);

	BuildLand();
	Animate(0, 0, 0);
}

void USeasonsCaseComponent::BuildTrees()
{
	for (int32 Season = 0; Season < NumSeasons; ++Season)
	{
		const FTree& Tree = TreePlaces[Season];
		const FTransform Rooted(-Tree.Foot);
		USceneComponent* Trunk = AddRoot(Still, Tree.Foot);
		Trees.Add(Trunk);
		AddPart(Season < Autumn ? 2 : 3, Tree.Mesh, Trunk, BarkColors[Season], BarkFinish, Rooted);
		if (Season == Winter)
		{
			AddPart(4, TEXT("SM_Seasons_CaseSnow"), Trunk, SnowColor, PetalFinish, Rooted);
			AddPart(4, TEXT("SM_Seasons_CaseIcicles"), Trunk, IceColor, IceFinish, Rooted);
		}
		for (int32 Tip = 0; Tip < UE_ARRAY_COUNT(Tree.Tips); ++Tip)
		{
			USceneComponent* Crown = AddRoot(Trunk, Tree.Tips[Tip] - Tree.Foot);
			const double Late = 0.14 * Tip;
			if (Season == Winter)
			{
				// 잎 대신 눈꽃이 가지 끝에 맺힌다.
				if (Tip != 1)
				{
					USceneComponent* Flake = AddRoot(Crown, FVector(4, 0, Tip == 3 ? -9.0 : 6.0));
					Flake->SetRelativeRotation(FRotator(-90, 0, 0));
					AddPart(5, TEXT("SM_Seasons_CaseFlake"), Flake, BloomColors[Winter], IceFinish);
					Buds.Add({Flake, Season, Tip == 3 ? 1.1 : 1.4, 0.0, Late});
				}
				continue;
			}
			Buds.Add({Crown, Season, CrownSizes[Tip], 0.3, Late});
			AddPart(5, TEXT("SM_Seasons_CaseCrown"), Crown, Tip % 2 ? OtherCrowns[Season] : CrownColors[Season], LeafFinish, FTransform(FRotator(0, 70.0 * Tip + 40.0 * Season, 0)));
			for (int32 Each = 0; Each < UE_ARRAY_COUNT(CrownBlooms); ++Each)
			{
				const FVector Way = (CrownBlooms[Each] + FRotator(0, 23.0 * Tip, 0)).Vector();
				USceneComponent* Bloom = AddRoot(Crown, Way * CrownHalf);
				const FQuat Outward = FRotationMatrix::MakeFromZ((Way / CrownHalf).GetSafeNormal()).ToQuat() * FRotator(0, 75.0 * Each + 50.0 * Tip, 0).Quaternion();
				Bloom->SetRelativeRotation(Outward);
				Buds.Add({Bloom, Season, Each ? 0.72 : 0.9, 0.0, Late + 0.35 + 0.1 * Each});
				const TCHAR* const BloomMeshes[] = {TEXT("SM_Seasons_CaseBlossom"), TEXT("SM_Seasons_CaseLeaf"), TEXT("SM_Seasons_CaseMaple")};
				AddPart(5, BloomMeshes[Season], Bloom, BloomColors[Season], PetalFinish, FTransform(FVector(Season == Summer ? -5.0 : 0.0, 0, 0)));
				if (Season == Spring)
				{
					AddPart(5, TEXT("SM_Seasons_CaseHeart"), Bloom, HeartColor, PetalFinish);
				}
			}
		}
	}
	// 땅에 떨어진 꽃과 단풍
	const TTuple<FVector, int32, double> Fallen[] = {{FVector(32, 22, -58.6), Spring, 0.62}, {FVector(14, 40, -58.4), Spring, 0.5}, {FVector(-24, -20, -58.4), Autumn, 0.8}, {FVector(-46, -18, -58.2), Autumn, 0.65}, {FVector(-14, -46, -58.4), Autumn, 0.75}};
	for (const TTuple<FVector, int32, double>& Each : Fallen)
	{
		const bool bBlossom = Each.Get<1>() == Spring;
		USceneComponent* Pivot = AddRoot(Still, Each.Get<0>(), Each.Get<0>().X * 9.0);
		AddPart(5, bBlossom ? TEXT("SM_Seasons_CaseBlossom") : TEXT("SM_Seasons_CaseMaple"), Pivot, BloomColors[Each.Get<1>()], PetalFinish);
		if (bBlossom)
		{
			AddPart(5, TEXT("SM_Seasons_CaseHeart"), Pivot, HeartColor, PetalFinish);
		}
		Buds.Add({Pivot, Each.Get<1>(), Each.Get<2>(), 0.0, 0.5});
	}
}

void USeasonsCaseComponent::BuildLand()
{
	UMaterialInterface* Surface = Materials[TEXT("M_Surface")];
	Sky = AddThing(TEXT("SM_Whale_SeaDome"), Still, Materials[TEXT("M_SeasonSky")], SkyLight, {});
	Land = AddRoot(Still, FVector::ZeroVector);
	AddThing(TEXT("SM_Seasons_LandGround"), Land, Materials[TEXT("M_SeasonLand")], FLinearColor::White, {});
	AddThing(TEXT("SM_Seasons_LandStream"), Land, Surface, BedColor, FarFinish)->SetRelativeLocation(FVector(0, 0, -0.8));
	Brook = AddThing(TEXT("SM_Seasons_LandStream"), Land, Surface, FLinearColor::White, {});
	MakeWater(Brook, 22.f);

	for (int32 Index = 0; Index < UE_ARRAY_COUNT(GrovePlaces); ++Index)
	{
		const FGrove& Grove = GrovePlaces[Index];
		USceneComponent* Pivot = AddRoot(Land, Grove.Place, Index * 77.0);
		Groves.Add({Pivot, Grove.Season, Grove.Size, 0.0, 0.5 * Scatter(Index, 12.9898)});
		if (Grove.Season == Winter)
		{
			AddThing(TEXT("SM_Seasons_LandFir"), Pivot, Surface, Index % 2 ? CrownColors[Winter] : OtherCrowns[Winter], FarFinish);
			AddThing(TEXT("SM_Seasons_LandFirSnow"), Pivot, Surface, SnowColor, FarFinish);
		}
		else
		{
			AddThing(TEXT("SM_Seasons_LandTrunk"), Pivot, Surface, BarkColors[Grove.Season], FarFinish);
			AddThing(TEXT("SM_Seasons_LandCrown"), Pivot, Surface, Index % 2 ? CrownColors[Grove.Season] : OtherCrowns[Grove.Season], FarFinish);
		}
	}
	for (int32 Index = 0; Index < UE_ARRAY_COUNT(DriftPlaces); ++Index)
	{
		USceneComponent* Pivot = AddRoot(Land, DriftPlaces[Index], Index * 50.0);
		Groves.Add({Pivot, Winter, 0.9 + 0.15 * Index, 0.0, 0.1 * Index});
		AddThing(TEXT("SM_Seasons_LandDrift"), Pivot, Surface, SnowColor, FarFinish);
	}
	// 들판에 선 사슴 어미와 새끼
	for (const FVector& Place : {DoePlace, FawnPlace})
	{
		const bool bFawn = Place == FawnPlace;
		USceneComponent* Pivot = AddRoot(Land, Place, bFawn ? 65.0 : 40.0);
		Groves.Add({Pivot, Autumn, bFawn ? 0.95 : 1.55, 0.0, 0.6});
		AddThing(TEXT("SM_Seasons_CaseDeer"), Pivot, Surface, DeerColor, FarFinish, CaseScale);
		AddThing(TEXT("SM_Seasons_CaseDeerFace"), Pivot, Surface, DarkColor, GlossFinish, CaseScale);
		if (!bFawn)
		{
			AddThing(TEXT("SM_Seasons_CaseAntlers"), Pivot, Surface, BrassColor, BrassFinish, CaseScale);
		}
	}
	// 봄과 여름의 풀밭에 난 풀포기와 꽃
	for (int32 Index = 0; Index < 20; ++Index)
	{
		const bool bSpring = Index % 2 == 0;
		const double Angle = (bSpring ? -82.0 : -29.0) + (bSpring ? 48.0 : 25.0) * Scatter(Index, 78.233);
		USceneComponent* Pivot = AddRoot(Land, Around(Angle, 108.0 + 95.0 * Scatter(Index, 39.42), GroundHeight - 1.0), Index * 40.0);
		const bool bFlower = Index % 4 == 0;
		Groves.Add({Pivot, bSpring ? Spring : Summer, bFlower ? 1.5 : 1.1, 0.0, 0.6 * Scatter(Index, 5.31)});
		if (bFlower)
		{
			AddThing(TEXT("SM_Seasons_CaseBlossom"), Pivot, Surface, BloomColors[Spring], FarFinish, CaseScale)->SetRelativeLocation(FVector(0, 0, 4));
			AddThing(TEXT("SM_Seasons_CaseHeart"), Pivot, Surface, HeartColor, FarFinish, CaseScale)->SetRelativeLocation(FVector(0, 0, 4));
		}
		else
		{
			AddThing(TEXT("SM_Seasons_LandTuft"), Pivot, Surface, GroundColors[bSpring ? Spring : Summer], FarFinish);
		}
	}
	for (int32 Index = 0; Index < NumFireflies; ++Index)
	{
		Fireflies.Add(AddThing(TEXT("SM_Ball"), Land, Materials[TEXT("M_Glow")], FireflyColor, {}));
	}

	// 공방에서 큐브를 비추던 가까운 빛이 땅에 하얗게 맺히지 않게, 들판은 제 빛만 받는다.
	TArray<USceneComponent*> Scenery;
	Land->GetChildrenComponents(true, Scenery);
	for (USceneComponent* Each : Scenery)
	{
		if (UStaticMeshComponent* Mesh = Cast<UStaticMeshComponent>(Each))
		{
			Mesh->SetLightingChannels(false, true, false);
		}
	}

	// 계절마다 날리는 것. 넷에 하나는 큐브 둘레를 감싸고 돈다.
	const TCHAR* const Blown[] = {TEXT("SM_Seasons_CasePetal"), TEXT("SM_Seasons_CaseLeaf"), TEXT("SM_Seasons_CaseMaple"), TEXT("SM_Seasons_CaseFlake")};
	constexpr int32 Counts[] = {38, 20, 32, 58};
	constexpr double Sizes[] = {0.62, 0.5, 0.62, 0.6};
	for (int32 Season = 0; Season < NumSeasons; ++Season)
	{
		for (int32 Index = 0; Index < Counts[Season]; ++Index)
		{
			// 눈은 셋 중 둘이 둥근 눈송이이다.
			const bool bCircles = Index % 4 == 0 && Index < 40;
			const bool bRound = Season == Winter && Index % 3 && !bCircles;
			FDrifter& Drifter = Drifters.AddDefaulted_GetRef();
			Drifter.Season = Season;
			Drifter.bCircles = bCircles;
			Drifter.Size = bRound ? 0.022 + 0.02 * Scatter(Index, 5.31) : CaseScale * Sizes[Season] * (0.75 + 0.6 * Scatter(Index, 5.31));
			Drifter.Mesh = AddThing(bRound ? TEXT("SM_Ball") : Blown[Season], Still, Surface, bRound ? SnowColor : Index % 2 ? BloomColors[Season] : Season == Winter ? SnowColor : CrownColors[Season], FarFinish);
		}
	}

	// 가을 하늘에 걸린 해와, 카메라 쪽에서 들판을 고르게 비추는 빛
	const TTuple<FVector, FLinearColor> Places[] = {{FVector(200, 240, 470), FLinearColor(1.f, 0.9f, 0.76f)}, {FVector(330, -330, 330), FLinearColor(0.72f, 0.84f, 1.f)}, {FVector(-330, 40, 420), FLinearColor(1.f, 0.82f, 0.6f)}};
	for (const TTuple<FVector, FLinearColor>& Place : Places)
	{
		UPointLightComponent* Light = NewObject<UPointLightComponent>(GetOwner());
		Light->SetupAttachment(Still);
		Light->SetRelativeLocation(Place.Get<0>());
		Light->SetLightColor(Place.Get<1>());
		Light->SetAttenuationRadius(1600.f);
		Light->SetCastShadows(false);
		Light->SetLightingChannels(true, true, false);
		Light->SetSpecularScale(0.25f);
		Light->SetIntensity(0);
		Light->RegisterComponent();
		Lights.Add(Light);
	}
}

double USeasonsCaseComponent::GetRoomDim(double Open) const
{
	return 0.9 * Smooth(0.0, 0.5, Open);
}

double USeasonsCaseComponent::GetRoomAway(double Open) const
{
	return FMath::Clamp(Open / 0.6, 0.0, 1.0);
}

double USeasonsCaseComponent::GetSeason(int32 Season, double Delay, double Open) const
{
	if (IsExhibit())
	{
		return Grow(Open, 0.1 * Season + 0.2 * Delay, 0.5);
	}
	return Open * Smooth(0.0, 0.9, Turned - 0.25 - SeasonGap * Season - Delay);
}

void USeasonsCaseComponent::Animate(double DeltaSeconds, double Beat, double Open)
{
	Turned = Open > 0 ? Turned + DeltaSeconds : 0;

	// 큐브는 나무들 사이에서 천천히 돈다. 되돌리면 제자세로 돌아온다. 나무에 닿지 않게 거의 옆으로만 돈다.
	const FQuat Roll = IsExhibit() ? FQuat::Identity : FRotator(2.4 * FMath::Sin(Turned * 0.31), FMath::Fmod(Turned * TumbleSpeed, 360.0), 2.0 * FMath::Sin(Turned * 0.23)).Quaternion();
	Tumble = FQuat::Slerp(FQuat::Identity, GetStanding() * Roll * GetStanding().Inverse(), Smooth(0.05, 0.6, Open));
	Still->SetRelativeRotation(GetStanding().Inverse() * Tumble.Inverse() * GetStanding());

	for (int32 Season = 0; Season < Trees.Num(); ++Season)
	{
		const double Breeze = FMath::Sin(Beat * UE_DOUBLE_PI / 4.0 - Season * 0.8);
		Trees[Season]->SetRelativeRotation(FRotator(0.5 * Breeze, 0, 0.7 * Breeze));
	}
	for (const FBud& Bud : Buds)
	{
		SetSize(Bud.Pivot, Bud.Size * FMath::Lerp(Bud.Least, 1.0, GetSeason(Bud.Season, Bud.Delay, Open)));
	}
	SetFlow(Stream, Smooth(0.0, 0.7, Open));
	// 곰은 네 박에 한 번 숨을 쉬고, 사슴은 가끔 고개를 돌린다.
	const double Breath = FMath::Sin(Beat * UE_DOUBLE_PI / 2.0);
	Bear->SetRelativeScale3D(FVector(1.0 + 0.008 * Breath, 1.0 + 0.016 * Breath, 1.0 + 0.035 * Breath));
	Deer->SetRelativeRotation(FRotator(0, -32.0 + 7.0 * FMath::Sin(Beat * UE_DOUBLE_PI / 8.0), 0));

	const bool bOutside = Open > 0 && !IsExhibit();
	const double Radius = FMath::Lerp(DomeStart, DomeRadius, FMath::Pow(Smooth(0.0, 0.62, Open), 3.0));
	const double Under = bOutside ? Smooth(0.3, 0.8, Open) : 0.0;
	Sky->SetVisibility(bOutside);
	Sky->SetRelativeScale3D(FVector(Radius / 100.0));
	Land->SetVisibility(Under > 0, true);
	Land->SetRelativeLocation(FVector(0, 0, -LandRise * (1.0 - Under)));
	constexpr double Brightness[] = {11000.0, 6000.0, 5000.0};
	for (int32 Index = 0; Index < Lights.Num(); ++Index)
	{
		Lights[Index]->SetIntensity(static_cast<float>(Brightness[Index] * Under));
	}
	SetFlow(Brook, Under > 0 ? Smooth(0.6, 3.6, Turned) : 0.0);
	for (int32 Index = 0; Index < Groves.Num(); ++Index)
	{
		const FBud& Grove = Groves[Index];
		const double Grown = GetSeason(Grove.Season, Grove.Delay + 0.2, Open);
		// 땅에서 솟으며 살짝 커졌다가 제 크기로 돌아온다.
		SetSize(Grove.Pivot, Grove.Size * Grown * (1.0 + 0.12 * FMath::Sin(Grown * UE_DOUBLE_PI) + 0.008 * FMath::Sin(Beat * UE_DOUBLE_PI / 4.0 + Index)));
	}
	for (int32 Index = 0; Index < Fireflies.Num(); ++Index)
	{
		// 여름의 풀밭을 떠다니며 박자에 맞춰 깜빡인다.
		const double Slow = Turned * 0.21 + Index * 2.4;
		const double Light = FMath::Pow(0.5 + 0.5 * FMath::Sin((Beat * 0.5 + Index * 0.37) * UE_DOUBLE_TWO_PI), 2.0);
		Fireflies[Index]->SetRelativeLocation(Around(-14.0 + 15.0 * FMath::Sin(Slow * 0.7 + Index), 130.0 + 110.0 * Scatter(Index, 12.9898), -52.0 + 46.0 * Scatter(Index, 78.233) + 8.0 * FMath::Sin(Slow * 1.9)));
		SetSize(Fireflies[Index], (0.05 + 0.06 * Light) * GetSeason(Summer, 0.5, Open));
		CastChecked<UMaterialInstanceDynamic>(Fireflies[Index]->GetMaterial(0))->SetVectorParameterValue(TEXT("Color"), FireflyColor * static_cast<float>(0.4 + 3.0 * Light));
	}
	UpdateDrifters(bOutside ? Open : 0.0);
}

void USeasonsCaseComponent::UpdateDrifters(double Shown)
{
	for (int32 Index = 0; Index < Drifters.Num(); ++Index)
	{
		const FDrifter& Drifter = Drifters[Index];
		const double Share = FMath::Frac(Turned / FallSeconds * (0.8 + 0.4 * Scatter(Index, 3.17)) + Scatter(Index, 12.9898));
		FVector Place;
		double Size = Drifter.Size * Shown * GetSeason(Drifter.Season, 0.4, Shown);
		if (Drifter.bCircles)
		{
			// 앞을 지날 때는 낮게, 뒤를 지날 때는 높게 돌아 큐브를 가리지 않는다. 네 계절이 줄지어 이어진다.
			const double Turn = Turned * 0.36 + (Drifter.Season + Scatter(Index, 39.42)) * UE_DOUBLE_HALF_PI;
			const double Radius = 84.0 + 16.0 * Scatter(Index, 78.233);
			Place = FVector(Radius * FMath::Cos(Turn), Radius * FMath::Sin(Turn), -36.0 * FMath::Cos(Turn) + 14.0 * (Scatter(Index, 5.9) - 0.5) + 3.0 * FMath::Sin(Turned * 1.3 + Index));
		}
		else
		{
			// 제 계절의 하늘에서 흔들리며 내린다.
			constexpr double Lefts[] = {-78.0, -28.0, 0.0, 25.0};
			constexpr double Widths[] = {48.0, 28.0, 26.0, 52.0};
			const double Angle = Lefts[Drifter.Season] + Widths[Drifter.Season] * Scatter(Index, 39.42) + 5.0 * FMath::Sin(Turned * 0.7 + Index);
			const double Radius = 95.0 + 175.0 * Scatter(Index, 78.233);
			Place = Around(Angle, Radius, FMath::Lerp(SkyHeight, GroundHeight, Share)) + FVector(FMath::Sin(Turned * 1.1 + Index), FMath::Cos(Turned * 0.9 + Index * 2.0), 0) * 7.0;
			Size *= FMath::Clamp(FMath::Min(Share * 8.0, (1.0 - Share) * 14.0), 0.0, 1.0);
		}
		Drifter.Mesh->SetVisibility(Size > 0.0001);
		Drifter.Mesh->SetRelativeLocation(Place);
		Drifter.Mesh->SetRelativeRotation(FRotator(55.0 * FMath::Sin(Turned * 1.2 + Index), Turned * 40.0 * (Index % 2 ? 1.0 : -1.0) + Index * 57.0, 60.0 * FMath::Cos(Turned * 0.9 + Index * 1.7)));
		Drifter.Mesh->SetRelativeScale3D(FVector(FMath::Max(Size, 0.0001)));
	}
}
