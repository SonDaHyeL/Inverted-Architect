#pragma once

#include "CoreMinimal.h"

class UAudioComponent;
class UMaterialInterface;
class UPointLightComponent;
class USceneComponent;
class USoundBase;
class UStaticMesh;
class UStaticMeshComponent;
struct FPostProcessSettings;

/** M_Surface에 넘기는 표면 느낌. Glow는 색에 곱해 스스로 빛나게 한다. */
struct FPuzzleFinish
{
	float Metallic = 0;
	float Roughness = 0.6f;
	float Glow = 0;
};

namespace PuzzleVisuals
{
	/** 큐브가 사라진 뒤에도 잦아들 수 있게 월드에 붙인 소리를 만든다. 틀지는 않는다. */
	UAudioComponent* MakeVoice(const UObject* Context, USoundBase* Sound);
	/** MakeVoice로 만든 소리를 서서히 줄이고, 다 줄면 없앤다. 이미 줄이고 있으면 그대로 둔다. */
	void FadeAway(UAudioComponent* Voice, float Seconds);

	/** 공방과 진열장의 놋쇠 장식. */
	inline const FLinearColor RoomBrass(0.8f, 0.42f, 0.12f);
	inline constexpr FPuzzleFinish RoomBrassFinish{1.f, 0.35f, 0.f};

	/** 크기를 cm로 적는 변환. 모든 메시는 한 변이 100cm이다. */
	inline FTransform Place(const FVector& Location, const FVector& SizeCm, const FRotator& Rotation = FRotator::ZeroRotator)
	{
		return FTransform(Rotation, Location, SizeCm / 100.0);
	}

	/** Z축을 도는 원 위의 자리. */
	inline FVector Around(double Radius, double Degrees)
	{
		return FRotator(0, Degrees, 0).RotateVector(FVector(Radius, 0, 0));
	}

	/** 다른 것을 매달아 함께 움직일 빈 축을 붙인다. */
	USceneComponent* AddPivot(USceneComponent* Parent, const FTransform& Transform = FTransform::Identity);

	/** 그림자가 없는 작은 등. 세기를 적지 않으면 꺼진 채로 만든다. */
	UPointLightComponent* AddLight(USceneComponent* Parent, const FVector& Location, const FLinearColor& Color, float Radius, float Intensity = 0);

	/** AddMesh로 입힌 색을 바꾼다. */
	void SetColor(UStaticMeshComponent* Mesh, const FLinearColor& Color);

	/** 장면이 어두워지거나 밝아져도 카메라가 밝기를 맞추지 않게 한다. */
	void LockExposure(FPostProcessSettings& Settings);

	/** 움직일 수 있고 충돌이 없는 메시를 Parent에 붙인다. */
	UStaticMeshComponent* AddMesh(UStaticMesh* Mesh, USceneComponent* Parent, const FTransform& Transform, UMaterialInterface* Material);

	/** 색과 표면 느낌을 바꿀 수 있는 M_Surface를 입힌다. */
	UStaticMeshComponent* AddMesh(UStaticMesh* Mesh, USceneComponent* Parent, const FTransform& Transform, UMaterialInterface* Surface, const FLinearColor& Color, const FPuzzleFinish& Finish);

	/** M_Wood로 널빤지를 만든다. Across는 판자가 나란히 놓이는 방향, Along은 나뭇결 방향. 모두 월드 기준이다. */
	UMaterialInterface* MakeWood(UMaterialInterface* Wood, UObject* Outer, const FVector& Across, const FVector& Along, float PlankWidth, float Brightness);
}