#pragma once

#include "GameFramework/Actor.h"
#include "WorkshopSet.generated.h"

class UMaterialInterface;
class UPointLightComponent;
class USkyLightComponent;
class UStaticMesh;
class UStaticMeshComponent;

/** 큐브를 둘러싼 밤의 공방. 네 방향 어디서 봐도 비슷하도록 같은 벽을 네 번 두른다. */
UCLASS()
class INVERTEDARCHITECT_API AWorkshopSet : public AActor
{
	GENERATED_BODY()

public:
	AWorkshopSet();

	static constexpr float TableTop = -105.f;	// 탁자 윗면의 높이

	virtual void Tick(float DeltaSeconds) override;

	/** 공방의 불을 줄인다. 0이면 그대로이고 1이면 캄캄하다. */
	void SetDim(double NewDim);
	/** 탁자를 어둠 속으로 내린다. 1이면 공방 전체를 숨긴다. */
	void SetAway(double NewAway);

protected:
	virtual void BeginPlay() override;

private:
	/** 카메라가 탁자보다 내려가면 숨겨서 큐브 밑면이 보이게 한다. */
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Table;

	UPROPERTY()
	TObjectPtr<USkyLightComponent> Sky;

	UPROPERTY()
	TArray<TObjectPtr<UPointLightComponent>> LampLights;

	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> LampBulbs;

	double Dim = 0;
	double Away = 0;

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