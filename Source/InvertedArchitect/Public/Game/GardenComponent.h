#pragma once

#include "Game/CubeDeviceComponent.h"
#include "GardenComponent.generated.h"

class UPointLightComponent;

/** 일곱 번째 큐브: 끼운 면마다 풀이 자라고 꽃이 피는 정원. 완성하면 온실 안에서 해바라기가 자란다. */
UCLASS()
class INVERTEDARCHITECT_API UGardenComponent : public UCubeDeviceComponent
{
	GENERATED_BODY()

public:
	UGardenComponent();

protected:
	virtual void BuildMechanism(int32 Index, FMechanism& Mechanism) override;
	virtual void Animate(int32 Index, FMechanism& Mechanism, double Beat) override;
	virtual double GetSpinDegrees(int32 Index, double Beat) const override;

private:
	/** 그 자리에 물이 있으면 1에서 0으로, 마르면 다시 1로 천천히 돌아온다. Place는 장치 기준이다. */
	double StayDry(int32 Index, const FMechanism& Mechanism, int32 Plant, const FVector& Place);
	/** 물이 닿는 포기를 뿌리로 움츠린다. 포기마다 NumPieces개의 조각이 차례로 들어 있다. */
	void ShrinkWetPlants(int32 Index, const FMechanism& Mechanism, int32 NumPlants, int32 NumPieces, double RootRadius);
	void AddButterfly(FMechanism& Mechanism, const FLinearColor& Color);
	/** First부터 다섯 조각이 나비 한 마리이다. Flap은 날개를 든 각도이다. */
	static void PoseButterfly(const TArray<UStaticMeshComponent*>& Movers, int32 First, const FVector& Location, const FQuat& Heading, double Size, double Flap);
	/** 온실의 꼭대기에 자라는 꽃밭. */
	void AnimateMeadow(const TArray<UStaticMeshComponent*>& Movers, int32 First, double Beat);

	/** 장치마다, 포기마다 물을 피해 움츠린 정도. */
	TMap<int32, TArray<float>> Shrunk;

	/** 열린 온실에 드는 아침 햇살. */
	UPROPERTY()
	TObjectPtr<UPointLightComponent> SunLight;
};
