#pragma once

#include "Game/NatureCaseComponent.h"
#include "FountainCaseComponent.generated.h"

/** 큐브를 둘러 초콜릿이 쏟아지는 분수. 완성되면 줄기를 따라 초콜릿이 흐르고 과일이 떠다닌다. */
UCLASS()
class INVERTEDARCHITECT_API UFountainCaseComponent : public UNatureCaseComponent
{
	GENERATED_BODY()

public:
	UFountainCaseComponent();

	virtual void Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance) override;
	virtual void Animate(double DeltaSeconds, double Beat, double Open) override;
	virtual double GetViewDistance() const override { return 560.0; }
	virtual double GetViewYaw() const override { return -20.0; }
	virtual double GetSwayDegrees() const override { return 24.0; }
	virtual double GetViewHeight() const override { return 16.0; }
	virtual double GetFootDepth() const override { return 92.0; }

private:
	/** 초콜릿에 떠 있는 것. */
	struct FFloater
	{
		USceneComponent* Pivot = nullptr;
		FVector Home = FVector::ZeroVector;
		double Yaw = 0;
		double Tilt = 0;
	};

	/** 줄기를 타고 내려가는 초콜릿 방울. */
	struct FDrip
	{
		USceneComponent* Pivot = nullptr;
		double Angle = 0;
		double Late = 0;
		bool bUpper = false;
	};

	TArray<FFloater> Floaters;
	TArray<FDrip> Drips;
	TArray<USceneComponent*> Falls;

	UPROPERTY()
	TObjectPtr<USceneComponent> Pool;
};
