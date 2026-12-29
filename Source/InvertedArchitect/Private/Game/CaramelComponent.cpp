#include "Game/CaramelComponent.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Game/PuzzleVisuals.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
	constexpr double Stiffness = 190.0;
	constexpr double Damping = 9.0;
	constexpr double MaxStep = 1.0 / 60.0;	// 느린 화면에서도 용수철이 튀지 않게 한다.

	const FLinearColor CaramelColor(0.25f, 0.055f, 0.006f);	// 노란 부품과 헷갈리지 않게 짙다.
	const FPuzzleFinish CaramelFinish{0.f, 0.1f, 0.06f};
}

UCaramelComponent::UCaramelComponent()
{
	static ConstructorHelpers::FObjectFinder<UStaticMesh> PoolFinder(TEXT("/Game/Meshes/SM_CaramelPool.SM_CaramelPool"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> GripFinder(TEXT("/Game/Meshes/SM_CaramelGrip.SM_CaramelGrip"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> SurfaceFinder(TEXT("/Game/Materials/M_Surface.M_Surface"));
	PoolMesh = PoolFinder.Object;
	GripMesh = GripFinder.Object;
	SurfaceMaterial = SurfaceFinder.Object;
}

void UCaramelComponent::Build(const FPuzzleLevel& Level, double NewCellSize)
{
	CellSize = NewCellSize;
	for (const FPuzzleCaramel& Caramel : Level.Caramels)
	{
		FPuddle& Puddle = Puddles.AddDefaulted_GetRef();
		Puddle.Cell = Caramel.Cell;
		Puddle.Phase = Caramel.Phase;
		FVector Out = FVector::UpVector;
		for (const EPuzzleDir Dir : AllPuzzleDirs)
		{
			if (Level.IsCore(Caramel.Cell - PuzzleDirToVector(Dir)))
			{
				Out = FVector(PuzzleDirToVector(Dir));
			}
		}
		// 모델은 바닥이 원점이라 누르거나 늘여도 겉면에 붙어 있다.
		const FVector Center = (FVector(Caramel.Cell) - (FVector(Level.GridSize) - 1.0) * 0.5) * CellSize;
		Puddle.Root = PuzzleVisuals::AddPivot(this, FTransform(FRotationMatrix::MakeFromZ(Out).ToQuat(), Center - Out * CellSize * 0.5));
		Puddle.Pool = PuzzleVisuals::AddMesh(PoolMesh, Puddle.Root, FTransform(FVector::ZeroVector), SurfaceMaterial, CaramelColor, CaramelFinish);
		Puddle.Grip = PuzzleVisuals::AddMesh(GripMesh, Puddle.Root, FTransform(FVector::ZeroVector), SurfaceMaterial, CaramelColor, CaramelFinish);
	}
}

void UCaramelComponent::Show(int32 Phase, float Size, TConstArrayView<FVector> PartCells, float DeltaSeconds)
{
	Clock += DeltaSeconds;
	const double Unit = CellSize / 100.0;
	for (FPuddle& Puddle : Puddles)
	{
		const bool bShown = Puddle.Phase == Phase && Size > 0;
		Puddle.Root->SetVisibility(bShown, true);
		if (!bShown)
		{
			continue;
		}
		const double Goal = PartCells.ContainsByPredicate([&Puddle](const FVector& Cell) { return FVector::Dist(Cell, FVector(Puddle.Cell)) < 0.1; }) ? 1.0 : 0.0;
		for (double Left = FMath::Min(DeltaSeconds, 0.1f); Left > 0; Left -= MaxStep)
		{
			const double Step = FMath::Min(Left, MaxStep);
			Puddle.Speed += ((Goal - Puddle.Hold) * Stiffness - Puddle.Speed * Damping) * Step;
			Puddle.Hold += Puddle.Speed * Step;
		}
		const double Breath = 0.03 * FMath::Sin(Clock * 1.7 + Puddle.Cell.X + Puddle.Cell.Y * 2);
		const double Wide = (1.0 + Breath + 0.06 * Puddle.Hold) * Size;
		Puddle.Pool->SetRelativeScale3D(FVector(Wide, Wide, FMath::Max((1.0 - Breath) * Size, 0.01)) * Unit);
		const double Reach = FMath::Max(Puddle.Hold, 0.02) * Size;
		Puddle.Grip->SetRelativeScale3D(FVector(Wide, Wide, Reach) * Unit);
	}
}
