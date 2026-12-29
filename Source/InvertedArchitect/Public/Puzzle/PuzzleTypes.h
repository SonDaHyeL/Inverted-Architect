#pragma once

#include "CoreMinimal.h"

/** 큐브 기준 6방향. 같은 축의 두 방향은 이웃한 값이다. */
enum class EPuzzleDir : uint8
{
	PosX, NegX,
	PosY, NegY,
	PosZ, NegZ
};

inline constexpr EPuzzleDir AllPuzzleDirs[] = {
	EPuzzleDir::PosX, EPuzzleDir::NegX,
	EPuzzleDir::PosY, EPuzzleDir::NegY,
	EPuzzleDir::PosZ, EPuzzleDir::NegZ
};

INVERTEDARCHITECT_API FIntVector PuzzleDirToVector(EPuzzleDir Dir);

/** 두 방향이 직각이면 true. 한 번의 90도 회전으로 갈 수 있는 관계다. */
constexpr bool ArePerpendicular(EPuzzleDir A, EPuzzleDir B)
{
	return (static_cast<uint8>(A) / 2) != (static_cast<uint8>(B) / 2);
}

enum class EPuzzleGravity : uint8
{
	Normal,	// 공방 바닥 쪽으로 떨어진다. 큐브 회전에 반응한다.
	Biased	// 큐브에 붙은 편향 화살표 쪽으로 떨어진다. 중력 회전에 반응한다.
};

enum class EPuzzleMoveKind : uint8
{
	RotateCube,
	RotateBias
};

/**
 * 조작 한 번. 회전축 대신 회전 뒤의 방향으로 표현한다.
 * RotateCube는 새 바닥 면, RotateBias는 새 편향 방향이다 (둘 다 큐브 기준).
 * 수직축 큐브 회전은 상태를 바꾸지 않으므로 여기에 포함하지 않는다.
 */
struct FPuzzleMove
{
	EPuzzleMoveKind Kind = EPuzzleMoveKind::RotateCube;
	EPuzzleDir NewDir = EPuzzleDir::NegZ;
};

struct FPuzzlePart
{
	FName Id;
	EPuzzleGravity Gravity = EPuzzleGravity::Normal;
	FIntVector Start = FIntVector::ZeroValue;

	/** 비어 있으면 조립되지 않는 받침이다. 받침은 제 Phase가 끝나면 사라진다. 다른 부품은 이 구멍에 들어가지 못한다. */
	TOptional<FIntVector> Slot;

	/** 이 Phase가 시작될 때 나타난다. 그전에는 없는 것과 같다. */
	int32 Phase = 0;

	/** 구멍이 열리는 Phase. Phase보다 늦으면 그때까지는 받침으로만 쓴다. */
	int32 SlotPhase = 0;
	int32 GetSlotPhase() const { return FMath::Max(Phase, SlotPhase); }

	/** 이 부품을 끼워야 구멍까지 갈 길이 열린다. 규칙에는 영향이 없고, 그전까지 다른 색으로 보여주는 데에만 쓴다. */
	FName WaitsFor;

	/** 이 부품을 끼우면 중력의 종류가 반대로 바뀐다. 구멍은 바뀐 뒤에만 열린다. 바뀌지 않는 부품이면 비어 있다. */
	FName TurnedBy;
	/** 구멍에 들어갈 때의 중력. */
	EPuzzleGravity GetSlotGravity() const { return TurnedBy.IsNone() == (Gravity == EPuzzleGravity::Normal) ? EPuzzleGravity::Normal : EPuzzleGravity::Biased; }
};

