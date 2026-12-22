#pragma once

#include "GameFramework/PlayerController.h"
#include "PuzzlePlayerController.generated.h"

class AGravityCubeManager;
class STextBlock;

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

	/** 채울 구멍이 더 잘 보이는 쪽으로 시점을 돌린다. */
	void FaceHoles();
	TOptional<double> FindYawToHoles() const;

	/** 누르면 굴러갈 쪽이나 화살표가 향할 면에 키 글자를 띄운다. */
	void UpdateKeyLabels(bool bTurnBias, double CameraYawDegrees);
	FText GetPhaseText() const;
	FText GetNoticeText() const;

	UPROPERTY()
	TObjectPtr<AGravityCubeManager> Cube;

	/** 시점을 맞춰 준 마지막 단계. */
	int32 FacedPhase = INDEX_NONE;

	/** 힌트를 보여줄 때의 시점과, 그 뒤로 조작이 없었는지. */
	double HintYaw = 0;
	bool bHintShown = false;

	TSharedPtr<SWidget> Hud;
	TArray<TSharedRef<STextBlock>> KeyLabels;
};
