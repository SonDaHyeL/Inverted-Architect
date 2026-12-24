#pragma once

#include "Game/CubeDeviceComponent.h"
#include "NatureDeviceComponent.generated.h"

/** 구멍을 두르는 것들이 음악에 맞춰 움직이는 방식. */
enum class ENatureMotion : uint8
{
	Still,
	Sway,		// 마디마다 부는 바람에 좌우로 눕는다.
	Nod,		// 제 박자에 고개를 까딱인다.
	Hop,		// 제 박자에 바깥으로 뛰었다 돌아온다.
	Bloom,		// 물결처럼 차례로 벌어졌다 오므린다.
	Peck,		// 제 박자에 두 번 안쪽을 쫀다.
	Orbit,		// 구멍을 둘러 헤엄치거나 걷는다. 모델의 +x가 앞이다.
	Fly,		// 구멍을 둘러 난다. bWing 조각이 날개이다.
	Spin,		// 저마다 제자리에서 돈다.
	Turn,		// 고리가 통째로 한 마디에 한 칸씩 돈다.
	Twinkle,	// 차례로 밝아진다.
	Ripple		// 구멍에서 퍼져 나간다.
};

/** 함께 움직이는 조각 하나. */
struct FNaturePiece
{
	const TCHAR* Mesh;
	/** 번갈아 쓰는 두 색. */
	FLinearColor Color;
	FLinearColor OtherColor;
	FPuzzleFinish Finish;
	/** 날개처럼 +y 쪽으로 뻗어 있어 양쪽에 하나씩 두고 몸통을 축으로 젓는다. */
	bool bWing = false;
};

/** 구멍을 둘러 같은 것을 여럿 놓은 고리. 모델은 뿌리가 원점이고 +x로 자란다. */
struct FNatureRing
{
	int32 Mechanism;
	int32 Count;
	double Radius;
	double Size;
	ENatureMotion Motion;
	/** 움직임의 크기. 1이 보통이다. */
	double Strength;
	TArray<FNaturePiece> Pieces;
};

/** 면을 덮고 가만히 있는 조각. */
struct FNatureGround
{
	const TCHAR* Mesh;
	FLinearColor Color;
	FPuzzleFinish Finish;
	/** 덮을 장치. INDEX_NONE이면 모든 면이다. */
	int32 Mechanism = INDEX_NONE;
};

/**
 * 자연을 담은 큐브의 장치. 면마다 바탕이 깔리고, 표에 적은 고리들이 음악에 맞춰 움직인다.
 * 샘과 물이 있는 칸에서는 포기가 뿌리로 움츠리고, 헤엄치거나 나는 것은 물 위로 떠오른다.
 */
UCLASS(Abstract)
class INVERTEDARCHITECT_API UNatureDeviceComponent : public UCubeDeviceComponent
{
	GENERATED_BODY()

protected:
	virtual void BuildMechanism(int32 Index, FMechanism& Mechanism) override;
	virtual void Animate(int32 Index, FMechanism& Mechanism, double Beat) override;
	virtual double GetSpinDegrees(int32 Index, double Beat) const override;

	/** 생성자에서 채운다. */
	TArray<FNatureGround> Grounds;
	TArray<FNatureRing> Rings;
	/** 장치마다 부품이 구멍에서 도는 모습. 비우면 가만히 있다. */
	TArray<ENatureMotion> PartMotions;

private:
	/** 그 자리에 물이 있으면 1에서 0으로, 마르면 다시 1로 천천히 돌아온다. Place는 장치 기준이다. */
	double StayDry(const FMechanism& Mechanism, float& Shrunk, const FVector& Place) const;

	/** 고리마다, 포기마다 물을 피해 움츠린 정도. */
	TArray<TArray<float>> Shrunk;
};
