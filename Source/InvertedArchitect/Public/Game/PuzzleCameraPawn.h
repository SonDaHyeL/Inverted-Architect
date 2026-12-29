#pragma once

#include "GameFramework/Pawn.h"
#include "PuzzleCameraPawn.generated.h"

class UCameraComponent;
class UPointLightComponent;
class USpringArmComponent;

/** 큐브를 중심으로 자유롭게 도는 시점. */
UCLASS()
class INVERTEDARCHITECT_API APuzzleCameraPawn : public APawn
{
	GENERATED_BODY()

public:
	APuzzleCameraPawn();

	virtual void Tick(float DeltaSeconds) override;

	/** 켜져 있는 동안 자유롭게 둘러본다. 끄면 그 자리에 멈춘다. */
	void SetLookingAround(bool bEnabled);
	void Orbit(float YawDegrees, float PitchDegrees);
	/** 완성품을 보는 동안에는 완성품에 다가가거나 물러난다. 퍼즐을 풀 때의 거리는 그대로 남는다. */
	void Zoom(float Steps);
	void ResetShowcaseZoom();
	/** 음수면 다가간다. */
	void StepBack(double Distance);
	/** Alpha가 1이면 Distance만큼 물러나 탁자에 놓인 완성품의 Height를 화면 가운데에 둔다. */
	void SetShowcase(double Alpha, double Distance, double Height);
	/** 보고 있는 것을 화면 가운데에서 오른쪽으로 밀어 둔다. Side가 1이면 화면의 오른쪽 끝이고, Back만큼 더 물러난다. SetShowcase보다 먼저 부른다. */
	void SetAside(double Side, double Back);

	void SetView(const FRotator& Rotation) { View = Rotation; }
	/** 지금 보고 있거나 향하고 있는 시점. */
	FRotator GetView() const;

	/** 세 면이 고르게 보이는 위쪽 네 시점과 아래쪽 네 시점 중 지금보다 GetHiddenScore가 가장 작은 것. 더 나은 시점이 없으면 비어 있다. bAllowEqual이면 지금만큼만 보여도 고른다. 아래쪽은 위쪽보다 나을 때만 고른다. */
	TOptional<FRotator> FindClearerView(TFunctionRef<int32(const FVector& ViewLocation)> GetHiddenScore, bool bAllowEqual) const;
	/** 큐브의 반대쪽을 위에서 내려다보는 시점. */
	FRotator GetOppositeView() const;
	/** 위쪽 네 시점 중 GetHiddenScore가 가장 작은 것. 같으면 가까운 쪽을 고른다. */
	FRotator FindViewFromAbove(TFunctionRef<int32(const FVector& ViewLocation)> GetHiddenScore) const;

	/** 조작 키의 기준 방향. 둘러보는 동안에는 바뀌지 않는다. */
	double GetControlYaw() const { return View.Yaw; }

	/** 둘러보는 중이면 지금 위치, 아니면 시점이 멈출 위치. */
	FVector GetViewLocation() const;

private:
	/** 큐브의 세 면이 고르게 보이는 네 시점 중 지금과 가장 가까운 것. */
	FRotator GetNearestCorner() const;
	/** Pitch로 보는 네 시점 중 점수가 Fewest보다 작고 가장 작은 것. 찾으면 Fewest도 바꾼다. */
	TOptional<FRotator> FindCorner(double Pitch, TFunctionRef<int32(const FVector& ViewLocation)> GetHiddenScore, int32& Fewest) const;
	FVector GetLocationFor(const FRotator& Rotation) const;

	bool bLookingAround = false;
	double AsideShift = 0;
	double AsideBack = 0;
	bool bShowcase = false;
	/** 다가가지 않았을 때 완성품을 보는 거리. */
	double ShowcaseReach = 0;
	/** 휠로 완성품에 다가간 거리와, 그것을 부드럽게 따라가는 값. */
	double ShowcaseZoom = 0;
	double ShownZoom = 0;
	/** 둘러보지 않을 때 머무는 시점. */
	FRotator View;

	UPROPERTY()
	TObjectPtr<USpringArmComponent> Arm;

	UPROPERTY()
	TObjectPtr<UCameraComponent> Camera;

	/** 시점과 함께 돌아서 어느 쪽에서 봐도 밝기가 같다. */
	UPROPERTY()
	TObjectPtr<USceneComponent> LightRig;

	/** 아래에서 올려다볼 때만 켜서 밑면을 비춘다. */
	UPROPERTY()
	TObjectPtr<UPointLightComponent> UnderLight;
};