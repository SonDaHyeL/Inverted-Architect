#include "Game/GardenComponent.h"

#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"

namespace
{
	enum class EGardenMechanism : uint8
	{
		Sprouts,		// 물방울마다 고개를 까딱이는 새싹
		Mushrooms,		// 통통 튀는 버섯
		Tulips,			// 차례로 벌어지는 튤립
		Ferns,			// 바람에 말렸다 풀리는 고사리
		Butterflies,	// 둥글게 나는 나비
		Sunflower		// 구멍을 감싼 해바라기
	};

	/** EGardenMechanism 순서. */
	const FCubeMechanismInfo Infos[] = {
		{TEXT("Seed"), TEXT("SM_Garden_PartSeed"), TEXT("Drops")},
		{TEXT("Mushroom"), TEXT("SM_Garden_PartMushroom"), TEXT("Bounce")},
		{TEXT("Tulip"), TEXT("SM_Garden_PartTulip"), TEXT("Petals")},
		{TEXT("Fern"), TEXT("SM_Garden_PartFern"), TEXT("Breeze")},
		{TEXT("Chrysalis"), TEXT("SM_Garden_PartChrysalis"), TEXT("Flutter")},
		{TEXT("Sunflower"), TEXT("SM_Garden_PartSunflower"), TEXT("Song")}
	};
	const TCHAR* const PieceNames[] = {TEXT("Grass"), TEXT("Daisies"), TEXT("DaisyHearts"), TEXT("Pebbles"), TEXT("Sprout"), TEXT("MushroomStem"), TEXT("MushroomCap"), TEXT("MushroomDots"),
		TEXT("TulipStem"), TEXT("TulipBloom"), TEXT("Frond"), TEXT("ButterflyBody"), TEXT("ButterflyWing"), TEXT("ButterflyMark"), TEXT("SunPetal"), TEXT("SunDisc"),
		TEXT("TallStem"), TEXT("TallHeart"), TEXT("TallPetals")};
	constexpr double BeatSeconds = 60.0 / 104.0;	// Tools/make_garden_music.js의 BPM
	constexpr double BarBeats = 4.0;
	/** 한 마디 안에서 물방울이 떨어지는 박자. Tools/make_garden_music.js와 같다. */
	constexpr double DropBeats[] = {0, 0.75, 1.5, 2.5, 3.25};

	constexpr int32 NumSprouts = 12;
	constexpr int32 NumMushrooms = 8;
	constexpr int32 NumTulips = 7;
	constexpr int32 NumFronds = 6;
	constexpr int32 NumButterflies = 5;
	constexpr int32 ButterflyPieces = 5;
	constexpr int32 NumPetals = 14;			// 한 겹의 꽃잎 수
	constexpr double StemLength = 8.0;		// 튤립의 뿌리에서 꽃까지

	constexpr double HalfCell = 10.0;
	constexpr double PlantReach = 6.0;		// 뿌리에서 포기의 가운데까지
	constexpr float ShrinkSpeed = 5.f;		// 물이 닿을 때 움츠리는 빠르기
	constexpr float RegrowSpeed = 1.4f;

	constexpr double SoilHeight = 6.4;		// 꼭대기 면에서 온실의 흙까지. Tools/make_garden_meshes.js의 CaseSoil과 같다.
	constexpr double TallLength = 34.0;		// 해바라기의 뿌리에서 목까지
	constexpr int32 NumBedTulips = 10;
	constexpr int32 NumFlying = 3;
	constexpr float SunIntensity = 26.f;

