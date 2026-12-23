#include "Game/ClockworkBirdComponent.h"

#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"

namespace
{
	enum class EBirdMechanism : uint8
	{
		Pipes,		// 둘러선 피리
		Bellows,	// 숨 쉬는 풀무
		Knocks,		// 나무를 쪼는 딱따구리
		Cuckoo,		// 마주 앉은 뻐꾸기 두 마리
		Leaves,		// 떨리는 잎사귀
		Bird		// 둥지와 새
	};

	/** EBirdMechanism 순서. */
	const FCubeMechanismInfo Infos[] = {
		{TEXT("Reed"), TEXT("SM_Bird_PartReed"), TEXT("Pipes")},
		{TEXT("Valve"), TEXT("SM_Bird_PartValve"), TEXT("Bellows")},
		{TEXT("Acorn"), TEXT("SM_Bird_PartAcorn"), TEXT("Knocks")},
		{TEXT("Berry"), TEXT("SM_Bird_PartBerry"), TEXT("Cuckoo")},
		{TEXT("Blossom"), TEXT("SM_Bird_PartBlossom"), TEXT("Chirps")},
		{TEXT("Egg"), TEXT("SM_Bird_PartEgg"), TEXT("Song")}
	};
	const TCHAR* const PieceNames[] = {TEXT("Pipe"), TEXT("PipeRing"), TEXT("Pleat"), TEXT("BellowRing"), TEXT("Cam"), TEXT("Hammer"), TEXT("Branch"), TEXT("Cuckoo"),
		TEXT("Leaf"), TEXT("LeafRing"), TEXT("Nest"), TEXT("BirdBody"), TEXT("BirdBreast"), TEXT("BirdHead"), TEXT("BirdBeak"), TEXT("BirdJaw"), TEXT("BirdEyes"),
		TEXT("BirdLegs"), TEXT("BirdWing"), TEXT("BirdCovert"), TEXT("BirdTail")};
	constexpr double BeatSeconds = 60.0 / 108.0;	// Tools/make_bird_music.js의 BPM

	constexpr int32 NumPipes = 8;
	constexpr int32 NumPleats = 3;
	constexpr int32 NumHammers = 4;
	constexpr int32 NumLeaves = 9;
	/** 두 마디 안에서 나무를 쪼는 박자. Tools/make_bird_music.js의 KNOCKS와 같다. */
	constexpr double Knocks[] = {0, 1.5, 2, 3, 3.25, 3.5, 4, 5.5, 6, 6.5, 7, 7.25, 7.5, 7.75};

	constexpr double NestLift = 7.0;		// 새장 바닥까지 둥지가 올라가는 높이
	constexpr double NestThickness = 1.4;
	constexpr double ChickSize = 0.55;		// 새장이 닫혀 있을 때의 크기
	constexpr double GrownSize = 1.15;
	constexpr double StepOut = 6.0;			// 문이 열리면 앞으로 나오는 거리
	constexpr float StageLightIntensity = 12.f;

	/** AnimateBird에서 쓰는 조각의 순서. */
	enum EBirdPiece { Nest, Body, Breast, Legs, Tail, Head, Beak, Jaw, Eyes, WingRight, CovertRight, WingLeft, CovertLeft };

	// 새의 앞은 +Y이다. 발끝에서 잰 자리.
	const FVector Neck(0, 4.0, 21.0);
	const FVector TailRoot(0, -8.0, 8.8);
	const FVector Shoulder(4.6, 2.4, 17.6);

	const FLinearColor LeafColor(0.07f, 0.2f, 0.05f);
	const FLinearColor TwigColor(0.4f, 0.2f, 0.07f);
	const FLinearColor BackColor(0.008f, 0.16f, 0.24f);
	const FLinearColor WingColor(0.006f, 0.09f, 0.2f);
	const FLinearColor CovertColor(0.02f, 0.27f, 0.3f);
	const FLinearColor BreastColor(0.62f, 0.17f, 0.025f);
	const FLinearColor EyeColor(0.004f, 0.004f, 0.005f);
	const FPuzzleFinish EnamelFinish{0.2f, 0.28f, 0.04f};
	const FPuzzleFinish EyeFinish{0.f, 0.08f, 0.f};

	/** 때린 뒤 Seconds가 지났을 때 남은 울림. */
	double Ring(double Seconds, double Decay)
	{
		return Seconds < 0 ? 0 : FMath::Exp(-Seconds * Decay);
	}

	/** Length박마다 되풀이되는 At박째 이후로 흐른 박자 수. */
	double Since(double Beat, double At, double Length)
	{
		return FMath::Frac((Beat - At) / Length) * Length;
	}
}

UClockworkBirdComponent::UClockworkBirdComponent()
{
	LoadAssets(TEXT("Bird"), Infos, PieceNames, BeatSeconds);
}

