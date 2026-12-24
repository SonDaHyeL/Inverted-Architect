#include "Game/NatureCaseComponent.h"

#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

UNatureCaseComponent::UNatureCaseComponent()
{
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> WaterFinder(TEXT("/Game/Materials/M_Water.M_Water"));
	WaterMaterial = WaterFinder.Object;
}

FVector UNatureCaseComponent::GetMechanismUp(const FVector& Out) const
{
	// 위아래 면의 장치는 앞에서 볼 때 바로 보이도록 뒤쪽을 위로 놓는다.
	const FVector Up = GetStanding().GetAxisZ();
	return FMath::Abs(FVector::DotProduct(Out, Up)) > 0.5 ? -GetStanding().GetAxisX() : Up;
}

USceneComponent* UNatureCaseComponent::AddPivot(const FVector& Location, const FRotator& Rotation, USceneComponent* Parent)
{
	if (!Stage)
	{
		Stage = NewObject<USceneComponent>(GetOwner());
		Stage->SetupAttachment(this);
		Stage->SetRelativeRotation(GetStanding());
		Stage->RegisterComponent();
	}
	USceneComponent* Pivot = NewObject<USceneComponent>(GetOwner());
	Pivot->SetupAttachment(Parent ? Parent : Stage.Get());
	Pivot->SetRelativeLocationAndRotation(Location, Rotation);
	Pivot->RegisterComponent();
	return Pivot;
}

UStaticMeshComponent* UNatureCaseComponent::AddBody(int32 Step, const TCHAR* Mesh, const FVector& From, const FLinearColor& Color, const FPuzzleFinish& Finish, bool bWood)
{
	return AddPiece(Step, Mesh, FTransform(GetStanding()), GetStanding().RotateVector(From), Color, Finish, bWood);
}

UStaticMeshComponent* UNatureCaseComponent::AddPart(int32 Step, const TCHAR* Mesh, USceneComponent* Pivot, const FLinearColor& Color, const FPuzzleFinish& Finish, const FTransform& Transform, bool bWood)
{
	return AddPiece(Step, Mesh, Transform, FVector::ZeroVector, Color, Finish, bWood, Pivot);
}

void UNatureCaseComponent::MakeWater(UStaticMeshComponent* Piece, float Span) const
{
	UMaterialInstanceDynamic* Water = Piece->CreateDynamicMaterialInstance(0, WaterMaterial);
	Water->SetScalarParameterValue(TEXT("Span"), Span);
	Piece->SetCastShadow(false);
	SetFlow(Piece, 0);
}

void UNatureCaseComponent::SetFlow(UStaticMeshComponent* Piece, double Amount)
{
	UMaterialInstanceDynamic* Water = CastChecked<UMaterialInstanceDynamic>(Piece->GetMaterial(0));
	Water->SetScalarParameterValue(TEXT("Fill"), Amount >= 1.0 ? 2.f : static_cast<float>(Amount));
	Water->SetScalarParameterValue(TEXT("Fade"), Amount > 0 ? 1.f : 0.f);
}

double UNatureCaseComponent::Grow(double Open, double Delay, double Length)
{
	return FMath::SmoothStep(0.0, 1.0, FMath::Clamp((Open - Delay) / Length, 0.0, 1.0));
}

void UNatureCaseComponent::SetSize(USceneComponent* Pivot, double Size)
{
	Pivot->SetRelativeScale3D(FVector(FMath::Max(Size, 0.001)));
}