	const FLinearColor GrassColor(0.06f, 0.2f, 0.025f);
	const FLinearColor StemColor(0.07f, 0.24f, 0.035f);
	const FLinearColor SproutColor(0.2f, 0.46f, 0.06f);
	const FLinearColor FernColor(0.03f, 0.2f, 0.07f);
	const FLinearColor PebbleColor(0.36f, 0.33f, 0.28f);
	const FLinearColor DaisyColor(0.85f, 0.83f, 0.76f);
	const FLinearColor YolkColor(0.9f, 0.48f, 0.04f);
	const FLinearColor CapColors[] = {{0.62f, 0.05f, 0.025f}, {0.72f, 0.24f, 0.05f}};
	const FLinearColor CreamColor(0.78f, 0.68f, 0.52f);
	const FLinearColor TulipColors[] = {{0.78f, 0.1f, 0.16f}, {0.9f, 0.5f, 0.08f}, {0.8f, 0.24f, 0.42f}, {0.45f, 0.12f, 0.5f}};
	const FLinearColor WingColors[] = {{0.9f, 0.32f, 0.04f}, {0.12f, 0.4f, 0.75f}, {0.85f, 0.62f, 0.12f}, {0.6f, 0.2f, 0.6f}, {0.8f, 0.78f, 0.7f}};
	const FLinearColor InkColor(0.03f, 0.02f, 0.015f);
	const FLinearColor PetalColor(0.95f, 0.5f, 0.02f);
	const FLinearColor InnerPetalColor(0.9f, 0.32f, 0.01f);
	const FLinearColor HeartColor(0.1f, 0.04f, 0.012f);
	const FPuzzleFinish LeafFinish{0.f, 0.62f, 0.04f};
	const FPuzzleFinish PetalFinish{0.f, 0.5f, 0.06f};
	const FPuzzleFinish StoneFinish{0.f, 0.8f, 0.02f};

	/** 울린 뒤 Seconds가 지났을 때 남은 떨림. */
	double Ring(double Seconds, double Decay)
	{
		return Seconds < 0 ? 0 : FMath::Exp(-Seconds * Decay);
	}

	/** Length박마다 되풀이되는 At박째 이후로 흐른 박자 수. */
	double Since(double Beat, double At, double Length)
	{
		return FMath::Frac((Beat - At) / Length) * Length;
	}

	FVector Around(double Radius, double Degrees)
	{
		return FRotator(0, Degrees, 0).RotateVector(FVector(Radius, 0, 0));
	}
}

UGardenComponent::UGardenComponent()
{
	LoadAssets(TEXT("Garden"), Infos, PieceNames, BeatSeconds);
}

void UGardenComponent::AddButterfly(FMechanism& Mechanism, const FLinearColor& Color)
{
	AddPiece(Mechanism, TEXT("ButterflyBody"), FVector::ZeroVector, InkColor, true, PetalFinish);
	for (int32 Side = 0; Side < 2; ++Side)
	{
		AddPiece(Mechanism, TEXT("ButterflyWing"), FVector::ZeroVector, InkColor, true, PetalFinish);
		AddPiece(Mechanism, TEXT("ButterflyMark"), FVector::ZeroVector, Color, true, PetalFinish);
	}
}

void UGardenComponent::PoseButterfly(const TArray<UStaticMeshComponent*>& Movers, int32 First, const FVector& Location, const FQuat& Heading, double Size, double Flap)
{
	for (int32 Piece = 0; Piece < ButterflyPieces; ++Piece)
	{
		// 몸통 다음에 한쪽 날개와 무늬, 반대쪽 날개와 무늬가 온다. 날개는 몸통을 축으로 젖혀진다.
		const double Side = Piece == 0 ? 0 : Piece < 3 ? -1.0 : 1.0;
		Movers[First + Piece]->SetRelativeLocationAndRotation(Location, Heading * FQuat(FVector::XAxisVector, FMath::DegreesToRadians(Flap * Side)));
		Movers[First + Piece]->SetRelativeScale3D(FVector(1, Side > 0 ? -1 : 1, 1) * Size);
	}
}

