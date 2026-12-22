#pragma once

#include "GameFramework/PlayerController.h"
#include "PuzzlePlayerController.generated.h"

class AGravityCubeManager;

/** 키보드와 마우스 입력을 큐브 조작과 시점 이동으로 바꾼다. */
UCLASS()
class INVERTEDARCHITECT_API APuzzlePlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	virtual void PlayerTick(float DeltaTime) override;

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type Reason) override;

private:
	void ShowHint(double CameraYawDegrees);
	FText GetPhaseText() const;
	FText GetNoticeText() const;

	UPROPERTY()
	TObjectPtr<AGravityCubeManager> Cube;

	TSharedPtr<SWidget> Hud;
};
