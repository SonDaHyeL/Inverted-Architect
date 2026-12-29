#include "Game/HouseCaseComponent.h"

#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Game/PuzzleVisuals.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
	/** 과자 나라에 서는 것의 자리와 크기. 높이는 Tools/make_house_meshes.js가 알려 준다. */
	struct FSpot
	{
		FVector Place;
		double Size;
	};
	const FSpot LollyPlaces[] = {
		{{-150, 120, -69.5}, 1.05}, {{-215, 185, -55.1}, 1.35}, {{-250, 95, -66.3}, 1.2}, {{-300, -125, -46.3}, 1.5},
		{{-190, -190, -71.9}, 1.15}, {{-330, 20, -53.4}, 1.6}, {{-140, 195, -63.9}, 0.9}, {{-300, 250, 6}, 1.5},
		{{-120, -215, -68}, 0.95}, {{-330, 130, -39.9}, 1.5}};
	const FSpot CanePlaces[] = {
		{{-175, 75, -73.6}, 1}, {{-245, -70, -57.2}, 1.25}, {{-205, -185, -73.5}, 1.1}, {{-280, 190, -26.1}, 1.4},
		{{-90, 160, -69.2}, 0.85}, {{-60, -215, -72.5}, 0.8}, {{-330, -110, -33.2}, 1.4}};
	const FSpot DropPlaces[] = {
		{{-130, 85, -73.8}, 1}, {{-140, 72, -74.5}, 0.7}, {{-160, -60, -74.8}, 1.1}, {{-150, -72, -74.5}, 0.7},
		{{-200, 60, -72.2}, 1.3}, {{-170, 150, -65.5}, 1.1}, {{-240, 20, -63.9}, 1.4}, {{-90, -185, -68.2}, 1},
		{{-105, -196, -67}, 0.7}, {{-230, -215, -75.5}, 1.4}, {{-60, 150, -73.1}, 0.9}, {{-265, 140, -55.3}, 1.4},
		{{-180, -10, -75}, 0.9}, {{-255, -20, -56.1}, 1.2}};
	/** 땅에서 벗어나 떠 있는 솜사탕 구름 */
	const FSpot CloudPlaces[] = {{{-430, 40, 175}, 1.0}, {{-400, 330, 150}, 1.15}, {{-380, -120, 225}, 0.9}, {{-330, -400, 160}, 1.1}, {{-300, 190, 235}, 0.75}};
	const FVector CastlePlace(-430, -262, -19);
	const FVector BridgePlace(-110, -112, -68.2);
	/** 성탑의 꼭대기. 깃발을 꽂는다. */
	const FVector TowerTops[] = {{34, -38, 71}, {34, 38, 71}, {-20, -40, 85}, {-20, 40, 85}, {-6, 0, 147}};

	constexpr double CastleSize = 1.5;
	constexpr double SnowTop = -32.6;
	constexpr double DomeStart = 98.0;
	constexpr double DomeRadius = 640.0;
	constexpr double LandRise = 260.0;	// 땅이 올라오기 시작하는 깊이
	constexpr double FallSeconds = 13.0;
	constexpr int32 NumFlakes = 90;
	const FVector HingePlace(47, -40, SnowTop);
	const FVector ChimneyTop(-22, 30, 101);

	const FLinearColor SnowColor(0.94f, 0.9f, 0.88f);
	const FLinearColor BiscuitColor(0.58f, 0.27f, 0.085f);
	const FLinearColor RoofColor(0.4f, 0.17f, 0.05f);
	const FLinearColor TileColor(0.72f, 0.38f, 0.13f);
	const FLinearColor IcingColor(0.93f, 0.87f, 0.82f);
	const FLinearColor RedColor(0.78f, 0.04f, 0.07f);
	const FLinearColor DoorColor(0.16f, 0.052f, 0.02f);
	const FLinearColor GoldColor(0.95f, 0.56f, 0.1f);
	const FLinearColor BrickColor(0.62f, 0.3f, 0.11f);
	const FLinearColor SmokeColor(0.95f, 0.62f, 0.7f);
	const FLinearColor LampColor(1.f, 0.56f, 0.2f);
	const FLinearColor PinkColor(0.9f, 0.32f, 0.46f);
	const FLinearColor MintColor(0.24f, 0.68f, 0.42f);
	const FLinearColor SkyColor(0.18f, 0.52f, 0.88f);
	const FLinearColor VioletColor(0.52f, 0.32f, 0.82f);
	const FLinearColor CreamColor(0.95f, 0.84f, 0.68f);
	const FLinearColor ChocoColor(0.2f, 0.07f, 0.025f);
	const FLinearColor WaferColor(0.75f, 0.45f, 0.18f);
	const FLinearColor CastleColor(0.95f, 0.66f, 0.72f);
	const FLinearColor CandyColors[] = {RedColor, MintColor, GoldColor, PinkColor, SkyColor, VioletColor};
	const FPuzzleFinish BiscuitFinish{0.f, 0.75f, 0.03f};
	const FPuzzleFinish IcingFinish{0.f, 0.4f, 0.05f};
	const FPuzzleFinish CandyFinish{0.f, 0.14f, 0.05f};
	const FPuzzleFinish GoldFinish{0.95f, 0.26f, 0.05f};
	const FPuzzleFinish LampFinish{0.f, 0.3f, 1.2f};
	const FPuzzleFinish PuffFinish{0.f, 0.9f, 0.12f};
	const FPuzzleFinish FarFinish{0.f, 0.6f, 0.16f};	// 멀리 있는 것은 하늘빛을 받아 그늘도 밝다.
	const FPuzzleFinish FarGlossFinish{0.f, 0.2f, 0.16f};
	const FPuzzleFinish CloudFinish{0.f, 0.9f, 0.32f};

	/** 늘 같은 자리에서 나오는 0~1의 어지러운 값. */
	double Scatter(int32 Index, double Seed)
	{
		return FMath::Frac(FMath::Abs(FMath::Sin(Index * Seed) * 43758.5453));
	}
}

