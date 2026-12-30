#include "UI/SPuzzleScreen.h"

#include "Brushes/SlateColorBrush.h"
#include "Brushes/SlateRoundedBoxBrush.h"
#include "Engine/FontFace.h"
#include "Engine/Texture2D.h"
#include "Fonts/CompositeFont.h"
#include "Styling/CoreStyle.h"
#include "Styling/SlateTypes.h"
#include "UI/SPhaseBar.h"
#include "Widgets/Colors/SComplexGradient.h"
#include "Widgets/Images/SImage.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Input/SSlider.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SConstraintCanvas.h"
#include "Widgets/Layout/SScaleBox.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Text/STextBlock.h"

#define LOCTEXT_NAMESPACE "PuzzleScreen"

namespace
{
	const FLinearColor Brass(0.95f, 0.55f, 0.15f);
	const FLinearColor Cream(1.f, 0.9f, 0.75f);
	constexpr float LogoWidth = 880.f;

	const FLinearColor Engraved(0.03f, 0.012f, 0.003f);	// 황동판에 새긴 글자
	constexpr float FrameEdge = 13.f;	// T_UI_Frame의 테두리 선까지의 거리
	constexpr float PlateHeight = 28.f;
	constexpr double SwingSeconds = 3.0;	// 표지판이 흔들리다 멈출 때까지
	constexpr double SwingDegrees = 9.0;
	constexpr double AskSeconds = 3.0;	// 되물은 뒤 기다리는 시간
	constexpr float PanelGap = 9.f;		// 판을 화면 가장자리에서 떼는 거리. 판의 바깥 여백만큼 더 떨어져 보인다.


	TAttribute<EVisibility> ShowWhen(TFunction<bool()> Condition)
	{
		return TAttribute<EVisibility>::CreateLambda([Condition = MoveTemp(Condition)]
		{
			return Condition() ? EVisibility::SelfHitTestInvisible : EVisibility::Collapsed;
		});
	}

}

void SPuzzleScreen::MakeStyles(const FArguments& Args)
{
	OnSound = Args._OnSound;
	const TSharedRef<FStandaloneCompositeFont> Family = MakeShared<FStandaloneCompositeFont>();
	for (int32 Index = 0; Index < Args._Fonts.Num(); ++Index)
	{
		FTypefaceEntry& Entry = Family->DefaultTypeface.Fonts.Emplace_GetRef(FontNames[Index]);
		Entry.Font = FFontData(Args._Fonts[Index]);
	}
	Fonts = Family;
	// 늘어나지 않는 모서리의 폭(픽셀). 그림의 모양은 Tools/make_ui.js에 있다.
	const FVector2f Corners[NumArt] = {{16, 16}, {16, 16}, {16, 16}, {52, 52}, {18, 13}, {18, 13}, {18, 13}, {0, 0}, {0, 0}, {7, 7}, {4, 4}};	// 나머지는 늘리지 않는다.
	for (int32 Index = 0; Index < NumArt; ++Index)
	{
		UTexture2D* Texture = Args._Art.IsValidIndex(Index) ? Args._Art[Index] : nullptr;
		if (!Texture)
		{
			continue;
		}
		FSlateBrush& Brush = ArtBrushes[Index];
		const FVector2f Size(Texture->GetSizeX(), Texture->GetSizeY());
		Brush.SetResourceObject(Texture);
		Brush.ImageSize = FVector2D(Size);
		if (Corners[Index].X > 0)
		{
			Brush.DrawAs = ESlateBrushDrawType::Box;
			Brush.Margin = FMargin(Corners[Index].X / Size.X, Corners[Index].Y / Size.Y);
		}
	}
	// 또렷하게 보이도록 두 배로 그려 둔 그림
	for (int32 Index = Sign; Index < NumArt; ++Index)
	{
		ArtBrushes[Index].ImageSize = ArtBrushes[Index].GetImageSize() * 0.5f;
	}
	FSlateBrush Disabled = ArtBrushes[Button];
	Disabled.TintColor = FLinearColor(0.6f, 0.6f, 0.6f, 0.6f);
	ButtonStyle = FButtonStyle()
		.SetNormal(ArtBrushes[Button])
		.SetHovered(ArtBrushes[ButtonHot])
		.SetPressed(ArtBrushes[ButtonDown])
		.SetDisabled(Disabled)
		.SetNormalPadding(FMargin(0))
		.SetPressedPadding(FMargin(0, 1, 0, 0));
	BarBrush = FSlateRoundedBoxBrush(FLinearColor::White, 2.f);
	SliderStyle = FSliderStyle(FCoreStyle::Get().GetWidgetStyle<FSliderStyle>("Slider"))
		.SetNormalBarImage(BarBrush)
		.SetHoveredBarImage(BarBrush)
		.SetNormalThumbImage(ArtBrushes[Knob])
		.SetHoveredThumbImage(ArtBrushes[Knob])
		.SetBarThickness(4.f);
}