/** 부품을 멈춰 세우는 돌기. 정해진 Phase 동안에만 솟아 있다. OpenedBy가 있으면 그 부품을 끼울 때 내려가는 차단기이고, RaisedBy가 있으면 그때 솟는 디딤돌이다. */
struct FPuzzleBump
{
	FIntVector Cell = FIntVector::ZeroValue;
	int32 Phase = 0;
	FName OpenedBy;
	/** 이 부품을 끼우면 솟아오르는 디딤돌이면 그 부품의 Id. 다른 부품이 그 칸에 있으면 비켜날 때까지 기다린다. */
	FName RaisedBy;
	/** 씨앗인지. 처음에는 비어 있는 칸과 같고, 물이 닿으면 자라서 그 Phase 동안 돌기가 된다. 부품이 그 칸에 있으면 비켜난 뒤에 자란다. */
	bool bSeed = false;
	/** 성게인지. 돌기처럼 막지만, 떠오르다 닿은 부품의 방울을 터뜨린다. */
	bool bUrchin = false;
	/** 해치인지. 한 수마다 솟았다 들어가기를 되풀이한다. 솟을 칸에 부품이 있으면 비켜날 때까지 기다린다. */
	bool bHatch = false;
	/** 해치가 그 Phase를 시작할 때 들어가 있는지. */
	bool bSunk = false;

	/** 솟거나 내려가게 하는 부품. 늘 솟아 있으면 비어 있다. */
	FName GetKey() const { return OpenedBy.IsNone() ? RaisedBy : OpenedBy; }
};

/** 겉면에 붙어 물을 흘리는 샘. 물은 일반 부품처럼 공방 바닥 쪽으로 떨어지고, 아래가 막히면 Spout 쪽으로 꺾인다. 정해진 Phase 동안에만 흐른다. */
struct FPuzzleSpring
{
	FIntVector Cell = FIntVector::ZeroValue;
	/** 샘이 붙은 면을 따라가는 방향. 큐브에 새겨져 있어 함께 돈다. */
	EPuzzleDir Spout = EPuzzleDir::PosX;
	int32 Phase = 0;
	/** 이 부품을 끼워야 흐르기 시작하는 수문이면 그 부품의 Id. */
	FName OpenedBy;
};

/** 겉면에 붙어 공기방울을 내는 구멍. 지나가던 일반 부품을 방울로 감싸 그 자리에 붙든다. 감싸인 부품은 다음 조작부터 위로 떠오른다. 정해진 Phase 동안에만 있다. */
struct FPuzzleVent
{
	FIntVector Cell = FIntVector::ZeroValue;
	int32 Phase = 0;
};

/** 큐브 한가운데를 꿰뚫는 통로. 마주 보는 두 면의 가운데에 입구가 있고, 부품은 축을 따라서만 지나간다. 정해진 Phase 동안에만 뚫려 있다. */
struct FPuzzleTunnel
{
	/** 통로가 뻗은 축. 같은 축의 어느 방향이든 같다. */
	EPuzzleDir Axis = EPuzzleDir::PosZ;
	int32 Phase = 0;
};

/** 짝을 이루는 웜홀 한 쌍. 떨어지던 부품이 한쪽에 들어가면 다른 쪽에서 나와 같은 방향으로 계속 떨어진다. 부품마다 한 조작에 한 번만 지나고, 나갈 곳에 부품이 있으면 빈 칸과 같다. 정해진 Phase 동안에만 열려 있다. */
struct FPuzzleWormhole
{
	FIntVector A = FIntVector::ZeroValue;
	FIntVector B = FIntVector::ZeroValue;
	int32 Phase = 0;
};

/** 겉면에 고인 캐러멜. 지나가던 부품이 종류와 관계없이 달라붙어 그 자리에 멈추고, 다음 조작부터 다시 떨어진다. 정해진 Phase 동안에만 있다. */
struct FPuzzleCaramel
{
	FIntVector Cell = FIntVector::ZeroValue;
	int32 Phase = 0;
};

/** 겉면에 붙은 젤리. 떨어지던 부품이 닿으면 종류와 관계없이 Kick 쪽으로 튕겨 막힐 때까지 미끄러지고, 거기서 다시 떨어진다. 부품마다 한 조작에 한 번만 튕기고, Kick 쪽이 막혀 있으면 빈 칸과 같다. 정해진 Phase 동안에만 있다. */
struct FPuzzleJelly
{
	FIntVector Cell = FIntVector::ZeroValue;
	/** 젤리가 붙은 면을 따라가는 방향. 큐브에 새겨져 있어 함께 돈다. */
	EPuzzleDir Kick = EPuzzleDir::PosX;
	int32 Phase = 0;
};

