#include "Game/BirdCageCaseComponent.h"

#include "Puzzle/PuzzleOrientation.h"

namespace
{
	constexpr double OpenDegrees = 112.0;
	constexpr double CageRadius = 27.0;	// Tools/make_bird_meshes.js의 R

	const FLinearColor EnamelColor(0.004f, 0.05f, 0.05f);
	const FLinearColor BrassColor(0.85f, 0.5f, 0.15f);
	const FLinearColor MossColor(0.03f, 0.075f, 0.018f);
	const FPuzzleFinish EnamelFinish{0.f, 0.2f, 0.f};
	const FPuzzleFinish BrassFinish{0.95f, 0.24f, 0.03f};
	const FPuzzleFinish MossFinish{0.f, 0.95f, 0.02f};
}

UBirdCageCaseComponent::UBirdCageCaseComponent()
{
	const TCHAR* const Names[] = {TEXT("SM_Box_CaseBase"), TEXT("SM_Case_Feet"), TEXT("SM_Case_Side"), TEXT("SM_Case_Window"), TEXT("SM_Case_Columns"), TEXT("SM_Box_CaseRim"),
		TEXT("SM_Box_CaseStage"), TEXT("SM_Bird_CaseTrim"), TEXT("SM_Bird_CageBack"), TEXT("SM_Bird_CageDoorRight"), TEXT("SM_Bird_CageDoorLeft")};
	LoadMeshes(Names);
}

void UBirdCageCaseComponent::Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance)
{
	const FVector Up(PuzzleDirToVector(Faces[TEXT("Egg")]));
	SetStanding(FVector(PuzzleDirToVector(Faces[TEXT("Berry")])), Up);	// 뻐꾸기가 앉은 면이 앞이다.

	const FTransform Body(GetStanding());
	AddPiece(0, TEXT("SM_Box_CaseBase"), Body, -Up, EnamelColor, EnamelFinish, true);
	AddPiece(0, TEXT("SM_Case_Feet"), Body, -Up, BrassColor, BrassFinish);
	for (const EPuzzleDir Dir : AllPuzzleDirs)
	{
		const FVector Out(PuzzleDirToVector(Dir));
		if (FMath::Abs(FVector::DotProduct(Out, Up)) < 0.5)
		{
			const FTransform Panel(FPuzzleOrientation::Align(FVector::UpVector, Out), Out * FaceDistance);
			AddPiece(1, TEXT("SM_Case_Side"), Panel, Out, EnamelColor, EnamelFinish, true);
			AddPiece(1, TEXT("SM_Case_Window"), Panel, Out, BrassColor, BrassFinish);
		}
	}
	AddPiece(2, TEXT("SM_Case_Columns"), Body, Up, BrassColor, BrassFinish);
	AddPiece(3, TEXT("SM_Box_CaseRim"), Body, Up, EnamelColor, EnamelFinish, true);
	AddPiece(3, TEXT("SM_Box_CaseStage"), Body, Up, MossColor, MossFinish);
	AddPiece(3, TEXT("SM_Bird_CaseTrim"), Body, Up, BrassColor, BrassFinish);
	AddPiece(4, TEXT("SM_Bird_CageBack"), Body, Up, BrassColor, BrassFinish);

	for (const double Side : {1.0, -1.0})
	{
		USceneComponent* Hinge = NewObject<USceneComponent>(GetOwner());
		Hinge->SetupAttachment(this);
		Hinge->SetRelativeLocation(GetStanding().RotateVector(FVector(0, Side * CageRadius, 0)));
		Hinge->RegisterComponent();
		Hinges.Add(Hinge);
		AddPiece(5, Side > 0 ? TEXT("SM_Bird_CageDoorRight") : TEXT("SM_Bird_CageDoorLeft"), FTransform::Identity, FVector(0.7, 0.7 * Side, 0), BrassColor, BrassFinish, false, Hinge);
	}
	SetOpen(0);
}

FVector UBirdCageCaseComponent::GetMechanismUp(const FVector& Out) const
{
	// 윗면의 둥지는 새가 앞을 보도록, 뒤쪽을 위로 놓는다.
	const FVector Up = GetStanding().GetAxisZ();
	return FVector::DotProduct(Out, Up) > 0.5 ? -GetStanding().GetAxisX() : Up;
}

void UBirdCageCaseComponent::SetOpen(double Open)
{
	const double Degrees = OpenDegrees * FMath::SmoothStep(0.0, 1.0, FMath::Min(Open / 0.75, 1.0));
	for (int32 Side = 0; Side < Hinges.Num(); ++Side)
	{
		Hinges[Side]->SetRelativeRotation(GetStanding() * FQuat(FRotator(0, Side ? -Degrees : Degrees, 0)));
	}
}