TSharedRef<STextBlock> SPuzzleScreen::MakeText(const TAttribute<FText>& Text, int32 Size, const FLinearColor& Color, const TCHAR* Typeface)
{
	return SNew(STextBlock)
		.Text(Text)
		.Font(FSlateFontInfo(Fonts, Size, Typeface))
		.ColorAndOpacity(Color)
		.ShadowOffset(FVector2D(1, 1))
		.Visibility(EVisibility::HitTestInvisible);
}
TSharedRef<SButton> SPuzzleScreen::MakeButton(const TAttribute<FText>& Text, int32 Size, const FSimpleDelegate& Action, const TAttribute<bool>& Enabled, EPuzzleUiSound Sound)
{
	return SNew(SButton)
		.ButtonStyle(&ButtonStyle)
		.IsFocusable(false)	// 키 입력은 계속 게임이 받는다.
		.IsEnabled(Enabled)
		.Cursor(EMouseCursor::Hand)
		.HAlign(HAlign_Center)
		.VAlign(VAlign_Center)
		.ContentPadding(FMargin(Size * 1.3f, Size * 0.55f))
		.OnHovered_Lambda([this, Enabled]
		{
			if (Enabled.Get())
			{
				OnSound.ExecuteIfBound(EPuzzleUiSound::Hover);
			}
		})
		.OnClicked_Lambda([this, Action, Sound]
		{
			OnSound.ExecuteIfBound(Sound);
			Action.ExecuteIfBound();
			return FReply::Handled();
		})
		[MakeText(Text, Size, Cream, Size >= 18 ? TEXT("Title") : TEXT("Bold"))];
}

TSharedRef<SWidget> SPuzzleScreen::OnPanel(const TSharedRef<SWidget>& Content, const FMargin& Inside)
{
	return SNew(SBorder)
		.Visibility(EVisibility::SelfHitTestInvisible)
		.BorderImage(&ArtBrushes[Frame])
		.Padding(Inside + FMargin(FrameEdge))[Content];
}

TSharedRef<SWidget> SPuzzleScreen::MakeWindowButtons(const FArguments& Args, int32 Size)
{
	return SNew(SBox)
		.Visibility(Args._CanChangeWindow ? EVisibility::SelfHitTestInvisible : EVisibility::Collapsed)
		[
			SNew(SVerticalBox)
			+ SVerticalBox::Slot().AutoHeight()
			[
				MakeButton(TAttribute<FText>::CreateLambda([IsFullscreen = Args._IsFullscreen]
				{
					return IsFullscreen.Get() ? LOCTEXT("Fullscreen", "화면  전체 화면") : LOCTEXT("Windowed", "화면  창 모드");
				}), Size, Args._OnToggleFullscreen)
			]
			+ SVerticalBox::Slot().AutoHeight().Padding(0, 10)
			[
				MakeButton(TAttribute<FText>::CreateLambda([Quality = Args._Quality]
				{
					const FText Names[] = {LOCTEXT("QualityLow", "낮음"), LOCTEXT("QualityMedium", "보통"), LOCTEXT("QualityHigh", "높음")};
					return FText::Format(LOCTEXT("Quality", "그래픽 품질  {0}"), Names[Quality.Get()]);
				}), Size, Args._OnNextQuality)
			]
			+ SVerticalBox::Slot().AutoHeight()
			[
				MakeButton(TAttribute<FText>::CreateLambda([FrameLimit = Args._FrameLimit]
				{
					return FrameLimit.Get() > 0 ? FText::Format(LOCTEXT("FrameLimit", "프레임 제한  {0}"), FrameLimit.Get()) : LOCTEXT("NoFrameLimit", "프레임 제한  모니터에 맞춤");
				}), Size, Args._OnNextFrameLimit)
			]
		];
}