UHouseCaseComponent::UHouseCaseComponent()
{
	LoadMeshes({TEXT("SM_House_CaseSnow"), TEXT("SM_House_CaseWalls"), TEXT("SM_House_CaseRoof"), TEXT("SM_House_CaseTiles"), TEXT("SM_House_CaseIcing"), TEXT("SM_House_CasePanes"), 
		TEXT("SM_House_CasePosts"), TEXT("SM_House_CasePostStripes"), TEXT("SM_House_CaseDoor"), TEXT("SM_House_CaseKnob"), TEXT("SM_House_CaseChimney"), TEXT("SM_House_CaseChimneySnow"), 
		TEXT("SM_House_CaseSmoke"), TEXT("SM_House_CaseGumdrop"), TEXT("SM_House_CasePath"), TEXT("SM_House_CaseStick"), TEXT("SM_House_CaseWhirl"), TEXT("SM_House_CaseWhirlWhite")});
	for (const TCHAR* Name : {TEXT("SM_Whale_SeaDome"), TEXT("SM_Ball"), TEXT("SM_House_LandGround"), TEXT("SM_House_LandRiver"), TEXT("SM_House_LandBridge"), TEXT("SM_House_LandBridgeCream"), TEXT("SM_House_LandStick"),
		TEXT("SM_House_LandWhirl"), TEXT("SM_House_LandWhirlWhite"), TEXT("SM_House_LandCane"), TEXT("SM_House_LandCaneStripes"), TEXT("SM_House_LandGumdrop"), TEXT("SM_House_LandCloud"),
		TEXT("SM_House_LandCastle"), TEXT("SM_House_LandCastleCream"), TEXT("SM_House_LandCastleRoofs"), TEXT("SM_House_LandCastleGlow"), TEXT("SM_House_LandFlag")})
	{
		Things.Add(Name, ConstructorHelpers::FObjectFinder<UStaticMesh>(*FString::Printf(TEXT("/Game/Meshes/%s.%s"), Name, Name)).Object);
	}
	for (const TCHAR* Name : {TEXT("M_Surface"), TEXT("M_CandySky"), TEXT("M_CandyLand")})
	{
		Materials.Add(Name, ConstructorHelpers::FObjectFinder<UMaterialInterface>(*FString::Printf(TEXT("/Game/Materials/%s.%s"), Name, Name)).Object);
	}
}

UStaticMeshComponent* UHouseCaseComponent::AddThing(const TCHAR* Mesh, USceneComponent* Parent, UMaterialInterface* Material, const FLinearColor& Color, const FPuzzleFinish& Finish, double Size)
{
	UStaticMeshComponent* Made = PuzzleVisuals::AddMesh(Things[Mesh], Parent, FTransform(FQuat::Identity, FVector::ZeroVector, FVector(Size)), Material, Color, Finish);
	Made->SetCastShadow(false);
	return Made;
}

