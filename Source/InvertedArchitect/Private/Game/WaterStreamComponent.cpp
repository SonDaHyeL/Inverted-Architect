#include "Game/WaterStreamComponent.h"

#include "Components/AudioComponent.h"
#include "Components/SplineMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Game/PuzzleVisuals.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Sound/SoundBase.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
	constexpr float FlowSpeed = 15.f;		// 앞머리가 나아가는 빠르기 (칸/초)
	constexpr double StreamWidth = 0.84;	// 물줄기의 폭 (칸)
	constexpr double SpringWidth = 0.4;		// 샘에서 나올 때의 폭
	constexpr double StreamDepth = 0.06;	// 물줄기의 두께
	constexpr double Hug = 0.41;			// 칸의 가운데에서 면에 붙은 물까지의 거리. 면을 덮은 풀 바로 위이다.
	constexpr double BendWidth = 0.76;		// 바닥에서 휘어 나갈 때의 폭. 휘는 반지름의 두 배보다 넓으면 안쪽이 접힌다.
	constexpr double BendRadius = 0.38;		// 바닥에서 휘어 나가는 반지름
	constexpr double Corner = 0.36;			// 모서리를 넘을 때의 거리
	constexpr float GateSpeed = 3.f;		// 수문이 1초에 여닫히는 정도
	constexpr int32 NumDrops = 36;
	constexpr float DropInterval = 0.022f;
	constexpr float DropSeconds = 0.42f;
	constexpr float WaterLoudness = 0.385f;

	const FLinearColor WaterColor(0.12f, 0.62f, 0.7f);
	const FLinearColor FoamColor(0.5f, 1.1f, 1.2f);
	const FLinearColor SpringColor(0.42f, 0.4f, 0.36f);
	const FLinearColor ArrowColor(0.1f, 0.75f, 0.85f);

	void SetScalar(UPrimitiveComponent* Mesh, const TCHAR* Name, float Value)
	{
		CastChecked<UMaterialInstanceDynamic>(Mesh->GetMaterial(0))->SetScalarParameterValue(Name, Value);
	}

	void SetTint(UPrimitiveComponent* Mesh, const FLinearColor& Color)
	{
		CastChecked<UMaterialInstanceDynamic>(Mesh->GetMaterial(0))->SetVectorParameterValue(TEXT("Color"), Color);
	}

	FVector DirVector(EPuzzleDir Dir)
	{
		return FVector(PuzzleDirToVector(Dir));
	}
}

UWaterStreamComponent::UWaterStreamComponent()
{
	const auto FindMesh = [](const TCHAR* Path) { return ConstructorHelpers::FObjectFinder<UStaticMesh>(Path).Object; };
	const auto FindMaterial = [](const TCHAR* Path) { return ConstructorHelpers::FObjectFinder<UMaterialInterface>(Path).Object; };
	WaterMesh = FindMesh(TEXT("/Game/Meshes/SM_Water.SM_Water"));
	SpringMesh = FindMesh(TEXT("/Game/Meshes/SM_Spring.SM_Spring"));
	ArrowMesh = FindMesh(TEXT("/Game/Meshes/SM_SpringArrow.SM_SpringArrow"));
	GateMesh = FindMesh(TEXT("/Game/Meshes/SM_SpringGate.SM_SpringGate"));
	BallMesh = FindMesh(TEXT("/Game/Meshes/SM_Ball.SM_Ball"));
	PlaneMesh = FindMesh(TEXT("/Engine/BasicShapes/Plane.Plane"));
	WaterMaterial = FindMaterial(TEXT("/Game/Materials/M_Water.M_Water"));
	StoneMaterial = FindMaterial(TEXT("/Game/Materials/M_Stone.M_Stone"));
	SurfaceMaterial = FindMaterial(TEXT("/Game/Materials/M_Surface.M_Surface"));
	GlowMaterial = FindMaterial(TEXT("/Game/Materials/M_Glow.M_Glow"));
	HaloMaterial = FindMaterial(TEXT("/Game/Materials/M_Halo.M_Halo"));
	WaterSound = ConstructorHelpers::FObjectFinder<USoundBase>(TEXT("/Game/Audio/S_Water.S_Water")).Object;
}

