#include "Game/ShelfSet.h"

#include "Camera/CameraComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/SpotLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/GameViewportClient.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Game/GravityCubeManager.h"
#include "Game/PuzzleCube.h"
#include "Game/PuzzleVisuals.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
	// 카메라는 +X를 보고, Y가 오른쪽이다. 선반의 자리는 모두 액터 기준이다.
	constexpr int32 NumRows = 3;
	constexpr double RowTops[NumRows] = {212.0, -20.0, -252.0};	// 선반 윗면의 높이. EPuzzleTheme 순서이다.
	constexpr double CellWidth = 222.0;
	constexpr int32 CellsPerRow = 6;
	constexpr double SignWidth = 150.0;		// 왼쪽 끝에 묶음의 팻말을 두는 폭
	constexpr double ShelfWidth = SignWidth + CellWidth * CellsPerRow;
	constexpr double ShelfDepth = 200.0;
	constexpr double ShelfThickness = 14.0;
	const FVector ItemRoom(215.0, 204.0, 174.0);	// 모형 하나가 쓸 수 있는 크기

	constexpr double ViewWidth = ShelfWidth + 70.0;
	constexpr double ViewHeight = 830.0;
	constexpr double ViewCenter = 64.0;
	constexpr double CameraDistance = 2100.0;

	constexpr double RawScale = 1.5;
	constexpr double FinishedScale = 1.5;
	constexpr float HoverSpeed = 9.f;
	constexpr double HoverForward = 34.0;
	constexpr double HoverScale = 0.09;
	constexpr double HoverSway = 14.0;		// 가리킨 모형이 좌우로 도는 폭
	constexpr double TapSeconds = 0.42;		// 툭 돌아가는 시간
	constexpr double TapDegrees = 45.0;
	constexpr double TapHop = 5.0;
	constexpr double DriftSpeed = 9.0;		// 천천히 도는 큐브의 빠르기 (도/초)

	/** 풀지 않은 큐브가 혼자 움직인 만큼. 어떤 것은 천천히 돌고, 어떤 것은 이따금 툭 뛰며 돌고, 어떤 것은 좌우로 살랑인다. */
	void GetIdleMotion(int32 Index, double Time, double& OutDegrees, double& OutHop)
	{
		OutHop = 0;
		const double Way = Index % 2 ? 1.0 : -1.0;
		switch (Index % 3)
		{
		case 0:
			OutDegrees = Way * Time * DriftSpeed;
			break;
		case 1:
		{
			// 저마다 다른 때에 돌아서 한꺼번에 움직이지 않는다.
			const double Period = 2.8 + 0.37 * (Index % 5);
			const double Count = Time / Period + Index * 0.618;
			const double Share = FMath::Min(FMath::Frac(Count) * Period / TapSeconds, 1.0);
			// 살짝 지나쳤다가 돌아온다.
			OutDegrees = Way * TapDegrees * (FMath::Floor(Count) + FMath::SmoothStep(0.0, 1.0, FMath::Min(Share * 1.4, 1.0)) + 0.1 * FMath::Sin(Share * UE_DOUBLE_PI) * Share);
			OutHop = TapHop * FMath::Sin(Share * UE_DOUBLE_PI);
			break;
		}
		default:
			OutDegrees = Way * 20.0 * FMath::Sin(Time * 0.8 + Index);
			break;
		}
		OutDegrees = FMath::UnwindDegrees(OutDegrees);
	}

	constexpr float RevealDelay = 0.7f;		// 진열장이 보인 뒤 새 완성품이 조립되기 시작할 때까지
	constexpr float RevealGap = 0.5f;

	constexpr float RawLight = 26.f;
	constexpr float FinishedLight = 60.f;
	constexpr float HoverLight = 60.f;

	const FLinearColor Brass(0.8f, 0.42f, 0.12f);
	const FPuzzleFinish BrassFinish{1.f, 0.35f, 0.f};

	FTransform Place(const FVector& Location, const FVector& SizeCm, const FRotator& Rotation = FRotator::ZeroRotator)
	{
		return FTransform(Rotation, Location, SizeCm / 100.0);	// 모든 메시는 한 변이 100cm이다.
	}
}

