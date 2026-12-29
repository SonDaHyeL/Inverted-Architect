#include "Misc/AutomationTest.h"

#include "Game/PuzzleCube.h"
#include "Puzzle/PuzzleOrientation.h"
#include "Puzzle/PuzzleSession.h"
#include "Puzzle/PuzzleSolver.h"
#include "Sound/SoundWave.h"

#if WITH_DEV_AUTOMATION_TESTS

namespace PuzzleTests
{
	constexpr EAutomationTestFlags Flags = EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter;

	constexpr FPuzzleMove Cube(EPuzzleDir Dir) { return {EPuzzleMoveKind::RotateCube, Dir}; }
	constexpr FPuzzleMove Bias(EPuzzleDir Dir) { return {EPuzzleMoveKind::RotateBias, Dir}; }

	/** 기획서 4장의 정답 예시. */
	TArray<TArray<FPuzzleMove>> DemoSolution()
	{
		using enum EPuzzleDir;
		return {
			{Cube(NegX)},
			{Cube(PosZ), Cube(PosY)},
			{Bias(NegY), Bias(NegZ)},
			{Cube(PosX), Bias(NegX), Bias(PosZ)},
			{Cube(PosZ), Bias(NegX), Bias(NegZ), Bias(NegY)}
		};
	}

	TArray<TArray<FPuzzleMove>> MusicBoxSolution()
	{
		using enum EPuzzleDir;
		return {
			{Bias(NegY), Bias(NegZ)},
			{Cube(PosX), Cube(PosY)},
			{Cube(PosX), Cube(NegY), Cube(NegX), Bias(PosX)},
			{Bias(NegZ), Bias(NegX), Cube(PosY), Cube(PosX), Cube(PosZ)},
			{Cube(NegX), Bias(PosY), Bias(NegZ), Bias(PosX), Bias(NegY)}
		};
	}

	TArray<TArray<FPuzzleMove>> BirdSolution()
	{
		using enum EPuzzleDir;
		return {
			{Bias(NegY), Bias(NegZ)},
			{Cube(NegX), Cube(NegY)},
			{Cube(NegZ), Bias(PosY), Bias(PosZ), Bias(PosX)},
			{Cube(PosX), Bias(NegY), Cube(PosZ), Cube(NegX), Cube(PosY)},
			{Cube(NegX), Cube(PosZ), Bias(NegZ), Bias(PosY), Bias(PosZ), Bias(NegX)}
		};
	}

	TArray<TArray<FPuzzleMove>> TrainSolution()
	{
		using enum EPuzzleDir;
		return {
			{Cube(NegX), Cube(PosZ), Cube(PosX)},
			{Cube(PosY), Cube(NegX), Cube(PosZ), Cube(PosX), Cube(NegY), Bias(PosY)},
			{Cube(PosX), Cube(PosY), Bias(PosX), Bias(NegZ), Bias(NegY), Bias(NegX)},
			{Cube(PosZ), Cube(NegX), Cube(NegZ), Cube(NegY), Bias(PosY), Bias(NegX), Bias(NegY), Bias(NegZ), Cube(PosZ)}
		};
	}

	TArray<TArray<FPuzzleMove>> LighthouseSolution()
	{
		using enum EPuzzleDir;
		return {
			{Bias(NegY), Bias(PosZ), Bias(PosY)},
			{Cube(NegX), Cube(PosZ), Cube(PosX), Bias(PosX), Bias(PosZ), Bias(NegY), Bias(NegX)},
			{Bias(PosY), Bias(PosX), Cube(NegZ), Cube(NegX), Cube(NegY)},
			{Bias(NegY), Bias(PosZ), Cube(PosZ), Bias(NegX), Cube(NegX), Bias(NegZ), Cube(PosY), Bias(PosY), Bias(PosZ), Cube(NegZ)}
		};
	}

	TArray<TArray<FPuzzleMove>> GlobeSolution()
	{
		using enum EPuzzleDir;
		return {
			{Bias(NegY), Bias(PosZ), Bias(PosY)},
			{Cube(NegX), Cube(PosZ), Cube(PosX), Cube(NegZ), Bias(PosZ), Bias(NegY), Bias(NegX)},
			{Cube(NegX), Cube(PosZ), Bias(PosZ), Bias(PosY), Bias(NegZ), Bias(PosX)},
			{Cube(PosX), Cube(NegZ), Bias(NegZ), Bias(PosY), Bias(NegX), Cube(NegX), Cube(PosY), Bias(PosZ), Bias(PosX), Bias(NegZ), Bias(NegY)}
		};
	}

	TArray<TArray<FPuzzleMove>> GardenSolution()
	{
		using enum EPuzzleDir;
		return {
			{Cube(NegY), Cube(PosZ), Cube(PosY)},
			{Bias(NegY), Bias(PosZ), Bias(NegX), Bias(PosY), Bias(NegZ), Cube(PosZ)},
			{Bias(NegY), Cube(NegY), Bias(PosZ), Bias(PosX), Bias(PosY), Bias(NegX)},
			{Cube(NegX), Cube(PosY), Bias(PosY), Bias(PosZ), Bias(NegY), Cube(PosX), Cube(NegZ), Bias(PosX), Cube(NegY)}
		};
	}

	TArray<TArray<FPuzzleMove>> WatermillSolution()
	{
		using enum EPuzzleDir;
		return {
			{Cube(PosY), Cube(PosX), Cube(PosZ), Cube(NegX), Bias(NegX), Bias(NegZ), Bias(PosX)},
			{Cube(NegY), Cube(PosX), Bias(NegY), Cube(PosZ), Cube(NegX), Cube(PosY)},
			{Cube(NegZ), Cube(PosX), Cube(NegY), Cube(PosX), Bias(PosX), Bias(PosY), Bias(NegX), Bias(PosZ)},
			{Cube(NegY), Cube(NegZ), Cube(NegX), Cube(PosZ), Cube(PosY), Bias(PosY), Bias(NegZ), Bias(NegY), Cube(NegZ)}
		};
	}

	TArray<TArray<FPuzzleMove>> PondSolution()
	{
		using enum EPuzzleDir;
		return {
			{Cube(NegX), Cube(NegY), Cube(NegZ), Cube(PosY), Cube(PosZ), Cube(PosX)},
			{Cube(PosZ), Cube(PosX), Cube(NegZ), Bias(NegX), Bias(PosY), Bias(NegZ), Bias(PosX), Bias(PosZ), Bias(NegY)},
			{Cube(PosX), Cube(PosZ), Cube(PosX), Cube(NegZ), Cube(NegX), Cube(PosY)},
			{Bias(NegZ), Bias(PosY), Bias(PosX), Bias(NegY), Cube(PosZ), Cube(PosX), Cube(NegZ), Cube(NegY), Bias(PosZ), Cube(NegX)}
		};
	}

	TArray<TArray<FPuzzleMove>> GreatTreeSolution()
	{
		using enum EPuzzleDir;
		return {
			{Cube(PosY), Cube(NegZ), Cube(NegY), Cube(PosZ), Cube(PosY)},
			{Cube(NegX), Cube(NegZ), Cube(NegY), Cube(PosZ), Bias(PosY), Bias(PosZ), Bias(NegX), Bias(NegY), Bias(NegZ)},
			{Cube(NegX), Cube(PosY), Cube(NegZ), Bias(NegX), Bias(PosZ), Bias(PosX), Bias(NegY), Bias(NegX)},
			{Cube(PosX), Bias(NegZ), Bias(NegY), Cube(PosY), Bias(PosZ), Cube(NegX), Cube(PosZ), Bias(NegX), Bias(NegZ), Bias(PosX), Cube(NegY)}
		};
	}

	TArray<TArray<FPuzzleMove>> IslandSolution()
	{
		using enum EPuzzleDir;
		return {
			{Cube(NegY), Cube(PosZ), Cube(PosY), Bias(NegX), Bias(PosZ), Bias(PosX), Bias(NegZ)},
			{Cube(NegX), Cube(NegY), Cube(NegZ), Bias(NegX), Cube(PosY), Bias(PosZ), Cube(PosZ), Cube(NegY), Cube(PosX)},
			{Bias(PosX), Bias(PosY), Cube(PosY), Cube(NegX), Bias(NegZ), Bias(NegX), Bias(NegZ), Bias(NegY)},
			{Cube(NegY), Cube(PosX), Bias(PosX), Bias(PosZ), Bias(NegX), Bias(NegZ), Bias(PosY), Bias(PosZ), Cube(PosY), Cube(NegZ), Cube(NegX)}
		};
	}

	TArray<TArray<FPuzzleMove>> SeasonsSolution()
	{
		using enum EPuzzleDir;
		return {
			{Cube(NegX), Cube(PosZ), Cube(PosX), Bias(NegY), Cube(NegZ), Cube(NegY), Cube(PosZ), Cube(PosX)},
			{Bias(PosX), Cube(NegZ), Bias(PosY), Cube(PosY), Bias(NegX), Cube(NegX), Bias(PosY), Bias(NegZ), Bias(NegY), Bias(PosZ)},
			{Cube(PosY), Cube(PosX), Bias(NegX), Bias(NegZ), Bias(PosY), Cube(NegY), Cube(NegX), Cube(PosY), Cube(NegZ), Cube(NegY)},
			{Cube(NegX), Cube(NegY), Bias(PosX), Bias(NegY), Bias(NegX), Cube(PosX), Cube(PosY), Cube(NegZ), Cube(NegX), Cube(PosZ), Cube(PosX), Cube(PosY), Cube(NegZ)}
		};
	}

	TArray<TArray<FPuzzleMove>> ReefSolution()
	{
		using enum EPuzzleDir;
		return {
			{Cube(NegX), Cube(PosY), Cube(PosZ)},
			{Cube(PosX), Cube(PosZ), Cube(NegY), Cube(PosX), Bias(NegY), Bias(PosZ), Bias(PosY)},
			{Cube(NegZ), Cube(PosY), Cube(NegX), Cube(NegY), Cube(NegZ), Cube(PosY)},
			{Bias(NegX), Bias(NegZ), Bias(NegY), Cube(NegZ), Cube(PosX), Cube(NegY), Cube(NegX), Bias(PosX), Cube(NegZ)}
		};
	}

	TArray<TArray<FPuzzleMove>> PearlSolution()
	{
		using enum EPuzzleDir;
		return {
			{Cube(NegX), Cube(NegY), Cube(NegZ), Cube(PosY), Cube(PosZ)},
			{Cube(NegY), Cube(NegZ), Cube(NegX), Cube(NegY), Cube(PosX), Bias(PosY), Bias(NegX), Bias(NegY)},
			{Cube(NegZ), Bias(NegX), Cube(NegX), Cube(PosY), Bias(NegY), Bias(PosX), Bias(PosY), Bias(PosZ)},
			{Cube(PosZ), Cube(NegY), Bias(NegY), Bias(PosZ), Bias(PosY), Bias(NegZ), Cube(NegZ), Cube(PosY), Cube(NegX), Bias(NegY), Bias(PosX), Bias(PosY)}
		};
	}

	TArray<TArray<FPuzzleMove>> WreckSolution()
	{
		using enum EPuzzleDir;
		return {
			{Cube(PosX), Cube(NegY), Cube(PosZ), Cube(NegX), Cube(NegY), Cube(PosX)},
			{Cube(PosZ), Cube(PosY), Cube(PosX), Cube(NegZ), Cube(PosY), Cube(PosZ), Cube(NegY), Bias(NegY), Bias(PosZ)},
			{Cube(NegX), Cube(PosY), Cube(PosZ), Cube(PosY), Cube(PosX), Cube(NegZ), Cube(PosY), Cube(PosZ)},
			{Cube(PosY), Bias(NegX), Bias(NegZ), Cube(NegZ), Cube(NegX), Cube(NegY), Cube(NegZ), Bias(NegY), Cube(NegX)}
		};
	}

