#pragma once

#include "Components/SceneComponent.h"
#include "Puzzle/PuzzleTypes.h"
#include "WarpComponent.generated.h"

class UMaterialInterface;
class UStaticMesh;
class UStaticMeshComponent;

/** 겉면에 떠 있는 웜홀 한 쌍을 보여준다. 부품이 지나가면 두 고리가 함께 번쩍인다. 좌표는 큐브 기준이다. */
UCLASS()
class INVERTEDARCHITECT_API UWarpComponent : public USceneComponent
{
	GENERATED_BODY()

public:
	UWarpComponent();

	/** 레벨의 웜홀을 모두 만든다. */
	void Build(const FPuzzleLevel& Level, double NewCellSize);
	/** 그 Phase의 웜홀만 보여준다. PartCells의 부품이 한쪽에 머물러 지나갈 수 없으면 어두워진다. Size는 나타나는 정도이다. */
	void Show(int32 Phase, float Size, TConstArrayView<FVector> PartCells, float DeltaSeconds);
	/** 부품이 지나가는 순간에 부른다. */
	void Flash() { Glare = 1; }

private:
	struct FMouth
	{
		FIntVector Cell;
		int32 Phase = 0;
		USceneComponent* Root = nullptr;
		UStaticMeshComponent* Swirl = nullptr;
		TArray<UStaticMeshComponent*> Hoops;
	};

	TArray<FMouth> Mouths;
	double CellSize = 20;
	double Clock = 0;
	double Spin = 0;
	float Glare = 0;
	float Bright = 1;

	UPROPERTY()
	TObjectPtr<UStaticMesh> PadMesh;

	UPROPERTY()
	TObjectPtr<UStaticMesh> SwirlMesh;

	UPROPERTY()
	TObjectPtr<UStaticMesh> HoopMesh;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> SurfaceMaterial;
};
