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
		SLATE_ATTRIBUTE(bool, IsFullscreen)
		/** 에디터 안에서는 화면 모드를 바꿀 수 없다. */
		SLATE_ARGUMENT(bool, CanChangeWindow)
		/** 시작 화면에 늘어놓는 큐브. 뒤의 함수와 이벤트에는 이 순서의 번호를 넘긴다. */
		SLATE_ARGUMENT(TArray<FText>, CubeNames)
		/** 큐브마다 들어가는 묶음의 번호와, 묶음의 이름. */
		SLATE_ARGUMENT(TArray<int32>, CubeGroups)
		SLATE_ARGUMENT(TArray<FText>, GroupNames)
		SLATE_ARGUMENT(TFunction<bool(int32)>, IsCubeDone)
		SLATE_ATTRIBUTE(bool, HasNextCube)
		SLATE_EVENT(TDelegate<void(int32)>, OnPickCube)
		SLATE_EVENT(FSimpleDelegate, OnNextCube)
		/** 큐브를 고르는 시작 화면으로 돌아간다. */
		SLATE_EVENT(FSimpleDelegate, OnTitle)
		/** 메뉴의 계속하기. */
		SLATE_EVENT(FSimpleDelegate, OnPlay)
		SLATE_EVENT(FSimpleDelegate, OnRestart)
		SLATE_EVENT(FSimpleDelegate, OnQuit)
		SLATE_EVENT(FSimpleDelegate, OnMenu)
		SLATE_EVENT(FSimpleDelegate, OnToggleFullscreen)
		SLATE_EVENT(FSimpleDelegate, OnFaceHoles)
		SLATE_EVENT(FSimpleDelegate, OnHint)
		/** 테스트용 자동 풀이. 배포판에서는 버튼을 숨긴다. */
		SLATE_ARGUMENT(bool, CanSolve)
		SLATE_ATTRIBUTE(bool, IsSolving)
		SLATE_EVENT(FSimpleDelegate, OnSolve)
		SLATE_EVENT(FSimpleDelegate, OnUndo)
		SLATE_EVENT(FSimpleDelegate, OnReset)
		SLATE_EVENT(TDelegate<void(float)>, OnVolumeChanged)
		/** 소리 크기 막대를 놓았을 때. */
		SLATE_EVENT(FSimpleDelegate, OnVolumeCommitted)
	SLATE_END_ARGS()

	void Construct(const FArguments& Args);

private:
	TSharedRef<SWidget> MakePlayingLayer(const FArguments& Args);
	TSharedRef<SWidget> MakeMenuLayer(const FArguments& Args);

	TAttribute<EPuzzleScreen> Screen;
	/** 시작 화면에서 펼친 묶음. */
	int32 Group = 0;
};
