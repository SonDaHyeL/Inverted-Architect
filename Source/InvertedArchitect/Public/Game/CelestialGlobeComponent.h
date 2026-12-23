#pragma once

#include "Game/CubeDeviceComponent.h"
#include "CelestialGlobeComponent.generated.h"

/** 여섯 번째 큐브: 별과 행성이 도는 천구의. 완성하면 공방에 별하늘이 펼쳐진다(UCelestialGlobeCaseComponent). */
UCLASS()
class INVERTEDARCHITECT_API UCelestialGlobeComponent : public UCubeDeviceComponent
{
	GENERATED_BODY()

public:
	UCelestialGlobeComponent();

	virtual bool IsLightPart(FName PartId) const override;

protected:
	virtual void BuildMechanism(int32 Index, FMechanism& Mechanism) override;
	virtual void Animate(int32 Index, FMechanism& Mechanism, double Beat) override;
	virtual double GetSpinDegrees(int32 Index, double Beat) const override;

private:
	/** 빛을 더하기만 하는 조각을 붙인다. 크기는 cm이다. */
	void AddLight(FMechanism& Mechanism, const TCHAR* Piece, UMaterialInterface* Material, double Size);
	void AnimateComets(const TArray<UStaticMeshComponent*>& Movers, double Beat);

	/** 빛 덩어리(공), 번지는 빛(납작한 원), 혜성의 꼬리. Tools/import_cube_assets.py에서 만든다. */
	UPROPERTY()
	TObjectPtr<UMaterialInterface> GlowMaterial;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> HaloMaterial;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> TrailMaterial;
};
