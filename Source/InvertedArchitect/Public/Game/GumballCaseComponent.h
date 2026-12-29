#pragma once

#include "Game/NatureCaseComponent.h"
#include "GumballCaseComponent.generated.h"

class UMaterialInterface;

/** 큐브가 몸통이 되는 사탕 뽑기 기계. 완성되면 손잡이가 돌고 껌볼이 굴러 나온다. */
UCLASS()
class INVERTEDARCHITECT_API UGumballCaseComponent : public UNatureCaseComponent
{
	GENERATED_BODY()

public:
	UGumballCaseComponent();

	virtual void Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance) override;
	virtual void Animate(double DeltaSeconds, double Beat, double Open) override;
	virtual double GetViewDistance() const override { return 580.0; }
	virtual double GetViewYaw() const override { return -34.0; }
	virtual double GetSwayDegrees() const override { return 22.0; }
	virtual double GetViewHeight() const override { return 14.0; }
	virtual double GetFootDepth() const override { return 82.0; }

private:
	double FirstBar = 0;

	/** 기계에서 나온 껌볼. 차례로 접시에 떨어졌다가 탁자로 굴러간다. */
	TArray<USceneComponent*> Rolling;
	TArray<USceneComponent*> Pile;

	UPROPERTY()
	TObjectPtr<USceneComponent> Handle;

	UPROPERTY()
	TObjectPtr<USceneComponent> Lolly;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> GlassMaterial;
};