TSharedRef<SWidget> SPuzzleScreen::MakeSign(int32 Group, const FText& Name, TFunction<bool()> IsShown, TFunction<FIntPoint()> Count)
{
	/** 보이기 시작한 때(초)와 마지막으로 보인 프레임. */
	struct FSwing
	{
		double Since = -100;
		uint64 SeenFrame = 0;
	};
	const TSharedRef<FSwing> Swing = MakeShared<FSwing>();
	const TAttribute<FSlateColor> MarkColor = TAttribute<FSlateColor>::CreateLambda([Count]
	{
		const FIntPoint Now = Count();
		return FSlateColor(Now.X == Now.Y ? FLinearColor::White : FLinearColor(0.42f, 0.4f, 0.38f));	// 다 완성하면 문양이 빛난다.
	});

	return SNew(SOverlay)
		.Visibility_Lambda([Swing, IsShown]
		{
			if (!IsShown())
			{
				return EVisibility::Hidden;
			}
			if (Swing->SeenFrame + 5 < GFrameCounter)
			{
				Swing->Since = FPlatformTime::Seconds();	// 한동안 안 보였으면 새로 걸린 것이다. 잠깐 멈칫한 것은 치지 않게 프레임으로 센다.
			}
			Swing->SeenFrame = GFrameCounter;
			return EVisibility::HitTestInvisible;
		})
		.RenderTransformPivot(FVector2D(0.5, 9.0 / 134.0))	// 못의 자리
		.RenderTransform_Lambda([Swing, Group]() -> TOptional<FSlateRenderTransform>
		{
			const double Time = FPlatformTime::Seconds() - Swing->Since;
			if (Time > SwingSeconds)
			{
				return {};
			}
			const double Left = FMath::Square(1.0 - Time / SwingSeconds);
			const double Degrees = SwingDegrees * Left * FMath::Cos(Time * (5.2 + 0.25 * Group)) * (Group % 2 ? -1.0 : 1.0);
			return FSlateRenderTransform(FQuat2D(static_cast<float>(FMath::DegreesToRadians(Degrees))));
		})
		+ SOverlay::Slot()[SNew(SImage).Image(&ArtBrushes[Sign])]
		+ SOverlay::Slot().HAlign(HAlign_Center).VAlign(VAlign_Top).Padding(0, 35, 0, 0)
		[
			SNew(SImage)
			.Image(&ArtBrushes[FMath::Min<int32>(FirstMark + Group, NumArt - 1)])
			.ColorAndOpacity(MarkColor)
		]
		+ SOverlay::Slot().HAlign(HAlign_Center).VAlign(VAlign_Top).Padding(0, 63, 0, 0)
		[
			// 영어 이름은 길어서, 판보다 넓으면 줄인다.
			SNew(SBox).MaxDesiredWidth(100).HeightOverride(30)
			[
				SNew(SScaleBox).Stretch(EStretch::ScaleToFit).StretchDirection(EStretchDirection::DownOnly)[MakeText(Name, 20, Cream, TEXT("Title"))]
			]
		]
		+ SOverlay::Slot().HAlign(HAlign_Center).VAlign(VAlign_Top).Padding(0, 100, 0, 0)
		[
			MakeText(TAttribute<FText>::CreateLambda([Count]
			{
				const FIntPoint Now = Count();
				return FText::Format(LOCTEXT("GroupDone", "{0} / {1}"), Now.X, Now.Y);
			}), 12, FLinearColor(1.f, 0.7f, 0.32f), TEXT("Bold"))
		];
}

TSharedRef<SWidget> SPuzzleScreen::MakeResetButton(const FArguments& Args)
{
	const auto IsAsking = [this] { return FPlatformTime::Seconds() - AskedTime < AskSeconds; };
	return SNew(SBox)
		.Visibility(Args._CanSolve ? EVisibility::SelfHitTestInvisible : EVisibility::Collapsed)
		[
			MakeButton(TAttribute<FText>::CreateLambda([this, IsAsking]
			{
				return IsAsking() ? LOCTEXT("ResetAsk", "한 번 더 누르면 모두 지웁니다")
					: FPlatformTime::Seconds() - ResetTime < AskSeconds ? LOCTEXT("ResetDone", "초기화했습니다")
					: LOCTEXT("ResetProgress", "진행 상황 초기화 (테스트)");
			}), 13, FSimpleDelegate::CreateLambda([this, IsAsking, OnReset = Args._OnResetProgress]
			{
				const double Now = FPlatformTime::Seconds();
				if (!IsAsking())
				{
					AskedTime = Now;
					return;
				}
				AskedTime = -AskSeconds;
				ResetTime = Now;
				OnReset.ExecuteIfBound();
			}))
		];
}

