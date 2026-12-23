#pragma once

#include "GameFramework/PlayerController.h"
#include "Puzzle/PuzzleOrientation.h"
#include "PuzzlePlayerController.generated.h"

class AGravityCubeManager;
class SPuzzleScreen;
enum class EPuzzleScreen : uint8;

/** 마우스와 키보드 입력을 큐브 조작과 시점 이동으로 바꾼다. */
UCLASS()
class INVERTEDARCHITECT_API APuzzlePlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	virtual void PlayerTick(float DeltaTime) override;

	/** 시작 화면이나 메뉴를 닫고 퍼즐로 돌아간다. */
	void Play();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type Reason) override;

private:
	void OpenMenu();
	void Restart();
	void Quit();
	void Undo();
	void ResetPhase();
	void SetVolume(float NewVolume);
	/** 다음에 켰을 때도 같은 크기로 들리게 저장한다. */
	void SaveVolume();

	void ShowHint();

	/** 왼쪽 버튼으로 큐브를 잡고 끄는 동안 손을 따라 돌린다. */
	void UpdateGrab(bool bTurnBias, double CameraYawDegrees);
	void Grab(const FVector2D& Mouse, bool bTurnBias);

	/** 채울 구멍이 잘 보이는 시점으로 옮긴다. 이미 보이면 가까운 시점으로 정돈한다. */
	void FaceHoles();
	TOptional<FRotator> FindViewToHoles(bool bAllowEqual) const;

	/** 힌트가 보이는 동안 끌어야 할 쪽에 표시를 띄운다. */
	void UpdateHintMarker();
	FText GetPhaseText() const;
	FText GetNoticeText() const;

	UPROPERTY()
	TObjectPtr<AGravityCubeManager> Cube;

	/** 처음부터 시작할 때 큐브가 멈추면 시점을 한 번 맞춘다. 그 뒤로는 플레이어가 정한다. */
	bool bFaceOnStart = false;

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

	EPuzzleScreen Screen{};	// 시작 화면부터
	float Volume = 0.8f;
	TSharedPtr<SPuzzleScreen> Hud;
};
