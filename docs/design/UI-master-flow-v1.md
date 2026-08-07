# Tamer UI Master Flow v1

## 1. 목적

이 문서는 Tamer의 확정된 3계층 게임 루프를 PC UI 화면으로 번역한 구현 기준서다.
화면마다 다음 네 가지를 고정한다.

1. 플레이어가 어떤 순서로 경험하는가
2. 화면을 만들기 위해 어떤 데이터와 위젯이 필요한가
3. 각 표시와 버튼은 무슨 기능인가
4. 버튼을 누르면 어느 화면 또는 게임 상태로 이동하는가

대상 해상도는 우선 `1920×1080`, 입력은 키보드+마우스다. 컨트롤러 표시는
후속 대응으로 남기되, 포커스 이동이 가능한 구조로 만든다.

## 2. 확정 게임 규칙

- 전체 루프: `Setting → Episode → Route Map → Encounter × 3~5 → Result → Setting`.
- 데모 범위: Episode 1 Toto/Grass, 3~5 stages, episode boss.
- 실패 표현은 죽음이 아니라 `Retreat`. Essence와 Lore는 유지하고 run 전용
  Party/Augment/Relic/Gold/Evolution은 정산 후 소멸한다.
- Capture는 전투 중 진정 게이지가 아니다. 전투 종료 후 defeated monsters를
  확률 판정하여 후보를 만들고, 후보 중 하나를 cost budget 안에서 선택한다.
- Capture Mark는 후보 등장 확률을 높인다. Master Mark만 100%다.
- Synergy는 `Origin × Function`의 2-trait 구조이며 threshold는 2/4다.
  Element는 Water > Fire > Grass 전술 상성이고 Neutral은 ×1.0이다.
- Party cost capacity는 기본 3, 영구 성장으로 최대 9다. slot 수와 cost 합계는
  같은 개념이 아니다.
- Relic은 run 중 최대 4개다.

## 3. 정보 구조와 전체 이동

```text
S00 Loading
  └─ Press Any Key → S01 Main Menu
      ├─ Continue / Game Start → S02 Setting Hub
      ├─ Option → S18 Options
      └─ Exit → Desktop

S02 Setting Hub
  ├─ Expedition → S03 Episode Select
  ├─ Vessel → S14 Vessel Upgrade
  ├─ Roster → S15 Roster
  ├─ Training → S16 Training
  ├─ Lore → S17 Lore Archive
  └─ Main Menu → S01 Main Menu

S03 Episode Select
  ├─ Episode card → S04 Party Setup
  └─ Back → S02 Setting Hub

S04 Party Setup
  ├─ Begin Expedition → S05 Route Map
  └─ Back → S03 Episode Select

S05 Route Map
  ├─ Battle / Elite / Boss node → S06 Combat HUD
  ├─ Event node → S11 Event
  ├─ Rest node → S12 Rest & Shop
  └─ Augment node → S10 Augment Choice

S06 Combat HUD
  ├─ Normal clear → S07 Capture Choice 또는 S09 Reward Summary
  ├─ Boss clear → S13 Boss Outcome
  ├─ Trainer down → S19 Expedition Result: Retreat
  └─ Pause → S20 Pause

S07 Capture Choice
  ├─ Recruit → S08 Party Swap(예산 초과 시) 또는 S09 Reward Summary
  ├─ Convert / Skip → S09 Reward Summary
  └─ No candidate → S09 Reward Summary

S08 Party Swap
  ├─ Confirm Swap → S09 Reward Summary
  └─ Cancel Recruit → S07 Capture Choice

S09 Reward Summary
  ├─ Continue → S05 Route Map
  └─ Final node resolved → S19 Expedition Result

S10 Augment Choice → S09 Reward Summary
S11 Event → S09 Reward Summary 또는 S05 Route Map
S12 Rest & Shop → S09 Reward Summary 또는 S05 Route Map
S13 Boss Outcome → S19 Expedition Result
S19 Expedition Result → S02 Setting Hub
S20 Pause → S06 Combat HUD / S01 Main Menu
```

