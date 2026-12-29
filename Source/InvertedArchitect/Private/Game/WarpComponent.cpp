#include "Game/WarpComponent.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Game/PuzzleVisuals.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
	constexpr float GlareSeconds = 0.7f;
	constexpr float DimSpeed = 6.f;
	constexpr float ClosedBrightness = 0.18f;
	constexpr double PadLift = 1.8;		// 받침이 몸통의 장식을 덮는 높이
	constexpr double SpinSpeed = 55.0;		// 초당 도는 각도
	constexpr double GlareSpin = 420.0;		// 부품이 지나갈 때 더해지는 빠르기

	const FLinearColor PadColor(0.42f, 0.4f, 0.5f);
	const FLinearColor GlowColor(0.03f, 0.75f, 0.32f);	// 통로의 보랏빛, 두 중력의 색과 헷갈리지 않는 민트색
	const FPuzzleFinish PadFinish{0.85f, 0.35f, 0.03f};
	const FPuzzleFinish GlowFinish{0.f, 0.3f, 1.2f};
}

UWarpComponent::UWarpComponent()
{
	const auto FindMesh = [](const TCHAR* Name) { return ConstructorHelpers::FObjectFinder<UStaticMesh>(*FString::Printf(TEXT("/Game/Meshes/%s.%s"), Name, Name)).Object; };
	PadMesh = FindMesh(TEXT("SM_WarpPad"));
	SwirlMesh = FindMesh(TEXT("SM_WarpSwirl"));
	HoopMesh = FindMesh(TEXT("SM_WarpHoop"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> SurfaceFinder(TEXT("/Game/Materials/M_Surface.M_Surface"));
	SurfaceMaterial = SurfaceFinder.Object;
}

void UWarpComponent::Build(const FPuzzleLevel& Level, double NewCellSize)
{
	CellSize = NewCellSize;
	const FTransform Unit(FQuat::Identity, FVector::ZeroVector, FVector(CellSize / 100.0));
	for (const FPuzzleWormhole& Wormhole : Level.Wormholes)
	{
		for (const FIntVector& Cell : {Wormhole.A, Wormhole.B})
		{
			FMouth& Mouth = Mouths.AddDefaulted_GetRef();
			Mouth.Cell = Cell;
			Mouth.Phase = Wormhole.Phase;
			FVector Out = FVector::UpVector;
			for (const EPuzzleDir Dir : AllPuzzleDirs)
			{
				if (Level.IsCore(Cell - PuzzleDirToVector(Dir)))
				{
					Out = FVector(PuzzleDirToVector(Dir));
				}
			}
			Mouth.Root = PuzzleVisuals::AddPivot(this, FTransform(FRotationMatrix::MakeFromZ(Out).ToQuat(), (FVector(Cell) - (FVector(Level.GridSize) - 1.0) * 0.5) * CellSize + Out * PadLift));
			PuzzleVisuals::AddMesh(PadMesh, Mouth.Root, Unit, SurfaceMaterial, PadColor, PadFinish);
			Mouth.Swirl = PuzzleVisuals::AddMesh(SwirlMesh, Mouth.Root, Unit, SurfaceMaterial, GlowColor, GlowFinish);
			for (int32 Index = 0; Index < 2; ++Index)
			{
				Mouth.Hoops.Add(PuzzleVisuals::AddMesh(HoopMesh, Mouth.Root, Unit, SurfaceMaterial, GlowColor, GlowFinish));
				Mouth.Hoops.Last()->SetCastShadow(false);
			}
		}
	}
}

void UWarpComponent::Show(int32 Phase, float Size, TConstArrayView<FVector> PartCells, float DeltaSeconds)
{
	const bool bClosed = Mouths.ContainsByPredicate([&](const FMouth& Mouth)
	{
		return Mouth.Phase == Phase && PartCells.ContainsByPredicate([&Mouth](const FVector& Cell) { return FVector::Dist(Cell, FVector(Mouth.Cell)) < 0.1; });
	});
	Clock += DeltaSeconds;
	Glare = FMath::Max(Glare - DeltaSeconds / GlareSeconds, 0.f);
	Bright = FMath::FInterpTo(Bright, bClosed && Glare <= 0 ? ClosedBrightness : 1.f, DeltaSeconds, DimSpeed);
	Spin += (SpinSpeed * Bright + GlareSpin * Glare * Glare) * DeltaSeconds;
	const FLinearColor Color = GlowColor * (Bright * (0.75f + 0.2f * static_cast<float>(FMath::Sin(Clock * 3.0))) + 2.2f * Glare * Glare);
	for (const FMouth& Mouth : Mouths)
	{
		const bool bShown = Mouth.Phase == Phase && Size > 0;
		Mouth.Root->SetVisibility(bShown, true);
		if (!bShown)
		{
			continue;
		}
		Mouth.Root->SetRelativeScale3D(FVector(FMath::Max(Size, 0.01f)));
		Mouth.Swirl->SetRelativeRotation(FRotator(0, Spin * 1.6, 0));
		PuzzleVisuals::SetColor(Mouth.Swirl, Color);
		for (int32 Index = 0; Index < Mouth.Hoops.Num(); ++Index)
		{
			// 두 고리가 서로 다른 쪽으로 돌아 공처럼 보인다.
			Mouth.Hoops[Index]->SetRelativeRotation(FQuat(FVector::UpVector, FMath::DegreesToRadians(Index ? -Spin : Spin)) * FQuat(FVector::XAxisVector, FMath::DegreesToRadians(Index ? 62.0 : 90.0)));
			PuzzleVisuals::SetColor(Mouth.Hoops[Index], Color);
		}
	}
}
