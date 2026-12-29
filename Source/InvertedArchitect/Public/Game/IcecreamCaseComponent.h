#pragma once

#include "Game/NatureCaseComponent.h"
#include "IcecreamCaseComponent.generated.h"

class UPointLightComponent;

/** 창 안에 큐브가 든 아이스크림 트럭. 완성되면 바퀴가 돌고 박하색 풀밭 길을 달린다. */
UCLASS()
class INVERTEDARCHITECT_API UIcecreamCaseComponent : public UNatureCaseComponent
{
	GENERATED_BODY()

public:
	UIcecreamCaseComponent();

	virtual void Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance) override;
	virtual void Animate(double DeltaSeconds, double Beat, double Open) override;
	virtual double GetViewDistance() const override { return 560.0; }
	virtual double GetViewYaw() const override { return -30.0; }
	virtual double GetSwayDegrees() const override { return 20.0; }
	virtual double GetViewHeight() const override { return 10.0; }
	virtual double GetFootDepth() const override { return 68.0; }

private:
	TArray<USceneComponent*> Dashes;
	TArray<USceneComponent*> Wheels;

	UPROPERTY()
	TObjectPtr<USceneComponent> RoofCone;

	UPROPERTY()
	TObjectPtr<USceneComponent> Bell;

	UPROPERTY()
	TObjectPtr<USceneComponent> Parasol;

	UPROPERTY()
	TArray<TObjectPtr<UPointLightComponent>> Lamps;
};
