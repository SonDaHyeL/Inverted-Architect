#include "Game/PuzzleCameraPawn.h"

#include "Camera/CameraComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/SpotLightComponent.h"
#include "Game/PuzzleVisuals.h"
#include "GameFramework/SpringArmComponent.h"

namespace
{
	const FRotator HomeRotation(-24, 144, 0);
	constexpr double UnderPitch = 32.0;	// 아래에서 올려다보는 시점
	constexpr double MaxPitch = 35.0;
	constexpr double MinDistance = 180.0;
	constexpr double MaxDistance = 500.0;
	constexpr double WallDistance = 585.0;	// 더 물러나면 공방의 선반에 가린다.
	constexpr double ZoomStep = 25.0;
	constexpr double ShowcaseZoomStep = 35.0;
	constexpr double ShowcaseNearest = 0.5;	// 완성품에는 처음 거리의 이만큼까지 다가간다.
	constexpr double ZoomSpeed = 10.0;
	constexpr float SettleSpeed = 6.f;
	constexpr double SettleMaxDegrees = 170.0;	// 반대쪽으로 돌 때도 1초에 이만큼만 돌아서 눈으로 따라갈 수 있다.
}

APuzzleCameraPawn::APuzzleCameraPawn()
{
	PrimaryActorTick.bCanEverTick = true;
	View = HomeRotation;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

	Arm = CreateDefaultSubobject<USpringArmComponent>(TEXT("Arm"));
	Arm->SetupAttachment(RootComponent);
	Arm->bDoCollisionTest = false;
	Arm->bEnableCameraRotationLag = true;
	Arm->CameraRotationLagSpeed = 15.f;
	Arm->TargetArmLength = 340.f;
	Arm->SetRelativeRotation(HomeRotation);

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(Arm);
	Camera->FieldOfView = 50.f;

	// 회전할 때 밝기가 출렁이지 않게 노출을 고정한다.
	FPostProcessSettings& Settings = Camera->PostProcessSettings;
	PuzzleVisuals::LockExposure(Settings);

	// 큐브에만 초점을 맞추고 주변은 흐리고 어둡게 둔다.
	Settings.bOverride_DepthOfFieldFstop = true;
	Settings.DepthOfFieldFstop = 1.2f;
	Settings.bOverride_DepthOfFieldFocalDistance = true;
	Settings.DepthOfFieldFocalDistance = Arm->TargetArmLength;
	Settings.bOverride_VignetteIntensity = true;
	Settings.VignetteIntensity = 0.6f;

	LightRig = CreateDefaultSubobject<USceneComponent>(TEXT("LightRig"));
	LightRig->SetupAttachment(RootComponent);
	USpotLightComponent* Key = CreateDefaultSubobject<USpotLightComponent>(TEXT("KeyLight"));
	Key->SetupAttachment(LightRig);
	const FRotator KeyRotation(-50, 130, 0);
	Key->SetRelativeRotation(KeyRotation);
	Key->SetRelativeLocation(KeyRotation.Vector() * -520.0);
	Key->SetInnerConeAngle(18.f);
	Key->SetOuterConeAngle(32.f);
	Key->SetAttenuationRadius(1200.f);
	Key->SetIntensityUnits(ELightUnits::Candelas);
	Key->SetIntensity(90.f);
	Key->SetLightColor(FLinearColor(1.f, 0.85f, 0.65f));

	// 그림자 쪽 부품도 보이도록 반대편을 채운다.
	const TPair<const TCHAR*, FVector> Fills[] = {
		{TEXT("FillLight1"), FVector(-250, -200, 120)},
		{TEXT("FillLight2"), FVector(200, 250, 60)},
		{TEXT("FillLight3"), FVector(-100, 250, -40)}
	};
	for (const TPair<const TCHAR*, FVector>& Entry : Fills)
	{
		UPointLightComponent* Fill = CreateDefaultSubobject<UPointLightComponent>(Entry.Key);
		Fill->SetupAttachment(LightRig);
		Fill->SetRelativeLocation(Entry.Value);
		Fill->SetIntensity(3000.f);
		Fill->SetAttenuationRadius(500.f);
		Fill->SetCastShadows(false);
	}

	UnderLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("UnderLight"));
	UnderLight->SetupAttachment(LightRig);
	UnderLight->SetRelativeLocation(FVector(150, -110, -190));
	UnderLight->SetAttenuationRadius(500.f);
	UnderLight->SetCastShadows(false);
	UnderLight->SetIntensity(0.f);
}

void APuzzleCameraPawn::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	ShownZoom = FMath::FInterpTo(ShownZoom, ShowcaseZoom, static_cast<double>(DeltaSeconds), ZoomSpeed);
	if (!bLookingAround)
	{
		const FRotator Current = Arm->GetRelativeRotation();
		FRotator Step = (FMath::RInterpTo(Current, View, DeltaSeconds, SettleSpeed) - Current).GetNormalized();
		const double Fastest = FMath::Max(FMath::Abs(Step.Yaw), FMath::Abs(Step.Pitch));
		const double Limit = SettleMaxDegrees * DeltaSeconds;
		if (Fastest > Limit)
		{
			Step *= Limit / Fastest;
		}
		Arm->SetRelativeRotation(Current + Step);
	}
	LightRig->SetRelativeRotation(FRotator(0, Arm->GetRelativeRotation().Yaw - HomeRotation.Yaw, 0));
	UnderLight->SetIntensity(6000.f * FMath::Clamp(Arm->GetRelativeRotation().Pitch / UnderPitch, 0.0, 1.0));
}

void APuzzleCameraPawn::SetLookingAround(bool bEnabled)
{
	if (bLookingAround && !bEnabled)
	{
		View = Arm->GetRelativeRotation();
	}
	bLookingAround = bEnabled;
}

