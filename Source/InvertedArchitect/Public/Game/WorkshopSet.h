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
	static constexpr double ClearRadius = 520.0;	// 큐브에서 이만큼까지는 벽과 선반이 없다.

	virtual void Tick(float DeltaSeconds) override;

	/** 공방의 불을 줄인다. 0이면 그대로이고 1이면 캄캄하다. */
	void SetDim(double NewDim);
	/** 탁자를 어둠 속으로 내린다. 1이면 공방 전체를 숨긴다. */
	void SetAway(double NewAway);
	/** 큐브에서 퍼져 나온 하늘의 맨 아래 높이. 탁자와 마루가 하늘을 뚫고 둥글게 비치지 않게 그 아래로 밀어 둔다. */
	void PushDown(double NewSkyBottom);
	/** 큐브에서 퍼져 나온 하늘이 카메라까지 삼켰는지. 남은 벽과 선반, 탁자가 하늘을 뚫고 보이지 않게 숨긴다. 불빛은 남는다. */
	void SetSwallowed(bool bNewSwallowed);

protected:
	virtual void BeginPlay() override;

private:
	/** 카메라가 탁자보다 내려가면 숨겨서 큐브 밑면이 보이게 한다. */
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Table;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Floor;

	UPROPERTY()
	TObjectPtr<USkyLightComponent> Sky;

	UPROPERTY()
	TArray<TObjectPtr<UPointLightComponent>> LampLights;

	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> LampBulbs;

	double Dim = 0;
	double Away = 0;
	double SkyBottom = 0;
	bool bSwallowed = false;

	void PlaceGround();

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