#pragma once

#include "Game/NatureDeviceComponent.h"
#include "ShipwreckComponent.generated.h"

/** 열네 번째 큐브: 성게가 방울을 터뜨리는 난파선. */
UCLASS()
class INVERTEDARCHITECT_API UShipwreckComponent : public UNatureDeviceComponent
{
	GENERATED_BODY()

public:
	UShipwreckComponent();
};
