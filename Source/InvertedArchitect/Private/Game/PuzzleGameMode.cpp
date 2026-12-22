#include "Game/PuzzleGameMode.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/World.h"
#include "Game/GravityCubeManager.h"
#include "Game/PuzzleCameraPawn.h"
#include "Game/PuzzlePlayerController.h"
#include "Materials/MaterialInstanceDynamic.h"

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

	AStaticMeshActor* Bench = World->SpawnActor<AStaticMeshActor>(FVector(0, 0, -115), FRotator::ZeroRotator);
	UStaticMeshComponent* BenchMesh = Bench->GetStaticMeshComponent();
	BenchMesh->SetMobility(EComponentMobility::Movable);
	BenchMesh->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube")));
	BenchMesh->SetRelativeScale3D(FVector(8, 8, 0.2));
	UMaterialInstanceDynamic* BenchMaterial = BenchMesh->CreateDynamicMaterialInstance(0,
		LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial")));
	BenchMaterial->SetVectorParameterValue(TEXT("Color"), FLinearColor(0.09f, 0.045f, 0.02f));
}

APawn* APuzzleGameMode::SpawnDefaultPawnFor_Implementation(AController* NewPlayer, AActor* StartSpot)
{
	return GetWorld()->SpawnActor<APawn>(DefaultPawnClass, FTransform::Identity);
}
