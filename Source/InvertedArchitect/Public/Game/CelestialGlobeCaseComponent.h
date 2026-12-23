#pragma once

#include "Game/CubeCaseComponent.h"
#include "CelestialGlobeCaseComponent.generated.h"

class UPointLightComponent;

/** 황동 고리 안에서 도는 남빛 천구. 완성하면 새겨진 별이 풀려나 어두워진 공방을 별하늘로 채운다. 해가 있는 면이 위이고, 달이 있는 면이 앞이다. */
UCLASS()
class INVERTEDARCHITECT_API UCelestialGlobeCaseComponent : public UCubeCaseComponent
{
	GENERATED_BODY()

public:
	UCelestialGlobeCaseComponent();

	virtual void Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance) override;
	virtual FVector GetMechanismUp(const FVector& Out) const override;
	virtual void Animate(double DeltaSeconds, double Beat, double Open) override;
	virtual double GetRoomDim(double Open) const override;
	virtual double GetViewDistance() const override { return 150.0; }
	virtual double GetViewYaw() const override { return 24.0; }
	virtual double GetViewHeight() const override { return -8.0; }
	virtual double GetFootDepth() const override { return 100.0; }
	virtual bool KeepsCage() const override { return false; }

private:
	/** 기운 축으로 도는 천구. 별하늘도 여기에 붙어 함께 돈다. */
	UPROPERTY()
	TObjectPtr<USceneComponent> Sphere;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> SkyStars;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> SkyLines;

	UPROPERTY()
	TObjectPtr<UPointLightComponent> Glow;

	double SpinDegrees = 0;
};
