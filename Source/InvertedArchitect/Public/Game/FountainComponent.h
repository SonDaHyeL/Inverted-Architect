#pragma once

#include "Game/NatureDeviceComponent.h"
#include "FountainComponent.generated.h"

/** 스물아홉 번째 큐브: 부품을 끼울 때마다 과일과 크림, 흐르는 초콜릿이 더해지는 쇼트케이크. */
UCLASS()
class INVERTEDARCHITECT_API UFountainComponent : public UNatureDeviceComponent
{
	GENERATED_BODY()

public:
	UFountainComponent();
};
