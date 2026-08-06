# A02 → C05 Integration Sequence Plan

> **For Hermes:** Execute this plan as the project orchestrator. Keep exactly one Unreal asset writer active, use the current GPT/Codex implementation thread for product authoring, and independently verify every gate before advancing.

**Goal:** Finish the in-flight Trainer animation integration without destabilizing the proven Q/E/R command contract, then hand that frozen baseline to C05 command-event and `WindRush` implementation.

**Architecture:** Treat A02 as a barrier because it edits `BP_Trainer` command/input callsites that C05 must preserve. Reconcile and finish A02 first, freeze its as-built public behavior, then create C05's canonical schema assets before wiring `BPC_Command` and `BP_LearningAI`. Keep animation presentation, command semantics, and command-art execution as separate ownership layers.

**Tech Stack:** Unreal Engine 5.8 Blueprint assets, Unreal Editor MCP where supported, owner Editor work for unsupported User Defined Enum/Struct schema authoring, PowerShell verification, local Git only.

---

## Current context and verified facts

- A01 is DONE and owner-PIE-verified. The Trainer uses `SK_Trainer160_Visual`; T-pose is the recorded A01 preview state.
- A02 is IN PROGRESS and owns `BP_Trainer.uasset` plus Trainer rig/animation assets.
- A02 is marked `complex`, but `docs/design/A02-trainer-current-feature-animation.md` does not yet exist.
- The working tree already contains `BP_Trainer.uasset`, `BP_LearningAI.uasset`, and Trainer character asset changes. Do not start another product writer until the current writer reports its exact touched files and stops.
- D-0022's selected/all-party recipient behavior and effective selection retention across `Tab` are owner-PIE-verified.
- C05's four Enums and `S_TamerCommandEvent` do not yet exist under `Unreal/Content`.
- C05 must preserve the existing Q/E/R `IssueCommand` calls and Blackboard/Behavior Tree behavior.
- No secrets, credential files, `.env`, auth stores, browser profiles, or unrelated user files are needed by this plan and must not be inspected.

## Ordering decision

Run the active tracks in this order:

1. Reconcile the current A02 writer and author the missing A02 design from the as-built evidence.
2. Complete and independently verify A02.
3. Freeze the Q/E/R and cooldown-accepted input callsites as the C05 baseline.
4. Create C05 schema assets.
5. Wire the canonical command event without changing legacy gameplay behavior.
6. Add fixed Wolf A/B command-art data and `WindRush`.
7. Run the combined A02 + D-0022 + C05 regression once, not separate duplicated full-playthrough passes.

This sequencing avoids two agents changing `BP_Trainer` simultaneously and avoids debugging animation, recipient selection, and command-art behavior in one undifferentiated failure.

---

### Task 1: Reconcile the in-flight A02 writer

**Objective:** Establish exactly what the current GPT/Codex writer changed before any new writer or C05 product edit begins.

**Files:**
- Inspect only: `Unreal/Content/Tamer/AI/Characters/BP_Trainer.uasset`
- Inspect only: `Unreal/Content/Tamer/Characters/Trainer/Rigs/**`
- Inspect only: `Unreal/Content/Tamer/Characters/Trainer/Animations/**`
- Inspect only: current `git status --short`

**Steps:**

1. Obtain the current writer's completion report: touched assets, compile/save results, temporary artifacts, and whether the writer is stopped.
2. Run `git status --short` from the repository root.
3. Compare the changed-file set with A02 Owned Paths in `docs/milestones/A02-trainer-current-feature-animation.md`.
4. Classify `BP_LearningAI.uasset` separately because it is outside A02's allowlist; do not attribute it to A02 without evidence.
5. If the writer is still active, stop here. Do not dispatch another product author.

**Expected result:** One stopped writer, a complete changed-file ledger, and no unexplained A02 changes outside its owned paths.

---

### Task 2: Author the missing A02 design from source and as-built evidence

**Objective:** Restore the required complex-milestone design stage without discarding valid in-flight work.

**Files:**
- Create: `docs/design/A02-trainer-current-feature-animation.md`
- Read: `docs/milestones/A02-trainer-current-feature-animation.md`
- Read: `DECISIONS.md` D-0025
- Inspect through Unreal MCP: A02-created IK Rig, IK Retargeter, target Animation Sequences, `ABP_Trainer160`, and `BP_Trainer`