## 4. 공통 레이아웃 규칙

### Global top bar

- 좌측: 현재 위치(`Setting`, `Episode 1`, zone/node 이름).
- 중앙: episode 진행도와 현재 depth.
- 우측: run Gold, permanent Essence, Settings/Pause 진입.
- 전투에서는 permanent Essence를 숨기고 run 자원과 전투 정보만 남긴다.

### Selection language

- 선택 가능: 밝은 테두리 + hover 상승 + 명확한 pointer.
- 선택됨: 고정 accent 테두리 + check 또는 banner.
- 잠김: 명도 감소 + 자물쇠 + 잠금 이유.
- 예산 초과: 빨강만 사용하지 말고 `필요 Cost / 남은 Cost` 문구를 함께 표시.
- 확률: 후보가 뜨기 전에는 Class base chance와 Mark 보너스를 보여주고,
  실제 후보 화면에서는 이미 판정된 결과만 표시한다.

### Modal rules

- 선택을 취소할 수 있으면 `Back/Cancel`을 좌하단에 둔다.
- run 소멸 또는 후퇴처럼 되돌릴 수 없는 행동은 confirmation modal을 사용한다.
- `Continue`는 다음 단계가 하나뿐일 때만 사용한다. 선택지가 있으면 선택의
  결과를 버튼명으로 쓴다.

## 5. 화면별 기능 명세

### S00 Loading — 기존 `WBP_Loading`

- 목적: 초기 로딩과 입력 대기.
- 필요 데이터: loading complete, minimum display time.
- 표시: key art, logo, `Loading...`, 완료 후 `Press Any Key`.
- 입력: 아무 키 → S01.
- 구현 원칙: 기존 asset을 확장하며 재작성하지 않는다.

### S01 Main Menu — 기존 `WBP_MainMenu`

- `Game Start/Continue`: S02 Setting Hub.
- `Option`: S18 Options modal/full screen.
- `Exit`: confirmation 후 application quit.
- `Setting`이라는 기존 버튼명은 거점 화면과 혼동되므로 최종 UI에서는
  `Game Start/Continue`가 Setting Hub로 들어가게 한다.

### S02 Setting Hub — 신규 `WBP_SettingHub`

- 목적: 영구 성장과 원정 출발의 중심 화면.
- 핵심 CTA: `Expedition` → S03.
- 보조 카드:
  - `Vessel`: current/max cost capacity → S14.
  - `Roster`: unlocked starting monsters → S15.
  - `Training`: capture chance/reroll/stock bonuses → S16.
  - `Lore`: encyclopedia, boss lineage, Hope tracking → S17.
- 상단: permanent Essence, latest Lore notification, Discipline level.
- `Main Menu` → S01.

### S03 Episode Select — 신규 `WBP_EpisodeSelect`

- 카드 정보: episode number, boss/region image, element icons, stage range,
  completion state, reward preview, lock reason.
- 데모에서는 Episode 1만 활성화하고 Ep2~4는 잠금 미리보기로 둔다.
- `Episode 1: Toto / Grass` 카드 → S04.
- `Back` → S02.

### S04 Party Setup — 신규 `WBP_PartySetup`

- 목적: 원정 시작 roster를 cost budget 안에서 편성.
- 좌측: available roster, filter by Element/Origin/Function/Cost.
- 중앙: selected party slots 1~9.
- 우측: `Used Cost / Capacity`, element coverage, Origin/Function 2/4
  synergy preview, upcoming episode elements.
- `Begin Expedition`: selected party가 1명 이상이고 cost 합이 capacity 이하일 때
  활성화 → run state 초기화 → S05.
- `Remove`, `Auto Fill`, `Clear`, `Back` 제공.
- over-budget이면 시작 버튼 disabled + 초과 원인을 문장으로 표시.

### S05 Route Map — 기존 native `UTamerRunScreen`을 향후 UMG로 통합