void UHouseCaseComponent::Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance)
{
	SetStanding(FVector(PuzzleDirToVector(Faces[TEXT("HeartCookie")])), FVector(PuzzleDirToVector(Faces[TEXT("Star")])));
	const FVector Up = FVector::UpVector;

	AddBody(0, TEXT("SM_House_CaseSnow"), -Up, SnowColor, IcingFinish);
	AddBody(1, TEXT("SM_House_CaseWalls"), -FVector::ForwardVector, BiscuitColor, BiscuitFinish);
	AddBody(1, TEXT("SM_House_CasePosts"), -Up, SnowColor, CandyFinish);
	AddBody(1, TEXT("SM_House_CasePostStripes"), -Up, RedColor, CandyFinish);
	AddBody(2, TEXT("SM_House_CaseRoof"), Up, RoofColor, BiscuitFinish);
	AddBody(2, TEXT("SM_House_CaseTiles"), Up, TileColor, BiscuitFinish);
	AddBody(3, TEXT("SM_House_CaseIcing"), Up, IcingColor, IcingFinish);
	AddBody(3, TEXT("SM_House_CasePanes"), Up, LampColor, LampFinish);
	AddBody(4, TEXT("SM_House_CaseChimney"), Up, BrickColor, BiscuitFinish);
	AddBody(4, TEXT("SM_House_CaseChimneySnow"), Up, SnowColor, IcingFinish);
	Door = AddPivot(HingePlace);
	AddPart(4, TEXT("SM_House_CaseDoor"), Door, DoorColor, CandyFinish);
	AddPart(4, TEXT("SM_House_CaseKnob"), Door, GoldColor, GoldFinish);
	BuildGarden();
	for (int32 Index = 0; Index < 4; ++Index)
	{
		Smoke.Add(AddPivot(ChimneyTop));
		AddPart(5, TEXT("SM_House_CaseSmoke"), Smoke.Last(), SmokeColor, PuffFinish)->SetCastShadow(false);
	}
	for (const FVector& Place : {FVector(18, 0, 66), FVector(38, 0, 34)})
	{
		Lamps.Add(PuzzleVisuals::AddLight(this, GetStanding().RotateVector(Place), LampColor, 150.f));
	}
	BuildLand();
	Animate(0, 0, 0);
}

void UHouseCaseComponent::BuildGarden()
{
	AddBody(5, TEXT("SM_House_CasePath"), -FVector::UpVector, TileColor, BiscuitFinish);
	const TTuple<FVector2D, double> Drops[] = {{FVector2D(60, 34), 1.0}, {FVector2D(66, 52), 0.75}, {FVector2D(58, -56), 0.9}, {FVector2D(20, 66), 0.85}, {FVector2D(-8, 72), 0.65}, {FVector2D(24, -66), 0.8}, {FVector2D(96, 34), 0.7}, {FVector2D(90, -36), 0.8}};
	for (int32 Index = 0; Index < UE_ARRAY_COUNT(Drops); ++Index)
	{
		USceneComponent* Pivot = AddPivot(FVector(Drops[Index].Get<0>(), SnowTop - 0.6));
		SetSize(Pivot, Drops[Index].Get<1>());
		AddPart(5, TEXT("SM_House_CaseGumdrop"), Pivot, CandyColors[Index % UE_ARRAY_COUNT(CandyColors)], CandyFinish);
	}
	const TTuple<FVector2D, double, FLinearColor> Lollies[] = {{FVector2D(78, 60), 1.0, PinkColor}, {FVector2D(76, -62), 0.85, SkyColor}, {FVector2D(-4, 90), 1.15, MintColor}, {FVector2D(6, -88), 1.05, VioletColor}};
	for (const auto& [Place, Size, Color] : Lollies)
	{
		USceneComponent* Pivot = AddPivot(FVector(Place, SnowTop));
		SetSize(Pivot, Size);
		AddPart(5, TEXT("SM_House_CaseStick"), Pivot, SnowColor, CandyFinish);
		Whirls.Add(AddPivot(FVector(0, 0, 40), FRotator::ZeroRotator, Pivot));
		AddPart(5, TEXT("SM_House_CaseWhirl"), Whirls.Last(), Color, CandyFinish);
		AddPart(5, TEXT("SM_House_CaseWhirlWhite"), Whirls.Last(), SnowColor, CandyFinish);
	}
}

