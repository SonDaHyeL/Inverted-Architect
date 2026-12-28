#pragma once

#include "GameFramework/Actor.h"
#include "ShelfSet.generated.h"

class AGravityCubeManager;
class UCameraComponent;
class UMaterialInterface;
class USoundBase;
class USpotLightComponent;
class UStaticMesh;

/** 큐브를 고르는 벽걸이 진열장. 묶음마다 선반 한 단을 쓰고, 풀지 않은 큐브와 완성품을 작은 모형으로 늘어놓는다. 공방에서 떨어진 곳에 있어 고르는 동안에만 보인다. */
UCLASS()
class INVERTEDARCHITECT_API AShelfSet : public AActor
{
	GENERATED_BODY()

public:
	AShelfSet();

	virtual void Tick(float DeltaSeconds) override;

	/** 완성한 큐브의 번호. 진열장이 보이는 동안 새로 완성된 것은 눈앞에서 조립된다. */
	void SetDone(const TSet<int32>& NewDone);
	void SetShown(bool bNewShown);
	void SetVolume(float NewVolume) { Volume = NewVolume; }

	/** 월드 광선이 닿는 큐브의 번호. 없으면 INDEX_NONE. */
	int32 FindCube(const FVector& Origin, const FVector& Direction) const;
	/** 앞으로 나와 밝아지는 큐브. */
	void SetHovered(int32 Index) { Hovered = Index; }

	/** 이름표를 붙일 월드 위치. */
	FVector GetLabelPlace(int32 CubeIndex) const;
	/** 묶음의 팻말을 붙일 월드 위치. */
	FVector GetSignPlace(int32 Theme) const;

protected:
	virtual void BeginPlay() override;

private:
	/** 큐브 하나의 자리. Items의 번호는 GetPuzzleCubes와 같다. */
	struct FItem
	{
		/** 선반 윗면의 가운데. */
		FVector Place = FVector::ZeroVector;
		bool bFinished = false;
		/** 가리킨 정도. */
		float Hover = 0;
		/** 가만히 놓인 완성품의 크기. 아니면 음수이다. */
		double RestScale = -1;
	};

	/** 상자가 선반의 한 칸에 들어가도록 맞춘 크기와 자리. */
	struct FFit
	{
		double Scale = 1;
		FVector Offset = FVector::ZeroVector;
	};

	void BuildShelves();
	void FillCorner(const FVector& Place, int32 Theme);
	void MakeExhibit(int32 Index);
	void UpdateItem(int32 Index, float DeltaSeconds);
	void FitCamera();
	static FFit Fit(const FBox& Box, double MaxScale);

	TArray<FItem> Items;
	TSet<int32> Done;
	/** 모형은 한 프레임에 하나씩 만든다. */
	int32 NextItem = 0;
	bool bShown = false;
	/** 진열장이 보인 뒤 흐른 시간. */
	float ShownTime = 0;
	int32 Hovered = INDEX_NONE;
	float Volume = 1.f;

	UPROPERTY()
	TArray<TObjectPtr<AGravityCubeManager>> Exhibits;

	UPROPERTY()
	TArray<TObjectPtr<USpotLightComponent>> Spots;

	UPROPERTY()
	TObjectPtr<UCameraComponent> Camera;

	UPROPERTY()
	TMap<FName, TObjectPtr<UStaticMesh>> Meshes;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> SurfaceMaterial;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> WoodMaterial;

	UPROPERTY()
	TObjectPtr<USoundBase> LockSound;

	UPROPERTY()
	TObjectPtr<USoundBase> NoteSound;
};
