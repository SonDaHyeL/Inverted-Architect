#include "Game/PuzzleCube.h"

#include "Game/BirdCageCaseComponent.h"
#include "Game/CelestialGlobeCaseComponent.h"
#include "Game/CelestialGlobeComponent.h"
#include "Game/ChocolateCaseComponent.h"
#include "Game/ChocolateComponent.h"
#include "Game/ClockCaseComponent.h"
#include "Game/ClockworkBirdComponent.h"
#include "Game/ClockworkComponent.h"
#include "Game/CoralReefCaseComponent.h"
#include "Game/CoralReefComponent.h"
#include "Game/CupcakeCaseComponent.h"
#include "Game/CupcakeComponent.h"
#include "Game/FountainCaseComponent.h"
#include "Game/FountainComponent.h"
#include "Game/GardenCaseComponent.h"
#include "Game/GardenComponent.h"
#include "Game/GreatTreeCaseComponent.h"
#include "Game/GreatTreeComponent.h"
#include "Game/GumballCaseComponent.h"
#include "Game/GumballComponent.h"
#include "Game/HouseCaseComponent.h"
#include "Game/HouseComponent.h"
#include "Game/IcecreamCaseComponent.h"
#include "Game/IcecreamComponent.h"
#include "Game/LighthouseCaseComponent.h"
#include "Game/LighthouseComponent.h"
#include "Game/MusicBoxCaseComponent.h"
#include "Game/MusicBoxComponent.h"
#include "Game/PearlClamCaseComponent.h"
#include "Game/PearlClamComponent.h"
#include "Game/PondCaseComponent.h"
#include "Game/PondComponent.h"
#include "Game/RobotCaseComponent.h"
#include "Game/RobotComponent.h"
#include "Game/RocketCaseComponent.h"
#include "Game/RocketComponent.h"
#include "Game/RoverCaseComponent.h"
#include "Game/RoverComponent.h"
#include "Game/SaucerCaseComponent.h"
#include "Game/SaucerComponent.h"
#include "Game/SeasonsCaseComponent.h"
#include "Game/SeasonsComponent.h"
#include "Game/SeaTempleCaseComponent.h"
#include "Game/SeaTempleComponent.h"
#include "Game/ShipwreckCaseComponent.h"
#include "Game/ShipwreckComponent.h"
#include "Game/StationCaseComponent.h"
#include "Game/StationComponent.h"
#include "Game/SteamTrainCaseComponent.h"
#include "Game/SteamTrainComponent.h"
#include "Game/SubmarineCaseComponent.h"
#include "Game/SubmarineComponent.h"
#include "Game/WaterfallIslandCaseComponent.h"
#include "Game/WaterfallIslandComponent.h"
#include "Game/WatermillCaseComponent.h"
#include "Game/WatermillComponent.h"
#include "Game/WhaleCaseComponent.h"
#include "Game/WhaleComponent.h"
#include "Game/WormholeCaseComponent.h"
#include "Game/WormholeComponent.h"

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
			FLinearColor(0.21f, 0.155f, 0.09f), FLinearColor(0.42f, 0.36f, 0.26f), EPuzzleTheme::Nature	// 크림빛 돌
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
			FLinearColor(0.33f, 0.23f, 0.1f), FLinearColor(0.45f, 0.32f, 0.15f), EPuzzleTheme::Nature	// 누런 돌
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
			FLinearColor(0.13f, 0.19f, 0.23f), FLinearColor(0.19f, 0.27f, 0.32f), EPuzzleTheme::Nature	// 푸른 돌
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
			FLinearColor(0.2f, 0.125f, 0.07f), FLinearColor(0.28f, 0.18f, 0.1f), EPuzzleTheme::Nature	// 나무껍질 빛의 돌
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
			FLinearColor(0.3f, 0.12f, 0.075f), FLinearColor(0.42f, 0.18f, 0.11f), EPuzzleTheme::Nature	// 붉은 바위
		},
		{
			TEXT("Seasons"), LOCTEXT("Seasons", "사계절"), FPuzzleLevel::MakeSeasons(),
			USeasonsComponent::StaticClass(), USeasonsCaseComponent::StaticClass(),
			{
				LOCTEXT("SeasonsGoal1", "봄: 자연의 모든 규칙이 모였습니다. 새싹에 물을 주어 덤불을 키우고, 파란 블록을 받침으로 쓰며 벚꽃을 넣으세요"),
				LOCTEXT("SeasonsGoal2", "여름: 덤불과 노란 블록을 디딤돌 삼아 반딧불이를 돌려 보내세요"),
				LOCTEXT("SeasonsGoal3", "가을: 단풍잎을 끼우면 수문과 차단기가 함께 열립니다. 새끼 곰은 물에 맡기세요"),
				LOCTEXT("SeasonsGoal4", "겨울: 눈꽃이 샘물을 녹이고 차단기를 내립니다. 그 물로 덤불을 키워 흰 사슴을 넣으세요")
			},
			FLinearColor(0.2f, 0.175f, 0.15f), FLinearColor(0.42f, 0.375f, 0.32f), EPuzzleTheme::Nature	// 해묵은 흰 돌
		},
		{
			TEXT("CoralReef"), LOCTEXT("CoralReef", "산호초"), FPuzzleLevel::MakeCoralReef(),
			UCoralReefComponent::StaticClass(), UCoralReefCaseComponent::StaticClass(),
			{
				LOCTEXT("CoralReefGoal1", "노란 부품이 공기방울 구멍에 닿으면 방울에 싸여 멈춥니다. 그다음부터는 아래가 아니라 위로 떠오릅니다"),
				LOCTEXT("CoralReefGoal2", "파란 해마는 방울에 싸이지 않습니다. 불가사리는 방울을 타고 올라가 넣으세요"),
				LOCTEXT("CoralReefGoal3", "떠오르는 흰동가리는 위쪽이 막혀야 멈춥니다. 노란 블록과 돌기를 천장으로 쓰세요"),
				LOCTEXT("CoralReefGoal4", "산호를 끼우면 차단기가 열립니다. 해파리는 방울에 싸여 아래를 보는 구멍으로 떠오릅니다")
			},
			FLinearColor(0.075f, 0.11f, 0.105f), FLinearColor(0.1f, 0.145f, 0.138f), EPuzzleTheme::Sea	// 젖은 바위
		},
		{
			TEXT("PearlClam"), LOCTEXT("PearlClam", "진주조개"), FPuzzleLevel::MakePearlClam(),
			UPearlClamComponent::StaticClass(), UPearlClamCaseComponent::StaticClass(),
			{
				LOCTEXT("PearlClamGoal1", "파란 블록은 큐브를 돌려도 그 자리에 있습니다. 방울을 타고 떠오르는 연잎성게를 파란 블록 밑에 세우세요"),
				LOCTEXT("PearlClamGoal2", "엔젤피시를 바로 넣지 마세요. 앵무조개가 떠오를 때 머리 위를 막아 주는 천장이 됩니다"),
				LOCTEXT("PearlClamGoal3", "노란 블록도 방울에 싸이면 떠오릅니다. 올려 보낸 블록을 수정의 받침으로 쓰세요"),
				LOCTEXT("PearlClamGoal4", "소라를 천장으로 옮겨 진주를 먼저 넣으세요. 진주를 끼우면 소라의 차단기가 열립니다")
			},
			FLinearColor(0.34f, 0.255f, 0.145f), FLinearColor(0.44f, 0.335f, 0.195f), EPuzzleTheme::Sea, ESeaStyle::Pearl	// 모래빛 돌
		},
		{
			TEXT("Shipwreck"), LOCTEXT("Shipwreck", "난파선"), FPuzzleLevel::MakeShipwreck(),
			UShipwreckComponent::StaticClass(), UShipwreckCaseComponent::StaticClass(),
			{
				LOCTEXT("ShipwreckGoal1", "떠오르다 검은 성게에 닿으면 방울이 터져 다시 가라앉습니다. 조타륜은 한 번 터진 뒤 다른 방울로 갈아타야 합니다"),
				LOCTEXT("ShipwreckGoal2", "나무통이 떠오르는 길의 성게를 이용하세요. 파란 닻은 방울에 싸이지 않습니다"),
				LOCTEXT("ShipwreckGoal3", "노란 블록과 배의 종이 함께 움직입니다. 종의 방울을 터뜨려 알맞은 자리에서 다시 싸이게 하세요"),
				LOCTEXT("ShipwreckGoal4", "보물 상자의 구멍은 차단기로 막혀 있습니다. 파란 열쇠를 끼우면 열립니다")
			},
			FLinearColor(0.085f, 0.043f, 0.022f), FLinearColor(0.12f, 0.062f, 0.032f), EPuzzleTheme::Sea, ESeaStyle::Wreck	// 낡은 널빤지
		},
		{
			TEXT("Submarine"), LOCTEXT("Submarine", "잠수함"), FPuzzleLevel::MakeSubmarine(),
			USubmarineComponent::StaticClass(), USubmarineCaseComponent::StaticClass(),
			{
				LOCTEXT("SubmarineGoal1", "둥근 해치는 한 번 움직일 때마다 솟았다 들어갑니다. 불빛이 빨간색이면 다음에 솟고, 초록색이면 들어갑니다"),
				LOCTEXT("SubmarineGoal2", "파란 화살표를 돌려도 해치가 움직입니다. 어뢰와 둥근 창을 같은 색 구멍에 각각 넣으세요"),
				LOCTEXT("SubmarineGoal3", "압력계는 방울을 타고 올라갑니다. 파란 블록이 걸릴 곳을 만들어 줍니다"),
				LOCTEXT("SubmarineGoal4", "드릴을 끼우면 프로펠러의 차단기가 열립니다. 해치가 열리는 순서를 세어 보세요")
			},
			FLinearColor(0.055f, 0.21f, 0.205f), FLinearColor(0.08f, 0.3f, 0.29f), EPuzzleTheme::Sea, ESeaStyle::Submarine	// 청록 철판
		},
		{
			TEXT("Temple"), LOCTEXT("Temple", "해저 신전"), FPuzzleLevel::MakeSeaTemple(),
			USeaTempleComponent::StaticClass(), USeaTempleCaseComponent::StaticClass(),
			{
				LOCTEXT("TempleGoal1", "방울을 타고 오르다 성게에 닿으면 터집니다. 항아리는 두 방울을 차례로 갈아타야 합니다"),
				LOCTEXT("TempleGoal2", "월계관을 끼우면 점선 자리에 기둥이 솟습니다. 돌 물고기가 걸릴 자리를 먼저 만드세요"),
				LOCTEXT("TempleGoal3", "메달은 방울에 싸여 떠오릅니다. 해치와 파란 블록을 번갈아 받침으로 쓰세요"),
				LOCTEXT("TempleGoal4", "보주의 구멍은 차단기로 막혀 있습니다. 삼지창을 먼저 끼우고, 해치가 열리는 때에 맞춰 방울을 타세요")
			},
			FLinearColor(0.014f, 0.115f, 0.115f), FLinearColor(0.02f, 0.15f, 0.15f), EPuzzleTheme::Sea, ESeaStyle::Temple	// 청록 대리석
		},
		{
			TEXT("Whale"), LOCTEXT("Whale", "고래"), FPuzzleLevel::MakeWhale(),
			UWhaleComponent::StaticClass(), UWhaleCaseComponent::StaticClass(),
			{
				LOCTEXT("WhaleGoal1", "이번 큐브는 옆으로 깁니다. 해치와 방울을 함께 써서 거북을 넣으세요"),
				LOCTEXT("WhaleGoal2", "성게와 방울이 모두 나옵니다. 돌고래와 복어를 같은 색 구멍에 각각 넣으세요"),
				LOCTEXT("WhaleGoal3", "가오리는 방울에 싸여 떠오릅니다. 파란 블록과 해치가 길을 막기도 하고 받쳐 주기도 합니다"),
				LOCTEXT("WhaleGoal4", "바다의 모든 규칙이 모였습니다. 새끼 고래를 먼저 넣으면 일각고래의 차단기가 열립니다")
			},
			FLinearColor(0.075f, 0.14f, 0.25f), FLinearColor(0.105f, 0.195f, 0.34f), EPuzzleTheme::Sea, ESeaStyle::Whale	// 푸른 돌
		},
		{
			TEXT("Rocket"), LOCTEXT("Rocket", "로켓"), FPuzzleLevel::MakeRocket(),
			URocketComponent::StaticClass(), URocketCaseComponent::StaticClass(),
			{
				LOCTEXT("RocketGoal1", "큐브 한가운데가 뚫려 있습니다. 파란 안테나를 보랏빛 입구로 떨어뜨리면 반대편으로 나옵니다"),
				LOCTEXT("RocketGoal2", "노란 부품도 통로를 지나갑니다. 둥근 창을 반대편으로 보내 넣으세요"),
				LOCTEXT("RocketGoal3", "반대편 입구가 막혀 있으면 통로 안에 멈춥니다. 파란 부스터와 노란 우주인이 서로를 받쳐 주게 하세요"),
				LOCTEXT("RocketGoal4", "로켓 머리의 구멍은 바깥이 막혀 있습니다. 반대편으로 들어가 통로 안쪽에서 끼우세요"),
				LOCTEXT("RocketGoal5", "통로가 막혔습니다. 남은 구멍에 엔진을 끼우면 로켓이 완성됩니다")
			},
			FLinearColor(0.44f, 0.42f, 0.56f), FLinearColor(0.6f, 0.58f, 0.78f), EPuzzleTheme::Space, ESeaStyle::Reef, EAlienStyle::Rocket	// 은빛 선체
		},
		{
			TEXT("Saucer"), LOCTEXT("Saucer", "비행접시"), FPuzzleLevel::MakeSaucer(),
			USaucerComponent::StaticClass(), USaucerCaseComponent::StaticClass(),
			{
				LOCTEXT("SaucerGoal1", "비행접시도 한가운데가 뚫려 있습니다. 파란 안테나를 통로로 보내 반대편에서 끼우세요"),
				LOCTEXT("SaucerGoal2", "보라색 다리는 아직 끼울 수 없습니다. 통로에서 기다리게 하고, 파란 레버를 끼워 뚜껑을 여세요"),
				LOCTEXT("SaucerGoal3", "노란 외계인을 먼저 태우면 뚜껑이 열립니다. 붉은 돔은 그 입구로 들어가 통로 안쪽에서 끼우세요"),
				LOCTEXT("SaucerGoal4", "마지막으로 빛을 내는 렌즈를 끼우세요. 파란 블록이 받침이 됩니다")
			},
			FLinearColor(0.36f, 0.32f, 0.6f), FLinearColor(0.52f, 0.46f, 0.84f), EPuzzleTheme::Space, ESeaStyle::Reef, EAlienStyle::Saucer	// 진줏빛 연보라 금속
		},
		{
			TEXT("Rover"), LOCTEXT("Rover", "탐사차"), FPuzzleLevel::MakeRover(),
			URoverComponent::StaticClass(), URoverCaseComponent::StaticClass(),
			{
				LOCTEXT("RoverGoal1", "초록빛 웜홀 둘은 서로 이어져 있습니다. 파란 드릴을 한쪽으로 떨어뜨리면 다른 쪽에서 나와 계속 떨어집니다"),
				LOCTEXT("RoverGoal2", "노란 부품도 웜홀을 지나갑니다. 나오는 자리를 먼저 보고 큐브를 돌리세요. 한 번 돌릴 때 한 번만 지날 수 있습니다"),
				LOCTEXT("RoverGoal3", "보라색 수정은 아직 끼울 수 없습니다. 파란 깃발을 먼저 끼우면 차단기가 내려갑니다"),
				LOCTEXT("RoverGoal4", "노란 접시를 끼우면 점선 자리에 디딤돌이 솟습니다. 붉은 전조등은 그 디딤돌에 걸어 끼우세요")
			},
			FLinearColor(0.38f, 0.32f, 0.5f), FLinearColor(0.54f, 0.46f, 0.72f), EPuzzleTheme::Space, ESeaStyle::Reef, EAlienStyle::Rover	// 연보라 짐칸
		},
		{
			TEXT("Robot"), LOCTEXT("Robot", "로봇"), FPuzzleLevel::MakeRobot(),
			URobotComponent::StaticClass(), URobotCaseComponent::StaticClass(),
			{
				LOCTEXT("RobotGoal1", "이번에는 통로와 웜홀이 함께 있습니다. 노란 손을 둘 다 지나게 해서 끼우세요"),
				LOCTEXT("RobotGoal2", "통로의 한쪽 입구가 닫혀 있습니다. 파란 렌치를 먼저 끼우면 보라색 안테나가 지나갈 길이 열립니다"),
				LOCTEXT("RobotGoal3", "심장의 구멍은 바깥이 막혀 있습니다. 반대편 입구로 들어가 통로 안쪽에서 끼우세요"),
				LOCTEXT("RobotGoal4", "태엽을 끼울 차례입니다. 노란 블록과 파란 태엽이 서로를 받쳐 줍니다"),
				LOCTEXT("RobotGoal5", "마지막으로 눈을 켜 주세요. 파란 블록도 웜홀을 지나갈 수 있습니다")
			},
			FLinearColor(0.5f, 0.32f, 0.47f), FLinearColor(0.72f, 0.5f, 0.68f), EPuzzleTheme::Space, ESeaStyle::Reef, EAlienStyle::Robot	// 분홍빛이 도는 연보라
		},
		{
			TEXT("Station"), LOCTEXT("Station", "우주 정거장"), FPuzzleLevel::MakeStation(),
			UStationComponent::StaticClass(), UStationCaseComponent::StaticClass(),
			{
				LOCTEXT("StationGoal1", "파란 전지판을 통로와 웜홀로 차례차례 보내세요"),
				LOCTEXT("StationGoal2", "노란 새싹을 먼저 끼우면 디딤돌이 솟아, 붉은 둥근 창이 멈춰 설 자리가 생깁니다"),
				LOCTEXT("StationGoal3", "파란 로봇팔이 통로의 뚜껑을 엽니다. 보라색 셔틀은 그 입구로 날아 들어가 안쪽에서 끼우세요"),
				LOCTEXT("StationGoal4", "마지막은 도킹 고리입니다. 파란 블록을 받침으로 놓으세요")
			},
			FLinearColor(0.46f, 0.5f, 0.6f), FLinearColor(0.62f, 0.67f, 0.82f), EPuzzleTheme::Space, ESeaStyle::Reef, EAlienStyle::Station	// 푸른빛이 도는 흰 모듈
		},
		{
			TEXT("Wormhole"), LOCTEXT("Wormhole", "웜홀"), FPuzzleLevel::MakeWormhole(),
			UWormholeComponent::StaticClass(), UWormholeCaseComponent::StaticClass(),
			{
				LOCTEXT("WormholeGoal1", "외계의 규칙이 모두 모였습니다. 파란 고리 열쇠를 끼워야 보라색 수정이 지나갈 통로가 열립니다"),
				LOCTEXT("WormholeGoal2", "노란 헬멧을 끼우면 디딤돌이 솟습니다. 붉은 구슬은 그 뒤에 웜홀과 통로로 보내세요"),
				LOCTEXT("WormholeGoal3", "바늘의 구멍은 통로 안쪽에서만 끼울 수 있습니다. 노란 블록과 순서를 맞추세요"),
				LOCTEXT("WormholeGoal4", "마지막 렌즈를 끼우면 다른 은하로 가는 문이 열립니다")
			},
			FLinearColor(0.05f, 0.036f, 0.16f), FLinearColor(0.085f, 0.06f, 0.26f), EPuzzleTheme::Space, ESeaStyle::Reef, EAlienStyle::Wormhole	// 별하늘이 든 짙은 남보라 돌
		},
		{
			TEXT("Cupcake"), LOCTEXT("Cupcake", "컵케이크"), FPuzzleLevel::MakeCupcake(),
			UCupcakeComponent::StaticClass(), UCupcakeCaseComponent::StaticClass(),
			{
				LOCTEXT("CupcakeGoal1", "끈적한 캐러멜에 닿은 부품은 달라붙어 멈추고, 다음에 돌릴 때 다시 떨어집니다. 노란 꽃을 끼우세요"),
				LOCTEXT("CupcakeGoal2", "캐러멜은 파란 부품도 붙잡습니다. 파란 깍지를 끼우면 분홍 크림이 흘러내립니다"),
				LOCTEXT("CupcakeGoal3", "노란 사탕 구슬과 파란 딸기로 케이크를 꾸미세요"),
				LOCTEXT("CupcakeGoal4", "노란 체리를 올리면 초를 꽂을 자리가 열립니다. 마지막으로 초를 꽂으세요")
			},
			FLinearColor(0.66f, 0.34f, 0.1f), FLinearColor(0.8f, 0.44f, 0.14f), EPuzzleTheme::Candy	// 노릇하게 구운 스펀지
		},
		{
			TEXT("Gumball"), LOCTEXT("Gumball", "사탕 뽑기 기계"), FPuzzleLevel::MakeGumball(),
			UGumballComponent::StaticClass(), UGumballCaseComponent::StaticClass(),
			{
				LOCTEXT("GumballGoal1", "말랑한 젤리에 떨어진 부품은 화살표 쪽으로 튕겨 나갑니다. 파란 사탕을 끼우세요"),
				LOCTEXT("GumballGoal2", "노란 껌볼도 젤리에서 튕깁니다. 껌볼을 끼우면 동그란 창이 생깁니다"),
				LOCTEXT("GumballGoal3", "노란 동전과 파란 열쇠를 함께 옮기세요. 젤리는 떨어지는 방향이 맞을 때만 튕깁니다"),
				LOCTEXT("GumballGoal4", "노란 다이얼을 돌리면 막대사탕을 꽂을 자리가 열립니다. 마지막으로 막대사탕을 꽂으세요")
			},
			FLinearColor(0.85f, 0.76f, 0.62f), FLinearColor(0.95f, 0.88f, 0.76f), EPuzzleTheme::Candy, ESeaStyle::Reef, EAlienStyle::Rocket, ECandyStyle::Gumball	// 크림색 자기
		},
		{
			TEXT("Chocolate"), LOCTEXT("Chocolate", "초콜릿 상자"), FPuzzleLevel::MakeChocolate(),
			UChocolateComponent::StaticClass(), UChocolateCaseComponent::StaticClass(),
			{
				LOCTEXT("ChocolateGoal1", "캐러멜에 붙은 부품은 다음에 돌릴 때 다시 떨어집니다. 노란 헤이즐넛을 끼우세요"),
				LOCTEXT("ChocolateGoal2", "파란 아몬드를 끼우면 초콜릿에 통아몬드가 박힙니다"),
				LOCTEXT("ChocolateGoal3", "노란 하트를 먼저 끼우면 막힌 자리가 열려 파란 초콜릿 콘이 들어갑니다"),
				LOCTEXT("ChocolateGoal4", "노란 트러플을 끼울 차례입니다. 파란 블록이 길을 막거나 받쳐 줍니다"),
				LOCTEXT("ChocolateGoal5", "마지막으로 파란 리본을 묶어 선물을 완성하세요")
			},
			FLinearColor(0.2f, 0.07f, 0.026f), FLinearColor(0.26f, 0.092f, 0.034f), EPuzzleTheme::Candy, ESeaStyle::Reef, EAlienStyle::Rocket, ECandyStyle::Chocolate	// 밀크초콜릿
		},
		{
			TEXT("Icecream"), LOCTEXT("Icecream", "아이스크림 트럭"), FPuzzleLevel::MakeIcecream(),
			UIcecreamComponent::StaticClass(), UIcecreamCaseComponent::StaticClass(),
			{
				LOCTEXT("IcecreamGoal1", "젤리로 노란 쿠키 바퀴를 튕겨 구멍에 넣으세요"),
				LOCTEXT("IcecreamGoal2", "노란 아이스크림과 파란 콘을 함께 옮기세요. 끼울 때마다 와플에 맛이 더해집니다"),
				LOCTEXT("IcecreamGoal3", "파란 막대 아이스크림을 끼우면 박하 아이스크림이 녹아내립니다"),
				LOCTEXT("IcecreamGoal4", "노란 종을 울리면 파라솔을 꽂을 자리가 열립니다. 트럭이 곧 출발합니다")
			},
			FLinearColor(0.62f, 0.32f, 0.1f), FLinearColor(0.78f, 0.43f, 0.15f), EPuzzleTheme::Candy, ESeaStyle::Reef, EAlienStyle::Rocket, ECandyStyle::Icecream	// 노릇한 와플
		},
		{
			TEXT("Fountain"), LOCTEXT("Fountain", "초콜릿 분수"), FPuzzleLevel::MakeFountain(),
			UFountainComponent::StaticClass(), UFountainCaseComponent::StaticClass(),
			{
				LOCTEXT("FountainGoal1", "캐러멜은 붙잡고 젤리는 튕겨 냅니다. 둘을 함께 써서 파란 꼬치를 끼우세요"),
				LOCTEXT("FountainGoal2", "노란 마시멜로를 끼우면 생크림이 둘러집니다"),
				LOCTEXT("FountainGoal3", "노란 바나나를 먼저 끼우면 파란 거품기가 들어갈 자리가 열립니다"),
				LOCTEXT("FountainGoal4", "파란 초콜릿 방울을 끼우면 초콜릿이 흘러내립니다"),
				LOCTEXT("FountainGoal5", "마지막은 노란 금구슬입니다. 파란 블록이 받침이 되어 줍니다")
			},
			FLinearColor(0.72f, 0.42f, 0.15f), FLinearColor(0.85f, 0.52f, 0.2f), EPuzzleTheme::Candy, ESeaStyle::Reef, EAlienStyle::Rocket, ECandyStyle::Fountain	// 쇼트케이크
		},
		{
			TEXT("House"), LOCTEXT("House", "과자 집"), FPuzzleLevel::MakeHouse(),
			UHouseComponent::StaticClass(), UHouseCaseComponent::StaticClass(),
			{
				LOCTEXT("HouseGoal1", "과자의 규칙이 모두 모였습니다. 노란 젤리 사탕으로 귀퉁이를 꾸미세요"),
				LOCTEXT("HouseGoal2", "파란 지팡이 사탕을 끼우면 모서리마다 지팡이 사탕이 둘러집니다"),
				LOCTEXT("HouseGoal3", "노란 창에 불을 켜면 파란 고드름을 달 자리가 열립니다"),
				LOCTEXT("HouseGoal4", "노란 하트 쿠키를 끼우고 마지막으로 별을 달아 주세요. 과자 나라로 가는 문이 열립니다")
			},
			FLinearColor(0.46f, 0.2f, 0.065f), FLinearColor(0.6f, 0.28f, 0.09f), EPuzzleTheme::Candy, ESeaStyle::Reef, EAlienStyle::Rocket, ECandyStyle::House	// 진저브레드
		}
	};
	return Cubes;
}

int32 CountOpenThemes(const TSet<int32>& Done)
{
	// 앞 테마부터 차례로 연다. 뒤 테마를 먼저 끝냈어도 건너뛰어 열지 않는다.
	const TArray<FPuzzleCube>& Cubes = GetPuzzleCubes();
	int32 Last = 0;
	int32 FirstLeft = MAX_int32;
	for (int32 Index = 0; Index < Cubes.Num(); ++Index)
	{
		const int32 Theme = static_cast<int32>(Cubes[Index].Theme);
		Last = FMath::Max(Last, Theme);
		if (!Done.Contains(Index))
		{
			FirstLeft = FMath::Min(FirstLeft, Theme);
		}
	}
	return FMath::Min(FirstLeft, Last) + 1;
}

TSet<int32> FindOpenCubes(const TSet<int32>& Done)
{
	TSet<int32> Open = Done;
	for (int32 Index = 0; Index < GetPuzzleCubes().Num(); ++Index)
	{
		if (!Done.Contains(Index))
		{
			Open.Add(Index);
			break;
		}
	}
	return Open;
}

#undef LOCTEXT_NAMESPACE
