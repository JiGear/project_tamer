# Course → Tamer Mapping (DRAFT / 검토용)

> Source course: GAS-based Action RPG (Druid Mechanics style). This maps every
> course section onto Tamer milestones, tags reuse level, and assigns Paragon
> dummy assets. NOT a formal harness plan — draft for review. Formal
> `docs/milestones/` files come after the harness adjustment.

## Legend

- **USE** — take almost as-is; Tamer needs the same thing.
- **ADAPT** — reuse the architecture, change intent (e.g. course "enemy AI" →
  Tamer "allied monster AI").
- **DEFER/CUT** — not needed for the 1-week vertical slice; cut-list material.
- **C++** = Codex order (text). **EDITOR** = human task in Unreal (BP/BT/BB/asset).

## Tamer ↔ course conceptual bridge (the key idea)

The course builds ONE hero + hostile AI. Tamer = **1 trainer + up to 3 allied
commandable monsters vs. hostile waves + boss**. So:

| Tamer concept | Comes from course section | How it changes |
|---|---|---|
| Monster AI (allied) | §5 Enemy AI (BT/EQS/perception/native tasks) | Same AI, allied **Team ID**; adds a "commanded" Blackboard state |
| Enemy waves | §5 + §10 Survival mode | Hostile Team ID; wave spawner as-is |
| Trainer camera + **lock-on** | §6 Target Lock subsection | As-is (trainer is the player pawn) |
| Combat feel (hit-pause, cam shake, knockback) | §4 Hero Combat | As-is — this is Tamer's game-feel core (M1) |
| Damage/attributes/health | §4 GAS attributes + effects | Reused by trainer, monsters, enemies |
| Boss (phases, summon, boss bar) | §8 Boss | Adds "trainer-priority target" pattern |
| Trainer = lose condition | §4 hero death + §11 defeat screen | Trainer fragile; enemies may target trainer |
| **Command system (2 instant)** | — NOT in course | Tamer-original (design below) |
| **Marking system** | — NOT in course | Tamer-original |
| **Monster revive (8s)** | §4 enemy death (dissolve) as base | Add respawn timer on allied death |

## Section-by-section triage

### §1 Intro / Setup → **M0**
| Lesson group | Verdict | Note |
|---|---|---|
| New C++ project, Test map, Hard/soft references | USE | M0 baseline. Soft refs matter for async-loading Paragon assets |

### §2 Hero Character Setup → **M1 (trainer)**
| Lesson group | Verdict | Note |
|---|---|---|
| Base class structure, Debug helper | USE | Trainer `ATamerCharacter` skeleton + debug macros |
| Hero camera setup | USE | SpringArm+Camera = 3rd-person shoulder view |
| Native gameplay tags | USE | Tag registry used everywhere later |
| Input config data asset, Custom enhanced input component, Input binding | USE | Enhanced Input backbone (M1) |
| Character anim instance, Hero AnimBP, Hero anim instance | USE | AnimBP for locomotion |
| Gameplay Ability System, Ability activation policy | ADAPT | Trainer gets a minimal ASC now; full attribute/damage pipeline deferred to M3 (see sequencing note) |
| Weapon class, Hero weapon setup | ADAPT | Trainer's single weapon (design: "무기 하나") |
| Startup data, Coordinated loading | USE | Async-load Paragon assets cleanly |

### §3 Melee Combo System → **M1 (trainer attack) + DEFER combos**
| Lesson group | Verdict | Note |
|---|---|---|
| Pawn extension component, Spawned weapon registration | ADAPT | Wire the weapon to the pawn |
| Hero GA, Ability input action, Ability set, Ability input binding | ADAPT | Trainer's basic attack as ONE ability |
| Montage play & wait, Wait gameplay event, Anim layer interface/master/link | ADAPT | Play attack montage; anim-layer only if time allows |
| Basic weapon ability, Weapon granting, Unequip | ADAPT | Grant the one attack |
| **Light attack, Combo logic** | USE (light only) | M1 = light attack + hit. Combo tree → DEFER |
| **Heavy attack + logic** | DEFER | Cut-list |
| Warrior function library | USE | Utility helpers (angle/direction) reused by AI |
| Jump to finisher | DEFER | Cut-list (finisher = polish) |
| **Slow motion & sound effects** | USE | This IS hit-pause/game-feel — pull into M1 |

