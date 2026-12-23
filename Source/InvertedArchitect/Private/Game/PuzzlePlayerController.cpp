#include "Game/PuzzlePlayerController.h"

#include "Engine/GameViewportClient.h"
#include "Game/GravityCubeManager.h"
#include "Game/PuzzleCameraPawn.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Misc/ConfigCacheIni.h"
#include "UI/SPuzzleScreen.h"

#define LOCTEXT_NAMESPACE "PuzzleHud"

namespace
{
	const TCHAR* SettingsSection = TEXT("InvertedArchitect.Settings");
	const TCHAR* VolumeKey = TEXT("Volume");

	constexpr float OrbitDegreesPerUnit = 2.5f;
	constexpr float TitleOrbitSpeed = 6.f;		// 시작 화면에서 도는 속도 (도/초).
	constexpr double GrabDeadZone = 16.0;		// 이만큼 끌어야 돌릴 방향을 정한다. 픽셀은 모두 720p 기준이다.
	constexpr double GrabLockDegrees = 20.0;	// 이보다 덜 돌렸으면 끄는 방향을 바꿀 수 있다.
	// 비스듬히 보이는 면에서 너무 빨리 돌거나, 가까운 모서리에서 한참 끌어야 하지 않게 한다.
	constexpr double MinPixelsPerRadian = 120.0;
	constexpr double MaxPixelsPerRadian = 170.0;
}

void APuzzlePlayerController::BeginPlay()
{
	Super::BeginPlay();

	Cube = Cast<AGravityCubeManager>(UGameplayStatics::GetActorOfClass(this, AGravityCubeManager::StaticClass()));

	SetShowMouseCursor(true);
	FInputModeGameAndUI Mode;
	Mode.SetHideCursorDuringCapture(false);	// 잡고 끄는 손이 계속 보여야 한다.
	SetInputMode(Mode);

	GConfig->GetFloat(SettingsSection, VolumeKey, Volume, GGameUserSettingsIni);
	SetVolume(Volume);

	const auto SessionState = [this](bool (FPuzzleSession::*Query)() const)
	{
		return TAttribute<bool>::CreateWeakLambda(this, [this, Query] { return Cube && (Cube->GetSession().*Query)(); });
	};
	Hud = SNew(SPuzzleScreen)
		.Screen_Lambda([this] { return Screen; })
		.PhaseText_UObject(this, &APuzzlePlayerController::GetPhaseText)
		.NoticeText_UObject(this, &APuzzlePlayerController::GetNoticeText)
		.CanUndo(SessionState(&FPuzzleSession::CanUndo))
		.CanReset(SessionState(&FPuzzleSession::CanResetPhase))
		.IsCleared(SessionState(&FPuzzleSession::IsCleared))
		.IsFinaleDone_Lambda([this] { return Cube && Cube->IsFinaleDone(); })
		.Volume_Lambda([this] { return Volume; })
		.OnPlay_UObject(this, &APuzzlePlayerController::Play)
		.OnRestart_UObject(this, &APuzzlePlayerController::Restart)
		.OnQuit_UObject(this, &APuzzlePlayerController::Quit)
		.OnMenu_UObject(this, &APuzzlePlayerController::OpenMenu)
		.OnFaceHoles_UObject(this, &APuzzlePlayerController::FaceHoles)
		.OnHint_UObject(this, &APuzzlePlayerController::ShowHint)
		.OnUndo_UObject(this, &APuzzlePlayerController::Undo)
		.OnReset_UObject(this, &APuzzlePlayerController::ResetPhase)
		.OnVolumeChanged_UObject(this, &APuzzlePlayerController::SetVolume)
		.OnVolumeCommitted_UObject(this, &APuzzlePlayerController::SaveVolume);
	if (UGameViewportClient* Viewport = GetWorld()->GetGameViewport())
	{
		Viewport->AddViewportWidgetContent(Hud.ToSharedRef());
	}
}

void APuzzlePlayerController::EndPlay(const EEndPlayReason::Type Reason)
{
	UGameViewportClient* Viewport = GetWorld()->GetGameViewport();
	if (Viewport && Hud)
	{
		Viewport->RemoveViewportWidgetContent(Hud.ToSharedRef());
	}
	Hud.Reset();
	Super::EndPlay(Reason);
}

