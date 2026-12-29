#include "Game/CubeDeviceComponent.h"

#include "Algo/Find.h"
#include "Components/AudioComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Game/PuzzleVisuals.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Puzzle/PuzzleOrientation.h"
#include "Sound/SoundBase.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
	constexpr float RevealSeconds = 0.6f;
	constexpr float FadeInSpeed = 2.5f;
	constexpr float FadeOutSpeed = 6.f;
	constexpr float MetronomeLoudness = 0.4f;	// 메트로놈은 귀 기울이면 들릴 만큼만
	constexpr float FadeAwaySeconds = 1.f;	// 다른 노래로 바뀔 때 잦아드는 시간
	constexpr float SoftStartSeconds = 2.2f;	// 완성품을 보러 갔을 때 노래가 커지는 시간
	constexpr float HushDepth = 0.55f;		// 마지막 종이 울릴 때 노래를 줄이는 정도

	/** 노래마다 한 마디의 박 수와 마디마다의 화음. Tools/make_*_music.js의 chords와 같아야 한다. */
	struct FSong
	{
		const TCHAR* Prefix;
		int32 BeatsPerBar;
		const TCHAR* Chords;
	};
	constexpr FSong Songs[] = {
		{TEXT("Clock"), 4, TEXT("C Am F G Em Am Dm G")},
		{TEXT("Box"), 3, TEXT("G Em C D G Bm C D Em Bm C G Am D G D")},
		{TEXT("Bird"), 4, TEXT("F Dm Bb C F Am Bb C Dm Am Bb F Gm C F C")},
		{TEXT("Train"), 4, TEXT("G G C G G Em Am D G G C G C G D G")},
		{TEXT("Lighthouse"), 3, TEXT("D A Bm G D G A D Bm F#m G D G D Em A D A Bm G D G A D")},
		{TEXT("Globe"), 4, TEXT("D Bm G A D F#m G A Bm G D Em G A D D")},
		{TEXT("Garden"), 4, TEXT("G D Em C G C Am D Em Bm C G Am C D G")},
		{TEXT("Watermill"), 4, TEXT("D G D A Bm G A D G D Em A Bm F#m G D")},
		{TEXT("Pond"), 4, TEXT("Am C D Am F C G Am F G Em Am")},
		{TEXT("Tree"), 4, TEXT("F C Dm Bb F Gm C F Bb F Gm Dm Bb Am C F")},
		{TEXT("Island"), 4, TEXT("C F G C Am F G C F C Dm G F Em G C")},
		{TEXT("Seasons"), 4, TEXT("G D C G C D Bm Em Am Em B Em C G Cm D")},
		{TEXT("Reef"), 4, TEXT("Eb Cm Ab Bb Eb Gm Ab Bb Fm Gm Ab Bb")},
		{TEXT("Pearl"), 4, TEXT("D E G D Bm E G A F#m Bm Em A")},
		{TEXT("Wreck"), 4, TEXT("Dm C Dm A F C Gm A Dm Bb Gm Dm")},
		{TEXT("Sub"), 4, TEXT("C D C G Am D F G Em Am D G")},
		{TEXT("Temple"), 4, TEXT("Am D Am G C G D Em Am D G Am")},
		{TEXT("Whale"), 4, TEXT("E B C#m A E G#m A B C#m G#m A B")},
		{TEXT("Rocket"), 4, TEXT("F C Dm Bb F C Bb C Gm Bb F C")},
		{TEXT("Saucer"), 4, TEXT("G Em C D G B Em C Am D G D")},
		{TEXT("Rover"), 4, TEXT("D E Bm A D E G A Bb C D D")},
		{TEXT("Robot"), 4, TEXT("C Em F Fm C D F G Am Em F Fm")},
		{TEXT("Station"), 4, TEXT("A F#m D Dm A C#m F G D E F G")},
		{TEXT("Wormhole"), 4, TEXT("Em Cm Em Cm G Eb Bm C Em Cm Am B")},
		{TEXT("Cupcake"), 4, TEXT("F Am Bb C F Dm Gm C Bb F Gm C")},
		{TEXT("Gumball"), 4, TEXT("C A Dm G C Am F G Em A Dm G")},
		{TEXT("Chocolate"), 4, TEXT("Eb Gm Ab Bb Cm Gm Ab Bb Fm Gm Ab Bb")},
		{TEXT("Icecream"), 4, TEXT("G D Em C G Bm C D Am D G D")},
		{TEXT("Fountain"), 4, TEXT("D F#m G A Bm F#m G A Em A Bm A")},
		{TEXT("House"), 4, TEXT("Bb D Gm Eb Bb Dm Eb F Cm Ebm Bb F")}
	};
}

