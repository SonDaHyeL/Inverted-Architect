#include "Game/PuzzleCameraPawn.h"

#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"

namespace
{
	const FRotator HomeRotation(-24, 144, 0);
	constexpr float ReturnSpeed = 6.f;
}

APuzzleCameraPawn::APuzzleCameraPawn()
{
	PrimaryActorTick.bCanEverTick = true;

	Arm = CreateDefaultSubobject<USpringArmComponent>(TEXT("Arm"));
	RootComponent = Arm;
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
	Settings.bOverride_AutoExposureMinBrightness = true;
	Settings.bOverride_AutoExposureMaxBrightness = true;
	Settings.AutoExposureMinBrightness = 1.f;
	Settings.AutoExposureMaxBrightness = 1.f;
}

void APuzzleCameraPawn::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (!bLookingAround)
	{
		Arm->SetRelativeRotation(FMath::RInterpTo(Arm->GetRelativeRotation(), HomeRotation, DeltaSeconds, ReturnSpeed));
	}
}

void APuzzleCameraPawn::Orbit(float YawDegrees, float PitchDegrees)
{
	FRotator Rotation = Arm->GetRelativeRotation();
	Rotation.Yaw += YawDegrees;
	Rotation.Pitch = FMath::Clamp(Rotation.Pitch + PitchDegrees, -80.0, 20.0);
	Arm->SetRelativeRotation(Rotation);
}

void APuzzleCameraPawn::Zoom(float Steps)
{
	Arm->TargetArmLength = FMath::Clamp(Arm->TargetArmLength - Steps * 25.f, 180.f, 500.f);
}

double APuzzleCameraPawn::GetControlYaw()
{
	return HomeRotation.Yaw;
}
