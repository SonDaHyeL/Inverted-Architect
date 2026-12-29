#pragma once

#include "Game/NatureCaseComponent.h"
#include "RoverCaseComponent.generated.h"

class UPointLightComponent;

/** 큐브를 짐칸에 실은 탐사차. 완성되면 발밑의 작은 행성을 굴리며 달린다. */
UCLASS()
class INVERTEDARCHITECT_API URoverCaseComponent : public UNatureCaseComponent
{
	GENERATED_BODY()

public:
	URoverCaseComponent();

	virtual void Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance) override;
	virtual void Animate(double DeltaSeconds, double Beat, double Open) override;
	virtual double GetCubeLift() const override { return Lift; }
	virtual double GetViewDistance() const override { return 420.0; }
	virtual double GetViewYaw() const override { return -32.0; }
	virtual double GetSwayDegrees() const override { return 22.0; }
	virtual double GetViewHeight() const override { return -4.0; }
	virtual double GetFootDepth() const override { return 86.0; }

private:
	/** 땅 위에 놓인 것 하나. 행성과 함께 돌다가 받침의 가장자리에서 사라진다. */
	struct FThing
	{
		USceneComponent* Pivot = nullptr;
		double Side = 0;
		double Degrees = 0;
		double Size = 1;
	};

	UPROPERTY()
	TObjectPtr<USceneComponent> Ground;

	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> Wheels;

	UPROPERTY()
	TObjectPtr<USceneComponent> Dish;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Lamps;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Headlights;

	UPROPERTY()
	TObjectPtr<UPointLightComponent> RoadLight;

	UPROPERTY()
	TObjectPtr<UPointLightComponent> CabinLight;

	TArray<FThing> Things;
	/** 달린 거리(cm). */
	double Driven = 0;
	double Lift = 0;
};
