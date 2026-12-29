#pragma once

#include "Game/NatureCaseComponent.h"
#include "WaterfallIslandCaseComponent.generated.h"

/** 구름 위에 뜬 바위섬. 야자가 있는 면이 위이고, 다 붙으면 양옆으로 폭포가 쏟아지고 야자수가 자란다. */
UCLASS()
class INVERTEDARCHITECT_API UWaterfallIslandCaseComponent : public UNatureCaseComponent
{
	GENERATED_BODY()

public:
	UWaterfallIslandCaseComponent();

	virtual void Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance) override;
	virtual void Animate(double DeltaSeconds, double Beat, double Open) override;
	virtual double GetViewDistance() const override { return 262.0; }
	virtual double GetViewYaw() const override { return 30.0; }
	virtual double GetViewHeight() const override { return -26.0; }
	virtual double GetFootDepth() const override { return 106.0; }

private:
	/** 양 끝의 폭포. */
	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> Falls;

	UPROPERTY()
	TObjectPtr<USceneComponent> Palm;

	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> Fronds;

	/** 갈매기마다 몸통, 왼쪽 날개, 오른쪽 날개의 축. */
	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> Gulls;
	UPROPERTY()
	TObjectPtr<USceneComponent> Mist;
};
