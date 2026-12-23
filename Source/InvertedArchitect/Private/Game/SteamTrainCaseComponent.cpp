#include "Game/SteamTrainCaseComponent.h"

#include "Components/StaticMeshComponent.h"
#include "Puzzle/PuzzleOrientation.h"

namespace
{
	// 아래 자리와 크기는 Tools/make_train_meshes.js와 같다.
	constexpr double WheelRadius = 10.4;
	constexpr double SmallWheelRadius = 7.0;
	constexpr double RailTop = -43.5;
	constexpr double WheelSide = 37.4;
	constexpr double PinRadius = 5.4;
	constexpr double WheelGap = 24.0;
	constexpr double TieGap = 13.0;
	constexpr double TieBack = -52.0;
	constexpr int32 NumTies = 12;
	const FVector Chimney(61.0, 0, 62.0);

	constexpr double BeatsPerTurn = 4.0;	// 박자마다 칙칙거리므로 네 번에 한 바퀴이다.
	constexpr int32 NumPuffs = 6;
	constexpr double PuffBeats = 3.0;		// 김 한 덩이가 사라지기까지

	const FLinearColor NavyPaint(0.006f, 0.02f, 0.06f);
	const FLinearColor RedPaint(0.3f, 0.017f, 0.01f);
	const FLinearColor BlackIron(0.012f, 0.012f, 0.014f);
	const FLinearColor BrassColor(0.85f, 0.5f, 0.15f);
	const FLinearColor SteelColor(0.45f, 0.45f, 0.47f);
	const FLinearColor PlinthColor(0.09f, 0.035f, 0.014f);
	const FLinearColor TieColor(0.045f, 0.022f, 0.012f);
	const FLinearColor SteamColor(0.8f, 0.8f, 0.82f);
	const FPuzzleFinish PaintFinish{0.f, 0.2f, 0.f};
	const FPuzzleFinish IronFinish{0.6f, 0.32f, 0.f};
	const FPuzzleFinish BrassFinish{0.95f, 0.24f, 0.03f};
	const FPuzzleFinish SteelFinish{1.f, 0.3f, 0.f};
	const FPuzzleFinish WoodFinish{0.f, 0.6f, 0.f};
	const FPuzzleFinish SteamFinish{0.f, 1.f, 0.12f};
}

USteamTrainCaseComponent::USteamTrainCaseComponent()
{
	const TCHAR* const Names[] = {TEXT("SM_Train_CasePlinth"), TEXT("SM_Train_CaseRails"), TEXT("SM_Train_CaseTie"), TEXT("SM_Train_CaseChassis"), TEXT("SM_Case_Side"), TEXT("SM_Case_Window"),
		TEXT("SM_Train_CaseWheel"), TEXT("SM_Train_CaseWheelSmall"), TEXT("SM_Train_CaseRod"), TEXT("SM_Train_CaseBoiler"), TEXT("SM_Train_CaseBands"), TEXT("SM_Train_CaseStack"),
		TEXT("SM_Train_CaseRoof"), TEXT("SM_Train_CaseRoofTrim"), TEXT("SM_Train_CasePilot"), TEXT("SM_Ball")};
	LoadMeshes(Names);
}

USceneComponent* USteamTrainCaseComponent::AddPivot(const FVector& Location)
{
	USceneComponent* Pivot = NewObject<USceneComponent>(GetOwner());
	Pivot->SetupAttachment(this);
	Pivot->SetRelativeLocationAndRotation(GetStanding().RotateVector(Location), GetStanding());
	Pivot->RegisterComponent();
	return Pivot;
}

