#include "Game/BubbleComponent.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Game/PuzzleVisuals.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
	constexpr int32 NumFizz = 22;
	constexpr float FizzInterval = 0.13f;
	constexpr float FizzSeconds = 2.4f;
	constexpr double FizzSpeed = 17.0;		// 작은 방울이 오르는 빠르기 (cm/초)
	constexpr float WrapSeconds = 0.22f;
	constexpr float BurstSeconds = 0.2f;
	constexpr double WrapSize = 1.12;		// 감싼 방울의 지름 (칸)

	const FLinearColor ShellColor(0.1f, 0.3f, 0.32f);
	const FLinearColor CoreColor(0.35f, 0.85f, 0.95f);
	const FLinearColor BubbleColor(0.6f, 0.95f, 1.f);

	UMaterialInstanceDynamic* GetMaterial(UStaticMeshComponent* Mesh)
	{
		return CastChecked<UMaterialInstanceDynamic>(Mesh->GetMaterial(0));
	}
}

UBubbleComponent::UBubbleComponent()
{
	const auto FindMesh = [](const TCHAR* Path) { return ConstructorHelpers::FObjectFinder<UStaticMesh>(Path).Object; };
	const auto FindMaterial = [](const TCHAR* Path) { return ConstructorHelpers::FObjectFinder<UMaterialInterface>(Path).Object; };
	VentMesh = FindMesh(TEXT("/Game/Meshes/SM_BubbleVent.SM_BubbleVent"));
	CoreMesh = FindMesh(TEXT("/Game/Meshes/SM_BubbleCore.SM_BubbleCore"));
	BallMesh = FindMesh(TEXT("/Game/Meshes/SM_Ball.SM_Ball"));
	SurfaceMaterial = FindMaterial(TEXT("/Game/Materials/M_Surface.M_Surface"));
	BubbleMaterial = FindMaterial(TEXT("/Game/Materials/M_Bubble.M_Bubble"));
}

UStaticMeshComponent* UBubbleComponent::MakeBubble()
{
	UStaticMeshComponent* Mesh = PuzzleVisuals::AddMesh(BallMesh, this, FTransform::Identity, BubbleMaterial, BubbleColor, {});
	Mesh->SetCastShadow(false);
	Mesh->SetVisibility(false);
	return Mesh;
}

void UBubbleComponent::Build(const FPuzzleLevel& Level, double NewCellSize)
{
	GridSize = Level.GridSize;
	CellSize = NewCellSize;
	Vents = Level.Vents;
	for (const FPuzzleVent& Vent : Vents)
	{
		FVector Out = FVector::UpVector;
		for (const EPuzzleDir Dir : AllPuzzleDirs)
		{
			if (Level.IsCore(Vent.Cell - PuzzleDirToVector(Dir)))
			{
				Out = FVector(PuzzleDirToVector(Dir));
			}
		}
		Outs.Add(Out);
		USceneComponent* Root = NewObject<USceneComponent>(GetOwner());
		Root->SetupAttachment(this);
		Root->SetRelativeLocationAndRotation(CellToLocal(Vent.Cell) - Out * CellSize * 0.5, FRotationMatrix::MakeFromZ(Out).ToQuat());
		Root->RegisterComponent();
		VentRoots.Add(Root);
		PuzzleVisuals::AddMesh(VentMesh, Root, FTransform::Identity, SurfaceMaterial, ShellColor, FPuzzleFinish{0.f, 0.55f, 0.06f});
		Cores.Add(PuzzleVisuals::AddMesh(CoreMesh, Root, FTransform::Identity, SurfaceMaterial, CoreColor, FPuzzleFinish{0.f, 0.15f, 0.8f}));
	}
	for (int32 Index = 0; Index < NumFizz; ++Index)
	{
		Fizz.AddDefaulted_GetRef().Mesh = MakeBubble();
	}
	for (int32 Index = 0; Index < Level.Parts.Num(); ++Index)
	{
		Wraps.AddDefaulted_GetRef().Mesh = MakeBubble();
	}
}

FVector UBubbleComponent::CellToLocal(const FIntVector& Cell) const
{
	return (FVector(Cell) - (FVector(GridSize) - 1.0) * 0.5) * CellSize;
}

TArray<FVector> UBubbleComponent::GetVentCells() const
{
	TArray<FVector> Cells;
	for (const FPuzzleVent& Vent : Vents)
	{
		if (Vent.Phase == ShownPhase)
		{
			Cells.Add(CellToLocal(Vent.Cell));
		}
	}
	return Cells;
}

