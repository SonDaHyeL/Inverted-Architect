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
	constexpr float WallDistance = 620.f;
	constexpr float WallHeight = 700.f;
	constexpr float SkyIntensity = 0.25f;
	const FVector TableSize(440, 440, 130);
	constexpr float LampIntensity = 3500.f;
	constexpr float BulbGlow = 12.f;
	constexpr double TableDrop = 420.0;

	const FLinearColor Brass(0.8f, 0.42f, 0.12f);
	const FPuzzleFinish BrassFinish{1.f, 0.35f, 0.f};

	FTransform Place(const FVector& Location, const FVector& SizeCm, const FRotator& Rotation = FRotator::ZeroRotator)
	{
		return FTransform(Rotation, Location, SizeCm / 100.0);	// 모든 메시는 한 변이 100cm이다.
	}
}

AWorkshopSet::AWorkshopSet()
{
	PrimaryActorTick.bCanEverTick = true;
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeFinder(TEXT("/Engine/BasicShapes/Cube.Cube"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> BlockFinder(TEXT("/Game/Meshes/SM_Block.SM_Block"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> BallFinder(TEXT("/Game/Meshes/SM_Ball.SM_Ball"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> GearFinder(TEXT("/Game/Meshes/SM_Gear.SM_Gear"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> BottleFinder(TEXT("/Game/Meshes/SM_Bottle.SM_Bottle"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> LampFinder(TEXT("/Game/Meshes/SM_Lamp.SM_Lamp"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> TableFinder(TEXT("/Game/Meshes/SM_Table.SM_Table"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> SurfaceFinder(TEXT("/Game/Materials/M_Surface.M_Surface"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> WoodFinder(TEXT("/Game/Materials/M_Wood.M_Wood"));
	static ConstructorHelpers::FObjectFinder<UTextureCube> SkyFinder(TEXT("/Engine/EngineResources/GrayLightTextureCube.GrayLightTextureCube"));
	CubeMesh = CubeFinder.Object;
	BlockMesh = BlockFinder.Object;
	BallMesh = BallFinder.Object;
	GearMesh = GearFinder.Object;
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

	Table = PuzzleVisuals::AddMesh(TableMesh, RootComponent, Place(FVector(0, 0, TableTop - 0.06 * TableSize.Z), TableSize), MakeWood(FVector::YAxisVector, FVector::XAxisVector, 44, 1.3f));
	Table->SetCastShadow(false);
	PuzzleVisuals::AddMesh(CubeMesh, RootComponent, Place(FVector(0, 0, FloorHeight - 5), FVector(WallDistance * 2, WallDistance * 2, 10)), MakeWood(FVector::XAxisVector, FVector::YAxisVector, 30, 0.6f));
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
	for (UPointLightComponent* Light : LampLights)
	{
		Light->SetIntensity(LampIntensity * Left);
	}
	for (UStaticMeshComponent* Bulb : LampBulbs)
	{
		CastChecked<UMaterialInstanceDynamic>(Bulb->GetMaterial(0))->SetScalarParameterValue(TEXT("Glow"), BulbGlow * Left);
	}
}

void AWorkshopSet::SetAway(double NewAway)
{
	if (Away == NewAway)
	{
		return;
	}
	Away = NewAway;
	Table->SetRelativeLocation(FVector(0, 0, TableTop - 0.06 * TableSize.Z - TableDrop * Away * Away));
	SetActorHiddenInGame(Away >= 1.0);
}

void AWorkshopSet::BuildWall(int32 Side)
{
	USceneComponent* Wall = NewObject<USceneComponent>(this);
	Wall->SetupAttachment(RootComponent);
	Wall->SetRelativeRotation(FRotator(0, 90 * Side, 0));
	Wall->RegisterComponent();

	// 벽 기준으로 +X가 바깥, Y가 벽을 따라가는 방향이다.
	const FVector Along = Wall->GetComponentQuat().RotateVector(FVector::YAxisVector).GetAbs();
	PuzzleVisuals::AddMesh(CubeMesh, Wall, Place(FVector(WallDistance, 0, FloorHeight + WallHeight * 0.5), FVector(10, WallDistance * 2, WallHeight)), MakeWood(Along, FVector::UpVector, 40, 0.8f));

	FRandomStream Random(17 + Side);
	UMaterialInterface* ShelfWood = MakeWood(FVector::UpVector, Along, 500, 1.2f);
	for (const float Height : {-170.f, -60.f, 50.f, 160.f})
	{
		PuzzleVisuals::AddMesh(CubeMesh, Wall, Place(FVector(WallDistance - 35, 0, Height), FVector(60, 940, 5)), ShelfWood);
		FillShelf(Wall, Height + 2.5f, Random);
	}
	AddLamp(Wall, -270);
	AddLamp(Wall, 270);
}

void AWorkshopSet::FillShelf(USceneComponent* Wall, float Height, FRandomStream& Random)
{
	const FLinearColor Glass[] = {{0.05f, 0.2f, 0.35f}, {0.35f, 0.14f, 0.02f}, {0.05f, 0.2f, 0.1f}};
	const FLinearColor Boxes[] = {{0.12f, 0.05f, 0.02f}, {0.2f, 0.09f, 0.04f}, {0.08f, 0.08f, 0.09f}};
	for (float Along = -430; Along < 430; Along += Random.FRandRange(42.f, 85.f))
	{
		const float Size = Random.FRandRange(24.f, 42.f);
		const float Turn = Random.FRandRange(-25.f, 25.f);
		const FVector Location(WallDistance - 38, Along, Height + Size * 0.5);
		switch (Random.RandRange(0, 3))
		{
		case 0:
			PuzzleVisuals::AddMesh(BottleMesh, Wall, Place(Location + FVector(0, 0, Size * 0.3), FVector(Size, Size, Size * 1.6)), SurfaceMaterial, Glass[Random.RandRange(0, 2)], {0.f, 0.12f, 0.f});
			break;
		case 1:
			PuzzleVisuals::AddMesh(GearMesh, Wall, Place(Location, FVector(Size, Size, Size * 0.5), FRotator(90, Turn, 0)), SurfaceMaterial, Brass, BrassFinish);
			break;
		case 2:
			PuzzleVisuals::AddMesh(BallMesh, Wall, Place(Location, FVector(Size)), SurfaceMaterial, Brass, BrassFinish);
			break;
		default:
			PuzzleVisuals::AddMesh(BlockMesh, Wall, Place(Location, FVector(Size), FRotator(0, Turn, 0)), SurfaceMaterial, Boxes[Random.RandRange(0, 2)], {0.f, 0.6f, 0.f});
			break;
		}
	}
}

void AWorkshopSet::AddLamp(USceneComponent* Wall, float Along)
{
	const FVector Bulb(WallDistance - 80, Along, -15);
	const FLinearColor Warm(1.f, 0.55f, 0.2f);
	PuzzleVisuals::AddMesh(LampMesh, Wall, Place(Bulb + FVector(0, 0, 14), FVector(36)), SurfaceMaterial, Brass, BrassFinish);
	PuzzleVisuals::AddMesh(CubeMesh, Wall, Place(Bulb + FVector(0, 0, 230), FVector(1, 1, 400)), SurfaceMaterial, FLinearColor(0.02f, 0.02f, 0.02f), {});
	LampBulbs.Add(PuzzleVisuals::AddMesh(BallMesh, Wall, Place(Bulb + FVector(0, 0, -6), FVector(13)), SurfaceMaterial, Warm, {0.f, 0.5f, BulbGlow}));
	LampBulbs.Last()->SetCastShadow(false);

	UPointLightComponent* Light = NewObject<UPointLightComponent>(this);
	Light->SetMobility(EComponentMobility::Movable);
	Light->SetupAttachment(Wall);
	Light->SetRelativeLocation(Bulb + FVector(-10, 0, -12));
	Light->SetLightColor(Warm);
	Light->SetIntensity(LampIntensity);
	Light->SetAttenuationRadius(420.f);
	Light->SetCastShadows(false);
	Light->RegisterComponent();
	LampLights.Add(Light);
}

UMaterialInterface* AWorkshopSet::MakeWood(const FVector& Across, const FVector& Along, float PlankWidth, float Brightness)
{
	const FVector Grain = FVector(0.25) - Along * 0.238;	// 결을 따라서는 무늬가 천천히 바뀐다.
	UMaterialInstanceDynamic* Wood = UMaterialInstanceDynamic::Create(WoodMaterial, this);
	Wood->SetVectorParameterValue(TEXT("Across"), FLinearColor(Across));
	Wood->SetVectorParameterValue(TEXT("Grain"), FLinearColor(Grain));
	Wood->SetScalarParameterValue(TEXT("PlankWidth"), PlankWidth);
	Wood->SetVectorParameterValue(TEXT("Dark"), FLinearColor(0.018f, 0.008f, 0.004f) * Brightness);
	Wood->SetVectorParameterValue(TEXT("Light"), FLinearColor(0.12f, 0.05f, 0.02f) * Brightness);
	return Wood;
}