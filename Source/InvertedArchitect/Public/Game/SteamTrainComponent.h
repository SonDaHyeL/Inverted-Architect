#pragma once

#include "Game/CubeDeviceComponent.h"
#include "SteamTrainComponent.generated.h"

class UPointLightComponent;

/** 네 번째 큐브: 완성하면 기적을 울리며 달리는 증기 기관차. */
UCLASS()
class INVERTEDARCHITECT_API USteamTrainComponent : public UCubeDeviceComponent
{
	GENERATED_BODY()

public:
	USteamTrainComponent();

protected:
	virtual void BuildMechanism(int32 Index, FMechanism& Mechanism) override;
	virtual void Animate(int32 Index, FMechanism& Mechanism, double Beat) override;
	virtual double GetSpinDegrees(int32 Index, double Beat) const override;

private:
	/** 완성하면 기관차 앞을 비추는 전조등. */
	UPROPERTY()
	TObjectPtr<UPointLightComponent> HeadLight;
};
