// AGravityCubeManager: 진열장에 놓인 모형으로 쓰일 때
#include "Game/GravityCubeManager.h"

#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Game/BubbleComponent.h"
#include "Game/CubeCaseComponent.h"
#include "Game/CubeDeviceComponent.h"
#include "Game/GravityCubeShared.h"
#include "Game/PuzzleCube.h"
#include "Game/CubeBody.h"
#include "Game/SeaSceneComponent.h"
#include "Game/TunnelComponent.h"
#include "Game/WaterStreamComponent.h"
#include "Materials/MaterialInstanceDynamic.h"

using namespace GravityCube;

namespace
{
	constexpr float ExhibitGray = 0.58f;	// 풀지 않은 모형에서 색을 빼는 정도
	constexpr float ExhibitDim = 0.85f;
	constexpr float ExhibitSpeed = 1.7f;	// 모형이 조립되는 빠르기
	constexpr float RestSeconds = 0.03f;	// 쉬는 모형이 움직이는 간격. 60프레임에서 두 프레임에 한 번이 되도록 1/30초보다 조금 짧다.
}

void AGravityCubeManager::SetExhibit(double Yaw, const FVector& FrontDirection)
{
	bExhibit = true;
	MusicVolume = 0;
	EffectVolume = 0;
	ExhibitYaw = Yaw;
	ExhibitFront = FrontDirection;
}

void AGravityCubeManager::FinishExhibit(bool bAssemble)
{
	bExhibitFinished = true;
	UnparkHiddenThings();
	const FPuzzleLevel& Level = Session.GetLevel();
	ShownPhase = Level.NumPhases;
	for (int32 Index = 0; Index < Level.Parts.Num(); ++Index)
	{
		if (Level.Parts[Index].Slot.IsSet())
		{
			ShownAssembled[Index] = true;
			ShownWrapped[Index] = false;
			ShownCells[Index] = FVector(Level.Parts[Index].Slot.GetValue());
		}
	}
	ClearStart = 0;
	ClearTime = bAssemble ? 0.01f : GetClearFinaleTime() + OpenSeconds;
	Settling = ExhibitSettle;
	RestDelta = FMath::Frac(CubeIndex * 0.618f) * RestSeconds;	// 모형마다 어긋나게 해서 한 프레임에 몰리지 않게 한다.
	SetExhibitActive(true);
}

void AGravityCubeManager::SetExhibitActive(bool bActive)
{
	SetActorTickEnabled(bActive);
	Device->SetComponentTickEnabled(bActive);
}

FBox AGravityCubeManager::GetExhibitBox(bool bFinished) const
{
	if (!bFinished)
	{
		const FVector Half = GetHalfSize() - CellSize;
		return FBox(-Half, Half).TransformBy(FTransform(CubeRotation));
	}
	const FVector Core = Standing.RotateVector(GetHalfSize() - CellSize).GetAbs();
	return FinishedBox + FBox(-Core, Core);
}

void AGravityCubeManager::TickExhibit(float DeltaSeconds)
{
	const float End = GetClearFinaleTime() + OpenSeconds;
	if (bExhibitFinished && ClearTime < End)
	{
		ClearTime = FMath::Min(ClearTime + DeltaSeconds * ExhibitSpeed, End);
	}
	else if (Settling <= 0)
	{
		if (!bExhibitFinished || IsHidden())
		{
			if (!bExhibitFinished)
			{
				ParkHiddenThings();
			}
			SetExhibitActive(false);
			return;
		}
		// 서른 개를 매 프레임 움직이면 무거우므로, 눈길이 간 것만 매번 움직이고 나머지는 서로 어긋나게 조금씩 쉰다.
		Device->SetComponentTickEnabled(false);
		RestDelta += DeltaSeconds;
		if (!bLively && RestDelta < RestSeconds)
		{
			return;
		}
		Device->TickComponent(RestDelta, LEVELTICK_All, &Device->PrimaryComponentTick);
		Case->Animate(RestDelta, Device->GetBeat(), Open);
		CubeRoot->SetRelativeRotation(Standing * Case->GetCubeTumble());
		RestDelta = 0;
		return;
	}
	else
	{
		Settling -= DeltaSeconds;
	}
	PhaseTime += DeltaSeconds;
	Entrance = 1;
	UpdateShowcase(DeltaSeconds);
	UpdateTransforms();
	UpdateColors();
	UpdateTrails(DeltaSeconds);
	UpdateWater(DeltaSeconds);
	UpdateBubbles(DeltaSeconds);
	UpdateTunnel(DeltaSeconds);
	UpdateWarps(DeltaSeconds);
	UpdateCaramels(DeltaSeconds);
	UpdateGrowth(DeltaSeconds);
	UpdateSeaScene(DeltaSeconds);
	HideLooseThings();
	FadeExhibitColors(static_cast<float>(1.0 - GetExhibitAlpha()));
}

