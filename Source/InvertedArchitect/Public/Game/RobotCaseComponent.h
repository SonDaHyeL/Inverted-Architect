#pragma once

#include "Game/NatureCaseComponent.h"
#include "RobotCaseComponent.generated.h"

class UPointLightComponent;

/** 큐브가 몸통인 태엽 로봇. 완성되면 눈을 뜨고, 고개를 까딱이며 손을 흔든다. */
UCLASS()
class INVERTEDARCHITECT_API URobotCaseComponent : public UNatureCaseComponent
{
	GENERATED_BODY()

public:
	URobotCaseComponent();

	virtual void Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance) override;
	virtual void Animate(double DeltaSeconds, double Beat, double Open) override;
	virtual double GetViewDistance() const override { return 430.0; }
	virtual double GetViewYaw() const override { return -10.0; }
	virtual double GetSwayDegrees() const override { return 22.0; }
	virtual double GetViewHeight() const override { return 24.0; }
	virtual double GetFootDepth() const override { return 52.0; }

private:
	UPROPERTY()
	TObjectPtr<USceneComponent> Head;

	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> Eyes;

	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> EyeMeshes;

	UPROPERTY()
	TObjectPtr<USceneComponent> Arm;

	UPROPERTY()
	TObjectPtr<USceneComponent> Sprout;

	UPROPERTY()
	TObjectPtr<USceneComponent> Key;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Lamps;

	UPROPERTY()
	TObjectPtr<UPointLightComponent> HeartLight;

	double Wound = 0;
};
