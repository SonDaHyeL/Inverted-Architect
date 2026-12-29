// AGravityCubeManager: 완성 연출
#include "Game/GravityCubeManager.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Game/CubeCaseComponent.h"
#include "Game/CubeDeviceComponent.h"
#include "Game/GravityCubeShared.h"
#include "Game/PuzzleCube.h"
#include "Game/PuzzleVisuals.h"
#include "Game/TunnelComponent.h"
#include "Game/WorkshopSet.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"

using namespace GravityCube;

namespace
{
	constexpr float ClearSwaySpeed = 0.35f;
	constexpr float BiasShowSeconds = 0.35f;	// 편향 표시가 나타나거나 사라지는 시간
	constexpr float ClearDelay = 0.4f;
	// 음 여섯 개 다음에 외장이 한 묶음씩 붙고, 탁자에 닿을 때 종이 울린다. 단위는 GetClearInterval이다.
	constexpr float CaseStart = 6.f;
	constexpr float SetDownStart = CaseStart + UCubeCaseComponent::NumSteps + 0.5f;
	constexpr float FinaleSteps = 14.f;
	constexpr int32 LowestClearNote = 64;	// 완성을 알리는 여섯 음이 시작하는 높이. 미디 번호이다.
	constexpr int32 LowestCaseNote = 60;
	constexpr float HushSteps = 16.f;		// 마지막 종이 울린 뒤 노래가 제 크기로 돌아오는 동안
	constexpr double SwallowMargin = 20.0;		// 하늘이 카메라를 넉넉히 지난 뒤에 공방을 치운다.
	constexpr float PutBackSeconds = 0.4f;
	constexpr double CaseMargin = 3.5;		// 줄어든 유리 상자와 몸통의 사이
	const FLinearColor CageBrass(0.75f, 0.42f, 0.12f);
}

void AGravityCubeManager::ShowFinished(double ViewYaw)
{
	Session.Finish();
	Device->SetSoftStart();	// 앞 노래가 잦아드는 동안 서서히 들어온다.
	const FPuzzleState& State = Session.GetState();
	ShownPhase = State.CurrentPhase;
	ShownAssembled = State.Assembled;
	ShownWrapped = State.Wrapped;
	for (int32 Index = 0; Index < ShownCells.Num(); ++Index)
	{
		ShownCells[Index] = FVector(State.PartCells[Index]);
	}
	Standing = Case->GetStandingRotation(-FRotator(0, ViewYaw + Case->GetViewYaw(), 0).Vector());
	// 마지막 종이 울리고 노래가 제 크기로 돌아온 다음부터 이어 간다.
	ClearStart = 0;
	ClearGap = 0;
	ClearStep = SlotParts.Num() + UCubeCaseComponent::NumSteps + 1;
	ClearTime = GetClearFinaleTime() + FMath::Max<float>(HushSteps * GetClearInterval(), OpenSeconds);
	ClearBeat = Device->GetBeat() - ClearTime / Device->GetBeatSeconds();
	Entrance = 1;
}

