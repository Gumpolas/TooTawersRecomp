# Change tags (generated)

Every change carries a tag in a comment, e.g. `(C35D)`. To read all of one change: search the source for its tag.
*Off switch*: `TT_VS_OLD<TAG>=1` exists in the code for that tag (it brings back the behaviour from before it). Many more switches are listed in SWITCHES.md.
*In 2.0.5*: the tag is already in the port's 2.0.5 (earlier contributions that were merged), so it is not new in this PR.
Families: B = Versus blocks, C = 2.0.x adaptation / Conquest fixes, CQ = Conquest, SV = Survival, F = feel/fun rounds, IA = native AI, PD = split screen, U = 2.0.5 update, FIN/REV = review rounds. A few hits can be false (a key name such as F10 in brackets).

| Tag | Off switch | In 2.0.5 | Where (file: hits) | First comment |
|---|---|---|---|---|
| A2 |  | yes | `twotowers_manual.c`: 10, `versus_jefes.inc`: 1 | twotowers/src/twotowers_manual.c:19503 — ; memcpy(S2, cs, COOP_SW_NS * 4); /* (his starts as player 1's) |
| A8 |  | yes | `menus.c`: 1 | twotowers/src/menus.c:1597 — , its data object at the |
| A9AR | `TT_VS_OLDA9AR` |  | `versus_ia_nativa.inc`: 4, `versus_conquest.inc`: 3, `versus_conquest_b48_nav.inc`: 3 | twotowers/src/versus_conquest.inc:1737 — one clock per actor, generation (+0x18, the same "name" guard used elsewhere against a recycled actor slot) and |
| A9CB | `TT_VS_OLDA9CB` |  | `versus_g8.inc`: 19 | twotowers/src/versus_g8.inc:55 — last combo input and last hit seen per player, for the [A9CB] log only |
| A9DR | `TT_VS_OLDA9DR` |  | `twotowers_manual.c`: 8, `split_probe.inc`: 2 | twotowers/src/split_probe.inc:243 — split frame fully wrapped up (its last view's deferred objects pass included): back to the shared bucket |
| A9ID | `TT_VS_OLDA9ID` |  | `versus_conquest.inc`: 9, `versus_cqroles.inc`: 1 | twotowers/src/versus_conquest.inc:9929 — the title is bound to this reign's actor instance: the |
| A9OP | `TT_VS_OLDA9OP` |  | `versus_conquest.inc`: 11 | twotowers/src/versus_conquest.inc:1564 — first exchange on Amon Hen, observer only |
| A9RT | `TT_VS_OLDA9RT` |  | `twotowers_manual.c`: 2 | twotowers/src/twotowers_manual.c:16698 — generations of the 0xA0 task entries, and the brain's route link checked before any write ---------------- |
| A9SP | `TT_VS_OLDA9SP` |  | `versus_conquest.inc`: 14 | twotowers/src/versus_conquest.inc:2383 — defined further below, with cq_hole_band and sv26_ground26 in scope |
| A9SV | `TT_VS_OLDA9SV` |  | `versus_survival.inc`: 2 | twotowers/src/versus_survival.inc:5664 — Exclusive substitution table for spawn/admission attempts only. |
| A10AS | `TT_VS_OLDA10AS` |  | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:1364 — the hero swap's retry clock and failures |
| A10CM | `TT_VS_OLDA10CM` |  | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:5816 — Conquest melee stand-off: CQ14N hands a soldier its rival within 6.5 u with a clear line and cq_engage |
| A10DP | `TT_VS_OLDA10DP` |  | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:20655 — 512 entries (256 bodies) by default: the Survival horde goes up to 120 (tt_sv_horde, 8..120) plus the |
| A10G5 | `TT_VS_OLDA10G5` |  | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:6444 — against player 1 of Isengard, not from a shield orc: the shield orc's set-up and brain hold back at 4.5-5 u from |
| A10GR | `TT_VS_OLDA10GR` |  | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:20680 — the 36-row group table: sub_00052090_gen matches (k1 = ebp+0x10, k2 = ebp+0x14) against the rows in use |
| A10NAN | `TT_VS_OLDA10NAN` |  | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:9661 — no ground under the spot asked: set there, he fell off the map and was put back (bots: "ground nan" in 20 of |
| A10NS | `TT_VS_OLDA10NS` |  | `versus_survival.inc`: 2 | twotowers/src/versus_survival.inc:5091 — set: past 20 s with no site, a spot 30 u or more from every hero may be in view |
| A10WD | `TT_VS_OLDA10WD` |  | `versus_survival.inc`: 3 | twotowers/src/versus_survival.inc:11408 — the wave that still never ends. SVTAIL1 brings back only unseen orcs past 40 u, and its last resort is for the |
| B9 |  | yes | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:8419 — Versus: the level script's death (@ObjectDie) of the round's last blow can come after the round's revival, him at |
| B10a |  | yes | `twotowers_manual.c`: 9, `versus_hit_feel.inc`: 2, `options.c`: 1 | twotowers/src/options.c:480 — a hero's title by its key, for the HUD's names; NULL: not in the list |
| B10b |  | yes | `options.c`: 19, `menus.c`: 7, `twotowers_manual.c`: 7, `gfx_menu.c`: 2, `menu_modes.inc`: 1, `versus_end10.inc`: 1 | twotowers/src/menus.c:1848 — a third line on the note when the CPU plays: the bots' level, changed by X (the J key) or a click |
| B11 |  | yes | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:9741 — : the strong take more, |
| B12 |  | yes | `options.c`: 3, `twotowers_manual.c`: 2, `versus_arena.inc`: 1 | twotowers/src/twotowers_manual.c:3108 — Versus' players at most: 5 to 8 the CPU, a probe (TT_VS_N=5..8; TT_VS_NO8P: 4 at most, as before) |
| B13 |  | yes | `options.c`: 7, `twotowers_manual.c`: 5 | twotowers/src/options.c:729 — 4 vs 4: players 1, 3, 5, 7 against 2, 4, 6, 8. Players 1-4 as in 2 vs 2 (a person or the CPU, their |
| B13b |  | yes | `twotowers_manual.c`: 2 | twotowers/src/twotowers_manual.c:21451 — 5 to 8 players, free for all: a start as far as can be from those already set. The level's points ran out after |
| B14 |  | yes | `heroes.c`: 5, `options.c`: 2, `twotowers_manual.c`: 1 | twotowers/src/heroes.c:123 — the Helm's Deep Uruk-hai: his skeleton as the captain's, the same map (b14_map.py) |
| B15 |  | yes | `heroes.c`: 7, `options.c`: 2, `twotowers_manual.c`: 1 | twotowers/src/heroes.c:124 — the Amon Hen Uruk-hai archer: 76 bones onto Aragorn's 51 (b14_map.py) |
| B16 |  | yes | `options.c`: 4, `twotowers_manual.c`: 2 | twotowers/src/options.c:1806 — a name with no picture in its cell: a word a line; one word with a hyphen ("Uruk-hai"), split after it |
| B17 |  | yes | `heroes.c`: 8, `options.c`: 2, `twotowers_manual.c`: 2 | twotowers/src/heroes.c:205 — Versus only: the Plains of Rohan's Rohan warrior (RohanWarrior_George in 16ROHAN1), his sword (weaponObj |
| B18 |  | yes | `heroes.c`: 4, `options.c`: 3, `versus_ui10.inc`: 1 | twotowers/src/heroes.c:5626 — the yard troll (20YARD1's TrollYardObj): his model and texture, 56 bones laid out as the cave troll's, in the |
| B19 |  | yes | `twotowers_manual.c`: 15, `options.c`: 6, `versus_end10.inc`: 1, `versus_survival.inc`: 1 | twotowers/src/options.c:512 — Survival: the arenas with the level's own orcs (tt_vs_enemies_on) |
| B20 |  | yes | `versus_survival.inc`: 14, `options.c`: 6, `twotowers_manual.c`: 6, `versus_arena.inc`: 3 | twotowers/src/options.c:490 — Survival: alone (P2 out of the game) or P1 + P2; the first wave. TT_VS_OLD20=1: as in B19 |
| B21 |  | yes | `versus_survival.inc`: 15, `options.c`: 4, `twotowers_manual.c`: 4 | twotowers/src/options.c:848 — Survival's side by P1's hero: 0 the Free Peoples, 1 Isengard's, 2 Mordor's; TT_VS_SVSIDE; TT_VS_OLD21=1: 0 |
| B22 |  | yes | `options.c`: 9, `menus.c`: 7, `versus_survival.inc`: 7, `versus_arena.inc`: 1 | twotowers/src/menus.c:57 — Survival, its own mode under Versus: Exit moves down to item 7. TT_VS_OLD22=1 (or OLD21/OLD20, OLD19): not there |
| B23 |  | yes | `versus_survival.inc`: 10, `twotowers_manual.c`: 7 | twotowers/src/twotowers_manual.c:11383 — the game's own, measured (TT_VS_SVCAMMEASURE with TT_VS_NOCAM) |
| B24 |  | yes | `versus_survival.inc`: 18, `twotowers_manual.c`: 6 | twotowers/src/twotowers_manual.c:10482 — Survival: the bridge to Lurtz's ruins once they are open (wave 10) */ /* (B24) Survival: no jump to Lurtz's ruins (a playtest: "the bridge sends me to Lurtz") |
| B25 |  | yes | `versus_survival.inc`: 32 | twotowers/src/versus_survival.inc:126 — leave all earlier opt-outs intact, including their historical behaviour. |
| B27 |  | yes | `versus_conquest.inc`: 4, `twotowers_manual.c`: 3, `options.c`: 1 | twotowers/src/twotowers_manual.c:10576 — Conquista, fase 1: motor de batalla (TT_VS_CONQUEST=1) |
| B28 |  | yes | `options.c`: 8, `menus.c`: 5, `versus_survival.inc`: 5, `versus_conquest.inc`: 4, `twotowers_manual.c`: 2 | twotowers/src/menus.c:60 — Conquest, its own mode under Survival. TT_VS_OLD28=1: not there |
| B29 |  | yes | `versus_conquest.inc`: 4, `twotowers_manual.c`: 2 | twotowers/src/twotowers_manual.c:12572 — tickets decide Conquest; native hero resurrection |
| B33 |  | yes | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:134 — All state belongs to one B29 load/activation. |
| B34 |  | yes | `versus_survival.inc`: 1 | twotowers/src/versus_survival.inc:4699 — B31: 04balin1.bfa placements; first row per zone is checkpoint. |
| B35 |  | yes | `versus_survival.inc`: 1 | twotowers/src/versus_survival.inc:5363 — TT_VS_SV26CANDLOG: each candidate site and why it failed (first 4000) |
| B38 |  | yes | `versus_conquest.inc`: 11, `versus_survival.inc`: 1 | twotowers/src/versus_conquest.inc:502 — per map: [0] the Deeping Wall (17TOP1, B29); [1] the culvert (18HOLE1) and [2] the Hornburg |
| B39 |  | yes | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:1204 — Conquest: villains beyond range may still be picked, so |
| B40 |  | yes | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:112 — Map-specific heroes' point bleed; actor lives stay with B29. |
| C1 |  | yes | `options.c`: 3, `twotowers_manual.c`: 2, `rc_fastmath.h`: 1 | twotowers/src/options.c:931 — 2.0.1's Team Deathmatch: our 2 vs 2, Heroes vs Villains, 4 vs 4 |
| C2 |  | yes | `twotowers_manual.c`: 5, `rc_fastmath.h`: 1, `apu_core.c`: 1 | twotowers/src/twotowers_manual.c:3154 — 2.0.1's slot in place, as our absolute player (1 player 2, 2 player 3, 3 player 4) |
| C2e |  | yes | `twotowers_manual.c`: 1, `versus_arena.inc`: 1 | twotowers/src/versus_arena.inc:5 — every player in the match: vs_nslots() is 2 up to four (2.0.1's Versus runs 3-4), but the arena -- ours -- |
| C2g |  | yes | `twotowers_manual.c`: 3 | twotowers/src/twotowers_manual.c:5277 — he kept up: an archer 5 or more off shoots from there, not the sword |
| C2h |  | yes | `twotowers_manual.c`: 2, `versus_ai5.inc`: 1 | twotowers/src/twotowers_manual.c:20972 — the CPU's count: every player in the match -- vs_nslots() is 2 up to four (2.0.1's Versus runs 3-4) |
| C2i |  | yes | `versus_ai5.inc`: 3 | twotowers/src/versus_ai5.inc:235 — int lp = vs4_slot_of(MEM32(cm + 0x98)); *locked = lp &gt;= 0 && lp != ma && vs4_foes(ma, lp) && vs4_alive(lp); } |
| C2j |  | yes | `twotowers_manual.c`: 4 | twotowers/src/twotowers_manual.c:21035 — a fighter's blows, per cent of the game's own (its weights were for a hero against hordes): set from [VSDMG] runs |
| C2j2 |  | yes | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:9771 —  |
| C2k |  | yes | `twotowers_manual.c`: 7, `heroes.c`: 3, `coopslot.h`: 1 | twotowers/src/heroes.c:477 — players 5-8 (slots 3-6): P1's copy, then player 2's, 3's and 4's pairs (with slot 0 in place) |
| C2k2 |  | yes | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:7745 — the players 2.0.1's loops go over: 5-8 too |
| C2k3 |  | yes | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:7725 — th to 8: P5-P8's hits wrote past it */ /* (2.1: th per player, 1 to 4) |
| C2k4 |  | yes | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:19862 — once a tick: coop_nx() calls this thousands of times a frame |
| C3a |  | yes | `main.c`: 3 | twotowers/src/main.c:276 — from 1024: 1704 names in the merged tree, a full cache sent the rest to the CRT's getenv on every call |
| C3b |  | yes | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:21659 — sub_0005C160 adds the object [esp+4] to a list of the object in ecx: 64 slots at +0x7C, count at +0x17C, |
| C3c |  | yes | `main.c`: 1, `options.c`: 1, `versus.c`: 1 | twotowers/src/options.c:24 — the TT_... switches through tt_getenv's cache (tt_env.h); TT_ENV_OLDC3C=1: the CRT's getenv every time |
| C5h |  | yes | `main.c`: 5 | twotowers/src/main.c:287 — a hit by the address alone, as before |
| C6E | `TT_VS_OLDC6E` | yes | `versus_survival.inc`: 7 | twotowers/src/versus_survival.inc:6608 — the shop opened with BACK, away from its spots |
| C6S | `TT_VS_OLDC6S` | yes | `versus_conquest.inc`: 10, `options.c`: 4 | twotowers/src/options.c:1167 — the sides by map: the good one and the evil one each level is about. TT_VS_OLDC6S=1: no factions |
| C6V | `TT_VS_OLDC6V` | yes | `versus_conquest.inc`: 4, `heroes.c`: 1, `twotowers_manual.c`: 1, `versus_survival.inc`: 1, `versus_voices_c6.inc`: 1 | twotowers/src/heroes.c:4957 — a voice line of a streamed bank by name (the caller keeps it: malloc'd PCM, mono), and a path beside the exe |
| C7A |  | yes | `heroes.c`: 2 | twotowers/src/heroes.c:889 — ...and the hero's swings and combos fitted to him (s, f): with his one 69 in every step of every combo he |
| C7C0 |  | yes | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:2511 — Read-only census; elapsed time starts at cq29_reset. |
| C7C1 |  | yes | `twotowers_manual.c`: 3, `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:2785 — Experimental takeover. All writes require exactly TT_VS_C7KPROBE=1. |
| C7C1b |  | yes | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:2926 — After the ten observation samples, bring one existing live enemy |
| C7C2 |  | yes | `versus_conquest.inc`: 5 | twotowers/src/versus_conquest.inc:2794 — TT_VS_C7KXDIST: X distance threshold (default 6.0). TT_VS_C7KNOSWAP=1: same probe, no swap. |
| C7C2b |  | yes | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:2895 — A by default: X makes no attack box |
| C7C3 |  | yes | `versus_conquest.inc`: 6, `twotowers_manual.c`: 2 | twotowers/src/versus_conquest.inc:2564 — Real promotion: TT_VS_CQASCEND=1 (off by default). The soldier (P1, TT_VS_HERO1) and the hero |
| C7C3b |  | yes | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:4259 — stamped later in this frame |
| C7C3c |  | yes | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:12748 — stamped later in this frame: not yet |
| C7F |  | yes | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:4605 — the points' flags in the world: a pole, a cloth in the owner's colour with the letter, the capture's progress |
| C7H |  | yes | `versus_conquest.inc`: 9, `twotowers_manual.c`: 2 | twotowers/src/twotowers_manual.c:6115 — Amon Hen's Lurtz (the boss, and his bow): not a soldier of the army */ /* (C7L1b) 60 health against elves of 160-300 |
| C7H2 |  | yes | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:6408 — Amon Hen: a short ray around the spawn center |
| C7H3 |  | yes | `versus_conquest.inc`: 18, `twotowers_manual.c`: 5, `versus_conquest_b48_nav.inc`: 1 | twotowers/src/twotowers_manual.c:6094 — Amon Hen's second Legolas and Gimli (legolasObj1, gimliObj1) |
| C7H4 |  | yes | `versus_conquest.inc`: 6 | twotowers/src/versus_conquest.inc:1426 — a stalemate broken: the enemy all on his attack point till then |
| C7H4b |  | yes | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:7133 — not yet placed |
| C7I1 |  | yes | `heroes.c`: 1 | twotowers/src/heroes.c:2337 — always a motion: an empty slot played held him in the T-pose, waiting for an end that never came |
| C7I2 |  | yes | `versus_conquest.inc`: 14, `heroes.c`: 5 | twotowers/src/heroes.c:2338 — his composed stance (slot 160), fitted to the hero's skeleton: the guest's raw records stood him in an M |
| C7L1 |  | yes | `twotowers_manual.c`: 2 | twotowers/src/twotowers_manual.c:6074 — Conquest from a clean level: of the campaign's villains, one of each kind in TT_VS_CQARMYDIV (6), at most |
| C7L1b |  | yes | `twotowers_manual.c`: 2 | twotowers/src/twotowers_manual.c:6115 — 60 health against elves of 160-300 |
| C7L2 |  | yes | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:6367 — Conquest's armies in their bases: once a level, every soldier of each side on the wall at its base, spread |
| C7L3 |  | yes | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:3308 — came out there. Now Rohan's just behind A (y -96), Isengard's |
| C7P |  | yes | `twotowers_manual.c`: 1, `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:3250 — the Wall: one end, the middle, the other end |
| C7P2 |  | yes | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:6081 — the allies (elves, type 23): one of two of each kind, at most TT_VS_CQALLIES (the Wall 10 + the 2 fellows) |
| C7S |  | yes | `heroes.c`: 1 | twotowers/src/heroes.c:891 — sword and shield: his own swings (A 69, 41; Y 43, the lunge), his own shield guard 20; only the kick and the throw the hero's |
| C7T |  | yes | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:2840 — bot test: each button in turn |
| C7T2 |  | yes | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:2847 — stick directions, one per phase from 2 |
| C7T3 |  | yes | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:2849 — '/' between phases */ } |
| C7T4 |  | yes | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:2867 — held |
| C7T5 |  | yes | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:2856 — a pair of buttons per phase: a, then b |
| C7T6 |  | yes | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:7241 — player 1 held in a state waiting for INP_EXPIRED: the T-pose |
| C7W |  | yes | `versus_conquest.inc`: 9, `twotowers_manual.c`: 2 | twotowers/src/twotowers_manual.c:5687 — the soldier's blows limited, before anything reads the presses |
| C33A | `TT_VS_OLDC33A` | yes | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:5262 — the node rescue's spot: the next node toward the goal, else the ones past it (never past the goal), each first with the |
| C33B |  | yes | `versus_survival.inc`: 1 | twotowers/src/versus_survival.inc:11316 — real deaths too; "DDX": one press every 0.5 s from 0.9 s; no X in it: X at 2.4 s |
| C33C | `TT_VS_OLDC33C` | yes | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:5059 — the rescue's ground: sv26_ground26's chain, but the pathmap test takes the cell's pathmap over its whole height |
| C33D |  | yes | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:5280 — nearest first |
| C33E | `TT_VS_OLDC33E` | yes | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:3002 — Amon Hen CQX: P1's Rohan base respawn by the campaign start, where its camera frames him |
| C33E2 |  | yes | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:3616 —  |
| C33E3 |  | yes | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:3000 — cq7h_spawn is placing P1 |
| C33E4 |  | yes | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:3017 — the enemies, not the players |
| C34A | `TT_VS_OLDC34A` | yes | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:3902 — also with the spawn menu |
| C34F | `TT_VS_OLDC34F` | yes | `versus_survival.inc`: 2 | twotowers/src/versus_survival.inc:4516 — too far to swing: walk in. (SVSWING) past 3.4 u, was 5: the blow reaches ~3.6 |
| C34H |  | yes | `versus_survival.inc`: 10, `twotowers_manual.c`: 2 | twotowers/src/twotowers_manual.c:6458 — Survival's horde: how many orcs in all (the level's 8 and their copies) -- TT_VS_SVHORDE (64, 8..120; 0: as before) |
| C34R | `TT_VS_OLDC34R` | yes | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:2172 — the respawn's last ground test: sv26_ground26 (Survival's zones, pathmap heights) turned down every Amon Hen base |
| C34T |  | yes | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:7513 — test: fell an enemy every N s |
| C34W |  | yes | `heroes.c`: 1, `twotowers_manual.c`: 1 | twotowers/src/heroes.c:5469 — the rohanwarrior hero's sword: model, texture |
| C35D | `TT_VS_OLDC35D` | yes | `versus_conquest.inc`: 8 | twotowers/src/versus_conquest.inc:1721 — was x0.35; (CQTHREAT) 55/75/95 % by the menu difficulty, was 60 |
| C35FF |  | yes | `twotowers_manual.c`: 1, `versus_conquest.inc`: 1 | twotowers/src/twotowers_manual.c:17074 — Conquest: player 1's blow or shot on his own side is not taken |
| C35G |  |  | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:16889 — kept here so it outlives a regeneration: a bad brain pointer ends the order. |
| C36L | `TT_VS_OLDC36L` | yes | `lang.c`: 5, `mode_i18n.h`: 1 | twotowers/src/lang.c:422 — the German/Italian/French text for an English mode text, or NULL (TT_VS_OLDC36L=1: off) |
| C7610 |  | yes | `heroes_troll_log.h`: 2, `heroes.c`: 1 | twotowers/src/heroes_troll_log.h:188 — con el troll en juego |
| CQ2 | `TT_VS_OLDCQ2` |  | `versus_conquest.inc`: 1, `versus_cq2.inc`: 1 | twotowers/src/versus_conquest.inc:2120 — Conquest rework: spawns away from the players, the watch on appearances, the census |
| CQ2A | `TT_VS_OLDCQ2A` |  | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:7856 — the jump landed a foe 15-27 u from a player, unseen (node 12 -&gt; 11, 66 u, at 411,-118: |
| CQ2B | `TT_VS_OLDCQ2B` |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:7559 — a fall |
| CQ2C |  |  | `versus_conquest.inc`: 1, `versus_cq2.inc`: 1 | twotowers/src/versus_cq2.inc:229 — the census |
| CQ2D | `TT_VS_OLDCQ2D` |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:9642 — the Breached Wall's two points sit each by its side's |
| CQ2E | `TT_VS_OLDCQ2E` |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:7163 — a foe that fell put back on the nearest node out of the players' reach and sight: as Isengard the |
| CQ2F | `TT_VS_OLDCQ2F` |  | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:5611 — foes too close to hit: L7_L_cq_r4 had 12 soldiers in 6 pairs 0.2-1.9 u apart at 385-428 -112..-123 from minute |
| CQ2G | `TT_VS_OLDCQ2G` |  | `versus_conquest.inc`: 1, `versus_cq2.inc`: 1 | twotowers/src/versus_cq2.inc:47 — a rescue's teleport of a foe: 0 when it would land in front of a player |
| CQ2H | `TT_VS_OLDCQ2H` |  | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:6997 — Amon Hen: 3-6 of 10 hunted player 1 all match, from 90 u (and the |
| CQ2I | `TT_VS_OLDCQ2I` |  | `versus_conquest.inc`: 5, `versus_cq2.inc`: 2 | twotowers/src/versus_conquest.inc:7709 — his squad's flag (-1 the hunt, -3 none: the old choice) |
| CQ2IN | `TT_VS_OLDCQ2IN` |  | `versus_conquest_b48_nav.inc`: 1 | twotowers/src/versus_conquest_b48_nav.inc:712 —  |
| CQ2IR | `TT_VS_OLDCQ2IR` |  | `versus_conquest.inc`: 1, `versus_cq2.inc`: 1 | twotowers/src/versus_conquest.inc:2132 — by the flag of ours nearest the front, no foe within 40 u |
| CQ2IS | `TT_VS_OLDCQ2IS` |  | `versus_cq2.inc`: 2 | twotowers/src/versus_cq2.inc:312 — a small squad's flag stays its flag for its 20 s: with 5-7 villains alive the second flag's quota went |
| CQ2J | `TT_VS_OLDCQ2J` |  | `versus_cq2.inc`: 2 | twotowers/src/versus_cq2.inc:9 — on every simple Conquest: Amon Hen as Isengard and the other maps too |
| CQ2K | `TT_VS_OLDCQ2K` |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:11989 — Amon Hen's points are ~170 u apart: the one midpoint 20-120 u from P1 failed |
| CQ2L | `TT_VS_OLDCQ2L` |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:9907 — L8_cq_rohan4_jf3x.png: |
| CQ2M | `TT_VS_OLDCQ2M` |  | `versus_conquest.inc`: 1, `versus_cq2.inc`: 1 | twotowers/src/versus_cq2.inc:188 — a rematch starts on the battlefield as the last match left it (no level load: L8_L_cq_r10f, matches 3-6 opened |
| CQ2N | `TT_VS_OLDCQ2N` |  | `versus_conquest_b48_nav.inc`: 1 | twotowers/src/versus_conquest_b48_nav.inc:707 — 15 u was "in your face": L8_L_cq_r10 had 48 of 147 reinforcements 15-30 u from a player (postspawn ring 0 at |
| CQ2O | `TT_VS_OLDCQ2O` |  | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:11701 — a failed objective: the next one another point if there is one. L8_L_cq_r4 had 7 of its 8 objectives "failed C" |
| CQ2P | `TT_VS_OLDCQ2P` |  | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:9976 — the hidden P2 parked at +500 u -100 by cq_swap_roles |
| CQ2Q | `TT_VS_OLDCQ2Q` |  | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:7766 — the foes on the point he |
| CQ2R | `TT_VS_OLDCQ2R` |  | `versus_conquest.inc`: 6, `versus_cq2.inc`: 1 | twotowers/src/versus_conquest.inc:2153 — the base camped: by another point of the side's, else the base's spot farthest from the players |
| CQ2S | `TT_VS_OLDCQ2S` |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:7750 — the whole army on the one next flag: |
| CQ2SP |  |  | `versus_conquest.inc`: 1, `versus_cq2.inc`: 1 | twotowers/src/versus_cq2.inc:61 — the watch on the foes' appearances |
| CQ2U | `TT_VS_OLDCQ2U` |  | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:5606 — the stacked soldiers: L8_L_cq_r4 (Amon Hen, jf3x) had 2445 of its 4657 "[CQXD] fights" samples at 0.0-0.5 u, and |
| CQ2V | `TT_VS_OLDCQ2V` |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:7849 — a jump in sight by player 1: |
| CQ2W | `TT_VS_OLDCQ2W` |  | `versus_cq2.inc`: 2 | twotowers/src/versus_cq2.inc:9 — the watch and its put-back (CQ2J) on every simple Conquest: Amon Hen as Isengard and the other maps too |
| CQ2X | `TT_VS_OLDCQ2X` |  | `versus_cq2.inc`: 1 | twotowers/src/versus_cq2.inc:144 — the Breached Wall's bots (L8_L_cq_r10): archers and bombers stuck in a |
| CQ2Y | `TT_VS_OLDCQ2Y` |  | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:13378 — Conquest: under the |
| CQ2Z | `TT_VS_OLDCQ2Z` |  | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:7833 — a known trap: the same spot (8 u) put on toward the same node twice this match already. The logs: |
| CQ3 | `TT_VS_OLDCQ3` |  | `options.c`: 9, `versus_conquest.inc`: 3, `versus_cqboss.inc`: 3, `heroes.c`: 1, `twotowers_manual.c`: 1 | twotowers/src/heroes.c:969 — simple Conquest's pikeman: lunges first (Rohan's soldier his 43, the Uruk scout his 91) -- no pike model in the |
| CQ3A | `TT_VS_OLDCQ3A` |  | `heroes.c`: 1 | twotowers/src/heroes.c:977 — Isengard's swordsman had one light swing (41) and |
| CQ3F | `TT_VS_OLDCQ3F` |  | `versus_cqboss.inc`: 8 | twotowers/src/versus_cqboss.inc:27 — the class you can feel: a playtest (jefes7) "no he visto una diferencia entre uno y otro" -- the CQ3T |
| CQ3T | `TT_VS_OLDCQ3T` |  | `versus_cqboss.inc`: 9, `options.c`: 2 | twotowers/src/options.c:1722 — , &lt; &gt; or a click to choose, A / START / a second click to start, B back. |
| CQ9A | `TT_VS_OLDCQ9A` | yes | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:8216 — domination, kill streaks, captures and defences paying tickets, a warning with no points held |
| CQ9B | `TT_VS_OLDCQ9B` | yes | `versus_conquest.inc`: 5 | twotowers/src/versus_conquest.inc:9779 — multi-kills, the enemy captain, the last minute |
| CQ9C | `TT_VS_OLDCQ9C` | yes | `versus_conquest.inc`: 9, `twotowers_manual.c`: 1 | twotowers/src/versus_conquest.inc:10917 — the spawn shield, the last stand, the end's stats |
| CQ9D | `TT_VS_OLDCQ9D` | yes | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:4737 — the objective's countdown |
| CQ9E | `TT_VS_OLDCQ9E` | yes | `versus_conquest.inc`: 4, `twotowers_manual.c`: 1 | twotowers/src/versus_conquest.inc:9730 — healing at your points, the nemesis |
| CQ9F | `TT_VS_OLDCQ9F` | yes | `versus_conquest.inc`: 7 | twotowers/src/versus_conquest.inc:11673 — the counter-attack: a lost point to take back |
| CQ9G | `TT_VS_OLDCQ9G` | yes | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:9729 — the arrow storm |
| CQ9H | `TT_VS_OLDCQ9H` | yes | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:12211 — the objective's mark in the world |
| CQ9I | `TT_VS_OLDCQ9I` | yes | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:4088 — a fortified point's capture at half speed |
| CQ9J | `TT_VS_OLDCQ9J` | yes | `versus_conquest.inc`: 6 | twotowers/src/versus_conquest.inc:1550 — the key point: one more for its owner in the bleed |
| CQ9K | `TT_VS_OLDCQ9K` | yes | `versus_conquest.inc`: 5 | twotowers/src/versus_conquest.inc:9777 — player 1's foes as cq_soldier's side (0 = villain soldiers, 1 = allies) |
| CQ9L | `TT_VS_OLDCQ9L` | yes | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:1552 — the supply crate |
| CQ9L2 |  | yes | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:10978 — the crates taken (defined with CQ9L) |
| CQ9M | `TT_VS_OLDCQ9M` | yes | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:9586 — the blitz: player 1's captures in a chain |
| CQ9N | `TT_VS_OLDCQ9N` | yes | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:10881 — the war cry: player 1's third kill in a row heals his soldiers near and fires them up |
| CQ9O | `TT_VS_OLDCQ9O` | yes | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:8276 — the dawn: once a match, a side far behind gets its help |
| CQ9O2 |  | yes | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:10985 —  |
| CQ9P | `TT_VS_OLDCQ9P` | yes | `versus_conquest.inc`: 6 | twotowers/src/versus_conquest.inc:1405 — player 1's spawn being placed: -1 the front, -2 the base, else a point |
| CQ9Q | `TT_VS_OLDCQ9Q` | yes | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:4645 — the points out of sight: letter and distance at the screen's edge, the way they lie |
| CQ9R | `TT_VS_OLDCQ9R` | yes | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:11931 — low health: where to heal |
| CQ9S | `TT_VS_OLDCQ9S` | yes | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:1544 — an uncontested capture's step a second, by the men on the point |
| CQ9T | `TT_VS_OLDCQ9T` | yes | `versus_conquest.inc`: 8 | twotowers/src/versus_conquest.inc:9498 — the rally banner (Battlefront's squad spawn): D-pad up plants it where player 1 stands |
| CQ9U | `TT_VS_OLDCQ9U` | yes | `versus_conquest.inc`: 5, `versus_cqroles.inc`: 1 | twotowers/src/versus_conquest.inc:1427 — player 1's attack order: its point, its end |
| CQ9V | `TT_VS_OLDCQ9V` | yes | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:9364 — overtime: time up, player 1's side not winning, he on a point not his -- it goes on while he holds there |
| CQ9W | `TT_VS_OLDCQ9W` | yes | `versus_conquest.inc`: 5 | twotowers/src/versus_conquest.inc:1911 — the forge's edge, (CQ9X) the price on his head, (CQ10A) marked, (CQ10B) the escort, (CQ10D) the pennant's bearer, (CQ10E) the messenger, (CQ9Z) noted |
| CQ9X | `TT_VS_OLDCQ9X` | yes | `versus_conquest.inc`: 6 | twotowers/src/versus_conquest.inc:1911 — the price on his head, (CQ10A) marked, (CQ10B) the escort, (CQ10D) the pennant's bearer, (CQ10E) the messenger, (CQ9Z) noted |
| CQ9Y | `TT_VS_OLDCQ9Y` | yes | `versus_conquest.inc`: 5 | twotowers/src/versus_conquest.inc:9162 — Kill Confirmed: player 1's kills leave a token to pick up; the enemy denies it by stepping on it |
| CQ9Z | `TT_VS_OLDCQ9Z` | yes | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:1446 — the last blow on player 1: its maker, where, when |
| CQ10A | `TT_VS_OLDCQ10A` | yes | `versus_conquest.inc`: 6 | twotowers/src/versus_conquest.inc:1911 — marked, (CQ10B) the escort, (CQ10D) the pennant's bearer, (CQ10E) the messenger, (CQ9Z) noted |
| CQ10B | `TT_VS_OLDCQ10B` | yes | `versus_conquest.inc`: 5 | twotowers/src/versus_conquest.inc:1911 — the escort, (CQ10D) the pennant's bearer, (CQ10E) the messenger, (CQ9Z) noted |
| CQ10D | `TT_VS_OLDCQ10D` | yes | `versus_conquest.inc`: 5 | twotowers/src/versus_conquest.inc:1911 — the pennant's bearer, (CQ10E) the messenger, (CQ9Z) noted |
| CQ10E | `TT_VS_OLDCQ10E` | yes | `versus_conquest.inc`: 5 | twotowers/src/versus_conquest.inc:8778 — the messenger: an allied soldier runs for a point not his -- see him there |
| CQ10F | `TT_VS_OLDCQ10F` | yes | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:8655 — the catapults: three stones at a time, told 3 s ahead -- the foe's at player 1, ours at the foes' knot |
| CQ10G | `TT_VS_OLDCQ10G` | yes | `versus_conquest.inc`: 10 | twotowers/src/versus_conquest.inc:8459 — the event director: one big event at a time, 25 s between starts |
| CQ10H | `TT_VS_OLDCQ10H` | yes | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:8705 — ours spare our own |
| CQ10I | `TT_VS_OLDCQ10I` | yes | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:11775 — to the fight: 12 s with no foe within 25 u -- a mark on the nearest fight |
| CQ10J | `TT_VS_OLDCQ10J` | yes | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:11796 — hurt under 6 s ago (a captain, a hero), or taking a point |
| CQ10L | `TT_VS_OLDCQ10L` | yes | `versus_conquest.inc`: 5 | twotowers/src/versus_conquest.inc:1911 — the horn sounded; (CQ10N) the wounded ally */ /* (CQ9W) the forge's edge, (CQ9X) the price on his head, (CQ10A) marked, (CQ10B) the escort, (CQ10D) the pennant's bearer, (CQ10E) the messenger, (CQ9Z) noted |
| CQ10M | `TT_VS_OLDCQ10M` | yes | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:1473 — player 1's |
| CQ10N | `TT_VS_OLDCQ10N` | yes | `versus_conquest.inc`: 6 | twotowers/src/versus_conquest.inc:1911 — the wounded ally */ /* (CQ9W) the forge's edge, (CQ9X) the price on his head, (CQ10A) marked, (CQ10B) the escort, (CQ10D) the pennant's bearer, (CQ10E) the messenger, (CQ9Z) noted |
| CQ10O | `TT_VS_OLDCQ10O` | yes | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:10389 — the enemy healer (F10O's shaman): every 2 s he heals the foes round him -- a target to reach first |
| CQ10P | `TT_VS_OLDCQ10P` | yes | `versus_conquest.inc`: 5 | twotowers/src/versus_conquest.inc:10488 — the enemy veteran: the foe who slays 3 of ours is marked, tougher, and worth tickets |
| CQ10P1 | `TT_VS_OLDCQ10P1` |  | `versus_cqempty.inc`: 1 | twotowers/src/versus_cqempty.inc:44 — the Breached Wall's |
| CQ10P2 | `TT_VS_OLDCQ10P2` |  | `versus_conquest.inc`: 7 | twotowers/src/versus_conquest.inc:6818 — Breached Wall, bots L_cq_r10: "[CQ14AA] hunter keeps walking the route at 14.7 u" hundreds of times; CQ14AA keeps a |
| CQ10P3 | `TT_VS_OLDCQ10P3` |  | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:6876 — Breached Wall, bots L_cq_r10: two Isengard soldiers stood the whole match at (-4.6, 7.0) / (-2, 3), 15 u short of B. |
| CQ10Q | `TT_VS_OLDCQ10Q` | yes | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:9781 — one role per foe: is he already the captain, the horn blower, the healer or the veteran? |
| CQ10R | `TT_VS_OLDCQ10R` | yes | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:10626 — assists (Battlefront's assist points): a foe player 1 hurt who falls to an ally of ours within 8 s counts; |
| CQ10S | `TT_VS_OLDCQ10S` | yes | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:10683 — on the edge: player 1 at 20 % or less who climbs back over half or slays 2 foes within 20 s, alive, |
| CQ10T | `TT_VS_OLDCQ10T` | yes | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:10728 — the lead changes, called: by 3 tickets or more, 25 s apart at least |
| CQ10U | `TT_VS_OLDCQ10U` | yes | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:10752 — the capture's last seconds: one of ours falling (red), one almost ours (green) |
| CQ10V | `TT_VS_OLDCQ10V` | yes | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:8257 — the kill milestones |
| CQ10V10 | `TT_VS_OLDCQ10V10` |  | `versus_conquest.inc`: 8, `twotowers_manual.c`: 1, `versus_cq10v10.inc`: 1 | twotowers/src/versus_conquest.inc:2504 — a wave by pressure: another in this call? |
| CQ10X | `TT_VS_OLDCQ10X` | yes | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:6931 —  |
| CQ10Y | `TT_VS_OLDCQ10Y` | yes | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:11012 — the battle rating: a grade from player 1's work; its letter, and the score in *sc |
| CQ10Z | `TT_VS_OLDCQ10Z` | yes | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:10780 — the half-time report: tickets and points held, once, at half the battle |
| CQ11A | `TT_VS_OLDCQ11A` | yes | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:10800 — the battle's arc: the widest lead and the deepest hole in tickets, for the results |
| CQ11B | `TT_VS_OLDCQ11B` | yes | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:10816 — player 1's lives: time alive in play, the 3 and 6 minute marks, the longest and the average for the results |
| CQ11C | `TT_VS_OLDCQ11C` | yes | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:10858 — the last point: one short of domination, either way -- told 2.5 s late, 40 s between two of a kind |
| CQ11D | `TT_VS_OLDCQ11D` | yes | `versus_conquest.inc`: 5 | twotowers/src/versus_conquest.inc:11013 — records that last: tt_conquest_records.txt beside the exe, one line a map |
| CQ11E | `TT_VS_OLDCQ11E` | yes | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:11119 — first blood: the battle's first death, told once |
| CQ11F | `TT_VS_OLDCQ11F` | yes | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:11137 — the bow (as SV's F11C): a kill 7 u off within 3 s of an arrow loosed is the bow's; 3, 6, 9... in a row pay |
| CQ11G | `TT_VS_OLDCQ11G` | yes | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:1911 — the flank */ /* (CQ10L) the horn sounded; (CQ10N) the wounded ally */ /* (CQ9W) the forge's edge, (CQ9X) the price on his head, (CQ10A) marked, (CQ10B) the escort, (CQ10D) the pennant's bearer, (CQ10E) the messenger, (CQ9Z) noted |
| CQ11H | `TT_VS_OLDCQ11H` | yes | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:1911 — the sweep */ /* (CQ11G) the flank */ /* (CQ10L) the horn sounded; (CQ10N) the wounded ally */ /* (CQ9W) the forge's edge, (CQ9X) the price on his head, (CQ10A) marked, (CQ10B) the escort, (CQ10D) the pennant's bearer, (CQ10E) the… |
| CQ11I | `TT_VS_OLDCQ11I` | yes | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:1911 — adrenaline */ /* (CQ11H) the sweep */ /* (CQ11G) the flank */ /* (CQ10L) the horn sounded; (CQ10N) the wounded ally */ /* (CQ9W) the forge's edge, (CQ9X) the price on his head, (CQ10A) marked, (CQ10B) the escort, (CQ10D) the penn… |
| CQ11J | `TT_VS_OLDCQ11J` | yes | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:1911 — the counter */ /* (CQ11I) adrenaline */ /* (CQ11H) the sweep */ /* (CQ11G) the flank */ /* (CQ10L) the horn sounded; (CQ10N) the wounded ally */ /* (CQ9W) the forge's edge, (CQ9X) the price on his head, (CQ10A) marked, (CQ10B) th… |
| CQ11K | `TT_VS_OLDCQ11K` | yes | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:1911 — the finishing blow */ /* (CQ11J) the counter */ /* (CQ11I) adrenaline */ /* (CQ11H) the sweep */ /* (CQ11G) the flank */ /* (CQ10L) the horn sounded; (CQ10N) the wounded ally */ /* (CQ9W) the forge's edge, (CQ9X) the price on his… |
| CQ11L | `TT_VS_OLDCQ11L` | yes | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:1911 — the clean rhythm */ /* (CQ11K) the finishing blow */ /* (CQ11J) the counter */ /* (CQ11I) adrenaline */ /* (CQ11H) the sweep */ /* (CQ11G) the flank */ /* (CQ10L) the horn sounded; (CQ10N) the wounded ally */ /* (CQ9W) the forge'… |
| CQ11M | `TT_VS_OLDCQ11M` | yes | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:1911 — the bastion */ /* (CQ11L) the clean rhythm */ /* (CQ11K) the finishing blow */ /* (CQ11J) the counter */ /* (CQ11I) adrenaline */ /* (CQ11H) the sweep */ /* (CQ11G) the flank */ /* (CQ10L) the horn sounded; (CQ10N) the wounded al… |
| CQ11N | `TT_VS_OLDCQ11N` | yes | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:1911 — the opening blow */ /* (CQ11M) the bastion */ /* (CQ11L) the clean rhythm */ /* (CQ11K) the finishing blow */ /* (CQ11J) the counter */ /* (CQ11I) adrenaline */ /* (CQ11H) the sweep */ /* (CQ11G) the flank */ /* (CQ10L) the horn… |
| CQ11O | `TT_VS_OLDCQ11O` | yes | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:1911 — the pincer */ /* (CQ11N) the opening blow */ /* (CQ11M) the bastion */ /* (CQ11L) the clean rhythm */ /* (CQ11K) the finishing blow */ /* (CQ11J) the counter */ /* (CQ11I) adrenaline */ /* (CQ11H) the sweep */ /* (CQ11G) the flan… |
| CQ11P | `TT_VS_OLDCQ11P` | yes | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:1911 — in formation */ /* (CQ11O) the pincer */ /* (CQ11N) the opening blow */ /* (CQ11M) the bastion */ /* (CQ11L) the clean rhythm */ /* (CQ11K) the finishing blow */ /* (CQ11J) the counter */ /* (CQ11I) adrenaline */ /* (CQ11H) the s… |
| CQ11Q | `TT_VS_OLDCQ11Q` | yes | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:1911 — no let up */ /* (CQ11P) in formation */ /* (CQ11O) the pincer */ /* (CQ11N) the opening blow */ /* (CQ11M) the bastion */ /* (CQ11L) the clean rhythm */ /* (CQ11K) the finishing blow */ /* (CQ11J) the counter */ /* (CQ11I) adrena… |
| CQ11R | `TT_VS_OLDCQ11R` | yes | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:11466 — the breather (as SV's F11O): player 1 below half health, no blow for 8 s and no enemy soldier within 10 units: |
| CQ11S | `TT_VS_OLDCQ11S` | yes | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:1911 — the charge */ /* (CQ11Q) no let up */ /* (CQ11P) in formation */ /* (CQ11O) the pincer */ /* (CQ11N) the opening blow */ /* (CQ11M) the bastion */ /* (CQ11L) the clean rhythm */ /* (CQ11K) the finishing blow */ /* (CQ11J) the cou… |
| CQ11T | `TT_VS_OLDCQ11T` | yes | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:1911 — grit */ /* (CQ11S) the charge */ /* (CQ11Q) no let up */ /* (CQ11P) in formation */ /* (CQ11O) the pincer */ /* (CQ11N) the opening blow */ /* (CQ11M) the bastion */ /* (CQ11L) the clean rhythm */ /* (CQ11K) the finishing blow */… |
| CQ11U | `TT_VS_OLDCQ11U` | yes | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:1911 — covering fire */ /* (CQ11T) grit */ /* (CQ11S) the charge */ /* (CQ11Q) no let up */ /* (CQ11P) in formation */ /* (CQ11O) the pincer */ /* (CQ11N) the opening blow */ /* (CQ11M) the bastion */ /* (CQ11L) the clean rhythm */ /* (… |
| CQ12A | `TT_VS_OLDCQ12A` | yes | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:2570 — coop_level_n + 1 of the last promotion: FIN11S only on that same level load |
| CQ12E01 | `TT_VS_OLDCQ12E01` | yes | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:3412 — a Rohan P1 off the walk (the Breached Wall's stair): moved as an Isengard one |
| CQ12E02 | `TT_VS_OLDCQ12E02` | yes | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:11373 — Conquest: an eye under the ground or behind the slope; (SVCAMBLK, jf3w) Survival too: the level eye behind the Amon Hen ruins walls |
| CQ12E03 | `TT_VS_OLDCQ12E03` | yes | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:6288 — the opening: all to the front |
| CQ12E04 | `TT_VS_OLDCQ12E04` | yes | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:13360 — Conquest: the chest |
| CQ12E11 | `TT_VS_OLDCQ12E11` | yes | `menus.c`: 1 | twotowers/src/menus.c:1862 — the game's language, lines that fit |
| CQ12E9 | `TT_VS_OLDCQ12E9` | yes | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:3457 —  |
| CQ12L | `TT_VS_OLDCQ12L` | yes | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:7304 — the lean Conquest: the CQ10/CQ11 specials off through their own switches; TT_VS_OLDCQ12L=1 all on as before |
| CQ12P | `TT_VS_OLDCQ12P` | yes | `twotowers_manual.c`: 3, `versus_conquest_b48_nav.inc`: 1 | twotowers/src/twotowers_manual.c:6100 — the campaign troll: not in this balance |
| CQ13H | `TT_VS_OLDCQ13H` | yes | `versus_conquest.inc`: 7, `versus_cqboss.inc`: 1 | twotowers/src/versus_conquest.inc:1508 — the AI hero of each side (cq_soldier's side) |
| CQ13N | `TT_VS_OLDCQ13N` | yes | `versus_conquest.inc`: 9 | twotowers/src/versus_conquest.inc:1538 — fewer Conquest notices: the ones that tell nothing new or change nothing go quiet; the effects stay. |
| CQ13T | `TT_VS_OLDCQ13T` | yes | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:3540 — simple Conquest too: every death costs its side a ticket |
| CQ15 | `TT_VS_OLDCQ15` |  | `options.c`: 1 | twotowers/src/options.c:784 — Amon Hen: 15 vs 15 unless picked (TT_VS_OLDCQ15=1: 10) |
| CQ19H2 | `TT_VS_OLDCQ19H2` |  | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:2613 — the soldier who accepted the hero menu is parked under the base with his body still simulated: with no |
| CQ19K2 | `TT_VS_OLDCQ19K2` |  | `options.c`: 1, `versus_conquest.inc`: 1 | twotowers/src/options.c:815 — a match started by TT_VS_CONQUEST=1 (the .bat way, no menu) has tt_vs_menu_on 0: the class picked on |
| CQ20 | `TT_VS_OLDCQ20` | yes | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:10775 — Conquest: no 3-2-1, 0.5 s to land |
| CQ28 | `TT_VS_OLDCQ28` | yes | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:4540 — who is bleeding tickets, blinking |
| CQ30 | `TT_VS_OLDCQ30` | yes | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:11463 — every map */ && sv_cam_native() && !sv_zonecam(coop_first_char, coop_now(), 0)) { vs_cam_ours = 0; return; } |
| CQ32 | `TT_VS_OLDCQ32` | yes | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:4109 — one of his side's points: only enemies on it |
| CQ46 |  |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:5776 — but the Uruk-hai stood 100-200 s around B, and |
| CQAM3 | `TT_VS_OLDCQAM3` |  | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:1970 — a live chase kept in attack mode: an ally's message 0x1A (0x552D0) writes mode 1 back, and the |
| CQDIR2 | `TT_VS_OLDCQDIR2` |  | `versus_cqmind.inc`: 2, `versus_cqduel.inc`: 1 | twotowers/src/versus_cqduel.inc:387 — one director. CQ2I shares each side's men out over the flags every 2 s (the flags held under attack |
| CQDOM10 | `TT_VS_OLDCQDOM10` |  | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:9678 — no "590 S" on the screen: the count comes in its last 10 s |
| CQHUD3 | `TT_VS_OLDCQHUD3` |  | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:4406 — the score as one framed strip, top right where the box was (the native health bar is top left): |
| CQLEN15 | `TT_VS_OLDCQLEN15` |  | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:3710 — 15 minutes a match, not 10: "partidas en plan de 15 minutos" (the user, 2026-12-21); bots J36 had |
| CQSP2 | `TT_VS_OLDCQSP2` |  | `versus_conquest.inc`: 12, `versus_cq2.inc`: 3 | twotowers/src/versus_conquest.inc:2462 — 50-85 u from the players, unseen, on their pathmap |
| CQSP3 | `TT_VS_OLDCQSP3` |  | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:5402 — which of the nodes that fit. They were taken in turn and one refusal sent the soldier to his far base. Now each |
| CQSP4 | `TT_VS_OLDCQSP4` |  | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:5458 — more places. The 18 route nodes gave the same one 64 times in a match (Q25A). Now up to 26 points of the ring |
| CQW10ALL | `TT_VS_OLDCQW10ALL` |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:5775 — CQXW10's wake on every Conquest map, not only inside Amon Hen's director: on the Breached |
| CQX3 | `TT_VS_OLDCQX3` | yes | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:1601 — Amon Hen CQX: the three middle points (the old B, C, D, now A, B, C), the same walk from both bases. TT_VS_OLDCQX3: five |
| CQX5 | `TT_VS_OLDCQX5` |  | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:1603 — the user: "aprovecharlo todo y que hayan 5 puntos", 15 vs 15. Five flags along the whole walk between |
| CQXD2 | `TT_VS_OLDCQXD2` | yes | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:7827 — stuck twice: the chase walks where the march does not |
| CQXF2 | `TT_VS_OLDCQXF2` | yes | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:7579 — set as a hero is set (SetPosition and every copy) and his fall stopped: |
| CQXPM2 | `TT_VS_OLDCQXPM2` | yes | `twotowers_manual.c`: 2 | twotowers/src/twotowers_manual.c:9871 — keep it only when his cell is walkable on it: inside its box but off its cells (Amon Hen's Rohan base pit, |
| CQXR2 | `TT_VS_OLDCQXR2` | yes | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:2127 — Rohan's base never passed (0 of 20): a low ray, and the base itself at last |
| CQXW4 |  | yes | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:7946 — input 21 leads to idle 0/1 |
| CQXW8 |  | yes | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:7944 — the Conquest brain graph, once per graph |
| CQXW10 | `TT_VS_OLDCQXW10` | yes | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:7951 —  |
| CQXZ2 | `TT_VS_OLDCQXZ2` | yes | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:7877 — 12 s: there every order dies at once (no path from that spot), it never walks out |
| CQXZ3 | `TT_VS_OLDCQXZ3` | yes | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:7913 — stuck by the point itself (its nearest node is the point's): |
| DWORD64 |  | yes | `main.c`: 2, `tt_hwatch.inc`: 2 | twotowers/src/tt_hwatch.inc:28 — hw_at; c.Dr7 = 1u \| (0xDu &lt;&lt; 16); SetThreadContext(hw_th, &c); } |
| E0 |  |  | `twotowers_manual.c`: 2 | twotowers/src/twotowers_manual.c:14893 — what a mode's level loads: every placed record, for the empty-map loader |
| EQP1 | `TT_VS_OLDEQP1` |  | `heroes.c`: 3 | twotowers/src/heroes.c:348 — anim_cq/salida/EQUIPO.md + tools wrec.py (the weaponObj records of 13AMON1/17TOP1/20YARD1/21ORTH1): the props |
| F1W | `TT_VS_OLDF1W` | yes | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:3075 — the share of a ring around p (radius r) the pathmaps leave open |
| F1X | `TT_VS_OLDF1X` | yes | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:3663 — on walkable ground |
| F1Y | `TT_VS_OLDF1Y` | yes | `versus_conquest.inc`: 3, `versus_conquest_b48_nav.inc`: 1 | twotowers/src/versus_conquest.inc:2485 — the site really used, for the [CQ44] log |
| F4C | `TT_VS_OLDF4C` | yes | `versus_survival.inc`: 3 | twotowers/src/versus_survival.inc:3680 — , and a swing from farther lets his patience run on, so a turn lunges him in (SVDIRREACH). |
| F4D | `TT_VS_OLDF4D` | yes | `versus_survival.inc`: 6 | twotowers/src/versus_survival.inc:490 — 2 s x 0.95^(R-1), at least 0.3 s; quick while fewer than 3 are up |
| F4E | `TT_VS_OLDF4E` | yes | `versus_survival.inc`: 7, `versus_conquest.inc`: 1 | twotowers/src/versus_survival.inc:5081 — set: a spot the frustum holds but a wall or the ground hides counts as unseen |
| F4F | `TT_VS_OLDF4F` | yes | `versus_survival.inc`: 3, `versus_g8.inc`: 1 | twotowers/src/versus_survival.inc:4525 — more often: 1.4 s - 90 ms a round, 0.5 s from round 10; 2 + (R-1)/2 attackers, 6 at most |
| F4G | `TT_VS_OLDF4G` | yes | `versus_survival.inc`: 3 | twotowers/src/versus_survival.inc:4625 — the blow's reach and cadence; circling far off: the walk order too |
| F4H | `TT_VS_OLDF4H` | yes | `versus_survival.inc`: 3 | twotowers/src/versus_survival.inc:5377 — what the hero can be reached from: a flood over the open cells of his pathmap |
| F4I | `TT_VS_OLDF4I` | yes | `versus_survival.inc`: 3, `twotowers_manual.c`: 1 | twotowers/src/versus_survival.inc:11774 — the pause between rounds; 0: the old one |
| F4J | `TT_VS_OLDF4J` | yes | `versus_survival.inc`: 6 | twotowers/src/versus_survival.inc:5135 — spawn spots whose orc got stuck, banned for 45 s |
| F4K | `TT_VS_OLDF4K` | yes | `versus_survival.inc`: 1 | twotowers/src/versus_survival.inc:11718 — the round's slow tail |
| F4L | `TT_VS_OLDF4L` | yes | `versus_survival.inc`: 1 | twotowers/src/versus_survival.inc:4632 — any state, not only circling |
| F4M | `TT_VS_OLDF4M` | yes | `versus_survival.inc`: 3 | twotowers/src/versus_survival.inc:9883 — standoff rescue: see tools/b53/fix_F4M.py. TT_VS_OLDF4M=1 turns it off. |
| F5 |  | yes | `main.c`: 1 | twotowers/src/main.c:159 — : mods, language and settings for those who start the game without it -- |
| F8A | `TT_VS_OLDF8A` | yes | `versus_survival.inc`: 1 | twotowers/src/versus_survival.inc:2556 — alone: every kill is P1's |
| F8B | `TT_VS_OLDF8B` | yes | `versus_survival.inc`: 2 | twotowers/src/versus_survival.inc:3534 — low health, blinking |
| F8C | `TT_VS_OLDF8C` | yes | `versus_sv_bloque3.inc`: 2 | twotowers/src/versus_sv_bloque3.inc:171 — the 6 nearest within 18 u, not the first 6 of the ledger |
| F8D | `TT_VS_OLDF8D` | yes | `versus_survival.inc`: 3 | twotowers/src/versus_survival.inc:9825 — the points you have, when short |
| F8E | `TT_VS_OLDF8E` | yes | `versus_survival.inc`: 5, `twotowers_manual.c`: 1, `versus_sv_bloque3.inc`: 1 | twotowers/src/versus_survival.inc:2986 — after "WAVE N: KIND", what the kind does |
| F8F | `TT_VS_OLDF8F` | yes | `versus_survival.inc`: 1 | twotowers/src/versus_survival.inc:9625 — no orc near for 4 s: which way they are |
| F8G | `TT_VS_OLDF8G` | yes | `versus_survival.inc`: 2 | twotowers/src/versus_survival.inc:6678 — the newest zone pays x1.5 |
| F8H | `TT_VS_OLDF8H` | yes | `versus_survival.inc`: 4 | twotowers/src/versus_survival.inc:6686 — add up the gains that come close together |
| F8I | `TT_VS_OLDF8I` | yes | `versus_survival.inc`: 2 | twotowers/src/versus_survival.inc:11780 — the panel in the game's language |
| F8J | `TT_VS_OLDF8J` | yes | `versus_survival.inc`: 4, `versus_sv_bloque3.inc`: 2 | twotowers/src/versus_survival.inc:1987 — an element colour is ABGR; TT_VS_OLDF8J=1: the old (red and blue swapped) value |
| F9A | `TT_VS_OLDF9A` | yes | `versus_survival.inc`: 15, `versus_sv_bloque3.inc`: 1 | twotowers/src/versus_survival.inc:1598 — Black Ops' power-ups: the loot on the ground, taken by stepping on it; new kinds. TT_VS_OLDF9A=1: off |
| F9B | `TT_VS_OLDF9B` | yes | `versus_survival.inc`: 7 | twotowers/src/versus_survival.inc:1617 — combos and the wave's trial |
| F9C | `TT_VS_OLDF9C` | yes | `versus_survival.inc`: 10 | twotowers/src/versus_survival.inc:6970 — the mystery box: the shop's last row |
| F9D | `TT_VS_OLDF9D` | yes | `versus_survival.inc`: 11 | twotowers/src/versus_survival.inc:1624 — the blade's level (player 1), carriers slain |
| F9E | `TT_VS_OLDF9E` | yes | `versus_survival.inc`: 8 | twotowers/src/versus_survival.inc:7062 — the kill may be counted a moment later |
| F9F | `TT_VS_OLDF9F` | yes | `versus_survival.inc`: 6, `versus_sv_bloque3.inc`: 1 | twotowers/src/versus_survival.inc:971 — an elite's trait, or -1 |
| F9G | `TT_VS_OLDF9G` | yes | `versus_survival.inc`: 8 | twotowers/src/versus_survival.inc:1908 — the power point |
| F9H | `TT_VS_OLDF9H` | yes | `versus_survival.inc`: 2 | twotowers/src/versus_survival.inc:2566 —  |
| F9I | `TT_VS_OLDF9I` | yes | `versus_survival.inc`: 7 | twotowers/src/versus_survival.inc:1909 — the nemesis |
| F9J | `TT_VS_OLDF9J` | yes | `versus_survival.inc`: 5 | twotowers/src/versus_survival.inc:7507 — an orc planted near a hero |
| F9K | `TT_VS_OLDF9K` | yes | `versus_survival.inc`: 11 | twotowers/src/versus_survival.inc:11663 — the eagles took them: the end, won |
| F9K2 | `TT_VS_OLDF9K2` | yes | `versus_survival.inc`: 2 | twotowers/src/versus_survival.inc:7562 — up, they stay |
| F9L | `TT_VS_OLDF9L` | yes | `versus_survival.inc`: 10 | twotowers/src/versus_survival.inc:7026 — the oil trap's row |
| F9M | `TT_VS_OLDF9M` | yes | `versus_survival.inc`: 8 | twotowers/src/versus_survival.inc:3133 — a new wave, a new banner maybe |
| F9N | `TT_VS_OLDF9N` | yes | `versus_survival.inc`: 13 | twotowers/src/versus_survival.inc:7649 — the Palantir's pact: more danger for more points, to the wave's end |
| F9N2 |  | yes | `versus_survival.inc`: 1 | twotowers/src/versus_survival.inc:11869 — the pacts, the banners |
| F9O | `TT_VS_OLDF9O` | yes | `versus_survival.inc`: 13 | twotowers/src/versus_survival.inc:3596 — the edge marks drawn this frame |
| F9P | `TT_VS_OLDF9P` | yes | `versus_survival.inc`: 2 | twotowers/src/versus_survival.inc:11784 — the medals; how many |
| F9Q | `TT_VS_OLDF9Q` | yes | `versus_survival.inc`: 2 | twotowers/src/versus_survival.inc:2588 —  |
| F9R | `TT_VS_OLDF9R` | yes | `versus_survival.inc`: 8, `twotowers_manual.c`: 1 | twotowers/src/versus_survival.inc:1877 — 1: a blow on a hero under the cloak, to be 0 |
| F9S | `TT_VS_OLDF9S` | yes | `versus_survival.inc`: 4 | twotowers/src/versus_survival.inc:1725 — late, and something left to give |
| F9T | `TT_VS_OLDF9T` | yes | `versus_survival.inc`: 12 | twotowers/src/versus_survival.inc:1723 — the box for sale, from the 3rd wave, one fair at a time |
| F9U | `TT_VS_OLDF9U` | yes | `versus_survival.inc`: 6 | twotowers/src/versus_survival.inc:1649 — the phial: its charge (100 full), times spent |
| F9V | `TT_VS_OLDF9V` | yes | `versus_survival.inc`: 10 | twotowers/src/versus_survival.inc:9103 — the Shield of Rohan (Black Ops' buildable): three pieces from elites and bosses, then a shield that soaks blows |
| F9W | `TT_VS_OLDF9W` | yes | `versus_survival.inc`: 7 | twotowers/src/versus_survival.inc:9272 — the sapper of Isengard (Helm's Deep's bomb; Black Ops' exploding zombie): kill him far off, or he goes off by you |
| F9X | `TT_VS_OLDF9X` | yes | `versus_survival.inc`: 9 | twotowers/src/versus_survival.inc:1690 — MIRUVOR: a blow player 1 landed +50 %; the health after |
| F9Y | `TT_VS_OLDF9Y` | yes | `versus_survival.inc`: 5 | twotowers/src/versus_survival.inc:7924 — the last breath: a deadly blow leaves 1, then 3 s untouched and 30 % back; once in 2 waves a hero, from the 3rd |
| F9Z | `TT_VS_OLDF9Z` | yes | `versus_survival.inc`: 6 | twotowers/src/versus_survival.inc:7958 — where a blow came from: a red mark at the side of the screen, the orc out of sight |
| F10 |  | yes | `menus.c`: 1, `prompts.inc`: 1, `setup_launcher.cpp`: 1, `twotowers_manual.c`: 1, `nv2a_d3d11_shaders.h`: 1, `fb_present.c`: 1 | xboxrecomp-0.12.0/src/kernel/nv2a_d3d11_shaders.h:266 — on an HDR screen: at paper white, as the picture's normal scenes |
| F10A | `TT_VS_OLDF10A` | yes | `versus_survival.inc`: 6 | twotowers/src/versus_survival.inc:8012 — Gondor's beacons: one a wave to light by standing at it; the seven lit, Gondor answers |
| F10B | `TT_VS_OLDF10B` | yes | `versus_survival.inc`: 5 | twotowers/src/versus_survival.inc:8654 — the Lorien archers: D-pad right calls a rain of arrows round player 1 for 8 s, once a wave, for points |
| F10D | `TT_VS_OLDF10D` | yes | `versus_survival.inc`: 7 | twotowers/src/versus_survival.inc:8742 — the named nemesis (Shadow of Mordor): the orc you did not avenge comes back, stronger each time he wins |
| F10E | `TT_VS_OLDF10E` | yes | `versus_survival.inc`: 7 | twotowers/src/versus_survival.inc:8887 — the wave's challenge (Black Ops' trials, Gears' bonus objectives): one task, done it pays |
| F10F | `TT_VS_OLDF10F` | yes | `versus_survival.inc`: 8 | twotowers/src/versus_survival.inc:8956 — a hero on the ground; 3 s off it fails |
| F10G | `TT_VS_OLDF10G` | yes | `versus_survival.inc`: 9 | twotowers/src/versus_survival.inc:6710 — the event director: a few specials a wave, 8 s apart |
| F10H | `TT_VS_OLDF10H` | yes | `versus_survival.inc`: 3 | twotowers/src/versus_survival.inc:11797 — the F10 feats |
| F10I |  | yes | `versus_survival.inc`: 1 | twotowers/src/versus_survival.inc:8060 — the name says HOGUERA |
| F10J | `TT_VS_OLDF10J` | yes | `versus_survival.inc`: 7 | twotowers/src/versus_survival.inc:8122 — the ballista of the Hornburg (Black Ops' turret): a war engine set near now and then; stand at it and it shoots |
| F10K | `TT_VS_OLDF10K` | yes | `versus_survival.inc`: 7 | twotowers/src/versus_survival.inc:1609 — the huorns: the wave they came, times, orcs felled |
| F10L | `TT_VS_OLDF10L` | yes | `versus_survival.inc`: 8 | twotowers/src/versus_survival.inc:8268 — the horn blower (Battlefront's officer, Black Ops' warned threat): an orc with a war horn and his seconds over him; |
| F10M | `TT_VS_OLDF10M` | yes | `versus_survival.inc`: 2 | twotowers/src/versus_survival.inc:11802 — F10L |
| F10N | `TT_VS_OLDF10N` | yes | `versus_survival.inc`: 6 | twotowers/src/versus_survival.inc:8355 — the enemy volleys (CQ10F's catapults here): three, each told 3 s ahead on a hero's ground; keep moving, or lure |
| F10O | `TT_VS_OLDF10O` | yes | `versus_survival.inc`: 8 | twotowers/src/versus_survival.inc:8556 — the shaman of Isengard (Black Ops' special enemy): an orc that heals the orcs round him every 2 s -- a target |
| F10P | `TT_VS_OLDF10P` | yes | `versus_survival.inc`: 11 | twotowers/src/versus_survival.inc:85 — the same in Spanish, and the pick between the two |
| F10Q | `TT_VS_OLDF10Q` | yes | `versus_survival.inc`: 7 | twotowers/src/versus_survival.inc:1664 — one role per orc: is he already a special (carrier, banner, sapper, named nemesis, horn, shaman)? |
| F10R | `TT_VS_OLDF10R` | yes | `versus_survival.inc`: 4 | twotowers/src/versus_survival.inc:7253 — the shield: blows blocked; shields broken |
| F10S | `TT_VS_OLDF10S` | yes | `versus_survival.inc`: 6 | twotowers/src/versus_survival.inc:8448 — on the edge (Black Ops' clutch): a hero at 20 % or less who climbs back over half or slays 3 orcs within |
| F10T | `TT_VS_OLDF10T` | yes | `versus_survival.inc`: 4 | twotowers/src/versus_survival.inc:8516 — the swift wave: cleared under par (2.5 s an orc needed + 15 s), points |
| F10U | `TT_VS_OLDF10U` | yes | `versus_survival.inc`: 3 | twotowers/src/versus_survival.inc:723 — "in sight" said this run |
| F10V | `TT_VS_OLDF10V` | yes | `versus_survival.inc`: 4 | twotowers/src/versus_survival.inc:8530 — the run's kill milestones: 50, then each 100 -- a notice and points |
| F10W | `TT_VS_OLDF10W` | yes | `versus_survival.inc`: 3 | twotowers/src/versus_survival.inc:1020 — who leads the kills in co-op: 0 nobody yet, 1 P1, 2 P2 |
| F10X | `TT_VS_OLDF10X` | yes | `versus_survival.inc`: 2 | twotowers/src/versus_survival.inc:11813 — the run's rating: a grade from the waves and the feats |
| F10Y | `TT_VS_OLDF10Y` | yes | `versus_survival.inc`: 8 | twotowers/src/versus_survival.inc:1019 — the run's clock: start, end (0 = still running) |
| F10Z | `TT_VS_OLDF10Z` | yes | `versus_survival.inc`: 4 | twotowers/src/versus_survival.inc:11295 — the next wave's warning: 3 s before the pause ends |
| F11A | `TT_VS_OLDF11A` | yes | `versus_survival.inc`: 7 | twotowers/src/versus_survival.inc:10719 — waves without falling: who went down this wave, the run paid at 3, 5, 10, 15... |
| F11B | `TT_VS_OLDF11B` | yes | `versus_survival.inc`: 7 | twotowers/src/versus_survival.inc:10743 — the boss on the clock: his coming seen here, his fall timed in sv11b_slain, the notice 2.5 s late |
| F11C | `TT_VS_OLDF11C` | yes | `versus_survival.inc`: 8 | twotowers/src/versus_survival.inc:10773 — the bow: a kill 7 u off within 3 s of an arrow loosed is the bow's; 3, 6, 9... in a row (no blade kill |
| F11D | `TT_VS_OLDF11D` | yes | `versus_survival.inc`: 7 | twotowers/src/versus_survival.inc:10824 — the flank: a hero's first blow on an orc still whole, struck from behind (its back to him, 6 u or nearer), |
| F11E | `TT_VS_OLDF11E` | yes | `versus_survival.inc`: 9 | twotowers/src/versus_survival.inc:10864 — the sweep: 3 or more orcs a hero strikes or slays 6 u or nearer within 0.4 s of the first |
| F11F | `TT_VS_OLDF11F` | yes | `versus_survival.inc`: 7 | twotowers/src/versus_survival.inc:10906 — adrenaline: a hero at a quarter of his health or less strikes half again as hard |
| F11G | `TT_VS_OLDF11G` | yes | `versus_survival.inc`: 7 | twotowers/src/versus_survival.inc:10936 — the counter: the orc that has just struck a hero, struck back by him within 1.5 s, takes the blow twice |
| F11H | `TT_VS_OLDF11H` | yes | `versus_survival.inc`: 7 | twotowers/src/versus_survival.inc:10971 — the finishing blow: a hero's blow that leaves an orc at 15 % of its health or less finishes it |
| F11I | `TT_VS_OLDF11I` | yes | `versus_survival.inc`: 7 | twotowers/src/versus_survival.inc:11003 — the clean rhythm: every 8th blow a hero lands in a row without losing health lands twice |
| F11J | `TT_VS_OLDF11J` | yes | `versus_survival.inc`: 7 | twotowers/src/versus_survival.inc:11040 — the last one standing (coop): while his partner is down, a hero strikes half again as hard |
| F11K | `TT_VS_OLDF11K` | yes | `versus_survival.inc`: 7 | twotowers/src/versus_survival.inc:11067 — the opening blow: a hero's first blow on an untouched orc lands half again as hard |
| F11L | `TT_VS_OLDF11L` | yes | `versus_survival.inc`: 7 | twotowers/src/versus_survival.inc:11097 — the pincer (coop): a blow on the orc the partner struck less than 1.5 s ago lands a third harder |
| F11M | `TT_VS_OLDF11M` | yes | `versus_survival.inc`: 3 | twotowers/src/versus_survival.inc:11128 — back to back (coop): both heroes up and within 6 units of each other: an orc's blow lands 20 % softer |
| F11N | `TT_VS_OLDF11N` | yes | `versus_survival.inc`: 7 | twotowers/src/versus_survival.inc:11148 — no let up: a hero's third and later blow in a row on the same orc (less than 2 s apart) lands 20 % harder |
| F11O | `TT_VS_OLDF11O` | yes | `versus_survival.inc`: 5 | twotowers/src/versus_survival.inc:11178 — the breather: below half health, no blow for 8 s and no orc within 10 units: 1 % of his health back a second, |
| F11P | `TT_VS_OLDF11P` | yes | `versus_survival.inc`: 5 | twotowers/src/versus_survival.inc:11212 — the charge: the heroes' first blow of each wave opens 10 s in which their blows land 25 % harder |
| F11Q | `TT_VS_OLDF11Q` | yes | `versus_survival.inc`: 5 | twotowers/src/versus_survival.inc:11236 — grit: a hero struck 3 times with less than 1.5 s between blows takes half damage for 3 s (then 10 s before |
| F11R | `TT_VS_OLDF11R` | yes | `versus_survival.inc`: 6 | twotowers/src/versus_survival.inc:11260 — covering fire (coop): a hero's blow on an orc that struck his partner in the last 3 s lands 30 % harder |
| F11S | `TT_VS_OLDF11S` | yes | `versus_survival.inc`: 4 | twotowers/src/versus_survival.inc:11887 — covering fire |
| F1240 |  | yes | `split_probe.inc`: 1 | twotowers/src/split_probe.inc:15 — and the objects queued for it (0x8DAC0 fills the queue, 0x522E0 empties it). The last view's two are F1310's |
| F6036F71 |  | yes | `heroes.c`: 1 | twotowers/src/heroes.c:187 — on the cave |
| FFA3 |  | yes | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:21108 — ; one built late set out now |
| FIN1 | `TT_VS_OLDFIN1` | yes | `versus_survival.inc`: 2 | twotowers/src/versus_survival.inc:3448 — the status line lost its tail (a word that does not fit is not drawn): wider, then two lines |
| FIN2 | `TT_VS_OLDFIN2` | yes | `versus_survival.inc`: 2, `versus_sv_bloque3.inc`: 1 | twotowers/src/versus_survival.inc:7094 — world labels hide under the health swords strip |
| FIN3 | `TT_VS_OLDFIN3` | yes | `versus_survival.inc`: 2 | twotowers/src/versus_survival.inc:1394 — by a hero, behind him if it can, on ground a ray finds at his height and his pathmap |
| FIN4 | `TT_VS_OLDFIN4` | yes | `versus_survival.inc`: 1 | twotowers/src/versus_survival.inc:3501 — a long notice ran over the arrows: two lines between the corner gauges (x 170..470) |
| FIN5 | `TT_VS_OLDFIN5` | yes | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:9627 — domination needs longer (45 s, 60 s with &lt;=2 points) and can't end a match before 90 s of play |
| FIN6 | `TT_VS_OLDFIN6` | yes | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:8901 — wide enough for MENSAJERO B 91 */ /* (green) |
| FIN7 | `TT_VS_OLDFIN7` | yes | `versus_survival.inc`: 5 | twotowers/src/versus_survival.inc:1986 — the status panel's bottom when it takes two lines, else 0 |
| FIN8 | `TT_VS_OLDFIN8` | yes | `versus_conquest.inc`: 5 | twotowers/src/versus_conquest.inc:4395 — the corners' gauges, also when moved down |
| FIN9 | `TT_VS_OLDFIN9` | yes | `options.c`: 7, `versus_conquest.inc`: 2, `menu_modes.inc`: 1 | twotowers/src/options.c:1182 — simple Conquest's menu: only the side (no hero grid) -- P1 that side's soldier, ascending to its hero. TT_VS_OLDFIN9: the grid |
| FIN10B | `TT_VS_OLDFIN10B` | yes | `versus_conquest_b48_nav.inc`: 1 | twotowers/src/versus_conquest_b48_nav.inc:705 — two more rings, 24-60 u and then the whole walk: an army whose base and front had no hidden node close by |
| FIN10C | `TT_VS_OLDFIN10C` | yes | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:3384 — each base on the battlefield's walk: the Courtyard's Rohan base sat cut off on the keep, so P1 and the allies came back where nobody can play; TT_VS_OLDFIN10C=1 |
| FIN10D | `TT_VS_OLDFIN10D` | yes | `versus_conquest_b48_nav.inc`: 2, `twotowers_manual.c`: 1 | twotowers/src/versus_conquest_b48_nav.inc:415 — P1 of Isengard: every map had (almost) no Rohan left to fight him (Breached Wall 0, Amon Hen 2, the |
| FIN10E | `TT_VS_OLDFIN10E` | yes | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:6990 — one hunter at a quiet heat left the rest of the army on its points, "the orcs stand dumb and never come for |
| FIN10F | `TT_VS_OLDFIN10F` | yes | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:6541 — a villain player 1 kept the heroes' role 1, and |
| FIN10G | `TT_VS_OLDFIN10G` | yes | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:7016 — Amon Hen is wide: nobody of theirs within reach and he walked alone the |
| FIN10H | `TT_VS_OLDFIN10H` | yes | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:1425 — point a far hunter walks to */ static int cqd_h_deep[6]; /* (FIN10J) back on the route from a wall: on it to 10 u |
| FIN10I | `TT_VS_OLDFIN10I` | yes | `versus_conquest.inc`: 5 | twotowers/src/versus_conquest.inc:6597 — a straight step to 2 u short of player 1 |
| FIN10J | `TT_VS_OLDFIN10J` | yes | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:1425 — back on the route from a wall: on it to 10 u |
| FIN10K | `TT_VS_OLDFIN10K` | yes | `versus_conquest.inc`: 5 | twotowers/src/versus_conquest.inc:6625 — no target at all is no fight: Breached Wall, one stood 70 s at 23.9 u with the target 0, left as busy |
| FIN10L | `TT_VS_OLDFIN10L` | yes | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:6980 — cq7h_route leaves p as it is one node short of the point |
| FIN10P |  | yes | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:6590 — the graph node under an actor, -1 none |
| FIN11R | `TT_VS_OLDFIN11R` | yes | `versus_conquest.inc`: 5 | twotowers/src/versus_conquest.inc:3117 — bumped at each new round: the per-soldier tables start empty |
| FIN11S | `TT_VS_OLDFIN11S` | yes | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:2569 — a new round with P1 still the hero: the soldier again |
| FIN11T |  | yes | `heroes.c`: 7, `heroes_motion_quality.h`: 1 | twotowers/src/heroes.c:282 — 154 -&gt; 155: the soldiers' attacks were 0 ms */ /* bump when the level rebuild changes (1.9.9: Saruman, the troll's throw; the roster without the archer and the Rohan captain) |
| G1 | `TT_VS_OLDG1` | yes | `twotowers_manual.c`: 1, `video_player.c`: 1 | twotowers/src/twotowers_manual.c:20585 — the bodies that vanish or flicker at the high waves (Gumpolas' G1): the game draws its skinned bodies from a pool of 64 |
| G1R |  |  | `twotowers_manual.c`: 2 | twotowers/src/twotowers_manual.c:19390 — skinned draws a frame: the most and the mean over each second, against the characters alive |
| G1R2 |  |  | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:19394 — the distinct draw objects and owners in the second, and who called (the return address) |
| G1R3 |  |  | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:19396 — the draw method's caller and its caller: the list's walk |
| G2A | `TT_VS_OLDG2A` |  | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:3306 — the Breached Wall's bases inside the play (Gumpolas, 2.0.4): |
| G2B | `TT_VS_OLDG2B` |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:6376 — too few nodes near the base in its band (the Breached Wall's Rohan base: P1 "no place at his base", left at the duel's spawn): wider, 40 then 60 u |
| G2C | `TT_VS_OLDG2C` |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:6388 — a node the ground refuses: the next ones in the band, 8 at most (it gave up: the men left where the duel put them) |
| G2V |  |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:5075 — every Conquest reinforcement's spot checked against the level's pathmaps: the count, and each one off them |
| G3A | `TT_VS_OLDG3A` |  | `versus_conquest.inc`: 1, `versus_cqroles.inc`: 1 | twotowers/src/versus_conquest.inc:1734 — when each soldier last landed a blow (an arrow counts for its archer): ia_cq_hold lets go of an archer that has had its |
| G3B | `TT_VS_OLDG3B` |  | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:6116 — the archers one kind: the Hornburg's yard (11) names them orcArcher#, orcArcherObj#, orcArcher11s -- three kinds, so 6 of Isengard's 10 were archers (E0 census, e0_cqr11) |
| G3C | `TT_VS_OLDG3C` |  | `versus_ia_nativa.inc`: 1 | twotowers/src/versus_ia_nativa.inc:51 — ammo alone is not a bow: Amon Hen's Uruk-hai (and the Rohan copies of Uruk01) |
| G3R |  |  | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:1790 — blows landed per attacker: who never hits (Amon Hen, Gumpolas) |
| G3T |  |  | `versus_conquest_b48_nav.inc`: 1, `versus_ia_nativa.inc`: 1 | twotowers/src/versus_conquest_b48_nav.inc:212 — the close archer, each second: his and the rival's pathmap and height, his state, his target |
| G4 |  |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:9953 — : any "uruk"/"lurtz" =&gt; LURTZ |
| G4A | `TT_VS_OLDG4A` |  | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:9925 — the name goes with the look (Gumpolas, 2.0.4: "Aragorn" was a shield orc on the Breached Wall and an elf on the Deeping |
| G4B | `TT_VS_OLDG4B` |  | `heroes.c`: 2, `twotowers_manual.c`: 2, `versus_conquest.inc`: 2 | twotowers/src/heroes.c:5475 — a model key (a placement record's +0x44) that is one of the Fellowship's: its name ("aragorn", "legolas", "gimli"), |
| G5 | `TT_VS_OLDG5` |  | `twotowers_manual.c`: 3, `heroes.c`: 1, `versus_conquest_b48_nav.inc`: 1 | twotowers/src/heroes.c:5465 — the Breached Wall's Rohan men (either side for P1) |
| G5B | `TT_VS_OLDG5B` |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:6142 — the Breached Wall's G5 men: copies of a level orc that |
| G7B | `TT_VS_OLDG7B` |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:2371 — Survival's "variants" (archers, berserkers, the captain) were left out of Conquest's recycling, so a dead archer |
| G7Q | `TT_VS_OLDG7Q` |  | `versus_survival.inc`: 1 | twotowers/src/versus_survival.inc:4561 — "15 s without a kill" only in the wave's tail (a third left, 4 at least): the long bot runs had it in the |
| G7R | `TT_VS_OLDG7R` |  | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:2402 — one already dead when first seen (the Breached Wall with P1 of Isengard: the opening blast kills 5 before the battle starts, cqi10) was never on the roster, so never came back |
| G7S | `TT_VS_OLDG7S` |  | `versus_survival.inc`: 1 | twotowers/src/versus_survival.inc:4558 — the wave's tail: the last 3, or 15 s without a kill -&gt; whoever is within 30 u walks in and swings, no turn-taking |
| G8 |  |  | `twotowers_manual.c`: 1, `versus_g8.inc`: 1, `versus_survival.inc`: 1 | twotowers/src/versus_g8.inc:1 — Survival / Conquest balance, 2.0.4 (twotowers_manual.c includes this after versus_conquest.inc) |
| G8C | `TT_VS_OLDG8C` |  | `twotowers_manual.c`: 3, `versus_survival.inc`: 3, `versus_conquest.inc`: 1, `versus_g8.inc`: 1 | twotowers/src/twotowers_manual.c:3248 — Survival/Conquest: the combos earned so far |
| G8C2 |  |  | `versus_g8.inc`: 3 | twotowers/src/versus_g8.inc:40 — only the combo recognizer sub_0009A1F0 is gated (11 and 12 open the same INP_COMBO3: learned together); |
| G8D | `TT_VS_OLDG8D` |  | `versus_survival.inc`: 1 | twotowers/src/versus_survival.inc:4538 — the menu difficulty: how many swing together |
| G8G | `TT_VS_OLDG8G` |  | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:16963 — a corrupt attack box (C35G's "bad brain pointer" one, still handled here): its target [+0x28] garbage and |
| G8P | `TT_VS_OLDG8P` |  | `twotowers_manual.c`: 3 | twotowers/src/twotowers_manual.c:8259 — a combo input: its hits at the earned power |
| G8P2 | `TT_VS_OLDG8P2` |  | `versus_g8.inc`: 1 | twotowers/src/versus_g8.inc:357 — players 2-4: slot p-1's actor (Conquest co-op has up to 4; it stopped at 2, so player 3 stayed at 50 %) |
| GLOS69 |  | yes | `setup_launcher.cpp`: 3, `nv2a_ultra.inc`: 3, `options.c`: 1, `twotowers_host.h`: 1, `gfx_menu.c`: 1 | twotowers/src/options.c:79 — :", GFX_ULTRA, K_COLS, { "Off", "On" } }, |
| IA1 | `TT_VS_OLDIA1` | yes | `versus_survival.inc`: 3, `versus_conquest.inc`: 2, `versus_conquest_b48_nav.inc`: 1, `versus_ia_nativa.inc`: 1 | twotowers/src/versus_conquest_b48_nav.inc:37 — up to 6 s while it walks (1 u since the order, or younger than 1.5 s) |
| IA2 | `TT_VS_OLDIA2` | yes | `versus_conquest.inc`: 4, `versus_survival.inc`: 3 | twotowers/src/versus_survival.inc:2917 — redo the target after the queued OnSpawn |
| IA3 | `TT_VS_OLDIA3` | yes | `versus_conquest.inc`: 2, `versus_conquest_b48_nav.inc`: 2 | twotowers/src/versus_conquest.inc:3399 — Amon Hen base 0, Deeping Wall west: a walk back from the flags |
| IA4 | `TT_VS_OLDIA4` | yes | `versus_ia_nativa.inc`: 2, `versus_conquest.inc`: 1, `versus_conquest_b48_nav.inc`: 1, `versus_survival.inc`: 1 | twotowers/src/versus_conquest.inc:5757 — an archer shooting, (IA7) a bomber on its job |
| IA5 | `TT_VS_OLDIA5` | yes | `versus_conquest.inc`: 1, `versus_conquest_b48_nav.inc`: 1 | twotowers/src/versus_conquest_b48_nav.inc:123 — The last 20 u of a march to a flag: every soldier aimed at the same cell and the side piled up on it. |
| IA6 | `TT_VS_OLDIA6` | yes | `versus_conquest.inc`: 1, `versus_ia_nativa.inc`: 1, `versus_survival.inc`: 1 | twotowers/src/versus_conquest.inc:6117 — (IA7) (IA8) |
| IA7 | `TT_VS_OLDIA7` | yes | `versus_conquest.inc`: 2, `versus_conquest_b48_nav.inc`: 2 | twotowers/src/versus_conquest_b48_nav.inc:167 — The 62 Breached Wall bombers (urukHaiBomber*, profile 12) follow WaypointObj37 to the wall whatever the flags |
| IA8 | `TT_VS_OLDIA8` | yes | `versus_conquest.inc`: 1, `versus_conquest_b48_nav.inc`: 1, `versus_survival.inc`: 1 | twotowers/src/versus_conquest.inc:6117 —  |
| J35 |  |  | `versus_svtail.inc`: 1 | twotowers/src/versus_svtail.inc:306 — bots, |
| J36 |  |  | `versus_conquest_b48_nav.inc`: 1, `versus_survival.inc`: 1 | twotowers/src/versus_conquest_b48_nav.inc:681 — : Isengard's front is B, |
| J38AR |  |  | `versus_survival.inc`: 1 | twotowers/src/versus_survival.inc:4327 — . An archer already |
| J39C |  |  | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:7886 — cq_i11: copies 1 contact in 3 minutes; the |
| JF0 |  |  | `versus_survival.inc`: 3, `versus_jefes.inc`: 1 | twotowers/src/versus_jefes.inc:1 — anim_jefes integration, step 0: where a boss keeps his animation set ("aniz" bank) and which of his words follow |
| JF1 | `TT_VS_OLDJF1` |  | `versus_jefes.inc`: 3, `versus_survival.inc`: 3, `heroes.c`: 1, `versus_jefes_tab.h`: 1 | twotowers/src/versus_jefes.inc:88 — anim_jefes: the boss's own animations (anim_jefes/salida, 72 clips; the 7 RETENER never loaded), only for the actor while it |
| JF2 | `TT_VS_OLDJF2` |  | `versus_survival.inc`: 3, `versus_jefes.inc`: 2, `versus_sv_bo2.inc`: 2, `versus_svtail.inc`: 1 | twotowers/src/versus_jefes.inc:353 — the boss's fight on his own set (anim_jefes manifest: aviso / golpe / vulnerable of each clip): |
| JF3 | `TT_VS_OLDJF3` |  | `versus_jefes.inc`: 6, `versus_cqboss.inc`: 5, `versus_conquest.inc`: 1 | twotowers/src/versus_cqboss.inc:248 — no blow from his roar, stun, fall or a native tail |
| JF3K | `TT_VS_OLDJF3K` |  | `versus_jefes.inc`: 3 | twotowers/src/versus_jefes.inc:672 — only back to standing / walking / running: a blow's reaction that had taken his roar (slot 172 in the |
| JF3N | `TT_VS_OLDJF3N` |  | `versus_jefes.inc`: 1 | twotowers/src/versus_jefes.inc:445 — the instance: +0x258 set by the game at a one-shot clip's end (it moves on no more), +0x25C the clip loops. |
| L0 |  | yes | `heroes.c`: 1 | twotowers/src/heroes.c:9273 — L0 = 60.0f; |
| L2 |  | yes | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:11301 — return 1e30f; |
| L5 |  |  | `twotowers_manual.c`: 1, `versus_jefes.inc`: 1 | twotowers/src/twotowers_manual.c:11412 — len = L5; } /* from where it was |
| L6 |  |  | `versus_conquest.inc`: 1, `versus_svtail.inc`: 1 | twotowers/src/versus_conquest.inc:7834 — , the base pit at 557,-332 every match; |
| L7 |  |  | `versus_survival.inc`: 1 | twotowers/src/versus_survival.inc:5903 — : a new game put the heroes at zone 5, and with no site 34-120 u off the nearest |
| LG1 | `TT_VS_OLDLG1` |  | `versus_survival.inc`: 1 | twotowers/src/versus_survival.inc:4532 — ... but by the wave, as the rest: the long bot runs had four heroes with 1500 down twice in |
| LG2 | `TT_VS_OLDLG2` |  | `versus_survival.inc`: 1 | twotowers/src/versus_survival.inc:4908 — by the wave: the long bot runs had all 64 up in wave 1 (12 kills |
| NPC1 |  |  | `heroes.c`: 10, `options.c`: 5, `twotowers_manual.c`: 4 | twotowers/src/heroes.c:130 — Versus only: the levels' fighting extras made playable -- their skeletons onto Aragorn's (tools/mkmap.py, the |
| NPC1b |  |  | `heroes.c`: 1 | twotowers/src/heroes.c:897 —  |
| P1 |  | yes | `twotowers_manual.c`: 12, `versus_conquest.inc`: 6, `versus_cqduel.inc`: 4, `options.c`: 1, `versus.c`: 1, `versus_cqboss.inc`: 1 | twotowers/src/options.c:1803 — \n", s_vs_heroes[s_vs_hero[0]][1], s_vs_heroes[s_vs_hero[1]][1]); |
| P2 |  | yes | `twotowers_manual.c`: 10, `options.c`: 4, `versus_conquest.inc`: 1 | twotowers/src/options.c:490 — or P1 + P2; the first wave. TT_VS_OLD20=1: as in B19 |
| P3 |  | yes | `options.c`: 1 | twotowers/src/options.c:2029 — " : s_ctl_player == 4 ? " (P4)" : " (P2)") : "", any ? pr : "-"); |
| P4 |  | yes | `options.c`: 1 | twotowers/src/options.c:2029 — " : " (P2)") : "", any ? pr : "-"); |
| PD0 |  | yes | `split_probe.inc`: 1, `twotowers_manual.c`: 1 | twotowers/src/split_probe.inc:468 — The game records each frame into a D3D pushbuffer and keeps two, made back to back by |
| PD1 |  | yes | `split_probe.inc`: 3 | twotowers/src/split_probe.inc:134 — ; 1 (default) each one's own, turning to keep him in front |
| PD2 |  | yes | `nv2a_d3d11.inc`: 4 | xboxrecomp-0.12.0/src/kernel/nv2a_d3d11.inc:3064 — moved and shrunk into its player's view; widened frames: its shape kept about its own centre |
| PD3 |  | yes | `twotowers_manual.c`: 4, `split_probe.inc`: 2 | twotowers/src/split_probe.inc:400 — the headings a step on, from the shared camera's |
| PD4 |  | yes | `split_probe.inc`: 1, `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:1147 — the view's near plane out to just short of its player: the trees and leaves between are cut |
| Q19A |  |  | `versus_cq2.inc`: 1 | twotowers/src/versus_cq2.inc:317 — i4: deaths 65 |
| Q20A |  |  | `versus_conquest.inc`: 4 | twotowers/src/versus_conquest.inc:1590 — , one flag more was already a drain and the |
| Q25A |  |  | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:5458 — . Now up to 26 points of the ring |
| R2 |  |  | `twotowers_manual.c`: 2 | twotowers/src/twotowers_manual.c:20764 — never reads eax/the result afterwards and already skips the call itself when |
| R5 |  |  | `twotowers_manual.c`: 12 | twotowers/src/twotowers_manual.c:20593 — pops the free list's head (0x18F010) and writes |
| R50H |  |  | `versus_survival.inc`: 1 | twotowers/src/versus_survival.inc:11432 — round 26: brought from 32-34 u six times in 20 s, never a bite, then the wave closed over |
| REC7 |  |  | `heroes.c`: 2 | twotowers/src/heroes.c:953 — anim_jefes/auditoria/recambios.tsv: the seven swaps measured in Blender (a slot with a defect taken |
| REV1 | `TT_VS_OLDREV1` | yes | `versus_conquest.inc`: 2, `versus_survival.inc`: 2 | twotowers/src/versus_conquest.inc:1907 — the blow as it comes to the CQ11 bonuses |
| REV1B |  | yes | `versus_survival.inc`: 2 | twotowers/src/versus_survival.inc:1040 — the health before this blow, for F11K |
| REV2 |  | yes | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:732 — always odd: the `now \| 1u` stamps all over never run ahead of the clock (they did at 160 fps and every timer fired at once) |
| REV2B | `TT_VS_OLDREV2B` | yes | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:7260 — the ways out, in turn |
| REV3A | `TT_VS_OLDREV3A` | yes | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:5688 — no bow: no aiming stance (the M / T pose, turning on the spot) |
| REV3C | `TT_VS_OLDREV3C` | yes | `versus_conquest.inc`: 3, `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:11290 — only on Amon Hen -- elsewhere its planes flipped the stick and hung the eye |
| REV3D | `TT_VS_OLDREV3D` | yes | `versus_conquest.inc`: 7 | twotowers/src/versus_conquest.inc:1404 — the last cq7h_spawn site was near player 1 |
| REV3P | `TT_VS_OLDREV3P` | yes | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:9460 — the game's own pickups -- the orcs' drops and the level's: their touch never comes here |
| REV3S | `TT_VS_OLDREV3S` | yes | `versus_survival.inc`: 13 | twotowers/src/versus_survival.inc:5207 — were in view, 23 u off on average (4-117): an orc gone before |
| REV4A | `TT_VS_OLDREV4A` | yes | `twotowers_manual.c`: 2, `versus_conquest.inc`: 1 | twotowers/src/twotowers_manual.c:13739 — (2026-10-18) just under the swords: kept out of the widescreen grouping by the renderer's exclusion box (xbox_hud_excl, set below), so it no longer has to stay 10 units clear of everything (it sat at 178) */ /* centred, under eve… |
| REV4F | `TT_VS_OLDREV4F` | yes | `twotowers_manual.c`: 1, `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:7268 — player 1 frozen: the stick held, no press, no blow taken, the same state, not moving -- logged, and the ways out raised |
| REV4G | `TT_VS_OLDREV4G` | yes | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:7279 — let go a moment: flicked through the middle |
| REV4H | `TT_VS_OLDREV4H` | yes | `versus_conquest.inc`: 3, `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:13771 — the whole box: a label crossing the exclusion box is pulled apart by the widescreen grouping |
| REV4I | `TT_VS_OLDREV4I` | yes | `twotowers_manual.c`: 2 | twotowers/src/twotowers_manual.c:13030 — the font has no '%' (an "UP" picture in its place): left out |
| REV4J | `TT_VS_OLDREV4J` | yes | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:13763 — a long notice: its end was lost past ~38 letters |
| REV4K | `TT_VS_OLDREV4K` | yes | `versus_ui10.inc`: 1 | twotowers/src/versus_ui10.inc:99 — too long for the big letters: the rest in the small line |
| REV4L | `TT_VS_OLDREV4L` | yes | `versus_conquest.inc`: 3 | twotowers/src/versus_conquest.inc:4470 — the score box's width: room for both names |
| REV4M | `TT_VS_OLDREV4M` | yes | `twotowers_manual.c`: 1, `versus_survival.inc`: 1 | twotowers/src/twotowers_manual.c:13036 — TT_HUDFITLOG=1: a text that runs past its box, once |
| REV4N | `TT_VS_OLDREV4N` | yes | `versus_conquest.inc`: 2 | twotowers/src/versus_conquest.inc:9858 — not "+0": the tickets were full |
| REV4O | `TT_VS_OLDREV4O` | yes | `versus_survival.inc`: 2 | twotowers/src/versus_survival.inc:8265 — its number did not fit 160 |
| RING4 |  | yes | `nv2a_d3d11.inc`: 1 | xboxrecomp-0.12.0/src/kernel/nv2a_d3d11.inc:2487 — instead of the |
| RUTA2 | `TT_VS_OLDRUTA2` |  | `versus_ruta.inc`: 1 | twotowers/src/versus_ruta.inc:15 — Amon Hen in Survival is cut in small maps (28x17, 34x17, 21x11 cells): the hero 1-2 u past the edge of the |
| S2 |  | yes | `heroes.c`: 24, `twotowers_manual.c`: 1 | twotowers/src/heroes.c:2382 — , du; float top[2], lo[2]; int e, nb2, b2; |
| SITE2 | `TT_VS_OLDSITE2` |  | `versus_survival.inc`: 2 | twotowers/src/versus_survival.inc:5965 — round 26: 327 [SV49] no_site, one enemy every 6.5 s. The hero in a low corner, no site round HIM; round the other |
| SV12A |  | yes | `versus_survival.inc`: 2 | twotowers/src/versus_survival.inc:1583 — the lean Survival: the F9-F11 specials off through their own switches; TT_VS_OLDSV12=1 all on as before |
| SV12B | `TT_VS_OLDSV12B` | yes | `versus_survival.inc`: 11 | twotowers/src/versus_survival.inc:911 — the boss waves: every third wave played (TT_VS_OLDSV12B=1: every fifth wave) |
| SV12C | `TT_VS_OLDSV12C` | yes | `versus_survival.inc`: 1 | twotowers/src/versus_survival.inc:2593 — the reward said, once in 10 s |
| SV13A | `TT_VS_OLDSV13A` | yes | `versus_survival.inc`: 4 | twotowers/src/versus_survival.inc:2998 — the boon said once, plainly, after the wave's title; its short name stays on the wave's line |
| SV13B | `TT_VS_OLDSV13B` | yes | `versus_survival.inc`: 1 | twotowers/src/versus_survival.inc:3236 — a boss wave says so, not "CAPITANES" |
| SV13C | `TT_VS_OLDSV13C` | yes | `versus_survival.inc`: 1 | twotowers/src/versus_survival.inc:2508 — sv42 already says "JEFE: &lt;name&gt;": one notice, not two |
| SV13D | `TT_VS_OLDSV13D` | yes | `versus_sv_bloque3.inc`: 2 | twotowers/src/versus_sv_bloque3.inc:122 — the boss marked over his head while in view (up to 80 u): "JEFE 80%", gold; red blinking once enraged. |
| SV13E | `TT_VS_OLDSV13E` | yes | `versus_survival.inc`: 2 | twotowers/src/versus_survival.inc:738 — "record in sight": a notice that changes nothing, off */ && sv41_score &lt; old10u && (unsigned long long)sv41_score * 10u &gt;= (unsigned long long)old10u * 9u) { |
| SV13F | `TT_VS_OLDSV13F` | yes | `versus_survival.inc`: 4 | twotowers/src/versus_survival.inc:2002 — sv_heal halves: 60 = the 30 % the log and report promise |
| SV13G | `TT_VS_OLDSV13G` | yes | `versus_survival.inc`: 5 | twotowers/src/versus_survival.inc:2392 — the boss parked/lost mid-fight: the next one keeps the health left, not a full new bar. |
| SV13I | `TT_VS_OLDSV13I` | yes | `versus_survival.inc`: 1 | twotowers/src/versus_survival.inc:7191 — a full heal and 300 points, not "health +300" |
| SV50 | `TT_VS_OLDSV50` |  | `versus_svvar.inc`: 4, `twotowers_manual.c`: 3, `versus_sv50.inc`: 1 | twotowers/src/twotowers_manual.c:2285 — an enemy from another level: his scripts there |
| SV50BOSS | `TT_VS_OLDSV50BOSS` |  | `versus_survival.inc`: 5, `versus_sv50b.inc`: 1, `versus_sv50r.inc`: 1, `versus_svvar.inc`: 1 | twotowers/src/versus_sv50b.inc:1 — the bosses of the 50 rounds, each with his own way of fighting (design: DOS_TORRES_SUPERVIVENCIA_50_RONDAS). |
| SV50EYE | `TT_VS_OLDSV50EYE` |  | `versus_survival.inc`: 3, `versus_sv50r.inc`: 1 | twotowers/src/versus_sv50r.inc:104 — past round 50 the Eye weighs on the heroes too: -1.5 % of their blows a round (half at most), -2 % of the |
| SV50GAP | `TT_VS_OLDSV50GAP` |  | `versus_survival.inc`: 1, `versus_sv50r.inc`: 1 | twotowers/src/versus_sv50r.inc:125 — the rest after a round: 20 s, 30 after a boss, 40 before the two hard blocks' bosses, 60 before the last one |
| SV50R |  |  | `versus_survival.inc`: 16, `versus_svvar.inc`: 3, `versus_sv50r.inc`: 1, `versus_svtail.inc`: 1 | twotowers/src/versus_survival.inc:2474 — the table's boss was let in off sight already |
| SV50WARG | `TT_VS_OLDSV50WARG` |  | `twotowers_manual.c`: 1, `versus_sv50.inc`: 1 | twotowers/src/versus_sv50.inc:62 — the game builds the warg kinds (+2F0 = 0B or 5E) as 0x560 bytes: sub_000BC750 keeps the last two places of |
| SVAM3 | `TT_VS_OLDSVAM3` |  | `versus_survival.inc`: 5 | twotowers/src/versus_survival.inc:2913 — mode 3 = attack, as the campaign's 0xC6010 |
| SVBO2 | `TT_VS_OLDSVBO2` |  | `versus_survival.inc`: 8, `versus_svtail.inc`: 3, `twotowers_manual.c`: 1, `versus_cqboss.inc`: 1, `versus_sv_bo2.inc`: 1 | twotowers/src/twotowers_manual.c:18502 — the Survival boss: 7 % of his health a blow at most |
| SVBO3 |  |  | `versus_sv_bo2.inc`: 1 | twotowers/src/versus_sv_bo2.inc:73 — the kill move on him (down + R2): 3 % of his health, not |
| SVHUD5 | `TT_VS_OLDSVHUD5` |  | `versus_survival.inc`: 12, `twotowers_manual.c`: 4, `versus_svtail.inc`: 3, `versus_svhud5.inc`: 1, `versus_svvar.inc`: 1 | twotowers/src/twotowers_manual.c:11389 — fallen: up and slowly round, not the ground |
| SVW10 | `TT_VS_OLDSVW10` |  | `versus_survival.inc`: 3 | twotowers/src/versus_survival.inc:2419 — jefes23's log: of 59 "still passive" orcs within 12 u that went AWAY from the hero, |
| U203 |  | yes | `heroes.c`: 6, `options.c`: 1, `split_probe.inc`: 1, `twotowers_manual.c`: 1 | twotowers/src/heroes.c:4015 — 16-bit swizzled (Saruman's: the NV format 2 A1R5G5B5, 3 X1R5G5B5, 4 A4R4G4B4, 5 R5G6B5) |
| U203H | `TT_VS_OLDU203H` | yes | `versus_conquest.inc`: 6, `versus_survival.inc`: 1 | twotowers/src/versus_conquest.inc:4646 — where they went, for the other edge labels |
| U203M | `TT_VS_OLDU203M` | yes | `options.c`: 1 | twotowers/src/options.c:634 — the new maps: Conquest on Amon Hen, Survival on Westfold |
| U203N | `TT_VS_OLDU203N` | yes | `versus_conquest.inc`: 1 | twotowers/src/versus_conquest.inc:8740 — no catapults off Helm's Deep (Amon Hen): a volley |
| U203W | `TT_VS_OLDU203W` | yes | `versus_survival.inc`: 1 | twotowers/src/versus_survival.inc:1414 — an orc dropping through the floor (Westfold) goes back to a hidden spot at once |
| UI9A | `TT_VS_OLDUI9A` | yes | `twotowers_manual.c`: 3 | twotowers/src/twotowers_manual.c:8686 — posted |
| UI11C | `TT_VS_OLDUI11C` | yes | `twotowers_manual.c`: 2 | twotowers/src/twotowers_manual.c:8783 — the line grows: the one up hurries |
| UINT8 |  | yes | `nv2a_d3d11.inc`: 14, `d3d8_states.c`: 3, `d3d8_device.c`: 1 | xboxrecomp-0.12.0/src/kernel/nv2a_d3d11.inc:1094 — (((m & 0x00010000u) ? 1 : 0) \| ((m & 0x00000100u) ? 2 : 0) |
| W2 |  | yes | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:12381 — { for (k = 0; k &lt; W2 * H2; k++) prev[k] = -2; |
| W10HUB | `TT_VS_OLDW10HUB` |  | `versus_conquest.inc`: 3, `versus_survival.inc`: 2, `versus_aim.inc`: 1, `versus_cqmarch.inc`: 1 | twotowers/src/versus_aim.inc:44 — the Uruk graph (28 states) wake from state 10 never stuck: of 131 "still 8 s" CQVIA |
| Y0 |  | yes | `heroes.c`: 1 | twotowers/src/heroes.c:4549 — 512 + X0 + x]; |
| Y1 |  | yes | `twotowers_manual.c`: 1 | twotowers/src/twotowers_manual.c:20207 — Y1 = 0x195; |
| ZONA2 | `TT_VS_OLDZONA2` |  | `versus_zona.inc`: 3 | twotowers/src/versus_zona.inc:15 — from jefes32's playtest log: two cells of slack, falls only below 30 u, and no put-back to a spot more than |
| ZONA3 | `TT_VS_OLDZONA3` |  | `versus_zona.inc`: 2 | twotowers/src/versus_zona.inc:18 — zona_guard kept each fighter in slot (e &gt;&gt; 4) & 127 of 128: two fighters on one slot wiped each other's |
