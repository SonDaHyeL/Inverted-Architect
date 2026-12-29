// AGravityCubeManager: 매 프레임 자리와 색, 빛을 맞추고 무엇이 보이는지 따지는 부분
#include "Game/GravityCubeManager.h"

#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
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
#include "Game/WorkshopSet.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Puzzle/PuzzleSolver.h"

using namespace GravityCube;

namespace
{
	constexpr double WrapShrink = 0.2;		// 방울에 싸인 부품이 그 안에 들어가도록 줄어드는 정도
	constexpr float MossSpeed = 0.25f;		// 이끼가 1초에 번지는 정도
	constexpr float AppearSeconds = 0.25f;
	constexpr float HatchSeconds = 0.6f;		// 잠긴 구멍의 철문이 열리는 시간
	constexpr float GateSeconds = 0.3f;		// 차단기가 내려가는 시간
	constexpr float MarkSpeed = 8.f;		// 긴 큐브가 누울 때 두 방향 표시가 크기를 바꾸는 빠르기
	constexpr float LockedDim = 0.12f;		// 아직 잠긴 구멍의 테두리 밝기
	constexpr float WaitingDim = 0.45f;		// 기다리는 부품의 구멍 테두리 밝기
	constexpr float IdleDim = 0.3f;			// 지금 움직이지 않는 쪽의 밝기
	constexpr double TrailFollowSpeed = 38.0;	// 클수록 꼬리가 짧다.
	constexpr double SparkInterval = 0.016;
	constexpr double SparkSeconds = 0.9;
	constexpr float GravityTurnSeconds = 0.5f;	// 부품이 다른 중력의 색으로 물드는 시간
	const FLinearColor WaitingBlue(0.4f, 0.06f, 1.f);		// 아직 끼울 수 없는 편향 부품
	const FLinearColor WaitingBrass(1.f, 0.07f, 0.13f);	// 아직 끼울 수 없는 일반 부품
	const FLinearColor Gold(1.f, 0.6f, 0.05f);
	const FLinearColor RisesColor(0.95f, 0.06f, 0.02f);	// 다음 수에 솟을 해치의 등
	constexpr float GrowSeconds = 0.55f;		// 장식 하나가 돋는 시간
	constexpr float WitherSpeed = 3.f;		// 되돌리면 돋을 때보다 이만큼 빨리 사라진다.
	constexpr double SunkDepth = 2.6;		// 돋기 전의 장식이 몸통 속에 숨는 깊이 (cm)
	constexpr float RipenSpeed = 0.3f;		// 몸통이 1초에 물드는 정도
	constexpr double HatchRise = 0.86;		// 들어간 해치가 숨는 깊이 (칸)
}

FLinearColor AGravityCubeManager::GetPartColor(int32 PartIndex) const
{
	return FMath::Lerp(FMath::Lerp(Brass, WaitingBrass, WaitingShown[PartIndex]), FMath::Lerp(Blue, WaitingBlue, WaitingShown[PartIndex]), BiasedShown[PartIndex]);
}

bool AGravityCubeManager::IsWaiting(int32 PartIndex) const
{
	const TArray<FPuzzlePart>& Parts = Session.GetLevel().Parts;
	const FName Key = Parts[PartIndex].WaitsFor;
	return !Key.IsNone() && !ShownAssembled[Parts.IndexOfByPredicate([Key](const FPuzzlePart& Part) { return Part.Id == Key; })];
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
			Glow->SetRelativeLocation(Index && DeltaSeconds > 0 && Trail.PartIndex != WarpingPart ? FMath::VInterpTo(Glow->GetRelativeLocation(), Goal, DeltaSeconds, TrailFollowSpeed) : Goal);
			const float Left = 1.f - static_cast<float>(Index) / NumTrailGlows;
			// 멈춰 있으면 꼬리가 머리에 겹치므로 끈다.
			Glow->SetVisibility(bVisible && (Index == 0 || FVector::Dist(Glow->GetRelativeLocation(), Head) > 1.5));
			Glow->SetRelativeScale3D(FVector(CellSize * (Index ? 0.75f * FMath::Pow(Left, 0.7f) : 1.25f * Breath) / 100.f));
			PuzzleVisuals::SetColor(Glow, Color * (Index ? 1.5f * Left * Left : bAssembled ? 0.35f : 0.7f));
		}

		if (bVisible && Moved.Size() > 0.3 && Trail.PartIndex != WarpingPart && Now - Trail.LastSparkTime > SparkInterval)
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
				PuzzleVisuals::SetColor(Spark, FMath::Lerp(FLinearColor(3.f, 3.f, 3.f), Color * 3.f, static_cast<float>(FMath::Min(Age * 2.5, 1.0))) * static_cast<float>(FMath::Square(1.0 - Age)));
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

