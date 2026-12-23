#include "UI/SPuzzleScreen.h"

#include "Brushes/SlateColorBrush.h"
#include "Brushes/SlateRoundedBoxBrush.h"
#include "Styling/CoreStyle.h"
#include "Styling/SlateTypes.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Input/SSlider.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Text/STextBlock.h"

#define LOCTEXT_NAMESPACE "PuzzleScreen"

namespace
{
	const FLinearColor Brass(0.95f, 0.55f, 0.15f);
	const FLinearColor Cream(1.f, 0.9f, 0.75f);

	const FButtonStyle& GetButtonStyle()
	{
		constexpr float Radius = 6.f;
		static const FButtonStyle Style = FButtonStyle()
			.SetNormal(FSlateRoundedBoxBrush(FLinearColor(0.02f, 0.01f, 0.005f, 0.75f), Radius, Brass * 0.45f, 1.f))
			.SetHovered(FSlateRoundedBoxBrush(FLinearColor(0.16f, 0.07f, 0.02f, 0.9f), Radius, Brass, 1.5f))
			.SetPressed(FSlateRoundedBoxBrush(FLinearColor(0.3f, 0.14f, 0.03f, 0.95f), Radius, Brass, 1.5f))
			.SetDisabled(FSlateRoundedBoxBrush(FLinearColor(0.02f, 0.01f, 0.005f, 0.5f), Radius, FLinearColor(0.1f, 0.08f, 0.06f, 0.5f), 1.f))
			.SetNormalPadding(FMargin(0))
			.SetPressedPadding(FMargin(0, 1, 0, 0));
		return Style;
	}

	const FSliderStyle& GetSliderStyle()
	{
		static const FSliderStyle Style = FSliderStyle(FCoreStyle::Get().GetWidgetStyle<FSliderStyle>("Slider"))
			.SetNormalBarImage(FSlateColorBrush(FLinearColor::White))
			.SetHoveredBarImage(FSlateColorBrush(FLinearColor::White))
			.SetBarThickness(6.f);
		return Style;
	}

	TSharedRef<STextBlock> MakeText(const TAttribute<FText>& Text, int32 Size, const FLinearColor& Color = FLinearColor::White, const TCHAR* Typeface = TEXT("Regular"))
	{
		return SNew(STextBlock)
			.Text(Text)
			.Font(FCoreStyle::GetDefaultFontStyle(Typeface, Size))
			.ColorAndOpacity(Color)
			.ShadowOffset(FVector2D(1, 1))
			.Visibility(EVisibility::HitTestInvisible);
	}

	TSharedRef<SButton> MakeButton(const TAttribute<FText>& Text, int32 Size, const FSimpleDelegate& Action, const TAttribute<bool>& Enabled = true)
	{
		return SNew(SButton)
			.ButtonStyle(&GetButtonStyle())
			.IsFocusable(false)	// 키 입력은 계속 게임이 받는다.
			.IsEnabled(Enabled)
			.Cursor(EMouseCursor::Hand)
			.HAlign(HAlign_Center)
			.ContentPadding(FMargin(Size, Size * 0.5f))
			.OnClicked_Lambda([Action]
			{
				Action.ExecuteIfBound();
				return FReply::Handled();
			})
			[MakeText(Text, Size, Cream)];
	}

	/** 배경이 밝은 곳에서도 글자가 읽히게 어두운 판을 깐다. */
	TSharedRef<SWidget> OnPanel(const TSharedRef<SWidget>& Content)
	{
		return SNew(SBorder)
			.Visibility(EVisibility::HitTestInvisible)
			.BorderImage(FCoreStyle::Get().GetBrush("GenericWhiteBox"))
			.BorderBackgroundColor(FLinearColor(0, 0, 0, 0.45f))
			.Padding(FMargin(12, 8))[Content];
	}

	TAttribute<EVisibility> ShowWhen(TFunction<bool()> Condition)
	{
		return TAttribute<EVisibility>::CreateLambda([Condition = MoveTemp(Condition)]
		{
			return Condition() ? EVisibility::SelfHitTestInvisible : EVisibility::Collapsed;
		});
	}
}

