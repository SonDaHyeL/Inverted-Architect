#pragma once

#include "CoreMinimal.h"
#include "Puzzle/PuzzleTypes.h"
#include "Templates/SubclassOf.h"

class UCubeCaseComponent;
class UCubeDeviceComponent;

/** 진열장에서 큐브를 나누는 묶음. 묶음마다 선반 한 단을 쓴다. 몸통의 재질도 여기에 맞춘다. */
enum class EPuzzleTheme : uint8
{
	Workshop,	// 금속
	Nature,		// 이끼가 번지는 돌
	Sea,		// 산호가 번지는 젖은 바위
	Space,		// 외계. 우주선의 매끈한 금속
	Candy		// 과자. 빵과 초콜릿, 사탕
};

/** 바다 묶음의 큐브를 꾸미는 모습. USeaSceneComponent가 쓴다. */
enum class ESeaStyle : uint8
{
	Reef,	// 산호와 해조가 우거진 바위
	Pearl,	// 조가비와 진주가 박힌 모래빛 돌
	Wreck,	// 쇠를 두른 낡은 널빤지
	Submarine,	// 못을 박은 청록 철판
	Temple,	// 금줄을 두른 청록 대리석
	Whale	// 산호와 해초가 자란 푸른 돌
};

inline constexpr ESeaStyle AllSeaStyles[] = {ESeaStyle::Reef, ESeaStyle::Pearl, ESeaStyle::Wreck, ESeaStyle::Submarine, ESeaStyle::Temple, ESeaStyle::Whale};

/** 외계 묶음의 큐브마다 다른 몸통의 모습. CubeBody가 쓴다. */
enum class EAlienStyle : uint8
{
	Rocket,	// 둥근 창과 환기구가 달린 선체
	Saucer,	// 미스터리 서클이 빛나는 진줏빛 금속
	Rover,	// 주황 줄눈에 바퀴와 사다리를 매단 짐칸
	Robot,	// 단추와 계기, 톱니바퀴가 달린 장난감
	Station,	// 태양 전지판과 철골을 두른 모듈
	Wormhole	// 별자리를 금으로 새긴 별하늘 돌
};

inline constexpr EAlienStyle AllAlienStyles[] = {EAlienStyle::Rocket, EAlienStyle::Saucer, EAlienStyle::Rover, EAlienStyle::Robot, EAlienStyle::Station, EAlienStyle::Wormhole};

/** 과자 묶음의 큐브마다 다른 몸통의 모습. CubeBody가 쓴다. */
enum class ECandyStyle : uint8
{
	Cupcake,	// 부품을 끼울 때마다 꾸며지는 스펀지 케이크
	Gumball,	// 껌볼 창과 동전이 늘어나는 빨간 타일
	Chocolate,	// 견과와 금박을 얹는 초콜릿 한 알
	Icecream,	// 두 가지 맛이 녹아내리는 와플
	Fountain,	// 과일과 초콜릿을 두르는 쇼트케이크
	House	// 아이싱과 지팡이 사탕으로 짓는 진저브레드
};

inline constexpr ECandyStyle AllCandyStyles[] = {ECandyStyle::Cupcake, ECandyStyle::Gumball, ECandyStyle::Chocolate, ECandyStyle::Icecream, ECandyStyle::Fountain, ECandyStyle::House};

/** 공방에서 고를 수 있는 큐브 하나. 새 큐브는 GetPuzzleCubes에 한 줄을 더해 만든다. */
struct FPuzzleCube
{
	/** 완성 기록을 저장하는 이름. 바꾸면 기록이 사라진다. */
	const TCHAR* Key;
	FText Name;
	FPuzzleLevel Level;
	TSubclassOf<UCubeDeviceComponent> Device;
	TSubclassOf<UCubeCaseComponent> Case;
	/** 단계마다 보여주는 안내. */
	TArray<FText> Goals;
	/** 몸통의 색. 완성하면 ClearedColor로 밝아진다. */
	FLinearColor Color;
	FLinearColor ClearedColor;
	EPuzzleTheme Theme = EPuzzleTheme::Workshop;
	ESeaStyle Sea = ESeaStyle::Reef;
	EAlienStyle Alien = EAlienStyle::Rocket;
	ECandyStyle Candy = ECandyStyle::Cupcake;

	bool IsStone() const { return Theme == EPuzzleTheme::Nature || Theme == EPuzzleTheme::Sea; }
};

INVERTEDARCHITECT_API const TArray<FPuzzleCube>& GetPuzzleCubes();

/** 열린 테마의 수. 첫 테마는 늘 열려 있고, 한 테마의 큐브를 모두 완성하면 다음 테마가 열린다. Done은 완성한 큐브의 번호이다. */
INVERTEDARCHITECT_API int32 CountOpenThemes(const TSet<int32>& Done);

/** 진열장에 나와 있는 큐브. 완성한 것 모두와, 아직 완성하지 않은 것 중 맨 앞의 하나이다. */
INVERTEDARCHITECT_API TSet<int32> FindOpenCubes(const TSet<int32>& Done);