void AGravityCubeManager::ParkHiddenThings()
{
	if (!Parked.IsEmpty())
	{
		return;
	}
	const TArray<USceneComponent*> Attached = CubeRoot->GetAttachChildren();
	for (USceneComponent* Child : Attached)
	{
		TArray<USceneComponent*> Branch;
		Child->GetChildrenComponents(true, Branch);
		Branch.Add(Child);
		const bool bShown = Branch.ContainsByPredicate([](const USceneComponent* Each) { return Each->IsA<UPrimitiveComponent>() && Each->IsVisible(); });
		if (!bShown)
		{
			Child->DetachFromComponent(FDetachmentTransformRules::KeepRelativeTransform);
			Parked.Add(Child);
		}
	}
}

void AGravityCubeManager::UnparkHiddenThings()
{
	for (const TWeakObjectPtr<USceneComponent>& Child : Parked)
	{
		if (Child.IsValid())
		{
			Child->AttachToComponent(CubeRoot, FAttachmentTransformRules::KeepRelativeTransform);
		}
	}
	Parked.Empty();
}

void AGravityCubeManager::HideLooseThings()
{
	for (USceneComponent* Flow : {static_cast<USceneComponent*>(Water), static_cast<USceneComponent*>(Bubbles)})
	{
		if (Flow)
		{
			Flow->SetVisibility(false, true);
		}
	}
	if (bExhibitFinished)
	{
		return;
	}
	// 테두리가 없으니 큐브에 면으로 닿지 않는 조각은 허공에 뜨고, 아래에 붙은 조각은 선반을 뚫는다.
	const FVector Core = GetHalfSize() - CellSize;
	const double Bottom = -CubeRotation.RotateVector(Core).GetAbs().Z;
	for (const TArray<TObjectPtr<UStaticMeshComponent>>* Meshes : {&PartMeshes, &BumpMeshes, &HatchBases})
	{
		for (UStaticMeshComponent* Mesh : *Meshes)
		{
			if (!Mesh)
			{
				continue;
			}
			const FVector Place = Mesh->GetRelativeLocation();
			const int32 NumOutside = (FMath::Abs(Place.X) > Core.X) + (FMath::Abs(Place.Y) > Core.Y) + (FMath::Abs(Place.Z) > Core.Z);
			if (NumOutside > 1 || CubeRotation.RotateVector(Place).Z < Bottom)
			{
				Mesh->SetVisibility(false, true);
			}
		}
	}
	for (UStaticMeshComponent* Outline : StepOutlines)
	{
		if (Outline)
		{
			Outline->SetVisibility(false, true);
		}
	}
	for (const FPuzzleTrail& Trail : Trails)
	{
		for (UStaticMeshComponent* Glow : Trail.Glows)
		{
			Glow->SetVisibility(false);
		}
		Trail.Light->SetVisibility(false);
	}
}

void AGravityCubeManager::FadeExhibitColors(float Amount)
{
	if (FadedColors.IsEmpty())
	{
		TInlineComponentArray<UStaticMeshComponent*> Shapes(this);
		for (const UStaticMeshComponent* Shape : Shapes)
		{
			UMaterialInstanceDynamic* Material = Cast<UMaterialInstanceDynamic>(Shape->GetMaterial(0));
			for (const TCHAR* Parameter : {TEXT("Color"), TEXT("MossColor")})
			{
				FLinearColor Color;
				if (Material && Material->GetVectorParameterValue(FMaterialParameterInfo(Parameter), Color))
				{
					FadedColors.Add({Material, Parameter, Color, Color});
				}
			}
		}
	}
	for (FFadedColor& Each : FadedColors)
	{
		UMaterialInstanceDynamic* Material = Each.Material.Get();
		FLinearColor Now;
		if (!Material || !Material->GetVectorParameterValue(FMaterialParameterInfo(Each.Parameter), Now))
		{
			continue;
		}
		if (!Now.Equals(Each.Shown, 1.e-4f))
		{
			Each.Original = Now;	// 그사이 제 색으로 다시 칠해졌다.
		}
		const float Gray = Each.Original.GetLuminance();
		const FLinearColor Goal = FMath::Lerp(Each.Original, FLinearColor(Gray, Gray, Gray, Each.Original.A), ExhibitGray * Amount) * FMath::Lerp(1.f, ExhibitDim, Amount);
		if (!Now.Equals(Goal, 1.e-4f))
		{
			Material->SetVectorParameterValue(Each.Parameter, Goal);
		}
		Each.Shown = Goal;
	}
}
