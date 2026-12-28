#pragma once

#include "Components/SceneComponent.h"
#include "Puzzle/PuzzleTypes.h"
#include "TunnelComponent.generated.h"

class UMaterialInterface;
class UPointLightComponent;
class UStaticMesh;
class UStaticMeshComponent;

/** 통로를 지나거나 안에 멈춰 있는 부품. */
struct FTunnelGuest
{
	FVector Cell;
	FLinearColor Color;
};

/** 큐브 한가운데를 꿰뚫는 통로를 보여준다. 안에 부품이 있으면 그 자리의 고리와 입구가 부품의 색으로 빛난다. 좌표는 큐브 기준이다. */
UCLASS()
class INVERTEDARCHITECT_API UTunnelComponent : public USceneComponent
{
	GENERATED_BODY()

public:
	UTunnelComponent();

	/** 레벨의 통로를 모두 만든다. */
	void Build(const FPuzzleLevel& Level, double NewCellSize);
	/** 그 Phase의 통로만 보여준다. 막히면 가운데 칸의 양 끝에 덮개가 닫힌다. */
	void Show(const FPuzzleLevel& Level, int32 Phase, bool bOpen, TConstArrayView<FTunnelGuest> Guests, float DeltaSeconds);

private:
	struct FTunnel
	{
		int32 Phase = 0;
		USceneComponent* Root = nullptr;
		/** 통로가 지나는 칸과 그 칸을 두르는 고리. 순서가 같다. */
		TArray<FIntVector> Cells;
		TArray<UStaticMeshComponent*> Bands;
		TArray<FLinearColor> BandColors;
		/** 첫 칸과 끝 칸의 입구. */
		TArray<UStaticMeshComponent*> Rims;
		TArray<UStaticMeshComponent*> Shutters;
		UPointLightComponent* Light = nullptr;
	};

	TArray<FTunnel> Tunnels;
	double CellSize = 20;
	double Clock = 0;
	float Shut = 0;

	UPROPERTY()
	TObjectPtr<UStaticMesh> TubeMesh;

	UPROPERTY()
	TObjectPtr<UStaticMesh> MouthMesh;

	UPROPERTY()
	TObjectPtr<UStaticMesh> RimMesh;

	UPROPERTY()
	TObjectPtr<UStaticMesh> BandMesh;

	UPROPERTY()
	TObjectPtr<UStaticMesh> ShutterMesh;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> SurfaceMaterial;
};
