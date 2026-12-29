#pragma once

#include "Game/NatureCaseComponent.h"
#include "WormholeCaseComponent.generated.h"

class UMaterialInterface;
class UPointLightComponent;
class UStaticMesh;

/** 고대의 고리 안에 뜬 큐브. 완성되면 고리에 소용돌이가 열리고, 큐브가 그 앞에서 천천히 돈다. 소용돌이에서 다른 은하가 퍼져 나와 방 전체를 삼킨다. */
UCLASS()
class INVERTEDARCHITECT_API UWormholeCaseComponent : public UNatureCaseComponent
{
	GENERATED_BODY()

public:
	UWormholeCaseComponent();

	virtual void Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance) override;
	virtual void Animate(double DeltaSeconds, double Beat, double Open) override;
	virtual double GetCubeLift() const override { return Lift; }
	virtual FQuat GetCubeTumble() const override { return Tumble; }
	virtual double GetRoomDim(double Open) const override;
	virtual double GetRoomAway(double Open) const override;
	virtual double GetViewDistance() const override { return 470.0; }
	virtual double GetViewYaw() const override { return -14.0; }
	virtual double GetSwayDegrees() const override { return 24.0; }
	virtual double GetViewHeight() const override { return -8.0; }
	virtual double GetFootDepth() const override { return 102.0; }

private:
	/** 방을 채우는 은하와 그 안에 뜬 것들. 진열장의 모형에는 없다. */
	void BuildGalaxy();
	void AnimateGalaxy(double DeltaSeconds, double Open);

	UPROPERTY()
	TMap<FName, TObjectPtr<UStaticMesh>> SkyMeshes;

	UPROPERTY()
	TMap<FName, TObjectPtr<UMaterialInterface>> SkyMaterials;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Dome;

	/** 받침 아래의 바위섬 */
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Island;

	/** 은하에 뜬 행성과 바위 */
	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> Drifters;

	/** 은하로 건너갈 때 스쳐 지나가는 빛줄기 */
	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> Streaks;

	UPROPERTY()
	TArray<TObjectPtr<UPointLightComponent>> SkyLights;

	double Travelled = 0;

	/** 큐브와 함께 돌지도 떠오르지도 않는 것들. */
	UPROPERTY()
	TObjectPtr<USceneComponent> Still;

	UPROPERTY()
	TObjectPtr<USceneComponent> Swirl;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Arms;

	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> Ribbons;

	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> RibbonMeshes;

	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> Rocks;

	UPROPERTY()
	TObjectPtr<USceneComponent> Planet;

	UPROPERTY()
	TObjectPtr<USceneComponent> Diver;

	UPROPERTY()
	TObjectPtr<USceneComponent> DiverArm;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Lamps;

	UPROPERTY()
	TObjectPtr<UPointLightComponent> SwirlLight;

	UPROPERTY()
	TObjectPtr<UPointLightComponent> CubeLight;

	double Turned = 0;
	double Lift = 0;
	FQuat Tumble = FQuat::Identity;
};
