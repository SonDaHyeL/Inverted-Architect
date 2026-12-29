#pragma once

#include "Game/NatureDeviceComponent.h"
#include "SeasonsComponent.generated.h"

/** 열두 번째 큐브: 단계마다 계절이 바뀌고 자연의 규칙이 모두 섞이는 사계절. */
UCLASS()
class INVERTEDARCHITECT_API USeasonsComponent : public UNatureDeviceComponent
{
	GENERATED_BODY()

public:
	USeasonsComponent();
};
