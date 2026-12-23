#pragma once

#include "Game/CubeCaseComponent.h"
#include "LighthouseCaseComponent.generated.h"

/** 바위 위에 선 등대. 등불이 있는 면이 위이고, 조타륜이 있는 면이 앞이다. */
UCLASS()
class INVERTEDARCHITECT_API ULighthouseCaseComponent : public UCubeCaseComponent
{
	GENERATED_BODY()

public:
	ULighthouseCaseComponent();

	virtual void Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance) override;
	virtual FVector GetMechanismUp(const FVector& Out) const override;
	virtual void Animate(double DeltaSeconds, double Beat, double Open) override;
	virtual double GetViewDistance() const override { return 160.0; }
	virtual double GetViewYaw() const override { return 38.0; }
	virtual double GetViewHeight() const override { return 17.0; }
	virtual double GetFootDepth() const override { return 94.0; }
	virtual bool KeepsCage() const override { return false; }

private:
	/** 바위에 부딪혀 하얗게 부서지는 물결. */
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Foam;
};
