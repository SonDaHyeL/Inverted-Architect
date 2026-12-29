#include "Game/WormholeCaseComponent.h"

#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Game/PuzzleVisuals.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
	constexpr double BobHeight = 2.0;
	constexpr double TurnSpeed = 16.0;		// 큐브가 1초에 도는 각도
	const FVector DiverPlace(34, -90, -18);
	const FVector DiverShoulder(0, -5.4, 4);	// 모델은 가져올 때 y가 뒤집힌다.
	const FVector PlanetPlace(-26, -66, 70);

	struct FRockPlace
	{
		const TCHAR* Mesh;
		FVector Location;
		double Size;
	};
	const FRockPlace RockPlaces[] = {
		{TEXT("SM_Wormhole_CaseRockA"), {8, 82, 60}, 1.0}, {TEXT("SM_Wormhole_CaseRockB"), {-8, 56, 88}, 0.6},
		{TEXT("SM_Wormhole_CaseRockB"), {18, 96, -34}, 1.05}, {TEXT("SM_Wormhole_CaseRockA"), {4, -104, 34}, 0.7}};

	constexpr double DomeStart = 40.0;		// 고리 안의 소용돌이에서 퍼져 나온다.
	constexpr double DomeRadius = 800.0;	// 물러난 카메라까지 감싼다.
	constexpr double IslandDepth = 120.0;
	constexpr int32 NumBeltRocks = 18;
	constexpr int32 NumStreaks = 36;
	constexpr double StreakSpan = 1100.0;	// 빛줄기가 지나는 길이
	constexpr double StreakSpeed = 1500.0;

	struct FPlanetPlace
	{
		FVector Location;
		double Size;
		FLinearColor Color;
		double Spin;
	};
	const FPlanetPlace PlanetPlaces[] = {
		{{-330, -300, -40}, 150.0, {0.1f, 0.34f, 0.5f}, 2.0}, {{-260, 330, -120}, 62.0, {0.62f, 0.2f, 0.3f}, -5.0}, {{-420, -120, 260}, 44.0, {0.5f, 0.42f, 0.7f}, 6.0}};
	const FLinearColor StreakColor(0.75f, 0.45f, 1.6f);
	const FLinearColor BeltColor(0.17f, 0.13f, 0.24f);
	const FLinearColor StoneColor(0.045f, 0.04f, 0.16f);
	const FLinearColor GoldColor(0.75f, 0.45f, 0.1f);
	const FLinearColor LampColor(0.05f, 0.75f, 0.38f);
	const FLinearColor ClampColor(0.66f, 0.58f, 0.74f);
	const FLinearColor SwirlColor(0.3f, 0.06f, 0.65f);
	const FLinearColor DiscColor(0.045f, 0.012f, 0.16f);
	const FLinearColor RibbonColor(0.24f, 0.05f, 0.5f);
	const FLinearColor RockColor(0.24f, 0.23f, 0.27f);
	const FLinearColor PlanetColor(0.85f, 0.36f, 0.14f);
	const FLinearColor PlanetRingColor(0.8f, 0.6f, 0.36f);
	const FLinearColor SuitColor(0.82f, 0.82f, 0.86f);
	const FLinearColor VisorColor(0.02f, 0.02f, 0.05f);
	const FLinearColor TrimColor(0.8f, 0.2f, 0.24f);
	const FPuzzleFinish StoneFinish{0.15f, 0.45f, 0.03f};
	const FPuzzleFinish GoldFinish{0.95f, 0.28f, 0.06f};
	const FPuzzleFinish PaintFinish{0.1f, 0.3f, 0.03f};
	const FPuzzleFinish SoftFinish{0.f, 0.85f, 0.03f};
	const FPuzzleFinish VisorFinish{0.4f, 0.08f, 0.f};
	const FPuzzleFinish GlowFinish{0.f, 0.3f, 1.2f};
	const FPuzzleFinish DiscFinish{0.f, 0.5f, 0.9f};

	/** 늘 같은 자리에서 나오는 0~1의 어지러운 값. */
	double Scatter(int32 Index, double Seed)
	{
		return FMath::Frac(FMath::Abs(FMath::Sin((Index + 1) * Seed) * 43758.5453));
	}
}

