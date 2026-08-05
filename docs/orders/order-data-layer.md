# Order — Data Layer (Blueprint Structs + DataTables)

Source of truth: `docs/data/*.csv` + `docs/data/README.md`, and Notion
**"스토리 × 로그라이크 통합 설계 (P.A.T.I 기반)"** and its system sub-docs.
This order stands up the roguelike data layer for the demo.

> **실행 주의:** 이 문서 앞부분의 기존 Enum/Struct/21행 실행 기록은
> 마이그레이션 근거로만 보존한다. 실제 신규 작업은 문서 하단
> `데이터 스키마 개정 (2026-07-31)`을 정본으로 사용하며, 구
> `E_Rarity/E_Class/E_Role` 구조를 다시 만들거나 재임포트하지 않는다.

## Editor / repository roots

- Unreal Content Browser: `/Game/Tamer/Data/`
- Repository: `C:\develop\project_tamer\Unreal\Content\Tamer\Data\`

## Approach & constraint (read first)

- Unreal supports a **Blueprint User Defined Struct** as a DataTable
  `Row Structure`. The existing project asset pair
  `S_TamerWaveRow → DT_TamerWaves` already proves this path in PIE.
- Under **D-0009 (Blueprint-first)** and the D-0018 correction to D-0017, the
  demo uses **Blueprint Enums + Blueprint Structs + DataTables** — no C++, no
  `Source/` module, and no duplicate array-backed database Data Asset.
- The `docs/data/*.csv` files are the **authoring source of truth**. Their first
  `Name` column becomes the DataTable row key; it is not duplicated as a field
  inside the row struct.
- CSV enum strings must exactly match their Blueprint Enum display names.
  Preflight corrections: `MON_20.Skill1Type` uses `AOE`; the unused
  `Mixed/All` element concepts are removed, `MON_19` uses `Water`, and the
  final boss `MON_20` alone uses the `Neutral` element.
- **Demo scope only:** populate the `DemoIncluded=TRUE` / C-tier subset now.
  Full 20-roster/15-augment data is entered incrementally after the demo.

## Priority tiers
- 🟢 **Demo-essential:** enums → structs → `DT_Monster` (C-tier 4 + 토토) →
  lookup + read test.
- 🟡 **Demo-support:** `DT_Skill` (demo skills) + `DT_Augment` (분노/탐식 6).
- ⚪ **Later:** `DT_Zone`, `DT_TypeChart`, `DT_TrainerUpgrade`; full rows.

## 🟢 1. Blueprint Enums
Create under `/Game/Tamer/Data/Enums/`:
- `E_Element` — Grass, Water, Fire, Neutral
- `E_Rarity` — Common, Rare, Boss
- `E_Class` — C, B, A, S, SS
- `E_Desire` — Wrath, Gluttony, Fear, Pride, Greed
- `E_SkillType` — Melee, MeleeAOE, Ranged, AOE, Charge, Channel, Buff, Debuff, DoT, CC
- `E_Role` — Tank, Melee, Ranged, Control, Support
- `E_NodeType` — Start, Battle, Elite, Event, Rest, Augment, Boss
  - `Start`: 매 런 최초 진입 전투 노드. `ZONE_01`이 사용하며
    `MonsterSet`을 가질 수 있다.

## 🟢 2. Blueprint Structs
Create under `/Game/Tamer/Data/Structs/`. Field names mirror the CSV headers.

**`S_MonsterRow`** (mirrors `DT_Monster.csv` after the `Name` row-key column)
- `DisplayName`(Text) · `Element`(E_Element) · `Cost`(int) ·
  `Rarity`(E_Rarity) · `Class`(E_Class) · `Role`(E_Role) · `BaseHP`(float) · `BaseAttack`(float) ·
  `AttackRange`(float) · `MoveSpeed`(float) · `EvoStages`(int) · `EvolveXP`(int) ·
  `Skill1`(Name) · `Skill1Type`(E_SkillType) · `Skill2`(Name) · `Skill2Type`(E_SkillType)

**`S_SkillRow`** (mirrors `DT_Skill.csv` after the `Name` row-key column)
- `DisplayName`(Text) · `Type`(E_SkillType) · `TelegraphSec`(float) ·
  `Range`(float) · `DamageMult`(float) · `Cooldown`(float) · `StatusEffect`(Name) · `Note`(Text)

**`S_AugmentRow`** (mirrors `DT_Augment.csv` after the `Name` row-key column)
- `DisplayName`(Text) · `Desire`(E_Desire) · `Effect`(Name) ·
  `Value`(float) · `DemoIncluded`(bool)

**`S_SynergyRow`** (mirrors `DT_Synergy.csv` after the `Name` row-key column)
- `DisplayName`(Text) · `Type`(Name: Element/Role) · `Tier1Count`(int) ·
  `Tier1Effect`(Text) · `Tier2Count`(int) · `Tier2Effect`(Text) · `DemoIncluded`(bool)

## 🟢 3. DataTables (storage + lookup)
Create under `/Game/Tamer/Data/Tables/`:
- `DT_Monster` — `Row Structure = S_MonsterRow`
- `DT_Skill` — `Row Structure = S_SkillRow`
- `DT_Augment` — `Row Structure = S_AugmentRow`
- `DT_Synergy` — `Row Structure = S_SynergyRow`

Import the matching `docs/data/*.csv` file into each table. Runtime lookup uses
the native Blueprint node `Get Data Table Row`:
- `Data Table` = the matching `DT_*` asset
- `Row Name` = canonical ID such as `MON_01` or `SK_WaterCannon`
- `Row Found` = consume the typed `Out Row`
- `Row Not Found` = explicit warning/fallback path

## 🟢 4. Populate demo subset
Use these rows from `DT_Monster` for the first demo slice:
`MON_01 새싹 다람쥐`, `MON_04 씨앗 참새`, `MON_05 물방울 개구리`,
`MON_07 불씨 여우` (all C-tier). Boss `토토` reuses `BP_EnemyBoss`; before
using `MON_TOTO`, add its authoritative row to `docs/data/DT_Monster.csv` and
re-import rather than creating an editor-only value. Use Grass, Cost 3, Boss,
SS, HP 820, Atk 50, Skill1 `SK_Charge`, Skill2 `SK_MaulSlash`, then reconcile
the remaining fields with the boss design document. (토토 속성 = Grass 확정.)

`DT_Skill` imports all 12 rows in `DT_Skill.csv`. `DT_Augment` imports all rows
and demo selection filters to the six `DemoIncluded=TRUE` rows.

## DoD (verify)
- All enums/structs compile; all four DataTables import and save clean with no
  missing-property, enum-conversion, or duplicate-row errors.
- A test Actor/Level BP calls `Get Data Table Row` on `DT_Monster` with
  `Row Name = MON_01` and prints `BaseHP=130`, `Element=Grass`, `Cost=1`.
- The same test calls `Get Data Table Row` on `DT_Skill` with
  `Row Name = SK_WaterCannon` and prints `DamageMult=1.3`.
- Record both PIE log lines in the devlog; values must match
  `docs/data/*.csv` exactly.

## Notes
- `unreal-mcp` **DataTableTools/BlueprintTools** can scaffold structs/enums if
  driven; per D-0016 prefer MCP for supported ops. Only one writer per asset
  (coordinate with any concurrent M5 editor work).
- Keep `docs/data/*.csv` and the DataTables in sync; CSV is the source of truth.

## Execution evidence — 2026-07-31

- Created and saved `E_Role` with `Tank`, `Melee`, `Ranged`, `Control`, and
  `Support`.
- Added `Role(E_Role)` to `S_MonsterRow`; synchronized the 20 pre-existing
  rows, then added `MON_TOTO` and checked all 21 `DT_Monster` rows against
  `DT_Monster.csv` with zero mismatches.
- Created `S_SynergyRow` and imported/saved `DT_Synergy` with all 8 CSV rows;
  the checked non-localized fields produced zero mismatches.
- Cross-checked the four live tables against their CSV sources:
  `DT_Monster 21/21`, `DT_Skill 12/12`, `DT_Augment 15/15`, and
  `DT_Synergy 8/8`, all with zero mismatches.
- Re-ran the `L_TamerLab` smoke Actor after the schema change. PIE logged
  `DATA_MONSTER_OK BaseHP=130 Element=Grass Cost=1` and
  `DATA_SKILL_OK DamageMult=1.3`; the inspected session contained no
  Blueprint runtime, Accessed None, or compiler error.
- **Resolved (2026-07-31):** 토토 = **separate `MON_TOTO`** row (Grass, Episode 1
  boss), now present in `docs/data/DT_Monster.csv` (**21 rows**). `MON_20 혼돈의 왕`
  = Mr.호프's final form (Neutral, Episode 4) — unchanged. Both bosses coexist;
  live `DT_Monster` now includes `MON_TOTO`. The demo boss uses `MON_TOTO`.

## Appendix — Optional later native-row migration
Blueprint DataTable rows are sufficient for this prototype. Migrate to native
`FTableRowBase` structs only if a concrete C++ consumer, validation pipeline,
asset-registry workflow, or performance/profile result requires it. Preserve
field names so the existing CSVs can be re-imported without schema churn.

---

## 데이터 스키마 개정 (2026-07-31) — 조합 시스템 반영 (§1~3 대체)

> 조합(종족×기능) 시스템·무기·유물 반영으로 enum·struct 대폭 변경. **아래가 정본**, `docs/data/*.csv` **전부 재-import** 필요.

### Enums (개정)
- `E_Element` — Grass, Water, Fire, **Neutral**(할당 가능·상성 초월)
- `E_Tier` — C, B, A, S, SS  *(구 Rarity/Class 열 통합)*
- `E_Origin` — Critter, Beast, Avian, Aqua, Slime, Iron, Spirit, Boss  *(신설)*
- `E_Function` — Striker, Ranger, Debuffer, Mender, Vanguard  *(구 `E_Role` 대체)*
- `E_Desire` / `E_SkillType` — 유지
- `E_NodeType` — Start, Battle, Elite, Event, Rest, Augment, Boss. `Start`는
  D-0023의 런 최초 진입 전투 노드다.

### Structs (개정)
- **`S_MonsterRow`** (DT_Monster) — `DisplayName`(Text) · `Element`(E_Element) · `Origin`(E_Origin) · `Function`(E_Function) · `Tier`(E_Tier) · `Cost`(int) · `Hidden`(bool) · `BaseHP`/`BaseAttack`/`AttackRange`/`MoveSpeed`(float) · `EvoType`(Name: Terminal/Linear/Branch) · `Skill1`(Name) · `Skill2`(Name)
  - ⚠ **제거**: 구 `Rarity`·`Class`·`Role`·`Skill1Type`·`Skill2Type`·`EvoStages`·`EvolveXP`. **신설**: `Origin`·`Function`·`Tier`·`Hidden`·`EvoType`. 행 21→**30**.
- **`S_SynergyRow`** (DT_Synergy) — `DisplayName` · `Type`(Name: Origin/Function/Element) · `Tier1Count`(int) · `Tier1Effect`(Text) · `Tier2Count`(int) · `Tier2Effect`(Text) · `DemoIncluded`(bool). 내용 = 원소→**종족8+기능5+무형**.
- **`S_EvolutionRow`** (DT_Evolution, 신규) — `BaseMonster`(Name) · `EvoType`(Name) · `XP`(int) · `FormA`(Text) · `FormB`(Text) · `Note`(Text)
- **`S_RelicRow`** (DT_Relic, 신규) — `DisplayName` · `Rarity`(Name) · `Category`(Name) · `Effect`(Name) · `Value`(float, D-0024 임시 밸런스) · `DemoIncluded`(bool)
- **`S_WeaponRow`** (DT_Weapon, 신규) — `DisplayName` · `Role`(E_Function) · `Element`(E_Element) · `Effect`(Name) · `UnlockCost`(int, 거점 정수; 0=시작 기본) · `DemoIncluded`(bool)
- `S_AugmentRow` / `S_SkillRow` — 유지

### DataTables
- 기존 + **`DT_Evolution`·`DT_Relic`·`DT_Weapon`** 추가. 전부 CSV 재-import.

### 재작업 노트 (이미 구현된 것 대비)
- `E_Role`→`E_Function` 개명 + 값 교체(Tank/Melee/… → Striker/Ranger/Debuffer/Mender/Vanguard).
- `DT_Monster` 컬럼 전면 재구성 + 21→30행, 무쇠 3종·두더지 Element=Neutral.
- `DT_Synergy` 전면 재작성(element 3 → 종족8+기능5+무형).
- 데모 서브셋 유지 — MON_01/04/05/07(C) + MON_TOTO(보스). 데모 시너지 = SYN_Ranger(원거리 2).
