# project_tamer 🐾

테이밍 펫 액션 게임 프로토타입 (Unreal Engine 5.8, C++).
**펫 3마리 + 몬스터 1종을 레벨에 자동 배치하고 서로 싸우게 하는 "작동 확인" 버전.**

---

## 지금 들어있는 것

| 클래스 | 역할 |
|--------|------|
| `ABaseCreature` | 펫·몬스터 공통 베이스 (체력/데미지/이동/공격, 색상 구분) |
| `APetCharacter` | 테이밍 펫. 평소엔 주인 따라다니고, 몬스터 보이면 달려가 공격 |
| `AMonsterCharacter` | 몬스터 1종. 가까운 펫을 쫓아가 공격 |
| `ATamerGameMode` | 시작하면 플레이어 주변에 펫 3마리 + 몬스터 1마리 **자동 스폰** |
| `FCreatureStats` | 능력치 구조체 (나중에 DataTable/CSV 밸런싱용 Row Struct) |

펫 3종 (`PetTypes.h` 에서 능력치 조정):
- 🔵 **Guardian(수호자)** — 느리지만 체력 높음
- 🔴 **Hunter(추격자)** — 공격력 높고 어그로 넓음
- 🟢 **Scout(정찰자)** — 빠르지만 약함

몬스터는 🟣 보라색으로 표시됨. (스켈레탈 메시 없이 엔진 기본 실린더로 눈에 보이게 함)

---

## 열어서 테스트하는 법 (UE 5.8)

1. `Tamer.uproject` **우클릭 → Generate Visual Studio project files**
2. `Tamer.uproject` 더블클릭 → "빌드할까요?" 나오면 **예** (C++ 컴파일)
3. 에디터가 열리면 **File → New Level → Basic** (바닥 있는 레벨 생성)
4. 상단 **▶ Play** 클릭

→ 플레이어 주변에 색깔 다른 펫 3마리와 보라 몬스터가 뜨고,
   펫들이 몬스터에게 달려가 싸우기 시작하면 성공.
   (Output Log 에 `[Tamer]` 스폰/피격/사망 로그가 찍힘)

> 💡 게임모드는 `Config/DefaultEngine.ini` 에서 전역 지정돼 있어서
> **어떤 레벨을 열어도 자동으로 펫/몬스터가 스폰**됨. 레벨에 직접 배치할 필요 없음.

---

## 다음 단계 (여기부터 확장)

- **삼인칭 캐릭터 붙이기**: `TamerGameMode.cpp` 의 `DefaultPawnClass` 를
  삼인칭 템플릿 `BP_ThirdPersonCharacter` 로 교체
- **Behavior Tree 로 이전**: 지금 `PetCharacter::Tick` 에 있는 판단 로직
  (몬스터 탐색 → 추격 → 공격 / 없으면 주인 따라가기) 을 BT + Blackboard 로 옮기면
  그대로 BT 학습 예제가 됨
- **마킹 시스템**: 플레이어가 지정한 대상만 펫이 공격하도록 Blackboard 키 추가
- **밸런싱**: `FCreatureStats` 를 Row Struct 로 하는 DataTable 만들고 CSV 로 조정

---

## 참고

이 코드는 클라우드(git) 환경에서 생성됐고, 로컬에서 컴파일하면 바로 돌아가는 뼈대야.
에디터에 실시간으로 액터를 스폰하는 UE 5.8 MCP 워크플로우는 **네 PC에서
Claude Code + ModelContextProtocol 플러그인**으로 따로 연결해야 함.
