#pragma once

#include "Components/SceneComponent.h"
#include "Puzzle/PuzzleTypes.h"
#include "BubbleComponent.generated.h"

class UMaterialInterface;
class UStaticMesh;
class UStaticMeshComponent;

/** 공기방울이 나오는 구멍과 부품을 감싼 방울을 보여준다. 무엇이 싸이는지는 퍼즐 규칙이 정한다. 좌표는 큐브 기준이다. */
UCLASS()
class INVERTEDARCHITECT_API UBubbleComponent : public USceneComponent
{
	GENERATED_BODY()

public:
	UBubbleComponent();

	/** 레벨의 구멍을 모두 만든다. */
	void Build(const FPuzzleLevel& Level, double NewCellSize);
	/** 지금 단계의 구멍만 보여준다. Size는 나타나는 정도이고, 작은 방울은 Up 쪽으로 오른다. */
	void ShowVents(int32 Phase, float Size, const FVector& Up, float DeltaSeconds);
	/** 부품을 감싼 방울. 싸이면 부풀어 오르고, 풀리면 커지며 터진다. */
	void ShowWrap(int32 PartIndex, const FVector& Location, bool bWrapped, float DeltaSeconds);
	/** 부품이 방울에 맞춰 줄어든 정도. 0이면 그대로이고 1이면 다 싸였다. */
	float GetWrap(int32 PartIndex) const { return Wraps[PartIndex].Amount; }
	/** 지금 보이는 구멍이 있는 칸의 가운데. */
	TArray<FVector> GetVentCells() const;

private:
	struct FFizz
	{
		UStaticMeshComponent* Mesh = nullptr;
		FVector Start = FVector::ZeroVector;
		FVector Location = FVector::ZeroVector;
		FVector Out = FVector::UpVector;
		float Age = 1000;
		float Radius = 1;
	};

	struct FWrap
	{
		UStaticMeshComponent* Mesh = nullptr;
		float Amount = 0;
		/** 터진 뒤 지난 시간. */
		float Burst = 1000;
		double Since = 0;
	};

	FVector CellToLocal(const FIntVector& Cell) const;
	UStaticMeshComponent* MakeBubble();

	FIntVector GridSize = FIntVector(5);
	double CellSize = 20;
	TArray<FPuzzleVent> Vents;
	TArray<FVector> Outs;
	int32 ShownPhase = INDEX_NONE;
	float FizzTime = 0;
	int32 NextFizz = 0;
	double Clock = 0;
	TArray<FFizz> Fizz;
	TArray<FWrap> Wraps;

	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> VentRoots;

	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> Cores;

	UPROPERTY()
	TObjectPtr<UStaticMesh> VentMesh;

	UPROPERTY()
	TObjectPtr<UStaticMesh> CoreMesh;

	UPROPERTY()
	TObjectPtr<UStaticMesh> BallMesh;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> SurfaceMaterial;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> BubbleMaterial;
};
