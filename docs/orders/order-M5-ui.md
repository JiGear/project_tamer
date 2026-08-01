# Order — M5 UI Widgets (Blueprint)

Source of truth: Notion **"M5 위젯 스펙 (UI 구현)"** + **"게임 플로우 & UI 설계"**.
This condenses them into an actionable order.

Context: M5 HUD core is already authored in `WBP_TamerHUD` (player HP, command
state, wave, boss, `HIT!`, `VICTORY`, `DEFEAT`, `ALLY REVIVED`, `TRAINER DOWN`,
Enter-restart). This order **EXTENDS** it and adds tiered shell/roguelike
widgets. Blueprint-first (D-0009): owner authors in the editor with your
guidance; verify each via `[사람·PIE]`. **Extend existing assets — do not
rebuild `WBP_TamerHUD`.**

## Priority tiers
- 🟢 **M5 demo-essential (do first):** `WBP_TamerHUD` extension + `WBP_Result`.
- 🟡 **Shell / roguelike:** `WBP_MainMenu`, `WBP_Loading`, `WBP_MapSelect` (+`WBP_MapNode`), `WBP_Setting`.
- ⚪ **Polish:** `WBP_Splash` (use engine default), `WBP_Option` (use engine defaults).

## 🟢 1. WBP_TamerHUD extension
Existing HP/command/wave/boss/feedback stay. Add:
- **Party list (dynamic, up to 9)** — `VerticalBox` of `WBP_PartySlot`, bound to `BPC_Party` roster. The unlocked cost capacity starts at **3** and later grows through meta-currency upgrades to a hard cap of **9** (D-0021). Party eligibility uses summed monster `Cost`, so nine 1-cost monsters can fill all nine slots. Left side.
  - `WBP_PartySlot`: name · HP bar (member `BPC_Health`) · element icon · down/revive state · selection highlight (keys `1~9` / `Tab`).
- **Skill1 / Skill2 buttons** — `Button` + cooldown overlay, bound to player skill cooldowns (bottom-right).
- **Boss bar** — ensure `WBP_BossBar` (Boss `BPC_Health` + `BossPhase`) shows only when a boss is present.

**DoD (PIE):** party slots reflect the live party (count, HP, down/revive); selecting a monster via `1~9`/`Tab` highlights it; Skill1/2 buttons show and consume cooldown.

## 🟢 2. WBP_Result
Wrap the existing Victory/Defeat result text into a widget including `PRESS ENTER TO RESTART` (Enter-restart already authored).

**DoD:** Victory and Defeat each show the correct result widget; Enter restarts cleanly.

## 🟡 3. Shell (after the 🟢 pass)
- `WBP_MainMenu` — background image + `Game Start` / `Setting` / `Option` / `Exit`.
- `WBP_Loading` — background image + `Loading...` → `Press Any Key` → main menu.
- Screen transitions owned by `GameInstance` (or a UI manager). Input mode: `UI Only` for menus/map/result, `Game (+HUD)` for combat; toggle cursor per screen.

## 🟡 4. Roguelike UI (with Phase 1)
- `WBP_MapSelect` + `WBP_MapNode` — node types: normal / `?` / rest / boss; **element shown via terrain art**; click a selectable node → enter the zone.
- `WBP_Setting` — starting-monster selection only for the demo (skill/stat trees later; this is the meta-progression shell).

## Controls (implement incrementally)
Existing `Q`/`E`/`R` party commands + new: `1~9` individual select, `Tab` selection-window swap, LMB/RMB player skills, `Space` dodge, `T` special.
**Demo core first:** movement (WASD), `Q`/`E`/`R`, Skill1, dodge. Rest is progressive.

## Notes
- `unreal-mcp` **UMGToolSet** can scaffold widget trees if you drive it.
- Keep `WBP_TamerHUD` functionality intact; extend only.
- Record evidence + PIE results in the devlog as usual.
