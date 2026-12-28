#include "Game/WhaleCaseComponent.h"

#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Game/ReefClumps.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
	/** 큐브에 피는 산호. 자리는 큐브 기준이고 Out은 자라는 쪽이다. 구멍을 피해 넓게 빈 곳에 크게 하나씩 둔다. */
	struct FBloom
	{
		EReefClump Kind;
		FVector Root;
		FVector Out;
		double Size;
		double Yaw;
	};
	using enum EReefClump;
	const FBloom BloomPlaces[] = {
		{PinkBush, {24, 2, 30}, {0.1, 0, 1}, 2.1, 0}, {OrangeBush, {-42, -18, 30}, {-0.15, 0, 1}, 1.5, 90}, {VioletTubes, {5, 20, 30}, {0, 0.1, 1}, 1.3, 0}, {RoseBush, {42, 17, 30}, {0.15, 0.1, 1}, 1.5, 40},
		{Weed, {-41, 18, 30}, {0, 0, 1}, 1.9, 0}, {Weed, {46, -14, 30}, {0, 0, 1}, 1.6, 90}, {Leaf, {8, -22, 30}, {0, -0.1, 1}, 1.4, 0},
		{PinkBush, {40, -30, -16}, {0.15, -1, 0.3}, 1.3, 0}, {Leaf, {38, -30, 17}, {0, -1, 0.1}, 1.2, 0}, {OrangeTubes, {10, -30, -19}, {0, -1, 0.2}, 1.0, 0}, {VioletTubes, {-43, -30, 15}, {-0.1, -1, 0.2}, 1.0, 0}, {RoseStarfish, {12, -30, 17}, {0, -1, 0}, 1.1, 20}, {RoseBush, {-42, -30, -19}, {-0.1, -1, 0.2}, 1.1, 0},
		{OrangeBush, {30, 30, 6}, {0, 1, 0.2}, 1.5, 0}, {RoseBush, {-42, 30, 17}, {0, 1, 0.1}, 1.3, 0}, {Leaf, {-42, 30, -17}, {0, 1, 0}, 1.2, 0}, {VioletBush, {8, 30, -17}, {0, 1, 0.2}, 1.1, 0},
		{Fan, {-38, -17, -30}, {0, 0, -1}, 1.2, 0}, {VioletLowBush, {-30, 12, -30}, {0, 0, -1}, 1.5, 0}, {PinkLowBush, {43, 18, -30}, {0.1, 0, -1}, 1.2, 0},
		{PinkBush, {50, 18, -17}, {1, 0.1, 0.3}, 1.2, 0}, {Fan, {50, -18, 17}, {1, -0.1, 0.2}, 1.1, 0}, {OrangeBush, {-50, 18, 15}, {-1, 0, 0.2}, 1.3, 0}, {VioletTubes, {-50, -18, -18}, {-1, -0.1, 0.2}, 1.0, 0}
	};

	constexpr double DomeStart = 74.0;
	constexpr double DomeRadius = 600.0;
	constexpr double SwallowRadius = 420.0;	// 물의 겉면이 카메라를 지나는 크기
	constexpr double FloorHeight = -175.0;
	constexpr double FloorRise = 420.0;
	constexpr double WhaleSpeed = 0.17;		// 초마다 도는 라디안
	constexpr int32 NumFish = 36;
	constexpr int32 NumJellies = 5;
	constexpr int32 NumBeams = 8;
	constexpr int32 NumRising = 16;			// 큐브 둘레에서 드문드문 오르는 방울. 나머지는 고래의 숨이다.
	constexpr int32 NumBubbles = 42;
	constexpr double BlowSeconds = 10.0;
	constexpr double RiseSeconds = 8.0;

	const FLinearColor WaterColor(0.35f, 0.75f, 0.9f);
	const FLinearColor BeamColor(0.05f, 0.13f, 0.14f);
	const FLinearColor FishColors[] = {{0.6f, 0.15f, 0.02f}, {0.06f, 0.16f, 0.5f}, {0.6f, 0.34f, 0.03f}};
	const FLinearColor JellyColors[] = {{0.3f, 0.65f, 1.f}, {0.85f, 0.5f, 0.9f}, {0.35f, 0.9f, 0.95f}};
	const FPuzzleFinish FishFinish{0.f, 0.4f, 0.f};
	const FPuzzleFinish JellyFinish{0.f, 0.4f, 0.7f};

	/** 0에서 1까지 부드럽게. */
	double Smooth(double From, double To, double Value)
	{
		return FMath::SmoothStep(From, To, Value);
	}

	/** 큐브 둘레를 도는 길. 앞을 지날 때는 낮게, 뒤를 지날 때는 높게 돌아 큐브를 가리지 않는다. */
	FVector GetPath(double Turn, double Radius)
	{
		return FVector(Radius * FMath::Sin(Turn), Radius * 1.28 * FMath::Cos(Turn), -Radius * 0.43 * FMath::Sin(Turn) + 9.0 * FMath::Sin(Turn * 2.0 + 0.6));
	}

	/** 진열장의 모형에서 고래가 떠 있는 자리. */
	const FVector MotherPlace(0, 0, 88);
	const FVector CalfPlace(46, -34, 62);

	/** 늘 같은 자리에서 나오는 0~1의 어지러운 값. */
	double Scatter(int32 Index, double Seed)
	{
		return FMath::Frac(FMath::Abs(FMath::Sin(Index * Seed) * 43758.5453));
	}
}

