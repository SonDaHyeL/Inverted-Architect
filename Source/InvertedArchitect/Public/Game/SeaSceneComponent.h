#pragma once

#include "Components/SceneComponent.h"
#include "Game/PuzzleCube.h"
#include "Puzzle/PuzzleTypes.h"
#include "SeaSceneComponent.generated.h"

class UMaterialInterface;
class UPointLightComponent;
class UStaticMesh;
class UStaticMeshComponent;

/** 바닷속 풍경의 지금 모습을 정하는 값. 좌표는 큐브 기준이다. */
struct FSeaView
{
	/** 움직일 수 있는 부품, 보이는 돌기, 공기방울 구멍의 자리. 장식이 비켜 준다. */
	TArray<FVector> Occupied;
	/** 부품이 끼워진 면. */
	TArray<FVector> FilledOuts;
	FQuat CubeRotation = FQuat::Identity;
	/** 큐브의 가운데에서 카메라까지. 월드 방향이다. */
	FVector ToCamera = FVector::ForwardVector;
	/** 완성되어 외장이 붙는 중인지. */
	bool bCleared = false;
	/** 유리 상자 없이 몸통만 놓인 모형인지. 상자 안을 떠다니는 것을 뺀다. */
	bool bBare = false;
};

/**
 * 바닷속 큐브를 꾸민다. 무엇을 어디에 놓을지는 큐브의 ESeaStyle마다 표로 정한다. 면의 귀퉁이에 산호와 바위와 조개가 무리 지어 자라고, 면이 채워지면 더 우거지며 물고기가 찾아온다. 부품이 다가오면 움츠려 길을 비킨다.
 * 해파리와 작은 방울은 큐브가 돌아도 유리 상자 안에 그대로 떠 있다.
 */
UCLASS()
class INVERTEDARCHITECT_API USeaSceneComponent : public USceneComponent
{
	GENERATED_BODY()

public:
	USeaSceneComponent();

	/** Blocks는 무늬를 새길 돌 블록이고, 레벨의 돌기와 순서가 같다. 새기지 않을 것은 비워 둔다. */
	void Build(ESeaStyle Style, const FPuzzleLevel& Level, double NewCellSize, const TArray<UStaticMeshComponent*>& Blocks);
	void UpdateScene(const FSeaView& View, double Beat, float DeltaSeconds);

private:
	struct FClump
	{
		USceneComponent* Pivot = nullptr;
		FVector Root = FVector::ZeroVector;
		FVector Out = FVector::UpVector;
		FQuat Facing = FQuat::Identity;
		double Size = 1;
		/** 큐브의 위쪽으로 휘는 정도. 0이면 바닥에 붙어 있다. */
		double Lean = 0;
		/** 큐브의 모서리에 비스듬히 붙어 있다. */
		bool bCorner = false;
		/** 면이 채워져야 자란다. */
		bool bLate = false;
		float Shown = 0;
	};

	/** 채워진 면 앞을 떠다니는 것. */
	struct FSwimmer
	{
		USceneComponent* Pivot = nullptr;
		FVector Center = FVector::ZeroVector;
		FQuat Face = FQuat::Identity;
		int32 Index = 0;
		/** 면을 크게 돌아 헤엄치는지. 아니면 Home에서 흔들린다. */
		bool bRoams = false;
		FVector2D Home = FVector2D::ZeroVector;
		double Size = 1;
		/** 긴 면에서 길을 늘이는 정도. */
		double Stretch = 1;
		float Shown = 0;
	};

	struct FJelly
	{
		USceneComponent* Pivot = nullptr;
		UStaticMeshComponent* Bell = nullptr;
		UStaticMeshComponent* Arms = nullptr;
		FVector2D Corner = FVector2D::ZeroVector;
		double Height = 0;
		float Shown = 0;
	};

	struct FCarving
	{
		UStaticMeshComponent* Block = nullptr;
		UStaticMeshComponent* Mesh = nullptr;
	};

	USceneComponent* AddPivot(USceneComponent* Parent);

	double CellSize = 20;
	/** 유리 상자가 5칸짜리보다 큰 정도. */
	double Reach = 1;
	/** 외장이 큐브를 온통 감싸거나 새로 꾸며서, 완성하면 장식을 모두 거두는지. */
	bool bCaseCovers = false;
	double Time = 0;
	void UpdateSwimmers(const FSeaView& View, double Beat, float DeltaSeconds);

	FVector Upward = FVector::UpVector;
	TArray<FClump> Clumps;
	TArray<FSwimmer> Swimmers;
	TArray<FJelly> Jellies;
	TArray<FCarving> Carvings;
	TArray<UStaticMeshComponent*> Bubbles;
	TArray<UPointLightComponent*> Lights;

	UPROPERTY()
	TMap<FName, TObjectPtr<UStaticMesh>> Meshes;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> SurfaceMaterial;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> NacreMaterial;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> BubbleMaterial;
};
