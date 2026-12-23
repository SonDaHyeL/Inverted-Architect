#include "Game/LighthouseCaseComponent.h"

#include "Components/StaticMeshComponent.h"

namespace
{
	constexpr double WindowHeight = 20.0;	// 둥근 창은 가운데에서 이만큼 위나 아래에 있다.
	constexpr double FoamScale = 0.2;		// 외장 모델은 다섯 배로 저장되어 있다.
	constexpr double SwellBeats = 6.0;

	const FLinearColor WhitePaint(0.62f, 0.58f, 0.5f);
	const FLinearColor RedPaint(0.38f, 0.02f, 0.013f);
	const FLinearColor StoneColor(0.23f, 0.2f, 0.17f);
	const FLinearColor RockColor(0.05f, 0.048f, 0.05f);
	const FLinearColor SeaColor(0.004f, 0.045f, 0.075f);
	const FLinearColor FoamColor(0.6f, 0.72f, 0.75f);
	const FLinearColor DoorColor(0.02f, 0.06f, 0.08f);
	const FLinearColor BlackIron(0.012f, 0.012f, 0.014f);
	const FLinearColor BrassColor(0.85f, 0.5f, 0.15f);
	const FLinearColor PaneColor(1.f, 0.55f, 0.16f);
	const FPuzzleFinish PaintFinish{0.f, 0.35f, 0.f};
	const FPuzzleFinish StoneFinish{0.f, 0.8f, 0.f};
	const FPuzzleFinish SeaFinish{0.2f, 0.12f, 0.04f};
	const FPuzzleFinish FoamFinish{0.f, 0.7f, 0.1f};
	const FPuzzleFinish IronFinish{0.6f, 0.32f, 0.f};
	const FPuzzleFinish BrassFinish{0.95f, 0.24f, 0.03f};
	const FPuzzleFinish PaneFinish{0.f, 0.4f, 1.6f};	// 불 켜진 작은 창
}

ULighthouseCaseComponent::ULighthouseCaseComponent()
{
	const TCHAR* const Names[] = {TEXT("SM_Lighthouse_CaseSea"), TEXT("SM_Lighthouse_CaseFoam"), TEXT("SM_Lighthouse_CaseRock"), TEXT("SM_Lighthouse_CaseBase"), TEXT("SM_Lighthouse_CaseBelt"),
		TEXT("SM_Lighthouse_CaseDoor"), TEXT("SM_Lighthouse_CaseDoorTrim"), TEXT("SM_Lighthouse_CaseWall"), TEXT("SM_Lighthouse_CasePort"), TEXT("SM_Lighthouse_CasePane"), TEXT("SM_Case_Window"),
		TEXT("SM_Lighthouse_CaseColumns"), TEXT("SM_Lighthouse_CaseStripes"), TEXT("SM_Lighthouse_CaseGallery"), TEXT("SM_Lighthouse_CaseRail"), TEXT("SM_Lighthouse_CaseDome"), TEXT("SM_Lighthouse_CaseFinial")};
	LoadMeshes(Names);
}

void ULighthouseCaseComponent::Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance)
{
	const FVector Up(PuzzleDirToVector(Faces[TEXT("Beacon")]));
	const FVector Front(PuzzleDirToVector(Faces[TEXT("Helm")]));
	SetStanding(Front, Up);

	const FTransform Body(GetStanding());
	AddPiece(0, TEXT("SM_Lighthouse_CaseSea"), Body, -Up, SeaColor, SeaFinish);
	AddPiece(0, TEXT("SM_Lighthouse_CaseRock"), Body, -Up, RockColor, StoneFinish);
	AddPiece(1, TEXT("SM_Lighthouse_CaseBase"), Body, -Up, StoneColor, StoneFinish);
	AddPiece(1, TEXT("SM_Lighthouse_CaseBelt"), Body, -Up, RedPaint, PaintFinish);
	AddPiece(1, TEXT("SM_Lighthouse_CaseDoor"), Body, Front, DoorColor, PaintFinish);
	AddPiece(1, TEXT("SM_Lighthouse_CaseDoorTrim"), Body, Front, BrassColor * 0.5f, BrassFinish);

	// 앞뒤의 창은 낮고 양옆의 창은 높다. 창이 없는 쪽에 작은 창이 온다.
	for (const TPair<FName, EPuzzleDir>& Face : Faces)
	{
		const FVector Out(PuzzleDirToVector(Face.Value));
		if (FMath::Abs(FVector::DotProduct(Out, Up)) > 0.5)
		{
			continue;
		}
		const bool bHigh = FMath::Abs(FVector::DotProduct(Out, Front)) < 0.5;
		const FVector Spare = bHigh ? -Up : Up;
		// 가져올 때 모델의 Y가 뒤집힌다.
		const FTransform Wall(FRotationMatrix::MakeFromZY(Out, -Spare).ToQuat(), Out * FaceDistance - Spare * WindowHeight);
		AddPiece(2, TEXT("SM_Lighthouse_CaseWall"), Wall, Out, WhitePaint, PaintFinish);
		AddPiece(2, TEXT("SM_Case_Window"), Wall, Out, BrassColor, BrassFinish);
		AddPiece(3, TEXT("SM_Lighthouse_CasePort"), Wall, Out, BrassColor, BrassFinish);
		AddPiece(3, TEXT("SM_Lighthouse_CasePane"), Wall, Out, PaneColor, PaneFinish);
	}

	AddPiece(3, TEXT("SM_Lighthouse_CaseColumns"), Body, -Up, WhitePaint, PaintFinish);
	AddPiece(3, TEXT("SM_Lighthouse_CaseStripes"), Body, Up, RedPaint, PaintFinish);
	AddPiece(4, TEXT("SM_Lighthouse_CaseGallery"), Body, Up, WhitePaint, PaintFinish);
	AddPiece(5, TEXT("SM_Lighthouse_CaseRail"), Body, Up, BlackIron, IronFinish);
	AddPiece(5, TEXT("SM_Lighthouse_CaseDome"), Body, Up, RedPaint, PaintFinish);
	AddPiece(5, TEXT("SM_Lighthouse_CaseFinial"), Body, Up, BrassColor, BrassFinish);

	Foam = AddProp(TEXT("SM_Lighthouse_CaseFoam"), FoamColor, FoamFinish);
	Foam->SetRelativeRotation(GetStanding());
	Foam->SetCastShadow(false);
	Foam->SetVisibility(false);
}

FVector ULighthouseCaseComponent::GetMechanismUp(const FVector& Out) const
{
	return GetStanding().GetAxisZ();
}

void ULighthouseCaseComponent::Animate(double DeltaSeconds, double Beat, double Open)
{
	// 파도 소리와 함께 바위로 밀려왔다가 넓게 퍼지며 가라앉는다.
	const double Swell = 0.5 - 0.5 * FMath::Cos((Beat - 0.8) * UE_DOUBLE_TWO_PI / SwellBeats);
	const double Wide = FMath::Lerp(1.09, 0.99, Swell);
	Foam->SetVisibility(Open > 0);
	Foam->SetRelativeScale3D(FVector(Wide, Wide, 1.0) * FoamScale);
}
