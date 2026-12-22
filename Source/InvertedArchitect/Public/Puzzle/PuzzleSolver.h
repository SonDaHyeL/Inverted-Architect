#pragma once

#include "Puzzle/PuzzleTypes.h"

/** 액터나 월드 없이 퍼즐 규칙만 계산한다. 같은 입력에는 항상 같은 결과를 낸다. */
struct INVERTEDARCHITECT_API FPuzzleSolver
{
	/** 시작 상태. 첫 Phase의 부품이 떨어져 멈춘 뒤의 상태를 돌려준다. */
	static FPuzzleState MakeInitialState(const FPuzzleLevel& Level, TArray<FPuzzleEvent>* OutEvents = nullptr);

	static bool CanApplyMove(const FPuzzleLevel& Level, const FPuzzleState& State, const FPuzzleMove& Move);

	/** 허용되지 않는 조작이면 상태를 그대로 두고 false를 돌려준다. */
	static bool ApplyMove(const FPuzzleLevel& Level, FPuzzleState& State, const FPuzzleMove& Move, TArray<FPuzzleEvent>* OutEvents = nullptr);

	static bool IsCleared(const FPuzzleLevel& Level, const FPuzzleState& State)
	{
		return State.CurrentPhase >= Level.NumPhases;
	}
};
