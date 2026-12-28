#include "UI/SPuzzleScreen.h"

#include "Brushes/SlateColorBrush.h"
#include "Brushes/SlateRoundedBoxBrush.h"
#include "Styling/CoreStyle.h"
#include "Styling/SlateTypes.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Input/SSlider.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SConstraintCanvas.h"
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

	ChildSlot
	[
		SNew(SOverlay)
		.Visibility(EVisibility::SelfHitTestInvisible)
		+ SOverlay::Slot()[MakePlayingLayer(Args)]
		+ SOverlay::Slot()[MakeShelfLayer(Args)]
		+ SOverlay::Slot()[MakeMenuLayer(Args)]
		+ SOverlay::Slot()
		[
			SNew(SBorder)
			.Visibility_Lambda([Fade = Args._Fade] { return Fade.Get() > 0 ? EVisibility::HitTestInvisible : EVisibility::Collapsed; })
			.BorderImage(FCoreStyle::Get().GetBrush("GenericWhiteBox"))
			.BorderBackgroundColor_Lambda([Fade = Args._Fade] { return FLinearColor(0, 0, 0, FMath::SmoothStep(0.f, 1.f, Fade.Get())); })
		]
	];
}

TSharedRef<SWidget> SPuzzleScreen::MakePlayingLayer(const FArguments& Args)
{
	const TAttribute<bool> IsCleared = Args._IsCleared;
	const TAttribute<bool> IsFinaleDone = Args._IsFinaleDone;
	const TAttribute<bool> HasNextCube = Args._HasNextCube;
	const TAttribute<bool> InPlay = TAttribute<bool>::CreateLambda([IsCleared] { return !IsCleared.Get(); });

	const TSharedRef<SHorizontalBox> Tools = SNew(SHorizontalBox).Visibility(EVisibility::SelfHitTestInvisible);
	const auto AddTool = [&Tools](const TAttribute<FText>& Text, const FSimpleDelegate& Action, const TAttribute<bool>& Enabled)
	{
		Tools->AddSlot().AutoWidth().Padding(8, 0, 0, 0)[MakeButton(Text, 13, Action, Enabled)];
	};
	if (Args._CanSolve)
	{
		AddTool(TAttribute<FText>::CreateLambda([IsSolving = Args._IsSolving]
		{
			return IsSolving.Get() ? LOCTEXT("StopSolve", "멈추기 (T)") : LOCTEXT("SolveSlowly", "천천히 풀기 (T)");
		}), Args._OnSolve, InPlay);
	}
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
			OnPanel(MakeText(LOCTEXT("Help", "큐브를 잡고 끌기  큐브 돌리기\n파란 화살표 끌기 (또는 Shift + 끌기)  중력 돌리기\n우클릭 드래그  시점 돌리기\n휠  줌"), 12))
		]
		+ SOverlay::Slot().HAlign(HAlign_Right).VAlign(VAlign_Top).Padding(16)
		[
			MakeButton(LOCTEXT("Menu", "메뉴 (Esc)"), 13, Args._OnMenu)
		]
		+ SOverlay::Slot().HAlign(HAlign_Right).VAlign(VAlign_Bottom).Padding(16)[Tools]
		// 오른쪽 아래 도구 단추와 겹치지 않게 한 줄 위에 둔다.
		+ SOverlay::Slot().HAlign(HAlign_Center).VAlign(VAlign_Bottom).Padding(16, 16, 16, 68)
		[
			SNew(SBox)
			.Visibility(ShowWhen([IsFinaleDone] { return IsFinaleDone.Get(); }))
			[
				SNew(SHorizontalBox)
				+ SHorizontalBox::Slot().AutoWidth()
				[
					MakeButton(LOCTEXT("PlayAgain", "다시 하기"), 20, Args._OnRestart)
				]
				+ SHorizontalBox::Slot().AutoWidth().Padding(12, 0, 0, 0)
				[
					MakeButton(LOCTEXT("ToShelf", "진열장 보기"), 20, Args._OnShelf)
				]
				+ SHorizontalBox::Slot().AutoWidth().Padding(12, 0, 0, 0)
				[
					SNew(SBox)
					.Visibility(ShowWhen([HasNextCube] { return HasNextCube.Get(); }))
					[
						MakeButton(LOCTEXT("NextCube", "다음 큐브"), 20, Args._OnNextCube)
					]
				]
			]
		];
}

