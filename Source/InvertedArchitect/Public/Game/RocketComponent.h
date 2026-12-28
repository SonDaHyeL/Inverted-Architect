#pragma once

#include "Game/NatureDeviceComponent.h"
#include "RocketComponent.generated.h"

/** 열아홉 번째 큐브: 한가운데가 뚫린 로켓. */
UCLASS()
class INVERTEDARCHITECT_API URocketComponent : public UNatureDeviceComponent
{
	GENERATED_BODY()

public:
	URocketComponent();
};
