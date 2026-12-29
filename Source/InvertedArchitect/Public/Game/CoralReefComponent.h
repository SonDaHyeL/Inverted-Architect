#pragma once

#include "Game/NatureDeviceComponent.h"
#include "CoralReefComponent.generated.h"

/** 열세 번째 큐브: 공기방울을 타고 떠오르는 산호초. */
UCLASS()
class INVERTEDARCHITECT_API UCoralReefComponent : public UNatureDeviceComponent
{
	GENERATED_BODY()

public:
	UCoralReefComponent();
};