void UGardenComponent::BuildMechanism(int32 Index, FMechanism& Mechanism)
{
	const auto AddAround = [this, &Mechanism](const TCHAR* Piece, int32 Each, int32 Count, double Radius, const FLinearColor& Color, const FPuzzleFinish& Finish)
	{
		const double Degrees = 360.0 * Each / Count - 90.0;	// 첫째가 위에 온다.
		AddPiece(Mechanism, Piece, Around(Radius, Degrees), Color, true, Finish)->SetRelativeRotation(FRotator(0, Degrees, 0));
	};

	// 어느 면이든 먼저 풀밭이 된다. 돌려 놓아 면마다 달라 보이게 한다.
	const FRotator Turned(0, 90.0 * Index, 0);
	AddPiece(Mechanism, TEXT("Grass"), FVector::ZeroVector, GrassColor, false, LeafFinish)->SetRelativeRotation(Turned);
	AddPiece(Mechanism, TEXT("Daisies"), FVector::ZeroVector, DaisyColor, false, PetalFinish)->SetRelativeRotation(Turned);
	AddPiece(Mechanism, TEXT("DaisyHearts"), FVector::ZeroVector, YolkColor, false, PetalFinish)->SetRelativeRotation(Turned);

	const EGardenMechanism Kind = static_cast<EGardenMechanism>(Index);
	if (Kind != EGardenMechanism::Sunflower)
	{
		AddPiece(Mechanism, TEXT("Pebbles"), FVector::ZeroVector, PebbleColor, false, StoneFinish);
	}
	switch (Kind)
	{
	case EGardenMechanism::Sprouts:
		for (int32 Sprout = 0; Sprout < NumSprouts; ++Sprout)
		{
			AddAround(TEXT("Sprout"), Sprout, NumSprouts, 12.4, SproutColor, LeafFinish);
		}
		break;
	case EGardenMechanism::Mushrooms:
		for (int32 Mushroom = 0; Mushroom < NumMushrooms; ++Mushroom)
		{
			AddAround(TEXT("MushroomStem"), Mushroom, NumMushrooms, 12.6, CreamColor, PetalFinish);
			AddAround(TEXT("MushroomCap"), Mushroom, NumMushrooms, 12.6, CapColors[Mushroom % 2], PetalFinish);
			AddAround(TEXT("MushroomDots"), Mushroom, NumMushrooms, 12.6, CreamColor, PetalFinish);
		}
		break;
	case EGardenMechanism::Tulips:
		for (int32 Tulip = 0; Tulip < NumTulips; ++Tulip)
		{
			AddAround(TEXT("TulipStem"), Tulip, NumTulips, 12.2, StemColor, LeafFinish);
			AddAround(TEXT("TulipBloom"), Tulip, NumTulips, 12.2 + StemLength, TulipColors[Tulip % UE_ARRAY_COUNT(TulipColors)], PetalFinish);
		}
		break;
	case EGardenMechanism::Ferns:
		for (int32 Frond = 0; Frond < NumFronds; ++Frond)
		{
			AddAround(TEXT("Frond"), Frond, NumFronds, 12, FernColor, LeafFinish);
		}
		break;
	case EGardenMechanism::Butterflies:
		for (int32 Butterfly = 0; Butterfly < NumButterflies; ++Butterfly)
		{
			AddButterfly(Mechanism, WingColors[Butterfly]);
		}
		break;
	case EGardenMechanism::Sunflower:
	{
		for (int32 Petal = 0; Petal < NumPetals * 2; ++Petal)
		{
			AddAround(TEXT("SunPetal"), Petal, NumPetals * 2, 12.6, Petal % 2 ? InnerPetalColor : PetalColor, PetalFinish);
		}
		AddPiece(Mechanism, TEXT("SunDisc"), FVector::ZeroVector, HeartColor, false, LeafFinish);

		// 여기부터 AnimateMeadow의 순서와 같다.
		AddPiece(Mechanism, TEXT("TallStem"), FVector::ZeroVector, StemColor, true, LeafFinish);
		AddPiece(Mechanism, TEXT("TallHeart"), FVector::ZeroVector, HeartColor, true, LeafFinish);
		AddPiece(Mechanism, TEXT("TallPetals"), FVector::ZeroVector, PetalColor, true, PetalFinish);
		for (int32 Tulip = 0; Tulip < NumBedTulips; ++Tulip)
		{
			AddPiece(Mechanism, TEXT("TulipStem"), FVector::ZeroVector, StemColor, true, LeafFinish);
			AddPiece(Mechanism, TEXT("TulipBloom"), FVector::ZeroVector, TulipColors[Tulip % UE_ARRAY_COUNT(TulipColors)], true, PetalFinish);
		}
		for (int32 Piece = NumPetals * 2; Piece < Mechanism.Movers.Num(); ++Piece)
		{
			Mechanism.Movers[Piece]->SetCastShadow(true);
		}
		for (int32 Butterfly = 0; Butterfly < NumFlying; ++Butterfly)
		{
			AddButterfly(Mechanism, WingColors[Butterfly]);
		}
		SunLight = NewObject<UPointLightComponent>(GetOwner());
		SunLight->SetMobility(EComponentMobility::Movable);
		SunLight->SetupAttachment(Mechanism.Root);
		SunLight->SetRelativeLocation(FVector(-34, 46, 74));
		SunLight->SetAttenuationRadius(170);
		SunLight->SetCastShadows(false);
		SunLight->SetLightColor(FLinearColor(1.f, 0.84f, 0.6f));
		SunLight->SetIntensity(0);
		SunLight->RegisterComponent();
		break;
	}
	}
}