UWormholeCaseComponent::UWormholeCaseComponent()
{
	LoadMeshes({TEXT("SM_Wormhole_CaseRing"), TEXT("SM_Wormhole_CaseGold"), TEXT("SM_Wormhole_CaseLamps"), TEXT("SM_Wormhole_CaseClamps"), TEXT("SM_Wormhole_CaseTrim"), TEXT("SM_Wormhole_CaseBase"),
		TEXT("SM_Wormhole_CaseSwirl"), TEXT("SM_Wormhole_CaseDisc"), TEXT("SM_Wormhole_CaseRibbon"), TEXT("SM_Wormhole_CaseRockA"), TEXT("SM_Wormhole_CaseRockB"), TEXT("SM_Wormhole_CasePlanet"),
		TEXT("SM_Wormhole_CasePlanetRing"), TEXT("SM_Wormhole_CaseSuit"), TEXT("SM_Wormhole_CaseSuitArm"), TEXT("SM_Wormhole_CaseVisor"), TEXT("SM_Wormhole_CaseSuitTrim")});
	for (const TCHAR* Name : {TEXT("SM_Whale_SeaDome"), TEXT("SM_Ball"), TEXT("SM_Wormhole_CaseIsland"), TEXT("SM_Wormhole_CaseRockA"), TEXT("SM_Wormhole_CaseRockB"), TEXT("SM_Wormhole_CasePlanetRing"), TEXT("SM_Wormhole_CasePlanet")})
	{
		SkyMeshes.Add(Name, ConstructorHelpers::FObjectFinder<UStaticMesh>(*FString::Printf(TEXT("/Game/Meshes/%s.%s"), Name, Name)).Object);
	}
	for (const TCHAR* Name : {TEXT("M_Galaxy"), TEXT("M_Surface"), TEXT("M_Stone"), TEXT("M_Glow")})
	{
		SkyMaterials.Add(Name, ConstructorHelpers::FObjectFinder<UMaterialInterface>(*FString::Printf(TEXT("/Game/Materials/%s.%s"), Name, Name)).Object);
	}
}

void UWormholeCaseComponent::Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance)
{
	SetStanding(FVector(PuzzleDirToVector(Faces[TEXT("Lens")])), FVector(PuzzleDirToVector(Faces[TEXT("Crystal")])));

	Still = AddPivot(FVector::ZeroVector);
	AddPart(0, TEXT("SM_Wormhole_CaseBase"), Still, StoneColor, StoneFinish);
	AddPart(1, TEXT("SM_Wormhole_CaseClamps"), Still, ClampColor, PaintFinish);
	AddPart(1, TEXT("SM_Wormhole_CaseTrim"), Still, GoldColor, GoldFinish);
	AddPart(2, TEXT("SM_Wormhole_CaseRing"), Still, StoneColor, StoneFinish);
	AddPart(3, TEXT("SM_Wormhole_CaseGold"), Still, GoldColor, GoldFinish);
	Lamps = AddPart(3, TEXT("SM_Wormhole_CaseLamps"), Still, LampColor, GlowFinish);
	for (const FRockPlace& Place : RockPlaces)
	{
		Rocks.Add(AddPivot(Place.Location, FRotator::ZeroRotator, Still));
		SetSize(Rocks.Last(), Place.Size);
		AddPart(4, Place.Mesh, Rocks.Last(), RockColor, SoftFinish);
	}
	Planet = AddPivot(PlanetPlace, FRotator::ZeroRotator, Still);
	AddPart(4, TEXT("SM_Wormhole_CasePlanet"), Planet, PlanetColor, SoftFinish);
	AddPart(4, TEXT("SM_Wormhole_CasePlanetRing"), Planet, PlanetRingColor, SoftFinish);
	Diver = AddPivot(DiverPlace, FRotator::ZeroRotator, Still);
	AddPart(5, TEXT("SM_Wormhole_CaseSuit"), Diver, SuitColor, PaintFinish);
	AddPart(5, TEXT("SM_Wormhole_CaseVisor"), Diver, VisorColor, VisorFinish);
	AddPart(5, TEXT("SM_Wormhole_CaseSuitTrim"), Diver, TrimColor, PaintFinish);
	DiverArm = AddPivot(DiverShoulder, FRotator::ZeroRotator, Diver);
	AddPart(5, TEXT("SM_Wormhole_CaseSuitArm"), DiverArm, SuitColor, PaintFinish);

	// 소용돌이와 빛의 띠는 문이 열린 뒤에 자라난다.
	Swirl = AddPivot(FVector::ZeroVector, FRotator::ZeroRotator, Still);
	Arms = AddPart(5, TEXT("SM_Wormhole_CaseSwirl"), Swirl, SwirlColor, GlowFinish);
	UStaticMeshComponent* Disc = AddPart(5, TEXT("SM_Wormhole_CaseDisc"), Swirl, DiscColor, DiscFinish);
	Arms->SetCastShadow(false);
	Disc->SetCastShadow(false);
	for (int32 Index = 0; Index < 2; ++Index)
	{
		Ribbons.Add(AddPivot(FVector::ZeroVector, FRotator::ZeroRotator, Still));
		RibbonMeshes.Add(AddPart(5, TEXT("SM_Wormhole_CaseRibbon"), Ribbons.Last(), RibbonColor, GlowFinish));
		RibbonMeshes.Last()->SetCastShadow(false);
	}
	SwirlLight = PuzzleVisuals::AddLight(Still, FVector(34, 0, 0), FLinearColor(0.62f, 0.3f, 1.f), 110.f);
	CubeLight = PuzzleVisuals::AddLight(Still, FVector(90, 40, 50), FLinearColor(1.f, 0.92f, 0.85f), 130.f);	// 공방이 어두워져도 큐브의 앞면이 보이게 한다.
	BuildGalaxy();
	Animate(0, 0, 0);
}

