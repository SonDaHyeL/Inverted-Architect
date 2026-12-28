#pragma once

#include "Game/NatureCaseComponent.h"
#include "PondCaseComponent.generated.h"

/** 돌을 두른 연못과 대나무 기둥. 연꽃이 있는 면이 위이고, 다 붙으면 꼭대기에 큰 연꽃이 핀다. */
UCLASS()
class INVERTEDARCHITECT_API UPondCaseComponent : public UNatureCaseComponent
{
	GENERATED_BODY()

public:
	UPondCaseComponent();

	virtual void Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance) override;
	virtual void Animate(double DeltaSeconds, double Beat, double Open) override;
	virtual double GetViewDistance() const override { return 260.0; }
	virtual double GetViewYaw() const override { return 26.0; }
	virtual double GetViewHeight() const override { return -14.0; }
	virtual double GetFootDepth() const override { return 42.0; }

private:
	/** 큰 연꽃의 꽃잎. 바깥 겹부터이다. */
	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> Petals;

	UPROPERTY()
	TObjectPtr<USceneComponent> Heart;

	/** 연못을 도는 잉어. */
	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> Fish;
	UPROPERTY()
	TObjectPtr<USceneComponent> Dragonfly;
	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> Wings;
};
