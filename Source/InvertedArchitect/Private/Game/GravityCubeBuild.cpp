// AGravityCubeManager: 큐브와 부품, 표시를 처음 만드는 부분
#include "Game/GravityCubeManager.h"

#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Game/BubbleComponent.h"
#include "Game/CaramelComponent.h"
#include "Game/JellyComponent.h"
#include "Game/CubeCaseComponent.h"
#include "Game/CubeDeviceComponent.h"
#include "Game/GravityCubeShared.h"
#include "Game/PuzzleCube.h"
#include "Game/PuzzleVisuals.h"
#include "Game/CubeBody.h"
#include "Game/SeaSceneComponent.h"
#include "Game/TunnelComponent.h"
#include "Game/WarpComponent.h"
#include "Game/WaterStreamComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Sound/SoundBase.h"

using namespace GravityCube;

namespace
{
	const FLinearColor Steel(0.42f, 0.42f, 0.45f);
	const FLinearColor BumpColor(0.62f, 0.62f, 0.64f);
	const FLinearColor SeedColor(0.28f, 0.75f, 0.12f);
	const FLinearColor StoneBumpColor(0.36f, 0.31f, 0.24f);
	const FLinearColor UrchinColor(0.012f, 0.0035f, 0.022f);
	const FLinearColor HatchColor(0.5f, 0.24f, 0.07f);
	const FLinearColor MarbleMossColor(0.02f, 0.21f, 0.11f);	// 해저 신전의 대리석에 번지는 이끼
	const FLinearColor NacreColor(0.66f, 0.42f, 0.46f);	// 진주조개의 돌에 드러나는 자개
	const FPuzzleFinish NormalFinish{0.9f, 0.3f, 0.12f};
	const FPuzzleFinish BiasedFinish{0.7f, 0.22f, 0.25f};
	const FPuzzleFinish LightFinish{0.f, 0.35f, 2.2f};	// 혜성처럼 빛으로 된 부품
	const FPuzzleFinish CoreFinish{0.85f, 0.42f, 0.03f};
	const FPuzzleFinish SeedFinish{0.f, 0.65f, 0.08f};
	const FPuzzleFinish StoneFinish{0.f, 0.85f, 0.03f};
	const FPuzzleFinish UrchinFinish{0.f, 0.35f, 0.02f};
	const FPuzzleFinish LampFinish{0.f, 0.3f, 2.2f};
	constexpr double TrimScale = 0.2;		// 몸통의 장식은 다섯 배로 저장한다.
	constexpr double GrowthSpeed = 62.0;		// 장식이 구멍에서 번져 나가는 빠르기 (cm/초)
	const FPuzzleFinish BumpFinish{0.85f, 0.38f, 0.02f};
	const FPuzzleFinish StepFinish{0.85f, 0.38f, 0.12f};
	const FPuzzleFinish GateFinish{0.6f, 0.35f, 0.35f};
	const FPuzzleFinish HatchFinish{0.8f, 0.4f, 0.08f};
	const FPuzzleFinish FrameFinish{1.f, 0.35f, 0.f};
	const FPuzzleFinish SlotFinish{0.6f, 0.3f, 0.9f};	// 채울 구멍이 가장 먼저 눈에 띄게 한다.
	const FPuzzleFinish GhostFinish{0.f, 0.6f, 0.2f};
	const FPuzzleFinish MarkFinish{0.8f, 0.3f, 0.3f};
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
	Device->SetVolume(MusicVolume, EffectVolume);
	for (USoundBase* Sound : {GetSounds().Turn.Get(), GetSounds().Bias.Get(), GetSounds().Land.Get(), GetSounds().Lock.Get(), GetSounds().Note.Get(), BubbleSound.Get(), WarpSound.Get(), TunnelSound.Get(), HatchSound.Get(), CaramelSound.Get(), JellySound.Get()})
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
		const FCubeBody* Body = GetBody();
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
			BumpMeshes.Add(PuzzleVisuals::AddMesh(Body ? BodyMeshes[Body->BlockMesh].Get() : BlockMesh.Get(), CubeRoot, Transform, Body && Body->BlockMaterial ? BodyMaterials[Body->BlockMaterial].Get() : GetCoreMaterial(), bStep ? FMath::Lerp(PlainColor, Color, 0.45f) : Color, bStep ? StepFinish : Body ? Body->BlockMaterial ? StoneFinish : Body->Finish : Cube.IsStone() ? StoneFinish : BumpFinish));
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
		Water->SetVolume(EffectVolume);
	}

	if (!Level.Vents.IsEmpty())
	{
		Bubbles = NewObject<UBubbleComponent>(this);
		Bubbles->SetupAttachment(CubeRoot);
		Bubbles->RegisterComponent();
		Bubbles->Build(Level, CellSize);
	}
	if (!Level.Tunnels.IsEmpty())
	{
		Tunnel = NewObject<UTunnelComponent>(this);
		Tunnel->SetupAttachment(CubeRoot);
		Tunnel->RegisterComponent();
		Tunnel->Build(Level, CellSize);
	}
	if (!Level.Wormholes.IsEmpty())
	{
		Warps = NewObject<UWarpComponent>(this);
		Warps->SetupAttachment(CubeRoot);
		Warps->RegisterComponent();
		Warps->Build(Level, CellSize);
	}
	if (!Level.Caramels.IsEmpty())
	{
		Caramels = NewObject<UCaramelComponent>(this);
		Caramels->SetupAttachment(CubeRoot);
		Caramels->RegisterComponent();
		Caramels->Build(Level, CellSize);
	}
	if (!Level.Jellies.IsEmpty())
	{
		Jellies = NewObject<UJellyComponent>(this);
		Jellies->SetupAttachment(CubeRoot);
		Jellies->RegisterComponent();
		Jellies->Build(Level, CellSize);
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
	AddTrims(Faces);	// 완성품의 위아래에 맞추는 장식이 있어서 외장을 먼저 만든다.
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
			SlotRoot = PuzzleVisuals::AddPivot(CubeRoot, FTransform(CellToLocal(FVector(Slot))));
			for (const EPuzzleDir Dir : AllPuzzleDirs)
			{
				// 바깥으로 뚫린 쪽에만 테두리를 두른다.
				if (!Level.IsCore(Slot + PuzzleDirToVector(Dir)))
				{
					const FVector Out = DirVector(Dir);
					AddFrame(SlotRoot, Out * CellSize * 0.5, (FVector::OneVector - Out.GetAbs()) * CellSize * 0.44, 2.2f, GravityColor(Part.GetSlotGravity()), SlotFinish);
					// 일반 부품은 정면이 보이게, 편향 부품은 뾰족한 끝부터 들어가게 놓는다.
					// 바깥이 막혀 통로 안쪽에서 끼우는 부품은 끝이 바깥을 본다.
					const bool bFromInside = Level.IsTunnelCell(Slot, Part.GetSlotPhase()) && Level.Bumps.ContainsByPredicate([&](const FPuzzleBump& Bump) { return Bump.Phase == Part.GetSlotPhase() && Bump.Cell == Slot + PuzzleDirToVector(Dir); });
					Facing = FPuzzleOrientation::Align(FVector::UpVector, bNormal || bFromInside ? Out : -Out);

					Light = PuzzleVisuals::AddLight(CubeRoot, CellToLocal(FVector(Slot) + Out * 1.1), GravityColor(Part.GetSlotGravity()), CellSize * 4);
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
		WaitingShown.Add(Part.WaitsFor.IsNone() ? 0.f : 1.f);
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
	WarpingPart = INDEX_NONE;
	WarpSize = 1;
	ShownPhase = State.CurrentPhase;
	CubeRotation = FQuat(FVector::UpVector, FMath::DegreesToRadians(ExhibitYaw)) * FPuzzleOrientation::Align(DirVector(State.FloorDir), FVector::DownVector);
	BiasRotation = FPuzzleOrientation::Align(FVector::UpVector, DirVector(State.BiasDir));
	UpdateShowcase(0);
	UpdateMarks(0);
	UpdateTransforms();
	UpdateColors();
	UpdateTrails(0);
	UpdateTunnel(0);
	UpdateWarps(0);
	UpdateCaramels(0);
	UpdateGrowth(0);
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
	Trail.Light = PuzzleVisuals::AddLight(CubeRoot, FVector::ZeroVector, FLinearColor::White, CellSize * 3.5f);
}

UMaterialInterface* AGravityCubeManager::GetCoreMaterial() const
{
	const FCubeBody* Body = GetBody();
	return Body ? BodyMaterials[Body->Material].Get() : GetCube().IsStone() ? StoneMaterial.Get() : MetalMaterial.Get();
}

const FCubeBody* AGravityCubeManager::GetBody() const
{
	return CubeBody::Find(GetCube());
}

void AGravityCubeManager::AddTrims(const TMap<FName, EPuzzleDir>& Faces)
{
	const FCubeBody* Body = GetBody();
	if (!Body)
	{
		return;
	}
	const FPuzzleLevel& Level = Session.GetLevel();
	const auto Add = [&](const FCubeTrim& Trim, const FTransform& Transform, const FVector& Out, const FLinearColor& Color)
	{
		TrimMeshes.Add(PuzzleVisuals::AddMesh(BodyMeshes[Trim.Mesh], CubeRoot, Transform, SurfaceMaterial, Color, Trim.Finish));
		if (Trim.GrownBy)
		{
			const int32 Part = Level.Parts.IndexOfByPredicate([&Trim](const FPuzzlePart& Each) { return Each.Id == Trim.GrownBy; });
			const double Far = Out.IsZero() ? 0.0 : FVector::Dist(Transform.GetLocation(), CellToLocal(FVector(Level.Parts[Part].Slot.GetValue())));
			GrowingTrims.Add({TrimMeshes.Num() - 1, Part, Transform.GetLocation(), Out, Trim.Place == ECubeTrim::Corners, static_cast<float>(Far / GrowthSpeed)});
			TrimMeshes.Last()->SetVisibility(false);
			TrimMeshes.Last()->SetCastShadow(Out.IsZero());
		}
	};
	for (const FCubeTrim& Trim : Body->Trims)
	{
		if (Trim.Place == ECubeTrim::Whole)
		{
			Add(Trim, FTransform(Trim.bStands ? Case->GetStanding() : FQuat::Identity, FVector::ZeroVector, FVector(TrimScale)), FVector::ZeroVector, Trim.Color);
			continue;
		}
		for (const EPuzzleDir Dir : AllPuzzleDirs)
		{
			const FVector Out = DirVector(Dir);
			const FTransform Face(FRotationMatrix::MakeFromZ(Out).ToQuat(), Out * (Level.GridSize.X - 2) * CellSize * 0.5, FVector(TrimScale));
			if (Trim.Place == ECubeTrim::Corners)
			{
				for (int32 Corner = 0; Corner < 4; ++Corner)
				{
					const FVector Place(Corner & 1 ? CellSize : -CellSize, Corner & 2 ? CellSize : -CellSize, 0);
					const double Turn[] = {-90.0, 0.0, 180.0, 90.0};	// 모델의 대각선이 큐브의 귀퉁이를 본다.
					Add(Trim, FTransform(Face.GetRotation() * FRotator(0, Turn[Corner], 0).Quaternion(), Face.TransformPositionNoScale(Place), Face.GetScale3D()), Out, Trim.Colors.IsEmpty() ? Trim.Color : Trim.Colors[(Corner + static_cast<int32>(Dir)) % Trim.Colors.Num()]);
				}
				continue;
			}
			Add(Trim, Face, Out, Trim.Color);
			if (Trim.Place == ECubeTrim::Lights)
			{
				const FName* Key = Faces.FindKey(Dir);
				TrimLights.Emplace(TrimMeshes.Num() - 1, Key ? Level.Parts.IndexOfByPredicate([Key](const FPuzzlePart& Part) { return Part.Id == *Key; }) : INDEX_NONE);
				TrimMeshes.Last()->SetCastShadow(false);
			}
		}
	}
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
	const FCubeBody* Body = GetBody();
	const FTransform Transform(Body ? CubeBody::GetFacing(GetCube(), Cell) : FQuat::Identity, CellToLocal(FVector(Cell)), FVector(CellSize * 0.995 / 100));
	UStaticMeshComponent* Block = PuzzleVisuals::AddMesh(Body ? BodyMeshes[Body->CoreMesh].Get() : CoreMesh.Get(), CubeRoot, Transform, GetCoreMaterial(), CubeBody::GetColor(GetCube(), Cell), Body ? Body->Finish : GetCube().IsStone() ? StoneFinish : CoreFinish);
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
					CoreCells.Add(Cell);
					CoreColors.Add(CubeBody::GetColor(GetCube(), Cell));
				}
			}
		}
	}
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
