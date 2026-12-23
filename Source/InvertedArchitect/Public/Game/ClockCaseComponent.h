#pragma once

#include "Components/SceneComponent.h"
#include "Puzzle/PuzzleTypes.h"
#include "ClockCaseComponent.generated.h"

class UMaterialInterface;
class UStaticMesh;
class UStaticMeshComponent;
struct FPuzzleFinish;

/** 완성한 큐브의 겉을 덮어 탁상시계로 만드는 외장. 조각이 차례로 날아와 붙는다. */
UCLASS()
class INVERTEDARCHITECT_API UClockCaseComponent : public USceneComponent
{
	GENERATED_BODY()

public:
	UClockCaseComponent();

	/** Front는 시계판이 있는 면, FaceDistance는 큐브 중심에서 면까지의 거리이다. */
	void Build(EPuzzleDir Front, double FaceDistance);

	/** 0이면 아무것도 없고, 정수가 될 때마다 한 묶음이 붙는다. NumSteps이면 완성이다. */
	void SetSteps(double Steps);

	/** 시계가 똑바로 서서 앞면이 월드의 FrontDirection을 보게 하는 큐브의 자세. */
	FQuat GetStandingRotation(const FVector& FrontDirection) const;

	static constexpr int32 NumSteps = 6;
	static constexpr double FootDepth = 50.0;	// 큐브 중심에서 발바닥까지

private:
	struct FPiece
	{
		UStaticMeshComponent* Mesh = nullptr;
		FVector Location;
		/** 날아오기 시작하는 쪽. */
		FVector From;
		int32 Step = 0;
	};

	void AddPiece(int32 Step, const TCHAR* Mesh, const FTransform& Transform, const FVector& From, const FLinearColor& Color, const FPuzzleFinish& Finish, bool bWood = false);

	TArray<FPiece> Pieces;
	FQuat LocalStanding = FQuat::Identity;
	double ShownSteps = -1;

	UPROPERTY()
	TMap<FName, TObjectPtr<UStaticMesh>> Meshes;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> SurfaceMaterial;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> WoodMaterial;
};
