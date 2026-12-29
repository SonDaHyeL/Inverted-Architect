#include "Puzzle/PuzzleSession.h"

#include "Puzzle/PuzzleSolver.h"

FPuzzleSession::FPuzzleSession(FPuzzleLevel InLevel)
	: Level(MoveTemp(InLevel))
{
	Restart();
}

void FPuzzleSession::Restart()
{
	Current.State = FPuzzleSolver::MakeInitialState(Level);
	Current.PhaseStart = Current.State;
	History.Reset();
}

void FPuzzleSession::Finish()
{
	Restart();
	FPuzzleState& State = Current.State;
	State.CurrentPhase = Level.NumPhases;
	for (int32 Index = 0; Index < Level.Parts.Num(); ++Index)
	{
		if (Level.Parts[Index].Slot.IsSet())
		{
			State.Assembled[Index] = true;
			State.Wrapped[Index] = false;
			State.PartCells[Index] = Level.Parts[Index].Slot.GetValue();
		}
	}
	Current.PhaseStart = State;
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
	if (!CanUndo())
	{
		return false;
	}
	Current = History.Pop();
	return true;
}

bool FPuzzleSession::ResetPhase()
{
	if (!CanResetPhase())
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
