#pragma once

#include "Game/NatureCaseComponent.h"
#include "CupcakeCaseComponent.generated.h"

class UPointLightComponent;

/** 종이컵에 담긴 큐브 위에 크림과 체리를 얹은 컵케이크. 완성되면 방이 어두워지고 초에 불이 켜진다. */
UCLASS()
class INVERTEDARCHITECT_API UCupcakeCaseComponent : public UNatureCaseComponent
{
	GENERATED_BODY()

public:
	UCupcakeCaseComponent();

	virtual void Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance) override;
	virtual void Animate(double DeltaSeconds, double Beat, double Open) override;
	virtual double GetRoomDim(double Open) const override { return 0.45 * Grow(Open, 0.0, 0.6); }
	virtual double GetViewDistance() const override { return 370.0; }
	virtual double GetViewYaw() const override { return -38.0; }
	virtual double GetSwayDegrees() const override { return 20.0; }
	virtual double GetViewHeight() const override { return 4.0; }
	virtual double GetFootDepth() const override { return 38.5; }

private:
	/** 접시에서 박자마다 콩 뛰는 사탕. */
	struct FHopper
	{
		USceneComponent* Pivot = nullptr;
		FVector Home = FVector::ZeroVector;
		double Late = 0;
	};

	TArray<FHopper> Hoppers;

	UPROPERTY()
	TObjectPtr<USceneComponent> Cream;

	UPROPERTY()
	TObjectPtr<USceneComponent> Cherry;

	UPROPERTY()
	TObjectPtr<USceneComponent> Flame;

	UPROPERTY()
	TObjectPtr<UPointLightComponent> FlameLight;
};