**Required design sections:**

1. Source and target Skeleton identities.
2. Retarget chains and target-pose approach.
3. Exact generated target Animation Sequence paths.
4. `ABP_Trainer160` locomotion state ownership and speed calculation.
5. One-shot presentation mechanism for command, Skill1, Skill2, hit, and defeat.
6. Execution-order preservation for Q/E/R, cooldown-ready LMB/RMB, nonlethal hit, and lethal defeat.
7. Root-motion policy: disabled; `CharacterMovement` remains authoritative.
8. Files touched and explicit non-goals.
9. Compile/save, graph-inspection, preview, and PIE gates.

**Expected result:** The design accurately describes the actual assets and wiring, contains no invented clip names or graph claims, and stays within A02 semantic scope.

---

### Task 3: Verify A02 before freezing the command baseline

**Objective:** Prove that animation presentation is added without changing gameplay semantics.

**Files:**
- Verify: `Unreal/Content/Tamer/Characters/Trainer/Animations/ABP_Trainer160.uasset`
- Verify: `Unreal/Content/Tamer/AI/Characters/BP_Trainer.uasset`
- Verify unchanged: `/Game/Characters/Mannequins/**`
- Verify unchanged: `BPC_Command`, input assets, `L_TamerLab`, capsule and movement defaults

**Automated/editor gates:**

1. Compile `ABP_Trainer160` with `warnings_as_errors=true`.
   - Expected: success, zero errors/warnings.
2. Compile `BP_Trainer` with `warnings_as_errors=true`.
   - Expected: success, zero errors/warnings.
3. Targeted-save A02 assets.
   - Expected: all saves succeed.
4. Inspect `BP_Trainer.Mesh`.
   - Expected: `SK_Trainer160_Visual`, `AnimClass=ABP_Trainer160_C`, existing relative transform preserved.
5. Inspect target sequences.
   - Expected: target Skeleton is `SK_Trainer160_Visual_Skeleton`, root motion disabled.
6. Inspect Q/E/R branches.
   - Expected: the original `IssueCommand` enum and target inputs remain unchanged; animation is an additional presentation side effect.
7. Inspect LMB/RMB branches.
   - Expected: animation fires only from the existing cooldown-accepted path.
8. Inspect damage flow.
   - Expected: nonlethal hit and lethal defeat are mutually correct; defeat still hides after approximately 1.5 seconds.

**Owner checks:**

- Editor preview: no inverted limbs, explosive pose, severe foot offset, or translation drift.
- PIE: idle/move, shared Q/E/R gesture, distinct accepted Skill1/Skill2 visuals, hit, defeat, and no T-pose/root-motion drift.

**Expected result:** A02 passes its complete DoD and can be marked DONE. If it does not, C05 product wiring remains blocked while C05 documentation/schema instructions may continue independently.

---

### Task 4: Freeze the A02-to-C05 gameplay contract

**Objective:** Give the C05 writer a precise baseline that animation work cannot silently change.

**Files:**
- Inspect: `Unreal/Content/Tamer/AI/Characters/BP_Trainer.uasset`
- Reference: `docs/design/A02-trainer-current-feature-animation.md`
- Reference: `docs/design/C05-combat-v05-vertical-slice.md`

**Contract to record in the C05 dispatch:**

- `Q` still issues `AttackTarget` with the existing lock-on target.
- `E` still issues `Follow` with the Trainer target.
- `R` still issues `FreeHunt` through the existing reset path.
- `0` still represents explicit all-party selection with index `-1`.
- `Tab` still changes only the HUD page and not the effective selection.
- Animation calls are presentation-only and may not become command-event ownership.
- C05 must not modify `BP_Trainer` unless root-cause evidence proves the canonical event cannot be emitted from the existing `BPC_Command` boundary. Any such need must be reported and reviewed before rebinding the writer path.

**Expected result:** The C05 writer can work primarily in `BPC_Command`, `BPC_Party`, and `BP_LearningAI` without reopening Trainer animation logic.

---

### Task 5: Create the C05 canonical schema assets

**Objective:** Establish the shared command-event data contract before graph wiring.

