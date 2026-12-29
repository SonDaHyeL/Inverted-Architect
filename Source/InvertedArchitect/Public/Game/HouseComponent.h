#pragma once

#include "Game/NatureDeviceComponent.h"
#include "HouseComponent.generated.h"

/** 서른 번째 큐브: 부품을 끼울 때마다 젤리와 지팡이 사탕, 아이싱으로 지어지는 과자 집. */
UCLASS()
class INVERTEDARCHITECT_API UHouseComponent : public UNatureDeviceComponent
{
	GENERATED_BODY()

public:
	UHouseComponent();
};
