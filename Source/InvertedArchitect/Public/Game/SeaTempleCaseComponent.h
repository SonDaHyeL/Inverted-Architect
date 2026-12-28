#pragma once

#include "Game/NatureCaseComponent.h"
#include "SeaTempleCaseComponent.generated.h"

class UPointLightComponent;

/** 큐브가 가운데에 떠 있는 둥근 신전. 무너진 돔의 틈으로 물빛이 내리고, 다 붙으면 꼭대기의 삼지창이 품은 보주가 켜진다. */
UCLASS()
class INVERTEDARCHITECT_API USeaTempleCaseComponent : public UNatureCaseComponent
{
	GENERATED_BODY()

public:
	USeaTempleCaseComponent();

	virtual void Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance) override;
	virtual void Animate(double DeltaSeconds, double Beat, double Open) override;
	virtual double GetViewDistance() const override { return 240.0; }
	/** 트인 앞쪽이 늘 보이도록 조금만 돈다. */
	virtual double GetSwayDegrees() const override { return 18.0; }
	virtual double GetViewYaw() const override { return 14.0; }
	virtual double GetViewHeight() const override { return -20.0; }
	virtual double GetFootDepth() const override { return 62.4; }

private:
	UPointLightComponent* AddLight(const FVector& Location, float Radius) const;

	/** 신전 둘레의 산호와 조개. */
	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> Clumps;

	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> Jellies;

	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> Bubbles;

	/** 돔의 틈에서 내리는 빛. */
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Beam;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Orb;

	UPROPERTY()
	TObjectPtr<UPointLightComponent> OrbLight;

	UPROPERTY()
	TObjectPtr<UPointLightComponent> BeamLight;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> BubbleMaterial;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> BeamMaterial;
};
