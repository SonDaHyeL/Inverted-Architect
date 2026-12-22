#pragma once

#include "GameFramework/Actor.h"
#include "WorkshopSet.generated.h"

class UMaterialInterface;
class UStaticMesh;

/** 큐브를 둘러싼 밤의 공방. 네 방향 어디서 봐도 비슷하도록 같은 벽을 네 번 두른다. */
UCLASS()
class INVERTEDARCHITECT_API AWorkshopSet : public AActor
{
	GENERATED_BODY()

public:
	AWorkshopSet();

protected:
	virtual void BeginPlay() override;

private:
	void BuildWall(int32 Side);
	void FillShelf(USceneComponent* Wall, float Height, FRandomStream& Random);
	void AddLamp(USceneComponent* Wall, float Along);

	/** Across는 판자가 나란히 놓이는 방향, Along은 나뭇결 방향. 모두 월드 기준이다. */
	UMaterialInterface* MakeWood(const FVector& Across, const FVector& Along, float PlankWidth, float Brightness);

	UPROPERTY()
	TObjectPtr<UStaticMesh> CubeMesh;

	UPROPERTY()
	TObjectPtr<UStaticMesh> BlockMesh;

	UPROPERTY()
	TObjectPtr<UStaticMesh> BallMesh;

	UPROPERTY()
	TObjectPtr<UStaticMesh> GearMesh;

	UPROPERTY()
	TObjectPtr<UStaticMesh> BottleMesh;

	UPROPERTY()
	TObjectPtr<UStaticMesh> LampMesh;

	UPROPERTY()
	TObjectPtr<UStaticMesh> TableMesh;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> SurfaceMaterial;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> WoodMaterial;
};