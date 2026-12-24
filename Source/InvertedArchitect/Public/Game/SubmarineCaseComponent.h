#pragma once

#include "Game/NatureCaseComponent.h"
#include "SubmarineCaseComponent.generated.h"

class UPointLightComponent;

/** 큐브를 통째로 감싼 둥근 잠수함. 뱃머리의 유리 너머로 푼 큐브의 앞면이 보인다. */
UCLASS()
class INVERTEDARCHITECT_API USubmarineCaseComponent : public UNatureCaseComponent
{
	GENERATED_BODY()

public:
	USubmarineCaseComponent();

	virtual void Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance) override;
	virtual void Animate(double DeltaSeconds, double Beat, double Open) override;
	virtual double GetViewDistance() const override { return 330.0; }
	virtual double GetViewYaw() const override { return 34.0; }
	virtual double GetViewHeight() const override { return 2.0; }
	virtual double GetFootDepth() const override { return 86.0; }

private:
	UPROPERTY()
	TObjectPtr<USceneComponent> Propeller;

	/** 둘레를 둘러보는 잠망경. */
	UPROPERTY()
	TObjectPtr<USceneComponent> Scope;

	/** 양 옆에서 맞물려 도는 톱니바퀴. 큰 것과 작은 것이 번갈아 있다. */
	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> Gears;

	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> Puffs;

	/** 조종실의 불. */
	UPROPERTY()
	TObjectPtr<UPointLightComponent> Cabin;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> BubbleMaterial;

	double Turned = 0;
};