TSharedRef<SWidget> SPuzzleScreen::MakeShelfLayer(const FArguments& Args)
{
	const TSharedRef<SConstraintCanvas> Labels = SNew(SConstraintCanvas).Visibility(EVisibility::HitTestInvisible);
	const auto AddLabel = [&Labels](TFunction<FVector2D(int32)> GetSpot, int32 Index, const TSharedRef<SWidget>& Label)
	{
		Labels->AddSlot()
			.Anchors(TAttribute<FAnchors>::CreateLambda([GetSpot = MoveTemp(GetSpot), Index]
			{
				const FVector2D Spot = GetSpot(Index);
				return FAnchors(Spot.X, Spot.Y);
			}))
			.Alignment(FVector2D(0.5, 0.5))
			.AutoSize(true)
			[Label];
	};
	// 풀지 않은 큐브는 어두운 이름표, 완성품은 놋쇠 이름표를 단다.
	static const FSlateRoundedBoxBrush RawPlate(FLinearColor(0.02f, 0.012f, 0.008f, 0.92f), 4.f, Brass * 0.3f, 1.f);
	static const FSlateRoundedBoxBrush DonePlate(FLinearColor(0.42f, 0.2f, 0.045f, 1.f), 4.f, FLinearColor(1.f, 0.68f, 0.3f), 1.f);
	static const FSlateRoundedBoxBrush HoverPlate(FLinearColor(0.8f, 0.42f, 0.1f, 1.f), 4.f, FLinearColor(1.f, 0.85f, 0.55f), 1.5f);
	const TAttribute<int32> Hovered = Args._HoveredCube;
	const TFunction<bool(int32)> IsDone = Args._IsCubeDone;
	const int32 NumCubes = Args._CubeNames.Num();
	for (int32 Index = 0; Index < NumCubes; ++Index)
	{
		const TSharedRef<STextBlock> Name = MakeText(Args._CubeNames[Index], 13, Cream);
		Name->SetColorAndOpacity(TAttribute<FSlateColor>::CreateLambda([Hovered, IsDone, Index]
		{
			return FSlateColor(IsDone(Index) || Hovered.Get() == Index ? FLinearColor(1.f, 0.95f, 0.85f) : Cream * 0.62f);
		}));
		AddLabel(Args._GetCubeSpot, Index, SNew(SBorder)
			.BorderImage_Lambda([Hovered, IsDone, Index]() -> const FSlateBrush*
			{
				return Hovered.Get() == Index ? &HoverPlate : IsDone(Index) ? &DonePlate : &RawPlate;
			})
			.Padding(FMargin(12, 3))[Name]);
	}
	const auto CountDone = [IsDone, Groups = Args._CubeGroups](int32 Group)
	{
		FIntPoint Count(0, 0);
		for (int32 Index = 0; Index < Groups.Num(); ++Index)
		{
			if (Group == INDEX_NONE || Groups[Index] == Group)
			{
				Count += FIntPoint(IsDone(Index) ? 1 : 0, 1);
			}
		}
		return Count;
	};
	for (int32 Group = 0; Group < Args._GroupNames.Num(); ++Group)
	{
		AddLabel(Args._GetGroupSpot, Group, SNew(SVerticalBox)
			+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center)[MakeText(Args._GroupNames[Group], 22, Cream, TEXT("Bold"))]
			+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(0, 2, 0, 0)
			[
				MakeText(TAttribute<FText>::CreateLambda([CountDone, Group]
				{
					const FIntPoint Count = CountDone(Group);
					return FText::Format(LOCTEXT("GroupDone", "{0} / {1}"), Count.X, Count.Y);
				}), 14, Brass)
			]);
	}

	return SNew(SOverlay)
		.Visibility(ShowWhen([this] { return Screen.Get() == EPuzzleScreen::Shelf; }))
		+ SOverlay::Slot()[Labels]
		+ SOverlay::Slot().HAlign(HAlign_Left).VAlign(VAlign_Top).Padding(28, 16)
		[
			SNew(SHorizontalBox)
			.Visibility(EVisibility::HitTestInvisible)
			+ SHorizontalBox::Slot().AutoWidth()[MakeText(LOCTEXT("Shelf", "진열장"), 26, Cream, TEXT("Bold"))]
			+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Bottom).Padding(16, 0, 0, 5)
			[
				MakeText(TAttribute<FText>::CreateLambda([CountDone]
				{
					const FIntPoint Count = CountDone(INDEX_NONE);
					return Count.X == Count.Y
						? LOCTEXT("ShelfFull", "모두 완성했습니다")
						: FText::Format(LOCTEXT("ShelfCount", "완성 {0} / {1}"), Count.X, Count.Y);
				}), 14, Brass)
			]
		]
		+ SOverlay::Slot().HAlign(HAlign_Right).VAlign(VAlign_Top).Padding(16)
		[
			MakeButton(LOCTEXT("BackToTitle", "처음으로 (Esc)"), 13, Args._OnTitle)
		];
}

