#pragma once

#include "GameFramework/Pawn.h"
#include "PuzzleCameraPawn.generated.h"

class UCameraComponent;
class USpringArmComponent;

/** 큐브를 중심으로 도는 시점. 네 방향 중 하나에 멈춰 있어서 조작 키가 화면에서 늘 같은 쪽을 가리킨다. */
UCLASS()
class INVERTEDARCHITECT_API APuzzleCameraPawn : public APawn
{
	GENERATED_BODY()

public:
	APuzzleCameraPawn();

	virtual void Tick(float DeltaSeconds) override;

	/** 켜져 있는 동안 자유롭게 둘러본다. 끄면 네 방향 중 가까운 쪽에 멈춘다. */
	void SetLookingAround(bool bEnabled);
	void Orbit(float YawDegrees, float PitchDegrees);
	void Zoom(float Steps);

	void SetViewYaw(double YawDegrees) { ViewYaw = YawDegrees; }

	/** 지금보다 GetHiddenScore가 가장 작아지는 방향. 더 나은 방향이 없으면 비어 있다. */
	TOptional<double> FindClearerYaw(TFunctionRef<int32(const FVector& ViewLocation)> GetHiddenScore) const;

	/** 조작 키의 기준 방향. 둘러보는 동안에는 바뀌지 않는다. */
	double GetControlYaw() const { return ViewYaw; }

	/** 둘러보는 중이면 지금 위치, 아니면 시점이 멈출 위치. */
	FVector GetViewLocation() const;

private:
	FVector GetRestLocation(double YawDegrees) const;

	bool bLookingAround = false;
	double ViewYaw = 0;

	UPROPERTY()
	TObjectPtr<USpringArmComponent> Arm;

	UPROPERTY()
	TObjectPtr<UCameraComponent> Camera;

	/** 시점과 함께 돌아서 어느 쪽에서 봐도 밝기가 같다. */
	UPROPERTY()
	TObjectPtr<USceneComponent> LightRig;
};