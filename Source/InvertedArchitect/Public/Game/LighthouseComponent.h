#pragma once

#include "Game/CubeDeviceComponent.h"
#include "LighthouseComponent.generated.h"

class USpotLightComponent;

/** 다섯 번째 큐브: 완성하면 불빛이 공방을 도는 등대. */
UCLASS()
class INVERTEDARCHITECT_API ULighthouseComponent : public UCubeDeviceComponent
{
	GENERATED_BODY()

public:
	ULighthouseComponent();

protected:
	virtual void BuildMechanism(int32 Index, FMechanism& Mechanism) override;
	virtual void Animate(int32 Index, FMechanism& Mechanism, double Beat) override;
	virtual double GetSpinDegrees(int32 Index, double Beat) const override;

private:
	/** 등실의 가운데. 완성하면 렌즈와 빛줄기가 여기에서 돈다. */
	UPROPERTY()
	TObjectPtr<USceneComponent> Lantern;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Lens;

	/** 서로 반대쪽을 비추는 두 줄기. */
	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> Beams;

	UPROPERTY()
	TArray<TObjectPtr<USpotLightComponent>> SpotLights;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> BeamMaterial;
};