### §4 Hero Combat (GAS damage + feel + UI) → **M1 feel / M3 damage**
| Lesson group | Verdict | Note |
|---|---|---|
| Enemy setup, Gruntling guardian, Async loading | ADAPT | Becomes the first hostile enemy + first allied monster base |
| Attribute set, Gameplay effects, Apply GE to self, Enemy attr init | USE | Health/AttackPower attributes (M3) |
| Pawn combat interface, Weapon collision toggle, Overlap, Target interaction, Melee hit notify, Attack montage | USE | Hit-detection pipeline for all combatants |
| GE spec handle, Damage info, Apply spec, Capture attributes, Final damage calc, Health attr modify | USE | Damage numbers (M3). Deferable to M3 |
| **Hit react ability + trigger** | USE | Reaction on hit |
| **Material hit effect, Hit pause, Camera shake, Hit sound, Gameplay cue** | USE | **M1 game-feel core (80% of feel decided here)** |
| Enemy death ability, BP death interface, Dissolve material, Dissolve Niagara | ADAPT | Death FX; allied version → **revive** after 8s |
| Pawn UI component, Value broadcast, Enemy health widget, Hero overlay, Hide health bar, Weapon icon | USE | Health bars (enemy/monster) + trainer overlay (M3) |

### §5 Enemy AI → **M2 (monster AI v1) + M4 (variety)** — biggest reuse
| Lesson group | Verdict | Note |
|---|---|---|
| Enemy combat init, Crowd following component, AI perception, **Generic Team ID** | USE | Team ID splits allied monsters vs. hostiles — CRITICAL for Tamer |
| **Behavior tree, BT node types, Observer aborts** | USE | M2 = the 5-node monster BT (learning goal) |
| AI avoidance setup | USE | 3 monsters not clumping |
| **Head to target actor**, Native BT task, Rotate enemy in task, Melee attack branch, Tag decorator | USE | Core chase→attack loop as native C++ BT tasks |
| EQS, Custom query context, Strafing toggle, Direction calc, Blend space, Probability, Dot product | ADAPT/DEFER | Nice movement AI; DEFER strafing/EQS to M4 if time |
| Enemy melee ability, Activate by tag, Is target enemy, Melee hit notify, Damage spec/apply | USE | Monster/enemy attacks (shared pipeline) |
| **Motion warping + target update** | USE | Attacks land cleanly (feel) |
| Duration GE, Decide abort-all logic, Guardian attack sound | USE | Polish/robustness |

### §6 Hero Combat Abilities → **M1 lock-on / DEFER defensive**
| Lesson group | Verdict | Note |
|---|---|---|
| Two-key input, Rolling (dodge) + distance + sound | DEFER | Trainer dodge; cut-list unless time |
| Hero hit react + effect + direction + tag + sound | USE | Trainer takes damage (ties to lose condition) |
| Block ability, Gameplay cue owner, Valid/perfect block, Counter | DEFER | Parry direction is a later design fork; cut-list for slice |
| **Target lock: setup, toggle, get available targets, nearest target, widget draw/position, tick task, rotate to target, lock pose, walk speed, input switch, mapping context, switch target, target-lock adjustments** | **USE** | **This entire subsection = Tamer's 3rd-person lock-on (M1).** Follow it closely |
| Hero death | USE | Trainer death → defeat (M3) |

### §7 Ranged Enemy → **M4 (monster/enemy variety)**
| Lesson group | Verdict | Note |
|---|---|---|
| Glacer start weapon/stats, Hit react | ADAPT | A ranged unit (enemy or a ranged allied monster) |
| Ranged behavior tree, Find shooting position | USE | Ranged AI variant |
| Projectile ability, Projectile class, Hit + handling, Spec handle, Sound | USE | Projectile combat |
| Glacer melee, Unblockable attack | DEFER | Cut-list |

