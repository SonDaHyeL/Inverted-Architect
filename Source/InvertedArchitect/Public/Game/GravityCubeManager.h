#pragma once

#include "GameFramework/Actor.h"
#include "Game/PuzzleVisuals.h"
#include "Puzzle/PuzzleOrientation.h"
#include "Puzzle/PuzzleSession.h"
#include "GravityCubeManager.generated.h"

class UBubbleComponent;
class UTunnelComponent;
class UWarpComponent;
class UCaramelComponent;
class UJellyComponent;
class USeaSceneComponent;
class UCubeCaseComponent;
class UCubeDeviceComponent;
struct FPuzzleCube;
struct FCubeBody;
class UMaterialInstanceDynamic;
class UPointLightComponent;
class USoundBase;
class UStaticMesh;
class UStaticMeshComponent;
class UWaterStreamComponent;

/** 부품이 나온 뒤에야 열리는 구멍의 철문과 자물쇠. */
USTRUCT()
struct FPuzzleHatch
{
	GENERATED_BODY()

	int32 PartIndex = INDEX_NONE;
	FVector Center = FVector::ZeroVector;
	/** 0이면 잠겨 있고, 1이면 다 열려서 보이지 않는다. */
	float Open = 1.f;

	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> Doors;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Lock;

	/** 부품에 두른 띠. */
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Band;
};

/** 빛으로 된 부품이 날아간 자리에 남는 꼬리와 불티. 자리는 모두 큐브 기준이다. */
USTRUCT()
struct FPuzzleTrail
{
	GENERATED_BODY()

	int32 PartIndex = INDEX_NONE;

	/** 앞의 것을 차례로 뒤쫓는 빛. 첫째가 부품을 감싼다. */
	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> Glows;

	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> Sparks;

	UPROPERTY()
	TObjectPtr<UPointLightComponent> Light;

	TArray<FVector> SparkVelocities;
	TArray<double> SparkTimes;
	int32 NextSpark = 0;
	double LastSparkTime = 0;
};

/** 조작을 받아 퍼즐 상태를 바꾸고, 그 결과를 회전과 낙하로 보여준다. */
/** 한 테마의 효과음. 에셋 이름은 S_<테마>_<이름>이다. */
USTRUCT()
struct FThemeSounds
{
	GENERATED_BODY()

	UPROPERTY()
	TObjectPtr<USoundBase> Turn;
	UPROPERTY()
	TObjectPtr<USoundBase> Bias;
	UPROPERTY()
	TObjectPtr<USoundBase> Land;
	UPROPERTY()
	TObjectPtr<USoundBase> Lock;
	UPROPERTY()
	TObjectPtr<USoundBase> Note;
};

UCLASS()
class INVERTEDARCHITECT_API AGravityCubeManager : public AActor
{
	GENERATED_BODY()

public:
	AGravityCubeManager();

	/** 보여줄 큐브를 정한다. GetPuzzleCubes의 번호이고, 스폰을 끝내기 전에만 부른다. */
	void SetCubeIndex(int32 Index) { CubeIndex = Index; }
	int32 GetCubeIndex() const { return CubeIndex; }

	/** 진열장에 놓는 모형으로 만든다. 조작할 수 없고 소리와 빛을 내지 않는다. 스폰을 끝내기 전에만 부른다. Yaw는 풀지 않은 큐브가 놓인 방향이고, 완성품은 FrontDirection을 본다. */
	void SetExhibit(double Yaw, const FVector& FrontDirection);
	/** 모형을 완성품으로 바꾼다. bAssemble이면 외장이 날아와 붙는 모습을 보여준다. */
	void FinishExhibit(bool bAssemble);
	/** 모형이 보이는 동안에만 움직인다. */
	void SetExhibitActive(bool bActive);
	/** 눈길이 간 모형은 매 프레임 움직인다. */
	void SetExhibitLively(bool bNewLively) { bLively = bNewLively; }
	/** 풀지 않은 모습과 완성품이 들어가는 상자. 액터가 원점이다. */
	FBox GetExhibitBox(bool bFinished) const;
	/** 완성품으로 바뀐 정도. */
	double GetExhibitAlpha() const { return FMath::SmoothStep(0.0, 1.0, static_cast<double>(Stand)); }

