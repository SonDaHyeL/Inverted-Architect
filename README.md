# 중력 편향 공방 (Inverted Architect)

두 개의 중력으로 기계를 조립하는 큐브 퍼즐. Unreal Engine 5.9, C++.

- 기획서: [Docs/inverted_architect.md](Docs/inverted_architect.md)
- 퍼즐 규칙: `Source/InvertedArchitect/*/Puzzle` (액터에 의존하지 않는 C++)
- 화면과 조작: `Source/InvertedArchitect/*/Game`
- 자동 테스트: `Source/InvertedArchitect/Private/Tests`

에셋은 Git LFS로 관리하므로 클론하기 전에 `git lfs install`이 필요하다.

## 플레이

`InvertedArchitect.uproject`를 열고 **Play**를 누른다. 기본 맵은 비어 있고, 큐브와 공방은 `APuzzleGameMode`가 만든다.

| 입력 | 기능 |
| :--- | :--- |
| 큐브를 잡고 끌기 | 끄는 쪽으로 큐브 돌리기 |
| `Shift` + 끌기 | 중력 돌리기 (3단계부터) |
| `W` `A` `S` `D` | 큐브 굴리기 |
| `Q` `E` | 제자리에서 돌려 보기 (부품은 그대로) |
| `Shift` + 회전 키 | 중력 돌리기 (3단계부터) |
| `Space` | 구멍이 보이는 쪽으로 시점 돌리기 |
| 우클릭 드래그 / 휠 | 시점 돌리기 / 줌 |
| `Z` / `R` | 되돌리기 / 이 단계 처음부터 |
| `H` | 힌트 (다음에 누를 키 하나) |

## 확인

- 테스트: 에디터의 **Tools > Session Frontend > Automation**에서 `InvertedArchitect`를 검색해 실행한다.
- 정답 보기: 플레이 중 콘솔에 `Architect.Solve`를 입력하면 지금 상태에서 끝까지 자동으로 푼다.
