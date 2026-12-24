#pragma once

#include "Game/NatureDeviceComponent.h"
#include "GreatTreeComponent.generated.h"

/** 열 번째 큐브: 물을 준 씨앗이 디딤돌로 자라는 큰 나무. */
UCLASS()
class INVERTEDARCHITECT_API UGreatTreeComponent : public UNatureDeviceComponent
{
	GENERATED_BODY()

public:
	UGreatTreeComponent();
};
