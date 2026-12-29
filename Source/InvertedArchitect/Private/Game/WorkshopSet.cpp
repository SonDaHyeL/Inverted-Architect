#include "Game/WorkshopSet.h"

#include "Components/PointLightComponent.h"
#include "Components/SkyLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/TextureCube.h"
#include "Camera/PlayerCameraManager.h"
#include "Game/PuzzleVisuals.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
	constexpr float FloorHeight = -300.f;
	constexpr float WallHeight = 700.f;
	// 창 구멍. make_room_meshes.js의 W, LOW, TOP보다 조금 크다.
	constexpr double WindowHalf = 128.0;
	constexpr double WindowLow = -108.0;
	constexpr double WindowTop = 170.0;
	constexpr float SkyIntensity = 0.25f;
	const FVector TableSize(440, 440, 130);
	constexpr float LampIntensity = 3500.f;
	constexpr float BulbGlow = 12.f;
	constexpr double TableDrop = 420.0;
}

AWorkshopSet::AWorkshopSet()
{
	PrimaryActorTick.bCanEverTick = true;
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeFinder(TEXT("/Engine/BasicShapes/Cube.Cube"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> BallFinder(TEXT("/Game/Meshes/SM_Ball.SM_Ball"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> BottleFinder(TEXT("/Game/Meshes/SM_Bottle.SM_Bottle"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> LampFinder(TEXT("/Game/Meshes/SM_Lamp.SM_Lamp"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> TableFinder(TEXT("/Game/Meshes/SM_Table.SM_Table"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> SurfaceFinder(TEXT("/Game/Materials/M_Surface.M_Surface"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> WoodFinder(TEXT("/Game/Materials/M_Wood.M_Wood"));
	static ConstructorHelpers::FObjectFinder<UTextureCube> SkyFinder(TEXT("/Engine/EngineResources/GrayLightTextureCube.GrayLightTextureCube"));
	CubeMesh = CubeFinder.Object;
	BallMesh = BallFinder.Object;
	BottleMesh = BottleFinder.Object;
	LampMesh = LampFinder.Object;
	TableMesh = TableFinder.Object;
	SurfaceMaterial = SurfaceFinder.Object;
	WoodMaterial = WoodFinder.Object;

	// 금속이 새까매지지 않을 만큼만 사방에서 비춘다.
	Sky = CreateDefaultSubobject<USkyLightComponent>(TEXT("Sky"));
	Sky->SetupAttachment(RootComponent);
	Sky->SetMobility(EComponentMobility::Movable);
	Sky->SourceType = SLS_SpecifiedCubemap;
	Sky->Cubemap = SkyFinder.Object;
	Sky->SetIntensity(SkyIntensity);
}

void AWorkshopSet::BeginPlay()
{
	Super::BeginPlay();

	Table = PuzzleVisuals::AddMesh(TableMesh, RootComponent, PuzzleVisuals::Place(FVector(0, 0, TableTop - 0.06 * TableSize.Z), TableSize), MakeWood(FVector::YAxisVector, FVector::XAxisVector, 44, 1.3f));
	Table->SetCastShadow(false);
	Floor = PuzzleVisuals::AddMesh(CubeMesh, RootComponent, PuzzleVisuals::Place(FVector(0, 0, FloorHeight - 5), FVector(WallDistance * 2, WallDistance * 2, 10)), MakeWood(FVector::XAxisVector, FVector::YAxisVector, 30, 0.6f));
	for (int32 Side = 0; Side < 4; ++Side)
	{
		BuildWall(Side);
	}
}

void AWorkshopSet::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	const APlayerCameraManager* Camera = UGameplayStatics::GetPlayerCameraManager(this, 0);
	if (Camera && Table)
	{
		// 높이가 같을 때는 옆모서리만 보이므로 이때 바꾸면 티가 나지 않는다.
		Table->SetVisibility(Camera->GetCameraLocation().Z > GetActorLocation().Z + TableTop);
	}
	if (IsHidden() || bSwallowed)
	{
		return;
	}
	for (int32 Index = 0; Index < Gears.Num(); ++Index)
	{
		Gears[Index]->AddLocalRotation(FRotator(0, 0, GearSpeeds[Index] * DeltaSeconds));
	}
}

void AWorkshopSet::SetDim(double NewDim)
{
	if (Dim == NewDim)
	{
		return;
	}
	Dim = NewDim;
	const float Left = static_cast<float>(1.0 - Dim);
	Sky->SetIntensity(SkyIntensity * Left);
	for (int32 Index = 0; Index < Lights.Num(); ++Index)
	{
		Lights[Index]->SetIntensity(LightPowers[Index] * Left);
	}
	for (int32 Index = 0; Index < Glows.Num(); ++Index)
	{
		CastChecked<UMaterialInstanceDynamic>(Glows[Index]->GetMaterial(0))->SetScalarParameterValue(TEXT("Glow"), GlowPowers[Index] * Left);
	}
}

void AWorkshopSet::SetAway(double NewAway)
{
	if (Away == NewAway)
	{
		return;
	}
	Away = NewAway;
	SetActorHiddenInGame(Away >= 1.0);
	PlaceGround();
}

void AWorkshopSet::PushDown(double NewSkyBottom)
{
	if (SkyBottom != NewSkyBottom)
	{
		SkyBottom = NewSkyBottom;
		PlaceGround();
	}
}

void AWorkshopSet::PlaceGround()
{
	Table->SetRelativeLocation(FVector(0, 0, FMath::Min(TableTop - TableDrop * Away * Away, SkyBottom) - 0.06 * TableSize.Z));
	Floor->SetRelativeLocation(FVector(0, 0, FMath::Min(static_cast<double>(FloorHeight), SkyBottom) - 5.0));
}

void AWorkshopSet::SetSwallowed(bool bNewSwallowed)
{
	if (bSwallowed == bNewSwallowed)
	{
		return;
	}
	bSwallowed = bNewSwallowed;
	TInlineComponentArray<UStaticMeshComponent*> Meshes(this);
	for (UStaticMeshComponent* Mesh : Meshes)
	{
		Mesh->SetHiddenInGame(bSwallowed);
	}
}

UStaticMesh* AWorkshopSet::LoadRoomMesh(const TCHAR* Name) const
{
	return LoadObject<UStaticMesh>(nullptr, *FString::Printf(TEXT("/Game/Meshes/%s"), Name));	// 모델 폴더는 배포판에 통째로 들어간다.
}

void AWorkshopSet::BuildWall(int32 Side)
{
	USceneComponent* Wall = PuzzleVisuals::AddPivot(RootComponent, FTransform(FRotator(0, 90 * Side, 0)));

	// 벽 기준으로 +X가 바깥, Y가 벽을 따라가는 방향이다.
	const FVector Along = Wall->GetComponentQuat().RotateVector(FVector::YAxisVector).GetAbs();
	UMaterialInterface* Planks = MakeWood(Along, FVector::UpVector, 40, 0.8f);
	const auto AddPlanks = [&](double From, double To, double Low, double High)
	{
		PuzzleVisuals::AddMesh(CubeMesh, Wall, PuzzleVisuals::Place(FVector(WallDistance, (From + To) * 0.5, (Low + High) * 0.5), FVector(10, To - From, High - Low)), Planks);
	};
	const double WallTop = FloorHeight + WallHeight;
	if (Side == 1)
	{
		// 창 자리를 비워서 벽 너머의 마을이 보이게 한다. 창틀이 이음매를 덮는다.
		AddPlanks(-WallDistance, -WindowHalf, FloorHeight, WallTop);
		AddPlanks(WindowHalf, WallDistance, FloorHeight, WallTop);
		AddPlanks(-WindowHalf, WindowHalf, FloorHeight, WindowLow);
		AddPlanks(-WindowHalf, WindowHalf, WindowTop, WallTop);
	}
	else
	{
		AddPlanks(-WallDistance, WallDistance, FloorHeight, WallTop);
	}

	const FPuzzleFinish Matte{0.f, 0.7f, 0.f};
	const FPuzzleFinish Iron{0.8f, 0.5f, 0.f};
	const FPuzzleFinish Steel{1.f, 0.32f, 0.f};
	const FLinearColor Brass = PuzzleVisuals::RoomBrass;
	const FPuzzleFinish BrassFinish = PuzzleVisuals::RoomBrassFinish;
	const FLinearColor Black(0.035f, 0.033f, 0.036f);
	const FLinearColor Handle(0.32f, 0.13f, 0.04f);
	const FTransform OnWall(FVector(WallDistance, 0, 0));
	const auto Add = [&](const TCHAR* Name, const FLinearColor& Color, const FPuzzleFinish& Finish)
	{
		UStaticMeshComponent* Mesh = PuzzleVisuals::AddMesh(LoadRoomMesh(Name), Wall, OnWall, SurfaceMaterial, Color, Finish);
		if (Finish.Glow > 0)
		{
			AddGlow(Mesh, Finish.Glow);
		}
	};
	const auto AddWood = [&](const TCHAR* Name, float Brightness, bool bUpright = false)
	{
		PuzzleVisuals::AddMesh(LoadRoomMesh(Name), Wall, OnWall, bUpright ? MakeWood(Along, FVector::UpVector, 26, Brightness) : MakeWood(FVector::UpVector, Along, 34, Brightness));
	};
	const auto AddShelves = [&](double From, double To, std::initializer_list<double> Heights, int32 CubeRow)
	{
		int32 Row = 0;
		for (const double Height : Heights)
		{
			// 맨 위 칸은 들보 바로 아래라 낮은 것만 놓는다.
			const bool bTop = Height > 150.0;
			AddShelf(Wall, From, To, Height, bTop ? 30.0 : 70.0, !bTop && Row % 2 == CubeRow % 2 ? TOptional<double>((From + To) * 0.5 + (Row % 2 ? 24.0 : -24.0)) : TOptional<double>());
			++Row;
		}
	};
	AddWood(TEXT("SM_Room_Beams"), 1.3f);
	Add(TEXT("SM_Room_Pipes"), Brass * 0.8f, BrassFinish);

	switch (Side)
	{
	case 0:
		// 작업대와 공구판
		AddWood(TEXT("SM_Room_BenchWood"), 2.f);
		AddWood(TEXT("SM_Room_BenchFronts"), 1.4f);
		Add(TEXT("SM_Room_BenchBrass"), Brass, BrassFinish);
		Add(TEXT("SM_Room_BenchIron"), FLinearColor(0.08f, 0.09f, 0.1f), Iron);
		AddWood(TEXT("SM_Room_Board"), 1.7f);
		Add(TEXT("SM_Room_ToolWood"), Handle, Matte);
		Add(TEXT("SM_Room_ToolSteel"), FLinearColor(0.4f, 0.4f, 0.43f), Steel);
		Add(TEXT("SM_Room_ToolRed"), FLinearColor(0.45f, 0.04f, 0.025f), {0.f, 0.4f, 0.f});
		Add(TEXT("SM_Room_ToolBrass"), Brass, BrassFinish);
		Add(TEXT("SM_Room_Toolbox"), FLinearColor(0.32f, 0.035f, 0.02f), {0.2f, 0.4f, 0.f});
		Shelves.Add({Wall, -210, 90, -150, 45, 46, -30.0, 18.0});
		AddShelves(-320, 320, {160.0}, 0);
		AddShelves(350, 565, {-170.0, -60.0, 50.0, 160.0}, 1);
		AddShelves(-565, -350, {-170.0, -60.0, 50.0, 160.0}, 2);
		AddLamp(Wall, -270);
		AddLamp(Wall, 270);
		break;
	case 1:
		// 밤 창문과 서랍장
		AddWood(TEXT("SM_Room_WindowFrame"), 2.f);
		Add(TEXT("SM_Room_WindowSky"), FLinearColor(0.012f, 0.026f, 0.078f), {0.f, 1.f, 0.7f});
		Add(TEXT("SM_Room_WindowStars"), FLinearColor(0.75f, 0.8f, 0.9f), {0.f, 1.f, 1.2f});
		Add(TEXT("SM_Room_WindowMoon"), FLinearColor(0.75f, 0.76f, 0.7f), {0.f, 1.f, 0.9f});
		Add(TEXT("SM_Room_WindowCraters"), FLinearColor(0.55f, 0.57f, 0.56f), {0.f, 1.f, 0.8f});
		Add(TEXT("SM_Room_WindowFarHills"), FLinearColor(0.03f, 0.05f, 0.11f), {0.f, 1.f, 0.35f});
		Add(TEXT("SM_Room_WindowHills"), FLinearColor(0.025f, 0.05f, 0.075f), {0.f, 1.f, 0.2f});
		Add(TEXT("SM_Room_WindowTown"), FLinearColor(0.24f, 0.2f, 0.19f), Matte);
		Add(TEXT("SM_Room_WindowRoofs"), FLinearColor(0.16f, 0.075f, 0.085f), Matte);
		Add(TEXT("SM_Room_WindowFrames"), FLinearColor(0.12f, 0.07f, 0.045f), Matte);
		Add(TEXT("SM_Room_WindowTrees"), FLinearColor(0.035f, 0.085f, 0.06f), Matte);
		Add(TEXT("SM_Room_WindowLights"), FLinearColor(1.f, 0.5f, 0.15f), {0.f, 0.9f, 1.4f});
		// 달이 왼쪽 앞에서 비춰서 지붕마다 밝은 쪽과 어두운 쪽이 생긴다. 그림자가 없어 벽을 지나오므로, 탁자까지는 닿지 않는 거리로 둔다.
		AddGlowLight(Wall, FVector(WallDistance + 110, -230, 210), FLinearColor(0.5f, 0.65f, 1.f), 620.f, 9000.f);
		AddWood(TEXT("SM_Room_Cabinet"), 1.6f);
		AddWood(TEXT("SM_Room_CabinetFronts"), 1.9f);
		Add(TEXT("SM_Room_CabinetBrass"), Brass, BrassFinish);
		Add(TEXT("SM_Room_CabinetLabels"), FLinearColor(0.42f, 0.34f, 0.2f), Matte);
		Shelves.Add({Wall, -540, -150, -126, 42, 40, -410.0, 14.0});
		Shelves.Add({Wall, 150, 540, -126, 42, 40, 300.0, 14.0});
		AddShelves(165, 565, {-60.0, 50.0, 160.0}, 1);
		AddShelves(-565, -165, {-60.0, 50.0, 160.0}, 0);
		AddLamp(Wall, -270);
		AddLamp(Wall, 270);
		AddGlowLight(Wall, FVector(WallDistance - 70, 0, 40), FLinearColor(0.35f, 0.55f, 1.f), 340.f, 1300.f);	// 달빛
		break;
	case 2:
		// 설계도 게시판과 부품 선반
		Add(TEXT("SM_Room_Cork"), FLinearColor(0.22f, 0.115f, 0.045f), {0.f, 0.9f, 0.f});
		AddWood(TEXT("SM_Room_CorkFrame"), 2.f);
		Add(TEXT("SM_Room_Blueprints"), FLinearColor(0.02f, 0.085f, 0.24f), Matte);
		Add(TEXT("SM_Room_BlueprintLines"), FLinearColor(0.6f, 0.72f, 0.85f), Matte);
		Add(TEXT("SM_Room_Notes"), FLinearColor(0.5f, 0.4f, 0.24f), Matte);
		Add(TEXT("SM_Room_NoteLines"), FLinearColor(0.1f, 0.05f, 0.03f), Matte);
		Add(TEXT("SM_Room_Pins"), FLinearColor(0.6f, 0.05f, 0.03f), {0.f, 0.3f, 0.f});
		AddWood(TEXT("SM_Room_Console"), 1.8f);
		Add(TEXT("SM_Room_Rolls"), FLinearColor(0.48f, 0.38f, 0.22f), Matte);
		Add(TEXT("SM_Room_Bin"), Handle * 0.7f, Matte);
		Add(TEXT("SM_Room_BinHoops"), Brass, BrassFinish);
		Shelves.Add({Wall, -400, -60, -126, 42, 48, -230.0, 15.0});
		AddShelves(30, 565, {-170.0, -60.0, 50.0, 160.0}, 1);
		AddLamp(Wall, -285);
		AddLamp(Wall, 285);
		break;
	default:
		// 난로와 벽시계
		Add(TEXT("SM_Room_Bricks"), FLinearColor(0.17f, 0.05f, 0.028f), {0.f, 0.85f, 0.f});
		Add(TEXT("SM_Room_StoveIron"), Black, Iron);
		Add(TEXT("SM_Room_StoveFire"), FLinearColor(1.f, 0.22f, 0.03f), {0.f, 0.9f, 5.f});
		Add(TEXT("SM_Room_StoveBrass"), Brass, BrassFinish);
		Add(TEXT("SM_Room_Kettle"), FLinearColor(0.6f, 0.2f, 0.08f), {1.f, 0.28f, 0.f});
		Add(TEXT("SM_Room_ClockRim"), Brass, BrassFinish);
		Add(TEXT("SM_Room_ClockFace"), FLinearColor(0.5f, 0.42f, 0.28f), Matte);
		Add(TEXT("SM_Room_ClockMarks"), FLinearColor(0.02f, 0.015f, 0.012f), Matte);
		AddGear(Wall, 24, 118, 70, 1);
		AddGear(Wall, 66, 76.6, 56, -1);
		AddGear(Wall, 42, 36.6, 44, 1);
		AddShelves(-255, 115, {-170.0, -60.0}, 1);
		AddShelves(145, 565, {-170.0, -60.0, 50.0, 160.0}, 2);
		AddLamp(Wall, -215);
		AddLamp(Wall, 285);
		AddGlowLight(Wall, FVector(WallDistance - 125, -400, -195), FLinearColor(1.f, 0.3f, 0.06f), 330.f, 2600.f);	// 난롯불
		break;
	}
}

void AWorkshopSet::AddShelf(USceneComponent* Wall, double From, double To, double Height, double Room, const TOptional<double>& CubeAt)
{
	const FVector Along = Wall->GetComponentQuat().RotateVector(FVector::YAxisVector).GetAbs();
	PuzzleVisuals::AddMesh(CubeMesh, Wall, PuzzleVisuals::Place(FVector(WallDistance - 35, (From + To) * 0.5, Height), FVector(60, To - From, 5)), MakeWood(FVector::UpVector, Along, 500, 1.6f));
	const int32 NumGaps = FMath::Max(FMath::RoundToInt32((To - From) / 210.0), 1);
	for (int32 Index = 0; Index <= NumGaps; ++Index)
	{
		PuzzleVisuals::AddMesh(LoadRoomMesh(TEXT("SM_Room_Bracket")), Wall, FTransform(FVector(WallDistance, FMath::Lerp(From + 18.0, To - 18.0, static_cast<double>(Index) / NumGaps), Height - 2.5)), SurfaceMaterial, PuzzleVisuals::RoomBrass, PuzzleVisuals::RoomBrassFinish)->SetCastShadow(false);
	}
	Shelves.Add({Wall, From, To, Height + 2.5, 35, Room, CubeAt, 15.0});
}

void AWorkshopSet::AddGear(USceneComponent* Wall, double Along, double Height, double Width, double Way)
{
	Gears.Add(PuzzleVisuals::AddMesh(LoadRoomMesh(TEXT("SM_Room_Gear")), Wall, PuzzleVisuals::Place(FVector(WallDistance - 14, Along, Height), FVector(Width)), SurfaceMaterial, PuzzleVisuals::RoomBrass, PuzzleVisuals::RoomBrassFinish));
	GearSpeeds.Add(Way * 420.0 / Width);	// 맞물린 톱니는 작을수록 빨리 돈다.
}

void AWorkshopSet::AddLamp(USceneComponent* Wall, float Along)
{
	const FVector Bulb(WallDistance - 80, Along, -15);
	const FLinearColor Warm(1.f, 0.55f, 0.2f);
	PuzzleVisuals::AddMesh(LampMesh, Wall, PuzzleVisuals::Place(Bulb + FVector(0, 0, 14), FVector(36)), SurfaceMaterial, PuzzleVisuals::RoomBrass, PuzzleVisuals::RoomBrassFinish);
	PuzzleVisuals::AddMesh(CubeMesh, Wall, PuzzleVisuals::Place(Bulb + FVector(0, 0, 230), FVector(1, 1, 400)), SurfaceMaterial, FLinearColor(0.02f, 0.02f, 0.02f), {});
	UStaticMeshComponent* Glow = PuzzleVisuals::AddMesh(BallMesh, Wall, PuzzleVisuals::Place(Bulb + FVector(0, 0, -6), FVector(13)), SurfaceMaterial, Warm, {0.f, 0.5f, BulbGlow});
	Glow->SetCastShadow(false);
	AddGlow(Glow, BulbGlow);
	AddGlowLight(Wall, Bulb + FVector(-10, 0, -12), Warm, 420.f, LampIntensity);
}

void AWorkshopSet::AddGlow(UStaticMeshComponent* Mesh, float Glow)
{
	Glows.Add(Mesh);
	GlowPowers.Add(Glow);
}

void AWorkshopSet::AddGlowLight(USceneComponent* Wall, const FVector& Location, const FLinearColor& Color, float Radius, float Intensity)
{
	Lights.Add(PuzzleVisuals::AddLight(Wall, Location, Color, Radius, Intensity));
	LightPowers.Add(Intensity);
}

UMaterialInterface* AWorkshopSet::MakeWood(const FVector& Across, const FVector& Along, float PlankWidth, float Brightness)
{
	return PuzzleVisuals::MakeWood(WoodMaterial, this, Across, Along, PlankWidth, Brightness);
}
