#include "Game/PuzzlePlayerController.h"

#include "Engine/GameViewportClient.h"
#include "Game/GravityCubeManager.h"
#include "Game/PuzzleCameraPawn.h"
#include "Kismet/GameplayStatics.h"
#include "Styling/CoreStyle.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Text/STextBlock.h"

#define LOCTEXT_NAMESPACE "PuzzleHud"

namespace
{
	constexpr float OrbitDegreesPerUnit = 2.5f;
	constexpr double GrabDeadZone = 10.0;		// 이만큼 끌어야 돌릴 방향을 정한다 (픽셀).
	constexpr double MinPixelsPerRadian = 100.0;	// 비스듬히 보이는 면에서 너무 빨리 돌지 않게 한다.

	const TPair<FKey, EPuzzleTurn> TurnKeys[] = {
		{EKeys::W, EPuzzleTurn::RollForward},
		{EKeys::S, EPuzzleTurn::RollBack},
		{EKeys::A, EPuzzleTurn::RollLeft},
		{EKeys::D, EPuzzleTurn::RollRight},
		{EKeys::Q, EPuzzleTurn::TurnLeft},
		{EKeys::E, EPuzzleTurn::TurnRight}
	};
}

void APuzzlePlayerController::BeginPlay()
{
	Super::BeginPlay();

	Cube = Cast<AGravityCubeManager>(UGameplayStatics::GetActorOfClass(this, AGravityCubeManager::StaticClass()));

	SetShowMouseCursor(true);
	FInputModeGameAndUI Mode;
	Mode.SetHideCursorDuringCapture(false);	// 잡고 끄는 손이 계속 보여야 한다.
	SetInputMode(Mode);

	const auto MakeText = [](int32 Size)
	{
		return SNew(STextBlock)
			.Font(FCoreStyle::GetDefaultFontStyle("Regular", Size))
			.ShadowOffset(FVector2D(1, 1))
			.Visibility(EVisibility::HitTestInvisible);
	};
	const TSharedRef<STextBlock> Phase = MakeText(18);
	const TSharedRef<STextBlock> NoticeText = MakeText(22);
	const TSharedRef<STextBlock> Help = MakeText(12);
	Phase->SetText(MakeAttributeUObject(this, &APuzzlePlayerController::GetPhaseText));
	NoticeText->SetText(MakeAttributeUObject(this, &APuzzlePlayerController::GetNoticeText));
	Help->SetText(LOCTEXT("Help",
		"큐브를 잡고 끌기  큐브 돌리기\nShift + 끌기  중력 돌리기\n\n"
		"W A S D  큐브 굴리기\nQ E  제자리에서 돌려 보기 (부품은 그대로)\nShift + 회전 키  중력 돌리기\n\n"
		"Space  구멍 쪽 보기\n우클릭 드래그  시점 돌리기\n휠  줌\nZ  되돌리기\nR  이 단계 처음부터\n\nH  힌트"));

	const TSharedRef<SOverlay> Labels = SNew(SOverlay);
	for (const TPair<FKey, EPuzzleTurn>& Entry : TurnKeys)
	{
		const TSharedRef<STextBlock> Label = MakeText(26);
		FSlateFontInfo Font = FCoreStyle::GetDefaultFontStyle("Bold", 26);
		Font.OutlineSettings.OutlineSize = 2;
		Label->SetFont(Font);
		Label->SetText(Entry.Key.GetDisplayName());
		Label->SetVisibility(EVisibility::Hidden);
		KeyLabels.Add(Label);
		Labels->AddSlot().HAlign(HAlign_Left).VAlign(VAlign_Top)[Label];
	}

	// 배경이 밝은 곳에서도 글자가 읽히게 어두운 판을 깐다.
	const auto OnPanel = [](const TSharedRef<STextBlock>& Text)
	{
		return SNew(SBorder)
			.BorderImage(FCoreStyle::Get().GetBrush("GenericWhiteBox"))
			.BorderBackgroundColor(FLinearColor(0, 0, 0, 0.45f))
			.Padding(FMargin(12, 8))[Text];
	};
	Hud = SNew(SOverlay)
		.Visibility(EVisibility::HitTestInvisible)
		+ SOverlay::Slot()[Labels]
		+ SOverlay::Slot().HAlign(HAlign_Left).VAlign(VAlign_Top).Padding(16)[OnPanel(Phase)]
		+ SOverlay::Slot().HAlign(HAlign_Center).VAlign(VAlign_Top).Padding(24, 110)[NoticeText]
		+ SOverlay::Slot().HAlign(HAlign_Left).VAlign(VAlign_Bottom).Padding(16)[OnPanel(Help)];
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
	KeyLabels.Reset();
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
	if (bHintShown && ControlYaw != HintYaw && !Cube->GetNotice().IsEmpty())
	{
		// 시점이 바뀌면 힌트의 키도 달라진다.
		ShowHint(ControlYaw);
	}
	UpdateGrab(bShift, ControlYaw);
	Cube->SetBiasPreview(Cube->IsDragging() ? bGrabBias : bShift);
	for (const TPair<FKey, EPuzzleTurn>& Entry : TurnKeys)
	{
		if (WasInputKeyJustPressed(Entry.Key))
		{
			bHintShown = false;
			Cube->RequestTurn(Entry.Value, bShift, ControlYaw);
		}
	}
	if (WasInputKeyJustPressed(EKeys::Z))
	{
		bHintShown = false;
		Cube->RequestUndo();
	}
	if (WasInputKeyJustPressed(EKeys::R))
	{
		bHintShown = false;
		Cube->RequestReset();
	}
	if (WasInputKeyJustPressed(EKeys::H))
	{
		ShowHint(ControlYaw);
	}
	UpdateKeyLabels(bShift, ControlYaw);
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

	const FVector2D Drag = Mouse - GrabMouse;
	if (!Cube->IsDragging())
	{
		if (!Cube->IsIdle() || Drag.Size() < GrabDeadZone)
		{
			return;
		}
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
		GrabTurn = FPuzzleOrientation::FindDragTurn(GrabPoint, Drag, CameraYawDegrees, SkippedAxes, [this, &Center](const FVector& Point)
		{
			FVector2D Screen = FVector2D::ZeroVector;
			ProjectWorldLocationToScreen(Center + Point, Screen);
			return Screen;
		});
		if (!GrabTurn)
		{
			return;
		}
		bHintShown = false;
		if (!Cube->BeginDrag(GrabTurn->Turn, bGrabBias, CameraYawDegrees))
		{
			bGrabbed = false;
			return;
		}
	}
	const FVector2D PerRadian = GrabTurn->ScreenPerRadian;
	const double Radians = FVector2D::DotProduct(Drag, PerRadian.GetSafeNormal()) / FMath::Max(PerRadian.Size(), MinPixelsPerRadian);
	Cube->SetDragAngle(FMath::RadiansToDegrees(Radians));
}

