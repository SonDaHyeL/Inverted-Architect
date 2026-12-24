#pragma once

#include "Game/NatureCaseComponent.h"
#include "ShipwreckCaseComponent.generated.h"

class UPointLightComponent;

/** 앞에 자물쇠가 걸린 유리 진열장. 푼 큐브가 안에 남고, 지붕의 모래에는 기울어진 배와 보물 상자가 놓인다. */
UCLASS()
class INVERTEDARCHITECT_API UShipwreckCaseComponent : public UNatureCaseComponent
{
	GENERATED_BODY()

public:
	UShipwreckCaseComponent();

	virtual void Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance) override;
	virtual void Animate(double DeltaSeconds, double Beat, double Open) override;
	virtual double GetViewDistance() const override { return 285.0; }
	virtual double GetViewYaw() const override { return 24.0; }
	virtual double GetViewHeight() const override { return 30.0; }
	virtual double GetFootDepth() const override { return 57.0; }

private:
	/** 지붕과 바닥의 산호와 바위. */
	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> Clumps;

	/** 경첩을 축으로 열리는 보물 상자의 뚜껑. */
	UPROPERTY()
	TObjectPtr<USceneComponent> Lid;

	/** 고리에 걸려 흔들리는 자물쇠. */
	UPROPERTY()
	TObjectPtr<USceneComponent> Lock;

	UPROPERTY()
	TObjectPtr<UPointLightComponent> Gleam;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> BubbleMaterial;
};
