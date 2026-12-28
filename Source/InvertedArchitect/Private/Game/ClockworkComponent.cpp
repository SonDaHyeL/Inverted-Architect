#include "Game/ClockworkComponent.h"

#include "Components/StaticMeshComponent.h"
#include "Game/PuzzleVisuals.h"

namespace
{
	enum class EClockMechanism : uint8
	{
		Escapement,	// 째깍이는 톱니와 닻
		MusicBox,	// 핀이 차례로 튀는 오르골
		Balance,	// 왔다 갔다 하는 태엽 바퀴
		GearTrain,	// 맞물려 도는 톱니들
		Pendulum,	// 시계추
		Dial		// 시계판과 바늘
	};

	/** EClockMechanism 순서. */
	const FCubeMechanismInfo Infos[] = {
		{TEXT("Ball"), TEXT("SM_Part_Barrel"), TEXT("Tick")},
		{TEXT("Roller"), TEXT("SM_Part_Drum"), TEXT("MusicBox")},
		{TEXT("Pin"), TEXT("SM_Crystal"), TEXT("Balance")},
		{TEXT("Gear"), TEXT("SM_Gear"), TEXT("Gears")},
		{TEXT("Weight"), TEXT("SM_Part_Bob"), TEXT("Pendulum")},
		{TEXT("Core"), TEXT("SM_Part_Jewel"), TEXT("Melody")}
	};
	const TCHAR* const PieceNames[] = {TEXT("Escape"), TEXT("Anchor"), TEXT("Comb"), TEXT("Balance"), TEXT("Spring"), TEXT("GearBig"), TEXT("GearSmall"),
		TEXT("Pendulum"), TEXT("Scale"), TEXT("Dial"), TEXT("HandLong"), TEXT("HandShort")};
	constexpr double BeatSeconds = 60.0 / 96.0;	// Tools/make_clock_music.js의 BPM

	constexpr double PinRadius = 20.0;
	constexpr double HandLift = 3.5;		// 외장 시계판의 두께
	constexpr double FinaleTurns = 3.0;		// 완성할 때 긴바늘이 도는 바퀴 수
	constexpr double StartMinutes = 7.0;	// 시계판이 깨어날 때 긴바늘 자리
	const FLinearColor HandInk(0.012f, 0.009f, 0.008f);
}

UClockworkComponent::UClockworkComponent()
{
	LoadAssets(TEXT("Clock"), Infos, PieceNames, BeatSeconds);
}

void UClockworkComponent::BuildMechanism(int32 Index, FMechanism& Mechanism)
{
	switch (static_cast<EClockMechanism>(Index))
	{
	case EClockMechanism::Escapement:
		AddPiece(Mechanism, TEXT("Escape"), FVector::ZeroVector, Metal, true);
		AddPiece(Mechanism, TEXT("Anchor"), FVector(0, -26, 0.3), Ivory, true);
		break;
	case EClockMechanism::MusicBox:
		AddPiece(Mechanism, TEXT("Comb"), FVector::ZeroVector, DarkMetal, false);
		for (int32 Pin = 0; Pin < 8; ++Pin)
		{
			AddPiece(Mechanism, TEXT("Ball"), FVector::ZeroVector, Ivory, true);
		}
		break;
	case EClockMechanism::Balance:
		AddPiece(Mechanism, TEXT("Balance"), FVector::ZeroVector, Metal, true);
		AddPiece(Mechanism, TEXT("Spring"), FVector(0, 0, 0.4), Ivory, true);
		break;
	case EClockMechanism::GearTrain:
		AddPiece(Mechanism, TEXT("GearBig"), FVector::ZeroVector, Metal, true);
		for (int32 Corner = 0; Corner < 4; ++Corner)
		{
			AddPiece(Mechanism, TEXT("GearSmall"), FVector(Corner & 1 ? 19.2 : -19.2, Corner & 2 ? 19.2 : -19.2, 0), Ivory * 0.6f, true);
		}
		break;
	case EClockMechanism::Pendulum:
		AddPiece(Mechanism, TEXT("Scale"), FVector(0, -25, 0), DarkMetal * 2.f, false);
		AddPiece(Mechanism, TEXT("Pendulum"), FVector(0, -25, 0), Metal, true);
		break;
	case EClockMechanism::Dial:
		AddPiece(Mechanism, TEXT("Dial"), FVector::ZeroVector, Ivory, false);
		AddPiece(Mechanism, TEXT("HandShort"), FVector(0, 0, 1.2), Metal, true);
		AddPiece(Mechanism, TEXT("HandLong"), FVector(0, 0, 1.9), Metal, true);
		break;
	}
}

