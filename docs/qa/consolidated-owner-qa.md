# Consolidated Owner QA

D-0030 keeps these human Editor/PIE checks open while independent automatic
implementation continues. A checked item requires explicit owner evidence;
compile, reflection, or commandlet results do not substitute for it.

## A02 / S01 animation

- [ ] In `/Game/Tamer/Characters/Trainer/Animations`, restored thumbnails and
  `AS_Trainer160_Idle` preview render normally.
- [ ] Trainer locomotion, jump, command, Skill1, Skill2, hit, and terminal
  death play correctly after the native profile is assigned.
- [ ] No Blueprint runtime, Accessed None, or animation-slot error appears.

Automatic baseline: restored hashes match `931f97d`; eight sequences load with
the expected Skeleton, 41 tracks each, nonzero frames/durations, failed count 0.

## C05 command schema and WindRush

- [ ] Blueprint type pickers expose all four native enums and
  `FTamerCommandEvent` with the expected seven fields.
- [ ] Selected Wolf A/B Single Attack triggers WindRush only on that recipient.
- [ ] Wolf B owns WindRush and PackHowl, but PackHowl does not execute in C05.
- [ ] Cooldown blocks only WindRush; the existing basic attack continues.
- [ ] Team, Down, out-of-range, invalid, and self-target cases do not trigger
  WindRush; bonus damage occurs exactly once for a successful trigger.
- [ ] Q/E/R, Follow, FreeHunt, `0`, Tab selection preservation, Down/Revive,
  restart party count, and A02 command gesture do not regress.
- [ ] Fresh PIE log contains no Blueprint Runtime Error, Accessed None, or
  Compiler Error.

Automatic baseline: native schema UHT/UBT passes; reflection counts are
`4/2/6/2`, Struct field count is 7, Attack/Follow mappings pass, empty
recipients are rejected, slot 0/1/other ownership initialization passes, and
the summary is `Valid=true`. `BP_LearningAI` carries the native component; its
compact `ReceiveCommandEvent` adapter is warnings-as-errors compile-clean and
gates launch plus one damage-interface call on native success.

## Ten-minute arena prototype

- [ ] From `L_TamerEntry`, complete Main Menu → Wave1 → Wave2 → Wave3 boss →
  Victory without editor shortcuts; record total time.
- [ ] Target duration is 8–12 minutes. Report whether any wave feels empty,
  repetitive, or disproportionately difficult before changing provisional
  3/4/5 counts.
- [ ] Select one party member and confirm Attack can trigger WindRush only for
  that member; `0` Team Attack must continue basic attacks without WindRush.
- [ ] Confirm Victory and Defeat both show the result UI and Enter starts a
  clean Wave1 session with three registered allies and reset cooldowns.
- [ ] Capture the Output Log region showing no Blueprint Runtime Error,
  Accessed None, Compiler Error, or duplicate party registration symptom.

Automatic baseline: UBT and schema smoke pass; project-wide Blueprint compile
reports 0 errors, 0 warnings, and 0 failed loads. These do not substitute for
the duration/game-feel playthrough.
