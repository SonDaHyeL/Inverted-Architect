#pragma once

#include "Game/CubeDeviceComponent.h"
#include "ClockworkBirdComponent.generated.h"

class UPointLightComponent;

/** 세 번째 큐브: 완성하면 새장이 열리고 새가 날개를 펴는 태엽 새. */
UCLASS()
class INVERTEDARCHITECT_API UClockworkBirdComponent : public UCubeDeviceComponent
{
	GENERATED_BODY()

public:
	UClockworkBirdComponent();

protected:
	virtual void BuildMechanism(int32 Index, FMechanism& Mechanism) override;
	virtual void Animate(int32 Index, FMechanism& Mechanism, double Beat) override;
	virtual double GetSpinDegrees(int32 Index, double Beat) const override;

private:
	void AnimateBird(const TArray<UStaticMeshComponent*>& Movers, double Beat) const;

	/** 새장이 열리면 새를 비추는 빛. */
	UPROPERTY()
	TObjectPtr<UPointLightComponent> StageLight;
};
