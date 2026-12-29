// AWorkshopSet: 테마마다 바뀌는 선반의 물건
#include "Game/WorkshopSet.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Game/CubeBody.h"
#include "Game/PuzzleCube.h"
#include "Game/PuzzleVisuals.h"
#include "Materials/MaterialInstanceDynamic.h"

namespace
{
	/** 선반에 놓는 부품. bFacing이면 바깥 면이 방을 보게 세운다. */
	struct FRoomPart
	{
		const TCHAR* Mesh;
		FLinearColor Color;
		bool bFacing = false;
		bool bMetal = false;
		/** 세웠을 때 위가 맞도록 돌리는 각도. */
		float Roll = 0;
	};

	const TArray<FRoomPart>& GetRoomParts(EPuzzleTheme Theme)
	{
		const FLinearColor Brass(0.8f, 0.42f, 0.12f);
		const FLinearColor Steel(0.42f, 0.42f, 0.46f);
		static const TArray<FRoomPart> Parts[] = {
			{
				{TEXT("SM_Clock_GearBig"), Brass, true, true}, {TEXT("SM_Part_Barrel"), Brass, false, true}, {TEXT("SM_Train_PartWheel"), {0.5f, 0.06f, 0.04f}, true}, {TEXT("SM_Lighthouse_PartBell"), Brass, false, true},
				{TEXT("SM_Train_PartWhistle"), Brass, false, true}, {TEXT("SM_Lighthouse_PartHelm"), {0.3f, 0.13f, 0.05f}, true}, {TEXT("SM_Globe_PartSaturn"), Brass, false, true}, {TEXT("SM_Clock_GearSmall"), Steel, true, true},
				{TEXT("SM_Bird_PartEgg"), {0.15f, 0.42f, 0.42f}}, {TEXT("SM_Train_PartLamp"), {0.12f, 0.12f, 0.14f}, false, true}
			},
			{
				{TEXT("SM_Garden_PartMushroom"), {0.7f, 0.1f, 0.06f}}, {TEXT("SM_Garden_PartSunflower"), {0.9f, 0.5f, 0.05f}, true}, {TEXT("SM_Tree_PartApple"), {0.7f, 0.06f, 0.05f}}, {TEXT("SM_Tree_PartAcorn"), {0.42f, 0.2f, 0.06f}},
				{TEXT("SM_Pond_PartLotus"), {0.85f, 0.4f, 0.5f}}, {TEXT("SM_Island_PartPalm"), {0.16f, 0.42f, 0.1f}}, {TEXT("SM_Watermill_PartPinwheel"), {0.3f, 0.55f, 0.7f}, true}, {TEXT("SM_Watermill_PartDuck"), {0.9f, 0.6f, 0.1f}},
				{TEXT("SM_Seasons_PartMaple"), {0.75f, 0.2f, 0.04f}, true}, {TEXT("SM_Garden_PartTulip"), {0.85f, 0.25f, 0.35f}}
			},
			{
				{TEXT("SM_Reef_PartScallop"), {0.85f, 0.45f, 0.38f}, true}, {TEXT("SM_Reef_PartStarfish"), {0.85f, 0.3f, 0.1f}, true}, {TEXT("SM_Reef_PartCoral"), {0.8f, 0.16f, 0.22f}}, {TEXT("SM_Wreck_PartAnchor"), Steel, true, true},
				{TEXT("SM_Wreck_PartChest"), {0.35f, 0.16f, 0.05f}}, {TEXT("SM_Pearl_PartConch"), {0.85f, 0.6f, 0.45f}}, {TEXT("SM_Sub_PartPropeller"), Brass, true, true}, {TEXT("SM_Temple_PartAmphora"), {0.6f, 0.26f, 0.12f}},
				{TEXT("SM_Wreck_PartHelm"), {0.3f, 0.13f, 0.05f}, true}, {TEXT("SM_Whale_PartPuffer"), {0.85f, 0.6f, 0.15f}}
			},
			{
				{TEXT("SM_Rocket_PartNose"), {0.75f, 0.14f, 0.08f}}, {TEXT("SM_Saucer_PartAlien"), {0.3f, 0.7f, 0.2f}}, {TEXT("SM_Rover_PartWheel"), {0.12f, 0.11f, 0.14f}, true}, {TEXT("SM_Rover_PartDish"), {0.7f, 0.7f, 0.78f}},
				{TEXT("SM_Rocket_PartAstronaut"), {0.75f, 0.75f, 0.78f}}, {TEXT("SM_Rover_PartCrystal"), {0.45f, 0.2f, 0.85f}}, {TEXT("SM_Robot_PartHeart"), {0.8f, 0.17f, 0.2f}, true}, {TEXT("SM_Station_PartShuttle"), {0.7f, 0.72f, 0.8f}},
				{TEXT("SM_Rocket_PartEngine"), Steel, false, true}, {TEXT("SM_Wormhole_PartHelmet"), {0.75f, 0.75f, 0.8f}}
			},
			{
				{TEXT("SM_Cupcake_PartStrawberry"), {0.8f, 0.07f, 0.1f}}, {TEXT("SM_Gumball_PartLolly"), {0.85f, 0.3f, 0.5f}}, {TEXT("SM_House_PartHeartCookie"), {0.55f, 0.27f, 0.09f}, true, false, 180.f}, {TEXT("SM_Icecream_PartCone"), {0.65f, 0.34f, 0.1f}},
				{TEXT("SM_House_PartGumdrop"), {0.2f, 0.6f, 0.35f}}, {TEXT("SM_House_PartCane"), {0.8f, 0.08f, 0.1f}}, {TEXT("SM_Icecream_PartPopsicle"), {0.35f, 0.75f, 0.6f}}, {TEXT("SM_Gumball_PartCandy"), {0.9f, 0.5f, 0.1f}},
				{TEXT("SM_Chocolate_PartTruffle"), {0.12f, 0.045f, 0.02f}}, {TEXT("SM_Cupcake_PartCherry"), {0.7f, 0.03f, 0.06f}}
			}
		};
		return Parts[static_cast<int32>(Theme)];
	}