void UClockworkBirdComponent::BuildMechanism(int32 Index, FMechanism& Mechanism)
{
	const auto Around = [](double Radius, double Degrees) { return FRotator(0, Degrees, 0).RotateVector(FVector(Radius, 0, 0)); };
	switch (static_cast<EBirdMechanism>(Index))
	{
	case EBirdMechanism::Pipes:
		AddPiece(Mechanism, TEXT("PipeRing"), FVector::ZeroVector, DarkMetal * 2.f, false);
		for (int32 Pipe = 0; Pipe < NumPipes; ++Pipe)
		{
			UStaticMeshComponent* Made = AddPiece(Mechanism, TEXT("Pipe"), FVector::ZeroVector, Metal, true);
			Made->SetRelativeRotation(FRotator(0, 360.0 * Pipe / NumPipes - 90.0, 0));
			Made->SetRelativeScale3D(FVector(1.02 - 0.05 * Pipe, 1, 1));
		}
		break;
	case EBirdMechanism::Bellows:
		AddPiece(Mechanism, TEXT("BellowRing"), FVector::ZeroVector, Metal, false);
		for (int32 Pleat = 0; Pleat < NumPleats; ++Pleat)
		{
			AddPiece(Mechanism, TEXT("Pleat"), FVector::ZeroVector, FLinearColor(0.3f, 0.07f, 0.03f), true, FPuzzleFinish{0.f, 0.6f, 0.05f});
		}
		break;
	case EBirdMechanism::Knocks:
		AddPiece(Mechanism, TEXT("Cam"), FVector::ZeroVector, Metal, true);
		for (int32 Hammer = 0; Hammer < NumHammers; ++Hammer)
		{
			AddPiece(Mechanism, TEXT("Hammer"), Around(26.0, 45.0 + 90.0 * Hammer), Ivory, true);
		}
		break;
	case EBirdMechanism::Cuckoo:
		AddPiece(Mechanism, TEXT("Branch"), FVector::ZeroVector, TwigColor, false);
		AddPiece(Mechanism, TEXT("Cuckoo"), FVector::ZeroVector, Metal, true);
		AddPiece(Mechanism, TEXT("Cuckoo"), FVector::ZeroVector, Metal, true);
		break;
	case EBirdMechanism::Leaves:
		AddPiece(Mechanism, TEXT("LeafRing"), FVector::ZeroVector, Metal, false);
		for (int32 Leaf = 0; Leaf < NumLeaves; ++Leaf)
		{
			AddPiece(Mechanism, TEXT("Leaf"), Around(12.6, 360.0 * Leaf / NumLeaves), LeafColor, true, EnamelFinish);
		}
		break;
	case EBirdMechanism::Bird:
	{
		AddPiece(Mechanism, TEXT("Nest"), FVector::ZeroVector, TwigColor, true);
		const auto AddBird = [this, &Mechanism](const TCHAR* Piece, const FLinearColor& Color, const FPuzzleFinish& Finish)
		{
			AddPiece(Mechanism, Piece, FVector::ZeroVector, Color, true, Finish)->SetCastShadow(true);
		};
		// EBirdPiece 순서.
		AddBird(TEXT("BirdBody"), BackColor, EnamelFinish);
		AddBird(TEXT("BirdBreast"), BreastColor, EnamelFinish);
		AddBird(TEXT("BirdLegs"), Metal, MetalFinish);
		AddBird(TEXT("BirdTail"), WingColor, EnamelFinish);
		AddBird(TEXT("BirdHead"), BackColor, EnamelFinish);
		AddBird(TEXT("BirdBeak"), GoldColor * 0.8f, MetalFinish);
		AddBird(TEXT("BirdJaw"), GoldColor * 0.8f, MetalFinish);
		AddBird(TEXT("BirdEyes"), EyeColor, EyeFinish);
		for (int32 Side = 0; Side < 2; ++Side)
		{
			AddBird(TEXT("BirdWing"), WingColor, EnamelFinish);
			AddBird(TEXT("BirdCovert"), CovertColor, EnamelFinish);
		}
		StageLight = NewObject<UPointLightComponent>(GetOwner());
		StageLight->SetMobility(EComponentMobility::Movable);
		StageLight->SetupAttachment(Mechanism.Root);
		StageLight->SetRelativeLocation(FVector(10, 34, 40));
		StageLight->SetAttenuationRadius(95);
		StageLight->SetCastShadows(false);
		StageLight->SetLightColor(FLinearColor(1.f, 0.8f, 0.55f));
		StageLight->SetIntensity(0);
		StageLight->RegisterComponent();
		break;
	}
	}
}

