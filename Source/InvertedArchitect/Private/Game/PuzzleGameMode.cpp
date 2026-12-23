#include "Game/PuzzleGameMode.h"

#include "Engine/World.h"
#include "Game/GravityCubeManager.h"
#include "Game/PuzzleCameraPawn.h"
#include "Game/PuzzlePlayerController.h"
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
}

APawn* APuzzleGameMode::SpawnDefaultPawnFor_Implementation(AController* NewPlayer, AActor* StartSpot)
{
	return GetWorld()->SpawnActor<APawn>(DefaultPawnClass, FTransform::Identity);
}
