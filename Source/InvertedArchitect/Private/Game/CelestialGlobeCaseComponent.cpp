#include "Game/CelestialGlobeCaseComponent.h"

#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
	/** 바깥부터 안쪽까지. 고리마다 위아래의 축으로 바로 바깥 고리에 걸려 있다. */
	struct FGlobeRing
	{
		const TCHAR* Mesh;
		const TCHAR* Gems;
		double Lean;		// 바깥 고리에서 축이 돌아가 있는 각도
		double Start;		// 멈춰 있을 때 벌어진 각도
		double Speed;		// 초마다 도는 각도
		double Radius;		// 천체가 지나는 길
		double PlanetSpeed;
		double PlanetSize;
		FLinearColor PlanetColor;
	};
	const FGlobeRing Rings[] = {
		{TEXT("SM_Globe_RingOuter"), TEXT("SM_Globe_GemsOuter"), 0.0, 38.0, 11.0, 66.5, 17.0, 5.6, {1.f, 0.5f, 0.1f}},
		{TEXT("SM_Globe_RingMiddle"), TEXT("SM_Globe_GemsMiddle"), 90.0, 52.0, -15.0, 61.4, -23.0, 4.6, {0.45f, 0.6f, 1.f}},
		{TEXT("SM_Globe_RingInner"), TEXT("SM_Globe_GemsInner"), 90.0, 47.0, 20.0, 56.7, 31.0, 3.8, {0.3f, 1.f, 0.9f}}
	};
	constexpr int32 NumRings = UE_ARRAY_COUNT(Rings);

	// 큐브가 구르는 빠르기(초마다 도는 각도). 옆으로 돌면서 앞으로도 넘어가 여섯 면이 모두 보인다.
	constexpr double TumbleYaw = 13.0;
	constexpr double TumblePitch = 9.0;
	constexpr double AxisTilt = 23.4;		// 하늘이 도는 축
	constexpr double SkySpeed = 5.0;		// 초마다 도는 각도
	constexpr double SkyScale = 5.0;		// 별하늘 모델의 반지름은 100이다. 벽과 선반 바로 앞까지 펼친다.
	constexpr double SkyStart = 0.3;		// 큐브의 겉면에서 흩어지기 시작한다.
	constexpr float GlowIntensity = 2600.f;

	const FLinearColor BrassColor(0.85f, 0.5f, 0.15f);
	const FLinearColor DarkBrass(0.3f, 0.16f, 0.05f);
	const FLinearColor GemColor(1.f, 0.85f, 0.55f);
	const FLinearColor MapDark(0.2f, 0.19f, 0.2f);		// 아직 켜지지 않은 별자리
	const FLinearColor MapLit(0.75f, 0.62f, 0.36f);
	const FLinearColor SkyStarColor(6.f, 5.6f, 4.8f);
	const FLinearColor SkyLineColor(1.1f, 2.f, 4.2f);
	const FPuzzleFinish BrassFinish{0.95f, 0.24f, 0.03f};
	const FPuzzleFinish GemFinish{0.2f, 0.25f, 1.6f};
	const FPuzzleFinish MapFinish{0.6f, 0.3f, 0.9f};
	const FPuzzleFinish PlanetFinish{0.f, 0.3f, 5.f};

	void SetColor(UStaticMeshComponent* Mesh, const FLinearColor& Color)
	{
		CastChecked<UMaterialInstanceDynamic>(Mesh->GetMaterial(0))->SetVectorParameterValue(TEXT("Color"), Color);
	}

	/** 조각의 앞을 +X, 위를 +Z로 볼 때 이 방향에 있는 면의 이름. */
	const TCHAR* FaceName(const FVector& Out)
	{
		if (FMath::Abs(Out.X) > 0.5) return Out.X > 0 ? TEXT("SM_Globe_FaceFront") : TEXT("SM_Globe_FaceBack");
		if (FMath::Abs(Out.Y) > 0.5) return Out.Y > 0 ? TEXT("SM_Globe_FaceRight") : TEXT("SM_Globe_FaceLeft");
		return Out.Z > 0 ? TEXT("SM_Globe_FaceTop") : TEXT("SM_Globe_FaceBottom");
	}
}

