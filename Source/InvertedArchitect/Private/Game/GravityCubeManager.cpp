#include "Game/GravityCubeManager.h"

#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Game/BubbleComponent.h"
#include "Game/CubeCaseComponent.h"
#include "Game/CubeDeviceComponent.h"
#include "Game/PuzzleCube.h"
#include "Game/SeaBody.h"
#include "Game/SeaSceneComponent.h"
#include "Game/WaterStreamComponent.h"
#include "Game/WorkshopSet.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Puzzle/PuzzleSolver.h"
#include "Sound/SoundBase.h"
#include "UObject/ConstructorHelpers.h"

#define LOCTEXT_NAMESPACE "GravityCube"

namespace
{
	constexpr float CellSize = 20.f;
	constexpr float TurnSeconds = 0.75f;
	constexpr float RestoreSeconds = 0.45f;
	constexpr float AssemblePause = 0.25f;
	constexpr float MinHurry = 0.6f;		// 박자에 맞추느라 서둘러도 원래 시간의 이만큼은 걸린다.
	constexpr float FallAcceleration = 45.f;	// 칸/초^2
	constexpr float SweepSpeed = 6.f;		// 물에 떠밀리거나 방울에 싸여 떠오르는 빠르기 (칸/초)
	constexpr float SweepStart = 0.3f;		// 그 빠르기가 될 때까지의 시간
	constexpr float SeedPause = 0.35f;		// 물이 닿은 씨앗이 자라는 동안 기다리는 시간
	constexpr double WrapShrink = 0.2;		// 방울에 싸인 부품이 그 안에 들어가도록 줄어드는 정도
	constexpr float MossSpeed = 0.25f;		// 이끼가 1초에 번지는 정도
	constexpr float ClearSwaySpeed = 0.35f;
	constexpr float AppearSeconds = 0.25f;
	constexpr float HatchSeconds = 0.6f;		// 잠긴 구멍의 철문이 열리는 시간
	constexpr float BiasShowSeconds = 0.35f;	// 편향 표시가 나타나거나 사라지는 시간
	constexpr float GateSeconds = 0.3f;		// 차단기가 내려가는 시간
	constexpr double DragCommitDegrees = 30.0;	// 여기를 넘으면 큐브가 다음 자세로 끌려가고, 놓으면 확정된다.
	constexpr double DragReleaseDegrees = 20.0;	// 넘었다가 이만큼 되돌리면 확정이 풀린다.
	constexpr double DragPull = 0.45;		// 확정되면 남은 각도 중 이만큼을 미리 돌아간다.
	constexpr double DragFollowSpeed = 14.0;	// 큐브가 손을 따라잡는 빠르기
	constexpr double DragMaxDegrees = 220.0;	// 아무리 빨리 끌어도 1초에 이만큼만 돈다. 무게가 느껴지게 한다.
	constexpr double TraceLength = 10000.0;
	constexpr double ArrowLength = 32.0;	// 유리 면에서 화살표 끝까지
	constexpr double ArrowGrabRadius = 11.0;	// 화살표보다 조금 넉넉하게 잡힌다.
	constexpr double DemoDegrees = 28.0;	// 힌트에서 기울여 보이는 각도
	constexpr float DemoSeconds = 1.3f;
	constexpr int32 DemoCount = 3;
	constexpr float LatchPoint = 0.88f;		// 회전 시간 중 딱 걸리는 시점
	constexpr float ClearDelay = 0.4f;
	// 음 여섯 개 다음에 외장이 한 묶음씩 붙고, 탁자에 닿을 때 종이 울린다. 단위는 GetClearInterval이다.
	constexpr float CaseStart = 6.f;
	constexpr float SetDownStart = CaseStart + UCubeCaseComponent::NumSteps + 0.5f;
	constexpr float FinaleSteps = 14.f;
	constexpr int32 LowestClearNote = 64;	// 완성을 알리는 여섯 음이 시작하는 높이. 미디 번호이다.
	constexpr int32 LowestCaseNote = 60;
	constexpr int32 LowestLockNote = 67;
	constexpr int32 HighestNote = 88;
	constexpr int32 SampledNote = 76;		// Tools/make_common_music.js에서 합성한 음의 높이
	constexpr float HushSteps = 16.f;		// 마지막 종이 울린 뒤 노래가 제 크기로 돌아오는 동안
	constexpr float PutBackSeconds = 0.4f;
	constexpr float OpenSeconds = 1.6f;		// 탁자에 놓인 뒤 뚜껑이 열리는 시간
	constexpr float EntranceSeconds = 0.35f;
	constexpr float ExhibitSettle = 4.f;	// 모형의 물이 다 흐르고 장식이 다 자랄 때까지
	constexpr float ExhibitGray = 0.58f;	// 풀지 않은 모형에서 색을 빼는 정도
	constexpr float ExhibitDim = 0.85f;
	constexpr float ExhibitSpeed = 1.7f;	// 모형이 조립되는 빠르기
	constexpr double CaseMargin = 3.5;		// 줄어든 유리 상자와 몸통의 사이
	constexpr float MarkSpeed = 8.f;		// 긴 큐브가 누울 때 두 방향 표시가 크기를 바꾸는 빠르기
	constexpr float LockedDim = 0.12f;		// 아직 잠긴 구멍의 테두리 밝기
	constexpr float IdleDim = 0.3f;			// 지금 움직이지 않는 쪽의 밝기

	constexpr float FloorMarkWidth = 2.5f;
	constexpr float BiasMarkWidth = 2.f;
	constexpr int32 NumTrailGlows = 14;		// 빛 부품의 꼬리를 이루는 빛의 수
	constexpr double TrailFollowSpeed = 38.0;	// 클수록 꼬리가 짧다.
	constexpr int32 NumTrailSparks = 26;
	constexpr double SparkInterval = 0.016;
	constexpr double SparkSeconds = 0.9;
	constexpr float GravityTurnSeconds = 0.5f;	// 부품이 다른 중력의 색으로 물드는 시간

	const FLinearColor Brass(0.95f, 0.42f, 0.03f);
	const FLinearColor Blue(0.02f, 0.35f, 1.f);
	const FLinearColor Gold(1.f, 0.6f, 0.05f);
	const FLinearColor Assembled(0.3f, 0.27f, 0.22f);
	const FLinearColor CageBrass(0.75f, 0.42f, 0.12f);
	const FLinearColor Steel(0.42f, 0.42f, 0.45f);
	const FLinearColor BumpColor(0.62f, 0.62f, 0.64f);
	const FLinearColor SeedColor(0.28f, 0.75f, 0.12f);
	const FLinearColor StoneBumpColor(0.36f, 0.31f, 0.24f);
	const FLinearColor UrchinColor(0.012f, 0.0035f, 0.022f);
	const FLinearColor HatchColor(0.5f, 0.24f, 0.07f);
	const FLinearColor RisesColor(0.95f, 0.06f, 0.02f);	// 다음 수에 솟을 해치의 등
	const FLinearColor SinksColor(0.05f, 0.75f, 0.25f);	// 다음 수에 들어갈 해치의 등
	const FLinearColor MarbleMossColor(0.02f, 0.21f, 0.11f);	// 해저 신전의 대리석에 번지는 이끼
	const FLinearColor NacreColor(0.66f, 0.42f, 0.46f);	// 진주조개의 돌에 드러나는 자개
	const FLinearColor FrameColor(0.2f, 0.17f, 0.13f);
	const FLinearColor SeaFrameColor(0.5f, 0.3f, 0.12f);	// 바다 묶음의 유리 상자는 놋쇠로 둘렀다.

	const FLinearColor& GetFrameColor(const FPuzzleCube& Cube)
	{
		return Cube.Theme == EPuzzleTheme::Sea ? SeaFrameColor : FrameColor;
	}


	const FPuzzleFinish NormalFinish{0.9f, 0.3f, 0.12f};
	const FPuzzleFinish BiasedFinish{0.7f, 0.22f, 0.25f};
	const FPuzzleFinish LightFinish{0.f, 0.35f, 2.2f};	// 혜성처럼 빛으로 된 부품
	const FPuzzleFinish CoreFinish{0.85f, 0.42f, 0.03f};
	const FPuzzleFinish SeedFinish{0.f, 0.65f, 0.08f};
	const FPuzzleFinish StoneFinish{0.f, 0.85f, 0.03f};
	const FPuzzleFinish UrchinFinish{0.f, 0.35f, 0.02f};
	const FPuzzleFinish LampFinish{0.f, 0.3f, 2.2f};
	constexpr double HatchRise = 0.86;		// 들어간 해치가 숨는 깊이 (칸)
	constexpr double TrimScale = 0.2;		// 쇠붙이는 다섯 배로 저장한다.
	const FPuzzleFinish BumpFinish{0.85f, 0.38f, 0.02f};
	const FPuzzleFinish StepFinish{0.85f, 0.38f, 0.12f};
	const FPuzzleFinish GateFinish{0.6f, 0.35f, 0.35f};
	const FPuzzleFinish HatchFinish{0.8f, 0.4f, 0.08f};
	const FPuzzleFinish FrameFinish{1.f, 0.35f, 0.f};
	const FPuzzleFinish SlotFinish{0.6f, 0.3f, 0.9f};	// 채울 구멍이 가장 먼저 눈에 띄게 한다.
	const FPuzzleFinish GhostFinish{0.f, 0.6f, 0.2f};
	const FPuzzleFinish MarkFinish{0.8f, 0.3f, 0.3f};

	const FLinearColor& GravityColor(EPuzzleGravity Gravity)
	{
		return Gravity == EPuzzleGravity::Normal ? Brass : Blue;
	}

	/** 묵직하게 움직이기 시작해 느려지다가 딱 걸리고, 살짝 지나쳤다가 제자리에 앉는다. Launch는 처음 빠르기이고, 3까지는 지나치지 않는다. */
	float LatchCurve(float Time, float Launch)
	{
		if (Time < LatchPoint)
		{
			const float T = Time / LatchPoint;
			return T * T * (3.f - 2.f * T) + Launch * T * FMath::Square(1.f - T);
		}
		const float Settle = (Time - LatchPoint) / (1.f - LatchPoint);
		return 1.f + 0.02f * FMath::Sin(Settle * UE_PI) * (1.f - Settle);
	}

	/** 목표를 부드럽게 따라가되, 정해진 빠르기를 넘지 않는다. */
	FQuat FollowHeavily(const FQuat& Current, const FQuat& Goal, float DeltaSeconds)
	{
		const double Angle = Current.AngularDistance(Goal);
		if (Angle < 1.e-4)
		{
			return Goal;
		}
		const double Step = FMath::Min(Angle * (1.0 - FMath::Exp(-DragFollowSpeed * DeltaSeconds)), FMath::DegreesToRadians(DragMaxDegrees) * DeltaSeconds);
		return FQuat::Slerp(Current, Goal, Step / Angle);
	}

	/** 물에 떠밀린 거리. 처음에는 천천히 움직인다. */
	float SweepDistance(float Time)
	{
		return Time < SweepStart ? 0.5f * SweepSpeed * Time * Time / SweepStart : SweepSpeed * (Time - 0.5f * SweepStart);
	}

	FVector DirVector(EPuzzleDir Dir)
	{
		return FVector(PuzzleDirToVector(Dir));
	}
}

