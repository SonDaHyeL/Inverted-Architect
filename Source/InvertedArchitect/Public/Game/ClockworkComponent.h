#pragma once

#include "Components/SceneComponent.h"
#include "Puzzle/PuzzleTypes.h"
#include "ClockworkComponent.generated.h"

class UAudioComponent;
class UMaterialInterface;
class USoundBase;
class UStaticMesh;
class UStaticMeshComponent;

/** 큐브의 한 면을 맡는 시계 장치. 부품을 끼우면 깨어나고, 제 소리를 한 겹 더한다. */
enum class EClockMechanism : uint8
{
	Escapement,	// 째깍이는 톱니와 닻
	MusicBox,	// 핀이 차례로 튀는 오르골
	Balance,	// 왔다 갔다 하는 태엽 바퀴
	GearTrain,	// 맞물려 도는 톱니들
	Pendulum,	// 시계추
	Dial,		// 시계판과 바늘
	Count
};

/**
 * 조립할수록 살아나는 시계. 어떤 장치가 깨어 있는지만 알려주면 움직임과 음악을 함께 진행한다.
 * 여섯 소리는 길이와 박자가 같고 늘 함께 돌아서, 아무 때나 켜도 한 곡으로 들린다.
 */
UCLASS()
class INVERTEDARCHITECT_API UClockworkComponent : public USceneComponent
{
	GENERATED_BODY()

public:
	UClockworkComponent();

	/** Out 쪽 면에 장치를 만든다. FaceDistance는 큐브 중심에서 면까지의 거리이다. */
	void AddMechanism(EClockMechanism Mechanism, EPuzzleDir Out, double FaceDistance);

	/** 깨우거나 다시 재운다. 첫 장치가 깨어날 때 음악이 처음부터 시작한다. */
	void SetAwake(EClockMechanism Mechanism, bool bAwake);
	void SetVolume(float NewVolume) { Volume = NewVolume; }
	/** 완성했을 때 0에서 1로 올린다. 바늘이 여러 바퀴 돌아 12시를 가리키고, 장치가 황금빛으로 빛난다. */
	void SetFinale(float WindAlpha, float NewGoldAlpha);
	/** 외장의 시계판이 덮이면 바늘을 그 위로 올리고 검게 바꾼다. */
	void SetCovered(float NewCovered) { Covered = NewCovered; }
	void PlayChime() const;

	/** 지금부터 최소 MinSeconds가 지난 뒤 처음 오는 박자까지 남은 시간. */
	float GetSecondsToBeat(float MinSeconds) const;
	/** 구멍에 들어간 부품이 장치와 함께 도는 각도. */
	double GetPartSpinDegrees(EClockMechanism Mechanism) const;

	static constexpr double BeatSeconds = 60.0 / 96.0;	// Tools/make_clock_music.js의 BPM

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	virtual void EndPlay(const EEndPlayReason::Type Reason) override;

private:
	static constexpr int32 NumMechanisms = static_cast<int32>(EClockMechanism::Count);

	/** 장치마다 움직이는 조각. 뜻은 AddMechanism에서 넣은 순서로 정해진다. */
	struct FMechanism
	{
		USceneComponent* Root = nullptr;
		TArray<UStaticMeshComponent*> Movers;
		TArray<UStaticMeshComponent*> Meshes;
		bool bAwake = false;
		/** 0이면 접혀서 안 보이고 1이면 다 펼쳐진 상태. */
		float Reveal = 0;
	};

	UStaticMeshComponent* AddPiece(FMechanism& Mechanism, const TCHAR* Mesh, const FVector& Location, const FLinearColor& Color, bool bMoves);
	/** 음악이 시작된 뒤 흐른 박자 수. */
	double GetBeat() const;
	void StartMusic();
	void StopMusic();
	void Animate(EClockMechanism Mechanism, double Beat);

	FMechanism Mechanisms[NumMechanisms];
	/** 소리와 어긋나지 않도록 게임 시간이 아닌 실제 시간으로 잰다. */
	double MusicStart = 0;
	bool bPlaying = false;
	float Volume = 1.f;
	float Wind = 0;
	/** 바늘을 다 감은 박자. */
	double WoundBeat = 0;
	float Gold = 0;
	float Covered = 0;

	UPROPERTY()
	TMap<FName, TObjectPtr<UStaticMesh>> Pieces;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> SurfaceMaterial;

	/** EClockMechanism 순서. */
	UPROPERTY()
	TArray<TObjectPtr<USoundBase>> Layers;

	UPROPERTY()
	TArray<TObjectPtr<UAudioComponent>> Voices;

	UPROPERTY()
	TObjectPtr<USoundBase> ChimeSound;
};
