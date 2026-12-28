#include "Game/WatermillCaseComponent.h"

#include "Components/StaticMeshComponent.h"

namespace
{
	// Tools/make_watermill_meshes.js의 물길 자리. 가져올 때 모델의 Y가 뒤집힌다.
	constexpr double ChannelY = -54.0;
	constexpr double WheelHeight = -7.0;
	constexpr double WheelSpeed = 20.0;	// 한 박에 도는 각도
	constexpr double PinwheelSpeed = 45.0;
	const FVector ChuteEnd(5, ChannelY, 28);
	const FVector Splash(37, ChannelY, -31);
	const FVector PinwheelPlace(57, 0, 84.4);

	const FLinearColor SoilColor(0.1f, 0.05f, 0.025f);
	const FLinearColor TurfColor(0.14f, 0.29f, 0.035f);
	const FLinearColor StoneColor(0.34f, 0.34f, 0.31f);
	const FLinearColor PoolColor(0.02f, 0.22f, 0.25f);
	const FLinearColor BrassColor(0.85f, 0.5f, 0.15f);
	const FLinearColor TimberColor(0.19f, 0.085f, 0.03f);
	const FLinearColor OakColor(0.32f, 0.15f, 0.05f);
	const FLinearColor PlasterColor(0.7f, 0.6f, 0.44f);
	const FLinearColor StrawColor(0.74f, 0.47f, 0.12f);
	const FLinearColor DarkStrawColor(0.6f, 0.35f, 0.08f);
	const FLinearColor WheatColor(0.85f, 0.52f, 0.1f);
	const FLinearColor RopeColor(0.36f, 0.21f, 0.07f);
	const FLinearColor IronColor(0.09f, 0.085f, 0.08f);
	const FLinearColor BushColor(0.09f, 0.26f, 0.035f);
	const FLinearColor FoamColor(0.75f, 0.85f, 0.87f);
	const FPuzzleFinish StoneFinish{0.f, 0.85f, 0.02f};
	const FPuzzleFinish WoodFinish{0.f, 0.6f, 0.03f};
	const FPuzzleFinish StrawFinish{0.f, 0.8f, 0.03f};
	const FPuzzleFinish PoolFinish{0.f, 0.08f, 0.12f};
	const FPuzzleFinish BrassFinish{0.95f, 0.24f, 0.03f};
	const FPuzzleFinish IronFinish{0.8f, 0.4f, 0.03f};
	const FPuzzleFinish LeafFinish{0.f, 0.65f, 0.03f};
	const FPuzzleFinish FoamFinish{0.f, 0.5f, 0.25f};
}

UWatermillCaseComponent::UWatermillCaseComponent()
{
	const TCHAR* const Names[] = {TEXT("SM_Watermill_CaseGround"), TEXT("SM_Watermill_CaseTurf"), TEXT("SM_Watermill_CaseStones"), TEXT("SM_Watermill_CaseFrame"), TEXT("SM_Watermill_CaseGable"), TEXT("SM_Watermill_CaseBeams"),
		TEXT("SM_Watermill_CaseThatch"), TEXT("SM_Watermill_CaseThatchDark"), TEXT("SM_Watermill_CaseRidge"), TEXT("SM_Watermill_CaseRope"), TEXT("SM_Watermill_CasePinwheel"), TEXT("SM_Watermill_CaseWheel"), TEXT("SM_Watermill_CaseAxle"),
		TEXT("SM_Watermill_CaseChute"), TEXT("SM_Watermill_CasePool"), TEXT("SM_Watermill_CaseStream"), TEXT("SM_Watermill_CaseFall"), TEXT("SM_Watermill_CaseFoam"), TEXT("SM_Watermill_CaseBushes"), TEXT("SM_Watermill_CaseWheat")};
	LoadMeshes(Names);
}

void UWatermillCaseComponent::Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance)
{
	SetStanding(FVector(PuzzleDirToVector(Faces[TEXT("Wheel")])), FVector(PuzzleDirToVector(Faces[TEXT("Pinwheel")])));

	AddBody(0, TEXT("SM_Watermill_CaseGround"), -FVector::UpVector, SoilColor, StoneFinish);
	AddBody(0, TEXT("SM_Watermill_CaseTurf"), -FVector::UpVector, TurfColor, LeafFinish);
	AddBody(1, TEXT("SM_Watermill_CaseStones"), -FVector::UpVector, StoneColor, StoneFinish);
	AddBody(1, TEXT("SM_Watermill_CaseFrame"), FVector::UpVector, TimberColor, WoodFinish);
	AddBody(2, TEXT("SM_Watermill_CaseGable"), FVector::UpVector, PlasterColor, StoneFinish);
	AddBody(2, TEXT("SM_Watermill_CaseBeams"), FVector::UpVector, TimberColor, WoodFinish);
	AddBody(3, TEXT("SM_Watermill_CaseChute"), -FVector::XAxisVector, OakColor, WoodFinish);
	AddBody(3, TEXT("SM_Watermill_CasePool"), -FVector::UpVector * 0.1, PoolColor, PoolFinish);
	AddBody(4, TEXT("SM_Watermill_CaseThatch"), FVector::UpVector, StrawColor, StrawFinish);
	AddBody(4, TEXT("SM_Watermill_CaseThatchDark"), FVector::UpVector, DarkStrawColor, StrawFinish);
	AddBody(4, TEXT("SM_Watermill_CaseRidge"), FVector::UpVector, TimberColor, WoodFinish);
	AddBody(4, TEXT("SM_Watermill_CaseRope"), FVector::UpVector, RopeColor, StrawFinish);
	AddBody(5, TEXT("SM_Watermill_CaseBushes"), -FVector::UpVector, BushColor, LeafFinish);
	AddBody(5, TEXT("SM_Watermill_CaseWheat"), -FVector::UpVector, WheatColor, StrawFinish);

	Wheel = AddPivot(FVector(0, ChannelY, WheelHeight));
	AddPart(3, TEXT("SM_Watermill_CaseWheel"), Wheel, OakColor, WoodFinish);
	AddPart(3, TEXT("SM_Watermill_CaseAxle"), Wheel, IronColor, IronFinish);
	Pinwheel = AddPivot(PinwheelPlace);
	AddPart(5, TEXT("SM_Watermill_CasePinwheel"), Pinwheel, BrassColor, BrassFinish);
	Waters.Add(AddBody(5, TEXT("SM_Watermill_CaseStream"), FVector::ZeroVector, FLinearColor::White, {}));
	Waters.Add(AddPart(5, TEXT("SM_Watermill_CaseFall"), AddPivot(ChuteEnd), FLinearColor::White, {}));
	MakeWater(Waters[0], 3.f);
	MakeWater(Waters[1], 4.2f);
	Foam = AddPivot(Splash);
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
	Pinwheel->SetRelativeRotation(FQuat(FVector::XAxisVector, FMath::DegreesToRadians(PinwheelSpeed * Beat)));
	Foam->SetRelativeScale3D(FVector(1, 1, 1.0 + 0.35 * FMath::Sin(Beat * 9.0)) * FMath::Max(Push, 0.001));
}