/** 변하지 않는 레벨 정의. */
struct FPuzzleLevel
{
	/** 축마다 칸 수. 정육면체가 아니어도 된다. */
	FIntVector GridSize = FIntVector(5);
	int32 NumPhases = 1;

	/** 이 Phase부터 중력 회전을 쓸 수 있다. */
	int32 BiasUnlockPhase = 0;

	EPuzzleDir StartFloor = EPuzzleDir::NegZ;
	EPuzzleDir StartBias = EPuzzleDir::NegZ;

	/** true면 맨 바깥 한 겹만 비어 있어 부품이 겉면을 따라 움직인다. 안쪽은 구멍(Slot)만 뚫려 있다. */
	bool bSolidCore = false;

	/** 항상 막혀 있는 칸. */
	TArray<FIntVector> Walls;
	TArray<FPuzzleBump> Bumps;
	/** Phase마다 하나까지. 여러 물이 만나면 부품이 끝없이 오갈 수 있다. */
	TArray<FPuzzleSpring> Springs;
	/** 공기방울 구멍이 있는 Phase에는 샘을 두지 않는다. 물에 떠밀리면서 떠오르면 끝없이 오갈 수 있다. */
	TArray<FPuzzleVent> Vents;
	/** Phase마다 하나까지. 단단한 속이 있는 큐브에만 둔다. */
	TArray<FPuzzleTunnel> Tunnels;
	/** Phase마다 한 쌍까지. 겉면의 칸에만 둔다. */
	TArray<FPuzzleWormhole> Wormholes;
	/** 겉면의 칸에만 둔다. 웜홀의 출구와 샘이 있는 Phase에는 두지 않는다. */
	TArray<FPuzzleCaramel> Caramels;
	/** Phase마다 하나까지, 겉면의 칸에만 둔다. 샘, 공기방울, 웜홀이 있는 Phase에는 두지 않는다. */
	TArray<FPuzzleJelly> Jellies;
	TArray<FPuzzlePart> Parts;

	bool IsInside(const FIntVector& Cell) const { return Cell.GetMin() >= 0 && (GridSize - Cell).GetMin() > 0; }

	bool IsCore(const FIntVector& Cell) const
	{
		return bSolidCore && Cell.GetMin() > 0 && (GridSize - Cell).GetMin() > 1;
	}

	/** 그 Phase에 흐르는 샘. 없으면 null. */
	const FPuzzleSpring* FindSpring(int32 Phase) const { return Springs.FindByPredicate([Phase](const FPuzzleSpring& Spring) { return Spring.Phase == Phase; }); }

	/** 그 Phase에 이 칸에서 공기방울이 나오는지. */
	bool HasVent(const FIntVector& Cell, int32 Phase) const { return Vents.ContainsByPredicate([&](const FPuzzleVent& Vent) { return Vent.Cell == Cell && Vent.Phase == Phase; }); }

	/** 그 Phase에 해치가 있는지. */
	bool HasHatch(int32 Phase) const { return Bumps.ContainsByPredicate([Phase](const FPuzzleBump& Bump) { return Bump.bHatch && Bump.Phase == Phase; }); }

	/** 그 Phase에 이 칸에 캐러멜이 있는지. */
	bool HasCaramel(const FIntVector& Cell, int32 Phase) const { return Caramels.ContainsByPredicate([&](const FPuzzleCaramel& Caramel) { return Caramel.Cell == Cell && Caramel.Phase == Phase; }); }

	/** 그 Phase에 이 칸에 있는 젤리. 없으면 null. */
	const FPuzzleJelly* FindJelly(const FIntVector& Cell, int32 Phase) const { return Jellies.FindByPredicate([&](const FPuzzleJelly& Jelly) { return Jelly.Cell == Cell && Jelly.Phase == Phase; }); }

	/** 그 Phase에는 파란 부품이 없어도 중력을 돌리면 다른 것이 움직이는지. 그런 때에는 파란 부품이 남아 있어야 돌릴 수 있다. */
	bool StirsOnAnyMove(int32 Phase) const { return HasHatch(Phase) || Caramels.ContainsByPredicate([Phase](const FPuzzleCaramel& Caramel) { return Caramel.Phase == Phase; }); }

