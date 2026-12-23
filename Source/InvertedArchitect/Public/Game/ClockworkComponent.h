#pragma once

#include "Game/CubeDeviceComponent.h"
#include "ClockworkComponent.generated.h"

/** 첫 번째 큐브: 여섯 장치가 모여 가는 시계. */
UCLASS()
class INVERTEDARCHITECT_API UClockworkComponent : public UCubeDeviceComponent
{
	GENERATED_BODY()

public:
	UClockworkComponent();

protected:
	virtual void BuildMechanism(int32 Index, FMechanism& Mechanism) override;
	virtual void Animate(int32 Index, FMechanism& Mechanism, double Beat) override;
	virtual double GetSpinDegrees(int32 Index, double Beat) const override;
};