	FLinearColor GetGlass(EPuzzleTheme Theme, bool bOther)
	{
		static const FLinearColor Glass[][2] = {
			{{0.05f, 0.2f, 0.1f}, {0.35f, 0.14f, 0.02f}}, {{0.08f, 0.26f, 0.06f}, {0.3f, 0.2f, 0.03f}}, {{0.03f, 0.2f, 0.36f}, {0.04f, 0.28f, 0.26f}},
			{{0.18f, 0.07f, 0.4f}, {0.05f, 0.12f, 0.4f}}, {{0.5f, 0.1f, 0.2f}, {0.45f, 0.2f, 0.04f}}
		};
		return Glass[static_cast<int32>(Theme)][bOther ? 1 : 0];
	}
}

void AWorkshopSet::SetTheme(EPuzzleTheme NewTheme)
{
	if (ShelfTheme == static_cast<int32>(NewTheme))
	{
		return;
	}
	ShelfTheme = static_cast<int32>(NewTheme);
	for (UStaticMeshComponent* Thing : ShelfThings)
	{
		Thing->DestroyComponent();
	}
	ShelfThings.Reset();
	NextPart = 0;
	for (int32 Index = 0; Index < Shelves.Num(); ++Index)
	{
		FillShelf(Shelves[Index], 17 + Index + 100 * ShelfTheme);
	}
	for (UStaticMeshComponent* Thing : ShelfThings)
	{
		Thing->SetCastShadow(false);
		Thing->SetHiddenInGame(bSwallowed);
	}
}