void UWormholeCaseComponent::BuildGalaxy()
{
	const auto AddThing = [this](const TCHAR* Mesh, const TCHAR* Material, USceneComponent* Parent, const FLinearColor& Color, const FPuzzleFinish& Finish)
	{
		UStaticMeshComponent* Made = PuzzleVisuals::AddMesh(SkyMeshes[Mesh], Parent, FTransform::Identity, SkyMaterials[Material], Color, Finish);
		Made->SetCastShadow(false);
		return Made;
	};
	Dome = AddThing(TEXT("SM_Whale_SeaDome"), TEXT("M_Galaxy"), Still, FLinearColor::White, {});
	Island = AddThing(TEXT("SM_Wormhole_CaseIsland"), TEXT("M_Stone"), Still, BeltColor, SoftFinish);
	for (const FPlanetPlace& Place : PlanetPlaces)
	{
		Drifters.Add(AddPivot(Place.Location, FRotator(18, 0, 14), Still));
		AddThing(TEXT("SM_Ball"), TEXT("M_Stone"), Drifters.Last(), Place.Color, SoftFinish)->SetRelativeScale3D(FVector(Place.Size / 100.0));
	}
	// 가장 큰 행성에는 고리를 두른다. 작은 행성의 고리를 같은 비율로 키워 쓴다.
	const double RingScale = PlanetPlaces[0].Size / SkyMeshes[TEXT("SM_Wormhole_CasePlanet")]->GetBoundingBox().GetSize().X;
	AddThing(TEXT("SM_Wormhole_CasePlanetRing"), TEXT("M_Surface"), Drifters[0], FLinearColor(0.42f, 0.34f, 0.6f), SoftFinish)->SetRelativeScale3D(FVector(RingScale));
	for (int32 Index = 0; Index < NumBeltRocks; ++Index)
	{
		Drifters.Add(AddPivot(FVector::ZeroVector, FRotator::ZeroRotator, Still));
		const TCHAR* Mesh = Index % 2 ? TEXT("SM_Wormhole_CaseRockA") : TEXT("SM_Wormhole_CaseRockB");
		const double Size = 9.0 + 20.0 * FMath::Pow(Scatter(Index, 12.9898), 2.0);
		AddThing(Mesh, TEXT("M_Stone"), Drifters.Last(), BeltColor, SoftFinish)->SetRelativeScale3D(FVector(Size / SkyMeshes[Mesh]->GetBoundingBox().GetSize().X));
	}
	for (int32 Index = 0; Index < NumStreaks; ++Index)
	{
		Streaks.Add(AddThing(TEXT("SM_Ball"), TEXT("M_Glow"), Still, StreakColor, {}));
		Streaks.Last()->SetRelativeScale3D(FVector(1.5 + 1.2 * Scatter(Index, 3.7), 0.014, 0.014));
	}
	// 은하 쪽에서 드는 분홍빛과 반대쪽의 푸른빛
	const TTuple<FVector, FLinearColor> Places[] = {{FVector(120, 260, 230), FLinearColor(1.f, 0.62f, 0.82f)}, {FVector(230, -300, 40), FLinearColor(0.42f, 0.55f, 1.f)}};
	for (const TTuple<FVector, FLinearColor>& Place : Places)
	{
		SkyLights.Add(PuzzleVisuals::AddLight(Still, Place.Get<0>(), Place.Get<1>(), 1100.f));
		SkyLights.Last()->SetSpecularScale(0.35f);
	}
}