double UClockworkBirdComponent::GetSpinDegrees(int32 Index, double Beat) const
{
	switch (static_cast<EBirdMechanism>(Index))
	{
	case EBirdMechanism::Pipes: return Beat * 22.5;
	case EBirdMechanism::Knocks: return StepOnBeat(Beat) * 30.0;
	case EBirdMechanism::Leaves: return Beat * 30.0;
	default: return 0;
	}
}

void UClockworkBirdComponent::Animate(int32 Index, FMechanism& Mechanism, double Beat)
{
	const TArray<UStaticMeshComponent*>& Movers = Mechanism.Movers;
	switch (static_cast<EBirdMechanism>(Index))
	{
	case EBirdMechanism::Pipes:
		for (int32 Pipe = 0; Pipe < NumPipes; ++Pipe)
		{
			// 반박마다 하나씩 불고, 불 때 바깥으로 밀려난다.
			const double Loud = Ring(Since(Beat, Pipe * 0.5, NumPipes * 0.5) * GetBeatSeconds(), 5.0);
			Movers[Pipe]->SetRelativeLocation(Movers[Pipe]->GetRelativeRotation().RotateVector(FVector(12.0 + 1.6 * Loud, 0, 0)));
			SetColor(Movers[Pipe], FMath::Lerp(Metal, GoldColor * 7.f, static_cast<float>(Loud)));
		}
		break;

	case EBirdMechanism::Bellows:
		for (int32 Pleat = 0; Pleat < NumPleats; ++Pleat)
		{
			// 두 마디에 한 번 숨을 쉬고, 바깥 주름일수록 크게 움직인다.
			const double Breath = 0.5 - 0.5 * FMath::Cos(Beat * UE_DOUBLE_PI / 4.0 - Pleat * 0.35);
			const double Size = 0.72 + Pleat * (0.13 + 0.05 * Breath) + 0.06 * Breath;
			Movers[Pleat]->SetRelativeScale3D(FVector(Size, Size, 0.8 + 0.4 * (1.0 - Breath)));
		}
		break;

	case EBirdMechanism::Knocks:
		Movers[0]->SetRelativeRotation(FRotator(0, GetSpinDegrees(Index, Beat), 0));
		for (int32 Hammer = 0; Hammer < NumHammers; ++Hammer)
		{
			double Hit = 0;
			for (int32 Knock = 0; Knock < UE_ARRAY_COUNT(Knocks); ++Knock)
			{
				if (Knock % NumHammers == Hammer)
				{
					Hit = FMath::Max(Hit, Ring(Since(Beat, Knocks[Knock], 8.0) * GetBeatSeconds(), 9.0));
				}
			}
			Movers[Hammer + 1]->SetRelativeRotation(FRotator(0, 45.0 + 90.0 * Hammer - 28.0 * Hit, 0));
			SetColor(Movers[Hammer + 1], FMath::Lerp(Ivory, GoldColor * 5.f, static_cast<float>(Hit)));
		}
		break;

	case EBirdMechanism::Cuckoo:
		for (int32 Side = 0; Side < 2; ++Side)
		{
			// 두 마디마다 2박과 3박에 뻐꾹 운다. 왼쪽과 오른쪽이 번갈아 울며 고개를 숙인다.
			const double Turn = Side * 8.0;
			const double Loud = FMath::Max(Ring(Since(Beat, 2.0 + Turn, 16.0) * GetBeatSeconds(), 4.5), Ring(Since(Beat, 3.0 + Turn, 16.0) * GetBeatSeconds(), 3.5));
			const double Hop = FMath::Abs(FMath::Sin(Beat * UE_DOUBLE_PI)) * 0.5;
			const double Out = Side ? 1.0 : -1.0;	// 둘 다 가운데를 본다.
			Movers[Side]->SetRelativeLocation(FVector(Out * 19.5, 7.6 - Hop - 1.2 * Loud, 0));
			Movers[Side]->SetRelativeRotation(FRotator(0, -Out * 20.0 * Loud, 0));
			Movers[Side]->SetRelativeScale3D(FVector(-Out, 1, 1));
			SetColor(Movers[Side], FMath::Lerp(Metal, GoldColor * 6.f, static_cast<float>(Loud)));
		}
		break;

	case EBirdMechanism::Leaves:
		for (int32 Leaf = 0; Leaf < NumLeaves; ++Leaf)
		{
			// 엇박마다 바람이 지나가듯 차례로 떨린다.
			const double Age = Since(Beat, 0.5 + Leaf * 0.06, 1.0) * GetBeatSeconds();
			const double Shake = Ring(Age, 6.0);
			Movers[Leaf]->SetRelativeRotation(FRotator(0, 360.0 * Leaf / NumLeaves + 12.0 * Shake * FMath::Sin(Age * 40.0) + 6.0 * FMath::Sin(Beat * 0.8 + Leaf), 0));
			SetColor(Movers[Leaf], LeafColor * static_cast<float>(1.0 + 2.5 * Shake));
		}
		break;

	case EBirdMechanism::Bird:
		AnimateBird(Movers, Beat);
		break;
	}
}

