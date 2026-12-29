#pragma once

#include "Components/SceneComponent.h"
#include "Game/PuzzleVisuals.h"
#include "Puzzle/PuzzleTypes.h"
#include "CubeCaseComponent.generated.h"

class UMaterialInterface;
class UStaticMesh;
class UStaticMeshComponent;

/** 완성한 큐브의 겉을 덮어 다른 물건으로 바꾸는 외장. 조각이 차례로 날아와 붙는다. 물건마다 물려받아 Build를 채운다. */
UCLASS(Abstract)
class INVERTEDARCHITECT_API UCubeCaseComponent : public USceneComponent
{
	GENERATED_BODY()

public:
	UCubeCaseComponent();

	/** Faces는 부품 Id별로 구멍이 난 면이고, FaceDistance는 큐브 중심에서 면까지의 거리이다. */
	virtual void Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance) {}

	/** Out 쪽 면에 붙는 장치의 위쪽을 맞출 큐브 기준 방향. 상관없으면 0. */
	virtual FVector GetMechanismUp(const FVector& Out) const { return FVector::ZeroVector; }

	/** 0이면 아무것도 없고, 정수가 될 때마다 한 묶음이 붙는다. NumSteps이면 완성이다. */
	void SetSteps(double Steps);
	/** 다 붙은 뒤에 여는 정도. */
	virtual void SetOpen(double Open) {}
	/** 다 붙은 뒤에 스스로 움직이는 부분을 진행한다. Beat는 음악이 시작된 뒤 흐른 박자 수이다. */
	virtual void Animate(double DeltaSeconds, double Beat, double Open) {}

	/** 완성품이 돋보이도록 공방의 불을 줄이는 정도. 0이면 그대로이고 1이면 캄캄하다. */
	virtual double GetRoomDim(double Open) const { return 0; }

	/** 공방이 통째로 사라져 다른 곳이 되는 정도. 0보다 크면 탁자가 어둠 속으로 내려가고, 1이면 공방이 보이지 않는다. */
	virtual double GetRoomAway(double Open) const { return 0; }

	/** 큐브에서 퍼져 나와 방을 대신하는 하늘의 반지름. 카메라를 삼키면 그 바깥의 공방은 보이지 않는다. */
	double GetSkyRadius() const { return SkyRadius; }

	/** 진열장에 놓을 작은 모형으로 만든다. 방 전체를 쓰는 연출은 큐브 둘레로 줄이거나 뺀다. Build 다음에 부른다. */
	void SetExhibit() { bExhibit = true; }
	/** 조각의 +X가 앞, +Z가 위인 좌표를 큐브 기준으로 바꾼다. Build 다음에 쓴다. */
	const FQuat& GetStanding() const { return LocalStanding; }
	/** 다 붙은 외장을 Turn만큼 돌렸을 때 들어가는 상자. 큐브의 가운데가 원점이다. */
	virtual FBox GetExhibitBox(const FQuat& Turn) const;

	/** 완성품 전체가 보이도록 카메라가 물러나는 거리. */
	virtual double GetViewDistance() const { return 85.0; }
	/** 완성품을 정면에서 이만큼 비껴 보여준다. */
	virtual double GetViewYaw() const { return 0; }
	/** 완성품이 좌우로 천천히 돌아 보이는 폭(각도). */
	virtual double GetSwayDegrees() const { return 32.0; }
	/** 탁자에 놓인 완성품에서 카메라가 바라볼 높이. */
	virtual double GetViewHeight() const { return -36.0; }
	/** 큐브 중심에서 발바닥까지. */
	virtual double GetFootDepth() const { return 50.0; }
	/** 줄어든 유리 상자의 테두리를 외장이 모서리 장식으로 쓰는지. */
	virtual bool KeepsCage() const { return true; }
	/** 다 붙은 뒤에 큐브만 따로 도는 회전. 큐브 기준이다. 받침처럼 함께 돌지 않을 조각은 외장이 되돌려 놓는다. */
	virtual FQuat GetCubeTumble() const { return FQuat::Identity; }
	/** 다 붙은 뒤에 큐브와 외장이 함께 떠오르는 높이. 탁자에 남을 조각은 외장이 그만큼 내려놓는다. */
	virtual double GetCubeLift() const { return 0; }
	/** 외장이 큐브를 덮어 가리는지. 가리지 않으면 완성한 뒤에도 구멍의 빛을 켜 둔다. */
	virtual bool HidesCube() const { return true; }
	/** 외장의 속이 들여다보여서, 이만큼 붙은 뒤에는 안에 든 큐브를 치워야 하는 단계. */
	virtual double GetHollowStep() const { return NumSteps + 1; }
	/** 부품의 구멍이 있는 면이 빛나는 정도. 끼우기 전에는 0이고, 끼우는 순간 1을 넘었다가 1로 가라앉는다. */
	virtual void SetFaceLight(FName PartId, float Light) {}

	/** 똑바로 서서 앞면이 월드의 FrontDirection을 보게 하는 큐브의 자세. */
	FQuat GetStandingRotation(const FVector& FrontDirection) const;

	static constexpr int32 NumSteps = 6;

protected:
	/** 생성자에서 부른다. */
	void LoadMeshes(TConstArrayView<const TCHAR*> Names);
	void SetStanding(const FVector& Front, const FVector& Up);

	/** From은 날아오기 시작하는 쪽이다. Parent를 비우면 외장에 바로 붙는다. */
	UStaticMeshComponent* AddPiece(int32 Step, const TCHAR* Mesh, const FTransform& Transform, const FVector& From, const FLinearColor& Color, const FPuzzleFinish& Finish, bool bWood = false, USceneComponent* Parent = nullptr);
	/** 차례와 관계없이 물려받은 쪽에서 직접 움직이는 조각. */
	UStaticMeshComponent* AddProp(const TCHAR* Mesh, const FLinearColor& Color, const FPuzzleFinish& Finish);

	bool IsExhibit() const { return bExhibit; }
	/** 하늘을 Radius까지 펼친다. 0이면 아직 없다. */
	void SetSky(UStaticMeshComponent& Dome, double Radius);
	/** 방을 대신할 풍경을 보이거나 숨긴다. 외장이 붙는 동안 점만 하게 미리 그려 두어서, 처음 나타날 때 한 프레임이 까맣게 되지 않는다. */
	void SetScenery(USceneComponent& Root, bool bShown, double Scale = 1.0);
	/** 완성된 뒤로 움직인 박자 수. Move(0~1)만큼 서서히 빨라진다. Beat에 Move를 바로 곱하면 그동안 흐른 박자를 한꺼번에 따라잡느라 휙 돈다. */
	double FlowBeats(double Beat, double Move);
	/** 조각이 외장을 Turn만큼 돌렸을 때 들어가는 상자. */
	FBox GetPieceBox(const UStaticMeshComponent& Piece, const FQuat& Turn) const;

private:
	struct FPiece
	{
		UStaticMeshComponent* Mesh = nullptr;
		FVector Location;
		FVector From;
		int32 Step = 0;
	};

	TArray<FPiece> Pieces;
	FQuat LocalStanding = FQuat::Identity;
	double ShownSteps = -1;
	double SkyRadius = 0;
	TSet<USceneComponent*> ShownScenery;
	double Flowed = 0;
	double LastBeat = 0;
	bool bExhibit = false;

	UPROPERTY()
	TMap<FName, TObjectPtr<UStaticMesh>> Meshes;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> SurfaceMaterial;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> WoodMaterial;
};
