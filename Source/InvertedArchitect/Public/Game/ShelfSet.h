#pragma once

#include "GameFramework/Actor.h"
#include "ShelfSet.generated.h"

class AGravityCubeManager;
class UCameraComponent;
class UMaterialInterface;
class USoundBase;
class USpotLightComponent;
class UStaticMesh;

/** 큐브를 고르는 벽걸이 진열장. 묶음마다 선반 한 단을 쓰고, 열린 묶음의 선반만 있다. 풀지 않은 큐브와 완성품을 작은 모형으로 늘어놓는다. 공방에서 떨어진 곳에 있어 고르는 동안에만 보인다. */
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
	/** 이미 벽에 나와 있는 선반의 수. */
	void SetOpenRows(int32 NewOpenRows);
	int32 GetOpenRows() const { return OpenRows; }
	/** 열 수 있는 선반의 수. 나와 있는 것보다 많으면 진열장이 보이는 동안 하나씩 벽에서 밀려 나온다. */
	void SetUnlockedRows(int32 NewUnlockedRows);
	/** 나와 있어야 하는 큐브. bAtOnce가 아니면 새로 더해진 것은 진열장이 보이는 동안 위에서 내려앉는다. */
	void SetOpenCubes(const TSet<int32>& Open, bool bAtOnce);
	bool IsRevealing() const { return RevealTime >= 0; }
	/** 선반에 놓여 이름표를 달 수 있는지. */
	bool IsCubeShown(int32 Index) const { return GetLanded(Items[Index]) >= 1; }
	/** 종이 울려 팻말을 달 수 있는지. */
	bool IsRowShown(int32 Row) const { return Row < OpenRows || (Row == OpenRows && bChimed); }
	/** 방금 열린 선반. OutAlpha는 그 알림의 짙기이고, 다 사라지면 0이다. */
	int32 GetNewRow(float& OutAlpha) const;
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
		int32 Row = 0;
		int32 Cell = 0;
		/** 진열장에 나와도 되는지. */
		bool bOpen = false;
		/** 선반으로 떨어지기 시작한 뒤 흐른 시간. 아직 없으면 음수이다. */
		float DropTime = -1.f;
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
	void TickReveal(float DeltaSeconds);
	void FinishReveal();
	/** 선반이 벽에서 나온 정도에 맞춰 자리를 옮기고, 아직 없는 선반은 감춘다. */
	void UpdateRows();
	/** 기다리던 큐브를 차례로 떨어뜨린다. */
	void TickDrops(float DeltaSeconds);
	/** 나와 있어야 하는 큐브를 모두 제자리에 둔다. */
	void SettleCubes();
	/** 선반에 내려앉은 정도. 아직 없으면 0, 다 놓였으면 1이다. */
	double GetLanded(const FItem& Item) const;
	bool IsItemShown(const FItem& Item) const { return bShown && GetLanded(Item) > 0; }
	/** 다음에 만들 모형이 열린 선반의 것인지. */
	bool HasNextItem() const { return NextItem < Items.Num() && Items[NextItem].Row < UnlockedRows; }
	void PlaySound(USoundBase* Sound, float Loudness = 1.f, float Pitch = 1.f) const;
	static FFit Fit(const FBox& Box, double MaxScale);

	TArray<FItem> Items;
	TSet<int32> Done;
	/** 모형은 한 프레임에 하나씩 만든다. */
	int32 NextItem = 0;
	bool bShown = false;
	/** 진열장이 보인 뒤 흐른 시간. */
	float ShownTime = 0;
	int32 Hovered = INDEX_NONE;
	int32 OpenRows = 1;
	int32 UnlockedRows = 1;
	/** 새 선반이 나오기 시작한 뒤 흐른 시간. 나오는 중이 아니면 음수이다. */
	float RevealTime = -1.f;
	/** 새 완성품이 다 조립된 뒤 기다린 시간. */
	float RestTime = 0;
	/** 다음 큐브를 떨어뜨릴 때까지 남은 시간. */
	float DropWait = 0;
	bool bDropping = false;
	bool bChimed = false;
	float ChimeTime = 0;
	int32 NewRow = 0;
	/** 선반이 열렸다고 알린 뒤 흐른 시간. */
	float NewsTime = 1000.f;
	float Volume = 1.f;

	UPROPERTY()
	TArray<TObjectPtr<AGravityCubeManager>> Exhibits;

	UPROPERTY()
	TArray<TObjectPtr<USpotLightComponent>> Spots;

	/** 선반 한 단을 통째로 옮기는 뿌리. */
	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> RowRoots;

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

	UPROPERTY()
	TObjectPtr<USoundBase> SlideSound;

	UPROPERTY()
	TObjectPtr<USoundBase> PlaceSound;

	UPROPERTY()
	TObjectPtr<USoundBase> UnlockSound;
};