	/** 연출 중에 들어온 요청은 마지막 하나만 기억했다가 이어서 실행한다. */
	void RequestTurn(EPuzzleTurn Turn, bool bTurnBias, double CameraYawDegrees);
	void RequestUndo();
	void RequestReset();
	/** 첫 단계부터 다시 시작한다. */
	void RequestRestart();
	/** 이미 완성한 큐브를 연출 없이 완성품으로 탁자에 놓는다. 스폰을 막 끝냈을 때만 부른다. ViewYaw는 보는 방향이다. */
	void ShowFinished(double ViewYaw);

	/** 중력 회전을 쓸 수 있는지. 아직 잠겨 있거나 움직일 편향 부품이 없으면 안내를 띄운다. */
	bool CheckBiasUsable();

	/** 손으로 돌리기 시작한다. 놓을 때까지 큐브나 편향 화살표가 SetDragAngle을 그대로 따라간다. 지금 돌릴 수 없으면 false. 끄는 중에 다시 부르면 처음 자세에서 다른 방향으로 바꾼다. */
	bool BeginDrag(EPuzzleTurn Turn, bool bTurnBias, double CameraYawDegrees);
	/** Turn 방향이 양수이고, 반대로 끌면 음수이다. */
	void SetDragAngle(double Degrees);
	/** 충분히 돌렸으면 90도를 채우고, 아니면 제자리로 돌아간다. */
	void EndDrag();
	bool IsDragging() const { return Stage == EStage::Dragging; }

	/** 월드 광선이 닿는 큐브 면의 방향. */
	bool TraceCube(const FVector& Origin, const FVector& Direction, FVector& OutNormal) const;
	/** 월드 광선이 편향 화살표에 닿는지. 숨어 있으면 false. */
	bool TraceBiasArrow(const FVector& Origin, const FVector& Direction) const;
	/** 큐브 중심에서 그 방향 면의 가운데까지. */
	FVector GetFaceCenter(const FVector& Normal) const;
	/** 편향 화살표가 가리키는 월드 방향. */
	FVector GetBiasAxis() const;

	/** 켜면 편향 부품을, 끄면 일반 부품을 지금 움직이는 부품으로 강조한다. */
	void SetBiasPreview(bool bEnabled);

	bool IsIdle() const { return Stage == EStage::Idle && !Pending.IsSet(); }
	const FPuzzleSession& GetSession() const { return Session; }
	const FQuat& GetCubeRotation() const { return CubeRotation; }
	/** 완성 연출이 끝나 완성품이 탁자에 놓였는지. */
	bool IsFinaleDone() const { return GetGoldAlpha() >= 1.f; }
	/** 완성품을 보여주는 정도. 탁자에 내려앉으면 1이다. */
	double GetShowcaseAlpha() const;
	double GetShowcaseDistance() const;
	double GetShowcaseHeight() const;
	/** 퍼즐을 풀 때 큐브 전체가 보이는 카메라 거리. */
	double GetPlayDistance() const;

	void SetVolume(float Music, float Effect);
	/** 곧 다른 큐브로 바뀔 때 노래를 서서히 줄인다. */
	void FadeMusicAway() const;
	/** 음악이 비어 있는 동안 메트로놈을 들려줄지. */
	void SetTicking(bool bTicking) const;
	/** 바꾼 효과음 크기를 들려준다. */
	void PlayVolumeSample() const { PlayEffect(GetSounds().Lock); }

	FText GetNotice() const;
	void ShowNotice(const FText& Text);

	/** 지금 단계를 푸는 가장 짧은 답. 멈춰 있을 때만 찾고, 없으면 비어 있다. */
	TArray<FPuzzleMove> FindSolution() const;

	/** 안내를 띄우고, 큐브나 편향 화살표가 이 회전 쪽으로 기울었다 돌아오는 시범을 보인다. 조작하면 멈춘다. */
	void ShowTurnDemo(const FText& Text, EPuzzleTurn Turn, bool bTurnBias, double CameraYawDegrees);

	/** 지금 채워야 할 구멍이 이 위치에서 얼마나 안 보이는지. 구멍마다 등지고 있으면 2, 가려져 있으면 1을 더한다. */
	int32 GetHiddenSlotScore(const FVector& ViewLocation) const;
	/** 아직 잠긴 철문이 얼마나 안 보이는지. 세는 방법은 같다. */
	int32 GetHiddenHatchScore(const FVector& ViewLocation) const;
	/** 지금 채워야 할 구멍 중에 바닥을 보는 것이 있는지. */
	bool HasSlotFacingFloor() const;

