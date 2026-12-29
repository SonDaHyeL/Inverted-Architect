#pragma once

#include "Components/SceneComponent.h"
#include "Game/PuzzleVisuals.h"
#include "Puzzle/PuzzleTypes.h"
#include "CubeDeviceComponent.generated.h"

class UAudioComponent;
class UMaterialInterface;
class USoundBase;
class UStaticMesh;
class UStaticMeshComponent;

/** 큐브의 한 면을 맡는 장치. 부품을 끼우면 깨어나고, 제 소리를 한 겹 더한다. */
struct FCubeMechanismInfo
{
	/** 이 장치를 깨우는 부품의 FPuzzlePart::Id. */
	const TCHAR* PartId;
	const TCHAR* PartMesh;
	const TCHAR* Sound;
};

/**
 * 조립할수록 살아나는 장치들. 어떤 것이 깨어 있는지만 알려주면 움직임과 음악을 함께 진행한다.
 * 여러 겹의 소리는 길이와 박자가 같고 늘 함께 돌아서, 아무 때나 켜도 한 곡으로 들린다.
 * 물건마다 이 클래스를 물려받아 장치의 모양과 움직임을 정한다.
 */
UCLASS(Abstract)
class INVERTEDARCHITECT_API UCubeDeviceComponent : public USceneComponent
{
	GENERATED_BODY()

public:
	UCubeDeviceComponent();

	/** 부품이 깨우는 장치의 번호. 없으면 INDEX_NONE. */
	int32 FindMechanism(FName PartId) const;
	UStaticMesh* GetPartMesh(int32 Mechanism) const { return PartMeshes[Mechanism]; }

	/** 빛으로 된 부품인지. 그런 부품은 빛나는 공으로 보이고, 날아간 자리에 빛의 꼬리를 남긴다. */
	virtual bool IsLightPart(FName PartId) const { return false; }

	/** Out 쪽 면에 장치를 만든다. Center는 구멍의 입구이고, Up을 주면 장치의 위가 그쪽을 향한다. */
	void AddMechanism(int32 Mechanism, EPuzzleDir Out, const FVector& Center, const FVector& Up);

	/** 깨우거나 다시 재운다. 첫 장치가 깨어날 때 음악이 처음부터 시작한다. */
	void SetAwake(int32 Mechanism, bool bAwake);
	/** Music은 노래와 메트로놈, Effect는 완성할 때의 종소리에 쓴다. */
	void SetVolume(float Music, float Effect) { Volume = Music; EffectVolume = Effect; }
	/** 움직이기만 하고 소리를 내지 않는다. 등록하기 전에만 부른다. */
	void SetSilent() { bSilent = true; }
	/** 이 큐브를 떠날 때 노래를 서서히 줄인다. 그 뒤로는 다시 틀지 않는다. */
	void FadeAway();
	/** 다음에 트는 노래를 서서히 키운다. */
	void SetSoftStart() { bSoftStart = true; }
	/** 메트로놈을 켜거나 끈다. 깨어난 장치가 많을수록 작아지고, 다 깨어나면 들리지 않는다. */
	void SetTicking(bool bNewTicking) { bTicking = bNewTicking; }
	bool IsMusicPlaying() const { return bPlaying; }
	/** 노래를 잠시 낮춘다. 0이면 그대로이고 1이면 가장 작다. */
	void SetHush(float NewHush) { Hush = NewHush; }
	/** 완성했을 때 둘 다 0에서 1로 올린다. Wind는 마지막 종까지의 진행이고, Gold면 장치가 황금빛으로 빛난다. */
	void SetFinale(float NewWind, float NewGold);
	/** 외장이 붙은 정도(UCubeCaseComponent::SetSteps와 같은 값)와, 다 붙은 뒤 열린 정도. */
	void SetShowcase(double NewCaseSteps, double NewOpen);
	/** 샘과 물이 있는 칸의 가운데. 큐브 기준이다. */
	void SetWetCells(const TArray<FVector>& NewWetCells) { WetCells = NewWetCells; }
	void PlayChime() const;