void UBubbleComponent::ShowVents(int32 Phase, float Size, const FVector& Up, float DeltaSeconds)
{
	Clock += DeltaSeconds;
	FizzTime += DeltaSeconds;
	ShownPhase = Phase;
	const bool bRelease = FizzTime > FizzInterval;
	for (int32 Index = 0; Index < Vents.Num(); ++Index)
	{
		const bool bShown = Vents[Index].Phase == Phase && Size > 0;
		VentRoots[Index]->SetVisibility(bShown, true);
		if (!bShown)
		{
			continue;
		}
		VentRoots[Index]->SetRelativeScale3D(FVector(FMath::Max(Size, 0.01f)));
		GetMaterial(Cores[Index])->SetVectorParameterValue(TEXT("Color"), CoreColor * (1.f + 0.35f * FMath::Sin(Clock * 3.0)));
		if (bRelease)
		{
			FFizz& Next = Fizz[NextFizz];
			NextFizz = (NextFizz + 1) % NumFizz;
			Next.Age = 0;
			Next.Out = Outs[Index];
			Next.Radius = FMath::FRandRange(0.8f, 1.9f);
			Next.Location = VentRoots[Index]->GetRelativeLocation() + Next.Out * 2.0 + FVector::VectorPlaneProject(FMath::VRand(), Next.Out) * 2.6;
			Next.Start = Next.Location;
		}
	}
	if (bRelease)
	{
		FizzTime = 0;
	}
	for (int32 Index = 0; Index < NumFizz; ++Index)
	{
		FFizz& Each = Fizz[Index];
		Each.Age += DeltaSeconds;
		const float Share = Each.Age / FizzSeconds;
		Each.Mesh->SetVisibility(Share < 1.f);
		if (Share >= 1.f)
		{
			continue;
		}
		// 면에서 조금 떠올라 위로 오른다. 바위가 위를 막고 있으면 면을 따라 옆으로 미끄러져 나간다.
		const double Blocked = FMath::Max(-FVector::DotProduct(Up, Each.Out), 0.0);
		const FVector Along = FVector::VectorPlaneProject(Up, Each.Out) * (1.0 - Blocked) + FVector::VectorPlaneProject(Each.Location - Each.Start, Each.Out).GetSafeNormal() * Blocked;
		const double Rise = FMath::Max(FVector::DotProduct(Up, Each.Out), 0.0);
		const double Lift = FVector::DotProduct(Each.Location - Each.Start, Each.Out);
		const FVector Wiggle = FVector::CrossProduct(Up, Each.Out) * 3.0 * FMath::Sin(Clock * 6.0 + Index * 1.7);
		Each.Location += (Along * FizzSpeed + Wiggle + Each.Out * (Rise * FizzSpeed + FMath::Max(4.0 - Lift, 0.0) * 1.5)) * DeltaSeconds;
		Each.Mesh->SetRelativeLocation(Each.Location);
		Each.Mesh->SetRelativeScale3D(FVector(Each.Radius * 0.02 * FMath::SmoothStep(0.f, 0.12f, Share)));
		GetMaterial(Each.Mesh)->SetScalarParameterValue(TEXT("Fade"), 1.f - FMath::SmoothStep(0.7f, 1.f, Share));
	}
}

void UBubbleComponent::ShowWrap(int32 PartIndex, const FVector& Location, bool bWrapped, float DeltaSeconds)
{
	FWrap& Wrap = Wraps[PartIndex];
	if (bWrapped && Wrap.Amount <= 0)
	{
		Wrap.Since = Clock;
	}
	if (!bWrapped && Wrap.Burst > BurstSeconds && Wrap.Amount >= 1.f)
	{
		Wrap.Burst = 0;
	}
	Wrap.Burst = bWrapped ? 1000.f : Wrap.Burst + DeltaSeconds;
	Wrap.Amount = FMath::FInterpConstantTo(Wrap.Amount, bWrapped ? 1.f : 0.f, DeltaSeconds, 1.f / WrapSeconds);
	const float Burst = Wrap.Burst / BurstSeconds;
	const bool bShown = bWrapped || Burst < 1.f;
	Wrap.Mesh->SetVisibility(bShown);
	if (!bShown)
	{
		return;
	}
	Wrap.Mesh->SetRelativeLocation(Location);
	// 막 싸였을 때 출렁이다가 천천히 숨 쉬듯 일렁인다.
	const double Age = Clock - Wrap.Since;
	const double Wobble = 0.12 * FMath::Exp(-Age * 5.0) * FMath::Cos(Age * 24.0) + 0.018 * FMath::Sin(Clock * 3.1 + PartIndex);
	const double Size = WrapSize * CellSize / 100.0 * (bWrapped ? FMath::InterpEaseOut(0.3f, 1.f, Wrap.Amount, 2.f) : 1.f + 0.35f * Burst);
	Wrap.Mesh->SetRelativeScale3D(FVector(1.0 + Wobble, 1.0 - 0.5 * Wobble, 1.0 - 0.5 * Wobble) * Size);
	GetMaterial(Wrap.Mesh)->SetScalarParameterValue(TEXT("Fade"), bWrapped ? 1.f : 1.f - Burst);
}
