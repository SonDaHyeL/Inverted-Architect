#pragma once

#include "Components/SceneComponent.h"
#include "Puzzle/PuzzleTypes.h"
#include "JellyComponent.generated.h"

class UMaterialInterface;
class UStaticMesh;
class UStaticMeshComponent;

/** 겉면에 붙은 젤리를 보여준다. 튕기는 쪽으로 기울어 있고, 부품을 튕기면 출렁인다. 좌표는 큐브 기준이다. */
UCLASS()
class INVERTEDARCHITECT_API UJellyComponent : public USceneComponent
{
	GENERATED_BODY()

public:
	UJellyComponent();

	/** 레벨의 젤리를 모두 만든다. */
	void Build(const FPuzzleLevel& Level, double NewCellSize);
	/** 그 Phase의 젤리만 보여준다. PartCells는 멈춰 있는 부품의 자리이고, Size는 나타나는 정도이다. */
	void Show(int32 Phase, float Size, TConstArrayView<FVector> PartCells, float DeltaSeconds);
	/** 부품을 튕긴 젤리가 출렁이기 시작한다. */
	void Bounce(int32 Phase);

private:
	struct FPad
	{
		FIntVector Cell;
		int32 Phase = 0;
		USceneComponent* Root = nullptr;
		/** 눌린 정도와 그 빠르기. 용수철처럼 움직인다. */
		double Press = 0;
		double Speed = 0;
	};

	TArray<FPad> Pads;
	double CellSize = 20;
	double Clock = 0;

	UPROPERTY()
	TObjectPtr<UStaticMesh> PadMesh;

	UPROPERTY()
	TObjectPtr<UStaticMesh> ArrowMesh;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> PadMaterial;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> ArrowMaterial;
};
