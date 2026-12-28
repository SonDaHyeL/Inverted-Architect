#include "Game/RobotCaseComponent.h"

#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Game/PuzzleVisuals.h"

namespace
{
	const FVector NeckPlace(0, 0, 35);
	const FVector EyePlace(32.4, 14, 31);	// 목에서 잰 자리
	constexpr double EyeYaw = 13.0;			// 얼굴의 굽은 면에 맞춘 각도
	const FVector ShoulderPlace(-8, -37, 21);	// 모델은 가져올 때 y가 뒤집힌다.
	const FVector SproutPlace(45, 35, 5);
	const FVector KeyPlace(-31, 0, 0);
	constexpr double WindSpeed = 70.0;		// 태엽이 1초에 풀리는 각도

	const FLinearColor ShellColor(0.8f, 0.72f, 0.58f);
	const FLinearColor FaceColor(0.2f, 0.14f, 0.3f);
	const FLinearColor TrimColor(0.42f, 0.28f, 0.68f);
	const FLinearColor CoralColor(0.85f, 0.17f, 0.17f);
	const FLinearColor EyeColor(1.f, 0.66f, 0.25f);
	const FLinearColor LampColor(0.05f, 0.75f, 0.38f);
	const FLinearColor PotColor(0.62f, 0.45f, 0.32f);
	const FLinearColor SoilColor(0.09f, 0.045f, 0.025f);
	const FLinearColor LeafColor(0.13f, 0.42f, 0.04f);
	const FLinearColor BrassColor(0.62f, 0.36f, 0.12f);
	const FLinearColor BaseColor(0.05f, 0.045f, 0.16f);
	const FLinearColor PinkColor(0.78f, 0.2f, 0.24f);
	const FLinearColor PaleColor(0.82f, 0.5f, 0.52f);
	const FPuzzleFinish PaintFinish{0.05f, 0.3f, 0.03f};
	const FPuzzleFinish TrimFinish{0.5f, 0.34f, 0.03f};
	const FPuzzleFinish BrassFinish{0.95f, 0.3f, 0.04f};
	const FPuzzleFinish SoftFinish{0.f, 0.9f, 0.02f};
	const FPuzzleFinish LeafFinish{0.f, 0.45f, 0.06f};
	const FPuzzleFinish LampFinish{0.f, 0.3f, 1.2f};
}

URobotCaseComponent::URobotCaseComponent()
{
	LoadMeshes({TEXT("SM_Robot_CaseHead"), TEXT("SM_Robot_CaseFace"), TEXT("SM_Robot_CaseTrim"), TEXT("SM_Robot_CaseEye"), TEXT("SM_Robot_CaseSmile"), TEXT("SM_Robot_CaseCoral"),
		TEXT("SM_Robot_CaseArmUp"), TEXT("SM_Robot_CaseArmDown"), TEXT("SM_Robot_CaseJoints"), TEXT("SM_Robot_CaseElbow"), TEXT("SM_Robot_CaseLamps"), TEXT("SM_Robot_CasePot"),
		TEXT("SM_Robot_CaseSoil"), TEXT("SM_Robot_CaseSprout"), TEXT("SM_Robot_CaseKey"), TEXT("SM_Robot_CaseBase"), TEXT("SM_Robot_CaseCushion"), TEXT("SM_Robot_CaseCushion2")});
}

