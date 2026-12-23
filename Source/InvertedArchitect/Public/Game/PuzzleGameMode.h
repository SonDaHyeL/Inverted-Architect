#pragma once

#include "GameFramework/GameModeBase.h"
#include "PuzzleGameMode.generated.h"

/** 빈 맵에 그레이박스 무대(큐브, 작업대, 조명)를 만든다. */
UCLASS()
class INVERTEDARCHITECT_API APuzzleGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	APuzzleGameMode();

	virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;
	virtual APawn* SpawnDefaultPawnFor_Implementation(AController* NewPlayer, AActor* StartSpot) override;
};
