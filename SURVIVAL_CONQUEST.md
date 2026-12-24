# Survival & Conquest — guide for modders (Gumpolas and the community)

This mod adds two modes on top of the port's code (this version: 2.0.5): **Survival (SV)** and **Conquest (CQ)**. This guide tells you where things live and how to change them without having to read everything.

## 1. Where the code is

All of it lives in `twotowers/src/` beside the port's own files. The two modes are `.inc` files `#include`d into `twotowers_manual.c` (search `#include "versus_`). The full, detailed guides are in [`docs/modding/`](docs/modding/README.md).

| File | What it holds |
|---|---|
| `versus_survival.inc` | Survival: waves, spawns, the horde, bosses, loot, upgrades, HUD, notices |
| `versus_sv_bloque3.inc` | Survival extras (third block of specials) |
| `versus_conquest.inc` | Conquest: control points, tickets, merit and ascension, allies, damage rules, AI heroes, HUD |
| `versus_conquest_b48_graph.inc`, `versus_conquest_b48_nav.inc` | Conquest navigation graph: where soldiers walk and spawn |
| `versus_ia_nativa.inc` | Drives the game's own AI (brain at actor +0x494, orders) instead of scripting moves by hand |
| `versus_voices_c6.inc` | Faction voices and horns |
| `versus_sv50.inc`, `versus_sv50r.inc`, `versus_sv50b.inc` | The 50 rounds of Amon Hen: enemies brought from other levels, the table of rounds, the bosses' fights |
| `versus_sv_class.inc`, `versus_svrole.inc`, `versus_svwarg.inc`, `versus_svbomb.inc` | Survival: what each kind of enemy is and does |
| `versus_svspawn.inc`, `versus_svtail.inc`, `versus_svhud5.inc` | Survival: choosing the spawn site, ending a wave, the screen and shop |
| `versus_cqphase.inc`, `versus_cqboss.inc`, `versus_cq2.inc` | Conquest: the five acts, classes and the boss, returns away from the players |
| `versus_cqduel.inc`, `versus_cqmind.inc`, `versus_cqroles.inc`, `versus_cqflank.inc`, `versus_cqmarch.inc` | Conquest: how the soldiers fight, choose, hold posts and walk |
| `versus_respawn.inc`, `versus_zona.inc`, `versus_gravity.inc` | Both: valid spawn sites, where a hero can walk, falling and following the ground |
| `versus_aim.inc`, `versus_contact.inc`, `versus_ruta.inc`, `versus_g8.inc` | Both: facing the foe, blows that reach, a way round, combo strength and answers to a hit |
| `versus_jefes.inc` | Survival: the bosses' attacks |
| `versus_tas.inc` | Records a match and plays it again |
| `twotowers_manual.c` | Shared hooks: the hit filter `coop_hit_in()`, the SV horde builder `sv_build_horde()`, co-op slots |
| `heroes.c` | Extra heroes, weapon profiles (e.g. Rohan swords in Conquest) |

Notes:
- **Line endings:** the `.inc` files are CRLF; `twotowers_manual.c` and `heroes.c` are LF.
- **Tags:** every change carries a tag in a comment, like `(C35D)` or `(CQ13H)`. Search for the tag to find all of a change's code.

## 2. Every change can be switched off

Almost every feature reads an environment variable. The pattern is `TT_VS_OLD<TAG>=1`, which brings back the behaviour from before that change, for example:

```
set TT_VS_OLDC35D=1      (Conquest damage as before C35D)
set TT_VS_OLDC34F=1      (Survival orcs swing from far away, as before)
```

That is the fastest way to find which change caused a bug: switch it off and play again.

Useful tuning switches:

| Variable | Effect |
|---|---|
| `TT_VS_SVHORDE=N` | SV: orcs on the map at once (default 64, 8..120; 0 = no horde) |
| `TT_VS_CQTESTSECONDS=N` | CQ: length of a match in seconds (default 900) |
| `TT_VS_CQWAVE=N` | CQ: reinforcement wave period, 3..60 s (default 10) |
| `TT_VS_CQHEROSECS=N` | CQ: how long player 1 stays a hero after ascending (default 90) |
| `TT_VS_CQASCENDAT=N` | CQ: start with N merit (testing) |
| `TT_VS_CQFRIENDLYFIRE=1` | CQ: player 1 can hurt his own side again |
| `TT_VS_CQNOCLASSDMG=1` | CQ: no damage rules at all (raw game damage) |
| `TT_VS_CQLOG=1` | CQ: much more detail in `twotowers_log.txt` |