TSharedRef<SWidget> SPuzzleScreen::MakeVolume(const FText& Label, const TAttribute<float>& Volume, const TDelegate<void(float)>& OnChanged, const FSimpleDelegate& OnCommitted)
{
	return SNew(SVerticalBox)
		+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 8)
		[
			MakeText(TAttribute<FText>::CreateLambda([Label, Volume] { return FText::Format(Label, FText::AsPercent(Volume.Get())); }), 16, Cream)
		]
		+ SVerticalBox::Slot().AutoHeight()
		[
			SNew(SSlider)
			.Style(&SliderStyle)
			.IsFocusable(false)
			.Cursor(EMouseCursor::Hand)
			.SliderBarColor(Brass * 0.6f)
			.SliderHandleColor(FLinearColor::White)
			.Value(Volume)
			.OnValueChanged(OnChanged)
			.OnMouseCaptureEnd(OnCommitted)
		];
}

void SPuzzleScreen::Construct(const FArguments& Args)
{
	MakeStyles(Args);
	Screen = Args._Screen;
	IsSettingsOpen = Args._IsSettingsOpen;
	SetVisibility(EVisibility::SelfHitTestInvisible);

	ChildSlot
	[
		SNew(SOverlay)
		.Visibility(EVisibility::SelfHitTestInvisible)
		+ SOverlay::Slot()[MakePlayingLayer(Args)]
		+ SOverlay::Slot()[MakeShelfLayer(Args)]
		+ SOverlay::Slot()[MakeTitleLayer(Args)]
		+ SOverlay::Slot()[MakeMenuLayer(Args)]
		+ SOverlay::Slot()[MakeSettingsLayer(Args)]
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
	const TSharedRef<STextBlock> GoalText = MakeText(Args._GoalText, 18, Cream);
	GoalText->SetWrapTextAt(900.f);	// 영어 설명글은 길어서 두 줄이 되기도 한다.
	const TAttribute<bool> IsCleared = Args._IsCleared;
	const TAttribute<bool> IsFinaleDone = Args._IsFinaleDone;
	const TAttribute<bool> HasNextCube = Args._HasNextCube;
	const TAttribute<FText> Notice = Args._NoticeText;
	const TAttribute<bool> InPlay = TAttribute<bool>::CreateLambda([IsCleared] { return !IsCleared.Get(); });

	const TSharedRef<SHorizontalBox> Tools = SNew(SHorizontalBox).Visibility(EVisibility::SelfHitTestInvisible);
	const auto AddTool = [this, &Tools](const TAttribute<FText>& Text, const FSimpleDelegate& Action, const TAttribute<bool>& Enabled)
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

	// 조작 안내. 무엇을 하는지는 놋쇠색으로 적는다.
	const TSharedRef<SVerticalBox> Help = SNew(SVerticalBox).Visibility(EVisibility::HitTestInvisible);
	const TPair<FText, FText> HelpLines[] = {
		{LOCTEXT("HelpCube", "큐브 돌리기"), LOCTEXT("HelpCubeHow", "큐브를 잡고 끌기")},
		{LOCTEXT("HelpBias", "중력 돌리기"), LOCTEXT("HelpBiasHow", "파란 화살표 끌기, Shift + 끌기")},
		{LOCTEXT("HelpView", "시점 돌리기"), LOCTEXT("HelpViewHow", "오른쪽 단추로 끌기")},
		{LOCTEXT("HelpZoom", "줌"), LOCTEXT("HelpZoomHow", "휠")}
	};
	for (const TPair<FText, FText>& Line : HelpLines)
	{
		Help->AddSlot().AutoHeight().Padding(0, 1)
		[
			SNew(SHorizontalBox)
			+ SHorizontalBox::Slot().AutoWidth()[SNew(SBox).WidthOverride(104)[MakeText(Line.Key, 12, Brass)]]
			+ SHorizontalBox::Slot().AutoWidth()[MakeText(Line.Value, 12, Cream)]
		];
	}

	const auto MakeNotice = [this, Notice](const TAttribute<bool>& IsShown, float Right = 0.f)
	{
		return SNew(SBorder)
			.Visibility_Lambda([Notice, IsShown] { return Notice.Get().IsEmpty() || !IsShown.Get() ? EVisibility::Collapsed : EVisibility::HitTestInvisible; })
			.BorderImage(&ArtBrushes[Button])
			.Padding(FMargin(28 + Right, 9, 28 - Right, 15))	// 글자는 줄의 아래쪽에 놓이므로 그만큼 올려야 가운데로 보인다.
			[MakeText(Notice, 18, Cream)];
	};

	return SNew(SOverlay)
		.Visibility(ShowWhen([this] { return Screen.Get() == EPuzzleScreen::Playing; }))
		+ SOverlay::Slot().HAlign(HAlign_Left).VAlign(VAlign_Top).Padding(PanelGap)
		[
			SNew(SVerticalBox)
			.Visibility(EVisibility::SelfHitTestInvisible)
			+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Left)
			[
			OnPanel(SNew(SVerticalBox)
				.Visibility(EVisibility::HitTestInvisible)
				+ SVerticalBox::Slot().AutoHeight()
				[
					MakeText(Args._CubeName, 18, Cream, TEXT("Title"))
				]
				+ SVerticalBox::Slot().AutoHeight().Padding(0, 6, 0, 2)
				[
					SNew(SHorizontalBox)
					+ SHorizontalBox::Slot().AutoWidth()
					[
						SNew(SPhaseBar)
						.NumDone(Args._NumDone)
						.NumPhases(Args._NumPhases)
						.Track(&ArtBrushes[Track])
						.Fill(&ArtBrushes[Fill])
						.Lamp(&ArtBrushes[Lamp])
						.LampLit(&ArtBrushes[LampLit])
					]
					+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(14, 0, 0, 0)
					[
						MakeText(TAttribute<FText>::CreateLambda([Done = Args._NumDone, Num = Args._NumPhases]
						{
							return FText::AsPercent(static_cast<float>(Done.Get()) / FMath::Max(Num.Get(), 1));
						}), 14, Brass)
					]
				]
				+ SVerticalBox::Slot().AutoHeight().Padding(0, 4, 0, 0)
				[
					SNew(SBox)
					.Visibility(ShowWhen([Goal = Args._GoalText] { return !Goal.Get().IsEmpty(); }))
					[GoalText]
				])
			]
			// 푸는 동안의 알림은 설명글을 가리지 않게 그 아래에 붙인다.
			+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Left).Padding(9, 6, 0, 0)[MakeNotice(InPlay)]
		]
		+ SOverlay::Slot().HAlign(HAlign_Center).VAlign(VAlign_Top).Padding(24, 110)
		[
			MakeNotice(IsCleared, 2.f)	// 느낌표 뒤의 빈 폭만큼 오른쪽으로 민다.
		]
		+ SOverlay::Slot().HAlign(HAlign_Left).VAlign(VAlign_Bottom).Padding(PanelGap)
		[
			OnPanel(Help)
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
					MakeButton(TAttribute<FText>::CreateLambda([HasNewShelf = Args._HasNewShelf]
					{
						return HasNewShelf.Get() ? LOCTEXT("ToNewShelf", "새 선반 열러 가기") : LOCTEXT("ToShelf", "진열장 보기");
					}), 20, Args._OnShelf)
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
	const TAttribute<int32> Hovered = Args._HoveredCube;
	const TFunction<bool(int32)> IsDone = Args._IsCubeDone;
	const int32 NumCubes = Args._CubeNames.Num();
	for (int32 Index = 0; Index < NumCubes; ++Index)
	{
		// 풀지 않은 큐브는 어두운 쇠판, 완성품은 글자를 새긴 황동판을 단다.
		const auto OnBrass = [Hovered, IsDone, Index] { return IsDone(Index) || Hovered.Get() == Index; };
		const TSharedRef<STextBlock> Name = MakeText(Args._CubeNames[Index], 13, Cream, TEXT("Bold"));
		Name->SetColorAndOpacity(TAttribute<FSlateColor>::CreateLambda([OnBrass] { return FSlateColor(OnBrass() ? Engraved : Cream * 0.62f); }));
		Name->SetShadowColorAndOpacity(TAttribute<FLinearColor>::CreateLambda([OnBrass] { return OnBrass() ? FLinearColor(1.f, 0.85f, 0.5f, 0.45f) : FLinearColor(0, 0, 0, 0.6f); }));
		AddLabel(Args._GetCubeSpot, Index, SNew(SBox)
			.HeightOverride(PlateHeight)
			.Visibility_Lambda([IsShown = Args._IsCubeShown, Index] { return IsShown(Index) ? EVisibility::HitTestInvisible : EVisibility::Hidden; })
			[
				SNew(SBorder)
				.BorderImage_Lambda([this, Hovered, IsDone, Index]() -> const FSlateBrush*
				{
					return &ArtBrushes[Hovered.Get() == Index ? PlateHot : IsDone(Index) ? Plate : PlateDark];
				})
				.VAlign(VAlign_Center)
				.Padding(FMargin(21, 1, 21, 0))[Name]
			]);
	}
	const TFunction<bool(int32)> IsOpen = Args._IsGroupShown;
	const auto CountDone = [IsDone, IsOpen, Groups = Args._CubeGroups](int32 Group)
	{
		FIntPoint Count(0, 0);
		for (int32 Index = 0; Index < Groups.Num(); ++Index)
		{
			if (Group == INDEX_NONE ? IsOpen(Groups[Index]) : Groups[Index] == Group)	// 아직 없는 선반은 세지 않는다.
			{
				Count += FIntPoint(IsDone(Index) ? 1 : 0, 1);
			}
		}
		return Count;
	};
	for (int32 Group = 0; Group < Args._GroupNames.Num(); ++Group)
	{
		AddLabel(Args._GetGroupSpot, Group, MakeSign(Group, Args._GroupNames[Group], [IsOpen, Group] { return IsOpen(Group); }, [CountDone, Group] { return CountDone(Group); }));
	}

	const TArray<FText> Names = Args._GroupNames;
	// 마지막으로 열린 묶음. 다 열렸으면 INDEX_NONE이다.
	const auto GetLastOpen = [IsOpen, Num = Names.Num()]
	{
		int32 Last = 0;
		while (Last < Num && IsOpen(Last))
		{
			++Last;
		}
		return Last < Num ? Last - 1 : INDEX_NONE;
	};
	const TAttribute<bool> HasNewShelf = Args._HasNewShelf;
	const auto GetNews = Args._GetNews;

	return SNew(SOverlay)
		.Visibility(ShowWhen([this] { return Screen.Get() == EPuzzleScreen::Shelf; }))
		+ SOverlay::Slot()[Labels]
		+ SOverlay::Slot().HAlign(HAlign_Left).VAlign(VAlign_Top).Padding(PanelGap)
		[
			OnPanel(SNew(SHorizontalBox)
				.Visibility(EVisibility::HitTestInvisible)
				+ SHorizontalBox::Slot().AutoWidth()[MakeText(LOCTEXT("Shelf", "진열장"), 23, Cream, TEXT("Title"))]
				+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Bottom).Padding(14, 0, 0, 3)
				[
					MakeText(TAttribute<FText>::CreateLambda([CountDone, GetLastOpen]
					{
						const FIntPoint Count = CountDone(INDEX_NONE);
						return Count.X == Count.Y && GetLastOpen() == INDEX_NONE
							? LOCTEXT("ShelfFull", "모두 완성했습니다")
							: FText::Format(LOCTEXT("ShelfCount", "완성 {0} / {1}"), Count.X, Count.Y);
					}), 14, Brass)
				], FMargin(16, 7))
		]
		// 다음 선반을 여는 방법. 열리는 동안에는 감춘다.
		+ SOverlay::Slot().HAlign(HAlign_Center).VAlign(VAlign_Bottom).Padding(0, 0, 0, 14)
		[
			SNew(SBox)
			.Visibility_Lambda([CountDone, HasNewShelf]
			{
				const FIntPoint Count = CountDone(INDEX_NONE);
				return Count.X < Count.Y && !HasNewShelf.Get() ? EVisibility::HitTestInvisible : EVisibility::Collapsed;
			})
			[
				MakeText(TAttribute<FText>::CreateLambda([GetLastOpen, Names]
				{
					const int32 Last = GetLastOpen();
					return Last == INDEX_NONE
						? LOCTEXT("CubeLocked", "큐브를 완성하면 다음 큐브가 나타납니다")
						: FText::Format(LOCTEXT("ShelfLocked", "큐브를 완성하면 다음 큐브가, '{0}' 선반을 다 채우면 새 선반이 나타납니다"), Names[Last]);
				}), 16, Cream)
			]
		]
		+ SOverlay::Slot().HAlign(HAlign_Center).VAlign(VAlign_Top).Padding(PanelGap)
		[
			SNew(SBorder)
			.Visibility(EVisibility::HitTestInvisible)
			.BorderImage(FCoreStyle::Get().GetBrush("NoBorder"))
			.Padding(0)
			.ColorAndOpacity_Lambda([GetNews] { float Alpha = 0; GetNews(Alpha); return FLinearColor(1, 1, 1, Alpha); })
			[
				OnPanel(SNew(SVerticalBox)
					+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center)[MakeText(LOCTEXT("ShelfOpened", "새 선반이 열렸습니다"), 15, Brass)]
					+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(0, 4, 0, 6)
					[
						MakeText(TAttribute<FText>::CreateLambda([GetNews, Names]
						{
							float Alpha = 0;
							const int32 Group = GetNews(Alpha);
							return Names.IsValidIndex(Group) ? Names[Group] : FText::GetEmpty();
						}), 32, Cream, TEXT("Title"))
					]
					+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center)[SNew(SImage).Image(&ArtBrushes[Rule])], FMargin(26, 14))
			]
		]
		+ SOverlay::Slot().HAlign(HAlign_Right).VAlign(VAlign_Top).Padding(16)
		[
			MakeButton(LOCTEXT("BackToTitle", "처음으로 (Esc)"), 13, Args._OnTitle, true, EPuzzleUiSound::Back)
		];
}

