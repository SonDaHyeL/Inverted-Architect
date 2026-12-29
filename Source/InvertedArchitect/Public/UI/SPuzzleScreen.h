#pragma once

#include "Styling/SlateTypes.h"
#include "Widgets/SCompoundWidget.h"

class SButton;
class STextBlock;
class UFontFace;
class UTexture2D;

/** 지금 보여줄 화면. */
enum class EPuzzleScreen : uint8
{
	Title,
	Shelf,	// 큐브를 고르는 진열장
	Playing,
	Paused
};

/** 화면을 다루면서 나는 소리. */
enum class EPuzzleUiSound : uint8
{
	Hover,	// 단추를 가리킴
	Click,
	Back,	// 앞 화면으로 돌아감
	Touch,	// 진열장의 큐브를 가리킴
	Pick	// 진열장의 큐브를 고름
};

/** 게임 화면에 겹치는 모든 글자와 버튼. 무엇을 할지는 컨트롤러가 정한다. */
class SPuzzleScreen : public SCompoundWidget
{
public:
	/** 단추와 판의 그림. EArt의 순서이고, Tools/make_ui.js로 만든다. */
	static constexpr const TCHAR* ArtNames[] = {TEXT("T_UI_Button"), TEXT("T_UI_ButtonHot"), TEXT("T_UI_ButtonDown"), TEXT("T_UI_Frame"), TEXT("T_UI_PlateDark"), TEXT("T_UI_Plate"), TEXT("T_UI_PlateHot"), TEXT("T_UI_Rule"), TEXT("T_UI_Knob"), TEXT("T_UI_Track"), TEXT("T_UI_Fill"), TEXT("T_UI_Lamp"), TEXT("T_UI_LampLit"), TEXT("T_UI_Sign"),
		TEXT("T_UI_MarkWorkshop"), TEXT("T_UI_MarkNature"), TEXT("T_UI_MarkSea"), TEXT("T_UI_MarkSpace"), TEXT("T_UI_MarkCandy")};

	/** 글꼴의 이름. Fonts의 순서이다. Title은 이름과 큰 단추에 쓰는 명조, 나머지는 고딕이다. */
	static constexpr const TCHAR* FontNames[] = {TEXT("Regular"), TEXT("Bold"), TEXT("Title")};