## 3. Damage in Conquest (the most asked-for knob)

Every hit in Conquest goes through `cq_class_damage()` in `versus_conquest.inc`:

1. `cq_class_damage0` sets the base rules:
   - Friendly fire between player 1 and his own soldiers does 0.
   - An enemy soldier's blow on player 1 does ×0.60.
   - Player 1 as a hero does ×2.5.
2. `cq_class_damage1` adds the enemy's edge. Since C35D:
   - Enemy soldiers do ×1.5 on player 1's soldiers.
   - Player 1's allies do ×0.6 on the enemy.
3. The specials' layers follow (CQ9*, CQ10*, CQ11*), then a cap: player 1's bonuses can at most double a blow.
4. `c35d_hero_blow` comes last: a hero (player 1 ascended, the AI hero, Lurtz) fells a soldier in 2 blows.

To change the balance, change the numbers in those four functions.

Friendly fire is also stopped earlier, in `coop_hit_in()` (`twotowers_manual.c`, tag C35FF). That way a blow on a friend doesn't fill the skill bar either.

## 4. Actor fields you will see everywhere

| Offset | Meaning |
|---|---|
| `+0xF0/+0xF4/+0xF8` | position x, y, z |
| `+0x114` | role: 3 = Isengard soldier; 2 or 23 = Rohan / free folk soldier |
| `+0x2FC` / `+0x300` | health / max health |
| `+0x494` | AI brain (`brain+4` = the actor, `brain+8` = order list) |
| `+0x4BC` | who dealt the last blow |

HUD colours are **ABGR** (`0xAABBGGRR`): `0xFF2020E0` is red, `0xFF40D040` is green.

## 5. Building

The build is the port's normal one: CMake + Ninja with llvm-mingw (UCRT, x86_64). The `ninja` target writes `twotowers_recomp.exe`.

To test, drop that exe into a folder of the same port version, replacing the existing `twotowers_recomp.exe`. Everything else in the package stays as it is.

## 6. Logs

- `twotowers_log.txt` beside the exe holds the current session; `twotowers_log_prev.txt` holds the one before.
- Every feature logs with its tag, e.g. `[C35D]` or `[CQ13H]`.
- On a crash the log ends with the faulting address. Subtract the image base `0x140000000` to look it up in the map/symbols.

## 7. Languages of the mode texts

Every Survival/Conquest text is written in the code as an English/Spanish pair: `tt_mode_text("WAVE %d", "OLEADA %d")` (or through the `sv10p`, `sv8i`, `cq9t_fall` wrappers, or English/Spanish arrays). German, Italian and French come from a table keyed by the English text (`[C36L]` in `lang.c`):

1. `twotowers/tools/mode_i18n/mode_i18n.tsv` holds one line per text: `english<TAB>german<TAB>italian<TAB>french`. ASCII only, no `"` or `\`, and the same `%d`/`%s`/`{1}` placeholders in the same order as the English.
2. `gen_mode_i18n.py` checks the table (every English text present, placeholders match) and writes the sorted `twotowers/src/mode_i18n.h` (`extract_mode_texts.py` beside it lists every English text in the code, so the check can tell you which ones are missing), which `lang.c` searches with `bsearch`.
3. When you add a new text, add its line to the TSV and regenerate. A text missing from the table simply shows in English.

The language follows the game's language setting; the `TT_LANG=de` environment variable forces it for tests, and `TT_VS_OLDC36L=1` switches the table off. Keep notices to about 47 characters so they fit the banner.

## 8. Ideas waiting for someone

- Gandalf the White as a playable hero, with his blast that breaks the Plains of Rohan door (beta). He needs his own model and moves.
- Proper Rohan soldier animations in Conquest: they need another level's animation bank to be loaded.
- Survival: people to play rounds 28 to 50 of Amon Hen and say what is too hard or broken.
- Survival: the 50 rounds for the evil side (it still gets the older waves) and for the other maps.
- Conquest: Rohan's side can come out uneven; the leaves of Amon Hen's trees can stand in front of the camera.
- Conquest: a recorded match that stays the same to its end when it is played again.