void SPuzzleScreen::Construct(const FArguments& Args)
{
	Screen = Args._Screen;
	SetVisibility(EVisibility::SelfHitTestInvisible);

	FSlateFontInfo MarkerFont = FCoreStyle::GetDefaultFontStyle("Bold", 26);
	MarkerFont.OutlineSettings.OutlineSize = 2;
	HintMarker = MakeText(LOCTEXT("HintMarker", "이쪽"), 26);
	HintMarker->SetFont(MarkerFont);
	HintMarker->SetVisibility(EVisibility::Hidden);

	ChildSlot
	[
		SNew(SOverlay)
		.Visibility(EVisibility::SelfHitTestInvisible)
		+ SOverlay::Slot().HAlign(HAlign_Left).VAlign(VAlign_Top)[HintMarker.ToSharedRef()]
		+ SOverlay::Slot()[MakePlayingLayer(Args)]
		+ SOverlay::Slot()[MakeMenuLayer(Args)]
	];
}

TSharedRef<SWidget> SPuzzleScreen::MakePlayingLayer(const FArguments& Args)
{
	const TAttribute<bool> IsCleared = Args._IsCleared;
	const TAttribute<bool> IsFinaleDone = Args._IsFinaleDone;
	const TAttribute<bool> InPlay = TAttribute<bool>::CreateLambda([IsCleared] { return !IsCleared.Get(); });

	const TSharedRef<SHorizontalBox> Tools = SNew(SHorizontalBox).Visibility(EVisibility::SelfHitTestInvisible);
	const auto AddTool = [&Tools](const FText& Text, const FSimpleDelegate& Action, const TAttribute<bool>& Enabled)
	{
		Tools->AddSlot().AutoWidth().Padding(8, 0, 0, 0)[MakeButton(Text, 13, Action, Enabled)];
	};
	AddTool(LOCTEXT("FaceHoles", "구멍 보기 (Space)"), Args._OnFaceHoles, InPlay);
	AddTool(LOCTEXT("Hint", "힌트 (H)"), Args._OnHint, InPlay);
	AddTool(LOCTEXT("Undo", "되돌리기 (Z)"), Args._OnUndo, Args._CanUndo);
	AddTool(LOCTEXT("Reset", "이 단계 처음부터 (R)"), Args._OnReset, Args._CanReset);

	return SNew(SOverlay)
		.Visibility(ShowWhen([this] { return Screen.Get() == EPuzzleScreen::Playing; }))
		+ SOverlay::Slot().HAlign(HAlign_Left).VAlign(VAlign_Top).Padding(16)
		[
			OnPanel(MakeText(Args._PhaseText, 18))
		]
		+ SOverlay::Slot().HAlign(HAlign_Center).VAlign(VAlign_Top).Padding(24, 110)
		[
			MakeText(Args._NoticeText, 22)
		]
		+ SOverlay::Slot().HAlign(HAlign_Left).VAlign(VAlign_Bottom).Padding(16)
		[
			OnPanel(MakeText(LOCTEXT("Help", "큐브를 잡고 끌기  큐브 돌리기\nShift + 끌기  중력 돌리기\n우클릭 드래그  시점 돌리기\n휠  줌"), 12))
		]
		+ SOverlay::Slot().HAlign(HAlign_Right).VAlign(VAlign_Top).Padding(16)
		[
			MakeButton(LOCTEXT("Menu", "메뉴 (Esc)"), 13, Args._OnMenu)
		]
		+ SOverlay::Slot().HAlign(HAlign_Right).VAlign(VAlign_Bottom).Padding(16)[Tools]
		+ SOverlay::Slot().HAlign(HAlign_Center).VAlign(VAlign_Bottom).Padding(16, 90)
		[
			SNew(SBox)
			.Visibility(ShowWhen([IsFinaleDone] { return IsFinaleDone.Get(); }))
			[
				MakeButton(LOCTEXT("PlayAgain", "다시 하기"), 20, Args._OnRestart)
			]
		];
}

