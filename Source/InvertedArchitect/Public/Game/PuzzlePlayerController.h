#pragma once

#include "GameFramework/PlayerController.h"
#include "Puzzle/PuzzleOrientation.h"
#include "PuzzlePlayerController.generated.h"

class AGravityCubeManager;
class APuzzleCameraPawn;
class AShelfSet;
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
	/** GetPuzzleCubes의 번호로 큐브를 골라 시작한다. 이미 꺼낸 큐브면 하던 곳에서 이어진다. */
	void PlayCube(int32 Index);
	/** 큐브를 고르는 진열장으로 간다. */
	void OpenShelf();
	/** 지금 탁자에 있는 큐브. */
	AGravityCubeManager* GetCube() const { return Cube; }
#if !UE_BUILD_SHIPPING
	/** 앞에서부터 Count개만 완성한 것으로 보여준다. 저장하지 않는다. */
	void PretendDone(int32 Count);
#endif

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type Reason) override;

private:
	void OpenMenu();
	/** 시작 화면으로 돌아간다. */
	void OpenTitle();
	/** 진열장에서 공방의 시점으로 돌아온다. */
	void LeaveShelf();
	/** 가리킨 큐브를 앞으로 내고, 누르면 그 큐브를 시작한다. */
	void TickShelf();
	/** 화면이 어두워진 뒤에 Switch를 부르고 다시 밝아진다. */
	void FadeTo(TFunction<void()> Switch);
	void TickFade(float DeltaTime);
	/** 월드 위치가 화면에서 차지하는 자리. 왼쪽 위가 (0, 0), 오른쪽 아래가 (1, 1)이다. */
	FVector2D GetScreenSpot(const FVector& Location) const;
	void PlayNextCube();
	bool HasNextCube() const;
	bool IsCubeDone(int32 Index) const { return DoneCubes.Contains(Index); }
	/** 완성한 큐브를 기억해 진열장에 완성품으로 놓는다. */
	void MarkCubeDone();
	void Restart();
	void Quit();
	void Undo();
	void ResetPhase();
	void SetVolume(float NewVolume);
	/** 다음에 켰을 때도 같은 크기로 들리게 저장한다. */
	void SaveVolume();
	bool IsFullscreen() const;
	/** 전체 화면과 창 모드를 오가고, 다음에 켰을 때도 유지되게 저장한다. */
	void ToggleFullscreen();

	void ShowHint();
	/** 이 수를 어디로 돌려야 하는지 기울여 보여준다. 지금 할 수 없는 수면 false. */
	bool DemonstrateMove(const FPuzzleMove& Move, const FText& Text);

	/** 테스트용 자동 풀이. 한 수씩 먼저 보여준 뒤 돌린다. bAll이면 완성할 때까지, 아니면 지금 단계만 푼다. 푸는 중에 부르면 멈춘다. */
	void ToggleSolve(bool bAll);
	void StopSolve();
	void TickSolve(float DeltaTime);
	FText GetSolveText() const;

	/** 조작할 때의 시점을 기억해 두고, 되돌리면 그 시점으로 돌아간다. */
	void UpdateMoveViews(APuzzleCameraPawn& CameraPawn);

	/** 왼쪽 버튼으로 큐브를 잡고 끄는 동안 손을 따라 돌린다. */
	void UpdateGrab(bool bTurnBias, double CameraYawDegrees);
	void Grab(const FVector2D& Mouse, bool bTurnBias);

	/** 채울 구멍이 잘 보이는 시점으로 옮긴다. 이미 보이면 가까운 시점으로 정돈한다. */
	void FaceHoles();
	TOptional<FRotator> FindViewToHoles(bool bAllowEqual) const;
	/** 구멍들이 서로 반대쪽에 있어서 어디서 봐도 하나는 가려지는지. */
	bool AreHolesOpposite() const;

	FText GetPhaseText() const;
	FText GetNoticeText() const;

	UPROPERTY()
	TObjectPtr<AGravityCubeManager> Cube;

	UPROPERTY()
	TObjectPtr<AShelfSet> Shelf;

	/** 어두워지는 중에만 있다. */
	TFunction<void()> PendingSwitch;
	float Fade = 0;
	int32 HoveredCube = INDEX_NONE;

	/** 시점을 맞춰 준 단계. 단계가 바뀌고 큐브가 멈추면 구멍 쪽으로 한 번 돌아간다. */
	int32 FacedPhase = INDEX_NONE;

	/** 반대쪽 구멍까지 둘러본 단계. 둘러봤으면 안내를 그만둔다. */
	int32 LookedAroundPhase = INDEX_NONE;

	/** 되돌리기 기록과 같은 순서로, 그 조작을 할 때의 시점. */
	TArray<FRotator> MoveViews;

	/** 잡은 곳. 끄는 방향이 정해지면 GrabTurn이 채워진다. bGrabBias는 잡기 전에도 화살표 위에 있으면 켜진다. */
	bool bGrabbed = false;
	bool bGrabBias = false;
	FVector2D GrabMouse = FVector2D::ZeroVector;
	FVector GrabNormal = FVector::ZeroVector;
	TOptional<FPuzzleDragTurn> GrabTurn;
	double GrabDegrees = 0;

	/** 자동 풀이. SolveMoves는 지금 단계의 답이고 SolveNext가 다음에 둘 수이다. */
	bool bSolving = false;
	bool bSolveAll = false;
	bool bSolveShown = false;	// 다음 수를 기울여 보여줬는지
	TArray<FPuzzleMove> SolveMoves;
	int32 SolveNext = 0;
	float SolveWait = 0;

	/** 완성품을 보여주는 카메라. 큐브를 바꿔도 부드럽게 돌아온다. */
	double Showcase = 0;

	TSet<int32> DoneCubes;
	EPuzzleScreen Screen{};	// 시작 화면부터
	float Volume = 0.8f;
	TSharedPtr<SPuzzleScreen> Hud;
};
