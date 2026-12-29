#pragma once

#include "Game/PuzzleCube.h"
#include "Game/PuzzleVisuals.h"

/** 몸통의 장식을 놓는 자리. */
enum class ECubeTrim : uint8
{
	Whole,	// 큐브 전체에 한 번 두른다.
	Faces,	// 여섯 면에 하나씩 놓는다.
	Corners,	// 여섯 면의 네 귀퉁이 칸마다 하나씩 놓는다.
	Lights	// 여섯 면에 놓고, 그 면의 부품을 끼우면 켠다.
};

/** 몸통에 붙는 장식 하나. 다섯 배로 저장되어 있다. */
struct FCubeTrim
{
	const TCHAR* Mesh;
	FLinearColor Color;
	FPuzzleFinish Finish;
	ECubeTrim Place = ECubeTrim::Whole;
	/** 이 부품을 끼우면 그 구멍에서부터 번져 나가며 돋는다. 비우면 처음부터 붙어 있다. */
	const TCHAR* GrownBy = nullptr;
	/** 완성품이 섰을 때의 위아래에 맞춰 놓는지. 위에서 흘러내리는 크림 같은 것에 쓴다. */
	bool bStands = false;
	/** 귀퉁이마다 번갈아 쓰는 색. 비우면 모두 Color이다. */
	TArray<FLinearColor> Colors;
};

/** 바다, 외계, 과자 묶음의 큐브마다 다른 몸통. 모델의 한 변은 100이다. */
struct FCubeBody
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
	TArray<FCubeTrim> Trims;
	/** 돌기의 재질이 몸통과 다를 때만 쓴다. */
	const TCHAR* BlockMaterial = nullptr;
	/** 부품을 하나도 끼우지 않았을 때 몸통의 색에 곱하는 색. 끼울수록 제 색이 된다. */
	FLinearColor Raw = FLinearColor::White;
};

namespace CubeBody
{
	/** 묶음의 모습을 그대로 따르는 큐브이면 nullptr이다. */
	const FCubeBody* Find(const FPuzzleCube& Cube);
	/** 몸통 한 칸의 색. */
	FLinearColor GetColor(const FPuzzleCube& Cube, const FIntVector& Cell);
	/** 몸통 한 칸을 누이는 방향. */
	FQuat GetFacing(const FPuzzleCube& Cube, const FIntVector& Cell);
	/** 모든 모습에 쓰는 모델과 재질의 이름. */
	TArray<const TCHAR*> GetMeshNames();
	TArray<const TCHAR*> GetMaterialNames();
}