TSharedRef<SWidget> SPuzzleScreen::MakeMenuLayer(const FArguments& Args)
{
	const auto IsTitle = [this] { return Screen.Get() == EPuzzleScreen::Title; };
	const auto ByScreen = [IsTitle](const FText& Title, const FText& Paused)
	{
		return TAttribute<FText>::CreateLambda([=] { return IsTitle() ? Title : Paused; });
	};
	const TAttribute<float> Volume = Args._Volume;

	return SNew(SBorder)
		.Visibility_Lambda([this] { return Screen.Get() == EPuzzleScreen::Playing ? EVisibility::Collapsed : EVisibility::Visible; })
		.Cursor(EMouseCursor::Default)
		.BorderImage(FCoreStyle::Get().GetBrush("GenericWhiteBox"))
		.BorderBackgroundColor_Lambda([IsTitle] { return FLinearColor(0, 0, 0, IsTitle() ? 0.35f : 0.6f); })
		.HAlign(HAlign_Left)
		.VAlign(VAlign_Center)
		.Padding(FMargin(96, 0))
		[
			SNew(SVerticalBox)
			+ SVerticalBox::Slot().AutoHeight()
			[
				MakeText(ByScreen(LOCTEXT("Title", "중력 편향 공방"), LOCTEXT("Paused", "잠시 멈춤")), 48, Cream, TEXT("Bold"))
			]
			+ SVerticalBox::Slot().AutoHeight().Padding(4, 4, 0, 40)
			[
				MakeText(ByScreen(FText::AsCultureInvariant(TEXT("Inverted Architect")), FText::GetEmpty()), 18, Brass)
			]
			+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Left)
			[
				SNew(SBox)
				.WidthOverride(280)
				[
					SNew(SVerticalBox)
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 10)
					[
						MakeButton(ByScreen(LOCTEXT("Start", "시작"), LOCTEXT("Resume", "계속하기")), 20, Args._OnPlay)
					]
					+ SVerticalBox::Slot().AutoHeight()
					[
						SNew(SBox)
						.Padding(FMargin(0, 0, 0, 10))
						.Visibility(ShowWhen([IsTitle] { return !IsTitle(); }))
						[
							MakeButton(LOCTEXT("Restart", "1단계부터 다시"), 20, Args._OnRestart)
						]
					]
					+ SVerticalBox::Slot().AutoHeight()
					[
						MakeButton(LOCTEXT("Quit", "끝내기"), 20, Args._OnQuit)
					]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 32, 0, 6)
					[
						MakeText(TAttribute<FText>::CreateLambda([Volume]
						{
							return FText::Format(LOCTEXT("Volume", "소리 크기  {0}"), FText::AsPercent(Volume.Get()));
						}), 14, Cream)
					]
					+ SVerticalBox::Slot().AutoHeight()
					[
						SNew(SSlider)
						.Style(&GetSliderStyle())
						.IsFocusable(false)
						.Cursor(EMouseCursor::Hand)
						.SliderBarColor(Brass * 0.6f)
						.SliderHandleColor(Cream)
						.Value(Volume)
						.OnValueChanged(Args._OnVolumeChanged)
						.OnMouseCaptureEnd(Args._OnVolumeCommitted)
					]
				]
			]
		];
}

void SPuzzleScreen::SetHintMarker(const TOptional<FVector2D>& Pixel, const FLinearColor& Color)
{
	HintMarker->SetVisibility(Pixel ? EVisibility::HitTestInvisible : EVisibility::Hidden);
	if (Pixel)
	{
		const float Scale = FMath::Max(GetCachedGeometry().Scale, UE_KINDA_SMALL_NUMBER);
		HintMarker->SetColorAndOpacity(Color);
		HintMarker->SetRenderTransform(FSlateRenderTransform(FVector2f(Pixel.GetValue()) / Scale - FVector2f(HintMarker->GetDesiredSize()) * 0.5f));
	}
}

#undef LOCTEXT_NAMESPACE
