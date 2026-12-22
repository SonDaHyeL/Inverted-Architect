#pragma once

#include "GameFramework/Actor.h"
#include "Puzzle/PuzzleOrientation.h"
#include "Puzzle/PuzzleSession.h"
#include "GravityCubeManager.generated.h"

class UMaterialInstanceDynamic;
class UStaticMesh;
class UStaticMeshComponent;

/** 조작을 받아 퍼즐 상태를 바꾸고, 그 결과를 회전과 낙하로 보여준다. */
UCLASS()
class INVERTEDARCHITECT_API AGravityCubeManager : public AActor
{
	GENERATED_BODY()

public:
	AGravityCubeManager();

	/** 연출 중에 들어온 요청은 마지막 하나만 기억했다가 이어서 실행한다. */
	void RequestTurn(EPuzzleTurn Turn, bool bTurnBias, double CameraYawDegrees);
	void RequestUndo();
	void RequestReset();

	/** 켜면 편향 부품을, 끄면 일반 부품을 지금 움직이는 부품으로 강조한다. */
	void SetBiasPreview(bool bEnabled);

	bool IsIdle() const { return Stage == EStage::Idle && !Pending.IsSet(); }
	const FPuzzleSession& GetSession() const { return Session; }
	const FQuat& GetCubeRotation() const { return CubeRotation; }
	FText GetNotice() const;
	void ShowNotice(const FText& Text);

	/** 가장 짧은 답의 다음 한 수. 멈춰 있을 때만 찾는다. */
	TOptional<FPuzzleMove> FindNextMove() const;

	/** 이 회전이 큐브를 굴려 보낼 쪽, 또는 편향 화살표가 향하게 될 면의 월드 위치. 쓸 수 없으면 비어 있다. */
	TOptional<FVector> GetTurnTarget(EPuzzleTurn Turn, bool bTurnBias, double CameraYawDegrees) const;

	/** 지금 채워야 할 구멍 중에 이 위치에서 보이지 않는 것의 수. */
	int32 CountHiddenSlots(const FVector& ViewLocation) const;

	virtual void Tick(float DeltaSeconds) override;

protected:
	virtual void BeginPlay() override;

private:
	enum class EStage : uint8 { Idle, Turning, Falling, Pausing };
	enum class ERequestType : uint8 { Turn, Undo, Reset };

	struct FRequest
	{
		ERequestType Type = ERequestType::Turn;
		EPuzzleTurn Turn = EPuzzleTurn::RollForward;
		bool bTurnBias = false;
		double CameraYawDegrees = 0;
	};

	void Request(const FRequest& NewRequest);
	void Execute(const FRequest& NewRequest);
	void ExecuteTurn(const FRequest& NewRequest);
	void StartRestore();
	void StartTurning(float Duration);
	void PlayNextEvents();
	void FinishTurning();

	void BuildCore();
	FVector CellToLocal(const FVector& Cell) const;
	void UpdateTransforms();
	void UpdateColors();

	UStaticMeshComponent* AddMesh(UStaticMesh* Mesh, USceneComponent* Parent, const FVector& Location, const FVector& SizeCm, const FLinearColor& Color);
	void AddFrame(USceneComponent* Parent, const FVector& Center, const FVector& HalfSize, float Thickness, const FLinearColor& Color, TArray<TObjectPtr<UStaticMeshComponent>>* OutEdges = nullptr);
	static void SetColor(UStaticMeshComponent* Mesh, const FLinearColor& Color);

	FPuzzleSession Session{FPuzzleLevel::MakeDemo()};
	TOptional<FRequest> Pending;

	EStage Stage = EStage::Idle;
	float StageTime = 0;
	float StageDuration = 0;

	/** 재생할 이벤트와 다음 위치. */
	TArray<FPuzzleEvent> Events;
	int32 NextEvent = 0;
	TArray<FPuzzleEvent> FallingNow;

	/** 화면에 보이는 자세와 부품 위치 (칸 단위). */
	FQuat CubeRotation = FQuat::Identity;
	FQuat TurnStart = FQuat::Identity;
	FQuat TurnDelta = FQuat::Identity;
	FQuat BiasRotation = FQuat::Identity;
	FQuat BiasStart = FQuat::Identity;
	FQuat BiasDelta = FQuat::Identity;
	TArray<FVector> ShownCells;
	TArray<FVector> CellsStart;
	TArray<bool> ShownAssembled;
	int32 ShownPhase = 0;
	float PhaseTime = 0;
	float ClearSpin = 0;

	bool bBiasPreview = false;
	FText Notice;
	double NoticeUntil = 0;

	UPROPERTY()
	TObjectPtr<USceneComponent> CubeRoot;

	/** 로컬 +Z가 편향 방향을 가리킨다. */
	UPROPERTY()
	TObjectPtr<USceneComponent> BiasRoot;

	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> PartMeshes;

	/** 부품 인덱스별 구멍 테두리와 덮개. 구멍이 없으면 비어 있다. */
	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> SlotRoots;

	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> SlotCovers;

	/** FPuzzleLevel::Bumps와 같은 순서. */
	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> BumpMeshes;

	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> FloorMarks;

	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> BiasMarks;

	UPROPERTY()
	TObjectPtr<UStaticMesh> CubeMesh;

	UPROPERTY()
	TObjectPtr<UStaticMesh> SphereMesh;

	UPROPERTY()
	TObjectPtr<UStaticMesh> CylinderMesh;

	UPROPERTY()
	TObjectPtr<UStaticMesh> ConeMesh;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> BaseMaterial;
};