void USteamTrainCaseComponent::Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance)
{
	const FVector Up(PuzzleDirToVector(Faces[TEXT("Gauge")]));	// 바퀴와 호루라기가 양옆의 창으로 보인다.
	const FVector Front(PuzzleDirToVector(Faces[TEXT("Lamp")]));
	SetStanding(Front, Up);

	const FTransform Body(GetStanding());
	AddPiece(0, TEXT("SM_Train_CasePlinth"), Body, -Up, PlinthColor, PaintFinish, true);
	AddPiece(0, TEXT("SM_Train_CaseRails"), Body, -Up, SteelColor, SteelFinish);
	for (int32 Tie = 0; Tie < NumTies; ++Tie)
	{
		Ties.Add(AddPivot(FVector::ZeroVector));
		AddPiece(0, TEXT("SM_Train_CaseTie"), FTransform::Identity, -FVector::UpVector, TieColor, WoodFinish, true, Ties.Last());
	}

	AddPiece(1, TEXT("SM_Train_CaseChassis"), Body, -Up, RedPaint, PaintFinish);
	for (const EPuzzleDir Dir : AllPuzzleDirs)
	{
		const FVector Out(PuzzleDirToVector(Dir));
		if (FMath::Abs(FVector::DotProduct(Out, Up)) < 0.5)
		{
			const FTransform Panel(FPuzzleOrientation::Align(FVector::UpVector, Out), Out * FaceDistance);
			AddPiece(1, TEXT("SM_Case_Side"), Panel, Out, NavyPaint, PaintFinish, true);
			if (FVector::DotProduct(Out, Front) < 0.5)	// 앞면은 보일러가 덮는다.
			{
				AddPiece(1, TEXT("SM_Case_Window"), Panel, Out, BrassColor, BrassFinish);
			}
		}
	}

	for (const double Side : {1.0, -1.0})
	{
		// 모델의 바깥은 -Y이다.
		const FTransform Outward(FRotator(0, Side > 0 ? 180 : 0, 0));
		const auto AddWheel = [&](double X, double Radius, const TCHAR* Mesh)
		{
			Wheels.Add({AddPivot(FVector(X, Side * WheelSide, RailTop + Radius)), Radius, Side});
			AddPiece(2, Mesh, Outward, FVector(0, Side, 0), RedPaint, PaintFinish, false, Wheels.Last().Pivot);
		};
		for (const double X : {-WheelGap, 0.0, WheelGap})
		{
			AddWheel(X, WheelRadius, TEXT("SM_Train_CaseWheel"));
		}
		AddWheel(46.0, SmallWheelRadius, TEXT("SM_Train_CaseWheelSmall"));
		AddWheel(64.0, SmallWheelRadius, TEXT("SM_Train_CaseWheelSmall"));
		Rods.Add(AddPivot(FVector::ZeroVector));
		AddPiece(2, TEXT("SM_Train_CaseRod"), Outward, FVector(0, Side, 0), SteelColor, SteelFinish, false, Rods.Last());
	}

	AddPiece(3, TEXT("SM_Train_CaseBoiler"), Body, Front, BlackIron, IronFinish);
	AddPiece(4, TEXT("SM_Train_CaseRoof"), Body, Up, BlackIron, PaintFinish);
	AddPiece(4, TEXT("SM_Train_CaseStack"), Body, Up, BlackIron, IronFinish);
	AddPiece(5, TEXT("SM_Train_CaseBands"), Body, Front, BrassColor, BrassFinish);
	AddPiece(5, TEXT("SM_Train_CaseRoofTrim"), Body, Up, BrassColor, BrassFinish);
	AddPiece(5, TEXT("SM_Train_CasePilot"), Body, Front, RedPaint, PaintFinish);

	for (int32 Puff = 0; Puff < NumPuffs; ++Puff)
	{
		Puffs.Add(AddProp(TEXT("SM_Ball"), SteamColor, SteamFinish));
		Puffs.Last()->SetCastShadow(false);
		Puffs.Last()->SetVisibility(false);
	}
	PlaceRunningGear();
}

FVector USteamTrainCaseComponent::GetMechanismUp(const FVector& Out) const
{
	return GetStanding().GetAxisZ();
}

void USteamTrainCaseComponent::PlaceRunningGear()
{
	const FQuat& Standing = GetStanding();
	for (const FWheel& Wheel : Wheels)
	{
		Wheel.Pivot->SetRelativeRotation(Standing * FQuat(FVector::YAxisVector, Distance / Wheel.Radius));
	}
	// 모델의 핀은 바퀴의 위쪽에 있다.
	const double Turn = Distance / WheelRadius;
	for (int32 Side = 0; Side < Rods.Num(); ++Side)
	{
		const FVector Pin(PinRadius * FMath::Sin(Turn), Side ? -WheelSide : WheelSide, RailTop + WheelRadius + PinRadius * FMath::Cos(Turn));
		Rods[Side]->SetRelativeLocation(Standing.RotateVector(Pin));
	}
	for (int32 Tie = 0; Tie < Ties.Num(); ++Tie)
	{
		// 침목은 뒤로 흘러가 받침 끝에서 사라지고 앞에서 다시 나온다.
		const double X = TieBack + FMath::Fmod(Tie * TieGap - Distance, NumTies * TieGap) + (Tie * TieGap < Distance ? NumTies * TieGap : 0.0);
		Ties[Tie]->SetRelativeLocation(Standing.RotateVector(FVector(X, 0, 0)));
	}
}

void USteamTrainCaseComponent::Animate(double DeltaSeconds, double Beat, double Open)
{
	const bool bRunning = Open > 0;
	if (bRunning)
	{
		// 음악의 박자와 같은 빠르기까지 천천히 속도를 올린다.
		const double Beats = LastBeat < Beat ? Beat - LastBeat : 0;
		Distance += Beats / BeatsPerTurn * UE_DOUBLE_TWO_PI * WheelRadius * FMath::Square(Open);
		PlaceRunningGear();
	}
	LastBeat = Beat;
	for (int32 Puff = 0; Puff < Puffs.Num(); ++Puff)
	{
		// 박자마다 한 덩이씩, 떠오르며 부풀고 뒤로 밀리다가 사라진다.
		const double Life = FMath::Frac((Beat - Puff * PuffBeats / NumPuffs) / PuffBeats);
		const FVector Drift(-46.0 * Life * Life, 5.0 * FMath::Sin(Puff * 2.4) * Life, 34.0 * Life);
		const double Size = Open * 0.21 * FMath::Sin(FMath::Pow(Life, 0.6) * UE_DOUBLE_PI) * (Puff % 2 ? 0.75 : 1.0);
		Puffs[Puff]->SetVisibility(bRunning);
		Puffs[Puff]->SetRelativeLocation(GetStanding().RotateVector(Chimney + Drift));
		Puffs[Puff]->SetRelativeScale3D(FVector(FMath::Max(Size, 0.001)));
	}
}