AGravityCubeManager::AGravityCubeManager()
{
	PrimaryActorTick.bCanEverTick = true;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	CubeRoot = CreateDefaultSubobject<USceneComponent>(TEXT("CubeRoot"));
	CubeRoot->SetupAttachment(RootComponent);
	BiasRoot = CreateDefaultSubobject<USceneComponent>(TEXT("BiasRoot"));
	BiasRoot->SetupAttachment(CubeRoot);
	CageRoot = CreateDefaultSubobject<USceneComponent>(TEXT("CageRoot"));
	CageRoot->SetupAttachment(CubeRoot);
	FloorRoot = CreateDefaultSubobject<USceneComponent>(TEXT("FloorRoot"));
	FloorRoot->SetupAttachment(RootComponent);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeFinder(TEXT("/Engine/BasicShapes/Cube.Cube"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> PlaneFinder(TEXT("/Engine/BasicShapes/Plane.Plane"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderFinder(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CoreFinder(TEXT("/Game/Meshes/SM_CoreBlock.SM_CoreBlock"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> BlockFinder(TEXT("/Game/Meshes/SM_Block.SM_Block"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> BallFinder(TEXT("/Game/Meshes/SM_Ball.SM_Ball"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> GateFinder(TEXT("/Game/Meshes/SM_Gate.SM_Gate"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> OutlineFinder(TEXT("/Game/Meshes/SM_StepOutline.SM_StepOutline"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> HatchDoorFinder(TEXT("/Game/Meshes/SM_HatchDoor.SM_HatchDoor"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> PadlockFinder(TEXT("/Game/Meshes/SM_Padlock.SM_Padlock"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> LockBandFinder(TEXT("/Game/Meshes/SM_LockBand.SM_LockBand"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CrystalFinder(TEXT("/Game/Meshes/SM_Crystal.SM_Crystal"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> SurfaceFinder(TEXT("/Game/Materials/M_Surface.M_Surface"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> GlassFinder(TEXT("/Game/Materials/M_Glass.M_Glass"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> MetalFinder(TEXT("/Game/Materials/M_Metal.M_Metal"));
	CubeMesh = CubeFinder.Object;
	PlaneMesh = PlaneFinder.Object;
	CylinderMesh = CylinderFinder.Object;
	CoreMesh = CoreFinder.Object;
	BlockMesh = BlockFinder.Object;
	BallMesh = BallFinder.Object;
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> GlowFinder(TEXT("/Game/Materials/M_Glow.M_Glow"));
	GlowMaterial = GlowFinder.Object;
	GateMesh = GateFinder.Object;
	OutlineMesh = OutlineFinder.Object;
	static ConstructorHelpers::FObjectFinder<UStaticMesh> HedgeFinder(TEXT("/Game/Meshes/SM_Hedge.SM_Hedge"));
	HedgeMesh = HedgeFinder.Object;
	static ConstructorHelpers::FObjectFinder<UStaticMesh> SeedFinder(TEXT("/Game/Meshes/SM_Seedling.SM_Seedling"));
	SeedMesh = SeedFinder.Object;
	HatchDoorMesh = HatchDoorFinder.Object;
	PadlockMesh = PadlockFinder.Object;
	LockBandMesh = LockBandFinder.Object;
	CrystalMesh = CrystalFinder.Object;
	SurfaceMaterial = SurfaceFinder.Object;
	GlassMaterial = GlassFinder.Object;
	MetalMaterial = MetalFinder.Object;
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> StoneFinder(TEXT("/Game/Materials/M_Stone.M_Stone"));
	StoneMaterial = StoneFinder.Object;
	for (const TCHAR* Name : SeaBody::GetMeshNames())
	{
		SeaMeshes.Add(Name, ConstructorHelpers::FObjectFinder<UStaticMesh>(*FString::Printf(TEXT("/Game/Meshes/%s.%s"), Name, Name)).Object);
	}
	for (const TCHAR* Name : SeaBody::GetMaterialNames())
	{
		SeaMaterials.Add(Name, ConstructorHelpers::FObjectFinder<UMaterialInterface>(*FString::Printf(TEXT("/Game/Materials/%s.%s"), Name, Name)).Object);
	}
	static ConstructorHelpers::FObjectFinder<UStaticMesh> UrchinFinder(TEXT("/Game/Meshes/SM_Urchin.SM_Urchin"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> HatchBaseFinder(TEXT("/Game/Meshes/SM_SeaHatchBase.SM_SeaHatchBase"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> HatchDomeFinder(TEXT("/Game/Meshes/SM_SeaHatchDome.SM_SeaHatchDome"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> HatchLampsFinder(TEXT("/Game/Meshes/SM_SeaHatchLamps.SM_SeaHatchLamps"));
	UrchinMesh = UrchinFinder.Object;
	HatchBaseMesh = HatchBaseFinder.Object;
	HatchDomeMesh = HatchDomeFinder.Object;
	HatchLampsMesh = HatchLampsFinder.Object;

	for (const TCHAR* Theme : {TEXT("Workshop"), TEXT("Nature"), TEXT("Sea")})
	{
		const auto Find = [Theme](const TCHAR* Name) { return ConstructorHelpers::FObjectFinder<USoundBase>(*FString::Printf(TEXT("/Game/Audio/S_%s_%s.S_%s_%s"), Theme, Name, Theme, Name)).Object; };
		ThemeSounds.Add({Find(TEXT("Turn")), Find(TEXT("Bias")), Find(TEXT("Land")), Find(TEXT("Lock")), Find(TEXT("Note"))});
	}
	static ConstructorHelpers::FObjectFinder<USoundBase> BubbleFinder(TEXT("/Game/Audio/S_Bubble.S_Bubble"));
	BubbleSound = BubbleFinder.Object;
}

const FPuzzleCube& AGravityCubeManager::GetCube() const
{
	return GetPuzzleCubes()[CubeIndex];
}

const FThemeSounds& AGravityCubeManager::GetSounds() const
{
	return ThemeSounds[static_cast<int32>(GetCube().Theme)];
}

void AGravityCubeManager::BeginPlay()
{
	Super::BeginPlay();

	const FPuzzleCube& Cube = GetCube();
	Session = FPuzzleSession(Cube.Level);
	Device = NewObject<UCubeDeviceComponent>(this, Cube.Device);
	Device->SetupAttachment(CubeRoot);
	if (bExhibit)
	{
		Device->SetSilent();
	}
	Device->RegisterComponent();
	Device->SetVolume(Volume);
	for (USoundBase* Sound : {GetSounds().Turn.Get(), GetSounds().Bias.Get(), GetSounds().Land.Get(), GetSounds().Lock.Get(), GetSounds().Note.Get(), BubbleSound.Get()})
	{
		UGameplayStatics::PrimeSound(Sound);	// 처음 날 때 읽어 오느라 박자에 늦지 않게 한다.
	}
	Case = NewObject<UCubeCaseComponent>(this, Cube.Case);
	Case->SetupAttachment(CubeRoot);
	Case->RegisterComponent();

	const FPuzzleLevel& Level = Session.GetLevel();
	const FPuzzleState& State = Session.GetState();
	const FVector Half = GetHalfSize();

	AddFrame(CageRoot, FVector::ZeroVector, Half + 1.0, 1.6f, GetFrameColor(Cube), FrameFinish, &CageMeshes);
	for (int32 Corner = 0; Corner < 8; ++Corner)
	{
		const FVector Sign(Corner & 1 ? 1 : -1, Corner & 2 ? 1 : -1, Corner & 4 ? 1 : -1);
		CageMeshes.Add(AddMesh(BallMesh, CageRoot, Sign * (Half + 1.0), FVector(4.5), GetFrameColor(Cube), FrameFinish));
		CageMeshes.Last()->SetCastShadow(false);
	}
	for (const EPuzzleDir Dir : AllPuzzleDirs)
	{
		// 바깥만 보이는 유리라서 앞쪽 면만 비친다.
		const FQuat Facing = FPuzzleOrientation::Align(FVector::UpVector, DirVector(Dir));
		const FTransform Pane(Facing, DirVector(Dir) * (Half + 1.0), Facing.UnrotateVector(Half).GetAbs() * 0.02);
		GlassMeshes.Add(PuzzleVisuals::AddMesh(PlaneMesh, CageRoot, Pane, GlassMaterial));
		GlassMeshes.Last()->SetCastShadow(false);
	}
	for (const FPuzzleBump& Bump : Level.Bumps)
	{
		// 차단기는 뒤의 구멍이 비치는 창살이고, 디딤돌은 솟을 자리를 테두리로 미리 보여준다. 둘 다 움직이게 하는 부품과 같은 색이다.
		const FPuzzlePart* Key = Bump.GetKey().IsNone() ? nullptr : Level.Parts.FindByPredicate([&Bump](const FPuzzlePart& Part) { return Part.Id == Bump.GetKey(); });
		const bool bStep = !Bump.RaisedBy.IsNone();
		const FVector Location = CellToLocal(FVector(Bump.Cell));
		const FVector Out = GetSurfaceOut(Bump.Cell);
		const FSeaBody* Body = GetSeaBody();
		const FLinearColor PlainColor = Body ? Body->BlockColor : Cube.IsStone() ? StoneBumpColor : BumpColor;
		const FLinearColor Color = Key ? GravityColor(Key->Gravity) : PlainColor;
		HatchBases.Add(nullptr);
		HatchLamps.Add(nullptr);
		if (Bump.bUrchin || Bump.bHatch)
		{
			const FQuat Facing = FPuzzleOrientation::Align(FVector::UpVector, Out);
			BumpMeshes.Add(AddMesh(Bump.bUrchin ? UrchinMesh : HatchDomeMesh, CubeRoot, Location, FVector(CellSize * 0.9f), Bump.bUrchin ? UrchinColor : HatchColor, Bump.bUrchin ? UrchinFinish : HatchFinish));
			BumpMeshes.Last()->SetRelativeRotation(Facing);
			if (Bump.bHatch)
			{
				HatchBases.Last() = AddMesh(HatchBaseMesh, CubeRoot, Location - Out * CellSize * 0.05, FVector(CellSize * 0.9f), Steel, HatchFinish);
				HatchBases.Last()->SetRelativeRotation(Facing);
				HatchLamps.Last() = AddMesh(HatchLampsMesh, HatchBases.Last(), FVector::ZeroVector, FVector(100), SinksColor, LampFinish);
			}
		}
		else if (Bump.bSeed)
		{
			// 물이 닿으면 잎이 무성한 덤불이 된다.
			BumpMeshes.Add(AddMesh(HedgeMesh, CubeRoot, Location, FVector(CellSize * 0.9f), SeedColor * 0.4f, SeedFinish));
		}
		else if (Key && !bStep)
		{
			BumpMeshes.Add(AddMesh(GateMesh, CubeRoot, Location, FVector(CellSize * 0.9f), Color, GateFinish));
		}
		else
		{
			const FQuat Facing = Body && Body->bMarble ? FPuzzleOrientation::Align(FVector::UpVector, Out) : FQuat::Identity;
			const FTransform Transform(Facing, Location, FVector(CellSize * 0.9 / 100));
			BumpMeshes.Add(PuzzleVisuals::AddMesh(Body ? SeaMeshes[Body->BlockMesh].Get() : BlockMesh.Get(), CubeRoot, Transform, GetCoreMaterial(), bStep ? FMath::Lerp(PlainColor, Color, 0.45f) : Color, bStep ? StepFinish : Body ? Body->Finish : Cube.IsStone() ? StoneFinish : BumpFinish));
			if (Body && Body->bMarble)
			{
				CastChecked<UMaterialInstanceDynamic>(BumpMeshes.Last()->GetMaterial(0))->SetScalarParameterValue(TEXT("Vein"), 1);
			}
		}
		BumpHeights.Add(bStep || Bump.bSeed || Bump.bSunk ? 0.f : 1.f);
		PopTimes.Add(-1000);
		StepOutlines.Add(bStep || Bump.bSeed ? AddMesh(OutlineMesh, CubeRoot, Location, FVector(CellSize * 0.9f), Bump.bSeed ? SeedColor : Color, GateFinish) : nullptr);
		if (Bump.bSeed)
		{
			// 자랄 자리에는 새싹을 심어 둔다. 몸통 쪽이 뿌리이다.
			const FTransform Transform(FPuzzleOrientation::Align(FVector::UpVector, Out), Out * CellSize * -0.55);
			UStaticMeshComponent* Seedling = PuzzleVisuals::AddMesh(SeedMesh, StepOutlines.Last(), FTransform::Identity, SurfaceMaterial, SeedColor * 0.6f, SeedFinish);
			Seedling->SetUsingAbsoluteScale(true);
			Seedling->SetRelativeLocationAndRotation(Transform.GetLocation() / (CellSize * 0.9 / 100), Transform.GetRotation());
		}
	}
	BuildCore();
	if (Cube.Theme == EPuzzleTheme::Sea)
	{
		TArray<UStaticMeshComponent*> Blocks;
		for (int32 Index = 0; Index < BumpMeshes.Num(); ++Index)
		{
			const FPuzzleBump& Bump = Level.Bumps[Index];
			Blocks.Add(Bump.GetKey().IsNone() && !Bump.bSeed && !Bump.bUrchin && !Bump.bHatch ? BumpMeshes[Index].Get() : nullptr);
		}
		SeaScene = NewObject<USeaSceneComponent>(this);
		SeaScene->SetupAttachment(CubeRoot);
		SeaScene->RegisterComponent();
		SeaScene->Build(Cube.Sea, Level, CellSize, Blocks);
		for (const FSeaTrim& Trim : GetSeaBody()->Trims)
		{
			PuzzleVisuals::AddMesh(SeaMeshes[Trim.Mesh], CubeRoot, FTransform(FQuat::Identity, FVector::ZeroVector, FVector(TrimScale)), SurfaceMaterial, Trim.Color, Trim.Finish);
		}
	}
	if (!Level.Springs.IsEmpty())
	{
		Water = NewObject<UWaterStreamComponent>(this);
		Water->SetupAttachment(CubeRoot);
		Water->RegisterComponent();
		Water->Build(Level, CellSize);
		for (int32 Index = 0; Index < Level.Springs.Num(); ++Index)
		{
			if (const FPuzzlePart* Key = Level.Parts.FindByPredicate([&](const FPuzzlePart& Part) { return Part.Id == Level.Springs[Index].OpenedBy; }))
			{
				Water->AddGate(Index, GravityColor(Key->GetSlotGravity()));
			}
		}
		Water->SetVolume(Volume);
	}

	if (!Level.Vents.IsEmpty())
	{
		Bubbles = NewObject<UBubbleComponent>(this);
		Bubbles->SetupAttachment(CubeRoot);
		Bubbles->RegisterComponent();
		Bubbles->Build(Level, CellSize);
	}

	// 바닥 표시는 공방에 고정되고, 편향 표시는 큐브와 함께 돈다.
	// 크기와 자리는 UpdateMarks가 큐브의 자세에 맞춘다.
	const FVector Flat(1, 1, 0);
	AddFrame(FloorRoot, FVector::ZeroVector, Flat, FloorMarkWidth, Brass, MarkFinish, &FloorMarks);
	AddFrame(BiasRoot, FVector::ZeroVector, Flat, BiasMarkWidth, Blue, MarkFinish, &BiasMarks);
	BiasMarks.Add(AddMesh(CylinderMesh, BiasRoot, FVector::ZeroVector, FVector(4, 4, 14), Blue, MarkFinish));
	BiasMarks.Add(AddMesh(CrystalMesh, BiasRoot, FVector::ZeroVector, FVector(16, 16, 16), Blue, MarkFinish));

	TMap<FName, EPuzzleDir> Faces;
	TMap<FName, FVector> FaceCenters;
	for (const FPuzzlePart& Part : Level.Parts)
	{
		for (const EPuzzleDir Dir : AllPuzzleDirs)
		{
			if (Part.Slot.IsSet() && !Level.IsCore(Part.Slot.GetValue() + PuzzleDirToVector(Dir)))
			{
				Faces.Add(Part.Id, Dir);
				FaceCenters.Add(Part.Id, CellToLocal(FVector(Part.Slot.GetValue()) + DirVector(Dir) * 0.5));
			}
		}
	}
	Case->Build(Faces, (Level.GridSize.X - 2) * CellSize * 0.5);
	for (const TPair<FName, EPuzzleDir>& Face : Faces)
	{
		Device->AddMechanism(Device->FindMechanism(Face.Key), Face.Value, FaceCenters[Face.Key], Case->GetMechanismUp(DirVector(Face.Value)));
	}

	for (const FPuzzlePart& Part : Level.Parts)
	{
		const bool bNormal = Part.GetSlotGravity() == EPuzzleGravity::Normal;
		UStaticMesh* Mesh = GetPartMesh(Part);
		PartMeshes.Add(AddMesh(Mesh, CubeRoot, FVector::ZeroVector, FVector(CellSize * 0.75f), GravityColor(Part.Gravity), Device->IsLightPart(Part.Id) ? LightFinish : bNormal ? NormalFinish : BiasedFinish));

		USceneComponent* SlotRoot = nullptr;
		UStaticMeshComponent* Cover = nullptr;
		UPointLightComponent* Light = nullptr;
		FQuat Facing = FQuat::Identity;
		if (Part.Slot.IsSet())
		{
			const FIntVector Slot = Part.Slot.GetValue();
			SlotRoot = NewObject<USceneComponent>(this);
			SlotRoot->SetupAttachment(CubeRoot);
			SlotRoot->SetRelativeLocation(CellToLocal(FVector(Slot)));
			SlotRoot->RegisterComponent();
			for (const EPuzzleDir Dir : AllPuzzleDirs)
			{
				// 바깥으로 뚫린 쪽에만 테두리를 두른다.
				if (!Level.IsCore(Slot + PuzzleDirToVector(Dir)))
				{
					const FVector Out = DirVector(Dir);
					AddFrame(SlotRoot, Out * CellSize * 0.5, (FVector::OneVector - Out.GetAbs()) * CellSize * 0.44, 2.2f, GravityColor(Part.GetSlotGravity()), SlotFinish);
					// 일반 부품은 정면이 보이게, 편향 부품은 뾰족한 끝부터 들어가게 놓는다.
					Facing = FPuzzleOrientation::Align(FVector::UpVector, bNormal ? Out : -Out);

					Light = NewObject<UPointLightComponent>(this);
					Light->SetMobility(EComponentMobility::Movable);
					Light->SetupAttachment(CubeRoot);
					Light->SetRelativeLocation(CellToLocal(FVector(Slot) + Out * 1.1));
					Light->SetAttenuationRadius(CellSize * 4);
					Light->SetCastShadows(false);
					Light->SetLightColor(GravityColor(Part.GetSlotGravity()));
					Light->SetIntensity(0);
					Light->RegisterComponent();
				}
			}
			// 구멍 안에 짝이 되는 부품의 모양을 작고 어둡게 보여준다.
			AddMesh(Mesh, SlotRoot, FVector::ZeroVector, FVector(CellSize * 0.4f), GravityColor(Part.GetSlotGravity()) * 0.3f, GhostFinish)->SetRelativeRotation(Facing);
			PartMeshes.Last()->SetRelativeRotation(Facing);
			Cover = AddCoreBlock(Slot);
			if (Part.GetSlotPhase() > Part.Phase || !Part.TurnedBy.IsNone())
			{
				AddHatch(PartMeshes.Num() - 1);
			}
		}
		SlotFacings.Add(Facing);
		SlotRoots.Add(SlotRoot);
		SlotCovers.Add(Cover);
		SlotLights.Add(Light);
		if (SlotRoot)
		{
			SlotParts.Add(PartMeshes.Num() - 1);
		}
	}

	for (const FIntVector& Cell : State.PartCells)
	{
		ShownCells.Add(FVector(Cell));
	}
	Landed.Init(true, Level.Parts.Num());
	LandTimes.Init(-1000, Level.Parts.Num());
	LandImpacts.Init(FVector::ZeroVector, Level.Parts.Num());
	LockTimes.Init(-1000, Level.Parts.Num());
	for (const FPuzzlePart& Part : Level.Parts)
	{
		BiasedShown.Add(Part.Gravity == EPuzzleGravity::Biased ? 1.f : 0.f);
	}
	for (int32 Index = 0; Index < Level.Parts.Num(); ++Index)
	{
		if (Device->IsLightPart(Level.Parts[Index].Id))
		{
			AddTrail(Index);
		}
	}
	JoltTime = -1000;
	ShownAssembled = State.Assembled;
	ShownGrown = State.Grown;
	ShownWrapped = State.Wrapped;
	bShownHatchesTurned = State.bHatchesTurned;
	GrowingSeed = INDEX_NONE;
	ShownPhase = State.CurrentPhase;
	CubeRotation = FQuat(FVector::UpVector, FMath::DegreesToRadians(ExhibitYaw)) * FPuzzleOrientation::Align(DirVector(State.FloorDir), FVector::DownVector);
	BiasRotation = FPuzzleOrientation::Align(FVector::UpVector, DirVector(State.BiasDir));
	UpdateShowcase(0);
	UpdateMarks(0);
	UpdateTransforms();
	UpdateColors();
	UpdateTrails(0);
	if (bExhibit)
	{
		Case->SetExhibit();
		Standing = Case->GetStandingRotation(FRotator(0, -Case->GetViewYaw(), 0).RotateVector(ExhibitFront));
		// 외장을 잠깐 다 붙여서 크기를 재고 되돌린다.
		Case->SetSteps(UCubeCaseComponent::NumSteps);
		Case->SetOpen(1);
		Case->Animate(0, 0, 1);
		FinishedBox = Case->GetExhibitBox(Standing);
		Case->SetSteps(0);
		Case->SetOpen(0);
		Case->Animate(0, 0, 0);
		Settling = ExhibitSettle;
		TInlineComponentArray<ULightComponent*> Lights(this);
		for (ULightComponent* Light : Lights)
		{
			Light->bAffectsWorld = false;	// 진열장의 조명만 받는다.
			Light->MarkRenderStateDirty();
		}
	}
}

void AGravityCubeManager::SetExhibit(double Yaw, const FVector& FrontDirection)
{
	bExhibit = true;
	Volume = 0;
	ExhibitYaw = Yaw;
	ExhibitFront = FrontDirection;
}

void AGravityCubeManager::FinishExhibit(bool bAssemble)
{
	bExhibitFinished = true;
	const FPuzzleLevel& Level = Session.GetLevel();
	ShownPhase = Level.NumPhases;
	for (int32 Index = 0; Index < Level.Parts.Num(); ++Index)
	{
		if (Level.Parts[Index].Slot.IsSet())
		{
			ShownAssembled[Index] = true;
			ShownWrapped[Index] = false;
			ShownCells[Index] = FVector(Level.Parts[Index].Slot.GetValue());
		}
	}
	ClearStart = 0;
	ClearTime = bAssemble ? 0.01f : GetClearFinaleTime() + OpenSeconds;
	Settling = ExhibitSettle;
	SetExhibitActive(true);
}

void AGravityCubeManager::SetExhibitActive(bool bActive)
{
	SetActorTickEnabled(bActive);
	Device->SetComponentTickEnabled(bActive);
}

FBox AGravityCubeManager::GetExhibitBox(bool bFinished) const
{
	if (!bFinished)
	{
		const FVector Half = GetHalfSize() - CellSize;
		return FBox(-Half, Half).TransformBy(FTransform(CubeRotation));
	}
	const FVector Core = Standing.RotateVector(GetHalfSize() - CellSize).GetAbs();
	return FinishedBox + FBox(-Core, Core);
}

void AGravityCubeManager::TickExhibit(float DeltaSeconds)
{
	const float End = GetClearFinaleTime() + OpenSeconds;
	if (bExhibitFinished && ClearTime < End)
	{
		ClearTime = FMath::Min(ClearTime + DeltaSeconds * ExhibitSpeed, End);
	}
	else if (Settling <= 0)
	{
		if (!bExhibitFinished || IsHidden())
		{
			SetExhibitActive(false);
			return;
		}
		Case->Animate(DeltaSeconds, Device->GetBeat(), Open);
		CubeRoot->SetRelativeRotation(Standing * Case->GetCubeTumble());
		return;
	}
	else
	{
		Settling -= DeltaSeconds;
	}
	PhaseTime += DeltaSeconds;
	Entrance = 1;
	UpdateShowcase(DeltaSeconds);
	UpdateTransforms();
	UpdateColors();
	UpdateTrails(DeltaSeconds);
	UpdateWater(DeltaSeconds);
	UpdateBubbles(DeltaSeconds);
	UpdateSeaScene(DeltaSeconds);
	HideLooseThings();
	FadeExhibitColors(static_cast<float>(1.0 - GetExhibitAlpha()));
}

void AGravityCubeManager::HideLooseThings()
{
	for (USceneComponent* Flow : {static_cast<USceneComponent*>(Water), static_cast<USceneComponent*>(Bubbles)})
	{
		if (Flow)
		{
			Flow->SetVisibility(false, true);
		}
	}
	if (bExhibitFinished)
	{
		return;
	}
	// 테두리가 없으니 큐브에 면으로 닿지 않는 조각은 허공에 뜨고, 아래에 붙은 조각은 선반을 뚫는다.
	const FVector Core = GetHalfSize() - CellSize;
	const double Bottom = -CubeRotation.RotateVector(Core).GetAbs().Z;
	for (const TArray<TObjectPtr<UStaticMeshComponent>>* Meshes : {&PartMeshes, &BumpMeshes, &HatchBases})
	{
		for (UStaticMeshComponent* Mesh : *Meshes)
		{
			if (!Mesh)
			{
				continue;
			}
			const FVector Place = Mesh->GetRelativeLocation();
			const int32 NumOutside = (FMath::Abs(Place.X) > Core.X) + (FMath::Abs(Place.Y) > Core.Y) + (FMath::Abs(Place.Z) > Core.Z);
			if (NumOutside > 1 || CubeRotation.RotateVector(Place).Z < Bottom)
			{
				Mesh->SetVisibility(false, true);
			}
		}
	}
	for (UStaticMeshComponent* Outline : StepOutlines)
	{
		if (Outline)
		{
			Outline->SetVisibility(false, true);
		}
	}
	for (const FPuzzleTrail& Trail : Trails)
	{
		for (UStaticMeshComponent* Glow : Trail.Glows)
		{
			Glow->SetVisibility(false);
		}
		Trail.Light->SetVisibility(false);
	}
}

void AGravityCubeManager::FadeExhibitColors(float Amount)
{
	if (FadedColors.IsEmpty())
	{
		TInlineComponentArray<UStaticMeshComponent*> Shapes(this);
		for (const UStaticMeshComponent* Shape : Shapes)
		{
			UMaterialInstanceDynamic* Material = Cast<UMaterialInstanceDynamic>(Shape->GetMaterial(0));
			for (const TCHAR* Parameter : {TEXT("Color"), TEXT("MossColor")})
			{
				FLinearColor Color;
				if (Material && Material->GetVectorParameterValue(FMaterialParameterInfo(Parameter), Color))
				{
					FadedColors.Add({Material, Parameter, Color, Color});
				}
			}
		}
	}
	for (FFadedColor& Each : FadedColors)
	{
		UMaterialInstanceDynamic* Material = Each.Material.Get();
		FLinearColor Now;
		if (!Material || !Material->GetVectorParameterValue(FMaterialParameterInfo(Each.Parameter), Now))
		{
			continue;
		}
		if (!Now.Equals(Each.Shown, 1.e-4f))
		{
			Each.Original = Now;	// 그사이 제 색으로 다시 칠해졌다.
		}
		const float Gray = Each.Original.GetLuminance();
		const FLinearColor Goal = FMath::Lerp(Each.Original, FLinearColor(Gray, Gray, Gray, Each.Original.A), ExhibitGray * Amount) * FMath::Lerp(1.f, ExhibitDim, Amount);
		if (!Now.Equals(Goal, 1.e-4f))
		{
			Material->SetVectorParameterValue(Each.Parameter, Goal);
		}
		Each.Shown = Goal;
	}
}

FLinearColor AGravityCubeManager::GetPartColor(int32 PartIndex) const
{
	return FMath::Lerp(Brass, Blue, BiasedShown[PartIndex]);
}

void AGravityCubeManager::AddTrail(int32 PartIndex)
{
	FPuzzleTrail& Trail = Trails.AddDefaulted_GetRef();
	Trail.PartIndex = PartIndex;
	const auto AddGlow = [this, PartIndex]
	{
		UStaticMeshComponent* Glow = PuzzleVisuals::AddMesh(BallMesh, CubeRoot, FTransform(CellToLocal(ShownCells[PartIndex])), GlowMaterial, FLinearColor::Black, {});
		Glow->SetCastShadow(false);
		return Glow;
	};
	for (int32 Index = 0; Index < NumTrailGlows; ++Index)
	{
		Trail.Glows.Add(AddGlow());
	}
	for (int32 Index = 0; Index < NumTrailSparks; ++Index)
	{
		Trail.Sparks.Add(AddGlow());
	}
	Trail.SparkVelocities.Init(FVector::ZeroVector, NumTrailSparks);
	Trail.SparkTimes.Init(-1000, NumTrailSparks);

	// 지나가는 면을 비춘다.
	Trail.Light = NewObject<UPointLightComponent>(this);
	Trail.Light->SetMobility(EComponentMobility::Movable);
	Trail.Light->SetupAttachment(CubeRoot);
	Trail.Light->SetAttenuationRadius(CellSize * 3.5f);
	Trail.Light->SetCastShadows(false);
	Trail.Light->RegisterComponent();
}

void AGravityCubeManager::UpdateTrails(float DeltaSeconds)
{
	const double Now = GetWorld()->GetTimeSeconds();
	for (FPuzzleTrail& Trail : Trails)
	{
		const UStaticMeshComponent* Part = PartMeshes[Trail.PartIndex];
		const bool bVisible = Part->IsVisible();
		const bool bAssembled = ShownAssembled[Trail.PartIndex];
		const FVector Head = Part->GetRelativeLocation();
		const FLinearColor Color = GetPartColor(Trail.PartIndex);
		const FVector Moved = Head - Trail.Glows[0]->GetRelativeLocation();
		const float Breath = 1.f + 0.18f * FMath::Sin(Now * 3.1);

		for (int32 Index = 0; Index < NumTrailGlows; ++Index)
		{
			UStaticMeshComponent* Glow = Trail.Glows[Index];
			const FVector Goal = Index ? Trail.Glows[Index - 1]->GetRelativeLocation() : Head;
			Glow->SetRelativeLocation(Index && DeltaSeconds > 0 ? FMath::VInterpTo(Glow->GetRelativeLocation(), Goal, DeltaSeconds, TrailFollowSpeed) : Goal);
			const float Left = 1.f - static_cast<float>(Index) / NumTrailGlows;
			// 멈춰 있으면 꼬리가 머리에 겹치므로 끈다.
			Glow->SetVisibility(bVisible && (Index == 0 || FVector::Dist(Glow->GetRelativeLocation(), Head) > 1.5));
			Glow->SetRelativeScale3D(FVector(CellSize * (Index ? 0.75f * FMath::Pow(Left, 0.7f) : 1.25f * Breath) / 100.f));
			SetColor(Glow, Color * (Index ? 1.5f * Left * Left : bAssembled ? 0.35f : 0.7f));
		}

		if (bVisible && Moved.Size() > 0.3 && Now - Trail.LastSparkTime > SparkInterval)
		{
			const int32 Index = Trail.NextSpark;
			Trail.NextSpark = (Index + 1) % NumTrailSparks;
			Trail.LastSparkTime = Now;
			Trail.SparkTimes[Index] = Now;
			Trail.SparkVelocities[Index] = FMath::VRand() * FMath::FRandRange(4.0, 13.0) + Moved.GetSafeNormal() * 6.0;
			Trail.Sparks[Index]->SetRelativeLocation(Head - Moved * FMath::FRand() + FMath::VRand() * 2.5);
		}
		for (int32 Index = 0; Index < NumTrailSparks; ++Index)
		{
			const double Age = (Now - Trail.SparkTimes[Index]) / SparkSeconds;
			UStaticMeshComponent* Spark = Trail.Sparks[Index];
			Spark->SetVisibility(Age < 1.0);
			if (Age < 1.0)
			{
				Spark->AddRelativeLocation(Trail.SparkVelocities[Index] * DeltaSeconds * (1.0 - Age));
				Spark->SetRelativeScale3D(FVector(2.4 * (1.0 - 0.6 * Age) / 100.0));
				SetColor(Spark, FMath::Lerp(FLinearColor(3.f, 3.f, 3.f), Color * 3.f, static_cast<float>(FMath::Min(Age * 2.5, 1.0))) * static_cast<float>(FMath::Square(1.0 - Age)));
			}
		}
		Trail.Light->SetRelativeLocation(Head);
		Trail.Light->SetLightColor(Color);
		Trail.Light->SetIntensity(bVisible && !bAssembled ? 26.f * Breath + 5.f * FMath::Min(Moved.Size() / FMath::Max(DeltaSeconds, 0.001f) / 10.0, 10.0) : 0.f);
	}
}

void AGravityCubeManager::UpdateWater(float DeltaSeconds)
{
	if (!Water)
	{
		return;
	}
	FPuzzleState State = Session.GetState();
	State.CurrentPhase = ShownPhase;
	State.Assembled = ShownAssembled;
	State.Grown = ShownGrown;
	for (int32 Index = 0; Index < ShownCells.Num(); ++Index)
	{
		const FVector& Cell = ShownCells[Index];
		// 움직이는 편향 부품은 물을 그냥 지나가고, 멈춰야 둑이 된다.
		State.PartCells[Index] = Landed[Index] ? FIntVector(FMath::RoundToInt32(Cell.X), FMath::RoundToInt32(Cell.Y), FMath::RoundToInt32(Cell.Z)) : FIntVector(-1);
	}
	// 바닥 면이 아래를 볼 때만 흐르고, 기울이면 잦아든다.
	const double Tilt = FMath::RadiansToDegrees(FMath::Acos(FMath::Clamp(-CubeRotation.RotateVector(DirVector(State.FloorDir)).Z, -1.0, 1.0)));
	const bool bFlows = ShownPhase < Session.GetLevel().NumPhases;
	const FPuzzleSpring* Spring = Session.GetLevel().FindSpring(ShownPhase);
	Water->ShowSpring(ShownPhase, bFlows ? (ShownPhase > 0 ? FMath::Clamp(PhaseTime / AppearSeconds, 0.f, 1.f) : 1.f) : 0.f, !Spring || Session.GetLevel().IsOpen(*Spring, ShownAssembled), DeltaSeconds);
	Water->Flow(bFlows ? FPuzzleSolver::FindWater(Session.GetLevel(), State) : TArray<FIntVector>(), State.FloorDir, 1.0 - FMath::SmoothStep(6.0, 24.0, Tilt), DeltaSeconds);
	Device->SetWetCells(Water->GetWetCells());
}

void AGravityCubeManager::UpdateBubbles(float DeltaSeconds)
{
	if (!Bubbles)
	{
		return;
	}
	const bool bShown = ShownPhase < Session.GetLevel().NumPhases;
	Bubbles->ShowVents(ShownPhase, bShown ? (ShownPhase > 0 ? FMath::Clamp(PhaseTime / AppearSeconds, 0.f, 1.f) : 1.f) : 0.f, CubeRoot->GetRelativeRotation().UnrotateVector(FVector::UpVector), DeltaSeconds);
	for (int32 Index = 0; Index < PartMeshes.Num(); ++Index)
	{
		// 단계가 끝나 사라진 받침의 방울도 함께 터진다.
		Bubbles->ShowWrap(Index, PartMeshes[Index]->GetRelativeLocation(), ShownWrapped[Index] && Session.GetLevel().IsActive(Index, ShownPhase), DeltaSeconds);
	}
	Device->SetWetCells(Bubbles->GetVentCells());
}

void AGravityCubeManager::UpdateSeaScene(float DeltaSeconds)
{
	if (!SeaScene)
	{
		return;
	}
	const FPuzzleLevel& Level = Session.GetLevel();
	FSeaView View;
	for (int32 Index = 0; Index < PartMeshes.Num(); ++Index)
	{
		if (ShownAssembled[Index])
		{
			View.FilledOuts.Add(GetSurfaceOut(Level.Parts[Index].Slot.GetValue()));
		}
		else if (Level.IsActive(Index, ShownPhase))
		{
			View.Occupied.Add(PartMeshes[Index]->GetRelativeLocation());
		}
	}
	for (int32 Index = 0; Index < BumpMeshes.Num(); ++Index)
	{
		if (Level.Bumps[Index].Phase == ShownPhase && (BumpHeights[Index] > 0 || Level.Bumps[Index].bHatch))
		{
			View.Occupied.Add(CellToLocal(FVector(Level.Bumps[Index].Cell)));
		}
	}
	if (Bubbles)
	{
		View.Occupied.Append(Bubbles->GetVentCells());
	}
	View.CubeRotation = CubeRoot->GetRelativeRotation().Quaternion();
	if (const APlayerCameraManager* Camera = UGameplayStatics::GetPlayerCameraManager(this, 0))
	{
		View.ToCamera = Camera->GetCameraLocation() - GetActorLocation();
	}
	View.bCleared = ClearTime > 0;
	View.bBare = bExhibit;
	SeaScene->UpdateScene(View, Device->GetBeat(), DeltaSeconds);
}

UMaterialInterface* AGravityCubeManager::GetCoreMaterial() const
{
	const FSeaBody* Body = GetSeaBody();
	return Body ? SeaMaterials[Body->Material].Get() : GetCube().IsStone() ? StoneMaterial.Get() : MetalMaterial.Get();
}

const FSeaBody* AGravityCubeManager::GetSeaBody() const
{
	return GetCube().Theme == EPuzzleTheme::Sea ? &SeaBody::Get(GetCube().Sea) : nullptr;
}

FVector AGravityCubeManager::GetSurfaceOut(const FIntVector& Cell) const
{
	const FPuzzleLevel& Level = Session.GetLevel();
	for (const EPuzzleDir Dir : AllPuzzleDirs)
	{
		// 구멍이면 바깥으로 뚫린 쪽, 겉의 칸이면 몸통의 반대쪽이다.
		if (Level.IsCore(Cell) ? !Level.IsCore(Cell + PuzzleDirToVector(Dir)) : Level.IsCore(Cell - PuzzleDirToVector(Dir)))
		{
			return DirVector(Dir);
		}
	}
	return FVector::UpVector;
}

void AGravityCubeManager::AddHatch(int32 PartIndex)
{
	const FPuzzlePart& Part = Session.GetLevel().Parts[PartIndex];
	FPuzzleHatch& Hatch = Hatches.AddDefaulted_GetRef();
	Hatch.PartIndex = PartIndex;
	for (const EPuzzleDir Dir : AllPuzzleDirs)
	{
		if (!Session.GetLevel().IsCore(Part.Slot.GetValue() + PuzzleDirToVector(Dir)))
		{
			const FVector Out = DirVector(Dir);
			const FVector Center = CellToLocal(FVector(Part.Slot.GetValue()) + Out * 0.5);
			const FQuat Facing = FPuzzleOrientation::Align(FVector::UpVector, Out);
			for (const double Turn : {0.0, UE_DOUBLE_PI})
			{
				Hatch.Doors.Add(AddMesh(HatchDoorMesh, CubeRoot, Center, FVector(CellSize), Steel, HatchFinish));
				Hatch.Doors.Last()->SetRelativeRotation(Facing * FQuat(FVector::UpVector, Turn));
			}
			Hatch.Lock = AddMesh(PadlockMesh, CubeRoot, Center, FVector(CellSize), GravityColor(Part.GetSlotGravity()), HatchFinish);
			Hatch.Lock->SetRelativeRotation(Facing);
			Hatch.Center = Center;
		}
	}
	// 부품에도 같은 자물쇠를 채워서, 아직 넣을 수 없다는 것을 부품만 봐도 알게 한다. 중력이 바뀔 부품이면 바뀔 색으로 빛난다.
	const bool bTurns = !Part.TurnedBy.IsNone();
	Hatch.Band = AddMesh(LockBandMesh, PartMeshes[PartIndex], FVector::ZeroVector, FVector(100), bTurns ? GravityColor(Part.GetSlotGravity()) : Steel, bTurns ? SlotFinish : HatchFinish);
}

void AGravityCubeManager::UpdateHatches()
{
	for (FPuzzleHatch& Hatch : Hatches)
	{
		const bool bLocked = IsSlotLocked(Hatch.PartIndex);
		Hatch.Open = FMath::FInterpConstantTo(Hatch.Open, bLocked ? 0.f : 1.f, GetWorld()->GetDeltaSeconds(), 1.f / HatchSeconds);
		// 자물쇠가 먼저 풀리고, 두 짝이 양옆으로 밀려 들어간다.
		const double Unlocked = FMath::Clamp(Hatch.Open / 0.4, 0.0, 1.0);
		const double Slid = FMath::SmoothStep(0.3, 1.0, static_cast<double>(Hatch.Open));
		const double Scale = CellSize / 100.0;
		for (UStaticMeshComponent* Door : Hatch.Doors)
		{
			Door->SetVisibility(Slid < 1.0);
			Door->SetRelativeLocation(Hatch.Center + Door->GetRelativeRotation().RotateVector(FVector(40.0 * Scale * Slid, 0, 0)));
			Door->SetRelativeScale3D(FVector(FMath::Max(1.0 - Slid, 0.01), 1, 1) * Scale);
		}
		Hatch.Lock->SetVisibility(Unlocked < 1.0);
		Hatch.Lock->SetRelativeScale3D(FVector(FMath::Max(1.0 - Unlocked, 0.01) * Scale));
		Hatch.Band->SetVisibility(Unlocked < 1.0 && PartMeshes[Hatch.PartIndex]->IsVisible());
		Hatch.Band->SetRelativeScale3D(FVector(FMath::Max(1.0 - Unlocked, 0.01)));
	}
}

bool AGravityCubeManager::IsSlotLocked(int32 PartIndex) const
{
	const FPuzzlePart& Part = Session.GetLevel().Parts[PartIndex];
	return Part.Slot.IsSet() && Part.Phase <= ShownPhase && !Session.GetLevel().IsSlotOpen(PartIndex, ShownPhase, ShownAssembled);
}

UStaticMesh* AGravityCubeManager::GetPartMesh(const FPuzzlePart& Part) const
{
	// 일반 부품은 둥글거나 네모난 모양, 편향 부품은 끝이 뾰족한 모양으로 구분한다.
	if (!Part.Slot.IsSet())
	{
		return BlockMesh;
	}
	return Device->GetPartMesh(Device->FindMechanism(Part.Id));
}

UStaticMeshComponent* AGravityCubeManager::AddCoreBlock(const FIntVector& Cell)
{
	const FSeaBody* Body = GetSeaBody();
	const FTransform Transform(Body ? SeaBody::GetFacing(GetCube().Sea, Cell) : FQuat::Identity, CellToLocal(FVector(Cell)), FVector(CellSize * 0.995 / 100));
	UStaticMeshComponent* Block = PuzzleVisuals::AddMesh(Body ? SeaMeshes[Body->CoreMesh].Get() : CoreMesh.Get(), CubeRoot, Transform, GetCoreMaterial(), Body ? SeaBody::GetColor(GetCube(), Cell) : GetCube().Color, Body ? Body->Finish : GetCube().IsStone() ? StoneFinish : CoreFinish);
	// 솔질 결이나 돌의 무늬가 옆 칸으로 이어지게 한다.
	CastChecked<UMaterialInstanceDynamic>(Block->GetMaterial(0))->SetVectorParameterValue(TEXT("Offset"), FLinearColor(Cell.X, Cell.Y, Cell.Z));
	if (Body && Body->bNacre)
	{
		CastChecked<UMaterialInstanceDynamic>(Block->GetMaterial(0))->SetScalarParameterValue(TEXT("Nacre"), 1);
		CastChecked<UMaterialInstanceDynamic>(Block->GetMaterial(0))->SetVectorParameterValue(TEXT("MossColor"), NacreColor);
	}
	if (Body && Body->bMarble)
	{
		CastChecked<UMaterialInstanceDynamic>(Block->GetMaterial(0))->SetScalarParameterValue(TEXT("Vein"), 1);
		CastChecked<UMaterialInstanceDynamic>(Block->GetMaterial(0))->SetVectorParameterValue(TEXT("MossColor"), MarbleMossColor);
	}
	return Block;
}

void AGravityCubeManager::BuildCore()
{
	const FPuzzleLevel& Level = Session.GetLevel();
	for (int32 X = 0; X < Level.GridSize.X; ++X)
	{
		for (int32 Y = 0; Y < Level.GridSize.Y; ++Y)
		{
			for (int32 Z = 0; Z < Level.GridSize.Z; ++Z)
			{
				const FIntVector Cell(X, Y, Z);
				const bool bIsSlot = Level.Parts.ContainsByPredicate([&Cell](const FPuzzlePart& Part) { return Part.Slot == Cell; });
				if (Level.IsCore(Cell) && !bIsSlot)
				{
					// 칸 사이의 틈이 겉면의 칸 수를 보여준다.
					CoreMeshes.Add(AddCoreBlock(Cell));
					CoreColors.Add(GetSeaBody() ? SeaBody::GetColor(GetCube(), Cell) : GetCube().Color);
				}
			}
		}
	}
}

void AGravityCubeManager::RequestTurn(EPuzzleTurn Turn, bool bTurnBias, double CameraYawDegrees)
{
	NoticeUntil = 0;	// 이미 따라 한 힌트가 남지 않게 한다.
	Request({ERequestType::Turn, Turn, bTurnBias, CameraYawDegrees});
}

void AGravityCubeManager::RequestUndo()
{
	NoticeUntil = 0;
	Request({ERequestType::Undo});
}

void AGravityCubeManager::RequestReset()
{
	NoticeUntil = 0;
	Request({ERequestType::Reset});
}

bool AGravityCubeManager::BeginDrag(EPuzzleTurn Turn, bool bTurnBias, double CameraYawDegrees)
{
	const bool bChangeTurn = Stage == EStage::Dragging;
	if ((!bChangeTurn && !IsIdle()) || Session.IsCleared())
	{
		return false;
	}
	NoticeUntil = 0;
	if (bTurnBias && !CheckBiasUsable())
	{
		return false;
	}
	Drag = {ERequestType::Turn, Turn, bTurnBias, CameraYawDegrees};
	DragAngle = 0;
	DragSpeed = 0;
	bDragCommitted = false;
	if (!bChangeTurn)
	{
		TurnStart = CubeRotation;
		BiasStart = BiasRotation;
	}
	Stage = EStage::Dragging;
	return true;
}

void AGravityCubeManager::SetDragAngle(double Degrees)
{
	if (Stage != EStage::Dragging)
	{
		return;
	}
	DragAngle = FMath::Clamp(Degrees, -90.0, 90.0);
	bDragCommitted = FMath::Abs(DragAngle) >= (bDragCommitted ? DragReleaseDegrees : DragCommitDegrees);
}

void AGravityCubeManager::TickDrag(float DeltaSeconds)
{
	const double Shown = bDragCommitted ? FMath::Lerp(DragAngle, FMath::Sign(DragAngle) * 90.0, DragPull) : DragAngle;
	const FVector Axis = FPuzzleOrientation::MakeTurn(Drag.Turn, Drag.CameraYawDegrees).GetRotationAxis();
	const FQuat Turned(Axis, FMath::DegreesToRadians(Shown));
	// 편향 자세는 큐브 기준이다.
	const FQuat CubeGoal = Drag.bTurnBias ? TurnStart : Turned * TurnStart;
	const FQuat BiasGoal = Drag.bTurnBias ? TurnStart.Inverse() * Turned * TurnStart * BiasStart : BiasStart;
	const double Before = GetDraggedRadians();
	CubeRotation = FollowHeavily(CubeRotation, CubeGoal, DeltaSeconds);
	BiasRotation = FollowHeavily(BiasRotation, BiasGoal, DeltaSeconds);
	DragSpeed = DeltaSeconds > 0 ? FMath::Max(GetDraggedRadians() - Before, 0.0) / DeltaSeconds : 0;
}

double AGravityCubeManager::GetDraggedRadians() const
{
	return Drag.bTurnBias ? BiasStart.AngularDistance(BiasRotation) : TurnStart.AngularDistance(CubeRotation);
}

void AGravityCubeManager::EndDrag()
{
	if (Stage != EStage::Dragging)
	{
		return;
	}
	Stage = EStage::Idle;
	if (bDragCommitted)
	{
		const double Shown = GetDraggedRadians();
		if (DragAngle < 0)
		{
			Drag.Turn = FPuzzleOrientation::Opposite(Drag.Turn);
		}
		CubeRotation = TurnStart;
		BiasRotation = BiasStart;
		Execute(Drag);
		if (Stage == EStage::Turning)
		{
			TurnProgress = FMath::Min(Shown / UE_DOUBLE_HALF_PI, 1.0);
			StageDuration = FitTurnToBeat(TurnSeconds * FMath::Lerp(1.f, 0.5f, TurnProgress));
			// 놓는 순간의 빠르기를 이어받아 멈칫하지 않게 한다.
			TurnLaunch = FMath::Clamp(DragSpeed * StageDuration * LatchPoint / FMath::Max(UE_DOUBLE_HALF_PI - Shown, 0.01), 0.0, 3.0);
		}
		return;
	}
	Events.Reset();
	NextEvent = 0;
	TurnDelta = TurnStart * CubeRotation.Inverse();
	BiasDelta = BiasStart * BiasRotation.Inverse();
	StartTurning(RestoreSeconds);
}

bool AGravityCubeManager::TraceCube(const FVector& Origin, const FVector& Direction, FVector& OutNormal) const
{
	// 유리 상자보다 안쪽에 보이는 몸통이 먼저다. 몸통을 비껴가면 유리 면으로 본다.
	for (const double Shell : {CellSize * 1.0, 0.0})
	{
		const FVector Half = CubeRotation.RotateVector(GetHalfSize() - Shell).GetAbs();
		FVector Point;
		float Time = 0;
		if (FMath::LineExtentBoxIntersection(FBox(GetActorLocation() - Half, GetActorLocation() + Half), Origin, Origin + Direction * TraceLength, FVector::ZeroVector, Point, OutNormal, Time))
		{
			return true;
		}
	}
	return false;
}

FVector AGravityCubeManager::GetFaceCenter(const FVector& Normal) const
{
	return Normal * FVector::DotProduct(CubeRotation.UnrotateVector(Normal).GetAbs(), GetHalfSize());
}

FVector AGravityCubeManager::GetHalfSize() const
{
	return FVector(Session.GetLevel().GridSize) * CellSize * 0.5;
}

FVector AGravityCubeManager::GetBiasAxis() const
{
	return CubeRotation.RotateVector(DirVector(Session.GetState().BiasDir));
}

bool AGravityCubeManager::TraceBiasArrow(const FVector& Origin, const FVector& Direction) const
{
	if (!Session.GetLevel().NeedsBias(ShownPhase, ShownAssembled))
	{
		return false;
	}
	const FVector Axis = GetBiasAxis();
	const FVector Base = GetActorLocation() + GetFaceCenter(Axis);
	FVector OnRay, OnArrow;
	FMath::SegmentDistToSegmentSafe(Origin, Origin + Direction * TraceLength, Base, Base + Axis * ArrowLength, OnRay, OnArrow);
	if (FVector::Dist(OnRay, OnArrow) > ArrowGrabRadius)
	{
		return false;
	}
	// 몸통 뒤에 가려진 화살표는 잡히지 않는다.
	const FVector Half = CubeRotation.RotateVector(GetHalfSize() - CellSize).GetAbs();
	FVector Point, Normal;
	float Time = 0;
	return !FMath::LineExtentBoxIntersection(FBox(GetActorLocation() - Half, GetActorLocation() + Half), Origin, OnRay, FVector::ZeroVector, Point, Normal, Time);
}

bool AGravityCubeManager::CheckBiasUsable()
{
	const FPuzzleState& State = Session.GetState();
	if (Session.GetLevel().NeedsBias(State.CurrentPhase, State.Assembled))
	{
		return true;
	}
	if (State.CurrentPhase >= Session.GetLevel().BiasUnlockPhase)
	{
		ShowNotice(LOCTEXT("BiasUnneeded", "지금은 움직일 파란 부품이 없습니다"));
		return false;
	}
	ShowNotice(FText::Format(LOCTEXT("BiasLocked", "중력 회전은 {0}단계부터 쓸 수 있습니다"), Session.GetLevel().BiasUnlockPhase + 1));
	return false;
}

void AGravityCubeManager::RequestRestart()
{
	NoticeUntil = 0;
	Request({ERequestType::Restart});
}

void AGravityCubeManager::Request(const FRequest& NewRequest)
{
	if (Stage == EStage::Idle)
	{
		Execute(NewRequest);
	}
	else
	{
		Pending = NewRequest;
	}
}

void AGravityCubeManager::Execute(const FRequest& NewRequest)
{
	switch (NewRequest.Type)
	{
	case ERequestType::Turn:
		ExecuteTurn(NewRequest);
		break;
	case ERequestType::Undo:
		if (Session.Undo())
		{
			StartRestore();
		}
		break;
	case ERequestType::Restart:
		Session.Restart();
		StartRestore();
		break;
	case ERequestType::Reset:
		if (Session.ResetPhase())
		{
			StartRestore();
		}
		break;
	}
}

void AGravityCubeManager::ExecuteTurn(const FRequest& NewRequest)
{
	if (Session.IsCleared())
	{
		return;
	}
	const FQuat Turn = FPuzzleOrientation::MakeTurn(NewRequest.Turn, NewRequest.CameraYawDegrees);
	const FPuzzleState& State = Session.GetState();
	Events.Reset();
	NextEvent = 0;

	if (NewRequest.bTurnBias)
	{
		if (!CheckBiasUsable())
		{
			return;
		}
		const FVector OldLocal = DirVector(State.BiasDir);
		const FVector NewWorld = Turn.RotateVector(CubeRotation.RotateVector(OldLocal));
		const EPuzzleDir NewDir = FPuzzleOrientation::ToLocalDir(CubeRotation, NewWorld);
		if (!Session.TryMove({EPuzzleMoveKind::RotateBias, NewDir}, &Events))
		{
			return;	// 화살표를 자기 축으로 돌린 경우
		}
		TurnHatches();
		TurnDelta = FQuat::Identity;
		BiasDelta = FPuzzleOrientation::Align(OldLocal, DirVector(NewDir));
	}
	else
	{
		const EPuzzleDir NewFloor = FPuzzleOrientation::ToLocalDir(Turn * CubeRotation, FVector::DownVector);
		if (NewFloor != State.FloorDir)
		{
			Session.TryMove({EPuzzleMoveKind::RotateCube, NewFloor}, &Events);
			TurnHatches();
		}
		TurnDelta = Turn;
		BiasDelta = FQuat::Identity;
	}
	StartTurning(TurnSeconds);
}

void AGravityCubeManager::TurnHatches()
{
	if (Session.GetLevel().HasHatch(ShownPhase))
	{
		bShownHatchesTurned = !bShownHatchesTurned;
		PlayEffect(GetSounds().Land, 0.4f, 1.7f);
	}
}

void AGravityCubeManager::StartRestore()
{
	const FPuzzleState& State = Session.GetState();
	Events.Reset();
	NextEvent = 0;
	ClearTime = 0;
	ClearStep = 0;
	Device->SetHush(0);
	LockTimes.Init(-1000, LockTimes.Num());
	LandTimes.Init(-1000, LandTimes.Num());
	TurnDelta = FPuzzleOrientation::Align(CubeRotation.RotateVector(DirVector(State.FloorDir)).GridSnap(1.0), FVector::DownVector);
	BiasDelta = FPuzzleOrientation::Align(BiasRotation.GetAxisZ().GridSnap(1.0), DirVector(State.BiasDir));
	ShownAssembled = State.Assembled;
	ShownGrown = State.Grown;
	ShownWrapped = State.Wrapped;
	bShownHatchesTurned = State.bHatchesTurned;
	GrowingSeed = INDEX_NONE;
	ShownPhase = State.CurrentPhase;
	UpdateColors();
	StartTurning(RestoreSeconds);
}

void AGravityCubeManager::StartTurning(float Duration)
{
	Stage = EStage::Turning;
	bLatched = false;
	bStageTimed = true;
	StageTime = 0;
	StageDuration = FitTurnToBeat(Duration);
	TurnProgress = 0;
	TurnLaunch = 0;
	TurnStart = CubeRotation;
	BiasStart = BiasRotation;
	CellsStart = ShownCells;
}

float AGravityCubeManager::FitToBeat(float Natural, double Step) const
{
	return Device->GetSecondsToBeat(FMath::Max(Natural - 0.5f * Step * Device->GetBeatSeconds(), Natural * MinHurry), Step);
}

float AGravityCubeManager::FitTurnToBeat(float Duration) const
{
	return FitToBeat(Duration * LatchPoint) / LatchPoint;
}

float AGravityCubeManager::GetMoveSeconds(const FPuzzleEvent& Move) const
{
	const float Distance = FVector(Move.To - Move.From).Size();
	return bGliding ? Distance / SweepSpeed + 0.5f * SweepStart : FMath::Sqrt(2.f * Distance / FallAcceleration);
}

void AGravityCubeManager::TimeStage()
{
	bStageTimed = true;
	if (Stage == EStage::Pausing)
	{
		StageDuration = GrowingSeed != INDEX_NONE ? FitToBeat(SeedPause) : AssemblePause;
		return;
	}
	// 첫 부품은 온 박자에 끼워서, 그때 시작하는 음악이 메트로놈을 그대로 이어받게 한다.
	const bool bStartsMusic = !Device->IsMusicPlaying() && Events.IsValidIndex(NextEvent) && Events[NextEvent].Type == EPuzzleEventType::PartAssembled;
	StageDuration = 0;
	for (const FPuzzleEvent& Event : FallingNow)
	{
		// 멀리 가는 부품이 먼저 멈추는 일은 없어서, 같은 줄의 부품끼리 겹치지 않는다.
		FallSeconds.Add(FitToBeat(GetMoveSeconds(Event), bStartsMusic ? 1.0 : 0.5));
		StageDuration = FMath::Max(StageDuration, FallSeconds.Last());
	}
}

void AGravityCubeManager::FinishTurning()
{
	CubeRotation = FPuzzleOrientation::Snap(TurnDelta * TurnStart);
	BiasRotation = FPuzzleOrientation::Snap(BiasDelta * BiasStart);
	PlayNextEvents();
}

void AGravityCubeManager::PlayNextEvents()
{
	FallingNow.Reset();
	FallSeconds.Reset();
	bStageTimed = false;
	StageTime = 0;
	if (GrowingSeed != INDEX_NONE)
	{
		ShownGrown[GrowingSeed] = true;
		GrowingSeed = INDEX_NONE;
	}
	if (NextEvent >= Events.Num())
	{
		Stage = EStage::Idle;
		return;
	}

	const FPuzzleLevel& Level = Session.GetLevel();
	const EPuzzleEventType Type = Events[NextEvent].Type;
	bGliding = Type == EPuzzleEventType::PartSwept || Type == EPuzzleEventType::PartFloated;
	if (bGliding)
	{
		while (Events.IsValidIndex(NextEvent) && Events[NextEvent].Type == Type)
		{
			const FPuzzleEvent& Event = Events[NextEvent++];
			FallingNow.Add(Event);
			Landed[Event.PartIndex] = false;
		}
		Stage = EStage::Falling;
		return;
	}
	if (Type == EPuzzleEventType::PartWrapped)
	{
		while (Events.IsValidIndex(NextEvent) && Events[NextEvent].Type == EPuzzleEventType::PartWrapped)
		{
			ShownWrapped[Events[NextEvent++].PartIndex] = true;
		}
		PlayEffect(BubbleSound, 0.8f);
		Stage = EStage::Pausing;
		return;
	}
	if (Type == EPuzzleEventType::PartPopped)
	{
		while (Events.IsValidIndex(NextEvent) && Events[NextEvent].Type == EPuzzleEventType::PartPopped)
		{
			const FPuzzleEvent& Event = Events[NextEvent++];
			ShownWrapped[Event.PartIndex] = false;
			PopTimes[Session.GetLevel().Bumps.IndexOfByPredicate([&](const FPuzzleBump& Bump) { return Bump.bUrchin && Bump.Phase == ShownPhase && Bump.Cell == Event.To; })] = GetWorld()->GetTimeSeconds();
		}
		PlayEffect(BubbleSound, 0.9f, 1.6f);
		Stage = EStage::Pausing;
		return;
	}
	if (Type == EPuzzleEventType::SeedGrown)
	{
		GrowingSeed = Events[NextEvent++].PartIndex;
		Stage = EStage::Pausing;
		return;
	}
	if (Events[NextEvent].Type == EPuzzleEventType::PartFell)
	{
		// 같은 중력으로 이어지는 낙하는 함께 보여준다.
		const EPuzzleGravity Gravity = Level.GetGravity(Events[NextEvent].PartIndex, ShownAssembled);
		while (Events.IsValidIndex(NextEvent) && Events[NextEvent].Type == EPuzzleEventType::PartFell
			&& Level.GetGravity(Events[NextEvent].PartIndex, ShownAssembled) == Gravity)
		{
			const FPuzzleEvent& Event = Events[NextEvent++];
			FallingNow.Add(Event);
			Landed[Event.PartIndex] = false;
		}
		Stage = EStage::Falling;
		return;
	}

	while (Events.IsValidIndex(NextEvent) && (Events[NextEvent].Type == EPuzzleEventType::PartAssembled || Events[NextEvent].Type == EPuzzleEventType::PhaseCompleted))
	{
		const FPuzzleEvent& Event = Events[NextEvent++];
		if (Event.Type == EPuzzleEventType::PartAssembled)
		{
			ShownAssembled[Event.PartIndex] = true;
			LockPart(Event.PartIndex);
			ShownWrapped[Event.PartIndex] = false;
		}
		else
		{
			ShownPhase = Event.Phase + 1;
			bShownHatchesTurned = false;
			PhaseTime = 0;
			if (ShownPhase < Level.NumPhases)
			{
				PlayNote();	// 방금 끼운 부품의 음 위에 한 음을 얹는다.
			}
			if (ShownPhase == Level.BiasUnlockPhase)
			{
				ShowNotice(LOCTEXT("BiasUnlocked", "중력 회전이 열렸습니다!"));
			}
		}
	}
	UpdateColors();
	Stage = EStage::Pausing;
}

void AGravityCubeManager::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (bExhibit)
	{
		TickExhibit(DeltaSeconds);
		return;
	}

	if ((Stage == EStage::Falling || Stage == EStage::Pausing) && !bStageTimed)
	{
		// 물이 닿아야 부품이 떠밀리고 씨앗이 자란다.
		const bool bWaits = GrowingSeed != INDEX_NONE ? !Water->HasReached(Session.GetLevel().Bumps[GrowingSeed].Cell)
			: FallingNow.ContainsByPredicate([this](const FPuzzleEvent& Event) { return Event.Type == EPuzzleEventType::PartSwept && !Water->HasReached(Event.From); });
		if (!bWaits)
		{
			TimeStage();
		}
	}
	else
	{
		StageTime += DeltaSeconds;
	}
	const bool bDone = bStageTimed && StageTime >= StageDuration;
	switch (Stage)
	{
	case EStage::Idle:
		if (Session.IsCleared())
		{
			TickClear(DeltaSeconds);
		}
		break;

	case EStage::Dragging:
		TickDrag(DeltaSeconds);
		break;

	case EStage::Turning:
	{
		const float Time = FMath::Min(StageTime / StageDuration, 1.f);
		const float Alpha = FMath::Lerp(TurnProgress, 1.f, LatchCurve(Time, TurnLaunch));
		if (!bLatched && Time >= LatchPoint)
		{
			bLatched = true;
			const bool bCubeTurned = !TurnDelta.IsIdentity(1.e-3);
			PlayEffect(bCubeTurned ? GetSounds().Turn : GetSounds().Bias, Events.IsEmpty() ? 0.5f : 1.f);
		}
		CubeRotation = FQuat::Slerp(FQuat::Identity, TurnDelta, Alpha) * TurnStart;
		BiasRotation = FQuat::Slerp(FQuat::Identity, BiasDelta, Alpha) * BiasStart;
		if (Events.IsEmpty())
		{
			// 되돌리기에서는 부품도 함께 제자리로 돌아간다. 일반 회전이면 위치가 같다.
			const FPuzzleState& State = Session.GetState();
			for (int32 Index = 0; Index < ShownCells.Num(); ++Index)
			{
				ShownCells[Index] = FMath::Lerp(CellsStart[Index], FVector(State.PartCells[Index]), FMath::Min(Alpha, 1.f));
			}
		}
		if (bDone)
		{
			FinishTurning();
		}
		break;
	}

	case EStage::Falling:
	{
		for (int32 Index = 0; Index < FallSeconds.Num(); ++Index)
		{
			const FPuzzleEvent& Event = FallingNow[Index];
			const float Share = FMath::Min(StageTime / FallSeconds[Index], 1.f);
			const FVector From(Event.From);
			const FVector To(Event.To);
			const double Moved = bGliding ? SweepDistance(Share * GetMoveSeconds(Event)) / FVector::Dist(From, To) : FMath::Square(Share);
			ShownCells[Event.PartIndex] = Share < 1.f ? FMath::Lerp(From, To, Moved) : To;
			if (!Landed[Event.PartIndex] && Share >= 1.f)
			{
				Landed[Event.PartIndex] = true;
				LandPart(Event);
			}
		}
		if (bDone)
		{
			PlayNextEvents();
		}
		break;
	}

	case EStage::Pausing:
		if (bDone)
		{
			PlayNextEvents();
		}
		break;
	}
	PhaseTime += DeltaSeconds;
	Entrance = FMath::Min(Entrance + DeltaSeconds / EntranceSeconds, 1.f);
	UpdateShowcase(DeltaSeconds);
	UpdateMarks(DeltaSeconds);
	UpdateTransforms();
	UpdateColors();
	UpdateTrails(DeltaSeconds);
	UpdateWater(DeltaSeconds);
	UpdateBubbles(DeltaSeconds);
	UpdateSeaScene(DeltaSeconds);

	if (Stage == EStage::Idle && Pending.IsSet())
	{
		const FRequest Next = Pending.GetValue();
		Pending.Reset();
		Execute(Next);
	}
}

void AGravityCubeManager::LandPart(const FPuzzleEvent& Fall)
{
	if (Session.GetLevel().Parts[Fall.PartIndex].Slot == Fall.To)
	{
		return;	// 맞물리는 연출이 대신한다.
	}
	if (Events.IsValidIndex(NextEvent) && Events[NextEvent].Type == EPuzzleEventType::PartWrapped && Events.ContainsByPredicate([&Fall](const FPuzzleEvent& Event) { return Event.Type == EPuzzleEventType::PartWrapped && Event.PartIndex == Fall.PartIndex; }))
	{
		return;	// 방울이 받아 준다.
	}
	if (Fall.Type == EPuzzleEventType::PartFloated && Events.IsValidIndex(NextEvent) && Events[NextEvent].Type == EPuzzleEventType::PartPopped)
	{
		return;	// 방울이 터지는 소리가 대신한다.
	}
	const FVector Path(Fall.To - Fall.From);
	const float Strength = (Fall.Type == EPuzzleEventType::PartFloated ? 0.4f : 1.f) * FMath::Sqrt(FMath::Min(Path.Size() / (Session.GetLevel().GridSize.GetMax() - 1), 1.0));
	LandTimes[Fall.PartIndex] = GetWorld()->GetTimeSeconds();
	LandImpacts[Fall.PartIndex] = Path.GetSafeNormal() * Strength;
	Jolt(CubeRotation.RotateVector(Path.GetSafeNormal()), Strength);
	PlayEffect(GetSounds().Land, 0.3f + 0.7f * Strength, FMath::Lerp(1.3f, 0.9f, Strength));
}

void AGravityCubeManager::LockPart(int32 PartIndex)
{
	LockTimes[PartIndex] = GetWorld()->GetTimeSeconds();
	const FPuzzleState& State = Session.GetState();
	const EPuzzleDir Dir = Session.GetLevel().Parts[PartIndex].GetSlotGravity() == EPuzzleGravity::Normal ? State.FloorDir : State.BiasDir;
	Jolt(CubeRotation.RotateVector(DirVector(Dir)) * (ShownWrapped[PartIndex] ? -1.0 : 1.0), 1.3f);
	PlayEffect(GetSounds().Lock);
	LastNote = LowestLockNote - 1;
	PlayNote(0.4f);
	if (Session.GetLevel().Parts.ContainsByPredicate([Id = Session.GetLevel().Parts[PartIndex].Id](const FPuzzlePart& Part) { return Part.TurnedBy == Id; }))
	{
		PlayEffect(GetSounds().Bias);	// 다른 부품의 중력이 바뀐다.
	}
}

void AGravityCubeManager::Jolt(const FVector& WorldDir, float Strength)
{
	JoltImpact = WorldDir * Strength;
	JoltTime = GetWorld()->GetTimeSeconds();
}

void AGravityCubeManager::TickClear(float DeltaSeconds)
{
	if (ClearTime == 0)
	{
		ClearStart = Device->GetSecondsToBeat(ClearDelay);
		ClearBeat = Device->GetBeat();
		ClearGap = 0;
		ClearGap = Device->GetBeatsToBar(ClearBeat + GetClearFinaleTime() / Device->GetBeatSeconds()) * 2.0;
		LastNote = LowestClearNote - 1;
		const APlayerCameraManager* Camera = UGameplayStatics::GetPlayerCameraManager(this, 0);
		Standing = Case->GetStandingRotation(-FRotator(0, (Camera ? Camera->GetCameraRotation().Yaw : 0) + Case->GetViewYaw(), 0).Vector());
	}
	ClearTime = FMath::Max((Device->GetBeat() - ClearBeat) * Device->GetBeatSeconds(), UE_SMALL_NUMBER);
	const float ClearInterval = GetClearInterval();
	const float Heard = ClearTime + 0.5f * FMath::Min(DeltaSeconds, 0.05f);	// 다음 프레임보다 지금이 박자에 가까우면 지금 낸다.
	const int32 NumNotes = SlotParts.Num() + FMath::RoundToInt32(ClearGap);	// 마디를 기다리는 동안에도 구멍을 다시 돌며 이어서 울린다.
	while (ClearStep < NumNotes && Heard >= ClearStart + ClearStep * ClearInterval)
	{
		LockTimes[SlotParts[ClearStep++ % SlotParts.Num()]] = GetWorld()->GetTimeSeconds();
		PlayNote();
	}
	while (ClearStep >= NumNotes && ClearStep < NumNotes + UCubeCaseComponent::NumSteps && Heard >= ClearStart + (CaseStart + ClearGap + 1 + ClearStep - NumNotes) * ClearInterval)
	{
		// 외장이 붙을 때마다 딱 걸리고, 여섯 음이 작게 한 번 더 올라간다.
		if (ClearStep++ == NumNotes)
		{
			LastNote = LowestCaseNote - 1;
		}
		PlayEffect(GetSounds().Lock, 0.4f);
		PlayNote(0.3f);
	}
	Device->SetHush(Heard < GetClearFinaleTime() ? 0.f : FMath::Clamp(2.f * (1.f - (ClearTime - GetClearFinaleTime()) / (HushSteps * ClearInterval)), 0.f, 1.f));
	if (Heard < GetClearFinaleTime())
	{
		return;
	}
	if (ClearStep == NumNotes + UCubeCaseComponent::NumSteps)
	{
		++ClearStep;
		PlayEffect(GetSounds().Land, 0.8f, 0.7f);
		Device->PlayChime();
	}
	ClearSpin = Case->GetSwayDegrees() * FMath::Sin((ClearTime - GetClearFinaleTime()) * ClearSwaySpeed);
}

void AGravityCubeManager::UpdateShowcase(float DeltaSeconds)
{
	if (ClearTime > 0)
	{
		const float ClearInterval = GetClearInterval();
		const float Step = (ClearTime - ClearStart) / ClearInterval;
		Stand = FMath::Clamp(ClearTime / (ClearStart + (CaseStart + ClearGap) * ClearInterval), 0.f, 1.f);
		CaseSteps = FMath::Clamp(Step - ClearGap - CaseStart, 0.f, static_cast<float>(UCubeCaseComponent::NumSteps));
		SetDown = FMath::Clamp((Step - ClearGap - SetDownStart) / (FinaleSteps - SetDownStart), 0.f, 1.f);
		Open = FMath::Clamp((ClearTime - GetClearFinaleTime()) / OpenSeconds, 0.f, 1.f);
	}
	else
	{
		const float Amount = DeltaSeconds / PutBackSeconds;
		Stand = FMath::Max(Stand - Amount, 0.f);
		CaseSteps = FMath::Max(CaseSteps - Amount * UCubeCaseComponent::NumSteps, 0.0);
		SetDown = FMath::Max(SetDown - Amount, 0.f);
		Open = FMath::Max(Open - Amount, 0.0);
		ClearSpin *= Stand;
	}
	Case->SetSteps(CaseSteps);
	Case->SetOpen(Open);
	Case->Animate(DeltaSeconds, Device->GetBeat(), Open);
	Device->SetShowcase(CaseSteps, Open);
	if (AWorkshopSet* Workshop = bExhibit ? nullptr : Cast<AWorkshopSet>(UGameplayStatics::GetActorOfClass(this, AWorkshopSet::StaticClass())))
	{
		Workshop->SetDim(Case->GetRoomDim(Open));
		Workshop->SetAway(Case->GetRoomAway(Open));
	}

	const float Alpha = FMath::SmoothStep(0.f, 1.f, Stand);
	const FVector Half = GetHalfSize();
	CageRoot->SetRelativeScale3D(FMath::Lerp(FVector::OneVector, (Half - CellSize + CaseMargin) / (Half + 1.0), static_cast<double>(Alpha)));
	// 진열장에서는 유리 상자를 빼고, 외장의 모서리 장식으로 쓰일 때만 보인다.
	CageRoot->SetVisibility((!bExhibit && Alpha < 1.f) || (Case->KeepsCage() && (!bExhibit || Alpha >= 1.f)), true);
	for (UStaticMeshComponent* Mesh : CageMeshes)
	{
		SetColor(Mesh, FMath::Lerp(GetFrameColor(GetCube()), CageBrass, Alpha));
	}
	for (UStaticMeshComponent* Mesh : GlassMeshes)
	{
		Mesh->SetVisibility(!bExhibit && Alpha < 0.9f);
	}
	// 퍼즐을 풀 때만 필요한 표시는 접는다.
	const FVector Marks(FMath::Max(1.f - Alpha, 0.001f));
	const bool bNeedsBias = Session.GetLevel().NeedsBias(ShownPhase, ShownAssembled);
	BiasShown = FMath::FInterpConstantTo(BiasShown, bNeedsBias ? 1.f : 0.f, DeltaSeconds, 1.f / BiasShowSeconds);
	BiasRoot->SetRelativeScale3D(Marks * FMath::Max(FMath::SmoothStep(0.f, 1.f, BiasShown), 0.001f));
	FloorRoot->SetRelativeScale3D(Marks);
	BiasRoot->SetVisibility(!bExhibit && Alpha < 1.f && BiasShown > 0, true);
	FloorRoot->SetVisibility(!bExhibit && Alpha < 1.f, true);
}

void AGravityCubeManager::UpdateMarks(float DeltaSeconds)
{
	// 도는 동안에는 다 돈 뒤의 자세에 맞춰 크기를 바꿔 간다.
	const bool bTurning = Stage == EStage::Turning;
	const bool bDragging = Stage == EStage::Dragging;
	const FQuat Cube = bTurning ? TurnDelta * TurnStart : bDragging ? TurnStart : CubeRotation;
	const FQuat Bias = bTurning ? BiasDelta * BiasStart : bDragging ? BiasStart : BiasRotation;
	const FVector FloorGoal = Cube.RotateVector(GetHalfSize()).GetAbs();
	const FVector BiasGoal = Bias.UnrotateVector(GetHalfSize()).GetAbs();
	FloorHalf = DeltaSeconds > 0 ? FMath::VInterpTo(FloorHalf, FloorGoal, DeltaSeconds, MarkSpeed) : FloorGoal;
	BiasHalf = DeltaSeconds > 0 ? FMath::VInterpTo(BiasHalf, BiasGoal, DeltaSeconds, MarkSpeed) : BiasGoal;

	// 앞의 둘은 X, 뒤의 둘은 Y를 따라 놓인 변이다.
	const auto PlaceFrame = [](const TArray<TObjectPtr<UStaticMeshComponent>>& Edges, double X, double Y, double Z, double Width)
	{
		for (int32 Edge = 0; Edge < 4; ++Edge)
		{
			const double Sign = Edge % 2 ? 1.0 : -1.0;
			const bool bAlongX = Edge < 2;
			Edges[Edge]->SetRelativeLocation(bAlongX ? FVector(0, Sign * Y, Z) : FVector(Sign * X, 0, Z));
			Edges[Edge]->SetRelativeScale3D(FVector(bAlongX ? X * 2 + Width : Width, bAlongX ? Width : Y * 2 + Width, Width) / 100.0);
		}
	};
	PlaceFrame(FloorMarks, FloorHalf.X + 5, FloorHalf.Y + 5, -FloorHalf.Z - 5, FloorMarkWidth);
	PlaceFrame(BiasMarks, BiasHalf.X - 6, BiasHalf.Y - 6, BiasHalf.Z + 2.5, BiasMarkWidth);
	BiasMarks[4]->SetRelativeLocation(FVector(0, 0, BiasHalf.Z + 10));
	BiasMarks[5]->SetRelativeLocation(FVector(0, 0, BiasHalf.Z + 23));
}

double AGravityCubeManager::GetPlayDistance() const
{
	return 340.0 + (Session.GetLevel().GridSize.GetMax() - 5) * 40.0;
}

double AGravityCubeManager::GetShowcaseHeight() const
{
	return Case->GetViewHeight();
}

double AGravityCubeManager::GetShowcaseAlpha() const
{
	return FMath::SmoothStep(0.0, 1.0, static_cast<double>(SetDown));
}

double AGravityCubeManager::GetShowcaseDistance() const
{
	return Case->GetViewDistance();
}

float AGravityCubeManager::GetClearInterval() const
{
	return Device->GetBeatSeconds() * 0.5;
}

float AGravityCubeManager::GetClearFinaleTime() const
{
	return ClearStart + (FinaleSteps + ClearGap) * GetClearInterval();
}

float AGravityCubeManager::GetGoldAlpha() const
{
	return ClearTime > 0 ? FMath::Clamp((ClearTime - GetClearFinaleTime()) / 0.8f, 0.f, 1.f) : 0.f;
}

float AGravityCubeManager::GetFlash(int32 PartIndex) const
{
	return FMath::Exp(-4.0 * (GetWorld()->GetTimeSeconds() - LockTimes[PartIndex]));
}

void AGravityCubeManager::SetVolume(float NewVolume)
{
	Volume = NewVolume;
	if (Device)
	{
		Device->SetVolume(Volume);
	}
	if (Water)
	{
		Water->SetVolume(Volume);
	}
}

void AGravityCubeManager::SetTicking(bool bTicking) const
{
	Device->SetTicking(bTicking);
}

void AGravityCubeManager::PlayEffect(USoundBase* Sound, float Loudness, float Pitch) const
{
	UGameplayStatics::PlaySound2D(this, Sound, Loudness * Volume, Pitch);
}

void AGravityCubeManager::PlayNote(float Loudness)
{
	LastNote = Device->GetChordNote(Device->GetBeat(), LastNote + 1);
	if (LastNote > HighestNote)
	{
		LastNote -= 12;
	}
	PlayEffect(GetSounds().Note, Loudness, FMath::Pow(2.f, (LastNote - SampledNote) / 12.f));
}

FVector AGravityCubeManager::CellToLocal(const FVector& Cell) const
{
	return (Cell - (FVector(Session.GetLevel().GridSize) - 1.0) * 0.5) * CellSize;
}

void AGravityCubeManager::UpdateTransforms()
{
	const FQuat DemoTurn = GetDemoTurn();
	const FQuat CubeDemo = Demo.bTurnBias ? FQuat::Identity : DemoTurn;
	const FQuat ShownBias = (Demo.bTurnBias ? CubeRotation.Inverse() * DemoTurn * CubeRotation : FQuat::Identity) * BiasRotation;
	const FQuat Shown = FQuat::Slerp(CubeDemo * CubeRotation, Standing, FMath::SmoothStep(0.0, 1.0, static_cast<double>(Stand)));
	CubeRoot->SetRelativeRotation(FQuat(FVector::UpVector, FMath::DegreesToRadians(ClearSpin)) * Shown * Case->GetCubeTumble());
	BiasRoot->SetRelativeRotation(ShownBias);
	CubeRoot->SetRelativeScale3D(FVector(FMath::InterpEaseOut(0.4, 1.0, static_cast<double>(Entrance), 3.0)));

	const double Now = GetWorld()->GetTimeSeconds();
	const double JoltAge = Now - JoltTime;
	const FVector Lowered(0, 0, bExhibit ? 0.0 : (AWorkshopSet::TableTop + Case->GetFootDepth()) * SetDown * SetDown);	// 점점 빨라지며 탁자에 닿는다.
	CubeRoot->SetRelativeLocation(Lowered + JoltImpact * 2.0 * FMath::Sin(JoltAge * 35.0) * FMath::Exp(-JoltAge * 12.0));

	const float PhaseAppear = ShownPhase > 0 ? FMath::Clamp(PhaseTime / AppearSeconds, 0.05f, 1.f) : 1.f;
	for (int32 Index = 0; Index < BumpMeshes.Num(); ++Index)
	{
		const FPuzzleBump& Bump = Session.GetLevel().Bumps[Index];
		if (Bump.bHatch)
		{
			// 커지는 대신 몸통에서 밀려 올라온다.
			const FVector Out = GetSurfaceOut(Bump.Cell);
			const FVector Base = CellToLocal(FVector(Bump.Cell));
			BumpMeshes[Index]->SetRelativeScale3D(FVector(CellSize * 0.9f / 100.f * PhaseAppear));
			BumpMeshes[Index]->SetRelativeLocation(Base - Out * CellSize * HatchRise * (1.0 - FMath::SmoothStep(0.f, 1.f, BumpHeights[Index])));
			BumpMeshes[Index]->SetRelativeRotation(FPuzzleOrientation::Align(FVector::UpVector, Out) * FQuat(FVector::UpVector, UE_DOUBLE_PI * BumpHeights[Index]));
			HatchBases[Index]->SetRelativeScale3D(FVector(CellSize * 0.9f / 100.f * PhaseAppear));
			continue;
		}
		// 방울을 터뜨린 성게는 잠깐 부푼다.
		const float Popped = Bump.bUrchin ? 1.f + 0.22f * FMath::Exp(-6.0 * (Now - PopTimes[Index])) + 0.015f * FMath::Sin(Now * 2.1 + Index) : 1.f;
		BumpMeshes[Index]->SetRelativeScale3D(FVector(CellSize * 0.9f / 100.f * PhaseAppear * Popped * FMath::Max(BumpHeights[Index], 0.01f)));
	}
	for (int32 Index = 0; Index < PartMeshes.Num(); ++Index)
	{
		const float Appear = Session.GetLevel().Parts[Index].Phase == ShownPhase ? PhaseAppear : 1.f;
		PartMeshes[Index]->SetRelativeScale3D(FVector(CellSize * 0.8f / 100.f * Appear * (1.f + 0.2f * GetFlash(Index))));
		if (!Session.GetLevel().Parts[Index].Slot.IsSet() && Stand > 0)
		{
			PartMeshes[Index]->SetRelativeScale3D(PartMeshes[Index]->GetRelativeScale3D() * FMath::Max(1.f - Stand * 1.5f, 0.f));	// 완성품에 쓰이지 않는 받침은 사라진다.
		}
		if (Bubbles)
		{
			PartMeshes[Index]->SetRelativeScale3D(PartMeshes[Index]->GetRelativeScale3D() * (1.0 - WrapShrink * Bubbles->GetWrap(Index)));
		}
		// 부딪힌 면에서 작게 튕긴다.
		const double LandAge = Now - LandTimes[Index];
		const FVector Bounce = LandImpacts[Index] * -0.15 * FMath::Abs(FMath::Sin(LandAge * 22.0)) * FMath::Exp(-LandAge * 11.0);
		PartMeshes[Index]->SetRelativeLocation(CellToLocal(ShownCells[Index] + Bounce));
		const FPuzzlePart& Part = Session.GetLevel().Parts[Index];
		if (ShownAssembled[Index])
		{
			// 구멍에 들어간 부품은 제 장치와 함께 돈다.
			const FQuat Spin(FVector::UpVector, FMath::DegreesToRadians(Device->GetPartSpinDegrees(Device->FindMechanism(Part.Id))));
			PartMeshes[Index]->SetRelativeRotation(SlotFacings[Index] * Spin);
		}
		else
		{
			// 편향 부품은 뾰족한 끝이 편향 방향을 가리킨다.
			PartMeshes[Index]->SetRelativeRotation(FQuat::Slerp(SlotFacings[Index], ShownBias, BiasedShown[Index]));
		}
	}
}

void AGravityCubeManager::UpdateColors()
{
	const FPuzzleLevel& Level = Session.GetLevel();
	const bool bCleared = ShownPhase >= Level.NumPhases;
	const float GoldAlpha = GetGoldAlpha();
	const float Uncovered = Case->HidesCube() ? 1.f - FMath::Clamp(CaseSteps, 0.0, 1.0) : 1.f;	// 외장이 덮이면 구멍의 빛이 새지 않게 끈다.
	const FLinearColor Bright = GetCube().ClearedColor / GetCube().Color;
	for (int32 Index = 0; Index < CoreMeshes.Num(); ++Index)
	{
		SetColor(CoreMeshes[Index], FMath::Lerp(CoreColors[Index], CoreColors[Index] * Bright, GoldAlpha));
	}
	if (GetCube().IsStone())
	{
		// 부품을 끼울 때마다 이끼가 조금씩 번진다.
		int32 NumFilled = 0;
		for (const int32 Part : SlotParts)
		{
			NumFilled += ShownAssembled[Part] ? 1 : 0;
		}
		Moss = FMath::FInterpConstantTo(Moss, 0.08f + 0.17f * NumFilled / SlotParts.Num(), GetWorld()->GetDeltaSeconds(), MossSpeed);
		const auto SetMoss = [this](UStaticMeshComponent* Mesh) { CastChecked<UMaterialInstanceDynamic>(Mesh->GetMaterial(0))->SetScalarParameterValue(TEXT("Moss"), Moss); };
		for (UStaticMeshComponent* Mesh : CoreMeshes)
		{
			SetMoss(Mesh);
		}
		for (const int32 Part : SlotParts)
		{
			SetMoss(SlotCovers[Part]);
		}
	}
	Device->SetFinale(ClearTime > 0 ? FMath::Clamp(ClearTime / GetClearFinaleTime(), 0.f, 1.f) : 0.f, GoldAlpha);
	const EPuzzleGravity ActiveGravity = bBiasPreview ? EPuzzleGravity::Biased : EPuzzleGravity::Normal;
	const float Pulse = 1.f + 0.35f * FMath::Sin(GetWorld()->GetTimeSeconds() * 5.0);

	for (int32 Index = 0; Index < PartMeshes.Num(); ++Index)
	{
		const FPuzzlePart& Part = Level.Parts[Index];
		const EPuzzleGravity Gravity = Level.GetGravity(Index, ShownAssembled);
		BiasedShown[Index] = FMath::FInterpConstantTo(BiasedShown[Index], Gravity == EPuzzleGravity::Biased ? 1.f : 0.f, GetWorld()->GetDeltaSeconds(), 1.f / GravityTurnSeconds);
		const bool bLight = Device->IsLightPart(Part.Id);
		FLinearColor Color = GetPartColor(Index) * (Gravity == ActiveGravity ? Pulse : IdleDim);
		if (bLight && ShownAssembled[Index])
		{
			Color = FMath::Lerp(GetPartColor(Index), Gold, GoldAlpha);	// 빛은 구멍 안에서도 꺼지지 않는다.
		}
		else if (bCleared || ShownAssembled[Index])
		{
			Color = FMath::Lerp(Assembled, Gold, GoldAlpha);
		}
		SetColor(PartMeshes[Index], Color);
		// 마지막 단계의 받침은 완성 연출에서 줄어들며 사라진다.
		PartMeshes[Index]->SetVisibility(Level.IsActive(Index, FMath::Min(ShownPhase, Level.NumPhases - 1)));
		if (SlotRoots[Index])
		{
			Device->SetAwake(Device->FindMechanism(Part.Id), ShownAssembled[Index]);
			// 채운 구멍은 번쩍인 뒤 은은하게 켜져 있다.
			const bool bFilled = ShownAssembled[Index];
			const float Flash = GetFlash(Index);
			Case->SetFaceLight(Part.Id, bFilled ? 1.f + 4.f * Flash : 0.f);
			const bool bLocked = IsSlotLocked(Index);
			SlotRoots[Index]->SetVisibility(Part.GetSlotPhase() == ShownPhase || bFilled || bLocked, true);
			SlotLights[Index]->SetIntensity(bFilled ? (4.f + 150.f * Flash) * Uncovered : 0.f);
			const FLinearColor Base = FMath::Lerp(GravityColor(Part.GetSlotGravity()), Gold, GoldAlpha) * (bFilled ? FMath::Max(Flash, FMath::Lerp(0.12f, FMath::Lerp(0.2f, 0.8f, Case->HidesCube() ? Uncovered : 0.f), GoldAlpha)) : bLocked ? LockedDim : 1.f);
			const TArray<TObjectPtr<USceneComponent>>& Edges = SlotRoots[Index]->GetAttachChildren();
			for (int32 Child = 0; Child < Edges.Num(); ++Child)
			{
				// 마지막은 구멍 안의 작은 모양이다.
				SetColor(CastChecked<UStaticMeshComponent>(Edges[Child]), Base * (Child == Edges.Num() - 1 ? 0.3f : 1.f));
			}
			SlotCovers[Index]->SetVisibility(Part.GetSlotPhase() > ShownPhase);
		}
	}

	for (int32 Index = 0; Index < BumpMeshes.Num(); ++Index)
	{
		const FPuzzleBump& Bump = Level.Bumps[Index];
		bool bUp = Level.IsBumpUp(Index, ShownPhase, ShownAssembled, ShownGrown, bShownHatchesTurned);
		if (StepOutlines[Index] || Bump.bHatch)
		{
			// 부품이 서 있는 칸에서는 비켜날 때까지 솟지 않는다.
			for (int32 Part = 0; Part < ShownCells.Num(); ++Part)
			{
				bUp &= !Level.IsActive(Part, ShownPhase) || FVector::Dist(ShownCells[Part], FVector(Bump.Cell)) > 0.9;
			}
		}
		if (StepOutlines[Index])
		{
			StepOutlines[Index]->SetVisibility(Bump.Phase == ShownPhase && BumpHeights[Index] < 1.f, true);
		}
		if (Bump.bHatch)
		{
			// 등은 다음 수에 솟아 길을 막을지, 들어가 길을 열지를 미리 알려 준다.
			HatchBases[Index]->SetVisibility(Bump.Phase == ShownPhase, true);
			SetColor(HatchLamps[Index], Bump.bSunk == bShownHatchesTurned ? SinksColor : RisesColor);
		}
		BumpHeights[Index] = FMath::FInterpConstantTo(BumpHeights[Index], bUp ? 1.f : 0.f, GetWorld()->GetDeltaSeconds(), 1.f / GateSeconds);
		BumpMeshes[Index]->SetVisibility(Bump.Phase == ShownPhase && (BumpHeights[Index] > 0 || Bump.bHatch));
	}

	UpdateHatches();

	for (UStaticMeshComponent* Mark : FloorMarks)
	{
		SetColor(Mark, Brass * (bBiasPreview ? IdleDim : 1.f));
	}
	for (UStaticMeshComponent* Mark : BiasMarks)
	{
		SetColor(Mark, Blue * (bBiasPreview ? 1.f : IdleDim));
	}
}

void AGravityCubeManager::SetBiasPreview(bool bEnabled)
{
	bBiasPreview = (bEnabled || (IsDemoPlaying() && Demo.bTurnBias)) && Session.GetLevel().NeedsBias(ShownPhase, ShownAssembled);
}

void AGravityCubeManager::ShowNotice(const FText& Text)
{
	Notice = Text;
	NoticeUntil = GetWorld()->GetTimeSeconds() + 4.0;
	DemoStart = -1000;
}

void AGravityCubeManager::ShowTurnDemo(const FText& Text, EPuzzleTurn Turn, bool bTurnBias, double CameraYawDegrees)
{
	ShowNotice(Text);
	Demo = {ERequestType::Turn, Turn, bTurnBias, CameraYawDegrees};
	DemoStart = GetWorld()->GetTimeSeconds();
}

bool AGravityCubeManager::IsDemoPlaying() const
{
	const double Now = GetWorld()->GetTimeSeconds();
	return Stage == EStage::Idle && Now < NoticeUntil && Now < DemoStart + DemoSeconds * DemoCount;
}

FQuat AGravityCubeManager::GetDemoTurn() const
{
	if (!IsDemoPlaying())
	{
		return FQuat::Identity;
	}
	// 천천히 기울었다가 빨리 돌아와서, 가는 쪽이 어디인지 헷갈리지 않게 한다.
	const double Time = FMath::Fmod((GetWorld()->GetTimeSeconds() - DemoStart) / DemoSeconds, 1.0);
	const double Tilt = FMath::SmoothStep(0.0, 0.5, Time) * (1.0 - FMath::SmoothStep(0.65, 0.85, Time));
	const FVector Axis = FPuzzleOrientation::MakeTurn(Demo.Turn, Demo.CameraYawDegrees).GetRotationAxis();
	return FQuat(Axis, FMath::DegreesToRadians(DemoDegrees * Tilt));
}

TArray<FPuzzleMove> AGravityCubeManager::FindSolution() const
{
	if (!IsIdle() || Session.IsCleared())
	{
		return {};
	}
	return FPuzzleSolver::FindSolution(Session.GetLevel(), Session.GetState()).Get({});
}

FText AGravityCubeManager::GetNotice() const
{
	if (GetGoldAlpha() > 0)
	{
		return LOCTEXT("Cleared", "완성!");
	}
	return GetWorld()->GetTimeSeconds() < NoticeUntil ? Notice : FText::GetEmpty();
}

bool AGravityCubeManager::IsSlotCovered(int32 PartIndex, const FVector& OpeningCell, const FVector& ViewLocation) const
{
	const FPuzzleLevel& Level = Session.GetLevel();
	const FVector ViewLocal = CubeRotation.UnrotateVector(ViewLocation - GetActorLocation());
	const FVector Step = (ViewLocal - CellToLocal(OpeningCell)).GetSafeNormal() * 0.1;
	for (int32 Count = 1; Count <= Level.GridSize.GetMax() * 10; ++Count)
	{
		const FVector Point = OpeningCell + Step * Count;
		const FIntVector Cell(FMath::RoundToInt32(Point.X), FMath::RoundToInt32(Point.Y), FMath::RoundToInt32(Point.Z));
		for (int32 Index = 0; Index < Level.Bumps.Num(); ++Index)
		{
			if (Level.Bumps[Index].Cell == Cell && Level.Bumps[Index].OpenedBy.IsNone() && Level.IsBumpUp(Index, ShownPhase, ShownAssembled, ShownGrown, bShownHatchesTurned))
			{
				return true;
			}
		}
		for (int32 Other = 0; Other < Level.Parts.Num(); ++Other)
		{
			if (Other != PartIndex && Level.IsActive(Other, ShownPhase) && Session.GetState().PartCells[Other] == Cell)
			{
				return true;
			}
		}
	}
	return false;
}

bool AGravityCubeManager::HasSlotFacingFloor() const
{
	const FPuzzleLevel& Level = Session.GetLevel();
	const FIntVector Floor = PuzzleDirToVector(Session.GetState().FloorDir);
	for (int32 Index = 0; Index < Level.Parts.Num(); ++Index)
	{
		const FPuzzlePart& Part = Level.Parts[Index];
		if (Part.Slot.IsSet() && Part.GetSlotPhase() == ShownPhase && !ShownAssembled[Index] && !Level.IsCore(Part.Slot.GetValue() + Floor))
		{
			return true;
		}
	}
	return false;
}

int32 AGravityCubeManager::GetHiddenSlotScore(const FVector& ViewLocation) const
{
	const FPuzzleLevel& Level = Session.GetLevel();
	return CountHidden(ViewLocation, [&](int32 Index) { return Level.Parts[Index].Slot.IsSet() && Level.Parts[Index].GetSlotPhase() == ShownPhase && !ShownAssembled[Index]; });
}

int32 AGravityCubeManager::GetHiddenHatchScore(const FVector& ViewLocation) const
{
	return CountHidden(ViewLocation, [this](int32 Index) { return IsSlotLocked(Index); });
}

int32 AGravityCubeManager::CountHidden(const FVector& ViewLocation, TFunctionRef<bool(int32 PartIndex)> IsWanted) const
{
	if (Stage != EStage::Idle)
	{
		return 0;
	}
	// 시범으로 기울어 있어도 원래 자세를 기준으로 센다.
	const FVector Center = GetActorLocation();
	const FVector View = Demo.bTurnBias ? ViewLocation : Center + GetDemoTurn().RotateVector(ViewLocation - Center);
	int32 Hidden = 0;
	const FPuzzleLevel& Level = Session.GetLevel();
	for (int32 Index = 0; Index < Level.Parts.Num(); ++Index)
	{
		const FPuzzlePart& Part = Level.Parts[Index];
		if (!IsWanted(Index))
		{
			continue;
		}
		for (const EPuzzleDir Dir : AllPuzzleDirs)
		{
			if (!Level.IsCore(Part.Slot.GetValue() + PuzzleDirToVector(Dir)))
			{
				const FVector Opening = CubeRoot->GetComponentTransform().TransformPosition(CellToLocal(FVector(Part.Slot.GetValue()) + DirVector(Dir) * 0.5));
				const FVector Normal = CubeRoot->GetComponentQuat().RotateVector(DirVector(Dir));
				if (FVector::DotProduct(Normal, (View - Opening).GetSafeNormal()) < 0.15)
				{
					Hidden += 2;
				}
				else if (IsSlotCovered(Index, FVector(Part.Slot.GetValue()) + DirVector(Dir) * 0.5, View))
				{
					Hidden += 1;
				}
			}
		}
	}
	return Hidden;
}

UStaticMeshComponent* AGravityCubeManager::AddMesh(UStaticMesh* Mesh, USceneComponent* Parent, const FVector& Location, const FVector& SizeCm, const FLinearColor& Color, const FPuzzleFinish& Finish)
{
	return PuzzleVisuals::AddMesh(Mesh, Parent, FTransform(FQuat::Identity, Location, SizeCm / 100.0), SurfaceMaterial, Color, Finish);	// 모든 메시는 한 변이 100cm이다.
}

void AGravityCubeManager::AddFrame(USceneComponent* Parent, const FVector& Center, const FVector& HalfSize, float Thickness, const FLinearColor& Color, const FPuzzleFinish& Finish, TArray<TObjectPtr<UStaticMeshComponent>>* OutEdges)
{
	for (int32 Axis = 0; Axis < 3; ++Axis)
	{
		if (HalfSize[Axis] <= 0)
		{
			continue;
		}
		const int32 AxisB = (Axis + 1) % 3;
		const int32 AxisC = (Axis + 2) % 3;
		FVector Size(Thickness);
		Size[Axis] = HalfSize[Axis] * 2 + Thickness;
		for (const int32 SignB : {-1, 1})
		{
			for (const int32 SignC : {-1, 1})
			{
				// 두께가 없는 축에서는 같은 자리에 두 번 만들지 않는다.
				if ((HalfSize[AxisB] <= 0 && SignB > 0) || (HalfSize[AxisC] <= 0 && SignC > 0))
				{
					continue;
				}
				FVector Offset = FVector::ZeroVector;
				Offset[AxisB] = SignB * HalfSize[AxisB];
				Offset[AxisC] = SignC * HalfSize[AxisC];
				UStaticMeshComponent* Edge = AddMesh(CubeMesh, Parent, Center + Offset, Size, Color, Finish);
				Edge->SetCastShadow(false);
				if (OutEdges)
				{
					OutEdges->Add(Edge);
				}
			}
		}
	}
}

void AGravityCubeManager::SetColor(UStaticMeshComponent* Mesh, const FLinearColor& Color)
{
	CastChecked<UMaterialInstanceDynamic>(Mesh->GetMaterial(0))->SetVectorParameterValue(TEXT("Color"), Color);
}

#undef LOCTEXT_NAMESPACE
