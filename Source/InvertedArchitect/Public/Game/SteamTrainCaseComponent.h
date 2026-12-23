#pragma once

#include "Game/CubeCaseComponent.h"
#include "SteamTrainCaseComponent.generated.h"

/** 선로 위에 선 증기 기관차. 전조등이 있는 면이 앞이고, 다 붙으면 바퀴가 구르며 김을 뿜는다. */
UCLASS()
class INVERTEDARCHITECT_API USteamTrainCaseComponent : public UCubeCaseComponent
{
	GENERATED_BODY()

public:
	USteamTrainCaseComponent();

	virtual void Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance) override;
	virtual FVector GetMechanismUp(const FVector& Out) const override;
	virtual void Animate(double DeltaSeconds, double Beat, double Open) override;
	virtual double GetViewDistance() const override { return 150.0; }
	virtual double GetViewYaw() const override { return 42.0; }

private:
	/** 외장 기준 좌표로 움직이는 축. Location은 +X가 앞, +Z가 위이다. */
	USceneComponent* AddPivot(const FVector& Location);
	/** 굴러간 거리에 맞춰 바퀴, 연결봉, 침목을 놓는다. */
	void PlaceRunningGear();

	struct FWheel
	{
		USceneComponent* Pivot = nullptr;
		double Radius = 1;
		double Side = 1;	// 오른쪽이면 1, 왼쪽이면 -1
	};
	TArray<FWheel> Wheels;
	double Distance = 0;
	double LastBeat = 0;

	/** 오른쪽, 왼쪽 바퀴를 잇는 연결봉. */
	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> Rods;

	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> Ties;

	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> Puffs;
};
