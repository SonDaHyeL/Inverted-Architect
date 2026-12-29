#include "Game/FountainCaseComponent.h"

#include "Components/StaticMeshComponent.h"

namespace
{
	constexpr double PoolTop = -31.0;
	constexpr int32 NumFalls = 5;
	constexpr int32 NumTrickles = 4;

	/** 줄기의 가운데를 지나는 길. x는 분수의 가운데에서 떨어진 거리이고 y는 높이이다. Tools/make_fountain_meshes.js와 같다. */
	const FVector2D FallPath[] = {{46, 69.8}, {51.5, 65}, {53.4, 52}, {54, 30}, {54, 0}, {54.4, -22}, {55, -32}};
	const FVector2D TricklePath[] = {{24, 98.4}, {28.4, 94}, {29.4, 84}, {29.8, 74}, {30, 68}};

	const FLinearColor ChocoColor(0.15f, 0.048f, 0.017f);
	const FLinearColor BowlColor(0.9f, 0.84f, 0.76f);
	const FLinearColor BerryColor(0.74f, 0.03f, 0.04f);
	const FLinearColor SeedColor(0.9f, 0.6f, 0.2f);
	const FLinearColor LeafColor(0.13f, 0.4f, 0.05f);
	const FLinearColor PuffColor(0.92f, 0.82f, 0.78f);
	const FLinearColor PinkPuffColor(0.9f, 0.5f, 0.56f);
	const FLinearColor BananaColor(0.95f, 0.74f, 0.32f);
	const FLinearColor BananaSeedColor(0.4f, 0.2f, 0.06f);
	const FLinearColor WoodColor(0.66f, 0.4f, 0.17f);
	const FPuzzleFinish ChocoFinish{0.f, 0.1f, 0.04f};
	const FPuzzleFinish BowlFinish{0.f, 0.14f, 0.04f};
	const FPuzzleFinish FruitFinish{0.f, 0.16f, 0.06f};
	const FPuzzleFinish SoftFinish{0.f, 0.65f, 0.05f};

	FVector2D Follow(TConstArrayView<FVector2D> Path, double Share)
	{
		const double At = FMath::Clamp(Share, 0.0, 1.0) * (Path.Num() - 1);
		const int32 From = FMath::Min(FMath::FloorToInt32(At), Path.Num() - 2);
		return FMath::Lerp(Path[From], Path[From + 1], At - From);
	}

	FVector Around(double Angle, double Radius, double Height)
	{
		return FRotator(0, Angle, 0).RotateVector(FVector(Radius, 0, Height));
	}
}

UFountainCaseComponent::UFountainCaseComponent()
{
	LoadMeshes({TEXT("SM_Fountain_CaseBowl"), TEXT("SM_Fountain_CaseStand"), TEXT("SM_Fountain_CasePool"), TEXT("SM_Fountain_CaseTower"), TEXT("SM_Fountain_CaseFall"), TEXT("SM_Fountain_CaseTrickle"), 
		TEXT("SM_Fountain_CaseDrip"), TEXT("SM_Fountain_CaseBerry"), TEXT("SM_Fountain_CaseSeeds"), TEXT("SM_Fountain_CaseLeaves"), TEXT("SM_Fountain_CaseMarshmallow"), TEXT("SM_Fountain_CaseSlice"), 
		TEXT("SM_Fountain_CaseSliceSeeds"), TEXT("SM_Fountain_CaseSkewers")});
}