void URobotCaseComponent::Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance)
{
	SetStanding(FVector(PuzzleDirToVector(Faces[TEXT("Heart")])), FVector(PuzzleDirToVector(Faces[TEXT("Antenna")])));
	const FVector Up = FVector::UpVector;
	const FVector Front = FVector::ForwardVector;
	const FVector Side = FVector::RightVector;

	AddBody(0, TEXT("SM_Robot_CaseBase"), -Up, BaseColor, PaintFinish);
	AddBody(1, TEXT("SM_Robot_CaseCushion"), -Side, PinkColor, SoftFinish);
	AddBody(1, TEXT("SM_Robot_CaseCushion2"), Side, PaleColor, SoftFinish);
	AddBody(2, TEXT("SM_Robot_CaseCoral"), Up, CoralColor, PaintFinish);
	AddBody(2, TEXT("SM_Robot_CaseJoints"), Front, TrimColor, TrimFinish);
	AddBody(3, TEXT("SM_Robot_CaseArmDown"), Side, ShellColor, PaintFinish);
	Arm = AddPivot(ShoulderPlace);
	AddPart(3, TEXT("SM_Robot_CaseArmUp"), Arm, ShellColor, PaintFinish);
	AddPart(3, TEXT("SM_Robot_CaseElbow"), Arm, CoralColor, PaintFinish);
	Lamps = AddBody(3, TEXT("SM_Robot_CaseLamps"), Up, LampColor, LampFinish);
	Key = AddPivot(KeyPlace);
	AddPart(3, TEXT("SM_Robot_CaseKey"), Key, BrassColor, BrassFinish);
	AddBody(4, TEXT("SM_Robot_CasePot"), Front, PotColor, SoftFinish);
	AddBody(4, TEXT("SM_Robot_CaseSoil"), Front, SoilColor, SoftFinish);
	Sprout = AddPivot(SproutPlace);
	AddPart(4, TEXT("SM_Robot_CaseSprout"), Sprout, LeafColor, LeafFinish);
	Head = AddPivot(NeckPlace);
	AddPart(5, TEXT("SM_Robot_CaseHead"), Head, ShellColor, PaintFinish);
	AddPart(5, TEXT("SM_Robot_CaseFace"), Head, FaceColor, PaintFinish);
	AddPart(5, TEXT("SM_Robot_CaseTrim"), Head, TrimColor, TrimFinish);
	AddPart(5, TEXT("SM_Robot_CaseSmile"), Head, CoralColor, PaintFinish);
	for (const double Y : {EyePlace.Y, -EyePlace.Y})
	{
		Eyes.Add(AddPivot(FVector(EyePlace.X, Y, EyePlace.Z), FRotator(0, Y > 0 ? EyeYaw : -EyeYaw, 0), Head));
		EyeMeshes.Add(AddPart(5, TEXT("SM_Robot_CaseEye"), Eyes.Last(), EyeColor, LampFinish));
	}
	HeartLight = PuzzleVisuals::AddLight(this, GetStanding().RotateVector(FVector(46, 0, 0)), FLinearColor(1.f, 0.3f, 0.3f), 46.f);
	Animate(0, 0, 0);
}

void URobotCaseComponent::Animate(double DeltaSeconds, double Beat, double Open)
{
	// 태엽이 감기고, 눈을 뜨고, 새싹이 자란다.
	const double Live = Grow(Open, 0.1, 0.5);
	const double Wake = Grow(Open, 0.35, 0.4);
	Wound = Open > 0 ? Wound + WindSpeed * Live * DeltaSeconds : 0;
	Key->SetRelativeRotation(FRotator(0, 0, Wound));

	// 박자마다 좌우로 까딱이고, 네 박마다 한 번 갸웃한다.
	const double Sway = FMath::Sin(Beat * UE_DOUBLE_PI * 0.5);
	const double Bar = FMath::Frac(Beat / 16.0) * 16.0;
	const double Tilt = FMath::SmoothStep(11.5, 12.2, Bar) * (1.0 - FMath::SmoothStep(15.0, 15.8, Bar));
	Head->SetRelativeRotation(FRotator(-2.0 * Live * FMath::Abs(Sway) - 9.0 * (1.0 - Wake) * FMath::Min(Open * 8.0, 1.0), 7.0 * Live * FMath::Sin(Beat * UE_DOUBLE_PI / 8.0), Live * (4.0 * Sway + 10.0 * Tilt)));

	// 일곱 박마다 눈을 깜빡인다.
	const double BlinkTime = FMath::Frac(Beat / 7.0) * 7.0;
	const double Blink = 1.0 - 0.92 * FMath::Exp(-FMath::Square((BlinkTime - 0.25) / 0.09));
	for (int32 Index = 0; Index < Eyes.Num(); ++Index)
	{
		Eyes[Index]->SetRelativeScale3D(FVector(1, 1, FMath::Max(0.08, Open > 0 ? Wake * Blink : 0.08)));
		PuzzleVisuals::SetColor(EyeMeshes[Index], EyeColor * static_cast<float>(0.25 + 0.95 * Wake));
	}
	Arm->SetRelativeRotation(FRotator(0, 0, Live * (6.0 + 13.0 * FMath::Sin(Beat * UE_DOUBLE_PI))));
	SetSize(Sprout, FMath::Max(0.35, 0.35 + 0.65 * Grow(Open, 0.4, 0.6)));
	Sprout->SetRelativeRotation(FRotator(4.0 * Sway * Live, 20, 5.0 * FMath::Sin(Beat * UE_DOUBLE_PI * 0.5 + 1.0) * Live));
	// 심장은 두 박에 두 번 뛴다.
	const double Pulse = FMath::Frac(Beat / 2.0) * 2.0;
	const float Throb = static_cast<float>(FMath::Exp(-4.0 * Pulse) + (Pulse > 0.35 ? 0.7 * FMath::Exp(-4.0 * (Pulse - 0.35)) : 0.0));
	HeartLight->SetIntensity(static_cast<float>(Live) * (9.f + 22.f * Throb));
	PuzzleVisuals::SetColor(Lamps, LampColor * (0.5f + 0.6f * Throb));
}