double UWormholeCaseComponent::GetRoomDim(double Open) const
{
	return 0.88 * Grow(Open, 0.1, 0.5);
}

double UWormholeCaseComponent::GetRoomAway(double Open) const
{
	return FMath::Clamp((Open - 0.2) / 0.5, 0.0, 1.0);
}

void UWormholeCaseComponent::AnimateGalaxy(double DeltaSeconds, double Open)
{
	Travelled = Open > 0 ? Travelled + DeltaSeconds : 0;
	const double Swallow = IsExhibit() ? 0.0 : Grow(Open, 0.15, 0.6);
	const double Arrive = IsExhibit() ? 0.0 : Grow(Open, 0.45, 0.55);
	Dome->SetVisibility(Swallow > 0);
	Dome->SetRelativeScale3D(FVector(FMath::Lerp(DomeStart, DomeRadius, FMath::Pow(Swallow, 3.0)) / 100.0));
	// 바위섬은 탁자가 사라진 자리로 떠오른다.
	Island->SetVisibility(Arrive > 0);
	Island->SetRelativeLocation(FVector(0, 0, -IslandDepth - 260.0 * (1.0 - Arrive)));
	Island->SetRelativeScale3D(FVector(0.2));	// 외장은 다섯 배로 저장한다.
	for (int32 Index = 0; Index < Drifters.Num(); ++Index)
	{
		USceneComponent* Drifter = Drifters[Index];
		Drifter->SetVisibility(Arrive > 0, true);
		SetSize(Drifter, Arrive);
		if (Index < UE_ARRAY_COUNT(PlanetPlaces))
		{
			Drifter->SetRelativeRotation(FRotator(18, 0, 14).Quaternion() * FRotator(0, PlanetPlaces[Index].Spin * Travelled, 0).Quaternion());
			continue;
		}
		// 바위들은 기울어진 띠를 이루어 고리의 뒤로 돈다. 앞을 지날 때는 낮게 돌아 큐브를 가리지 않는다.
		const double Turn = Travelled * 0.05 + UE_DOUBLE_TWO_PI * (Index + 0.6 * Scatter(Index, 78.233)) / NumBeltRocks;
		const double Radius = 215.0 + 70.0 * Scatter(Index, 39.42);
		Drifter->SetRelativeLocation(FVector(Radius * FMath::Cos(Turn), Radius * 1.25 * FMath::Sin(Turn), -Radius * 0.42 * FMath::Cos(Turn) - 20.0 + 40.0 * (Scatter(Index, 5.31) - 0.5)));
		Drifter->SetRelativeRotation(FRotator(Travelled * (6.0 + Index % 5), Travelled * 9.0 + Index * 50.0, 0));
	}
	// 건너가는 동안 빛줄기가 고리 안에서 카메라 쪽으로 쏟아진다.
	const double Rush = IsExhibit() || Open >= 1.0 ? 0.0 : FMath::Sin(UE_DOUBLE_PI * FMath::Clamp((Open - 0.12) / 0.76, 0.0, 1.0));
	for (int32 Index = 0; Index < Streaks.Num(); ++Index)
	{
		const double Along = FMath::Frac(Scatter(Index, 12.9898) + Travelled * StreakSpeed / StreakSpan);
		const double Angle = UE_DOUBLE_TWO_PI * Scatter(Index, 78.233);
		const double Radius = 58.0 + (70.0 + 190.0 * Scatter(Index, 39.42)) * Along;
		Streaks[Index]->SetVisibility(Rush > 0.01);
		Streaks[Index]->SetRelativeLocation(FVector(-420.0 + StreakSpan * Along, Radius * FMath::Cos(Angle), Radius * FMath::Sin(Angle)));
		PuzzleVisuals::SetColor(Streaks[Index], StreakColor * static_cast<float>(Rush * FMath::Sin(UE_DOUBLE_PI * Along)));
	}
	SkyLights[0]->SetIntensity(static_cast<float>(6500.0 * Arrive));
	SkyLights[1]->SetIntensity(static_cast<float>(4200.0 * Arrive));
}

