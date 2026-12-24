#include "Game/WatermillCaseComponent.h"

#include "Components/StaticMeshComponent.h"
#include "Puzzle/PuzzleOrientation.h"

namespace
{
	// Tools/make_watermill_meshes.js의 물길 자리. 가져올 때 모델의 Y가 뒤집힌다.
	constexpr double ChannelY = -47.0;
	constexpr double WheelHeight = -8.0;
	constexpr double ChuteHeight = 26.0;
	constexpr double WheelSpeed = 20.0;	// 한 박에 도는 각도

	const FLinearColor StoneColor(0.3f, 0.27f, 0.22f);
	const FLinearColor TimberColor(0.13f, 0.06f, 0.025f);
	const FLinearColor OakColor(0.27f, 0.13f, 0.05f);
	const FLinearColor PlasterColor(0.7f, 0.6f, 0.44f);
	const FLinearColor StrawColor(0.62f, 0.42f, 0.13f);
	const FLinearColor RopeColor(0.36f, 0.21f, 0.07f);
	const FLinearColor LampColor(0.95f, 0.42f, 0.1f);
	const FLinearColor IronColor(0.09f, 0.085f, 0.08f);
	const FLinearColor BushColor(0.06f, 0.2f, 0.03f);
	const FLinearColor BloomColor(0.85f, 0.35f, 0.12f);
	const FLinearColor FoamColor(0.75f, 0.85f, 0.87f);
	const FPuzzleFinish StoneFinish{0.f, 0.85f, 0.02f};
	const FPuzzleFinish WoodFinish{0.f, 0.6f, 0.03f};
	const FPuzzleFinish StrawFinish{0.f, 0.8f, 0.03f};
	const FPuzzleFinish LampFinish{0.f, 0.4f, 0.7f};
	const FPuzzleFinish IronFinish{0.8f, 0.4f, 0.03f};
	const FPuzzleFinish LeafFinish{0.f, 0.65f, 0.03f};
	const FPuzzleFinish FoamFinish{0.f, 0.5f, 0.25f};
}

UWatermillCaseComponent::UWatermillCaseComponent()
{
	const TCHAR* const Names[] = {TEXT("SM_Case_Base"), TEXT("SM_Case_Feet"), TEXT("SM_Watermill_CaseFrame"), TEXT("SM_Watermill_CaseThatch"), TEXT("SM_Watermill_CaseRope"), TEXT("SM_Watermill_CaseGable"),
		TEXT("SM_Watermill_CaseBeams"), TEXT("SM_Watermill_CaseWindow"), TEXT("SM_Watermill_CaseWheel"), TEXT("SM_Watermill_CaseAxle"), TEXT("SM_Watermill_CaseChute"), TEXT("SM_Watermill_CaseTrough"),
		TEXT("SM_Watermill_CaseStream"), TEXT("SM_Watermill_CaseFall"), TEXT("SM_Watermill_CaseFoam"), TEXT("SM_Watermill_CaseBushes"), TEXT("SM_Watermill_CaseBlooms")};
	LoadMeshes(Names);
}

void UWatermillCaseComponent::Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance)
{
	const FVector Up(PuzzleDirToVector(Faces[TEXT("Pinwheel")]));
	SetStanding(FVector(PuzzleDirToVector(Faces[TEXT("Wheel")])), Up);

	AddBody(0, TEXT("SM_Case_Base"), -FVector::UpVector, StoneColor, StoneFinish);
	AddBody(0, TEXT("SM_Case_Feet"), -FVector::UpVector, IronColor, IronFinish);
	AddBody(2, TEXT("SM_Watermill_CaseBeams"), FVector::UpVector, TimberColor, WoodFinish);
	AddBody(3, TEXT("SM_Watermill_CaseGable"), FVector::UpVector, PlasterColor, StoneFinish);
	AddBody(3, TEXT("SM_Watermill_CaseWindow"), FVector::UpVector, LampColor, LampFinish);
	AddBody(3, TEXT("SM_Watermill_CaseTrough"), -FVector::YAxisVector, StoneColor, StoneFinish);
	AddBody(4, TEXT("SM_Watermill_CaseChute"), -FVector::XAxisVector, OakColor, WoodFinish);
	AddBody(4, TEXT("SM_Watermill_CaseThatch"), FVector::UpVector, StrawColor, StrawFinish);
	AddBody(5, TEXT("SM_Watermill_CaseRope"), FVector::UpVector, RopeColor, StrawFinish);
	AddBody(5, TEXT("SM_Watermill_CaseBushes"), -FVector::UpVector, BushColor, LeafFinish);
	AddBody(5, TEXT("SM_Watermill_CaseBlooms"), -FVector::UpVector, BloomColor, LeafFinish);
	for (const EPuzzleDir Dir : AllPuzzleDirs)
	{
		const FVector Out(PuzzleDirToVector(Dir));
		if (FMath::Abs(FVector::DotProduct(Out, Up)) < 0.5)
		{
			AddPiece(1, TEXT("SM_Watermill_CaseFrame"), FTransform(FPuzzleOrientation::Align(FVector::UpVector, Out), Out * FaceDistance), Out, TimberColor, WoodFinish);
		}
	}

	Wheel = AddPivot(FVector(0, ChannelY, WheelHeight));
	AddPart(4, TEXT("SM_Watermill_CaseWheel"), Wheel, OakColor, WoodFinish);
	AddPart(4, TEXT("SM_Watermill_CaseAxle"), Wheel, IronColor, IronFinish);
	Waters.Add(AddBody(5, TEXT("SM_Watermill_CaseStream"), FVector::ZeroVector, FLinearColor::White, {}));
	Waters.Add(AddPart(5, TEXT("SM_Watermill_CaseFall"), AddPivot(FVector(2, ChannelY, ChuteHeight + 2.6)), FLinearColor::White, {}));
	MakeWater(Waters[0], 5.5f);
	MakeWater(Waters[1], 1.7f);
	Foam = AddPivot(FVector(15, ChannelY, -42));
	AddPart(5, TEXT("SM_Watermill_CaseFoam"), Foam, FoamColor, FoamFinish)->SetCastShadow(false);
	SetSize(Foam, 0);
}

void UWatermillCaseComponent::Animate(double DeltaSeconds, double Beat, double Open)
{
	SetFlow(Waters[0], Grow(Open, 0, 0.35));
	SetFlow(Waters[1], Grow(Open, 0.25, 0.2));
	// 쏟아지는 물의 무게로 서서히 돌기 시작한다. 받는 쪽이 앞(+X)이라 앞이 내려간다.
	const double Push = Grow(Open, 0.4, 0.6);
	WheelDegrees = FMath::Fmod(WheelDegrees + WheelSpeed * Push * DeltaSeconds * 100.0 / 60.0, 360.0);
	Wheel->SetRelativeRotation(FQuat(FVector::YAxisVector, FMath::DegreesToRadians(WheelDegrees)));
	Foam->SetRelativeScale3D(FVector(1, 1, 1.0 + 0.35 * FMath::Sin(Beat * 9.0)) * FMath::Max(Push, 0.001));
}