void AWorkshopSet::FillShelf(const FRoomShelf& Shelf, int32 Seed)
{
	const EPuzzleTheme Theme = static_cast<EPuzzleTheme>(ShelfTheme);
	const TArray<FRoomPart>& Parts = GetRoomParts(Theme);
	const FLinearColor Covers[] = {{0.16f, 0.03f, 0.02f}, {0.03f, 0.08f, 0.1f}, {0.05f, 0.09f, 0.04f}, {0.18f, 0.09f, 0.02f}};
	FRandomStream Random(Seed);
	if (Shelf.CubeAt.IsSet())
	{
		AddUnfinishedCube(Shelf, Shelf.CubeAt.GetValue(), Random);
	}
	const double CubeRoom = Shelf.CellSize * 1.5 + 14.0;
	// 부품 사이사이에 병과 책, 상자를 섞는다.
	for (double Along = Shelf.From + Random.FRandRange(18.f, 30.f); Along < Shelf.To - 16.0; Along += Random.FRandRange(44.f, 62.f))
	{
		if (Shelf.CubeAt.IsSet() && FMath::Abs(Along - Shelf.CubeAt.GetValue()) < CubeRoom + 16.0)
		{
			continue;
		}
		const float Turn = Random.FRandRange(-18.f, 18.f);
		const double Tall = FMath::Min(Shelf.Room, Random.FRandRange(29.f, 40.f));
		const FVector Place(WallDistance - Shelf.Depth, Along, Shelf.Height);
		switch (Random.RandRange(0, 6))
		{
		case 0:
			ShelfThings.Add(PuzzleVisuals::AddMesh(BottleMesh, Shelf.Wall, PuzzleVisuals::Place(Place + FVector(0, 0, Tall * 0.5), FVector(Tall * 0.62, Tall * 0.62, Tall)), SurfaceMaterial, GetGlass(Theme, Random.FRand() < 0.4f), {0.f, 0.12f, 0.f}));
			break;
		case 1:
			if (Shelf.Room > 34.0)
			{
				const FTransform At(FRotator(0, 0, 0), Place);
				ShelfThings.Add(PuzzleVisuals::AddMesh(LoadRoomMesh(TEXT("SM_Room_Books")), Shelf.Wall, At, SurfaceMaterial, Covers[Random.RandRange(0, 3)], {0.f, 0.6f, 0.f}));
				ShelfThings.Add(PuzzleVisuals::AddMesh(LoadRoomMesh(TEXT("SM_Room_BookPages")), Shelf.Wall, At, SurfaceMaterial, FLinearColor(0.45f, 0.36f, 0.22f), {0.f, 0.8f, 0.f}));
				break;
			}
			[[fallthrough]];
		case 2:
			// 부품이 담긴 상자
			ShelfThings.Add(PuzzleVisuals::AddMesh(LoadRoomMesh(TEXT("SM_Room_Crate")), Shelf.Wall, FTransform(FRotator(0, Turn * 0.3, 0), Place), SurfaceMaterial, FLinearColor(0.2f, 0.09f, 0.035f), {0.f, 0.7f, 0.f}));
			for (const double Side : {-9.0, 8.0})
			{
				const FRoomPart& Part = Parts[NextPart++ % Parts.Num()];
				AddPart(Shelf, Part.Mesh, Part.Color, false, Part.bMetal, Place + FVector(0, Side, 5), FMath::Min(25.0, Shelf.Room - 5.0), Turn * 3);
			}
			break;
		default:
		{
			const FRoomPart& Part = Parts[NextPart++ % Parts.Num()];
			AddPart(Shelf, Part.Mesh, Part.Color, Part.bFacing, Part.bMetal, Place, Tall, Turn, Part.Roll);
			break;
		}
		}
	}
}

void AWorkshopSet::AddPart(const FRoomShelf& Shelf, const TCHAR* Mesh, const FLinearColor& Color, bool bFacing, bool bMetal, const FVector& Place, double Size, double Turn, double Roll)
{
	UStaticMesh* Model = LoadRoomMesh(Mesh);
	// 부품의 +Z는 큐브의 바깥쪽이다. 방에서는 위나 앞을 본다.
	const FQuat Facing = FRotator(0, Turn, 0).Quaternion() * (bFacing ? FRotationMatrix::MakeFromZX(FVector(-1, 0, 0.12), FVector::UpVector).ToQuat() * FRotator(0, Roll, 0).Quaternion() : FRotator(0, 180, 0).Quaternion());
	const FBox Box = Model->GetBoundingBox();
	const FBox Turned = Box.TransformBy(FTransform(Facing));
	const double Scale = Size / Turned.GetSize().GetMax();
	const FVector Foot(Turned.GetCenter().X, Turned.GetCenter().Y, Turned.Min.Z);
	ShelfThings.Add(PuzzleVisuals::AddMesh(Model, Shelf.Wall, FTransform(Facing, Place - Foot * Scale, FVector(Scale)), SurfaceMaterial, Color, bMetal ? PuzzleVisuals::RoomBrassFinish : FPuzzleFinish{0.f, 0.45f, 0.f}));
}