	virtual void Tick(float DeltaSeconds) override;

protected:
	virtual void BeginPlay() override;

private:
	enum class EStage : uint8 { Idle, Dragging, Turning, Falling, Pausing };
	enum class ERequestType : uint8 { Turn, Undo, Reset, Restart };

	struct FRequest
	{
		ERequestType Type = ERequestType::Turn;
		EPuzzleTurn Turn = EPuzzleTurn::RollForward;
		bool bTurnBias = false;
		double CameraYawDegrees = 0;
	};

	void TickExhibit(float DeltaSeconds);
	/** 유리 상자가 없는 모형에서, 몸통이 선반에 바로 놓이도록 그 아래에 있던 것과 물을 숨긴다. */
	void HideLooseThings();
	/** 풀지 않은 모형은 계속 움직이므로, 보이지 않는 외장과 장식은 떼어 두어 함께 옮기지 않는다. 완성될 때 다시 붙인다. */
	void ParkHiddenThings();
	void UnparkHiddenThings();
	TArray<TWeakObjectPtr<USceneComponent>> Parked;
	/** 풀지 않은 모형의 색을 빼서 잿빛으로 만든다. Amount가 0이면 제 색으로 돌아온다. */
	void FadeExhibitColors(float Amount);
	void Request(const FRequest& NewRequest);
	void Execute(const FRequest& NewRequest);
	void ExecuteTurn(const FRequest& NewRequest);
	void StartRestore();
	void TickDrag(float DeltaSeconds);
	/** 끌기 시작한 자세에서 지금까지 돌아간 각도. */
	double GetDraggedRadians() const;
	bool IsDemoPlaying() const;
	/** 지금 시범으로 기울어진 만큼의 월드 회전. */
	FQuat GetDemoTurn() const;
	void StartTurning(float Duration);
	/** 보통 Natural초가 걸리는 움직임이 가장 가까운 박자에 끝나도록 고친 시간. Step은 박자의 간격이다. */
	float FitToBeat(float Natural, double Step = 0.5) const;
	/** 딱 걸리는 소리가 박자에 맞도록 고친 회전 시간. */
	float FitTurnToBeat(float Duration) const;
	/** 떨어지거나 자라거나 쉬는 시간을 정한다. 물을 기다렸다면 물이 닿은 뒤에 부른다. */
	void TimeStage();
	float GetMoveSeconds(const FPuzzleEvent& Move) const;
	void PlayNextEvents();
	void FinishTurning();

	/** 부품이 멈추는 순간. 멀리서 떨어질수록 크게 부딪힌다. */
	void LandPart(const FPuzzleEvent& Fall);
	/** 부품이 구멍에 맞물리는 순간. */
	void LockPart(int32 PartIndex);
	/** 큐브 전체를 월드 방향으로 툭 밀었다가 되돌린다. */
	void Jolt(const FVector& WorldDir, float Strength);
	/** 구멍을 차례로 켠 뒤 큐브를 황금빛으로 물들인다. */
	void TickClear(float DeltaSeconds);
	/** 완성 연출의 한 칸. 반 박이다. */
	float GetClearInterval() const;
	/** 마지막 종이 울리는 시각. 앞의 음들처럼 음악의 박자에 맞춘다. */
	float GetClearFinaleTime() const;
	/** 완성하면 돌아서서 외장을 두르고, 되돌리면 얼른 큐브로 돌아간다. */
	void UpdateShowcase(float DeltaSeconds);
	float GetGoldAlpha() const;
	/** 맞물린 직후 1에서 0으로 줄어든다. */
	float GetFlash(int32 PartIndex) const;
	void PlayEffect(USoundBase* Sound, float Loudness = 1.f, float Pitch = 1.f) const;
	/** 지금 울리는 화음에서 LastNote 위의 다음 음을 낸다. 부를 때마다 한 음씩 올라간다. */
	void PlayNote(float Loudness = 0.6f);
	/** 합성해 둔 음을 Note의 높이로 바꾸는 배율. */
	static float GetNotePitch(int32 Note);

	/** 구멍 입구에서 시점까지 다른 부품이나 돌기가 가로막는지. 제 짝은 막는 것으로 치지 않는다. */
	bool IsSlotCovered(int32 PartIndex, const FVector& OpeningCell, const FVector& ViewLocation) const;