AShelfSet::AShelfSet()
{
	PrimaryActorTick.bCanEverTick = true;
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

	Meshes.Add(TEXT("Cube"), ConstructorHelpers::FObjectFinder<UStaticMesh>(TEXT("/Engine/BasicShapes/Cube.Cube")).Object);
	for (const TCHAR* Name : {TEXT("SM_Block"), TEXT("SM_Ball"), TEXT("SM_Gear"), TEXT("SM_Bottle")})
	{
		Meshes.Add(Name, ConstructorHelpers::FObjectFinder<UStaticMesh>(*FString::Printf(TEXT("/Game/Meshes/%s.%s"), Name, Name)).Object);
	}
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> SurfaceFinder(TEXT("/Game/Materials/M_Surface.M_Surface"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> WoodFinder(TEXT("/Game/Materials/M_Wood.M_Wood"));
	static ConstructorHelpers::FObjectFinder<USoundBase> LockFinder(TEXT("/Game/Audio/S_Lock.S_Lock"));
	static ConstructorHelpers::FObjectFinder<USoundBase> NoteFinder(TEXT("/Game/Audio/S_Note.S_Note"));
	SurfaceMaterial = SurfaceFinder.Object;
	WoodMaterial = WoodFinder.Object;
	LockSound = LockFinder.Object;
	NoteSound = NoteFinder.Object;

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(RootComponent);
	Camera->SetRelativeLocation(FVector(-CameraDistance, 0, ViewCenter));
	// 공방의 카메라처럼 노출을 고정하되, 선반 전체가 또렷하게 보인다.
	FPostProcessSettings& Settings = Camera->PostProcessSettings;
	Settings.bOverride_AutoExposureMinBrightness = true;
	Settings.bOverride_AutoExposureMaxBrightness = true;
	Settings.AutoExposureMinBrightness = 1.f;
	Settings.AutoExposureMaxBrightness = 1.f;
	Settings.bOverride_VignetteIntensity = true;
	Settings.VignetteIntensity = 0.55f;
}

void AShelfSet::BeginPlay()
{
	Super::BeginPlay();

	int32 Cells[NumRows] = {};
	for (const FPuzzleCube& Cube : GetPuzzleCubes())
	{
		const int32 Row = static_cast<int32>(Cube.Theme);
		Items.AddDefaulted_GetRef().Place = FVector(0, SignWidth + CellWidth * (Cells[Row]++ + 0.5) - ShelfWidth * 0.5, RowTops[Row]);
	}
	Exhibits.SetNum(Items.Num());
	BuildShelves();
	for (int32 Row = 0; Row < NumRows; ++Row)
	{
		for (int32 Cell = Cells[Row]; Cell < CellsPerRow; ++Cell)
		{
			FillCorner(FVector(0, SignWidth + CellWidth * (Cell + 0.5) - ShelfWidth * 0.5, RowTops[Row]), Row);
		}
	}
	SetActorHiddenInGame(true);
}

void AShelfSet::BuildShelves()
{
	UStaticMesh* Box = Meshes[TEXT("Cube")];
	const double WallFront = ShelfDepth * 0.5;
	PuzzleVisuals::AddMesh(Box, RootComponent, Place(FVector(WallFront + 5, 0, 0), FVector(10, 3600, 2400)), PuzzleVisuals::MakeWood(WoodMaterial, this, FVector::YAxisVector, FVector::UpVector, 62, 1.5f));

	UMaterialInterface* Board = PuzzleVisuals::MakeWood(WoodMaterial, this, FVector::UpVector, FVector::YAxisVector, 500, 2.4f);
	for (const double Top : RowTops)
	{
		PuzzleVisuals::AddMesh(Box, RootComponent, Place(FVector(0, 0, Top - ShelfThickness * 0.5), FVector(ShelfDepth, ShelfWidth + 24, ShelfThickness)), Board);
		// 앞쪽 모서리에 두른 놋쇠와, 벽에 박은 받침목
		PuzzleVisuals::AddMesh(Box, RootComponent, Place(FVector(-ShelfDepth * 0.5 - 0.5, 0, Top - 1.2), FVector(2, ShelfWidth + 25, 2.4)), SurfaceMaterial, Brass, BrassFinish);
		for (const double Along : {-0.5, -0.17, 0.17, 0.5})
		{
			const double Y = Along * (ShelfWidth - 60);
			PuzzleVisuals::AddMesh(Box, RootComponent, Place(FVector(WallFront - ShelfDepth * 0.35, Y, Top - ShelfThickness - 7), FVector(ShelfDepth * 0.7, 14, 14)), Board);
			PuzzleVisuals::AddMesh(Box, RootComponent, Place(FVector(WallFront - 7, Y, Top - ShelfThickness - 26), FVector(14, 14, 52)), Board);
		}
	}

	for (const FItem& Item : Items)
	{
		// 자리마다 위에서 비추는 작은 등. 완성품은 밝게, 풀지 않은 큐브는 어둡게 비춘다.
		USpotLightComponent* Spot = NewObject<USpotLightComponent>(this);
		Spot->SetMobility(EComponentMobility::Movable);
		Spot->SetupAttachment(RootComponent);
		const FVector From = Item.Place + FVector(-230, 0, 290);
		Spot->SetRelativeLocationAndRotation(From, (Item.Place + FVector(0, 0, 65) - From).Rotation());
		Spot->SetInnerConeAngle(10.f);
		Spot->SetOuterConeAngle(24.f);
		Spot->SetAttenuationRadius(620.f);
		Spot->SetIntensityUnits(ELightUnits::Candelas);
		Spot->SetIntensity(0);
		Spot->SetLightColor(FLinearColor(1.f, 0.82f, 0.6f));
		Spot->SetCastShadows(false);
		Spot->RegisterComponent();
		Spots.Add(Spot);
	}
	// 선반 전체에 그림자를 드리우는 큰 등
	USpotLightComponent* Key = NewObject<USpotLightComponent>(this);
	Key->SetMobility(EComponentMobility::Movable);
	Key->SetupAttachment(RootComponent);
	const FVector From(-1500, -700, 900);
	Key->SetRelativeLocationAndRotation(From, (FVector(0, 0, 0) - From).Rotation());
	Key->SetInnerConeAngle(20.f);
	Key->SetOuterConeAngle(36.f);
	Key->SetAttenuationRadius(4000.f);
	Key->SetIntensityUnits(ELightUnits::Candelas);
	Key->SetIntensity(620.f);
	Key->SetSpecularScale(0.25f);	// 벽의 결이 번들거리지 않게 한다.
	Key->SetLightColor(FLinearColor(1.f, 0.86f, 0.7f));
	Key->RegisterComponent();
}

void AShelfSet::FillCorner(const FVector& Corner, int32 Theme)
{
	// 빈 칸에는 공방의 잡동사니를 놓아 둔다.
	const FLinearColor Glass = Theme == 2 ? FLinearColor(0.05f, 0.2f, 0.35f) : FLinearColor(0.05f, 0.2f, 0.1f);
	const FPuzzleFinish GlassFinish{0.f, 0.12f, 0.f};
	PuzzleVisuals::AddMesh(Meshes[TEXT("SM_Bottle")], RootComponent, Place(Corner + FVector(25, -42, 48), FVector(60, 60, 96)), SurfaceMaterial, Glass, GlassFinish);
	PuzzleVisuals::AddMesh(Meshes[TEXT("SM_Bottle")], RootComponent, Place(Corner + FVector(-10, -4, 30), FVector(38, 38, 60)), SurfaceMaterial, FLinearColor(0.35f, 0.14f, 0.02f), GlassFinish);
	PuzzleVisuals::AddMesh(Meshes[TEXT("SM_Block")], RootComponent, Place(Corner + FVector(15, 48, 21), FVector(42), FRotator(0, 18, 0)), SurfaceMaterial, FLinearColor(0.2f, 0.09f, 0.04f), {});
	PuzzleVisuals::AddMesh(Meshes[TEXT("SM_Gear")], RootComponent, Place(Corner + FVector(12, 48, 47), FVector(50, 50, 20), FRotator(0, 40, 0)), SurfaceMaterial, Brass, BrassFinish);
}

void AShelfSet::MakeExhibit(int32 Index)
{
	if (Exhibits[Index])
	{
		Exhibits[Index]->Destroy();
	}
	// 풀지 않은 큐브는 아무렇게나 놓아 둔 것처럼 저마다 다른 쪽을 본다.
	FRandomStream Random(31 + Index * 7);
	AGravityCubeManager* Exhibit = GetWorld()->SpawnActorDeferred<AGravityCubeManager>(AGravityCubeManager::StaticClass(), FTransform(GetActorLocation() + Items[Index].Place));
	Exhibit->SetCubeIndex(Index);
	Exhibit->SetExhibit(Random.FRandRange(14.f, 42.f) * (Random.FRand() < 0.5f ? -1.0 : 1.0), -FVector::XAxisVector);
	Exhibit->FinishSpawning(FTransform(GetActorLocation() + Items[Index].Place));
	Exhibits[Index] = Exhibit;
	Items[Index].bFinished = Done.Contains(Index);
	if (Items[Index].bFinished)
	{
		Exhibit->FinishExhibit(false);
	}
	Exhibit->SetActorHiddenInGame(!bShown);
	UpdateItem(Index, 0);
}

void AShelfSet::SetDone(const TSet<int32>& NewDone)
{
	Done = NewDone;
	for (int32 Index = 0; Index < NextItem; ++Index)
	{
		if (Items[Index].bFinished && !Done.Contains(Index))
		{
			MakeExhibit(Index);
		}
	}
}

void AShelfSet::SetShown(bool bNewShown)
{
	if (bShown == bNewShown)
	{
		return;
	}
	bShown = bNewShown;
	ShownTime = 0;
	Hovered = INDEX_NONE;
	SetActorHiddenInGame(!bShown);
	while (bShown && NextItem < Items.Num())
	{
		MakeExhibit(NextItem++);	// 다 만들기 전에 들어왔으면 화면이 어두운 동안 마저 만든다.
	}
	for (AGravityCubeManager* Exhibit : Exhibits)
	{
		if (Exhibit)
		{
			Exhibit->SetActorHiddenInGame(!bShown);
			Exhibit->SetExhibitActive(bShown);
		}
	}
	FitCamera();
}

void AShelfSet::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (NextItem < Items.Num())
	{
		MakeExhibit(NextItem++);
	}
	if (!bShown)
	{
		return;
	}
	ShownTime += FMath::Min(DeltaSeconds, 0.1f);
	float RevealAt = RevealDelay;
	for (int32 Index = 0; Index < Items.Num(); ++Index)
	{
		if (!Items[Index].bFinished && Done.Contains(Index))
		{
			if (ShownTime >= RevealAt)
			{
				Items[Index].bFinished = true;
				Exhibits[Index]->FinishExhibit(true);
				UGameplayStatics::PlaySound2D(this, LockSound, Volume * 0.8f);
				UGameplayStatics::PlaySound2D(this, NoteSound, Volume * 0.6f, 1.5f);
				ShownTime = RevealDelay - RevealGap;	// 여러 개면 차례로 조립한다.
			}
			break;
		}
	}
	for (int32 Index = 0; Index < Items.Num(); ++Index)
	{
		UpdateItem(Index, DeltaSeconds);
	}
	FitCamera();
}

AShelfSet::FFit AShelfSet::Fit(const FBox& Box, double MaxScale)
{
	FFit Result;
	const FVector Size = Box.GetSize();
	Result.Scale = FMath::Min((ItemRoom / Size).GetMin(), MaxScale);
	const FVector Center = Box.GetCenter();
	Result.Offset = -FVector(Center.X, Center.Y, Box.Min.Z) * Result.Scale;
	return Result;
}

void AShelfSet::UpdateItem(int32 Index, float DeltaSeconds)
{
	FItem& Item = Items[Index];
	AGravityCubeManager* Exhibit = Exhibits[Index];
	const float Goal = Hovered == Index ? 1.f : 0.f;
	const bool bMoving = Item.Hover != Goal || Goal > 0;
	Item.Hover = FMath::FInterpTo(Item.Hover, Goal, DeltaSeconds, HoverSpeed);
	if (FMath::Abs(Item.Hover - Goal) < 0.002f)
	{
		Item.Hover = Goal;
	}
	const double Alpha = Exhibit->GetExhibitAlpha();
	Spots[Index]->SetIntensity(FMath::Lerp(RawLight, FinishedLight, static_cast<float>(Alpha)) + HoverLight * Item.Hover);
	if (!bMoving && DeltaSeconds > 0 && Alpha >= 1 && Exhibit->GetActorScale3D().X == Item.RestScale)
	{
		return;	// 가만히 있는 모형은 건드리지 않는다.
	}
	const FFit Raw = Fit(Exhibit->GetExhibitBox(false), RawScale);
	const FFit Finished = Fit(Exhibit->GetExhibitBox(true), FinishedScale);
	const double Rest = FMath::Lerp(Raw.Scale, Finished.Scale, Alpha);
	const double Grown = 1.0 + HoverScale * Item.Hover;
	const double Now = GetWorld()->GetTimeSeconds();
	double Idle = 0;
	double Hop = 0;
	GetIdleMotion(Index, Now, Idle, Hop);	// 완성되면서 멈춘다.
	const FQuat Turn(FVector::UpVector, FMath::DegreesToRadians(Idle * (1.0 - Alpha) + HoverSway * Item.Hover * FMath::Sin(Now * 1.6)));
	const FVector Offset = Turn.RotateVector(FMath::Lerp(Raw.Offset, Finished.Offset, Alpha) * Grown) + FVector(-HoverForward * Item.Hover, 0, Hop * (1.0 - Alpha));
	Exhibit->SetActorTransform(FTransform(Turn, GetActorLocation() + Item.Place + Offset, FVector(Rest * Grown)));
	Item.RestScale = Item.Hover == 0 && Alpha >= 1 ? Rest : -1;
}

void AShelfSet::FitCamera()
{
	// 화면이 좁거나 넓어도 선반 전체가 들어오게 한다. 시야각은 가로 기준이다.
	FVector2D Size(16, 9);
	if (const UGameViewportClient* Client = GetWorld()->GetGameViewport())
	{
		Client->GetViewportSize(Size);
	}
	const double Aspect = Size.Y > 0 ? Size.X / Size.Y : 16.0 / 9.0;
	const double Half = FMath::Max(ViewWidth, ViewHeight * Aspect) * 0.5;
	Camera->SetFieldOfView(FMath::RadiansToDegrees(2.0 * FMath::Atan(Half / (CameraDistance - ShelfDepth * 0.5))));
}

int32 AShelfSet::FindCube(const FVector& Origin, const FVector& Direction) const
{
	const FVector End = Origin + Direction * CameraDistance * 2;
	for (int32 Index = 0; Index < NextItem; ++Index)
	{
		// 모형과 그 아래의 이름표까지 한 칸을 모두 누를 수 있다.
		const FVector Base = GetActorLocation() + Items[Index].Place;
		const FBox Cell(Base - FVector(ShelfDepth * 0.5, CellWidth * 0.48, 34), Base + FVector(ShelfDepth * 0.5, CellWidth * 0.48, ItemRoom.Z));
		if (FMath::LineBoxIntersection(Cell, Origin, End, End - Origin))
		{
			return Index;
		}
	}
	return INDEX_NONE;
}

FVector AShelfSet::GetLabelPlace(int32 CubeIndex) const
{
	return GetActorLocation() + Items[CubeIndex].Place + FVector(-ShelfDepth * 0.5, 0, -ShelfThickness * 0.5);
}

FVector AShelfSet::GetSignPlace(int32 Theme) const
{
	return GetActorLocation() + FVector(-ShelfDepth * 0.5, (SignWidth - ShelfWidth) * 0.5, RowTops[Theme] + 62);
}
