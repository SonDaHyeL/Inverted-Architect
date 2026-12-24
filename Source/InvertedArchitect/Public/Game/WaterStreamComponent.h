#pragma once

#include "Components/SceneComponent.h"
#include "Puzzle/PuzzleTypes.h"
#include "WaterStreamComponent.generated.h"

class UAudioComponent;
class UMaterialInterface;
class USoundBase;
class USplineMeshComponent;
class UStaticMesh;
class UStaticMeshComponent;

/** 샘과 거기서 흐르는 물줄기를 보여준다. 물길은 퍼즐 규칙이 정하고, 여기서는 앞머리가 그 길을 따라 뻗어 가게만 한다. 좌표는 큐브 기준이다. */
UCLASS()
class INVERTEDARCHITECT_API UWaterStreamComponent : public USceneComponent
{
	GENERATED_BODY()

public:
	UWaterStreamComponent();

	/** 레벨의 샘을 모두 만든다. */
	void Build(const FPuzzleLevel& Level, double NewCellSize);

	/**
	 * 물길을 알려준다. 앞부분이 같으면 물줄기를 이어 가고, 달라진 자리부터 다시 뻗는다.
	 * Strength는 물의 세기이다. 큐브가 기울면 줄어들고, 0이 되면 샘에서부터 새로 흐른다.
	 */
	void Flow(const TArray<FIntVector>& Cells, EPuzzleDir Floor, float Strength, float DeltaSeconds);

	/** 앞머리가 그 칸까지 왔는지. 물길에 없는 칸이면 true. */
	bool HasReached(const FIntVector& Cell) const;

	/** 샘을 수문으로 막는다. 여는 부품과 같은 색이다. */
	void AddGate(int32 Spring, const FLinearColor& Color);
	/** 지금 단계의 샘만 보여준다. Size는 나타나는 정도이고, 수문은 bOpen에 맞춰 여닫힌다. */
	void ShowSpring(int32 Phase, float Size, bool bOpen, float DeltaSeconds);
	/** 샘과 물이 있는 칸의 가운데. */
	TArray<FVector> GetWetCells() const;
	void SetVolume(float NewVolume) { Volume = NewVolume; }

	virtual void EndPlay(const EEndPlayReason::Type Reason) override;

private:
	struct FDrop
	{
		UStaticMeshComponent* Mesh = nullptr;
		FVector Velocity = FVector::ZeroVector;
		float Age = 1000;
	};

	/** 물이 떨어져 부딪히는 자리. */
	struct FLanding
	{
		FVector Location;
		/** 물줄기의 폭 방향. */
		FVector Across;
		/** 샘에서부터의 거리 (칸). */
		float At;
	};

	FVector CellToLocal(const FIntVector& Cell) const;
	/** 물길을 따라 얇은 판을 구부려 면에 붙여 놓는다. */
	void LayPath();
	USplineMeshComponent* MakePiece();
	void UpdateDrops(float DeltaSeconds);

	FIntVector GridSize = FIntVector(5);
	double CellSize = 20;
	TArray<FPuzzleSpring> Springs;
	int32 ShownSpring = INDEX_NONE;

	TArray<FIntVector> Path;
	EPuzzleDir PathFloor = EPuzzleDir::NegZ;
	/** 토막마다 샘에서부터의 거리와 길이 (칸). */
	TArray<FVector2f> Spans;
	TArray<FLanding> Landings;
	/** 앞머리까지의 거리 (칸). */
	float Head = 0;
	float Fade = 0;
	float Volume = 1.f;
	int32 NextDrop = 0;
	float DropTime = 0;
	double Clock = 0;
	TArray<FDrop> Drops;

	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> SpringRoots;

	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> Arrows;

	/** 샘마다 하나씩. 늘 열린 샘에서는 비어 있다. */
	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> Gates;
	TArray<float> GateHeights;

	UPROPERTY()
	TArray<TObjectPtr<USplineMeshComponent>> Pieces;

	/** 물이 부딪힌 자리에 번지는 물결. */
	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> Ripples;

	UPROPERTY()
	TObjectPtr<UAudioComponent> Voice;

	UPROPERTY()
	TObjectPtr<UStaticMesh> WaterMesh;

	UPROPERTY()
	TObjectPtr<UStaticMesh> SpringMesh;

	UPROPERTY()
	TObjectPtr<UStaticMesh> ArrowMesh;

	UPROPERTY()
	TObjectPtr<UStaticMesh> GateMesh;

	UPROPERTY()
	TObjectPtr<UStaticMesh> BallMesh;

	UPROPERTY()
	TObjectPtr<UStaticMesh> PlaneMesh;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> WaterMaterial;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> StoneMaterial;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> SurfaceMaterial;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> GlowMaterial;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> HaloMaterial;

	UPROPERTY()
	TObjectPtr<USoundBase> WaterSound;
};
