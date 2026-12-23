#include "Game/MusicBoxCaseComponent.h"

#include "Puzzle/PuzzleOrientation.h"

namespace
{
	constexpr double OpenDegrees = 118.0;
	const FVector HingeLocation(-38.0, 0, 40.2);	// 뚜껑 모델의 원점

	const FLinearColor LacquerColor(0.055f, 0.0045f, 0.005f);
	const FLinearColor BrassColor(0.85f, 0.5f, 0.15f);
	const FLinearColor StageColor(0.2f, 0.13f, 0.08f);
	const FLinearColor VelvetColor(0.09f, 0.012f, 0.022f);
	const FLinearColor MirrorColor(0.8f, 0.78f, 0.75f);
	const FPuzzleFinish LacquerFinish{0.f, 0.17f, 0.f};
	const FPuzzleFinish BrassFinish{0.95f, 0.24f, 0.03f};
	const FPuzzleFinish StageFinish{0.f, 0.15f, 0.02f};
	const FPuzzleFinish VelvetFinish{0.f, 0.95f, 0.05f};
	const FPuzzleFinish MirrorFinish{1.f, 0.06f, 0.f};
}

UMusicBoxCaseComponent::UMusicBoxCaseComponent()
{
	const TCHAR* const Names[] = {TEXT("SM_Box_CaseBase"), TEXT("SM_Case_Feet"), TEXT("SM_Case_Side"), TEXT("SM_Case_Window"), TEXT("SM_Box_CasePosts"), TEXT("SM_Box_CaseRim"),
		TEXT("SM_Box_CaseStage"), TEXT("SM_Box_CaseTrim"), TEXT("SM_Box_CaseLid"), TEXT("SM_Box_CaseLidTrim"), TEXT("SM_Box_CaseLining"), TEXT("SM_Box_CaseMirror")};
	LoadMeshes(Names);
}

void UMusicBoxCaseComponent::Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance)
{
	const FVector Up(PuzzleDirToVector(Faces[TEXT("Jewel")]));
	SetStanding(FVector(PuzzleDirToVector(Faces[TEXT("Drum")])), Up);	// 빗이 튕기는 면이 앞이다.

	const FTransform Body(GetStanding());
	AddPiece(0, TEXT("SM_Box_CaseBase"), Body, -Up, LacquerColor, LacquerFinish, true);
	AddPiece(0, TEXT("SM_Case_Feet"), Body, -Up, BrassColor, BrassFinish);
	for (const EPuzzleDir Dir : AllPuzzleDirs)
	{
		const FVector Out(PuzzleDirToVector(Dir));
		if (FMath::Abs(FVector::DotProduct(Out, Up)) < 0.5)
		{
			const FTransform Panel(FPuzzleOrientation::Align(FVector::UpVector, Out), Out * FaceDistance);
			AddPiece(1, TEXT("SM_Case_Side"), Panel, Out, LacquerColor, LacquerFinish, true);
			AddPiece(1, TEXT("SM_Case_Window"), Panel, Out, BrassColor, BrassFinish);
		}
	}
	AddPiece(2, TEXT("SM_Box_CasePosts"), Body, Up, BrassColor, BrassFinish);
	AddPiece(3, TEXT("SM_Box_CaseRim"), Body, Up, LacquerColor, LacquerFinish, true);
	AddPiece(3, TEXT("SM_Box_CaseTrim"), Body, Up, BrassColor, BrassFinish);
	AddPiece(4, TEXT("SM_Box_CaseStage"), Body, Up, StageColor, StageFinish);

	Hinge = NewObject<USceneComponent>(GetOwner());
	Hinge->SetupAttachment(this);
	Hinge->SetRelativeLocation(GetStanding().RotateVector(HingeLocation));
	Hinge->RegisterComponent();
	const FVector LidFrom = FVector::UpVector;
	AddPiece(5, TEXT("SM_Box_CaseLid"), FTransform::Identity, LidFrom, LacquerColor, LacquerFinish, true, Hinge);
	AddPiece(5, TEXT("SM_Box_CaseLidTrim"), FTransform::Identity, LidFrom, BrassColor, BrassFinish, false, Hinge);
	AddPiece(5, TEXT("SM_Box_CaseLining"), FTransform::Identity, LidFrom, VelvetColor, VelvetFinish, false, Hinge);
	AddPiece(5, TEXT("SM_Box_CaseMirror"), FTransform::Identity, LidFrom, MirrorColor, MirrorFinish, false, Hinge);
	SetOpen(0);
}

void UMusicBoxCaseComponent::SetOpen(double Open)
{
	Hinge->SetRelativeRotation(GetStanding() * FQuat(FRotator(OpenDegrees * FMath::SmoothStep(0.0, 1.0, Open), 0, 0)));
}