	/** 그 Phase에 뚫려 있는 통로. 없으면 null. */
	const FPuzzleTunnel* FindTunnel(int32 Phase) const { return Tunnels.FindByPredicate([Phase](const FPuzzleTunnel& Tunnel) { return Tunnel.Phase == Phase; }); }

	/** 그 Phase에 이 칸의 웜홀이 이어지는 칸. 웜홀이 없으면 비어 있다. */
	TOptional<FIntVector> FindWormholeExit(const FIntVector& Cell, int32 Phase) const
	{
		const FPuzzleWormhole* Wormhole = Wormholes.FindByPredicate([&](const FPuzzleWormhole& Each) { return Each.Phase == Phase && (Each.A == Cell || Each.B == Cell); });
		return Wormhole ? (Wormhole->A == Cell ? Wormhole->B : Wormhole->A) : TOptional<FIntVector>();
	}

	/** 그 Phase에 통로가 지나는 속 칸인지. 통로가 막혔는지는 따지지 않는다. */
	INVERTEDARCHITECT_API bool IsTunnelCell(const FIntVector& Cell, int32 Phase) const;

	/** 통로로 지나갈 수 있는지. 입구에 부품을 끼우면 막히지만, 안에 남은 부품이 있으면 빠져나갈 때까지 기다린다. PartCells와 Assembled는 FPuzzleState의 것과 같다. */
	INVERTEDARCHITECT_API bool IsTunnelOpen(int32 Phase, const TArray<FIntVector>& PartCells, const TArray<bool>& Assembled) const;

	/** 수문이 열려 물이 흐르는지. Assembled는 FPuzzleState의 것과 같다. */
	INVERTEDARCHITECT_API bool IsOpen(const FPuzzleSpring& Spring, const TArray<bool>& Assembled) const;

	/** 그 Phase에 부품이 놓여 있는지. */
	bool IsActive(int32 PartIndex, int32 Phase) const
	{
		const FPuzzlePart& Part = Parts[PartIndex];
		return Part.Slot.IsSet() ? Part.Phase <= Phase : Part.Phase == Phase;
	}

	/** 짝이 되는 부품이 끼워져 중력이 바뀌었는지. Assembled는 FPuzzleState의 것과 같다. */
	INVERTEDARCHITECT_API bool HasTurned(int32 PartIndex, const TArray<bool>& Assembled) const;
	EPuzzleGravity GetGravity(int32 PartIndex, const TArray<bool>& Assembled) const { return HasTurned(PartIndex, Assembled) ? Parts[PartIndex].GetSlotGravity() : Parts[PartIndex].Gravity; }
	/** 부품이 제 구멍에 들어갈 수 있는지. */
	bool IsSlotOpen(int32 PartIndex, int32 Phase, const TArray<bool>& Assembled) const { return Parts[PartIndex].GetSlotPhase() <= Phase && (Parts[PartIndex].TurnedBy.IsNone() || HasTurned(PartIndex, Assembled)); }

	/** 편향 중력을 돌릴 일이 남아 있는지. 구멍에 들어가지 않은 편향 부품이나 곧 편향 부품이 될 것이 있을 때만 그렇다. */
	INVERTEDARCHITECT_API bool NeedsBias(int32 Phase, const TArray<bool>& Assembled) const;

	/** 그 Phase에 돌기가 솟아 있는지. Assembled, Grown, bHatchesTurned는 FPuzzleState의 것과 같다. */
	INVERTEDARCHITECT_API bool IsBumpUp(int32 BumpIndex, int32 Phase, const TArray<bool>& Assembled, const TArray<bool>& Grown, bool bHatchesTurned) const;