UWhaleCaseComponent::UWhaleCaseComponent()
{
	LoadMeshes(ReefClumps::GetMeshNames());
	for (const TCHAR* Name : {TEXT("SM_Whale_MotherBody"), TEXT("SM_Whale_MotherTop"), TEXT("SM_Whale_MotherUnder"), TEXT("SM_Whale_MotherDark"), TEXT("SM_Whale_SeaDome"), TEXT("SM_Whale_SeaFloor"), TEXT("SM_Lighthouse_Beam"), TEXT("SM_Ball"),
		TEXT("SM_Reef_CaseFish"), TEXT("SM_Reef_CaseFishBands"), TEXT("SM_Reef_CaseBubble"), TEXT("SM_Reef_JellyBell"), TEXT("SM_Reef_JellyHeart"), TEXT("SM_Reef_JellyArms"), TEXT("SM_Reef_BigTurtle"), TEXT("SM_Reef_BigTurtleShell")})
	{
		Things.Add(Name, ConstructorHelpers::FObjectFinder<UStaticMesh>(*FString::Printf(TEXT("/Game/Meshes/%s.%s"), Name, Name)).Object);
	}
	for (const TCHAR* Name : {TEXT("M_Surface"), TEXT("M_Bubble"), TEXT("M_Beam"), TEXT("M_Sea"), TEXT("M_Whale")})
	{
		Materials.Add(Name, ConstructorHelpers::FObjectFinder<UMaterialInterface>(*FString::Printf(TEXT("/Game/Materials/%s.%s"), Name, Name)).Object);
	}
}

USceneComponent* UWhaleCaseComponent::AddRoot(USceneComponent* Parent)
{
	USceneComponent* Root = NewObject<USceneComponent>(GetOwner());
	Root->SetupAttachment(Parent);
	Root->RegisterComponent();
	return Root;
}

UStaticMeshComponent* UWhaleCaseComponent::AddThing(const TCHAR* Mesh, USceneComponent* Parent, UMaterialInterface* Material, const FLinearColor& Color, const FPuzzleFinish& Finish, double Size)
{
	UStaticMeshComponent* Made = PuzzleVisuals::AddMesh(Things[Mesh], Parent, FTransform(FQuat::Identity, FVector::ZeroVector, FVector(Size)), Material, Color, Finish);
	Made->SetCastShadow(false);
	return Made;
}

