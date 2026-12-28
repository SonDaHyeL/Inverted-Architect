#include "Game/PuzzleGameMode.h"

#include "Engine/World.h"
#include "Game/GravityCubeManager.h"
#include "Game/PuzzleCameraPawn.h"
#include "Game/PuzzlePlayerController.h"
#include "Game/ShelfSet.h"
#include "Game/WorkshopSet.h"

APuzzleGameMode::APuzzleGameMode()
{
	DefaultPawnClass = APuzzleCameraPawn::StaticClass();
	PlayerControllerClass = APuzzlePlayerController::StaticClass();
}

void APuzzleGameMode::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage)
{
	Super::InitGame(MapName, Options, ErrorMessage);

	UWorld* World = GetWorld();
	World->SpawnActor<AGravityCubeManager>();
	World->SpawnActor<AWorkshopSet>();
	World->SpawnActor<AShelfSet>(FVector(0, 6000, 0), FRotator::ZeroRotator);	// 공방이 보이지 않을 만큼 떨어진 곳
}

APawn* APuzzleGameMode::SpawnDefaultPawnFor_Implementation(AController* NewPlayer, AActor* StartSpot)
{
	return GetWorld()->SpawnActor<APawn>(DefaultPawnClass, FTransform::Identity);
}