void APuzzlePlayerController::Grab(const FVector2D& Mouse, bool bTurnBias)
{
	FVector Origin, Direction, Point;
	bGrabbed = DeprojectScreenPositionToWorld(Mouse.X, Mouse.Y, Origin, Direction) && Cube->TraceCube(Origin, Direction, Point, GrabNormal);
	bGrabBias = bTurnBias;
	GrabMouse = Mouse;
	GrabPoint = Point - Cube->GetActorLocation();
}

void APuzzlePlayerController::UpdateKeyLabels(bool bTurnBias, double CameraYawDegrees)
{
	if (!Hud)
	{
		return;
	}
	const float Scale = FMath::Max(Hud->GetCachedGeometry().Scale, UE_KINDA_SMALL_NUMBER);
	for (int32 Index = 0; Index < KeyLabels.Num(); ++Index)
	{
		STextBlock& Label = *KeyLabels[Index];
		const TOptional<FVector> Target = Cube->GetTurnTarget(TurnKeys[Index].Value, bTurnBias, CameraYawDegrees);
		FVector2D Screen;
		const bool bShow = !Cube->IsDragging() && Target && ProjectWorldLocationToScreen(Target.GetValue(), Screen, true);
		Label.SetVisibility(bShow ? EVisibility::HitTestInvisible : EVisibility::Hidden);
		if (bShow)
		{
			Label.SetColorAndOpacity(bTurnBias ? FLinearColor(0.15f, 0.55f, 1.f) : FLinearColor(1.f, 0.7f, 0.15f));
			Label.SetRenderTransform(FSlateRenderTransform(FVector2f(Screen) / Scale - FVector2f(Label.GetDesiredSize()) * 0.5f));
		}
	}
}

void APuzzlePlayerController::FaceHoles()
{
	if (const TOptional<double> Yaw = FindYawToHoles())
	{
		GetPawn<APuzzleCameraPawn>()->SetViewYaw(Yaw.GetValue());
	}
}

TOptional<double> APuzzlePlayerController::FindYawToHoles() const
{
	return GetPawn<APuzzleCameraPawn>()->FindClearerYaw([this](const FVector& ViewLocation) { return Cube->GetHiddenSlotScore(ViewLocation); });
}

void APuzzlePlayerController::ShowHint(double CameraYawDegrees)
{
	const TOptional<FPuzzleMove> Move = Cube->FindNextMove();
	if (!Move)
	{
		return;
	}
	const TOptional<EPuzzleTurn> Turn = FPuzzleOrientation::FindTurn(Move.GetValue(), Cube->GetSession().GetState().BiasDir, Cube->GetCubeRotation(), CameraYawDegrees);
	for (const TPair<FKey, EPuzzleTurn>& Entry : TurnKeys)
	{
		if (Turn == Entry.Value)
		{
			HintYaw = CameraYawDegrees;
			bHintShown = true;
			const FText Key = Entry.Key.GetDisplayName();
			Cube->ShowNotice(Move->Kind == EPuzzleMoveKind::RotateBias
				? FText::Format(LOCTEXT("HintBias", "힌트: Shift + {0}  (화살표를 {0} 쪽으로 끌어도 됩니다)"), Key)
				: FText::Format(LOCTEXT("HintCube", "힌트: {0}  (윗면을 {0} 쪽으로 끌어도 됩니다)"), Key));
		}
	}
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
		LOCTEXT("Goal3", "Shift를 누르고 회전하면 파란 부품만 화살표 쪽으로 움직입니다"),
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
	const bool bCanFace = HiddenScore > 0 && FindYawToHoles().IsSet();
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
