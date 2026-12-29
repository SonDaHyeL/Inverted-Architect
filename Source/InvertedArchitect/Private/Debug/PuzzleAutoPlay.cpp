#include "Containers/Ticker.h"
#include "Engine/GameViewportClient.h"
#include "Engine/World.h"
#include "Game/GravityCubeManager.h"
#include "Game/PuzzleCameraPawn.h"
#include "Framework/Application/SlateApplication.h"
#include "Game/PuzzlePlayerController.h"
#include "HAL/IConsoleManager.h"
#include "InputKeyEventArgs.h"
#include "Kismet/GameplayStatics.h"
#include "Puzzle/PuzzleSolver.h"
#include "UnrealClient.h"
#include "Widgets/SViewport.h"

#if !UE_BUILD_SHIPPING

DEFINE_LOG_CATEGORY_STATIC(LogPuzzleAutoPlay, Log, All);

/**
 * 퍼즐을 자동으로 진행한다. 화면 확인과 영상 촬영에 쓴다.
 *   Architect.Play c-X c-Z c+Y g+Y g+X
 *   Architect.Solve
 * 지금 상태에서 가장 짧은 답을 찾아 끝까지 푼다. Play의 지시로 solve를 써도 된다.
 *
 * c/g + 방향: 그 면이 바닥/편향 방향이 되도록 돌린다.
 * key=Z 는 키 하나, down=/up= 은 누른 채 두기와 떼기, mouse=X:Y 는 마우스 이동, wait=초 는 기다리기,
 * grab=X:Y 는 화면의 그 픽셀을 왼쪽 버튼으로 잡기, drag=X:Y 는 거기까지 끌기, drop 은 놓기, click=X:Y 는 누르기,
 * exec=명령 은 콘솔 명령 실행, cube=번호 는 큐브 바꾸기 (0 시계, 1 오르골), again 은 '다시 하기'.
 * shelf 는 진열장 열기, done=개수 는 앞에서부터 그만큼 완성한 것으로 보이기 (저장하지 않는다. 시작 화면이면 그 마지막 큐브를 탁자에 올린다), point=X:Y 는 누르지 않고 가리키기.
 * 시작 화면은 건너뛴다. 첫 지시가 title 이면 그대로 둔다. shot 은 화면 저장, quit 은 종료.
 * film=초 는 그동안 모든 프레임을 저장한다. 깜빡임을 찾을 때 쓴다.
 * shot=초 는 다음 지시를 바로 이어 하면서 그만큼 뒤에 화면을 저장한다. 움직이는 도중을 찍을 때 쓴다.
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
		AGravityCubeManager* Cube = Player ? CastChecked<APuzzlePlayerController>(Player)->GetCube() : nullptr;
		APuzzleCameraPawn* Camera = Player ? Player->GetPawn<APuzzleCameraPawn>() : nullptr;
		if (!Cube || !Camera)
		{
			return World != nullptr;
		}

		if (!FSlateApplication::Get().IsActive())
		{
			FSlateApplication::Get().ProcessApplicationActivationEvent(true);	// 창이 뒤에 있으면 버튼이 눌리지 않는다.
		}
		if (bGrabbing || bPointing)
		{
			// 실제 커서가 끼어들지 않도록 매 프레임 위치를 다시 알린다.
			Hand = FMath::Vector2DInterpConstantTo(Hand, HandTarget, DeltaTime, 600.f);
			SendMouse(*World, EKeys::Invalid);
		}
		for (int32 Index = LateShots.Num() - 1; Index >= 0; --Index)
		{
			LateShots[Index].Value -= DeltaTime;
			if (LateShots[Index].Value <= 0)
			{
				FScreenshotRequest::RequestScreenshot(LateShots[Index].Key, true, false);
				LateShots.RemoveAt(Index);
			}
		}
		if (Film > 0)
		{
			Film -= DeltaTime;
			FScreenshotRequest::RequestScreenshot(FString::Printf(TEXT("Film_%04d.png"), Frame++), false, false);
			return true;
		}
		Wait -= DeltaTime;
		if (Wait > 0 || (bGrabbing ? Hand != HandTarget : !Cube->IsIdle()))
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
		if (!bStarted)
		{
			bStarted = true;
			if (Tokens.IsEmpty() || Tokens[0] != TEXT("title"))
			{
				CastChecked<APuzzlePlayerController>(Player)->Play();
				Wait = 1.f;
				return true;
			}
			Next = 1;
		}
		LogState(*Cube, Camera->GetControlYaw());
		if (Next >= Tokens.Num())
		{
			return false;
		}

		const FString Token = Tokens[Next++];
		Wait = 0.15f;
		if (Token == TEXT("solve"))
		{
			QueueSolution(*Cube);
		}
		else if (Token == TEXT("shot"))
		{
			FScreenshotRequest::RequestScreenshot(FString::Printf(TEXT("AutoPlay_%02d.png"), Next), true, false);
			Wait = 0.5f;
		}
		else if (Token.StartsWith(TEXT("shot=")))
		{
			LateShots.Add({FString::Printf(TEXT("AutoPlay_%02d.png"), Next), FCString::Atof(*Token.RightChop(5))});
			Wait = 0;
		}
		else if (Token.StartsWith(TEXT("film=")))
		{
			Film = FCString::Atof(*Token.RightChop(5));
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
		else if (Token.StartsWith(TEXT("exec=")))
		{
			Player->ConsoleCommand(Token.RightChop(5).Replace(TEXT("~"), TEXT(" ")));	// 지시는 띄어쓰기로 나누므로 명령 안의 띄어쓰기는 ~로 쓴다.
		}
		else if (Token.StartsWith(TEXT("cube=")))
		{
			CastChecked<APuzzlePlayerController>(Player)->PlayCube(FCString::Atoi(*Token.RightChop(5)));
			Wait = 1.f;
		}
		else if (Token.StartsWith(TEXT("wait=")))
		{
			Wait = FCString::Atof(*Token.RightChop(5));
		}
		else if (Token.StartsWith(TEXT("down=")))
		{
			Send(*Player, FKey(*Token.RightChop(5)), IE_Pressed, 1);
		}
		else if (Token.StartsWith(TEXT("up=")))
		{
			Send(*Player, FKey(*Token.RightChop(3)), IE_Released, 0);
			Wait = 1.f;
		}
		else if (Token == TEXT("shelf"))
		{
			CastChecked<APuzzlePlayerController>(Player)->OpenShelf();
			Wait = 1.f;
		}
		else if (Token == TEXT("again"))
		{
			CastChecked<APuzzlePlayerController>(Player)->Restart();
			Wait = 1.f;
		}
		else if (Token.StartsWith(TEXT("done=")))
		{
			CastChecked<APuzzlePlayerController>(Player)->PretendDone(FCString::Atoi(*Token.RightChop(5)));
		}
		else if (Token.StartsWith(TEXT("point=")))
		{
			Hand = HandTarget = ParsePoint(Token.RightChop(6));
			bPointing = true;
			Wait = 1.f;
		}
		else if (Token.StartsWith(TEXT("grab=")))
		{
			bPointing = false;
			Hand = HandTarget = ParsePoint(Token.RightChop(5));
			SendMouse(*World, EKeys::Invalid);
			bGrabbing = true;
			SendMouse(*World, EKeys::LeftMouseButton);
		}
		else if (Token.StartsWith(TEXT("click=")))
		{
			Tokens.Insert({TEXT("grab=") + Token.RightChop(6), TEXT("drop")}, Next);
		}
		else if (Token.StartsWith(TEXT("drag=")))
		{
			HandTarget = ParsePoint(Token.RightChop(5));
		}
		else if (Token == TEXT("drop"))
		{
			bGrabbing = false;
			SendMouse(*World, EKeys::LeftMouseButton);
		}
		else if (Token.StartsWith(TEXT("mouse=")))
		{
			const FVector2D Delta = ParsePoint(Token.RightChop(6));
			Send(*Player, EKeys::MouseX, IE_Axis, Delta.X);
			Send(*Player, EKeys::MouseY, IE_Axis, Delta.Y);
			Wait = 0.5f;
		}
		else
		{
			TurnToward(*Cube, Camera->GetControlYaw(), Token);
		}
		return true;
	}

	/** 현재 단계의 답을 끼워 넣는다. 단계가 남으면 이어서 다시 찾는다. */
	void QueueSolution(const AGravityCubeManager& Cube)
	{
		const FPuzzleSession& Session = Cube.GetSession();
		if (Session.IsCleared())
		{
			return;
		}
		const TOptional<TArray<FPuzzleMove>> Solution = FPuzzleSolver::FindSolution(Session.GetLevel(), Session.GetState());
		if (!Solution)
		{
			UE_LOG(LogPuzzleAutoPlay, Error, TEXT("No solution from this state"));
			return;
		}
		int32 At = Next;
		for (const FPuzzleMove& Move : Solution.GetValue())
		{
			Tokens.Insert((Move.Kind == EPuzzleMoveKind::RotateCube ? TEXT("c") : TEXT("g")) + FString(DirNames[static_cast<int32>(Move.NewDir)]), At++);
		}
		Tokens.Insert(TEXT("solve"), At);
	}

	static void TurnToward(AGravityCubeManager& Cube, double Yaw, const FString& Token)
	{
		const int32 Dir = MakeArrayView(DirNames).IndexOfByPredicate([&Token](const TCHAR* Name) { return Token.RightChop(1) == Name; });
		const bool bBias = Token.StartsWith(TEXT("g"));
		if (Dir != INDEX_NONE)
		{
			const FPuzzleMove Move{bBias ? EPuzzleMoveKind::RotateBias : EPuzzleMoveKind::RotateCube, static_cast<EPuzzleDir>(Dir)};
			if (const TOptional<EPuzzleTurn> Turn = FPuzzleOrientation::FindTurn(Move, Cube.GetSession().GetState().BiasDir, Cube.GetCubeRotation(), Yaw))
			{
				Cube.RequestTurn(Turn.GetValue(), bBias, Yaw);
				return;
			}
		}
		UE_LOG(LogPuzzleAutoPlay, Error, TEXT("No turn performs %s"), *Token);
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

	static FVector2D ParsePoint(const FString& Text)
	{
		FString X, Y;
		Text.Split(TEXT(":"), &X, &Y);
		return FVector2D(FCString::Atof(*X), FCString::Atof(*Y));
	}

	/** Button이 있으면 bGrabbing에 맞춰 누르거나 떼고, 없으면 움직이기만 한다. 진짜 마우스와 같은 길로 보낸다. */
	void SendMouse(const UWorld& World, const FKey& Button)
	{
		const UGameViewportClient* Client = World.GetGameViewport();
		const TSharedPtr<SViewport> Viewport = Client ? Client->GetGameViewportWidget() : nullptr;
		if (!Viewport)
		{
			return;
		}
		const FVector2D Position = FVector2D(Viewport->GetCachedGeometry().GetAbsolutePosition()) + Hand;
		TSet<FKey> Pressed;
		if (bGrabbing)
		{
			Pressed.Add(EKeys::LeftMouseButton);
		}
		const FPointerEvent Event(0, Position, Position, Pressed, Button, 0, FModifierKeysState());
		FSlateApplication& Slate = FSlateApplication::Get();
		if (!Button.IsValid())
		{
			Slate.ProcessMouseMoveEvent(Event);
		}
		else if (bGrabbing)
		{
			Slate.ProcessMouseButtonDownEvent(nullptr, Event);
		}
		else
		{
			Slate.ProcessMouseButtonUpEvent(Event);
		}
	}

	void LogState(const AGravityCubeManager& Cube, double ViewYaw)
	{
		const FPuzzleState& State = Cube.GetSession().GetState();
		UE_LOG(LogPuzzleAutoPlay, Display, TEXT("keys [%s] view %.0f phase %d floor %s bias %s cells %s notice [%s]"), *LastKeys, ViewYaw, State.CurrentPhase + 1,
			DirNames[static_cast<int32>(State.FloorDir)], DirNames[static_cast<int32>(State.BiasDir)],
			*FString::JoinBy(State.PartCells, TEXT(" "), [](const FIntVector& Cell) { return FString::Printf(TEXT("%d,%d,%d"), Cell.X, Cell.Y, Cell.Z); }), *Cube.GetNotice().ToString());
		LastKeys.Reset();
	}

	TArray<FString> Tokens;
	/** 나중에 저장할 화면의 이름과 남은 시간. */
	TArray<TPair<FString, float>> LateShots;
	float Film = 0;
	int32 Frame = 0;
	TWeakObjectPtr<UWorld> WeakWorld;
	TArray<FKey> Held;
	FString LastKeys;
	int32 Next = 0;
	float Wait = 1.f;
	FVector2D Hand = FVector2D::ZeroVector;
	FVector2D HandTarget = FVector2D::ZeroVector;
	bool bGrabbing = false;
	bool bPointing = false;
	bool bStarted = false;
};

