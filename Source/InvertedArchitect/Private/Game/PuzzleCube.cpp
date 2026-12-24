#include "Game/PuzzleCube.h"

#include "Game/BirdCageCaseComponent.h"
#include "Game/CelestialGlobeCaseComponent.h"
#include "Game/CelestialGlobeComponent.h"
#include "Game/ClockCaseComponent.h"
#include "Game/ClockworkBirdComponent.h"
#include "Game/ClockworkComponent.h"
#include "Game/GardenCaseComponent.h"
#include "Game/GardenComponent.h"
#include "Game/LighthouseCaseComponent.h"
#include "Game/LighthouseComponent.h"
#include "Game/MusicBoxCaseComponent.h"
#include "Game/MusicBoxComponent.h"
#include "Game/SteamTrainCaseComponent.h"
#include "Game/SteamTrainComponent.h"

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
		}
	};
	return Cubes;
}

#undef LOCTEXT_NAMESPACE