	TArray<TArray<FPuzzleMove>> SubmarineSolution()
	{
		using enum EPuzzleDir;
		return {
			{Cube(PosY), Cube(NegX), Cube(PosY), Cube(PosX), Cube(NegY), Cube(NegZ)},
			{Cube(PosY), Bias(NegY), Bias(PosZ), Cube(NegZ), Bias(NegY), Bias(NegZ), Bias(PosY), Cube(NegY)},
			{Cube(PosZ), Cube(NegX), Bias(NegX), Cube(NegZ), Cube(PosY), Bias(PosY), Cube(NegX)},
			{Cube(PosZ), Cube(PosX), Cube(NegZ), Cube(PosY), Cube(PosZ), Cube(PosX), Bias(PosX), Bias(PosY), Bias(NegX), Cube(NegZ)}
		};
	}

	TArray<TArray<FPuzzleMove>> TempleSolution()
	{
		using enum EPuzzleDir;
		return {
			{Cube(PosY), Cube(NegX), Cube(PosZ), Cube(PosY), Cube(NegX), Cube(NegY), Cube(PosX)},
			{Cube(PosZ), Bias(PosY), Bias(PosZ), Bias(PosY), Bias(NegZ), Bias(NegY), Bias(PosZ), Cube(NegX), Cube(NegY), Cube(PosZ)},
			{Cube(PosY), Cube(PosZ), Cube(PosX), Cube(PosY), Cube(NegX), Cube(PosY), Bias(PosX), Cube(PosX), Cube(NegY)},
			{Cube(PosX), Bias(NegY), Cube(PosY), Bias(PosX), Bias(PosY), Bias(PosZ), Cube(NegZ), Cube(NegX), Cube(PosZ), Bias(NegX), Bias(NegZ), Bias(PosX), Cube(PosY)}
		};
	}

	TArray<TArray<FPuzzleMove>> WhaleSolution()
	{
		using enum EPuzzleDir;
		return {
			{Cube(PosX), Cube(PosZ), Cube(NegX), Cube(PosY), Cube(NegX), Cube(NegZ), Cube(PosX), Cube(PosZ)},
			{Bias(NegX), Bias(PosY), Cube(NegX), Cube(NegZ), Cube(PosX), Cube(PosZ), Cube(PosY), Cube(NegZ), Bias(NegZ), Bias(NegY)},
			{Cube(NegY), Cube(NegX), Cube(NegZ), Cube(PosX), Cube(PosZ), Cube(PosX), Bias(PosX), Cube(NegZ), Cube(NegX)},
			{Cube(PosZ), Cube(PosX), Cube(NegZ), Cube(PosY), Cube(PosX), Cube(NegY), Cube(NegX), Cube(NegZ), Cube(PosX), Bias(PosZ), Cube(NegY), Bias(PosX), Bias(NegZ), Bias(NegX)}
		};
	}

	TArray<TArray<FPuzzleMove>> RocketSolution()
	{
		using enum EPuzzleDir;
		return {
			{Bias(PosX), Bias(PosZ), Bias(NegX), Bias(NegZ), Bias(PosY), Bias(PosZ), Bias(NegY)},
			{Cube(NegX), Cube(PosZ), Cube(PosY), Cube(PosX), Cube(NegZ), Cube(NegY), Cube(PosZ), Cube(PosY)},
			{Cube(PosZ), Cube(PosY), Cube(NegZ), Bias(NegX), Cube(PosX), Cube(PosZ), Cube(NegX), Bias(PosZ), Bias(PosX)},
			{Cube(NegZ), Bias(NegZ), Cube(NegY), Cube(NegX), Cube(PosY), Bias(NegX), Bias(PosY), Bias(PosX), Bias(NegY), Bias(PosZ)},
			{Cube(PosX), Cube(NegY), Cube(NegX), Bias(NegX), Bias(NegZ), Cube(PosY), Cube(PosX), Cube(PosZ)}
		};
	}

	TArray<TArray<FPuzzleMove>> SaucerSolution()
	{
		using enum EPuzzleDir;
		return {
			{Bias(NegX), Bias(PosY), Bias(PosX), Bias(PosZ), Bias(PosY), Bias(NegZ), Bias(NegY)},
			{Bias(NegZ), Bias(PosX), Bias(PosZ), Bias(PosY), Bias(NegX), Bias(PosZ), Bias(NegY), Bias(PosX), Bias(PosZ), Bias(NegY), Bias(NegZ), Bias(PosY)},
			{Cube(PosY), Cube(NegZ), Cube(PosX), Cube(PosZ), Cube(PosX), Cube(NegY), Cube(NegX), Cube(NegZ), Cube(PosY), Cube(PosX), Cube(PosZ)},
			{Cube(PosX), Cube(NegZ), Bias(PosX), Bias(NegY), Cube(PosY), Bias(NegX), Cube(NegX), Cube(NegY), Cube(NegX), Cube(PosZ)}
		};
	}

	TArray<TArray<FPuzzleMove>> RoverSolution()
	{
		using enum EPuzzleDir;
		return {
			{Bias(PosY), Bias(PosZ), Bias(NegY), Bias(PosX), Bias(PosY)},
			{Cube(PosX), Cube(NegZ), Cube(NegX), Cube(PosZ), Cube(PosY), Cube(NegZ), Cube(NegY)},
			{Bias(NegZ), Bias(PosY), Bias(PosX), Bias(NegY), Bias(PosZ), Bias(PosX), Bias(NegZ), Bias(NegX), Bias(PosZ)},
			{Cube(NegX), Cube(NegZ), Cube(NegY), Cube(PosX), Cube(PosZ), Cube(NegX), Cube(PosY), Cube(NegZ), Cube(NegY), Cube(PosZ), Cube(PosX)}
		};
	}

	TArray<TArray<FPuzzleMove>> RobotSolution()
	{
		using enum EPuzzleDir;
		return {
			{Cube(PosY), Cube(PosZ), Cube(NegX), Cube(NegZ), Cube(NegY), Cube(NegZ), Cube(PosY), Cube(PosZ), Cube(NegY)},
			{Bias(PosX), Bias(PosZ), Bias(NegX), Bias(NegZ), Bias(NegX), Bias(PosZ), Bias(PosX), Bias(PosZ), Bias(PosX), Bias(NegZ), Bias(NegX)},
			{Cube(NegX), Cube(PosZ), Cube(PosY), Cube(NegZ), Cube(PosX), Cube(NegY), Cube(NegZ), Cube(PosY), Cube(PosZ)},
			{Cube(PosX), Cube(PosZ), Cube(NegX), Bias(PosY), Bias(PosX), Bias(PosZ), Bias(NegX), Bias(NegZ), Cube(NegY), Cube(NegZ), Bias(NegY), Bias(PosZ)},
			{Cube(PosX), Bias(NegY), Bias(NegZ), Cube(PosZ), Bias(PosY), Cube(PosY), Cube(NegZ), Cube(NegY), Bias(NegX), Cube(NegX), Cube(PosY)}
		};
	}

	TArray<TArray<FPuzzleMove>> StationSolution()
	{
		using enum EPuzzleDir;
		return {
			{Bias(PosX), Bias(PosZ), Bias(NegX), Bias(PosZ), Bias(PosX), Bias(NegZ), Bias(NegX)},
			{Cube(NegY), Cube(NegZ), Cube(PosY), Cube(PosZ), Cube(NegY), Cube(PosZ), Cube(PosX), Cube(PosZ), Cube(NegX), Cube(NegZ), Cube(PosX)},
			{Bias(PosY), Bias(PosX), Bias(PosZ), Bias(NegY), Bias(NegX), Bias(PosY), Bias(PosX), Bias(NegY), Bias(NegX), Bias(NegZ)},
			{Cube(PosY), Cube(NegX), Bias(PosY), Bias(PosZ), Bias(NegX), Bias(PosZ), Cube(NegZ), Cube(PosX), Cube(PosZ), Cube(NegX), Cube(NegZ)}
		};
	}

	TArray<TArray<FPuzzleMove>> WormholeSolution()
	{
		using enum EPuzzleDir;
		return {
			{Bias(PosY), Bias(PosZ), Bias(NegY), Bias(PosX), Bias(NegZ), Bias(NegX), Bias(NegZ), Bias(PosX), Bias(PosZ), Bias(PosY), Bias(NegZ), Bias(NegY)},
			{Cube(PosX), Cube(PosZ), Cube(NegY), Cube(NegZ), Cube(NegX), Cube(PosZ), Cube(PosX), Cube(NegZ), Cube(NegX), Cube(NegZ), Cube(PosX), Cube(PosZ), Cube(NegX)},
			{Cube(PosZ), Cube(NegY), Cube(PosX), Cube(PosZ), Bias(PosX), Bias(PosZ), Bias(PosY), Bias(PosZ), Cube(NegX), Cube(NegZ), Bias(NegX), Bias(NegZ)},
			{Cube(NegX), Bias(NegX), Cube(NegY), Cube(PosZ), Cube(NegX), Cube(PosZ), Bias(PosZ), Bias(PosY), Bias(NegZ), Cube(PosX), Cube(NegZ)}
		};
	}

	TArray<TArray<FPuzzleMove>> GumballSolution()
	{
		using enum EPuzzleDir;
		return {
			{Bias(NegX), Bias(PosZ), Bias(NegY), Bias(NegZ), Bias(PosX), Bias(PosZ), Bias(NegX), Bias(NegZ)},
			{Cube(NegX), Cube(NegZ), Cube(PosX), Cube(PosZ), Cube(PosX), Cube(PosY), Cube(NegX), Cube(NegY)},
			{Cube(PosX), Bias(NegX), Bias(NegY), Bias(PosX), Bias(PosZ), Cube(PosY), Cube(NegZ), Cube(NegX), Bias(NegX), Bias(NegZ), Bias(PosX)},
			{Cube(NegY), Cube(NegX), Cube(PosZ), Bias(PosY), Bias(NegX), Bias(NegY), Bias(PosX), Bias(NegZ), Cube(PosY), Cube(NegZ), Cube(NegY), Cube(PosZ), Bias(PosY)}
		};
	}

	TArray<TArray<FPuzzleMove>> ChocolateSolution()
	{
		using enum EPuzzleDir;
		return {
			{Cube(NegY), Cube(NegX), Cube(PosY), Cube(NegZ), Cube(PosX), Cube(PosZ), Cube(NegX)},
			{Bias(PosX), Bias(PosZ), Bias(NegY), Bias(NegZ), Bias(NegX), Bias(NegZ), Bias(NegX), Bias(PosY)},
			{Bias(NegX), Cube(NegY), Cube(PosZ), Cube(PosY), Cube(PosX), Cube(NegY), Bias(NegY), Bias(PosX), Bias(PosZ), Bias(PosY), Bias(NegZ)},
			{Cube(NegX), Bias(NegX), Bias(PosZ), Bias(NegY), Bias(NegZ), Bias(NegX), Cube(PosY), Cube(PosZ), Cube(PosY), Cube(NegX), Bias(PosY), Cube(NegY), Cube(PosX)},
			{Bias(PosX), Bias(NegY), Bias(NegX), Bias(NegZ), Bias(PosY), Bias(PosX), Bias(PosZ), Bias(NegX), Bias(NegY), Bias(NegZ), Bias(PosY), Bias(PosZ)}
		};
	}

	TArray<TArray<FPuzzleMove>> IcecreamSolution()
	{
		using enum EPuzzleDir;
		return {
			{Cube(NegY), Cube(NegZ), Cube(PosX), Cube(PosZ), Cube(PosY), Cube(PosX), Cube(NegY), Cube(NegX)},
			{Cube(NegZ), Bias(PosY), Cube(PosX), Cube(PosZ), Cube(NegY), Cube(NegZ), Cube(PosY), Bias(PosZ), Bias(NegY), Bias(NegZ), Bias(NegX), Bias(PosY), Bias(PosX), Bias(NegY)},
			{Bias(PosX), Bias(NegY), Bias(PosZ), Bias(PosY), Bias(NegX), Bias(PosY), Bias(PosZ), Bias(NegY), Bias(NegZ)},
			{Cube(NegX), Cube(PosZ), Bias(PosY), Bias(NegX), Bias(NegY), Bias(PosZ), Cube(NegY), Cube(NegZ), Cube(PosX), Bias(PosX), Bias(NegZ), Bias(NegX), Bias(PosZ)}
		};
	}

