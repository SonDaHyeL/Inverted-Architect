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
		{EKeys::Q, EPuzzleTurn::RollLeft},
		{EKeys::E, EPuzzleTurn::RollRight},
		{EKeys::A, EPuzzleTurn::TurnLeft},
		{EKeys::D, EPuzzleTurn::TurnRight}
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
		"W S Q E  큐브 굴리기\nA D  큐브 돌려 보기\nShift + 회전 키  중력 돌리기\n\n"
		"우클릭 드래그  시점\n휠  줌\nZ  되돌리기\nR  이 단계 처음부터"));

	Hud = SNew(SOverlay)
		.Visibility(EVisibility::HitTestInvisible)
		+ SOverlay::Slot().HAlign(HAlign_Left).VAlign(VAlign_Top).Padding(24)[Phase]
		+ SOverlay::Slot().HAlign(HAlign_Center).VAlign(VAlign_Top).Padding(24, 60)[NoticeText]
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

	if (IsInputKeyDown(EKeys::RightMouseButton))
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
	Cube->SetBiasPreview(bShift);
	for (const TPair<FKey, EPuzzleTurn>& Entry : TurnKeys)
	{
		if (WasInputKeyJustPressed(Entry.Key))
		{
			Cube->RequestTurn(Entry.Value, bShift, CameraPawn->GetViewYaw());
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
}

FText APuzzlePlayerController::GetPhaseText() const
{
	if (!Cube)
	{
		return FText::GetEmpty();
	}
	const FPuzzleSession& Session = Cube->GetSession();
	const int32 NumPhases = Session.GetLevel().NumPhases;
	return FText::Format(LOCTEXT("Phase", "단계 {0} / {1}\n빛나는 부품을 같은 색 구멍에 넣으세요"), FMath::Min(Session.GetState().CurrentPhase + 1, NumPhases), NumPhases);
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
		return LOCTEXT("HiddenSlot", "보이지 않는 쪽에 구멍이 있습니다. A D로 큐브를 돌려 보세요");
	}
	return Notice;
}

#undef LOCTEXT_NAMESPACE