void UWaterStreamComponent::Build(const FPuzzleLevel& Level, double NewCellSize)
{
	GridSize = Level.GridSize;
	CellSize = NewCellSize;
	Springs = Level.Springs;
	for (const FPuzzleSpring& Spring : Springs)
	{
		FVector Out = FVector::UpVector;
		for (const EPuzzleDir Dir : AllPuzzleDirs)
		{
			if (!Level.IsInside(Spring.Cell + PuzzleDirToVector(Dir)))
			{
				Out = DirVector(Dir);
			}
		}
		USceneComponent* Root = NewObject<USceneComponent>(GetOwner());
		Root->SetupAttachment(this);
		Root->SetRelativeLocationAndRotation(CellToLocal(Spring.Cell) - Out * CellSize * 0.5, FRotationMatrix::MakeFromZX(Out, DirVector(Spring.Spout)).ToQuat());
		Root->RegisterComponent();
		SpringRoots.Add(Root);
		PuzzleVisuals::AddMesh(SpringMesh, Root, FTransform::Identity, StoneMaterial, SpringColor, FPuzzleFinish{0.f, 0.7f, 0.04f});
		Arrows.Add(PuzzleVisuals::AddMesh(ArrowMesh, Root, FTransform::Identity, SurfaceMaterial, ArrowColor, FPuzzleFinish{0.f, 0.2f, 0.7f}));
	}
	Gates.SetNum(Springs.Num());
	GateHeights.Init(1, Springs.Num());
	for (int32 Index = 0; Index < NumDrops; ++Index)
	{
		FDrop& Drop = Drops.AddDefaulted_GetRef();
		Drop.Mesh = PuzzleVisuals::AddMesh(BallMesh, this, FTransform::Identity, GlowMaterial, FoamColor, {});
		Drop.Mesh->SetCastShadow(false);
		Drop.Mesh->SetVisibility(false);
	}
}

FVector UWaterStreamComponent::CellToLocal(const FIntVector& Cell) const
{
	return (FVector(Cell) - (FVector(GridSize) - 1.0) * 0.5) * CellSize;
}

bool UWaterStreamComponent::HasReached(const FIntVector& Cell) const
{
	return Head > Path.IndexOfByKey(Cell);
}

TArray<FVector> UWaterStreamComponent::GetWetCells() const
{
	TArray<FVector> Wet;
	if (Springs.IsValidIndex(ShownSpring))
	{
		Wet.Add(CellToLocal(Springs[ShownSpring].Cell));
	}
	for (int32 Index = 0; Fade > 0 && Index < Path.Num() && Index < Head; ++Index)
	{
		Wet.Add(CellToLocal(Path[Index]));
	}
	return Wet;
}

void UWaterStreamComponent::AddGate(int32 Spring, const FLinearColor& Color)
{
	Gates[Spring] = PuzzleVisuals::AddMesh(GateMesh, SpringRoots[Spring], FTransform::Identity, SurfaceMaterial, Color, FPuzzleFinish{0.4f, 0.4f, 0.35f});
}

void UWaterStreamComponent::ShowSpring(int32 Phase, float Size, bool bOpen, float DeltaSeconds)
{
	ShownSpring = Size > 0 ? Springs.IndexOfByPredicate([Phase](const FPuzzleSpring& Each) { return Each.Phase == Phase; }) : INDEX_NONE;
	for (int32 Index = 0; Index < Springs.Num(); ++Index)
	{
		const bool bShown = Springs[Index].Phase == Phase && Size > 0;
		SpringRoots[Index]->SetVisibility(bShown, true);
		SpringRoots[Index]->SetRelativeScale3D(FVector(FMath::Max(Size, 0.01f)));
		SetTint(Arrows[Index], ArrowColor * (1.f + 0.4f * FMath::Sin(Clock * 4.0)));
		if (Gates[Index])
		{
			// 수문은 물이 꺾이는 반대쪽으로 미끄러지며 열린다.
			GateHeights[Index] = FMath::FInterpConstantTo(GateHeights[Index], bOpen ? 0.f : 1.f, DeltaSeconds, GateSpeed);
			const float Shut = FMath::SmoothStep(0.f, 1.f, GateHeights[Index]);
			Gates[Index]->SetRelativeLocation(FVector(-5.0 * (1.f - Shut), 0, 0));
			Gates[Index]->SetRelativeScale3D(FVector(FMath::Max(Shut, 0.01f), 1, 1));
			SetTint(Arrows[Index], ArrowColor * FMath::Lerp(1.f, 0.12f, Shut));
		}
	}
}

