#pragma once

#include "Game/NatureCaseComponent.h"
#include "SeasonsCaseComponent.generated.h"

class UPointLightComponent;

/** 네 계절의 나무가 큐브를 감싸는 모형. 완성하면 공방이 사라지고, 왼쪽부터 봄, 여름, 가을, 겨울이 이어지는 들판이 펼쳐진다. */
UCLASS()
class INVERTEDARCHITECT_API USeasonsCaseComponent : public UNatureCaseComponent
{
	GENERATED_BODY()

public:
	USeasonsCaseComponent();

	virtual void Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance) override;
	virtual void Animate(double DeltaSeconds, double Beat, double Open) override;
	virtual double GetRoomDim(double Open) const override;
	virtual double GetRoomAway(double Open) const override;
	virtual double GetViewDistance() const override { return 335.0; }
	virtual double GetViewHeight() const override { return -4.0; }
	/** 네 계절이 늘 화면에 다 들어오게 조금만 돈다. */
	virtual double GetSwayDegrees() const override { return 9.0; }
	/** 풀던 자리에 그대로 떠 있다가 들판이 받침까지 올라온다. */
	virtual double GetFootDepth() const override { return 105.0; }
	virtual FQuat GetCubeTumble() const override { return Tumble; }

private:
	/** 계절의 차례에 맞춰 커지는 것. */
	struct FBud
	{
		USceneComponent* Pivot = nullptr;
		int32 Season = 0;
		double Size = 1.0;
		/** 피기 전의 크기 비율. 가지 끝의 잎눈은 조금 보인다. */
		double Least = 0;
		double Delay = 0;
	};

	/** 바람에 날리는 꽃잎, 잎, 눈. */
	struct FDrifter
	{
		UStaticMeshComponent* Mesh = nullptr;
		int32 Season = 0;
		double Size = 1.0;
		/** 큐브 둘레를 감싸고 도는지. 아니면 제 계절의 들판에 내린다. */
		bool bCircles = false;
	};

	USceneComponent* AddRoot(USceneComponent* Parent, const FVector& Location, double Yaw = 0);
	UStaticMeshComponent* AddThing(const TCHAR* Mesh, USceneComponent* Parent, UMaterialInterface* Material, const FLinearColor& Color, const FPuzzleFinish& Finish, double Size = 1.0);
	void BuildTrees();
	void BuildLand();
	/** 계절이 피어난 정도. 봄부터 두 박씩 늦게 시작한다. */
	double GetSeason(int32 Season, double Delay, double Open) const;
	void UpdateDrifters(double Shown);

	FQuat Tumble = FQuat::Identity;
	double Turned = 0;
	TArray<FBud> Buds;
	/** 들판에 서는 나무와 풀. */
	TArray<FBud> Groves;
	TArray<FDrifter> Drifters;

	/** 도는 큐브와 관계없이 방에 멈춰 있는 축. +X가 카메라 쪽, +Z가 위이다. */
	UPROPERTY()
	TObjectPtr<USceneComponent> Still;

	/** 받침에서 자란 네 그루. 바람에 살짝 흔들린다. */
	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> Trees;

	UPROPERTY()
	TObjectPtr<USceneComponent> Bear;

	UPROPERTY()
	TObjectPtr<USceneComponent> Deer;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Stream;

	/** 땅과 하늘처럼 방을 대신하는 것. */
	UPROPERTY()
	TObjectPtr<USceneComponent> Land;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Sky;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Brook;

	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> Fireflies;

	UPROPERTY()
	TArray<TObjectPtr<UPointLightComponent>> Lights;

	UPROPERTY()
	TMap<FName, TObjectPtr<UStaticMesh>> Things;

	UPROPERTY()
	TMap<FName, TObjectPtr<UMaterialInterface>> Materials;
};