void UHouseCaseComponent::BuildLand()
{
	UMaterialInterface* Surface = Materials[TEXT("M_Surface")];
	USceneComponent* Room = AddPivot(FVector::ZeroVector);
	Sky = AddThing(TEXT("SM_Whale_SeaDome"), Room, Materials[TEXT("M_CandySky")], FLinearColor(0.5f, 0.5f, 0.5f), {});
	Land = AddPivot(FVector::ZeroVector);
	AddThing(TEXT("SM_House_LandGround"), Land, Materials[TEXT("M_CandyLand")], FLinearColor::White, {});
	AddThing(TEXT("SM_House_LandRiver"), Land, Surface, ChocoColor, {0.f, 0.1f, 0.1f});

	const auto Plant = [this](const FVector& Place, double Yaw, double Size, double Sway)
	{
		// 가까운 것부터 차례로 솟는다.
		Sprouts.Add({AddPivot(Place, FRotator(0, Yaw, 0), Land), Size, FMath::Max(Place.Size2D() - 90.0, 0.0) / 190.0, Sway});
		return Sprouts.Last().Pivot;
	};
	USceneComponent* Bridge = Plant(BridgePlace, 0, 1.0, 0);
	AddThing(TEXT("SM_House_LandBridge"), Bridge, Surface, WaferColor, FarFinish);
	AddThing(TEXT("SM_House_LandBridgeCream"), Bridge, Surface, PinkColor, FarFinish);
	for (int32 Index = 0; Index < UE_ARRAY_COUNT(LollyPlaces); ++Index)
	{
		USceneComponent* Pivot = Plant(LollyPlaces[Index].Place, FMath::RadiansToDegrees(FMath::Atan2(-LollyPlaces[Index].Place.Y, 300.0 - LollyPlaces[Index].Place.X)), LollyPlaces[Index].Size, 2.5);
		AddThing(TEXT("SM_House_LandStick"), Pivot, Surface, SnowColor, FarFinish);
		AddThing(TEXT("SM_House_LandWhirl"), Pivot, Surface, CandyColors[(Index * 5 + 3) % UE_ARRAY_COUNT(CandyColors)], FarGlossFinish);
		AddThing(TEXT("SM_House_LandWhirlWhite"), Pivot, Surface, SnowColor, FarGlossFinish);
	}
	for (int32 Index = 0; Index < UE_ARRAY_COUNT(CanePlaces); ++Index)
	{
		USceneComponent* Pivot = Plant(CanePlaces[Index].Place, Index % 2 ? 170.0 : 15.0, CanePlaces[Index].Size, 1.5);
		AddThing(TEXT("SM_House_LandCane"), Pivot, Surface, SnowColor, FarGlossFinish);
		AddThing(TEXT("SM_House_LandCaneStripes"), Pivot, Surface, Index % 3 == 1 ? MintColor : RedColor, FarGlossFinish);
	}
	for (int32 Index = 0; Index < UE_ARRAY_COUNT(DropPlaces); ++Index)
	{
		AddThing(TEXT("SM_House_LandGumdrop"), Plant(DropPlaces[Index].Place, 0, DropPlaces[Index].Size, 0), Surface, CandyColors[(Index * 5 + 1) % UE_ARRAY_COUNT(CandyColors)], FarGlossFinish);
	}
	// 언덕 위의 케이크 성. 정면이 큐브 쪽을 본다.
	USceneComponent* Castle = Plant(CastlePlace, 28, CastleSize, 0);
	AddThing(TEXT("SM_House_LandCastle"), Castle, Surface, CastleColor, FarFinish);
	AddThing(TEXT("SM_House_LandCastleCream"), Castle, Surface, SnowColor, FarFinish);
	AddThing(TEXT("SM_House_LandCastleRoofs"), Castle, Surface, VioletColor, FarFinish);
	AddThing(TEXT("SM_House_LandCastleGlow"), Castle, Surface, LampColor, LampFinish);
	for (const FVector& Top : TowerTops)
	{
		Flags.Add(AddPivot(Top, FRotator::ZeroRotator, Castle));
		AddThing(TEXT("SM_House_LandFlag"), Flags.Last(), Surface, RedColor, FarFinish);
	}
	for (int32 Index = 0; Index < UE_ARRAY_COUNT(CloudPlaces); ++Index)
	{
		const FVector& Place = CloudPlaces[Index].Place;
		Clouds.Add({AddPivot(Place, FRotator(0, FMath::RadiansToDegrees(FMath::Atan2(-Place.Y, -Place.X)), 0), Land), CloudPlaces[Index].Size, 0.4 + 0.25 * Index, 0});
		AddThing(TEXT("SM_House_LandCloud"), Clouds.Last().Pivot, Surface, Index % 2 ? FLinearColor(0.95f, 0.72f, 0.82f) : FLinearColor(0.96f, 0.88f, 0.92f), CloudFinish);
	}

	// 공방에서 큐브를 비추던 가까운 빛이 땅에 하얗게 맺히지 않게, 과자 나라는 제 빛만 받는다.
	TArray<USceneComponent*> Scenery;
	Land->GetChildrenComponents(true, Scenery);
	for (USceneComponent* Each : Scenery)
	{
		if (UStaticMeshComponent* Mesh = Cast<UStaticMeshComponent>(Each))
		{
			Mesh->SetLightingChannels(false, true, false);
		}
	}
	for (int32 Index = 0; Index < NumFlakes; ++Index)
	{
		const bool bSugar = Index % 3 != 0;
		Flakes.Add({AddThing(TEXT("SM_Ball"), Room, Surface, bSugar ? SnowColor : CandyColors[Index / 3 % UE_ARRAY_COUNT(CandyColors)], FarFinish), (bSugar ? 0.014 : 0.02) * (0.7 + 0.7 * Scatter(Index, 5.31))});
	}

	// 낮게 뜬 해와, 카메라 쪽에서 땅을 고르게 비추는 빛
	const TTuple<FVector, FLinearColor> Places[] = {{FVector(220, 260, 450), FLinearColor(1.f, 0.87f, 0.76f)}, {FVector(330, -330, 330), FLinearColor(0.86f, 0.82f, 1.f)}, {FVector(-330, 40, 420), FLinearColor(1.f, 0.74f, 0.66f)}};
	for (const TTuple<FVector, FLinearColor>& Place : Places)
	{
		UPointLightComponent* Light = PuzzleVisuals::AddLight(Room, Place.Get<0>(), Place.Get<1>(), 1600.f);
		Light->SetLightingChannels(true, true, false);
		Light->SetSpecularScale(0.25f);
		Lights.Add(Light);
	}
}

