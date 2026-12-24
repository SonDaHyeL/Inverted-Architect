#pragma once

#include "Game/NatureDeviceComponent.h"
#include "WatermillComponent.generated.h"

/** 여덟 번째 큐브: 부품이 수문을 열어 물길을 돌리는 물레방아. */
UCLASS()
class INVERTEDARCHITECT_API UWatermillComponent : public UNatureDeviceComponent
{
	GENERATED_BODY()

public:
	UWatermillComponent();
};