void AGravityCubeManager::UpdateTunnel(float DeltaSeconds)
{
	if (!Tunnel)
	{
		return;
	}
	const FPuzzleLevel& Level = Session.GetLevel();
	TArray<FIntVector> Cells;
	TArray<FTunnelGuest> Guests;
	for (int32 Index = 0; Index < ShownCells.Num(); ++Index)
	{
		const FVector& Cell = ShownCells[Index];
		Cells.Add(FIntVector(FMath::RoundToInt32(Cell.X), FMath::RoundToInt32(Cell.Y), FMath::RoundToInt32(Cell.Z)));
		if (Level.IsActive(Index, ShownPhase) && !ShownAssembled[Index])
		{
			Guests.Add({Cell, GetPartColor(Index)});
		}
	}
	Tunnel->Show(Level, ShownPhase, Level.IsTunnelOpen(ShownPhase, Cells, ShownAssembled), Guests, DeltaSeconds);
}

void AGravityCubeManager::UpdateWarps(float DeltaSeconds)
{
	if (!Warps)
	{
		return;
	}
	const FPuzzleLevel& Level = Session.GetLevel();
	TArray<FVector> Resting;
	for (int32 Index = 0; Index < ShownCells.Num(); ++Index)
	{
		if (Level.IsActive(Index, ShownPhase) && Landed[Index] && Index != WarpingPart)
		{
			Resting.Add(ShownCells[Index]);
		}
	}
	const bool bShown = ShownPhase < Level.NumPhases;
	Warps->Show(ShownPhase, bShown ? (ShownPhase > 0 ? FMath::Clamp(PhaseTime / AppearSeconds, 0.f, 1.f) : 1.f) : 0.f, Resting, DeltaSeconds);
}

void AGravityCubeManager::UpdateCaramels(float DeltaSeconds)
{
	if (!Caramels && !Jellies)
	{
		return;
	}
	const FPuzzleLevel& Level = Session.GetLevel();
	TArray<FVector> Resting;
	for (int32 Index = 0; Index < ShownCells.Num(); ++Index)
	{
		if (Level.IsActive(Index, ShownPhase) && Landed[Index])
		{
			Resting.Add(ShownCells[Index]);
		}
	}
	const bool bShown = ShownPhase < Level.NumPhases;
	const float Size = bShown ? (ShownPhase > 0 ? FMath::Clamp(PhaseTime / AppearSeconds, 0.f, 1.f) : 1.f) : 0.f;
	if (Caramels)
	{
		Caramels->Show(ShownPhase, Size, Resting, DeltaSeconds);
	}
	if (Jellies)
	{
		Jellies->Show(ShownPhase, Size, Resting, DeltaSeconds);
	}
}

