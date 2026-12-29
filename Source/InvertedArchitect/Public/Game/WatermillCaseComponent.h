#pragma once

#include "Game/NatureCaseComponent.h"
#include "WatermillCaseComponent.generated.h"

/** 짚으로 지붕을 인 방앗간. 바람개비가 있는 면이 위이고, 다 붙으면 물길이 열려 옆의 물레바퀴가 돈다. */
UCLASS()
class INVERTEDARCHITECT_API UWatermillCaseComponent : public UNatureCaseComponent
{
	GENERATED_BODY()

public:
	UWatermillCaseComponent();

	virtual void Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance) override;
	virtual void Animate(double DeltaSeconds, double Beat, double Open) override;
	virtual double GetViewDistance() const override { return 230.0; }
	virtual double GetViewYaw() const override { return 30.0; }
	virtual double GetViewHeight() const override { return -14.0; }
	virtual double GetFootDepth() const override { return 46.0; }

private:
	/** 큰 물레바퀴의 축. */
	UPROPERTY()
	TObjectPtr<USceneComponent> Wheel;

	/** 용마루 앞의 바람개비. */
	UPROPERTY()
	TObjectPtr<USceneComponent> Pinwheel;
	/** 바퀴 아래에서 이는 물거품. */
	UPROPERTY()
	TObjectPtr<USceneComponent> Foam;

	/** 물길과 바퀴로 쏟아지는 물. */
	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> Waters;

	double WheelDegrees = 0;
};