**Files:**
- Create: `Unreal/Content/Tamer/Data/Enums/E_TamerCommandType.uasset`
- Create: `Unreal/Content/Tamer/Data/Enums/E_TamerRecipientScope.uasset`
- Create: `Unreal/Content/Tamer/Data/Enums/E_TamerCommandTargetType.uasset`
- Create: `Unreal/Content/Tamer/Data/Enums/E_TamerCommandArt.uasset`
- Create: `Unreal/Content/Tamer/Data/Structs/S_TamerCommandEvent.uasset`

**Enum entries:**

- `E_TamerCommandType`: `Attack`, `Defend`, `Follow`, `Move`
- `E_TamerRecipientScope`: `Single`, `Team`
- `E_TamerCommandTargetType`: `Enemy`, `Trainer`, `AllyMonster`, `Self`, `Position`, `None`
- `E_TamerCommandArt`: `WindRush`, `PackHowl`

**Struct fields:**

1. `CommandType`: `E_TamerCommandType`
2. `RecipientScope`: `E_TamerRecipientScope`
3. `Recipients`: `Actor Object Reference` Array
4. `CommandTargetType`: `E_TamerCommandTargetType`
5. `CommandTargetActor`: `Actor Object Reference`
6. `CommandTargetPosition`: `Vector`
7. `ContextTags`: `Gameplay Tag Container`

**Boundary:** The connected MCP cannot safely author User Defined Enum entries or Struct fields. Use one owner Editor chunk for the four Enums, verify/save them, then a second owner Editor chunk for the Struct. Do not wire Blueprints against partially saved schema assets.

**Expected result:** Five saved assets with exact names, entries, field types, and array/container shapes. `Issuer` and `CommandSequence` are absent from the canonical Struct.

---

### Task 6: Implement the canonical event at the existing command boundary

**Objective:** Emit one canonical event from the already resolved recipients without replacing legacy command behavior.

**Files:**
- Modify: `Unreal/Content/Tamer/Party/BPC_Command.uasset`
- Modify: `Unreal/Content/Tamer/AI/Characters/BP_LearningAI.uasset`
- Do not modify by default: `Unreal/Content/Tamer/AI/Characters/BP_Trainer.uasset`

**Steps:**

1. Build `ResolvedRecipients` once from the existing selected/all-party filter.
2. Preserve existing Blackboard writes for every resolved recipient.
3. Map `AttackTarget → Attack + Enemy` and `Follow → Follow + Trainer`.
4. Keep `FreeHunt` as the legacy reset path; do not emit a fake `Move` event.
5. Deliver the canonical event to each actual recipient through `ReceiveCommandEvent`.
6. Store `LastCommandEvent` only for debugging; do not make it the gameplay authority.
7. Compile/save both changed Blueprints with warnings treated as errors.

**Expected result:** D-0022 behavior is unchanged, while debugger evidence can distinguish `Single/Recipients[1]` from `Team/Recipients[3]`.

---

### Task 7: Add fixed Wolf A/B command-art data and `WindRush`

**Objective:** Prove individual command-art identity with one minimal vertical slice.

**Files:**
- Modify: `Unreal/Content/Tamer/Party/BPC_Party.uasset`
- Modify: `Unreal/Content/Tamer/AI/Characters/BP_LearningAI.uasset`
- Reuse without modification if possible: `WBP_TamerHUD.ShowCombatFeedback`

**Steps:**

1. Initialize party index 0 as Wolf A with `[WindRush]`.
2. Initialize party index 1 as Wolf B with `[WindRush, PackHowl]`.
3. Keep every other index empty for C05 command arts.
4. Trigger `WindRush` only for `Attack + Single + Recipients contains Self + Enemy + valid non-self target + ready cooldown`.
5. Preserve the existing `AttackTarget` Blackboard write before command-art evaluation.
6. On cooldown, skip only dash/scale/bonus damage; keep the base attack active.
7. Keep provisional balance values centralized under `C05|BalanceTemp`.
8. Compile/save all changed Blueprints with warnings treated as errors.

**Expected result:** Only the selected Wolf triggers `WindRush`; Team attack does not trigger it; cooldown never swallows the base command.

---

### Task 8: Run one combined integration regression