void AGravityCubeManager::UpdateGrowth(float DeltaSeconds)
{
	for (FGrowingTrim& Trim : GrowingTrims)
	{
		const float End = Trim.Delay + GrowSeconds;
		Trim.Time = FMath::Clamp(Trim.Time + DeltaSeconds * (ShownAssembled[Trim.Part] ? 1.f : -WitherSpeed), 0.f, End);
		const double Share = FMath::Clamp((Trim.Time - Trim.Delay) / GrowSeconds, 0.f, 1.f);
		UStaticMeshComponent* Mesh = TrimMeshes[Trim.Mesh];
		Mesh->SetVisibility(Share > 0);
		if (Share <= 0)
		{
			continue;
		}
		// 살짝 지나쳤다가 제자리에 앉는다.
		const double Grown = 1.0 - FMath::Square(1.0 - Share) * FMath::Cos(Share * UE_DOUBLE_PI * 1.5);
		if (Trim.bPops)
		{
			Mesh->SetRelativeScale3D(FVector(0.2 * FMath::Max(Grown, 0.01)));
		}
		else if (Trim.Out.IsZero())
		{
			Mesh->SetRelativeScale3D(FVector(0.2 * FMath::Lerp(0.92, 1.0, Grown)));	// 큐브 속에서 배어 나온다.
		}
		else
		{
			Mesh->SetRelativeLocation(Trim.Place - Trim.Out * SunkDepth * (1.0 - Grown));
		}
	}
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

float AGravityCubeManager::GetGoldAlpha() const
{
	return ClearTime > 0 ? FMath::Clamp((ClearTime - GetClearFinaleTime()) / 0.8f, 0.f, 1.f) : 0.f;
}

float AGravityCubeManager::GetFlash(int32 PartIndex) const
{
	return FMath::Exp(-4.0 * (GetWorld()->GetTimeSeconds() - LockTimes[PartIndex]));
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
	CubeRoot->SetRelativeLocation(Lowered + FVector(0, 0, bExhibit ? 0.0 : Case->GetCubeLift()) + JoltImpact * 2.0 * FMath::Sin(JoltAge * 35.0) * FMath::Exp(-JoltAge * 12.0));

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
		if (Index == WarpingPart)
		{
			PartMeshes[Index]->SetRelativeScale3D(PartMeshes[Index]->GetRelativeScale3D() * WarpSize);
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
	FLinearColor Tint = FLinearColor::White;
	if (const FCubeBody* Body = GetBody(); Body && Body->Raw != FLinearColor::White)
	{
		int32 NumFilled = 0;
		for (const int32 Part : SlotParts)
		{
			NumFilled += ShownAssembled[Part] ? 1 : 0;
		}
		Ripeness = FMath::FInterpConstantTo(Ripeness, static_cast<float>(NumFilled) / SlotParts.Num(), GetWorld()->GetDeltaSeconds(), RipenSpeed);
		Tint = FMath::Lerp(Body->Raw, FLinearColor::White, Ripeness);
		for (const int32 Part : SlotParts)
		{
			PuzzleVisuals::SetColor(SlotCovers[Part], GetCube().Color * Tint);
		}
	}
	for (int32 Index = 0; Index < CoreMeshes.Num(); ++Index)
	{
		PuzzleVisuals::SetColor(CoreMeshes[Index], FMath::Lerp(CoreColors[Index], CoreColors[Index] * Bright, GoldAlpha) * Tint);
		if (Tunnel)
		{
			CoreMeshes[Index]->SetVisibility(!Level.IsTunnelCell(CoreCells[Index], ShownPhase));
		}
	}
	if (!TrimLights.IsEmpty())
	{
		// 부품을 끼운 면의 등이 번쩍이며 켜진다. 부품이 없는 면은 완성할 때 켜진다.
		const FCubeTrim& Trim = *GetBody()->Trims.FindByPredicate([](const FCubeTrim& Each) { return Each.Place == ECubeTrim::Lights; });
		for (const TPair<int32, int32>& Light : TrimLights)
		{
			const float On = Light.Value == INDEX_NONE ? GoldAlpha : ShownAssembled[Light.Value] ? 1.f + 3.f * GetFlash(Light.Value) : 0.f;
			PuzzleVisuals::SetColor(TrimMeshes[Light.Key], Trim.Color * FMath::Lerp(0.045f, 1.f, On));
		}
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
		WaitingShown[Index] = FMath::FInterpConstantTo(WaitingShown[Index], IsWaiting(Index) ? 1.f : 0.f, GetWorld()->GetDeltaSeconds(), 1.f / GravityTurnSeconds);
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
		PuzzleVisuals::SetColor(PartMeshes[Index], Color);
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
			const bool bBiasedSlot = Part.GetSlotGravity() == EPuzzleGravity::Biased;
			const FLinearColor Base = FMath::Lerp(FMath::Lerp(GravityColor(Part.GetSlotGravity()), bBiasedSlot ? WaitingBlue : WaitingBrass, WaitingShown[Index]), Gold, GoldAlpha) * (bFilled ? FMath::Max(Flash, FMath::Lerp(0.12f, FMath::Lerp(0.2f, 0.8f, Case->HidesCube() ? Uncovered : 0.f), GoldAlpha)) : bLocked ? LockedDim : FMath::Lerp(1.f, WaitingDim, WaitingShown[Index]));
			const TArray<TObjectPtr<USceneComponent>>& Edges = SlotRoots[Index]->GetAttachChildren();
			for (int32 Child = 0; Child < Edges.Num(); ++Child)
			{
				// 마지막은 구멍 안의 작은 모양이다.
				PuzzleVisuals::SetColor(CastChecked<UStaticMeshComponent>(Edges[Child]), Base * (Child == Edges.Num() - 1 ? 0.3f : 1.f));
			}
			SlotCovers[Index]->SetVisibility(Part.GetSlotPhase() > ShownPhase && !Level.IsTunnelCell(Part.Slot.GetValue(), ShownPhase));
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
			PuzzleVisuals::SetColor(HatchLamps[Index], Bump.bSunk == bShownHatchesTurned ? SinksColor : RisesColor);
		}
		// 해치는 회전이 딱 걸리는 박자에 맞춰 다 움직인다.
		const float MoveSeconds = Bump.bHatch && bHatchMoves && Stage == EStage::Turning ? FMath::Max(StageDuration * LatchPoint, 0.05f) : GateSeconds;
		BumpHeights[Index] = FMath::FInterpConstantTo(BumpHeights[Index], bUp ? 1.f : 0.f, GetWorld()->GetDeltaSeconds(), 1.f / MoveSeconds);
		BumpMeshes[Index]->SetVisibility(Bump.Phase == ShownPhase && (BumpHeights[Index] > 0 || Bump.bHatch));
	}

	UpdateHatches();

	for (UStaticMeshComponent* Mark : FloorMarks)
	{
		PuzzleVisuals::SetColor(Mark, Brass * (bBiasPreview ? IdleDim : 1.f));
	}
	for (UStaticMeshComponent* Mark : BiasMarks)
	{
		PuzzleVisuals::SetColor(Mark, Blue * (bBiasPreview ? 1.f : IdleDim));
	}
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
