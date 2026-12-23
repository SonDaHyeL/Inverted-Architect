#pragma once

#include "Game/CubeCaseComponent.h"
#include "MusicBoxCaseComponent.generated.h"

/** 붉은 옻칠을 한 오르골 상자. 인형이 있는 면이 위이고, 다 붙으면 뚜껑이 뒤로 열린다. */
UCLASS()
class INVERTEDARCHITECT_API UMusicBoxCaseComponent : public UCubeCaseComponent
{
	GENERATED_BODY()

public:
	UMusicBoxCaseComponent();

	virtual void Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance) override;
	virtual FVector GetMechanismUp(const FVector& Out) const override { return GetStanding().GetAxisZ(); }
	virtual void SetOpen(double Open) override;
	virtual double GetViewDistance() const override { return 150.0; }	// 열린 뚜껑까지 보여준다.

private:
	/** 뒤쪽 경첩. 뚜껑 조각이 모두 여기에 붙는다. */
	UPROPERTY()
	TObjectPtr<USceneComponent> Hinge;
};
