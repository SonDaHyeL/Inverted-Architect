#include "Game/CelestialGlobeCaseComponent.h"

#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"

namespace
{
	constexpr double AxisTilt = 23.4;		// 지구의 축. Tools/make_globe_meshes.js의 자오선 고리와 같은 각도이다.
	constexpr double SpinSpeed = 5.0;		// 초마다 도는 각도
	constexpr double SkyScale = 5.0;		// 별하늘 모델의 반지름은 100이다. 벽과 선반 바로 앞까지 펼친다.
	constexpr double SkyStart = 0.56;		// 천구의 겉면에서 흩어지기 시작한다.
	constexpr float GlowIntensity = 2600.f;

	const FLinearColor NightBlue(0.012f, 0.03f, 0.11f);
	const FLinearColor BrassColor(0.85f, 0.5f, 0.15f);
	const FLinearColor DarkBrass(0.3f, 0.16f, 0.05f);
	const FLinearColor StarGold(1.f, 0.72f, 0.3f);
	const FLinearColor LineGold(0.6f, 0.38f, 0.12f);
	const FLinearColor SkyStarColor(1.f, 0.93f, 0.8f);
	const FLinearColor SkyLineColor(0.18f, 0.34f, 0.7f);
	const FPuzzleFinish NightFinish{0.35f, 0.28f, 0.12f};
	const FPuzzleFinish BrassFinish{0.95f, 0.24f, 0.03f};
	const FPuzzleFinish StarFinish{0.6f, 0.25f, 0.9f};
	const FPuzzleFinish LineFinish{0.8f, 0.3f, 0.25f};
	const FPuzzleFinish SkyFinish{0.f, 1.f, 6.f};
}

UCelestialGlobeCaseComponent::UCelestialGlobeCaseComponent()
{
	const TCHAR* const Names[] = {TEXT("SM_Globe_CaseBase"), TEXT("SM_Globe_CaseStem"), TEXT("SM_Globe_CaseArms"), TEXT("SM_Globe_CaseSouth"), TEXT("SM_Globe_CaseNorth"), TEXT("SM_Globe_CaseStars"),
		TEXT("SM_Globe_CaseLines"), TEXT("SM_Globe_CaseCircles"), TEXT("SM_Globe_CaseHorizon"), TEXT("SM_Globe_CaseMeridian"), TEXT("SM_Globe_SkyStars"), TEXT("SM_Globe_SkyLines")};
	LoadMeshes(Names);
}

void UCelestialGlobeCaseComponent::Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance)
{
	const FVector Up(PuzzleDirToVector(Faces[TEXT("Sun")]));
	const FVector Front(PuzzleDirToVector(Faces[TEXT("Moon")]));
	SetStanding(Front, Up);

	Sphere = NewObject<USceneComponent>(GetOwner());
	Sphere->SetupAttachment(this);
	Sphere->RegisterComponent();

	const FTransform Body(GetStanding());
	const FTransform Turning = FTransform::Identity;
	AddPiece(0, TEXT("SM_Globe_CaseBase"), Body, -Up, DarkBrass, BrassFinish);
	AddPiece(0, TEXT("SM_Globe_CaseStem"), Body, -Up, BrassColor, BrassFinish);
	AddPiece(1, TEXT("SM_Globe_CaseArms"), Body, -Up, BrassColor, BrassFinish);
	AddPiece(2, TEXT("SM_Globe_CaseSouth"), Turning, -FVector::UpVector, NightBlue, NightFinish, false, Sphere);
	AddPiece(3, TEXT("SM_Globe_CaseNorth"), Turning, FVector::UpVector, NightBlue, NightFinish, false, Sphere);
	// 별은 천구 안쪽에서 돋아나듯 박힌다.
	AddPiece(4, TEXT("SM_Globe_CaseStars"), Turning, FVector::ZeroVector, StarGold, StarFinish, false, Sphere);
	AddPiece(4, TEXT("SM_Globe_CaseLines"), Turning, FVector::ZeroVector, LineGold, LineFinish, false, Sphere);
	AddPiece(4, TEXT("SM_Globe_CaseCircles"), Turning, FVector::ZeroVector, BrassColor, BrassFinish, false, Sphere);
	AddPiece(5, TEXT("SM_Globe_CaseHorizon"), Body, Up, BrassColor, BrassFinish);
	AddPiece(5, TEXT("SM_Globe_CaseMeridian"), Body, Up, BrassColor, BrassFinish);

	SkyStars = AddProp(TEXT("SM_Globe_SkyStars"), SkyStarColor, SkyFinish);
	SkyLines = AddProp(TEXT("SM_Globe_SkyLines"), SkyLineColor, SkyFinish);
	for (UStaticMeshComponent* Sky : {SkyStars.Get(), SkyLines.Get()})
	{
		Sky->AttachToComponent(Sphere, FAttachmentTransformRules::KeepRelativeTransform);
		Sky->SetCastShadow(false);
		Sky->SetVisibility(false);
	}

	Glow = NewObject<UPointLightComponent>(GetOwner());
	Glow->SetMobility(EComponentMobility::Movable);
	Glow->SetupAttachment(this);
	Glow->SetRelativeLocation(GetStanding().RotateVector(FVector(130, -90, 150)));
	Glow->SetAttenuationRadius(700);
	Glow->SetCastShadows(false);
	Glow->SetLightColor(FLinearColor(0.45f, 0.6f, 1.f));
	Glow->SetIntensity(0);
	Glow->RegisterComponent();
	Animate(0, 0, 0);
}

FVector UCelestialGlobeCaseComponent::GetMechanismUp(const FVector& Out) const
{
	return GetStanding().GetAxisZ();
}

double UCelestialGlobeCaseComponent::GetRoomDim(double Open) const
{
	return 0.86 * FMath::SmoothStep(0.0, 0.7, Open);
}

void UCelestialGlobeCaseComponent::Animate(double DeltaSeconds, double Beat, double Open)
{
	SpinDegrees = Open > 0 ? FMath::Fmod(SpinDegrees + SpinSpeed * Open * DeltaSeconds, 360.0) : 0;
	const FQuat Axis = GetStanding() * FQuat(FVector::XAxisVector, FMath::DegreesToRadians(AxisTilt));
	Sphere->SetRelativeRotation(Axis * FQuat(FVector::UpVector, FMath::DegreesToRadians(SpinDegrees)));

	// 별이 먼저 풀려나 벽까지 퍼지고, 별자리의 선이 뒤따라 이어진다.
	const double Spread = 1.0 - FMath::Pow(1.0 - Open, 3.0);
	const double Drawn = FMath::SmoothStep(0.6, 1.0, Open);
	const float Breath = 1.f + 0.15f * FMath::Sin(Beat * UE_DOUBLE_PI * 0.5);
	SkyStars->SetVisibility(Open > 0);
	SkyStars->SetRelativeScale3D(FVector(FMath::Lerp(SkyStart, SkyScale, Spread)));
	SkyLines->SetVisibility(Drawn > 0);
	SkyLines->SetRelativeScale3D(FVector(SkyScale));
	CastChecked<UMaterialInstanceDynamic>(SkyStars->GetMaterial(0))->SetVectorParameterValue(TEXT("Color"), SkyStarColor * Breath);
	CastChecked<UMaterialInstanceDynamic>(SkyLines->GetMaterial(0))->SetVectorParameterValue(TEXT("Color"), SkyLineColor * static_cast<float>(Drawn));
	Glow->SetIntensity(GlowIntensity * Open);
}