	/** IsWanted인 부품의 구멍이 안 보이는 정도를 더한다. */
	int32 CountHidden(const FVector& ViewLocation, TFunctionRef<bool(int32 PartIndex)> IsWanted) const;

	/** 부품은 나와 있지만 구멍은 아직 열리지 않았는지. */
	bool IsSlotLocked(int32 PartIndex) const;
	void AddHatch(int32 PartIndex);
	void UpdateHatches();

	void BuildCore();
	/** 몸통 한 칸. */
	UStaticMeshComponent* AddCoreBlock(const FIntVector& Cell);
	UStaticMesh* GetPartMesh(const FPuzzlePart& Part) const;
	FVector CellToLocal(const FVector& Cell) const;
	/** 유리 상자의 절반 크기. */
	FVector GetHalfSize() const;
	/** 두 방향 표시를 큐브의 지금 자세에 맞는 크기로 놓는다. */
	void UpdateMarks(float DeltaSeconds);
	void UpdateTransforms();
	void UpdateColors();
	/** 부품이 지금 띠는 중력의 색. */
	FLinearColor GetPartColor(int32 PartIndex) const;
	/** 짝이 되는 부품이 먼저 끼워져야 해서 아직 끼울 수 없는지. */
	bool IsWaiting(int32 PartIndex) const;
	void AddTrail(int32 PartIndex);
	void UpdateTrails(float DeltaSeconds);
	/** 화면에 보이는 자세와 부품에 맞춰 물을 흘린다. */
	void UpdateWater(float DeltaSeconds);
	void UpdateBubbles(float DeltaSeconds);
	void UpdateTunnel(float DeltaSeconds);
	void UpdateWarps(float DeltaSeconds);
	void UpdateCaramels(float DeltaSeconds);
	/** 끼운 부품이 돋게 한 몸통의 장식을 자라게 한다. */
	void UpdateGrowth(float DeltaSeconds);
	void UpdateSeaScene(float DeltaSeconds);
	/** 몸통과 돌기의 재질. 큐브의 묶음에 맞춘다. */
	UMaterialInterface* GetCoreMaterial() const;
	/** 바다 묶음의 큐브가 아니면 null. */
	const FCubeBody* GetBody() const;
	/** 몸통의 장식을 붙인다. Faces는 부품 Id별로 구멍이 난 면이다. */
	void AddTrims(const TMap<FName, EPuzzleDir>& Faces);
	/** 구멍이나 겉면의 칸에서 바깥을 보는 방향. */
	FVector GetSurfaceOut(const FIntVector& Cell) const;
	/** 해치는 한 수마다 뒤집힌다. */
	void TurnHatches();

	UStaticMeshComponent* AddMesh(UStaticMesh* Mesh, USceneComponent* Parent, const FVector& Location, const FVector& SizeCm, const FLinearColor& Color, const FPuzzleFinish& Finish);
	void AddFrame(USceneComponent* Parent, const FVector& Center, const FVector& HalfSize, float Thickness, const FLinearColor& Color, const FPuzzleFinish& Finish, TArray<TObjectPtr<UStaticMeshComponent>>* OutEdges = nullptr);

	const FPuzzleCube& GetCube() const;
	const FThemeSounds& GetSounds() const;

	int32 CubeIndex = 0;

	bool bExhibit = false;
	bool bExhibitFinished = false;
	double ExhibitYaw = 0;
	FVector ExhibitFront = FVector::ForwardVector;
	FBox FinishedBox = FBox(ForceInit);
	/** 모형이 자리를 잡을 때까지 남은 시간. 지나면 완성품의 움직이는 부분만 진행한다. */
	float Settling = 0;
	/** 쉬는 동안 밀린 시간 */
	float RestDelta = 0;
	bool bLively = false;

	/** 잿빛으로 바꾼 재질의 값. 다른 곳에서 색을 다시 칠하면 Shown과 달라진다. */
	struct FFadedColor
	{
		TWeakObjectPtr<UMaterialInstanceDynamic> Material;
		FName Parameter;
		FLinearColor Original;
		FLinearColor Shown;
	};
	TArray<FFadedColor> FadedColors;

	FPuzzleSession Session{FPuzzleLevel()};	// BeginPlay에서 고른 큐브의 레벨로 바꾼다.
	TOptional<FRequest> Pending;

