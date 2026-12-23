#pragma once

#include "Widgets/SCompoundWidget.h"

class STextBlock;

/** 지금 보여줄 화면. */
enum class EPuzzleScreen : uint8
{
	Title,
	Playing,
	Paused
};

/** 게임 화면에 겹치는 모든 글자와 버튼. 무엇을 할지는 컨트롤러가 정한다. */
class SPuzzleScreen : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SPuzzleScreen) {}
		SLATE_ATTRIBUTE(EPuzzleScreen, Screen)
		SLATE_ATTRIBUTE(FText, PhaseText)
		SLATE_ATTRIBUTE(FText, NoticeText)
		SLATE_ATTRIBUTE(bool, CanUndo)
		SLATE_ATTRIBUTE(bool, CanReset)
		SLATE_ATTRIBUTE(bool, IsCleared)
		SLATE_ATTRIBUTE(bool, IsFinaleDone)
		SLATE_ATTRIBUTE(float, Volume)
		/** 시작 화면의 시작, 메뉴의 계속하기. */
		SLATE_EVENT(FSimpleDelegate, OnPlay)
		SLATE_EVENT(FSimpleDelegate, OnRestart)
		SLATE_EVENT(FSimpleDelegate, OnQuit)
		SLATE_EVENT(FSimpleDelegate, OnMenu)
		SLATE_EVENT(FSimpleDelegate, OnFaceHoles)
		SLATE_EVENT(FSimpleDelegate, OnHint)
		SLATE_EVENT(FSimpleDelegate, OnUndo)
		SLATE_EVENT(FSimpleDelegate, OnReset)
		SLATE_EVENT(TDelegate<void(float)>, OnVolumeChanged)
		/** 소리 크기 막대를 놓았을 때. */
		SLATE_EVENT(FSimpleDelegate, OnVolumeCommitted)
	SLATE_END_ARGS()

	void Construct(const FArguments& Args);

	/** 뷰포트 픽셀 위치에 힌트 표시를 띄운다. 비어 있으면 숨긴다. */
	void SetHintMarker(const TOptional<FVector2D>& Pixel, const FLinearColor& Color);

private:
	TSharedRef<SWidget> MakePlayingLayer(const FArguments& Args);
	TSharedRef<SWidget> MakeMenuLayer(const FArguments& Args);

	TAttribute<EPuzzleScreen> Screen;
	TSharedPtr<STextBlock> HintMarker;
};