- 목적: 현재 reachable node 중 다음 encounter 선택.
- 모든 node는 type icon과 element icon을 상시 표시한다.
- type: Battle, Elite, Event, Rest, Augment, Boss.
- 상태: resolved / reachable / locked. edge도 같은 상태를 색과 선 굵기로 표시.
- node hover card: 예상 element, node type reward, known monster pool 범위.
- reachable node click:
  - Battle/Elite/Boss → S06.
  - Event → S11.
  - Rest → S12.
  - Augment → S10.
- 좌측 drawer: current party, HP/down, cost, active synergies.
- 우측 drawer: run Gold, Augments, Relics 0/4, weapon, marks.

### S06 Combat HUD — 기존 `WBP_TamerHUD` 확장 유지

- 좌측: party members, HP/down, element, selected highlight, page 1~5/6~9.
- 상단 중앙: boss HP/phase 또는 encounter progress.
- 우상단: current node, enemy element, objective.
- 하단 중앙: command legend `Q Attack / E Follow / R Free Hunt`, targeting.
- 우하단: player Skill 1/2 cooldown, dodge, equipped weapon, capture mark stock.
- world feedback: telegraph, weakness window, fracture/environment prompt,
  phase transition, status effects.
- clear → S07 if candidates were rolled; otherwise S09.
- Trainer down → S19 Retreat.
- `Esc` → S20.

### S07 Capture Choice — 신규 `WBP_CaptureChoice`

- 목적: 확률 판정을 통과한 defeated monster 후보 중 최대 하나 선택.
- 카드: portrait, name, Class/Tier, Element, Origin, Function, Cost, current
  capacity impact, core skill preview.
- `Recruit`: 예산 내면 Allied 전환 후 S09.
- 예산 초과면 S08.
- `Convert to Essence`: 해당 후보를 포기하고 permanent Essence 정산 → S09.
- `Skip All`: 모든 미선택 후보를 Essence로 변환 → confirmation → S09.
- 표시 금지: soothe/calming gauge, 전투 중 축적 게이지.

### S08 Party Swap — 신규 `WBP_PartySwap`

- 목적: capture 대상 영입 시 cost 초과를 명시적으로 해결.
- 상단: incoming monster + required cost.
- 본문: current party cards, remove 선택 시 예상 cost와 synergy 변화 실시간 표시.
- `Confirm Swap`: cost가 capacity 이하일 때만 활성 → S09.
- `Cancel Recruit` → S07.

### S09 Reward Summary — 신규 `WBP_RewardSummary`

- 즉시 보상: run Gold, permanent Essence, deployed monster XP.
- 변화 표시: level/evolution readiness, new relic/augment/weapon changes.
- `Continue`: 다음 reachable node가 있으면 S05; episode 종료면 S19.
- 이 화면은 결과를 읽는 화면이며 새 보상을 중복 선택하지 않는다.

### S10 Augment Choice — 신규 `WBP_AugmentChoice`

- 욕망 Augment 3장 중 1장 선택.
- 카드: name, concise effect, affected party/condition, synergy keyword.
- 선택 후 confirmation 없이 즉시 run state 반영 → S09.
- reroll이 허용되면 run currency cost와 remaining reroll을 버튼에 함께 표시.

### S11 Event — 신규 `WBP_Event`

- illustration, event text, 2~3 choices, exact cost/reward/risk preview.
- choice → result text → `Continue` → S09 또는 S05.
- 숨은 확률은 결과 전 수치 대신 위험 등급으로 표시할 수 있다.

### S12 Rest & Shop — 신규 `WBP_RestShop`

- tab: `Rest`, `Evolution`, `Shop`.
- Rest: full recovery summary.
- Evolution: eligible monster와 branching direction, stage ×1.6 preview.
- Shop: mark, relic, temporary weapon upgrade, recovery, low-rate monster,
  reroll. Boss/Elite monster 판매 금지.
