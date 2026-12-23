#pragma once

#include "Game/CubeCaseComponent.h"
#include "BirdCageCaseComponent.generated.h"

/** 받침 위에 선 금빛 새장. 둥지가 있는 면이 위이고, 다 붙으면 앞문 두 짝이 열린다. */
UCLASS()
class INVERTEDARCHITECT_API UBirdCageCaseComponent : public UCubeCaseComponent
{
	GENERATED_BODY()

public:
	UBirdCageCaseComponent();

	virtual void Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance) override;
	virtual FVector GetMechanismUp(const FVector& Out) const override;
	virtual void SetOpen(double Open) override;
	virtual double GetViewDistance() const override { return 125.0; }

private:
	/** 오른쪽, 왼쪽 문의 경첩. */
	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> Hinges;
};