void AGravityCubeManager::TickClear(float DeltaSeconds)
{
	if (ClearTime == 0)
	{
		ClearStart = Device->GetSecondsToBeat(ClearDelay);
		ClearBeat = Device->GetBeat();
		ClearGap = 0;
		ClearGap = Device->GetBeatsToBar(ClearBeat + GetClearFinaleTime() / Device->GetBeatSeconds()) * 2.0;
		LastNote = LowestClearNote - 1;
		const APlayerCameraManager* Camera = UGameplayStatics::GetPlayerCameraManager(this, 0);
		Standing = Case->GetStandingRotation(-FRotator(0, (Camera ? Camera->GetCameraRotation().Yaw : 0) + Case->GetViewYaw(), 0).Vector());
	}
	ClearTime = FMath::Max((Device->GetBeat() - ClearBeat) * Device->GetBeatSeconds(), UE_SMALL_NUMBER);
	const float ClearInterval = GetClearInterval();
	const float Heard = ClearTime + 0.5f * FMath::Min(DeltaSeconds, 0.05f);	// 다음 프레임보다 지금이 박자에 가까우면 지금 낸다.
	const int32 NumNotes = SlotParts.Num() + FMath::RoundToInt32(ClearGap);	// 마디를 기다리는 동안에도 구멍을 다시 돌며 이어서 울린다.
	while (ClearStep < NumNotes && Heard >= ClearStart + ClearStep * ClearInterval)
	{
		LockTimes[SlotParts[ClearStep++ % SlotParts.Num()]] = GetWorld()->GetTimeSeconds();
		PlayNote();
	}
	while (ClearStep >= NumNotes && ClearStep < NumNotes + UCubeCaseComponent::NumSteps && Heard >= ClearStart + (CaseStart + ClearGap + 1 + ClearStep - NumNotes) * ClearInterval)
	{
		// 외장이 붙을 때마다 딱 걸리고, 여섯 음이 작게 한 번 더 올라간다.
		if (ClearStep++ == NumNotes)
		{
			LastNote = LowestCaseNote - 1;
		}
		PlayEffect(GetSounds().Lock, 0.4f);
		PlayNote(0.3f);
	}
	Device->SetHush(Heard < GetClearFinaleTime() ? 0.f : FMath::Clamp(2.f * (1.f - (ClearTime - GetClearFinaleTime()) / (HushSteps * ClearInterval)), 0.f, 1.f));
	if (Heard < GetClearFinaleTime())
	{
		return;
	}
	if (ClearStep == NumNotes + UCubeCaseComponent::NumSteps)
	{
		++ClearStep;
		PlayEffect(GetSounds().Land, 0.8f, 0.7f);
		Device->PlayChime();
	}
	ClearSpin = Case->GetSwayDegrees() * FMath::Sin((ClearTime - GetClearFinaleTime()) * ClearSwaySpeed);
}

