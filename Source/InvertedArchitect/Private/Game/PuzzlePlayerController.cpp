#include "Game/PuzzlePlayerController.h"

#include "Engine/Engine.h"
#include "Engine/FontFace.h"
#include "Engine/GameViewportClient.h"
#include "Engine/Texture2D.h"
#include "Game/GravityCubeManager.h"
#include "Game/PuzzleCameraPawn.h"
#include "Game/PuzzleCube.h"
#include "Game/ShelfSet.h"
#include "Game/WorkshopSet.h"
#include "GameFramework/GameUserSettings.h"
#include "HAL/IConsoleManager.h"
#include "Internationalization/Culture.h"
#include "Internationalization/Internationalization.h"
#include "Internationalization/TextLocalizationManager.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetInternationalizationLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Misc/ConfigCacheIni.h"
#include "Sound/SoundBase.h"
#include "UI/SPuzzleScreen.h"
#include "UObject/ConstructorHelpers.h"

#define LOCTEXT_NAMESPACE "PuzzleHud"

namespace
{
	const TCHAR* SettingsSection = TEXT("InvertedArchitect.Settings");
	const TCHAR* OldVolumeKey = TEXT("Volume");	// 음악과 효과음을 나누기 전에 저장한 크기
	const TCHAR* MusicVolumeKey = TEXT("MusicVolume");
	const TCHAR* EffectVolumeKey = TEXT("EffectVolume");
	const TCHAR* ShowGoalsKey = TEXT("ShowGoals");
	const TCHAR* LanguageKey = TEXT("Language");
	const TCHAR* OpenRowsKey = TEXT("OpenShelves");
	constexpr double ShowcaseSpeed = 10.0;
	constexpr float FadeSeconds = 0.3f;
	// 자동 풀이의 빠르기(초). 돌리는 동안의 시간은 세지 않는다.
	constexpr float SolveShowSeconds = 1.3f;	// 기울여 보여주는 시간
	constexpr float SolveRestSeconds = 0.6f;	// 돌린 뒤 쉬는 시간
	constexpr float SolvePhaseSeconds = 1.8f;	// 다음 단계의 구멍으로 시점이 도는 시간
	// 끝까지 풀 때는 기울여 보여주지 않고 바로 돌린다.
	constexpr float SolveAllRestSeconds = 0.1f;
	constexpr float SolveAllPhaseSeconds = 0.8f;

	FString DoneKey(int32 Index)
	{
		return FString(TEXT("Done.")) + GetPuzzleCubes()[Index].Key;
	}

	// 고를 수 있는 프레임 제한. 0은 제한 없이 모니터의 주사율에 맞춘다.
	constexpr int32 FrameLimits[] = {30, 60, 120, 0};

	// 품질마다 그리는 해상도의 한계(16:9 화면의 세로 줄 수). 0이면 엔진이 화면 크기에 맞춰 정한 대로 둔다.
	constexpr float MaxRenderLines[] = {600.f, 720.f, 0.f};

	constexpr double ShowcasePitch = -12.0;
	constexpr double WindowRatio = 0.75;		// 창 모드의 크기. 모니터에 들어가는 16:9의 비율.
	constexpr float OrbitDegreesPerUnit = 2.5f;
	constexpr float TitleOrbitSpeed = 6.f;		// 시작 화면에서 도는 속도 (도/초).
	constexpr double TitleSide = 0.42;			// 시작 화면에서 탁자가 놓이는 자리. 0이 가운데, 1이 오른쪽 끝이다.
	constexpr double TitleBack = 70.0;			// 시작 화면에서 더 물러나는 거리.
	constexpr double GrabDeadZone = 16.0;		// 이만큼 끌어야 돌릴 방향을 정한다. 픽셀은 모두 720p 기준이다.
	constexpr double GrabDecideDistance = 36.0;	// 대각선이라 애매해도 여기까지 끌면 가까운 쪽으로 정한다.
	constexpr double GrabLockDegrees = 15.0;	// 이보다 덜 돌렸으면 끄는 방향을 바꿀 수 있다.
	constexpr double GrabSwitchStrictness = 2.2;	// 한번 정한 방향은 확실히 다른 쪽으로 끌어야 바뀐다.
	// 비스듬히 보이는 면에서 너무 빨리 돌거나, 가까운 모서리에서 한참 끌어야 하지 않게 한다.
	constexpr double MinPixelsPerRadian = 120.0;
	constexpr double MaxPixelsPerRadian = 170.0;
}

APuzzlePlayerController::APuzzlePlayerController()
{
	static ConstructorHelpers::FObjectFinder<UTexture2D> LogoFinder(TEXT("/Game/Textures/T_Logo.T_Logo"));
	Logo = LogoFinder.Object;
	for (const TCHAR* Name : {TEXT("NanumGothic-Regular"), TEXT("NanumGothic-Bold"), TEXT("NanumMyeongjo-ExtraBold")})
	{
		UiFonts.Add(ConstructorHelpers::FObjectFinder<UFontFace>(*FString::Printf(TEXT("/Game/Fonts/%s.%s"), Name, Name)).Object);
	}
	for (const TCHAR* Name : SPuzzleScreen::ArtNames)
	{
		UiArt.Add(ConstructorHelpers::FObjectFinder<UTexture2D>(*FString::Printf(TEXT("/Game/Textures/%s.%s"), Name, Name)).Object);
	}
	for (const TCHAR* Name : {TEXT("S_UI_Hover"), TEXT("S_UI_Click"), TEXT("S_UI_Back"), TEXT("S_UI_Touch"), TEXT("S_UI_Pick")})
	{
		UiSounds.Add(ConstructorHelpers::FObjectFinder<USoundBase>(*FString::Printf(TEXT("/Game/Audio/%s.%s"), Name, Name)).Object);
	}
}