void UWhaleCaseComponent::Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance)
{
	SetStanding(FVector(PuzzleDirToVector(Faces[TEXT("Calf")])), FVector(PuzzleDirToVector(Faces[TEXT("Turtle")])));
	for (int32 Index = 0; Index < UE_ARRAY_COUNT(BloomPlaces); ++Index)
	{
		const FBloom& Bloom = BloomPlaces[Index];
		Blooms.Add(AddRoot(this));
		Blooms.Last()->SetRelativeLocationAndRotation(Bloom.Root, FRotationMatrix::MakeFromZ(Bloom.Out).ToQuat() * FRotator(0, Bloom.Yaw, 0).Quaternion());
		SetSize(Blooms.Last(), Bloom.Size);
		for (const FReefClumpPiece& Piece : ReefClumps::GetPieces(Bloom.Kind))
		{
			AddPart(Index * NumSteps / UE_ARRAY_COUNT(BloomPlaces), Piece.Mesh, Blooms.Last(), Piece.Color, Piece.Finish);
		}
	}

	Still = AddRoot(this);
	Dome = AddThing(TEXT("SM_Whale_SeaDome"), Still, Materials[TEXT("M_Sea")], FLinearColor::White, {});
	Skin = AddThing(TEXT("SM_Ball"), Still, Materials[TEXT("M_Bubble")], WaterColor, {});
	Floor = AddThing(TEXT("SM_Whale_SeaFloor"), Still, Materials[TEXT("M_Whale")], FLinearColor::White, {});
	CastChecked<UMaterialInstanceDynamic>(Floor->GetMaterial(0))->SetScalarParameterValue(TEXT("Side"), 4.f);
	for (int32 Index = 0; Index < NumBeams; ++Index)
	{
		// 수면에서 비스듬히 내려오는 빛줄기
		Beams.Add(AddRoot(Still));
		Beams.Last()->SetRelativeLocation(FVector(-270.0 + 170.0 * Scatter(Index, 12.9898), -330.0 + 95.0 * Index, 330.0));
		Beams.Last()->SetRelativeRotation(FRotator(-78.0, 90.0, 0));
		UStaticMeshComponent* Beam = AddThing(TEXT("SM_Lighthouse_Beam"), Beams.Last(), Materials[TEXT("M_Beam")], BeamColor, {});
		const FVector Extent = Things[TEXT("SM_Lighthouse_Beam")]->GetBoundingBox().GetSize();
		const double Width = 60.0 + 70.0 * Scatter(Index, 78.233);
		Beam->SetRelativeScale3D(FVector(460.0 / Extent.X, Width / Extent.Y, Width / Extent.Z));
	}

	Life = AddRoot(Still);
	for (int32 Index = 0; Index < 2; ++Index)
	{
		FWhale& Whale = Whales.AddDefaulted_GetRef();
		Whale.Pivot = AddRoot(Life);
		const TPair<const TCHAR*, float> Skinned[] = {{TEXT("SM_Whale_MotherBody"), 0.f}, {TEXT("SM_Whale_MotherTop"), 1.f}, {TEXT("SM_Whale_MotherUnder"), 2.f}, {TEXT("SM_Whale_MotherDark"), 3.f}};
		for (const TPair<const TCHAR*, float>& Piece : Skinned)
		{
			UStaticMeshComponent* Mesh = AddThing(Piece.Key, Whale.Pivot, Materials[TEXT("M_Whale")], FLinearColor::White, {});
			Mesh->SetBoundsScale(1.6f);
			Whale.Skins.Add(CastChecked<UMaterialInstanceDynamic>(Mesh->GetMaterial(0)));
			Whale.Skins.Last()->SetScalarParameterValue(TEXT("Side"), Piece.Value);
		}
	}
	for (int32 Index = 0; Index < NumFish; ++Index)
	{
		School.Add(AddRoot(Life));
		AddThing(TEXT("SM_Reef_CaseFish"), School.Last(), Materials[TEXT("M_Surface")], FishColors[Index % 3], FishFinish, ReefClumps::MeshScale);
		AddThing(TEXT("SM_Reef_CaseFishBands"), School.Last(), Materials[TEXT("M_Surface")], FLinearColor(0.5f, 0.55f, 0.55f), FishFinish, ReefClumps::MeshScale);
	}
	for (int32 Index = 0; Index < NumJellies; ++Index)
	{
		const FLinearColor Color = JellyColors[Index % 3];
		Jellies.Add(AddRoot(Life));
		AddThing(TEXT("SM_Reef_JellyHeart"), Jellies.Last(), Materials[TEXT("M_Surface")], Color, JellyFinish, ReefClumps::MeshScale);
		AddThing(TEXT("SM_Reef_JellyArms"), Jellies.Last(), Materials[TEXT("M_Surface")], Color * 0.8f, JellyFinish, ReefClumps::MeshScale);
		AddThing(TEXT("SM_Reef_JellyBell"), Jellies.Last(), Materials[TEXT("M_Bubble")], Color * 1.6f, {}, ReefClumps::MeshScale);
	}
	TurtlePivot = AddRoot(Life);
	for (const FReefClumpPiece& Piece : ReefClumps::GetPieces(EReefClump::Turtle))
	{
		AddThing(Piece.Mesh, TurtlePivot, Materials[TEXT("M_Surface")], Piece.Color, Piece.Finish, ReefClumps::MeshScale);
	}
	for (int32 Index = 0; Index < NumBubbles; ++Index)
	{
		Bubbles.Add(AddThing(TEXT("SM_Reef_CaseBubble"), Still, Materials[TEXT("M_Bubble")], FLinearColor(0.7f, 0.95f, 1.f), {}));
	}

	// 수면에서 드는 빛과, 카메라 쪽에서 고래의 옆구리를 비추는 빛
	const TTuple<FVector, FLinearColor> Places[] = {{FVector(-40, 60, 340), FLinearColor(0.55f, 0.92f, 1.f)}, {FVector(300, -170, 90), FLinearColor(0.5f, 0.78f, 1.f)}};
	for (const TTuple<FVector, FLinearColor>& Place : Places)
	{
		UPointLightComponent* Light = NewObject<UPointLightComponent>(GetOwner());
		Light->SetupAttachment(Still);
		Light->SetRelativeLocation(Place.Get<0>());
		Light->SetLightColor(Place.Get<1>());
		Light->SetAttenuationRadius(1100.f);
		Light->SetCastShadows(false);
		Light->SetSpecularScale(0.35f);
		Light->SetIntensity(0);
		Light->RegisterComponent();
		Lights.Add(Light);
	}
	Animate(0, 0, 0);
}

