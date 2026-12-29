#pragma once

#include "Game/PuzzleVisuals.h"

/** 바닷속 큐브와 어항을 함께 꾸미는 큰 장식. 뿌리가 원점이고 위로 자란다. 모델은 다섯 배로 저장되어 있다. */
enum class EReefClump : uint8
{
	PinkBush,
	OrangeBush,
	RoseBush,
	VioletBush,
	VioletLowBush,
	PinkLowBush,
	VioletTubes,
	OrangeTubes,
	Fan,
	Leaf,
	Weed,
	Rock,
	Starfish,
	RoseStarfish,
	Scallop,
	Snail,
	/** 모서리에 붙는 도톰한 분홍 조가비와 크림빛 조가비. */
	PinkShell,
	CreamShell,
	Pearls,
	Turtle,
	Seahorse,
	/** 난파선의 녹슨 톱니바퀴, 감아 둔 밧줄, 나무통, 닻. */
	Gear,
	Rope,
	Barrel,
	Anchor,
	/** 잠수함의 둥근 창, 관, 밸브, 굴뚝. */
	Porthole,
	Pipe,
	Valve,
	Stack,
	Barnacles,
	/** 신전의 항아리. */
	Urn,
	Num
};

struct FReefClumpPiece
{
	const TCHAR* Mesh;
	FLinearColor Color;
	FPuzzleFinish Finish;
	/** 자개처럼 무지갯빛이 도는지. */
	bool bNacre = false;
};

namespace ReefClumps
{
	constexpr double MeshScale = 0.2;
	TArray<FReefClumpPiece> GetPieces(EReefClump Kind);
	/** 모든 장식에 쓰는 모델의 이름. */
	TArray<const TCHAR*> GetMeshNames();
	/** 위로 자라서 물결에 흔들리는 것인지. 나머지는 바닥에 붙어 있다. */
	bool IsTall(EReefClump Kind);
}
