#pragma once

#include "Game/NatureCaseComponent.h"
#include "RocketCaseComponent.generated.h"

class UPointLightComponent;

/** 큐브를 통째로 감싼 통통한 로켓. 완성되면 통로였던 곳으로 불을 뿜으며 발사대에서 떠오른다. */
UCLASS()
class INVERTEDARCHITECT_API URocketCaseComponent : public UNatureCaseComponent
{
	GENERATED_BODY()

public:
	URocketCaseComponent();

	virtual void Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance) override;
	virtual void Animate(double DeltaSeconds, double Beat, double Open) override;
	virtual bool HidesCube() const override { return true; }
	virtual double GetHollowStep() const override { return 5.0; }
	virtual double GetCubeLift() const override { return Lift; }
	virtual double GetViewDistance() const override { return 390.0; }
	virtual double GetViewYaw() const override { return 24.0; }
	virtual double GetSwayDegrees() const override { return 26.0; }
	virtual double GetViewHeight() const override { return 16.0; }
	virtual double GetFootDepth() const override { return 88.0; }

private:
	/** 떠오를 때 탁자에 남는 발사대. */
	UPROPERTY()
	TObjectPtr<USceneComponent> Pad;

	UPROPERTY()
	TObjectPtr<USceneComponent> Flame;

	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> Puffs;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Lamps;

	UPROPERTY()
	TObjectPtr<UPointLightComponent> CabinLight;

	UPROPERTY()
	TObjectPtr<UPointLightComponent> FlameLight;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> BubbleMaterial;

	double Lift = 0;
};