	EStage Stage = EStage::Idle;
	float StageTime = 0;
	float StageDuration = 0;

	/** 손으로 미리 돌려 둔 만큼은 건너뛰고 나머지만 돈다. */
	float TurnProgress = 0;
	/** 회전을 시작할 때의 빠르기. */
	float TurnLaunch = 0;

	/** 끌고 있는 회전. 자세는 TurnStart와 BiasStart에서 시작한다. */
	FRequest Drag;
	double DragAngle = 0;
	double DragSpeed = 0;
	bool bDragCommitted = false;

	/** 힌트로 보여주는 회전. 화면에만 더하고 실제 자세는 바꾸지 않는다. */
	FRequest Demo;
	double DemoStart = -1000;

	/** 재생할 이벤트와 다음 위치. */
	TArray<FPuzzleEvent> Events;
	int32 NextEvent = 0;
	TArray<FPuzzleEvent> FallingNow;
	/** FallingNow의 부품마다 멈출 때까지 걸리는 시간. */
	TArray<float> FallSeconds;
	/** 지금 연출의 시간이 정해졌는지. 물을 기다리는 동안에는 아니다. */
	bool bStageTimed = false;
	/** FallingNow가 떨어지는 대신 물에 떠밀리거나 방울에 싸여 떠오르는 중인지. */
	bool bGliding = false;

	/** 화면에 보이는 자세와 부품 위치 (칸 단위). */
	FQuat CubeRotation = FQuat::Identity;
	FQuat TurnStart = FQuat::Identity;
	FQuat TurnDelta = FQuat::Identity;
	FQuat BiasRotation = FQuat::Identity;
	FQuat BiasStart = FQuat::Identity;
	FQuat BiasDelta = FQuat::Identity;
	TArray<FVector> ShownCells;
	TArray<FVector> CellsStart;
	TArray<bool> ShownAssembled;
	TArray<bool> ShownGrown;
	TArray<bool> ShownWrapped;
	bool bShownHatchesTurned = false;
	/** 물이 닿기를 기다리는 씨앗. 없으면 INDEX_NONE. */
	int32 GrowingSeed = INDEX_NONE;
	/** 웜홀을 지나는 중인 부품과 나올 칸. 없으면 INDEX_NONE. */
	int32 WarpingPart = INDEX_NONE;
	FVector WarpExit = FVector::ZeroVector;
	/** 들어가며 줄었다가 나오며 다시 커지는 크기. */
	double WarpSize = 1;
	int32 ShownPhase = 0;
	float PhaseTime = 0;
	/** 완성품이 좌우로 천천히 도는 각도. */
	float ClearSpin = 0;
	float ClearTime = 0;
	int32 ClearStep = 0;

	/** 충격 연출. 시간은 월드 시간이고, 벡터에는 세기가 곱해져 있다. */
	bool bLatched = false;
	/** 이번 회전에 해치가 함께 움직이는지, 그 소리가 아직 남았는지. */
	bool bHatchMoves = false;
	bool bHatchSounds = false;
	TArray<bool> Landed;
	TArray<double> LandTimes;
	TArray<FVector> LandImpacts;
	TArray<double> LockTimes;
	FVector JoltImpact = FVector::ZeroVector;
	double JoltTime = 0;

	/** 완성 연출이 시작되는 시각. 음악의 다음 박자에 맞춘다. */
	float ClearStart = 0;
	/** 음악이 센 박자로, 완성 연출이 시작된 때. 연출은 게임 시간이 아니라 이 박자를 따라간다. */
	double ClearBeat = 0;
	/** 여섯 음 뒤에 더 이어지는 걸음 수. 탁자에 닿는 순간이 마디의 첫 박에 오게 한다. */
	float ClearGap = 0;
	/** 마지막으로 낸 음. 미디 번호이다. */
	int32 LastNote = 0;

	/** 새로 꺼낸 큐브가 커지며 나타나는 정도. */
	float Entrance = 0;

	/** 편향 표시가 보이는 정도. 쓸 일이 없으면 0으로 줄어든다. */
	float BiasShown = 0;
	/** 부품마다 편향 부품으로 보이는 정도. 중력이 바뀌면 천천히 따라간다. */
	TArray<float> BiasedShown;
	/** 부품마다 기다리는 색으로 보이는 정도. 0이면 제 중력의 색이다. */
	TArray<float> WaitingShown;

