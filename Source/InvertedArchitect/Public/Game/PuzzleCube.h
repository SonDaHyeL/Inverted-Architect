#pragma once

#include "CoreMinimal.h"
#include "Puzzle/PuzzleTypes.h"
#include "Templates/SubclassOf.h"

class UCubeCaseComponent;
class UCubeDeviceComponent;

/** 공방에서 고를 수 있는 큐브 하나. 새 큐브는 GetPuzzleCubes에 한 줄을 더해 만든다. */
struct FPuzzleCube
{
	/** 완성 기록을 저장하는 이름. 바꾸면 기록이 사라진다. */
	const TCHAR* Key;
	FText Name;
	FPuzzleLevel Level;
	TSubclassOf<UCubeDeviceComponent> Device;
	TSubclassOf<UCubeCaseComponent> Case;
	/** 단계마다 보여주는 안내. */
	TArray<FText> Goals;
	/** 몸통의 색. 완성하면 ClearedColor로 밝아진다. */
	FLinearColor Color;
	FLinearColor ClearedColor;
	/** 몸통이 금속 대신 이끼가 번지는 돌인지. */
	bool bStone = false;
};

INVERTEDARCHITECT_API const TArray<FPuzzleCube>& GetPuzzleCubes();
