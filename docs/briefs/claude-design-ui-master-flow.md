# Claude Design Prompt — Tamer UI Master Flow

아래 프롬프트 전체를 Claude Design에 그대로 전달한다.

---

당신은 PC 로그라이트 액션 게임의 Lead UX/UI Designer다. 제품 코드는 작성하지
말고, Unreal Engine 5.8에서 UMG로 구현 가능한 클릭형 UX 시안과 개발 명세를
제작하라. 결과는 한국어로 작성하되 Unreal asset 이름과 기술 식별자는 영어로
유지하라.

## 프로젝트

- 게임: Tamer
- 화면: 1920×1080 PC, keyboard+mouse 우선, controller focus 확장 가능 구조
- 핵심 루프:
  `Setting → Episode 선택 → 3~5개 branching stage → Episode Boss → Result → Setting`
- 데모: Episode 1 Toto/Grass.
- 실패는 Death가 아니라 `Retreat`; Essence/Lore는 유지하고 run-only 성장과 map은
  초기화된다.

## 확정 규칙 — 절대 변경 금지

1. Capture는 전투 중 soothe/calming gauge가 아니다. 전투 종료 후 defeated
   monsters를 tier 확률로 roll한 후보 중 하나를 선택한다.
2. Capture Mark는 등장 확률을 높이며 Master Mark만 100%다. Master Mark는
   Setting에서 판매하지 않는다.
3. Party cost capacity는 기본 3에서 영구 성장으로 최대 9다. 9 slots와 cost
   budget은 서로 다른 값이다.
4. Element 상성은 Water > Fire > Grass, Neutral ×1.0이다.
5. Synergy는 Origin × Function 두 trait의 threshold 2/4다. Element를 synergy로
   합치지 않는다.
6. Relic은 run당 최대 4개다.
7. Boss 종료 선택은 `처치 (Slay)` 또는 `Purify Capture`다. 별도 purification
   mini-game은 없다.
8. Route node type은 Battle, Elite, Event, Rest, Augment, Boss이며 각 node에
   Element icon을 항상 표시한다.

## 전투 UX

- auto-battle party + trainer command: Q Attack, E Follow, R Free Hunt,
  number 1~9 individual select, Tab page switch, player skills, Space dodge.
- player weapons: Slingshot(capture/range), Suit(tank/knockback),
  Dagger(melee damage), Staff(support), Whip(debuff).
- readability: Telegraph → Weakness Window → Environment Fracture → Phase Change.
- status: Fracture, Tetanus(DoT ×3), Stun, Slow, Knockdown.

## 필요한 화면과 정확한 이동

1. Loading → Any Key → Main Menu.
2. Main Menu → Game Start/Continue → Setting Hub; Option → Options; Exit → Desktop.
3. Setting Hub → Expedition / Vessel / Roster / Training / Lore.
4. Expedition → Episode Select → Episode card → Party Setup.
5. Party Setup → Begin Expedition → Route Map.
6. Route Map node:
   Battle/Elite/Boss → Combat, Event → Event, Rest → Rest&Shop,
   Augment → Augment Choice.
7. Combat clear → Capture Choice if candidates exist, otherwise Reward Summary.
8. Capture Recruit:
   within capacity → Reward; over capacity → Party Swap → Reward.
   Convert/Skip → Essence conversion → Reward.
9. Reward Continue → Route Map; final resolved → Expedition Result.
10. Boss clear → Boss Outcome(처치/Purify Capture) → Expedition Result.
11. Trainer down → Expedition Result: Retreat.
12. Expedition Result → Return to Setting → Setting Hub.

## 기존 Unreal UI — 폐기하거나 재작성하지 말 것

- WBP_Loading
- WBP_MainMenu
- WBP_TamerHUD
- WBP_PartySlot
- WBP_BossBar
- WBP_Result
- BP_EntryUIManager / BP_EntryPlayerController / BP_EntryGameMode

기존 Combat HUD에는 player HP, command, wave, boss, party slots 1~9,
selection/page, Skill1/2 cooldown, Victory/Defeat feedback가 있다. 확장 설계를
제안하되 기능을 삭제하지 마라.

## 반드시 설계할 P0 화면

- Setting Hub
- Episode Select + Episode Card
- Party Setup + Monster Card + Synergy/Cost summary
- Route Map + Map Node
- Combat HUD extension
- Capture Choice + Capture Card
- Party Swap
- Reward Summary
- Expedition Result(Success/Retreat)
- Pause

P1 화면은 Rest&Shop, Augment Choice, Event, Boss Outcome,
Vessel/Roster/Training/Lore/Options다.

## 시각 방향

처음부터 한 스타일을 독단적으로 확정하지 말고 다음 3개 방향을 짧게 비교한 뒤
가장 적합한 하나를 추천하라.

- dark fairy-tale field journal
- luminous spirit ecology / glass HUD
- warm trainer workshop + dangerous expedition contrast

추천 방향에서는 Setting과 Expedition의 감정 대비, color tokens, typography,
panel/rarity/element/icon 규칙을 정의하라. 색상만으로 상태를 구분하지 마라.

## 산출물

1. `UI Information Architecture`: 전체 screen tree와 계층.
2. `Screen-by-Screen Spec`: 각 화면의 목적, 필요한 데이터, component,
   primary/secondary action, empty/loading/error/locked state.
3. `Navigation Matrix`: 모든 button/input의 조건, destination, transition.
4. `P0 Click-through Prototype`: 1920×1080 기준으로 위 P0 화면을 연결한
   clickable prototype. 실제 데이터가 없으면 believable sample data를 쓰되
   임시값이라고 표시한다.
5. `Combat HUD Annotation`: safe zones, hierarchy, status/telegraph/weakness/
   fracture/phase feedback 위치.
6. `Design System Starter`: spacing, type scale, color tokens, buttons, cards,
   tabs, modal, tooltip, focus, disabled/locked/error states.
7. `Unreal Handoff`: Widget Blueprint 후보 이름, reusable child widgets,
   data inputs, event dispatchers, animation/transition durations.
8. `Open Questions`: 구현을 막는 질문만 최대 5개. 확정 규칙을 다시 묻지 마라.

## 검수 조건

- 플레이어가 현재 Setting/Map/Encounter/Result 중 어디인지 즉시 안다.
- 모든 버튼은 누르면 어디로 가는지 label 또는 context로 예측 가능하다.
- disabled button은 이유가 보인다.
- cost budget과 slots를 혼동하지 않는다.
- Capture를 전투 중 게이지로 표현하지 않는다.
- Retreat를 Death/Game Over로 표현하지 않는다.
- Element와 Origin/Function을 별개 축으로 표현한다.
- 기존 WBP_TamerHUD를 보존한다.

먼저 전체 IA와 navigation을 확정한 다음, P0 prototype과 Unreal handoff를 작성하라.
추가 질문 때문에 작업을 멈추지 말고 안전한 UX 기본값을 사용한 뒤 Open Questions에
가정으로 기록하라.

---