void AWorkshopSet::AddUnfinishedCube(const FRoomShelf& Shelf, double Along, FRandomStream& Random)
{
	TArray<const FPuzzleCube*> Cubes;
	for (const FPuzzleCube& Each : GetPuzzleCubes())
	{
		if (static_cast<int32>(Each.Theme) == ShelfTheme)
		{
			Cubes.Add(&Each);
		}
	}
	const FPuzzleCube& Cube = *Cubes[NextCube++ % Cubes.Num()];
	const FCubeBody* Body = CubeBody::Find(Cube);
	UMaterialInterface* Material = LoadObject<UMaterialInterface>(nullptr, *FString::Printf(TEXT("/Game/Materials/%s"), Body ? Body->Material : Cube.IsStone() ? TEXT("M_Stone") : TEXT("M_Metal")));
	UStaticMesh* Block = LoadRoomMesh(Body ? Body->CoreMesh : TEXT("SM_CoreBlock"));
	const FPuzzleFinish Finish = Body ? Body->Finish : Cube.IsStone() ? FPuzzleFinish{0.f, 0.65f, 0.f} : FPuzzleFinish{0.75f, 0.42f, 0.f};
	const FTransform Place(FRotator(0, Random.FRandRange(18.f, 40.f) * (Random.FRand() < 0.5f ? -1 : 1), 0), FVector(WallDistance - Shelf.Depth, Along, Shelf.Height + Shelf.CellSize * 1.5));
	const auto Add = [&](const FIntVector& Cell, const FTransform& Transform)
	{
		UStaticMeshComponent* Made = PuzzleVisuals::AddMesh(Block, Shelf.Wall, Transform, Material, CubeBody::GetColor(Cube, Cell) * (Body ? Body->Raw : FLinearColor::White), Finish);
		CastChecked<UMaterialInstanceDynamic>(Made->GetMaterial(0))->SetVectorParameterValue(TEXT("Offset"), FLinearColor(Cell.X, Cell.Y, Cell.Z));
		ShelfThings.Add(Made);
	};
	// 위층은 군데군데, 가운데층은 방 쪽의 한두 칸을 아직 쌓지 않았다.
	const FVector Size(Shelf.CellSize * 0.995 / 100);
	for (int32 X = 0; X < 3; ++X)
	{
		for (int32 Y = 0; Y < 3; ++Y)
		{
			for (int32 Z = 0; Z < 3; ++Z)
			{
				const bool bCorner = X != 1 && Y != 1;
				const float Missing = Z == 2 ? 0.55f : Z == 1 && bCorner ? 0.3f : 0.f;
				if (Random.FRand() >= Missing)
				{
					const FIntVector Cell(X + 1, Y + 1, Z + 1);
					Add(Cell, FTransform(Body ? CubeBody::GetFacing(Cube, Cell) : FQuat::Identity, FVector(X - 1, Y - 1, Z - 1) * Shelf.CellSize, Size) * Place);
				}
			}
		}
	}
	// 옆에 내려놓은 한 칸
	const double Side = Random.FRand() < 0.5f ? -1 : 1;
	Add(FIntVector(1, 1, 1), FTransform(FRotator(0, Random.FRandRange(10.f, 70.f), 0), FVector(WallDistance - Shelf.Depth - 6, Along + Side * (Shelf.CellSize * 2.1 + 9.0), Shelf.Height + Shelf.CellSize * 0.5), Size));
}