TSharedRef<SWidget> SPuzzleScreen::MakeTitleLayer(const FArguments& Args)
{
	// 왼쪽은 로고와 단추가 읽히게 어둡고, 완성품이 놓인 오른쪽으로 갈수록 걷힌다.
	const FLinearColor Shade(0.004f, 0.002f, 0.001f);
	const TArray<FLinearColor> Shades = {Shade.CopyWithNewOpacity(0.94f), Shade.CopyWithNewOpacity(0.9f), Shade.CopyWithNewOpacity(0.62f), Shade.CopyWithNewOpacity(0.12f), Shade.CopyWithNewOpacity(0.f), Shade.CopyWithNewOpacity(0.f)};
	if (Args._Logo)
	{
		LogoBrush.SetResourceObject(Args._Logo);
		LogoBrush.ImageSize = FVector2D(Args._Logo->GetSizeX(), Args._Logo->GetSizeY()) * (LogoWidth / Args._Logo->GetSizeX());
	}
	constexpr float Left = 72.f;
	constexpr float Inset = 44.f;	// 로고의 테두리가 시작하는 곳에 단추를 맞춘다.

	return SNew(SOverlay)
		.Visibility_Lambda([this] { return Screen.Get() == EPuzzleScreen::Title ? EVisibility::Visible : EVisibility::Collapsed; })
		.Cursor(EMouseCursor::Default)
		+ SOverlay::Slot()
		[
			SNew(SComplexGradient)
			.Visibility(EVisibility::HitTestInvisible)
			.GradientColors(Shades)
			.HasAlphaBackground(false)
			.Orientation(Orient_Vertical)
		]
		+ SOverlay::Slot().HAlign(HAlign_Left).VAlign(VAlign_Center).Padding(Left, 0, 0, 60)
		[
			SNew(SVerticalBox)
			+ SVerticalBox::Slot().AutoHeight()
			[
				SNew(SImage).Image(&LogoBrush).Visibility(EVisibility::HitTestInvisible)
			]
			+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Left).Padding(Inset, 44, 0, 0)
			[
				SNew(SBox).WidthOverride(340)[MakeButton(LOCTEXT("Start", "시작"), 26, Args._OnShelf)]
			]
			+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Left).Padding(Inset, 14, 0, 0)
			[
				SNew(SBox).WidthOverride(340)[MakeButton(LOCTEXT("Settings", "설정"), 18, Args._OnSettings)]
			]
			+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Left).Padding(Inset, 14, 0, 0)
			[
				SNew(SBox).WidthOverride(340)[MakeButton(LOCTEXT("Quit", "끝내기"), 18, Args._OnQuit)]
			]
		]
		+ SOverlay::Slot().HAlign(HAlign_Left).VAlign(VAlign_Bottom).Padding(Left + Inset, 0, 0, 44)
		[
			MakeResetButton(Args)
		];
}

