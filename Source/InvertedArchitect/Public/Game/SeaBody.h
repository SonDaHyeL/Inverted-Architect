#pragma once

#include "Game/PuzzleCube.h"
#include "Game/PuzzleVisuals.h"

/** 몸통에 늘 붙어 있는 쇠붙이 하나. */
struct FSeaTrim
{
	const TCHAR* Mesh;
	FLinearColor Color;
	FPuzzleFinish Finish;
};

/** 바다 묶음의 큐브마다 다른 몸통. 모델의 한 변은 100이다. */
struct FSeaBody
{
	const TCHAR* CoreMesh;
	/** 돌기로 솟은 블록. */
	const TCHAR* BlockMesh;
	const TCHAR* Material;
	FPuzzleFinish Finish;
	FLinearColor BlockColor;
	/** 채울수록 드러나는 것이 해조가 아니라 자개인지. */
	bool bNacre = false;
	/** 널빤지처럼 결이 있어 칸마다 누이는 방향을 바꾸는지. */
	bool bTurnsBlocks = false;
	/** 결이 흐르는 대리석인지. 돌기는 기둥이라 면에서 곧게 선다. */
	bool bMarble = false;
	/** 큐브 전체에 두르는 쇠붙이. 다섯 배로 저장되어 있다. */
	TArray<FSeaTrim> Trims;
};

namespace SeaBody
{
	const FSeaBody& Get(ESeaStyle Style);
	/** 몸통 한 칸의 색. */
	FLinearColor GetColor(const FPuzzleCube& Cube, const FIntVector& Cell);
	/** 몸통 한 칸을 누이는 방향. */
	FQuat GetFacing(ESeaStyle Style, const FIntVector& Cell);
	/** 모든 모습에 쓰는 모델과 재질의 이름. */
	TArray<const TCHAR*> GetMeshNames();
	TArray<const TCHAR*> GetMaterialNames();
}
