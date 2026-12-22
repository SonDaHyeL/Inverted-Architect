#include "Containers/Ticker.h"
#include "Engine/World.h"
#include "Game/GravityCubeManager.h"
#include "Game/PuzzleCameraPawn.h"
#include "GameFramework/PlayerController.h"
#include "HAL/IConsoleManager.h"
#include "InputKeyEventArgs.h"
#include "Kismet/GameplayStatics.h"
#include "UnrealClient.h"

#if !UE_BUILD_SHIPPING

DEFINE_LOG_CATEGORY_STATIC(LogPuzzleAutoPlay, Log, All);

/**
 * 실제 키 입력으로 퍼즐을 자동 진행한다. 화면 확인과 영상 촬영에 쓴다.
 *   Architect.Play c-X c-Z c+Y g+Y g+X
 * c/g + 방향: 그 면이 바닥/편향 방향이 되도록 알맞은 키를 찾아 누른다.
 * key=Z 는 키 하나, orbit=X:Y 는 우클릭 드래그, shot 은 화면 저장, quit 은 종료.
 */
class FPuzzleAutoPlay
{
public:
	static void Start(const TArray<FString>& Args, UWorld* World)
	{
		TSharedRef<FPuzzleAutoPlay> Runner = MakeShared<FPuzzleAutoPlay>();
		Runner->Tokens = Args;
		Runner->WeakWorld = World;
		FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateLambda([Runner](float DeltaTime)
		{
			return Runner->Tick(DeltaTime);
		}), 0.f);
	}

private:
	static constexpr const TCHAR* DirNames[] = {TEXT("+X"), TEXT("-X"), TEXT("+Y"), TEXT("-Y"), TEXT("+Z"), TEXT("-Z")};

	bool Tick(float DeltaTime)
	{
		UWorld* World = WeakWorld.Get();
		APlayerController* Player = World ? World->GetFirstPlayerController() : nullptr;
		AGravityCubeManager* Cube = World ? Cast<AGravityCubeManager>(UGameplayStatics::GetActorOfClass(World, AGravityCubeManager::StaticClass())) : nullptr;
		APuzzleCameraPawn* Camera = Player ? Player->GetPawn<APuzzleCameraPawn>() : nullptr;
		if (!Cube || !Camera)
		{
			return World != nullptr;
		}

		Wait -= DeltaTime;
		if (Wait > 0 || !Cube->IsIdle())
		{
			return true;
		}
		if (!Held.IsEmpty())
		{
			for (const FKey& Key : Held)
			{
				Send(*Player, Key, IE_Released, 0);
			}
			Held.Reset();
			Wait = 0.1f;
			return true;
		}
		LogState(*Cube);
		if (Next >= Tokens.Num())
		{
			return false;
		}

		const FString Token = Tokens[Next++];
		Wait = 0.15f;
		if (Token == TEXT("shot"))
		{
			FScreenshotRequest::RequestScreenshot(FString::Printf(TEXT("AutoPlay_%02d.png"), Next), true, false);
			Wait = 0.5f;
		}
		else if (Token == TEXT("quit"))
		{
			FPlatformMisc::RequestExit(false);
			return false;
		}
		else if (Token.StartsWith(TEXT("key=")))
		{
			Press(*Player, FKey(*Token.RightChop(4)));
		}
		else if (Token.StartsWith(TEXT("orbit=")))
		{
			FString X, Y;
			Token.RightChop(6).Split(TEXT(":"), &X, &Y);
			Press(*Player, EKeys::RightMouseButton);
			Send(*Player, EKeys::MouseX, IE_Axis, FCString::Atof(*X));
			Send(*Player, EKeys::MouseY, IE_Axis, FCString::Atof(*Y));
			Wait = 0.5f;
		}
		else
		{
			PressTurnToward(*Player, *Cube, Camera->GetViewYaw(), Token);
		}
		return true;
	}

	void PressTurnToward(APlayerController& Player, const AGravityCubeManager& Cube, double Yaw, const FString& Token)
	{
		const bool bBias = Token.StartsWith(TEXT("g"));
		const FPuzzleState& State = Cube.GetSession().GetState();
		const TPair<FKey, EPuzzleTurn> Keys[] = {
			{EKeys::W, EPuzzleTurn::RollForward}, {EKeys::S, EPuzzleTurn::RollBack},
			{EKeys::Q, EPuzzleTurn::RollLeft}, {EKeys::E, EPuzzleTurn::RollRight},
			{EKeys::A, EPuzzleTurn::TurnLeft}, {EKeys::D, EPuzzleTurn::TurnRight}
		};
		for (const TPair<FKey, EPuzzleTurn>& Entry : Keys)
		{
			const FQuat Turn = FPuzzleOrientation::MakeTurn(Entry.Value, Yaw);
			const FQuat& Rotation = Cube.GetCubeRotation();
			const EPuzzleDir Result = bBias
				? FPuzzleOrientation::ToLocalDir(Rotation, Turn.RotateVector(Rotation.RotateVector(FVector(PuzzleDirToVector(State.BiasDir)))))
				: FPuzzleOrientation::ToLocalDir(Turn * Rotation, FVector::DownVector);
			if (Token.RightChop(1) == DirNames[static_cast<int32>(Result)])
			{
				if (bBias)
				{
					Press(Player, EKeys::LeftShift);
				}
				Press(Player, Entry.Key);
				return;
			}
		}
		UE_LOG(LogPuzzleAutoPlay, Error, TEXT("No key performs %s"), *Token);
	}

	void Press(APlayerController& Player, const FKey& Key)
	{
		Send(Player, Key, IE_Pressed, 1);
		Held.Add(Key);
		LastKeys += Key.ToString() + TEXT(" ");
	}

	static void Send(APlayerController& Player, const FKey& Key, EInputEvent Event, float Amount)
	{
		Player.InputKey(FInputKeyEventArgs(nullptr, FInputDeviceId::CreateFromInternalId(0), Key, Event, Amount, false, FPlatformTime::Cycles64()));
	}

	void LogState(const AGravityCubeManager& Cube)
	{
		const FPuzzleState& State = Cube.GetSession().GetState();
		UE_LOG(LogPuzzleAutoPlay, Display, TEXT("keys [%s] phase %d floor %s bias %s cells %s"), *LastKeys, State.CurrentPhase + 1,
			DirNames[static_cast<int32>(State.FloorDir)], DirNames[static_cast<int32>(State.BiasDir)],
			*FString::JoinBy(State.PartCells, TEXT(" "), [](const FIntVector& Cell) { return FString::Printf(TEXT("%d,%d,%d"), Cell.X, Cell.Y, Cell.Z); }));
		LastKeys.Reset();
	}

	TArray<FString> Tokens;
	TWeakObjectPtr<UWorld> WeakWorld;
	TArray<FKey> Held;
	FString LastKeys;
	int32 Next = 0;
	float Wait = 1.f;
};

static FAutoConsoleCommandWithWorldAndArgs GPuzzleAutoPlayCommand(
	TEXT("Architect.Play"),
	TEXT("실제 키 입력으로 퍼즐을 자동 진행한다. 예: Architect.Play c-X c-Z g+Y shot"),
	FConsoleCommandWithWorldAndArgsDelegate::CreateStatic(&FPuzzleAutoPlay::Start));

#endif
