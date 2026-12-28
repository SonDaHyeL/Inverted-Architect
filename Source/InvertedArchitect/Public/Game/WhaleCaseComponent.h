#pragma once

#include "Game/NatureCaseComponent.h"
#include "WhaleCaseComponent.generated.h"

class UMaterialInstanceDynamic;
class UPointLightComponent;

/** 방을 채우는 바다. 큐브에서 물이 부풀어 공방을 삼키고, 산호가 핀 큐브가 물속에 떠서 돌며 어미 고래와 새끼가 둘레를 헤엄친다. */
UCLASS()
class INVERTEDARCHITECT_API UWhaleCaseComponent : public UNatureCaseComponent
{
	GENERATED_BODY()

public:
	UWhaleCaseComponent();

	virtual void Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance) override;
	virtual void Animate(double DeltaSeconds, double Beat, double Open) override;
	virtual double GetRoomDim(double Open) const override;
	virtual double GetRoomAway(double Open) const override;
	virtual double GetViewDistance() const override { return 370.0; }
	virtual double GetViewHeight() const override { return 4.0; }
	/** 받침 없이 풀던 자리에 떠 있다. */
	virtual double GetFootDepth() const override { return 105.0; }
	virtual FQuat GetCubeTumble() const override { return Tumble; }
	virtual FBox GetExhibitBox(const FQuat& Turn) const override;

private:
	/** 헤엄치는 고래 한 마리. */
	struct FWhale
	{
		USceneComponent* Pivot = nullptr;
		/** 몸을 굽이치게 하는 재질들. */
		TArray<UMaterialInstanceDynamic*> Skins;
	};

	USceneComponent* AddRoot(USceneComponent* Parent);
	UStaticMeshComponent* AddThing(const TCHAR* Mesh, USceneComponent* Parent, UMaterialInterface* Material, const FLinearColor& Color, const FPuzzleFinish& Finish, double Size = 1.0);
	/** 모형에서는 산호가 핀 큐브 위로 고래 두 마리만 떠 있다. */
	void AnimateExhibit(double Beat, double Open);
	/** 꼬리와 지느러미를 젓는다. 어미는 네 박에 한 번, 새끼는 세 박에 한 번이다. */
	static void Swim(const FWhale& Whale, bool bCalf, double Beat);
	void UpdateWhales(double Beat, double Come);
	void UpdateFriends(double Beat, double Come);
	void UpdateBubbles(double Come);

	FQuat Tumble = FQuat::Identity;
	double Turned = 0;
	TArray<FWhale> Whales;

	/** 도는 큐브와 관계없이 방에 멈춰 있는 축. +X가 카메라 쪽, +Z가 위이다. */
	UPROPERTY()
	TObjectPtr<USceneComponent> Still;

	/** 고래와 물고기처럼 바다가 펼쳐진 뒤에 나타나는 것. */
	UPROPERTY()
	TObjectPtr<USceneComponent> Life;

	/** 큐브에서 피어나는 산호. */
	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> Blooms;

	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> School;

	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> Jellies;

	UPROPERTY()
	TObjectPtr<USceneComponent> TurtlePivot;

	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> Beams;

	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> Bubbles;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Dome;

	/** 부풀어 오르는 물의 겉면. 카메라를 지나면 사라진다. */
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Skin;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Floor;

	UPROPERTY()
	TArray<TObjectPtr<UPointLightComponent>> Lights;

	UPROPERTY()
	TMap<FName, TObjectPtr<UStaticMesh>> Things;

	UPROPERTY()
	TMap<FName, TObjectPtr<UMaterialInterface>> Materials;
};
