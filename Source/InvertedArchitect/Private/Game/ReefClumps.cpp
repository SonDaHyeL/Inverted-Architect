#include "Game/ReefClumps.h"

TArray<FReefClumpPiece> ReefClumps::GetPieces(EReefClump Kind)
{
	const FPuzzleFinish Coral{0.f, 0.55f, 0.1f};
	const FPuzzleFinish Shell{0.f, 0.38f, 0.05f};
	const FPuzzleFinish Dark{0.f, 0.9f, 0.f};
	const FPuzzleFinish Stone{0.f, 0.6f, 0.02f};
	const FPuzzleFinish Iron{0.8f, 0.5f, 0.02f};
	const FPuzzleFinish Bronze{1.f, 0.3f, 0.04f};
	switch (Kind)
	{
	case EReefClump::PinkBush:
		return {{TEXT("SM_Reef_BigCoral"), {0.86f, 0.15f, 0.17f}, Coral}};
	case EReefClump::OrangeBush:
		return {{TEXT("SM_Reef_BigCoralLow"), {0.88f, 0.24f, 0.04f}, Coral}};
	case EReefClump::RoseBush:
		return {{TEXT("SM_Reef_BigCoralLow"), {0.68f, 0.12f, 0.32f}, Coral}};
	case EReefClump::VioletBush:
		return {{TEXT("SM_Reef_BigCoral"), {0.27f, 0.09f, 0.46f}, Coral}};
	case EReefClump::VioletLowBush:
		return {{TEXT("SM_Reef_BigCoralLow"), {0.27f, 0.09f, 0.46f}, Coral}};
	case EReefClump::PinkLowBush:
		return {{TEXT("SM_Reef_BigCoralLow"), {0.8f, 0.17f, 0.14f}, Coral}};
	case EReefClump::VioletTubes:
		return {{TEXT("SM_Reef_BigTubes"), {0.36f, 0.13f, 0.6f}, Coral}, {TEXT("SM_Reef_BigTubesMouth"), {0.1f, 0.03f, 0.2f}, Dark}};
	case EReefClump::OrangeTubes:
		return {{TEXT("SM_Reef_BigFingers"), {0.92f, 0.32f, 0.07f}, Coral}, {TEXT("SM_Reef_BigFingersMouth"), {0.35f, 0.08f, 0.02f}, Dark}};
	case EReefClump::Fan:
		return {{TEXT("SM_Reef_BigFan"), {0.42f, 0.12f, 0.58f}, Coral}};
	case EReefClump::Leaf:
		return {{TEXT("SM_Reef_BigLeaf"), {0.08f, 0.48f, 0.42f}, Coral}};
	case EReefClump::Weed:
		return {{TEXT("SM_Reef_BigWeed"), {0.14f, 0.42f, 0.08f}, Coral}};
	case EReefClump::Rock:
		return {{TEXT("SM_Reef_BigRock"), {0.13f, 0.18f, 0.18f}, Stone}};
	case EReefClump::Starfish:
		return {{TEXT("SM_Reef_BigStarfish"), {0.92f, 0.36f, 0.05f}, Coral}};
	case EReefClump::RoseStarfish:
		return {{TEXT("SM_Reef_BigStarfish"), {0.86f, 0.18f, 0.2f}, Coral}};
	case EReefClump::Scallop:
		return {{TEXT("SM_Reef_BigScallop"), {0.82f, 0.52f, 0.38f}, Shell}};
	case EReefClump::Snail:
		return {{TEXT("SM_Reef_BigSnail"), {0.8f, 0.6f, 0.4f}, Shell}};
	case EReefClump::PinkShell:
		return {{TEXT("SM_Pearl_BigShell"), {0.62f, 0.2f, 0.32f}, Shell}};
	case EReefClump::CreamShell:
		return {{TEXT("SM_Pearl_BigShell"), {0.7f, 0.38f, 0.27f}, Shell}};
	case EReefClump::Pearls:
		return {{TEXT("SM_Pearl_BigPearl"), {0.66f, 0.58f, 0.55f}, {0.f, 0.16f, 0.05f}, true}};
	case EReefClump::Turtle:
		return {{TEXT("SM_Reef_BigTurtle"), {0.3f, 0.48f, 0.12f}, Coral}, {TEXT("SM_Reef_BigTurtleShell"), {0.42f, 0.2f, 0.07f}, Shell}};
	case EReefClump::Seahorse:
		return {{TEXT("SM_Reef_BigSeahorse"), {0.92f, 0.42f, 0.05f}, Shell}, {TEXT("SM_Reef_BigSeahorseEyes"), {0.01f, 0.01f, 0.012f}, Shell}};
	case EReefClump::Gear:
		return {{TEXT("SM_Wreck_BigGear"), {0.36f, 0.13f, 0.05f}, Iron}};
	case EReefClump::Rope:
		return {{TEXT("SM_Wreck_BigRope"), {0.5f, 0.31f, 0.13f}, Dark}};
	case EReefClump::Barrel:
		return {{TEXT("SM_Wreck_BigBarrel"), {0.26f, 0.12f, 0.05f}, Stone}, {TEXT("SM_Wreck_BigBarrelHoops"), {0.12f, 0.1f, 0.09f}, Iron}};
	case EReefClump::Anchor:
		return {{TEXT("SM_Wreck_BigAnchor"), {0.16f, 0.13f, 0.12f}, Iron}};
	case EReefClump::Porthole:
		return {{TEXT("SM_Sub_BigPorthole"), {0.6f, 0.3f, 0.09f}, Bronze}, {TEXT("SM_Sub_BigPortholeGlass"), {0.16f, 0.55f, 0.7f}, {0.f, 0.12f, 0.5f}}};
	case EReefClump::Pipe:
		return {{TEXT("SM_Sub_BigPipe"), {0.56f, 0.26f, 0.08f}, Bronze}};
	case EReefClump::Valve:
		return {{TEXT("SM_Sub_BigValve"), {0.55f, 0.07f, 0.04f}, Coral}};
	case EReefClump::Stack:
		return {{TEXT("SM_Sub_BigStack"), {0.56f, 0.26f, 0.08f}, Bronze}};
	case EReefClump::Barnacles:
		return {{TEXT("SM_Whale_BigBarnacle"), {0.72f, 0.64f, 0.5f}, Stone}};
	case EReefClump::Urn:
		return {{TEXT("SM_Temple_BigUrn"), {0.52f, 0.17f, 0.07f}, Coral}};
	default:
		return {};
	}
}

TArray<const TCHAR*> ReefClumps::GetMeshNames()
{
	TArray<const TCHAR*> Names;
	for (int32 Kind = 0; Kind < static_cast<int32>(EReefClump::Num); ++Kind)
	{
		for (const FReefClumpPiece& Piece : GetPieces(static_cast<EReefClump>(Kind)))
		{
			Names.AddUnique(Piece.Mesh);
		}
	}
	return Names;
}

bool ReefClumps::IsTall(EReefClump Kind)
{
	return Kind <= EReefClump::Weed;
}
