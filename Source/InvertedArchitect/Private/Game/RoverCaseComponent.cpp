#include "Game/RoverCaseComponent.h"

#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Game/PuzzleVisuals.h"

namespace
{
	constexpr double PlanetRadius = 150.0;
	constexpr double PlanetCenter = -197.3;	// 바퀴가 땅에 닿는 높이에 맞춘 것
	constexpr double RimRadius = 84.0;
	constexpr double RimHeight = -73.0;
	constexpr double WheelRadius = 21.0;
	constexpr double WheelX = 38.0;
	constexpr double WheelY = 44.0;
	constexpr double WheelZ = -38.0;
	constexpr double DriveSpeed = 17.0;		// cm/초
	constexpr double ThingSpan = 66.0;		// 땅 위의 것들이 되풀이되는 각도
	const FVector DishPlace(-21, -20, 46);	// 모델은 가져올 때 y가 뒤집힌다.

	const FLinearColor CabColor(0.8f, 0.68f, 0.46f);
	const FLinearColor CabinColor(0.52f, 0.3f, 0.12f);
	const FLinearColor SeatColor(0.3f, 0.14f, 0.07f);
	const FLinearColor SteelColor(0.3f, 0.29f, 0.33f);
	const FLinearColor OrangeColor(0.95f, 0.36f, 0.04f);
	const FLinearColor TyreColor(0.05f, 0.05f, 0.09f);
	const FLinearColor LampColor(0.05f, 0.75f, 0.38f);
	const FLinearColor BeamColor(1.f, 0.75f, 0.38f);
	const FLinearColor AlienColor(0.16f, 0.46f, 0.05f);
	const FLinearColor InkColor(0.012f, 0.01f, 0.015f);
	const FLinearColor LandColor(0.72f, 0.24f, 0.17f);
	const FLinearColor CraterColor(0.56f, 0.17f, 0.13f);
	const FLinearColor RockColor(0.3f, 0.22f, 0.22f);
	const FLinearColor GemColor(0.45f, 0.08f, 0.95f);
	const FLinearColor PlantColor(0.62f, 0.36f, 0.27f);
	const FLinearColor BaseColor(0.05f, 0.045f, 0.16f);
	const FPuzzleFinish PaintFinish{0.05f, 0.32f, 0.03f};
	const FPuzzleFinish SteelFinish{0.8f, 0.36f, 0.03f};
	const FPuzzleFinish SoftFinish{0.f, 0.85f, 0.02f};
	const FPuzzleFinish RubberFinish{0.f, 0.6f, 0.02f};
	const FPuzzleFinish SkinFinish{0.f, 0.42f, 0.06f};
	const FPuzzleFinish InkFinish{0.f, 0.12f, 0.f};
	const FPuzzleFinish LampFinish{0.f, 0.3f, 1.2f};
	const FPuzzleFinish GemFinish{0.1f, 0.15f, 0.7f};
}

URoverCaseComponent::URoverCaseComponent()
{
	LoadMeshes({TEXT("SM_Rover_CaseCab"), TEXT("SM_Rover_CaseCabin"), TEXT("SM_Rover_CaseSeat"), TEXT("SM_Rover_CaseFrames"), TEXT("SM_Rover_CaseHeadlights"), TEXT("SM_Rover_CaseLamps"),
		TEXT("SM_Rover_CaseDriver"), TEXT("SM_Rover_CaseDriverEyes"), TEXT("SM_Rover_CaseTyre"), TEXT("SM_Rover_CaseHub"), TEXT("SM_Rover_CaseDish"), TEXT("SM_Rover_CaseDishRim"),
		TEXT("SM_Rover_CaseLand"), TEXT("SM_Rover_CaseBase"), TEXT("SM_Rover_CaseRock"), TEXT("SM_Rover_CaseCrater"), TEXT("SM_Rover_CaseGem"), TEXT("SM_Rover_CasePlant")});
}