TOptional<FRotator> APuzzleCameraPawn::FindClearerView(TFunctionRef<int32(const FVector& ViewLocation)> GetHiddenScore, bool bAllowEqual) const
{
	int32 Fewest = GetHiddenScore(GetViewLocation()) + (bAllowEqual ? 1 : 0);
	const TOptional<FRotator> Above = FindCorner(HomeRotation.Pitch, GetHiddenScore, Fewest);
	--Fewest;	// 살짝 가려진 정도로는 내려가지 않는다. 구멍이 위쪽 시점을 등지고 있을 때만 올려다본다.
	const TOptional<FRotator> Under = FindCorner(UnderPitch, GetHiddenScore, Fewest);
	return Under ? Under : Above;
}

FRotator APuzzleCameraPawn::FindViewFromAbove(TFunctionRef<int32(const FVector& ViewLocation)> GetHiddenScore) const
{
	int32 Fewest = MAX_int32;
	return FindCorner(HomeRotation.Pitch, GetHiddenScore, Fewest).Get(GetNearestCorner());
}

TOptional<FRotator> APuzzleCameraPawn::FindCorner(double Pitch, TFunctionRef<int32(const FVector& ViewLocation)> GetHiddenScore, int32& Fewest) const
{
	TOptional<FRotator> Best;
	const FRotator Nearest = GetNearestCorner();
	// 조금만 돌아도 되는 쪽부터 본다.
	const double Side = FMath::FindDeltaAngleDegrees(Nearest.Yaw, View.Yaw) < 0 ? -90.0 : 90.0;
	for (const double Offset : {0.0, Side, -Side, 180.0})
	{
		const FRotator Corner(Pitch, FRotator::NormalizeAxis(Nearest.Yaw + Offset), 0);
		const int32 Hidden = GetHiddenScore(GetLocationFor(Corner));
		if (Hidden < Fewest)
		{
			Fewest = Hidden;
			Best = Corner;
		}
	}
	return Best;
}

FRotator APuzzleCameraPawn::GetNearestCorner() const
{
	const double Steps = FMath::RoundToDouble(FMath::FindDeltaAngleDegrees(HomeRotation.Yaw, View.Yaw) / 90.0);
	return FRotator(HomeRotation.Pitch, FRotator::NormalizeAxis(HomeRotation.Yaw + Steps * 90.0), 0);
}

FRotator APuzzleCameraPawn::GetOppositeView() const
{
	const FRotator Nearest = GetNearestCorner();
	return FRotator(Nearest.Pitch, FRotator::NormalizeAxis(Nearest.Yaw + 180.0), 0);
}

FRotator APuzzleCameraPawn::GetView() const
{
	return bLookingAround ? Arm->GetRelativeRotation() : View;
}

FVector APuzzleCameraPawn::GetViewLocation() const
{
	return bLookingAround ? Camera->GetComponentLocation() : GetLocationFor(View);
}

FVector APuzzleCameraPawn::GetLocationFor(const FRotator& Rotation) const
{
	return GetActorLocation() - Rotation.Vector() * Arm->TargetArmLength;
}

void APuzzleCameraPawn::Orbit(float YawDegrees, float PitchDegrees)
{
	FRotator Rotation = Arm->GetRelativeRotation();
	Rotation.Yaw += YawDegrees;
	Rotation.Pitch = FMath::Clamp(Rotation.Pitch + PitchDegrees, -80.0, MaxPitch);
	Arm->SetRelativeRotation(Rotation);
}

void APuzzleCameraPawn::SetShowcase(double Alpha, double Distance, double Height)
{
	const double Room = WallDistance - Arm->TargetArmLength;
	const double Full = FMath::Min(FMath::Min(Distance, Room) * Alpha + AsideBack, Room);
	bShowcase = Alpha > 0.5 && AsideBack <= 1.0;
	if (bShowcase)
	{
		ShowcaseReach = Arm->TargetArmLength + Full;
	}
	else
	{
		ShowcaseZoom = 0;
	}
	const double Back = Full - ShownZoom;
	Arm->SetRelativeLocation(FVector(0, 0, Height * Alpha));
	const double HalfWidth = (Arm->TargetArmLength + Back) * FMath::Tan(FMath::DegreesToRadians(Camera->FieldOfView * 0.5));
	Camera->SetRelativeLocation(FVector(-Back, -HalfWidth * AsideShift, 0));
	Camera->PostProcessSettings.DepthOfFieldFocalDistance = Arm->TargetArmLength + Back;
}

void APuzzleCameraPawn::SetAside(double Side, double Back)
{
	AsideShift = Side;
	AsideBack = Back;
}

void APuzzleCameraPawn::StepBack(double Distance)
{
	Arm->TargetArmLength = FMath::Clamp(Arm->TargetArmLength + Distance, MinDistance, MaxDistance);
	Camera->PostProcessSettings.DepthOfFieldFocalDistance = Arm->TargetArmLength;
}

void APuzzleCameraPawn::Zoom(float Steps)
{
	if (bShowcase)
	{
		// 물러날 자리는 벽까지뿐이라, 팔 길이가 아니라 완성품을 보는 거리에서 줄인다.
		ShowcaseZoom = FMath::Clamp(ShowcaseZoom + Steps * ShowcaseZoomStep, FMath::Min(ShowcaseReach - WallDistance, 0.0), ShowcaseReach * (1.0 - ShowcaseNearest));
		return;
	}
	StepBack(Steps * -ZoomStep);
}

void APuzzleCameraPawn::ResetShowcaseZoom()
{
	ShowcaseZoom = 0;
	ShownZoom = 0;
}