double UClockworkComponent::GetSpinDegrees(int32 Index, double Beat) const
{
	switch (static_cast<EClockMechanism>(Index))
	{
	case EClockMechanism::Escapement: return StepOnBeat(Beat) * 24.0;
	case EClockMechanism::MusicBox: return Beat * 45.0;
	case EClockMechanism::Balance: return 70.0 * FMath::Sin(Beat * UE_DOUBLE_PI);
	case EClockMechanism::GearTrain: return Beat * 15.0;
	default: return 0;
	}
}

void UClockworkComponent::Animate(int32 Index, FMechanism& Mechanism, double Beat)
{
	const TArray<UStaticMeshComponent*>& Movers = Mechanism.Movers;
	const auto Turn = [&Movers](int32 Mover, double Degrees) { Movers[Mover]->SetRelativeRotation(FRotator(0, Degrees, 0)); };
	switch (static_cast<EClockMechanism>(Index))
	{
	case EClockMechanism::Escapement:
		Turn(0, GetSpinDegrees(Index, Beat));	// 톱니 15개라 한 박에 한 칸이다.
		// 닻은 박자마다 반대쪽으로 넘어간다.
		Turn(1, 7.0 * (FMath::Frac(Beat * 0.5) < 0.5 ? 1.0 : -1.0) * (1.0 - 2.0 * FMath::Exp(-FMath::Frac(Beat) * 14.0)));
		break;

	case EClockMechanism::MusicBox:
		for (int32 Pin = 0; Pin < Movers.Num(); ++Pin)
		{
			// 반주의 여덟 음에 맞춰 차례로 튀어 오른다.
			const double Age = FMath::Frac((Beat * 2.0 - Pin) / 8.0) * 4.0 * GetBeatSeconds();
			const double Pop = FMath::Exp(-Age * 7.0);
			const double Angle = UE_DOUBLE_TWO_PI * Pin / Movers.Num();
			Movers[Pin]->SetRelativeLocation(FVector(PinRadius * FMath::Cos(Angle), PinRadius * FMath::Sin(Angle), 0.7));
			Movers[Pin]->SetRelativeScale3D(FVector(0.055 + 0.035 * Pop, 0.055 + 0.035 * Pop, 0.02));
			PuzzleVisuals::SetColor(Movers[Pin], FMath::Lerp(Ivory * 0.5f, GoldColor * 12.f, static_cast<float>(Pop)));
		}
		break;

	case EClockMechanism::Balance:
		Turn(0, GetSpinDegrees(Index, Beat));
		Turn(1, GetSpinDegrees(Index, Beat) * 0.5);
		break;

	case EClockMechanism::GearTrain:
		Turn(0, GetSpinDegrees(Index, Beat));
		for (int32 Small = 1; Small < Movers.Num(); ++Small)
		{
			// 가운데 톱니의 골에 이가 하나씩 들어가게 맞춘다.
			const double Mesh = (Small == 1 || Small == 4 ? 0.25 : 0.75) * 360.0 / 14.0;
			Turn(Small, Mesh - GetSpinDegrees(Index, Beat) * 24.0 / 14.0);
		}
		break;

	case EClockMechanism::Pendulum:
		Turn(0, 20.0 * FMath::Cos(Beat * UE_DOUBLE_HALF_PI));	// 두 박에 한 번 끝에서 끝으로 간다.
		break;

	case EClockMechanism::Dial:
	{
		// 한 박에 1분씩 간다. 완성할 때는 지금 자리에서 여러 바퀴를 감아 12시를 가리키고, 거기서부터 다시 간다.
		const double Minutes = StartMinutes + StepOnBeat(Wind < 1.f ? Beat : WoundBeat);
		const double Since = Wind < 1.f ? 0 : StepOnBeat(Beat) - StepOnBeat(WoundBeat);
		const double Hours = 10.0 + Minutes / 60.0;
		const double Alpha = FMath::InterpEaseInOut(0.0, 1.0, static_cast<double>(Wind), 2.0);
		const double LongGoal = (FMath::CeilToDouble(Minutes / 60.0) + FinaleTurns) * 60.0;
		Turn(1, (FMath::Lerp(Minutes, LongGoal, Alpha) + Since) * 6.0);
		Turn(0, FMath::Lerp(Hours, FMath::CeilToDouble(Hours / 12.0) * 12.0, Alpha) * 30.0 + Since * 0.5);
		// 외장의 시계판은 네 번째로 붙는다. 바늘은 그 위로 올라와 검게 바뀐다.
		const double Covered = FMath::Clamp(CaseSteps - 3.0, 0.0, 1.0);
		for (int32 Hand = 0; Hand < Movers.Num(); ++Hand)
		{
			Movers[Hand]->SetRelativeLocation(FVector(0, 0, 1.2 + 0.7 * Hand + HandLift * Covered));
			PuzzleVisuals::SetColor(Movers[Hand], FMath::Lerp(Metal, HandInk, static_cast<float>(Covered)));
		}
		break;
	}
	}
}