**Objective:** Verify A02, D-0022, and C05 together without repeating multiple full QA suites.

**Automated/editor checks:**

1. Compile every changed Blueprint with warnings treated as errors.
2. Targeted-save every changed asset.
3. Run PowerShell `git diff --check`.
   - Expected: exit 0, no whitespace errors.
4. Run PowerShell `git status --short`.
   - Expected: changed files stay inside A02 and C05 owned paths plus evidence documents.
5. Search the fresh PIE log for `Blueprint Runtime Error|Accessed None|Compiler Error`.
   - Expected: zero matches.

**Single owner PIE sequence:**

1. Verify Trainer idle/movement and no T-pose.
2. Select Wolf A, lock on, press Q: only Wolf A performs `WindRush`; Trainer command gesture also plays without changing recipient behavior.
3. Reissue Q during cooldown: no second `WindRush`, but base attack continues.
4. Select Wolf B and confirm its fixed list contains `WindRush + PackHowl`; only `WindRush` executes in C05.
5. Press `0` then Q: all members receive the base attack; no `WindRush` fires because scope is Team.
6. Run E, R, and `Tab` selection-preservation regression.
7. Trigger accepted LMB/RMB, nonlethal hit, and lethal defeat once.
8. Restart and confirm three party members, no duplicate registration, no stale animation/result state, and no runtime errors.

**Expected result:** A02 presentation and C05 command-art behavior coexist while the established D-0022 and Behavior Tree contracts remain intact.

---

## Files likely to change during execution

### A02

- `docs/design/A02-trainer-current-feature-animation.md`
- `docs/milestones/A02-trainer-current-feature-animation.md`
- `Unreal/Content/Tamer/Characters/Trainer/Rigs/**`
- `Unreal/Content/Tamer/Characters/Trainer/Animations/**`
- `Unreal/Content/Tamer/AI/Characters/BP_Trainer.uasset`

### C05

- `Unreal/Content/Tamer/Data/Enums/E_TamerCommandType.uasset`
- `Unreal/Content/Tamer/Data/Enums/E_TamerRecipientScope.uasset`
- `Unreal/Content/Tamer/Data/Enums/E_TamerCommandTargetType.uasset`
- `Unreal/Content/Tamer/Data/Enums/E_TamerCommandArt.uasset`
- `Unreal/Content/Tamer/Data/Structs/S_TamerCommandEvent.uasset`
- `Unreal/Content/Tamer/Party/BPC_Command.uasset`
- `Unreal/Content/Tamer/Party/BPC_Party.uasset`
- `Unreal/Content/Tamer/AI/Characters/BP_LearningAI.uasset`

### Evidence/handoff

- `ROADMAP.md`
- `SESSION.md`
- `docs/devlog/day-13-2026-08-06.md` or the next actual KST development-day entry
- A02 and C05 milestone evidence sections

No commit, push, remote action, credential access, or unrelated cleanup is authorized by this plan.

## Risks and mitigations

- **Concurrent writer collision:** A02 and C05 must never have simultaneous product writers. Require an explicit stopped-writer handoff.
- **Undocumented in-flight A02 work:** Write the missing design from inspected as-built evidence; do not reset or recreate valid assets.
- **Q/E/R semantic drift:** Freeze exact `IssueCommand` arguments after A02 and keep C05 emission inside `BPC_Command`.
- **Animation swallowing gameplay execution:** Animation remains a side effect after the accepted gameplay branch, never a replacement execution path.
- **Partial schema corruption:** Save and inspect all Enums before creating the Struct; save the Struct before any Blueprint reference.
- **Cooldown swallowing attack:** Blackboard/base command happens before `WindRush` eligibility and cooldown checks.
- **Scope growth:** No Link(F), tactics, capture, evolution, DataTable generalization, external animation packs, animation notifies, or new skill effects.
- **Sensitive information:** Do not inspect `.env`, credentials, auth tokens, browser profiles, private messages, or unrelated external folders. The explicit asset source/output paths already recorded in A01 are sufficient; no broader filesystem exploration is needed.

## Completion state

The next executable planning boundary is **Task 1: reconcile and stop the current A02 writer**, followed immediately by authoring the missing A02 design. C05 product authoring begins only after the A02 baseline is verified and frozen.