USplineMeshComponent* UWaterStreamComponent::MakePiece()
{
	USplineMeshComponent* Piece = NewObject<USplineMeshComponent>(GetOwner());
	Piece->SetMobility(EComponentMobility::Movable);
	Piece->SetStaticMesh(WaterMesh);
	Piece->SetForwardAxis(ESplineMeshAxis::X, false);
	Piece->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Piece->SetCastShadow(false);
	Piece->SetupAttachment(this);
	UMaterialInstanceDynamic* Material = UMaterialInstanceDynamic::Create(WaterMaterial, this);
	Material->SetVectorParameterValue(TEXT("Color"), WaterColor);
	Piece->SetMaterial(0, Material);
	Piece->RegisterComponent();
	return Piece;
}

void UWaterStreamComponent::LayPath()
{
	Landings.Reset();
	Spans.Reset();
	if (Path.IsEmpty())
	{
		return;
	}
	// 물줄기가 붙은 면의 바깥 방향이 바뀌며 이어지는 구간. 벽을 타고 떨어진 물이 옆으로 꺾일 때는 바닥으로 둥글게 접힌 뒤, 바닥에 누운 채 휘어 나간다.
	struct FNode
	{
		FVector Location;
		float At;
		double Width;
		/** 지나는 방향과 세기. 0이면 앞뒤 점을 보고 정한다. */
		FVector Tangent = FVector::ZeroVector;
	};
	const FVector Down = DirVector(PathFloor);
	const FIntVector Fall = PuzzleDirToVector(PathFloor);
	const FPuzzleSpring* Spring = Springs.FindByPredicate([this](const FPuzzleSpring& Each) { return Each.Cell == Path[0]; });
	const FVector Spout = Spring ? DirVector(Spring->Spout) : FVector::ZeroVector;
	const bool bTurns = FMath::Abs(FVector::DotProduct(Spout, Down)) < 0.5;
	FVector Out = -Down;
	for (const EPuzzleDir Dir : AllPuzzleDirs)
	{
		const FIntVector Next = Path[0] + PuzzleDirToVector(Dir);
		if (Next.GetMin() < 0 || (GridSize - Next).GetMin() <= 0)
		{
			Out = DirVector(Dir);
		}
	}
	const auto Place = [this](int32 Index, const FVector& Offset) { return CellToLocal(Path[Index]) + Offset * CellSize; };

	int32 NumPieces = 0;
	TArray<FNode> Run;
	// Axis는 판의 폭 방향이다. bFlat이면 판이 Axis에 수직으로 누워서 휜다.
	const auto FinishRun = [&](const FVector& Axis, bool bFlat = false)
	{
		const auto Tangent = [&Run](int32 Index)
		{
			if (!Run[Index].Tangent.IsZero())
			{
				return Run[Index].Tangent;
			}
			const bool bEnd = Index == 0 || Index == Run.Num() - 1;
			return (Run[FMath::Min(Index + 1, Run.Num() - 1)].Location - Run[FMath::Max(Index - 1, 0)].Location) * (bEnd ? 1.0 : 0.5);
		};
		for (int32 Index = 0; Index + 1 < Run.Num(); ++Index)
		{
			if (!Pieces.IsValidIndex(NumPieces))
			{
				Pieces.Add(MakePiece());
			}
			USplineMeshComponent* Piece = Pieces[NumPieces++];
			Spans.Add(FVector2f(Run[Index].At, Run[Index + 1].At - Run[Index].At));
			SetScalar(Piece, TEXT("Along"), Spans.Last().X);
			SetScalar(Piece, TEXT("Span"), Spans.Last().Y);
			const double Unit = CellSize / 100.0;	// 모델은 폭과 두께가 100이다.
			Piece->SetSplineUpDir(Axis, false);
			Piece->SetStartRoll(bFlat ? UE_HALF_PI : 0.f, false);
			Piece->SetEndRoll(bFlat ? UE_HALF_PI : 0.f, false);
			Piece->SetStartScale(FVector2D(StreamDepth, Run[Index].Width) * Unit, false);
			Piece->SetEndScale(FVector2D(StreamDepth, Run[Index + 1].Width) * Unit, false);
			Piece->SetStartAndEnd(Run[Index].Location, Tangent(Index), Run[Index + 1].Location, Tangent(Index + 1), true);
		}
		Run.Reset();
	};

	const FVector FloorAcross = FVector::CrossProduct(Down, bTurns ? Spout : FMath::Abs(Down.X) > 0.5 ? FVector::RightVector : FVector::ForwardVector);
	// 지금 떨어지는 물이 붙은 벽의 바깥 방향. 바닥을 흐르던 물이 모서리를 넘으면 꺾인 쪽이 된다.
	const bool bOnWall = FMath::Abs(FVector::DotProduct(Out, Down)) < 0.5;
	FVector Wall = bOnWall ? Out : FVector::ZeroVector;
	bool bFalling = bOnWall || FVector::DotProduct(Out, Down) > 0.5;
	Run.Add({Place(0, Out * -0.45), 0.f, SpringWidth});
	for (int32 Index = 0; Index < Path.Num(); ++Index)
	{
		const bool bLast = Index == Path.Num() - 1;
		const bool bFalls = !bLast && Path[Index + 1] == Path[Index] + Fall;
		if (bFalls)
		{
			if (!bFalling)
			{
				// 모서리를 감싸며 넘어간다.
				Wall = bTurns ? Spout : FVector::ZeroVector;
				Run.Add({Place(Index, (Down - Wall) * Corner), Index + 0.5f, StreamWidth});
			}
			else
			{
				Run.Add({Place(Index, Wall * -Hug + Down * 0.2), Index + 0.7f, StreamWidth});
			}
			bFalling = true;
			continue;
		}
		if (bFalling)
		{
			const FVector Across = Wall.IsNearlyZero() ? FloorAcross : FVector::CrossProduct(Down, Wall);
			Landings.Add({Place(Index, Down * 0.45 - Wall * Hug), Across, Index + 0.55f});
			if (!bLast && (Wall.IsNearlyZero() || FMath::Abs(FVector::DotProduct(Wall, Spout)) > 0.5))
			{
				Run.Add({Place(Index, (Down - Wall) * Corner), Index + 0.6f, StreamWidth});	// 같은 판이 바닥으로 휘어진다.
			}
			else if (bLast)
			{
				Run.Add({Place(Index, Down * 0.46 - Wall * Hug), Index + 0.8f, StreamWidth});
				FinishRun(Across);
			}
			else
			{
				// 벽 밑에서 바닥으로 둥글게 접힌다.
				const FVector Fold = Down * Hug - Wall * (BendRadius - 0.1);
				Run.Add({Place(Index, Down * 0.2 - Wall * Hug), Index + 0.45f, StreamWidth, Down * CellSize * 0.28});
				Run.Add({Place(Index, Fold), Index + 0.6f, BendWidth, Wall * CellSize * 0.24});
				FinishRun(Across);

				// 바닥에서 사분원을 그리며 꺾인 쪽으로 돌아 나간다.
				const double Pull = 1.657 * BendRadius * CellSize;	// 사분원에 가장 가까운 곡선이 된다.
				const FVector Exit = Fold + (Wall + Spout) * BendRadius;
				Run.Add({Place(Index, Fold), Index + 0.6f, BendWidth, Wall * Pull});
				Run.Add({Place(Index, Exit), Index + 1.f, BendWidth, Spout * Pull});
				FinishRun(Down, true);
				Run.Add({Place(Index, Exit), Index + 1.f, BendWidth, Spout * CellSize * 0.4});
			}
			bFalling = false;
		}
		else if (bLast)
		{
			// 막은 것에 닿을 때까지 흐른다.
			Run.Add({Place(Index, Down * Hug + Spout * 0.44), Index + 1.f, StreamWidth});
			Landings.Add({Place(Index, Down * 0.45 + Spout * 0.4), FloorAcross, Index + 1.f});
		}
		else
		{
			Run.Add({Place(Index, Down * Hug + Spout * 0.1), Index + 0.6f, StreamWidth});
		}
	}
	FinishRun(FloorAcross);
	while (Ripples.Num() < Landings.Num())
	{
		Ripples.Add(PuzzleVisuals::AddMesh(PlaneMesh, this, FTransform::Identity, HaloMaterial, FoamColor, {}));
		Ripples.Last()->SetCastShadow(false);
	}
	for (int32 Index = 0; Index < Landings.Num(); ++Index)
	{
		Ripples[Index]->SetRelativeLocationAndRotation(Landings[Index].Location, FRotationMatrix::MakeFromZY(-Down, Landings[Index].Across).ToQuat());
	}
}

