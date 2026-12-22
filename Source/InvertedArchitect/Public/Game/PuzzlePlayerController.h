#pragma once

#include "GameFramework/PlayerController.h"
#include "Puzzle/PuzzleOrientation.h"
#include "PuzzlePlayerController.generated.h"

class AGravityCubeManager;
class STextBlock;

/** 마우스와 키보드 입력을 큐브 조작과 시점 이동으로 바꾼다. */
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

	/** 왼쪽 버튼으로 큐브를 잡고 끄는 동안 손을 따라 돌린다. */
	void UpdateGrab(bool bTurnBias, double CameraYawDegrees);
	void Grab(const FVector2D& Mouse, bool bTurnBias);

	/** 채울 구멍이 더 잘 보이는 쪽으로 시점을 돌린다. */
	void FaceHoles();
	TOptional<double> FindYawToHoles() const;

	/** 힌트가 보이는 동안 끌어야 할 쪽에 표시를 띄운다. */
	void UpdateHintMarker();
	FText GetPhaseText() const;
	FText GetNoticeText() const;

	UPROPERTY()
	TObjectPtr<AGravityCubeManager> Cube;

	/** 시점을 맞춰 준 마지막 단계. */
	int32 FacedPhase = INDEX_NONE;

	/** 힌트로 알려준 회전과 그때의 시점. 조작하면 bHintShown이 꺼진다. */
	EPuzzleTurn HintTurn = EPuzzleTurn::RollForward;
	bool bHintBias = false;
	double HintYaw = 0;
	bool bHintShown = false;

	/** 잡은 곳. 지점은 큐브 중심 기준이고, 끄는 방향이 정해지면 GrabTurn이 채워진다. */
	bool bGrabbed = false;
	bool bGrabBias = false;
	FVector2D GrabMouse = FVector2D::ZeroVector;
	FVector GrabPoint = FVector::ZeroVector;
	FVector GrabNormal = FVector::ZeroVector;
	TOptional<FPuzzleDragTurn> GrabTurn;

	TSharedPtr<SWidget> Hud;
	TSharedPtr<STextBlock> HintMarker;
};