	TArray<TArray<FPuzzleMove>> FountainSolution()
	{
		using enum EPuzzleDir;
		return {
			{Bias(PosY), Bias(PosX), Bias(NegY), Bias(PosZ), Bias(NegY), Bias(NegZ), Bias(PosY), Bias(NegX), Bias(NegY), Bias(PosZ), Bias(PosX)},
			{Cube(PosY), Cube(PosZ), Cube(PosY), Cube(NegZ), Cube(NegY), Cube(NegX), Cube(PosZ), Cube(PosX), Cube(NegZ)},
			{Cube(PosX), Bias(PosZ), Bias(NegY), Cube(PosZ), Cube(NegY), Bias(NegX), Cube(NegX), Cube(PosY), Bias(PosY), Bias(PosX), Bias(PosY), Cube(PosX), Bias(NegX)},
			{Bias(NegY), Bias(PosX), Bias(NegZ), Bias(NegY), Bias(NegX), Bias(PosY), Bias(PosX), Bias(NegY)},
			{Cube(NegZ), Bias(NegZ), Cube(NegX), Cube(NegY), Bias(NegY), Bias(PosZ), Cube(PosZ), Cube(PosY), Cube(NegZ), Cube(NegY), Cube(PosZ)}
		};
	}

	TArray<TArray<FPuzzleMove>> HouseSolution()
	{
		using enum EPuzzleDir;
		return {
			{Cube(NegX), Cube(NegY), Cube(PosZ), Cube(NegX), Cube(PosY), Cube(NegZ), Cube(PosX), Cube(PosZ), Cube(PosY), Cube(PosX), Cube(NegY), Cube(NegX)},
			{Bias(PosY), Bias(PosZ), Bias(NegY), Bias(NegX), Bias(NegZ), Bias(PosX), Bias(NegZ), Bias(NegX), Bias(PosZ)},
			{Cube(NegY), Cube(PosX), Cube(PosZ), Cube(NegY), Bias(NegX), Bias(PosY), Cube(NegZ), Cube(PosY), Bias(PosZ), Bias(PosY), Bias(NegZ), Bias(NegY)},
			{Cube(NegX), Cube(PosZ), Cube(NegX), Bias(NegX), Bias(PosY), Bias(NegX), Cube(NegZ), Cube(NegY), Cube(PosZ), Cube(PosY), Cube(PosX), Cube(NegZ), Bias(NegZ), Bias(NegY), Bias(PosX)}
		};
	}

	TArray<TArray<FPuzzleMove>> CupcakeSolution()
	{
		using enum EPuzzleDir;
		return {
			{Cube(PosX), Cube(PosY), Cube(NegX), Cube(NegY), Cube(PosZ), Cube(NegX), Cube(PosY), Cube(PosX)},
			{Bias(NegX), Bias(NegY), Bias(PosZ), Bias(PosY), Bias(PosX), Bias(NegZ), Bias(NegY), Bias(NegX), Bias(PosY)},
			{Cube(PosZ), Cube(PosX), Cube(NegZ), Bias(PosZ), Bias(NegY), Bias(NegX), Bias(PosY), Bias(NegZ), Bias(NegY), Bias(NegX), Bias(PosZ)},
			{Cube(PosX), Bias(PosX), Bias(NegZ), Bias(PosY), Bias(PosZ), Cube(PosZ), Cube(NegY), Cube(NegZ), Cube(NegX), Bias(PosX), Bias(NegZ), Bias(PosY), Bias(NegX), Bias(NegY)}
		};
	}

	struct FStage
	{
		const TCHAR* Name;
		FPuzzleLevel Level;
		TArray<TArray<FPuzzleMove>> Solution;
	};

	TArray<FStage> AllStages()
	{
		return {{TEXT("Clock"), FPuzzleLevel::MakeDemo(), DemoSolution()}, {TEXT("MusicBox"), FPuzzleLevel::MakeMusicBox(), MusicBoxSolution()},
			{TEXT("Bird"), FPuzzleLevel::MakeClockworkBird(), BirdSolution()}, {TEXT("Train"), FPuzzleLevel::MakeSteamTrain(), TrainSolution()},
			{TEXT("Lighthouse"), FPuzzleLevel::MakeLighthouse(), LighthouseSolution()},
			{TEXT("Globe"), FPuzzleLevel::MakeCelestialGlobe(), GlobeSolution()}, {TEXT("Garden"), FPuzzleLevel::MakeGarden(), GardenSolution()},
			{TEXT("Watermill"), FPuzzleLevel::MakeWatermill(), WatermillSolution()},
			{TEXT("Pond"), FPuzzleLevel::MakePond(), PondSolution()},
			{TEXT("GreatTree"), FPuzzleLevel::MakeGreatTree(), GreatTreeSolution()},
			{TEXT("Island"), FPuzzleLevel::MakeWaterfallIsland(), IslandSolution()},
			{TEXT("Seasons"), FPuzzleLevel::MakeSeasons(), SeasonsSolution()},
			{TEXT("Reef"), FPuzzleLevel::MakeCoralReef(), ReefSolution()}, {TEXT("Pearl"), FPuzzleLevel::MakePearlClam(), PearlSolution()},
			{TEXT("Wreck"), FPuzzleLevel::MakeShipwreck(), WreckSolution()}, {TEXT("Submarine"), FPuzzleLevel::MakeSubmarine(), SubmarineSolution()},
			{TEXT("Temple"), FPuzzleLevel::MakeSeaTemple(), TempleSolution()}, {TEXT("Whale"), FPuzzleLevel::MakeWhale(), WhaleSolution()},
			{TEXT("Rocket"), FPuzzleLevel::MakeRocket(), RocketSolution()},
			{TEXT("Saucer"), FPuzzleLevel::MakeSaucer(), SaucerSolution()},
			{TEXT("Rover"), FPuzzleLevel::MakeRover(), RoverSolution()},
			{TEXT("Robot"), FPuzzleLevel::MakeRobot(), RobotSolution()},
			{TEXT("Station"), FPuzzleLevel::MakeStation(), StationSolution()},
			{TEXT("Wormhole"), FPuzzleLevel::MakeWormhole(), WormholeSolution()},
			{TEXT("Cupcake"), FPuzzleLevel::MakeCupcake(), CupcakeSolution()},
			{TEXT("Gumball"), FPuzzleLevel::MakeGumball(), GumballSolution()},
			{TEXT("Chocolate"), FPuzzleLevel::MakeChocolate(), ChocolateSolution()},
			{TEXT("Icecream"), FPuzzleLevel::MakeIcecream(), IcecreamSolution()},
			{TEXT("Fountain"), FPuzzleLevel::MakeFountain(), FountainSolution()},
			{TEXT("House"), FPuzzleLevel::MakeHouse(), HouseSolution()}};
	}