void APuzzlePlayerController::PlayerTick(float DeltaTime)
{
	Super::PlayerTick(DeltaTime);

	APuzzleCameraPawn* CameraPawn = GetPawn<APuzzleCameraPawn>();
	if (!Cube || !CameraPawn)
	{
		return;
	}

	if (WasInputKeyJustPressed(EKeys::Escape) && Screen != EPuzzleScreen::Title)
	{
		if (Screen == EPuzzleScreen::Paused)
		{
			Play();
		}
		else
		{
			OpenMenu();
		}
	}
	if (Screen != EPuzzleScreen::Playing)
	{
		// 시작 화면에서는 시점이 천천히 돌며 공방을 보여준다.
		CameraPawn->SetLookingAround(Screen == EPuzzleScreen::Title);
		if (Screen == EPuzzleScreen::Title)
		{
			CameraPawn->Orbit(TitleOrbitSpeed * DeltaTime, 0);
		}
		return;
	}

	const bool bLookAround = IsInputKeyDown(EKeys::RightMouseButton);
	CameraPawn->SetLookingAround(bLookAround);
	if (bLookAround)
	{
		float DeltaX = 0;
		float DeltaY = 0;
		GetInputMouseDelta(DeltaX, DeltaY);
		CameraPawn->Orbit(DeltaX * OrbitDegreesPerUnit, DeltaY * OrbitDegreesPerUnit);
	}
	if (WasInputKeyJustPressed(EKeys::MouseScrollUp))
	{
		CameraPawn->Zoom(1);
	}
	if (WasInputKeyJustPressed(EKeys::MouseScrollDown))
	{
		CameraPawn->Zoom(-1);
	}

	const bool bShift = IsInputKeyDown(EKeys::LeftShift) || IsInputKeyDown(EKeys::RightShift);

	const int32 Phase = Cube->GetSession().GetState().CurrentPhase;
	if (Phase != FacedPhase && Cube->IsIdle() && !bLookAround)
	{
		FacedPhase = Phase;
		FaceHoles();
	}
	if (WasInputKeyJustPressed(EKeys::SpaceBar))
	{
		FaceHoles();
	}
	const double ControlYaw = CameraPawn->GetControlYaw();
	UpdateGrab(bShift, ControlYaw);
	Cube->SetBiasPreview(Cube->IsDragging() ? bGrabBias : bShift);
	if (WasInputKeyJustPressed(EKeys::Z))
	{
		Undo();
	}
	if (WasInputKeyJustPressed(EKeys::R))
	{
		ResetPhase();
	}
	if (WasInputKeyJustPressed(EKeys::H))
	{
		ShowHint();
	}
}