double UGardenComponent::StayDry(int32 Index, const FMechanism& Mechanism, int32 Plant, const FVector& Place)
{
	TArray<float>& Plants = Shrunk.FindOrAdd(Index);
	if (Plants.Num() <= Plant)
	{
		Plants.SetNumZeroed(Plant + 1);
	}
	const FTransform Root = Mechanism.Root->GetRelativeTransform();
	const bool bWet = WetCells.ContainsByPredicate([&Root, &Place](const FVector& Cell)
	{
		const FVector Local = Root.InverseTransformPositionNoScale(Cell);
		return FMath::Abs(Local.Z - HalfCell) < HalfCell * 0.5 && FMath::Max(FMath::Abs(Local.X - Place.X), FMath::Abs(Local.Y - Place.Y)) < HalfCell * 0.95;
	});
	Plants[Plant] = FMath::FInterpConstantTo(Plants[Plant], bWet ? 1.f : 0.f, GetWorld()->GetDeltaSeconds(), bWet ? ShrinkSpeed : RegrowSpeed);
	return 1.0 - FMath::SmoothStep(0.f, 1.f, Plants[Plant]);
}

void UGardenComponent::ShrinkWetPlants(int32 Index, const FMechanism& Mechanism, int32 NumPlants, int32 NumPieces, double RootRadius)
{
	for (int32 Plant = 0; Plant < NumPlants; ++Plant)
	{
		const double Degrees = 360.0 * Plant / NumPlants - 90.0;
		const double Size = FMath::Max(StayDry(Index, Mechanism, Plant, Around(RootRadius + PlantReach, Degrees)), 0.01);
		const FVector PlantRoot = Around(RootRadius, Degrees);
		for (int32 Piece = 0; Piece < NumPieces; ++Piece)
		{
			UStaticMeshComponent* Mesh = Mechanism.Movers[Plant * NumPieces + Piece];
			Mesh->SetRelativeLocation(PlantRoot + (Mesh->GetRelativeLocation() - PlantRoot) * Size);
			Mesh->SetRelativeScale3D(Mesh->GetRelativeScale3D() * Size);
		}
	}
}

