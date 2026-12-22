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

	virtual void Tick(float DeltaSeconds) override;

	/** 켜져 있는 동안만 둘러본다. 끄면 원래 시점으로 돌아온다. */
	void SetLookingAround(bool bEnabled) { bLookingAround = bEnabled; }
	void Orbit(float YawDegrees, float PitchDegrees);
	void Zoom(float Steps);
	/** 조작 키의 기준 방향. 둘러보는 중에도 바뀌지 않는다. */
	static double GetControlYaw();

private:
	bool bLookingAround = false;

	UPROPERTY()
	TObjectPtr<USpringArmComponent> Arm;

	UPROPERTY()
	TObjectPtr<UCameraComponent> Camera;
};