double UHouseCaseComponent::GetRoomDim(double Open) const
{
	return 0.85 * Grow(Open, 0.0, 0.5);
}

double UHouseCaseComponent::GetRoomAway(double Open) const
{
	return FMath::Clamp(Open / 0.6, 0.0, 1.0);
}

void UHouseCaseComponent::Animate(double DeltaSeconds, double Beat, double Open)
{
	Turned = Open > 0 ? Turned + DeltaSeconds : 0;
	const double Move = Grow(Open, 0.1, 0.9);
	const double Flow = FlowBeats(Beat, Move);
	// 문이 활짝 열리고 집 안의 불이 켜진다.
	Door->SetRelativeRotation(FRotator(0, FMath::Lerp(-62.0, -112.0, Grow(Open, 0.0, 0.6)) + 2.0 * Move * FMath::Sin(Beat * UE_DOUBLE_PI / 2.0), 0));
	const double Lit = Grow(Open, 0.2, 0.5);
	for (int32 Index = 0; Index < Lamps.Num(); ++Index)
	{
		Lamps[Index]->SetIntensity(static_cast<float>(170.0 * Lit * (1.0 + 0.05 * FMath::Sin(Beat * 5.1 + Index))));
	}
	// 굴뚝에서 솜사탕이 뭉게뭉게 피어오른다.
	for (int32 Index = 0; Index < Smoke.Num(); ++Index)
	{
		const double Share = FMath::Frac(Flow / 12.0 + static_cast<double>(Index) / Smoke.Num());
		Smoke[Index]->SetRelativeLocationAndRotation(ChimneyTop + FVector(-6.0 * Share, 9.0 * FMath::Sin(Share * 4.0 + 0.4) + 10.0 * Share, 52.0 * Share), FRotator(0, 90.0 * Index + 60.0 * Share, 0));
		SetSize(Smoke[Index], (0.55 + 0.75 * Share) * FMath::Clamp(FMath::Min(Share * 7.0, (1.0 - Share) * 3.5), 0.0, 1.0));
	}
	for (int32 Index = 0; Index < Whirls.Num(); ++Index)
	{
		Whirls[Index]->SetRelativeRotation(FRotator(0, 0, (Index % 2 ? -24.0 : 24.0) * Flow));
	}

	const bool bOutside = Open > 0 && !IsExhibit();
	const double Radius = FMath::Lerp(DomeStart, DomeRadius, FMath::Pow(FMath::SmoothStep(0.0, 0.62, Open), 3.0));
	const double Under = bOutside ? FMath::SmoothStep(0.46, 0.9, Open) : 0.0;	// 하늘이 카메라를 삼킨 다음에 땅이 솟는다.
	SetSky(*Sky, bOutside ? Radius : 0.0);
	SetScenery(*Land, Under > 0);
	Land->SetRelativeLocation(FVector(0, 0, -LandRise * (1.0 - Under)));
	constexpr double Brightness[] = {5600.0, 2800.0, 2600.0};
	for (int32 Index = 0; Index < Lights.Num(); ++Index)
	{
		Lights[Index]->SetIntensity(static_cast<float>(Brightness[Index] * Under));
	}
	if (Under > 0)
	{
		for (int32 Index = 0; Index < Sprouts.Num(); ++Index)
		{
			// 땅에서 솟으며 살짝 커졌다가 제 크기로 돌아온다.
			const FSprout& Sprout = Sprouts[Index];
			const double Grown = Open * FMath::SmoothStep(0.0, 0.8, Turned - 0.9 - Sprout.Late);
			SetSize(Sprout.Pivot, Sprout.Size * Grown * (1.0 + 0.16 * FMath::Sin(Grown * UE_DOUBLE_PI)));
			if (Sprout.Sway > 0)
			{
				Sprout.Pivot->SetRelativeRotation(FRotator(0, Sprout.Pivot->GetRelativeRotation().Yaw, Sprout.Sway * FMath::Sin(Beat * UE_DOUBLE_PI / 2.0 + Index)));
			}
		}
		for (int32 Index = 0; Index < Clouds.Num(); ++Index)
		{
			SetSize(Clouds[Index].Pivot, Clouds[Index].Size * Open * FMath::SmoothStep(0.0, 1.2, Turned - 0.8 - Clouds[Index].Late));
			Clouds[Index].Pivot->SetRelativeLocation(CloudPlaces[Index].Place + FVector(0, 14.0 * FMath::Sin(Turned * 0.11 + Index * 1.9), 4.0 * FMath::Sin(Turned * 0.37 + Index)));
		}
		for (int32 Index = 0; Index < Flags.Num(); ++Index)
		{
			Flags[Index]->SetRelativeRotation(FRotator(0, 20.0 * FMath::Sin(Beat * UE_DOUBLE_PI / 2.0 + Index), 0));
		}
	}
	UpdateFlakes(bOutside ? Open : 0.0);
}

