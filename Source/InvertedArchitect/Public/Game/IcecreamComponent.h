#pragma once

#include "Game/NatureDeviceComponent.h"
#include "IcecreamComponent.generated.h"

/** 스물여덟 번째 큐브: 부품을 끼울 때마다 과자와 아이스크림이 얹히는 와플. */
UCLASS()
class INVERTEDARCHITECT_API UIcecreamComponent : public UNatureDeviceComponent
{
	GENERATED_BODY()

public:
	UIcecreamComponent();
};