TSharedRef<SWidget> SPuzzleScreen::MakeMenuLayer(const FArguments& Args)
{
	const TSharedRef<SVerticalBox> Buttons = SNew(SVerticalBox);
	const auto AddButton = [this, &Buttons](const FText& Text, const FSimpleDelegate& Action, EPuzzleUiSound Sound = EPuzzleUiSound::Click)
	{
		Buttons->AddSlot().AutoHeight().Padding(0, 0, 0, 10)[MakeButton(Text, 19, Action, true, Sound)];
	};
	AddButton(LOCTEXT("Resume", "계속하기"), Args._OnPlay, EPuzzleUiSound::Back);
	AddButton(LOCTEXT("Restart", "1단계부터 다시"), Args._OnRestart);
	AddButton(LOCTEXT("OtherCube", "다른 큐브 고르기"), Args._OnShelf);
	AddButton(LOCTEXT("Settings", "설정"), Args._OnSettings);
	AddButton(LOCTEXT("Quit", "끝내기"), Args._OnQuit);

	return SNew(SBorder)
		.Visibility_Lambda([this] { return Screen.Get() == EPuzzleScreen::Paused && !IsSettingsOpen.Get() ? EVisibility::Visible : EVisibility::Collapsed; })
		.Cursor(EMouseCursor::Default)
		.BorderImage(FCoreStyle::Get().GetBrush("GenericWhiteBox"))
		.BorderBackgroundColor(FLinearColor(0, 0, 0, 0.5f))
		.HAlign(HAlign_Left)
		.VAlign(VAlign_Center)
		.Padding(FMargin(96, 0))
		[
			OnPanel(SNew(SVerticalBox)
				+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center)
				[
					MakeText(LOCTEXT("Paused", "잠시 멈춤"), 34, Cream, TEXT("Title"))
				]
				+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(0, 10, 0, 22)
				[
					SNew(SImage).Image(&ArtBrushes[Rule]).Visibility(EVisibility::HitTestInvisible)
				]
				+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center)
				[
					SNew(SBox).WidthOverride(320)[Buttons]
				], FMargin(40, 30))
		];
}