double UWhaleCaseComponent::GetRoomDim(double Open) const
{
	return 0.88 * Smooth(0.0, 0.5, Open);
}

double UWhaleCaseComponent::GetRoomAway(double Open) const
{
	return FMath::Clamp(Open / 0.6, 0.0, 1.0);
}

void UWhaleCaseComponent::Animate(double DeltaSeconds, double Beat, double Open)
{
	Turned = Open > 0 ? Turned + DeltaSeconds : 0;
	if (IsExhibit())
	{
		AnimateExhibit(Beat, Open);
		return;
	}

	// 큐브는 물에 떠서 천천히 돈다. 되돌리면 제자세로 돌아온다.
	const FQuat Roll = FRotator(3.4 * FMath::Sin(Turned * 0.23 + 1.0), FMath::Fmod(Turned * 6.0, 360.0), 4.0 * FMath::Sin(Turned * 0.31)).Quaternion();
	Tumble = FQuat::Slerp(FQuat::Identity, GetStanding() * Roll * GetStanding().Inverse(), Smooth(0.05, 0.6, Open));
	Still->SetRelativeRotation(Tumble.Inverse() * GetStanding());

	const double Radius = FMath::Lerp(DomeStart, DomeRadius, FMath::Pow(Smooth(0.0, 0.62, Open), 3.0));
	const double Under = Smooth(0.35, 0.8, Open);
	const double Come = Smooth(0.5, 1.0, Open);
	Dome->SetVisibility(Open > 0);
	Dome->SetRelativeScale3D(FVector(Radius / 100.0));
	Skin->SetVisibility(Open > 0 && Radius < SwallowRadius);
	Skin->SetRelativeScale3D(FVector(Radius * 1.01 / 50.0));
	CastChecked<UMaterialInstanceDynamic>(Skin->GetMaterial(0))->SetScalarParameterValue(TEXT("Fade"), static_cast<float>(1.0 - Smooth(160.0, SwallowRadius, Radius)));
	Floor->SetVisibility(Under > 0);
	Floor->SetRelativeLocation(FVector(0, 0, FloorHeight - FloorRise * (1.0 - Under)));
	Lights[0]->SetIntensity(static_cast<float>(13000.0 * Under));
	Lights[1]->SetIntensity(static_cast<float>(5500.0 * Under));
	for (int32 Index = 0; Index < Beams.Num(); ++Index)
	{
		const float Glint = static_cast<float>(Under * (0.65 + 0.35 * FMath::Sin(Turned * 0.6 + Index * 2.1)));
		UStaticMeshComponent* Beam = CastChecked<UStaticMeshComponent>(Beams[Index]->GetChildComponent(0));
		Beam->SetVisibility(Under > 0);
		CastChecked<UMaterialInstanceDynamic>(Beam->GetMaterial(0))->SetVectorParameterValue(TEXT("Color"), BeamColor * Glint);
	}
	Life->SetVisibility(Come > 0, true);
	if (Come > 0)
	{
		UpdateWhales(Beat, Come);
		UpdateFriends(Beat, Come);
	}
	UpdateBubbles(Come);
}

