#pragma once

#include "GameFramework/Pawn.h"
#include "PuzzleCameraPawn.generated.h"

class UCameraComponent;
class USpringArmComponent;

/** 큐브를 중심으로 도는 시점. */
UCLASS()
class INVERTEDARCHITECT_API APuzzleCameraPawn : public APawn
{
	GENERATED_BODY()

public:
	APuzzleCameraPawn();

	void Orbit(float YawDegrees, float PitchDegrees);
	void Zoom(float Steps);
	double GetViewYaw() const;

private:
	UPROPERTY()
	TObjectPtr<USpringArmComponent> Arm;

	UPROPERTY()
	TObjectPtr<UCameraComponent> Camera;
};
