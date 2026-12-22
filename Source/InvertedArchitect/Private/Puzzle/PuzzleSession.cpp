#include "Puzzle/PuzzleSession.h"

#include "Puzzle/PuzzleSolver.h"

FPuzzleSession::FPuzzleSession(FPuzzleLevel InLevel)
	: Level(MoveTemp(InLevel))
{
	Current.State = FPuzzleSolver::MakeInitialState(Level);
	Current.PhaseStart = Current.State;
}

bool FPuzzleSession::TryMove(const FPuzzleMove& Move, TArray<FPuzzleEvent>* OutEvents)
{
	if (!FPuzzleSolver::CanApplyMove(Level, Current.State, Move))
	{
		return false;
	}
	History.Add(Current);
	FPuzzleSolver::ApplyMove(Level, Current.State, Move, OutEvents);
	if (Current.State.CurrentPhase != Current.PhaseStart.CurrentPhase)
	{
		Current.PhaseStart = Current.State;
	}
	return true;
}

bool FPuzzleSession::Undo()
{
	if (History.IsEmpty())
	{
		return false;
	}
	Current = History.Pop();
	return true;
}

bool FPuzzleSession::ResetPhase()
{
	if (Current.State == Current.PhaseStart)
	{
		return false;
	}
	History.Add(Current);
	Current.State = Current.PhaseStart;
	return true;
}

bool FPuzzleSession::IsCleared() const
{
	return FPuzzleSolver::IsCleared(Level, Current.State);
}