void UFountainCaseComponent::Build(const TMap<FName, EPuzzleDir>& Faces, double FaceDistance)
{
	SetStanding(FVector(PuzzleDirToVector(Faces[TEXT("Whisk")])), FVector(PuzzleDirToVector(Faces[TEXT("Marshmallow")])));
	const FVector Up = FVector::UpVector;

	AddBody(0, TEXT("SM_Fountain_CaseStand"), -Up, BowlColor, BowlFinish);
	AddBody(0, TEXT("SM_Fountain_CaseBowl"), -Up, BowlColor, BowlFinish);
	Pool = AddPivot(FVector::ZeroVector);
	AddPart(1, TEXT("SM_Fountain_CasePool"), Pool, ChocoColor, ChocoFinish);
	AddBody(2, TEXT("SM_Fountain_CaseTower"), Up, ChocoColor, ChocoFinish);
	for (int32 Index = 0; Index < NumFalls; ++Index)
	{
		const double Angle = 36.0 + 360.0 / NumFalls * Index;
		Falls.Add(AddPivot(FVector::ZeroVector, FRotator(0, Angle, 0)));
		AddPart(3, TEXT("SM_Fountain_CaseFall"), Falls.Last(), ChocoColor, ChocoFinish);
		for (int32 Each = 0; Each < 3; ++Each)
		{
			Drips.Add({AddPivot(FVector::ZeroVector), Angle, Each / 3.0 + 0.13 * Index, false});
		}
	}
	for (int32 Index = 0; Index < NumTrickles; ++Index)
	{
		const double Angle = 45.0 + 360.0 / NumTrickles * Index;
		AddPart(3, TEXT("SM_Fountain_CaseTrickle"), AddPivot(FVector::ZeroVector, FRotator(0, Angle, 0)), ChocoColor, ChocoFinish);
		Drips.Add({AddPivot(FVector::ZeroVector), Angle, 0.27 * Index, true});
	}
	for (const FDrip& Drip : Drips)
	{
		AddPart(5, TEXT("SM_Fountain_CaseDrip"), Drip.Pivot, ChocoColor, ChocoFinish);
	}
	// 줄기 사이에 떠 있는 과일과 마시멜로
	const auto Float = [this](double Angle, double Radius, double Height, double Yaw, double Tilt)
	{
		const FVector Home = Around(Angle, Radius, PoolTop + Height);
		Floaters.Add({AddPivot(Home), Home, Yaw, Tilt});
		return Floaters.Last().Pivot;
	};
	for (const TTuple<double, double, double>& Place : {MakeTuple(-13.0, 61.0, 24.0), MakeTuple(74.0, 61.0, -30.0), MakeTuple(-80.0, 61.0, 60.0), MakeTuple(150.0, 61.0, 0.0)})
	{
		USceneComponent* Pivot = Float(Place.Get<0>(), Place.Get<1>(), 6.0, Place.Get<2>(), 24.0);	// 접시 바닥을 뚫지 않게 띄운다
		SetSize(Pivot, 0.85);
		AddPart(4, TEXT("SM_Fountain_CaseBerry"), Pivot, BerryColor, FruitFinish);
		AddPart(4, TEXT("SM_Fountain_CaseSeeds"), Pivot, SeedColor, SoftFinish);
		AddPart(4, TEXT("SM_Fountain_CaseLeaves"), Pivot, LeafColor, SoftFinish);
	}
	for (const TTuple<double, double>& Place : {MakeTuple(9.0, 63.0), MakeTuple(-62.0, 63.0), MakeTuple(92.0, 63.0), MakeTuple(-108.0, 63.0)})
	{
		AddPart(4, TEXT("SM_Fountain_CaseMarshmallow"), Float(Place.Get<0>(), Place.Get<1>(), 4.0, Place.Get<0>() * 3.0, 14.0), Floaters.Num() % 2 ? PuffColor : PinkPuffColor, SoftFinish);
	}
	for (const TTuple<double, double>& Place : {MakeTuple(22.0, 60.0), MakeTuple(-50.0, 60.0), MakeTuple(180.0, 66.0)})
	{
		USceneComponent* Pivot = Float(Place.Get<0>(), Place.Get<1>(), 1.6, Place.Get<0>() * 2.0, 8.0);
		AddPart(4, TEXT("SM_Fountain_CaseSlice"), Pivot, BananaColor, SoftFinish);
		AddPart(4, TEXT("SM_Fountain_CaseSliceSeeds"), Pivot, BananaSeedColor, SoftFinish);
	}
	AddBody(5, TEXT("SM_Fountain_CaseSkewers"), Up, WoodColor, SoftFinish);
	Animate(0, 0, 0);
}

void UFountainCaseComponent::Animate(double DeltaSeconds, double Beat, double Open)
{
	const double Move = Grow(Open, 0.05, 0.9);
	// 방울은 떨어질수록 빨라지고, 위에서 부풀었다가 아래에서 초콜릿에 스민다.
	for (const FDrip& Drip : Drips)
	{
		const double Share = FMath::Frac(Beat / (Drip.bUpper ? 3.0 : 4.0) + Drip.Late);
		const double Fallen = FMath::Pow(Share, 1.5);
		const FVector2D At = Drip.bUpper ? Follow(TricklePath, Fallen) : Follow(FallPath, Fallen);
		Drip.Pivot->SetRelativeLocationAndRotation(Around(Drip.Angle, At.X, At.Y), FRotator(0, Drip.Angle, 0));
		SetSize(Drip.Pivot, (Drip.bUpper ? 0.7 : 1.0) * Move * FMath::Clamp(FMath::Min(Share * 5.0, (1.0 - Share) * 8.0), 0.0, 1.0));
	}
	for (int32 Index = 0; Index < Falls.Num(); ++Index)
	{
		Falls[Index]->SetRelativeScale3D(FVector(1.0, 1.0 + 0.05 * Move * FMath::Sin(Beat * UE_DOUBLE_PI + Index * 1.3), 1.0));
	}
	Pool->SetRelativeRotation(FRotator(0, 5.0 * FlowBeats(Beat, Move), 0));
	for (int32 Index = 0; Index < Floaters.Num(); ++Index)
	{
		const FFloater& Each = Floaters[Index];
		const double Wave = Beat * UE_DOUBLE_PI / 2.0 + Index * 1.7;
		Each.Pivot->SetRelativeLocation(Each.Home + FVector(0, 0, 1.6 * Move * FMath::Sin(Wave)));
		Each.Pivot->SetRelativeRotation(FRotator(Each.Tilt + 5.0 * Move * FMath::Sin(Wave * 0.7), Each.Yaw + 12.0 * Move * FMath::Sin(Wave * 0.25), 5.0 * Move * FMath::Cos(Wave * 0.8)));
	}
}
