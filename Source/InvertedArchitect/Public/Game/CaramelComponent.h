#pragma once

#include "Components/SceneComponent.h"
#include "Puzzle/PuzzleTypes.h"
#include "CaramelComponent.generated.h"

class UMaterialInterface;
class UStaticMesh;
class UStaticMeshComponent;

/** 겉면에 고인 캐러멜을 보여준다. 부품이 달라붙으면 둘레가 말려 올라와 붙잡고, 떨어지면 출렁이며 가라앉는다. 좌표는 큐브 기준이다. */
UCLASS()
class INVERTEDARCHITECT_API UCaramelComponent : public USceneComponent
{
	GENERATED_BODY()

public:
	UCaramelComponent();

	/** 레벨의 캐러멜을 모두 만든다. */
	void Build(const FPuzzleLevel& Level, double NewCellSize);
	/** 그 Phase의 캐러멜만 보여준다. PartCells는 멈춰 있는 부품의 자리이고, Size는 나타나는 정도이다. */
	void Show(int32 Phase, float Size, TConstArrayView<FVector> PartCells, float DeltaSeconds);

private:
	struct FPuddle
	{
		FIntVector Cell;
		int32 Phase = 0;
		USceneComponent* Root = nullptr;
		UStaticMeshComponent* Pool = nullptr;
		UStaticMeshComponent* Grip = nullptr;
		/** 붙잡은 정도와 그 빠르기. 용수철처럼 움직인다. */
		double Hold = 0;
		double Speed = 0;
	};

	TArray<FPuddle> Puddles;
	double CellSize = 20;
	double Clock = 0;

	UPROPERTY()
	TObjectPtr<UStaticMesh> PoolMesh;

	UPROPERTY()
	TObjectPtr<UStaticMesh> GripMesh;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> SurfaceMaterial;
};
