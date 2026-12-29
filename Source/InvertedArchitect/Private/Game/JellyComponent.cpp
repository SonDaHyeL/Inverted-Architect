#include "Game/JellyComponent.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Game/PuzzleVisuals.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
	constexpr double Stiffness = 420.0;
	constexpr double Damping = 7.0;
	constexpr double KickSpeed = 13.0;
	constexpr double MaxStep = 1.0 / 60.0;	// 느린 화면에서도 용수철이 튀지 않게 한다.

	const FLinearColor PadColor(0.03f, 0.5f, 0.3f);	// 노랑, 파랑, 보라 부품과 헷갈리지 않는 민트색이다.
	const FLinearColor ArrowColor(0.95f, 0.95f, 0.88f);
	const FPuzzleFinish PadFinish{0.f, 0.08f, 0.1f};
	const FPuzzleFinish ArrowFinish{0.f, 0.35f, 0.25f};
}

UJellyComponent::UJellyComponent()
{
	static ConstructorHelpers::FObjectFinder<UStaticMesh> PadFinder(TEXT("/Game/Meshes/SM_JellyPad.SM_JellyPad"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> ArrowFinder(TEXT("/Game/Meshes/SM_JellyArrow.SM_JellyArrow"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> SurfaceFinder(TEXT("/Game/Materials/M_Surface.M_Surface"));
	PadMesh = PadFinder.Object;
	ArrowMesh = ArrowFinder.Object;
	PadMaterial = SurfaceFinder.Object;
	ArrowMaterial = SurfaceFinder.Object;
}

void UJellyComponent::Build(const FPuzzleLevel& Level, double NewCellSize)
{
	CellSize = NewCellSize;
	for (const FPuzzleJelly& Jelly : Level.Jellies)
	{
		FVector Out = FVector::UpVector;
		for (const EPuzzleDir Dir : AllPuzzleDirs)
		{
			if (Level.IsCore(Jelly.Cell - PuzzleDirToVector(Dir)))
			{
				Out = FVector(PuzzleDirToVector(Dir));
			}
		}
		// 모델은 바닥이 원점이고 +X로 튕긴다.
		const FVector Center = (FVector(Jelly.Cell) - (FVector(Level.GridSize) - 1.0) * 0.5) * CellSize;
		FPad& Pad = Pads.AddDefaulted_GetRef();
		Pad.Cell = Jelly.Cell;
		Pad.Phase = Jelly.Phase;
		Pad.Root = PuzzleVisuals::AddPivot(this, FTransform(FRotationMatrix::MakeFromZX(Out, FVector(PuzzleDirToVector(Jelly.Kick))).ToQuat(), Center - Out * CellSize * 0.5));
		PuzzleVisuals::AddMesh(PadMesh, Pad.Root, FTransform::Identity, PadMaterial, PadColor, PadFinish);
		PuzzleVisuals::AddMesh(ArrowMesh, Pad.Root, FTransform::Identity, ArrowMaterial, ArrowColor, ArrowFinish)->SetCastShadow(false);
	}
}

void UJellyComponent::Bounce(int32 Phase)
{
	for (FPad& Pad : Pads)
	{
		if (Pad.Phase == Phase)
		{
			Pad.Speed = KickSpeed;
		}
	}
}

void UJellyComponent::Show(int32 Phase, float Size, TConstArrayView<FVector> PartCells, float DeltaSeconds)
{
	Clock += DeltaSeconds;
	for (FPad& Pad : Pads)
	{
		const bool bShown = Pad.Phase == Phase && Size > 0;
		Pad.Root->SetVisibility(bShown, true);
		if (!bShown)
		{
			continue;
		}
		const double Goal = PartCells.ContainsByPredicate([&Pad](const FVector& Cell) { return FVector::Dist(Cell, FVector(Pad.Cell)) < 0.1; }) ? 0.35 : 0.0;
		for (double Left = FMath::Min(DeltaSeconds, 0.1f); Left > 0; Left -= MaxStep)
		{
			const double Step = FMath::Min(Left, MaxStep);
			Pad.Speed += ((Goal - Pad.Press) * Stiffness - Pad.Speed * Damping) * Step;
			Pad.Press += Pad.Speed * Step;
		}
		// 눌린 만큼 옆으로 퍼진다.
		const double Low = FMath::Clamp(Pad.Press + 0.05 * FMath::Sin(Clock * 2.6), -0.6, 0.6);
		Pad.Root->SetRelativeScale3D(FVector(1.0 + 0.12 * Low, 1.0 + 0.12 * Low, 1.0 - Low) * FMath::Max(Size, 0.01f) * CellSize / 100.0);
	}
}