void UWormholeCaseComponent::Animate(double DeltaSeconds, double Beat, double Open)
{
	const double Gate = Grow(Open, 0.0, 0.7);
	const double Flow = Grow(Open, 0.35, 0.6);
	Turned = Open > 0 ? Turned + TurnSpeed * Gate * DeltaSeconds : 0;
	Lift = Gate * BobHeight * FMath::Sin(Beat * UE_DOUBLE_PI * 0.25);
	const FQuat Spin = FQuat(FRotator(0, Turned, 0)) * FQuat(FRotator(8.0 * Gate, 0, 6.0 * Gate * FMath::Sin(Beat * UE_DOUBLE_PI / 8.0)));
	Tumble = GetStanding() * Spin * GetStanding().Inverse();
	Still->SetRelativeLocationAndRotation(Spin.Inverse().RotateVector(FVector(0, 0, -Lift)), Spin.Inverse());

	const float Pulse = static_cast<float>(FMath::Exp(-3.0 * FMath::Frac(Beat)));
	PuzzleVisuals::SetColor(Lamps, LampColor * static_cast<float>(0.4 + 0.3 * Gate + 0.6 * Pulse));
	Swirl->SetRelativeRotation(FRotator(0, 0, Beat * -16.0));
	SetSize(Swirl, Gate);
	Swirl->SetVisibility(Gate > 0, true);
	PuzzleVisuals::SetColor(Arms, SwirlColor * (0.8f + 0.35f * Pulse));
	for (int32 Index = 0; Index < Ribbons.Num(); ++Index)
	{
		const double Way = Index ? -1.0 : 1.0;
		Ribbons[Index]->SetRelativeRotation(FQuat(FRotator(-7.0, 0, 15.0 * Way)) * FQuat(FRotator(0, Way * Beat * 34.0 + 150.0 * Index, 0)));
		SetSize(Ribbons[Index], (Index ? 1.06 : 0.98) * Flow);
		Ribbons[Index]->SetVisibility(Flow > 0, true);
		PuzzleVisuals::SetColor(RibbonMeshes[Index], RibbonColor * static_cast<float>(0.75 + 0.25 * FMath::Sin(Beat * UE_DOUBLE_PI + Index)));
	}
	for (int32 Index = 0; Index < Rocks.Num(); ++Index)
	{
		Rocks[Index]->SetRelativeLocationAndRotation(RockPlaces[Index].Location + FVector(0, 0, 3.0 * FMath::Sin(Beat * 0.5 + Index * 1.9)), FRotator(Beat * (3.0 + Index), Beat * 5.0 + Index * 70.0, 0));
	}
	Planet->SetRelativeRotation(FRotator(0, Beat * 9.0, 0));
	// 우주인은 떠서 천천히 기우뚱거리고, 두 마디마다 손을 흔든다.
	Diver->SetRelativeLocationAndRotation(DiverPlace + FVector(0, 0, 3.5 * FMath::Sin(Beat * UE_DOUBLE_PI / 8.0)), FRotator(7.0 * FMath::Sin(Beat * 0.4), 14.0, -10.0 + 7.0 * FMath::Sin(Beat * 0.33 + 1.0)));
	const double Bar = FMath::Frac(Beat / 8.0) * 8.0;
	DiverArm->SetRelativeRotation(FRotator(0, 0, Open * 22.0 * FMath::SmoothStep(0.0, 0.5, Bar) * (1.0 - FMath::SmoothStep(4.5, 5.0, Bar)) * FMath::Sin(Beat * UE_DOUBLE_TWO_PI)));
	SwirlLight->SetIntensity(static_cast<float>(Gate) * (45.f + 15.f * Pulse));
	CubeLight->SetIntensity(static_cast<float>(40.0 * Gate));
	AnimateGalaxy(DeltaSeconds, Open);
}
