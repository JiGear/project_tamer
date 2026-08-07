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