- `Leave`: 구매/진화 정산 후 S09 또는 S05.

### S13 Boss Outcome — 신규 `WBP_BossOutcome`

- `처치 (Slay)`: large Essence + safe outcome → S19.
- `Purify Capture`: matching high/master mark 조건과 chance를 명시하고 시도.
- 성공: boss joins at high cost + good-ending Lore → S19 Success.
- 실패: boss not recruited, outcome copy와 보상 표시 → S19.
- 별도 purification mini-game이나 soothe gauge는 만들지 않는다.

### S14 Vessel Upgrade — 신규 `WBP_VesselUpgrade`

- current cost capacity, next capacity, max 9, Essence cost.
- `Upgrade`: 충분한 Essence + 미달 cap일 때 purchase confirmation.
- `Back` → S02.

### S15 Roster — 신규 `WBP_Roster`

- unlocked starting monsters, detail/compare, favorite/filter.
- permanent unlock 상태만 관리하며 run party를 직접 바꾸지 않는다.
- `Back` → S02.

### S16 Training — 신규 `WBP_Training`

- permanent capture chance/reroll/mark-stock upgrades.
- Master Mark는 Setting 구매 목록에 절대 넣지 않는다.
- `Back` → S02.

### S17 Lore Archive — 신규 `WBP_LoreArchive`

- tabs: encyclopedia, boss lineage, Hope tracking.
- locked entry는 silhouette + unlock hint.
- `Back` → S02.

### S18 Options — 기존 placeholder를 확장

- Graphics, Audio, Controls, Accessibility.
- `Apply`, `Reset`, `Back`; 호출한 화면으로 복귀.

### S19 Expedition Result — 신규 `WBP_ExpeditionResult`

- Success 또는 Retreat를 죽음 표현과 분리한다.
- permanent: gained Essence, unlocked Lore, meta unlock notification.
- lost: run Gold, run party, Augments, Relics, temporary Evolution/weapon state.
- timeline: visited nodes and boss outcome.
- `Return to Setting` → run state 정리 후 S02.
- retry는 즉시 전투 재시작이 아니라 Setting을 거쳐 새 terrain/map seed로 시작한다.

### S20 Pause — 신규 `WBP_Pause`

- `Resume` → S06.
- `Options` → S18, back destination S20.
- `Retreat`: confirmation → S19 Retreat.
- `Main Menu`: run 소멸 경고 후 S01.

## 6. 버튼 이동 매트릭스

| 화면 | 버튼/입력 | 조건 | 결과 |
|---|---|---|---|
| Loading | Any Key | loading complete | Main Menu |
| Main Menu | Game Start/Continue | 항상 | Setting Hub |
| Main Menu | Option | 항상 | Options |
| Main Menu | Exit | 확인 | Desktop |
| Setting Hub | Expedition | 항상 | Episode Select |
| Setting Hub | Vessel/Roster/Training/Lore | 항상 | 해당 meta 화면 |
| Episode Select | Episode card | unlocked | Party Setup |
| Party Setup | Begin Expedition | party≥1, cost≤capacity | Route Map |
| Route Map | Reachable node | reachable, unresolved | node type 화면 |
| Combat | Clear | encounter resolved | Capture 또는 Reward |
| Combat | Trainer down | HP≤0 | Retreat Result |
| Capture | Recruit | cost≤capacity | Reward |
| Capture | Recruit | cost>capacity | Party Swap |
| Capture | Convert/Skip | 확인 | Reward |
| Party Swap | Confirm | resulting cost≤capacity | Reward |
| Reward | Continue | boss/final 아님 | Route Map |
| Boss Outcome | 처치/Purify Capture | boss resolved | Result |
| Result | Return to Setting | 정산 완료 | Setting Hub |

## 7. Unreal 화면 소유와 필요한 자산

### 기존 자산 — 유지·확장

