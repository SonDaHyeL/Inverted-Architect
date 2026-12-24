#include "Game/PuzzleCube.h"

#include "Game/BirdCageCaseComponent.h"
#include "Game/CelestialGlobeCaseComponent.h"
#include "Game/CelestialGlobeComponent.h"
#include "Game/ClockCaseComponent.h"
#include "Game/ClockworkBirdComponent.h"
#include "Game/ClockworkComponent.h"
#include "Game/GardenCaseComponent.h"
#include "Game/GardenComponent.h"
#include "Game/GreatTreeCaseComponent.h"
#include "Game/GreatTreeComponent.h"
#include "Game/LighthouseCaseComponent.h"
#include "Game/LighthouseComponent.h"
#include "Game/MusicBoxCaseComponent.h"
#include "Game/MusicBoxComponent.h"
#include "Game/PondCaseComponent.h"
#include "Game/PondComponent.h"
#include "Game/SteamTrainCaseComponent.h"
#include "Game/SteamTrainComponent.h"
#include "Game/WaterfallIslandCaseComponent.h"
#include "Game/WaterfallIslandComponent.h"
#include "Game/WatermillCaseComponent.h"
#include "Game/WatermillComponent.h"

#define LOCTEXT_NAMESPACE "PuzzleCube"

const TArray<FPuzzleCube>& GetPuzzleCubes()
{
	static const TArray<FPuzzleCube> Cubes = {
		{
			TEXT("Clock"), LOCTEXT("Clock", "시계"), FPuzzleLevel::MakeDemo(),
			UClockworkComponent::StaticClass(), UClockCaseComponent::StaticClass(),
			{
				LOCTEXT("ClockGoal1", "구멍이 위를 보게 큐브를 굴려 노란 부품을 떨어뜨리세요"),
				LOCTEXT("ClockGoal2", "회색 돌기에 걸어 구멍 앞에 세운 다음 넣으세요"),
				LOCTEXT("ClockGoal3", "파란 화살표를 잡고 끌면 파란 부품만 그쪽으로 움직입니다"),
				LOCTEXT("ClockGoal4", "노란 부품과 파란 부품을 같은 색 구멍에 각각 넣으세요"),
				LOCTEXT("ClockGoal5", "노란 블록은 받침입니다. 파란 부품이 걸릴 자리로 옮겨 두세요")
			},
			FLinearColor(0.62f, 0.36f, 0.17f), FLinearColor(0.8f, 0.47f, 0.19f)	// 청동
		},
		{
			TEXT("MusicBox"), LOCTEXT("MusicBox", "오르골"), FPuzzleLevel::MakeMusicBox(),
			UMusicBoxComponent::StaticClass(), UMusicBoxCaseComponent::StaticClass(),
			{
				LOCTEXT("BoxGoal1", "이번에는 처음부터 중력을 돌릴 수 있습니다. 파란 화살표를 끌어 파란 부품을 넣으세요"),
				LOCTEXT("BoxGoal2", "큐브를 굴려 노란 부품을 넣으세요"),
				LOCTEXT("BoxGoal3", "노란 부품과 파란 부품을 같은 색 구멍에 각각 넣으세요"),
				LOCTEXT("BoxGoal4", "이번에는 파란 블록이 받침입니다. 노란 부품이 걸릴 자리로 옮겨 두세요"),
				LOCTEXT("BoxGoal5", "마지막은 노란 블록이 받침입니다. 파란 부품이 걸릴 자리로 옮겨 두세요")
			},
			FLinearColor(0.58f, 0.18f, 0.12f), FLinearColor(0.78f, 0.26f, 0.16f)	// 붉은 구리
		},
		{
			TEXT("Bird"), LOCTEXT("Bird", "태엽 새"), FPuzzleLevel::MakeClockworkBird(),
			UClockworkBirdComponent::StaticClass(), UBirdCageCaseComponent::StaticClass(),
			{
				LOCTEXT("BirdGoal1", "파란 화살표를 끌어 파란 부품을 넣으세요"),
				LOCTEXT("BirdGoal2", "큐브를 굴려 노란 부품을 넣으세요"),
				LOCTEXT("BirdGoal3", "노란 블록은 받침입니다. 파란 부품이 걸릴 자리로 옮겨 두세요"),
				LOCTEXT("BirdGoal4", "파란 알의 구멍은 아직 자물쇠로 잠겨 있습니다. 먼저 노란 부품의 받침으로 쓰세요"),
				LOCTEXT("BirdGoal5", "알의 구멍이 열렸습니다. 노란 부품과 알을 같은 색 구멍에 각각 넣으세요")
			},
			FLinearColor(0.17f, 0.42f, 0.29f), FLinearColor(0.25f, 0.58f, 0.4f)	// 초록빛 구리
		},
		{
			TEXT("Train"), LOCTEXT("Train", "증기 기관차"), FPuzzleLevel::MakeSteamTrain(),
			USteamTrainComponent::StaticClass(), USteamTrainCaseComponent::StaticClass(),
			{
				LOCTEXT("TrainGoal1", "큐브를 굴려 바퀴를 넣으세요"),
				LOCTEXT("TrainGoal2", "창살은 차단기입니다. 노란 압력계를 끼우면 내려가 파란 구멍을 열어 줍니다"),
				LOCTEXT("TrainGoal3", "노란 석탄의 구멍은 아직 자물쇠로 잠겨 있습니다. 먼저 파란 부품의 받침으로 쓰세요"),
				LOCTEXT("TrainGoal4", "이번에는 파란 전조등이 차단기를 엽니다. 불을 켜고 석탄을 화덕에 넣으세요")
			},
			FLinearColor(0.32f, 0.31f, 0.33f), FLinearColor(0.45f, 0.42f, 0.41f)	// 무쇠
		},
		{
			TEXT("Lighthouse"), LOCTEXT("Lighthouse", "등대"), FPuzzleLevel::MakeLighthouse(),
			ULighthouseComponent::StaticClass(), ULighthouseCaseComponent::StaticClass(),
			{
				LOCTEXT("LighthouseGoal1", "이번 큐브는 세로로 깁니다. 파란 화살표를 끌어 소라를 넣으세요"),
				LOCTEXT("LighthouseGoal2", "점선 자리에는 디딤돌이 솟습니다. 노란 나침반을 끼우면 파란 종이 걸릴 곳이 생깁니다"),
				LOCTEXT("LighthouseGoal3", "파란 블록은 받침입니다. 노란 조타륜이 걸릴 자리로 옮겨 두세요"),
				LOCTEXT("LighthouseGoal4", "파란 물고기를 끼우면 꼭대기가 열리고 디딤돌이 솟습니다. 등불을 꼭대기에 넣으세요")
			},
			FLinearColor(0.26f, 0.43f, 0.55f), FLinearColor(0.36f, 0.55f, 0.66f)	// 하늘빛 강철
		},
		{
			TEXT("Globe"), LOCTEXT("Globe", "천구의"), FPuzzleLevel::MakeCelestialGlobe(),
			UCelestialGlobeComponent::StaticClass(), UCelestialGlobeCaseComponent::StaticClass(),
			{
				LOCTEXT("GlobeGoal1", "파란 화살표를 끌어 별을 넣으세요"),
				LOCTEXT("GlobeGoal2", "파란 띠를 두른 혜성은 해를 끼우면 파란 부품으로 바뀝니다. 노란 해부터 넣으세요"),
				LOCTEXT("GlobeGoal3", "달의 구멍은 아직 잠겨 있습니다. 먼저 파란 토성이 걸릴 받침으로 쓰세요"),
				LOCTEXT("GlobeGoal4", "파란 화살을 끼우면 달이 파란 부품으로 바뀌고 디딤돌이 솟습니다. 바뀐 달을 마지막으로 넣으세요")
			},
			FLinearColor(0.1f, 0.17f, 0.36f), FLinearColor(0.16f, 0.26f, 0.52f)	// 밤하늘빛 강철
		},
		{
			TEXT("Garden"), LOCTEXT("Garden", "정원"), FPuzzleLevel::MakeGarden(),
			UGardenComponent::StaticClass(), UGardenCaseComponent::StaticClass(),
			{
				LOCTEXT("GardenGoal1", "샘물은 아래로 떨어지다가 막히면 화살표 쪽으로 꺾입니다. 노란 씨앗을 물에 떠밀려 보내 넣으세요"),
				LOCTEXT("GardenGoal2", "파란 부품은 물에 떠밀리지 않습니다. 튤립으로 차단기를 내리고, 버섯은 물에 맡기세요"),
				LOCTEXT("GardenGoal3", "고사리가 물을 막고 있습니다. 비켜나면 해바라기가 떠밀려 고사리의 받침이 됩니다"),
				LOCTEXT("GardenGoal4", "해바라기를 번데기의 받침으로 쓰세요. 번데기를 끼우면 해바라기의 구멍이 열립니다")
			},
			FLinearColor(0.12f, 0.1f, 0.078f), FLinearColor(0.2f, 0.17f, 0.12f), true	// 이끼 낀 돌
		},
		{
			TEXT("Watermill"), LOCTEXT("Watermill", "물레방아"), FPuzzleLevel::MakeWatermill(),
			UWatermillComponent::StaticClass(), UWatermillCaseComponent::StaticClass(),
			{
				LOCTEXT("WatermillGoal1", "샘이 수문으로 막혀 있습니다. 파란 제비를 끼우면 열리고, 노란 개구리가 그 물에 떠밀려 갑니다"),
				LOCTEXT("WatermillGoal2", "파란 블록은 받침입니다. 오리가 물에 떠밀려 걸릴 자리로 옮겨 두세요"),
				LOCTEXT("WatermillGoal3", "노란 블록은 물에 떠밀립니다. 물을 이용해 밀 이삭의 받침으로 보내세요"),
				LOCTEXT("WatermillGoal4", "바람개비를 끼우면 수문과 차단기가 함께 열립니다. 그다음 물레바퀴를 물에 맡기세요")
			},
			FLinearColor(0.13f, 0.1f, 0.07f), FLinearColor(0.22f, 0.17f, 0.1f), true	// 누런 돌
		},
		{
			TEXT("Pond"), LOCTEXT("Pond", "연못"), FPuzzleLevel::MakePond(),
			UPondComponent::StaticClass(), UPondCaseComponent::StaticClass(),
			{
				LOCTEXT("PondGoal1", "파란 블록은 물을 막는 둑이 됩니다. 물길을 돌려 연잎을 떠밀어 보내세요"),
				LOCTEXT("PondGoal2", "부들도 멈춘 자리에서 물을 막습니다. 달팽이와 부들을 같은 색 구멍에 각각 넣으세요"),
				LOCTEXT("PondGoal3", "파란 블록으로 다시 둑을 쌓아 물길을 꺾으세요. 잉어가 그 물을 탑니다"),
				LOCTEXT("PondGoal4", "잠자리를 끼우면 차단기가 내려갑니다. 연꽃은 마지막에 물을 타고 갑니다")
			},
			FLinearColor(0.07f, 0.095f, 0.095f), FLinearColor(0.12f, 0.17f, 0.165f), true	// 푸른 돌
		},
		{
			TEXT("GreatTree"), LOCTEXT("GreatTree", "큰 나무"), FPuzzleLevel::MakeGreatTree(),
			UGreatTreeComponent::StaticClass(), UGreatTreeCaseComponent::StaticClass(),
			{
				LOCTEXT("GreatTreeGoal1", "새싹은 물이 닿으면 덤불로 자라 부품을 받쳐 줍니다. 도토리가 걸릴 자리에 물을 주세요"),
				LOCTEXT("GreatTreeGoal2", "덤불은 한번 자라면 물이 떠나도 그대로입니다. 새잎과 무당벌레를 같은 색 구멍에 각각 넣으세요"),
				LOCTEXT("GreatTreeGoal3", "노란 블록과 덤불이 모두 받침이 됩니다. 딱따구리가 걸릴 자리를 만드세요"),
				LOCTEXT("GreatTreeGoal4", "새싹이 자라면 물길도 바뀝니다. 꽃망울을 끼우면 열매의 구멍이 열립니다")
			},
			FLinearColor(0.12f, 0.085f, 0.055f), FLinearColor(0.2f, 0.14f, 0.085f), true	// 나무껍질 빛의 돌
		},
		{
			TEXT("WaterfallIsland"), LOCTEXT("WaterfallIsland", "폭포섬"), FPuzzleLevel::MakeWaterfallIsland(),
			UWaterfallIslandComponent::StaticClass(), UWaterfallIslandCaseComponent::StaticClass(),
			{
				LOCTEXT("WaterfallIslandGoal1", "소라를 끼워 수문을 여세요. 게가 물에 떠밀려 제 구멍으로 갑니다"),
				LOCTEXT("WaterfallIslandGoal2", "새싹에 물을 주어 덤불을 키우고, 파란 블록도 받침으로 쓰세요"),
				LOCTEXT("WaterfallIslandGoal3", "노란 블록을 물에 떠밀려 보내 갈매기의 받침으로 쓰세요"),
				LOCTEXT("WaterfallIslandGoal4", "히비스커스가 수문을 엽니다. 그 물로 덤불을 키워 야자의 받침을 만드세요")
			},
			FLinearColor(0.13f, 0.095f, 0.075f), FLinearColor(0.23f, 0.17f, 0.125f), true	// 붉은 바위
		}
	};
	return Cubes;
}

#undef LOCTEXT_NAMESPACE