TSharedRef<SWidget> SPuzzleScreen::MakeMenuLayer(const FArguments& Args)
{
	const auto IsTitle = [this] { return Screen.Get() == EPuzzleScreen::Title; };
	const auto OnlyWhen = [IsTitle](bool bTitle, const TSharedRef<SWidget>& Content) -> TSharedRef<SWidget>
	{
		return SNew(SBox)
			.Padding(FMargin(0, 0, 0, 10))
			.Visibility(ShowWhen([IsTitle, bTitle] { return IsTitle() == bTitle; }))[Content];
	};
	const auto ByScreen = [IsTitle](const FText& Title, const FText& Paused)
	{
		return TAttribute<FText>::CreateLambda([=] { return IsTitle() ? Title : Paused; });
	};
	const TAttribute<float> Volume = Args._Volume;
	const TAttribute<bool> IsFullscreen = Args._IsFullscreen;

	return SNew(SBorder)
		.Visibility_Lambda([this] { return Screen.Get() == EPuzzleScreen::Title || Screen.Get() == EPuzzleScreen::Paused ? EVisibility::Visible : EVisibility::Collapsed; })
		.Cursor(EMouseCursor::Default)
		.BorderImage(FCoreStyle::Get().GetBrush("GenericWhiteBox"))
		.BorderBackgroundColor_Lambda([IsTitle] { return FLinearColor(0, 0, 0, IsTitle() ? 0.35f : 0.6f); })
		.HAlign(HAlign_Left)
		.VAlign(VAlign_Center)
		.Padding(FMargin(96, 0))
		[
			SNew(SVerticalBox)
			+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 44)
			[
				MakeText(ByScreen(FText::AsCultureInvariant(TEXT("Inverted Architect")), LOCTEXT("Paused", "잠시 멈춤")), 48, Cream, TEXT("Bold"))
			]
			+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Left)
			[
				SNew(SBox)
				.WidthOverride(280)
				[
					SNew(SVerticalBox)
					+ SVerticalBox::Slot().AutoHeight()
					[
						OnlyWhen(true, MakeButton(LOCTEXT("Start", "시작"), 20, Args._OnShelf))
					]
					+ SVerticalBox::Slot().AutoHeight()[OnlyWhen(false, MakeButton(LOCTEXT("Resume", "계속하기"), 20, Args._OnPlay))]
					+ SVerticalBox::Slot().AutoHeight()[OnlyWhen(false, MakeButton(LOCTEXT("Restart", "1단계부터 다시"), 20, Args._OnRestart))]
					+ SVerticalBox::Slot().AutoHeight()[OnlyWhen(false, MakeButton(LOCTEXT("OtherCube", "다른 큐브 고르기"), 20, Args._OnShelf))]
					+ SVerticalBox::Slot().AutoHeight()
					[
						MakeButton(LOCTEXT("Quit", "끝내기"), 20, Args._OnQuit)
					]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 32, 0, 0)
					[
						SNew(SBox)
						.Visibility(Args._CanChangeWindow ? EVisibility::SelfHitTestInvisible : EVisibility::Collapsed)
						[
							MakeButton(TAttribute<FText>::CreateLambda([IsFullscreen]
							{
								return IsFullscreen.Get() ? LOCTEXT("Fullscreen", "화면  전체 화면") : LOCTEXT("Windowed", "화면  창 모드");
							}), 14, Args._OnToggleFullscreen)
						]
					]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 20, 0, 6)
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

#undef LOCTEXT_NAMESPACE
