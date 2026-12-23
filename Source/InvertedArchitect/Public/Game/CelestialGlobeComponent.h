#pragma once

#include "Game/CubeDeviceComponent.h"
#include "CelestialGlobeComponent.generated.h"

/** 여섯 번째 큐브: 별과 행성이 도는 천구의. 완성하면 공방에 별하늘이 펼쳐진다(UCelestialGlobeCaseComponent). */
UCLASS()
class INVERTEDARCHITECT_API UCelestialGlobeComponent : public UCubeDeviceComponent
{
	GENERATED_BODY()

public:
	UCelestialGlobeComponent();

protected:
	virtual void BuildMechanism(int32 Index, FMechanism& Mechanism) override;
	virtual void Animate(int32 Index, FMechanism& Mechanism, double Beat) override;
	virtual double GetSpinDegrees(int32 Index, double Beat) const override;
};