### §8 Boss Enemy → **M4 (boss)**
| Lesson group | Verdict | Note |
|---|---|---|
| Boss setup, Giant stats, **Boss bar widget + draw + remove** | USE | Boss HP bar |
| Giant hit react, Giant death | USE | Boss reactions |
| **Giant behavior tree, Melee ability, Hand collision, Combo, Second melee** | USE | Boss patterns (phase 1) |
| Summon adds: wait, summon ability, gameplay event, async summon, rotation lock, stop summon, spawn effect, appear montage | USE | Adds = boss phase mechanic |
| **Current health % check** | USE | Phase-2 trigger. **ADD Tamer's "trainer-priority target" branch here** |

### §9 Hero Special Abilities → **DEFER (mostly cut)**
| Lesson group | Verdict | Note |
|---|---|---|
| Rage ability + montage + cue + activation + consume + rage slash | DEFER | Optional "각성/역전" special; not in slice |
| Special weapon ability, Ability icon widget, **Cooldown UI (custom async, countdown)** | DEFER | Cooldown UI is heavy; cut-list |
| Heavy ability, AOE, Stone class, pickup/collect/consume | DEFER | Out of 1-week scope |

### §10 Survival Game Mode → **M3 loop / M5 difficulty**
| Lesson group | Verdict | Note |
|---|---|---|
| Survival game mode class, **Wave spawner data table, Wave progression, Countdown/info widgets, Preload, Spawn, Enemy destroyed, Wave complete** | USE | Arena survival loop (M3) |
| Player death handling | USE | Trainer death ends run (M3) |
| **Game difficulty + check** | USE | M5 difficulty curve |

### §11 In-Game Widgets → **M6 (polish) mostly cut**
| Lesson group | Verdict | Note |
|---|---|---|
| **Defeat screen + animation + draw** | USE (min) | Trainer-death lose feedback (M3/M6) |
| Victory screen | USE (min) | Clear feedback |
| Pause menu, Buttons | DEFER | M6 |
| Game instance, Level tags, Open level, Input mode | ADAPT | Minimal flow |
| Main menu, Options, Save/Load difficulty, Loading screen, BGM | DEFER | M6 / cut-list |

### §12 Conclusion → SKIP

## Paragon dummy asset assignment (all free on Fab)

> Paragon packs are free; each ships skeletal mesh + animations + materials.
> Use them as dummies; swap later. Add via Fab → "Add to project".

| Role | Paragon pick (suggestion) | Why |
|---|---|---|
| Trainer (player) | A humanoid hero — **Wraith / Sparrow / Kwang** | Clean humanoid rig + attack/locomotion anims |
| Allied monsters ×3 | **Paragon: Minions** pack + 1–2 creature heroes (e.g. **Grux**, **Rampage**) | Minions = cheap crowd; a creature hero = a "hero monster" |
| Basic enemies | **Paragon: Minions** (opposite team tint) | Wave fodder |
| Ranged enemy (Glacer role) | **Sparrow / Gadget / TwinBlast** (has ranged anims) | Projectile anims |
| Boss (Giant role) | **Grux / Rampage / Greystone** (large) | Big silhouette + slam anims for boss combo |

> Course names its units Gruntling/Glacer/Giant — those are course labels over
> Paragon meshes. For Tamer keep your own names; the mesh source is the same.

## Deliberate sequencing decision (for review)

The course teaches **full GAS from the start** (§2–§4). For a **game-feel-first
week**, that front-loads too much plumbing before anything feels good. Proposed
Tamer order (diverges from course order on purpose):

1. **M1 first = lightweight feel**: direct C++ hit-trace + `LaunchCharacter`
   knockback + hit-pause (custom time dilation) + camera shake. NO full GAS yet.
   Lock-on from §6 (that subsection is self-contained). → "moving/attacking
   feels good" by end of Day 1.
2. **M3 introduces GAS properly** (attributes/effects/damage numbers, §4 damage
   pipeline) when HP / revive / lose-condition actually need it.
3. Course study can run in its own order in parallel; we cherry-pick lessons per
   milestone rather than following course order linearly.

**Open question for you:** OK to keep M1 non-GAS (fast feel), or do you want to
follow the course's GAS-from-start so M1 lessons line up 1:1 with the videos?
