#pragma once

#include "Game/NatureCaseComponent.h"
#include "SaucerCaseComponent.generated.h"

class UPointLightComponent;

/** 큐브를 가운데에 끼운 비행접시. 완성되면 풀밭에서 떠올라, 통로에서 나온 빛으로 아기 양을 끌어 올린다. */
UCLASS()
class INVERTEDARCHITECT_API USaucerCaseComponent : public UNatureCaseComponent
{
	GENERATED_BODY()

public:
	USaucerCaseComponent();

	virtual void Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance) override;
	virtual void Animate(double DeltaSeconds, double Beat, double Open) override;
	virtual double GetCubeLift() const override { return Lift; }
	virtual double GetViewDistance() const override { return 450.0; }
	virtual double GetViewYaw() const override { return -4.0; }
	virtual double GetSwayDegrees() const override { return 20.0; }
	virtual double GetViewHeight() const override { return 6.0; }
	virtual double GetFootDepth() const override { return 68.0; }

private:
	/** 접시가 떠오를 때 탁자에 남는 풀밭. */
	UPROPERTY()
	TObjectPtr<USceneComponent> Meadow;

	UPROPERTY()
	TObjectPtr<USceneComponent> Lamb;

	UPROPERTY()
	TObjectPtr<USceneComponent> Arm;

	UPROPERTY()
	TObjectPtr<USceneComponent> Shaft;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Beam;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Spot;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Emitter;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Lamps;

	UPROPERTY()
	TObjectPtr<UPointLightComponent> BeamLight;

	UPROPERTY()
	TObjectPtr<UPointLightComponent> CabinLight;

	UPROPERTY()
	TObjectPtr<UPointLightComponent> CubeLight;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> BubbleMaterial;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> BeamMaterial;

	double Lift = 0;
};
