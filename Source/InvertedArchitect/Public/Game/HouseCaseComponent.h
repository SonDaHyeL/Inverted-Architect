#pragma once

#include "Game/NatureCaseComponent.h"
#include "HouseCaseComponent.generated.h"

class UPointLightComponent;

/** 큐브를 품은 과자 집. 완성하면 공방이 사라지고, 솜사탕 하늘 아래 과자 나라가 펼쳐진다. */
UCLASS()
class INVERTEDARCHITECT_API UHouseCaseComponent : public UNatureCaseComponent
{
	GENERATED_BODY()

public:
	UHouseCaseComponent();

	virtual void Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance) override;
	virtual void Animate(double DeltaSeconds, double Beat, double Open) override;
	virtual double GetRoomDim(double Open) const override;
	virtual double GetRoomAway(double Open) const override;
	virtual double GetViewDistance() const override { return 430.0; }
	virtual double GetViewYaw() const override { return -16.0; }
	/** 성과 언덕이 늘 화면에 다 들어오게 조금만 돈다. */
	virtual double GetSwayDegrees() const override { return 10.0; }
	virtual double GetViewHeight() const override { return 8.0; }
	virtual double GetFootDepth() const override { return 42.0; }

private:
	/** 땅에서 차례로 솟는 것. */
	struct FSprout
	{
		USceneComponent* Pivot = nullptr;
		double Size = 1.0;
		double Late = 0;
		/** 바람에 흔들리는 폭(각도). */
		double Sway = 0;
	};

	/** 하늘에서 내리는 설탕 가루와 색색의 사탕 가루. */
	struct FFlake
	{
		UStaticMeshComponent* Mesh = nullptr;
		double Size = 1.0;
	};

	UStaticMeshComponent* AddThing(const TCHAR* Mesh, USceneComponent* Parent, UMaterialInterface* Material, const FLinearColor& Color, const FPuzzleFinish& Finish, double Size = 1.0);
	void BuildGarden();
	void BuildLand();
	void UpdateFlakes(double Shown);

	/** 완성한 뒤 흐른 시간(초). */
	double Turned = 0;
	TArray<USceneComponent*> Smoke;
	TArray<USceneComponent*> Whirls;
	TArray<FSprout> Sprouts;
	TArray<FSprout> Clouds;
	TArray<USceneComponent*> Flags;
	TArray<FFlake> Flakes;

	UPROPERTY()
	TObjectPtr<USceneComponent> Door;

	/** 땅과 하늘처럼 방을 대신하는 것. */
	UPROPERTY()
	TObjectPtr<USceneComponent> Land;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Sky;

	UPROPERTY()
	TArray<TObjectPtr<UPointLightComponent>> Lights;

	/** 집 안과 창을 밝히는 불. */
	UPROPERTY()
	TArray<TObjectPtr<UPointLightComponent>> Lamps;

	UPROPERTY()
	TMap<FName, TObjectPtr<UStaticMesh>> Things;

	UPROPERTY()
	TMap<FName, TObjectPtr<UMaterialInterface>> Materials;
};