void UWhaleCaseComponent::Swim(const FWhale& Whale, bool bCalf, double Beat)
{
	for (UMaterialInstanceDynamic* Each : Whale.Skins)
	{
		Each->SetScalarParameterValue(TEXT("Swim"), static_cast<float>(FMath::Fmod(Beat * UE_DOUBLE_TWO_PI / (bCalf ? 3.0 : 4.0) + (bCalf ? 1.0 : 0.0), UE_DOUBLE_TWO_PI)));
		Each->SetScalarParameterValue(TEXT("Flap"), static_cast<float>(0.42 * FMath::Sin(Beat * UE_DOUBLE_PI / (bCalf ? 3.0 : 4.0) + (bCalf ? 1.0 : 0.0)) - 0.05));
		Each->SetScalarParameterValue(TEXT("Turn"), 1.f);
	}
}

void UWhaleCaseComponent::AnimateExhibit(double Beat, double Open)
{
	Still->SetRelativeRotation(GetStanding());
	for (USceneComponent* Each : {static_cast<USceneComponent*>(Dome), static_cast<USceneComponent*>(Skin), static_cast<USceneComponent*>(Floor)})
	{
		Each->SetVisibility(false);
	}
	for (USceneComponent* Beam : Beams)
	{
		Beam->SetVisibility(false, true);
	}
	for (UStaticMeshComponent* Bubble : Bubbles)
	{
		Bubble->SetVisibility(false);
	}
	Life->SetVisibility(false, true);
	for (int32 Index = 0; Index < Whales.Num(); ++Index)
	{
		const bool bCalf = Index > 0;
		const FWhale& Whale = Whales[Index];
		const double Bob = 2.0 * FMath::Sin(Turned * 0.7 + Index * 1.7);
		Whale.Pivot->SetVisibility(Open > 0, true);
		Whale.Pivot->SetRelativeLocation((bCalf ? CalfPlace : MotherPlace) + FVector(0, 0, Bob));
		Whale.Pivot->SetRelativeRotation(FRotator(bCalf ? 8.0 : 14.0, 90.0, 6.0));	// 옆모습이 보이게 옆을 보고 살짝 솟구친다.
		SetSize(Whale.Pivot, (bCalf ? 0.34 : 0.8) * Smooth(0.0, 0.8, Open));
		Swim(Whale, bCalf, Beat);
	}
}

