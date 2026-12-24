#pragma once

#include "Game/NatureDeviceComponent.h"
#include "PondComponent.generated.h"

/** 아홉 번째 큐브: 파란 부품을 둑으로 써서 물길을 바꾸는 연못. */
UCLASS()
class INVERTEDARCHITECT_API UPondComponent : public UNatureDeviceComponent
{
	GENERATED_BODY()

public:
	UPondComponent();
};
