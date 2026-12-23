#pragma once

#include "Game/CubeDeviceComponent.h"
#include "MusicBoxComponent.generated.h"

class UPointLightComponent;

/** 두 번째 큐브: 완성하면 뚜껑이 열리고 인형이 춤추는 오르골. */
UCLASS()
class INVERTEDARCHITECT_API UMusicBoxComponent : public UCubeDeviceComponent
{
	GENERATED_BODY()

public:
	UMusicBoxComponent();

protected:
	virtual void BuildMechanism(int32 Index, FMechanism& Mechanism) override;
	virtual void Animate(int32 Index, FMechanism& Mechanism, double Beat) override;
	virtual double GetSpinDegrees(int32 Index, double Beat) const override;

private:
	/** 뚜껑이 열리면 인형을 비추는 빛. */
	UPROPERTY()
	TObjectPtr<UPointLightComponent> StageLight;
};