	/** 바닥 표시와 편향 표시가 맞춘 상자의 절반 크기. 각각 월드와 BiasRoot 기준이다. */
	FVector FloorHalf = FVector::ZeroVector;
	FVector BiasHalf = FVector::ZeroVector;

	/** 완성품이 똑바로 서서 앞을 볼 때의 자세. */
	FQuat Standing = FQuat::Identity;
	/** 0이면 퍼즐 자세, 1이면 Standing. */
	float Stand = 0;
	/** 0이면 떠 있고, 1이면 탁자에 닿는다. */
	float SetDown = 0;
	double CaseSteps = 0;
	/** 탁자에 놓인 뒤 외장이 열리는 정도. */
	double Open = 0;

	/** 부품이 구멍에 들어갔을 때의 자세. */
	TArray<FQuat> SlotFacings;

	/** 구멍이 있는 부품의 인덱스. */
	TArray<int32> SlotParts;

	float MusicVolume = 1.f;
	float EffectVolume = 1.f;
	bool bBiasPreview = false;
	FText Notice;
	double NoticeUntil = 0;

	UPROPERTY()
	TObjectPtr<USceneComponent> CubeRoot;

	/** 부품을 끼울 때마다 한 면씩 살아나는 장치. */
	UPROPERTY()
	TObjectPtr<UCubeDeviceComponent> Device;

	/** 완성했을 때 겉을 덮는 외장. */
	UPROPERTY()
	TObjectPtr<UCubeCaseComponent> Case;

	/** 유리 상자. 완성하면 줄어들어 외장 모서리의 황동 테두리가 된다. */
	UPROPERTY()
	TObjectPtr<USceneComponent> CageRoot;

	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> CageMeshes;

	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> GlassMeshes;

	UPROPERTY()
	TObjectPtr<USceneComponent> FloorRoot;

	/** 로컬 +Z가 편향 방향을 가리킨다. */
	UPROPERTY()
	TObjectPtr<USceneComponent> BiasRoot;

	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> PartMeshes;

	/** 부품 인덱스별 구멍 테두리와 덮개. 구멍이 없으면 비어 있다. */
	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> SlotRoots;

	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> SlotCovers;

	/** 구멍을 비추는 빛. 부품 인덱스별이고, 구멍이 없으면 비어 있다. */
	UPROPERTY()
	TArray<TObjectPtr<UPointLightComponent>> SlotLights;

	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> CoreMeshes;
	/** 몸통에 붙은 장식. */
	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> TrimMeshes;
	/** 면마다 켜지는 장식. TrimMeshes의 순번과 그 면에 끼우는 부품의 순번이다. */
	TArray<TPair<int32, int32>> TrimLights;
	/** 부품을 끼우면 돋는 장식 하나. */
	struct FGrowingTrim
	{
		/** TrimMeshes의 순번. */
		int32 Mesh = INDEX_NONE;
		int32 Part = INDEX_NONE;
		FVector Place = FVector::ZeroVector;
		/** 돋아나는 방향. 큐브 전체에 두른 것이면 0이다. */
		FVector Out = FVector::ZeroVector;
		bool bPops = false;
		/** 끼운 구멍에서 멀수록 늦게 돋는다. */
		float Delay = 0;
		float Time = 0;
	};
	TArray<FGrowingTrim> GrowingTrims;
	/** 몸통이 제 색이 된 정도. */
	float Ripeness = 0;
	/** CoreMeshes와 같은 순서. */
	TArray<FLinearColor> CoreColors;
	TArray<FIntVector> CoreCells;

	/** 외장의 속이 보여서 큐브를 숨겼는지. */
	bool bHollow = false;

	/** 돌로 된 몸통에 이끼가 번진 정도. */
	float Moss = 0;

	/** 샘이 없는 큐브에서는 비어 있다. */
	UPROPERTY()
	TObjectPtr<UWaterStreamComponent> Water;

	/** 공기방울 구멍이 없는 큐브에서는 비어 있다. */
	UPROPERTY()
	TObjectPtr<UBubbleComponent> Bubbles;

	/** 통로가 있는 큐브에만 있다. */
	UPROPERTY()
	TObjectPtr<UTunnelComponent> Tunnel;

	/** 웜홀이 있는 큐브에만 있다. */
	UPROPERTY()
	TObjectPtr<UWarpComponent> Warps;

