#include "Game/PuzzleGameMode.h"

#include "Components/DirectionalLightComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/DirectionalLight.h"
#include "Engine/PointLight.h"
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

	ADirectionalLight* Key = World->SpawnActor<ADirectionalLight>(FVector::ZeroVector, FRotator(-50, 130, 0));
	Key->SetMobility(EComponentMobility::Movable);
	Key->GetLightComponent()->SetIntensity(3.f);
	Key->GetLightComponent()->SetLightColor(FLinearColor(1.f, 0.85f, 0.65f));

	// 그림자 쪽 부품도 보이도록 반대편을 채운다.
	for (const FVector& Location : {FVector(-250, -200, 120), FVector(200, 250, 60), FVector(-100, 250, -40)})
	{
		APointLight* Fill = World->SpawnActor<APointLight>(Location, FRotator::ZeroRotator);
		Fill->SetMobility(EComponentMobility::Movable);
		Fill->PointLightComponent->SetIntensity(3000.f);
		Fill->PointLightComponent->SetAttenuationRadius(1000.f);
		Fill->PointLightComponent->SetCastShadows(false);
	}
}

APawn* APuzzleGameMode::SpawnDefaultPawnFor_Implementation(AController* NewPlayer, AActor* StartSpot)
{
	return GetWorld()->SpawnActor<APawn>(DefaultPawnClass, FTransform::Identity);
}
