# 중력 편향 공방 (Inverted Architect)

두 개의 중력으로 기계를 조립하는 큐브 퍼즐. Unreal Engine 5.9, C++.

- 기획서: [Docs/inverted_architect.md](Docs/inverted_architect.md)
- 퍼즐 규칙: `Source/InvertedArchitect/*/Puzzle` (액터에 의존하지 않는 C++)
- 자동 테스트: `Source/InvertedArchitect/Private/Tests`

에셋은 Git LFS로 관리하므로 클론하기 전에 `git lfs install`이 필요하다.

테스트는 에디터의 **Tools > Session Frontend > Automation**에서 `InvertedArchitect`를 검색해 실행한다.