void UWaterStreamComponent::Flow(const TArray<FIntVector>& Cells, EPuzzleDir Floor, float Strength, float DeltaSeconds)
{
	Clock += DeltaSeconds;
	if (Strength <= 0)
	{
		Head = 0;
	}
	if (Cells != Path || Floor != PathFloor)
	{
		int32 Same = 0;
		while (Floor == PathFloor && Same < Cells.Num() && Same < Path.Num() && Cells[Same] == Path[Same])
		{
			++Same;
		}
		Head = FMath::Min(Head, static_cast<float>(Same));
		Path = Cells;
		PathFloor = Floor;
		LayPath();
	}
	Fade = Path.IsEmpty() ? 0.f : Strength;
	if (Fade > 0)
	{
		Head = FMath::Min(Head + FlowSpeed * DeltaSeconds, Path.Num() + 0.2f);
	}

	for (int32 Index = 0; Index < Pieces.Num(); ++Index)
	{
		const bool bShown = Fade > 0 && Spans.IsValidIndex(Index) && Head > Spans[Index].X;
		Pieces[Index]->SetVisibility(bShown);
		if (bShown)
		{
			const float Filled = (Head - Spans[Index].X) / Spans[Index].Y;
			SetScalar(Pieces[Index], TEXT("Fill"), Filled >= 1.f ? 2.f : Filled);
			SetScalar(Pieces[Index], TEXT("Fade"), Fade);
		}
	}
	for (int32 Index = 0; Index < Ripples.Num(); ++Index)
	{
		const bool bShown = Fade > 0 && Landings.IsValidIndex(Index) && Head >= Landings[Index].At;
		Ripples[Index]->SetVisibility(bShown);
		if (bShown)
		{
			Ripples[Index]->SetRelativeScale3D(FVector(0.09, 0.24 + 0.02 * FMath::Sin(Clock * 9.0 + Index), 1));
			SetTint(Ripples[Index], WaterColor * Fade * (0.9f + 0.25f * FMath::Sin(Clock * 13.0 + Index * 2.0)));
		}
	}
	UpdateDrops(DeltaSeconds);

	const float Goal = Fade > 0 ? WaterLoudness * Fade * Volume : 0.f;
	if (!Voice && Goal > 0)
	{
		Voice = UGameplayStatics::CreateSound2D(this, WaterSound, 1.f, 1.f, 0.f, nullptr, false, false);
		if (Voice)
		{
			Voice->SetVolumeMultiplier(0.01f);
			Voice->Play();
		}
	}
	if (Voice)
	{
		Voice->SetVolumeMultiplier(FMath::FInterpTo(Voice->VolumeMultiplier, Goal, DeltaSeconds, 5.f));
	}
}