	/** 캐러멜이 있는 큐브에만 있다. */
	UPROPERTY()
	TObjectPtr<UCaramelComponent> Caramels;

	UPROPERTY()
	TObjectPtr<UJellyComponent> Jellies;

	/** 바다 묶음의 큐브에만 있다. */
	UPROPERTY()
	TObjectPtr<USeaSceneComponent> SeaScene;

	/** FPuzzleLevel::Bumps와 같은 순서. */
	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> BumpMeshes;

	/** 디딤돌이 솟을 자리의 테두리. 디딤돌이 아니면 비어 있다. */
	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> StepOutlines;

	/** 해치의 테두리와 등. 해치가 아니면 비어 있다. */
	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> HatchBases;

	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> HatchLamps;

	/** 성게가 방울을 터뜨린 시각. BumpMeshes와 같은 순서. */
	TArray<double> PopTimes;

	/** 돌기마다 솟은 정도. 차단기는 짝이 되는 부품을 끼우면 0으로 줄어든다. */
	TArray<float> BumpHeights;

	UPROPERTY()
	TArray<FPuzzleHatch> Hatches;

	UPROPERTY()
	TArray<FPuzzleTrail> Trails;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> GlowMaterial;

	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> FloorMarks;

	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> BiasMarks;

	UPROPERTY()
	TObjectPtr<UStaticMesh> CubeMesh;

	UPROPERTY()
	TObjectPtr<UStaticMesh> PlaneMesh;

	UPROPERTY()
	TObjectPtr<UStaticMesh> CylinderMesh;

	UPROPERTY()
	TObjectPtr<UStaticMesh> CoreMesh;

	UPROPERTY()
	TObjectPtr<UStaticMesh> BlockMesh;

	UPROPERTY()
	TObjectPtr<UStaticMesh> BallMesh;

	UPROPERTY()
	TObjectPtr<UStaticMesh> GateMesh;

	UPROPERTY()
	TObjectPtr<UStaticMesh> OutlineMesh;

	/** 물을 먹고 자란 씨앗. */
	UPROPERTY()
	TObjectPtr<UStaticMesh> HedgeMesh;

	UPROPERTY()
	TObjectPtr<UStaticMesh> SeedMesh;

	UPROPERTY()
	TObjectPtr<UStaticMesh> HatchDoorMesh;

	UPROPERTY()
	TObjectPtr<UStaticMesh> PadlockMesh;

	UPROPERTY()
	TObjectPtr<UStaticMesh> LockBandMesh;

	UPROPERTY()
	TObjectPtr<UStaticMesh> CrystalMesh;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> SurfaceMaterial;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> GlassMaterial;

	/** 몸통의 금속. */
	UPROPERTY()
	TObjectPtr<UMaterialInterface> MetalMaterial;

	/** 몸통의 돌. 자연을 담은 큐브에 쓴다. */
	UPROPERTY()
	TObjectPtr<UMaterialInterface> StoneMaterial;

	/** CubeBody의 몸통에 쓰는 모델과 재질. */
	UPROPERTY()
	TMap<FName, TObjectPtr<UStaticMesh>> BodyMeshes;

	UPROPERTY()
	TMap<FName, TObjectPtr<UMaterialInterface>> BodyMaterials;

	UPROPERTY()
	TObjectPtr<UStaticMesh> UrchinMesh;

	UPROPERTY()
	TObjectPtr<UStaticMesh> HatchBaseMesh;

	UPROPERTY()
	TObjectPtr<UStaticMesh> HatchDomeMesh;

	UPROPERTY()
	TObjectPtr<UStaticMesh> HatchLampsMesh;

	/** 테마마다 한 벌씩 있는 효과음. EPuzzleTheme 순서이다. */
	UPROPERTY()
	TArray<FThemeSounds> ThemeSounds;

	UPROPERTY()
	TObjectPtr<USoundBase> BubbleSound;

	UPROPERTY()
	TObjectPtr<USoundBase> WarpSound;

	UPROPERTY()
	TObjectPtr<USoundBase> TunnelSound;

	UPROPERTY()
	TObjectPtr<USoundBase> HatchSound;

	UPROPERTY()
	TObjectPtr<USoundBase> CaramelSound;

	UPROPERTY()
	TObjectPtr<USoundBase> JellySound;
};