	void TestNoOverlap(FAutomationTestBase& Test, const FPuzzleSession& Session)
	{
		TSet<FIntVector> Cells(Session.GetLevel().Walls);
		for (int32 Index = 0; Index < Session.GetLevel().Bumps.Num(); ++Index)
		{
			// 해치는 솟을 칸에 부품이 서 있으면 기다린다.
			if (!Session.GetLevel().Bumps[Index].bHatch && Session.GetLevel().IsBumpUp(Index, Session.GetState().CurrentPhase, Session.GetState().Assembled, Session.GetState().Grown, Session.GetState().bHatchesTurned))
			{
				Cells.Add(Session.GetLevel().Bumps[Index].Cell);
			}
		}
		for (int32 Index = 0; Index < Session.GetLevel().Parts.Num(); ++Index)
		{
			if (Session.GetLevel().IsActive(Index, Session.GetState().CurrentPhase))
			{
				bool bOccupied = false;
				Cells.Add(Session.GetState().PartCells[Index], &bOccupied);
				Test.TestFalse(TEXT("Parts never overlap"), bOccupied);
			}
		}
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPuzzleDemoSolutionTest, "InvertedArchitect.Puzzle.DemoSolution", PuzzleTests::Flags)
bool FPuzzleDemoSolutionTest::RunTest(const FString&)
{
	for (const PuzzleTests::FStage& Stage : PuzzleTests::AllStages())
	{
		AddInfo(Stage.Name);
		FPuzzleSession Session(Stage.Level);
		const TArray<TArray<FPuzzleMove>>& Solution = Stage.Solution;
		for (int32 Phase = 0; Phase < Solution.Num(); ++Phase)
		{
			TestEqual(FString::Printf(TEXT("Phase %d minimum moves"), Phase + 1),
				FPuzzleSolver::FindSolution(Session.GetLevel(), Session.GetState()).Get({}).Num(), Solution[Phase].Num());

			// 바닥을 보는 구멍은 큐브를 돌려 봐도 보이지 않는다.
			for (const FPuzzlePart& Part : Session.GetLevel().Parts)
			{
				if (Part.Slot.IsSet() && Part.GetSlotPhase() == Phase)
				{
					TestTrue(TEXT("Hole does not face the floor"), Session.GetLevel().IsCore(Part.Slot.GetValue() + PuzzleDirToVector(Session.GetState().FloorDir)));
				}
			}

			for (const FPuzzleMove& Move : Solution[Phase])
			{
				TestEqual(TEXT("Phase does not end early"), Session.GetState().CurrentPhase, Phase);
				TestTrue(TEXT("Gravity arrow is shown when it is needed"), Move.Kind != EPuzzleMoveKind::RotateBias || Session.GetLevel().NeedsBias(Session.GetState().CurrentPhase, Session.GetState().Assembled));
				TestTrue(TEXT("Move is legal"), Session.TryMove(Move));
			}
			TestEqual(TEXT("Phase completed"), Session.GetState().CurrentPhase, Phase + 1);
		}
		TestTrue(TEXT("Cleared"), Session.IsCleared());
		TestFalse(TEXT("No move after clear"), Session.TryMove(PuzzleTests::Cube(EPuzzleDir::PosY)));
	}
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPuzzleFindSolutionTest, "InvertedArchitect.Puzzle.FindSolution", PuzzleTests::Flags)
bool FPuzzleFindSolutionTest::RunTest(const FString&)
{
	// 아무렇게나 조작한 뒤에도 찾아낸 답대로 하면 끝까지 풀린다.
	for (const PuzzleTests::FStage& Stage : PuzzleTests::AllStages())
	{
		AddInfo(Stage.Name);
		FRandomStream Random(11);
		for (int32 Round = 0; Round < 5; ++Round)
		{
			FPuzzleSession Session(Stage.Level);
			while (!Session.IsCleared())
			{
				const int32 Phase = Session.GetState().CurrentPhase;
				for (int32 Step = 0; Step < 15 && Session.GetState().CurrentPhase == Phase; ++Step)
				{
					Session.TryMove({static_cast<EPuzzleMoveKind>(Random.RandRange(0, 1)), AllPuzzleDirs[Random.RandRange(0, 5)]});
					PuzzleTests::TestNoOverlap(*this, Session);
				}
				if (Session.IsCleared())
				{
					break;
				}
				const TOptional<TArray<FPuzzleMove>> Solution = FPuzzleSolver::FindSolution(Session.GetLevel(), Session.GetState());
				if (!TestTrue(TEXT("Solution exists"), Solution.IsSet()))
				{
					return false;
				}
				const int32 Before = Session.GetState().CurrentPhase;
				for (const FPuzzleMove& Move : Solution.GetValue())
				{
					TestTrue(TEXT("Gravity arrow is shown when it is needed"), Move.Kind != EPuzzleMoveKind::RotateBias || Session.GetLevel().NeedsBias(Session.GetState().CurrentPhase, Session.GetState().Assembled));
					TestTrue(TEXT("Solution move is legal"), Session.TryMove(Move));
				}
				TestTrue(TEXT("Solution finishes the phase"), Session.GetState().CurrentPhase > Before);
			}
		}
	}
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPuzzleUndoResetTest, "InvertedArchitect.Puzzle.UndoAndReset", PuzzleTests::Flags)
bool FPuzzleUndoResetTest::RunTest(const FString&)
{
	for (const PuzzleTests::FStage& Stage : PuzzleTests::AllStages())
	{
		AddInfo(Stage.Name);
		FPuzzleSession Session(Stage.Level);
		TestFalse(TEXT("Nothing to undo at start"), Session.Undo());
		TestFalse(TEXT("Nothing to reset at start"), Session.ResetPhase());

		TArray<FPuzzleState> Expected;
		for (const TArray<FPuzzleMove>& Moves : Stage.Solution)
		{
			const FPuzzleState PhaseStart = Session.GetState();
			for (int32 Index = 0; Index < Moves.Num(); ++Index)
			{
				Expected.Add(Session.GetState());
				Session.TryMove(Moves[Index]);
				if (Index + 1 < Moves.Num())
				{
					const FPuzzleState BeforeReset = Session.GetState();
					TestTrue(TEXT("Reset"), Session.ResetPhase());
					TestTrue(TEXT("Reset returns to phase start"), Session.GetState() == PhaseStart);
					TestTrue(TEXT("Undo reset"), Session.Undo());
					TestTrue(TEXT("Undo restores state before reset"), Session.GetState() == BeforeReset);
				}
			}
		}
		while (!Expected.IsEmpty())
		{
			TestTrue(TEXT("Undo"), Session.Undo());
			TestTrue(TEXT("Undo restores the exact state"), Session.GetState() == Expected.Pop());
		}
		TestFalse(TEXT("History is empty"), Session.Undo());

		const FPuzzleState First = Session.GetState();
		TestTrue(TEXT("Move before restart"), Session.TryMove({EPuzzleMoveKind::RotateCube, EPuzzleDir::PosX}));
		TestTrue(TEXT("Can undo after a move"), Session.CanUndo());
		Session.Restart();
		TestTrue(TEXT("Restart returns to the first state"), Session.GetState() == First);
		TestFalse(TEXT("Restart clears the history"), Session.CanUndo());

		Session.Finish();
		TestTrue(TEXT("Finish clears the cube"), Session.IsCleared());
		TestFalse(TEXT("Nothing to undo after finish"), Session.CanUndo());
		TestFalse(TEXT("Nothing to reset after finish"), Session.CanResetPhase());
		Session.Restart();
		TestTrue(TEXT("Restart after finish returns to the first state"), Session.GetState() == First);
	}
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPuzzleRulesTest, "InvertedArchitect.Puzzle.Rules", PuzzleTests::Flags)
bool FPuzzleRulesTest::RunTest(const FString&)
{
	using namespace PuzzleTests;
	using enum EPuzzleDir;

	{
		const FPuzzleLevel Demo = FPuzzleLevel::MakeDemo();
		FPuzzleState State = FPuzzleSolver::MakeInitialState(Demo);
		const FPuzzleState Before = State;
		TestFalse(TEXT("Same floor is rejected"), FPuzzleSolver::ApplyMove(Demo, State, Cube(NegZ)));
		TestFalse(TEXT("180 degree turn is rejected"), FPuzzleSolver::ApplyMove(Demo, State, Cube(PosZ)));
		TestFalse(TEXT("Bias is locked at first"), FPuzzleSolver::ApplyMove(Demo, State, Bias(PosX)));
		TestTrue(TEXT("Rejected moves change nothing"), State == Before);
	}

	// 슬롯은 도달할 수 없는 벽 안에 두어 Phase가 끝나지 않게 한다.
	const FIntVector Unreachable(4, 4, 4);
	auto MakePart = [&Unreachable](EPuzzleGravity Gravity, FIntVector Start)
	{
		FPuzzlePart Part;
		Part.Gravity = Gravity;
		Part.Start = Start;
		Part.Slot = Unreachable;
		return Part;
	};

	{
		FPuzzleLevel Level;
		Level.Walls = {Unreachable};
		Level.Parts = {MakePart(EPuzzleGravity::Normal, {0, 0, 0}), MakePart(EPuzzleGravity::Biased, {2, 2, 0})};
		FPuzzleState State = FPuzzleSolver::MakeInitialState(Level);
		FPuzzleSolver::ApplyMove(Level, State, Cube(PosX));
		TestEqual(TEXT("Cube turn moves the normal part"), State.PartCells[0], FIntVector(4, 0, 0));
		TestEqual(TEXT("Cube turn keeps the biased part"), State.PartCells[1], FIntVector(2, 2, 0));
		FPuzzleSolver::ApplyMove(Level, State, Bias(PosY));
		TestEqual(TEXT("Bias turn keeps the normal part"), State.PartCells[0], FIntVector(4, 0, 0));
		TestEqual(TEXT("Bias turn moves the biased part"), State.PartCells[1], FIntVector(2, 4, 0));
	}

	{
		// 편향 부품이 일반 부품을 받치다가 빠지면 일반 부품도 떨어진다.
		FPuzzleLevel Level;
		Level.Walls = {Unreachable};
		Level.Parts = {MakePart(EPuzzleGravity::Normal, {0, 0, 3}), MakePart(EPuzzleGravity::Biased, {0, 0, 0})};
		FPuzzleState State = FPuzzleSolver::MakeInitialState(Level);
		TestEqual(TEXT("Normal part rests on the biased part"), State.PartCells[0], FIntVector(0, 0, 1));
		TArray<FPuzzleEvent> Events;
		FPuzzleSolver::ApplyMove(Level, State, Bias(PosX), &Events);
		TestEqual(TEXT("Support left"), State.PartCells[1], FIntVector(4, 0, 0));
		TestEqual(TEXT("Unsupported part fell"), State.PartCells[0], FIntVector(0, 0, 0));
		if (TestEqual(TEXT("Two falls were recorded"), Events.Num(), 2))
		{
			TestEqual(TEXT("Support moved first"), Events[0].PartIndex, 1);
			TestEqual(TEXT("Then the unsupported part"), Events[1].PartIndex, 0);
		}
	}

	{
		// 슬롯을 지나가기만 하면 조립되지 않는다.
		FPuzzleLevel Level;
		FPuzzlePart Part = MakePart(EPuzzleGravity::Normal, {0, 0, 0});
		Part.Slot = FIntVector(2, 0, 0);
		Level.Parts = {Part};
		FPuzzleState State = FPuzzleSolver::MakeInitialState(Level);
		FPuzzleSolver::ApplyMove(Level, State, Cube(PosX));
		TestEqual(TEXT("Part passed the slot"), State.PartCells[0], FIntVector(4, 0, 0));
		TestFalse(TEXT("Passing does not assemble"), State.Assembled[0]);
	}

	{
		// 겉면 방식: 구멍에는 짝이 맞는 부품만 들어가고, 다음 단계의 부품은 길을 막지 않는다.
		FPuzzleLevel Level;
		Level.bSolidCore = true;
		Level.NumPhases = 2;
		Level.Parts = {MakePart(EPuzzleGravity::Normal, {2, 2, 4}), MakePart(EPuzzleGravity::Biased, {0, 0, 4}), MakePart(EPuzzleGravity::Normal, {0, 0, 2})};
		Level.Parts[1].Slot = FIntVector(2, 2, 3);
		Level.Parts[2].Phase = 1;
		FPuzzleState State = FPuzzleSolver::MakeInitialState(Level);
		TestEqual(TEXT("Wrong part stays above the hole"), State.PartCells[0], FIntVector(2, 2, 4));
		TestEqual(TEXT("Future part does not block"), State.PartCells[1], FIntVector(0, 0, 0));

		Level.Parts[0].Slot = FIntVector(2, 2, 3);
		Level.Parts[1].Slot = Unreachable;
		State = FPuzzleSolver::MakeInitialState(Level);
		TestTrue(TEXT("Matching part drops into the hole"), State.Assembled[0]);
	}

	{
		// 받침은 제 단계에만 있다.
		FPuzzleLevel Level;
		Level.bSolidCore = true;
		Level.NumPhases = 2;
		Level.Walls = {Unreachable};
		Level.Parts = {MakePart(EPuzzleGravity::Normal, {2, 2, 4}), MakePart(EPuzzleGravity::Biased, {0, 0, 0}), MakePart(EPuzzleGravity::Normal, {0, 0, 3})};
		Level.Parts[0].Slot = FIntVector(2, 2, 3);
		Level.Parts[1].Slot.Reset();
		Level.Parts[2].Phase = 1;
		const FPuzzleState State = FPuzzleSolver::MakeInitialState(Level);
		TestEqual(TEXT("First phase is done"), State.CurrentPhase, 1);
		TestEqual(TEXT("Old support is gone"), State.PartCells[2], FIntVector(0, 0, 0));
	}

	{
		// 구멍이 늦게 열리는 부품은 그때까지 구멍 위에서 받침 노릇을 한다.
		FPuzzleLevel Level;
		Level.bSolidCore = true;
		Level.NumPhases = 2;
		Level.Parts = {MakePart(EPuzzleGravity::Biased, {2, 2, 4}), MakePart(EPuzzleGravity::Normal, {0, 2, 2})};
		Level.Parts[0].Slot = FIntVector(2, 2, 3);
		Level.Parts[0].SlotPhase = 1;
		Level.Parts[1].Slot = FIntVector(1, 2, 2);
		FPuzzleState State = FPuzzleSolver::MakeInitialState(Level);
		TestEqual(TEXT("Closed hole holds its own part"), State.PartCells[0], FIntVector(2, 2, 4));
		TestEqual(TEXT("Closed hole does not finish the phase"), State.CurrentPhase, 0);
		State.PartCells[1] = FIntVector(0, 2, 2);
		FPuzzleSolver::ApplyMove(Level, State, Cube(PosX));
		TestTrue(TEXT("Hole opened and the waiting part fell in"), State.Assembled[0] && FPuzzleSolver::IsCleared(Level, State));
	}

	{
		// 차단기는 짝이 되는 부품을 끼우는 순간 내려가고, 그 위에 있던 부품이 떨어진다.
		FPuzzleLevel Level;
		Level.bSolidCore = true;
		Level.Parts = {MakePart(EPuzzleGravity::Normal, {0, 2, 2}), MakePart(EPuzzleGravity::Biased, {4, 2, 3})};
		Level.Parts[0].Id = TEXT("Key");
		Level.Parts[0].Slot = FIntVector(1, 2, 2);
		Level.Bumps = {{{0, 2, 1}, 0}, {{4, 2, 2}, 0, TEXT("Key")}};
		FPuzzleState State = FPuzzleSolver::MakeInitialState(Level);
		TestEqual(TEXT("Closed gate holds the part"), State.PartCells[1], FIntVector(4, 2, 3));
		TArray<FPuzzleEvent> Events;
		FPuzzleSolver::ApplyMove(Level, State, Cube(PosX), &Events);
		TestTrue(TEXT("Key part assembled"), State.Assembled[0]);
		TestEqual(TEXT("Open gate lets the part fall"), State.PartCells[1], FIntVector(4, 2, 0));
		if (TestEqual(TEXT("Fall, assembly, fall"), Events.Num(), 3))
		{
			TestEqual(TEXT("The gate opens before the second fall"), Events[1].Type, EPuzzleEventType::PartAssembled);
			TestEqual(TEXT("Then the waiting part falls"), Events[2].PartIndex, 1);
		}
	}

	{
		// 디딤돌은 짝이 되는 부품을 끼운 뒤에만 길을 막고, 그 칸에 이미 있던 부품은 비켜날 수 있다.
		FPuzzleLevel Level;
		Level.bSolidCore = true;
		Level.Parts = {MakePart(EPuzzleGravity::Normal, {0, 2, 2}), MakePart(EPuzzleGravity::Biased, {4, 2, 4})};
		Level.Parts[0].Id = TEXT("Key");
		Level.Parts[0].Slot = FIntVector(1, 2, 2);
		Level.Bumps = {{{0, 2, 1}, 0}, {{4, 2, 0}, 0, NAME_None, TEXT("Key")}};
		FPuzzleState State = FPuzzleSolver::MakeInitialState(Level);
		TestEqual(TEXT("A lowered step does not block"), State.PartCells[1], FIntVector(4, 2, 0));
		FPuzzleSolver::ApplyMove(Level, State, Cube(PosX));
		TestTrue(TEXT("Key part assembled"), State.Assembled[0]);
		TestEqual(TEXT("The step waits for the part on it"), State.PartCells[1], FIntVector(4, 2, 0));
		FPuzzleSolver::ApplyMove(Level, State, Bias(PosY));
		TestEqual(TEXT("The part leaves the step"), State.PartCells[1], FIntVector(4, 4, 0));
		FPuzzleSolver::ApplyMove(Level, State, Bias(PosX));
		FPuzzleSolver::ApplyMove(Level, State, Bias(NegY));
		TestEqual(TEXT("A raised step blocks"), State.PartCells[1], FIntVector(4, 3, 0));
	}

	{
		// 짝이 되는 부품을 끼우면 중력이 바뀌고, 그제야 구멍이 열린다.
		FPuzzleLevel Level;
		Level.bSolidCore = true;
		Level.Parts = {MakePart(EPuzzleGravity::Normal, {0, 2, 2}), MakePart(EPuzzleGravity::Normal, {2, 2, 4})};
		Level.Parts[0].Id = TEXT("Key");
		Level.Parts[0].Slot = FIntVector(1, 2, 2);
		Level.Parts[1].Slot = FIntVector(2, 2, 3);
		Level.Parts[1].TurnedBy = TEXT("Key");
		Level.Bumps = {{{0, 2, 1}, 0}, {{3, 2, 4}, 0}};
		Level.StartBias = PosY;
		FPuzzleState State = FPuzzleSolver::MakeInitialState(Level);
		TestEqual(TEXT("The hole is closed before the turn"), State.PartCells[1], FIntVector(2, 2, 4));
		TestTrue(TEXT("The arrow is shown before the turn"), Level.NeedsBias(0, State.Assembled));
		FPuzzleSolver::ApplyMove(Level, State, Cube(PosX));
		TestTrue(TEXT("Key part assembled"), State.Assembled[0]);
		TestEqual(TEXT("The turned part follows the bias"), State.PartCells[1], FIntVector(2, 4, 4));
		FPuzzleSolver::ApplyMove(Level, State, Cube(NegY));
		TestEqual(TEXT("The turned part ignores the floor"), State.PartCells[1], FIntVector(2, 4, 4));
	}

	{
		// 물은 바닥 쪽으로 떨어지다가 막히면 샘의 방향으로 꺾이고, 옆으로 흐르는 물은 일반 부품만 떠민다.
		FPuzzleLevel Level;
		Level.bSolidCore = true;
		Level.Walls = {Unreachable};
		Level.Springs = {{{1, 0, 3}, PosX, 0}};
		Level.Parts = {MakePart(EPuzzleGravity::Normal, {2, 0, 4}), MakePart(EPuzzleGravity::Biased, {0, 4, 0})};
		TArray<FPuzzleEvent> Events;
		FPuzzleState State = FPuzzleSolver::MakeInitialState(Level, &Events);
		const TArray<FIntVector> Corner = {{1, 0, 3}, {1, 0, 2}, {1, 0, 1}, {1, 0, 0}, {2, 0, 0}, {3, 0, 0}, {4, 0, 0}};
		TestTrue(TEXT("Water falls and then turns"), FPuzzleSolver::FindWater(Level, State) == Corner);
		TestEqual(TEXT("Flowing water sweeps the normal part"), State.PartCells[0], FIntVector(4, 0, 0));
		if (TestEqual(TEXT("Fall, sweep"), Events.Num(), 2))
		{
			TestEqual(TEXT("The part falls first"), Events[0].Type, EPuzzleEventType::PartFell);
			TestEqual(TEXT("Then the water moves it"), Events[1].Type, EPuzzleEventType::PartSwept);
		}

		// 편향 부품은 물을 건너가고, 멈춘 자리에서 둑이 된다.
		FPuzzleSolver::ApplyMove(Level, State, Bias(NegY));
		TestEqual(TEXT("Water does not move the biased part"), State.PartCells[1], FIntVector(0, 0, 0));
		State.PartCells[1] = FIntVector(1, 0, 1);
		const TArray<FIntVector> Dammed = {{1, 0, 3}, {1, 0, 2}, {2, 0, 2}, {2, 0, 1}, {2, 0, 0}, {3, 0, 0}, {4, 0, 0}};
		TestTrue(TEXT("A biased part turns the water"), FPuzzleSolver::FindWater(Level, State) == Dammed);
		State.PartCells[1] = FIntVector(1, 0, 3);
		TestTrue(TEXT("A biased part on the spring stops it"), FPuzzleSolver::FindWater(Level, State).IsEmpty());

		// 샘의 방향과 바닥이 나란하면 꺾이지 않는다.
		State.PartCells[1] = FIntVector(0, 4, 0);
		FPuzzleSolver::ApplyMove(Level, State, Cube(NegX));
		TestEqual(TEXT("Water never climbs"), FPuzzleSolver::FindWater(Level, State).Last(), FIntVector(0, 0, 3));
	}

	{
		// 물에 떠밀리다가 제 구멍 위에 오면 떨어져 들어간다.
		FPuzzleLevel Level;
		Level.bSolidCore = true;
		Level.Springs = {{{1, 2, 4}, PosX, 0}};
		Level.Bumps = {{{0, 2, 4}, 0}};
		Level.Parts = {MakePart(EPuzzleGravity::Normal, {1, 2, 4})};
		Level.Parts[0].Slot = FIntVector(2, 2, 3);
		TestTrue(TEXT("Water carries the part into its hole"), FPuzzleSolver::IsCleared(Level, FPuzzleSolver::MakeInitialState(Level)));
	}

	{
		// 수문은 짝이 되는 부품을 끼워야 열리고, 씨앗은 물이 닿으면 자라서 물길과 부품을 막는다.
		FPuzzleLevel Level;
		Level.bSolidCore = true;
		Level.Walls = {Unreachable};
		Level.Springs = {{{1, 0, 3}, PosX, 0, TEXT("Key")}};
		Level.Bumps = {{.Cell = {3, 0, 0}, .bSeed = true}};
		Level.Parts = {MakePart(EPuzzleGravity::Biased, {2, 2, 4}), MakePart(EPuzzleGravity::Normal, {1, 0, 0})};
		Level.Parts[0].Id = TEXT("Key");
		Level.Parts[0].Slot = FIntVector(2, 2, 3);
		Level.StartBias = PosX;
		TArray<FPuzzleEvent> Events;
		FPuzzleState State = FPuzzleSolver::MakeInitialState(Level);
		TestTrue(TEXT("The sluice is shut"), FPuzzleSolver::FindWater(Level, State).IsEmpty());
		TestEqual(TEXT("Nothing moves without water"), State.PartCells[1], FIntVector(1, 0, 0));
		State.PartCells[0] = FIntVector(2, 2, 4);
		FPuzzleSolver::ApplyMove(Level, State, Bias(NegZ), &Events);
		TestTrue(TEXT("The key opens the sluice"), State.Assembled[0]);
		TestEqual(TEXT("The water sweeps the part over the seed"), State.PartCells[1], FIntVector(4, 0, 0));
		TestTrue(TEXT("Then the seed grows"), State.Grown[0] && Events.Last().Type == EPuzzleEventType::SeedGrown);
		TestEqual(TEXT("The grown seed stops the water"), FPuzzleSolver::FindWater(Level, State).Last(), FIntVector(2, 0, 0));
		FPuzzleSolver::ApplyMove(Level, State, Cube(PosY));
		TestTrue(TEXT("It stays grown when the water leaves"), State.Grown[0]);
	}

	{
		// 노란 부품은 방울에 싸여 멈췄다가 다음 조작부터 떠오른다. 파란 부품은 그냥 지나가고, 떠오르는 부품을 막는다.
		FPuzzleLevel Level;
		Level.bSolidCore = true;
		Level.Vents = {{{2, 0, 0}, 0}};
		Level.Parts = {MakePart(EPuzzleGravity::Normal, {0, 0, 0}), MakePart(EPuzzleGravity::Biased, {4, 4, 0})};
		Level.Walls = {Unreachable};
		Level.StartBias = NegY;
		TArray<FPuzzleEvent> Events;
		FPuzzleState State = FPuzzleSolver::MakeInitialState(Level);
		TestFalse(TEXT("Nothing is wrapped at first"), State.Wrapped[0]);
		TestEqual(TEXT("The biased part falls aside"), State.PartCells[1], FIntVector(4, 0, 0));
		FPuzzleSolver::ApplyMove(Level, State, Cube(PosX), &Events);
		TestEqual(TEXT("The bubble holds the part"), State.PartCells[0], FIntVector(2, 0, 0));
		TestTrue(TEXT("The part is wrapped"), State.Wrapped[0] && Events.ContainsByPredicate([](const FPuzzleEvent& Event) { return Event.Type == EPuzzleEventType::PartWrapped && Event.PartIndex == 0; }));
		FPuzzleSolver::ApplyMove(Level, State, Bias(NegX));
		TestEqual(TEXT("It floats up on the next move"), State.PartCells[0], FIntVector(0, 0, 0));
		TestEqual(TEXT("The bubble does not touch the biased part"), State.PartCells[1], FIntVector(1, 0, 0));
		TestFalse(TEXT("The biased part is never wrapped"), State.Wrapped[1]);
		FPuzzleSolver::ApplyMove(Level, State, Cube(NegZ));
		TestEqual(TEXT("Up follows the cube"), State.PartCells[0], FIntVector(0, 0, 4));
		TestTrue(TEXT("The bubble stays on"), State.Wrapped[0]);
	}

	{
		// 떠오르는 부품은 바닥을 보는 구멍에 들어가고, 끼우면 방울이 터진다.
		FPuzzleLevel Level;
		Level.bSolidCore = true;
		Level.StartFloor = NegX;
		Level.Vents = {{{2, 2, 4}, 0}};
		Level.Parts = {MakePart(EPuzzleGravity::Normal, {0, 2, 4})};
		Level.Parts[0].Slot = FIntVector(2, 2, 3);
		FPuzzleState State = FPuzzleSolver::MakeInitialState(Level);
		State.PartCells[0] = FIntVector(4, 2, 4);
		FPuzzleSolver::ApplyMove(Level, State, Bias(PosY));
		TestTrue(TEXT("Wrapped on the way down"), State.Wrapped[0] && State.PartCells[0] == FIntVector(2, 2, 4));
		FPuzzleSolver::ApplyMove(Level, State, Cube(PosZ));
		TestTrue(TEXT("It rises into the hole and the bubble bursts"), FPuzzleSolver::IsCleared(Level, State) && !State.Wrapped[0]);
	}

	{
		// 통로로 떨어진 부품은 반대편으로 나오고, 옆에서는 들어가지 못한다.
		FPuzzleLevel Level;
		Level.bSolidCore = true;
		Level.Walls = {Unreachable};
		Level.Tunnels = {{PosZ, 0}};
		Level.Parts = {MakePart(EPuzzleGravity::Normal, {2, 2, 4}), MakePart(EPuzzleGravity::Biased, {0, 2, 2})};
		Level.StartBias = PosX;
		FPuzzleState State = FPuzzleSolver::MakeInitialState(Level);
		TestEqual(TEXT("Part falls through the tunnel"), State.PartCells[0], FIntVector(2, 2, 0));
		TestEqual(TEXT("Tunnel has walls"), State.PartCells[1], FIntVector(0, 2, 2));
		// 가운데에 멈춘 부품은 옆으로 나가지 못한다.
		State.PartCells[0] = FIntVector(2, 2, 2);
		FPuzzleSolver::ApplyMove(Level, State, Cube(PosX));
		TestEqual(TEXT("Part inside leaves only along the axis"), State.PartCells[0], FIntVector(2, 2, 2));
	}

	{
		// 통로에 닿은 옆 구멍의 부품은 제 구멍에 멈춘다.
		FPuzzleLevel Level;
		Level.bSolidCore = true;
		Level.Tunnels = {{PosZ, 0}};
		Level.Parts = {MakePart(EPuzzleGravity::Normal, {0, 2, 2})};
		Level.Parts[0].Slot = FIntVector(1, 2, 2);
		Level.StartFloor = PosX;
		const FPuzzleState State = FPuzzleSolver::MakeInitialState(Level);
		TestTrue(TEXT("Side hole does not open into the tunnel"), State.Assembled[0] && State.PartCells[0] == FIntVector(1, 2, 2));
	}

	{
		// 입구가 막힌 구멍은 안쪽에서 끼운다. 끼우면 통로가 막혀서, 반대편 구멍의 부품은 지나치지 않고 멈춘다.
		FPuzzleLevel Level;
		Level.bSolidCore = true;
		Level.Tunnels = {{PosZ, 0}};
		Level.Bumps = {{{2, 2, 4}, 0}};
		Level.Parts = {MakePart(EPuzzleGravity::Biased, {2, 2, 0}), MakePart(EPuzzleGravity::Normal, {1, 2, 0})};
		Level.Parts[0].Slot = FIntVector(2, 2, 3);
		Level.Parts[1].Slot = FIntVector(2, 2, 1);
		Level.StartBias = PosZ;
		FPuzzleState State = FPuzzleSolver::MakeInitialState(Level);
		TestTrue(TEXT("Part is fitted from inside"), State.Assembled[0]);
		TestFalse(TEXT("Fitted part closes the tunnel"), Level.IsTunnelOpen(0, State.PartCells, State.Assembled));
		State.PartCells[1] = FIntVector(2, 2, 0);
		State.FloorDir = PosX;
		FPuzzleSolver::ApplyMove(Level, State, Cube(PosZ));
		TestTrue(TEXT("Closed tunnel stops the other part in its hole"), State.PartCells[1] == FIntVector(2, 2, 1) && FPuzzleSolver::IsCleared(Level, State));
	}

	{
		// 뚜껑이 덮인 통로에서 기다리던 부품은, 뚜껑을 여는 부품을 끼우는 순간 밖으로 떨어진다.
		FPuzzleLevel Level;
		Level.bSolidCore = true;
		Level.Tunnels = {{PosZ, 0}};
		Level.Bumps = {{{2, 2, 0}, 0, TEXT("Key")}};
		Level.Parts = {MakePart(EPuzzleGravity::Normal, {2, 2, 4}), MakePart(EPuzzleGravity::Biased, {4, 2, 2})};
		Level.Parts[1].Id = TEXT("Key");
		Level.Parts[1].Slot = FIntVector(3, 2, 2);
		Level.StartBias = PosX;
		FPuzzleState State = FPuzzleSolver::MakeInitialState(Level);
		TestEqual(TEXT("Lid holds the part inside"), State.PartCells[0], FIntVector(2, 2, 1));
		State.BiasDir = PosY;
		State.PartCells[1] = FIntVector(4, 2, 2);
		FPuzzleSolver::ApplyMove(Level, State, Bias(NegX));
		TestTrue(TEXT("Open lid lets the part out"), State.Assembled[1] && State.PartCells[0] == FIntVector(2, 2, 0));
	}

	{
		// 웜홀에 들어간 부품은 짝에서 나와 같은 방향으로 계속 떨어지고, 한 조작에 한 번만 지난다.
		FPuzzleLevel Level;
		Level.bSolidCore = true;
		Level.Walls = {Unreachable};
		Level.Wormholes = {{{0, 1, 2}, {4, 3, 3}, 0}};
		Level.Parts = {MakePart(EPuzzleGravity::Normal, {0, 1, 4}), MakePart(EPuzzleGravity::Biased, {0, 4, 4})};
		Level.StartBias = PosY;
		TArray<FPuzzleEvent> Events;
		FPuzzleState State = FPuzzleSolver::MakeInitialState(Level, &Events);
		TestEqual(TEXT("The part comes out of the other hole"), State.PartCells[0], FIntVector(4, 3, 0));
		TestTrue(TEXT("Fall, warp, fall"), Events.Num() == 3 && Events[1].Type == EPuzzleEventType::PartWarped && Events[1].To == FIntVector(4, 3, 3) && Events[2].From == FIntVector(4, 3, 3));

		// 위아래로 놓인 웜홀에서도 끝없이 떨어지지 않는다.
		Level.Wormholes = {{{0, 1, 1}, {0, 1, 3}, 0}};
		State = FPuzzleSolver::MakeInitialState(Level);
		TestEqual(TEXT("A part warps only once a move"), State.PartCells[0], FIntVector(0, 1, 0));

		// 짝에 부품이 있으면 그냥 지나간다.
		Level.Wormholes = {{{0, 1, 2}, {0, 4, 4}, 0}};
		State = FPuzzleSolver::MakeInitialState(Level);
		TestEqual(TEXT("A covered exit lets the part pass by"), State.PartCells[0], FIntVector(0, 1, 0));
	}

	{
		// 웜홀이 열린 단계는 웜홀이 없으면 풀 수 없다. 웜홀은 면 위의 칸에만 있고, 다른 것과 겹치지 않는다.
		for (const FStage& Stage : AllStages())
		{
			FPuzzleSession Session(Stage.Level);
			for (const TArray<FPuzzleMove>& Moves : Stage.Solution)
			{
				const int32 Phase = Session.GetState().CurrentPhase;
				if (Session.GetLevel().Wormholes.ContainsByPredicate([Phase](const FPuzzleWormhole& Each) { return Each.Phase == Phase; }))
				{
					FPuzzleLevel Level = Stage.Level;
					Level.Wormholes.Reset();
					TestFalse(FString::Printf(TEXT("%s phase %d needs its wormhole"), Stage.Name, Phase + 1), FPuzzleSolver::FindSolution(Level, Session.GetState()).IsSet());
				}
				for (const FPuzzleMove& Move : Moves)
				{
					Session.TryMove(Move);
				}
			}
			for (const FPuzzleWormhole& Wormhole : Stage.Level.Wormholes)
			{
				for (const FIntVector& Cell : {Wormhole.A, Wormhole.B})
				{
					int32 NumTouching = 0;
					for (const EPuzzleDir Dir : AllPuzzleDirs)
					{
						NumTouching += Stage.Level.IsCore(Cell + PuzzleDirToVector(Dir)) ? 1 : 0;
					}
					TestEqual(TEXT("The wormhole sits on a face"), NumTouching, 1);
					TestFalse(TEXT("No bump on a wormhole"), Stage.Level.Bumps.ContainsByPredicate([&](const FPuzzleBump& Bump) { return Bump.Phase == Wormhole.Phase && Bump.Cell == Cell; }));
				}
			}
		}
	}

	{
		// 캐러멜에 닿은 부품은 그 자리에 붙어 멈췄다가, 다음 조작부터 다시 떨어진다.
		FPuzzleLevel Level;
		Level.bSolidCore = true;
		Level.Walls = {Unreachable};
		Level.Caramels = {{{0, 1, 2}, 0}};
		Level.Parts = {MakePart(EPuzzleGravity::Normal, {0, 1, 4}), MakePart(EPuzzleGravity::Biased, {4, 4, 0})};
		Level.StartBias = PosY;
		TArray<FPuzzleEvent> Events;
		FPuzzleState State = FPuzzleSolver::MakeInitialState(Level, &Events);
		TestEqual(TEXT("The part sticks to the caramel"), State.PartCells[0], FIntVector(0, 1, 2));
		TestEqual(TEXT("It sticks in one fall"), Events.Num(), 1);
		FPuzzleSolver::ApplyMove(Level, State, Bias(NegX));
		TestEqual(TEXT("It falls again at the next move"), State.PartCells[0], FIntVector(0, 1, 0));

		// 파란 부품도 붙잡는다.
		Level.Parts[1].Start = FIntVector(0, 4, 2);
		State = FPuzzleSolver::MakeInitialState(Level);
		State.PartCells = {FIntVector(4, 0, 0), FIntVector(0, 4, 2)};
		FPuzzleSolver::ApplyMove(Level, State, Bias(NegX));
		FPuzzleSolver::ApplyMove(Level, State, Bias(NegY));
		TestEqual(TEXT("The blue part sticks too"), State.PartCells[1], FIntVector(0, 1, 2));
	}

	{
		// 젤리에 닿은 부품은 정해진 쪽으로 튕겨 끝까지 미끄러진 뒤 다시 떨어진다. 한 조작에 한 번만 튕긴다.
		FPuzzleLevel Level;
		Level.bSolidCore = true;
		Level.Walls = {Unreachable};
		Level.Jellies = {{{0, 1, 2}, PosY, 0}};
		Level.Parts = {MakePart(EPuzzleGravity::Normal, {0, 1, 4}), MakePart(EPuzzleGravity::Biased, {4, 4, 0})};
		Level.StartBias = PosX;
		TArray<FPuzzleEvent> Events;
		FPuzzleState State = FPuzzleSolver::MakeInitialState(Level, &Events);
		TestEqual(TEXT("The part bounces to the edge and falls"), State.PartCells[0], FIntVector(0, 4, 0));
		if (TestEqual(TEXT("It falls, bounces and falls"), Events.Num(), 3))
		{
			TestTrue(TEXT("It falls onto the jelly"), Events[0].Type == EPuzzleEventType::PartFell && Events[0].To == FIntVector(0, 1, 2));
			TestTrue(TEXT("It bounces along the face"), Events[1].Type == EPuzzleEventType::PartBounced && Events[1].To == FIntVector(0, 4, 2));
			TestTrue(TEXT("It falls again"), Events[2].Type == EPuzzleEventType::PartFell && Events[2].To == FIntVector(0, 4, 0));
		}

		// 튕길 쪽이 막혀 있으면 그대로 지나간다.
		Level.Bumps = {{{0, 2, 2}, 0}};
		State = FPuzzleSolver::MakeInitialState(Level);
		TestEqual(TEXT("A blocked jelly lets the part pass"), State.PartCells[0], FIntVector(0, 1, 0));

		// 미끄러지다 캐러멜에 닿으면 거기에 붙는다.
		Level.Bumps.Reset();
		Level.Caramels = {{{0, 3, 2}, 0}};
		State = FPuzzleSolver::MakeInitialState(Level);
		TestEqual(TEXT("Caramel catches the bouncing part"), State.PartCells[0], FIntVector(0, 3, 2));
	}

	{
		// 젤리가 있는 단계는 젤리가 없으면 풀 수 없다. 젤리는 면 위의 칸에 하나씩만 있고, 다른 것과 겹치지 않으며, 면을 따라 튕긴다.
		for (const FStage& Stage : AllStages())
		{
			FPuzzleSession Session(Stage.Level);
			for (const TArray<FPuzzleMove>& Moves : Stage.Solution)
			{
				const int32 Phase = Session.GetState().CurrentPhase;
				if (Stage.Level.Jellies.ContainsByPredicate([Phase](const FPuzzleJelly& Each) { return Each.Phase == Phase; }))
				{
					FPuzzleLevel Level = Stage.Level;
					Level.Jellies.Reset();
					TestFalse(FString::Printf(TEXT("%s phase %d needs its jelly"), Stage.Name, Phase + 1), FPuzzleSolver::FindSolution(Level, Session.GetState()).IsSet());
				}
				for (const FPuzzleMove& Move : Moves)
				{
					Session.TryMove(Move);
				}
			}
			for (const FPuzzleJelly& Jelly : Stage.Level.Jellies)
			{
				int32 NumTouching = 0;
				for (const EPuzzleDir Dir : AllPuzzleDirs)
				{
					NumTouching += Stage.Level.IsCore(Jelly.Cell + PuzzleDirToVector(Dir)) ? 1 : 0;
				}
				TestEqual(TEXT("The jelly sits on a face"), NumTouching, 1);
				TestFalse(TEXT("It kicks along the face"), Stage.Level.IsCore(Jelly.Cell + PuzzleDirToVector(Jelly.Kick)) || Stage.Level.IsCore(Jelly.Cell - PuzzleDirToVector(Jelly.Kick)));
				TestFalse(TEXT("No bump or caramel on jelly"), Stage.Level.HasCaramel(Jelly.Cell, Jelly.Phase) || Stage.Level.Bumps.ContainsByPredicate([&](const FPuzzleBump& Bump) { return Bump.Phase == Jelly.Phase && Bump.Cell == Jelly.Cell; }));
			}
		}
	}

	{
		// 캐러멜이 있는 단계는 캐러멜이 없으면 풀 수 없다. 캐러멜은 면 위의 칸에만 있고, 다른 것과 겹치지 않는다.
		for (const FStage& Stage : AllStages())
		{
			FPuzzleSession Session(Stage.Level);
			for (const TArray<FPuzzleMove>& Moves : Stage.Solution)
			{
				const int32 Phase = Session.GetState().CurrentPhase;
				if (Stage.Level.Caramels.ContainsByPredicate([Phase](const FPuzzleCaramel& Each) { return Each.Phase == Phase; }))
				{
					FPuzzleLevel Level = Stage.Level;
					Level.Caramels.Reset();
					TestFalse(FString::Printf(TEXT("%s phase %d needs its caramel"), Stage.Name, Phase + 1), FPuzzleSolver::FindSolution(Level, Session.GetState()).IsSet());
				}
				for (const FPuzzleMove& Move : Moves)
				{
					Session.TryMove(Move);
				}
			}
			for (const FPuzzleCaramel& Caramel : Stage.Level.Caramels)
			{
				int32 NumTouching = 0;
				for (const EPuzzleDir Dir : AllPuzzleDirs)
				{
					NumTouching += Stage.Level.IsCore(Caramel.Cell + PuzzleDirToVector(Dir)) ? 1 : 0;
				}
				TestEqual(TEXT("The caramel sits on a face"), NumTouching, 1);
				TestFalse(TEXT("No bump on caramel"), Stage.Level.Bumps.ContainsByPredicate([&](const FPuzzleBump& Bump) { return Bump.Phase == Caramel.Phase && Bump.Cell == Caramel.Cell; }));
			}
		}
	}

	{
		// 통로가 뚫린 단계는 통로가 없으면 풀 수 없다.
		for (const FStage& Stage : AllStages())
		{
			if (Stage.Level.Tunnels.IsEmpty())
			{
				continue;
			}
			AddInfo(Stage.Name);
			FPuzzleSession Session(Stage.Level);
			for (const TArray<FPuzzleMove>& Moves : Stage.Solution)
			{
				for (int32 Index = 0; Index < Stage.Level.Parts.Num(); ++Index)
				{
					// 기다리는 색의 부품은 짝을 끼우기 전에는 정말로 끼울 수 없다.
					if (Stage.Level.Parts[Index].GetSlotPhase() == Session.GetState().CurrentPhase && !Stage.Level.Parts[Index].WaitsFor.IsNone())
					{
						FPuzzleLevel Shut = Stage.Level;
						Shut.Parts.FindByPredicate([&](const FPuzzlePart& Part) { return Part.Id == Stage.Level.Parts[Index].WaitsFor; })->Slot.Reset();
						TestFalse(TEXT("Waiting part cannot be fitted yet"), FPuzzleSolver::FindSolution(Shut, Session.GetState()).IsSet());
					}
				}
				if (Session.GetLevel().FindTunnel(Session.GetState().CurrentPhase))
				{
					FPuzzleLevel Solid = Session.GetLevel();
					Solid.Tunnels.Reset();
					TestFalse(TEXT("Phase needs the tunnel"), FPuzzleSolver::FindSolution(Solid, Session.GetState()).IsSet());
				}
				for (const FPuzzleMove& Move : Moves)
				{
					Session.TryMove(Move);
				}
			}
			TestTrue(TEXT("Cleared"), Session.IsCleared());
		}
	}

	{
		// 바다 큐브들은 단계마다 공기방울이 없으면 풀 수 없거나 더 오래 걸린다.
		for (const FStage& Stage : AllStages())
		{
			if (Stage.Level.Vents.IsEmpty())
			{
				continue;
			}
			AddInfo(Stage.Name);
			FPuzzleSession Session(Stage.Level);
			for (const TArray<FPuzzleMove>& Moves : Stage.Solution)
			{
				if (!Session.GetLevel().Vents.ContainsByPredicate([&Session](const FPuzzleVent& Vent) { return Vent.Phase == Session.GetState().CurrentPhase; }))
				{
					for (const FPuzzleMove& Move : Moves)
					{
						Session.TryMove(Move);
					}
					continue;	// 해치만 나오는 단계
				}
				FPuzzleLevel Still = Session.GetLevel();
				Still.Vents.Reset();
				const TOptional<TArray<FPuzzleMove>> Solution = FPuzzleSolver::FindSolution(Still, Session.GetState());
				TestTrue(TEXT("Every phase uses the bubble"), !Solution || Solution->Num() > Moves.Num());
				for (const FPuzzleMove& Move : Moves)
				{
					Session.TryMove(Move);
				}
			}
			TestTrue(TEXT("Cleared"), Session.IsCleared());
		}
	}

	{
		// 진주조개의 첫 단계는 파란 블록이 천장이 되어 주지 않으면 풀 수 없다.
		FPuzzleLevel Level = FPuzzleLevel::MakePearlClam();
		Level.Parts.RemoveAt(Level.Parts.IndexOfByPredicate([](const FPuzzlePart& Part) { return Part.Phase == 0 && Part.Gravity == EPuzzleGravity::Biased; }));
		TestFalse(TEXT("The blue block is the ceiling"), FPuzzleSolver::FindSolution(Level, FPuzzleSolver::MakeInitialState(Level)).IsSet());
	}

	{
		// 떠오르다 성게에 닿으면 방울이 터져 그 자리에서 다시 떨어진다. 떨어지다 닿은 성게는 돌기와 같다.
		FPuzzleLevel Level;
		Level.bSolidCore = true;
		Level.Walls = {Unreachable};
		Level.Vents = {{{2, 0, 0}, 0}};
		Level.Bumps = {{.Cell = {2, 0, 3}, .bUrchin = true}};
		Level.Parts = {MakePart(EPuzzleGravity::Normal, {0, 0, 0})};
		FPuzzleState State = FPuzzleSolver::MakeInitialState(Level);
		FPuzzleSolver::ApplyMove(Level, State, Cube(PosX));
		TestTrue(TEXT("Wrapped below the urchin"), State.Wrapped[0]);
		TArray<FPuzzleEvent> Events;
		FPuzzleSolver::ApplyMove(Level, State, Cube(NegZ), &Events);
		if (TestTrue(TEXT("Float, pop, fall"), Events.Num() >= 3))
		{
			TestTrue(TEXT("It floats to the urchin"), Events[0].Type == EPuzzleEventType::PartFloated && Events[0].To == FIntVector(2, 0, 2));
			TestTrue(TEXT("The urchin pops the bubble"), Events[1].Type == EPuzzleEventType::PartPopped && Events[1].To == FIntVector(2, 0, 3));
			TestTrue(TEXT("Then it falls"), Events[2].Type == EPuzzleEventType::PartFell && Events[2].To == FIntVector(2, 0, 0));
		}
	}

	{
		// 해치는 한 수마다 솟았다 들어간다. 솟을 칸에 부품이 있으면 가두지 않고 비켜나기를 기다린다.
		FPuzzleLevel Level;
		Level.bSolidCore = true;
		Level.Walls = {Unreachable};
		Level.Bumps = {{.Cell = {2, 0, 0}, .bHatch = true}};
		Level.Parts = {MakePart(EPuzzleGravity::Normal, {0, 0, 0})};
		FPuzzleState State = FPuzzleSolver::MakeInitialState(Level);
		TestFalse(TEXT("No blue part, no bias move"), FPuzzleSolver::CanApplyMove(Level, State, Bias(PosX)));
		FPuzzleSolver::ApplyMove(Level, State, Cube(PosX));
		TestEqual(TEXT("The hatch opens with the move"), State.PartCells[0], FIntVector(4, 0, 0));
		FPuzzleSolver::ApplyMove(Level, State, Cube(NegZ));
		FPuzzleSolver::ApplyMove(Level, State, Cube(NegY));
		FPuzzleSolver::ApplyMove(Level, State, Cube(NegX));
		TestEqual(TEXT("It is shut on every other move"), State.PartCells[0], FIntVector(3, 0, 0));
		State.PartCells[0] = FIntVector(2, 0, 0);
		FPuzzleSolver::ApplyMove(Level, State, Cube(NegY));
		FPuzzleSolver::ApplyMove(Level, State, Cube(PosX));
		TestEqual(TEXT("A part is never trapped"), State.PartCells[0], FIntVector(4, 0, 0));
	}

	{
		// 성게와 해치는 나오는 단계마다 꼭 필요하다. 성게를 돌기로, 해치를 돌기나 빈칸으로 바꾸면 풀 수 없거나 더 오래 걸린다.
		for (const FStage& Stage : AllStages())
		{
			FPuzzleSession Session(Stage.Level);
			for (const TArray<FPuzzleMove>& Moves : Stage.Solution)
			{
				for (int32 Index = 0; Index < Stage.Level.Bumps.Num(); ++Index)
				{
					const FPuzzleBump& Bump = Stage.Level.Bumps[Index];
					if (Bump.Phase != Session.GetState().CurrentPhase || (!Bump.bUrchin && !Bump.bHatch))
					{
						continue;
					}
					AddInfo(Stage.Name);
					const auto TestNeeded = [&](const FPuzzleLevel& Changed)
					{
						const TOptional<TArray<FPuzzleMove>> Solution = FPuzzleSolver::FindSolution(Changed, Session.GetState());
						TestTrue(TEXT("The urchin or hatch is needed"), !Solution || Solution->Num() > Moves.Num());
					};
					FPuzzleLevel Plain = Stage.Level;
					Plain.Bumps[Index] = {Bump.Cell, Bump.Phase};
					TestNeeded(Plain);
					if (Bump.bHatch)
					{
						Plain.Bumps.RemoveAt(Index);
						TestNeeded(Plain);
					}
				}
				for (const FPuzzleMove& Move : Moves)
				{
					Session.TryMove(Move);
				}
			}
		}
	}

	{
		// 자연 큐브들은 단계마다 물이 없으면 풀 수 없거나 더 오래 걸린다.
		for (const FStage& Stage : AllStages())
		{
			if (Stage.Level.Springs.IsEmpty())
			{
				continue;
			}
			AddInfo(Stage.Name);
			FPuzzleSession Session(Stage.Level);
			for (const TArray<FPuzzleMove>& Moves : Stage.Solution)
			{
				FPuzzleLevel Dry = Session.GetLevel();
				Dry.Springs.Reset();
				const TOptional<TArray<FPuzzleMove>> Solution = FPuzzleSolver::FindSolution(Dry, Session.GetState());
				TestTrue(TEXT("Every phase uses the water"), !Solution || Solution->Num() > Moves.Num());
				for (const FPuzzleMove& Move : Moves)
				{
					Session.TryMove(Move);
				}
			}
			TestTrue(TEXT("Cleared"), Session.IsCleared());
		}
	}

	{
		// 축마다 크기가 다른 큐브에서도 끝까지 떨어지고 몸통은 한 칸 안쪽이다.
		FPuzzleLevel Level;
		Level.GridSize = FIntVector(5, 5, 7);
		Level.bSolidCore = true;
		Level.Parts = {MakePart(EPuzzleGravity::Normal, {0, 0, 0}), MakePart(EPuzzleGravity::Biased, {2, 2, 6})};
		FPuzzleState State = FPuzzleSolver::MakeInitialState(Level);
		TestEqual(TEXT("The tall core holds the part"), State.PartCells[1], FIntVector(2, 2, 6));
		FPuzzleSolver::ApplyMove(Level, State, Cube(PosX));
		FPuzzleSolver::ApplyMove(Level, State, Cube(PosZ));
		TestEqual(TEXT("The part falls along the long side"), State.PartCells[0], FIntVector(4, 0, 6));
	}
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPuzzleOrientationTest, "InvertedArchitect.Puzzle.Orientation", PuzzleTests::Flags)
bool FPuzzleOrientationTest::RunTest(const FString&)
{
	using enum EPuzzleTurn;

	// 카메라가 +X를 볼 때 앞으로 굴리면 큐브의 +X 면이 바닥이 된다.
	const FQuat Forward = FPuzzleOrientation::MakeTurn(RollForward, 10);
	TestEqual(TEXT("Roll forward"), FPuzzleOrientation::ToLocalDir(Forward, FVector::DownVector), EPuzzleDir::PosX);
	const FQuat Right = FPuzzleOrientation::MakeTurn(RollRight, 10);
	TestEqual(TEXT("Roll right"), FPuzzleOrientation::ToLocalDir(Right, FVector::DownVector), EPuzzleDir::PosY);

	FRandomStream Random(7);
	FQuat Rotation = FQuat::Identity;
	for (int32 Step = 0; Step < 200; ++Step)
	{
		const double Yaw = Random.FRandRange(-180.f, 180.f);
		const EPuzzleDir Floor = FPuzzleOrientation::ToLocalDir(Rotation, FVector::DownVector);
		for (const EPuzzleTurn Turn : {TurnLeft, TurnRight})
		{
			TestEqual(TEXT("Turning keeps the floor"), FPuzzleOrientation::ToLocalDir(FPuzzleOrientation::MakeTurn(Turn, Yaw) * Rotation, FVector::DownVector), Floor);
		}
		TSet<EPuzzleDir> Reached;
		for (const EPuzzleTurn Turn : {RollForward, RollBack, RollLeft, RollRight})
		{
			const EPuzzleDir NewFloor = FPuzzleOrientation::ToLocalDir(FPuzzleOrientation::MakeTurn(Turn, Yaw) * Rotation, FVector::DownVector);
			TestTrue(TEXT("Roll is a 90 degree move"), ArePerpendicular(Floor, NewFloor));
			Reached.Add(NewFloor);
		}
		TestEqual(TEXT("Four rolls reach four floors"), Reached.Num(), 4);

		const FQuat Next = FPuzzleOrientation::MakeTurn(static_cast<EPuzzleTurn>(Random.RandRange(0, 5)), Yaw) * Rotation;
		Rotation = FPuzzleOrientation::Snap(Next);
		TestTrue(TEXT("Snap keeps the orientation"), Rotation.AngularDistance(Next) < 1.e-3);
	}
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPuzzleDragTest, "InvertedArchitect.Puzzle.Drag", PuzzleTests::Flags)
bool FPuzzleDragTest::RunTest(const FString&)
{
	using enum EPuzzleTurn;
	for (const EPuzzleTurn Turn : {RollForward, RollLeft, TurnLeft})
	{
		TestTrue(TEXT("Opposite undoes the turn"), (FPuzzleOrientation::MakeTurn(FPuzzleOrientation::Opposite(Turn), 54) * FPuzzleOrientation::MakeTurn(Turn, 54)).IsIdentity(1.e-6));
	}

	// 시점은 자유롭게 멈추므로 여러 각도에서, 화면 오른쪽이 +X, 아래가 +Y인 평행 투영으로 확인한다.
	for (const double Yaw : {-126.0, -90.0, -36.0, 0.0, 20.0, 54.0, 100.0, 144.0, 170.0})
	{
		const FRotationMatrix View(FRotator(-24, Yaw, 0));
		const auto Project = [&View](const FVector& Point)
		{
			return FVector2D(FVector::DotProduct(Point, View.GetScaledAxis(EAxis::Y)), -FVector::DotProduct(Point, View.GetScaledAxis(EAxis::Z))) * 3.0;
		};
		const auto Find = [&](const FVector& Normal, const FVector2D& Drag)
		{
			return FPuzzleOrientation::FindDragTurn(Normal * 75.0, Drag, Yaw, {Normal}, Project);
		};
		// 윗면은 끄는 쪽으로 굴러간다.
		for (const EPuzzleTurn Turn : {RollForward, RollBack, RollLeft, RollRight})
		{
			const FVector Toward = FPuzzleOrientation::MakeTurn(Turn, Yaw).RotateVector(FVector::UpVector);
			const TOptional<FPuzzleDragTurn> Found = Find(FVector::UpVector, Project(Toward));
			TestTrue(TEXT("Top face rolls toward the drag"), Found && Found->Turn == Turn);
		}
		// 보이는 옆면은 가로로 끌면 제자리에서 돌고, 아래로 끌면 앞으로 넘어온다.
		for (const FVector& Normal : {FVector::XAxisVector, -FVector::XAxisVector, FVector::YAxisVector, -FVector::YAxisVector})
		{
			if (FVector::DotProduct(Normal, View.GetScaledAxis(EAxis::X)) > -0.5)
			{
				continue;
			}
			const TOptional<FPuzzleDragTurn> Left = Find(Normal, FVector2D(-20, 0));
			TestTrue(TEXT("Side face turns left"), Left && Left->Turn == TurnLeft);
			const TOptional<FPuzzleDragTurn> Right = Find(Normal, FVector2D(20, 0));
			TestTrue(TEXT("Side face turns right"), Right && Right->Turn == TurnRight);
			const TOptional<FPuzzleDragTurn> Down = Find(Normal, FVector2D(0, 20));
			TestTrue(TEXT("Side face rolls down"), Down && FPuzzleOrientation::MakeTurn(Down->Turn, Yaw).RotateVector(Normal).Equals(FVector::DownVector, 1.e-3));
		}
		const TOptional<FPuzzleDragTurn> Blocked = FPuzzleOrientation::FindDragTurn(FVector(0, 0, 75), FVector2D(20, 0), Yaw, {FVector::XAxisVector, FVector::YAxisVector}, Project);
		TestFalse(TEXT("Skipped axes are never used"), Blocked.IsSet());
	}
	// 중력 화살표는 끄는 쪽의 면으로 옮겨 간다.
	const auto FindArrow = [](const FVector& Arrow, const FVector& Toward, double Yaw)
	{
		const FRotationMatrix View(FRotator(-24, Yaw, 0));
		const auto Project = [&View](const FVector& Point)
		{
			return FVector2D(FVector::DotProduct(Point, View.GetScaledAxis(EAxis::Y)), -FVector::DotProduct(Point, View.GetScaledAxis(EAxis::Z)));
		};
		const TOptional<FPuzzleDragTurn> Found = FPuzzleOrientation::FindDragTurn(Arrow * 50.0, Project(Toward), Yaw, {Arrow}, Project);
		return Found && FPuzzleOrientation::MakeTurn(Found->Turn, Yaw).RotateVector(Arrow).Equals(Toward, 1.e-3);
	};
	for (const EPuzzleDir Arrow : AllPuzzleDirs)
	{
		for (const EPuzzleDir Toward : AllPuzzleDirs)
		{
			const FVector From(PuzzleDirToVector(Arrow));
			const FVector To(PuzzleDirToVector(Toward));
			for (const double Yaw : {-126.0, -36.0, 54.0, 144.0})
			{
				TestTrue(TEXT("Arrow follows the drag"), !FMath::IsNearlyZero(FVector::DotProduct(From, To)) || FindArrow(From, To, Yaw));
			}
		}
	}
	TestTrue(TEXT("Overlapping directions pick the visible one"), FindArrow(FVector::YAxisVector, FVector::UpVector, 0));

	// 옆면을 대각선으로 끌 때, 끝까지 애매하면 하나로 정하고 정한 뒤에는 손이 흔들려도 바뀌지 않는다.
	const auto FindOnSide = [](double DragDegrees, double Strictness)
	{
		const FRotationMatrix View(FRotator(-24, 0, 0));
		const double Radians = FMath::DegreesToRadians(DragDegrees);
		return FPuzzleOrientation::FindDragTurn(FVector(-50, 0, 0), FVector2D(-FMath::Cos(Radians), -FMath::Sin(Radians)) * 40.0, 0, {FVector::XAxisVector}, [&View](const FVector& Point)
		{
			return FVector2D(FVector::DotProduct(Point, View.GetScaledAxis(EAxis::Y)), -FVector::DotProduct(Point, View.GetScaledAxis(EAxis::Z)));
		}, Strictness);
	};
	TestFalse(TEXT("A diagonal waits"), FindOnSide(45, 1).IsSet());
	TestTrue(TEXT("A long diagonal decides"), FindOnSide(44, 0).IsSet());
	for (const double Wobble : {-12.0, 0.0, 12.0})
	{
		TestFalse(TEXT("Wobbling never switches"), FindOnSide(45 + Wobble, 2.2).IsSet());
	}
	TestTrue(TEXT("A clear drag still switches"), FindOnSide(80, 2.2).IsSet() && FindOnSide(10, 2.2).IsSet());

	// 비스듬히 볼 때 윗면을 옆으로 끌면 두 방향이 똑같이 어긋난다. 조금이라도 기울여 끌면 정해진다.
	const auto FindOnTop = [](const FVector2D& Drag, double Pitch = -24, double Strictness = 1)
	{
		const FRotationMatrix Diagonal(FRotator(Pitch, 45, 0));
		return FPuzzleOrientation::FindDragTurn(FVector(0, 0, 75), Drag, 45, {FVector::UpVector}, [&Diagonal](const FVector& Point)
		{
			return FVector2D(FVector::DotProduct(Point, Diagonal.GetScaledAxis(EAxis::Y)), -FVector::DotProduct(Point, Diagonal.GetScaledAxis(EAxis::Z)));
		}, Strictness);
	};
	TestFalse(TEXT("An ambiguous drag picks nothing"), FindOnTop({20, 0}).IsSet());
	const TOptional<FPuzzleDragTurn> Upward = FindOnTop({20, -5});
	const TOptional<FPuzzleDragTurn> Downward = FindOnTop({20, 5});
	TestTrue(TEXT("Leaning the drag decides"), Upward && Downward && Upward->Turn != Downward->Turn);
	TestTrue(TEXT("Pulling straight down decides in the end"), FindOnTop({2, 40}, -24, 0).IsSet());
	TestTrue(TEXT("A low view still responds"), FindOnTop({20, -2}, -8).IsSet());
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPuzzleThemesTest, "InvertedArchitect.Puzzle.Themes", PuzzleTests::Flags)
bool FPuzzleThemesTest::RunTest(const FString&)
{
	const TArray<FPuzzleCube>& Cubes = GetPuzzleCubes();
	const int32 Last = static_cast<int32>(Cubes.Last().Theme);
	TestEqual(TEXT("Only the first theme is open at first"), CountOpenThemes({}), 1);
	TSet<int32> Done;
	for (int32 Index = 0; Index < Cubes.Num(); ++Index)
	{
		const int32 Theme = static_cast<int32>(Cubes[Index].Theme);
		// 진열장은 번호가 테마의 차례대로라고 보고 모형을 만든다.
		TestTrue(TEXT("Cubes are listed in theme order"), Index == 0 || Theme - static_cast<int32>(Cubes[Index - 1].Theme) == 0 || Theme - static_cast<int32>(Cubes[Index - 1].Theme) == 1);
		TestEqual(*FString::Printf(TEXT("Themes open before cube %d is done"), Index), CountOpenThemes(Done), Theme + 1);
		const TSet<int32> Open = FindOpenCubes(Done);
		TestTrue(*FString::Printf(TEXT("Cube %d waits for the one before it"), Index), Open.Num() == Index + 1 && Open.Contains(Index));
		Done.Add(Index);
	}
	TestEqual(TEXT("Everything is open in the end"), CountOpenThemes(Done), Last + 1);
	TestEqual(TEXT("Every cube is out in the end"), FindOpenCubes(Done).Num(), Cubes.Num());
	Done.Remove(0);
	TestEqual(TEXT("A later theme never opens before an earlier one is finished"), CountOpenThemes(Done), 1);
	TestEqual(TEXT("Finished cubes stay out"), FindOpenCubes(Done).Num(), Cubes.Num());
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPuzzleSoundsTest, "InvertedArchitect.Puzzle.Sounds", PuzzleTests::Flags)
bool FPuzzleSoundsTest::RunTest(const FString&)
{
	// 효과음이 되풀이되게 저장되면 한 번 난 소리가 그치지 않고 겹쳐 쌓인다.
	TArray<FString> Names = {TEXT("S_Bubble"), TEXT("S_Warp"), TEXT("S_Tunnel"), TEXT("S_Hatch"), TEXT("S_Caramel"), TEXT("S_Jelly"), TEXT("S_UI_Hover"), TEXT("S_UI_Click"), TEXT("S_UI_Back"), TEXT("S_UI_Touch"), TEXT("S_UI_Pick"), TEXT("S_UI_Slide"), TEXT("S_UI_Place"), TEXT("S_UI_Unlock")};
	for (const TCHAR* Theme : {TEXT("Workshop"), TEXT("Nature"), TEXT("Sea"), TEXT("Space"), TEXT("Candy")})
	{
		for (const TCHAR* Name : {TEXT("Turn"), TEXT("Bias"), TEXT("Land"), TEXT("Lock"), TEXT("Note")})
		{
			Names.Add(FString::Printf(TEXT("S_%s_%s"), Theme, Name));
		}
	}
	for (const FString& Name : Names)
	{
		const USoundWave* Sound = LoadObject<USoundWave>(nullptr, *FString::Printf(TEXT("/Game/Audio/%s.%s"), *Name, *Name));
		if (TestNotNull(*Name, Sound))
		{
			TestFalse(*(Name + TEXT(" plays once")), Sound->bLooping);
		}
	}
	return true;
}

#endif
