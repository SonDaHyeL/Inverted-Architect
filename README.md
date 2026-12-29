# Inverted Architect

두 개의 중력으로 기계를 조립하는 큐브 퍼즐. 큐브를 다 풀면 시계, 오르골, 새장 속 태엽 새, 증기 기관차, 등대, 별하늘을 펼치는 천구의, 꽃이 가득한 온실, 물레방아, 연못, 큰 나무, 폭포섬, 네 계절이 펼쳐지는 들판, 산호가 자란 어항, 진주조개가 열리는 보석함, 난파선이 놓인 진열장, 잠수함, 산호에 둘러싸인 해저 신전, 고래가 헤엄치는 바닷속, 발사대에서 떠오르는 로켓, 양을 끌어 올리는 비행접시, 작은 행성을 달리는 탐사차, 태엽 로봇, 우주 정거장, 다른 은하로 이어지는 웜홀, 초를 꽂은 컵케이크, 껌볼이 굴러 나오는 사탕 뽑기 기계, 뚜껑이 열리는 초콜릿 상자, 달리는 아이스크림 트럭, 초콜릿 분수, 과자 나라에 선 과자 집으로 완성된다. Unreal Engine 5.9, C++.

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
| 파란 화살표를 잡고 끌기 (또는 `Shift` + 끌기) | 중력 돌리기 (시계는 3단계, 증기 기관차와 큰 나무는 2단계부터, 나머지는 처음부터) |
| `Space` | 구멍이 보이는 쪽으로 시점 돌리기. 구멍이 서로 반대쪽에 있으면 번갈아 본다 |
| 우클릭 드래그 / 휠 | 시점 돌리기 / 줌 |
| `Z` / `R` | 되돌리기 / 이 단계 처음부터 |
| `H` | 힌트 (다음 한 수) |
| `F11` 또는 `Alt+Enter` | 전체 화면 / 창 모드 (설정에서도 바꿀 수 있다) |
| `Esc` | 메뉴 (에디터에서는 플레이가 끝나므로 화면의 **메뉴** 버튼을 쓴다) |

큐브는 진열장에서 고른다. 풀지 않은 큐브는 잿빛으로 놓여 있고, 완성하면 완성품으로 바뀐다.

## 큐브의 소리와 모델 고치기

큐브의 음악과 모델은 스크립트로 만든다(Node.js 필요). `Tools/make_box_music.js`의 음과 박자나 `Tools/make_box_meshes.js`의 모양을 고친 뒤 에디터를 닫고 실행한다. 오르골은 `Box`, 시계는 `Clock`, 태엽 새는 `Bird`, 증기 기관차는 `Train`, 등대는 `Lighthouse`, 천구의는 `Globe`, 정원은 `Garden`, 물레방아는 `Watermill`, 연못은 `Pond`, 큰 나무는 `Tree`, 폭포섬은 `Island`, 사계절은 `Seasons`, 산호초는 `Reef`, 진주조개는 `Pearl`, 난파선은 `Wreck`, 잠수함은 `Sub`, 해저 신전은 `Temple`, 고래는 `Whale`, 로켓은 `Rocket`, 비행접시는 `Saucer`, 탐사차는 `Rover`, 로봇은 `Robot`, 우주 정거장은 `Station`, 웜홀은 `Wormhole`, 컵케이크는 `Cupcake`, 사탕 뽑기 기계는 `Gumball`, 초콜릿 상자는 `Chocolate`, 아이스크림 트럭은 `Icecream`, 초콜릿 분수는 `Fountain`, 과자 집은 `House`이다. 몸통이나 물, 테마별 효과음처럼 여러 큐브가 함께 쓰는 모델과 소리는 `Common`이다.

```powershell
powershell -ExecutionPolicy Bypass -File Tools/UpdateCube.ps1 Box
```

## 큐브 추가하기

1. `FPuzzleLevel`에 배치를 만든다. 구멍 여섯 개는 서로 다른 면에 둔다. `GridSize`로 축마다 칸 수를 정할 수 있다(모두 175칸까지). `Springs`에 샘을 넣으면 그 단계에 물이 흐른다. 샘의 `OpenedBy`는 수문, 돌기의 `bSeed`는 새싹, `bUrchin`은 성게, `bHatch`는 해치이다. `Vents`에는 공기방울 구멍을, `Tunnels`에는 한가운데를 꿰뚫는 통로를, `Wormholes`에는 웜홀을, `Caramels`에는 캐러멜을, `Jellies`에는 튕겨 낼 방향과 함께 젤리를 넣는다.
2. `UCubeDeviceComponent`를 물려받아 부품마다 깨어나는 장치를, `UCubeCaseComponent`를 물려받아 완성된 겉모습을 만든다.
3. `Source/InvertedArchitect/Private/Game/PuzzleCube.cpp`의 목록에 넣으면 진열장에서 `Theme`의 선반에 놓인다. 한 단에는 여섯 개까지 들어가고, 완성품의 크기는 외장의 조각에 맞춰 정해진다. `PuzzleTests.cpp`의 `AllStages`에도 정답과 함께 넣는다.

## 번역 고치기

화면의 글자는 코드에 한국어로 쓰고(`LOCTEXT`), 영어는 `Content/Localization/Game/en/Game.po`의 `msgstr`에 쓴다. 코드의 한국어를 고치거나 더하면 영어도 다시 써야 한다. 에디터를 닫고 아래를 실행하면 새 글자가 `Game.po`에 나타나고, 번역을 채운 뒤 한 번 더 실행하면 게임에 들어간다.

```powershell
& "C:\Program Files\Epic Games\UE_5.9\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" "$PWD\InvertedArchitect.uproject" -run=GatherText -config=Config/Localization/Game.ini -unattended
```

## 배포판 만들기

언리얼 에디터를 닫고 실행하면 `Packaged/InvertedArchitect-버전-Windows.zip`이 생긴다. 버전은 `Config/DefaultGame.ini`의 `ProjectVersion`이다.

```powershell
powershell -ExecutionPolicy Bypass -File Build/Package.ps1
```

로고는 검은 바탕의 그림을 `Tools/make_logo.js`로 오려 `Textures` 폴더에 두고 `Tools/import_cube_assets.py`로 가져온다. 단추와 판의 그림은 `Tools/make_ui.js`로 그려 같은 방법으로 가져온다. 글꼴(`.ttf`)은 `Fonts` 폴더에 두면 함께 가져온다.

에셋은 C++에서만 불러온다. `Content`에 새 폴더를 만들면 `Config/DefaultGame.ini`의 `DirectoriesToAlwaysCook`에도 적어야 배포판에 들어간다.

## 확인

- 테스트: 에디터의 **Tools > Session Frontend > Automation**에서 `InvertedArchitect`를 검색해 실행한다.
- 천천히 풀기: 플레이 중 `T`나 **천천히 풀기** 버튼을 누르면 지금 단계를 한 수씩 보여주며 풀고 멈춘다. `Shift+T`는 미리 보여주지 않고 완성할 때까지 빠르게 이어서 푼다. 다시 누르거나 큐브를 직접 잡으면 멈춘다. Shipping 배포판에는 없다.
- 빨리 풀기: 콘솔에 `Architect.Solve`를 입력하면 지금 상태에서 끝까지 바로 푼다.
- 진열장: 콘솔에 `Architect.Done 5`를 입력하면 앞의 다섯 개만 완성한 모습으로 진열장을 보여준다. `Architect.Done 30`이면 모든 큐브가 나와 고를 수 있다. 완성 기록은 바꾸지 않는다.