void URoverCaseComponent::Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance)
{
	SetStanding(FVector(PuzzleDirToVector(Faces[TEXT("Headlight")])), FVector(PuzzleDirToVector(Faces[TEXT("Flag")])));
	const FVector Up = FVector::UpVector;
	const FVector Front = FVector::ForwardVector;

	Ground = AddPivot(FVector::ZeroVector);
	AddPart(0, TEXT("SM_Rover_CaseBase"), AddPivot(FVector(0, 0, RimHeight), FRotator::ZeroRotator, Ground), BaseColor, PaintFinish);
	AddPart(0, TEXT("SM_Rover_CaseLand"), AddPivot(FVector(0, 0, PlanetCenter), FRotator::ZeroRotator, Ground), LandColor, SoftFinish);

	struct FKind { const TCHAR* Mesh; FLinearColor Color; FPuzzleFinish Finish; };
	const FKind Rock{TEXT("SM_Rover_CaseRock"), RockColor, SoftFinish};
	const FKind Gem{TEXT("SM_Rover_CaseGem"), GemColor, GemFinish};
	const FKind Plant{TEXT("SM_Rover_CasePlant"), PlantColor, SkinFinish};
	const FKind Crater{TEXT("SM_Rover_CaseCrater"), CraterColor, SoftFinish};
	// 바퀴가 지나는 길(y가 35에서 53 사이)은 비운다.
	const TTuple<FKind, double, double, double> Places[] = {
		{Gem, -65.0, 4.0, 1.0}, {Rock, -67.0, -14.0, 0.8}, {Plant, -64.0, 22.0, 0.95}, {Rock, -66.0, 36.0, 1.0},
		{Plant, 65.0, -4.0, 1.0}, {Gem, 66.0, 14.0, 0.8}, {Rock, 66.0, 30.0, 0.9}, {Gem, 65.0, -20.0, 0.9},
		{Crater, 8.0, 0.0, 1.1}, {Crater, -14.0, 32.0, 0.8}};
	for (const auto& [Kind, Side, Degrees, Size] : Places)
	{
		FThing& Thing = Things.Add_GetRef({AddPivot(FVector::ZeroVector, FRotator::ZeroRotator, Ground), Side, Degrees, Size});
		AddPart(1, Kind.Mesh, Thing.Pivot, Kind.Color, Kind.Finish);
	}

	AddBody(2, TEXT("SM_Rover_CaseFrames"), Front, SteelColor, SteelFinish);
	for (const double X : {WheelX, -WheelX})
	{
		for (const double Y : {-WheelY, WheelY})
		{
			// 바퀴의 허브는 바깥을 본다.
			USceneComponent* Wheel = AddPivot(FVector(X, Y, WheelZ), FRotator(0, Y > 0 ? 180 : 0, 0));
			Wheels.Add(Wheel);
			AddPart(2, TEXT("SM_Rover_CaseTyre"), Wheel, TyreColor, RubberFinish);
			AddPart(2, TEXT("SM_Rover_CaseHub"), Wheel, OrangeColor, PaintFinish);
		}
	}
	AddBody(3, TEXT("SM_Rover_CaseCabin"), Front, CabinColor, SoftFinish);
	AddBody(3, TEXT("SM_Rover_CaseSeat"), Front, SeatColor, SkinFinish);
	AddBody(4, TEXT("SM_Rover_CaseDriver"), Up, AlienColor, SkinFinish);
	AddBody(4, TEXT("SM_Rover_CaseDriverEyes"), Up, InkColor, InkFinish);
	AddBody(5, TEXT("SM_Rover_CaseCab"), Front, CabColor, PaintFinish);
	Headlights = AddBody(5, TEXT("SM_Rover_CaseHeadlights"), Front, BeamColor, LampFinish);
	Lamps = AddBody(5, TEXT("SM_Rover_CaseLamps"), Up, LampColor, LampFinish);
	Dish = AddPivot(DishPlace);
	AddPart(5, TEXT("SM_Rover_CaseDish"), Dish, CabColor, PaintFinish);
	AddPart(5, TEXT("SM_Rover_CaseDishRim"), Dish, OrangeColor, PaintFinish);

	RoadLight = PuzzleVisuals::AddLight(this, GetStanding().RotateVector(FVector(92, 0, -22)), BeamColor, 80.f);
	CabinLight = PuzzleVisuals::AddLight(this, GetStanding().RotateVector(FVector(58, 0, 19)), FLinearColor(1.f, 0.82f, 0.6f), 34.f);
	Animate(0, 0, 0);
}

void URoverCaseComponent::Animate(double DeltaSeconds, double Beat, double Open)
{
	const double Drive = Grow(Open, 0.1, 0.9);
	Driven = Open > 0 ? Driven + DriveSpeed * Drive * DeltaSeconds : 0;
	// 바퀴와 땅은 그대로 있고 차체만 출렁인다.
	Lift = Drive * (0.9 * FMath::Abs(FMath::Sin(Beat * UE_DOUBLE_PI * 0.5)) + 0.35 * FMath::Sin(Beat * UE_DOUBLE_PI * 1.5));
	Ground->SetRelativeLocation(FVector(0, 0, -Lift));
	for (USceneComponent* Wheel : Wheels)
	{
		const FVector Place = Wheel->GetRelativeLocation();
		const double Roll = FMath::RadiansToDegrees(Driven / WheelRadius);
		Wheel->SetRelativeLocationAndRotation(FVector(Place.X, Place.Y, WheelZ - Lift), FQuat(FRotator(0, Place.Y > 0 ? 180 : 0, 0)) * FQuat(FRotator(Place.Y > 0 ? Roll : -Roll, 0, 0)));
	}
	for (const FThing& Thing : Things)
	{
		const double Raw = Thing.Degrees + FMath::RadiansToDegrees(Driven / PlanetRadius) + ThingSpan * 0.5;
		const double Degrees = Raw - ThingSpan * FMath::FloorToDouble(Raw / ThingSpan) - ThingSpan * 0.5;
		const FVector Out = FRotator(Degrees, 0, 0).RotateVector(FVector(0, Thing.Side, FMath::Sqrt(FMath::Square(PlanetRadius) - FMath::Square(Thing.Side)))) / PlanetRadius;
		// 받침의 가장자리에 닿기 전에 땅속으로 줄어든다.
		const double Room = RimRadius - 4.0 - 7.0 * Thing.Size - PlanetRadius * Out.Size2D();
		Thing.Pivot->SetRelativeLocationAndRotation(FVector(0, 0, PlanetCenter) + Out * PlanetRadius, FQuat::FindBetweenNormals(FVector::UpVector, Out));
		SetSize(Thing.Pivot, Thing.Size * FMath::SmoothStep(-6.0, 6.0, Room));
	}
	const float Pulse = static_cast<float>(FMath::Exp(-3.0 * FMath::Frac(Beat)));
	PuzzleVisuals::SetColor(Lamps, LampColor * (0.5f + 0.7f * Pulse));
	PuzzleVisuals::SetColor(Headlights, BeamColor * static_cast<float>(0.25 + 1.0 * Drive));
	RoadLight->SetIntensity(static_cast<float>(34.0 * Drive));
	CabinLight->SetIntensity(static_cast<float>(9.0 * Drive));
	Dish->SetRelativeRotation(FRotator(0, Drive * 50.0 * FMath::Sin(Beat * UE_DOUBLE_PI * 0.125), 0));
}