TSharedRef<SWidget> SPuzzleScreen::MakeSettingsLayer(const FArguments& Args)
{
	return SNew(SBorder)
		.Visibility_Lambda([this] { return IsSettingsOpen.Get() ? EVisibility::Visible : EVisibility::Collapsed; })
		.Cursor(EMouseCursor::Default)
		.BorderImage(FCoreStyle::Get().GetBrush("GenericWhiteBox"))
		.BorderBackgroundColor(FLinearColor(0, 0, 0, 0.6f))
		.HAlign(HAlign_Center)
		.VAlign(VAlign_Center)
		[
			OnPanel(SNew(SBox).WidthOverride(360)
			[
				SNew(SVerticalBox)
				+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center)[MakeText(LOCTEXT("Settings", "설정"), 34, Cream, TEXT("Title"))]
				+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(0, 10, 0, 22)
				[
					SNew(SImage).Image(&ArtBrushes[Rule]).Visibility(EVisibility::HitTestInvisible)
				]
				+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 14)
				[
					MakeVolume(LOCTEXT("MusicVolume", "음악  {0}"), Args._MusicVolume, Args._OnMusicVolumeChanged, Args._OnMusicVolumeCommitted)
				]
				+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 24)
				[
					MakeVolume(LOCTEXT("EffectVolume", "효과음  {0}"), Args._EffectVolume, Args._OnEffectVolumeChanged, Args._OnEffectVolumeCommitted)
				]
				+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 10)
				[
					MakeButton(LOCTEXT("Language", "언어  한국어"), 16, Args._OnToggleLanguage)
				]
				+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 10)
				[
					MakeButton(TAttribute<FText>::CreateLambda([AreGoalsShown = Args._AreGoalsShown]
					{
						return AreGoalsShown.Get() ? LOCTEXT("GoalsOn", "단계 설명글  켜짐") : LOCTEXT("GoalsOff", "단계 설명글  꺼짐");
					}), 16, Args._OnToggleGoals)
				]
				+ SVerticalBox::Slot().AutoHeight()[MakeWindowButtons(Args, 16)]
				+ SVerticalBox::Slot().AutoHeight().Padding(0, 26, 0, 0)
				[
					MakeButton(LOCTEXT("CloseSettings", "돌아가기 (Esc)"), 19, Args._OnCloseSettings, true, EPuzzleUiSound::Back)
				]
			], FMargin(40, 30))
		];
}

#undef LOCTEXT_NAMESPACE