FBox UWhaleCaseComponent::GetExhibitBox(const FQuat& Turn) const
{
	FBox Box = Super::GetExhibitBox(Turn);
	for (const FWhale& Whale : Whales)
	{
		for (const USceneComponent* Skinned : Whale.Pivot->GetAttachChildren())
		{
			Box += GetPieceBox(*CastChecked<UStaticMeshComponent>(Skinned), Turn);
		}
	}
	return Box;
}

void UWhaleCaseComponent::UpdateWhales(double Beat, double Come)
{
	for (int32 Index = 0; Index < Whales.Num(); ++Index)
	{
		// 새끼는 어미의 뒤 안쪽에서 조금 낮게 따라간다.
		const bool bCalf = Index > 0;
		const FWhale& Whale = Whales[Index];
		const double Turn = Turned * WhaleSpeed + 2.75 - (bCalf ? 0.62 : 0.0);
		const double Radius = (bCalf ? 146.0 : 158.0) + (1.0 - Come) * 380.0;
		const auto GetPlace = [&](double Ahead)
		{
			return GetPath(Turn + Ahead, Radius) - FVector(0, 0, bCalf ? 20.0 - 6.0 * FMath::Sin((Turned + Ahead * 5.0) * 0.7) : 0.0);
		};
		Whale.Pivot->SetRelativeLocation(GetPlace(0));
		const double Lean = 9.0 + 5.0 * FMath::Sin(Turned * 0.4 + Index);
		Whale.Pivot->SetRelativeRotation(FRotationMatrix::MakeFromXZ(GetPlace(0.04) - GetPlace(0), FVector::UpVector).ToQuat() * FRotator(0, 0, Lean).Quaternion());
		SetSize(Whale.Pivot, bCalf ? 0.56 : 1.5);
		Swim(Whale, bCalf, Beat);
	}
}