UCelestialGlobeCaseComponent::UCelestialGlobeCaseComponent()
{
	const TCHAR* const Names[] = {TEXT("SM_Globe_CaseBase"), TEXT("SM_Globe_CaseStem"), TEXT("SM_Globe_RingFixed"), TEXT("SM_Globe_GemsFixed"), TEXT("SM_Globe_Frame"),
		TEXT("SM_Globe_FaceFront"), TEXT("SM_Globe_FaceBack"), TEXT("SM_Globe_FaceRight"), TEXT("SM_Globe_FaceLeft"), TEXT("SM_Globe_FaceTop"), TEXT("SM_Globe_FaceBottom"),
		TEXT("SM_Globe_SkyStars"), TEXT("SM_Globe_SkyLines")};
	LoadMeshes(Names);
	for (const FGlobeRing& Ring : Rings)
	{
		LoadMeshes({Ring.Mesh, Ring.Gems});
	}
	static ConstructorHelpers::FObjectFinder<UStaticMesh> BallFinder(TEXT("/Game/Meshes/SM_Ball.SM_Ball"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> SurfaceFinder(TEXT("/Game/Materials/M_Surface.M_Surface"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> GlowFinder(TEXT("/Game/Materials/M_Glow.M_Glow"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> SkyFinder(TEXT("/Game/Materials/M_Sky.M_Sky"));
	SkyMaterial = SkyFinder.Object;
	BallMesh = BallFinder.Object;
	PlanetMaterial = SurfaceFinder.Object;
	GlowMaterial = GlowFinder.Object;
}

void UCelestialGlobeCaseComponent::Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance)
{
	const FVector Up(PuzzleDirToVector(Faces[TEXT("Sun")]));
	const FVector Front(PuzzleDirToVector(Faces[TEXT("Moon")]));
	SetStanding(Front, Up);

	// 푸는 동안에도 보이는 몸통의 장식
	AddProp(TEXT("SM_Globe_Frame"), BrassColor, BrassFinish)->SetRelativeRotation(GetStanding());
	for (const TPair<FName, EPuzzleDir>& Face : Faces)
	{
		const FVector Out = GetStanding().UnrotateVector(FVector(PuzzleDirToVector(Face.Value)));
		UStaticMeshComponent* Map = AddProp(FaceName(Out), MapDark, MapFinish);
		Map->SetRelativeRotation(GetStanding());
		Map->SetCastShadow(false);
		FaceMaps.Add(Face.Key, Map);
	}

	Still = NewObject<USceneComponent>(GetOwner());
	Still->SetupAttachment(this);
	Still->RegisterComponent();

	const FTransform Body(GetStanding());
	AddPiece(0, TEXT("SM_Globe_CaseBase"), Body, -Up, DarkBrass, BrassFinish, false, Still);
	AddPiece(0, TEXT("SM_Globe_CaseStem"), Body, -Up, BrassColor, BrassFinish, false, Still);
	AddPiece(1, TEXT("SM_Globe_RingFixed"), Body, -Up, BrassColor, BrassFinish, false, Still);

	USceneComponent* Holder = Still;
	for (int32 Index = 0; Index < NumRings; ++Index)
	{
		const FGlobeRing& Ring = Rings[Index];
		USceneComponent* Hinge = NewObject<USceneComponent>(GetOwner());
		Hinge->SetupAttachment(Holder);
		Hinge->RegisterComponent();
		Hinges.Add(Hinge);
		Holder = Hinge;
		// 고리는 큐브에서 퍼져 나오듯 커진다.
		AddPiece(2 + Index, Ring.Mesh, FTransform::Identity, FVector::ZeroVector, BrassColor, BrassFinish, false, Hinge);
		AddPiece(5, Ring.Gems, FTransform::Identity, FVector::ZeroVector, GemColor, GemFinish, false, Hinge);

		UStaticMeshComponent* Planet = PuzzleVisuals::AddMesh(BallMesh, Hinge, FTransform::Identity, PlanetMaterial, Ring.PlanetColor, PlanetFinish);
		UStaticMeshComponent* Halo = PuzzleVisuals::AddMesh(BallMesh, Hinge, FTransform::Identity, GlowMaterial, Ring.PlanetColor, {});
		for (UStaticMeshComponent* Mesh : {Planet, Halo})
		{
			Mesh->SetCastShadow(false);
			Mesh->SetVisibility(false);
		}
		Planets.Add(Planet);
		PlanetGlows.Add(Halo);
	}
	AddPiece(5, TEXT("SM_Globe_GemsFixed"), Body, FVector::ZeroVector, GemColor, GemFinish, false, Still);

	Sky = NewObject<USceneComponent>(GetOwner());
	Sky->SetupAttachment(Still);
	Sky->RegisterComponent();
	SkyStars = AddProp(TEXT("SM_Globe_SkyStars"), SkyStarColor, {});
	SkyLines = AddProp(TEXT("SM_Globe_SkyLines"), SkyLineColor, {});
	for (UStaticMeshComponent* Mesh : {SkyStars.Get(), SkyLines.Get()})
	{
		Mesh->AttachToComponent(Sky, FAttachmentTransformRules::KeepRelativeTransform);
		Mesh->SetMaterial(0, UMaterialInstanceDynamic::Create(SkyMaterial, this));
		Mesh->SetCastShadow(false);
		Mesh->SetVisibility(false);
	}

	Glow = NewObject<UPointLightComponent>(GetOwner());
	Glow->SetMobility(EComponentMobility::Movable);
	Glow->SetupAttachment(Still);
	Glow->SetRelativeLocation(GetStanding().RotateVector(FVector(130, -90, 150)));
	Glow->SetAttenuationRadius(700);
	Glow->SetCastShadows(false);
	Glow->SetLightColor(FLinearColor(0.45f, 0.6f, 1.f));
	Glow->SetIntensity(0);
	Glow->RegisterComponent();
	Animate(0, 0, 0);
}

FVector UCelestialGlobeCaseComponent::GetMechanismUp(const FVector& Out) const
{
	return GetStanding().GetAxisZ();
}

double UCelestialGlobeCaseComponent::GetRoomDim(double Open) const
{
	return 0.86 * FMath::SmoothStep(0.0, 0.7, Open);
}

void UCelestialGlobeCaseComponent::SetFaceLight(FName PartId, float Light)
{
	// 켜지는 순간 하얗게 번쩍이고, 완성하면 한 번 더 밝아진다.
	SetColor(FaceMaps[PartId], FMath::Lerp(MapDark, MapLit, FMath::Min(Light, 1.f)) * (1.f + FMath::Max(Light - 1.f, 0.f) * 1.5f + static_cast<float>(Shown)));
}

void UCelestialGlobeCaseComponent::Animate(double DeltaSeconds, double Beat, double Open)
{
	Shown = Open;
	Turned = Open > 0 ? Turned + Open * DeltaSeconds : 0;

	// 되돌리면 Open이 줄면서 제자세로 돌아온다.
	const FQuat Roll = FQuat(FVector::UpVector, FMath::DegreesToRadians(FMath::Fmod(TumbleYaw * Turned, 360.0))) * FQuat(FVector::YAxisVector, FMath::DegreesToRadians(FMath::Fmod(TumblePitch * Turned, 360.0)));
	Tumble = FQuat::Slerp(FQuat::Identity, GetStanding() * Roll * GetStanding().Inverse(), Open);
	Still->SetRelativeRotation(Tumble.Inverse());

	for (int32 Index = 0; Index < NumRings; ++Index)
	{
		const FGlobeRing& Ring = Rings[Index];
		const FQuat Turn(FVector::UpVector, FMath::DegreesToRadians(Ring.Start + FMath::Fmod(Ring.Speed * Turned, 360.0)));
		Hinges[Index]->SetRelativeRotation((Index ? FQuat(FVector::XAxisVector, FMath::DegreesToRadians(Ring.Lean)) : GetStanding()) * Turn);

		const double Along = FMath::DegreesToRadians(120.0 * Index + Ring.PlanetSpeed * Turned);
		const FVector Location(0, Ring.Radius * FMath::Cos(Along), Ring.Radius * FMath::Sin(Along));
		const double Pulse = 1.0 + 0.1 * FMath::Sin(Beat * UE_DOUBLE_PI + Index);
		Planets[Index]->SetVisibility(Open > 0);
		Planets[Index]->SetRelativeLocation(Location);
		Planets[Index]->SetRelativeScale3D(FVector(Ring.PlanetSize * FMath::Max(Open, 0.01) / 100.0));
		PlanetGlows[Index]->SetVisibility(Open > 0);
		PlanetGlows[Index]->SetRelativeLocation(Location);
		PlanetGlows[Index]->SetRelativeScale3D(FVector(Ring.PlanetSize * 3.0 * Pulse * FMath::Max(Open, 0.01) / 100.0));
	}

	const FQuat Axis = GetStanding() * FQuat(FVector::XAxisVector, FMath::DegreesToRadians(AxisTilt));
	Sky->SetRelativeRotation(Axis * FQuat(FVector::UpVector, FMath::DegreesToRadians(FMath::Fmod(SkySpeed * Turned, 360.0))));

	// 별이 먼저 풀려나 벽까지 퍼지고, 별자리의 선이 뒤따라 이어진다.
	const double Spread = 1.0 - FMath::Pow(1.0 - Open, 3.0);
	const double Drawn = FMath::SmoothStep(0.6, 1.0, Open);
	const float Breath = 1.f + 0.15f * FMath::Sin(Beat * UE_DOUBLE_PI * 0.5);
	SkyStars->SetVisibility(Open > 0 && !IsExhibit());
	SkyStars->SetRelativeScale3D(FVector(FMath::Lerp(SkyStart, SkyScale, Spread)));
	SkyLines->SetVisibility(Drawn > 0 && !IsExhibit());
	SkyLines->SetRelativeScale3D(FVector(SkyScale));
	SetColor(SkyStars, SkyStarColor * Breath);
	SetColor(SkyLines, SkyLineColor * static_cast<float>(Drawn));
	Glow->SetIntensity(GlowIntensity * Open);
}
