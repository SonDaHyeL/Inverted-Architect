#pragma once

#include "CoreMinimal.h"

class UMaterialInterface;
class USceneComponent;
class UStaticMesh;
class UStaticMeshComponent;

/** M_Surface에 넘기는 표면 느낌. Glow는 색에 곱해 스스로 빛나게 한다. */
struct FPuzzleFinish
{
	float Metallic = 0;
	float Roughness = 0.6f;
	float Glow = 0;
};

namespace PuzzleVisuals
{
	/** 움직일 수 있고 충돌이 없는 메시를 Parent에 붙인다. */
	UStaticMeshComponent* AddMesh(UStaticMesh* Mesh, USceneComponent* Parent, const FTransform& Transform, UMaterialInterface* Material);

	/** 색과 표면 느낌을 바꿀 수 있는 M_Surface를 입힌다. */
	UStaticMeshComponent* AddMesh(UStaticMesh* Mesh, USceneComponent* Parent, const FTransform& Transform, UMaterialInterface* Surface, const FLinearColor& Color, const FPuzzleFinish& Finish);

	/** M_Wood로 널빤지를 만든다. Across는 판자가 나란히 놓이는 방향, Along은 나뭇결 방향. 모두 월드 기준이다. */
	UMaterialInterface* MakeWood(UMaterialInterface* Wood, UObject* Outer, const FVector& Across, const FVector& Along, float PlankWidth, float Brightness);
}