	SLATE_BEGIN_ARGS(SPuzzleScreen) {}
		SLATE_ATTRIBUTE(EPuzzleScreen, Screen)
		/** 시작 화면의 로고. 부르는 쪽이 화면보다 오래 붙들고 있어야 한다. */
		SLATE_ARGUMENT(UTexture2D*, Logo)
		/** ArtNames 순서의 그림. 로고처럼 부르는 쪽이 붙들고 있어야 한다. */
		SLATE_ARGUMENT(TArray<UTexture2D*>, Art)
		/** FontNames 순서의 글꼴. 역시 부르는 쪽이 붙들고 있어야 한다. */
		SLATE_ARGUMENT(TArray<UFontFace*>, Fonts)
		SLATE_EVENT(TDelegate<void(EPuzzleUiSound)>, OnSound)
		SLATE_ATTRIBUTE(FText, CubeName)
		/** 끝낸 단계의 수와 모든 단계의 수. */
		SLATE_ATTRIBUTE(int32, NumDone)
		SLATE_ATTRIBUTE(int32, NumPhases)
		SLATE_ATTRIBUTE(FText, GoalText)
		SLATE_ATTRIBUTE(FText, NoticeText)
		SLATE_ATTRIBUTE(bool, CanUndo)
		SLATE_ATTRIBUTE(bool, CanReset)
		SLATE_ATTRIBUTE(bool, IsCleared)
		SLATE_ATTRIBUTE(bool, IsFinaleDone)
		SLATE_ATTRIBUTE(float, MusicVolume)
		SLATE_ATTRIBUTE(float, EffectVolume)
		SLATE_ATTRIBUTE(bool, IsFullscreen)
		/** 에디터 안에서는 화면 모드와 그래픽을 바꿀 수 없다. */
		SLATE_ARGUMENT(bool, CanChangeWindow)
		/** 진열장에 늘어놓는 큐브. 뒤의 함수와 이벤트에는 이 순서의 번호를 넘긴다. */
		SLATE_ARGUMENT(TArray<FText>, CubeNames)
		/** 큐브마다 들어가는 묶음의 번호와, 묶음의 이름. */
		SLATE_ARGUMENT(TArray<int32>, CubeGroups)
		SLATE_ARGUMENT(TArray<FText>, GroupNames)
		SLATE_ARGUMENT(TFunction<bool(int32)>, IsCubeDone)
		/** 선반이 나와 있어 이름표와 팻말을 달 수 있는지. */
		SLATE_ARGUMENT(TFunction<bool(int32)>, IsCubeShown)
		SLATE_ARGUMENT(TFunction<bool(int32)>, IsGroupShown)
		/** 방금 열린 묶음의 번호와, 그 알림의 짙기. */
		SLATE_ARGUMENT(TFunction<int32(float&)>, GetNews)
		/** 진열장에 가면 새 선반이 열리는지. */
		SLATE_ATTRIBUTE(bool, HasNewShelf)
		/** 큐브의 이름표와 묶음의 팻말이 놓일 화면의 자리. 0에서 1까지의 비율이다. */
		SLATE_ARGUMENT(TFunction<FVector2D(int32)>, GetCubeSpot)
		SLATE_ARGUMENT(TFunction<FVector2D(int32)>, GetGroupSpot)
		/** 진열장에서 가리킨 큐브. 없으면 INDEX_NONE. */
		SLATE_ATTRIBUTE(int32, HoveredCube)
		/** 화면이 바뀌는 동안 어두워지는 정도. */
		SLATE_ATTRIBUTE(float, Fade)
		SLATE_ATTRIBUTE(bool, HasNextCube)
		SLATE_EVENT(FSimpleDelegate, OnNextCube)
		/** 큐브를 고르는 진열장으로 간다. */
		SLATE_EVENT(FSimpleDelegate, OnShelf)
		/** 시작 화면으로 돌아간다. */
		SLATE_EVENT(FSimpleDelegate, OnTitle)
		/** 메뉴의 계속하기. */
		SLATE_EVENT(FSimpleDelegate, OnPlay)
		SLATE_EVENT(FSimpleDelegate, OnRestart)
		SLATE_EVENT(FSimpleDelegate, OnQuit)
		SLATE_EVENT(FSimpleDelegate, OnMenu)
		SLATE_EVENT(FSimpleDelegate, OnToggleFullscreen)
		/** 그래픽 품질. 0은 낮음, 1은 보통, 2는 높음이다. */
		SLATE_ATTRIBUTE(int32, Quality)
		SLATE_EVENT(FSimpleDelegate, OnNextQuality)
		/** 1초에 그리는 장면 수의 제한. 0이면 모니터에 맞춘다. */
		SLATE_ATTRIBUTE(int32, FrameLimit)
		SLATE_EVENT(FSimpleDelegate, OnNextFrameLimit)
		/** 시작 화면이나 메뉴 위에 겹치는 설정 창. */
		SLATE_ATTRIBUTE(bool, IsSettingsOpen)
		SLATE_EVENT(FSimpleDelegate, OnSettings)
		SLATE_EVENT(FSimpleDelegate, OnCloseSettings)
		/** 단계마다 나오는 설명글을 보일지. */
		SLATE_ATTRIBUTE(bool, AreGoalsShown)
		SLATE_EVENT(FSimpleDelegate, OnToggleGoals)
		SLATE_EVENT(FSimpleDelegate, OnFaceHoles)
		SLATE_EVENT(FSimpleDelegate, OnHint)
		/** 테스트용 자동 풀이. 배포판에서는 버튼을 숨긴다. */
		SLATE_ARGUMENT(bool, CanSolve)
		SLATE_ATTRIBUTE(bool, IsSolving)
		/** 테스트용. 완성한 기록을 모두 지운다. CanSolve일 때만 보인다. */
		SLATE_EVENT(FSimpleDelegate, OnResetProgress)
		SLATE_EVENT(FSimpleDelegate, OnSolve)
		SLATE_EVENT(FSimpleDelegate, OnUndo)
		SLATE_EVENT(FSimpleDelegate, OnReset)
		SLATE_EVENT(TDelegate<void(float)>, OnMusicVolumeChanged)
		SLATE_EVENT(TDelegate<void(float)>, OnEffectVolumeChanged)
		/** 소리 크기 막대를 놓았을 때. */
		SLATE_EVENT(FSimpleDelegate, OnMusicVolumeCommitted)
		SLATE_EVENT(FSimpleDelegate, OnEffectVolumeCommitted)
		SLATE_EVENT(FSimpleDelegate, OnToggleLanguage)
	SLATE_END_ARGS()