void UWaterStreamComponent::UpdateDrops(float DeltaSeconds)
{
	const FVector Down = DirVector(PathFloor);
	DropTime += DeltaSeconds;
	while (DropTime > DropInterval)
	{
		DropTime -= DropInterval;
		const int32 Wet = Landings.IsEmpty() ? INDEX_NONE : FMath::RandRange(0, Landings.Num() - 1);
		if (Fade < 0.5f || Wet == INDEX_NONE || Head < Landings[Wet].At)
		{
			continue;
		}
		FDrop& Drop = Drops[NextDrop];
		NextDrop = (NextDrop + 1) % Drops.Num();
		Drop.Age = 0;
		Drop.Velocity = FVector::VectorPlaneProject(FMath::VRand(), Down) * FMath::FRandRange(8.0, 24.0) - Down * FMath::FRandRange(16.0, 42.0);
		Drop.Mesh->SetRelativeLocation(Landings[Wet].Location - Down + Landings[Wet].Across * CellSize * FMath::FRandRange(-0.4, 0.4));
		Drop.Mesh->SetRelativeScale3D(FVector(FMath::FRandRange(0.009, 0.02)));
	}
	for (FDrop& Drop : Drops)
	{
		Drop.Age += DeltaSeconds;
		const bool bShown = Drop.Age < DropSeconds && Fade > 0;
		Drop.Mesh->SetVisibility(bShown);
		if (bShown)
		{
			Drop.Velocity += Down * 190.0 * DeltaSeconds;
			Drop.Mesh->AddRelativeLocation(Drop.Velocity * DeltaSeconds);
			SetTint(Drop.Mesh, FoamColor * Fade * (1.f - Drop.Age / DropSeconds));
		}
	}
}

void UWaterStreamComponent::EndPlay(const EEndPlayReason::Type Reason)
{
	if (Voice)
	{
		Voice->Stop();
	}
	Super::EndPlay(Reason);
}
