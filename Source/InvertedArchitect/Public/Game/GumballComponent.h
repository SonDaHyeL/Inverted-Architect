#pragma once

#include "Game/NatureDeviceComponent.h"
#include "GumballComponent.generated.h"

/** 스물여섯 번째 큐브: 부품을 끼울 때마다 껌볼과 동전, 사탕 줄무늬로 꾸며지는 사탕 뽑기 기계. */
UCLASS()
class INVERTEDARCHITECT_API UGumballComponent : public UNatureDeviceComponent
{
	GENERATED_BODY()

public:
	UGumballComponent();
};
