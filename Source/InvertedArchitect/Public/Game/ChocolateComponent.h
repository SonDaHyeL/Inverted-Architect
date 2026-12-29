#pragma once

#include "Game/NatureDeviceComponent.h"
#include "ChocolateComponent.generated.h"

/** 스물일곱 번째 큐브: 부품을 끼울 때마다 견과와 금박, 하얀 초콜릿으로 꾸며지는 초콜릿. */
UCLASS()
class INVERTEDARCHITECT_API UChocolateComponent : public UNatureDeviceComponent
{
	GENERATED_BODY()

public:
	UChocolateComponent();
};
