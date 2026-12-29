#pragma once

#include "Game/NatureCaseComponent.h"
#include "ChocolateCaseComponent.generated.h"

/** 큐브가 가장 큰 한 알이 되는 초콜릿 상자. 완성되면 리본이 풀리고 뚜껑이 열린다. */
UCLASS()
class INVERTEDARCHITECT_API UChocolateCaseComponent : public UNatureCaseComponent
{
	GENERATED_BODY()

public:
	UChocolateCaseComponent();

	virtual void Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance) override;
	virtual void Animate(double DeltaSeconds, double Beat, double Open) override;
	virtual double GetViewDistance() const override { return 400.0; }
	virtual double GetViewYaw() const override { return -24.0; }
	virtual double GetSwayDegrees() const override { return 18.0; }
	virtual double GetViewHeight() const override { return 6.0; }
	virtual double GetFootDepth() const override { return 50.0; }

private:
	/** 상자에 담긴 초콜릿. 박자마다 차례로 뛴다. */
	struct FChoice
	{
		USceneComponent* Pivot = nullptr;
		FVector Home = FVector::ZeroVector;
		double Late = 0;
	};

	TArray<FChoice> Choices;

	UPROPERTY()
	TObjectPtr<USceneComponent> Lid;

	UPROPERTY()
	TObjectPtr<USceneComponent> Bow;
};
