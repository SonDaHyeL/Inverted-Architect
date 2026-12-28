#pragma once

#include "Game/NatureCaseComponent.h"
#include "StationCaseComponent.generated.h"

class UPointLightComponent;

/** 큰 고리에 둘러싸인 우주 정거장. 완성되면 받침에서 떠올라 창에 불이 돌고, 셔틀이 둘레를 난다. */
UCLASS()
class INVERTEDARCHITECT_API UStationCaseComponent : public UNatureCaseComponent
{
	GENERATED_BODY()

public:
	UStationCaseComponent();

	virtual void Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance) override;
	virtual void Animate(double DeltaSeconds, double Beat, double Open) override;
	virtual double GetCubeLift() const override { return Lift; }
	virtual double GetViewDistance() const override { return 500.0; }
	virtual double GetViewYaw() const override { return -16.0; }
	virtual double GetSwayDegrees() const override { return 24.0; }
	virtual double GetViewHeight() const override { return 2.0; }
	virtual double GetFootDepth() const override { return 92.0; }

private:
	UPROPERTY()
	TObjectPtr<USceneComponent> Base;

	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> Windows;

	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> Panels;

	UPROPERTY()
	TObjectPtr<USceneComponent> Shuttle;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Flame;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Lamps;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> BaseGlow;

	UPROPERTY()
	TObjectPtr<UPointLightComponent> BaseLight;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> BubbleMaterial;

	double Lift = 0;
};
