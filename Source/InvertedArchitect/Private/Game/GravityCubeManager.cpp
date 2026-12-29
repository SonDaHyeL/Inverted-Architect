#include "Game/GravityCubeManager.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Game/BubbleComponent.h"
#include "Game/CubeDeviceComponent.h"
#include "Game/GravityCubeShared.h"
#include "Game/JellyComponent.h"
#include "Game/PuzzleCube.h"
#include "Game/CubeBody.h"
#include "Game/SeaSceneComponent.h"
#include "Game/TunnelComponent.h"
#include "Game/WarpComponent.h"
#include "Game/WaterStreamComponent.h"
#include "Game/WorkshopSet.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Puzzle/PuzzleSolver.h"
#include "Sound/SoundBase.h"
#include "UObject/ConstructorHelpers.h"

#define LOCTEXT_NAMESPACE "GravityCube"

using namespace GravityCube;

namespace
{
	constexpr float AssemblePause = 0.25f;
	constexpr float WarpSeconds = 0.24f;	// 웜홀로 들어가 다른 쪽으로 나오는 시간
	constexpr float MinHurry = 0.6f;		// 박자에 맞추느라 서둘러도 원래 시간의 이만큼은 걸린다.
	constexpr float FallAcceleration = 45.f;	// 칸/초^2
	constexpr double BounceHeight = 0.45;	// 젤리에서 뛰어오르는 높이 (칸)
	constexpr float SweepSpeed = 6.f;		// 물에 떠밀리거나 방울에 싸여 떠오르는 빠르기 (칸/초)
	constexpr float SweepStart = 0.3f;		// 그 빠르기가 될 때까지의 시간
	constexpr float SeedPause = 0.35f;		// 물이 닿은 씨앗이 자라는 동안 기다리는 시간
	constexpr double DemoDegrees = 28.0;	// 힌트에서 기울여 보이는 각도
	constexpr float DemoSeconds = 1.3f;
	constexpr int32 DemoCount = 3;
	constexpr int32 LowestHatchNote = 72;
	constexpr int32 LowestLockNote = 67;
	constexpr int32 HighestNote = 88;
	constexpr int32 SampledNote = 76;		// Tools/make_common_music.js에서 합성한 음의 높이
	constexpr float EntranceSeconds = 0.35f;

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

