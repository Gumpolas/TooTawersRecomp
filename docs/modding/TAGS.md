# Change tags (generated)

Every change carries a tag in a comment, e.g. `(C35D)`. To read all of one change: search the source for its tag.
*Off switch*: `TT_VS_OLD<TAG>=1` exists in the code for that tag (it brings back the behaviour from before it). Many more switches are listed in SWITCHES.md.
*In 2.0.3*: the tag is already in the port's 2.0.3 (earlier contributions that were merged), so it is not new in this PR.
Families: B = Versus blocks, C = 2.0.x adaptation / Conquest fixes, CQ = Conquest, SV = Survival, F = feel/fun rounds, IA = native AI, PD = split screen, U = 2.0.3 update, FIN/REV = review rounds. A few hits can be false (a key name such as F10 in brackets).

| Tag | Off switch | In 2.0.3 | Where (file: hits) | First comment |
|---|---|---|---|---|
| A2 |  | yes | `twotowers_manual.c`: 10 | twotowers/src/twotowers_manual.c:18197 — ; memcpy(S2, cs, COOP_SW_NS * 4); /* (his starts as player 1's) |
| A8 |  | yes | `menus.c`: 1 | twotowers/src/menus.c:1468 — , its data object at the |
| B9 |  |  | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:7897 — Versus: the level script's death (@ObjectDie) of the round's last blow can come after the round's revival, him at |
| B10a |  |  | `twotowers_manual.c`: 9, `versus_hit_feel.inc`: 2, `options.c`: 1 | twotowers/src/options.c:470 — a hero's title by its key, for the HUD's names; NULL: not in the list |
| B10b |  |  | `options.c`: 19, `menus.c`: 7, `twotowers_manual.c`: 7, `gfx_menu.c`: 2, `versus_end10.inc`: 1 | twotowers/src/menus.c:1702 — a third line on the note when the CPU plays: the bots' level, changed by X (the J key) or a click |
| B11 |  |  | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:9150 — : the strong take more, |
| B12 |  |  | `options.c`: 3, `twotowers_manual.c`: 2, `versus_arena.inc`: 1 | twotowers/src/twotowers_manual.c:2994 — Versus' players at most: 5 to 8 the CPU, a probe (TT_VS_N=5..8; TT_VS_NO8P: 4 at most, as before) |
| B13 |  |  | `options.c`: 7, `twotowers_manual.c`: 5 | twotowers/src/options.c:707 — 4 vs 4: players 1, 3, 5, 7 against 2, 4, 6, 8. Players 1-4 as in 2 vs 2 (a person or the CPU, their |
| B13b |  |  | `twotowers_manual.c`: 2 | twotowers/src/twotowers_manual.c:19890 — 5 to 8 players, free for all: a start as far as can be from those already set. The level's points ran out after |
| B14 |  |  | `heroes.c`: 5, `options.c`: 2, `twotowers_manual.c`: 1 | twotowers/src/heroes.c:122 — the Helm's Deep Uruk-hai: his skeleton as the captain's, the same map (b14_map.py) |
| B15 |  |  | `heroes.c`: 7, `options.c`: 2, `twotowers_manual.c`: 1 | twotowers/src/heroes.c:123 — the Amon Hen Uruk-hai archer: 76 bones onto Aragorn's 51 (b14_map.py) |
| B16 |  |  | `options.c`: 4, `twotowers_manual.c`: 2 | twotowers/src/options.c:1624 — a name with no picture in its cell: a word a line; one word with a hyphen ("Uruk-hai"), split after it |
| B17 |  |  | `heroes.c`: 8, `options.c`: 2, `twotowers_manual.c`: 2 | twotowers/src/heroes.c:195 — Versus only: the Plains of Rohan's Rohan warrior (RohanWarrior_George in 16ROHAN1), his sword (weaponObj |
| B18 |  |  | `heroes.c`: 4, `options.c`: 3, `versus_ui10.inc`: 1 | twotowers/src/heroes.c:5091 — the yard troll (20YARD1's TrollYardObj): his model and texture, 56 bones laid out as the cave troll's, in the |
| B19 |  |  | `twotowers_manual.c`: 15, `options.c`: 6, `versus_end10.inc`: 1, `versus_survival.inc`: 1 | twotowers/src/options.c:502 — Survival: the arenas with the level's own orcs (tt_vs_enemies_on) |
| B20 |  |  | `versus_survival.inc`: 14, `options.c`: 6, `twotowers_manual.c`: 6, `versus_arena.inc`: 3 | twotowers/src/options.c:480 — Survival: alone (P2 out of the game) or P1 + P2; the first wave. TT_VS_OLD20=1: as in B19 |
| B21 |  |  | `versus_survival.inc`: 15, `options.c`: 4, `twotowers_manual.c`: 4 | twotowers/src/options.c:786 — Survival's side by P1's hero: 0 the Free Peoples, 1 Isengard's, 2 Mordor's; TT_VS_SVSIDE; TT_VS_OLD21=1: 0 |
| B22 |  |  | `menus.c`: 10, `options.c`: 9, `versus_survival.inc`: 7, `versus_arena.inc`: 1 | twotowers/src/menus.c:56 — Survival, its own mode under Versus: Exit moves down to item 7. TT_VS_OLD22=1 (or OLD21/OLD20, OLD19): not there |
| B23 |  |  | `versus_survival.inc`: 10, `twotowers_manual.c`: 7 | twotowers/src/twotowers_manual.c:10671 — the game's own, measured (TT_VS_SVCAMMEASURE with TT_VS_NOCAM) |
| B24 |  |  | `versus_survival.inc`: 18, `twotowers_manual.c`: 6 | twotowers/src/twotowers_manual.c:9869 — Survival: the bridge to Lurtz's ruins once they are open (wave 10) */ /* (B24) Survival: no jump to Lurtz's ruins (a playtest: "the bridge sends me to Lurtz") |
| B25 |  |  | `versus_survival.inc`: 32 | twotowers/src/versus_survival.inc:112 — leave all earlier opt-outs intact, including their historical behaviour. |
| B27 |  |  | `versus_conquest.inc`: 4, `twotowers_manual.c`: 3, `options.c`: 1 | twotowers/src/twotowers_manual.c:9959 — Conquista, fase 1: motor de batalla (TT_VS_CONQUEST=1) |
| B28 |  |  | `options.c`: 8, `menus.c`: 7, `versus_survival.inc`: 5, `versus_conquest.inc`: 4, `twotowers_manual.c`: 2 | twotowers/src/menus.c:59 — Conquest, its own mode under Survival: Exit moves down to item 8. TT_VS_OLD28=1: not there |
| B29 |  |  | `versus_conquest.inc`: 4, `twotowers_manual.c`: 2 | twotowers/src/twotowers_manual.c:11765 — tickets decide Conquest; native hero resurrection |
| B33 |  |  | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:134 — All state belongs to one B29 load/activation. |
| B34 |  |  | `versus_survival.inc`: 1 | twotowers/src/versus_survival.inc:3116 — B31: 04balin1.bfa placements; first row per zone is checkpoint. |
| B35 |  |  | `versus_survival.inc`: 1 | twotowers/src/versus_survival.inc:3506 — TT_VS_SV26CANDLOG: each candidate site and why it failed (first 4000) |
| B38 |  |  | `versus_conquest.inc`: 11, `versus_survival.inc`: 1 | twotowers/src/versus_conquest.inc:502 — per map: [0] the Deeping Wall (17TOP1, B29); [1] the culvert (18HOLE1) and [2] the Hornburg |
| B39 |  |  | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:1204 — Conquest: villains beyond range may still be picked, so |
| B40 |  |  | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:112 — Map-specific heroes' point bleed; actor lives stay with B29. |
| C1 |  | yes | `options.c`: 3, `twotowers_manual.c`: 2, `rc_fastmath.h`: 1 | twotowers/src/options.c:869 — 2.0.1's Team Deathmatch: our 2 vs 2, Heroes vs Villains, 4 vs 4 |
| C2 |  | yes | `twotowers_manual.c`: 5, `rc_fastmath.h`: 1, `apu_core.c`: 1 | twotowers/src/twotowers_manual.c:3040 — 2.0.1's slot in place, as our absolute player (1 player 2, 2 player 3, 3 player 4) |
| C2e |  |  | `twotowers_manual.c`: 1, `versus_arena.inc`: 1 | twotowers/src/versus_arena.inc:5 — every player in the match: vs_nslots() is 2 up to four (2.0.1's Versus runs 3-4), but the arena -- ours -- |
| C2g |  |  | `twotowers_manual.c`: 3 | twotowers/src/twotowers_manual.c:4960 — he kept up: an archer 5 or more off shoots from there, not the sword |
| C2h |  |  | `twotowers_manual.c`: 2, `versus_ai5.inc`: 1 | twotowers/src/twotowers_manual.c:19411 — the CPU's count: every player in the match -- vs_nslots() is 2 up to four (2.0.1's Versus runs 3-4) |
| C2i |  |  | `versus_ai5.inc`: 3 | twotowers/src/versus_ai5.inc:232 — int lp = vs4_slot_of(MEM32(cm + 0x98)); *locked = lp &gt;= 0 && lp != ma && vs4_foes(ma, lp) && vs4_alive(lp); } |
| C2j |  |  | `twotowers_manual.c`: 4 | twotowers/src/twotowers_manual.c:19474 — a fighter's blows, per cent of the game's own (its weights were for a hero against hordes): set from [VSDMG] runs |
| C2j2 |  |  | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:9180 —  |
| C2k |  |  | `twotowers_manual.c`: 7, `heroes.c`: 3, `coopslot.h`: 1 | twotowers/src/heroes.c:359 — players 5-8 (slots 3-6): P1's copy, then player 2's, 3's and 4's pairs (with slot 0 in place) |
| C2k2 |  |  | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:7300 — the players 2.0.1's loops go over: 5-8 too |
| C2k3 |  |  | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:7280 — th to 8: P5-P8's hits wrote past it */ /* (2.1: th per player, 1 to 4) |
| C2k4 |  |  | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:18556 — once a tick: coop_nx() calls this thousands of times a frame |
| C3a |  |  | `main.c`: 3 | twotowers/src/main.c:263 — from 1024: 1704 names in the merged tree, a full cache sent the rest to the CRT's getenv on every call |
| C3b |  |  | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:20084 — sub_0005C160 adds the object [esp+4] to a list of the object in ecx: 64 slots at +0x7C, count at +0x17C, |
| C3c |  |  | `main.c`: 1, `options.c`: 1, `versus.c`: 1 | twotowers/src/options.c:24 — the TT_... switches through tt_getenv's cache (tt_env.h); TT_ENV_OLDC3C=1: the CRT's getenv every time |
| C5h |  |  | `main.c`: 5 | twotowers/src/main.c:274 — a hit by the address alone, as before |
| C5r |  |  | `versus_arena.inc`: 1 | twotowers/src/versus_arena.inc:250 — outside the arena and no nearer for 4 s: held behind something, the pull below undone each frame -- back to a |
| C6E | `TT_VS_OLDC6E` |  | `versus_survival.inc`: 7 | twotowers/src/versus_survival.inc:4347 — the shop opened with BACK, away from its spots |
| C6S | `TT_VS_OLDC6S` |  | `versus_conquest.inc`: 10, `options.c`: 4 | twotowers/src/options.c:1061 — the sides by map: the good one and the evil one each level is about. TT_VS_OLDC6S=1: no factions |
| C6V | `TT_VS_OLDC6V` |  | `versus_conquest.inc`: 5, `versus_survival.inc`: 2, `heroes.c`: 1, `twotowers_manual.c`: 1, `versus_voices_c6.inc`: 1 | twotowers/src/heroes.c:4500 — a voice line of a streamed bank by name (the caller keeps it: malloc'd PCM, mono), and a path beside the exe |
| C6Vc |  |  | `versus_voices_c6.inc`: 1 | twotowers/src/versus_voices_c6.inc:42 —  |
| C6Vd |  |  | `versus_voices_c6.inc`: 3 | twotowers/src/versus_voices_c6.inc:130 — no sound out: the mixer never ends it |
| C7A |  |  | `heroes.c`: 2 | twotowers/src/heroes.c:771 — ...and the hero's swings and combos fitted to him (s, f): with his one 69 in every step of every combo he |
| C7C0 |  |  | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:2195 — Read-only census; elapsed time starts at cq29_reset. |
| C7C1 |  |  | `twotowers_manual.c`: 3, `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:2394 — Experimental takeover. All writes require exactly TT_VS_C7KPROBE=1. |
| C7C1b |  |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:2535 — After the ten observation samples, bring one existing live enemy |
| C7C2 |  |  | `versus_conquest.inc`: 5 | twotowers/src/versus_conquest.inc:2403 — TT_VS_C7KXDIST: X distance threshold (default 6.0). TT_VS_C7KNOSWAP=1: same probe, no swap. |
| C7C2b |  |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:2504 — A by default: X makes no attack box |
| C7C3 |  |  | `versus_conquest.inc`: 6, `twotowers_manual.c`: 2 | twotowers/src/versus_conquest.inc:2248 — Real promotion: TT_VS_CQASCEND=1 (off by default). The soldier (P1, TT_VS_HERO1) and the hero |
| C7C3b |  |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:3562 — stamped later in this frame |
| C7C3c |  |  | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:11941 — stamped later in this frame: not yet |
| C7F |  |  | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:3749 — the points' flags in the world: a pole, a cloth in the owner's colour with the letter, the capture's progress |
| C7H |  |  | `versus_conquest.inc`: 9, `twotowers_manual.c`: 2 | twotowers/src/twotowers_manual.c:5789 — Amon Hen's Lurtz (the boss, and his bow): not a soldier of the army */ /* (C7L1b) 60 health against elves of 160-300 |
| C7H2 |  |  | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:4574 — Amon Hen: a short ray around the spawn center |
| C7H3 |  |  | `versus_conquest.inc`: 18, `twotowers_manual.c`: 5, `versus_conquest_b48_nav.inc`: 1 | twotowers/src/twotowers_manual.c:5768 — Amon Hen's second Legolas and Gimli (legolasObj1, gimliObj1) |
| C7H4 |  |  | `versus_conquest.inc`: 6 | twotowers/src/versus_conquest.inc:1417 — a stalemate broken: the enemy all on his attack point till then |
| C7H4b |  |  | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:5132 — not yet placed |
| C7I1 |  |  | `heroes.c`: 1 | twotowers/src/heroes.c:2048 — always a motion: an empty slot played held him in the T-pose, waiting for an end that never came |
| C7I2 |  |  | `versus_conquest.inc`: 14, `heroes.c`: 5 | twotowers/src/heroes.c:2049 — his composed stance (slot 160), fitted to the hero's skeleton: the guest's raw records stood him in an M |
| C7L1 |  |  | `twotowers_manual.c`: 2 | twotowers/src/twotowers_manual.c:5748 — Conquest from a clean level: of the campaign's villains, one of each kind in TT_VS_CQARMYDIV (6), at most |
| C7L1b |  |  | `twotowers_manual.c`: 2 | twotowers/src/twotowers_manual.c:5789 — 60 health against elves of 160-300 |
| C7L2 |  |  | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:4545 — Conquest's armies in their bases: once a level, every soldier of each side on the wall at its base, spread |
| C7L3 |  |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:4638 — player 1 at his side's base, not the arena's duel spawn |
| C7P |  |  | `twotowers_manual.c`: 1, `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:2797 — the Wall: one end, the middle, the other end |
| C7P2 |  |  | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:5755 — the allies (elves, type 23): one of two of each kind, at most TT_VS_CQALLIES (the Wall 10 + the 2 fellows) |
| C7S |  |  | `heroes.c`: 1 | twotowers/src/heroes.c:773 — sword and shield: his own swings (A 69, 41; Y 43, the lunge), his own shield guard 20; only the kick and the throw the hero's |
| C7T |  |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:2449 — bot test: each button in turn |
| C7T2 |  |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:2456 — stick directions, one per phase from 2 |
| C7T3 |  |  | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:2458 — '/' between phases */ } |
| C7T4 |  |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:2476 — held |
| C7T5 |  |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:2465 — a pair of buttons per phase: a, then b |
| C7T6 |  |  | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:5224 — player 1 held in a state waiting for INP_EXPIRED: the T-pose |
| C7W |  |  | `versus_conquest.inc`: 9, `twotowers_manual.c`: 2 | twotowers/src/twotowers_manual.c:5361 — the soldier's blows limited, before anything reads the presses |
| C33A | `TT_VS_OLDC33A` |  | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:4193 — the node rescue's spot: the next node toward the goal, else the ones past it (never past the goal), each first with the |
| C33B |  |  | `versus_survival.inc`: 1 | twotowers/src/versus_survival.inc:8721 — real deaths too; "DDX": one press every 0.5 s from 0.9 s; no X in it: X at 2.4 s |
| C33C | `TT_VS_OLDC33C` |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:4163 — the rescue's ground: sv26_ground26's chain, but the pathmap test takes the cell's pathmap over its whole height |
| C33D |  |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:4200 — nearest first |
| C33E | `TT_VS_OLDC33E` |  | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:2608 — Amon Hen CQX: P1's Rohan base respawn by the campaign start, where its camera frames him |
| C33E2 |  |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:3041 —  |
| C33E3 |  |  | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:2606 — cq7h_spawn is placing P1 |
| C33E4 |  |  | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:2622 — the enemies, not the players |
| C34A | `TT_VS_OLDC34A` |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:3239 — also with the spawn menu |
| C34F | `TT_VS_OLDC34F` |  | `versus_survival.inc`: 2 | twotowers/src/versus_survival.inc:2989 — too far to swing: walk in |
| C34H |  |  | `versus_survival.inc`: 10, `twotowers_manual.c`: 2 | twotowers/src/twotowers_manual.c:6026 — Survival's horde: how many orcs in all (the level's 8 and their copies) -- TT_VS_SVHORDE (64, 8..120; 0: as before) |
| C34R | `TT_VS_OLDC34R` |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:1940 — the respawn's last ground test: sv26_ground26 (Survival's zones, pathmap heights) turned down every Amon Hen base |
| C34T |  |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:5315 — test: fell an enemy every N s |
| C34W |  |  | `heroes.c`: 1, `twotowers_manual.c`: 1 | twotowers/src/heroes.c:5002 — the rohanwarrior hero's sword: model, texture |
| C35D | `TT_VS_OLDC35D` |  | `versus_conquest.inc`: 8 | twotowers/src/versus_conquest.inc:1691 — the enemy's soldiers x1.5 on ours, ours x0.6 on theirs |
| C35FF |  |  | `twotowers_manual.c`: 1, `versus_conquest.inc`: 1 | twotowers/src/twotowers_manual.c:15924 — Conquest: player 1's blow or shot on his own side is not taken |
| C36L | `TT_VS_OLDC36L` |  | `lang.c`: 5, `mode_i18n.h`: 1 | twotowers/src/lang.c:421 — the German/Italian/French text for an English mode text, or NULL (TT_VS_OLDC36L=1: off) |
| C7610 |  | yes | `heroes_troll_log.h`: 2, `heroes.c`: 1 | twotowers/src/heroes_troll_log.h:188 — con el troll en juego |
| CQ9A | `TT_VS_OLDCQ9A` |  | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:5852 — domination, kill streaks, captures and defences paying tickets, a warning with no points held |
| CQ9B | `TT_VS_OLDCQ9B` |  | `versus_conquest.inc`: 6 | twotowers/src/versus_conquest.inc:7322 — multi-kills, the enemy captain, the last minute |
| CQ9C | `TT_VS_OLDCQ9C` |  | `versus_conquest.inc`: 9, `twotowers_manual.c`: 1 | twotowers/src/versus_conquest.inc:8377 — the spawn shield, the last stand, the end's stats |
| CQ9D | `TT_VS_OLDCQ9D` |  | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:3868 — the objective's countdown |
| CQ9E | `TT_VS_OLDCQ9E` |  | `versus_conquest.inc`: 4, `twotowers_manual.c`: 1 | twotowers/src/versus_conquest.inc:7273 — healing at your points, the nemesis |
| CQ9F | `TT_VS_OLDCQ9F` |  | `versus_conquest.inc`: 7 | twotowers/src/versus_conquest.inc:9133 — the counter-attack: a lost point to take back |
| CQ9G | `TT_VS_OLDCQ9G` |  | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:7272 — the arrow storm |
| CQ9H | `TT_VS_OLDCQ9H` |  | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:9629 — the objective's mark in the world |
| CQ9I | `TT_VS_OLDCQ9I` |  | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:3401 — a fortified point's capture at half speed |
| CQ9J | `TT_VS_OLDCQ9J` |  | `versus_conquest.inc`: 5 | twotowers/src/versus_conquest.inc:1511 — the key point: one more for its owner in the bleed |
| CQ9K | `TT_VS_OLDCQ9K` |  | `versus_conquest.inc`: 5 | twotowers/src/versus_conquest.inc:7320 — player 1's foes as cq_soldier's side (0 = villain soldiers, 1 = allies) |
| CQ9L | `TT_VS_OLDCQ9L` |  | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:1513 — the supply crate |
| CQ9L2 |  |  | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:8438 — the crates taken (defined with CQ9L) |
| CQ9M | `TT_VS_OLDCQ9M` |  | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:7157 — the blitz: player 1's captures in a chain |
| CQ9N | `TT_VS_OLDCQ9N` |  | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:8341 — the war cry: player 1's third kill in a row heals his soldiers near and fires them up |
| CQ9O | `TT_VS_OLDCQ9O` |  | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:5900 — the dawn: once a match, a side far behind gets its help |
| CQ9O2 |  |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:8445 —  |
| CQ9P | `TT_VS_OLDCQ9P` |  | `versus_conquest.inc`: 6 | twotowers/src/versus_conquest.inc:1404 — player 1's spawn being placed: -1 the front, -2 the base, else a point |
| CQ9Q | `TT_VS_OLDCQ9Q` |  | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:3789 — the points out of sight: letter and distance at the screen's edge, the way they lie |
| CQ9R | `TT_VS_OLDCQ9R` |  | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:9381 — low health: where to heal |
| CQ9S | `TT_VS_OLDCQ9S` |  | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:1505 — an uncontested capture's step a second, by the men on the point |
| CQ9T | `TT_VS_OLDCQ9T` |  | `versus_conquest.inc`: 8 | twotowers/src/versus_conquest.inc:7069 — the rally banner (Battlefront's squad spawn): D-pad up plants it where player 1 stands |
| CQ9U | `TT_VS_OLDCQ9U` |  | `versus_conquest.inc`: 5 | twotowers/src/versus_conquest.inc:1418 — player 1's attack order: its point, its end |
| CQ9V | `TT_VS_OLDCQ9V` |  | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:6950 — overtime: time up, player 1's side not winning, he on a point not his -- it goes on while he holds there |
| CQ9W | `TT_VS_OLDCQ9W` |  | `versus_conquest.inc`: 5 | twotowers/src/versus_conquest.inc:1717 — the forge's edge, (CQ9X) the price on his head, (CQ10A) marked, (CQ10B) the escort, (CQ10D) the pennant's bearer, (CQ10E) the messenger, (CQ9Z) noted |
| CQ9X | `TT_VS_OLDCQ9X` |  | `versus_conquest.inc`: 6 | twotowers/src/versus_conquest.inc:1717 — the price on his head, (CQ10A) marked, (CQ10B) the escort, (CQ10D) the pennant's bearer, (CQ10E) the messenger, (CQ9Z) noted |
| CQ9Y | `TT_VS_OLDCQ9Y` |  | `versus_conquest.inc`: 5 | twotowers/src/versus_conquest.inc:6754 — Kill Confirmed: player 1's kills leave a token to pick up; the enemy denies it by stepping on it |
| CQ9Z | `TT_VS_OLDCQ9Z` |  | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:1435 — the last blow on player 1: its maker, where, when |
| CQ10A | `TT_VS_OLDCQ10A` |  | `versus_conquest.inc`: 6 | twotowers/src/versus_conquest.inc:1717 — marked, (CQ10B) the escort, (CQ10D) the pennant's bearer, (CQ10E) the messenger, (CQ9Z) noted |
| CQ10B | `TT_VS_OLDCQ10B` |  | `versus_conquest.inc`: 5 | twotowers/src/versus_conquest.inc:1717 — the escort, (CQ10D) the pennant's bearer, (CQ10E) the messenger, (CQ9Z) noted |
| CQ10D | `TT_VS_OLDCQ10D` |  | `versus_conquest.inc`: 5 | twotowers/src/versus_conquest.inc:1717 — the pennant's bearer, (CQ10E) the messenger, (CQ9Z) noted |
| CQ10E | `TT_VS_OLDCQ10E` |  | `versus_conquest.inc`: 5 | twotowers/src/versus_conquest.inc:6374 — the messenger: an allied soldier runs for a point not his -- see him there |
| CQ10F | `TT_VS_OLDCQ10F` |  | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:6251 — the catapults: three stones at a time, told 3 s ahead -- the foe's at player 1, ours at the foes' knot |
| CQ10G | `TT_VS_OLDCQ10G` |  | `versus_conquest.inc`: 10 | twotowers/src/versus_conquest.inc:6058 — the event director: one big event at a time, 25 s between starts |
| CQ10H | `TT_VS_OLDCQ10H` |  | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:6301 — ours spare our own |
| CQ10I | `TT_VS_OLDCQ10I` |  | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:9225 — to the fight: 12 s with no foe within 25 u -- a mark on the nearest fight |
| CQ10J | `TT_VS_OLDCQ10J` |  | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:9246 — hurt under 6 s ago (a captain, a hero), or taking a point |
| CQ10L | `TT_VS_OLDCQ10L` |  | `versus_conquest.inc`: 5 | twotowers/src/versus_conquest.inc:1717 — the horn sounded; (CQ10N) the wounded ally */ /* (CQ9W) the forge's edge, (CQ9X) the price on his head, (CQ10A) marked, (CQ10B) the escort, (CQ10D) the pennant's bearer, (CQ10E) the messenger, (CQ9Z) noted |
| CQ10M | `TT_VS_OLDCQ10M` |  | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:1462 — player 1's |
| CQ10N | `TT_VS_OLDCQ10N` |  | `versus_conquest.inc`: 6 | twotowers/src/versus_conquest.inc:1717 — the wounded ally */ /* (CQ9W) the forge's edge, (CQ9X) the price on his head, (CQ10A) marked, (CQ10B) the escort, (CQ10D) the pennant's bearer, (CQ10E) the messenger, (CQ9Z) noted |
| CQ10O | `TT_VS_OLDCQ10O` |  | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:7849 — the enemy healer (F10O's shaman): every 2 s he heals the foes round him -- a target to reach first |
| CQ10P | `TT_VS_OLDCQ10P` |  | `versus_conquest.inc`: 5 | twotowers/src/versus_conquest.inc:7948 — the enemy veteran: the foe who slays 3 of ours is marked, tougher, and worth tickets |
| CQ10Q | `TT_VS_OLDCQ10Q` |  | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:7324 — one role per foe: is he already the captain, the horn blower, the healer or the veteran? |
| CQ10R | `TT_VS_OLDCQ10R` |  | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:8086 — assists (Battlefront's assist points): a foe player 1 hurt who falls to an ally of ours within 8 s counts; |
| CQ10S | `TT_VS_OLDCQ10S` |  | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:8143 — on the edge: player 1 at 20 % or less who climbs back over half or slays 2 foes within 20 s, alive, |
| CQ10T | `TT_VS_OLDCQ10T` |  | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:8188 — the lead changes, called: by 3 tickets or more, 25 s apart at least |
| CQ10U | `TT_VS_OLDCQ10U` |  | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:8212 — the capture's last seconds: one of ours falling (red), one almost ours (green) |
| CQ10V | `TT_VS_OLDCQ10V` |  | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:5881 — the kill milestones |
| CQ10X | `TT_VS_OLDCQ10X` |  | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:4944 —  |
| CQ10Y | `TT_VS_OLDCQ10Y` |  | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:8472 — the battle rating: a grade from player 1's work; its letter, and the score in *sc |
| CQ10Z | `TT_VS_OLDCQ10Z` |  | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:8240 — the half-time report: tickets and points held, once, at half the battle |
| CQ11A | `TT_VS_OLDCQ11A` |  | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:8260 — the battle's arc: the widest lead and the deepest hole in tickets, for the results |
| CQ11B | `TT_VS_OLDCQ11B` |  | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:8276 — player 1's lives: time alive in play, the 3 and 6 minute marks, the longest and the average for the results |
| CQ11C | `TT_VS_OLDCQ11C` |  | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:8318 — the last point: one short of domination, either way -- told 2.5 s late, 40 s between two of a kind |
| CQ11D | `TT_VS_OLDCQ11D` |  | `versus_conquest.inc`: 5 | twotowers/src/versus_conquest.inc:8473 — records that last: tt_conquest_records.txt beside the exe, one line a map |
| CQ11E | `TT_VS_OLDCQ11E` |  | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:8579 — first blood: the battle's first death, told once |
| CQ11F | `TT_VS_OLDCQ11F` |  | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:8597 — the bow (as SV's F11C): a kill 7 u off within 3 s of an arrow loosed is the bow's; 3, 6, 9... in a row pay |
| CQ11G | `TT_VS_OLDCQ11G` |  | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:1717 — the flank */ /* (CQ10L) the horn sounded; (CQ10N) the wounded ally */ /* (CQ9W) the forge's edge, (CQ9X) the price on his head, (CQ10A) marked, (CQ10B) the escort, (CQ10D) the pennant's bearer, (CQ10E) the messenger, (CQ9Z) noted |
| CQ11H | `TT_VS_OLDCQ11H` |  | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:1717 — the sweep */ /* (CQ11G) the flank */ /* (CQ10L) the horn sounded; (CQ10N) the wounded ally */ /* (CQ9W) the forge's edge, (CQ9X) the price on his head, (CQ10A) marked, (CQ10B) the escort, (CQ10D) the pennant's bearer, (CQ10E) the… |
| CQ11I | `TT_VS_OLDCQ11I` |  | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:1717 — adrenaline */ /* (CQ11H) the sweep */ /* (CQ11G) the flank */ /* (CQ10L) the horn sounded; (CQ10N) the wounded ally */ /* (CQ9W) the forge's edge, (CQ9X) the price on his head, (CQ10A) marked, (CQ10B) the escort, (CQ10D) the penn… |
| CQ11J | `TT_VS_OLDCQ11J` |  | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:1717 — the counter */ /* (CQ11I) adrenaline */ /* (CQ11H) the sweep */ /* (CQ11G) the flank */ /* (CQ10L) the horn sounded; (CQ10N) the wounded ally */ /* (CQ9W) the forge's edge, (CQ9X) the price on his head, (CQ10A) marked, (CQ10B) th… |
| CQ11K | `TT_VS_OLDCQ11K` |  | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:1717 — the finishing blow */ /* (CQ11J) the counter */ /* (CQ11I) adrenaline */ /* (CQ11H) the sweep */ /* (CQ11G) the flank */ /* (CQ10L) the horn sounded; (CQ10N) the wounded ally */ /* (CQ9W) the forge's edge, (CQ9X) the price on his… |
| CQ11L | `TT_VS_OLDCQ11L` |  | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:1717 — the clean rhythm */ /* (CQ11K) the finishing blow */ /* (CQ11J) the counter */ /* (CQ11I) adrenaline */ /* (CQ11H) the sweep */ /* (CQ11G) the flank */ /* (CQ10L) the horn sounded; (CQ10N) the wounded ally */ /* (CQ9W) the forge'… |
| CQ11M | `TT_VS_OLDCQ11M` |  | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:1717 — the bastion */ /* (CQ11L) the clean rhythm */ /* (CQ11K) the finishing blow */ /* (CQ11J) the counter */ /* (CQ11I) adrenaline */ /* (CQ11H) the sweep */ /* (CQ11G) the flank */ /* (CQ10L) the horn sounded; (CQ10N) the wounded al… |
| CQ11N | `TT_VS_OLDCQ11N` |  | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:1717 — the opening blow */ /* (CQ11M) the bastion */ /* (CQ11L) the clean rhythm */ /* (CQ11K) the finishing blow */ /* (CQ11J) the counter */ /* (CQ11I) adrenaline */ /* (CQ11H) the sweep */ /* (CQ11G) the flank */ /* (CQ10L) the horn… |
| CQ11O | `TT_VS_OLDCQ11O` |  | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:1717 — the pincer */ /* (CQ11N) the opening blow */ /* (CQ11M) the bastion */ /* (CQ11L) the clean rhythm */ /* (CQ11K) the finishing blow */ /* (CQ11J) the counter */ /* (CQ11I) adrenaline */ /* (CQ11H) the sweep */ /* (CQ11G) the flan… |
| CQ11P | `TT_VS_OLDCQ11P` |  | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:1717 — in formation */ /* (CQ11O) the pincer */ /* (CQ11N) the opening blow */ /* (CQ11M) the bastion */ /* (CQ11L) the clean rhythm */ /* (CQ11K) the finishing blow */ /* (CQ11J) the counter */ /* (CQ11I) adrenaline */ /* (CQ11H) the s… |
| CQ11Q | `TT_VS_OLDCQ11Q` |  | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:1717 — no let up */ /* (CQ11P) in formation */ /* (CQ11O) the pincer */ /* (CQ11N) the opening blow */ /* (CQ11M) the bastion */ /* (CQ11L) the clean rhythm */ /* (CQ11K) the finishing blow */ /* (CQ11J) the counter */ /* (CQ11I) adrena… |
| CQ11R | `TT_VS_OLDCQ11R` |  | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:8926 — the breather (as SV's F11O): player 1 below half health, no blow for 8 s and no enemy soldier within 10 units: |
| CQ11S | `TT_VS_OLDCQ11S` |  | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:1717 — the charge */ /* (CQ11Q) no let up */ /* (CQ11P) in formation */ /* (CQ11O) the pincer */ /* (CQ11N) the opening blow */ /* (CQ11M) the bastion */ /* (CQ11L) the clean rhythm */ /* (CQ11K) the finishing blow */ /* (CQ11J) the cou… |
| CQ11T | `TT_VS_OLDCQ11T` |  | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:1717 — grit */ /* (CQ11S) the charge */ /* (CQ11Q) no let up */ /* (CQ11P) in formation */ /* (CQ11O) the pincer */ /* (CQ11N) the opening blow */ /* (CQ11M) the bastion */ /* (CQ11L) the clean rhythm */ /* (CQ11K) the finishing blow */… |
| CQ11U | `TT_VS_OLDCQ11U` |  | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:1717 — covering fire */ /* (CQ11T) grit */ /* (CQ11S) the charge */ /* (CQ11Q) no let up */ /* (CQ11P) in formation */ /* (CQ11O) the pincer */ /* (CQ11N) the opening blow */ /* (CQ11M) the bastion */ /* (CQ11L) the clean rhythm */ /* (… |
| CQ12A | `TT_VS_OLDCQ12A` |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:2254 — coop_level_n + 1 of the last promotion: FIN11S only on that same level load |
| CQ12E01 | `TT_VS_OLDCQ12E01` |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:2878 — a Rohan P1 off the walk (the Breached Wall's stair): moved as an Isengard one |
| CQ12E02 | `TT_VS_OLDCQ12E02` |  | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:10661 — Conquest: an eye under the ground or behind the slope |
| CQ12E03 | `TT_VS_OLDCQ12E03` |  | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:4470 — the opening: all to the front |
| CQ12E04 | `TT_VS_OLDCQ12E04` |  | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:12553 — Conquest: the chest |
| CQ12E11 | `TT_VS_OLDCQ12E11` |  | `menus.c`: 1 | twotowers/src/menus.c:1716 — the game's language, lines that fit |
| CQ12E9 | `TT_VS_OLDCQ12E9` |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:2917 —  |
| CQ12L | `TT_VS_OLDCQ12L` |  | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:5287 — the lean Conquest: the CQ10/CQ11 specials off through their own switches; TT_VS_OLDCQ12L=1 all on as before |
| CQ12P | `TT_VS_OLDCQ12P` |  | `twotowers_manual.c`: 3, `versus_conquest_b48_nav.inc`: 1 | twotowers/src/twotowers_manual.c:5774 — the campaign troll: not in this balance |
| CQ13H | `TT_VS_OLDCQ13H` |  | `versus_conquest.inc`: 8 | twotowers/src/versus_conquest.inc:1497 — the AI hero of each side (cq_soldier's side) |
| CQ13N | `TT_VS_OLDCQ13N` |  | `versus_conquest.inc`: 9 | twotowers/src/versus_conquest.inc:1499 — fewer Conquest notices: the ones that tell nothing new or change nothing go quiet; the effects stay. |
| CQ13T | `TT_VS_OLDCQ13T` |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:2990 — simple Conquest too: every death costs its side a ticket |
| CQ20 | `TT_VS_OLDCQ20` |  | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:10067 — Conquest: no 3-2-1, 0.5 s to land |
| CQ28 | `TT_VS_OLDCQ28` |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:3686 — who is bleeding tickets, blinking |
| CQ30 | `TT_VS_OLDCQ30` |  | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:10743 — every map */ && sv_cam_native() && !sv_zonecam(coop_first_char, coop_now(), 0)) { vs_cam_ours = 0; return; } |
| CQ32 | `TT_VS_OLDCQ32` |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:3422 — one of his side's points: only enemies on it |
| CQX3 | `TT_VS_OLDCQX3` |  | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:1554 — Amon Hen CQX: the three middle points (the old B, C, D, now A, B, C), the same walk from both bases. TT_VS_OLDCQX3: five |
| CQXD2 | `TT_VS_OLDCQXD2` |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:5528 — stuck twice: the chase walks where the march does not |
| CQXF2 | `TT_VS_OLDCQXF2` |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:5362 — set as a hero is set (SetPosition and every copy) and his fall stopped: |
| CQXPM2 | `TT_VS_OLDCQXPM2` |  | `twotowers_manual.c`: 2 | twotowers/src/twotowers_manual.c:9280 — keep it only when his cell is walkable on it: inside its box but off its cells (Amon Hen's Rohan base pit, |
| CQXR2 | `TT_VS_OLDCQXR2` |  | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:1911 — Rohan's base never passed (0 of 20): a low ray, and the base itself at last |
| CQXW4 |  |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:5594 — input 21 leads to idle 0/1 |
| CQXW8 |  |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:5592 — the Conquest brain graph, once per graph |
| CQXW10 | `TT_VS_OLDCQXW10` |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:5599 —  |
| CQXZ2 | `TT_VS_OLDCQXZ2` |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:5540 — 12 s: there every order dies at once (no path from that spot), it never walks out |
| CQXZ3 | `TT_VS_OLDCQXZ3` |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:5561 — stuck by the point itself (its nearest node is the point's): |
| D3D |  | yes | `nv2a_gl.inc`: 2, `nv2a_pb_exec.c`: 1, `xbox_memory_layout.c`: 1, `fb_present.c`: 1 | xboxrecomp-0.12.0/src/kernel/nv2a_gl.inc:3134 — draws a quad for it; a GL clear honours the scissor and colour mask |
| DDS9 |  | yes | `xbox_memory_layout.c`: 1 | xboxrecomp-0.12.0/src/kernel/xbox_memory_layout.c:259 — , which is what identifies them: |
| DWORD64 |  | yes | `main.c`: 2 | twotowers/src/main.c:355 — (uintptr_t)rip, &disp, sym)) |
| F1W | `TT_VS_OLDF1W` |  | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:2677 — the share of a ring around p (radius r) the pathmaps leave open |
| F1X | `TT_VS_OLDF1X` |  | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:3083 — on walkable ground |
| F1Y | `TT_VS_OLDF1Y` |  | `versus_conquest.inc`: 3, `versus_conquest_b48_nav.inc`: 1 | twotowers/src/versus_conquest.inc:2174 — the site really used, for the [CQ44] log |
| F4C | `TT_VS_OLDF4C` |  | `versus_survival.inc`: 2 | twotowers/src/versus_survival.inc:2897 — the attackers a hero has now: standing orcs within 14 u whose brain is in attack mode on him (c+0x108 set) |
| F4D | `TT_VS_OLDF4D` |  | `versus_survival.inc`: 6 | twotowers/src/versus_survival.inc:403 — 2 s x 0.95^(R-1), at least 0.3 s; quick while fewer than 3 are up |
| F4E | `TT_VS_OLDF4E` |  | `versus_survival.inc`: 5 | twotowers/src/versus_survival.inc:3331 — set: a spot the frustum holds but a wall or the ground hides counts as unseen |
| F4F | `TT_VS_OLDF4F` |  | `versus_survival.inc`: 3 | twotowers/src/versus_survival.inc:2998 — more often: 1.4 s - 90 ms a round, 0.5 s from round 10; 2 + (R-1)/2 attackers, 6 at most |
| F4G | `TT_VS_OLDF4G` |  | `versus_survival.inc`: 3 | twotowers/src/versus_survival.inc:3052 — the blow's reach and cadence; circling far off: the walk order too |
| F4H | `TT_VS_OLDF4H` |  | `versus_survival.inc`: 2 | twotowers/src/versus_survival.inc:3520 — what the hero can be reached from: a flood over the open cells of his pathmap |
| F4I | `TT_VS_OLDF4I` |  | `versus_survival.inc`: 3, `twotowers_manual.c`: 1 | twotowers/src/versus_survival.inc:9053 — the pause between rounds; 0: the old one |
| F4J | `TT_VS_OLDF4J` |  | `versus_survival.inc`: 6 | twotowers/src/versus_survival.inc:3383 — spawn spots whose orc got stuck, banned for 45 s |
| F4K | `TT_VS_OLDF4K` |  | `versus_survival.inc`: 1 | twotowers/src/versus_survival.inc:9019 — the round's slow tail |
| F4L | `TT_VS_OLDF4L` |  | `versus_survival.inc`: 1 | twotowers/src/versus_survival.inc:3058 — any state, not only circling |
| F4M | `TT_VS_OLDF4M` |  | `versus_survival.inc`: 3 | twotowers/src/versus_survival.inc:7448 — standoff rescue: see tools/b53/fix_F4M.py. TT_VS_OLDF4M=1 turns it off. |
| F5 |  | yes | `main.c`: 1 | twotowers/src/main.c:158 — : mods, language and settings for those who start the game without it -- |
| F8A | `TT_VS_OLDF8A` |  | `versus_survival.inc`: 1 | twotowers/src/versus_survival.inc:1948 — alone: every kill is P1's |
| F8B | `TT_VS_OLDF8B` |  | `versus_survival.inc`: 2 | twotowers/src/versus_survival.inc:2771 — low health, blinking |
| F8C | `TT_VS_OLDF8C` |  | `versus_sv_bloque3.inc`: 2 | twotowers/src/versus_sv_bloque3.inc:171 — the 6 nearest within 18 u, not the first 6 of the ledger |
| F8D | `TT_VS_OLDF8D` |  | `versus_survival.inc`: 3 | twotowers/src/versus_survival.inc:7391 — the points you have, when short |
| F8E | `TT_VS_OLDF8E` |  | `versus_survival.inc`: 5, `twotowers_manual.c`: 1, `versus_sv_bloque3.inc`: 1 | twotowers/src/versus_survival.inc:2340 — after "WAVE N: KIND", what the kind does |
| F8F | `TT_VS_OLDF8F` |  | `versus_survival.inc`: 1 | twotowers/src/versus_survival.inc:7274 — no orc near for 4 s: which way they are |
| F8G | `TT_VS_OLDF8G` |  | `versus_survival.inc`: 2 | twotowers/src/versus_survival.inc:4408 — the newest zone pays x1.5 |
| F8H | `TT_VS_OLDF8H` |  | `versus_survival.inc`: 4 | twotowers/src/versus_survival.inc:4415 — add up the gains that come close together |
| F8I | `TT_VS_OLDF8I` |  | `versus_survival.inc`: 2 | twotowers/src/versus_survival.inc:9058 — the panel in the game's language |
| F8J | `TT_VS_OLDF8J` |  | `versus_survival.inc`: 4, `versus_sv_bloque3.inc`: 2 | twotowers/src/versus_survival.inc:1742 — an element colour is ABGR; TT_VS_OLDF8J=1: the old (red and blue swapped) value |
| F9A | `TT_VS_OLDF9A` |  | `versus_survival.inc`: 15, `versus_sv_bloque3.inc`: 1 | twotowers/src/versus_survival.inc:1367 — Black Ops' power-ups: the loot on the ground, taken by stepping on it; new kinds. TT_VS_OLDF9A=1: off |
| F9B | `TT_VS_OLDF9B` |  | `versus_survival.inc`: 7 | twotowers/src/versus_survival.inc:1386 — combos and the wave's trial |
| F9C | `TT_VS_OLDF9C` |  | `versus_survival.inc`: 10 | twotowers/src/versus_survival.inc:4699 — the mystery box: the shop's last row |
| F9D | `TT_VS_OLDF9D` |  | `versus_survival.inc`: 11 | twotowers/src/versus_survival.inc:1393 — the blade's level (player 1), carriers slain |
| F9E | `TT_VS_OLDF9E` |  | `versus_survival.inc`: 8 | twotowers/src/versus_survival.inc:4791 — the kill may be counted a moment later |
| F9F | `TT_VS_OLDF9F` |  | `versus_survival.inc`: 6, `versus_sv_bloque3.inc`: 1 | twotowers/src/versus_survival.inc:802 — an elite's trait, or -1 |
| F9G | `TT_VS_OLDF9G` |  | `versus_survival.inc`: 8 | twotowers/src/versus_survival.inc:1665 — the power point |
| F9H | `TT_VS_OLDF9H` |  | `versus_survival.inc`: 2 | twotowers/src/versus_survival.inc:1958 —  |
| F9I | `TT_VS_OLDF9I` |  | `versus_survival.inc`: 7 | twotowers/src/versus_survival.inc:1666 — the nemesis |
| F9J | `TT_VS_OLDF9J` |  | `versus_survival.inc`: 5 | twotowers/src/versus_survival.inc:5236 — an orc planted near a hero |
| F9K | `TT_VS_OLDF9K` |  | `versus_survival.inc`: 11 | twotowers/src/versus_survival.inc:8964 — the eagles took them: the end, won |
| F9K2 | `TT_VS_OLDF9K2` |  | `versus_survival.inc`: 2 | twotowers/src/versus_survival.inc:5291 — up, they stay |
| F9L | `TT_VS_OLDF9L` |  | `versus_survival.inc`: 10 | twotowers/src/versus_survival.inc:4755 — the oil trap's row |
| F9M | `TT_VS_OLDF9M` |  | `versus_survival.inc`: 8 | twotowers/src/versus_survival.inc:2427 — a new wave, a new banner maybe |
| F9N | `TT_VS_OLDF9N` |  | `versus_survival.inc`: 13 | twotowers/src/versus_survival.inc:5378 — the Palantir's pact: more danger for more points, to the wave's end |
| F9N2 |  |  | `versus_survival.inc`: 1 | twotowers/src/versus_survival.inc:9147 — the pacts, the banners |
| F9O | `TT_VS_OLDF9O` |  | `versus_survival.inc`: 13 | twotowers/src/versus_survival.inc:2824 — the edge marks drawn this frame |
| F9P | `TT_VS_OLDF9P` |  | `versus_survival.inc`: 2 | twotowers/src/versus_survival.inc:9062 — the medals; how many |
| F9Q | `TT_VS_OLDF9Q` |  | `versus_survival.inc`: 2 | twotowers/src/versus_survival.inc:1976 —  |
| F9R | `TT_VS_OLDF9R` |  | `versus_survival.inc`: 8, `twotowers_manual.c`: 1 | twotowers/src/versus_survival.inc:1634 — 1: a blow on a hero under the cloak, to be 0 |
| F9S | `TT_VS_OLDF9S` |  | `versus_survival.inc`: 4 | twotowers/src/versus_survival.inc:1491 — late, and something left to give |
| F9T | `TT_VS_OLDF9T` |  | `versus_survival.inc`: 12 | twotowers/src/versus_survival.inc:1489 — the box for sale, from the 3rd wave, one fair at a time |
| F9U | `TT_VS_OLDF9U` |  | `versus_survival.inc`: 6 | twotowers/src/versus_survival.inc:1418 — the phial: its charge (100 full), times spent |
| F9V | `TT_VS_OLDF9V` |  | `versus_survival.inc`: 10 | twotowers/src/versus_survival.inc:6824 — the Shield of Rohan (Black Ops' buildable): three pieces from elites and bosses, then a shield that soaks blows |
| F9W | `TT_VS_OLDF9W` |  | `versus_survival.inc`: 7 | twotowers/src/versus_survival.inc:6993 — the sapper of Isengard (Helm's Deep's bomb; Black Ops' exploding zombie): kill him far off, or he goes off by you |
| F9X | `TT_VS_OLDF9X` |  | `versus_survival.inc`: 9 | twotowers/src/versus_survival.inc:1458 — MIRUVOR: a blow player 1 landed +50 %; the health after |
| F9Y | `TT_VS_OLDF9Y` |  | `versus_survival.inc`: 5 | twotowers/src/versus_survival.inc:5653 — the last breath: a deadly blow leaves 1, then 3 s untouched and 30 % back; once in 2 waves a hero, from the 3rd |
| F9Z | `TT_VS_OLDF9Z` |  | `versus_survival.inc`: 6 | twotowers/src/versus_survival.inc:5687 — where a blow came from: a red mark at the side of the screen, the orc out of sight |
| F10 |  | yes | `menus.c`: 1, `prompts.inc`: 1, `setup_launcher.cpp`: 1, `twotowers_manual.c`: 1, `nv2a_d3d11_shaders.h`: 1, `fb_present.c`: 1 | xboxrecomp-0.12.0/src/kernel/nv2a_d3d11_shaders.h:264 — on an HDR screen: at paper white, as the picture's normal scenes |
| F10A | `TT_VS_OLDF10A` |  | `versus_survival.inc`: 6 | twotowers/src/versus_survival.inc:5741 — Gondor's beacons: one a wave to light by standing at it; the seven lit, Gondor answers |
| F10B | `TT_VS_OLDF10B` |  | `versus_survival.inc`: 5 | twotowers/src/versus_survival.inc:6382 — the Lorien archers: D-pad right calls a rain of arrows round player 1 for 8 s, once a wave, for points |
| F10D | `TT_VS_OLDF10D` |  | `versus_survival.inc`: 7 | twotowers/src/versus_survival.inc:6470 — the named nemesis (Shadow of Mordor): the orc you did not avenge comes back, stronger each time he wins |
| F10E | `TT_VS_OLDF10E` |  | `versus_survival.inc`: 7 | twotowers/src/versus_survival.inc:6615 — the wave's challenge (Black Ops' trials, Gears' bonus objectives): one task, done it pays |
| F10F | `TT_VS_OLDF10F` |  | `versus_survival.inc`: 8 | twotowers/src/versus_survival.inc:6684 — a hero on the ground; 3 s off it fails |
| F10G | `TT_VS_OLDF10G` |  | `versus_survival.inc`: 9 | twotowers/src/versus_survival.inc:4439 — the event director: a few specials a wave, 8 s apart |
| F10H | `TT_VS_OLDF10H` |  | `versus_survival.inc`: 3 | twotowers/src/versus_survival.inc:9075 — the F10 feats |
| F10I |  |  | `versus_survival.inc`: 1 | twotowers/src/versus_survival.inc:5789 — the name says HOGUERA |
| F10J | `TT_VS_OLDF10J` |  | `versus_survival.inc`: 7 | twotowers/src/versus_survival.inc:5851 — the ballista of the Hornburg (Black Ops' turret): a war engine set near now and then; stand at it and it shoots |
| F10K | `TT_VS_OLDF10K` |  | `versus_survival.inc`: 7 | twotowers/src/versus_survival.inc:1378 — the huorns: the wave they came, times, orcs felled |
| F10L | `TT_VS_OLDF10L` |  | `versus_survival.inc`: 8 | twotowers/src/versus_survival.inc:5997 — the horn blower (Battlefront's officer, Black Ops' warned threat): an orc with a war horn and his seconds over him; |
| F10M | `TT_VS_OLDF10M` |  | `versus_survival.inc`: 2 | twotowers/src/versus_survival.inc:9080 — F10L |
| F10N | `TT_VS_OLDF10N` |  | `versus_survival.inc`: 6 | twotowers/src/versus_survival.inc:6084 — the enemy volleys (CQ10F's catapults here): three, each told 3 s ahead on a hero's ground; keep moving, or lure |
| F10O | `TT_VS_OLDF10O` |  | `versus_survival.inc`: 8 | twotowers/src/versus_survival.inc:6284 — the shaman of Isengard (Black Ops' special enemy): an orc that heals the orcs round him every 2 s -- a target |
| F10P | `TT_VS_OLDF10P` |  | `versus_survival.inc`: 11 | twotowers/src/versus_survival.inc:71 — the same in Spanish, and the pick between the two |
| F10Q | `TT_VS_OLDF10Q` |  | `versus_survival.inc`: 7 | twotowers/src/versus_survival.inc:1432 — one role per orc: is he already a special (carrier, banner, sapper, named nemesis, horn, shaman)? |
| F10R | `TT_VS_OLDF10R` |  | `versus_survival.inc`: 4 | twotowers/src/versus_survival.inc:4982 — the shield: blows blocked; shields broken |
| F10S | `TT_VS_OLDF10S` |  | `versus_survival.inc`: 6 | twotowers/src/versus_survival.inc:6177 — on the edge (Black Ops' clutch): a hero at 20 % or less who climbs back over half or slays 3 orcs within |
| F10T | `TT_VS_OLDF10T` |  | `versus_survival.inc`: 4 | twotowers/src/versus_survival.inc:6244 — the swift wave: cleared under par (2.5 s an orc needed + 15 s), points |
| F10U | `TT_VS_OLDF10U` |  | `versus_survival.inc`: 3 | twotowers/src/versus_survival.inc:635 — "in sight" said this run |
| F10V | `TT_VS_OLDF10V` |  | `versus_survival.inc`: 4 | twotowers/src/versus_survival.inc:6258 — the run's kill milestones: 50, then each 100 -- a notice and points |
| F10W | `TT_VS_OLDF10W` |  | `versus_survival.inc`: 3 | twotowers/src/versus_survival.inc:851 — who leads the kills in co-op: 0 nobody yet, 1 P1, 2 P2 |
| F10X | `TT_VS_OLDF10X` |  | `versus_survival.inc`: 2 | twotowers/src/versus_survival.inc:9091 — the run's rating: a grade from the waves and the feats |
| F10Y | `TT_VS_OLDF10Y` |  | `versus_survival.inc`: 8 | twotowers/src/versus_survival.inc:850 — the run's clock: start, end (0 = still running) |
| F10Z | `TT_VS_OLDF10Z` |  | `versus_survival.inc`: 4 | twotowers/src/versus_survival.inc:8700 — the next wave's warning: 3 s before the pause ends |
| F11A | `TT_VS_OLDF11A` |  | `versus_survival.inc`: 7 | twotowers/src/versus_survival.inc:8124 — waves without falling: who went down this wave, the run paid at 3, 5, 10, 15... |
| F11B | `TT_VS_OLDF11B` |  | `versus_survival.inc`: 7 | twotowers/src/versus_survival.inc:8148 — the boss on the clock: his coming seen here, his fall timed in sv11b_slain, the notice 2.5 s late |
| F11C | `TT_VS_OLDF11C` |  | `versus_survival.inc`: 8 | twotowers/src/versus_survival.inc:8178 — the bow: a kill 7 u off within 3 s of an arrow loosed is the bow's; 3, 6, 9... in a row (no blade kill |
| F11D | `TT_VS_OLDF11D` |  | `versus_survival.inc`: 7 | twotowers/src/versus_survival.inc:8229 — the flank: a hero's first blow on an orc still whole, struck from behind (its back to him, 6 u or nearer), |
| F11E | `TT_VS_OLDF11E` |  | `versus_survival.inc`: 9 | twotowers/src/versus_survival.inc:8269 — the sweep: 3 or more orcs a hero strikes or slays 6 u or nearer within 0.4 s of the first |
| F11F | `TT_VS_OLDF11F` |  | `versus_survival.inc`: 7 | twotowers/src/versus_survival.inc:8311 — adrenaline: a hero at a quarter of his health or less strikes half again as hard |
| F11G | `TT_VS_OLDF11G` |  | `versus_survival.inc`: 7 | twotowers/src/versus_survival.inc:8341 — the counter: the orc that has just struck a hero, struck back by him within 1.5 s, takes the blow twice |
| F11H | `TT_VS_OLDF11H` |  | `versus_survival.inc`: 7 | twotowers/src/versus_survival.inc:8376 — the finishing blow: a hero's blow that leaves an orc at 15 % of its health or less finishes it |
| F11I | `TT_VS_OLDF11I` |  | `versus_survival.inc`: 7 | twotowers/src/versus_survival.inc:8408 — the clean rhythm: every 8th blow a hero lands in a row without losing health lands twice |
| F11J | `TT_VS_OLDF11J` |  | `versus_survival.inc`: 7 | twotowers/src/versus_survival.inc:8445 — the last one standing (coop): while his partner is down, a hero strikes half again as hard |
| F11K | `TT_VS_OLDF11K` |  | `versus_survival.inc`: 7 | twotowers/src/versus_survival.inc:8472 — the opening blow: a hero's first blow on an untouched orc lands half again as hard |
| F11L | `TT_VS_OLDF11L` |  | `versus_survival.inc`: 7 | twotowers/src/versus_survival.inc:8502 — the pincer (coop): a blow on the orc the partner struck less than 1.5 s ago lands a third harder |
| F11M | `TT_VS_OLDF11M` |  | `versus_survival.inc`: 3 | twotowers/src/versus_survival.inc:8533 — back to back (coop): both heroes up and within 6 units of each other: an orc's blow lands 20 % softer |
| F11N | `TT_VS_OLDF11N` |  | `versus_survival.inc`: 7 | twotowers/src/versus_survival.inc:8553 — no let up: a hero's third and later blow in a row on the same orc (less than 2 s apart) lands 20 % harder |
| F11O | `TT_VS_OLDF11O` |  | `versus_survival.inc`: 5 | twotowers/src/versus_survival.inc:8583 — the breather: below half health, no blow for 8 s and no orc within 10 units: 1 % of his health back a second, |
| F11P | `TT_VS_OLDF11P` |  | `versus_survival.inc`: 5 | twotowers/src/versus_survival.inc:8617 — the charge: the heroes' first blow of each wave opens 10 s in which their blows land 25 % harder |
| F11Q | `TT_VS_OLDF11Q` |  | `versus_survival.inc`: 5 | twotowers/src/versus_survival.inc:8641 — grit: a hero struck 3 times with less than 1.5 s between blows takes half damage for 3 s (then 10 s before |
| F11R | `TT_VS_OLDF11R` |  | `versus_survival.inc`: 6 | twotowers/src/versus_survival.inc:8665 — covering fire (coop): a hero's blow on an orc that struck his partner in the last 3 s lands 30 % harder |
| F11S | `TT_VS_OLDF11S` |  | `versus_survival.inc`: 4 | twotowers/src/versus_survival.inc:9165 — covering fire |
| F1240 |  |  | `split_probe.inc`: 1 | twotowers/src/split_probe.inc:15 — and the objects queued for it (0x8DAC0 fills the queue, 0x522E0 empties it). The last view's two are F1310's |
| F6036F71 |  | yes | `heroes.c`: 1 | twotowers/src/heroes.c:177 — on the cave |
| FFA3 |  |  | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:19547 — ; one built late set out now |
| FFA8 |  |  | `versus_arena.inc`: 1 | twotowers/src/versus_arena.inc:251 — . TT_VS_OLDC5R=1: never |
| FIN1 | `TT_VS_OLDFIN1` |  | `versus_survival.inc`: 2 | twotowers/src/versus_survival.inc:2704 — the status line lost its tail (a word that does not fit is not drawn): wider, then two lines |
| FIN2 | `TT_VS_OLDFIN2` |  | `versus_survival.inc`: 2, `versus_sv_bloque3.inc`: 1 | twotowers/src/versus_survival.inc:4823 — world labels hide under the health swords strip |
| FIN3 | `TT_VS_OLDFIN3` |  | `versus_survival.inc`: 1 | twotowers/src/versus_survival.inc:1180 — by a hero, behind him if it can, on ground a ray finds at his height and his pathmap |
| FIN4 | `TT_VS_OLDFIN4` |  | `versus_survival.inc`: 1 | twotowers/src/versus_survival.inc:2738 — a long notice ran over the arrows: two lines between the corner gauges (x 170..470) |
| FIN5 | `TT_VS_OLDFIN5` |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:7198 — domination needs longer (45 s, 60 s with &lt;=2 points) and can't end a match before 90 s of play |
| FIN6 | `TT_VS_OLDFIN6` |  | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:6494 — wide enough for MENSAJERO B 91 */ /* (green) |
| FIN7 | `TT_VS_OLDFIN7` |  | `versus_survival.inc`: 5 | twotowers/src/versus_survival.inc:1741 — the status panel's bottom when it takes two lines, else 0 |
| FIN8 | `TT_VS_OLDFIN8` |  | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:3647 — on screen, and off the bottom corners' gauges |
| FIN9 | `TT_VS_OLDFIN9` |  | `options.c`: 7, `versus_conquest.inc`: 2 | twotowers/src/options.c:1076 — simple Conquest's menu: only the side (no hero grid) -- P1 that side's soldier, ascending to its hero. TT_VS_OLDFIN9: the grid |
| FIN10A | `TT_VS_OLDFIN10A` |  | `versus_arena.inc`: 1 | twotowers/src/versus_arena.inc:65 — Amon Hen's Conquest: the whole river walk, not the duel ring (its fence pulled P1 back), as the old .bat's empty folder; TT_VS_OLDFIN10A=1 |
| FIN10B | `TT_VS_OLDFIN10B` |  | `versus_conquest_b48_nav.inc`: 1 | twotowers/src/versus_conquest_b48_nav.inc:1235 — two more rings, 24-60 u and then the whole walk: an army whose base and front had no hidden node close by |
| FIN10C | `TT_VS_OLDFIN10C` |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:2862 — each base on the battlefield's walk: the Courtyard's Rohan base sat cut off on the keep, so P1 and the allies came back where nobody can play; TT_VS_OLDFIN10C=1 |
| FIN10D | `TT_VS_OLDFIN10D` |  | `versus_conquest_b48_nav.inc`: 2 | twotowers/src/versus_conquest_b48_nav.inc:697 — P1 of Isengard: every map had (almost) no Rohan left to fight him (Breached Wall 0, Amon Hen 2, the |
| FIN10E | `TT_VS_OLDFIN10E` |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:4998 — one hunter at a quiet heat left the rest of the army on its points, "the orcs stand dumb and never come for |
| FIN10F | `TT_VS_OLDFIN10F` |  | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:4656 — a villain player 1 kept the heroes' role 1, and |
| FIN10G | `TT_VS_OLDFIN10G` |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:5015 — Amon Hen is wide: nobody of theirs within reach and he walked alone the |
| FIN10H | `TT_VS_OLDFIN10H` |  | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:1416 — point a far hunter walks to */ static int cqd_h_deep[6]; /* (FIN10J) back on the route from a wall: on it to 10 u |
| FIN10I | `TT_VS_OLDFIN10I` |  | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:4708 — a straight step to 2 u short of player 1 |
| FIN10J | `TT_VS_OLDFIN10J` |  | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:1416 — back on the route from a wall: on it to 10 u |
| FIN10K | `TT_VS_OLDFIN10K` |  | `versus_conquest.inc`: 5 | twotowers/src/versus_conquest.inc:4736 — no target at all is no fight: Breached Wall, one stood 70 s at 23.9 u with the target 0, left as busy |
| FIN10L | `TT_VS_OLDFIN10L` |  | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:4988 — cq7h_route leaves p as it is one node short of the point |
| FIN10P |  |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:4701 — the graph node under an actor, -1 none |
| FIN11R | `TT_VS_OLDFIN11R` |  | `versus_conquest.inc`: 5 | twotowers/src/versus_conquest.inc:2719 — bumped at each new round: the per-soldier tables start empty |
| FIN11S | `TT_VS_OLDFIN11S` |  | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:2253 — a new round with P1 still the hero: the soldier again |
| FIN11T |  |  | `heroes.c`: 7, `heroes_motion_quality.h`: 1 | twotowers/src/heroes.c:247 — 154 -&gt; 155: the soldiers' attacks were 0 ms */ /* bump when the level rebuild changes (1.9.9: Saruman, the troll's throw; the roster without the archer and the Rohan captain) |
| GLOS69 |  | yes | `setup_launcher.cpp`: 1, `nv2a_ultra.inc`: 1, `gfx_menu.c`: 1 | twotowers/src/setup_launcher.cpp:600 — ") + |
| IA1 | `TT_VS_OLDIA1` |  | `versus_conquest.inc`: 2, `versus_survival.inc`: 2, `versus_conquest_b48_nav.inc`: 1, `versus_ia_nativa.inc`: 1 | twotowers/src/versus_conquest_b48_nav.inc:73 — up to 6 s while it walks (1 u since the order, or younger than 1.5 s) |
| IA2 | `TT_VS_OLDIA2` |  | `versus_conquest.inc`: 4, `versus_survival.inc`: 3 | twotowers/src/versus_survival.inc:2297 — redo the target after the queued OnSpawn |
| IA3 | `TT_VS_OLDIA3` |  | `versus_conquest.inc`: 2, `versus_conquest_b48_nav.inc`: 2 | twotowers/src/versus_conquest.inc:2876 — Amon Hen base 0, Deeping Wall west: a walk back from the flags |
| IA4 | `TT_VS_OLDIA4` |  | `versus_ia_nativa.inc`: 2, `versus_conquest.inc`: 1, `versus_conquest_b48_nav.inc`: 1 | twotowers/src/versus_conquest.inc:4247 — an archer shooting, (IA7) a bomber on its job |
| IA5 | `TT_VS_OLDIA5` |  | `versus_conquest.inc`: 1, `versus_conquest_b48_nav.inc`: 1 | twotowers/src/versus_conquest_b48_nav.inc:245 — The last 20 u of a march to a flag: every soldier aimed at the same cell and the side piled up on it. |
| IA6 | `TT_VS_OLDIA6` |  | `versus_conquest.inc`: 1, `versus_ia_nativa.inc`: 1, `versus_survival.inc`: 1 | twotowers/src/versus_conquest.inc:4328 — (IA7) (IA8) |
| IA7 | `TT_VS_OLDIA7` |  | `versus_conquest.inc`: 2, `versus_conquest_b48_nav.inc`: 2 | twotowers/src/versus_conquest_b48_nav.inc:333 — The 62 Breached Wall bombers (urukHaiBomber*, profile 12) follow WaypointObj37 to the wall whatever the flags |
| IA8 | `TT_VS_OLDIA8` |  | `versus_conquest.inc`: 1, `versus_conquest_b48_nav.inc`: 1, `versus_survival.inc`: 1 | twotowers/src/versus_conquest.inc:4328 —  |
| L0 |  | yes | `heroes.c`: 1 | twotowers/src/heroes.c:8435 — L0 = 60.0f; |
| L2 |  |  | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:10589 — return 1e30f; |
| NV20 |  | yes | `nv2a_pb_scan.c`: 1 | xboxrecomp-0.12.0/src/kernel/nv2a_pb_scan.c:14 — , one dword per command header: |
| P1 |  | yes | `twotowers_manual.c`: 11, `versus_conquest.inc`: 5, `options.c`: 1, `versus.c`: 1, `versus_ia_nativa.inc`: 1, `versus_survival.inc`: 1 | twotowers/src/options.c:1621 — \n", s_vs_heroes[s_vs_hero[0]][1], s_vs_heroes[s_vs_hero[1]][1]); |
| P2 |  | yes | `twotowers_manual.c`: 8, `options.c`: 4 | twotowers/src/options.c:480 — or P1 + P2; the first wave. TT_VS_OLD20=1: as in B19 |
| P3 |  | yes | `options.c`: 1 | twotowers/src/options.c:1842 — " : s_ctl_player == 4 ? " (P4)" : " (P2)") : "", any ? pr : "-"); |
| P4 |  | yes | `options.c`: 1 | twotowers/src/options.c:1842 — " : " (P2)") : "", any ? pr : "-"); |
| PD0 |  |  | `split_probe.inc`: 1, `twotowers_manual.c`: 1 | twotowers/src/split_probe.inc:466 — The game records each frame into a D3D pushbuffer and keeps two, made back to back by |
| PD1 |  |  | `split_probe.inc`: 3 | twotowers/src/split_probe.inc:134 — ; 1 (default) each one's own, turning to keep him in front |
| PD2 |  |  | `nv2a_d3d11.inc`: 4 | xboxrecomp-0.12.0/src/kernel/nv2a_d3d11.inc:2731 — moved and shrunk into its player's view; widened frames: its shape kept about its own centre |
| PD3 |  |  | `twotowers_manual.c`: 4, `split_probe.inc`: 2 | twotowers/src/split_probe.inc:399 — the headings a step on, from the shared camera's |
| PD4 |  |  | `split_probe.inc`: 1, `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:1120 — the view's near plane out to just short of its player: the trees and leaves between are cut |
| REV1 | `TT_VS_OLDREV1` |  | `versus_conquest.inc`: 2, `versus_survival.inc`: 2 | twotowers/src/versus_conquest.inc:1715 — the blow as it comes to the CQ11 bonuses |
| REV1B |  |  | `versus_survival.inc`: 2 | twotowers/src/versus_survival.inc:871 — the health before this blow, for F11K |
| REV2 |  |  | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:712 — always odd: the `now \| 1u` stamps all over never run ahead of the clock (they did at 160 fps and every timer fired at once) |
| REV2B | `TT_VS_OLDREV2B` |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:5243 — the ways out, in turn |
| REV3A | `TT_VS_OLDREV3A` |  | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:5362 — no bow: no aiming stance (the M / T pose, turning on the spot) |
| REV3C | `TT_VS_OLDREV3C` |  | `versus_conquest.inc`: 3, `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:10578 — only on Amon Hen -- elsewhere its planes flipped the stick and hung the eye |
| REV3D | `TT_VS_OLDREV3D` |  | `versus_conquest.inc`: 7 | twotowers/src/versus_conquest.inc:1403 — the last cq7h_spawn site was near player 1 |
| REV3P | `TT_VS_OLDREV3P` |  | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:8905 — the game's own pickups -- the orcs' drops and the level's: their touch never comes here |
| REV3S | `TT_VS_OLDREV3S` |  | `versus_survival.inc`: 12 | twotowers/src/versus_survival.inc:3386 — spots where an orc was trapped: banned for the level |
| REV4A | `TT_VS_OLDREV4A` |  | `twotowers_manual.c`: 2, `versus_conquest.inc`: 1 | twotowers/src/twotowers_manual.c:12928 — (2026-10-18) just under the swords: kept out of the widescreen grouping by the renderer's exclusion box (xbox_hud_excl, set below), so it no longer has to stay 10 units clear of everything (it sat at 178) */ /* centred, under eve… |
| REV4F | `TT_VS_OLDREV4F` |  | `twotowers_manual.c`: 1, `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:5251 — player 1 frozen: the stick held, no press, no blow taken, the same state, not moving -- logged, and the ways out raised |
| REV4G | `TT_VS_OLDREV4G` |  | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:5262 — let go a moment: flicked through the middle |
| REV4H | `TT_VS_OLDREV4H` |  | `versus_conquest.inc`: 3, `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:12958 — the whole box: a label crossing the exclusion box is pulled apart by the widescreen grouping |
| REV4I | `TT_VS_OLDREV4I` |  | `twotowers_manual.c`: 2 | twotowers/src/twotowers_manual.c:12223 — the font has no '%' (an "UP" picture in its place): left out |
| REV4J | `TT_VS_OLDREV4J` |  | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:12950 — a long notice: its end was lost past ~38 letters |
| REV4K | `TT_VS_OLDREV4K` |  | `versus_ui10.inc`: 1 | twotowers/src/versus_ui10.inc:98 — too long for the big letters: the rest in the small line |
| REV4L | `TT_VS_OLDREV4L` |  | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:3668 — the score box's width: room for both names |
| REV4M | `TT_VS_OLDREV4M` |  | `twotowers_manual.c`: 1, `versus_survival.inc`: 1 | twotowers/src/twotowers_manual.c:12229 — TT_HUDFITLOG=1: a text that runs past its box, once |
| REV4N | `TT_VS_OLDREV4N` |  | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:7401 — not "+0": the tickets were full |
| REV4O | `TT_VS_OLDREV4O` |  | `versus_survival.inc`: 2 | twotowers/src/versus_survival.inc:5994 — its number did not fit 160 |
| RING4 |  | yes | `nv2a_d3d11.inc`: 1 | xboxrecomp-0.12.0/src/kernel/nv2a_d3d11.inc:2236 — instead of the |
| S2 |  | yes | `heroes.c`: 24, `twotowers_manual.c`: 1 | twotowers/src/heroes.c:2093 — , du; float top[2], lo[2]; int e, nb2, b2; |
| S32K |  | yes | `nv2a_pb_exec.c`: 1 | xboxrecomp-0.12.0/src/kernel/nv2a_pb_exec.c:521 —  |
| SV12A |  |  | `versus_survival.inc`: 2 | twotowers/src/versus_survival.inc:1352 — the lean Survival: the F9-F11 specials off through their own switches; TT_VS_OLDSV12=1 all on as before |
| SV12B | `TT_VS_OLDSV12B` |  | `versus_survival.inc`: 11 | twotowers/src/versus_survival.inc:764 — the boss waves: every third wave played (TT_VS_OLDSV12B=1: every fifth wave) |
| SV12C | `TT_VS_OLDSV12C` |  | `versus_survival.inc`: 1 | twotowers/src/versus_survival.inc:1980 — the reward said, once in 10 s |
| SV13A | `TT_VS_OLDSV13A` |  | `versus_survival.inc`: 4 | twotowers/src/versus_survival.inc:2347 — the boon said once, plainly, after the wave's title; its short name stays on the wave's line |
| SV13B | `TT_VS_OLDSV13B` |  | `versus_survival.inc`: 1 | twotowers/src/versus_survival.inc:2516 — a boss wave says so, not "CAPITANES" |
| SV13C | `TT_VS_OLDSV13C` |  | `versus_survival.inc`: 1 | twotowers/src/versus_survival.inc:1932 — sv42 already says "JEFE: &lt;name&gt;": one notice, not two |
| SV13D | `TT_VS_OLDSV13D` |  | `versus_sv_bloque3.inc`: 2 | twotowers/src/versus_sv_bloque3.inc:122 — the boss marked over his head while in view (up to 80 u): "JEFE 80%", gold; red blinking once enraged. |
| SV13E | `TT_VS_OLDSV13E` |  | `versus_survival.inc`: 2 | twotowers/src/versus_survival.inc:650 — "record in sight": a notice that changes nothing, off */ && sv41_score &lt; old10u && (unsigned long long)sv41_score * 10u &gt;= (unsigned long long)old10u * 9u) { |
| SV13F | `TT_VS_OLDSV13F` |  | `versus_survival.inc`: 4 | twotowers/src/versus_survival.inc:1757 — sv_heal halves: 60 = the 30 % the log and report promise |
| SV13G | `TT_VS_OLDSV13G` |  | `versus_survival.inc`: 5 | twotowers/src/versus_survival.inc:1873 — the boss parked/lost mid-fight: the next one keeps the health left, not a full new bar. |
| SV13I | `TT_VS_OLDSV13I` |  | `versus_survival.inc`: 1 | twotowers/src/versus_survival.inc:4920 — a full heal and 300 points, not "health +300" |
| U203 |  |  | `heroes.c`: 6, `options.c`: 1, `split_probe.inc`: 1, `twotowers_manual.c`: 1 | twotowers/src/heroes.c:3627 — 16-bit swizzled (Saruman's: the NV format 2 A1R5G5B5, 3 X1R5G5B5, 4 A4R4G4B4, 5 R5G6B5) |
| U203H | `TT_VS_OLDU203H` |  | `versus_conquest.inc`: 6, `versus_survival.inc`: 1 | twotowers/src/versus_conquest.inc:3790 — where they went, for the other edge labels |
| U203M | `TT_VS_OLDU203M` |  | `options.c`: 1 | twotowers/src/options.c:624 — the new maps: Conquest on Amon Hen, Survival on Westfold |
| U203N | `TT_VS_OLDU203N` |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:6336 — no catapults off Helm's Deep (Amon Hen): a volley |
| U203W | `TT_VS_OLDU203W` |  | `versus_survival.inc`: 1 | twotowers/src/versus_survival.inc:1199 — an orc dropping through the floor (Westfold) goes back to a hidden spot at once |
| UI9A | `TT_VS_OLDUI9A` |  | `twotowers_manual.c`: 3 | twotowers/src/twotowers_manual.c:8162 — posted |
| UI11C | `TT_VS_OLDUI11C` |  | `twotowers_manual.c`: 2 | twotowers/src/twotowers_manual.c:8259 — the line grows: the one up hurries |
| UINT8 |  | yes | `nv2a_d3d11.inc`: 14, `d3d8_states.c`: 3, `d3d8_device.c`: 1 | xboxrecomp-0.12.0/src/kernel/nv2a_d3d11.inc:946 — (((m & 0x00010000u) ? 1 : 0) \| ((m & 0x00000100u) ? 2 : 0) |
| W2 |  | yes | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:11574 — { for (k = 0; k &lt; W2 * H2; k++) prev[k] = -2; |
| Y0 |  | yes | `heroes.c`: 1 | twotowers/src/heroes.c:4097 — 512 + X0 + x]; |
| Y1 |  | yes | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:18900 — Y1 = 0x195; |
