#pragma once

#include "GameFramework/Actor.h"
#include "WorkshopSet.generated.h"

enum class EPuzzleTheme : uint8;
class UMaterialInterface;
class UPointLightComponent;
class USkyLightComponent;
class UStaticMesh;
class UStaticMeshComponent;

/** 테마마다 물건을 바꿔 놓는 선반 한 칸. 벽을 따라 From에서 To까지이다. */
USTRUCT()
struct FRoomShelf
{
	GENERATED_BODY()

	UPROPERTY()
	TObjectPtr<USceneComponent> Wall;

	double From = 0;
	double To = 0;
	double Height = 0;
	/** 벽에서 물건까지의 거리. */
	double Depth = 35;
	/** 놓을 수 있는 높이. */
	double Room = 70;
	/** 만들다 만 큐브를 놓는 자리. */
	TOptional<double> CubeAt;
	/** 그 큐브 한 칸의 크기. */
	double CellSize = 14;
};

/** 큐브를 둘러싼 밤의 공방. 네 벽은 작업대, 창문, 설계도, 난로이고, 선반에는 지금 푸는 큐브의 테마에 맞는 부품이 놓인다. */
UCLASS()
class INVERTEDARCHITECT_API AWorkshopSet : public AActor
{
	GENERATED_BODY()

public:
	AWorkshopSet();

	static constexpr float TableTop = -105.f;	// 탁자 윗면의 높이
	static constexpr float WallDistance = 620.f;
	static constexpr double ClearRadius = 520.0;	// 큐브에서 이만큼까지는 벽과 선반이 없다.

	virtual void Tick(float DeltaSeconds) override;

	/** 선반의 물건을 테마에 맞게 바꾼다. */
	void SetTheme(EPuzzleTheme NewTheme);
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

	/** 공방의 불을 줄이면 함께 어두워지는 등과 빛나는 것. */
	UPROPERTY()
	TArray<TObjectPtr<UPointLightComponent>> Lights;

	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> Glows;

	TArray<float> LightPowers;
	TArray<float> GlowPowers;

	/** 벽에서 천천히 도는 톱니바퀴. */
	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> Gears;

	TArray<double> GearSpeeds;

	UPROPERTY()
	TArray<FRoomShelf> Shelves;

	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> ShelfThings;

	int32 ShelfTheme = INDEX_NONE;
	int32 NextPart = 0;
	int32 NextCube = 0;

	double Dim = 0;
	double Away = 0;
	double SkyBottom = 0;
	bool bSwallowed = false;

	void PlaceGround();

	void BuildWall(int32 Side);
	void AddShelf(USceneComponent* Wall, double From, double To, double Height, double Room, const TOptional<double>& CubeAt);
	void AddGear(USceneComponent* Wall, double Along, double Height, double Width, double Way);
	void AddLamp(USceneComponent* Wall, float Along);
	void AddGlow(UStaticMeshComponent* Mesh, float Glow);
	void AddGlowLight(USceneComponent* Wall, const FVector& Location, const FLinearColor& Color, float Radius, float Intensity);
	UStaticMesh* LoadRoomMesh(const TCHAR* Name) const;

	void FillShelf(const FRoomShelf& Shelf, int32 Seed);
	/** 부품을 Place에 세운다. Size는 가장 긴 변이다. */
	void AddPart(const FRoomShelf& Shelf, const TCHAR* Mesh, const FLinearColor& Color, bool bFacing, bool bMetal, const FVector& Place, double Size, double Turn, double Roll = 0);
	/** 이 테마의 큐브를 몇 칸 빠진 모습으로 놓는다. */
	void AddUnfinishedCube(const FRoomShelf& Shelf, double Along, FRandomStream& Random);

	/** Across는 판자가 나란히 놓이는 방향, Along은 나뭇결 방향. 모두 월드 기준이다. */
	UMaterialInterface* MakeWood(const FVector& Across, const FVector& Along, float PlankWidth, float Brightness);

	UPROPERTY()
	TObjectPtr<UStaticMesh> CubeMesh;

	UPROPERTY()
	TObjectPtr<UStaticMesh> BallMesh;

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