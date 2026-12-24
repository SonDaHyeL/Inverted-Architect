#pragma once

#include "Game/NatureDeviceComponent.h"
#include "PearlClamComponent.generated.h"

/** 열세 번째 큐브: 파란 부품을 천장으로 삼아 떠오르는 부품을 세우는 진주조개. */
UCLASS()
class INVERTEDARCHITECT_API UPearlClamComponent : public UNatureDeviceComponent
{
	GENERATED_BODY()

public:
	UPearlClamComponent();
};
