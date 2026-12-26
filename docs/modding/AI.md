# AI — the CPU players and the soldiers' brains

There are two kinds of AI in this mod, and they work very differently:

1. **CPU players** (Versus players 2–4 set to a CPU level): the mod *presses buttons* for them, like a human would, through the pad read (`vs_pad_rules` and the CPU code in `twotowers_manual.c`, blocks 5 and 9).
2. **The level's soldiers and orcs** (Survival's enemies, Conquest's armies): they keep the **game's own brains**. The mod only gives those brains targets and move orders, and fixes the places where the original engine only worked for player 1 ("native AI", IA1–IA8).

## 1. CPU players

### Levels

`TT_VS_CPU<n>=<level>` makes player n a CPU (the menu does the same): 1 Easy, 2 Normal, 3 Hard, 4 Expert (0 = the Co-op menu's bot, played as Normal). The numbers are in two tables in `twotowers_manual.c` (~4344 and ~4355):

| Field | Meaning |
|---|---|
| `react_ms` | time to react to the foe |
| `beat_ms` | time between decisions |
| `rest_ms` | rest after a string of blows (0 = none) |
| `attack_pct` | chance to attack on a beat |
| `block_pct` | chance to block an incoming blow |
| `ranged_pct` | chance to use the bow |
| `strafe_pct` | chance to circle |
| `chain_max` | longest string of blows |
| `hit_block_pct` | chance to block when already being hit |

`vs_cpu_levels[]` is the older table; `vs_b5_levels[]` (block 5) is the one in use. `TT_VS_OLD5=1` goes back to the older table. `TT_VS_CPUSEED=<n>` fixes the CPU's dice for repeatable tests. Log: `[VSCPU]` every 3 s.

### Block 5 — `versus_ai5.inc`, `versus_ai_probe.inc`

- **Choosing a target** (3–4 players): a score, not just the nearest — distance, line of sight, who hurt it, its health (Hard/Expert), humans first (Hard/Expert, above all a human no CPU is fighting). A cap of CPUs on one target: Easy 1, Normal 2, Hard/Expert none.
- **The swing cue**: a CPU runs in when its foe swings at the air (Hard/Expert).
- **Techniques**: the back jump (Hard/Expert), the kill move on a foe lying down (Expert), the devastating attack (Y held 950 ms, Expert). The game's state numbers for each hero's body were measured with input sweeps (`TT_VS_B5SWEEP`) instead of guessed.
- **Side bias fix**: the aim is corrected from 25° off, so player 1 no longer wins most CPU-vs-CPU mirrors (`vs_b5_dz`, `TT_VS_NODZ` off).
- `versus_ai_probe.inc` only logs (`TT_VS_B5LOG`): each swing a CPU sees, classed as at it / at someone else / at the air.

### Block 9 — `versus_ai9.inc`, the CPU as a team mate

Each part has its own off switch:

| Part | What it does | Off |
|---|---|---|
| Split | with teams, CPUs share out the foes (2 vs 2: one each) | `TT_VS_NO9SPLIT` |
| Guard the human | the foe on the nearest human of its side comes first | `TT_VS_NO9HUMAN` |
| Room | keeps 2.2 units off a team mate and out of the line of its blows | `TT_VS_NO9SEP` |
| Retreat | low on health (Hard < 25 %, Expert < 30 %): falls back to a team mate once a round | `TT_VS_NO9RETREAT` |
| Tactics | runs in on a missed swing, finishes the weakest first, circles, the bow on a foe its team mate fights | `TT_VS_NO9TACT` |

The per-level numbers are `vs9_levels[]`. `TT_VS_OLD9=1` turns block 9 off. The `[STATS]` lines (per round and per match: wins, knockouts, falls, damage, swings at the air, piles…) are written with the log on; `TT_VS_NOSTATS` turns them off.

## 2. The soldiers' brains — "native AI" (IA1–IA8)

The level's enemies are driven by the original game's brains (an order queue per brain at actor `+0x494`, target at brain `+0x98`). Survival and Conquest give them orders through the game's own functions: `0x53C50` (go to an actor / chase) and `0x53CC0` (go to a point). The native AI layer is in `twotowers/src/versus_ia_nativa.inc`, plus IA3/IA5/IA7/IA8 in the Conquest files. The reasons for each fix are written above its code.

| Fix | Problem | What the mod does | Off |
|---|---|---|---|
| **IA1** | every new chase order cancels the running one, even with the same target; Survival re-sent chases from seven places, so orcs never got anywhere | `ia1_chase()` keeps a live order with the same hero while it is making progress | `TT_VS_OLDIA1=1` |
| **IA2** | when an enemy is spawned, the game clears its target and orders a moment later; a target given on that tick is lost | `ia2_note()` remembers the spawn, `ia2_tick()` gives the target back 120 ms / 700 ms / 1.5 s later and refills the arrows | `TT_VS_OLDIA2=1` |
| **IA3** | soldiers marched to the exact centre of a capture point, often a spot they could not walk out of | they march to an approach cell inside the circle with a walk both ways; two bases moved | `TT_VS_OLDIA3=1` |
| **IA4** | an archer chased into melee never shoots | with the target 3–25 units away and in sight, the archer is left to shoot from where it stands | `TT_VS_OLDIA4=1` |
| **IA5** | every soldier aimed at the same cell and the side piled up | each soldier gets its own spot 1–2.8 units around the cell (`ia5_spot()`) | `TT_VS_OLDIA5=1` |
| **IA6** | three engine rules only ever served player 1: the 15-unit "bubble" where soldiers ignore each other, a budget of one attacker at a time, player 1's engager limit | while Survival/Conquest run, the bubble is turned off, the budget is `TT_VS_IA6BUDGET` (4), the engager limit at least `TT_VS_IA6ENGAGE` (6); a level load restores the game's values | `TT_VS_OLDIA6=1` |
| **IA7** | the Breached Wall's 62 bombers walk to the wall whatever the flags say | up to `TT_VS_IA7MAX` (12) at a time get the nearest rival as their target | `TT_VS_OLDIA7=1` |
| **IA8** | soldiers whose target is not a character (a barricade stand-in) swing at the air | every 500 ms they get a real target: the nearer hero (Survival) or the nearest rival (Conquest) | `TT_VS_OLDIA8=1` |

Logs: `[IA1]`…`[IA8]` with `TT_VS_IALOG=1` (or the mode's log switch).

### Useful actor fields

| Offset | Meaning |
|---|---|
| `+0xF0/+0xF4/+0xF8` | position x, y, z |
| `+0x110` | flags (`0x9000` = awake and active) |
| `+0x114` | team: in Conquest 3 is the villains' side, 2 or 23 the heroes' (see `cq_soldier()`) |
| `+0x2FC` / `+0x300` | health / max health |
| `+0x304` | arrows (low word) and max arrows (high word) |
| `+0x3B8` | the native spawner's "parked" byte |
| `+0x494` | the brain; brain `+0x98` its target |

More fields are listed in `SURVIVAL_CONQUEST.md` §4.

## 3. Other Versus blocks (combat and interface)

These are small and each one starts with a comment that explains it in full:

| File | Block | What it does |
|---|---|---|
| `versus_combat.inc`, `versus_combat_probe.inc` | B3 | with 3–4 players, the engine's own weapon contact decides hits (`vs_b3_native`); the probe logs active frames |
| `versus_ko.inc` | B3 | a knocked-out fighter stops updating until the next round |
| `versus_arrow.inc`, `versus_arrow_probe.inc` | B4 | aim help for 4 players and damage when a real projectile touches |
| `versus_hit_assist.inc` | hits 1 | lets through a blow the engine's weapon test missed at the edge of reach |
| `versus_hit_feel.inc` | hits 2 | makes a landed blow felt: hit-stop, damage numbers, a white flash, rumble (`TT_VS_NOFEEL` off; `TT_VS_NOHITSTOP`, `TT_VS_NODMGNUM`, `TT_VS_NOHITFLASH`, `TT_VS_NOHITRUMBLE` one by one) |
| `versus_ui10.inc` | B10a | team colours, hero names by the sword, knockout feed, big round notices (`TT_VS_OLD10*`) |
| `versus_end10.inc` | B10b | end of match: MVP and Rematch / Swap sides / Change heroes |
| `versus_metrics.inc` | — | player 1 telemetry in the log (hits, deaths, standing still) |
| `versus_camera_audit.inc` | B2 | measures the rendered view (see [CAMERA.md](CAMERA.md)) |

## Where to start changing things

| I want to… | Change |
|---|---|
| tougher/easier CPU players | `vs_b5_levels[]` and `vs9_levels[]` |
| CPU players that team up differently | `versus_ai9.inc`, part by part |
| orcs that chase better | IA1 (`ia1_chase`) and Survival's `sv_pull25()` / `sv_fetch25()` |
| soldiers that reach the flags | IA3/IA5 and the B48 graphs (see [CONQUEST.md](CONQUEST.md)) |
| more enemies attacking at once | IA6 (`TT_VS_IA6BUDGET`, `TT_VS_IA6ENGAGE`) |

## Since 2.0.5

| Part | Problem | What the mod does | Off |
|---|---|---|---|
| **SVAM3 / CQAM3** | the modes left the brains in mode 1, where a fighter keeps losing his foe | the campaign's fighting mode (3) is kept | `TT_VS_OLDSVAM3`, `TT_VS_OLDCQAM3` |
| **SVPMX / CQPMX** | an order to a goal on another pathmap fails in silence, and the man stands still | the goal's pathmap is looked at first, and he is given a way there | `TT_VS_OLDSVPMX`, `TT_VS_OLDCQPMX` |
| **RUTA** (`versus_ruta.inc`) | the game's own route search gives up at the first long wall | a full search when it does | `TT_VS_OLDRUTA` |
| **AIM** (`versus_aim.inc`) | nobody turned toward a foe who stepped round him | fighters turn to face their foe | `TT_VS_OLDAIM` |
| **CONTACT** (`versus_contact.inc`) | most blows stopped short | the fighter keeps closing until his weapon is live | `TT_VS_OLDSVCONTACT`, `TT_VS_OLDCQCONTACT` |
| **ZONA** (`versus_zona.inc`) | men walked and appeared where a hero cannot be | a map of the cells a hero can reach | `TT_VS_OLDZONA` |
| **RESPAWNOK** (`versus_respawn.inc`) | each spawn chooser had its own tests | one last question for them all: reachable floor, and room for a body | `TT_VS_OLDRESPAWNOK` |
| **GRAVBACK** (`versus_gravity.inc`) | men raised again never fell or followed the ground | they go back on the game's own list | `TT_VS_OLDGRAVBACK` |
| **G8** (`versus_g8.inc`) | a circle of orcs waited to be cut down one by one | an orc that is hit answers | `TT_VS_OLDG8R` |

To compare two builds on the same match, `versus_tas.inc` records what a person plays (`TT_TAS=1`) and plays it again (`TT_TAS_PLAY=<file>`).