- `/Game/Tamer/UI/Widgets/WBP_Loading`
- `/Game/Tamer/UI/Widgets/WBP_MainMenu`
- `/Game/Tamer/UI/Widgets/WBP_TamerHUD`
- `/Game/Tamer/UI/Widgets/WBP_PartySlot`
- `/Game/Tamer/UI/Widgets/WBP_BossBar`
- `/Game/Tamer/UI/Widgets/WBP_Result`
- `/Game/Tamer/UI/Entry/BP_EntryUIManager`
- `/Game/Tamer/UI/Entry/BP_EntryPlayerController`
- `/Game/Tamer/UI/Entry/BP_EntryGameMode`

### 신규 P0 — 데모 플레이 루프

- `WBP_SettingHub`
- `WBP_EpisodeSelect`, `WBP_EpisodeCard`
- `WBP_PartySetup`, `WBP_MonsterCard`, `WBP_SynergySummary`
- `WBP_MapSelect`, `WBP_MapNode` 또는 native map presentation의 UMG 교체
- `WBP_CaptureChoice`, `WBP_CaptureCard`
- `WBP_PartySwap`
- `WBP_RewardSummary`
- `WBP_ExpeditionResult`
- `WBP_Pause`

### 신규 P1 — encounter와 meta 확장

- `WBP_AugmentChoice`, `WBP_AugmentCard`
- `WBP_Event`
- `WBP_RestShop`, `WBP_ShopItem`
- `WBP_BossOutcome`
- `WBP_VesselUpgrade`, `WBP_Roster`, `WBP_Training`, `WBP_LoreArchive`
- `WBP_Options`

### 공통 데이터/API 필요

- persistent meta: Essence, unlocked episodes/roster/lore, capacity, training upgrades,
  Discipline.
- run state: current episode/node, party snapshots, cost/capacity, Gold, Augments,
  Relics, weapon, marks, defeated IDs, capture candidates.
- presentation data: localized text, icons, portraits, rarity colors, element icons,
  input glyphs.
- navigation owner: one UI flow owner in GameInstance/UI manager. Widget가 직접
  임의의 level을 열거나 서로를 생성하지 않는다.

## 8. 우선순위와 구현 순서

### P0-A — 실제 게임용 Production UI 시안

1. Setting Hub
2. Episode Select
3. Party Setup
4. Route Map
5. Combat HUD
6. Capture Choice / Party Swap
7. Reward Summary
8. Expedition Result

### P0-B — Unreal vertical slice

1. 공통 navigation owner와 screen enum/state
2. Setting → Episode → Party → Map
3. 기존 Combat 진입과 HUD 보존
4. clear → Capture → Reward → Map
5. boss/retreat → Result → Setting

### P1

Rest/Shop, Augment, Event, Boss Outcome, Vessel/Roster/Training/Lore.

## 9. Production UI 시안 검수 기준

- 한눈에 현재 계층이 Setting/Map/Encounter/Result 중 어디인지 알 수 있다.
- 모든 버튼의 목적지와 disabled 이유가 명확하다.
- cost slot 수와 cost budget이 혼동되지 않는다.
- Capture가 combat gauge처럼 보이지 않는다.
- Element와 Origin/Function을 같은 시너지 체계처럼 표현하지 않는다.
- Retreat가 Game Over/Death로 표기되지 않는다.
- 1920×1080에서 핵심 정보가 겹치지 않으며 80% UI scale에서도 읽힌다.
- 기존 `WBP_TamerHUD` 기능을 삭제하거나 처음부터 재구축하지 않는다.
- 포트폴리오 보드, 모바일 앱, 웹 대시보드, 가짜 디바이스 목업 형태로 만들지
  않는다. 실제 플레이 화면을 가리는 설명 문구나 디자인 발표용 주석은 별도
  handoff 문서에만 둔다.
- 모든 시안은 게임의 실제 `1920×1080` 전체 화면으로 제공하고, UMG에서 바로
  옮길 수 있도록 pixel size, anchor, alignment, padding, z-order, visibility,
  focus, hover/pressed/disabled 상태를 함께 명시한다.
