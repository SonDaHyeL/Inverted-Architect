#include "Game/PuzzleCube.h"

#include "Game/BirdCageCaseComponent.h"
#include "Game/ClockCaseComponent.h"
#include "Game/ClockworkBirdComponent.h"
#include "Game/ClockworkComponent.h"
#include "Game/MusicBoxCaseComponent.h"
#include "Game/MusicBoxComponent.h"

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
			FLinearColor(0.055f, 0.021f, 0.009f), FLinearColor(0.17f, 0.065f, 0.018f)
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
			FLinearColor(0.075f, 0.014f, 0.01f), FLinearColor(0.2f, 0.035f, 0.02f)
		},
		{
			TEXT("Bird"), LOCTEXT("Bird", "태엽 새"), FPuzzleLevel::MakeClockworkBird(),
			UClockworkBirdComponent::StaticClass(), UBirdCageCaseComponent::StaticClass(),
			{
				LOCTEXT("BirdGoal1", "파란 화살표를 끌어 파란 부품을 넣으세요"),
				LOCTEXT("BirdGoal2", "큐브를 굴려 노란 부품을 넣으세요"),
				LOCTEXT("BirdGoal3", "노란 블록은 받침입니다. 파란 부품이 걸릴 자리로 옮겨 두세요"),
				LOCTEXT("BirdGoal4", "파란 알의 구멍은 아직 닫혀 있습니다. 먼저 노란 부품의 받침으로 쓰세요"),
				LOCTEXT("BirdGoal5", "알의 구멍이 열렸습니다. 노란 부품과 알을 같은 색 구멍에 각각 넣으세요")
			},
			FLinearColor(0.018f, 0.038f, 0.026f), FLinearColor(0.04f, 0.1f, 0.065f)
		}
	};
	return Cubes;
}

#undef LOCTEXT_NAMESPACE
