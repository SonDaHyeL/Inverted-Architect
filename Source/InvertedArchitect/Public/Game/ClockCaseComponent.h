#pragma once

#include "Game/CubeCaseComponent.h"
#include "ClockCaseComponent.generated.h"

/** 시계판이 앞을 보는 나무 탁상시계. */
UCLASS()
class INVERTEDARCHITECT_API UClockCaseComponent : public UCubeCaseComponent
{
	GENERATED_BODY()

public:
	UClockCaseComponent();

	virtual void Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance) override;
};