	double GetBeatSeconds() const { return SecondsPerBeat; }
	/** 음악이 시작된 뒤 흐른 박자 수. 음악이 없으면 메트로놈의 박자이다. */
	double GetBeat() const;
	/** 지금부터 최소 MinSeconds가 지난 뒤 처음 오는 박자까지 남은 시간. Step이 0.5면 반 박자마다 센다. */
	float GetSecondsToBeat(float MinSeconds, double Step = 1.0) const;
	/** Beat부터 다음 마디의 첫 박까지 남은 박자 수. */
	double GetBeatsToBar(double Beat) const;
	/** 그 박자에 울리는 화음의 음 가운데 Lowest 이상에서 가장 낮은 음. 둘 다 미디 번호이다. */
	int32 GetChordNote(double Beat, int32 Lowest) const;
	/** 구멍에 들어간 부품이 장치와 함께 도는 각도. */
	double GetPartSpinDegrees(int32 Mechanism) const { return Mechanisms[Mechanism].bAwake ? GetSpinDegrees(Mechanism, GetBeat()) : 0; }

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	virtual void EndPlay(const EEndPlayReason::Type Reason) override;

protected:
	/** 움직이는 조각의 뜻은 BuildMechanism에서 넣은 순서로 정해진다. */
	struct FMechanism
	{
		USceneComponent* Root = nullptr;
		TArray<UStaticMeshComponent*> Movers;
		TArray<UStaticMeshComponent*> Meshes;
		bool bAwake = false;
		/** 0이면 접혀서 안 보이고 1이면 다 펼쳐진 상태. */
		float Reveal = 0;
	};

	/** 생성자에서 부른다. 에셋 이름은 SM_<Prefix>_<Piece>, S_<Prefix>_<Sound>이다. */
	void LoadAssets(const TCHAR* Prefix, TConstArrayView<FCubeMechanismInfo> Infos, TConstArrayView<const TCHAR*> PieceNames, double NewBeatSeconds);

	/** 조각을 붙인다. 조각은 밖에서 볼 때 -Y가 위이고, 양수로 돌리면 시계 방향이다. */
	virtual void BuildMechanism(int32 Index, FMechanism& Mechanism) {}
	virtual void Animate(int32 Index, FMechanism& Mechanism, double Beat) {}
	virtual double GetSpinDegrees(int32 Index, double Beat) const { return 0; }

	UStaticMeshComponent* AddPiece(FMechanism& Mechanism, const TCHAR* Piece, const FVector& Location, const FLinearColor& Color, bool bMoves, const FPuzzleFinish& Finish = MetalFinish);
	/** 박자마다 한 칸씩 튀듯이 넘어간다. 살짝 지나쳤다가 돌아온다. */
	double StepOnBeat(double Beat) const;

	static const FLinearColor Metal;
	static const FLinearColor DarkMetal;
	static const FLinearColor Ivory;
	static const FLinearColor GoldColor;
	static const FPuzzleFinish MetalFinish;

	float Wind = 0;
	/** Wind가 1이 된 박자. */
	double WoundBeat = 0;
	float Gold = 0;
	double CaseSteps = 0;
	double Open = 0;
	TArray<FVector> WetCells;

private:
	/** 박자를 처음부터 다시 세면서 메트로놈을 튼다. */
	void StartClock();
	void StartMusic();
	void StopMusic();

	TArray<FName> PartIds;
	TArray<FMechanism> Mechanisms;
	double SecondsPerBeat = 1;
	int32 BeatsPerBar = 4;
	/** 마디마다 울리는 화음. */
	struct FChord
	{
		int32 Root = 0;
		bool bMinor = false;
	};
	TArray<FChord> Chords;
	float Hush = 0;
	/** 소리와 어긋나지 않도록 게임 시간이 아닌 실제 시간으로 잰다. */
	double ClockStart = 0;
	bool bPlaying = false;
	bool bTicking = false;
	bool bSilent = false;
	bool bSoftStart = false;
	float Volume = 1.f;
	float EffectVolume = 1.f;

	UPROPERTY()
	TMap<FName, TObjectPtr<UStaticMesh>> Pieces;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> SurfaceMaterial;

	/** 아래 셋은 장치 번호 순서이다. */
	UPROPERTY()
	TArray<TObjectPtr<UStaticMesh>> PartMeshes;

	UPROPERTY()
	TArray<TObjectPtr<USoundBase>> Layers;

	UPROPERTY()
	TArray<TObjectPtr<UAudioComponent>> Voices;

	UPROPERTY()
	TObjectPtr<USoundBase> ChimeSound;

	UPROPERTY()
	TObjectPtr<USoundBase> MetronomeSound;

	UPROPERTY()
	TObjectPtr<UAudioComponent> Metronome;
};