void UHouseCaseComponent::UpdateFlakes(double Shown)
{
	for (int32 Index = 0; Index < Flakes.Num(); ++Index)
	{
		const FFlake& Flake = Flakes[Index];
		const double Share = FMath::Frac(Turned / FallSeconds * (0.8 + 0.4 * Scatter(Index, 3.17)) + Scatter(Index, 12.9898));
		const double Angle = UE_DOUBLE_PI + (Scatter(Index, 39.42) - 0.5) * 2.6;
		const double Radius = 80.0 + 190.0 * Scatter(Index, 78.233);
		const double Size = Flake.Size * Shown * FMath::SmoothStep(1.0, 3.0, Turned) * FMath::Clamp(FMath::Min(Share * 8.0, (1.0 - Share) * 14.0), 0.0, 1.0);
		Flake.Mesh->SetVisibility(Size > 0.0001);
		Flake.Mesh->SetRelativeLocation(FVector(Radius * FMath::Cos(Angle), Radius * FMath::Sin(Angle), FMath::Lerp(170.0, -50.0, Share)) + FVector(FMath::Sin(Turned * 1.1 + Index), FMath::Cos(Turned * 0.9 + Index * 2.0), 0) * 6.0);
		Flake.Mesh->SetRelativeScale3D(FVector(FMath::Max(Size, 0.0001)));
	}
}