void UWhaleCaseComponent::UpdateFriends(double Beat, double Come)
{
	for (int32 Index = 0; Index < School.Num(); ++Index)
	{
		// 세 떼가 고래와 반대쪽으로 돈다.
		const int32 Flock = Index % 3;
		const double Turn = -Turned * (0.34 + Flock * 0.05) + Flock * 2.1 + Scatter(Index, 12.9898) * 0.75;
		const double Radius = 88.0 + Flock * 15.0 + Scatter(Index, 78.233) * 20.0 + (1.0 - Come) * 300.0;
		const FVector Ahead(-FMath::Cos(Turn), FMath::Sin(Turn), 0.12 * FMath::Cos(Turned * 0.8 + Index));
		School[Index]->SetRelativeLocation(FVector(Radius * FMath::Sin(Turn), Radius * FMath::Cos(Turn), -34.0 + Flock * 36.0 + Scatter(Index, 39.42) * 20.0 + 6.0 * FMath::Sin(Turned * 0.8 + Index)));
		School[Index]->SetRelativeRotation(FRotationMatrix::MakeFromXZ(Ahead, FVector::UpVector).ToQuat() * FRotator(0, 11.0 * FMath::Sin(Beat * UE_DOUBLE_TWO_PI + Index), 0).Quaternion());
		SetSize(School[Index], (0.8 + 0.5 * Scatter(Index, 5.31)) * Come);
	}
	for (int32 Index = 0; Index < Jellies.Num(); ++Index)
	{
		const double Turn = Index * 2.2 + Turned * 0.035;
		const double Radius = 190.0 + Index * 20.0;
		const double Pulse = FMath::Sin(Beat * UE_DOUBLE_PI + Index * 1.4);
		const double Size = (1.7 + Index % 2 * 0.8) * Come;
		Jellies[Index]->SetRelativeLocation(FVector(Radius * FMath::Sin(Turn), Radius * FMath::Cos(Turn), 60.0 - Index * 30.0 + 14.0 * FMath::Sin(Turned * 0.3 + Index)));
		Jellies[Index]->SetRelativeRotation(FRotator(7.0 * FMath::Sin(Turned * 0.4 + Index), 0, 0));
		Jellies[Index]->SetRelativeScale3D(FVector(1.0 - 0.09 * Pulse, 1.0 - 0.09 * Pulse, 1.0 + 0.12 * Pulse) * FMath::Max(Size, 0.001));
	}
	const auto GetPlace = [this](double Time)
	{
		const double Turn = Time * WhaleSpeed + 2.75 + UE_DOUBLE_PI;
		return FVector(104.0 * FMath::Sin(Turn), 118.0 * FMath::Cos(Turn), 58.0 + 10.0 * FMath::Sin(Time * 0.3));
	};
	TurtlePivot->SetRelativeLocation(GetPlace(Turned));
	TurtlePivot->SetRelativeRotation(FRotationMatrix::MakeFromXZ(GetPlace(Turned + 0.3) - GetPlace(Turned), FVector::UpVector).ToQuat() * FRotator(0, 0, 9.0 * FMath::Sin(Turned * 0.9)).Quaternion());
	SetSize(TurtlePivot, 2.1 * Come);
}

void UWhaleCaseComponent::UpdateBubbles(double Come)
{
	for (int32 Index = 0; Index < Bubbles.Num(); ++Index)
	{
		double Share;
		FVector Place;
		double Size;
		if (Index < NumRising)
		{
			Share = FMath::Frac(Turned / RiseSeconds + Index * 0.618);
			const double Way = Index * 2.4;
			Place = FVector(36.0 * FMath::Sin(Way), 58.0 * FMath::Cos(Way), 20.0 * FMath::Sin(Index * 1.0) + 130.0 * Share) + FVector(FMath::Cos(Share * 14.0 + Index), FMath::Sin(Share * 16.0 + Index), 0) * 3.0;
			Size = 0.7 + Index % 4 * 0.45;
		}
		else
		{
			// 어미 고래가 가끔 숨구멍에서 방울을 한꺼번에 뿜는다. 뿜은 자리에서 그대로 떠오른다.
			const int32 Order = Index - NumRising;
			const double Time = Turned - 4.0 - Order * 0.07;
			const double Age = Time < 0 ? 0 : FMath::Fmod(Time, BlowSeconds);
			const double Born = Turned - Age;
			Share = FMath::Clamp(Age / 4.0, 0.0, 1.0);
			Place = GetPath(Born * WhaleSpeed + 2.75 + 0.27, 158.0) + FVector(0, 0, 20.0);
			Place += FVector(FMath::Sin(Index * 7.1), FMath::Sin(Index * 3.3), 0) * (5.0 + 14.0 * Share) + FVector(0, 0, 95.0 * Share + 12.0 * FMath::Sin(Index * 5.7));
			Size = Time < 0 ? 0.0 : 0.7 + (Index * 7 % 11) * 0.2;
		}
		Size *= Come * FMath::Clamp(FMath::Min(Share * 10.0, (1.0 - Share) * 8.0), 0.0, 1.0);
		Bubbles[Index]->SetVisibility(Size > 0.01);
		Bubbles[Index]->SetRelativeLocation(Place);
		Bubbles[Index]->SetRelativeScale3D(FVector(FMath::Max(Size, 0.001) * ReefClumps::MeshScale));
	}
}