void APuzzlePlayerController::BeginPlay()
{
	Super::BeginPlay();

	Cube = Cast<AGravityCubeManager>(UGameplayStatics::GetActorOfClass(this, AGravityCubeManager::StaticClass()));
	Shelf = Cast<AShelfSet>(UGameplayStatics::GetActorOfClass(this, AShelfSet::StaticClass()));

	SetShowMouseCursor(true);
	FInputModeGameAndUI Mode;
	Mode.SetHideCursorDuringCapture(false);	// 잡고 끄는 손이 계속 보여야 한다.
	SetInputMode(Mode);

	GConfig->GetFloat(SettingsSection, OldVolumeKey, MusicVolume, GGameUserSettingsIni);
	EffectVolume = MusicVolume;
	GConfig->GetFloat(SettingsSection, MusicVolumeKey, MusicVolume, GGameUserSettingsIni);
	GConfig->GetFloat(SettingsSection, EffectVolumeKey, EffectVolume, GGameUserSettingsIni);
	SetMusicVolume(MusicVolume);
	SetEffectVolume(EffectVolume);
	GConfig->GetBool(SettingsSection, ShowGoalsKey, bShowGoals, GGameUserSettingsIni);
	ApplyRenderLimit();
	// 고른 적이 없으면 컴퓨터의 언어를 따르고, 번역이 없는 언어면 영어로 보여준다.
	// 에디터의 글자는 영어로 둘 때가 많아, 에디터 안에서는 에디터의 언어 대신 컴퓨터의 언어를 본다.
	const FInternationalization& International = FInternationalization::Get();
	const FCultureRef Preferred = GIsEditor ? International.GetDefaultLanguage() : International.GetCurrentLanguage();
	Language = Preferred->GetTwoLetterISOLanguageName() == TEXT("ko") ? TEXT("ko") : TEXT("en");
	GConfig->GetString(SettingsSection, LanguageKey, Language, GGameUserSettingsIni);
	ApplyLanguage();

	TArray<FText> CubeNames;
	TArray<int32> CubeGroups;
	for (const FPuzzleCube& Each : GetPuzzleCubes())
	{
		bool bDone = false;
		GConfig->GetBool(SettingsSection, *DoneKey(CubeNames.Num()), bDone, GGameUserSettingsIni);
		if (bDone)
		{
			DoneCubes.Add(CubeNames.Num());
		}
		CubeNames.Add(Each.Name);
		CubeGroups.Add(static_cast<int32>(Each.Theme));
	}
	GConfig->GetInt(SettingsSection, OpenRowsKey, SavedRows, GGameUserSettingsIni);
	SavedRows = FMath::Clamp(SavedRows, 1, CountOpenThemes(DoneCubes));
	Shelf->SetOpenRows(SavedRows);
	Shelf->SetOpenCubes(FindOpenCubes(DoneCubes), true);
	Shelf->SetDone(DoneCubes);
	ShowTitleModel();

	const auto SessionState = [this](bool (FPuzzleSession::*Query)() const)
	{
		return TAttribute<bool>::CreateWeakLambda(this, [this, Query] { return Cube && (Cube->GetSession().*Query)(); });
	};
	Hud = SNew(SPuzzleScreen)
		.Logo(Logo)
		.Art(TArray<UTexture2D*>(ObjectPtrDecay(UiArt)))
		.Fonts(TArray<UFontFace*>(ObjectPtrDecay(UiFonts)))
		.OnSound(TDelegate<void(EPuzzleUiSound)>::CreateUObject(this, &APuzzlePlayerController::PlayUiSound))
		.Screen_Lambda([this] { return Screen; })
		.CubeName_Lambda([this] { return Cube ? GetPuzzleCubes()[Cube->GetCubeIndex()].Name : FText::GetEmpty(); })
		.NumDone_Lambda([this] { return Cube ? Cube->GetSession().GetState().CurrentPhase : 0; })
		.NumPhases_Lambda([this] { return Cube ? Cube->GetSession().GetLevel().NumPhases : 1; })
		.OnResetProgress_UObject(this, &APuzzlePlayerController::ResetProgress)
		.GoalText_UObject(this, &APuzzlePlayerController::GetGoalText)
		.NoticeText_UObject(this, &APuzzlePlayerController::GetNoticeText)
		.CanUndo(SessionState(&FPuzzleSession::CanUndo))
		.CanReset(SessionState(&FPuzzleSession::CanResetPhase))
		.IsCleared(SessionState(&FPuzzleSession::IsCleared))
		.IsFinaleDone_Lambda([this] { return Cube && Cube->IsFinaleDone(); })
		.MusicVolume_Lambda([this] { return MusicVolume; })
		.EffectVolume_Lambda([this] { return EffectVolume; })
		.IsFullscreen_UObject(this, &APuzzlePlayerController::IsFullscreen)
		.CanChangeWindow(!GIsEditor)
		.OnToggleFullscreen_UObject(this, &APuzzlePlayerController::ToggleFullscreen)
		.Quality_UObject(this, &APuzzlePlayerController::GetQuality)
		.OnNextQuality_UObject(this, &APuzzlePlayerController::NextQuality)
		.FrameLimit_UObject(this, &APuzzlePlayerController::GetFrameLimit)
		.OnNextFrameLimit_UObject(this, &APuzzlePlayerController::NextFrameLimit)
		.IsSettingsOpen_Lambda([this] { return bSettingsOpen; })
		.OnSettings_Lambda([this] { bSettingsOpen = true; })
		.OnCloseSettings_Lambda([this] { bSettingsOpen = false; })
		.AreGoalsShown_Lambda([this] { return bShowGoals; })
		.OnToggleGoals_UObject(this, &APuzzlePlayerController::ToggleGoals)
		.CubeNames(CubeNames)
		.CubeGroups(CubeGroups)
		.GroupNames({LOCTEXT("Workshop", "공방"), LOCTEXT("Nature", "자연"), LOCTEXT("Sea", "바다"), LOCTEXT("Space", "외계"), LOCTEXT("Candy", "과자")})
		.IsCubeDone([this](int32 Index) { return IsCubeDone(Index); })
		.HasNextCube_UObject(this, &APuzzlePlayerController::HasNextCube)
		.HasNewShelf_UObject(this, &APuzzlePlayerController::HasNewShelf)
		.IsCubeShown([this](int32 Index) { return Shelf->IsCubeShown(Index); })
		.IsGroupShown([this](int32 Index) { return Shelf->IsRowShown(Index); })
		.GetNews([this](float& OutAlpha) { return Shelf->GetNewRow(OutAlpha); })
		.HoveredCube_Lambda([this] { return HoveredCube; })
		.GetCubeSpot([this](int32 Index) { return GetScreenSpot(Shelf->GetLabelPlace(Index)); })
		.GetGroupSpot([this](int32 Index) { return GetScreenSpot(Shelf->GetSignPlace(Index)); })
		.Fade_Lambda([this] { return Fade; })
		.OnShelf_Lambda([this] { FadeTo([this] { OpenShelf(); }); })
		.OnNextCube_UObject(this, &APuzzlePlayerController::PlayNextCube)
		.OnTitle_Lambda([this] { FadeTo([this] { OpenTitle(); }); })
		.OnPlay_UObject(this, &APuzzlePlayerController::Play)
		.OnRestart_UObject(this, &APuzzlePlayerController::Restart)
		.OnQuit_UObject(this, &APuzzlePlayerController::Quit)
		.OnMenu_UObject(this, &APuzzlePlayerController::OpenMenu)
		.OnFaceHoles_UObject(this, &APuzzlePlayerController::FaceHoles)
		.OnHint_UObject(this, &APuzzlePlayerController::ShowHint)
		.CanSolve(!UE_BUILD_SHIPPING)
		.IsSolving_Lambda([this] { return bSolving; })
		.OnSolve_Lambda([this] { ToggleSolve(IsInputKeyDown(EKeys::LeftShift) || IsInputKeyDown(EKeys::RightShift)); })
		.OnUndo_UObject(this, &APuzzlePlayerController::Undo)
		.OnReset_UObject(this, &APuzzlePlayerController::ResetPhase)
		.OnMusicVolumeChanged_UObject(this, &APuzzlePlayerController::SetMusicVolume)
		.OnMusicVolumeCommitted_UObject(this, &APuzzlePlayerController::SaveVolume)
		.OnEffectVolumeChanged_UObject(this, &APuzzlePlayerController::SetEffectVolume)
		.OnEffectVolumeCommitted_UObject(this, &APuzzlePlayerController::SaveEffectVolume)
		.OnToggleLanguage_UObject(this, &APuzzlePlayerController::ToggleLanguage);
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

	TickFade(DeltaTime);
	// 엔진의 전환은 창을 모니터만 하게 만들어서 DefaultInput.ini에서 끄고 직접 바꾼다.
	const bool bAlt = IsInputKeyDown(EKeys::LeftAlt) || IsInputKeyDown(EKeys::RightAlt);
	if (!GIsEditor && (WasInputKeyJustPressed(EKeys::F11) || (bAlt && WasInputKeyJustPressed(EKeys::Enter))))
	{
		ToggleFullscreen();
	}
	const AGravityCubeManager* OnTable = TitleModel ? TitleModel : Cube;
	if (AWorkshopSet* Workshop = Cast<AWorkshopSet>(UGameplayStatics::GetActorOfClass(this, AWorkshopSet::StaticClass())))
	{
		Workshop->SetTheme(GetPuzzleCubes()[OnTable->GetCubeIndex()].Theme);
	}
	Showcase = TitleModel ? 1.0 : FMath::FInterpTo(Showcase, Cube->GetShowcaseAlpha(), static_cast<double>(DeltaTime), ShowcaseSpeed);
	Aside = Screen == EPuzzleScreen::Title ? 1.0 : FMath::FInterpTo(Aside, 0.0, static_cast<double>(DeltaTime), ShowcaseSpeed);
	CameraPawn->SetAside(TitleSide * Aside, TitleBack * Aside);
	CameraPawn->SetShowcase(Showcase, OnTable->GetShowcaseDistance(), OnTable->GetShowcaseHeight());
	Cube->SetTicking(Screen == EPuzzleScreen::Playing || Screen == EPuzzleScreen::Paused);
	if (Cube->IsFinaleDone() && !IsCubeDone(Cube->GetCubeIndex()))
	{
		MarkCubeDone();
	}
	if (PendingSwitch)
	{
		return;	// 화면이 바뀌는 동안에는 조작을 받지 않는다.
	}
	if (bSettingsOpen && WasInputKeyJustPressed(EKeys::Escape))
	{
		PlayUiSound(EPuzzleUiSound::Back);
		bSettingsOpen = false;
	}
	else if (WasInputKeyJustPressed(EKeys::Escape) && Screen != EPuzzleScreen::Title)
	{
		PlayUiSound(Screen == EPuzzleScreen::Playing ? EPuzzleUiSound::Click : EPuzzleUiSound::Back);
		if (Screen == EPuzzleScreen::Shelf)
		{
			FadeTo([this] { OpenTitle(); });
			return;
		}
		if (Screen == EPuzzleScreen::Paused)
		{
			Play();
		}
		else
		{
			OpenMenu();
		}
	}
	if (Screen == EPuzzleScreen::Shelf)
	{
		TickShelf();
		return;
	}
	if (Screen != EPuzzleScreen::Playing)
	{
		// 시작 화면에서는 시점이 천천히 돌며 공방을 보여준다.
		CameraPawn->SetLookingAround(Screen == EPuzzleScreen::Title);
		if (Screen == EPuzzleScreen::Title)
		{
			CameraPawn->Orbit(TitleOrbitSpeed * DeltaTime, TitleModel ? ShowcasePitch - CameraPawn->GetView().Pitch : 0.0);	// 완성품은 앞에서 본다.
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
		LookedAroundPhase = Cube->GetSession().GetState().CurrentPhase;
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

	UpdateMoveViews(*CameraPawn);
	const int32 Phase = Cube->GetSession().GetState().CurrentPhase;
	if (Phase != FacedPhase && Cube->IsIdle() && !bLookAround)
	{
		FacedPhase = Phase;
		// 새 단계는 늘 위에서 내려다보며 시작한다. 밑면은 Space를 눌렀을 때만 올려다본다.
		CameraPawn->SetView(Cube->GetSession().IsCleared()
			? FRotator(ShowcasePitch, CameraPawn->GetView().Yaw, 0)	// 완성품은 앞에서 본다.
			: CameraPawn->FindViewFromAbove([this](const FVector& ViewLocation)
			{
				// 채울 구멍이 똑같이 잘 보이면, 아직 잠긴 철문도 보이는 쪽에서 시작한다.
				return Cube->GetHiddenSlotScore(ViewLocation) * 10 + Cube->GetHiddenHatchScore(ViewLocation);
			}));
		bGrabbed = false;	// 시점이 도는 동안 잡고 있던 손에 큐브가 딸려 돌지 않게 한다.
	}
	if (WasInputKeyJustPressed(EKeys::SpaceBar))
	{
		FaceHoles();
	}
	const double ControlYaw = CameraPawn->GetControlYaw();
	UpdateGrab(bShift, ControlYaw);
	if (bGrabbed)
	{
		StopSolve();	// 직접 잡으면 자동 풀이를 멈춘다.
	}
	Cube->SetBiasPreview(bGrabBias);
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
#if !UE_BUILD_SHIPPING
	if (WasInputKeyJustPressed(EKeys::T))
	{
		ToggleSolve(bShift);
	}
	TickSolve(DeltaTime);
#endif
}

void APuzzlePlayerController::UpdateMoveViews(APuzzleCameraPawn& CameraPawn)
{
	const int32 Count = Cube->GetSession().GetUndoCount();
	while (MoveViews.Num() < Count)
	{
		MoveViews.Add(CameraPawn.GetView());
	}
	if (MoveViews.Num() > Count)
	{
		// 처음부터 다시 하는 중이면 구멍 쪽으로 새로 맞춘다.
		if (FacedPhase != INDEX_NONE)
		{
			CameraPawn.SetView(MoveViews[Count]);
			FacedPhase = Cube->GetSession().GetState().CurrentPhase;
		}
		MoveViews.SetNum(Count);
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
		FVector Origin, Direction, Normal;
		const bool bHasRay = bHasMouse && DeprojectScreenPositionToWorld(Mouse.X, Mouse.Y, Origin, Direction);
		bGrabBias = bTurnBias || (bHasRay && Cube->TraceBiasArrow(Origin, Direction));
		CurrentMouseCursor = bGrabBias || (bHasRay && Cube->TraceCube(Origin, Direction, Normal)) ? EMouseCursor::GrabHand : EMouseCursor::Default;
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
		if (bGrabBias && !Cube->CheckBiasUsable())
		{
			bGrabbed = false;
			return;
		}
		const bool bDecide = !GrabTurn && Drag.Size() >= GrabDecideDistance;
		const FVector Center = Cube->GetActorLocation();
		// 면의 어디를 잡아도 같은 느낌이 들도록 면 가운데를 기준으로 고른다. 중력은 화살표가 손을 따라간다.
		// 이 방향을 축으로 도는 회전은 면이 맴돌거나 화살표가 그대로여서 뺀다.
		const FVector Axis = bGrabBias ? Cube->GetBiasAxis() : GrabNormal;
		const TOptional<FPuzzleDragTurn> Found = FPuzzleOrientation::FindDragTurn(Cube->GetFaceCenter(Axis), Drag, CameraYawDegrees, {Axis}, [this, &Center](const FVector& Point)
		{
			FVector2D Screen = FVector2D::ZeroVector;
			ProjectWorldLocationToScreen(Center + Point, Screen);
			return Screen;
		}, GrabTurn ? GrabSwitchStrictness : bDecide ? 0.0 : 1.0);
		const bool bSameAxis = Found && GrabTurn && (Found->Turn == GrabTurn->Turn || Found->Turn == FPuzzleOrientation::Opposite(GrabTurn->Turn));
		if (Found && !bSameAxis)
		{
			GrabTurn = Found;
			if (bDecide)
			{
				// 비스듬히 끌었어도 그 방향 그대로 손을 온전히 따라가게 한다.
				GrabTurn->ScreenPerRadian = Drag.GetSafeNormal() * Found->ScreenPerRadian.Size();
			}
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
	FVector Origin, Direction;
	const bool bHasRay = DeprojectScreenPositionToWorld(Mouse.X, Mouse.Y, Origin, Direction);
	bGrabBias = bTurnBias || (bHasRay && Cube->TraceBiasArrow(Origin, Direction));
	bGrabbed = bGrabBias || (bHasRay && Cube->TraceCube(Origin, Direction, GrabNormal));	// Shift를 누르면 어디서 끌어도 된다.
	GrabMouse = Mouse;
}

void APuzzlePlayerController::Play()
{
	LeaveShelf();
	if (Screen == EPuzzleScreen::Title)
	{
		HideTitleModel();
		FacedPhase = INDEX_NONE;
		LookedAroundPhase = INDEX_NONE;
	}
	Screen = EPuzzleScreen::Playing;
}

void APuzzlePlayerController::PlayCube(int32 Index)
{
	StopSolve();
	LeaveShelf();
	APuzzleCameraPawn* CameraPawn = GetPawn<APuzzleCameraPawn>();
	const bool bOther = Cube->GetCubeIndex() != Index;
	// 다시 풀던 중이면 그대로 이어 간다.
	const bool bFinished = IsCubeDone(Index) && (bOther || (!Cube->GetSession().IsCleared() && !Cube->GetSession().CanUndo()));
	if (bOther || bFinished)
	{
		ChangeCube(Index);
		if (CameraPawn)
		{
			CameraPawn->ResetShowcaseZoom();
		}
	}
	if (bFinished && CameraPawn)
	{
		Cube->ShowFinished(CameraPawn->GetView().Yaw);
		Showcase = 1;
	}
	FacedPhase = INDEX_NONE;
	LookedAroundPhase = INDEX_NONE;
	Screen = EPuzzleScreen::Playing;
}

void APuzzlePlayerController::ChangeCube(int32 Index)
{
	const double OldDistance = Cube->GetPlayDistance();
	Cube->Destroy();
	Cube = GetWorld()->SpawnActorDeferred<AGravityCubeManager>(AGravityCubeManager::StaticClass(), FTransform::Identity);
	Cube->SetCubeIndex(Index);
	Cube->FinishSpawning(FTransform::Identity);
	Cube->SetVolume(MusicVolume, EffectVolume);
	if (APuzzleCameraPawn* CameraPawn = GetPawn<APuzzleCameraPawn>())
	{
		CameraPawn->StepBack(Cube->GetPlayDistance() - OldDistance);	// 긴 큐브는 더 물러나서 본다. 휠로 맞춘 만큼은 남는다.
	}
	MoveViews.Reset();
	bGrabbed = false;
}

void APuzzlePlayerController::ResetProgress()
{
	for (int32 Index = 0; Index < GetPuzzleCubes().Num(); ++Index)
	{
		GConfig->RemoveKey(SettingsSection, *DoneKey(Index), GGameUserSettingsIni);
	}
	GConfig->RemoveKey(SettingsSection, OpenRowsKey, GGameUserSettingsIni);
	GConfig->Flush(false, GGameUserSettingsIni);

	bPretending = false;
	SavedRows = 1;
	DoneCubes.Reset();
	Shelf->SetOpenRows(SavedRows);
	Shelf->SetOpenCubes(FindOpenCubes(DoneCubes), true);
	Shelf->SetDone(DoneCubes);
	HideTitleModel();
	ChangeCube(0);	// 완성된 채로 두면 곧바로 다시 완성으로 기록된다.
}

bool APuzzlePlayerController::HasNextCube() const
{
	const int32 Next = Cube ? Cube->GetCubeIndex() + 1 : INDEX_NONE;
	return GetPuzzleCubes().IsValidIndex(Next) && FindOpenCubes(DoneCubes).Contains(Next) && static_cast<int32>(GetPuzzleCubes()[Next].Theme) < Shelf->GetOpenRows();
}

bool APuzzlePlayerController::HasNewShelf() const
{
	return CountOpenThemes(DoneCubes) > Shelf->GetOpenRows();
}

void APuzzlePlayerController::SaveOpenRows()
{
	if (Shelf->GetOpenRows() != SavedRows && !bPretending)
	{
		SavedRows = Shelf->GetOpenRows();
		GConfig->SetInt(SettingsSection, OpenRowsKey, SavedRows, GGameUserSettingsIni);
		GConfig->Flush(false, GGameUserSettingsIni);
	}
}

void APuzzlePlayerController::PlayUiSound(EPuzzleUiSound Sound) const
{
	UGameplayStatics::PlaySound2D(this, UiSounds[static_cast<int32>(Sound)], EffectVolume);
}

void APuzzlePlayerController::PlayNextCube()
{
	PlayCube(Cube->GetCubeIndex() + 1);
}

void APuzzlePlayerController::OpenTitle()
{
	LeaveShelf();
	OpenMenu();
	Screen = EPuzzleScreen::Title;
	ShowTitleModel();
}

void APuzzlePlayerController::ShowTitleModel(int32 Index)
{
	HideTitleModel();
	if (DoneCubes.IsEmpty())
	{
		return;
	}
	const FTransform Place = FTransform::Identity;
	TitleModel = GetWorld()->SpawnActorDeferred<AGravityCubeManager>(AGravityCubeManager::StaticClass(), Place);
	TitleModel->SetCubeIndex(Index != INDEX_NONE ? Index : DoneCubes.Array()[FMath::RandHelper(DoneCubes.Num())]);
	TitleModel->SetExhibit(0, FVector::XAxisVector);
	TitleModel->FinishSpawning(Place);
	TitleModel->FinishExhibit(false);
	TitleModel->SetActorLocation(FVector(0, 0, AWorkshopSet::TableTop - TitleModel->GetExhibitBox(true).Min.Z));
	SetTableCubeShown(false);
	if (AWorkshopSet* Workshop = Cast<AWorkshopSet>(UGameplayStatics::GetActorOfClass(this, AWorkshopSet::StaticClass())))
	{
		// 방을 바꾸는 큐브를 풀다 나왔어도 시작 화면은 늘 공방이다.
		Workshop->SetDim(0);
		Workshop->SetAway(0);
		Workshop->PushDown(0);
		Workshop->SetSwallowed(false);
	}
}

void APuzzlePlayerController::HideTitleModel()
{
	if (TitleModel)
	{
		TitleModel->Destroy();
		TitleModel = nullptr;
		SetTableCubeShown(true);
	}
}

void APuzzlePlayerController::SetTableCubeShown(bool bShown)
{
	Cube->SetActorTickEnabled(bShown);
	Cube->SetActorHiddenInGame(!bShown);
}

void APuzzlePlayerController::OpenShelf()
{
	StopSolve();
	HideTitleModel();
	OpenMenu();
	Screen = EPuzzleScreen::Shelf;
	// 탁자의 큐브는 하던 그대로 멈춰 둔다. 음악은 이어진다.
	SetTableCubeShown(false);
	if (AWorkshopSet* Workshop = Cast<AWorkshopSet>(UGameplayStatics::GetActorOfClass(this, AWorkshopSet::StaticClass())))
	{
		Workshop->SetDim(0);	// 하늘빛은 진열장도 함께 쓴다. 큐브가 다시 움직이면 제 밝기로 돌아간다.
	}
	Shelf->SetDone(DoneCubes);
	Shelf->SetUnlockedRows(CountOpenThemes(DoneCubes));
	Shelf->SetOpenCubes(FindOpenCubes(DoneCubes), false);
	Shelf->SetShown(true);
	SetViewTarget(Shelf);
}

void APuzzlePlayerController::LeaveShelf()
{
	if (Screen != EPuzzleScreen::Shelf)
	{
		return;
	}
	HoveredCube = INDEX_NONE;
	CurrentMouseCursor = EMouseCursor::Default;
	Shelf->SetShown(false);
	SaveOpenRows();
	SetTableCubeShown(true);
	SetViewTarget(GetPawn());
}

void APuzzlePlayerController::TickShelf()
{
	FVector2D Mouse;
	FVector Origin, Direction;
	const bool bHasRay = GetMousePosition(Mouse.X, Mouse.Y) && DeprojectScreenPositionToWorld(Mouse.X, Mouse.Y, Origin, Direction);
	const int32 Before = HoveredCube;
	HoveredCube = bHasRay ? Shelf->FindCube(Origin, Direction) : INDEX_NONE;
	if (HoveredCube != Before && HoveredCube != INDEX_NONE)
	{
		PlayUiSound(EPuzzleUiSound::Touch);
	}
	SaveOpenRows();
	Shelf->SetHovered(HoveredCube);
	CurrentMouseCursor = HoveredCube != INDEX_NONE ? EMouseCursor::Hand : EMouseCursor::Default;
	if (HoveredCube != INDEX_NONE && WasInputKeyJustPressed(EKeys::LeftMouseButton))
	{
		PlayUiSound(EPuzzleUiSound::Pick);
		if (HoveredCube != Cube->GetCubeIndex())
		{
			Cube->FadeMusicAway();	// 화면이 어두워지기 시작할 때부터 줄인다.
		}
		FadeTo([this, Index = HoveredCube] { PlayCube(Index); });
	}
}

void APuzzlePlayerController::FadeTo(TFunction<void()> Switch)
{
	if (!PendingSwitch)
	{
		PendingSwitch = MoveTemp(Switch);
	}
}

void APuzzlePlayerController::TickFade(float DeltaTime)
{
	const float Step = FMath::Min(DeltaTime, 0.05f) / FadeSeconds;	// 바꾸느라 걸린 시간은 세지 않는다.
	Fade = FMath::Clamp(Fade + (PendingSwitch ? Step : -Step), 0.f, 1.f);
	if (PendingSwitch && Fade >= 1.f)
	{
		const TFunction<void()> Switch = MoveTemp(PendingSwitch);
		PendingSwitch = nullptr;
		Switch();
	}
}

FVector2D APuzzlePlayerController::GetScreenSpot(const FVector& Location) const
{
	int32 Width = 0;
	int32 Height = 0;
	GetViewportSize(Width, Height);
	FVector2D Spot(-1, -1);
	if (!ProjectWorldLocationToScreen(Location, Spot, true) || Width <= 0 || Height <= 0)
	{
		return FVector2D(-1, -1);
	}
	return Spot / FVector2D(Width, Height);
}

#if !UE_BUILD_SHIPPING
void APuzzlePlayerController::PretendDone(int32 Count)
{
	bPretending = true;
	DoneCubes.Reset();
	for (int32 Index = 0; Index < FMath::Min(Count, GetPuzzleCubes().Num()); ++Index)
	{
		DoneCubes.Add(Index);
	}
	// 마지막 하나로 새로 나오는 큐브와 선반은 진열장에서 나타나는 것을 보여준다.
	TSet<int32> Before = DoneCubes;
	Before.Remove(DoneCubes.Num() - 1);
	Shelf->SetOpenRows(CountOpenThemes(Before));
	Shelf->SetOpenCubes(FindOpenCubes(Before), true);
	Shelf->SetUnlockedRows(CountOpenThemes(DoneCubes));
	Shelf->SetOpenCubes(FindOpenCubes(DoneCubes), false);
	Shelf->SetDone(DoneCubes);
	if (Screen == EPuzzleScreen::Title)
	{
		ShowTitleModel(DoneCubes.Num() - 1);
	}
}
#endif

void APuzzlePlayerController::MarkCubeDone()
{
	const int32 Index = Cube->GetCubeIndex();
	DoneCubes.Add(Index);
	GConfig->SetBool(SettingsSection, *DoneKey(Index), true, GGameUserSettingsIni);
	GConfig->Flush(false, GGameUserSettingsIni);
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
	StopSolve();
	FacedPhase = INDEX_NONE;
	LookedAroundPhase = INDEX_NONE;
	Cube->RequestRestart();
	Play();
}

void APuzzlePlayerController::Quit()
{
	UKismetSystemLibrary::QuitGame(this, this, EQuitPreference::Quit, false);
}

void APuzzlePlayerController::Undo()
{
	StopSolve();
	Cube->RequestUndo();
}

void APuzzlePlayerController::ResetPhase()
{
	StopSolve();
	Cube->RequestReset();
}

void APuzzlePlayerController::SetMusicVolume(float NewVolume)
{
	MusicVolume = FMath::Clamp(NewVolume, 0.f, 1.f);
	if (Cube)
	{
		Cube->SetVolume(MusicVolume, EffectVolume);
	}
}

void APuzzlePlayerController::SetEffectVolume(float NewVolume)
{
	EffectVolume = FMath::Clamp(NewVolume, 0.f, 1.f);
	Shelf->SetVolume(EffectVolume);
	if (Cube)
	{
		Cube->SetVolume(MusicVolume, EffectVolume);
	}
}

void APuzzlePlayerController::SaveVolume()
{
	GConfig->SetFloat(SettingsSection, MusicVolumeKey, MusicVolume, GGameUserSettingsIni);
	GConfig->SetFloat(SettingsSection, EffectVolumeKey, EffectVolume, GGameUserSettingsIni);
	GConfig->Flush(false, GGameUserSettingsIni);
}

void APuzzlePlayerController::SaveEffectVolume()
{
	SaveVolume();
	Cube->PlayVolumeSample();
}

void APuzzlePlayerController::ToggleLanguage()
{
	Language = Language == TEXT("ko") ? TEXT("en") : TEXT("ko");
	GConfig->SetString(SettingsSection, LanguageKey, *Language, GGameUserSettingsIni);
	GConfig->Flush(false, GGameUserSettingsIni);
	ApplyLanguage();
}

void APuzzlePlayerController::ApplyLanguage() const
{
#if WITH_EDITOR
	if (GIsEditor)
	{
		// 에디터 안에서 언어를 바꾸면 게임이 아니라 에디터의 글자가 바뀐다. 플레이를 멈추면 에디터가 되돌린다.
		FTextLocalizationManager::Get().EnableGameLocalizationPreview(Language);
		return;
	}
#endif
	UKismetInternationalizationLibrary::SetCurrentLanguageAndLocale(Language, true);
}

void APuzzlePlayerController::ToggleGoals()
{
	bShowGoals = !bShowGoals;
	GConfig->SetBool(SettingsSection, ShowGoalsKey, bShowGoals, GGameUserSettingsIni);
	GConfig->Flush(false, GGameUserSettingsIni);
}

bool APuzzlePlayerController::IsFullscreen() const
{
	// 실행 옵션으로도 정해지므로 저장된 설정이 아니라 지금 창을 본다.
	const UGameViewportClient* Client = GetWorld()->GetGameViewport();
	return Client && Client->Viewport && Client->Viewport->GetWindowMode() != EWindowMode::Windowed;
}

void APuzzlePlayerController::ToggleFullscreen()
{
	UGameUserSettings* Settings = GEngine->GetGameUserSettings();
	const FIntPoint Desktop = Settings->GetDesktopResolution();
	if (IsFullscreen())
	{
		const double Height = FMath::Min(Desktop.Y, Desktop.X * 9 / 16) * WindowRatio;
		Settings->SetFullscreenMode(EWindowMode::Windowed);
		Settings->SetScreenResolution(FIntPoint(FMath::RoundToInt32(Height * 16 / 9), FMath::RoundToInt32(Height)));
	}
	else
	{
		Settings->SetFullscreenMode(EWindowMode::WindowedFullscreen);
		Settings->SetScreenResolution(Desktop);
	}
	Settings->ApplyResolutionSettings(false);
	Settings->ConfirmVideoMode();
	Settings->SaveSettings();
}

int32 APuzzlePlayerController::GetQuality() const
{
	// 세 품질은 전역 조명의 단계가 서로 다르다.
	return FMath::Clamp(GEngine->GetGameUserSettings()->GetGlobalIlluminationQuality() - 1, 0, 2);
}

void APuzzlePlayerController::NextQuality()
{
	const int32 Quality = (GetQuality() + 1) % 3;
	UGameUserSettings* Settings = GEngine->GetGameUserSettings();
	Settings->SetOverallScalabilityLevel(Quality + 1);
	// 텍스처와 그림자는 가벼운 편이고, 단계를 낮추면 로고가 흐려지거나 그림자가 깨질 수 있어 덜 낮춘다.
	Settings->SetTextureQuality(3);
	Settings->SetShadowQuality(FMath::Max(Quality + 1, 2));
	// 0이면 엔진이 화면 크기에 맞는 해상도를 고른다. 다른 값을 한 번 쓰면 엔진이 0으로 되돌리지 못하므로,
	// 품질마다 다른 비율은 ApplyRenderLimit에서 정한다.
	Settings->SetResolutionScaleValueEx(0.f);
	Settings->ApplyNonResolutionSettings();
	Settings->SaveSettings();
	ApplyRenderLimit();
}

void APuzzlePlayerController::ApplyRenderLimit() const
{
	if (GIsEditor)
	{
		return;	// 에디터의 화면까지 바꾸지 않는다.
	}
	if (IConsoleVariable* Limit = IConsoleManager::Get().FindConsoleVariable(TEXT("r.ScreenPercentage.MaxResolution")))
	{
		Limit->Set(MaxRenderLines[GetQuality()], ECVF_SetByGameSetting);
	}
}

int32 APuzzlePlayerController::GetFrameLimit() const
{
	return FMath::RoundToInt32(GEngine->GetGameUserSettings()->GetFrameRateLimit());
}

void APuzzlePlayerController::NextFrameLimit()
{
	const int32 Next = (MakeArrayView(FrameLimits).Find(GetFrameLimit()) + 1) % UE_ARRAY_COUNT(FrameLimits);
	UGameUserSettings* Settings = GEngine->GetGameUserSettings();
	Settings->SetFrameRateLimit(FrameLimits[Next]);
	Settings->ApplyNonResolutionSettings();
	Settings->SaveSettings();
}

void APuzzlePlayerController::FaceHoles()
{
	APuzzleCameraPawn* CameraPawn = GetPawn<APuzzleCameraPawn>();
	if (const TOptional<FRotator> View = AreHolesOpposite() ? CameraPawn->GetOppositeView() : FindViewToHoles(true))
	{
		LookedAroundPhase = Cube->GetSession().GetState().CurrentPhase;
		CameraPawn->SetView(View.GetValue());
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

bool APuzzlePlayerController::AreHolesOpposite() const
{
	return Cube->GetHiddenSlotScore(GetPawn<APuzzleCameraPawn>()->GetViewLocation()) >= 2 && !Cube->HasSlotFacingFloor() && !FindViewToHoles(false);
}

void APuzzlePlayerController::ShowHint()
{
	StopSolve();
	const TArray<FPuzzleMove> Moves = Cube->FindSolution();
	if (!Moves.IsEmpty())
	{
		DemonstrateMove(Moves[0], Moves[0].Kind == EPuzzleMoveKind::RotateBias
			? LOCTEXT("HintBias", "힌트: 파란 화살표를 지금 움직이는 쪽으로 끌어 보세요")
			: LOCTEXT("HintCube", "힌트: 큐브를 지금 기울어지는 쪽으로 돌려 보세요"));
	}
}

bool APuzzlePlayerController::DemonstrateMove(const FPuzzleMove& Move, const FText& Text)
{
	const double CameraYawDegrees = GetPawn<APuzzleCameraPawn>()->GetControlYaw();
	const TOptional<EPuzzleTurn> Turn = FPuzzleOrientation::FindTurn(Move, Cube->GetSession().GetState().BiasDir, Cube->GetCubeRotation(), CameraYawDegrees);
	if (Turn)
	{
		Cube->ShowTurnDemo(Text, Turn.GetValue(), Move.Kind == EPuzzleMoveKind::RotateBias, CameraYawDegrees);
	}
	return Turn.IsSet();
}

void APuzzlePlayerController::ToggleSolve(bool bAll)
{
	if (bSolving)
	{
		StopSolve();
	}
	else if (Cube && !Cube->GetSession().IsCleared())
	{
		bSolving = true;
		bSolveAll = bAll;
	}
}

void APuzzlePlayerController::StopSolve()
{
	bSolving = false;
	bSolveShown = false;
	SolveMoves.Reset();
	SolveNext = 0;
	SolveWait = 0;
}

void APuzzlePlayerController::TickSolve(float DeltaTime)
{
	if (!bSolving || !Cube->IsIdle())
	{
		return;
	}
	const bool bPhaseDone = !SolveMoves.IsEmpty() && SolveNext == SolveMoves.Num();
	if (Cube->GetSession().IsCleared() || (bPhaseDone && !bSolveAll))
	{
		StopSolve();
		return;
	}
	SolveWait -= DeltaTime;
	if (SolveWait > 0)
	{
		return;
	}
	if (SolveNext == SolveMoves.Num())
	{
		SolveMoves = Cube->FindSolution();
		SolveNext = 0;
		if (SolveMoves.IsEmpty())
		{
			StopSolve();
			return;
		}
	}
	const FPuzzleMove Move = SolveMoves[SolveNext];
	if (!bSolveShown && !bSolveAll)
	{
		bSolveShown = true;
		SolveWait = SolveShowSeconds;
		if (!DemonstrateMove(Move, GetSolveText()))
		{
			StopSolve();
		}
		return;
	}
	const double CameraYawDegrees = GetPawn<APuzzleCameraPawn>()->GetControlYaw();	// 보여주는 동안 시점을 돌렸을 수 있다.
	if (const TOptional<EPuzzleTurn> Turn = FPuzzleOrientation::FindTurn(Move, Cube->GetSession().GetState().BiasDir, Cube->GetCubeRotation(), CameraYawDegrees))
	{
		Cube->RequestTurn(Turn.GetValue(), Move.Kind == EPuzzleMoveKind::RotateBias, CameraYawDegrees);
	}
	bSolveShown = false;
	++SolveNext;
	const bool bLast = SolveNext == SolveMoves.Num();
	SolveWait = bSolveAll
		? (bLast ? SolveAllPhaseSeconds : SolveAllRestSeconds)
		: (bLast ? SolvePhaseSeconds : SolveRestSeconds);
}

FText APuzzlePlayerController::GetSolveText() const
{
	if (SolveMoves.IsEmpty())
	{
		return LOCTEXT("SolveStart", "자동 풀이");
	}
	// 돌리는 동안에는 방금 둔 수를 보여준다.
	const int32 Shown = bSolveShown ? SolveNext : FMath::Max(SolveNext - 1, 0);
	return FText::Format(LOCTEXT("Solve", "자동 풀이  {0} / {1}  {2}"), Shown + 1, SolveMoves.Num(), SolveMoves[Shown].Kind == EPuzzleMoveKind::RotateBias
		? LOCTEXT("SolveBias", "중력 돌리기")
		: LOCTEXT("SolveCube", "큐브 돌리기"));
}

FText APuzzlePlayerController::GetGoalText() const
{
	if (!bShowGoals || !Cube || Cube->GetSession().IsCleared())
	{
		return FText::GetEmpty();
	}
	const TArray<FText>& Goals = GetPuzzleCubes()[Cube->GetCubeIndex()].Goals;
	const int32 Phase = Cube->GetSession().GetState().CurrentPhase;
	return Goals.IsValidIndex(Phase) ? Goals[Phase] : FText::GetEmpty();
}

FText APuzzlePlayerController::GetNoticeText() const
{
	if (!Cube)
	{
		return FText::GetEmpty();
	}
	if (bSolving)
	{
		return GetSolveText();
	}
	const FText Notice = Cube->GetNotice();
	const APuzzleCameraPawn* CameraPawn = GetPawn<APuzzleCameraPawn>();
	const int32 HiddenScore = Notice.IsEmpty() && CameraPawn ? Cube->GetHiddenSlotScore(CameraPawn->GetViewLocation()) : 0;
	const bool bCanFace = HiddenScore > 0 && FindViewToHoles(false).IsSet();
	// 더 나은 쪽이 없을 때 조금 가려진 정도는 알리지 않는다.
	if (bCanFace || HiddenScore >= 2)
	{
		if (!bCanFace && !Cube->HasSlotFacingFloor())
		{
			return LookedAroundPhase == Cube->GetSession().GetState().CurrentPhase
				? FText::GetEmpty()
				: LOCTEXT("HoleOpposite", "반대쪽에도 구멍이 있습니다. Space를 누르면 번갈아 볼 수 있습니다");
		}
		return bCanFace
			? LOCTEXT("HoleBehind", "구멍이 가려져 있습니다. Space를 누르면 보이는 쪽으로 돌아갑니다")
			: LOCTEXT("HoleBelow", "구멍이 아래를 보고 있습니다. 큐브를 굴려 보세요");
	}
	return Notice;
}

#undef LOCTEXT_NAMESPACE
