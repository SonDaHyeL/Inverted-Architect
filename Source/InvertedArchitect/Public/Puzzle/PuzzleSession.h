#pragma once

#include "Puzzle/PuzzleTypes.h"

/** 한 판의 진행. 현재 상태와 되돌리기 기록을 관리한다. */
class INVERTEDARCHITECT_API FPuzzleSession
{
public:
	explicit FPuzzleSession(FPuzzleLevel InLevel);

	bool TryMove(const FPuzzleMove& Move, TArray<FPuzzleEvent>* OutEvents = nullptr);

	/** 직전 조작(초기화 포함)을 되돌린다. Phase 전환과 조립도 함께 되돌아간다. */
	bool Undo();

	/** 현재 Phase의 시작 상태로 돌아간다. Undo로 취소할 수 있다. */
	bool ResetPhase();

	const FPuzzleLevel& GetLevel() const { return Level; }
	const FPuzzleState& GetState() const { return Current.State; }
	bool IsCleared() const;

private:
	struct FSnapshot
	{
		FPuzzleState State;
		FPuzzleState PhaseStart;
	};

	FPuzzleLevel Level;
	FSnapshot Current;
	TArray<FSnapshot> History;
};