static FAutoConsoleCommandWithWorldAndArgs GPuzzleAutoPlayCommand(
	TEXT("Architect.Play"),
	TEXT("퍼즐을 자동으로 진행한다. 예: Architect.Play c-X c-Z g+Y shot"),
	FConsoleCommandWithWorldAndArgsDelegate::CreateStatic(&FPuzzleAutoPlay::Start));

static FAutoConsoleCommandWithWorldAndArgs GPuzzleDoneCommand(
	TEXT("Architect.Done"),
	TEXT("앞에서부터 이만큼만 완성한 것으로 진열장에 보여준다. 저장하지 않는다. 예: Architect.Done 5"),
	FConsoleCommandWithWorldAndArgsDelegate::CreateLambda([](const TArray<FString>& Args, UWorld* World)
	{
		if (APuzzlePlayerController* Player = World ? Cast<APuzzlePlayerController>(World->GetFirstPlayerController()) : nullptr)
		{
			Player->PretendDone(Args.IsEmpty() ? 0 : FCString::Atoi(*Args[0]));
		}
	}));

static FAutoConsoleCommandWithWorldAndArgs GPuzzleSolveCommand(
	TEXT("Architect.Solve"),
	TEXT("지금 상태에서 퍼즐을 끝까지 자동으로 푼다."),
	FConsoleCommandWithWorldAndArgsDelegate::CreateLambda([](const TArray<FString>&, UWorld* World)
	{
		FPuzzleAutoPlay::Start({TEXT("solve")}, World);
	}));

#endif
