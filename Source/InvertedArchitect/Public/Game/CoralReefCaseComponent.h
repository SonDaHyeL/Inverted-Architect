#pragma once

#include "Game/NatureCaseComponent.h"
#include "CoralReefCaseComponent.generated.h"

/** 산호가 자란 둥근 어항. 산호가 있는 면이 위이고, 다 붙으면 꼭대기에 산호 숲이 자라고 물고기와 해파리가 큐브를 돈다. */
UCLASS()
class INVERTEDARCHITECT_API UCoralReefCaseComponent : public UNatureCaseComponent
{
	GENERATED_BODY()

public:
	UCoralReefCaseComponent();

	virtual void Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance) override;
	virtual void Animate(double DeltaSeconds, double Beat, double Open) override;
	virtual double GetViewDistance() const override { return 185.0; }
	virtual double GetViewYaw() const override { return 26.0; }
	virtual double GetViewHeight() const override { return -4.0; }
	virtual double GetFootDepth() const override { return 50.0; }

private:
	/** 꼭대기와 모래 위의 산호와 조개. */
	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> Clumps;

	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> Jellies;

	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> Kelps;

	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> Fish;

	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> Bubbles;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> BubbleMaterial;
};