	/** 기획서 4장의 데모 스테이지. 첫 번째 큐브인 시계이다. */
	static INVERTEDARCHITECT_API FPuzzleLevel MakeDemo();
	/** 두 번째 큐브인 오르골. */
	static INVERTEDARCHITECT_API FPuzzleLevel MakeMusicBox();
	/** 세 번째 큐브인 태엽 새. */
	static INVERTEDARCHITECT_API FPuzzleLevel MakeClockworkBird();
	/** 네 번째 큐브인 증기 기관차. */
	static INVERTEDARCHITECT_API FPuzzleLevel MakeSteamTrain();
	/** 다섯 번째 큐브인 등대. 세로로 길다. */
	static INVERTEDARCHITECT_API FPuzzleLevel MakeLighthouse();
	/** 여섯 번째 큐브인 천구의. 중력이 바뀌는 부품이 나온다. */
	static INVERTEDARCHITECT_API FPuzzleLevel MakeCelestialGlobe();
	/** 일곱 번째 큐브인 정원. 물이 처음 나온다. */
	static INVERTEDARCHITECT_API FPuzzleLevel MakeGarden();
	/** 여덟 번째 큐브인 물레방아. 부품이 여는 수문이 나온다. */
	static INVERTEDARCHITECT_API FPuzzleLevel MakeWatermill();
	/** 아홉 번째 큐브인 연못. 파란 부품을 둑으로 쓴다. */
	static INVERTEDARCHITECT_API FPuzzleLevel MakePond();
	/** 열 번째 큐브인 큰 나무. 세로로 길고, 물을 먹고 자라는 씨앗이 나온다. */
	static INVERTEDARCHITECT_API FPuzzleLevel MakeGreatTree();
	/** 열한 번째 큐브인 폭포섬. 수문과 씨앗이 함께 나온다. */
	static INVERTEDARCHITECT_API FPuzzleLevel MakeWaterfallIsland();
	/** 열두 번째 큐브인 사계절. 단계마다 계절이 바뀌고, 자연의 규칙이 모두 섞인다. */
	static INVERTEDARCHITECT_API FPuzzleLevel MakeSeasons();
	/** 열세 번째 큐브인 산호초. 공기방울이 처음 나온다. */
	static INVERTEDARCHITECT_API FPuzzleLevel MakeCoralReef();
	/** 열네 번째 큐브인 진주조개. 떠오르는 부품을 파란 부품으로 막아 세운다. */
	static INVERTEDARCHITECT_API FPuzzleLevel MakePearlClam();
	/** 열다섯 번째 큐브인 난파선. 방울을 터뜨리는 성게가 나온다. */
	static INVERTEDARCHITECT_API FPuzzleLevel MakeShipwreck();
	/** 열여섯 번째 큐브인 잠수함. 한 수마다 솟았다 들어가는 해치가 나온다. */
	static INVERTEDARCHITECT_API FPuzzleLevel MakeSubmarine();
	/** 열일곱 번째 큐브인 해저 신전. 먼저 끼운 부품이 올린 기둥이 다른 부품의 길을 만든다. */
	static INVERTEDARCHITECT_API FPuzzleLevel MakeSeaTemple();
	/** 열여덟 번째 큐브인 고래. 옆으로 길고, 바다의 규칙이 모두 섞인다. */
	static INVERTEDARCHITECT_API FPuzzleLevel MakeWhale();
	/** 열아홉 번째 큐브인 로켓. 한가운데를 꿰뚫는 통로가 처음 나온다. */
	static INVERTEDARCHITECT_API FPuzzleLevel MakeRocket();
	/** 스무 번째 큐브인 비행접시. 다른 부품이 통로의 뚜껑을 열어 준다. */
	static INVERTEDARCHITECT_API FPuzzleLevel MakeSaucer();
	/** 스물한 번째 큐브인 탐사차. 짝을 이루는 웜홀이 처음 나온다. */
	static INVERTEDARCHITECT_API FPuzzleLevel MakeRover();
	/** 스물두 번째 큐브인 로봇. 통로와 웜홀이 함께 나온다. */
	static INVERTEDARCHITECT_API FPuzzleLevel MakeRobot();
	/** 스물세 번째 큐브인 우주 정거장. 통로와 웜홀에 디딤돌과 뚜껑이 더해진다. */
	static INVERTEDARCHITECT_API FPuzzleLevel MakeStation();
	/** 스물네 번째 큐브인 웜홀. 외계의 규칙이 모두 섞인다. */
	static INVERTEDARCHITECT_API FPuzzleLevel MakeWormhole();
	/** 스물다섯 번째 큐브인 컵케이크. 부품이 달라붙는 캐러멜이 처음 나온다. */
	static INVERTEDARCHITECT_API FPuzzleLevel MakeCupcake();
	/** 스물여섯 번째 큐브인 사탕 뽑기 기계. 부품을 튕기는 젤리가 처음 나온다. */
	static INVERTEDARCHITECT_API FPuzzleLevel MakeGumball();
	/** 스물일곱 번째 큐브인 초콜릿 상자. 캐러멜에 받침과 차단기가 더해진다. */
	static INVERTEDARCHITECT_API FPuzzleLevel MakeChocolate();
	/** 스물여덟 번째 큐브인 아이스크림 트럭. 노란 부품과 파란 부품을 함께 젤리로 튕긴다. */
	static INVERTEDARCHITECT_API FPuzzleLevel MakeIcecream();
	/** 스물아홉 번째 큐브인 초콜릿 분수. 캐러멜과 젤리가 함께 나온다. */
	static INVERTEDARCHITECT_API FPuzzleLevel MakeFountain();
	/** 서른 번째 큐브인 과자 집. 과자의 규칙이 모두 섞인다. */
	static INVERTEDARCHITECT_API FPuzzleLevel MakeHouse();

private:
	INVERTEDARCHITECT_API void AddPart(FName Id, EPuzzleGravity Gravity, FIntVector Start, TOptional<FIntVector> Slot, int32 Phase, int32 SlotPhase = 0);
};

