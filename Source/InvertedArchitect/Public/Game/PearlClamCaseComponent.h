#pragma once

#include "Game/NatureCaseComponent.h"
#include "PearlClamCaseComponent.generated.h"

class UPointLightComponent;

/** 유리와 황동으로 된 보석함. 푼 큐브가 안에 남고, 다 붙으면 뚜껑 위의 조개가 천천히 열려 진주가 빛난다. */
UCLASS()
class INVERTEDARCHITECT_API UPearlClamCaseComponent : public UNatureCaseComponent
{
	GENERATED_BODY()

public:
	UPearlClamCaseComponent();

	virtual void Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance) override;
	virtual void Animate(double DeltaSeconds, double Beat, double Open) override;
	virtual double GetViewDistance() const override { return 228.0; }
	virtual double GetViewYaw() const override { return 26.0; }
	virtual double GetViewHeight() const override { return 14.0; }
	virtual double GetFootDepth() const override { return 50.0; }

private:
	/** 뚜껑과 바닥에 놓인 산호와 조가비. */
	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> Clumps;

	/** 경첩을 축으로 열리는 위쪽 껍데기. */
	UPROPERTY()
	TObjectPtr<USceneComponent> Lid;

	UPROPERTY()
	TObjectPtr<USceneComponent> Pearl;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> PearlMesh;

	UPROPERTY()
	TObjectPtr<UPointLightComponent> PearlLight;

	/** 조개에서 피어오르는 방울. */
	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> Bubbles;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> BubbleMaterial;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> NacreMaterial;
};