double UGardenComponent::GetSpinDegrees(int32 Index, double Beat) const
{
	switch (static_cast<EGardenMechanism>(Index))
	{
	case EGardenMechanism::Mushrooms: return 14.0 * FMath::Sin(Beat * UE_DOUBLE_PI * 0.5);
	case EGardenMechanism::Tulips: return 10.0 * FMath::Sin(Beat * UE_DOUBLE_PI * 0.25);
	case EGardenMechanism::Ferns: return 24.0 * FMath::Sin(Beat * UE_DOUBLE_PI / BarBeats);
	case EGardenMechanism::Sunflower: return 8.0 * FMath::Sin(Beat * UE_DOUBLE_PI / BarBeats);
	default: return 0;
	}
}

void UGardenComponent::Animate(int32 Index, FMechanism& Mechanism, double Beat)
{
	const TArray<UStaticMeshComponent*>& Movers = Mechanism.Movers;
	switch (static_cast<EGardenMechanism>(Index))
	{
	case EGardenMechanism::Sprouts:
		for (int32 Sprout = 0; Sprout < NumSprouts; ++Sprout)
		{
			// 물방울이 차례로 새싹을 두드린다.
			const double Time = Since(Beat, DropBeats[Sprout % UE_ARRAY_COUNT(DropBeats)], BarBeats) * BeatSeconds;
			const double Nod = 13.0 * Ring(Time, 3.2) * FMath::Sin(Time * 13.0) + 3.0 * FMath::Sin(Beat * 0.9 + Sprout);
			Movers[Sprout]->SetRelativeRotation(FRotator(0, 360.0 * Sprout / NumSprouts - 90.0 + Nod, 0));
			Movers[Sprout]->SetRelativeScale3D(FVector((Sprout % 2 ? 0.95 : 1.18) + 0.08 * Ring(Time, 5.0)));
			SetColor(Movers[Sprout], SproutColor * static_cast<float>(1.0 + 1.2 * Ring(Time, 5.0)));
		}
		ShrinkWetPlants(Index, Mechanism, NumSprouts, 1, 12.4);
		break;

	case EGardenMechanism::Mushrooms:
		for (int32 Mushroom = 0; Mushroom < NumMushrooms; ++Mushroom)
		{
			// 큰 것은 첫째와 셋째 박에, 작은 것은 둘째와 넷째 박에 눌렸다 튀어 오른다.
			const double Time = Since(Beat, Mushroom % 2, 2.0) * BeatSeconds;
			const double Hop = 0.16 * Ring(Time, 6.0) * FMath::Sin(Time * 24.0);
			const double Size = Mushroom % 2 ? 0.95 : 1.3;
			for (int32 Piece = 0; Piece < 3; ++Piece)
			{
				Movers[Mushroom * 3 + Piece]->SetRelativeScale3D(FVector(1.0 + Hop, 1.0 - Hop * 0.7, 1) * FVector(Size, Size, 1));
			}
		}
		ShrinkWetPlants(Index, Mechanism, NumMushrooms, 3, 12.6);
		break;

	case EGardenMechanism::Tulips:
		for (int32 Tulip = 0; Tulip < NumTulips; ++Tulip)
		{
			// 하프를 따라 한 송이씩 벌어졌다 오므린다.
			const double Bloom = FMath::Pow(0.5 + 0.5 * FMath::Cos((Beat / BarBeats - static_cast<double>(Tulip) / NumTulips) * UE_DOUBLE_TWO_PI), 2.0);
			const double Degrees = 360.0 * Tulip / NumTulips - 90.0 + 4.0 * FMath::Sin(Beat * 0.8 + Tulip * 1.9);
			Movers[Tulip * 2]->SetRelativeRotation(FRotator(0, Degrees, 0));
			Movers[Tulip * 2]->SetRelativeScale3D(FVector::OneVector);
			Movers[Tulip * 2 + 1]->SetRelativeLocationAndRotation(Around(12.2, 360.0 * Tulip / NumTulips - 90.0) + Around(StemLength, Degrees), FRotator(0, Degrees, 0));
			Movers[Tulip * 2 + 1]->SetRelativeScale3D(FVector(1.12 - 0.08 * Bloom, 0.95 + 0.5 * Bloom, 1.0));
		}
		ShrinkWetPlants(Index, Mechanism, NumTulips, 2, 12.2);
		break;

	case EGardenMechanism::Ferns:
		for (int32 Frond = 0; Frond < NumFronds; ++Frond)
		{
			// 마디마다 부는 바람에 몸을 맡긴다.
			const double Sway = FMath::Sin((Beat / BarBeats - 0.07 * Frond) * UE_DOUBLE_TWO_PI);
			Movers[Frond]->SetRelativeRotation(FRotator(0, 360.0 * Frond / NumFronds - 90.0 + 9.0 * Sway, 0));
			Movers[Frond]->SetRelativeScale3D(FVector(0.97 + 0.05 * Sway, 1.05 - 0.09 * Sway, 1));
		}
		ShrinkWetPlants(Index, Mechanism, NumFronds, 1, 12);
		break;

	case EGardenMechanism::Butterflies:
		for (int32 Butterfly = 0; Butterfly < NumButterflies; ++Butterfly)
		{
			const double Degrees = 360.0 * Butterfly / NumButterflies + Beat * 11.0;
			const double Radius = 20.4 + 1.6 * FMath::Sin(Beat * 0.9 + Butterfly * 2.1);
			// 반 박마다 한 번 젓는다. 지나가는 부품에 닿지 않게 낮게 편다.
			const double Flap = 16.0 + 14.0 * FMath::Sin((Beat * 2.0 + Butterfly * 0.3) * UE_DOUBLE_TWO_PI);
			// 물 위에서는 더 높이 난다.
			const FVector Place = Around(Radius, Degrees);
			const double Height = 1.9 + 4.0 * (1.0 - StayDry(Index, Mechanism, Butterfly, Place));
			PoseButterfly(Movers, Butterfly * ButterflyPieces, Place + FVector(0, 0, Height), FRotator(0, Degrees + 90.0 + 12.0 * FMath::Sin(Beat * 1.3 + Butterfly), 0).Quaternion(), 0.92, Flap);
		}
		break;

	case EGardenMechanism::Sunflower:
		for (int32 Petal = 0; Petal < NumPetals * 2; ++Petal)
		{
			// 해를 따라 도는 물결이 한 마디에 한 바퀴 돈다.
			const double Wave = FMath::Cos((Beat / BarBeats - static_cast<double>(Petal) / (NumPetals * 2)) * UE_DOUBLE_TWO_PI);
			const bool bInner = Petal % 2 != 0;
			Movers[Petal]->SetRelativeScale3D(FVector((bInner ? 0.86 : 0.97) + 0.06 * Wave, 1, bInner ? 0.6 : 1.0));
			SetColor(Movers[Petal], (bInner ? InnerPetalColor : PetalColor) * static_cast<float>(1.0 + 0.45 * FMath::Max(Wave, 0.0)));
		}
		AnimateMeadow(Movers, NumPetals * 2, Beat);
		break;
	}
}