const FLinearColor UCubeDeviceComponent::Metal(0.6f, 0.33f, 0.1f);
const FLinearColor UCubeDeviceComponent::DarkMetal(0.1f, 0.075f, 0.05f);
const FLinearColor UCubeDeviceComponent::Ivory(0.75f, 0.62f, 0.42f);
const FLinearColor UCubeDeviceComponent::GoldColor(1.f, 0.6f, 0.05f);
const FPuzzleFinish UCubeDeviceComponent::MetalFinish{0.95f, 0.32f, 0.05f};

UCubeDeviceComponent::UCubeDeviceComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> BallFinder(TEXT("/Game/Meshes/SM_Ball.SM_Ball"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> SurfaceFinder(TEXT("/Game/Materials/M_Surface.M_Surface"));
	Pieces.Add(TEXT("Ball"), BallFinder.Object);
	SurfaceMaterial = SurfaceFinder.Object;
}

void UCubeDeviceComponent::LoadAssets(const TCHAR* Prefix, TConstArrayView<FCubeMechanismInfo> Infos, TConstArrayView<const TCHAR*> PieceNames, double NewBeatSeconds)
{
	SecondsPerBeat = NewBeatSeconds;
	const FSong* Song = Algo::FindByPredicate(Songs, [Prefix](const FSong& Each) { return FCString::Strcmp(Each.Prefix, Prefix) == 0; });
	check(Song);
	BeatsPerBar = Song->BeatsPerBar;
	TArray<FString> Names;
	FString(Song->Chords).ParseIntoArrayWS(Names);
	for (const FString& Name : Names)
	{
		constexpr int32 Naturals[] = {9, 11, 0, 2, 4, 5, 7};	// A부터 G까지
		const int32 Shift = Name.Contains(TEXT("#")) ? 1 : Name.Contains(TEXT("b"), ESearchCase::CaseSensitive) ? 11 : 0;
		Chords.Add({(Naturals[Name[0] - 'A'] + Shift) % 12, Name.EndsWith(TEXT("m"))});
	}
	const auto FindMesh = [](const FString& Name) { return ConstructorHelpers::FObjectFinder<UStaticMesh>(*FString::Printf(TEXT("/Game/Meshes/%s.%s"), *Name, *Name)).Object; };
	const auto FindSound = [Prefix](const TCHAR* Name) { return ConstructorHelpers::FObjectFinder<USoundBase>(*FString::Printf(TEXT("/Game/Audio/S_%s_%s.S_%s_%s"), Prefix, Name, Prefix, Name)).Object; };
	for (const TCHAR* Name : PieceNames)
	{
		Pieces.Add(Name, FindMesh(FString::Printf(TEXT("SM_%s_%s"), Prefix, Name)));
	}
	for (const FCubeMechanismInfo& Info : Infos)
	{
		PartIds.Add(Info.PartId);
		PartMeshes.Add(FindMesh(Info.PartMesh));
		Layers.Add(FindSound(Info.Sound));
	}
	ChimeSound = FindSound(TEXT("Chime"));
	MetronomeSound = FindSound(TEXT("Metronome"));
	Mechanisms.SetNum(Infos.Num());
}

int32 UCubeDeviceComponent::FindMechanism(FName PartId) const
{
	return PartIds.IndexOfByKey(PartId);
}

UStaticMeshComponent* UCubeDeviceComponent::AddPiece(FMechanism& Mechanism, const TCHAR* Piece, const FVector& Location, const FLinearColor& Color, bool bMoves, const FPuzzleFinish& Finish)
{
	UStaticMeshComponent* Made = PuzzleVisuals::AddMesh(Pieces[Piece], Mechanism.Root, FTransform(Location), SurfaceMaterial, Color, Finish);
	Made->SetCastShadow(false);	// 면에 거의 붙어 있어 그림자가 보이지 않는다.
	Mechanism.Meshes.Add(Made);
	if (bMoves)
	{
		Mechanism.Movers.Add(Made);
	}
	return Made;
}

void UCubeDeviceComponent::AddMechanism(int32 Mechanism, EPuzzleDir Out, const FVector& Center, const FVector& Up)
{
	const FVector Normal(PuzzleDirToVector(Out));
	const bool bHasUp = !Up.IsNearlyZero() && FMath::IsNearlyZero(FVector::DotProduct(Up, Normal));
	FMechanism& Made = Mechanisms[Mechanism];
	Made.Root = PuzzleVisuals::AddPivot(this, FTransform(bHasUp ? FRotationMatrix::MakeFromZY(Normal, -Up).ToQuat() : FPuzzleOrientation::Align(FVector::UpVector, Normal), Center));
	BuildMechanism(Mechanism, Made);
	Made.Root->SetVisibility(false, true);
}

double UCubeDeviceComponent::StepOnBeat(double Beat) const
{
	const double Time = FMath::Frac(Beat) * SecondsPerBeat;
	return FMath::Floor(Beat) - FMath::Exp(-Time * 30.0) * FMath::Cos(Time * 60.0);
}

void UCubeDeviceComponent::SetShowcase(double NewCaseSteps, double NewOpen)
{
	CaseSteps = NewCaseSteps;
	Open = NewOpen;
}

void UCubeDeviceComponent::SetAwake(int32 Mechanism, bool bAwake)
{
	Mechanisms[Mechanism].bAwake = bAwake;
	if (bAwake && !bPlaying)
	{
		StartMusic();
	}
}

void UCubeDeviceComponent::StartClock()
{
	ClockStart = FPlatformTime::Seconds();
	if (bSilent)
	{
		return;
	}
	if (!Metronome)
	{
		UGameplayStatics::PrimeSound(ChimeSound);
		Metronome = PuzzleVisuals::MakeVoice(this, MetronomeSound);
		if (Metronome)
		{
			Metronome->SetVolumeMultiplier(0.f);
		}
	}
	if (Metronome)
	{
		Metronome->Play();
	}
}

void UCubeDeviceComponent::StartMusic()
{
	bPlaying = true;
	StartClock();	// 같은 프레임에 함께 틀어야 메트로놈과 음악이 어긋나지 않는다.
	if (bSilent)
	{
		return;
	}
	if (Voices.IsEmpty())
	{
		for (USoundBase* Layer : Layers)
		{
			Voices.Add(PuzzleVisuals::MakeVoice(this, Layer));
		}
	}
	// 같은 프레임에 모두 틀어야 박자가 맞는다. 아직 잠든 겹은 소리 없이 함께 돈다.
	for (int32 Index = 0; Index < Voices.Num(); ++Index)
	{
		if (Voices[Index])
		{
			Voices[Index]->SetVolumeMultiplier(Mechanisms[Index].bAwake ? Volume : 0.f);
			if (bSoftStart)
			{
				Voices[Index]->FadeIn(SoftStartSeconds, 1.f, 0.f, EAudioFaderCurve::SCurve);
			}
			else
			{
				Voices[Index]->Play();
			}
		}
	}
	bSoftStart = false;
}

void UCubeDeviceComponent::FadeAway()
{
	for (UAudioComponent* Voice : Voices)
	{
		PuzzleVisuals::FadeAway(Voice, FadeAwaySeconds);
	}
	PuzzleVisuals::FadeAway(Metronome, FadeAwaySeconds);
}

void UCubeDeviceComponent::StopMusic()
{
	bPlaying = false;
	for (UAudioComponent* Voice : Voices)
	{
		if (Voice)
		{
			Voice->Stop();
		}
	}
}

void UCubeDeviceComponent::EndPlay(const EEndPlayReason::Type Reason)
{
	FadeAway();
	Super::EndPlay(Reason);
}

double UCubeDeviceComponent::GetBeat() const
{
	return ClockStart > 0 ? (FPlatformTime::Seconds() - ClockStart) / SecondsPerBeat : 0;
}

float UCubeDeviceComponent::GetSecondsToBeat(float MinSeconds, double Step) const
{
	const double Earliest = (GetBeat() + MinSeconds / SecondsPerBeat) / Step;
	return MinSeconds + (FMath::CeilToDouble(Earliest) - Earliest) * Step * SecondsPerBeat;
}

double UCubeDeviceComponent::GetBeatsToBar(double Beat) const
{
	const double Bars = Beat / BeatsPerBar;
	return (FMath::CeilToDouble(Bars - 1.e-4) - Bars) * BeatsPerBar;
}

int32 UCubeDeviceComponent::GetChordNote(double Beat, int32 Lowest) const
{
	// 음악이 시작되기 전에는 첫 화음이 울린다고 본다. 박자가 바뀌기 직전이면 다음 화음으로 친다.
	const FChord& Chord = Chords[bPlaying ? FMath::FloorToInt32(FMath::Max(Beat + 0.1, 0.0) / BeatsPerBar) % Chords.Num() : 0];
	int32 Note = Lowest;
	while (true)
	{
		const int32 Above = (Note + 120 - Chord.Root) % 12;
		if (Above == 0 || Above == (Chord.bMinor ? 3 : 4) || Above == 7)
		{
			return Note;
		}
		++Note;
	}
}

void UCubeDeviceComponent::SetFinale(float NewWind, float NewGold)
{
	if (NewWind >= 1.f && Wind < 1.f)
	{
		WoundBeat = FMath::RoundToDouble(GetBeat());
	}
	Wind = NewWind;
	Gold = NewGold;
}

void UCubeDeviceComponent::PlayChime() const
{
	UGameplayStatics::PlaySound2D(this, ChimeSound, EffectVolume);
}

void UCubeDeviceComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (ClockStart == 0)
	{
		StartClock();
	}
	int32 NumAwake = 0;
	bool bAnyAwake = false;
	const double Beat = GetBeat();
	for (int32 Index = 0; Index < Mechanisms.Num(); ++Index)
	{
		FMechanism& Mechanism = Mechanisms[Index];
		if (!Mechanism.Root)
		{
			continue;
		}
		const float Goal = Mechanism.bAwake ? 1.f : 0.f;
		NumAwake += Mechanism.bAwake;
		const bool bWasShown = Mechanism.Reveal > 0;
		Mechanism.Reveal = FMath::FInterpConstantTo(Mechanism.Reveal, Goal, DeltaTime, 1.f / RevealSeconds);
		const bool bShown = Mechanism.Reveal > 0;
		bAnyAwake |= bShown;
		if (bShown != bWasShown)
		{
			Mechanism.Root->SetVisibility(bShown, true);
		}
		if (Voices.IsValidIndex(Index) && bPlaying && Voices[Index])
		{
			const float Target = Goal * Volume * (1.f - HushDepth * Hush);
			const float Now = Voices[Index]->VolumeMultiplier;
			Voices[Index]->SetVolumeMultiplier(FMath::FInterpTo(Now, Target, DeltaTime, Target > Now ? FadeInSpeed : FadeOutSpeed));
		}
		if (!bShown)
		{
			continue;
		}
		// 구멍에서 돌며 펼쳐지고, 다 펼쳐질 때 살짝 커졌다가 앉는다.
		const float Left = 1.f - Mechanism.Reveal;
		const float Size = 1.f - Left * Left * Left + 0.12f * FMath::Sin(Mechanism.Reveal * UE_PI) * Mechanism.Reveal;
		Mechanism.Root->SetRelativeScale3D(FVector(FMath::Max(Size, 0.01f), FMath::Max(Size, 0.01f), 1.f));
		Animate(Index, Mechanism, Beat);
		for (UStaticMeshComponent* Mesh : Mechanism.Meshes)
		{
			CastChecked<UMaterialInstanceDynamic>(Mesh->GetMaterial(0))->SetScalarParameterValue(TEXT("Glow"), MetalFinish.Glow + 0.12f * Gold + 1.5f * Left);
		}
	}
	if (Metronome)
	{
		const float Target = bTicking ? MetronomeLoudness * Volume * (1.f - static_cast<float>(NumAwake) / Mechanisms.Num()) : 0.f;
		Metronome->SetVolumeMultiplier(FMath::FInterpTo(Metronome->VolumeMultiplier, Target, DeltaTime, FadeInSpeed));
	}
	if (bPlaying && !bAnyAwake)
	{
		StopMusic();	// 모두 되돌렸으면 다음에는 다시 처음부터 들려준다.
	}
}
