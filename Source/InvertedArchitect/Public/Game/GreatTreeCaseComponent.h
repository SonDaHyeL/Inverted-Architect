#pragma once

#include "Game/NatureCaseComponent.h"
#include "GreatTreeCaseComponent.generated.h"

/** 큐브 위에 뿌리내린 큰 나무. 새잎이 있는 면이 위이고, 다 붙으면 우듬지가 펼쳐지며 꽃이 피고 열매가 달린다. */
UCLASS()
class INVERTEDARCHITECT_API UGreatTreeCaseComponent : public UNatureCaseComponent
{
	GENERATED_BODY()

public:
	UGreatTreeCaseComponent();

	virtual void Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance) override;
	virtual void Animate(double DeltaSeconds, double Beat, double Open) override;
	virtual double GetViewDistance() const override { return 335.0; }
	virtual double GetViewYaw() const override { return 28.0; }
	virtual double GetViewHeight() const override { return 14.0; }
	virtual double GetFootDepth() const override { return 63.0; }

private:
	/** 우듬지의 잎 뭉치. 가지 끝에 하나씩 달려 있다. */
	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> Canopies;

	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> Blooms;
	/** 줄기를 쪼는 딱따구리. */
	UPROPERTY()
	TObjectPtr<USceneComponent> Bird;
	UPROPERTY()
	TObjectPtr<USceneComponent> BirdBody;
};