void APuzzlePlayerController::UpdateGrab(bool bTurnBias, double CameraYawDegrees)
{
	FVector2D Mouse;
	const bool bHasMouse = GetMousePosition(Mouse.X, Mouse.Y);
	if (!IsInputKeyDown(EKeys::LeftMouseButton))
	{
		bGrabbed = false;
		Cube->EndDrag();
		FVector Origin, Direction, Point, Normal;
		const bool bOverCube = bHasMouse && DeprojectScreenPositionToWorld(Mouse.X, Mouse.Y, Origin, Direction) && Cube->TraceCube(Origin, Direction, Point, Normal);
		CurrentMouseCursor = bOverCube ? EMouseCursor::GrabHand : EMouseCursor::Default;
		return;
	}
	if (!bHasMouse)
	{
		return;
	}
	if (WasInputKeyJustPressed(EKeys::LeftMouseButton) || (bGrabbed && !Cube->IsIdle() && !Cube->IsDragging()))
	{
		Grab(Mouse, bTurnBias);	// 연출 중에 잡았으면 끝난 자리에서 다시 잡는다.
	}
	if (!bGrabbed)
	{
		return;
	}
	CurrentMouseCursor = EMouseCursor::GrabHandClosed;

	int32 Width = 0;
	int32 Height = 0;
	GetViewportSize(Width, Height);
	const double PixelScale = FMath::Max(Height, 1) / 720.0;
	const FVector2D Drag = (Mouse - GrabMouse) / PixelScale;
	if (!Cube->IsDragging())
	{
		if (!Cube->IsIdle())
		{
			return;
		}
		GrabTurn.Reset();
		GrabDegrees = 0;
	}
	if (Drag.Size() >= GrabDeadZone && FMath::Abs(GrabDegrees) < GrabLockDegrees)
	{
		if (bGrabBias && !Cube->CheckBiasUnlocked())
		{
			bGrabbed = false;
			return;
		}
		const FVector Center = Cube->GetActorLocation();
		TArray<FVector, TInlineAllocator<2>> SkippedAxes = {GrabNormal};
		if (bGrabBias)
		{
			// 화살표를 자기 축으로 돌려도 바뀌는 것이 없다.
			SkippedAxes.Add(Cube->GetCubeRotation().RotateVector(FVector(PuzzleDirToVector(Cube->GetSession().GetState().BiasDir))));
		}
		const TOptional<FPuzzleDragTurn> Found = FPuzzleOrientation::FindDragTurn(GrabPoint, Drag, CameraYawDegrees, SkippedAxes, [this, &Center](const FVector& Point)
		{
			FVector2D Screen = FVector2D::ZeroVector;
			ProjectWorldLocationToScreen(Center + Point, Screen);
			return Screen;
		});
		const bool bSameAxis = Found && GrabTurn && (Found->Turn == GrabTurn->Turn || Found->Turn == FPuzzleOrientation::Opposite(GrabTurn->Turn));
		if (Found && !bSameAxis)
		{
			GrabTurn = Found;
			if (!Cube->BeginDrag(GrabTurn->Turn, bGrabBias, CameraYawDegrees))
			{
				bGrabbed = false;
				return;
			}
		}
	}
	if (!GrabTurn)
	{
		return;	// 어느 쪽인지 분명해질 때까지 기다린다.
	}
	const FVector2D PerRadian = GrabTurn->ScreenPerRadian;
	const double Radians = FVector2D::DotProduct(Drag, PerRadian.GetSafeNormal()) / FMath::Clamp(PerRadian.Size() / PixelScale, MinPixelsPerRadian, MaxPixelsPerRadian);
	GrabDegrees = FMath::RadiansToDegrees(Radians);
	Cube->SetDragAngle(GrabDegrees);
}

void APuzzlePlayerController::Grab(const FVector2D& Mouse, bool bTurnBias)
{
	FVector Origin, Direction, Point;
	bGrabbed = DeprojectScreenPositionToWorld(Mouse.X, Mouse.Y, Origin, Direction) && Cube->TraceCube(Origin, Direction, Point, GrabNormal);
	bGrabBias = bTurnBias;
	GrabMouse = Mouse;
	GrabPoint = Point - Cube->GetActorLocation();
}

void APuzzlePlayerController::Play()
{
	if (Screen == EPuzzleScreen::Title)
	{
		FacedPhase = INDEX_NONE;
	}
	Screen = EPuzzleScreen::Playing;
}

void APuzzlePlayerController::OpenMenu()
{
	Screen = EPuzzleScreen::Paused;
	bGrabbed = false;
	CurrentMouseCursor = EMouseCursor::Default;
	Cube->EndDrag();
	Cube->SetBiasPreview(false);
}

void APuzzlePlayerController::Restart()
{
	FacedPhase = INDEX_NONE;
	Cube->RequestRestart();
	Play();
}

void APuzzlePlayerController::Quit()
{
	UKismetSystemLibrary::QuitGame(this, this, EQuitPreference::Quit, false);
}

void APuzzlePlayerController::Undo()
{
	Cube->RequestUndo();
}

void APuzzlePlayerController::ResetPhase()
{
	Cube->RequestReset();
}

void APuzzlePlayerController::SetVolume(float NewVolume)
{
	Volume = FMath::Clamp(NewVolume, 0.f, 1.f);
	if (Cube)
	{
		Cube->SetVolume(Volume);
	}
}

void APuzzlePlayerController::SaveVolume()
{
	GConfig->SetFloat(SettingsSection, VolumeKey, Volume, GGameUserSettingsIni);
	GConfig->Flush(false, GGameUserSettingsIni);
	Cube->PlayVolumeSample();
}

