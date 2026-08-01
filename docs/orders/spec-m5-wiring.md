# SPEC-M5 — Runtime Wiring & Shell Path

Source of truth: Notion **"게임 플로우 & UI 설계"**, **"M5 위젯 스펙"**, `order-M5-ui.md`.
Scope: finish M5 to a **PIE-verified playable slice**. Art excluded (placeholder
icons/text acceptable). Schedule: 2주 aggressive, target 08-02.

## Context / reuse (extend, don't rebuild)
`WBP_TamerHUD` (7 party slots, 2 skill/cooldown controls, boss widget, Victory/
Defeat widget authored) · `BPC_Party` (transitional seven-slot implementation;
target contract is unlocked cost capacity 3 → hard cap 9 per D-0021) · `BPC_Command` (Q/E/R) ·
`BPC_Health` · `BP_WaveManager` (BossPhase, bMatchEnded) · Entry shell
(`L_TamerEntry`→`WBP_Loading`→`WBP_MainMenu`) · `L_TamerLab`.

## Tasks
1. **Party list live binding** — bind the `WBP_TamerHUD` party VerticalBox to the
   `BPC_Party` roster; each `WBP_PartySlot` reads member name / HP(`BPC_Health`) /
   element / down-revive; refresh on register/unregister/death/revive events.
2. **Selection** — `1~9` selects party index, `Tab` cycles; highlight selected
   slot; store `SelectedMember`; Q/E/R route to selection where relevant.
3. **Skill cooldown** — Skill1/Skill2 buttons show a cooldown overlay bound to
   the player skill CD; consume on use; disable while cooling.
4. **Boss phase source** — bind `WBP_BossBar` to boss `BPC_Health` + `BossPhase`;
   visible only when a boss exists; update on phase change.
5. **Shell path** — `L_TamerEntry`→Loading→Menu→`GAME START`→open `L_TamerLab`;
   input mode `UI Only` in menus, `Game(+HUD)` in combat; cursor per screen.
6. **Tuning + NavMesh** — add/size a `NavMeshBoundsVolume` in `L_TamerLab`,
   confirm green coverage (`P`); pass a game-feel tuning pass.

## DoD (PIE)
Party slots reflect the live party (count/HP/down-revive); `1~9`/`Tab` highlight;
skill buttons consume CD; boss bar shows on a boss and updates on phase change;
full Entry→combat path runs; Victory/Defeat + Enter restart clean; nav green.

## Notes
`unreal-mcp` UMGToolSet/BlueprintTools per D-0016; one writer per asset
(coordinate with concurrent editor work); record PIE lines in the devlog.
