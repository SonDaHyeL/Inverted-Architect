#include "Game/TunnelComponent.h"

#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Game/PuzzleVisuals.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
	constexpr float ShutSeconds = 0.35f;
	constexpr float ColorSpeed = 9.f;
	constexpr float GuestGlow = 1.6f;		// 부품이 든 칸의 고리가 밝아지는 정도
	constexpr float LightPower = 14.f;

	const FLinearColor WallColor(0.03f, 0.022f, 0.075f);
	const FLinearColor MouthColor(0.42f, 0.4f, 0.5f);
	const FLinearColor RimColor(0.4f, 0.05f, 0.9f);
	const FPuzzleFinish WallFinish{0.5f, 0.35f, 0.05f};
	const FPuzzleFinish MouthFinish{0.85f, 0.35f, 0.03f};
	const FPuzzleFinish GlowFinish{0.f, 0.3f, 1.1f};
}

UTunnelComponent::UTunnelComponent()
{
	const auto FindMesh = [](const TCHAR* Name) { return ConstructorHelpers::FObjectFinder<UStaticMesh>(*FString::Printf(TEXT("/Game/Meshes/%s.%s"), Name, Name)).Object; };
	TubeMesh = FindMesh(TEXT("SM_TunnelTube"));
	MouthMesh = FindMesh(TEXT("SM_TunnelMouth"));
	RimMesh = FindMesh(TEXT("SM_TunnelRim"));
	BandMesh = FindMesh(TEXT("SM_TunnelBand"));
	ShutterMesh = FindMesh(TEXT("SM_TunnelShutter"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> SurfaceFinder(TEXT("/Game/Materials/M_Surface.M_Surface"));
	SurfaceMaterial = SurfaceFinder.Object;
}

void UTunnelComponent::Build(const FPuzzleLevel& Level, double NewCellSize)
{
	CellSize = NewCellSize;
	const FVector Size(CellSize / 100.0);
	for (const FPuzzleTunnel& Source : Level.Tunnels)
	{
		FTunnel& Tunnel = Tunnels.AddDefaulted_GetRef();
		Tunnel.Phase = Source.Phase;
		const FIntVector Axis = PuzzleDirToVector(Source.Axis);
		const FVector Along(Axis);
		Tunnel.Root = PuzzleVisuals::AddPivot(this, FTransform(FRotationMatrix::MakeFromZ(Along).ToQuat()));
		// 가운데에서 축을 따라 양 끝까지 센다.
		const FIntVector Middle = Level.GridSize / 2;
		int32 Reach = 0;
		while (Level.IsTunnelCell(Middle + Axis * (Reach + 1), Source.Phase))
		{
			++Reach;
		}
		for (int32 Step = -Reach; Step <= Reach; ++Step)
		{
			const FTransform Place(FQuat::Identity, FVector(0, 0, Step * CellSize), Size);
			Tunnel.Cells.Add(Middle + Axis * Step);
			PuzzleVisuals::AddMesh(TubeMesh, Tunnel.Root, Place, SurfaceMaterial, WallColor, WallFinish);
			Tunnel.Bands.Add(PuzzleVisuals::AddMesh(BandMesh, Tunnel.Root, Place, SurfaceMaterial, RimColor, GlowFinish));
			Tunnel.BandColors.Add(RimColor);
		}
		for (const double Side : {-1.0, 1.0})
		{
			const FQuat Facing = Side > 0 ? FQuat::Identity : FQuat(FVector::XAxisVector, UE_DOUBLE_PI);
			const FTransform Mouth(Facing, FVector(0, 0, Side * (Reach + 0.5) * CellSize), Size);
			PuzzleVisuals::AddMesh(MouthMesh, Tunnel.Root, Mouth, SurfaceMaterial, MouthColor, MouthFinish);
			Tunnel.Rims.Add(PuzzleVisuals::AddMesh(RimMesh, Tunnel.Root, Mouth, SurfaceMaterial, RimColor, GlowFinish));
			Tunnel.Shutters.Add(PuzzleVisuals::AddMesh(ShutterMesh, Tunnel.Root, FTransform(Facing, FVector(0, 0, Side * (Reach - 0.5) * CellSize), Size), SurfaceMaterial, MouthColor * 0.6f, MouthFinish));
		}
		// 안쪽만 비추도록 겉면까지 닿지 않게 한다.
		Tunnel.Light = PuzzleVisuals::AddLight(Tunnel.Root, FVector::ZeroVector, FLinearColor::White, static_cast<float>((Reach + 0.5) * CellSize), LightPower);
	}
}

void UTunnelComponent::Show(const FPuzzleLevel& Level, int32 Phase, bool bOpen, TConstArrayView<FTunnelGuest> Guests, float DeltaSeconds)
{
	Clock += DeltaSeconds;
	Shut = DeltaSeconds > 0 ? FMath::FInterpConstantTo(Shut, bOpen ? 0.f : 1.f, DeltaSeconds, 1.f / ShutSeconds) : bOpen ? 0.f : 1.f;
	for (FTunnel& Tunnel : Tunnels)
	{
		const bool bShown = Tunnel.Phase == Phase;
		Tunnel.Root->SetVisibility(bShown, true);
		if (!bShown)
		{
			continue;
		}
		FLinearColor Mean = FLinearColor::Black;
		for (int32 Index = 0; Index < Tunnel.Cells.Num(); ++Index)
		{
			// 빛이 통로를 따라 흘러 어디로 이어지는지 보인다.
			FLinearColor Goal = RimColor * static_cast<float>(0.45 + 0.4 * FMath::Sin(Clock * 3.0 - Index * 1.3));
			for (const FTunnelGuest& Guest : Guests)
			{
				if (FVector::Dist(Guest.Cell, FVector(Tunnel.Cells[Index])) < 0.6)
				{
					Goal = Guest.Color * GuestGlow;
				}
			}
			Tunnel.BandColors[Index] = FMath::Lerp(Tunnel.BandColors[Index], Goal, 1.f - FMath::Exp(-ColorSpeed * DeltaSeconds));
			PuzzleVisuals::SetColor(Tunnel.Bands[Index], Tunnel.BandColors[Index] * (1.f - Shut));
			Mean += Tunnel.BandColors[Index] / static_cast<float>(Tunnel.Cells.Num());
		}
		for (int32 Side = 0; Side < 2; ++Side)
		{
			const FIntVector& End = Side ? Tunnel.Cells.Last() : Tunnel.Cells[0];
			// 채울 구멍이 된 입구에는 구멍의 네모 테두리가 대신 놓인다.
			const bool bIsSlot = Level.Parts.ContainsByPredicate([&](const FPuzzlePart& Part) { return Part.Slot == End && Part.GetSlotPhase() <= Phase; });
			Tunnel.Rims[Side]->SetVisibility(!bIsSlot);
			// 안에 든 부품은 잘 보이지 않으므로 입구도 그 색으로 물든다.
			FLinearColor Color = RimColor;
			for (const FTunnelGuest& Guest : Guests)
			{
				if (Tunnel.Cells.ContainsByPredicate([&Guest](const FIntVector& Cell) { return FVector::Dist(Guest.Cell, FVector(Cell)) < 0.6; }))
				{
					Color = Guest.Color;
				}
			}
			PuzzleVisuals::SetColor(Tunnel.Rims[Side], Color);
			const double Size = CellSize / 100.0;
			Tunnel.Shutters[Side]->SetVisibility(Shut > 0);
			Tunnel.Shutters[Side]->SetRelativeScale3D(FVector(Size * FMath::Max(FMath::SmoothStep(0.f, 1.f, Shut), 0.01f), Size * FMath::Max(FMath::SmoothStep(0.f, 1.f, Shut), 0.01f), Size));
		}
		const float Peak = FMath::Max3(Mean.R, Mean.G, FMath::Max(Mean.B, 0.01f));
		Tunnel.Light->SetLightColor(Mean / Peak);
		Tunnel.Light->SetIntensity(LightPower * (1.f - Shut));
	}
}
