#include "Game/GravityCubeManager.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

#define LOCTEXT_NAMESPACE "GravityCube"

namespace
{
	constexpr float CellSize = 20.f;
	constexpr float TurnSeconds = 0.35f;
	constexpr float RestoreSeconds = 0.25f;
	constexpr float AssemblePause = 0.25f;
	constexpr float FallAcceleration = 45.f;	// 칸/초^2
	constexpr float ClearSpinSpeed = 20.f;		// 도/초

	const FLinearColor Brass(0.75f, 0.36f, 0.06f);
	const FLinearColor Blue(0.03f, 0.3f, 0.9f);
	const FLinearColor Gold(1.f, 0.75f, 0.1f);
	const FLinearColor Stone(0.12f, 0.12f, 0.13f);
	const FLinearColor FrameColor(0.2f, 0.17f, 0.13f);

	const FLinearColor& GravityColor(EPuzzleGravity Gravity)
	{
		return Gravity == EPuzzleGravity::Normal ? Brass : Blue;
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

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeFinder(TEXT("/Engine/BasicShapes/Cube.Cube"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereFinder(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderFinder(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> ConeFinder(TEXT("/Engine/BasicShapes/Cone.Cone"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> MaterialFinder(TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
	CubeMesh = CubeFinder.Object;
	SphereMesh = SphereFinder.Object;
	CylinderMesh = CylinderFinder.Object;
	ConeMesh = ConeFinder.Object;
	BaseMaterial = MaterialFinder.Object;
}

void AGravityCubeManager::BeginPlay()
{
	Super::BeginPlay();

	const FPuzzleLevel& Level = Session.GetLevel();
	const FPuzzleState& State = Session.GetState();
	const float Half = Level.GridSize * CellSize * 0.5f;

	AddFrame(CubeRoot, FVector::ZeroVector, FVector(Half + 1), 1.2f, FrameColor);
	for (const FIntVector& Wall : Level.Walls)
	{
		AddMesh(CubeMesh, CubeRoot, CellToLocal(FVector(Wall)), FVector(CellSize * 0.6f), Stone);
	}

	// 바닥 표시는 공방에 고정되고, 편향 표시는 큐브와 함께 돈다.
	AddFrame(RootComponent, FVector(0, 0, -Half - 5), FVector(Half + 5, Half + 5, 0), 2.5f, Brass);
	AddFrame(BiasRoot, FVector(0, 0, Half + 2.5f), FVector(Half - 6, Half - 6, 0), 2.f, Blue);
	AddMesh(CylinderMesh, BiasRoot, FVector(0, 0, Half + 10), FVector(3, 3, 14), Blue);
	AddMesh(ConeMesh, BiasRoot, FVector(0, 0, Half + 23), FVector(12, 12, 14), Blue);

	for (const FPuzzlePart& Part : Level.Parts)
	{
		const bool bNormal = Part.Gravity == EPuzzleGravity::Normal;
		// 일반 부품은 둥글거나 네모난 모양, 편향 부품은 뾰족한 모양으로 구분한다.
		UStaticMesh* Mesh = ConeMesh;
		if (bNormal)
		{
			Mesh = !Part.Slot.IsSet() ? CubeMesh : (Part.Phase == 0 ? SphereMesh : CylinderMesh);
		}
		PartMeshes.Add(AddMesh(Mesh, CubeRoot, FVector::ZeroVector, FVector(CellSize * 0.75f), GravityColor(Part.Gravity)));

		USceneComponent* SlotRoot = nullptr;
		if (Part.Slot.IsSet())
		{
			SlotRoot = NewObject<USceneComponent>(this);
			SlotRoot->SetupAttachment(CubeRoot);
			SlotRoot->SetRelativeLocation(CellToLocal(FVector(Part.Slot.GetValue())));
			SlotRoot->RegisterComponent();
			AddFrame(SlotRoot, FVector::ZeroVector, FVector(CellSize * 0.47f), 1.4f, GravityColor(Part.Gravity));
		}
		SlotRoots.Add(SlotRoot);
	}

	for (const FIntVector& Cell : State.PartCells)
	{
		ShownCells.Add(FVector(Cell));
	}
	ShownAssembled = State.Assembled;
	ShownPhase = State.CurrentPhase;
	CubeRotation = FPuzzleOrientation::Align(DirVector(State.FloorDir), FVector::DownVector);
	BiasRotation = FPuzzleOrientation::Align(FVector::UpVector, DirVector(State.BiasDir));
	UpdateTransforms();
	UpdateColors();
}

void AGravityCubeManager::RequestTurn(EPuzzleTurn Turn, bool bTurnBias, double CameraYawDegrees)
{
	Request({ERequestType::Turn, Turn, bTurnBias, CameraYawDegrees});
}

void AGravityCubeManager::RequestUndo()
{
	Request({ERequestType::Undo});
}

void AGravityCubeManager::RequestReset()
{
	Request({ERequestType::Reset});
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
		if (State.CurrentPhase < Session.GetLevel().BiasUnlockPhase)
		{
			ShowNotice(LOCTEXT("BiasLocked", "중력 회전은 다음 단계에서 열립니다"));
			return;
		}
		const FVector OldLocal = DirVector(State.BiasDir);
		const FVector NewWorld = Turn.RotateVector(CubeRotation.RotateVector(OldLocal));
		const EPuzzleDir NewDir = FPuzzleOrientation::ToLocalDir(CubeRotation, NewWorld);
		if (!Session.TryMove({EPuzzleMoveKind::RotateBias, NewDir}, &Events))
		{
			return;	// 화살표를 자기 축으로 돌린 경우
		}
		TurnDelta = FQuat::Identity;
		BiasDelta = FPuzzleOrientation::Align(OldLocal, DirVector(NewDir));
	}
	else
	{
		const EPuzzleDir NewFloor = FPuzzleOrientation::ToLocalDir(Turn * CubeRotation, FVector::DownVector);
		if (NewFloor != State.FloorDir)
		{
			Session.TryMove({EPuzzleMoveKind::RotateCube, NewFloor}, &Events);
		}
		TurnDelta = Turn;
		BiasDelta = FQuat::Identity;
	}
	StartTurning(TurnSeconds);
}

void AGravityCubeManager::StartRestore()
{
	const FPuzzleState& State = Session.GetState();
	Events.Reset();
	NextEvent = 0;
	ClearSpin = 0;
	TurnDelta = FPuzzleOrientation::Align(CubeRotation.RotateVector(DirVector(State.FloorDir)).GridSnap(1.0), FVector::DownVector);
	BiasDelta = FPuzzleOrientation::Align(BiasRotation.GetAxisZ().GridSnap(1.0), DirVector(State.BiasDir));
	ShownAssembled = State.Assembled;
	ShownPhase = State.CurrentPhase;
	UpdateColors();
	StartTurning(RestoreSeconds);
}

void AGravityCubeManager::StartTurning(float Duration)
{
	Stage = EStage::Turning;
	StageTime = 0;
	StageDuration = Duration;
	TurnStart = CubeRotation;
	BiasStart = BiasRotation;
	CellsStart = ShownCells;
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
	StageTime = 0;
	if (NextEvent >= Events.Num())
	{
		Stage = EStage::Idle;
		return;
	}

	const FPuzzleLevel& Level = Session.GetLevel();
	if (Events[NextEvent].Type == EPuzzleEventType::PartFell)
	{
		// 같은 중력으로 이어지는 낙하는 함께 보여준다.
		const EPuzzleGravity Gravity = Level.Parts[Events[NextEvent].PartIndex].Gravity;
		int32 Longest = 0;
		while (Events.IsValidIndex(NextEvent) && Events[NextEvent].Type == EPuzzleEventType::PartFell
			&& Level.Parts[Events[NextEvent].PartIndex].Gravity == Gravity)
		{
			const FPuzzleEvent& Event = Events[NextEvent++];
			const FIntVector Delta = Event.To - Event.From;
			Longest = FMath::Max(Longest, FMath::Abs(Delta.X) + FMath::Abs(Delta.Y) + FMath::Abs(Delta.Z));
			FallingNow.Add(Event);
		}
		Stage = EStage::Falling;
		StageDuration = FMath::Sqrt(2.f * Longest / FallAcceleration);
		return;
	}

	while (Events.IsValidIndex(NextEvent) && Events[NextEvent].Type != EPuzzleEventType::PartFell)
	{
		const FPuzzleEvent& Event = Events[NextEvent++];
		if (Event.Type == EPuzzleEventType::PartAssembled)
		{
			ShownAssembled[Event.PartIndex] = true;
		}
		else
		{
			ShownPhase = Event.Phase + 1;
			if (ShownPhase == Level.BiasUnlockPhase)
			{
				ShowNotice(LOCTEXT("BiasUnlocked", "중력 회전이 열렸습니다. Shift를 누른 채 회전해 보세요"));
			}
		}
	}
	UpdateColors();
	Stage = EStage::Pausing;
	StageDuration = AssemblePause;
}

void AGravityCubeManager::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	StageTime += DeltaSeconds;
	const bool bDone = StageTime >= StageDuration;
	switch (Stage)
	{
	case EStage::Idle:
		if (Session.IsCleared())
		{
			ClearSpin += ClearSpinSpeed * DeltaSeconds;
		}
		break;

	case EStage::Turning:
	{
		const float Alpha = FMath::InterpEaseInOut(0.f, 1.f, FMath::Min(StageTime / StageDuration, 1.f), 2.5f);
		CubeRotation = FQuat::Slerp(FQuat::Identity, TurnDelta, Alpha) * TurnStart;
		BiasRotation = FQuat::Slerp(FQuat::Identity, BiasDelta, Alpha) * BiasStart;
		if (Events.IsEmpty())
		{
			// 되돌리기에서는 부품도 함께 제자리로 돌아간다. 일반 회전이면 위치가 같다.
			const FPuzzleState& State = Session.GetState();
			for (int32 Index = 0; Index < ShownCells.Num(); ++Index)
			{
				ShownCells[Index] = FMath::Lerp(CellsStart[Index], FVector(State.PartCells[Index]), Alpha);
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
		const float Distance = 0.5f * FallAcceleration * FMath::Square(StageTime);
		for (const FPuzzleEvent& Event : FallingNow)
		{
			const FVector From(Event.From);
			const FVector To(Event.To);
			ShownCells[Event.PartIndex] = bDone ? To : From + (To - From).GetClampedToMaxSize(Distance);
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
	UpdateTransforms();

	if (Stage == EStage::Idle && Pending.IsSet())
	{
		const FRequest Next = Pending.GetValue();
		Pending.Reset();
		Execute(Next);
	}
}

FVector AGravityCubeManager::CellToLocal(const FVector& Cell) const
{
	return (Cell - FVector((Session.GetLevel().GridSize - 1) * 0.5)) * CellSize;
}

void AGravityCubeManager::UpdateTransforms()
{
	CubeRoot->SetRelativeRotation(FQuat(FVector::UpVector, FMath::DegreesToRadians(ClearSpin)) * CubeRotation);
	BiasRoot->SetRelativeRotation(BiasRotation);
	for (int32 Index = 0; Index < PartMeshes.Num(); ++Index)
	{
		PartMeshes[Index]->SetRelativeLocation(CellToLocal(ShownCells[Index]));
		if (Session.GetLevel().Parts[Index].Gravity == EPuzzleGravity::Biased)
		{
			PartMeshes[Index]->SetRelativeRotation(BiasRotation);	// 뾰족한 끝이 편향 방향을 가리킨다.
		}
	}
}

void AGravityCubeManager::UpdateColors()
{
	const FPuzzleLevel& Level = Session.GetLevel();
	const bool bCleared = ShownPhase >= Level.NumPhases;
	for (int32 Index = 0; Index < PartMeshes.Num(); ++Index)
	{
		const FPuzzlePart& Part = Level.Parts[Index];
		FLinearColor Color = GravityColor(Part.Gravity);
		if (bCleared || ShownAssembled[Index])
		{
			Color = Gold;
		}
		else if (Part.Phase > ShownPhase)
		{
			Color = Color * 0.15f;
		}
		else if (bBiasPreview && Part.Gravity == EPuzzleGravity::Normal)
		{
			Color = Brass * 0.2f;
		}
		SetColor(PartMeshes[Index], Color);
		if (SlotRoots[Index])
		{
			SlotRoots[Index]->SetVisibility(Part.Phase == ShownPhase && !ShownAssembled[Index], true);
		}
	}
}

void AGravityCubeManager::SetBiasPreview(bool bEnabled)
{
	if (bBiasPreview != bEnabled)
	{
		bBiasPreview = bEnabled;
		UpdateColors();
	}
}

void AGravityCubeManager::ShowNotice(const FText& Text)
{
	Notice = Text;
	NoticeUntil = GetWorld()->GetTimeSeconds() + 4.0;
}

FText AGravityCubeManager::GetNotice() const
{
	if (Session.IsCleared() && Stage == EStage::Idle)
	{
		return LOCTEXT("Cleared", "완성!");
	}
	return GetWorld()->GetTimeSeconds() < NoticeUntil ? Notice : FText::GetEmpty();
}

UStaticMeshComponent* AGravityCubeManager::AddMesh(UStaticMesh* Mesh, USceneComponent* Parent, const FVector& Location, const FVector& SizeCm, const FLinearColor& Color)
{
	UStaticMeshComponent* Component = NewObject<UStaticMeshComponent>(this);
	Component->SetStaticMesh(Mesh);
	Component->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Component->SetupAttachment(Parent);
	Component->SetRelativeLocation(Location);
	Component->SetRelativeScale3D(SizeCm / 100.0);	// 엔진 기본 도형은 한 변이 100cm이다.
	Component->SetMaterial(0, UMaterialInstanceDynamic::Create(BaseMaterial, this));
	SetColor(Component, Color);
	Component->RegisterComponent();
	return Component;
}

void AGravityCubeManager::AddFrame(USceneComponent* Parent, const FVector& Center, const FVector& HalfSize, float Thickness, const FLinearColor& Color)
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
				UStaticMeshComponent* Edge = AddMesh(CubeMesh, Parent, Center + Offset, Size, Color);
				Edge->SetCastShadow(false);
			}
		}
	}
}

void AGravityCubeManager::SetColor(UStaticMeshComponent* Mesh, const FLinearColor& Color)
{
	CastChecked<UMaterialInstanceDynamic>(Mesh->GetMaterial(0))->SetVectorParameterValue(TEXT("Color"), Color);
}

#undef LOCTEXT_NAMESPACE
