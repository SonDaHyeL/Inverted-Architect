#pragma once

#include "Game/NatureDeviceComponent.h"
#include "RoverComponent.generated.h"

/** 스물한 번째 큐브: 큐브를 짐칸에 싣고 작은 행성을 달리는 탐사차. */
UCLASS()
class INVERTEDARCHITECT_API URoverComponent : public UNatureDeviceComponent
{
	GENERATED_BODY()

public:
	URoverComponent();
};