void UGardenComponent::AnimateMeadow(const TArray<UStaticMeshComponent*>& Movers, int32 First, double Beat)
{
	// 흙이 깔리면(넷째) 싹이 돋고, 지붕이 열리면 활짝 자란다.
	const double Sprouted = FMath::SmoothStep(0.0, 1.0, FMath::Clamp(CaseSteps - 4.0, 0.0, 1.0));
	const double Grown = FMath::SmoothStep(0.15, 1.0, Open);
	for (int32 Piece = First; Piece < Movers.Num(); ++Piece)
	{
		Movers[Piece]->SetVisibility(Sprouted > 0);
	}
	SunLight->SetIntensity(SunIntensity * Grown);
	if (Sprouted <= 0)
	{
		return;
	}

	const double Tall = Sprouted * FMath::Lerp(0.5, 1.22, Grown);
	const FQuat Sway = FQuat(FVector::YAxisVector, FMath::DegreesToRadians(3.0 * FMath::Sin(Beat * UE_DOUBLE_PI / BarBeats)));
	const FVector Root(0, 0, SoilHeight);
	Movers[First]->SetRelativeLocationAndRotation(Root, Sway);
	Movers[First]->SetRelativeScale3D(FVector(FMath::Lerp(0.6, 1.0, Grown), FMath::Lerp(0.6, 1.0, Grown), 1) * FVector(Sprouted, Sprouted, Tall));
	for (const int32 Piece : {First + 1, First + 2})
	{
		// 꽃송이는 박자에 맞춰 고개를 갸웃거린다.
		const FQuat Tilt = Sway * FQuat(FVector::YAxisVector, FMath::DegreesToRadians(7.0 * FMath::Sin(Beat * UE_DOUBLE_PI * 0.5))) * FQuat(FVector::XAxisVector, FMath::DegreesToRadians(14.0));
		Movers[Piece]->SetRelativeLocationAndRotation(Root + Sway.RotateVector(FVector(0, 0, TallLength * Tall)), Tilt);
		Movers[Piece]->SetRelativeScale3D(FVector(Sprouted * FMath::Lerp(Piece == First + 1 ? 0.5 : 0.3, 1.1, Grown)));
	}
	for (int32 Tulip = 0; Tulip < NumBedTulips; ++Tulip)
	{
		// 해바라기의 앞을 가리지 않게 둘러선다. 누운 꽃을 세워서 쓴다.
		const double Degrees = 36.0 * Tulip + 11.0 * FMath::Sin(Tulip * 2.7);
		const double Size = Sprouted * (1.0 + 0.3 * FMath::Sin(Tulip * 1.9)) * FMath::Lerp(0.55, 1.25, Grown);
		const FVector At = Around(20.0 + 4.5 * FMath::Sin(Tulip * 3.1), Degrees) + Root;
		const FQuat Lean = FRotator(0, Degrees, 0).Quaternion() * FQuat(FRotator(82.0 + 4.0 * FMath::Sin(Beat * 0.8 + Tulip), 0, 0));
		Movers[First + 3 + Tulip * 2]->SetRelativeLocationAndRotation(At, Lean);
		Movers[First + 3 + Tulip * 2]->SetRelativeScale3D(FVector(Size));
		Movers[First + 4 + Tulip * 2]->SetRelativeLocationAndRotation(At + Lean.RotateVector(FVector(StemLength * Size, 0, 0)), Lean);
		Movers[First + 4 + Tulip * 2]->SetRelativeScale3D(FVector(Size, Size, Size * 2.2));	// 납작한 꽃을 도로 부풀린다.
	}
	for (int32 Butterfly = 0; Butterfly < NumFlying; ++Butterfly)
	{
		// 온실이 열리면 꽃밭 위로 날아오른다.
		const double Along = Beat * (9.0 + 2.0 * Butterfly) + 120.0 * Butterfly;
		const double Radius = FMath::Lerp(14.0, 36.0 + 6.0 * FMath::Sin(Beat * 0.35 + Butterfly * 2.0), Grown);
		const double Height = SoilHeight + FMath::Lerp(8.0, 30.0 + 9.0 * Butterfly + 6.0 * FMath::Sin(Beat * 0.5 + Butterfly), Grown);
		const FQuat Heading = FRotator(12.0 * FMath::Cos(Beat * 0.5 + Butterfly), Along + 90.0, 0).Quaternion();
		PoseButterfly(Movers, First + 3 + NumBedTulips * 2 + Butterfly * ButterflyPieces, Around(Radius, Along) + FVector(0, 0, Height), Heading, Sprouted * 1.1, 22.0 + 42.0 * FMath::Sin((Beat * 2.0 + Butterfly * 0.4) * UE_DOUBLE_TWO_PI));
	}
}
