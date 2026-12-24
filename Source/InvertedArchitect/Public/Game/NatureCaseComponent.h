#pragma once

#include "Game/CubeCaseComponent.h"
#include "NatureCaseComponent.generated.h"

/** 자연을 담은 큐브의 외장이 함께 쓰는 것. 면마다 자란 것이 보이도록 큐브를 덮지 않고 둘레를 꾸민다. */
UCLASS(Abstract)
class INVERTEDARCHITECT_API UNatureCaseComponent : public UCubeCaseComponent
{
	GENERATED_BODY()

public:
	UNatureCaseComponent();

	virtual FVector GetMechanismUp(const FVector& Out) const override;
	virtual bool KeepsCage() const override { return false; }
	virtual bool HidesCube() const override { return false; }

protected:
	/** 모델의 좌표(+X가 앞, +Z가 위)로 움직이는 축을 만든다. */
	USceneComponent* AddPivot(const FVector& Location, const FRotator& Rotation = FRotator::ZeroRotator, USceneComponent* Parent = nullptr);
	/** 큐브의 가운데가 원점인 조각을 붙인다. */
	UStaticMeshComponent* AddBody(int32 Step, const TCHAR* Mesh, const FVector& From, const FLinearColor& Color, const FPuzzleFinish& Finish, bool bWood = false);
	/** 축과 함께 움직이는 조각을 붙인다. */
	UStaticMeshComponent* AddPart(int32 Step, const TCHAR* Mesh, USceneComponent* Pivot, const FLinearColor& Color, const FPuzzleFinish& Finish, const FTransform& Transform = FTransform::Identity, bool bWood = false);
	/** 조각에 흐르는 물의 재질을 입힌다. Span은 물길의 길이(칸)이다. */
	void MakeWater(UStaticMeshComponent* Piece, float Span) const;
	/** 물이 앞에서부터 어디까지 흘렀는지. 1이면 끝까지이다. */
	static void SetFlow(UStaticMeshComponent* Piece, double Amount);
	/** 열리는 정도 Open에서 Delay만큼 늦게 시작해 0에서 1로 부드럽게 자란다. */
	static double Grow(double Open, double Delay, double Length = 0.5);
	/** 0이면 사라진다. */
	static void SetSize(USceneComponent* Pivot, double Size);

private:
	/** 모델의 좌표를 큐브 기준으로 바꾸는 축. */
	UPROPERTY()
	TObjectPtr<USceneComponent> Stage;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> WaterMaterial;
};
