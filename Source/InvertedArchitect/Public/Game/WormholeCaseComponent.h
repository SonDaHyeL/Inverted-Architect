#pragma once

#include "Game/NatureCaseComponent.h"
#include "WormholeCaseComponent.generated.h"

class UPointLightComponent;

/** 고대의 고리 안에 뜬 큐브. 완성되면 고리에 소용돌이가 열리고, 큐브가 그 앞에서 천천히 돈다. */
UCLASS()
class INVERTEDARCHITECT_API UWormholeCaseComponent : public UNatureCaseComponent
{
	GENERATED_BODY()

public:
	UWormholeCaseComponent();

	virtual void Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance) override;
	virtual void Animate(double DeltaSeconds, double Beat, double Open) override;
	virtual double GetCubeLift() const override { return Lift; }
	virtual FQuat GetCubeTumble() const override { return Tumble; }
	virtual double GetRoomDim(double Open) const override { return 0.55 * Open; }
	virtual double GetViewDistance() const override { return 470.0; }
	virtual double GetViewYaw() const override { return -14.0; }
	virtual double GetSwayDegrees() const override { return 24.0; }
	virtual double GetViewHeight() const override { return -8.0; }
	virtual double GetFootDepth() const override { return 102.0; }

private:
	/** 큐브와 함께 돌지도 떠오르지도 않는 것들. */
	UPROPERTY()
	TObjectPtr<USceneComponent> Still;

	UPROPERTY()
	TObjectPtr<USceneComponent> Swirl;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Arms;

	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> Ribbons;

	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> RibbonMeshes;

	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> Rocks;

	UPROPERTY()
	TObjectPtr<USceneComponent> Planet;

	UPROPERTY()
	TObjectPtr<USceneComponent> Diver;

	UPROPERTY()
	TObjectPtr<USceneComponent> DiverArm;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Lamps;

	UPROPERTY()
	TObjectPtr<UPointLightComponent> SwirlLight;

	UPROPERTY()
	TObjectPtr<UPointLightComponent> CubeLight;

	double Turned = 0;
	double Lift = 0;
	FQuat Tumble = FQuat::Identity;
};