/** 변하는 퍼즐 상태 전체. 이 구조체만 저장하면 완전히 되돌릴 수 있다. */
struct FPuzzleState
{
	EPuzzleDir FloorDir = EPuzzleDir::NegZ;
	EPuzzleDir BiasDir = EPuzzleDir::NegZ;

	/** FPuzzleLevel::Parts와 같은 순서. */
	TArray<FIntVector> PartCells;
	TArray<bool> Assembled;
	/** 물을 먹고 자란 씨앗인지. FPuzzleLevel::Bumps와 같은 순서. */
	TArray<bool> Grown;
	/** 공기방울에 싸여 위로 떠오르는 부품인지. FPuzzleLevel::Parts와 같은 순서. 구멍에 끼우거나 성게에 닿으면 터진다. */
	TArray<bool> Wrapped;
	/** 해치가 단계를 시작할 때와 반대로 되어 있는지. 해치가 없는 단계에서는 늘 false이다. */
	bool bHatchesTurned = false;

	/** NumPhases와 같으면 클리어. */
	int32 CurrentPhase = 0;

	bool operator==(const FPuzzleState& Other) const = default;
};

enum class EPuzzleEventType : uint8
{
	PartFell,
	PartSwept,	// 물에 떠밀렸다.
	PartFloated,	// 방울에 싸여 떠올랐다.
	PartWrapped,	// 방울에 싸였다.
	PartWarped,	// 웜홀로 들어가 다른 쪽으로 나왔다.
	PartBounced,	// 젤리에 튕겨 옆으로 미끄러졌다.
	PartPopped,	// 성게에 닿아 방울이 터졌다. To는 성게의 칸이다.
	SeedGrown,	// PartIndex는 FPuzzleLevel::Bumps의 번호이다.
	PartAssembled,
	PhaseCompleted
};

/** 조작 결과를 일어난 순서대로 기록한다. 연출은 이 목록을 재생하면 된다. */
struct FPuzzleEvent
{
	EPuzzleEventType Type = EPuzzleEventType::PartFell;
	int32 PartIndex = INDEX_NONE;	// PhaseCompleted에서는 쓰지 않는다.
	FIntVector From = FIntVector::ZeroValue;
	FIntVector To = FIntVector::ZeroValue;
	int32 Phase = INDEX_NONE;		// PhaseCompleted에서 끝난 Phase.
};