void UClockworkBirdComponent::AnimateBird(const TArray<UStaticMeshComponent*>& Movers, double Beat) const
{
	// 둥지는 새장 바닥(네 번째)과 함께 올라가고, 새장이 붙는 동안 알에서 아기 새가 나온다.
	const double Lift = NestLift * FMath::Clamp(CaseSteps - 3.0, 0.0, 1.0);
	const double Hatch = FMath::SmoothStep(0.0, 1.0, FMath::Clamp(CaseSteps - 4.0, 0.0, 1.0));
	const double Grow = FMath::SmoothStep(0.0, 1.0, FMath::Clamp((Open - 0.25) / 0.45, 0.0, 1.0));
	const double Spread = FMath::SmoothStep(0.0, 1.0, FMath::Clamp((Open - 0.5) / 0.5, 0.0, 1.0));
	const double Size = Hatch * FMath::Lerp(ChickSize, GrownSize, Grow);

	Movers[Nest]->SetRelativeLocation(FVector(0, 0, Lift));
	for (int32 Piece = Body; Piece < Movers.Num(); ++Piece)
	{
		Movers[Piece]->SetVisibility(Hatch > 0);
	}
	StageLight->SetIntensity(StageLightIntensity * Open);
	if (Hatch <= 0)
	{
		return;
	}

	// 박자마다 가볍게 튀고, 두 마디마다 좌우로 몸을 돌린다.
	const double Bounce = FMath::Abs(FMath::Sin(Beat * UE_DOUBLE_PI));
	const FQuat Stance(FRotator(0, 24.0 * FMath::Sin(Beat * UE_DOUBLE_PI / 8.0), 0));
	const FVector Feet(0, StepOut * Grow, Lift + NestThickness + Size * 0.9 * Bounce);
	const auto Place = [&](int32 Piece, const FVector& Joint, const FQuat& Turn, const FVector& Scale = FVector::OneVector)
	{
		Movers[Piece]->SetRelativeTransform(FTransform(Stance * Turn, Feet + Stance.RotateVector(Joint) * Size, Scale * Size));
	};
	const auto Nod = [](double Degrees) { return FQuat(FVector::XAxisVector, FMath::DegreesToRadians(Degrees)); };

	Place(Body, FVector::ZeroVector, FQuat::Identity);
	Place(Breast, FVector::ZeroVector, FQuat::Identity);
	Place(Legs, FVector::ZeroVector, FQuat::Identity);
	Place(Tail, TailRoot, Nod(22.0 - 14.0 * Bounce));

	// 고개는 한 박에 한 번씩 톡톡 돌린다. 부리는 노래에 맞춰 여닫는다.
	const double Look = 16.0 * FMath::Sin(StepOnBeat(Beat) * 2.1);
	const FQuat Face = FQuat(FRotator(0, Look, 0)) * Nod(8.0 * Spread);
	const double Sing = 0.35 + 0.65 * Ring(FMath::Frac(Beat) * GetBeatSeconds(), 5.0);
	Place(Head, Neck, Face);
	Place(Beak, Neck, Face);
	Place(Eyes, Neck, Face);
	Place(Jaw, Neck, Face * Nod(-13.0 * Sing));

	// 접은 날개는 몸 옆에서 뒤를 향하고, 편 날개는 옆으로 뻗어 두 박에 한 번 퍼덕인다.
	const double Flap = 20.0 * FMath::Sin(Beat * UE_DOUBLE_PI) * Spread;
	const FQuat Folded = FRotationMatrix::MakeFromXZ(FVector(0.1, -0.93, -0.36), FVector(1, 0, 0.25)).ToQuat();
	constexpr double WingTilt = 62.0;	// 깃털 면이 앞에서 보이도록 뒤쪽을 내린다.
	const FQuat Raised = FQuat(FVector::YAxisVector, FMath::DegreesToRadians(-24.0 - Flap)) * FQuat(FRotator(0, -8.0, 0)) * FQuat(FVector::XAxisVector, FMath::DegreesToRadians(WingTilt));
	const FQuat Right = FQuat::Slerp(Folded, Raised, Spread);
	const FQuat Left(Right.X, -Right.Y, -Right.Z, Right.W);	// 좌우를 뒤집은 회전
	const FVector WingScale(FMath::Lerp(0.86, 1.15, Spread), FMath::Lerp(0.36, 1.1, Spread), 1.0);
	const FVector Mirror(-1, 1, 1);
	Place(WingRight, Shoulder, Right, WingScale);
	Place(CovertRight, Shoulder, Right, WingScale);
	Place(WingLeft, Shoulder * Mirror, Left, WingScale * Mirror);
	Place(CovertLeft, Shoulder * Mirror, Left, WingScale * Mirror);
}