	/** 물에 떠밀린 거리. 처음에는 천천히 움직인다. */
	float SweepDistance(float Time)
	{
		return Time < SweepStart ? 0.5f * SweepSpeed * Time * Time / SweepStart : SweepSpeed * (Time - 0.5f * SweepStart);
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
	for (const TCHAR* Name : CubeBody::GetMeshNames())
	{
		BodyMeshes.Add(Name, ConstructorHelpers::FObjectFinder<UStaticMesh>(*FString::Printf(TEXT("/Game/Meshes/%s.%s"), Name, Name)).Object);
	}
	for (const TCHAR* Name : CubeBody::GetMaterialNames())
	{
		BodyMaterials.Add(Name, ConstructorHelpers::FObjectFinder<UMaterialInterface>(*FString::Printf(TEXT("/Game/Materials/%s.%s"), Name, Name)).Object);
	}
	static ConstructorHelpers::FObjectFinder<UStaticMesh> UrchinFinder(TEXT("/Game/Meshes/SM_Urchin.SM_Urchin"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> HatchBaseFinder(TEXT("/Game/Meshes/SM_SeaHatchBase.SM_SeaHatchBase"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> HatchDomeFinder(TEXT("/Game/Meshes/SM_SeaHatchDome.SM_SeaHatchDome"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> HatchLampsFinder(TEXT("/Game/Meshes/SM_SeaHatchLamps.SM_SeaHatchLamps"));
	UrchinMesh = UrchinFinder.Object;
	HatchBaseMesh = HatchBaseFinder.Object;
	HatchDomeMesh = HatchDomeFinder.Object;
	HatchLampsMesh = HatchLampsFinder.Object;

	for (const TCHAR* Theme : {TEXT("Workshop"), TEXT("Nature"), TEXT("Sea"), TEXT("Space"), TEXT("Candy")})
	{
		const auto Find = [Theme](const TCHAR* Name) { return ConstructorHelpers::FObjectFinder<USoundBase>(*FString::Printf(TEXT("/Game/Audio/S_%s_%s.S_%s_%s"), Theme, Name, Theme, Name)).Object; };
		ThemeSounds.Add({Find(TEXT("Turn")), Find(TEXT("Bias")), Find(TEXT("Land")), Find(TEXT("Lock")), Find(TEXT("Note"))});
	}
	static ConstructorHelpers::FObjectFinder<USoundBase> BubbleFinder(TEXT("/Game/Audio/S_Bubble.S_Bubble"));
	BubbleSound = BubbleFinder.Object;
	static ConstructorHelpers::FObjectFinder<USoundBase> WarpFinder(TEXT("/Game/Audio/S_Warp.S_Warp"));
	WarpSound = WarpFinder.Object;
	static ConstructorHelpers::FObjectFinder<USoundBase> TunnelFinder(TEXT("/Game/Audio/S_Tunnel.S_Tunnel"));
	TunnelSound = TunnelFinder.Object;
	static ConstructorHelpers::FObjectFinder<USoundBase> HatchFinder(TEXT("/Game/Audio/S_Hatch.S_Hatch"));
	HatchSound = HatchFinder.Object;
	static ConstructorHelpers::FObjectFinder<USoundBase> CaramelFinder(TEXT("/Game/Audio/S_Caramel.S_Caramel"));
	CaramelSound = CaramelFinder.Object;
	static ConstructorHelpers::FObjectFinder<USoundBase> JellyFinder(TEXT("/Game/Audio/S_Jelly.S_Jelly"));
	JellySound = JellyFinder.Object;
}

const FPuzzleCube& AGravityCubeManager::GetCube() const
{
	return GetPuzzleCubes()[CubeIndex];
}

const FThemeSounds& AGravityCubeManager::GetSounds() const
{
	return ThemeSounds[static_cast<int32>(GetCube().Theme)];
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
		bHatchSounds = true;	// 다 움직여서 걸리는 박자에 낸다.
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
	WarpingPart = INDEX_NONE;
	WarpSize = 1;
	ShownPhase = State.CurrentPhase;
	UpdateColors();
	StartTurning(RestoreSeconds);
}

void AGravityCubeManager::StartTurning(float Duration)
{
	Stage = EStage::Turning;
	bLatched = false;
	bHatchMoves = bHatchSounds;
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
		StageDuration = GrowingSeed != INDEX_NONE ? FitToBeat(SeedPause) : WarpingPart != INDEX_NONE ? WarpSeconds : AssemblePause;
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
	if (WarpingPart != INDEX_NONE)
	{
		ShownCells[WarpingPart] = WarpExit;
		WarpingPart = INDEX_NONE;
		WarpSize = 1;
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
	if (Type == EPuzzleEventType::PartBounced)
	{
		const FPuzzleEvent& Event = Events[NextEvent++];
		FallingNow.Add(Event);
		Landed[Event.PartIndex] = false;
		Stage = EStage::Falling;
		return;
	}
	if (Type == EPuzzleEventType::PartWarped)
	{
		const FPuzzleEvent& Event = Events[NextEvent++];
		WarpingPart = Event.PartIndex;
		WarpExit = FVector(Event.To);
		Warps->Flash();
		PlayEffect(WarpSound, 0.8f);
		Stage = EStage::Pausing;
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
		if (!bLatched && StageTime + 0.5f * FMath::Min(DeltaSeconds, 0.05f) >= StageDuration * LatchPoint)	// 다음 프레임보다 지금이 박자에 가까우면 지금 낸다.
		{
			bLatched = true;
			const bool bCubeTurned = !TurnDelta.IsIdentity(1.e-3);
			PlayEffect(bCubeTurned ? GetSounds().Turn : GetSounds().Bias, Events.IsEmpty() ? 0.5f : 1.f);
			if (bHatchSounds)
			{
				bHatchSounds = false;
				PlayEffect(HatchSound, 0.7f, GetNotePitch(Device->GetChordNote(Device->GetBeat(), LowestHatchNote)));
			}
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
		const auto IsInTunnel = [this](const FVector& Cell) { return Session.GetLevel().IsTunnelCell(FIntVector(FMath::RoundToInt32(Cell.X), FMath::RoundToInt32(Cell.Y), FMath::RoundToInt32(Cell.Z)), ShownPhase); };
		for (int32 Index = 0; Index < FallSeconds.Num(); ++Index)
		{
			const FPuzzleEvent& Event = FallingNow[Index];
			const float Share = FMath::Min(StageTime / FallSeconds[Index], 1.f);
			const FVector From(Event.From);
			const FVector To(Event.To);
			const double Moved = bGliding ? SweepDistance(Share * GetMoveSeconds(Event)) / FVector::Dist(From, To) : FMath::Square(Share);
			const bool bWasInside = IsInTunnel(ShownCells[Event.PartIndex]);
			ShownCells[Event.PartIndex] = Share < 1.f ? FMath::Lerp(From, To, Moved) : To;
			if (Event.Type == EPuzzleEventType::PartBounced)
			{
				// 젤리에서 폴짝 뛰어 빠르게 나갔다가 느려진다.
				ShownCells[Event.PartIndex] = FMath::Lerp(From, To, Share * (1.6 - 0.6 * Share)) + GetSurfaceOut(Event.From) * BounceHeight * FMath::Sin(UE_DOUBLE_PI * Share);
			}
			// 입구보다 깊이 들어갈 때, 또는 안에 서 있던 부품이 빠져나올 때 난다. 입구에 바로 끼워지는 부품은 내지 않는다.
			const bool bInside = IsInTunnel(ShownCells[Event.PartIndex]);
			if (bInside != bWasInside && (bInside ? !ShownCells[Event.PartIndex].Equals(To, 0.5) : IsInTunnel(From)))
			{
				PlayEffect(TunnelSound, 0.8f);
			}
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
		if (WarpingPart != INDEX_NONE && bStageTimed)
		{
			const double Share = FMath::Min(StageTime / StageDuration, 1.f);
			WarpSize = FMath::Max(FMath::Abs(1.0 - 2.0 * Share), 0.05);
			if (Share >= 0.5)
			{
				ShownCells[WarpingPart] = WarpExit;
			}
		}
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
	UpdateTunnel(DeltaSeconds);
	UpdateWarps(DeltaSeconds);
	UpdateCaramels(DeltaSeconds);
	UpdateGrowth(DeltaSeconds);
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
	if (Events.IsValidIndex(NextEvent) && Events[NextEvent].Type == EPuzzleEventType::PartWarped && Events[NextEvent].PartIndex == Fall.PartIndex)
	{
		return;	// 멈추지 않고 웜홀로 들어간다.
	}
	if (Events.IsValidIndex(NextEvent) && Events[NextEvent].Type == EPuzzleEventType::PartBounced && Events[NextEvent].PartIndex == Fall.PartIndex)
	{
		Jolt(CubeRotation.RotateVector(FVector(Fall.To - Fall.From).GetSafeNormal()), 0.3f);
		Jellies->Bounce(ShownPhase);
		PlayEffect(JellySound, 0.9f);
		return;	// 멈추지 않고 튕겨 나간다.
	}
	if (Fall.Type == EPuzzleEventType::PartFloated && Events.IsValidIndex(NextEvent) && Events[NextEvent].Type == EPuzzleEventType::PartPopped)
	{
		return;	// 방울이 터지는 소리가 대신한다.
	}
	const FVector Path(Fall.To - Fall.From);
	if (Session.GetLevel().HasCaramel(Fall.To, ShownPhase))
	{
		// 부딪히지 않고 쩍 달라붙어 천천히 출렁인다.
		Jolt(CubeRotation.RotateVector(Path.GetSafeNormal()), 0.25f);
		PlayEffect(CaramelSound, 0.9f);
		return;
	}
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

void AGravityCubeManager::SetVolume(float Music, float Effect)
{
	MusicVolume = Music;
	EffectVolume = Effect;
	if (Device)
	{
		Device->SetVolume(MusicVolume, EffectVolume);
	}
	if (Water)
	{
		Water->SetVolume(EffectVolume);
	}
}

void AGravityCubeManager::FadeMusicAway() const
{
	Device->FadeAway();
}

void AGravityCubeManager::SetTicking(bool bTicking) const
{
	Device->SetTicking(bTicking);
}

void AGravityCubeManager::PlayEffect(USoundBase* Sound, float Loudness, float Pitch) const
{
	UGameplayStatics::PlaySound2D(this, Sound, Loudness * EffectVolume, Pitch);
}

void AGravityCubeManager::PlayNote(float Loudness)
{
	LastNote = Device->GetChordNote(Device->GetBeat(), LastNote + 1);
	if (LastNote > HighestNote)
	{
		LastNote -= 12;
	}
	PlayEffect(GetSounds().Note, Loudness, GetNotePitch(LastNote));
}

float AGravityCubeManager::GetNotePitch(int32 Note)
{
	return FMath::Pow(2.f, (Note - SampledNote) / 12.f);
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

#undef LOCTEXT_NAMESPACE
