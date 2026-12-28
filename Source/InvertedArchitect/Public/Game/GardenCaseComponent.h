#pragma once

#include "Game/CubeCaseComponent.h"
#include "GardenCaseComponent.generated.h"

/** 호두나무 받침 위에 선 유리 온실. 해바라기가 있는 면이 위이고, 다 붙으면 지붕 네 짝이 꽃잎처럼 열린다. */
UCLASS()
class INVERTEDARCHITECT_API UGardenCaseComponent : public UCubeCaseComponent
{
	GENERATED_BODY()

public:
	UGardenCaseComponent();

	virtual void Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance) override;
	virtual FVector GetMechanismUp(const FVector& Out) const override;
	virtual void SetOpen(double Open) override;
	virtual double GetViewDistance() const override { return 185.0; }
	virtual double GetViewYaw() const override { return 24.0; }
	virtual double GetViewHeight() const override { return -24.0; }
	virtual double GetFootDepth() const override { return 47.0; }
	virtual bool KeepsCage() const override { return false; }
	virtual bool HidesCube() const override { return false; }

private:
	/** 지붕 네 짝의 경첩. */
	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> Hinges;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> GlassMaterial;
};
