#pragma once

#include "Game/CubeCaseComponent.h"
#include "CelestialGlobeCaseComponent.generated.h"

class UMaterialInterface;
class UPointLightComponent;
class UStaticMesh;

/** 별자리를 새긴 큐브를 황동 고리가 겹겹이 둘러싸고 도는 혼천의. 큐브를 가리지 않는다. 완성하면 새겨진 별이 풀려나 어두워진 공방을 별하늘로 채운다. 해가 있는 면이 위이고, 달이 있는 면이 앞이다. */
UCLASS()
class INVERTEDARCHITECT_API UCelestialGlobeCaseComponent : public UCubeCaseComponent
{
	GENERATED_BODY()

public:
	UCelestialGlobeCaseComponent();

	virtual void Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance) override;
	virtual FVector GetMechanismUp(const FVector& Out) const override;
	virtual void Animate(double DeltaSeconds, double Beat, double Open) override;
	virtual double GetRoomDim(double Open) const override;
	virtual double GetViewDistance() const override { return 156.0; }
	virtual double GetViewYaw() const override { return 24.0; }
	virtual double GetViewHeight() const override { return -4.0; }
	virtual double GetFootDepth() const override { return 106.0; }
	virtual bool KeepsCage() const override { return false; }
	virtual bool HidesCube() const override { return false; }
	virtual FQuat GetCubeTumble() const override { return Tumble; }
	virtual void SetFaceLight(FName PartId, float Light) override;

private:
	/** 큐브가 굴러도 가만히 서 있는 것들. 받침과 고리와 하늘이 여기에 붙는다. */
	UPROPERTY()
	TObjectPtr<USceneComponent> Still;

	/** 바깥부터 차례로, 앞의 고리에 걸려 도는 고리들. */
	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> Hinges;

	/** 고리를 따라 도는 해와 달과 별. Hinges와 같은 순서이다. */
	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> Planets;

	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> PlanetGlows;

	/** 면마다 새긴 별자리. 그 면의 부품을 끼우면 켜진다. */
	UPROPERTY()
	TMap<FName, TObjectPtr<UStaticMeshComponent>> FaceMaps;

	/** 기운 축으로 도는 별하늘. */
	UPROPERTY()
	TObjectPtr<USceneComponent> Sky;

	UPROPERTY()
	TObjectPtr<UStaticMesh> BallMesh;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> PlanetMaterial;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> GlowMaterial;

	/** 가까이 오면 사라지는 별빛. */
	UPROPERTY()
	TObjectPtr<UMaterialInterface> SkyMaterial;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> SkyStars;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> SkyLines;

	UPROPERTY()
	TObjectPtr<UPointLightComponent> Glow;

	/** 완성한 뒤 고리가 돈 시간. 천천히 돌기 시작한다. */
	double Turned = 0;
	double Shown = 0;
	FQuat Tumble = FQuat::Identity;
};
