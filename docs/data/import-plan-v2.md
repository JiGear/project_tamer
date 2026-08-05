# Data Layer v2 — Unreal Import Plan

Date: 2026-08-02. CSV source of truth: `docs/data/*.csv`.

## Dependency order

Owner return starts with the verification-sized handoff in
`docs/qa/data-layer-schema-handoff-2026-08-02.md`.

1. Save revised Enums: `E_Tier`, `E_Origin`, `E_Function`, and add `Start` to
   `E_NodeType`.
2. Save revised/new Structs: `S_MonsterRow`, `S_SynergyRow`,
   `S_EvolutionRow`, `S_RelicRow`, `S_WeaponRow`. Existing
   `S_AugmentRow`/`S_SkillRow` remain unchanged.
   `S_RelicRow` includes `Value` (`Float`) for the D-0024 provisional
   magnitude; see `BALANCE_TEMP.md` for effect-specific units.
3. Re-import existing tables only after their row Struct matches the CSV.
4. Create/import new Evolution, Relic, and Weapon tables.
5. Compile `BP_DataLayerSmokeTest`, then run the typed row checks.

## Tier 1 import manifest

| Order | Unreal asset | Struct | CSV | Rows |
|---:|---|---|---|---:|
| 1 | `DT_Monster` | `S_MonsterRow` | `DT_Monster.csv` | 30 |
| 2 | `DT_Synergy` | `S_SynergyRow` | `DT_Synergy.csv` | 14 |
| 3 | `DT_Evolution` | `S_EvolutionRow` | `DT_Evolution.csv` | 20 |
| 4 | `DT_Relic` | `S_RelicRow` | `DT_Relic.csv` | 19 |
| 5 | `DT_Weapon` | `S_WeaponRow` | `DT_Weapon.csv` | 5 |
| 6 | `DT_Augment` | existing | `DT_Augment.csv` | 15 |
| 7 | `DT_Skill` | existing | `DT_Skill.csv` | 12 |

`DT_Zone`, `DT_TypeChart`, and `DT_TrainerUpgrade` remain the later R1/R2
support imports specified by `order-data-layer.md`; they are validated now but
are not prerequisites for the first Tier 1 table migration.

## Safety gates

- Run `powershell -NoProfile -ExecutionPolicy Bypass -File scripts/validate-data-layer.ps1`.
  Expected: `DATA_LAYER_OK` and exit 0.
- Never import v2 Monster/Synergy CSV into the current v1 Structs. That would
  drop or misconvert `Origin`, `Function`, `Tier`, `Hidden`, and `EvoType`.
- After import, verify exact row counts and the demo foreign keys
  `MON_01`, `MON_04`, `MON_05`, `MON_07`, `MON_TOTO`.

## Current blocker

The connected Unreal MCP can inspect/save/import assets but cannot safely edit
the enumerator list or field list of Blueprint User Defined Enum/Struct
assets. The owner must save those schema assets in the Editor before import.

Live MCP inventory on 2026-08-02 confirms:

- Enums present: `E_SkillType`, `E_Role`, `E_Rarity`, `E_Element`, `E_Class`,
  `E_Desire`, `E_NodeType`.
- Structs present: `S_MonsterRow`, `S_SkillRow`, `S_AugmentRow`,
  `S_SynergyRow`.
- Tables present: `DT_Monster`, `DT_Skill`, `DT_Augment`, `DT_Synergy`.
- Missing prerequisites remain `E_Tier`, `E_Origin`, `E_Function`, the
  revised Monster/Synergy structs, and new Evolution/Relic/Weapon structs.
  `S_RelicRow` must include the D-0024 `Value` Float field.
