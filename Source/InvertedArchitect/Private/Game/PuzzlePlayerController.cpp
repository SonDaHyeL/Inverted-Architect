#include "Game/PuzzlePlayerController.h"

#include "Engine/GameViewportClient.h"
#include "Camera/PlayerCameraManager.h"
#include "Game/GravityCubeManager.h"
#include "Game/PuzzleCameraPawn.h"
#include "Kismet/GameplayStatics.h"
#include "Styling/CoreStyle.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Text/STextBlock.h"

#define LOCTEXT_NAMESPACE "PuzzleHud"

namespace
{
	constexpr float OrbitDegreesPerUnit = 2.5f;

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
	Mode.SetHideCursorDuringCapture(true);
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
		"W A S D  큐브 굴리기\nQ E  제자리에서 돌려 보기 (부품은 그대로)\nShift + 회전 키  중력 돌리기\n\n"
		"우클릭 드래그  둘러보기 (놓으면 돌아옴)\n휠  줌\nZ  되돌리기\nR  이 단계 처음부터\n\nH  힌트"));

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

	Hud = SNew(SOverlay)
		.Visibility(EVisibility::HitTestInvisible)
		+ SOverlay::Slot()[Labels]
		+ SOverlay::Slot().HAlign(HAlign_Left).VAlign(VAlign_Top).Padding(24)[Phase]
		+ SOverlay::Slot().HAlign(HAlign_Center).VAlign(VAlign_Top).Padding(24, 110)[NoticeText]
		+ SOverlay::Slot().HAlign(HAlign_Left).VAlign(VAlign_Bottom).Padding(24)[Help];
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
	const double ControlYaw = CameraPawn->GetControlYaw();
	Cube->SetBiasPreview(bShift);
	for (const TPair<FKey, EPuzzleTurn>& Entry : TurnKeys)
	{
		if (WasInputKeyJustPressed(Entry.Key))
		{
			Cube->RequestTurn(Entry.Value, bShift, ControlYaw);
		}
	}
	if (WasInputKeyJustPressed(EKeys::Z))
	{
		Cube->RequestUndo();
	}
	if (WasInputKeyJustPressed(EKeys::R))
	{
		Cube->RequestReset();
	}
	if (WasInputKeyJustPressed(EKeys::H))
	{
		ShowHint(ControlYaw);
	}
	UpdateKeyLabels(bShift, ControlYaw);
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
		const bool bShow = Target && ProjectWorldLocationToScreen(Target.GetValue(), Screen, true);
		Label.SetVisibility(bShow ? EVisibility::HitTestInvisible : EVisibility::Hidden);
		if (bShow)
		{
			Label.SetColorAndOpacity(bTurnBias ? FLinearColor(0.15f, 0.55f, 1.f) : FLinearColor(1.f, 0.7f, 0.15f));
			Label.SetRenderTransform(FSlateRenderTransform(FVector2f(Screen) / Scale - FVector2f(Label.GetDesiredSize()) * 0.5f));
		}
	}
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
			const FText Key = Entry.Key.GetDisplayName();
			Cube->ShowNotice(Move->Kind == EPuzzleMoveKind::RotateBias
				? FText::Format(LOCTEXT("HintBias", "힌트: Shift + {0}"), Key)
				: FText::Format(LOCTEXT("HintCube", "힌트: {0}"), Key));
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
	if (Notice.IsEmpty() && PlayerCameraManager && Cube->HasHiddenSlot(PlayerCameraManager->GetCameraLocation()))
	{
		return LOCTEXT("HiddenSlot", "구멍이 뒤쪽이나 아래쪽에 있습니다. Q E로 큐브를 돌리거나 우클릭 드래그로 둘러보세요");
	}
	return Notice;
}

#undef LOCTEXT_NAMESPACE