void APuzzlePlayerController::FaceHoles()
{
	if (const TOptional<FRotator> View = FindViewToHoles(true))
	{
		GetPawn<APuzzleCameraPawn>()->SetView(View.GetValue());
		if (!Cube->IsDragging())
		{
			bGrabbed = false;	// 시점이 도는 동안 잡고 있던 손에 큐브가 딸려 돌지 않게 한다.
		}
	}
}

TOptional<FRotator> APuzzlePlayerController::FindViewToHoles(bool bAllowEqual) const
{
	return GetPawn<APuzzleCameraPawn>()->FindClearerView([this](const FVector& ViewLocation) { return Cube->GetHiddenSlotScore(ViewLocation); }, bAllowEqual);
}

void APuzzlePlayerController::ShowHint()
{
	const double CameraYawDegrees = GetPawn<APuzzleCameraPawn>()->GetControlYaw();
	const TOptional<FPuzzleMove> Move = Cube->FindNextMove();
	if (!Move)
	{
		return;
	}
	const TOptional<EPuzzleTurn> Turn = FPuzzleOrientation::FindTurn(Move.GetValue(), Cube->GetSession().GetState().BiasDir, Cube->GetCubeRotation(), CameraYawDegrees);
	if (!Turn)
	{
		return;
	}
	const bool bTurnBias = Move->Kind == EPuzzleMoveKind::RotateBias;
	Cube->ShowTurnDemo(bTurnBias
		? LOCTEXT("HintBias", "힌트: Shift를 누른 채 큐브를 끌어, 파란 화살표를 움직이는 쪽으로 돌려 보세요")
		: LOCTEXT("HintCube", "힌트: 큐브를 지금 기울어지는 쪽으로 돌려 보세요"), Turn.GetValue(), bTurnBias, CameraYawDegrees);
}

FText APuzzlePlayerController::GetPhaseText() const
{
	if (!Cube)
	{
		return FText::GetEmpty();
	}
	const FPuzzleSession& Session = Cube->GetSession();
	const int32 NumPhases = Session.GetLevel().NumPhases;
	const FText Goals[] = {
		LOCTEXT("Goal1", "구멍이 위를 보게 큐브를 굴려 노란 부품을 떨어뜨리세요"),
		LOCTEXT("Goal2", "회색 돌기에 걸어 구멍 앞에 세운 다음 넣으세요"),
		LOCTEXT("Goal3", "Shift를 누르고 끌면 파란 부품만 화살표 쪽으로 움직입니다"),
		LOCTEXT("Goal4", "노란 부품과 파란 부품을 같은 색 구멍에 각각 넣으세요"),
		LOCTEXT("Goal5", "노란 블록은 받침입니다. 파란 부품이 걸릴 자리로 옮겨 두세요")
	};
	const int32 Phase = FMath::Min(Session.GetState().CurrentPhase, NumPhases - 1);
	return FText::Format(LOCTEXT("Phase", "단계 {0} / {1}\n{2}"), Phase + 1, NumPhases,
		!Session.IsCleared() && Phase < UE_ARRAY_COUNT(Goals) ? Goals[Phase] : FText::GetEmpty());
}

FText APuzzlePlayerController::GetNoticeText() const
{
	if (!Cube)
	{
		return FText::GetEmpty();
	}
	const FText Notice = Cube->GetNotice();
	const APuzzleCameraPawn* CameraPawn = GetPawn<APuzzleCameraPawn>();
	const int32 HiddenScore = Notice.IsEmpty() && CameraPawn ? Cube->GetHiddenSlotScore(CameraPawn->GetViewLocation()) : 0;
	const bool bCanFace = HiddenScore > 0 && FindViewToHoles(false).IsSet();
	// 더 나은 쪽이 없을 때 조금 가려진 정도는 알리지 않는다.
	if (bCanFace || HiddenScore >= 2)
	{
		return bCanFace
			? LOCTEXT("HoleBehind", "구멍이 가려져 있습니다. Space를 누르면 보이는 쪽으로 돌아갑니다")
			: LOCTEXT("HoleBelow", "구멍이 아래를 보고 있습니다. 큐브를 굴려 보세요");
	}
	return Notice;
}

#undef LOCTEXT_NAMESPACE