	void Construct(const FArguments& Args);

private:
	enum EArt { Button, ButtonHot, ButtonDown, Frame, PlateDark, Plate, PlateHot, Rule, Knob, Track, Fill, Lamp, LampLit, Sign, FirstMark, NumArt = FirstMark + 5 };

	void MakeStyles(const FArguments& Args);
	TSharedRef<STextBlock> MakeText(const TAttribute<FText>& Text, int32 Size, const FLinearColor& Color = FLinearColor::White, const TCHAR* Typeface = TEXT("Regular"));
	/** Sound는 눌렀을 때 나는 소리이다. */
	TSharedRef<SButton> MakeButton(const TAttribute<FText>& Text, int32 Size, const FSimpleDelegate& Action, const TAttribute<bool>& Enabled = true, EPuzzleUiSound Sound = EPuzzleUiSound::Click);
	/** 배경이 밝은 곳에서도 글자가 읽히게 나사로 박은 판을 깐다. */
	TSharedRef<SWidget> OnPanel(const TSharedRef<SWidget>& Content, const FMargin& Inside = FMargin(20, 14));
	/** 화면 모드와 그래픽 품질, 프레임 제한을 바꾸는 단추. 누를 때마다 다음 값으로 넘어간다. */
	TSharedRef<SWidget> MakeWindowButtons(const FArguments& Args, int32 Size);
	/** 못에 걸린 묶음의 표지판. 처음 보일 때 흔들리다 멈춘다. Count는 완성한 수와 모든 수이다. */
	TSharedRef<SWidget> MakeSign(int32 Group, const FText& Name, TFunction<bool()> IsShown, TFunction<FIntPoint()> Count);
	/** 잘못 눌러 지우지 않게 두 번 눌러야 한다. */
	TSharedRef<SWidget> MakeResetButton(const FArguments& Args);
	/** 소리 크기와 막대. Label의 {0}에 크기가 들어간다. */
	TSharedRef<SWidget> MakeVolume(const FText& Label, const TAttribute<float>& Volume, const TDelegate<void(float)>& OnChanged, const FSimpleDelegate& OnCommitted);
	TSharedRef<SWidget> MakePlayingLayer(const FArguments& Args);
	TSharedRef<SWidget> MakeShelfLayer(const FArguments& Args);
	TSharedRef<SWidget> MakeTitleLayer(const FArguments& Args);
	TSharedRef<SWidget> MakeMenuLayer(const FArguments& Args);
	TSharedRef<SWidget> MakeSettingsLayer(const FArguments& Args);

	TSharedPtr<const FCompositeFont> Fonts;
	FSlateBrush LogoBrush;
	FSlateBrush ArtBrushes[NumArt];
	FSlateBrush BarBrush;
	FButtonStyle ButtonStyle;
	FSliderStyle SliderStyle;
	TDelegate<void(EPuzzleUiSound)> OnSound;
	TAttribute<EPuzzleScreen> Screen;
	TAttribute<bool> IsSettingsOpen;
	/** 기록 지우기를 물은 때와 지운 때(초). */
	double AskedTime = -100;
	double ResetTime = -100;
};