void AGravityCubeManager::UpdateShowcase(float DeltaSeconds)
{
	if (ClearTime > 0)
	{
		const float ClearInterval = GetClearInterval();
		const float Step = (ClearTime - ClearStart) / ClearInterval;
		Stand = FMath::Clamp(ClearTime / (ClearStart + (CaseStart + ClearGap) * ClearInterval), 0.f, 1.f);
		CaseSteps = FMath::Clamp(Step - ClearGap - CaseStart, 0.f, static_cast<float>(UCubeCaseComponent::NumSteps));
		SetDown = FMath::Clamp((Step - ClearGap - SetDownStart) / (FinaleSteps - SetDownStart), 0.f, 1.f);
		Open = FMath::Clamp((ClearTime - GetClearFinaleTime()) / OpenSeconds, 0.f, 1.f);
	}
	else
	{
		const float Amount = DeltaSeconds / PutBackSeconds;
		Stand = FMath::Max(Stand - Amount, 0.f);
		CaseSteps = FMath::Max(CaseSteps - Amount * UCubeCaseComponent::NumSteps, 0.0);
		SetDown = FMath::Max(SetDown - Amount, 0.f);
		Open = FMath::Max(Open - Amount, 0.0);
		ClearSpin *= Stand;
	}
	Case->SetSteps(CaseSteps);
	Case->SetOpen(Open);
	Case->Animate(DeltaSeconds, Device->GetBeat(), Open);
	Device->SetShowcase(CaseSteps, Open);
	if (const bool bNowHollow = CaseSteps >= Case->GetHollowStep(); bNowHollow != bHollow)
	{
		bHollow = bNowHollow;
		const auto Hide = [this](USceneComponent* Component)
		{
			if (Component)
			{
				Component->SetHiddenInGame(bHollow, true);	// 보이기는 저마다 매 프레임 정하므로 건드리지 않는다.
			}
		};
		const auto HideAll = [&Hide](const auto& Components)
		{
			for (const auto& Component : Components)
			{
				Hide(Component);
			}
		};
		HideAll(CoreMeshes);
		HideAll(TrimMeshes);
		HideAll(PartMeshes);
		HideAll(SlotRoots);
		HideAll(SlotCovers);
		Hide(Device);
		Hide(Tunnel);
	}
	if (AWorkshopSet* Workshop = bExhibit ? nullptr : Cast<AWorkshopSet>(UGameplayStatics::GetActorOfClass(this, AWorkshopSet::StaticClass())))
	{
		Workshop->SetDim(Case->GetRoomDim(Open));
		Workshop->SetAway(Case->GetRoomAway(Open));
		Workshop->PushDown(Case->GetSkyRadius() > 0 ? Case->GetComponentLocation().Z - Case->GetSkyRadius() - 3.0 : 0.0);
		const APlayerCameraManager* Camera = UGameplayStatics::GetPlayerCameraManager(this, 0);
		Workshop->SetSwallowed(Camera && Case->GetSkyRadius() > FMath::Min(FVector::Dist(Camera->GetCameraLocation(), Case->GetComponentLocation()) + SwallowMargin, AWorkshopSet::ClearRadius));
	}

	const float Alpha = FMath::SmoothStep(0.f, 1.f, Stand);
	const FVector Half = GetHalfSize();
	CageRoot->SetRelativeScale3D(FMath::Lerp(FVector::OneVector, (Half - CellSize + CaseMargin) / (Half + 1.0), static_cast<double>(Alpha)));
	// 진열장에서는 유리 상자를 빼고, 외장의 모서리 장식으로 쓰일 때만 보인다.
	CageRoot->SetVisibility((!bExhibit && Alpha < 1.f) || (Case->KeepsCage() && (!bExhibit || Alpha >= 1.f)), true);
	for (UStaticMeshComponent* Mesh : CageMeshes)
	{
		PuzzleVisuals::SetColor(Mesh, FMath::Lerp(GetFrameColor(GetCube()), CageBrass, Alpha));
	}
	for (UStaticMeshComponent* Mesh : GlassMeshes)
	{
		Mesh->SetVisibility(!bExhibit && Alpha < 0.9f);
	}
	// 퍼즐을 풀 때만 필요한 표시는 접는다.
	const FVector Marks(FMath::Max(1.f - Alpha, 0.001f));
	const bool bNeedsBias = Session.GetLevel().NeedsBias(ShownPhase, ShownAssembled);
	BiasShown = FMath::FInterpConstantTo(BiasShown, bNeedsBias ? 1.f : 0.f, DeltaSeconds, 1.f / BiasShowSeconds);
	BiasRoot->SetRelativeScale3D(Marks * FMath::Max(FMath::SmoothStep(0.f, 1.f, BiasShown), 0.001f));
	FloorRoot->SetRelativeScale3D(Marks);
	BiasRoot->SetVisibility(!bExhibit && Alpha < 1.f && BiasShown > 0, true);
	FloorRoot->SetVisibility(!bExhibit && Alpha < 1.f, true);
}

double AGravityCubeManager::GetPlayDistance() const
{
	return 340.0 + (Session.GetLevel().GridSize.GetMax() - 5) * 40.0;
}

double AGravityCubeManager::GetShowcaseHeight() const
{
	return Case->GetViewHeight();
}

double AGravityCubeManager::GetShowcaseAlpha() const
{
	return FMath::SmoothStep(0.0, 1.0, static_cast<double>(SetDown));
}

double AGravityCubeManager::GetShowcaseDistance() const
{
	return Case->GetViewDistance();
}

float AGravityCubeManager::GetClearInterval() const
{
	return Device->GetBeatSeconds() * 0.5;
}

float AGravityCubeManager::GetClearFinaleTime() const
{
	return ClearStart + (FinaleSteps + ClearGap) * GetClearInterval();
}
