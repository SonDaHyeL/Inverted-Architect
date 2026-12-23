#include "Game/ClockCaseComponent.h"

#include "Puzzle/PuzzleOrientation.h"

namespace
{
	const FLinearColor WoodColor(0.085f, 0.028f, 0.01f);
	const FLinearColor BrassColor(0.75f, 0.42f, 0.12f);
	const FLinearColor FaceColor(0.62f, 0.53f, 0.38f);
	const FLinearColor InkColor(0.012f, 0.009f, 0.008f);
	const FPuzzleFinish WoodFinish{0.f, 0.28f, 0.f};
	const FPuzzleFinish BrassFinish{0.95f, 0.26f, 0.03f};
	const FPuzzleFinish FaceFinish{0.f, 0.45f, 0.08f};
	const FPuzzleFinish InkFinish{0.f, 0.5f, 0.f};
}

UClockCaseComponent::UClockCaseComponent()
{
	const TCHAR* const Names[] = {TEXT("SM_Case_Base"), TEXT("SM_Case_Feet"), TEXT("SM_Case_Side"), TEXT("SM_Case_Window"), TEXT("SM_Case_Columns"), TEXT("SM_Case_Front"),
		TEXT("SM_Case_Face"), TEXT("SM_Case_Numerals"), TEXT("SM_Case_Bezel"), TEXT("SM_Case_Cornice"), TEXT("SM_Case_Arch"), TEXT("SM_Case_Trim")};
	LoadMeshes(Names);
}

void UClockCaseComponent::Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance)
{
	const EPuzzleDir Front = Faces[TEXT("Core")];
	const FVector FrontAxis(PuzzleDirToVector(Front));
	const FQuat Facing = FPuzzleOrientation::Align(FVector::UpVector, FrontAxis);
	const FVector Up = Facing.RotateVector(-FVector::YAxisVector);	// 시계판의 12시 쪽
	SetStanding(FrontAxis, Up);

	const FTransform Body(GetStanding());
	AddPiece(0, TEXT("SM_Case_Base"), Body, -Up, WoodColor, WoodFinish, true);
	AddPiece(0, TEXT("SM_Case_Feet"), Body, -Up, BrassColor, BrassFinish);
	for (const EPuzzleDir Dir : AllPuzzleDirs)
	{
		// 옆과 뒤에는 조립한 장치가 보이는 창을 낸다.
		const FVector Out(PuzzleDirToVector(Dir));
		if (FMath::Abs(FVector::DotProduct(Out, Up)) < 0.5 && Dir != Front)
		{
			const FTransform Panel(FPuzzleOrientation::Align(FVector::UpVector, Out), Out * FaceDistance);
			AddPiece(1, TEXT("SM_Case_Side"), Panel, Out, WoodColor, WoodFinish, true);
			AddPiece(1, TEXT("SM_Case_Window"), Panel, Out, BrassColor, BrassFinish);
		}
	}
	AddPiece(2, TEXT("SM_Case_Columns"), Body, Up, BrassColor, BrassFinish);
	const FTransform Plate(Facing, FrontAxis * FaceDistance);
	AddPiece(3, TEXT("SM_Case_Front"), Plate, FrontAxis, WoodColor, WoodFinish, true);
	AddPiece(3, TEXT("SM_Case_Face"), Plate, FrontAxis, FaceColor, FaceFinish);
	AddPiece(3, TEXT("SM_Case_Numerals"), Plate, FrontAxis, InkColor, InkFinish);
	AddPiece(3, TEXT("SM_Case_Bezel"), Plate, FrontAxis, BrassColor, BrassFinish);
	AddPiece(4, TEXT("SM_Case_Cornice"), Body, Up, WoodColor, WoodFinish, true);
	AddPiece(4, TEXT("SM_Case_Arch"), Body, Up, WoodColor, WoodFinish, true);
	AddPiece(5, TEXT("SM_Case_Trim"), Body, Up, BrassColor, BrassFinish);
}
