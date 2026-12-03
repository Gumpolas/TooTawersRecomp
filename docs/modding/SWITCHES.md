# Environment switches (generated)

All the `TT_*` / `RECOMP_*` names the code reads with `getenv` (2502 of them). Set them in a `.bat` before starting the game (`set "TT_VS_SURVIVAL=1"`), or in the shell. They are read once (`tt_env.h`), so set them before the game starts.
*Where*: the first places it is read. *Comment*: the comment on that line or just above it — open the file for the whole story.
*New*: not read anywhere in the port's 2.0.3. Some switches are built at run time (`snprintf(k, ..., "TT_VS_OLD%s", tag)`), see TAGS.md for those.

## Off switches: `=1` brings back the behaviour from before that tag — `TT_VS_OLD*` (380)

| Switch | New | Where | Comment |
|---|---|---|---|
| `TT_VS_OLD1` | new | versus_arena.inc:27 | static void vs_arena_grid(void); static void vs_toggles_log(void); /* (block 6, versus_arena_grid.inc) |
| `TT_VS_OLD10` | new | menus.c:1706, options.c:695, options.c:1483 (+5) | static int s_vs_bots_shown; /* (the level the note shows; 0 none) |
| `TT_VS_OLD10BIG` | new | twotowers_manual.c:8271 | static void vs_say_big(const char *t, uint32_t ms) /* (B10a) a round's notice: big letters (vs10_banner); TT_VS_OLD10BIG: as vs_say |
| `TT_VS_OLD10COL` | new | twotowers_manual.c:20013, versus_ui10.inc:11 | (B10a: P4 light blue, P2's side) |
| `TT_VS_OLD10END` | new | twotowers_manual.c:8139 | (The128ReBits v2, B10b) the end of a match's buttons (versus_end10.inc; the pads and the mouse in menus.c): tt_vs_end_choice * 1 Rematch, 2 Swap sides, 3 Change heroes -- live 1.5 s after the match is won (a blow pressed at the end chooses nothing); * the res… |
| `TT_VS_OLD10FEED` | new | versus_ui10.inc:60, versus_ui10.inc:67 |  |
| `TT_VS_OLD10GRID` | new | options.c:1483 | ---- (The128ReBits v2, B10b) the character select's additions: a Random cell after the heroes (one drawn for the player * choosing); Y (the I key, or a click on its hint at the bottom left) fills the places not chosen with the CPU (the level of * the CPU alre… |
| `TT_VS_OLD10NAMES` | new | versus_ui10.inc:33, versus_ui10.inc:49 |  |
| `TT_VS_OLD10PAUSE` | new | menus.c:1706, options.c:695 | static int s_vs_bots_shown; /* (the level the note shows; 0 none) |
| `TT_VS_OLD10TEXT` | new | options.c:1484 |  |
| `TT_VS_OLD13` | new | options.c:711, twotowers_manual.c:12507, twotowers_manual.c:12507 | (B20: out of the row; TT_VS_4V4=1 brings it back) |
| `TT_VS_OLD14` | new | options.c:879 | (B14) rollback: no Uruk-hai |
| `TT_VS_OLD15` | new | options.c:880 | (B15) rollback: no Uruk archer |
| `TT_VS_OLD17` | new | options.c:881 | (B17) rollback: no Rohirrim |
| `TT_VS_OLD18` | new | options.c:882, options.c:1025 | (B18) rollback: no yard troll |
| `TT_VS_OLD19` | new | menus.c:57, options.c:395, options.c:635 | (B22) Survival, its own mode under Versus: Exit moves down to item 7. TT_VS_OLD22=1 (or OLD21/OLD20, OLD19): not there |
| `TT_VS_OLD2` | new | versus_camera.inc:3 | The128ReBits mod v2: bounded arena camera. OLD2 retains the pre-block camera. |
| `TT_VS_OLD20` | new | menus.c:57, options.c:395, options.c:486 (+9) | (B22) Survival, its own mode under Versus: Exit moves down to item 7. TT_VS_OLD22=1 (or OLD21/OLD20, OLD19): not there |
| `TT_VS_OLD21` | new | menus.c:57, options.c:395, options.c:484 (+2) | (B22) Survival, its own mode under Versus: Exit moves down to item 7. TT_VS_OLD22=1 (or OLD21/OLD20, OLD19): not there |
| `TT_VS_OLD22` | new | menus.c:57, options.c:395, versus_survival.inc:106 | (B22) Survival, its own mode under Versus: Exit moves down to item 7. TT_VS_OLD22=1 (or OLD21/OLD20, OLD19): not there |
| `TT_VS_OLD23` | new | versus_survival.inc:110 | (B23) a playtest: the orcs on your track (the hunt), one thing a wave at most, said plainly, one event a wave at most; * alone, no P2 on the HUD; the camera nearer and lower, as the game's own. TT_VS_OLD23=1: as in B22 |
| `TT_VS_OLD24` | new | twotowers_manual.c:19873, versus_ai5.inc:48, versus_survival.inc:111 | (B23) a playtest: the orcs on your track (the hunt), one thing a wave at most, said plainly, one event a wave at most; * alone, no P2 on the HUD; the camera nearer and lower, as the game's own. TT_VS_OLD23=1: as in B22 |
| `TT_VS_OLD25` | new | versus_survival.inc:113 | (B25) leave all earlier opt-outs intact, including their historical behaviour. |
| `TT_VS_OLD26` | new | versus_survival.inc:3227, versus_survival.inc:4299 |  |
| `TT_VS_OLD28` | new | menus.c:60, options.c:399 | (B28) Conquest, its own mode under Survival: Exit moves down to item 8. TT_VS_OLD28=1: not there |
| `TT_VS_OLD28WALL` | new | versus_survival.inc:8009 | (B28) the closed zones' edge, seen and soft: the wall slides the hero along it (the step kept along the edge, only the * part into the closed zone taken off; INVESTIGACION_BARRERAS_B28.md D) instead of putting him back where he last stood, * and the game's ow… |
| `TT_VS_OLD3` | new | heroes.c:690, versus_combat_probe.inc:5 | static void vs_hit_assist_end(VsCombatProbe *p); static int vs_hit_flag_begin(uint32_t box, uint32_t a); static void vs_hit_flag_end(uint32_t a, int on); /* (hits block 1, versus_hit_assist.inc) |
| `TT_VS_OLD4` | new | versus_arrow.inc:8 |  |
| `TT_VS_OLD47` |  | twotowers_manual.c:11639, twotowers_manual.c:11651 | (2.0.1) dead (47) and held there: as from lying -- the block mask cleared, its time 0, INP_RESSURECT. A test: |
| `TT_VS_OLD5` | new | versus_ai5.inc:46 |  |
| `TT_VS_OLD6` | new | versus_arena.inc:67, versus_arena.inc:67 | (block 6) |
| `TT_VS_OLD7` | new | options.c:641 | (The128ReBits v2, block 7) the map selector: Random, an arena of the mode drawn at the start ([Versus] arena_random=1), * and the arenas' pictures (vg_draw_gallery). TT_VS_OLD7=1: the arena row as before (the name only, no Random) |
| `TT_VS_OLD8` | new | options.c:719 |  |
| `TT_VS_OLD9` | new | versus_ai9.inc:29 |  |
| `TT_VS_OLDAIM` |  | twotowers_manual.c:6917 | (1.9.7) not while he draws his bow (LT): then the game's own aim pick (0x5A150, the stick and his heading) locks him * onto the other or onto nothing, as on an enemy -- a shot counts only with that lock (tt_vs_shot_launched): before, * the lock was kept on th… |
| `TT_VS_OLDAIM4` |  | twotowers_manual.c:8379, twotowers_manual.c:8409 | (2.0.1) and he faces him: within TT_VS_SHOTCONE (35) degrees -- a lock kept from before hit from any way he faced |
| `TT_VS_OLDAMONCAM` | new | twotowers_manual.c:10736 |  |
| `TT_VS_OLDBACK` |  | twotowers_manual.c:9422, twotowers_manual.c:9434, twotowers_manual.c:19187 | (2.0.1: by number -- his teammate, 1 and 3, 2 and 4) |
| `TT_VS_OLDBAL` | new | twotowers_manual.c:9157 |  |
| `TT_VS_OLDBOT` | new | twotowers_manual.c:5176 |  |
| `TT_VS_OLDC2G` | new | twotowers_manual.c:4961, twotowers_manual.c:4967 | else if (now &gt;= c-&gt;fire_until) { /* (C2g) he kept up: an archer 5 or more off shoots from there, not the sword |
| `TT_VS_OLDC2H` | new | twotowers_manual.c:19413 | (C2h) the CPU's count: every player in the match -- vs_nslots() is 2 up to four (2.0.1's Versus runs 3-4) |
| `TT_VS_OLDC2I` | new | versus_ai5.inc:232, versus_ai5.inc:236 | (C2i: two players too -- the lock on his twin) |
| `TT_VS_OLDC2J` | new | twotowers_manual.c:19484 |  |
| `TT_VS_OLDC2K` | new | twotowers_manual.c:5495 | (C2k) Versus players 5-8 (slots 3-6): the game reads 4 ports, so slots 3 and up share port 4's (port 3) record -- each * his own copy, put in place with his slot (coop_slot_set) and once more for each in the poll (c2k_poll_extra, as B12's * vs8_poll_extra). T… |
| `TT_VS_OLDC2K4` | new | twotowers_manual.c:18555 |  |
| `TT_VS_OLDC33A` | new | versus_conquest.inc:5544 | (C33A) |
| `TT_VS_OLDC33C` | new | versus_conquest.inc:4208 |  |
| `TT_VS_OLDC33E` | new | versus_conquest.inc:2612, versus_conquest.inc:3038 | (C33E) the campaign's start |
| `TT_VS_OLDC34A` | new | versus_conquest.inc:3239 | (C34A) also with the spawn menu |
| `TT_VS_OLDC34F` | new | versus_survival.inc:2989, versus_survival.inc:3003 | (C34F) too far to swing: walk in |
| `TT_VS_OLDC34R` | new | versus_conquest.inc:1947 |  |
| `TT_VS_OLDC35D` | new | versus_conquest.inc:1660, versus_conquest.inc:1687, versus_conquest.inc:7461 (+2) | (C35D) was x0.35 |
| `TT_VS_OLDC36L` | new | lang.c:426 |  |
| `TT_VS_OLDC3B` | new | twotowers_manual.c:20093 |  |
| `TT_VS_OLDC5R` | new | versus_arena.inc:253 | { /* (C5r) outside the arena and no nearer for 4 s: held behind something, the pull below undone each frame -- back to a * curated point (FFA8 on Amon Hen: a CPU a minute or more at one spot past the edge). TT_VS_OLDC5R=1: never |
| `TT_VS_OLDC6E` | new | versus_survival.inc:4348 | static int c6e_any; /* (C6E) the shop opened with BACK, away from its spots |
| `TT_VS_OLDC6S` | new | options.c:1062, versus_conquest.inc:1392 | (C6S) the sides by map: the good one and the evil one each level is about. TT_VS_OLDC6S=1: no factions |
| `TT_VS_OLDC6V` | new | versus_voices_c6.inc:65 |  |
| `TT_VS_OLDCQ10A` | new | versus_conquest.inc:6636 | (CQ10A) spotting: D-pad right marks the foes ahead for 10 s -- they take more, and slain they pay |
| `TT_VS_OLDCQ10B` | new | versus_conquest.inc:6509 | (CQ10B) "follow me": D-pad left, the allied soldiers near player 1 escort him for 25 s |
| `TT_VS_OLDCQ10D` | new | versus_conquest.inc:6070 |  |
| `TT_VS_OLDCQ10E` | new | versus_conquest.inc:6376 | (CQ10E) the messenger: an allied soldier runs for a point not his -- see him there |
| `TT_VS_OLDCQ10F` | new | versus_conquest.inc:6254 |  |
| `TT_VS_OLDCQ10G` | new | versus_conquest.inc:6062 | static int cqdir_wait(uint32_t now, int self) /* 1: hold this start back; self 1 pennant, 2 messenger, 0 other, -1 objective (no spacing) |
| `TT_VS_OLDCQ10H` | new | versus_conquest.inc:6301, versus_conquest.inc:8452, versus_conquest.inc:8453 | (CQ10H) ours spare our own |
| `TT_VS_OLDCQ10I` | new | versus_conquest.inc:9227 | (CQ10I) to the fight: 12 s with no foe within 25 u -- a mark on the nearest fight |
| `TT_VS_OLDCQ10J` | new | versus_conquest.inc:9245 |  |
| `TT_VS_OLDCQ10L` | new | versus_conquest.inc:7662 |  |
| `TT_VS_OLDCQ10M` | new | versus_conquest.inc:8454 | (CQ10M) |
| `TT_VS_OLDCQ10N` | new | versus_conquest.inc:7758, versus_conquest.inc:8455 | (CQ10N) |
| `TT_VS_OLDCQ10O` | new | versus_conquest.inc:7853 |  |
| `TT_VS_OLDCQ10P` | new | versus_conquest.inc:7954, versus_conquest.inc:8456 | (CQ10P) |
| `TT_VS_OLDCQ10Q` | new | versus_conquest.inc:7327 |  |
| `TT_VS_OLDCQ10R` | new | versus_conquest.inc:8090, versus_conquest.inc:8457 | (CQ10R) |
| `TT_VS_OLDCQ10S` | new | versus_conquest.inc:8147, versus_conquest.inc:8458 | (CQ10S) |
| `TT_VS_OLDCQ10T` | new | versus_conquest.inc:8193 |  |
| `TT_VS_OLDCQ10U` | new | versus_conquest.inc:8217 |  |
| `TT_VS_OLDCQ10V` | new | versus_conquest.inc:5881, versus_conquest.inc:8459 | (CQ10V) the kill milestones |
| `TT_VS_OLDCQ10W` | new | versus_conquest.inc:5885, versus_conquest.inc:8185, versus_conquest.inc:8209 (+1) | (gold; CQ10W forced) |
| `TT_VS_OLDCQ10X` | new | versus_conquest.inc:4944, versus_conquest.inc:5142 | (CQ10X forced) |
| `TT_VS_OLDCQ10Y` | new | versus_conquest.inc:9067 | (CQ10Y) the grade |
| `TT_VS_OLDCQ10Z` | new | versus_conquest.inc:8245 |  |
| `TT_VS_OLDCQ11A` | new | versus_conquest.inc:8266, versus_conquest.inc:8275 |  |
| `TT_VS_OLDCQ11B` | new | versus_conquest.inc:8281, versus_conquest.inc:8309 |  |
| `TT_VS_OLDCQ11C` | new | versus_conquest.inc:8324 |  |
| `TT_VS_OLDCQ11D` | new | versus_conquest.inc:8546, versus_conquest.inc:8565, versus_conquest.inc:8578 |  |
| `TT_VS_OLDCQ11E` | new | versus_conquest.inc:8584 |  |
| `TT_VS_OLDCQ11F` | new | versus_conquest.inc:8600 | (CQ11F) the bow (as SV's F11C): a kill 7 u off within 3 s of an arrow loosed is the bow's; 3, 6, 9... in a row pay arrows and a ticket (a merit at 6, 12...); a bow kill 20 u off is a long shot (45 s apart) |
| `TT_VS_OLDCQ11G` | new | versus_conquest.inc:8648 |  |
| `TT_VS_OLDCQ11H` | new | versus_conquest.inc:8670 | (CQ11H) the sweep (as SV's F11E): 3 or more enemy soldiers player 1's own blows land on, 6 u or nearer, within 0.4 s of the first; 4 or more pay a ticket (30 s apart) |
| `TT_VS_OLDCQ11I` | new | versus_conquest.inc:8703 |  |
| `TT_VS_OLDCQ11J` | new | versus_conquest.inc:8722 |  |
| `TT_VS_OLDCQ11K` | new | versus_conquest.inc:1704, versus_conquest.inc:8748 |  |
| `TT_VS_OLDCQ11L` | new | versus_conquest.inc:8771 |  |
| `TT_VS_OLDCQ11M` | new | versus_conquest.inc:8800 |  |
| `TT_VS_OLDCQ11N` | new | versus_conquest.inc:8825 |  |
| `TT_VS_OLDCQ11O` | new | versus_conquest.inc:8847 |  |
| `TT_VS_OLDCQ11P` | new | versus_conquest.inc:8876 |  |
| `TT_VS_OLDCQ11Q` | new | versus_conquest.inc:8907 |  |
| `TT_VS_OLDCQ11R` | new | versus_conquest.inc:8932 |  |
| `TT_VS_OLDCQ11S` | new | versus_conquest.inc:8964 |  |
| `TT_VS_OLDCQ11T` | new | versus_conquest.inc:8986 |  |
| `TT_VS_OLDCQ11U` | new | versus_conquest.inc:9012 |  |
| `TT_VS_OLDCQ12A` | new | versus_conquest.inc:5099 | (FIN11S, CQ12A: same level only) |
| `TT_VS_OLDCQ12E01` | new | versus_conquest.inc:2880 | { /* (CQ12E01) a Rohan P1 off the walk (the Breached Wall's stair): moved as an Isengard one |
| `TT_VS_OLDCQ12E02` | new | twotowers_manual.c:10661 | (CQ12E02) Conquest: an eye under the ground or behind the slope |
| `TT_VS_OLDCQ12E03` | new | versus_conquest.inc:4469, versus_conquest.inc:4470 | (C7H3) the enemy: two of three attack |
| `TT_VS_OLDCQ12E04` | new | twotowers_manual.c:12553 | (CQ12E04) Conquest: the chest |
| `TT_VS_OLDCQ12E11` | new | menus.c:1716 | (CQ12E11) the game's language, lines that fit |
| `TT_VS_OLDCQ12E9` | new | versus_conquest.inc:2917 | (CQ12E9) |
| `TT_VS_OLDCQ12L` | new | versus_conquest.inc:5294 |  |
| `TT_VS_OLDCQ12P` | new | twotowers_manual.c:5761, twotowers_manual.c:5774, twotowers_manual.c:5780 (+1) | (CQ12P) |
| `TT_VS_OLDCQ13H` | new | versus_conquest.inc:7460 |  |
| `TT_VS_OLDCQ13N` | new | versus_conquest.inc:1501 | (CQ13N) fewer Conquest notices: the ones that tell nothing new or change nothing go quiet; the effects stay. TT_VS_OLDCQ13N=1 all as before |
| `TT_VS_OLDCQ13T` | new | versus_conquest.inc:2972, versus_conquest.inc:2990 | CQ14A: the native dead/inactive bits can flicker with HP left. Preserve a living AI actor's ledger entry until its health actually reaches zero. |
| `TT_VS_OLDCQ14A` | new | versus_conquest.inc:2972 | CQ14A: the native dead/inactive bits can flicker with HP left. Preserve a living AI actor's ledger entry until its health actually reaches zero. |
| `TT_VS_OLDCQ14AA` | new | versus_conquest.inc:4934 |  |
| `TT_VS_OLDCQ14AB` | new | versus_conquest.inc:2731 |  |
| `TT_VS_OLDCQ14AC` | new | twotowers_manual.c:4762 | static uint32_t sb_t[2]; static int sb_on[2]; int k2 = me & 1; extern int tt_vs_sv_solo(void); int solo = tt_vs_sv_solo(); /* (B20) alone: no partner |
| `TT_VS_OLDCQ14AD` | new | versus_ai5.inc:99 |  |
| `TT_VS_OLDCQ14AE` | new | versus_conquest.inc:4438 |  |
| `TT_VS_OLDCQ14AF` | new | versus_conquest.inc:4859 |  |
| `TT_VS_OLDCQ14AG` | new | versus_conquest.inc:4837 |  |
| `TT_VS_OLDCQ14B` | new | twotowers_manual.c:17330 |  |
| `TT_VS_OLDCQ14C` | new | versus_conquest.inc:8781 |  |
| `TT_VS_OLDCQ14D` | new | versus_conquest.inc:3167 |  |
| `TT_VS_OLDCQ14E` | new | versus_conquest.inc:2112 |  |
| `TT_VS_OLDCQ14F` | new | versus_conquest.inc:2098 |  |
| `TT_VS_OLDCQ14G` | new | versus_conquest.inc:7528 |  |
| `TT_VS_OLDCQ14H` | new | versus_conquest.inc:7235 |  |
| `TT_VS_OLDCQ14I` | new | versus_conquest.inc:2855 | cqs_surge_until = now; /* (C7H4) |
| `TT_VS_OLDCQ14J` | new | versus_conquest.inc:7352 |  |
| `TT_VS_OLDCQ14K` | new | versus_conquest.inc:3813 |  |
| `TT_VS_OLDCQ14L` | new | versus_conquest.inc:9156 |  |
| `TT_VS_OLDCQ14M` | new | versus_conquest.inc:3173 | Lower-priority notices wait out the ordinary HUD queue. Captures enter it right away, as they did before CQ14D. |
| `TT_VS_OLDCQ14N` | new | versus_conquest.inc:4299 |  |
| `TT_VS_OLDCQ14O` | new | versus_conquest.inc:4243, versus_conquest.inc:4244 | (IA1) every Conquest, not only the simple one |
| `TT_VS_OLDCQ14P` | new | twotowers_manual.c:4633 |  |
| `TT_VS_OLDCQ14Q` | new | versus_survival.inc:3020 | A target already within swing range and actively fighting is expected to stop advancing. Do not restart its engagement. |
| `TT_VS_OLDCQ14R` | new | twotowers_manual.c:4820 | (v2, AI) contact counts only where a blow reaches: 3-4 players, the judge's reach (vs4_reach) and his body; two, its own * reach and a little (the big ones' bodies more). A playtest log had it at 6-7 units: a tree, or two CPUs holding off * each other, and bo… |
| `TT_VS_OLDCQ14S` | new | twotowers_manual.c:3613 |  |
| `TT_VS_OLDCQ14T` | new | versus_conquest_b48_nav.inc:1107 |  |
| `TT_VS_OLDCQ14U` | new | twotowers_manual.c:18558 | if (old_ \|\| !at_ \|\| t_ != at_) { v_ = tt_vs_n(); at_ = t_ ? t_ : 1; } /* (C2k4) once a tick: coop_nx() calls this thousands of times a frame |
| `TT_VS_OLDCQ14V` | new | twotowers_manual.c:4201 |  |
| `TT_VS_OLDCQ14W` | new | versus_survival.inc:2913 |  |
| `TT_VS_OLDCQ14X` | new | twotowers_manual.c:7406, twotowers_manual.c:7552 |  |
| `TT_VS_OLDCQ14Y` | new | twotowers_manual.c:4633 |  |
| `TT_VS_OLDCQ14Z` | new | twotowers_manual.c:4824 |  |
| `TT_VS_OLDCQ20` | new | twotowers_manual.c:10067 | (CQ20) Conquest: no 3-2-1, 0.5 s to land |
| `TT_VS_OLDCQ28` | new | versus_conquest.inc:3686 | (CQ28) who is bleeding tickets, blinking |
| `TT_VS_OLDCQ30` | new | twotowers_manual.c:10743 | (CQ30) every map |
| `TT_VS_OLDCQ32` | new | versus_conquest.inc:3422 | (CQ32) one of his side's points: only enemies on it |
| `TT_VS_OLDCQ9A` | new | versus_conquest.inc:5855 |  |
| `TT_VS_OLDCQ9B` | new | versus_conquest.inc:7331 |  |
| `TT_VS_OLDCQ9C` | new | versus_conquest.inc:8380 |  |
| `TT_VS_OLDCQ9D` | new | versus_conquest.inc:9147 |  |
| `TT_VS_OLDCQ9E` | new | versus_conquest.inc:9291 |  |
| `TT_VS_OLDCQ9F` | new | versus_conquest.inc:8443, versus_conquest.inc:9136 |  |
| `TT_VS_OLDCQ9G` | new | versus_conquest.inc:9090 |  |
| `TT_VS_OLDCQ9H` | new | versus_conquest.inc:9636 |  |
| `TT_VS_OLDCQ9I` | new | versus_conquest.inc:9571 |  |
| `TT_VS_OLDCQ9J` | new | versus_conquest.inc:9517 |  |
| `TT_VS_OLDCQ9K` | new | versus_conquest.inc:7321 | (CQ9K) player 1's foes as cq_soldier's side (0 = villain soldiers, 1 = allies) |
| `TT_VS_OLDCQ9L` | new | versus_conquest.inc:8439, versus_conquest.inc:9417 | static int cq9l_mine; static uint32_t cq9l_epoch; /* (CQ9L2) the crates taken (defined with CQ9L) |
| `TT_VS_OLDCQ9M` | new | versus_conquest.inc:7159 | (CQ9M) the blitz: player 1's captures in a chain |
| `TT_VS_OLDCQ9N` | new | versus_conquest.inc:8343 | (CQ9N) the war cry: player 1's third kill in a row heals his soldiers near and fires them up |
| `TT_VS_OLDCQ9O` | new | versus_conquest.inc:5902 | (CQ9O) the dawn: once a match, a side far behind gets its help |
| `TT_VS_OLDCQ9P` | new | versus_conquest.inc:1369, versus_conquest.inc:5933 | (CQ9P) the spawn screen: where player 1 comes back |
| `TT_VS_OLDCQ9Q` | new | versus_conquest.inc:3810 |  |
| `TT_VS_OLDCQ9R` | new | versus_conquest.inc:9387 | static uint32_t el; char t[56]; uint32_t p1 = coop_first_char, now = coop_now(), col = 0xFF3030FFu; /* (red, ABGR) |
| `TT_VS_OLDCQ9S` | new | versus_conquest.inc:1507 | static int cq9s_rate(int n) /* (CQ9S) an uncontested capture's step a second, by the men on the point |
| `TT_VS_OLDCQ9T` | new | versus_conquest.inc:7072 |  |
| `TT_VS_OLDCQ9U` | new | versus_conquest.inc:6993 |  |
| `TT_VS_OLDCQ9V` | new | versus_conquest.inc:6951 | (CQ9V) overtime: time up, player 1's side not winning, he on a point not his -- it goes on while he holds there |
| `TT_VS_OLDCQ9W` | new | versus_conquest.inc:6891 | (CQ9W) the forge: the middle point of three or more; its holder hits 20 % harder |
| `TT_VS_OLDCQ9X` | new | versus_conquest.inc:6838 | (CQ9X) wanted: 6 in a row puts a price on player 1's head for 30 s |
| `TT_VS_OLDCQ9Y` | new | versus_conquest.inc:6756 | (CQ9Y) Kill Confirmed: player 1's kills leave a token to pick up; the enemy denies it by stepping on it |
| `TT_VS_OLDCQ9Z` | new | versus_conquest.inc:6005 | (CQ9Z) where a blow on player 1 came from: a red mark at the side of the screen, the foe out of sight |
| `TT_VS_OLDCQX` | new | heroes.c:4999, options.c:1070, twotowers_manual.c:5959 | (CQX, 2026-12-01: Amon Hen made from scratch is Rohan against Isengard) |
| `TT_VS_OLDCQX3` | new | versus_conquest.inc:1555 | (CQX3) Amon Hen CQX: the three middle points (the old B, C, D, now A, B, C), the same walk from both bases. TT_VS_OLDCQX3: five |
| `TT_VS_OLDCQXD` | new | versus_conquest.inc:4237 |  |
| `TT_VS_OLDCQXD2` | new | versus_conquest.inc:5528 | (CQXD2) stuck twice: the chase walks where the march does not |
| `TT_VS_OLDCQXDEF` | new | versus_conquest.inc:5469 | (CQXDEF) nobody defended: a point of ours with foes on it still counted as ours, so all |
| `TT_VS_OLDCQXDEF2` | new | versus_conquest.inc:5480 | (CQXDEF2) one at 119-121 u went A, B, A, B |
| `TT_VS_OLDCQXE` | new | versus_conquest.inc:1690 | { extern int tt_cqx_on(void); /* (CQXE) Amon Hen CQX: soldier against soldier, both sides hit alike (the edge left * 30-hit Rohan against 125-hit Uruk-hai); blows on player 1 keep it. TT_VS_OLDCQXE: as before |
| `TT_VS_OLDCQXF` | new | versus_conquest.inc:5352 | { /* (CQX)(CQXF) Amon Hen's soldiers start in the level's holding place under the map (z -212) and fall: every frame, * one below z -100 goes to his own side's base (C7H4's rescue put them at the nearest node: Rohan's base) |
| `TT_VS_OLDCQXF2` | new | versus_conquest.inc:5362 | (CQXF2) set as a hero is set (SetPosition and every copy) and his fall stopped: |
| `TT_VS_OLDCQXH` | new | versus_conquest.inc:5498 | (CQXH) all three flags ours: the hunt of a foe 400 u off went |
| `TT_VS_OLDCQXJ` | new | versus_conquest.inc:4141, versus_conquest.inc:5578 | (CQXJ) already there |
| `TT_VS_OLDCQXK` | new | versus_conquest.inc:5444 | (CQXK) a foe at hand: never a march to the flag over the chase (it cancelled it in the |
| `TT_VS_OLDCQXM` | new | options.c:510 | static int vs_cqxm_on(void) /* (CQXM) Army size for non-classic Conquest. |
| `TT_VS_OLDCQXP` | new | versus_conquest.inc:5411 | (CQXP) a live soldier |
| `TT_VS_OLDCQXPM2` | new | twotowers_manual.c:9283 | (CQXPM2) keep it only when his cell is walkable on it: inside its box but off its cells (Amon Hen's Rohan base pit, * pathmap 7, holds node 16 in its box) the engine pulled a soldier put there straight back onto it; TT_VS_OLDCQXPM2=1 |
| `TT_VS_OLDCQXPUT` | new | versus_survival.inc:1037 | (CQXPUT) and the other copies of his place, as vs_set_position writes them: a Rohan soldier |
| `TT_VS_OLDCQXQ` | new | twotowers_manual.c:6066 |  |
| `TT_VS_OLDCQXR` | new | versus_conquest.inc:1908 | (CQXR) Amon Hen CQX: a soldier comes back at his own side's base, spread around it, out of sight when it can (the * respawns at the front, around player 1 or by the points stood in pits and on rocks: 60 % still against 20 % for * the first life, walked from t… |
| `TT_VS_OLDCQXR2` | new | versus_conquest.inc:1911 | (CQXR2) Rohan's base never passed (0 of 20): a low ray, and the base itself at last |
| `TT_VS_OLDCQXW` | new | versus_conquest.inc:5589 | (CQXW) after a fight the brain idles (0/1/2) and input 21 keeps it there; it ignored the march. Clear 21, then 22 (0-&gt;1) and 6 (1/2-&gt;hub 8) |
| `TT_VS_OLDCQXW10` | new | versus_conquest.inc:5598 |  |
| `TT_VS_OLDCQXWPN` | new | twotowers_manual.c:16809 | (C34W) a Rohan soldier: the Rohirrim's sword |
| `TT_VS_OLDCQXZ` | new | versus_conquest.inc:5119, versus_conquest.inc:5512, versus_conquest.inc:5540 | (CQXZ) the CQX director walks them; still on a flag is taking it |
| `TT_VS_OLDCQXZ2` | new | versus_conquest.inc:5540 | (CQXZ) 40 s stuck: even in sight. (CQXZ2) 12 s: there every order dies at once (no path from that spot), it never walks out |
| `TT_VS_OLDCQXZ3` | new | versus_conquest.inc:5561 | (CQXZ3) stuck by the point itself (its nearest node is the point's): |
| `TT_VS_OLDF10A` | new | versus_survival.inc:5744 |  |
| `TT_VS_OLDF10B` | new | versus_survival.inc:6385 |  |
| `TT_VS_OLDF10D` | new | versus_survival.inc:6471 | (F10D) the named nemesis (Shadow of Mordor): the orc you did not avenge comes back, stronger each time he wins |
| `TT_VS_OLDF10E` | new | versus_survival.inc:6621 | static float sv10e_p[3]; static uint32_t sv10e_out; /* (F10F) where to hold, since when out of it |
| `TT_VS_OLDF10F` | new | versus_survival.inc:6622 | static float sv10e_p[3]; static uint32_t sv10e_out; /* (F10F) where to hold, since when out of it |
| `TT_VS_OLDF10G` | new | versus_survival.inc:4441 | (F10G) the event director: a few specials a wave, 8 s apart |
| `TT_VS_OLDF10H` | new | versus_survival.inc:9075, versus_survival.inc:9149 | (F10H) the F10 feats |
| `TT_VS_OLDF10J` | new | versus_survival.inc:5855, versus_survival.inc:9079 | (F10J) |
| `TT_VS_OLDF10K` | new | versus_survival.inc:1488 | (F10K) late, one a wave |
| `TT_VS_OLDF10L` | new | versus_survival.inc:6001 |  |
| `TT_VS_OLDF10M` | new | versus_survival.inc:9080, versus_survival.inc:9081 | (F10M) F10L |
| `TT_VS_OLDF10N` | new | versus_survival.inc:6088 |  |
| `TT_VS_OLDF10O` | new | versus_survival.inc:6288, versus_survival.inc:9082 | (F10O) |
| `TT_VS_OLDF10P` | new | versus_survival.inc:78 |  |
| `TT_VS_OLDF10Q` | new | versus_survival.inc:1435 |  |
| `TT_VS_OLDF10R` | new | versus_survival.inc:4991 |  |
| `TT_VS_OLDF10S` | new | versus_survival.inc:6182, versus_survival.inc:9083 | (F10S) |
| `TT_VS_OLDF10T` | new | versus_survival.inc:6248, versus_survival.inc:9084 | (F10T) |
| `TT_VS_OLDF10U` | new | versus_survival.inc:645 | (F10U) the record, live |
| `TT_VS_OLDF10V` | new | versus_survival.inc:6262, versus_survival.inc:9085 | (F10V) |
| `TT_VS_OLDF10W` | new | versus_survival.inc:6274 |  |
| `TT_VS_OLDF10X` | new | versus_survival.inc:9134 | (F10X) the grade |
| `TT_VS_OLDF10Y` | new | versus_survival.inc:9103 |  |
| `TT_VS_OLDF10Z` | new | versus_survival.inc:8705 |  |
| `TT_VS_OLDF11A` | new | versus_survival.inc:8128, versus_survival.inc:8138, versus_survival.inc:9151 | (F11A) |
| `TT_VS_OLDF11B` | new | versus_survival.inc:8151, versus_survival.inc:8162, versus_survival.inc:9152 | (F11B) |
| `TT_VS_OLDF11C` | new | versus_survival.inc:8180, versus_survival.inc:9153 | (F11C) the bow: a kill 7 u off within 3 s of an arrow loosed is the bow's; 3, 6, 9... in a row (no blade kill between) pay points and 2 arrows back; one bow kill 20 u off a wave is a long shot |
| `TT_VS_OLDF11D` | new | versus_survival.inc:8231, versus_survival.inc:9154 | (F11D) the flank: a hero's first blow on an orc still whole, struck from behind (its back to him, 6 u or nearer), lands twice and pays 40 |
| `TT_VS_OLDF11E` | new | versus_survival.inc:8270, versus_survival.inc:9155 | (F11E) the sweep: 3 or more orcs a hero strikes or slays 6 u or nearer within 0.4 s of the first |
| `TT_VS_OLDF11F` | new | versus_survival.inc:8312, versus_survival.inc:9156 | (F11F) adrenaline: a hero at a quarter of his health or less strikes half again as hard |
| `TT_VS_OLDF11G` | new | versus_survival.inc:8342, versus_survival.inc:9157 | (F11G) the counter: the orc that has just struck a hero, struck back by him within 1.5 s, takes the blow twice |
| `TT_VS_OLDF11H` | new | versus_survival.inc:8377, versus_survival.inc:9158 | (F11H) the finishing blow: a hero's blow that leaves an orc at 15 % of its health or less finishes it |
| `TT_VS_OLDF11I` | new | versus_survival.inc:8409, versus_survival.inc:9159 | (F11I) the clean rhythm: every 8th blow a hero lands in a row without losing health lands twice |
| `TT_VS_OLDF11J` | new | versus_survival.inc:8446, versus_survival.inc:9160 | (F11J) the last one standing (coop): while his partner is down, a hero strikes half again as hard |
| `TT_VS_OLDF11K` | new | versus_survival.inc:8476, versus_survival.inc:9161 | (F11K) |
| `TT_VS_OLDF11L` | new | versus_survival.inc:8506, versus_survival.inc:9162 | (F11L) |
| `TT_VS_OLDF11M` | new | versus_survival.inc:8538 |  |
| `TT_VS_OLDF11N` | new | versus_survival.inc:8557, versus_survival.inc:9163 | (F11N) |
| `TT_VS_OLDF11O` | new | versus_survival.inc:8588 |  |
| `TT_VS_OLDF11P` | new | versus_survival.inc:8621 |  |
| `TT_VS_OLDF11Q` | new | versus_survival.inc:8646, versus_survival.inc:9164 | (F11S) grit |
| `TT_VS_OLDF11R` | new | versus_survival.inc:8677, versus_survival.inc:9165 | (F11S) covering fire |
| `TT_VS_OLDF11S` | new | versus_survival.inc:9164, versus_survival.inc:9165 | (F11S) grit |
| `TT_VS_OLDF1A` | new | versus_conquest.inc:2598, versus_conquest.inc:2599, versus_conquest.inc:4575 (+1) | if (cq7h_on()) { /* (C7H2) Amon Hen: a short ray around the spawn center |
| `TT_VS_OLDF1W` | new | versus_conquest.inc:2839 | (F1W) points and bases on walkable ground |
| `TT_VS_OLDF1X` | new | versus_conquest.inc:2167, versus_conquest.inc:3083, versus_conquest.inc:4396 | (F1X) |
| `TT_VS_OLDF1Y` | new | versus_conquest.inc:2104, versus_conquest.inc:2667, versus_conquest_b48_nav.inc:1233 | memcpy(v, q, sizeof v); v[2] += 0.5f; /* (F1Y) the spread spot not in view either |
| `TT_VS_OLDF4B` | new | versus_survival.inc:3990 | Only a mature life owned by this ledger may clear corpse retirement. * Never revive an actor still present in a native spawner ready list. |
| `TT_VS_OLDF4C` | new | versus_survival.inc:2979 | (F4C) circling close (native turn-taking): into attack mode, a few at a time |
| `TT_VS_OLDF4D` | new | versus_survival.inc:398 | (F4D) the 5.4 curve in normal play |
| `TT_VS_OLDF4E` | new | versus_survival.inc:2904, versus_survival.inc:2981, versus_survival.inc:3907 | (F4E) state 4: attacking |
| `TT_VS_OLDF4F` | new | versus_survival.inc:405, versus_survival.inc:2981 | (F4F) quick until 6 are up (was 3) |
| `TT_VS_OLDF4G` | new | versus_survival.inc:3054 | { /* (F4G) the blow's reach and cadence; circling far off: the walk order too |
| `TT_VS_OLDF4H` | new | versus_survival.inc:3523 |  |
| `TT_VS_OLDF4I` | new | versus_survival.inc:2049, versus_survival.inc:3893, versus_survival.inc:9055 | (F4I) 8 + 4R: rounds 1-4 a little longer |
| `TT_VS_OLDF4J` | new | versus_survival.inc:3385 | (F4J) spawn spots whose orc got stuck, banned for 45 s |
| `TT_VS_OLDF4K` | new | versus_survival.inc:9019 | (F4K) the round's slow tail |
| `TT_VS_OLDF4L` | new | versus_survival.inc:3058 | (F4L) any state, not only circling |
| `TT_VS_OLDF4M` | new | versus_survival.inc:7451 |  |
| `TT_VS_OLDF8A` | new | versus_survival.inc:1948 | (F8A) alone: every kill is P1's |
| `TT_VS_OLDF8B` | new | versus_survival.inc:2770, versus_survival.inc:8991 | (F8B) the lives left, said |
| `TT_VS_OLDF8C` | new | versus_sv_bloque3.inc:172 | { /* (F8C) the 6 nearest within 18 u, not the first 6 of the ledger |
| `TT_VS_OLDF8D` | new | versus_survival.inc:7214, versus_survival.inc:7392 | char f8d[48]; /* (F8D) how many points are missing |
| `TT_VS_OLDF8E` | new | versus_survival.inc:404, versus_survival.inc:2352, versus_survival.inc:3301 (+3) | (F8E) the ambush: they pour in |
| `TT_VS_OLDF8F` | new | versus_survival.inc:7273 | sv_wave, sv_need &gt; sv_kills ? sv_need - sv_kills : 0, (int)sv30_points); /* (C6E: the points shown; an extra argument unused before) |
| `TT_VS_OLDF8G` | new | versus_survival.inc:4408, versus_survival.inc:7205 | (F8G) the newest zone pays x1.5 |
| `TT_VS_OLDF8H` | new | versus_survival.inc:4415, versus_survival.inc:4429, versus_survival.inc:7338 | (F8H) add up the gains that come close together |
| `TT_VS_OLDF8I` | new | versus_survival.inc:9060 | static const char *sv8i(const char *en, const char *es) /* (F8I) the panel in the game's language |
| `TT_VS_OLDF8J` | new | versus_survival.inc:1743 | (F8J) an element colour is ABGR; TT_VS_OLDF8J=1: the old (red and blue swapped) value |
| `TT_VS_OLDF9A` | new | versus_survival.inc:1368 | (F9A) Black Ops' power-ups: the loot on the ground, taken by stepping on it; new kinds. TT_VS_OLDF9A=1: off |
| `TT_VS_OLDF9B` | new | versus_survival.inc:4438 | static int sv9b_chain[2], sv9b_kind, sv9b_ready, sv9b_state, sv9b_goal, sv9b_ri, sv9b_best; /* state: 0 running, 1 done, 2 failed |
| `TT_VS_OLDF9C` | new | versus_survival.inc:1321, versus_survival.inc:1392 | (F9C) BO: points for the revive |
| `TT_VS_OLDF9D` | new | versus_survival.inc:1395 | static int sv9d_sharp, sv9d_carriers; /* (F9D) the blade's level (player 1), carriers slain |
| `TT_VS_OLDF9E` | new | versus_survival.inc:1399 | static void sv9e_frame(uint32_t now); /* (F9E) |
| `TT_VS_OLDF9F` | new | versus_survival.inc:4984 | static int sv10r_blk[SV_MAXF], sv10r_broke; /* (F10R) the shield: blows blocked; shields broken |
| `TT_VS_OLDF9G` | new | versus_survival.inc:5072 |  |
| `TT_VS_OLDF9H` | new | versus_survival.inc:9146 |  |
| `TT_VS_OLDF9I` | new | versus_survival.inc:5163 | (F9I) the nemesis |
| `TT_VS_OLDF9J` | new | versus_survival.inc:5239 |  |
| `TT_VS_OLDF9K` | new | versus_survival.inc:5290, versus_survival.inc:8967, versus_survival.inc:9113 | (F9K) |
| `TT_VS_OLDF9K2` | new | versus_survival.inc:5291, versus_survival.inc:5336 | (F9K2) up, they stay |
| `TT_VS_OLDF9L` | new | versus_survival.inc:5499 |  |
| `TT_VS_OLDF9M` | new | versus_survival.inc:6904 | (F9M) the banner bearer |
| `TT_VS_OLDF9N` | new | versus_survival.inc:5381, versus_survival.inc:9147 | (F9N2) the pacts, the banners |
| `TT_VS_OLDF9O` | new | versus_survival.inc:2828 |  |
| `TT_VS_OLDF9P` | new | versus_survival.inc:9065 |  |
| `TT_VS_OLDF9Q` | new | versus_survival.inc:1976, versus_survival.inc:1986 | (F9Q) |
| `TT_VS_OLDF9R` | new | versus_survival.inc:1487, versus_survival.inc:1636 | (F9R) |
| `TT_VS_OLDF9S` | new | versus_survival.inc:1493 | if (k == SV9_BLESS) { /* (F9S) late, and something left to give |
| `TT_VS_OLDF9T` | new | versus_survival.inc:1490, versus_survival.inc:4703 | if (k == SV9_FAIR) /* (F9T) the box for sale, from the 3rd wave, one fair at a time |
| `TT_VS_OLDF9U` | new | versus_survival.inc:5547 | (F9U) the Phial of Galadriel (Cold War's field upgrade): player 1's kills fill it, D-pad down spends it |
| `TT_VS_OLDF9V` | new | versus_survival.inc:6825 | (F9V) the Shield of Rohan (Black Ops' buildable): three pieces from elites and bosses, then a shield that soaks blows |
| `TT_VS_OLDF9W` | new | versus_survival.inc:6994 | (F9W) the sapper of Isengard (Helm's Deep's bomb; Black Ops' exploding zombie): kill him far off, or he goes off by you |
| `TT_VS_OLDF9X` | new | versus_survival.inc:5600 | (F9X) the Ents' elixirs (Black Ops' GobbleGum): one every 3 waves from the 4th, D-pad left drinks it |
| `TT_VS_OLDF9Y` | new | versus_survival.inc:5654 | (F9Y) the last breath: a deadly blow leaves 1, then 3 s untouched and 30 % back; once in 2 waves a hero, from the 3rd |
| `TT_VS_OLDF9Z` | new | versus_survival.inc:5688 | (F9Z) where a blow came from: a red mark at the side of the screen, the orc out of sight |
| `TT_VS_OLDFALL` |  | twotowers_manual.c:9413, twotowers_manual.c:9420 | (landed lower, not falling still: his new ground becomes |
| `TT_VS_OLDFFASPOT` |  | twotowers_manual.c:9934 | (2.1) one of the level's points |
| `TT_VS_OLDFIN1` | new | versus_survival.inc:2704 | (FIN1) the status line lost its tail (a word that does not fit is not drawn): wider, then two lines |
| `TT_VS_OLDFIN10A` | new | versus_arena.inc:66 | { extern int tt_vs_conquest(void); /* (FIN10A) Amon Hen's Conquest: the whole river walk, not the duel ring (its fence pulled P1 back), as the old .bat's empty folder; TT_VS_OLDFIN10A=1 |
| `TT_VS_OLDFIN10B` | new | versus_conquest_b48_nav.inc:1233 | (F1Y) 15 u from the heroes; a wider ring when the first has none |
| `TT_VS_OLDFIN10C` | new | versus_conquest.inc:2862 | (FIN10C) each base on the battlefield's walk: the Courtyard's Rohan base sat cut off on the keep, so P1 and the allies came back where nobody can play; TT_VS_OLDFIN10C=1 |
| `TT_VS_OLDFIN10D` | new | versus_conquest_b48_nav.inc:701 | (FIN10D) P1 of Isengard: every map had (almost) no Rohan left to fight him (Breached Wall 0, Amon Hen 2, the * Courtyard's 9 cut off on the wall); some orcs turn Rohan's men till Rohan is 2 of 5 of the soldiers; TT_VS_OLDFIN10D=1 |
| `TT_VS_OLDFIN10E` | new | versus_conquest.inc:5001 | { /* (FIN10E) one hunter at a quiet heat left the rest of the army on its points, "the orcs stand dumb and never come for * you": two at least, a third with 10 or more of them about, and from 90 u; TT_VS_OLDFIN10E=1 |
| `TT_VS_OLDFIN10F` | new | versus_conquest.inc:4656 | (FIN10F) a villain player 1 kept the heroes' role 1, and |
| `TT_VS_OLDFIN10G` | new | versus_conquest.inc:5015 | (FIN10G) Amon Hen is wide: nobody of theirs within reach and he walked alone the |
| `TT_VS_OLDFIN10H` | new | versus_conquest.inc:4951, versus_conquest.inc:5038 | static uint32_t rw; /* (FIN10H) the walkers keep walking between the picks |
| `TT_VS_OLDFIN10I` | new | versus_conquest.inc:4960, versus_conquest.inc:4983 | if (pt &lt; 0) { /* (FIN10I) the engine's chase stops a hunter 10-15 u short of player 1 (Amon Hen: one stood at * 14.6 u for a minute, never swinging); no gain in 2 s, he steps right up, then the attack again |
| `TT_VS_OLDFIN10J` | new | versus_conquest.inc:4961, versus_conquest.inc:4990 | (FIN10J) a wall between: the route again, to 10 u |
| `TT_VS_OLDFIN10K` | new | versus_conquest.inc:4737, versus_conquest.inc:4754 | (FIN10K) no target at all is no fight: Breached Wall, one stood 70 s at 23.9 u with the target 0, left as busy |
| `TT_VS_OLDFIN10L` | new | versus_conquest.inc:4988, versus_conquest.inc:5072 | (FIN10L) cq7h_route leaves p as it is one node short of the point |
| `TT_VS_OLDFIN11R` | new | versus_conquest.inc:2908 | (FIN11R) |
| `TT_VS_OLDFIN11S` | new | versus_conquest.inc:5098 |  |
| `TT_VS_OLDFIN2` | new | versus_survival.inc:4823, versus_survival.inc:4850, versus_sv_bloque3.inc:142 | (FIN2) world labels hide under the health swords strip |
| `TT_VS_OLDFIN3` | new | versus_survival.inc:1213 |  |
| `TT_VS_OLDFIN4` | new | versus_survival.inc:2737 |  |
| `TT_VS_OLDFIN5` | new | versus_conquest.inc:7202 |  |
| `TT_VS_OLDFIN6` | new | versus_conquest.inc:6493, versus_conquest.inc:8468, versus_survival.inc:9144 (+2) | (FIN6) too wide for the line: drop the title |
| `TT_VS_OLDFIN7` | new | versus_survival.inc:2705, versus_survival.inc:2834, versus_survival.inc:6773 | (FIN7) 11 px a letter |
| `TT_VS_OLDFIN8` | new | versus_conquest.inc:3647, versus_conquest.inc:3797, versus_conquest.inc:3838 (+2) | (FIN8) on screen, and off the bottom corners' gauges |
| `TT_VS_OLDFIN9` | new | options.c:1077 | (FIN9) simple Conquest's menu: only the side (no hero grid) -- P1 that side's soldier, ascending to its hero. TT_VS_OLDFIN9: the grid |
| `TT_VS_OLDFLOOR` |  | twotowers_manual.c:19155, twotowers_manual.c:19170, twotowers_manual.c:19173 | (2.1: standing still |
| `TT_VS_OLDGRID` | new | options.c:1343 | static int vg_list(int *out) { int h, n = 0; for (h = 0; h &lt; VS_NHERO; h++) if (vs_hero_mode_ok(1, h)) out[n++] = h; return n; } /* (the mode's heroes; block 8: the other side's dimmed) |
| `TT_VS_OLDGRIDNAMES` | new | options.c:1630, options.c:1642 | (B16) |
| `TT_VS_OLDIA1` | new | versus_conquest.inc:4244, versus_conquest_b48_nav.inc:73, versus_ia_nativa.inc:89 | (IA1) every Conquest, not only the simple one |
| `TT_VS_OLDIA2` | new | versus_ia_nativa.inc:133, versus_ia_nativa.inc:147, versus_ia_nativa.inc:187 | ia6_tick(now); /* (IA6) |
| `TT_VS_OLDIA3` | new | versus_conquest_b48_nav.inc:153, versus_conquest_b48_nav.inc:197, versus_conquest_b48_nav.inc:219 |  |
| `TT_VS_OLDIA4` | new | versus_ia_nativa.inc:43 |  |
| `TT_VS_OLDIA5` | new | versus_conquest_b48_nav.inc:269 |  |
| `TT_VS_OLDIA6` | new | versus_ia_nativa.inc:216 |  |
| `TT_VS_OLDIA7` | new | versus_conquest_b48_nav.inc:355, versus_conquest_b48_nav.inc:411 | (IA7) |
| `TT_VS_OLDIA8` | new | versus_conquest_b48_nav.inc:385, versus_ia_nativa.inc:263 | (IA8) |
| `TT_VS_OLDJUDGE` |  | twotowers_manual.c:8576 | (1.9.9) judged on every arena, not only where the game's own contact never lands: that contact needs the blade to * sweep through the other, so a blow from the side or behind -- or on Frodo, small and close -- often missed (a playtest: * "only if their oppone… |
| `TT_VS_OLDPLACE` |  | twotowers_manual.c:9098 | tt_gcall(0x000865D0u, a, 3, a3); /* (the character's SetPosition) |
| `TT_VS_OLDRESPAWN` |  | twotowers_manual.c:9987 | (1.9.9) he was down: back at one of the level's own points, on its main ground |
| `TT_VS_OLDREV1` | new | versus_conquest.inc:1701, versus_survival.inc:876 |  |
| `TT_VS_OLDREV2B` | new | versus_conquest.inc:5242, versus_conquest.inc:5244 | static const uint32_t rv2_in[2][3] = { { 11u, 5u, 30u }, { 30u, 5u, 11u } }; /* (REV2B) the ways out, in turn |
| `TT_VS_OLDREV3A` | new | twotowers_manual.c:5362 | (REV3A) no bow: no aiming stance (the M / T pose, turning on the spot) |
| `TT_VS_OLDREV3C` | new | twotowers_manual.c:10578, versus_conquest.inc:4655 | (B24) the level's own camera, its zones; (REV3C) only on Amon Hen -- elsewhere its planes flipped the stick and hung the eye |
| `TT_VS_OLDREV3D` | new | versus_conquest.inc:2633, versus_conquest.inc:3272, versus_conquest.inc:5737 | (REV3D) |
| `TT_VS_OLDREV3P` | new | twotowers_manual.c:8888, twotowers_manual.c:8904 | (2.0.1: Versus' own most health -- players 3 and 4's records said more, so at full health they "took" it; REV3P: up to twice it -- Conquest's +1/3 upgrade) |
| `TT_VS_OLDREV3S` | new | versus_survival.inc:3299, versus_survival.inc:3392, versus_survival.inc:3894 (+5) | (F4D) 6+3R, at most 24 (+6 with two heroes); (REV3S) 8+4R, 30/36 |
| `TT_VS_OLDREV4A` | new | versus_conquest.inc:3636, versus_conquest.inc:3640 | (REV4A) the Versus banner's text box (HUD units, set where it is drawn, w 0: none) and the labels under it not drawn |
| `TT_VS_OLDREV4F` | new | versus_conquest.inc:5258 | static uint32_t rev4g_low; static float rev4g_d0[2]; static int rev4g_turned; /* (REV4G) the stick's first way, turned since |
| `TT_VS_OLDREV4G` | new | versus_conquest.inc:5262, versus_conquest.inc:5281 | (REV4G) let go a moment: flicked through the middle |
| `TT_VS_OLDREV4H` | new | twotowers_manual.c:12958, versus_conquest.inc:3777, versus_conquest.inc:7150 (+1) | (REV4H) the whole box: a label crossing the exclusion box is pulled apart by the widescreen grouping |
| `TT_VS_OLDREV4I` | new | twotowers_manual.c:12217, twotowers_manual.c:12223 | { int j = 0; for (i = 0; t[i] && i &lt; 40; i++) { uint16_t c = n ? u[i] : (uint8_t)t[i]; /* (REV4I) no '%' |
| `TT_VS_OLDREV4J` | new | twotowers_manual.c:12950 | (REV4J) a long notice: its end was lost past ~38 letters |
| `TT_VS_OLDREV4K` | new | versus_ui10.inc:98 | (REV4K) too long for the big letters: the rest in the small line |
| `TT_VS_OLDREV4L` | new | versus_conquest.inc:3671, versus_conquest.inc:3703, versus_conquest.inc:3837 | (REV4L) half the box each: FELLOWSHIP did not fit 105 and was not drawn |
| `TT_VS_OLDREV4M` | new | versus_survival.inc:6772 | (REV4M) its seconds did not fit 300 |
| `TT_VS_OLDREV4N` | new | versus_conquest.inc:5926, versus_conquest.inc:7400 |  |
| `TT_VS_OLDREV4O` | new | versus_survival.inc:2701, versus_survival.inc:5994 | (REV4O) its last word did not fit |
| `TT_VS_OLDROHANSEC` | new | twotowers_manual.c:11508 | (2.0.0: Westfold too -- its lost ground and player 1 were the heroes set under the ground, vs_place now) |
| `TT_VS_OLDSIDE` |  | twotowers_manual.c:9946 |  |
| `TT_VS_OLDSPREAD` | new | twotowers_manual.c:19899 |  |
| `TT_VS_OLDSV12` | new | versus_survival.inc:1359 |  |
| `TT_VS_OLDSV12B` | new | versus_survival.inc:768, versus_survival.inc:771, versus_survival.inc:1757 (+2) | (SV12B) which boss of the run: 1, 2... |
| `TT_VS_OLDSV12C` | new | versus_survival.inc:1980 | (SV12C) the reward said, once in 10 s |
| `TT_VS_OLDSV13A` | new | versus_survival.inc:2346, versus_survival.inc:2670, versus_survival.inc:2673 |  |
| `TT_VS_OLDSV13B` | new | versus_survival.inc:2516 | (SV13B) a boss wave says so, not "CAPITANES" |
| `TT_VS_OLDSV13C` | new | versus_survival.inc:1932 | (SV13C) sv42 already says "JEFE: &lt;name&gt;": one notice, not two |
| `TT_VS_OLDSV13D` | new | versus_sv_bloque3.inc:132 |  |
| `TT_VS_OLDSV13E` | new | versus_survival.inc:650, versus_survival.inc:4801 | (SV13E) "record in sight": a notice that changes nothing, off |
| `TT_VS_OLDSV13F` | new | versus_survival.inc:1757, versus_survival.inc:1828, versus_survival.inc:5646 (+1) | (SV13F) sv_heal halves: 60 = the 30 % the log and report promise |
| `TT_VS_OLDSV13G` | new | versus_survival.inc:1879, versus_survival.inc:1915, versus_survival.inc:7701 | (SV13G) |
| `TT_VS_OLDSV13I` | new | versus_survival.inc:4918 |  |
| `TT_VS_OLDSVW` | new | versus_survival.inc:2974, versus_survival.inc:2974, versus_survival.inc:2976 | (B25) idle 1/2 -&gt; combat 8. (SVW) at any distance, from 0 too, and input 21 (back to idle) cleared first |
| `TT_VS_OLDTDMSPOT` |  | twotowers_manual.c:11385 | { extern int tt_vs_spot_from(float x0, float y0, float lo, float want, float hi, float *p); extern int tt_vs_spot_from_good(float x0, float y0, float lo, float want, float hi, float *p); float q[3]; /* (1.9.9) player 2 at one of the level's own points that fa… |
| `TT_VS_OLDTGT` |  | twotowers_manual.c:7015 | int idle = !vs_atk_t[w] \|\| coop_now() - vs_atk_t[w] &gt; hold; /* (and only while he fights: a lock at rest is the stance's loop) |
| `TT_VS_OLDU203H` | new | versus_conquest.inc:3794, versus_survival.inc:2702 | int k, moved, guard = 0; float step = *y &gt; 240.0f ? -30.0f : 30.0f; /* (FIN8) one way |
| `TT_VS_OLDU203M` | new | options.c:624 | (U203M) the new maps: Conquest on Amon Hen, Survival on Westfold |
| `TT_VS_OLDU203N` | new | versus_conquest.inc:6336 | (U203N) no catapults off Helm's Deep (Amon Hen): a volley |
| `TT_VS_OLDU203W` | new | versus_survival.inc:1202 |  |
| `TT_VS_OLDUI11C` | new | twotowers_manual.c:8202, twotowers_manual.c:8259 | (UI11C) others wait: shorter |
| `TT_VS_OLDUI9A` | new | twotowers_manual.c:8189 | (UI9A) stale |

## Survival — `TT_VS_SV*` (126)

| Switch | New | Where | Comment |
|---|---|---|---|
| `TT_VS_SV26CANDLOG` | new | versus_survival.inc:3511 |  |
| `TT_VS_SV26CAP` | new | versus_survival.inc:3298, versus_survival.inc:3306 | (C34H) the whole wave |
| `TT_VS_SV26K` | new | versus_survival.inc:2047, versus_survival.inc:2054, versus_survival.inc:2055 | (F4D) short first rounds, then steeper |
| `TT_VS_SV26NOWALL` | new | versus_survival.inc:8082, versus_survival.inc:8085 | (B28) |
| `TT_VS_SV26OPEN` | new | versus_survival.inc:4634, versus_survival.inc:7260, versus_survival.inc:7410 (+2) |  |
| `TT_VS_SV26REFILL` | new | versus_survival.inc:680, versus_survival.inc:3671, versus_survival.inc:7812 (+1) | (F4D) was 400; (C34H) the horde pours in |
| `TT_VS_SV28FX` | new | versus_survival.inc:8018, versus_survival.inc:8018, versus_survival.inc:8025 |  |
| `TT_VS_SV41PLAY` | new | options.c:527, versus_survival.inc:331 |  |
| `TT_VS_SV48DIAG` | new | versus_survival.inc:3765, versus_survival.inc:7636, versus_survival.inc:7853 (+2) | sv12_lean_init(); /* (SV12A) |
| `TT_VS_SVARENA` | new | versus_arena.inc:126, versus_survival.inc:107 | { extern int tt_vs_survival(void); const char *o = getenv("TT_VS_OLD20"); /* (B20) Survival: the start as the file says, then the whole level -- no fence nor camera box |
| `TT_VS_SVBALIN` | new | options.c:625, twotowers_manual.c:5808, versus_survival.inc:3231 | static int vs_u203m(void) { return getenv("TT_VS_OLDU203M") == NULL; } /* (U203M) the new maps: Conquest on Amon Hen, Survival on Westfold |
| `TT_VS_SVBOON` | new | versus_survival.inc:2038, versus_survival.inc:2038 |  |
| `TT_VS_SVCACHED` | new | versus_survival.inc:2578, versus_survival.inc:2578 |  |
| `TT_VS_SVCAMBOTH` | new | twotowers_manual.c:10572 |  |
| `TT_VS_SVCAMFOLLOW` | new | twotowers_manual.c:10573, twotowers_manual.c:10573 |  |
| `TT_VS_SVCAMFREE` | new | twotowers_manual.c:10577 | return n == 1 ? w : -1; /* (two people: the Versus camera) |
| `TT_VS_SVCAMLEN` | new | twotowers_manual.c:10679, twotowers_manual.c:10679 | (B23: nearer and lower, as the game's own) |
| `TT_VS_SVCAMLOOKZ` | new | twotowers_manual.c:10688, twotowers_manual.c:10688 |  |
| `TT_VS_SVCAMMEASURE` | new | twotowers_manual.c:10681 | (B23, research) the camera's numbers (TT_VS_NOCAM: the game's own) |
| `TT_VS_SVCAMOLD` | new | twotowers_manual.c:10570 |  |
| `TT_VS_SVCAMPITCH` | new | twotowers_manual.c:10679, twotowers_manual.c:10679 | (B23: nearer and lower, as the game's own) |
| `TT_VS_SVCAMSWAP` | new | twotowers_manual.c:10597 |  |
| `TT_VS_SVCAP` | new | versus_survival.inc:2531, versus_survival.inc:2531 | cap += (sv_mod == SVM_HORDE ? (sv_solo() ? 2 : 3) : 0) - (sv_mod == SVM_BRUTES ? 1 : 0) + (sv_patrol() ? (sv_solo() ? 2 : 3) : 0); /* preserve the B21 adjustments |
| `TT_VS_SVDIAG` | new | versus_survival.inc:8853 | (research) each orc's record, words 0..0x5FC |
| `TT_VS_SVDIFF` | new | options.c:554, options.c:561, versus_survival.inc:378 |  |
| `TT_VS_SVDROP` | new | versus_survival.inc:1771, versus_survival.inc:1771, versus_survival.inc:1807 (+1) |  |
| `TT_VS_SVEV` | new | versus_survival.inc:2592, versus_survival.inc:2592 |  |
| `TT_VS_SVEVFAR` | new | versus_survival.inc:2247 |  |
| `TT_VS_SVEVT` | new | versus_survival.inc:2443, versus_survival.inc:2443, versus_survival.inc:2444 | sv_ev = SVE_NONE; sv_ev_n = 0; sv_patrol_until = 0; sv_dread_until = 0; /* (B21) the events: the first 18-35 s in |
| `TT_VS_SVFETCHVIEW` | new | versus_survival.inc:1173 | (B25) never in front of a hero |
| `TT_VS_SVGATEFREE` | new | versus_survival.inc:4626, versus_survival.inc:4630 |  |
| `TT_VS_SVGATEPILOT` | new | versus_survival.inc:4656 |  |
| `TT_VS_SVGATES` | new | versus_survival.inc:157 |  |
| `TT_VS_SVGRAPH` | new | versus_survival.inc:2967, versus_survival.inc:2978, versus_survival.inc:3065 (+3) | (B25 research) |
| `TT_VS_SVHOLDMAX` | new | versus_survival.inc:2320, versus_survival.inc:2320 | (B25 fix) never hang a wave |
| `TT_VS_SVHORDE` | new | twotowers_manual.c:6030 |  |
| `TT_VS_SVKEEPD` | new | versus_survival.inc:3049, versus_survival.inc:3049 |  |
| `TT_VS_SVKEEPMS` | new | versus_survival.inc:3050, versus_survival.inc:3050 |  |
| `TT_VS_SVLIVES` | new | versus_survival.inc:669, versus_survival.inc:2409, versus_survival.inc:2409 | sv41_score = sv41_record = sv41_saved = 0; sv41_newrecord = 0; sv10u_near = 0; /* (F10U) |
| `TT_VS_SVLOG` | new | options.c:553, options.c:622, twotowers_manual.c:4769 (+251) | while (vs_notice_count && !vs_notices[0].big && now - vs_notices[0].posted &gt; 6000u && !getenv("TT_VS_OLDUI9A")) { /* (UI9A) stale |
| `TT_VS_SVMOD` | new | versus_survival.inc:2014, versus_survival.inc:2014, versus_survival.inc:2026 (+2) | sv_boon = bn[sv_rand() % 3u]; /* (SV12B) a plain wave from the 2nd played, and a boss wave: a boon always |
| `TT_VS_SVMOVE` | new | versus_survival.inc:115 |  |
| `TT_VS_SVNEED` | new | versus_survival.inc:2042, versus_survival.inc:2042, versus_survival.inc:2045 (+1) | if (sv_solo()) sv_need = (sv_need * 2 + 2) / 3; /* (B20) alone: two thirds |
| `TT_VS_SVNO30` | new | versus_survival.inc:4368 |  |
| `TT_VS_SVNO41` | new | options.c:521, versus_survival.inc:370 |  |
| `TT_VS_SVNO42A` | new | versus_survival.inc:383 | B42A safety has its own rollback, independent from score and pace. |
| `TT_VS_SVNO42MENU` | new | options.c:522 |  |
| `TT_VS_SVNOALERT` | new | versus_survival.inc:3041 | the alert, as 0x54C50 loc_00054DDF |
| `TT_VS_SVNOALLYFIX` | new | versus_survival.inc:202, versus_survival.inc:210 |  |
| `TT_VS_SVNOB49` | new | versus_survival.inc:3579, versus_survival.inc:3816, versus_survival.inc:3891 (+2) | if (sv_r3_n && !(sv49_no_site_since && coop_now() - sv49_no_site_since &gt;= 8000u) && sv_r3_banned(p)) { ++sv_f4j_rej; return 0; } /* (REV3S) |
| `TT_VS_SVNOBARS` | new | versus_sv_bloque3.inc:166 |  |
| `TT_VS_SVNOBOSS` | new | versus_survival.inc:2432, versus_survival.inc:2509 |  |
| `TT_VS_SVNOBOSS42` | new | versus_survival.inc:372, versus_survival.inc:757 |  |
| `TT_VS_SVNOCHASE` | new | versus_survival.inc:4075, versus_survival.inc:4079, versus_survival.inc:7685 |  |
| `TT_VS_SVNOCURVE` | new | versus_survival.inc:371, versus_survival.inc:380, versus_survival.inc:403 (+10) | (F4D) 2 s x 0.95^(R-1), at least 0.3 s; quick while fewer than 3 are up |
| `TT_VS_SVNODROUGHT` | new | versus_survival.inc:372, versus_survival.inc:3667, versus_survival.inc:4187 |  |
| `TT_VS_SVNOEV_AMBUSH` | new | versus_survival.inc:131 |  |
| `TT_VS_SVNOEV_BRUTES` | new | versus_survival.inc:130 |  |
| `TT_VS_SVNOEV_CAPTAINS` | new | versus_survival.inc:131 |  |
| `TT_VS_SVNOEV_FURY` | new | versus_survival.inc:130 |  |
| `TT_VS_SVNOEV_HOLD` | new | versus_survival.inc:131 |  |
| `TT_VS_SVNOEV_HORDE` | new | versus_survival.inc:130 |  |
| `TT_VS_SVNOEV_HUNT` | new | versus_survival.inc:131 |  |
| `TT_VS_SVNOEXIT5` | new | versus_survival.inc:3068 |  |
| `TT_VS_SVNOFETCH` | new | versus_survival.inc:8904 |  |
| `TT_VS_SVNOFURYKILL` | new | versus_survival.inc:1450, versus_survival.inc:1461, versus_survival.inc:1691 (+1) |  |
| `TT_VS_SVNOGAPS` | new | versus_survival.inc:371, versus_survival.inc:3633, versus_survival.inc:3835 (+4) | a/b: 30-40 open; c: 40-70; d: 70-90; e: ingress 30-40, 40-70. * f: 20-30 open only after 8s without admission and no active within 15u. |
| `TT_VS_SVNOGATEHINT` | new | versus_survival.inc:7252, versus_survival.inc:7359, versus_survival.inc:7383 (+1) |  |
| `TT_VS_SVNOGATES` | new | versus_survival.inc:4625, versus_survival.inc:4629 | if (!sv44_play()) { /* B44: 28a17be gameplay; sound counters are observational. |
| `TT_VS_SVNOHALFHEAL` | new | versus_survival.inc:1294 |  |
| `TT_VS_SVNOHUD41` | new | versus_survival.inc:2792 |  |
| `TT_VS_SVNOHUNT` | new | versus_survival.inc:2912 |  |
| `TT_VS_SVNOIN8` | new | versus_survival.inc:3041 | the alert, as 0x54C50 loc_00054DDF |
| `TT_VS_SVNOKEEP` | new | versus_survival.inc:3049 |  |
| `TT_VS_SVNOLAST` | new | versus_sv_bloque3.inc:104 |  |
| `TT_VS_SVNOLOOT` | new | versus_survival.inc:287 |  |
| `TT_VS_SVNOMUTE` | new | versus_survival.inc:316 |  |
| `TT_VS_SVNOORDER` | new | versus_survival.inc:3060 | (B25) the move order and the blow, as the script natives 0xC6060 / 0xC60D0 |
| `TT_VS_SVNOP2FIX` | new | versus_survival.inc:182 |  |
| `TT_VS_SVNOPOINTS` | new | twotowers_manual.c:7173, versus_survival.inc:4404, versus_survival.inc:4427 (+2) | static void sv9_bonus(double pts) /* (F9A) points given outright, shown as "+N" (F8H) |
| `TT_VS_SVNOPULL` | new | versus_survival.inc:7727, versus_survival.inc:7892, versus_survival.inc:8838 (+1) |  |
| `TT_VS_SVNORAREDROP` | new | versus_survival.inc:4389 | (B38) 8FB60 is asked every frame while a hero is hurt (b32_t01: ~700 a second), so a roll per call let * one through within a few frames: one roll per 15 s now, a won roll answering yes for 1.5 s |
| `TT_VS_SVNOREACH` | new | versus_survival.inc:7610 |  |
| `TT_VS_SVNOREC` | new | options.c:591, versus_survival.inc:509, versus_survival.inc:613 (+4) | (F10U) the record, live |
| `TT_VS_SVNORESET` | new | versus_survival.inc:8891 | (B24) out of his death's pose: risen, he stood frozen in it (+0x41C 0x16/0x18, b24_t23/t26); 0x53000 on +0x3D8 with 0, as the game readies a character (0x81427) |
| `TT_VS_SVNOROUNDPICKUPS` | new | twotowers_manual.c:8966 |  |
| `TT_VS_SVNOSCORE` | new | options.c:591, versus_survival.inc:509, versus_survival.inc:613 (+9) | (F10P) |
| `TT_VS_SVNOSFX` | new | versus_survival.inc:2159 |  |
| `TT_VS_SVNOSHOP` | new | twotowers_manual.c:3104, twotowers_manual.c:3105, versus_survival.inc:1490 (+5) | (test) every move bought, both heroes |
| `TT_VS_SVNOSIDE` | new | versus_survival.inc:2991, versus_survival.inc:3064, versus_survival.inc:3075 | else if (!getenv("TT_VS_OLDC34F") && bd &gt; 5.0f && now - near_t[i] &gt;= 700u) { /* (C34F) too far to swing: walk in |
| `TT_VS_SVNOSITES` | new | versus_survival.inc:3174 |  |
| `TT_VS_SVNOSNDFIX` | new | versus_survival.inc:7965 |  |
| `TT_VS_SVNOSOUNDSTAT` | new | versus_survival.inc:7954, versus_survival.inc:7994 |  |
| `TT_VS_SVNOSTALL` | new | versus_survival.inc:2917 | (B24) stuck after a blow: the same state (0xD-0x14), pose and spot for 5 s (b24_t24/t29/t30: frozen for good in 0xD/0x13, pose 3) |
| `TT_VS_SVNOUP` | new | versus_survival.inc:286 |  |
| `TT_VS_SVNOVAR` | new | twotowers_manual.c:5808, twotowers_manual.c:5818, twotowers_manual.c:18149 (+7) | (B28: Conquest from the menu) |
| `TT_VS_SVNOVOX` | new | versus.c:436, versus_sv_bloque3.inc:50 |  |
| `TT_VS_SVNOWAKE` | new | versus_survival.inc:2974, versus_survival.inc:2979 | (B25) idle 1/2 -&gt; combat 8. (SVW) at any distance, from 0 too, and input 21 (back to idle) cleared first |
| `TT_VS_SVNOWARN` | new | versus_survival.inc:702, versus_survival.inc:2506, versus_survival.inc:2521 (+3) | snprintf(t, n, tt_mode_text("WAVE CLEARED \| ZONE %d OPEN", "OLEADA SUPERADA \| ZONA %d ABIERTA"), sv26_open26); /* (F10P) |
| `TT_VS_SVNOZONES` | new | versus_survival.inc:144 |  |
| `TT_VS_SVOLD43SOUND` | new | versus_survival.inc:7992 | if (!sv26_foe26(e)) return 0; /* preserve positional effects with no proven enemy owner |
| `TT_VS_SVOLDBOTTARGET` | new | twotowers_manual.c:4780, twotowers_manual.c:4787, twotowers_manual.c:7000 |  |
| `TT_VS_SVOLDHUD` | new | twotowers_manual.c:8129, versus_hit_feel.inc:91, versus_survival.inc:1759 (+10) | if (!getenv("TT_VS_OLDSV12B")) { int32_t h0 = (int32_t)MEM32(a + 0x2FC); sv_heal(w, getenv("TT_VS_OLDSV13F") ? 30 : 60); /* (SV13F) sv_heal halves: 60 = the 30 % the log and report promise |
| `TT_VS_SVOLDHUNT` | new | versus_survival.inc:114 | (B25) leave all earlier opt-outs intact, including their historical behaviour. |
| `TT_VS_SVOLDIDLE` | new | versus_survival.inc:7705 |  |
| `TT_VS_SVOLDORDER` | new | versus_survival.inc:3072 |  |
| `TT_VS_SVPAIDGATES` | new | versus_survival.inc:4630 |  |
| `TT_VS_SVPM` | new | versus_survival.inc:1011, versus_survival.inc:1046, versus_survival.inc:2893 | static int sv_pm_ok25(const float *p) /* (B25) on the hero's pathmap (any spot when he has none) |
| `TT_VS_SVPULLHIDDEN` | new | versus_survival.inc:1247, versus_survival.inc:1261 | (B25) on screen too, unless TT_VS_SVPULLHIDDEN |
| `TT_VS_SVPULLNEAR` | new | versus_survival.inc:1242, versus_survival.inc:1242 |  |
| `TT_VS_SVPULLSPEED` | new | versus_survival.inc:1229, versus_survival.inc:1229 | static void sv_pull25(uint32_t now) /* (B25) an orc that does not come is walked to the hero by us, off screen only |
| `TT_VS_SVPUT865` | new | versus_survival.inc:1047 | (B25 research) |
| `TT_VS_SVPUTHOME` | new | versus_survival.inc:1050 | (B25 research) the point c+10.. goes with the orc |
| `TT_VS_SVPUTRESET` | new | versus_survival.inc:1048 | (B25 research) the running order and path, cancelled as 0x53C50 does |
| `TT_VS_SVREL` | new | versus_survival.inc:3039 | relation (ret 4) |
| `TT_VS_SVS2RECOVERY` | new | versus_survival.inc:3421, versus_survival.inc:3971, versus_survival.inc:7651 |  |
| `TT_VS_SVSIDE` | new | options.c:789, options.c:789 |  |
| `TT_VS_SVSOLO` | new | options.c:487, options.c:487 |  |
| `TT_VS_SVSTARTPTS` | new | versus_survival.inc:4377 | (C6E) |
| `TT_VS_SVSTAY` | new | versus_survival.inc:2446, versus_survival.inc:2489 | (B20) the wave somewhere else: another of the level's points, 40-120 off |
| `TT_VS_SVVARMAX` | new | twotowers_manual.c:5821, twotowers_manual.c:5821, versus_survival.inc:266 (+1) |  |
| `TT_VS_SVWAKE` | new | versus_survival.inc:8894, versus_survival.inc:8894 | (B20) not back to the spawner's pool, awake |
| `TT_VS_SVWAKE9` | new | versus_survival.inc:2975 | if (!getenv("TT_VS_SVNOWAKE") && (bd &lt; 25.0f \|\| !getenv("TT_VS_OLDSVW")) && (MEM32(c + 0x58) == 1u \|\| MEM32(c + 0x58) == 2u \|\| (MEM32(c + 0x58) == 0u && !getenv("TT_VS_OLDSVW")))) { static uint32_t wk[SV_MAXF]; /* (B25) idle 1/2 -&gt; combat 8. (SVW) at any dist… |
| `TT_VS_SVWALK19` | new | versus_survival.inc:1271 | static void sv_walktrace25(uint32_t now) /* (B25 research, B25_CAMINAR.md 8) |
| `TT_VS_SVWALKTRACE` | new | versus_survival.inc:1271 | static void sv_walktrace25(uint32_t now) /* (B25 research, B25_CAMINAR.md 8) |
| `TT_VS_SVWAVE` | new | versus_survival.inc:240, versus_survival.inc:240, versus_survival.inc:2360 (+1) | (B20: the menu's first wave) |

## Conquest — `TT_VS_CQ*` (99)

| Switch | New | Where | Comment |
|---|---|---|---|
| `TT_VS_CQACAP` | new | versus_conquest.inc:976, versus_conquest.inc:4352 |  |
| `TT_VS_CQACTIVE` | new | versus_conquest.inc:1141, versus_conquest.inc:1155, versus_conquest.inc:1156 (+2) |  |
| `TT_VS_CQALLIES` | new | twotowers_manual.c:5760, twotowers_manual.c:5760, twotowers_manual.c:5761 | (CQ12P) |
| `TT_VS_CQARMY` | new | twotowers_manual.c:5779, twotowers_manual.c:5779, twotowers_manual.c:5780 | (C7H3) Amon Hen 20 |
| `TT_VS_CQARMYDIV` | new | twotowers_manual.c:5778, twotowers_manual.c:5778 | (C7L1b) 6 -&gt; 3 |
| `TT_VS_CQARMYLESSER` | new | twotowers_manual.c:5788 |  |
| `TT_VS_CQASCEND` | new | versus_conquest.inc:2259 |  |
| `TT_VS_CQASCENDAT` | new | versus_conquest.inc:2378 |  |
| `TT_VS_CQCENSUS` | new | versus_conquest.inc:2201 |  |
| `TT_VS_CQCHASECAM` | new | twotowers_manual.c:10737, twotowers_manual.c:10743 | (CQ30) every map |
| `TT_VS_CQCLASSIC` | new | options.c:505, versus_conquest.inc:1352 |  |
| `TT_VS_CQDIFF` | new | options.c:554, options.c:561, versus_conquest.inc:191 |  |
| `TT_VS_CQDUEL` | new | versus_conquest.inc:13 |  |
| `TT_VS_CQEDGE` | new | versus_conquest.inc:1549 |  |
| `TT_VS_CQFLAGH` | new | versus_conquest.inc:3757, versus_conquest.inc:3757 |  |
| `TT_VS_CQFOEKILL` | new | versus_conquest.inc:5315, versus_conquest.inc:5316 | (C34T) test: fell an enemy every N s |
| `TT_VS_CQFREECOMBO` | new | versus_conquest.inc:4679 | cq_rev3c_masks(who); /* (REV3C) |
| `TT_VS_CQFRIENDLYFIRE` | new | versus_conquest.inc:1375 |  |
| `TT_VS_CQFROZENCOUNT` | new | versus_conquest.inc:5118 |  |
| `TT_VS_CQHEROSECS` | new | versus_conquest.inc:2378 |  |
| `TT_VS_CQHOLD` | new | versus_conquest.inc:664, versus_conquest.inc:800, versus_conquest.inc:809 (+1) |  |
| `TT_VS_CQHOLEALLY` | new | versus_conquest_b48_nav.inc:695 |  |
| `TT_VS_CQHUDLOG` | new | versus_conquest.inc:3626 |  |
| `TT_VS_CQKEEPFELLOWS` | new | twotowers_manual.c:5768 | (C7H3) Amon Hen's second Legolas and Gimli (legolasObj1, gimliObj1) |
| `TT_VS_CQKEEPOBJ` | new | versus_conquest.inc:1179, versus_conquest.inc:5665 | Optional (TT_VS_CQKEEPOBJ=1): keep the elves (side 23, 'ElvenWarriorObj*') topped up. * Off by default: the Eye came from a Fellowship companion of type 2 * ('variableFellowObj2'), now blocked in cq_block_failcam (b27_t7). |
| `TT_VS_CQKEEPTGT` | new | versus_conquest.inc:5169 | { /* (C7I2) a target he can never reach: the hidden twin, a dead or gone actor, or one far off |
| `TT_VS_CQLOG` | new | options.c:553, twotowers_manual.c:4670, twotowers_manual.c:4673 (+249) | while (vs_notice_count && !vs_notices[0].big && now - vs_notices[0].posted &gt; 6000u && !getenv("TT_VS_OLDUI9A")) { /* (UI9A) stale |
| `TT_VS_CQMEMLOG` | new | versus_metrics.inc:27, versus_metrics.inc:89 |  |
| `TT_VS_CQNATIVECAM` | new | twotowers_manual.c:10578, twotowers_manual.c:10743 | (B24) the level's own camera, its zones; (REV3C) only on Amon Hen -- elsewhere its planes flipped the stick and hung the eye |
| `TT_VS_CQNO41` | new | options.c:521, options.c:629, versus_conquest.inc:117 (+2) |  |
| `TT_VS_CQNO42` | new | versus_conquest.inc:223 |  |
| `TT_VS_CQNO42A` | new | versus_conquest.inc:185 |  |
| `TT_VS_CQNO42MENU` | new | options.c:522 |  |
| `TT_VS_CQNOAMON` | new | options.c:631, versus_conquest.inc:1400 | #define CQ_MAXPTS 5 /* (C7H) Amon Hen's five |
| `TT_VS_CQNOARMYBASE` | new | versus_conquest.inc:5658 | (C7L2) |
| `TT_VS_CQNOB40` | new | versus_conquest.inc:123, versus_conquest.inc:1814 |  |
| `TT_VS_CQNOBONUS` | new | versus_conquest.inc:277, versus_conquest.inc:290, versus_conquest.inc:770 (+2) |  |
| `TT_VS_CQNOCLASSDMG` | new | versus_conquest.inc:1649, versus_conquest.inc:1658 |  |
| `TT_VS_CQNOCOUNTER` | new | versus_conquest.inc:295, versus_conquest.inc:310 |  |
| `TT_VS_CQNODEFEND` | new | versus_conquest.inc:1055, versus_conquest.inc:4522 |  |
| `TT_VS_CQNODYN` | new | versus_conquest.inc:1547, versus_conquest.inc:1548, versus_conquest.inc:4935 |  |
| `TT_VS_CQNOEDGE` | new | versus_conquest.inc:1676 |  |
| `TT_VS_CQNOEND` | new | versus_conquest.inc:656, versus_conquest.inc:3132 |  |
| `TT_VS_CQNOENGAGE` | new | versus_conquest.inc:5180 | (C7I2) a foe at hand: fight him, not the order |
| `TT_VS_CQNOFACTIONS` | new | options.c:798, options.c:887, options.c:890 | (The128ReBits v2) the battles by size: Deathmatch the heroes of a man's size, Troll Battle the giants -- the cave troll and * the Ent (1.9.9 had the Ent in Deathmatch, but his blows go over a man's head: a playtest, "the Ent doesn't hit Aragorn"). * The troll… |
| `TT_VS_CQNOFAR` | new | versus_conquest.inc:1103, versus_conquest.inc:5311 |  |
| `TT_VS_CQNOFIX1` | new | versus_conquest.inc:117 |  |
| `TT_VS_CQNOFLAGS` | new | versus_conquest.inc:3759 |  |
| `TT_VS_CQNOGUARD` | new | twotowers_manual.c:3197, twotowers_manual.c:7922 | extern int coop_hero_down(int); extern uint32_t coop_p1_actor(void); /* player 1 too, while player 2 is up (with both down his death is the game's own: game over) |
| `TT_VS_CQNOHOLEHELP` | new | versus_conquest.inc:125, versus_conquest.inc:696 |  |
| `TT_VS_CQNOHOLEMAJORITY` | new | versus_conquest.inc:3394 |  |
| `TT_VS_CQNOHOLEPOINT` | new | versus_conquest_b48_nav.inc:799 | O3 Q2: nearest graph cell actually visited continuously from both * ends; old B has no witnessed walk from the south. |
| `TT_VS_CQNOHUD41` | new | versus_conquest.inc:888 |  |
| `TT_VS_CQNOMAPS` | new | options.c:629 |  |
| `TT_VS_CQNONOTICE` | new | versus_conquest.inc:197, versus_conquest.inc:270, versus_conquest.inc:376 (+2) |  |
| `TT_VS_CQNOP1BASE` | new | versus_conquest.inc:4638 | (C7L3) player 1 at his side's base, not the arena's duel spawn |
| `TT_VS_CQNOPACE` | new | versus_conquest.inc:125, versus_conquest.inc:192, versus_conquest.inc:245 (+10) | A fixed third of pushes attacks rather than endlessly defending. * Only existing allies move; HOLE has no safe ally donor. |
| `TT_VS_CQNOPOSTSPAWN` | new | versus_conquest.inc:1369, versus_conquest.inc:2158, versus_conquest.inc:2731 (+9) | (CQXR) |
| `TT_VS_CQNORECYCLE` | new | versus_conquest.inc:319 |  |
| `TT_VS_CQNOREPLENISH` | new | versus_conquest.inc:2145, versus_conquest_b48_nav.inc:667 | if (alive &gt;= 24 \|\| cq29_tickets[1] &lt;= 0 \|\| (cqw_on() ? !cqw_open(0, now) \|\| now - cq44_recycle_at &lt; 200u : /* (C7W) by waves |
| `TT_VS_CQNOSOLDIER` | new | versus_conquest.inc:1381 |  |
| `TT_VS_CQNOSOUND41` | new | versus_conquest.inc:495 |  |
| `TT_VS_CQNOSTUCK` | new | versus_conquest.inc:5128 |  |
| `TT_VS_CQNOUNSTICK` | new | versus_conquest.inc:5228 |  |
| `TT_VS_CQNOWAVES` | new | versus_conquest.inc:2061 | (C7W) Conquest's armies by squads and the fallen by waves. Side: 0 the villains, 1 the heroes (cq_soldier's) |
| `TT_VS_CQOLDARMY` | new | twotowers_manual.c:5755, twotowers_manual.c:5773 | (C7P2) the allies (elves, type 23): one of two of each kind, at most TT_VS_CQALLIES (the Wall 10 + the 2 fellows) |
| `TT_VS_CQOLDBLEED` | new | versus_conquest.inc:3454 | if (cq9b_last_min(now)) { dh *= 2; dv *= 2; } /* (CQ9B) the last minute bleeds double |
| `TT_VS_CQOLDCPUAIM` | new | twotowers_manual.c:4715 |  |
| `TT_VS_CQOLDCPUPATH` | new | versus_conquest_b48_nav.inc:1035 | Falling vertically is not forward progress along a walking path. |
| `TT_VS_CQOLDCPUPOINT` | new | versus_conquest.inc:1866, versus_conquest.inc:1891 |  |
| `TT_VS_CQOLDHOLEPARTY` | new | options.c:888, versus_conquest.inc:1611, versus_conquest.inc:1961 (+1) |  |
| `TT_VS_CQOLDHUD` | new | options.c:219, twotowers_manual.c:196, twotowers_manual.c:12707 (+3) | { extern void tt_coop_hud_pre(void); tt_coop_hud_pre(); } /* (coop-anything: player 2's health sword, after the E3 HUD took its slot) |
| `TT_VS_CQOLDPLAYERALIVE` | new | versus_conquest.inc:1576 |  |
| `TT_VS_CQOLDPOINTORDERS` | new | versus_conquest.inc:1995, versus_conquest.inc:4476 |  |
| `TT_VS_CQOLDPOINTS` | new | versus_conquest.inc:2797 | (C7P) the Wall: one end, the middle, the other end |
| `TT_VS_CQOLDTHREAT` | new | twotowers_manual.c:7444 | The army director owns Conquest targets, including the friendly * orcs when the player joins the villains. |
| `TT_VS_CQONLYTOP` | new | options.c:631, versus_conquest.inc:521, versus_conquest.inc:2794 | (C7H) Amon Hen |
| `TT_VS_CQPARTYPILOT` | new | heroes.c:5023, twotowers_manual.c:6083 |  |
| `TT_VS_CQPARTYRESPAWNPILOT` | new | versus_conquest.inc:3525 |  |
| `TT_VS_CQPLAYERPARTY` | new | options.c:750 |  |
| `TT_VS_CQPOINTS` | new | versus_conquest.inc:523, versus_conquest.inc:2810 |  |
| `TT_VS_CQPUSH` | new | versus_conquest.inc:1041, versus_conquest.inc:4508 |  |
| `TT_VS_CQRADIUS` | new | versus_conquest.inc:534, versus_conquest.inc:2821 |  |
| `TT_VS_CQRANGE` | new | versus_conquest.inc:1145, versus_conquest.inc:5632 |  |
| `TT_VS_CQREINFMS` | new | versus_conquest.inc:1149, versus_conquest.inc:1158, versus_conquest.inc:1225 (+1) |  |
| `TT_VS_CQRESPAWNPILOT` | new | versus_conquest.inc:3320 |  |
| `TT_VS_CQSIZE` | new | twotowers_manual.c:5963 |  |
| `TT_VS_CQSOLDIERHITS` | new | versus_conquest.inc:4681 |  |
| `TT_VS_CQSQUAD` | new | versus_conquest.inc:4621 | if (cqw_on()) { /* (C7W) by squads: the first goes at once, the others wait at the base |
| `TT_VS_CQTESTSECONDS` | new | versus_conquest.inc:3126 |  |
| `TT_VS_CQTICKETS` | new | versus_conquest.inc:245, versus_conquest.inc:536, versus_conquest.inc:2823 |  |
| `TT_VS_CQTROLL` | new | twotowers_manual.c:5774 | (CQ12P) the campaign troll: not in this balance |
| `TT_VS_CQVBASE` | new | versus_conquest.inc:1160, versus_conquest.inc:5640 |  |
| `TT_VS_CQWAVE` | new | versus_conquest.inc:2075 |  |
| `TT_VS_CQXFROM` | new | twotowers_manual.c:6139, twotowers_manual.c:6139 |  |
| `TT_VS_CQXGIMLI` | new | twotowers_manual.c:6004 |  |
| `TT_VS_CQXNOCOPY` | new | twotowers_manual.c:6003 |  |
| `TT_VS_CQXNOLURTZ` | new | twotowers_manual.c:5980 |  |
| `TT_VS_CQXSLOW` | new | versus_conquest.inc:5491, versus_conquest.inc:5491 | (test) fewer re-orders |

## Versus (also used by Survival and Conquest) — `TT_VS_*` (463)

| Switch | New | Where | Comment |
|---|---|---|---|
| `TT_VS_4V4` | new | options.c:711 | (B20: out of the row; TT_VS_4V4=1 brings it back) |
| `TT_VS_AIMCONE` |  | twotowers_manual.c:6967, twotowers_manual.c:6967 | if (vs_aiming(w)) { /* the bow up: locked on the other only while he aims at him -- within TT_VS_AIMCONE (30) degrees of * where he faces, 35 units at most (the game's own aim pick never runs for the other hero) |
| `TT_VS_AIMLOG` |  | twotowers_manual.c:6978, twotowers_manual.c:6987, twotowers_manual.c:7019 (+4) | if(vs_b4_on())return; /* native contact owns projectile damage and shot statistics |
| `TT_VS_ALLBOMBS` |  | twotowers_manual.c:5939 |  |
| `TT_VS_ALLOBJCOLL` |  | twotowers_manual.c:11521 | (test) |
| `TT_VS_AMMO` |  | twotowers_manual.c:8891, twotowers_manual.c:8891, twotowers_manual.c:8922 (+7) | if (h &gt;= mx \|\| h &lt;= 0 \|\| h &gt; 50000) continue; /* (not at full health, nor in a hit's guard) |
| `TT_VS_ANYSPOT` |  | twotowers_manual.c:16902 |  |
| `TT_VS_ANYSTART` |  | twotowers_manual.c:16924 |  |
| `TT_VS_ARENA` |  | options.c:1060 | (the game's level index, table 0x17B7A4) |
| `TT_VS_ARENADIR` | new | versus_arena.inc:68 | if (getenv("TT_VS_OLD6") && atoi(getenv("TT_VS_OLD6")) == 1 && lv != 2u && lv != 5u && lv != 6u) { tt_dbg("[ARENA] %u: TT_VS_OLD6=1, sin perfil del bloque 6, heuristica completa\n", lv); return; } /* (block 6) |
| `TT_VS_ARENAEDIT` | new | versus_arena.inc:284 |  |
| `TT_VS_ARENAGRID` | new | versus_arena_grid.inc:29 |  |
| `TT_VS_ARENAPROBE` | new | versus_arena.inc:279 |  |
| `TT_VS_ARENAR` |  | twotowers_manual.c:10751, twotowers_manual.c:10751 | (1.9.9: none -- Amon Hen had 50 units, the rest of its map drawn now, every sector and its props out of the way) |
| `TT_VS_ARENAROLL` | new | options.c:914 |  |
| `TT_VS_ARENASEED` | new | versus_arena.inc:164, versus_arena.inc:164 |  |
| `TT_VS_ARENASURVEY` | new | versus_arena.inc:205 |  |
| `TT_VS_ARROWCOUNT4` | new | versus_arrow_probe.inc:43, versus_arrow_probe.inc:43 |  |
| `TT_VS_ARROWCYCLE4` | new | versus_arrow_probe.inc:26, versus_arrow_probe.inc:32, versus_arrow_probe.inc:45 |  |
| `TT_VS_ARROWDIST4` | new | versus_arrow_probe.inc:29, versus_arrow_probe.inc:29, versus_arrow_probe.inc:40 (+1) |  |
| `TT_VS_ARROWDMG` |  | twotowers_manual.c:8284, twotowers_manual.c:8284 | (C2g) the 40 was for 1000 health: scaled by the round's (2000: 80), as "ten shots, at most half" meant |
| `TT_VS_ARROWLOG4` | new | versus_arrow.inc:53, versus_arrow.inc:76, versus_arrow_probe.inc:6 (+2) |  |
| `TT_VS_ARROWMOVE4` | new | versus_arrow.inc:109, versus_arrow.inc:112, versus_arrow_probe.inc:40 (+3) | training dummy keeps walking, only in the explicit test |
| `TT_VS_ARROWPREP4` | new | versus_arrow_probe.inc:61 |  |
| `TT_VS_ARROWPROBE4` | new | versus_arrow.inc:93, versus_arrow.inc:93, versus_arrow.inc:109 (+4) | training dummy keeps walking, only in the explicit test |
| `TT_VS_ARROWSPAN4` | new | versus_arrow_probe.inc:41 |  |
| `TT_VS_ATBOMB` |  | twotowers_manual.c:11404, twotowers_manual.c:11405 | (test) the heroes started beside an explosive prop: player 1 TT_VS_ATBOMB units from it, player 2 that and 3 more the other side |
| `TT_VS_ATBOMB2` |  | twotowers_manual.c:11408, twotowers_manual.c:11408 |  |
| `TT_VS_ATBOMBN` |  | twotowers_manual.c:11405, twotowers_manual.c:11405 | if (getenv("TT_VS_ATBOMB")) { /* (test) the heroes started beside an explosive prop: player 1 TT_VS_ATBOMB units from it, player 2 that and 3 more the other side |
| `TT_VS_ATBOMBNAME` |  | twotowers_manual.c:11406, twotowers_manual.c:11406 | if (getenv("TT_VS_ATBOMB")) { /* (test) the heroes started beside an explosive prop: player 1 TT_VS_ATBOMB units from it, player 2 that and 3 more the other side |
| `TT_VS_B5LOG` | new | twotowers_manual.c:3625, twotowers_manual.c:4212, twotowers_manual.c:4738 (+18) | (block 5, log only: the CPU's frame, off him) |
| `TT_VS_B5SWEEP` | new | versus_ai_probe.inc:52, versus_ai_probe.inc:63, versus_ai_probe.inc:69 | static void vs_b5_inp(uint32_t a, uint32_t in) /* from 0x53090: player 1's inputs while the sweep runs |
| `TT_VS_BALINANY` |  | twotowers_manual.c:16866 | (Balin's Tomb: the hall's floor only -- its spawner at the south end stands by the ledges, a playtest: "no one can spawn on the ledge/catwalk") |
| `TT_VS_BIGCAM` |  | twotowers_manual.c:10241, twotowers_manual.c:10241, twotowers_manual.c:10243 (+1) |  |
| `TT_VS_BLASTVOL` |  | versus.c:388, versus.c:388 |  |
| `TT_VS_BLINDCOMBO` | new | twotowers_manual.c:4527 |  |
| `TT_VS_BOARDTEST` |  | twotowers_manual.c:10892, twotowers_manual.c:10892 |  |
| `TT_VS_BODY` |  | twotowers_manual.c:8532, twotowers_manual.c:8532 |  |
| `TT_VS_BODYCONE3` | new | versus_combat.inc:33, versus_combat.inc:33 | Native contact tests the animated weapon/target geometry. Torso facing is not the weapon arc during a spin. Keep a torso cone for aimed stabs; BODYCONE3 re-enables the extra restriction for controlled comparisons. |
| `TT_VS_BOMBANY` |  | twotowers_manual.c:8770 |  |
| `TT_VS_BOMBMELEE` |  | twotowers_manual.c:5197, twotowers_manual.c:5465 | (test: his fierce blows at it) |
| `TT_VS_BOMBNEAR` |  | twotowers_manual.c:8775 | (research) what stands by each |
| `TT_VS_BOMBNOLOS` |  | twotowers_manual.c:6942 | { float t = d &gt; 1.6f ? (d - 1.5f) / d : 0.0f; /* (in sight: the line to 1.5 units short of it -- its own body stops the line) |
| `TT_VS_BOMBPCT` |  | twotowers_manual.c:5947, twotowers_manual.c:5947 | h ^= h &gt;&gt; 16; h *= 0x85EBCA6Bu; h ^= h &gt;&gt; 13; h *= 0xC2B2AE35u; h ^= h &gt;&gt; 16; /* (a full mix: names a letter apart -- "..cartB_gate", "..cartC_gate" -- came out alike) |
| `TT_VS_BOMBPCT0` |  | twotowers_manual.c:8707, twotowers_manual.c:8707 |  |
| `TT_VS_BOMBPCT1` |  | twotowers_manual.c:8708, twotowers_manual.c:8708 |  |
| `TT_VS_BOMBR` |  | twotowers_manual.c:8707, twotowers_manual.c:8707 |  |
| `TT_VS_BOMBSHOTS` |  | twotowers_manual.c:8712, twotowers_manual.c:8712 |  |
| `TT_VS_BOMBWALK` |  | twotowers_manual.c:5464, twotowers_manual.c:5464 | (test: walk to it first, TT_VS_BOMBWALK units) |
| `TT_VS_BOTNOPATH` | new | twotowers_manual.c:3500, twotowers_manual.c:3501 | ((v2) Versus: the way round, for the CPU) |
| `TT_VS_BOTNOREST` |  | twotowers_manual.c:4879, twotowers_manual.c:5117 | if (vs_b5_norest(ma, lvl, c-&gt;chain)) c-&gt;chain = 0; /* (block 5) |
| `TT_VS_BOTPATH` | new | twotowers_manual.c:4990 | (stuck lately: the pathmap way round) |
| `TT_VS_BOTSHOOT` |  | twotowers_manual.c:5094, twotowers_manual.c:5176 | (testing) the bot only shoots at player 1, from where it stands |
| `TT_VS_C7KBTN` | new | versus_conquest.inc:2505 | if (press) { /* (C7C2b) A by default: X makes no attack box |
| `TT_VS_C7KNOSWAP` | new | versus_conquest.inc:2411 |  |
| `TT_VS_C7KPROBE` | new | versus_conquest.inc:2400 |  |
| `TT_VS_C7KXDIST` | new | versus_conquest.inc:2406 |  |
| `TT_VS_C7T6SCAN` | new | versus_conquest.inc:5232, versus_conquest.inc:5233 | (C7T6, research) which input takes him out of 22 |
| `TT_VS_C7TBTN` | new | versus_conquest.inc:2449 | (C7T) bot test: each button in turn |
| `TT_VS_C7TGAP` | new | versus_conquest.inc:2467, versus_conquest.inc:2467 | if (ph &gt;= 3 && getenv("TT_VS_C7TSEQ")) { /* (C7T5) a pair of buttons per phase: a, then b |
| `TT_VS_C7THOLD` | new | versus_conquest.inc:2476 | (C7T4) held |
| `TT_VS_C7TSEQ` | new | versus_conquest.inc:2465, versus_conquest.inc:2466 | (C7T5) a pair of buttons per phase: a, then b |
| `TT_VS_C7TSTICK` | new | versus_conquest.inc:2456, versus_conquest.inc:2457 | (C7T2) stick directions, one per phase from 2 |
| `TT_VS_CAM` |  | twotowers_manual.c:10197 | (1.9.9: the Hornburg Courtyard too -- the level's own drew in close by its walls, a playtest) |
| `TT_VS_CAMANGNEG` |  | twotowers_manual.c:10322 | (1.9.7) the level camera's turn (+0x60, last +0x84; about 0 elsewhere): on the Road to Helm's Deep it swung all about without the level's camera records, and the stick goes by it -- every hero ran in circles there |
| `TT_VS_CAMANGOFS` |  | twotowers_manual.c:10322, twotowers_manual.c:10322 | (1.9.7) the level camera's turn (+0x60, last +0x84; about 0 elsewhere): on the Road to Helm's Deep it swung all about without the level's camera records, and the stick goes by it -- every hero ran in circles there |
| `TT_VS_CAMDIST` |  | twotowers_manual.c:10234, twotowers_manual.c:10234 |  |
| `TT_VS_CAMDUMP` |  | twotowers_manual.c:10307 |  |
| `TT_VS_CAMERASURVEY` | new | versus_camera_audit.inc:39, versus_camera_audit.inc:43, versus_camera_audit.inc:44 |  |
| `TT_VS_CAMFALL` |  | twotowers_manual.c:10201 | (1.9.9) a hero falling through the world: the camera at the height of his last |
| `TT_VS_CAMFREE` |  | twotowers_manual.c:10253 | { /* (1.9.7) the eye kept inside the level: past its edge (the pathmaps' grids end) stands the brown wall the level * is walled in by, and an eye behind it saw only that wall -- the map "cut off", the heroes in it unseen (Amon Hen). * (1.9.9) Any of the level… |
| `TT_VS_CAMKEEPDIST` |  | twotowers_manual.c:10294 |  |
| `TT_VS_CAMLOG` |  | twotowers_manual.c:10286, twotowers_manual.c:10310, twotowers_manual.c:10314 (+5) | if (!getenv("TT_VS_CAMNOCOPY")) { /* (1.9.9) the camera's second look-at and eye (+0x64..+0x6C, +0x74..+0x7C: the game's, from its own update and its * wall test) set to ours too -- on the Hornburg Courtyard the view came in close and stayed, ours still far (… |
| `TT_VS_CAMLOS` |  | twotowers_manual.c:10180, twotowers_manual.c:10180, twotowers_manual.c:10266 |  |
| `TT_VS_CAMLOSFLAT` |  | twotowers_manual.c:10183 | (1.9.9) at the heroes' height: an eye over the ramparts looked |
| `TT_VS_CAMNOCEIL` | new | twotowers_manual.c:10478 | (Balin's Tomb; the campaign's own eye there is 7.2 up) |
| `TT_VS_CAMNOCOPY` |  | twotowers_manual.c:10316 | (1.9.9) the camera's second look-at and eye (+0x64..+0x6C, +0x74..+0x7C: the game's, from its own update and its |
| `TT_VS_CAMNODEPTH` | new | twotowers_manual.c:10482 | the ones framed behind something drawn (the depth probe): see above |
| `TT_VS_CAMP1` |  | twotowers_manual.c:10217, twotowers_manual.c:10218 | (test: on player 1 alone) |
| `TT_VS_CAMPLANES` |  | twotowers_manual.c:16499 | (1.9.9) Versus on the Hornburg Courtyard: the level's camera planes |
| `TT_VS_CAMSHRINK` |  | twotowers_manual.c:10263 | (1.9.9: never drawn in now -- the Plains of Rohan still came in, a playtest: "zoomed out permanently") |
| `TT_VS_CAMUP` |  | twotowers_manual.c:10235, twotowers_manual.c:10235 |  |
| `TT_VS_CAMW` |  | twotowers_manual.c:10306 |  |
| `TT_VS_CDEL` |  | twotowers_manual.c:12942, twotowers_manual.c:12942 | else if (big && !getenv("TT_VS_SMALLCD")) { /* the countdown in the rating word's big letters, in the middle |
| `TT_VS_CDFONT` |  | twotowers_manual.c:12945, twotowers_manual.c:12945 |  |
| `TT_VS_CHAINR` |  | twotowers_manual.c:8715, twotowers_manual.c:8715 | { /* the explosive props near it go off too, a quarter of a second on (TT_VS_CHAINR, 4.5 units) |
| `TT_VS_CLEAR` |  | twotowers_manual.c:16848, twotowers_manual.c:16848 | (the Plains of Rohan: 8 units of open ground round a start) |
| `TT_VS_COLLFLIP` |  | twotowers_manual.c:11535 | if (getenv("TT_VS_COLLTEST") && vs_state == 0 && now - vs_round_t0 &gt; 3000u && coop_first_char &gt;= 0x10000u) { /* (test) a platform of our own in the level's collision tree, 3 over player 1, and him set 6 over |
| `TT_VS_COLLH` |  | twotowers_manual.c:11535, twotowers_manual.c:11535 | if (getenv("TT_VS_COLLTEST") && vs_state == 0 && now - vs_round_t0 &gt; 3000u && coop_first_char &gt;= 0x10000u) { /* (test) a platform of our own in the level's collision tree, 3 over player 1, and him set 6 over |
| `TT_VS_COLLTEST` |  | twotowers_manual.c:11533 | (test) a platform of our own in the level's collision tree, 3 over player 1, and him set 6 over |
| `TT_VS_COMBATLOG` | new | twotowers_manual.c:4898, versus_ai5.inc:146, versus_ai5.inc:157 (+10) | if (vs9_cue_on(lvl) && df &gt;= reach + 0.8f && df &lt; reach + 6.0f && !allin && c-&gt;plan != 2 && c-&gt;plan != 4 && vs_b5_cue(ma, fi, df, reach) && vs9_cue_lvl(c, ma, lvl, df)) { /* (block 5: a swing at no one; block 9: Normal too, vs9_cue_lvl) |
| `TT_VS_COMBOGAP` | new | twotowers_manual.c:4527 |  |
| `TT_VS_COMBOLOG` | new | twotowers_manual.c:4511, twotowers_manual.c:4516, twotowers_manual.c:14112 | { extern uint32_t vs_award_n[VS_MAXP], vs_award_id[VS_MAXP]; int sl = coop_depth ? vs_cur_slot : 0; /* (v2) a string paid, whose: the CPU's verdict, vs_cpu_judge |
| `TT_VS_COMBOTRACE` | new | twotowers_manual.c:4531 | (tuning: player 1's trackers against his presses) |
| `TT_VS_CONQUEST` | new | options.c:1051, options.c:1079, versus_conquest.inc:7 (+1) | (B28) Conquest: from its own menu item (TT_VS_CONQUEST=1 for the bots) |
| `TT_VS_COOPPLACE` |  | twotowers_manual.c:6578 | if (a &gt;= 0x10000u && a == coop_twin) { coop_p2_own_type("in play"); coop_p2_weapon_ids("in play"); } /* (something after the take-over set player 1's type on him again: kept his own) |
| `TT_VS_CPURISE` | new | twotowers_manual.c:4750 |  |
| `TT_VS_CPUSEED` | new | twotowers_manual.c:4682, twotowers_manual.c:4740 | if (foe != c-&gt;foe_obj) { c-&gt;foe_obj = foe; c-&gt;live_t = 0; } /* (another opponent: what it knew of him starts again) |
| `TT_VS_CTRLNOSAVE` | new | options.c:666 | (B10b: test runs keep the ini's) |
| `TT_VS_CULL` |  | twotowers_manual.c:17157 |  |
| `TT_VS_CULLIN` |  | twotowers_manual.c:17161 | start field went unseen now and then, their markers and weapons over nothing (a playtest; with the level's test, seen every frame) */ /* (0x485FA: the ground's own pieces, 0x485D0) |
| `TT_VS_DIEMASK` |  | twotowers_manual.c:10114 | (2.0.1) the death's input let through: a mask left from the blow before held it back -- he stood on, a playtest |
| `TT_VS_DIESET` |  | twotowers_manual.c:10115, twotowers_manual.c:10118, twotowers_manual.c:10118 | (2.0.1) Versus: the death's first state (44) set -- INP_DIE |
| `TT_VS_DISTLOG` |  | twotowers_manual.c:11467 | if (getenv("TT_VS_POSLOG")) { COOP_PS uint32_t tl; if (now - tl &gt; 500u) { tl = now; tt_dbg("[VSPOS] t %u P1 %.1f %.1f st %u \| P2 %.1f %.1f st %u\n", now, MEMF(coop_first_char + 0xF0), MEMF(coop_first_char + 0xF4), MEM32(coop_first_char + 0x408), MEMF(coop_p2… |
| `TT_VS_DMGLOG` | new | twotowers_manual.c:17330, twotowers_manual.c:19506 |  |
| `TT_VS_DOOMANY` |  | twotowers_manual.c:16865 | (1.9.9, Mount Doom: not the points at the lava's edge -- one put a hero into it, a playtest; the far side is in reach now, vs_doom_walk) |
| `TT_VS_DOOMCOLL` |  | twotowers_manual.c:2746, twotowers_manual.c:14203, twotowers_manual.c:14205 | (skipped: its ret 4 done here) |
| `TT_VS_DOOMDBG` |  | twotowers_manual.c:2745, twotowers_manual.c:9532, twotowers_manual.c:9554 (+2) |  |
| `TT_VS_DOOMKEEP` |  | twotowers_manual.c:9511, twotowers_manual.c:9734, twotowers_manual.c:9847 | (Mount Doom: vs_doom_walk carries them instead -- this one put player 2 back where he began pushing, every time) |
| `TT_VS_DOOMLOG` |  | twotowers_manual.c:9515 |  |
| `TT_VS_DOOMSPD` |  | twotowers_manual.c:9506, twotowers_manual.c:9506 | (open ground on the pathmap's own cells: not vs_pm_walk_at's -- its overlay (0x418C00) marks the cells round a character, and round a * troll player 2 found none open ahead of him, so was never carried, a playtest: "Player 2 doesn't seem to be able to walk ov… |
| `TT_VS_DOWN4TEST` |  | twotowers_manual.c:11766, twotowers_manual.c:11766 | (test) player 4 down alone; his state each second |
| `TT_VS_DOWNP` |  | twotowers_manual.c:11768, twotowers_manual.c:11768, twotowers_manual.c:11769 (+1) | if (getenv("TT_VS_DOWN4TEST") && tt_vs_tdm() && vs_state == 0 && vs_round == 1 && now - vs_round_t0 &gt; (uint32_t)atoi(getenv("TT_VS_DOWN4TEST"))) { /* (test) player 4 down alone; his state each second |
| `TT_VS_DOWNSHOT` |  | twotowers_manual.c:10094, twotowers_manual.c:10097 | (test) frames while he is down: every 400 ms to 4 s |
| `TT_VS_DOWNSHOTMS` |  | twotowers_manual.c:10097, twotowers_manual.c:10097 |  |
| `TT_VS_DRAWLOG` |  | twotowers_manual.c:9354 | (research) each hero's place and his model's copies of it, once a second |
| `TT_VS_EDGELOG` | new | twotowers_manual.c:4591, twotowers_manual.c:4595 |  |
| `TT_VS_ENDCODE` |  | twotowers_manual.c:11828, twotowers_manual.c:11828, twotowers_manual.c:11836 | the match over: back to the Versus menu (the level ended as a quit, EndMission(code); the front end's * screens on the way skipped, menus.c tt_vs_return) |
| `TT_VS_ENDTEST` | new | twotowers_manual.c:8152 |  |
| `TT_VS_ENEMYANY` |  | twotowers_manual.c:5808 | (B28: Conquest from the menu) |
| `TT_VS_ENEMYPCT` |  | twotowers_manual.c:5832, twotowers_manual.c:5832 |  |
| `TT_VS_ENTHIDELOG` |  | twotowers_manual.c:11035, twotowers_manual.c:11037, twotowers_manual.c:11071 |  |
| `TT_VS_ENTNOSHIELD` |  | twotowers_manual.c:10993 | for (j = 0; j &lt; coop_nwobjs; j++) { uint32_t q = coop_wobjs[j]; if (q &gt;= 0x10000u && MEM32(q) == 0x174980u && MEM32(q + 0x11C) == e && (MEM32(q + 0x5EC) & 1u) && (int32_t)MEM32(q + 0x2FC) &gt; 0 && (!sh \|\| (int32_t)MEM32(q + 0x2FC) &gt; (int32_t)MEM32(sh + 0x2FC)))… |
| `TT_VS_ENTR` |  | twotowers_manual.c:10977, twotowers_manual.c:10977 |  |
| `TT_VS_ENTSHIELDLOG` |  | twotowers_manual.c:10992 | for (j = 0; j &lt; coop_nwobjs; j++) { uint32_t q = coop_wobjs[j]; if (q &gt;= 0x10000u && MEM32(q) == 0x174980u && MEM32(q + 0x11C) == e && (MEM32(q + 0x5EC) & 1u) && (int32_t)MEM32(q + 0x2FC) &gt; 0 && (!sh \|\| (int32_t)MEM32(q + 0x2FC) &gt; (int32_t)MEM32(sh + 0x2FC)))… |
| `TT_VS_ENTSWEEP` |  | twotowers_manual.c:14739 | (1.9.9) the Ent's blow: his hands hold a prop of no |
| `TT_VS_F4C53` | new | versus_survival.inc:3006 |  |
| `TT_VS_F4CIN` | new | versus_survival.inc:3007, versus_survival.inc:3007 | (F4E) the graph's attack edge |
| `TT_VS_F4FGAP` | new | versus_survival.inc:3000, versus_survival.inc:3000 | if (f4f) { /* (F4F) more often: 1.4 s - 90 ms a round, 0.5 s from round 10; 2 + (R-1)/2 attackers, 6 at most |
| `TT_VS_F4FNOA0` | new | versus_survival.inc:3009 | (F4F) the attack target too |
| `TT_VS_F4GBLOWD` | new | versus_survival.inc:3055, versus_survival.inc:3055 |  |
| `TT_VS_F4IGAP` | new | versus_survival.inc:9056, versus_survival.inc:9056 |  |
| `TT_VS_F4KCAP` | new | versus_survival.inc:9020, versus_survival.inc:9020 | if (!getenv("TT_VS_OLDF4K") && !sv44_play() && !sv_boss_required && sv_kills &lt; sv_need - 3) { /* (F4K) the round's slow tail |
| `TT_VS_FALLDROP` |  | twotowers_manual.c:9420, twotowers_manual.c:9420 |  |
| `TT_VS_FARHITLOG` |  | twotowers_manual.c:15981 |  |
| `TT_VS_FEELLOG` | new | versus_hit_feel.inc:58, versus_hit_feel.inc:75 | { static int k; char bys[8]; snprintf(bys, sizeof bys, by &gt;= 0 ? "P%d" : "?", by + 1); /* (? : no blow of ours on him in the last 250 ms) |
| `TT_VS_FFA` |  | net.c:942, net.c:956, twotowers_manual.c:7292 (+1) | (or Free-for-all) |
| `TT_VS_FFAPLAYERS` |  | net.c:943, net.c:956, twotowers_manual.c:7293 | net_setenv("TT_VS_FFA", s_settings[ST_MODE] && np &gt;= 3 && s_settings[ST_VSKIND] == 2 ? "1" : NULL); /* (or Free-for-all) |
| `TT_VS_FIGDUMP` | new | heroes.c:9172 | (U203) test runs: the whole render as fig_&lt;name&gt;.bmp, its numbers in fig_dump.txt, beside the exe |
| `TT_VS_FIXEDDELAY` | new | twotowers_manual.c:8551, twotowers_manual.c:8580 | (one swing makes several boxes: the same move state within 450 ms. (v2, AI) Another state is the string's next blow, as * with three or four; one still due is kept, not replaced) |
| `TT_VS_FIXEDMUSIC` |  | versus.c:164 |  |
| `TT_VS_FIXEDSTART` |  | twotowers_manual.c:11225, twotowers_manual.c:11374 | (a new random start, as a new match's -- a playtest: "the same as if you started another game") |
| `TT_VS_FLEESHOT` |  | twotowers_manual.c:11094, twotowers_manual.c:11097 | (testing) frames of the flight |
| `TT_VS_FOEALL` |  | twotowers_manual.c:11457 |  |
| `TT_VS_FOEDIEOLD` |  | twotowers_manual.c:8603 |  |
| `TT_VS_FOEDIETEST` |  | twotowers_manual.c:11662, twotowers_manual.c:11662, twotowers_manual.c:11667 | (test: vs_foe_die on the two nearest player 1) |
| `TT_VS_FOEDMG` |  | twotowers_manual.c:8096, twotowers_manual.c:8096, versus_survival.inc:902 (+1) | float d = sv_old21() \|\| sv_wave &lt;= 20 ? 50.0f + 10.0f * (float)sv_wave : 250.0f + 4.0f * (float)(sv_wave - 20); int i = sv_find(be); /* (B21: slower past 20) |
| `TT_VS_FOEHP1` |  | twotowers_manual.c:11666 | (test) |
| `TT_VS_FOEHPLOG` |  | twotowers_manual.c:11676 | (research) the enemies' health as it drops, and who stood by |
| `TT_VS_FOEKILL` |  | twotowers_manual.c:11686, twotowers_manual.c:11688 | (test: the enemies felled) |
| `TT_VS_FOELOG` |  | twotowers_manual.c:8071, twotowers_manual.c:8087, twotowers_manual.c:11455 | rev4f_watch(now); /* (REV4F) player 1 frozen |
| `TT_VS_FOELOG2` |  | twotowers_manual.c:8011 |  |
| `TT_VS_FOENEAR` |  | twotowers_manual.c:11435, twotowers_manual.c:11435 | (test) |
| `TT_VS_FOEPREROUND` |  | twotowers_manual.c:3229, twotowers_manual.c:14640 | (1.9.9: no blow counts before the round begins) |
| `TT_VS_FOERESET` |  | twotowers_manual.c:10013, twotowers_manual.c:11234 | (1.9.9: off -- a playtest saw no enemies on the map with it; TT_VS_FOERESET: on, testing) |
| `TT_VS_FOESFX` |  | versus.c:373, versus.c:373 |  |
| `TT_VS_FORCESTR` | new | twotowers_manual.c:4554, twotowers_manual.c:4554 | for (t = 0; t &lt; 8 && strlen(c-&gt;c) &gt; 3 && !getenv("TT_VS_LONGSTR"); t++) c-&gt;c = S-&gt;combos[vs_cpu_rand(c) % (n ? n : 1)]; /* (v2, AI: YAAY, AYAA never paid whole) |
| `TT_VS_FREERANGED` |  | twotowers_manual.c:5373 | if (MEM8(st + 6 + 5) &gt; 64) vs_guard_t[who] = coop_now() \| 1u; } /* ((v2) a new attack press, a new knock back, the guard held: the CPU's cues) |
| `TT_VS_FRIENDLYFIRE` |  | twotowers_manual.c:15934 | { /* (2.1) Team Deathmatch: a teammate's blow or shot doesn't hurt (players 1 and 3, 2 and 4) |
| `TT_VS_GAMEFOESOUNDS` |  | versus.c:367 |  |
| `TT_VS_GAMEPROPSOUNDS` |  | twotowers_manual.c:18109 | (not ours, tt_gcall) |
| `TT_VS_GAMESOUNDS` |  | versus.c:335 |  |
| `TT_VS_GAMEVOICETEST` |  | twotowers_manual.c:11255, twotowers_manual.c:11256 |  |
| `TT_VS_GIVE` | new | twotowers_manual.c:9183 |  |
| `TT_VS_GLIDE` |  | twotowers_manual.c:11562, twotowers_manual.c:11565 | (test) "x,y;x,y;...": both heroes carried along these points, 8 units a second, |
| `TT_VS_GOAL` |  | twotowers_manual.c:9123, twotowers_manual.c:9123 | (1.9.7: the Versus menu's Rounds to win -- first to 3, 5 (the default: a match of up to 9) or 7) |
| `TT_VS_GUARDN` |  | twotowers_manual.c:7742, twotowers_manual.c:7742, twotowers_manual.c:19670 (+3) |  |
| `TT_VS_GUARDPCT` |  | twotowers_manual.c:11248, twotowers_manual.c:11248, twotowers_manual.c:19674 (+3) | for (w = 0; w &lt; 2; w++) if (vs_guard_broke[w]) { /* a guard broken (sub_00053090): the blow's harm |
| `TT_VS_HDIFF` |  | twotowers_manual.c:11470 |  |
| `TT_VS_HEADLOG` |  | twotowers_manual.c:11463 |  |
| `TT_VS_HEADMS` |  | twotowers_manual.c:11463, twotowers_manual.c:11463 |  |
| `TT_VS_HEALTHN` |  | twotowers_manual.c:8994, twotowers_manual.c:8994 | want = span &lt; 30.0f ? 2 : span &lt; 60.0f ? 3 : 4; /* (extra to the middle's: 3, 4 or 5 in all) |
| `TT_VS_HERO1` | new | versus_conquest.inc:2265 |  |
| `TT_VS_HERO2` | new | versus_conquest.inc:2265 |  |
| `TT_VS_HEROBYARENA` |  | options.c:895, options.c:908 | (with the Extra heroes mod: he is hero 4 there wearing the pick, heroes.c) |
| `TT_VS_HEROPCT` | new | twotowers_manual.c:19486, twotowers_manual.c:19487 |  |
| `TT_VS_HEROSFX` |  | versus.c:355, versus.c:355 | (3000: his steps, a little softer; 1.9.9: 0.75, was 0.4 -- "way too quiet") |
| `TT_VS_HITARC` |  | twotowers_manual.c:8331, twotowers_manual.c:8331, twotowers_manual.c:15948 (+3) | { /* (2.0.1) Versus: a player's blow or kick lands only in front of him -- within TT_VS_HITARC (100) degrees either side of where he * faces. A playtest: the Ent's kick (his moves fitted to his size) missed Gimli before him and threw player 2 behind him off *… |
| `TT_VS_HITDOWN` | new | twotowers_manual.c:4863, twotowers_manual.c:8560 | (v2, AI) him on the ground (falling, lying): the string under way ends there, as it does once he is well out of reach -- * the blows after a throw down went at the air or at a body lying (a fallen one is not hit, vs_on_ground). TT_VS_STRKEEP: * as before |
| `TT_VS_HITSCAN` |  | twotowers_manual.c:3179 | (research) who in the hit's argument |
| `TT_VS_HITSND` |  | twotowers_manual.c:8614, twotowers_manual.c:8614, twotowers_manual.c:8617 (+1) | (1.9.9: the flesh hit the game last played, as the comment says -- 0xE1 is the parry's clang) |
| `TT_VS_HITSTOPALL` | new | versus_hit_feel.inc:51 |  |
| `TT_VS_HITSTOPK` | new | versus_hit_feel.inc:29, versus_hit_feel.inc:29 |  |
| `TT_VS_HITSTOPMS` | new | versus_hit_feel.inc:52, versus_hit_feel.inc:52 |  |
| `TT_VS_HITTIME` | new | twotowers_manual.c:8431, twotowers_manual.c:8567, twotowers_manual.c:11683 |  |
| `TT_VS_HP` |  | twotowers_manual.c:7965, twotowers_manual.c:7965 | #define VS_TROLL_HP 4000 /* (1.9.9) Troll Battle: twice the health -- the clubs fell a troll in a few blows (a playtest). TT_VS_TROLLHP |
| `TT_VS_HPLOG` |  | twotowers_manual.c:6572 | (research) each hero's health going down, and how far apart they were |
| `TT_VS_HVV` | new | options.c:803 |  |
| `TT_VS_HWORDS` |  | twotowers_manual.c:11478 | (research) P1's words that changed (small integers only) |
| `TT_VS_IA2NOLEAD` | new | versus_conquest_b48_nav.inc:465, versus_ia_nativa.inc:164, versus_ia_nativa.inc:254 |  |
| `TT_VS_IA6BUDGET` | new | versus_ia_nativa.inc:218 |  |
| `TT_VS_IA6ENGAGE` | new | versus_ia_nativa.inc:218 |  |
| `TT_VS_IA7MAX` | new | versus_conquest_b48_nav.inc:413 | if (!getenv("TT_VS_OLDIA7") && now - last7 &gt;= 1000u) { /* (IA7) |
| `TT_VS_IALOG` | new | versus_ia_nativa.inc:18 | remembers the admission; ia2_tick, 120 ms / 700 ms / 1.5 s later, puts the target back, drops a leader * that is not a character and refills the arrows (OnSpawn does not: word +0x304, max +0x306). * ia2_recent lets the order dedupes (IA1, CQ14O, cq_engage) re… |
| `TT_VS_KDLOG` | new | twotowers_manual.c:19639 | if (h &lt;= 0) { MEM32(f + 0x2FC) = 1; vs4_set_down(v, now); tt_dbg("[VS4] P%d down (by P%d)\n", v + 1, by + 1); } /* (his fall counted once, vs4_frame) |
| `TT_VS_KEEPCAMANGLE` |  | twotowers_manual.c:10322 | (1.9.7) the level camera's turn (+0x60, last +0x84; about 0 elsewhere): on the Road to Helm's Deep it swung all about without the level's camera records, and the stick goes by it -- every hero ran in circles there |
| `TT_VS_KEEPCAST` |  | twotowers_manual.c:6120 | if (tt_vs_on() && rec &gt;= 0x10000u && vs_cq_army_cut(rec)) { eax = 0; esp += 12; return; } /* (C7L1) |
| `TT_VS_KEEPNAME` |  | twotowers_manual.c:5742 | static int vs_keep_type(uint32_t t, const char *n) /* (research) TT_VS_KEEPTYPES=5,11 keeps those types; TT_VS_KEEPNAME=prefix,prefix |
| `TT_VS_KEEPNULLMSG` |  | twotowers_manual.c:14310 |  |
| `TT_VS_KEEPORIGINPROPS` |  | twotowers_manual.c:8759 |  |
| `TT_VS_KEEPPM` |  | twotowers_manual.c:9275 |  |
| `TT_VS_KEEPPUSH` |  | twotowers_manual.c:9617 |  |
| `TT_VS_KEEPROHIRRIM` |  | twotowers_manual.c:5940 |  |
| `TT_VS_KEEPSEAMS` |  | twotowers_manual.c:9793 |  |
| `TT_VS_KEEPSECTORS` |  | twotowers_manual.c:11508 | (2.0.0: Westfold too -- its lost ground and player 1 were the heroes set under the ground, vs_place now) |
| `TT_VS_KEEPSTART` |  | twotowers_manual.c:6121, twotowers_manual.c:11208 | if (tt_vs_on() && rec &gt;= 0x10000u && vs_cq_army_cut(rec)) { eax = 0; esp += 12; return; } /* (C7L1) |
| `TT_VS_KEEPTHIN` |  | twotowers_manual.c:9830 | (1.9.9) not on the Hornburg Courtyard: its pathmap's walls round the yard are one cell thick with (unwalkable) open cells * past them, so they were taken for thin walls and opened -- the heroes walked out through the west wall into the stone and * fell, and t… |
| `TT_VS_KEEPTYPES` |  | twotowers_manual.c:5742 | static int vs_keep_type(uint32_t t, const char *n) /* (research) TT_VS_KEEPTYPES=5,11 keeps those types; TT_VS_KEEPNAME=prefix,prefix |
| `TT_VS_KEEPUPGRADES` |  | twotowers_manual.c:5389 | (Versus) the pause list (cursor 0x4B5800, items 0x4B5808: Options, Exit to Menu, |
| `TT_VS_KICKFALLMS` |  | twotowers_manual.c:9461, twotowers_manual.c:9461 | (1.9.9) only a kick off a ledge ends the round: a hero who walks or falls off on his own is just put back * (a playtest: "it should only register a round as won if someone is kicked off a ledge") |
| `TT_VS_KICKPCT` |  | twotowers_manual.c:3239, twotowers_manual.c:3239, twotowers_manual.c:19523 (+1) | { /* (1.9.7) a kick (the knock back, B) all but harmless: it throws him back, the blows do the harm -- at most * TT_VS_KICKPCT (2) per cent of his health a kick, whatever the game's contact said (Eomer's felled the * Uruk-hai at a blow, reported) |
| `TT_VS_KICKTEST` |  | twotowers_manual.c:11772, twotowers_manual.c:11772 | (test) player 1 "kicks" player 4: the game's knock back on him |
| `TT_VS_KILLLOG` |  | twotowers_manual.c:10885 | else { uint32_t h = coop_hero_n(w); int q = h &gt;= 0x10000u ? vs_src_player(MEM32(h + 0x4BC)) : 0; if (q &gt; 0 && q - 1 != w) k = q - 1; } /* (2.0.1: the game's own last attacker of his) |
| `TT_VS_KNOCK1V1` |  | twotowers_manual.c:10119 | (2.0.1: one on one too -- the death, not a knockdown; the next round stands him up, vs_frame) |
| `TT_VS_KNOCKDIST` |  | twotowers_manual.c:8518, twotowers_manual.c:8518, twotowers_manual.c:19612 (+1) |  |
| `TT_VS_KODEATHSHOTS` | new | versus_ko.inc:47, versus_ko.inc:50 |  |
| `TT_VS_KOHIDE` | new | versus_ko.inc:12, versus_ko.inc:66, versus_ko.inc:66 |  |
| `TT_VS_KOPROBE` | new | twotowers_manual.c:19779, twotowers_manual.c:19781 |  |
| `TT_VS_LEASH` |  | twotowers_manual.c:10764, twotowers_manual.c:10764 | (2.0.1: none -- every player free to go anywhere on the map; player 1 rubber-banded far from player 2, a playtest) |
| `TT_VS_LEGACYCAM` | new | twotowers_manual.c:10447, twotowers_manual.c:10747 | { int w = vs_sv_cam_who(); if (w == 0 && sv_cam_native() && !sv_zonecam(coop_first_char, coop_now(), 0)) { vs_cam_ours = 0; return; } /* (B24) the level's camera |
| `TT_VS_LIFT` |  | twotowers_manual.c:9469, twotowers_manual.c:9469 | (1.9.9) a hero set on a new spot: so far above the height he came from (TT_VS_LIFT, 8 units) that he drops onto the ground * there -- the ground's height is not known, and set under a rise he sank through it |
| `TT_VS_LOG` |  | twotowers_manual.c:6130 | (Versus) the level's cast and story are not made: its other characters (type 2 companions, 3 enemies), the * story's logic (5 damage zones, 11 the script's objects: triggers, waypoints, the battle manager; 19 trigger * volumes), its cut-scenes (16) and the co… |
| `TT_VS_LONGSTR` | new | twotowers_manual.c:4552, twotowers_manual.c:4553 | (v2, AI: YAAY, AYAA never paid whole) |
| `TT_VS_LOOP` |  | twotowers_manual.c:11824 | (B10b: 30 s with the buttons, or one chosen) |
| `TT_VS_MATLOG` |  | twotowers_manual.c:11486 |  |
| `TT_VS_MENUSTART` | new | twotowers_manual.c:17912 |  |
| `TT_VS_MODE` |  | options.c:1048 | (Find the Shield: TT_VS_MODE=1, testing only) |
| `TT_VS_MOVIES` |  | twotowers_manual.c:8015 | int tt_vs_frozen(void) { return tt_vs_on() && (vs_state == 3 \|\| !vs_have); } /* (and before the first round: nobody moves until the countdown ends) |
| `TT_VS_MUSDUMP` |  | twotowers_manual.c:11558 | (research) |
| `TT_VS_MUSICGAIN` |  | twotowers_manual.c:11244, twotowers_manual.c:11244 | { /* (1.9.7) the arena's battle music under the fight: its streams at TT_VS_MUSICGAIN (0.45), the characters' 3D * sounds at TT_VS_SFXGAIN (1.4); back to 1 out of Versus (tt_vs_audio_restore from the main tick) |
| `TT_VS_MUSICLOG` |  | twotowers_manual.c:17938 |  |
| `TT_VS_MUSIDX` |  | versus.c:165, versus.c:165 | (test) |
| `TT_VS_N` | new | options.c:679, options.c:772, options.c:780 (+1) | (test runs of three or four: the extra players the CPU unless told) |
| `TT_VS_NAMEY` | new | versus_ui10.inc:40, versus_ui10.inc:40 |  |
| `TT_VS_NBOMB` |  | twotowers_manual.c:5947, twotowers_manual.c:5947 | h ^= h &gt;&gt; 16; h *= 0x85EBCA6Bu; h ^= h &gt;&gt; 13; h *= 0xC2B2AE35u; h ^= h &gt;&gt; 16; /* (a full mix: names a letter apart -- "..cartB_gate", "..cartC_gate" -- came out alike) |
| `TT_VS_NENEMY` |  | twotowers_manual.c:5829, twotowers_manual.c:5829 | (B19 Survival: 8, every one of them) |
| `TT_VS_NO4P` | new | options.c:751, twotowers_manual.c:19382 |  |
| `TT_VS_NO8P` | new | options.c:773 | (B12: 5 to 8, a probe) |
| `TT_VS_NO9HUMAN` | new | versus_ai9.inc:29, versus_ai9.inc:70 |  |
| `TT_VS_NO9RETREAT` | new | versus_ai9.inc:29, versus_ai9.inc:125 |  |
| `TT_VS_NO9SEP` | new | versus_ai9.inc:29, versus_ai9.inc:93 |  |
| `TT_VS_NO9SPLIT` | new | versus_ai9.inc:29, versus_ai9.inc:48, versus_ai9.inc:53 | 1 the split: does q count on a target of me's (with sides, its own side only) |
| `TT_VS_NO9TACT` | new | versus_ai9.inc:29, versus_ai9.inc:85, versus_ai9.inc:152 (+2) |  |
| `TT_VS_NOALLPROPHIT` |  | twotowers_manual.c:18422 |  |
| `TT_VS_NOANYCAM` |  | twotowers_manual.c:6123 |  |
| `TT_VS_NOASSIST` | new | versus_hit_assist.inc:10 | its maker's @FlagAttacking (+0x466) is up: player 1's from the box's first frame, the others' (their own motions in * player 1's hero machine) for 100-150 ms of it. Bot runs (b9an): 2 swings in 3 by players 2-4 passed a foe within reach * in front, untouched;… |
| `TT_VS_NOATKFLAG` | new | versus_hit_assist.inc:11 | its maker's @FlagAttacking (+0x466) is up: player 1's from the box's first frame, the others' (their own motions in * player 1's hero machine) for 100-150 ms of it. Bot runs (b9an): 2 swings in 3 by players 2-4 passed a foe within reach * in front, untouched;… |
| `TT_VS_NOBATTLEMGR` |  | twotowers_manual.c:6122 |  |
| `TT_VS_NOBLAST` |  | twotowers_manual.c:8713 |  |
| `TT_VS_NOBOMBAIM` |  | twotowers_manual.c:6933 |  |
| `TT_VS_NOBOMBSHAKE` |  | twotowers_manual.c:8720 | the level's own camera shake by it (camShakeObj, kept with the camera's objects; the story set them off): its @Activate |
| `TT_VS_NOCAM` |  | twotowers_manual.c:10195, twotowers_manual.c:10448, twotowers_manual.c:10686 (+1) |  |
| `TT_VS_NOCAMLOS` |  | twotowers_manual.c:10266 |  |
| `TT_VS_NOCAMREDO` |  | twotowers_manual.c:2932 | (Versus: ours, before the frame's view is made of it) |
| `TT_VS_NOCAMS` |  | twotowers_manual.c:6124 | (the level's camera: its paths, parameters, transitions and trigger planes; 1.9.7: the display changes as the heroes move between parts (dfxChange*: left out, the parts past where they began were never shown -- Gates of Moria, Fangorn); and Orthanc's CenterCa… |
| `TT_VS_NOCOVER` |  | menus.c:1624 |  |
| `TT_VS_NODFX` |  | twotowers_manual.c:6123 |  |
| `TT_VS_NODMGNUM` | new | versus_hit_feel.inc:45, versus_hit_feel.inc:89 |  |
| `TT_VS_NODROP` | new | versus_ai5.inc:270 |  |
| `TT_VS_NODZ` | new | twotowers_manual.c:4389 | (25 degrees off him) |
| `TT_VS_NOEDGE` | new | twotowers_manual.c:4664, twotowers_manual.c:4726, twotowers_manual.c:4768 (+3) | (block 5, log: the edge stopped it) |
| `TT_VS_NOEDGEGUARD` |  | twotowers_manual.c:9371, twotowers_manual.c:9420, twotowers_manual.c:19163 |  |
| `TT_VS_NOENEMIES` |  | twotowers_manual.c:5808, versus.c:186, versus_survival.inc:2168 | (B28: Conquest from the menu) |
| `TT_VS_NOENTHANDS` |  | twotowers_manual.c:11049 |  |
| `TT_VS_NOENTHIDE` |  | twotowers_manual.c:11022 |  |
| `TT_VS_NOENTJUDGE` |  | twotowers_manual.c:10978 |  |
| `TT_VS_NOENTREACH` |  | twotowers_manual.c:11062 | (2.0.0) the level's enemies keep off his bulk -- 4.5 units off, past the sweep's 3 -- and his |
| `TT_VS_NOEXTRASKIN` | new | heroes.c:5041 |  |
| `TT_VS_NOFALLLOSS` |  | twotowers_manual.c:9372, twotowers_manual.c:9389, twotowers_manual.c:9400 (+2) | if (zmax - z &lt; 2.5f && (z &gt; vs_safe[w][2] - 40.0f \|\| (!getenv("TT_VS_OLDFALL") && z &gt; vs_floor(x, y)))) { /* (landed lower, not falling still: his new ground becomes * safe once he stands -- 1.9.9: any drop, so long as he is above the level's lowest ground th… |
| `TT_VS_NOFEEL` | new | versus_hit_feel.inc:11, versus_hit_feel.inc:72 | - TT_VS_NOHITSTOP: a hit-stop -- the world's time slowed to TT_VS_HITSTOPK (0.15) for TT_VS_HITSTOPMS (60 ms; a heavy * blow, 12 per cent of his health or more, 1.6 times that), only when a person struck or was struck (TT_VS_HITSTOPALL: the * CPU's blows amon… |
| `TT_VS_NOFIGPORT` | new | heroes.c:9139 |  |
| `TT_VS_NOFLANK` | new | versus_ai5.inc:248 |  |
| `TT_VS_NOFLEE` |  | twotowers_manual.c:11087 | if (on[w] && (who[w] != h \|\| !coop_down[w])) { if (hid[w]) vs_show(who[w], 1); on[w] = hid[w] = 0; } /* (stood up again: seen again) |
| `TT_VS_NOFOEHITSND` |  | twotowers_manual.c:11668 | (2.0.0) an enemy's health dropping (any blow, any shot): the hit's sound at him, through the port's |
| `TT_VS_NOFOERESET` |  | twotowers_manual.c:8002 |  |
| `TT_VS_NOFREE` |  | twotowers_manual.c:11274 | if (getenv("TT_VS_STUCKFIX")) { vs_pushloop_frame(); vs_turnfix_frame(); } /* (2.0.3, later: the stuck troll's helps off -- a playtest asked for them gone; TT_VS_STUCKFIX: on) |
| `TT_VS_NOFREEPUT` |  | twotowers_manual.c:11310 | (still held: back on his last safe ground) |
| `TT_VS_NOGATES` |  | twotowers_manual.c:9871 | static int in[VS_MAXP][8]; static unsigned lv = ~0u; uint32_t lvl = MEM32(0x1BB2A4u); int w, g, nh = tt_coop_nplayers() &gt; VS_MAXP ? VS_MAXP : tt_coop_nplayers(), ng = (int)(sizeof vs_gate_tab / sizeof vs_gate_tab[0]); /* (C2: every player) |
| `TT_VS_NOGRIDSPOTS` |  | twotowers_manual.c:16880 |  |
| `TT_VS_NOGROUNDPLACE` |  | twotowers_manual.c:9079 |  |
| `TT_VS_NOGUARD4` | new | twotowers_manual.c:19669, versus_hit_assist.inc:41 | { /* his guard held, facing the striker: parried |
| `TT_VS_NOGUARDBREAK` |  | twotowers_manual.c:7737 |  |
| `TT_VS_NOHEAVYDOWN` | new | twotowers_manual.c:19622 | (v2, AI) the blows that throw him down |
| `TT_VS_NOHITFLASH` | new | versus_hit_feel.inc:49 |  |
| `TT_VS_NOHITRUMBLE` | new | versus_hit_feel.inc:34, versus_hit_feel.inc:59 | { static int k; char bys[8]; snprintf(bys, sizeof bys, by &gt;= 0 ? "P%d" : "?", by + 1); /* (? : no blow of ours on him in the last 250 ms) |
| `TT_VS_NOHITSND` |  | twotowers_manual.c:8613 |  |
| `TT_VS_NOHITSTOP` | new | versus_hit_feel.inc:51 |  |
| `TT_VS_NOINTRO` | new | twotowers_manual.c:10024, versus_conquest.inc:2914, versus_conquest.inc:2922 | if (sv_on()) sv8e_hint(); /* (F8E) |
| `TT_VS_NOJIGGLE` |  | twotowers_manual.c:9065 |  |
| `TT_VS_NOKEEP` |  | menus.c:502 |  |
| `TT_VS_NOKNOCKPUSH` |  | twotowers_manual.c:8504, twotowers_manual.c:19605 |  |
| `TT_VS_NOLEASH` |  | twotowers_manual.c:10775, twotowers_manual.c:19765 | (v2: with three or four, vs4_leash's rule for all) |
| `TT_VS_NOMAPWALL` |  | twotowers_manual.c:10789, twotowers_manual.c:19769 | (not one knocked flying: a kick off a ledge still throws him off) |
| `TT_VS_NOMODELCENTRE` |  | twotowers_manual.c:9327 |  |
| `TT_VS_NOMOREHEALTH` |  | twotowers_manual.c:8985 | (2.0.1) more health about the map: 3 to 5 in all by its size, at the level's own good standing places, |
| `TT_VS_NOMSGQUEUE` | new | twotowers_manual.c:8231, versus_conquest.inc:3167, versus_survival.inc:7351 (+3) | n.posted = now; /* (UI9A) |
| `TT_VS_NOMUSIC` |  | twotowers_manual.c:10050, versus.c:178 | (1.9.9) once a level load (coop_level_n), not once a level index: the second match on an arena (Amon Hen twice * running, a playtest) had no music at all |
| `TT_VS_NOMUSICWATCH` |  | twotowers_manual.c:11260 | (2.0.3) the music gone quiet in a round: started again. A playtest: no |
| `TT_VS_NOP1SKIN` |  | heroes.c:9086, heroes.c:9091 | Mount Doom: Isildur's level -- hero 4 there, wearing the pick |
| `TT_VS_NOPARRYSND` |  | twotowers_manual.c:8630 |  |
| `TT_VS_NOPATHROOM` |  | twotowers_manual.c:11557 | (test) |
| `TT_VS_NOPICKUPS` |  | twotowers_manual.c:8970 |  |
| `TT_VS_NOPORTHOLD` |  | twotowers_manual.c:11356 |  |
| `TT_VS_NOPROJ` |  | twotowers_manual.c:7037 |  |
| `TT_VS_NOPVP` |  | twotowers_manual.c:14647 |  |
| `TT_VS_NORAY` | new | twotowers_manual.c:10352 |  |
| `TT_VS_NOREDIE` | new | twotowers_manual.c:7900 | (B9) Versus: the level script's death (@ObjectDie) of the round's last blow can come after the round's revival, him at * full health then: taken as his going down, the countdown waited on him for good (bots: 5 runs stuck). Passed over while he * has more than… |
| `TT_VS_NORESPIC` |  | twotowers_manual.c:12631 |  |
| `TT_VS_NORESTART` |  | menus.c:1711, menus.c:1793, menus.c:2686 | (1.9.9) the restart note at the top: its title the match, its line the round (B10b: its third line the bots' level) |
| `TT_VS_NORESULTS` |  | twotowers_manual.c:8020, twotowers_manual.c:8139, twotowers_manual.c:8146 (+4) | (The128ReBits v2, B10b) the end of a match's buttons (versus_end10.inc; the pads and the mouse in menus.c): tt_vs_end_choice * 1 Rematch, 2 Swap sides, 3 Change heroes -- live 1.5 s after the match is won (a blow pressed at the end chooses nothing); * the res… |
| `TT_VS_NORIM` | new | twotowers_manual.c:4574 |  |
| `TT_VS_NORINGOUT` |  | twotowers_manual.c:8512, twotowers_manual.c:10811 | { /* (2.0.1) at a ledge with a rim the game's push stops at: on Orthanc's top (no further than 33 units from its middle, the * parapet's ring; the summit's square is walled: none there), a kick that finds him within 9 units of it carries him over (a playtest:… |
| `TT_VS_NOSFXVOL` |  | twotowers_manual.c:6124 | (the level's camera: its paths, parameters, transitions and trigger planes; 1.9.7: the display changes as the heroes move between parts (dfxChange*: left out, the parts past where they began were never shown -- Gates of Moria, Fangorn); and Orthanc's CenterCa… |
| `TT_VS_NOSHIELDSND` |  | twotowers_manual.c:10928 | { /* (1.9.9) the shield's own sounds, as on the campaign's shield orcs: the blow rings on it (0x82EB0's clang for a * blocked blow, 0xDD), the orc grunts under it; its breaking, the heavier crack (0xE1 with it) and his cry. * TT_VS_NOSHIELDSND: none |
| `TT_VS_NOSPREAD` |  | twotowers_manual.c:11229, twotowers_manual.c:11385, twotowers_manual.c:11390 (+1) | { extern int tt_vs_spot_from(float x0, float y0, float lo, float want, float hi, float *p); extern int tt_vs_spot_from_good(float x0, float y0, float lo, float want, float hi, float *p); float q[3]; /* (1.9.9) player 2 at one of the level's own points that fa… |
| `TT_VS_NOSTABRULE` |  | twotowers_manual.c:8465 |  |
| `TT_VS_NOSTANCEFIX` |  | twotowers_manual.c:18389 |  |
| `TT_VS_NOSTATS` | new | versus_ai9.inc:238 |  |
| `TT_VS_NOSTRAIM` | new | twotowers_manual.c:5019 | (v2, AI: him off to its side mid-string -- the next blow turned on him; |
| `TT_VS_NOSWINGJUDGE` |  | twotowers_manual.c:8339, twotowers_manual.c:8577, twotowers_manual.c:19579 | (1.9.9) judged on every arena, not only where the game's own contact never lands: that contact needs the blade to * sweep through the other, so a blow from the side or behind -- or on Frodo, small and close -- often missed (a playtest: * "only if their oppone… |
| `TT_VS_NOTGT` |  | twotowers_manual.c:6957, versus_arrow.inc:50 | (test) |
| `TT_VS_NOTURN` | new | twotowers_manual.c:5013 | (v2, AI) a string's first button only facing him: a third of the swings were at no one, him behind (the stick let go * after its step back or its circling). Turned to him with the stick for up to 0.5 s, then the string goes anyway |
| `TT_VS_NOTURNFIX` |  | twotowers_manual.c:9715 |  |
| `TT_VS_NOUNSTICK` |  | twotowers_manual.c:9733 | COOP_PS float px[VS_MAXP], py[VS_MAXP], sx[VS_MAXP], sy[VS_MAXP], sz2[VS_MAXP]; COOP_PS uint32_t tmv[VS_MAXP], tstep[VS_MAXP], hold[VS_MAXP]; COOP_PS int steps[VS_MAXP]; COOP_PS unsigned lv = ~0u; /* (C2: every player) |
| `TT_VS_NOUPFIX` | new | versus_ai9.inc:218 |  |
| `TT_VS_NOVIEWEYE` |  | twotowers_manual.c:2936 |  |
| `TT_VS_NOVOICES` |  | versus.c:463 |  |
| `TT_VS_NOVSHOTS` |  | twotowers_manual.c:8370, versus_arrow.inc:8 | if(vs_b4_on())return; /* native contact owns projectile damage and shot statistics |
| `TT_VS_NOWALKFREE` |  | twotowers_manual.c:9647 |  |
| `TT_VS_ORTHFLOOR` |  | twotowers_manual.c:9392, twotowers_manual.c:9392 |  |
| `TT_VS_ORTHLEVELCAM` |  | twotowers_manual.c:10224, twotowers_manual.c:10496 | (1.9.7) Orthanc: the story's own circling camera |
| `TT_VS_ORTHLOG` |  | twotowers_manual.c:10807, twotowers_manual.c:10808 |  |
| `TT_VS_ORTHMAX` |  | twotowers_manual.c:10805, twotowers_manual.c:10805 | if (MEM32(0x1BB2A4u) == 12u && vs_have && !getenv("TT_VS_ORTHNOWALL")) { /* (1.9.9) Orthanc's summit: no further than TT_VS_ORTHMAX (33) units * from the tower's middle. Its pathmap has no edge there (open all round, the parapet's ring half walkable), so a he… |
| `TT_VS_ORTHNOWALL` |  | twotowers_manual.c:9380, twotowers_manual.c:9392, twotowers_manual.c:9965 (+2) | (1.9.9) Orthanc's summit (level 13): inside its walls, 15.8 units each way -- |
| `TT_VS_ORTHR` |  | twotowers_manual.c:11399, twotowers_manual.c:11399 | if (MEM32(0x1BB2A4u) == 12u && !getenv("TT_VS_ORTHSTART")) { /* (1.9.7) Orthanc: its camera circles the tower's middle * (0, 0), looking in from outside the hero (as in the story, observed: the eye 20 units further out, 8.5 up), so * the stick's left and righ… |
| `TT_VS_ORTHSQ` |  | twotowers_manual.c:10797, twotowers_manual.c:10797 | if (MEM32(0x1BB2A4u) == 13u && vs_have && !getenv("TT_VS_ORTHNOWALL")) { /* (1.9.9) Orthanc's summit (level 13): inside its walls, 15.8 units each way -- * a kick or a push that would carry him through them stops there |
| `TT_VS_ORTHSTART` |  | twotowers_manual.c:11395 | (1.9.7) Orthanc: its camera circles the tower's middle |
| `TT_VS_OUT` |  | twotowers_manual.c:5736 | (snprintf: declared near the top) |
| `TT_VS_OWNEXP` |  | twotowers_manual.c:7266, twotowers_manual.c:11117 | (1.9.7, Versus: at the top level, the bar full) |
| `TT_VS_OWNUPGRADES` |  | twotowers_manual.c:3104 |  |
| `TT_VS_P1MOVELOG` |  | twotowers_manual.c:11359 | (research) |
| `TT_VS_P1SKIN` |  | heroes.c:6859, heroes.c:6859 | testing: Versus on Mount Doom, player 1 a retail hero |
| `TT_VS_P1TELE` |  | twotowers_manual.c:11270, twotowers_manual.c:11271 | (testing: "x,y,z,ms" -- player 1 put there once) |
| `TT_VS_P2AT` |  | twotowers_manual.c:11691, twotowers_manual.c:11692 | (test: player 2 put on a spot, his ammo 3) |
| `TT_VS_P2FOLLOW` |  | twotowers_manual.c:11259 | (test) |
| `TT_VS_PACE` | new | twotowers_manual.c:4527 |  |
| `TT_VS_PARRYSND` |  | twotowers_manual.c:8629, twotowers_manual.c:8629 |  |
| `TT_VS_PICKLOG` |  | twotowers_manual.c:6133, twotowers_manual.c:8805, twotowers_manual.c:8840 (+2) | (research) the level's pickups' records |
| `TT_VS_PICKTEST` |  | twotowers_manual.c:8973, twotowers_manual.c:8973 |  |
| `TT_VS_PICKTEST2` |  | twotowers_manual.c:11704 | (test) each 4 s a pickup of the next kind under player 1, his health and ammo lowered first |
| `TT_VS_PKAGE0` |  | twotowers_manual.c:8881, twotowers_manual.c:11685 | (test: its age kept new -- the item never grew in: only the glow showed) |
| `TT_VS_PKAMMO` |  | twotowers_manual.c:8965, twotowers_manual.c:8965 |  |
| `TT_VS_PKATSTART` |  | twotowers_manual.c:8977, twotowers_manual.c:10008, twotowers_manual.c:10073 | (where they stand now) |
| `TT_VS_PKGLOW` |  | twotowers_manual.c:8950, twotowers_manual.c:8950 | (2.0.1: 3, was 4 -- the level's pool of drops shared by more of them) |
| `TT_VS_PKHEALTH` |  | twotowers_manual.c:8965, twotowers_manual.c:8965 |  |
| `TT_VS_PKTEST3` |  | twotowers_manual.c:11699 | (test) player 1 hurt and short, put on the health then an ammo pickup |
| `TT_VS_PKTEST4` |  | twotowers_manual.c:11694 | (test) player 1 at full health on the health pickup (not taken), then hurt there (taken) |
| `TT_VS_PKTEST5` | new | twotowers_manual.c:8934 | (test) the level's pickups that show, and player 1 hurt on the first health one |
| `TT_VS_PLACEUP` |  | twotowers_manual.c:9088, twotowers_manual.c:9088 | (a short drop onto it: set on it exactly the model was often never drawn, below) |
| `TT_VS_PLAINSALLIN` |  | twotowers_manual.c:17158 | (2.1) not on the Plains of Rohan: there the level's own test -- with every part "in", the heroes on its |
| `TT_VS_PLTEST` |  | twotowers_manual.c:9597, twotowers_manual.c:9628, twotowers_manual.c:9628 (+3) | (under 1.25 units in the half second: 2.5 a second) |
| `TT_VS_PMDUMP` |  | twotowers_manual.c:9795, twotowers_manual.c:9797, twotowers_manual.c:9860 (+1) | (test) each pathmap's cells, a PGM |
| `TT_VS_PMGRID` | new | twotowers_manual.c:19814, twotowers_manual.c:19815 | (research) the open ground over a box, once a level |
| `TT_VS_PMLIST` |  | twotowers_manual.c:10138 |  |
| `TT_VS_PMNEAR` |  | twotowers_manual.c:11344 | (research) the pathmap's own cells round each hero |
| `TT_VS_PMRAW` | new | twotowers_manual.c:19805, twotowers_manual.c:19806 | (research) one pathmap's cells |
| `TT_VS_POSLOG` |  | twotowers_manual.c:10772, twotowers_manual.c:11466, twotowers_manual.c:11513 | if (lvl != coop_level_n \|\| vs_state == 3) { lvl = coop_level_n; for (w = 0; w &lt; 2; w++) { px[w] = MEMF(h[w] + 0xF0); py[w] = MEMF(h[w] + 0xF4); } memset(was_walk, 0, sizeof was_walk); return; } /* (2.0.0: was_walk too -- left at 1 from * the last arena, on th… |
| `TT_VS_PROJFLIP` |  | twotowers_manual.c:2190 | (Versus) a hero's arrow or thrown axe: the update skips any character of the shooter's side (roles 1, 2, 0x17) * it touches. For its update the other hero is an enemy (role 3), then a hero again |
| `TT_VS_PROPDEACT` |  | twotowers_manual.c:11526 | (test: @Deactivate, vtable +0x30 with 0) |
| `TT_VS_PROPLIST` |  | twotowers_manual.c:11269 | (testing) |
| `TT_VS_PROPLOG` |  | twotowers_manual.c:11524 | { uint32_t a1[1]; a1[0] = o; tt_gcall(0x000C67B0u, 0x0043C5E8u, 1, a1); } /* (@ObjectCollisionOff: out of the collision world, 0x43C5E8) |
| `TT_VS_PROPSINK` |  | twotowers_manual.c:11527, twotowers_manual.c:11527, twotowers_manual.c:11527 | if (getenv("TT_VS_PROPDEACT")) { uint32_t a1[1]; a1[0] = 0; tt_gcall(MEM32(MEM32(o) + 0x30u), o, 1, a1); } /* (test: @Deactivate, vtable +0x30 with 0) |
| `TT_VS_PROPSOFF` |  | twotowers_manual.c:11519 | (1.9.9: off unless asked -- the props are the level's breakables, the log across Amon Hen's path too: without their collision no blow broke anything, a playtest) |
| `TT_VS_PXDROP` |  | twotowers_manual.c:19164, twotowers_manual.c:19164 |  |
| `TT_VS_RAYLOG` | new | twotowers_manual.c:10559 |  |
| `TT_VS_REACH` |  | twotowers_manual.c:8539, twotowers_manual.c:8539, twotowers_manual.c:19466 (+1) |  |
| `TT_VS_REALDEATH` |  | twotowers_manual.c:10119, twotowers_manual.c:11621, twotowers_manual.c:19202 | (2.0.1: one on one too -- the death, not a knockdown; the next round stands him up, vs_frame) |
| `TT_VS_RESETSPOTS` |  | twotowers_manual.c:9219, twotowers_manual.c:9964 | (2.0.0: Westfold) |
| `TT_VS_RESOVL` |  | twotowers_manual.c:12777 | int tt_vs_res_overlay(CoopOvlQuad *q) /* (coop_overlay) the panel behind the results |
| `TT_VS_RESTARTTEST` | new | twotowers_manual.c:11217, twotowers_manual.c:11217 | (test) the restart asked once |
| `TT_VS_RINGOUT` |  | twotowers_manual.c:8513, twotowers_manual.c:8513 |  |
| `TT_VS_RINGR` |  | twotowers_manual.c:8512, twotowers_manual.c:8512 | { /* (2.0.1) at a ledge with a rim the game's push stops at: on Orthanc's top (no further than 33 units from its middle, the * parapet's ring; the summit's square is walled: none there), a kick that finds him within 9 units of it carries him over (a playtest:… |
| `TT_VS_ROHANANY` |  | twotowers_manual.c:16861, twotowers_manual.c:16880 | (1.9.9, the Plains of Rohan: the |
| `TT_VS_SAFEWIN` |  | twotowers_manual.c:9411, twotowers_manual.c:9411 | (2.0.0: 1 s, was 0.45 -- under 35 frames a second the eight samples, 50 ms apart at least, spanned more and none ever counted) |
| `TT_VS_SECBOX` |  | twotowers_manual.c:11476 |  |
| `TT_VS_SECLOG` |  | twotowers_manual.c:11481 | (research) which sector each hero is in |
| `TT_VS_SFXGAIN` |  | twotowers_manual.c:11245, twotowers_manual.c:11245 |  |
| `TT_VS_SHIELDBREAKTEST` |  | twotowers_manual.c:11743, twotowers_manual.c:11743 | (test) blows on the shield |
| `TT_VS_SHIELDHITS` |  | twotowers_manual.c:10913, twotowers_manual.c:10913, twotowers_manual.c:10920 (+1) |  |
| `TT_VS_SHIELDKIND` |  | twotowers_manual.c:9145, twotowers_manual.c:9145 |  |
| `TT_VS_SHIELDTEST` |  | twotowers_manual.c:9190 | (testing: player 1 to the shield) |
| `TT_VS_SHOTCONE` |  | twotowers_manual.c:8383, twotowers_manual.c:8383, twotowers_manual.c:8410 (+1) | else { /* (2.0.1) only one he aims at: within TT_VS_SHOTCONE (35) degrees of where he faces and 40 units -- the one he has locked * on if he is so, else the best in line. A playtest: player 1's arrows found player 4 from anywhere, any way he faced * (the near… |
| `TT_VS_SHOTS` |  | twotowers_manual.c:11599, twotowers_manual.c:11599, twotowers_manual.c:11607 (+1) | if (getenv("TT_VS_SPOTTOUR") && vs_state == 0 && now - vs_round_t0 &gt; 2000u) { /* (test) the heroes taken to each start point in turn, a frame at each |
| `TT_VS_SHOTSMS` |  | twotowers_manual.c:11608, twotowers_manual.c:11608 | if (getenv("TT_VS_SHOTS") && vs_state == 0) { COOP_PS uint32_t nx; COOP_PS int k; extern void xbox_PresentDumpRequest(const char *path); char pth[300]; uint32_t el = now - vs_round_t0; /* (test) a frame each second of play |
| `TT_VS_SHOTSN` |  | twotowers_manual.c:11608, twotowers_manual.c:11608 | if (getenv("TT_VS_SHOTS") && vs_state == 0) { COOP_PS uint32_t nx; COOP_PS int k; extern void xbox_PresentDumpRequest(const char *path); char pth[300]; uint32_t el = now - vs_round_t0; /* (test) a frame each second of play |
| `TT_VS_SHSHOT` |  | twotowers_manual.c:10922, twotowers_manual.c:10922, twotowers_manual.c:11614 (+1) | (testing) |
| `TT_VS_SMALLCD` |  | twotowers_manual.c:12941 | the countdown in the rating word's big letters, in the middle |
| `TT_VS_SNDFAR` |  | twotowers_manual.c:18079 |  |
| `TT_VS_SNDNEAR` |  | twotowers_manual.c:18080, twotowers_manual.c:18080 |  |
| `TT_VS_SPOTIDX` |  | twotowers_manual.c:16910, twotowers_manual.c:16910, twotowers_manual.c:16947 | (test) |
| `TT_VS_SPOTLOG` |  | twotowers_manual.c:16858, twotowers_manual.c:16864, twotowers_manual.c:16887 (+1) | if (MEM32(0x1BB2A4u) == 6u && !getenv("TT_VS_ROHANANY") && (x &lt; -156.0f \|\| x &gt; -7.0f \|\| y &lt; -317.0f \|\| y &gt; -212.0f)) return 0; /* (1.9.9, the Plains of Rohan: the * start's field only (its Sector_01, south of the village's Sector_02 that overlaps it) -- a her… |
| `TT_VS_SPOTPICK` |  | twotowers_manual.c:16907, twotowers_manual.c:16907, twotowers_manual.c:16947 | (test) the point nearest x,y |
| `TT_VS_SPOTS` |  | twotowers_manual.c:11403, twotowers_manual.c:11403 | (test: the heroes' starts) |
| `TT_VS_SPOTTOUR` |  | twotowers_manual.c:11597, twotowers_manual.c:11598 | (test) the heroes taken to each start point in turn, a frame at each |
| `TT_VS_SPOTUP` |  | twotowers_manual.c:16859, twotowers_manual.c:16859 | (the ground near its lowest: Fangorn's spawners up in the trees, 40 over it, were taken -- the heroes fell into a cleft) |
| `TT_VS_SPREAD` |  | twotowers_manual.c:9214, twotowers_manual.c:9214 | (2.1: four players -- the teams, or everyone, well apart) |
| `TT_VS_STABPCT` |  | twotowers_manual.c:8480, twotowers_manual.c:8480, twotowers_manual.c:8486 (+11) | vs_b5_stab(a, w); /* (block 5: log only) |
| `TT_VS_STALEDIE` |  | twotowers_manual.c:7970 | (2.0.3) a round not yet begun or just begun |
| `TT_VS_STATELOG` |  | twotowers_manual.c:11657 |  |
| `TT_VS_STRICTSTART` |  | twotowers_manual.c:17913 | (1.9.8) |
| `TT_VS_STRIPALL` |  | twotowers_manual.c:12879 |  |
| `TT_VS_STRIPDUMP` |  | twotowers_manual.c:12881 |  |
| `TT_VS_STRIPLOG` |  | twotowers_manual.c:12879 |  |
| `TT_VS_STRKEEP` | new | twotowers_manual.c:4867, twotowers_manual.c:5017 | behind = bh_t[k] && now - bh_t[k] &gt;= 300u && c-&gt;c && c-&gt;ck &lt; (int)strlen(c-&gt;c); /* (all pressed: the verdict is waited on) |
| `TT_VS_STRSTICK` | new | twotowers_manual.c:5018 | if (c-&gt;plan == 1 && fgnd && !getenv("TT_VS_STRKEEP")) { if (df &gt; approach) vs_cpu_stick(o, dx, dy, vs_b5_dz(6000.0f, fcos, ma)); else if (df &lt; approach - 1.2f) vs_cpu_stick(o, -dx, -dy, 8000.0f); } /* (v2, AI: him down -- it waits by him for him to get up) |
| `TT_VS_STUCKFIX` |  | twotowers_manual.c:9995, twotowers_manual.c:11273, twotowers_manual.c:11290 (+3) | (2.0.3, later: the stuck troll's helps off -- a playtest asked for them gone; TT_VS_STUCKFIX: on) |
| `TT_VS_SURVIVAL` | new | options.c:1050 | (B19) Survival |
| `TT_VS_SURVN` | new | twotowers_manual.c:5829, twotowers_manual.c:5829 | (B19 Survival: 8, every one of them) |
| `TT_VS_SWAPMUSIC` |  | versus.c:186, versus_survival.inc:2168 | Native bank sound, same six arguments as the existing pickup calls. * Boss uses local PCM to guarantee the documented 0.75 rate, without * guessing the native pitch parameter's units. |
| `TT_VS_SWINGLOG` |  | twotowers_manual.c:4752, twotowers_manual.c:4868, twotowers_manual.c:5023 (+11) | behind = bh_t[k] && now - bh_t[k] &gt;= 300u && c-&gt;c && c-&gt;ck &lt; (int)strlen(c-&gt;c); /* (all pressed: the verdict is waited on) |
| `TT_VS_TAKE` | new | twotowers_manual.c:9176 |  |
| `TT_VS_TDM` |  | net.c:941, net.c:956, twotowers_manual.c:7295 | (Versus with four: Team Deathmatch) |
| `TT_VS_TDMKEEP` |  | twotowers_manual.c:9966 | (2.1) four players: every round from the match's two far spots, the teams apart (going on from |
| `TT_VS_TDMKNOCK` |  | twotowers_manual.c:10119 | (2.0.1: one on one too -- the death, not a knockdown; the next round stands him up, vs_frame) |
| `TT_VS_TDMTEST` |  | twotowers_manual.c:11774, twotowers_manual.c:11774 | (test) team 2 (players 2 and 4) down now |
| `TT_VS_TEAMS` | new | options.c:780 |  |
| `TT_VS_TESTEND` |  | twotowers_manual.c:11731, twotowers_manual.c:11731 | (test) the match won by player 1 now |
| `TT_VS_TESTNATIVEDEATH` | new | twotowers_manual.c:11746 | if (getenv("TT_VS_TESTROUND") && vs_state == 0) { int tw = getenv("TT_VS_TESTROUNDP") ? atoi(getenv("TT_VS_TESTROUNDP")) & 1 : 1; /* (test) player 2 (or TT_VS_TESTROUNDP's) down now |
| `TT_VS_TESTPXPROP` |  | twotowers_manual.c:11717, twotowers_manual.c:11717 | (test) player 3's hit, 95, on the nearest breakable object, once a round |
| `TT_VS_TESTRESPAWN_BUTTONS` | new | versus_survival.inc:8720 |  |
| `TT_VS_TESTRESTART` |  | twotowers_manual.c:11729, twotowers_manual.c:11730 | (test) Restart Match once, that long into the first round |
| `TT_VS_TESTROUND` |  | twotowers_manual.c:11744, twotowers_manual.c:11745 | (test) player 2 (or TT_VS_TESTROUNDP's) down now |
| `TT_VS_TESTROUNDP` |  | twotowers_manual.c:11744, twotowers_manual.c:11744 | (test) player 2 (or TT_VS_TESTROUNDP's) down now |
| `TT_VS_TEXTMENU` | new | options.c:1314 |  |
| `TT_VS_TGTMS` |  | twotowers_manual.c:7005, twotowers_manual.c:7005, twotowers_manual.c:7013 (+1) | { /* (1.9.9) the lock only with the other near (TT_VS_TGTR, 7 units: a blow's reach and a step): held on him from * anywhere, the hero stood in the engage stance's first frames over and over at rest -- "humping the air" -- and * his part push of the stick did… |
| `TT_VS_TGTR` |  | twotowers_manual.c:7012, twotowers_manual.c:7012 | { /* (1.9.9) the lock only with the other near (TT_VS_TGTR, 7 units: a blow's reach and a step): held on him from * anywhere, the hero stood in the engage stance's first frames over and over at rest -- "humping the air" -- and * his part push of the stick did… |
| `TT_VS_THIN11` |  | twotowers_manual.c:9830 | (1.9.9) not on the Hornburg Courtyard: its pathmap's walls round the yard are one cell thick with (unwalkable) open cells * past them, so they were taken for thin walls and opened -- the heroes walked out through the west wall into the stone and * fell, and t… |
| `TT_VS_TOMAP` |  | twotowers_manual.c:11835 | (4: straight to the main menu, as the game does when there is nothing to save) |
| `TT_VS_TOPCAM` |  | twotowers_manual.c:10297, twotowers_manual.c:10299 | (research) "x0,y0,x1,y1,step,h": the eye straight above each tile of the map in turn, 2.5 s each, a frame of each |
| `TT_VS_TOPDIR` |  | twotowers_manual.c:10303, twotowers_manual.c:10303 |  |
| `TT_VS_TPNOPM` |  | twotowers_manual.c:11611 | if (getenv("TT_VS_TPTO") && vs_state == 0 && now - vs_round_t0 &gt; 2000u && now - vs_round_t0 &lt; 2600u) { /* (testing) both heroes to x,y,z |
| `TT_VS_TPTO` |  | twotowers_manual.c:11609, twotowers_manual.c:11610 | (testing) both heroes to x,y,z |
| `TT_VS_TRACK` |  | versus.c:197, versus.c:197, versus.c:197 |  |
| `TT_VS_TRIGDUMP` | new | versus_survival.inc:8845 | (B24, research) the level's triggers and cameras |
| `TT_VS_TROLL` |  | net.c:937, net.c:956, options.c:870 (+3) | net_setenv(tt_coop_setting_env(3), "0"); /* (no teleport: each his own camera) |
| `TT_VS_TROLLHP` |  | twotowers_manual.c:7965, twotowers_manual.c:7965 | #define VS_TROLL_HP 4000 /* (1.9.9) Troll Battle: twice the health -- the clubs fell a troll in a few blows (a playtest). TT_VS_TROLLHP |
| `TT_VS_TROLLPLAYERS` |  | options.c:867 |  |
| `TT_VS_TROLLWHOOSH` |  | versus.c:342 | (1.9.9: the whoosh his own; the slam after it, tt_troll_slam_tick) |
| `TT_VS_TURNLOG` |  | twotowers_manual.c:9625 |  |
| `TT_VS_TURNTEST` |  | twotowers_manual.c:9702 | (testing: a facing that never changes) |
| `TT_VS_UI10LOG` | new | versus_ui10.inc:87, versus_ui10.inc:89 |  |
| `TT_VS_UNSTICK` |  | twotowers_manual.c:9737 | for (w = 0; w &lt; vs_nslots(); w++) { /* (v2: players 3 and 4 too, their pads at ports 2 and 3) |
| `TT_VS_UNSTICKLOG` |  | twotowers_manual.c:9747, twotowers_manual.c:9766, twotowers_manual.c:9771 |  |
| `TT_VS_UPCUT` |  | twotowers_manual.c:11635, twotowers_manual.c:11635 | { /* (2.0.1) the other death's states too (52 / 54 lying, 53 on the way, as coop_respawn's) and no 8 s cut-off -- a playtest: * player 2 in a free-for-all lay dead on through the next round |
| `TT_VS_V150LOG` |  | twotowers_manual.c:2930 |  |
| `TT_VS_VIEWLOG` |  | twotowers_manual.c:2941 | (2.0.0) the view's own eye and look-at (+0xA00, +0xA10) stayed the level camera's: the characters are culled by them (+0x240 of * a model), and a hero in our view but out of the level camera's was never drawn -- his weapon and marker shown, his body not * (th… |
| `TT_VS_VOGAP` | new | versus_voices_c6.inc:110 | static uint32_t c6v_due, c6v_quiet_until, c6v_end; /* (C6Vd: c6v_end, the line's end by the clock) |
| `TT_VS_VOICETEST` |  | twotowers_manual.c:11258 |  |
| `TT_VS_VOVOL` | new | versus_voices_c6.inc:147 |  |
| `TT_VS_VOXRATE1` |  | versus.c:316, versus_survival.inc:2120 | (1.9.7: the bank's rate field is half the rate the game plays them at -- measured, the same voice an octave apart: every hero sounded like an orc) |
| `TT_VS_WAITSCENE` |  | twotowers_manual.c:11370 | (1.9.9: at most 10 s -- an arena whose HUD stayed off |
| `TT_VS_WALKTO` |  | twotowers_manual.c:11136, twotowers_manual.c:11140, twotowers_manual.c:11561 | { /* (test) "x,y;x,y;...": player 1 walks (his stick, menus.c) to each point in turn, * along a route over the walkable cells of all the level's pathmaps (a 2-unit grid, BFS), steered by the camera's heading; * stuck 4 s: routed again from where he is; 4 time… |
| `TT_VS_WALLLOG` |  | twotowers_manual.c:10788 | if (hw &lt; 0x10000u) continue; /* (1.9.9: by every pathmap over the spot -- the hero's own alone held player 1 where two met --, for both * heroes: player 2 is not held by the pathmaps at all and walked off the map, a playtest: "don't allow a player to just wal… |

## Split screen — `TT_SPLIT*` (15)

| Switch | New | Where | Comment |
|---|---|---|---|
| `TT_SPLIT` | new | split_probe.inc:36, twotowers_host.h:393, twotowers_host.h:393 | (split screen, The128ReBits) split screen on (TT_SPLIT=2..4): 6 MB frame pushbuffers unless TT_SPLIT_PBMB says |
| `TT_SPLIT_CAM` | new | split_probe.inc:148 |  |
| `TT_SPLIT_DBG` | new | split_probe.inc:41 |  |
| `TT_SPLIT_DIST` | new | split_probe.inc:40 |  |
| `TT_SPLIT_HUDSCALE` | new | split_probe.inc:330 |  |
| `TT_SPLIT_LAYOUT` | new | split_probe.inc:39 |  |
| `TT_SPLIT_LEASH` | new | twotowers_manual.c:10759 |  |
| `TT_SPLIT_MARKS` | new | split_probe.inc:369 |  |
| `TT_SPLIT_NEAR` | new | split_probe.inc:95 |  |
| `TT_SPLIT_NEARMAX` | new | split_probe.inc:95 |  |
| `TT_SPLIT_OLD1` | new | split_probe.inc:36 |  |
| `TT_SPLIT_OLD2` | new | split_probe.inc:330 |  |
| `TT_SPLIT_PBMB` | new | split_probe.inc:474, twotowers_host.h:393, twotowers_host.h:393 (+2) | (split screen, The128ReBits) split screen on (TT_SPLIT=2..4): 6 MB frame pushbuffers unless TT_SPLIT_PBMB says |
| `TT_SPLIT_PROBE` | new | split_probe.inc:438 |  |
| `TT_SPLIT_TURN` | new | split_probe.inc:148 |  |

## Co-op — `TT_COOP*` (572)

| Switch | New | Where | Comment |
|---|---|---|---|
| `TT_COOP` |  | net.c:939, net.c:956, twotowers_manual.c:2781 (+4) | net_setenv(tt_coop_setting_env(3), "0"); /* (no teleport: each his own camera) |
| `TT_COOP4LOG` |  | twotowers_manual.c:17309 | if (coop_fire_skip(self)) { eax = 0; esp += 12; return; } /* (thiscall, ret 8) |
| `TT_COOPPOST_TRACE` |  | twotowers_manual.c:556 |  |
| `TT_COOPPROBE` |  | twotowers_manual.c:2772 |  |
| `TT_COOP_250PLACE` |  | twotowers_manual.c:6856 | and the game's own SetPosition (vtable +0x28, 0x865D0, as @TeleportPlayerTo), which takes his model along: with the fields alone it * stayed at the old spot (the Plains of Rohan, a playtest: his weapons 24 units from him after a teleport, then unseen and unmo… |
| `TT_COOP_AIMALLIES` |  | twotowers_manual.c:16081 | (not in Versus: there the other hero is the one to aim at) |
| `TT_COOP_AIMALLYLOG` |  | twotowers_manual.c:16090 |  |
| `TT_COOP_AIMDOTLIFT` |  | twotowers_manual.c:12475, twotowers_manual.c:12475 | sz[w] = 18.0f * 20.0f / (d &gt; 1.0f ? d : 1.0f); /* (18 HUD units at 20 units from the camera) |
| `TT_COOP_AIMDOTLOG` |  | twotowers_manual.c:12476 |  |
| `TT_COOP_AIMDOTZ` |  | twotowers_manual.c:12469, twotowers_manual.c:12469 | z = coop_boss_kind(t) == 3 ? 6.5f : 3.0f; /* (1.9.8: on its chest, where the shots go, not lifted: at its head and lifted 10 frame units it was over the enemy, off it as the camera went out -- "make sure the dot lines up", a playtest. Before, a height above t… |
| `TT_COOP_AIMHEAD` |  | twotowers_manual.c:6535 | (research) each hero while he aims: his heading and turn fields against the bearing to his lock |
| `TT_COOP_AIMLISTLOG` |  | twotowers_manual.c:16197 | (research) every 5 s: the arbitration 0x411510's actors (count |
| `TT_COOP_AIMLOG` |  | twotowers_manual.c:12458 | if (getenv("TT_COOP_TESTAIMALL")) aim = 1; /* (bot test: every player aiming) |
| `TT_COOP_AIMSTATE` |  | twotowers_manual.c:6539 | (research) each hero's state, lock and pad record, 4 times a second |
| `TT_COOP_AIMTGTLOG` |  | twotowers_manual.c:3651 | (research) what his lock is while he aims |
| `TT_COOP_ALLSECTORS` |  | twotowers_manual.c:6499 | { /* (test only, TT_COOP_ALLSECTORS) every sector drawn on a level with portals. It keeps a hero past the camera's sectors drawn and * updated, but a drawn sector is a live one: on the Plains of Rohan, a playtest, the door Gandalf breaks stayed standing (no w… |
| `TT_COOP_ALLYDY` |  | twotowers_manual.c:13117, twotowers_manual.c:13117 |  |
| `TT_COOP_ALLYRIGHTONLY` |  | twotowers_manual.c:13128 | (1.9.9: every top piece of such a list, not only those at the right -- the |
| `TT_COOP_AMMOLOG` |  | twotowers_manual.c:13076, twotowers_manual.c:13971 | (research) the quiver's texture |
| `TT_COOP_ARENANOSETUP` |  | twotowers_manual.c:15186 | (2.1: its set-up's memory its own too) |
| `TT_COOP_ARENARESERVE` |  | twotowers_manual.c:5870, twotowers_manual.c:5870 |  |
| `TT_COOP_ARENAWPN` |  | twotowers_manual.c:15179 | (2.1: not by default -- a weapon's copy out of the level's memory |
| `TT_COOP_ARROWX` |  | twotowers_manual.c:13071, twotowers_manual.c:13071 | { /* the arrows (list 0: 24 the quiver, 25 its flash, 26 the count "30" from [0x4A82BC] = the hero's +0x304, 16 bits): * retail's sit at the bottom right, where player 2's gauge now is. Player 1's move beside his gauge for this draw, * player 2's (13 quiver,… |
| `TT_COOP_ATBOMB` |  | twotowers_manual.c:13855, twotowers_manual.c:13855 | (testing: player 1 put 3 units from the k-th explosive prop) |
| `TT_COOP_ATBOMBNAME` |  | twotowers_manual.c:13856, twotowers_manual.c:13856 | if (getenv("TT_COOP_ATBOMB") && coop_first_char &gt;= 0x10000u && coop_p2_t0 && coop_now() - coop_p2_t0 &gt; 12000u) { static int done; extern uint32_t coop_wobjs[]; extern int coop_nwobjs; extern int tt_vs_is_bomb(uint32_t o); int i, k = atoi(getenv("TT_COOP_ATBOM… |
| `TT_COOP_ATKLOG` |  | twotowers_manual.c:15202, twotowers_manual.c:15207 | (research) its script arguments: how many, and which are objects (3) / numbers (2) |
| `TT_COOP_BEAMAIMZ` |  | heroes.c:8437, heroes.c:8437 |  |
| `TT_COOP_BEAMGAMEAIM` |  | heroes.c:8432 | (1.9.8) ... and its end at his lock: the shot's aim (+0x3F8) is worked out in his context from player 1's * (a playtest: Gandalf's bolts hit nothing; a test, at the enemy's feet 130 units under or 100 units past it). * With his lock on a living enemy: its che… |
| `TT_COOP_BEAMGAMESTART` |  | heroes.c:8422 | (1.9.8: his shot leaves his hand now, coop_launch_pre; this only with TT_COOP_P2GAMESTART) |
| `TT_COOP_BEAMLIFE` |  | heroes.c:8168, heroes.c:8168, heroes.c:8545 (+1) | (its last argument: -1 kept them for good for player 2, observed) |
| `TT_COOP_BEAMLOCKONLY` |  | twotowers_manual.c:16413 | (a beam: any enemy; TT_COOP_BEAMLOCKONLY: its lock only, as arrows) |
| `TT_COOP_BEAMLOG` |  | heroes.c:8171, heroes.c:8421, heroes.c:8444 (+1) | (research) player 2's bolts as they update |
| `TT_COOP_BEAMNOW` |  | heroes.c:8536 | player 2's: spawned outside his context (coop_beam_flush) |
| `TT_COOP_BEAMZ` |  | heroes.c:8425, heroes.c:8425 | if (p2b && getenv("TT_COOP_P2GAMESTART") && !getenv("TT_COOP_BEAMGAMESTART")) { /* (1.9.8: his shot leaves his hand now, coop_launch_pre; this only with TT_COOP_P2GAMESTART) */ /* player 2's shot starts where player 1's bow is held (5 units over his head, bes… |
| `TT_COOP_BESIDELOG` |  | twotowers_manual.c:3732 | (research) every 250 ms: both places, his state, the stick |
| `TT_COOP_BGLOG` |  | options.c:1737 |  |
| `TT_COOP_BMLOG3` |  | twotowers_manual.c:14467 | (research) messages to players 2-4's machines, by type |
| `TT_COOP_BMTGT` |  | twotowers_manual.c:14506 | (research) messages to the shared brain: by source and by target (node +8), per type |
| `TT_COOP_BOSSBAR7` |  | twotowers_manual.c:12288 |  |
| `TT_COOP_BOSSBARDX` |  | twotowers_manual.c:13151, twotowers_manual.c:13151 | (2.1: under player 4's row) |
| `TT_COOP_BOSSBARDY` |  | twotowers_manual.c:13151, twotowers_manual.c:13151 | (2.1: under player 4's row) |
| `TT_COOP_BOSSBARLOG` |  | twotowers_manual.c:13167, twotowers_manual.c:13172 |  |
| `TT_COOP_BOSSBARSLIDE` |  | twotowers_manual.c:13166 |  |
| `TT_COOP_BOSSCMDLOG` |  | twotowers_manual.c:14860 | (research) the script commands that look up a tentacle |
| `TT_COOP_BOSSLOG` |  | twotowers_manual.c:13493, twotowers_manual.c:14490, twotowers_manual.c:14494 (+2) | (research) each state change of the Watcher and its tentacles, timed, with |
| `TT_COOP_BOTALLATK` |  | twotowers_manual.c:3676 | if (!c) { extern int coop_on_weathertop; static const char *const fierce[] = { "Y", "YY", "Y", "YYY" }; /* (Weathertop: fierce attacks only, a playtest: "he should only perform heavy attack") |
| `TT_COOP_BOTFIRSTIN` |  | twotowers_manual.c:3882, twotowers_manual.c:3886 |  |
| `TT_COOP_BOTFOOTSTEPS` |  | twotowers_manual.c:3502, twotowers_manual.c:4320 | (TT_COOP_BOTFOOTSTEPS: player 1's footsteps instead, coop_steps -- tried, the owner went back to this) |
| `TT_COOP_BOTLEARN` |  | twotowers_manual.c:3554 | { /* the shared camera [0x43B164] (+0x40 what it looks at, +0x50 its eye, Z up, as coop_project): stick up = its * forward on the ground, stick right = its right; the learnt rotation only without it |
| `TT_COOP_BOTMELEER` |  | twotowers_manual.c:3861, twotowers_manual.c:3861 |  |
| `TT_COOP_BOTNEAR` |  | twotowers_manual.c:3917, twotowers_manual.c:3917 |  |
| `TT_COOP_BOTNOBOSS` |  | twotowers_manual.c:4022 |  |
| `TT_COOP_BOTNOPATH` |  | twotowers_manual.c:3502 | (TT_COOP_BOTFOOTSTEPS: player 1's footsteps instead, coop_steps -- tried, the owner went back to this) |
| `TT_COOP_BOTNOPUT` |  | twotowers_manual.c:3817 | (not while player 1 is off the pathmaps or in a cutscene: a bot run put him |
| `TT_COOP_BOTNORANGED` |  | twotowers_manual.c:4160, twotowers_manual.c:4229 |  |
| `TT_COOP_BOTNOROAM` |  | twotowers_manual.c:3979 |  |
| `TT_COOP_BOTNOTENTLOCK` |  | twotowers_manual.c:4087 |  |
| `TT_COOP_BOTNOTORCH` |  | twotowers_manual.c:3946 |  |
| `TT_COOP_BOTNOTROLL` |  | twotowers_manual.c:4248 |  |
| `TT_COOP_BOTOLDPICK` |  | twotowers_manual.c:3862 |  |
| `TT_COOP_BOTPATH` |  | twotowers_manual.c:3500 | ((v2) Versus: the way round, for the CPU) |
| `TT_COOP_BOTPRESS` |  | twotowers_manual.c:3413, twotowers_manual.c:3413 | (test) a button pulsed over the bot's driving |
| `TT_COOP_BOTPUTALWAYS` |  | twotowers_manual.c:3817, twotowers_manual.c:4311 | (not while player 1 is off the pathmaps or in a cutscene: a bot run put him |
| `TT_COOP_BOTSTAYFIGHT` |  | twotowers_manual.c:5218 | { /* (2.0.3) player 1 run on ahead -- over 16 units away: the bot leaves the fight and runs after him, back to fighting once * within 10 (a playtest, P2 Teleport off: the bots stayed fighting on the Deeping Wall and never followed; with the * teleport they we… |
| `TT_COOP_BOTSTOPR` |  | twotowers_manual.c:3728, twotowers_manual.c:3728 |  |
| `TT_COOP_BOTTENTREACH` |  | twotowers_manual.c:4081, twotowers_manual.c:4081, twotowers_manual.c:4108 (+1) | { /* (where: on the line from its root toward where it struck, TT_COOP_BOTTENTREACH (8) units from the root, or the * strike point if nearer -- player 1's sword hit a stretched tentacle 8.9 units from its root; at the strike * point, 24-34 units out when the… |
| `TT_COOP_BOTTROLLREACH` |  | twotowers_manual.c:4254, twotowers_manual.c:4254 |  |
| `TT_COOP_BOTUNSEEN` |  | twotowers_manual.c:3847 |  |
| `TT_COOP_BOWFLAGS` |  | twotowers_manual.c:17732 |  |
| `TT_COOP_BOWLOG` |  | twotowers_manual.c:3094, twotowers_manual.c:15121 | (TT_COOP_BOWLOG: every kind of ask, below, and MOVELOG's) |
| `TT_COOP_BOWLOGALL` |  | twotowers_manual.c:15131 |  |
| `TT_COOP_BOXLOG` |  | twotowers_manual.c:14638 | (research) |
| `TT_COOP_BOXSTAT` |  | twotowers_manual.c:14636, twotowers_manual.c:14717 | (research) each player's boxes: tested, as his (w), contacts, a target |
| `TT_COOP_BOXSWAP` |  | twotowers_manual.c:14679 | if (a &gt;= 0x10000u && a == coop_troll_seen) coop_troll_box_t = coop_now() \| 1; /* (the P2 Bot: the troll's attack box, its swing) |
| `TT_COOP_CAMBASE` |  | twotowers_manual.c:16302, twotowers_manual.c:16302 |  |
| `TT_COOP_CAMCALLLOG` |  | twotowers_manual.c:2925 |  |
| `TT_COOP_CAMDUMP` |  | twotowers_manual.c:2923 |  |
| `TT_COOP_CAMJUMP` |  | twotowers_manual.c:6544 | (research) the camera's eye (+0x50) or look-at (+0x40) moving more than 1.5 units in a frame |
| `TT_COOP_CAMLOG` |  | twotowers_manual.c:1069, twotowers_manual.c:16312 | coop_cam_zoom += (z - coop_cam_zoom) * 0.08f; /* eased, about half a second |
| `TT_COOP_CAMMAX` |  | twotowers_manual.c:16306, twotowers_manual.c:16306 | { static const float zmax[3] = { 1.0f, 1.3f, 1.5f }; /* the Co-op Options' Camera Zoom: off, normal, wide (normal 1.5 was "a bit intense" in play: 1.3, wide 1.5) |
| `TT_COOP_CAMMIDALWAYS` |  | twotowers_manual.c:16265, twotowers_manual.c:16296 | one hero down: the camera is on the other, no zoom-out |
| `TT_COOP_CAMMIDFAR` |  | twotowers_manual.c:16261 | (1.9.9) no leash now: heroes far apart -- past 30 units the camera goes over |
| `TT_COOP_CAMOBJLOG` |  | twotowers_manual.c:12356 | (research) the shot's camera (SetPerspective's object) against the player camera [0x43B164] |
| `TT_COOP_CAMPER` |  | twotowers_manual.c:16303, twotowers_manual.c:16303 | (was 14) |
| `TT_COOP_CAMZOOM` |  | twotowers_manual.c:16308, twotowers_manual.c:16308 |  |
| `TT_COOP_CHARDUMP` |  | twotowers_manual.c:13414, twotowers_manual.c:13417 | (research) every 3 s: the characters whose name has this in it: where, health, role, target |
| `TT_COOP_CLONELEVELS` |  | twotowers_manual.c:5855 |  |
| `TT_COOP_CLONEMAX` |  | twotowers_manual.c:5901, twotowers_manual.c:5901 | (2.1: with 3 and 4 players 70 -- Westfold with |
| `TT_COOP_CLONES` |  | twotowers_manual.c:5904, twotowers_manual.c:5904 | int n = coop_enemy_mult() - 1, i, mx = getenv("TT_COOP_CLONEMAX") ? atoi(getenv("TT_COOP_CLONEMAX")) : (coop_mode() == 3 && !tt_vs_on() && tt_coop_nplayers() &gt; 2 ? 70 : 80); /* (2.1: with 3 and 4 players 70 -- Westfold with * 93 copies and more (some 175 enem… |
| `TT_COOP_CNTY` |  | twotowers_manual.c:12928, twotowers_manual.c:12928 | (the boss bar moved under the swords: the counter under it) |
| `TT_COOP_COMBOLOG` |  | twotowers_manual.c:7754 | (research) INP_COMBO1-5: whose, from where, the combo block |
| `TT_COOP_CONTACTLOG` |  | twotowers_manual.c:14720 | (research) a box that made contact: who, the box's words, the |
| `TT_COOP_COPYARENA` |  | twotowers_manual.c:5881 | (off by default: the Westfold with four players crashed calling into a copy built there -- a playtest) |
| `TT_COOP_COPYHURTSVILLAGERS` |  | twotowers_manual.c:15910 | { /* an enemy copy's hit on a civilian (team 23): dropped. Copies are there for the heroes; since their weapons took real damage (f3fdd0b) three enemies stood where the level has one, * and villagers it gives time to save were gone first (Plains of Rohan, a p… |
| `TT_COOP_COPYMB` |  | twotowers_manual.c:5882, twotowers_manual.c:5882 | if (s_oc_on \|\| getenv("TT_COOP_NOCOPYARENA") \|\| !getenv("TT_COOP_COPYARENA")) return s_oc_on; /* (off by default: the Westfold with four players crashed calling into a copy built there -- a playtest) |
| `TT_COOP_CTLLOG` |  | twotowers_manual.c:13659, twotowers_manual.c:13842 | (2.0.2, research) each player's control: component c+0 (0x8000 player-controlled, 0x10000 locked), state, lock flags |
| `TT_COOP_CTLMIRROR` |  | twotowers_manual.c:13676 | (2.0.2) an extra player is always player-controlled: a grab took it off player 1's (or his own), the mirror took |
| `TT_COOP_CTLTEST` |  | twotowers_manual.c:13843, twotowers_manual.c:13843 | (testing) |
| `TT_COOP_DEADSCAN` |  | twotowers_manual.c:11888 | (research) player 2 down in the full death (50): which input takes him out. Each 2 s one input; out of 50 -&gt; logged, then INP_DIE again and a 7 s wait |
| `TT_COOP_DEBUGPANEL` |  | twotowers_manual.c:12159, twotowers_manual.c:12164 | the debug panel: only as the sword's fallback or on request |
| `TT_COOP_DIENODOWN` |  | twotowers_manual.c:2804, twotowers_manual.c:2814 | (2.0.2) a grab's kill (0xAB272) on a player with health left: not down, he stayed in the troll's hold (52) and the troll's |
| `TT_COOP_DIETWICE` |  | twotowers_manual.c:7895 |  |
| `TT_COOP_DIFF23` |  | twotowers_manual.c:13901, twotowers_manual.c:13901 | (research) players 2 and 3's actors side by side |
| `TT_COOP_DIFFICULTY` |  | options.c:145 | enum { CO_DIFF, CO_ICONS, CO_ZOOM, CO_TELE, CO_BOT, CO_PICK, CO_IMP, CO_PLAYERS, CO_REPLACE, CO_P3BOT, CO_P4BOT, CO_N }; /* (2.1: CO_PLAYERS, 2 to 4: 0 to 2) */ /* (CO_IMP: the solo game's Impossible, 1.9.7) |
| `TT_COOP_DMGSCALE` |  | twotowers_manual.c:3025, twotowers_manual.c:3025 |  |
| `TT_COOP_DOWNAGGRO` |  | twotowers_manual.c:7481 | a downed hero is left alone, by everyone: Lurtz and the trolls too (a playtest) |
| `TT_COOP_DOWNDUMP` |  | twotowers_manual.c:10098 | (research) his words while down, every 60 ms |
| `TT_COOP_DOWNEV1` |  | twotowers_manual.c:10119, twotowers_manual.c:10119 | (2.0.1: one on one too -- the death, not a knockdown; the next round stands him up, vs_frame) |
| `TT_COOP_DOWNHOLD` |  | twotowers_manual.c:10109, twotowers_manual.c:10109 | if (st == 44 \|\| st == 45 \|\| st == 46) { /* dying (the death's first states; 44/45 are also the hit reactions) |
| `TT_COOP_DOWNLOG` |  | twotowers_manual.c:10102, twotowers_manual.c:10114 | (2.0.1) the death's input let through: a mask left from the blow before held it back -- he stood on, a playtest |
| `TT_COOP_DOWNSCAN` |  | twotowers_manual.c:11876 | (research) player 1 held down: each 3.5 s raise event e, record the states over 2 s, then event 28 (get up from 47), record again |
| `TT_COOP_E3ORB` |  | e3hud.c:583, e3hud.c:592 | { /* (co-op: the orb out, the Perfect rings of the co-op code in its place; drawn again when that changes) |
| `TT_COOP_ELLOG` |  | options.c:1767 |  |
| `TT_COOP_ENEMYMULT` |  | twotowers_manual.c:15553, twotowers_manual.c:15557, twotowers_manual.c:15558 (+1) | (1.9.8) not in Fangorn Forest (level 5): its script waits on the orcs it spawned -- the extras taken early from the * spawners' pools and the revived ones put back left its log unbreakable and later orcs unspawned (a playtest). * TT_COOP_MULTFANGORN: multipli… |
| `TT_COOP_EVLOG` |  | twotowers_manual.c:16479 | (research) every event posted: its type, sender (and its name, if an object's) and argument |
| `TT_COOP_EVLOG9E` |  | twotowers_manual.c:2230 | (research) events by object: 0-2 slot k's file machine, 3 player 1's machine, 4-6 a player 2-4 actor |
| `TT_COOP_EXPADDLOG` |  | twotowers_manual.c:15312, twotowers_manual.c:15314 |  |
| `TT_COOP_FIREKEEP` |  | twotowers_manual.c:17294 |  |
| `TT_COOP_FMDELAY` |  | twotowers_manual.c:15153, twotowers_manual.c:15153 | no companion of his hero within 3 s of the level's start |
| `TT_COOP_FMKEYS` |  | twotowers_manual.c:15055, twotowers_manual.c:15056 |  |
| `TT_COOP_FMNOSLOT` |  | twotowers_manual.c:2240 | (2.0.1) and his slot in place: player 3's machine's events ran on player 2's (a playtest) |
| `TT_COOP_FMSTRICT` |  | twotowers_manual.c:15049 | (2.0.1) his variant's hero under another number (21ORTH1.bfg's Gimli, beside player 1's 'aragornHero7424794'): its one |
| `TT_COOP_GAMEOVERWAIT` |  | twotowers_manual.c:11859, twotowers_manual.c:11859 | the death cam didn't end it: EndMission(5) (0xF1230) |
| `TT_COOP_GAUGEPROBE` |  | twotowers_manual.c:12982, twotowers_manual.c:13058, twotowers_manual.c:13214 | MEM32(COOP_EL + 6 * 0xDC + 0xC) = (uint32_t)(0x195 - h); MEM32(COOP_EL + 6 * 0xDC + 0x14) = (uint32_t)h; /* the fill |
| `TT_COOP_GOALSCAN` |  | twotowers_manual.c:6711, twotowers_manual.c:6713 | (testing) "x,y": where in player 1 (and one pointer deep) a pair of floats within 1 unit of x, y sits |
| `TT_COOP_HEADLOG` |  | twotowers_manual.c:15200 | if (getenv("TT_COOP_WPNCMDLOG") && coop_p2_t0 && (!strcmp(name, "Activate") \|\| !strcmp(name, "Deactivate") \|\| !strcmp(name, "SetRenderable") \|\| !strcmp(name, "AttachToBone") \|\| !strcmp(name, "SetRenderOffset"))) mlog = 2; /* (research) the weapon commands in… |
| `TT_COOP_HEROMSG` |  | twotowers_manual.c:14317 | (research) messages to the heroes: type, source, poster |
| `TT_COOP_HIT4ALL` |  | twotowers_manual.c:15897 |  |
| `TT_COOP_HITLISTENERS` |  | twotowers_manual.c:6897 | off by default: the list holds the hero's weapons |
| `TT_COOP_HITLOG` |  | twotowers_manual.c:15991, twotowers_manual.c:15991 | 1: player 2's hits, 2: all |
| `TT_COOP_HITSRCLOG` |  | twotowers_manual.c:15971, twotowers_manual.c:16014 | (research) each hit on an enemy: its source, the source's owner, whose |
| `TT_COOP_HPBOTH` |  | twotowers_manual.c:18013 | (merge with coop-199) co-op: coop_diff_health applies it with the difficulty's |
| `TT_COOP_HPSCALE` |  | twotowers_manual.c:3032, twotowers_manual.c:3032 |  |
| `TT_COOP_HUDLISTDUMP` |  | twotowers_manual.c:12246 |  |
| `TT_COOP_HUDLISTS` |  | twotowers_manual.c:13931 | (research) the HUD's lists |
| `TT_COOP_HUDNOMOVE` |  | twotowers_manual.c:12302 | (2026-10-26: below player 2's bar |
| `TT_COOP_HUDSHOT` |  | twotowers_manual.c:12159, twotowers_manual.c:12159, twotowers_manual.c:12166 | { /* bot test: frame dumps |
| `TT_COOP_HUDSHOTDIR` |  | twotowers_manual.c:13351 | { /* (research) TT_COOP_HUDSHOTDIR=dir: a frame the third time each element shows (dir/hudel&lt;k&gt;.bmp) |
| `TT_COOP_HUDSHOTEL` |  | twotowers_manual.c:13352, twotowers_manual.c:13352 | { /* (research) TT_COOP_HUDSHOTDIR=dir: a frame the third time each element shows (dir/hudel&lt;k&gt;.bmp) |
| `TT_COOP_HUDVISLOG` |  | twotowers_manual.c:13348 | (research) HUD list 1 (0x4A3D80, 0xDC each): each element's shown flag +0x24 as it changes |
| `TT_COOP_ICONS` |  | options.c:145 | enum { CO_DIFF, CO_ICONS, CO_ZOOM, CO_TELE, CO_BOT, CO_PICK, CO_IMP, CO_PLAYERS, CO_REPLACE, CO_P3BOT, CO_P4BOT, CO_N }; /* (2.1: CO_PLAYERS, 2 to 4: 0 to 2) */ /* (CO_IMP: the solo game's Impossible, 1.9.7) |
| `TT_COOP_INPLOG` |  | twotowers_manual.c:7762 | (37 INP_ARROWS: every frame) |
| `TT_COOP_INSTPLACE` |  | twotowers_manual.c:6857 | (research: the model instance's copies) |
| `TT_COOP_KEEP49C` |  | twotowers_manual.c:5722 | and player 1's other +0x49C bits (the twin has 0x8000 set, player 1 0x4000) |
| `TT_COOP_KEEPALLIES` |  | twotowers_manual.c:18799 |  |
| `TT_COOP_KEEPDROPS` |  | twotowers_manual.c:17265 |  |
| `TT_COOP_KEEPNOCTL` |  | twotowers_manual.c:13844 | if (getenv("TT_COOP_CTLTEST") && coop_p2_t0 && now - coop_p2_t0 &gt; (uint32_t)atoi(getenv("TT_COOP_CTLTEST"))) { static int done; if (!done) { uint32_t a = 0xBF800000u; done = 1; MEM8(0x43B1C0u) = 1; tt_gcall(0x000CC3A0u, 0, 1, &a); tt_dbg("[COOPCTL] test: the… |
| `TT_COOP_KEEPPOTIONS` |  | twotowers_manual.c:8852, twotowers_manual.c:17254 |  |
| `TT_COOP_KEEPREC48` |  | twotowers_manual.c:16756 | the record's +0x44..+0x4C go with the model: Aragorn's bow 0 044F7822 C51F591F, Legolas' |
| `TT_COOP_KILLBYLAST` |  | twotowers_manual.c:7159 | (whose damage brought it to 0; not known: its last attacker) |
| `TT_COOP_KILLLOG` |  | twotowers_manual.c:7172, twotowers_manual.c:7199 |  |
| `TT_COOP_KILLSHOT` |  | twotowers_manual.c:13062 | { /* bot test: TT_COOP_KILLSHOT=file dumps the frame 0.5 s into player 2's first popup |
| `TT_COOP_KNIFEWATCH` |  | twotowers_manual.c:14809 | (research) player 1's weapons' attachment pose (+0x48): where it changes, in whose context |
| `TT_COOP_LADDERDELAY` |  | twotowers_manual.c:15525, twotowers_manual.c:15525 |  |
| `TT_COOP_LAUNCHLOG` |  | twotowers_manual.c:16377, twotowers_manual.c:16398 |  |
| `TT_COOP_LEASH` |  | twotowers_manual.c:6872, twotowers_manual.c:14208 | (1.9.9: 28, was 20 -- a little more room for player 2, a playtest) |
| `TT_COOP_LEASHDOWN` |  | twotowers_manual.c:14208 | (1.9.9: no leash unless TT_COOP_LEASH sets one -- player 2 roams as he does while player 1 is down, a playtest; P2 Teleport still brings him back past 1.5 x 28 units) |
| `TT_COOP_LOCKALLIES` |  | twotowers_manual.c:12444 | (not in Versus) |
| `TT_COOP_LOCKH4OLD` |  | menus.c:112 | (2.0.1) hero 4's row only while it is Isildur's: an extra hero's records |
| `TT_COOP_LOCKLOG` |  | options.c:2039, twotowers_manual.c:13422 | (research) both heroes' locks every 500 ms: object, vtable, name, where |
| `TT_COOP_LURTZOWN` |  | twotowers_manual.c:7359 |  |
| `TT_COOP_MACHEVENT` |  | twotowers_manual.c:15145 | (queued: never taken in play, observed) |
| `TT_COOP_MACHLOG` |  | twotowers_manual.c:15119, twotowers_manual.c:15157, twotowers_manual.c:15198 |  |
| `TT_COOP_MAPJUMP` |  | menus.c:2009, menus.c:2012 | (test) TT_COOP_MAPJUMP=n: the map's place n chosen 2 s after the map shows |
| `TT_COOP_MAPLOG` |  | menus.c:1105 |  |
| `TT_COOP_METERLOG` |  | twotowers_manual.c:18326 |  |
| `TT_COOP_MOVELOG` |  | twotowers_manual.c:3094 | (TT_COOP_BOWLOG: every kind of ask, below, and MOVELOG's) |
| `TT_COOP_MULTALL` |  | twotowers_manual.c:15454 |  |
| `TT_COOP_MULTDELAY` |  | twotowers_manual.c:15707, twotowers_manual.c:15707 | (4 s: revived during his death sequence, whose end set +0x3B8 again, and the spawner took him back: observed) |
| `TT_COOP_MULTFANGORN` |  | twotowers_manual.c:15553 | (1.9.8) not in Fangorn Forest (level 5): its script waits on the orcs it spawned -- the extras taken early from the * spawners' pools and the revived ones put back left its log unbreakable and later orcs unspawned (a playtest). * TT_COOP_MULTFANGORN: multipli… |
| `TT_COOP_MULTNOSPAWN` |  | twotowers_manual.c:15521, twotowers_manual.c:15695 |  |
| `TT_COOP_MULTORCS` |  | twotowers_manual.c:15457 |  |
| `TT_COOP_MULTORTHANC` |  | twotowers_manual.c:15557 | (2.0.1) nor in the Tower of Orthanc (levels 12, 13): each floor's script waits on the orcs its spawners sent out, and the extras * and the revived ones left a floor that never ended -- floor 6 with four players, every enemy cleared and the next never came * (… |
| `TT_COOP_NEARLOG` |  | twotowers_manual.c:13383, twotowers_manual.c:13428 | (research) the characters within 40 units of player 1, every 2 s |
| `TT_COOP_NO5A450` |  | twotowers_manual.c:15800 | for (k_ = 0; k_ &lt; n_; k_++) { if (n_ &gt; 1) coop_slot_set(k_); /* (2.1) each extra player's |
| `TT_COOP_NOACTIVEMIRROR` |  | twotowers_manual.c:6551 |  |
| `TT_COOP_NOAIMDOT` |  | twotowers_manual.c:12412 | int np = coop_mode() == 3 && !tt_vs_on() ? coop_nx() + 1 : 2; /* (2.1) players 3 and 4 too: their dots green and violet, as their head markers |
| `TT_COOP_NOAMMOICON` |  | heroes.c:2907 |  |
| `TT_COOP_NOBOSSAGGRO` |  | twotowers_manual.c:7488, twotowers_manual.c:7539 | the cave trolls, the Watcher's tentacles and Lurtz: by threat with a lower bar, their last target kept when it fades (the game's own * pick is always player 1), and now and then the other hero for 5 s (a third of the times, each 8-16 s) (a playtest: they "onl… |
| `TT_COOP_NOBOSSBARMOVE` |  | twotowers_manual.c:12305, twotowers_manual.c:13147 | static int coop_hud_move_on(void) { static int v = -1; if (v &lt; 0) v = getenv("TT_COOP_HUDNOMOVE") == NULL; return v; } /* (2026-10-26: below player 2's bar * again, at fixed offsets -- a playtest screenshot: the enemy counter and Frodo's ring on his bar; the… |
| `TT_COOP_NOBOSSHP` |  | twotowers_manual.c:6518 |  |
| `TT_COOP_NOBOXSLOT` |  | twotowers_manual.c:14607, twotowers_manual.c:14670 | (2.0.1) player 3's or 4's box: his slot in place (his weapons, his twin) |
| `TT_COOP_NOBRAINSWAP` |  | twotowers_manual.c:14480 |  |
| `TT_COOP_NOCAMZOOM` |  | twotowers_manual.c:16291 |  |
| `TT_COOP_NOCASTBACK` |  | heroes.c:6072, heroes.c:6073 |  |
| `TT_COOP_NOCATCHUP` |  | twotowers_manual.c:6804 | (the Co-op menu's P2 Teleport) |
| `TT_COOP_NOCHEATS` |  | twotowers_manual.c:14244 | { /* (2.0.3) co-op: the pause's cheat entry (both triggers held, four buttons) as in single player -- the co-op pause never * reached the game's own (0x0007B950, which checks the cheats first). TT_COOP_NOCHEATS: as before |
| `TT_COOP_NOCLONEFOLLOW` |  | twotowers_manual.c:15640 |  |
| `TT_COOP_NOCLONES` |  | twotowers_manual.c:5856 |  |
| `TT_COOP_NOCOMBOSWAP` |  | twotowers_manual.c:5599 | int tt_coop_percam(void) { static int v = -1; extern int tt_net_on(void); if (v &lt; 0) v = getenv("TT_COOP_PERCAM") != NULL; return v \|\| (tt_net_on() && !tt_vs_on()); } /* (2.1) each player his own camera (online play) |
| `TT_COOP_NOCOPYARENA` |  | twotowers_manual.c:5881 | (off by default: the Westfold with four players crashed calling into a copy built there -- a playtest) |
| `TT_COOP_NOCOPYBREAK` |  | twotowers_manual.c:7457 | { /* a copy's weapon breaks as its original does: a shield breaks with +0x5EC bit 1 (0x92000), and its OnDie runs by name, which a copy's has no entry for: copies' shields never broke (a * playtest). The bit is taken; at 0 health the original's OnDie runs wit… |
| `TT_COOP_NOCOPYDETACH` |  | twotowers_manual.c:7446 | a copy has its original's weapons on its model's list too (the instance +0x3D0: objects +0x74, 8 bytes each, count +0x174), besides its own: one weapon on several |
| `TT_COOP_NOCOPYWPN` |  | twotowers_manual.c:7469 | { /* a copy's weapon (coop_oc_weapon) has no id: @SetWeaponID's numbers never reached it (+0x2F4 -1, +0x374 its damage 1), so copies swung for 1 where their * originals swing for 35 (a playtest: attacks that did nothing to either hero). Each second it takes i… |
| `TT_COOP_NOCOPYWPN2` |  | twotowers_manual.c:15182 | if (wo && fn == 0x000A0DB0u && MEM32(0x6B1CE4u) &gt;= 0x100000u && getenv("TT_COOP_ARENAWPN")) coop_oc_arena_on(); /* (2.1: not by default -- a weapon's copy out of the level's memory * crashed Amon Hen with four players when the level's script came to it, its o… |
| `TT_COOP_NODEATH` |  | twotowers_manual.c:7896, twotowers_manual.c:11851 |  |
| `TT_COOP_NODEATHCAMON` |  | twotowers_manual.c:7879 | { /* (the death cam allowed: Amon Hen's script turns it off (@AllowDeathCam, camera +0x18B) and the camera's player-died * then ends the mission at once -- the game over menu straight away, no slow motion, no Eye; a playtest. * TT_COOP_NODEATHCAMON: as the le… |
| `TT_COOP_NODOWNPOSE` |  | twotowers_manual.c:10103 |  |
| `TT_COOP_NODRAWMIRROR` |  | twotowers_manual.c:6565 | { /* (1.9.8) and drawn (+0x110 bit 0x20000) whenever player 1 is, outside a cutscene: the cutscene hiding put back the bit * it found, and at the Westfold's and Fangorn Forest's intros (player 2 set up during them) that was "not drawn" -- * his marker over an… |
| `TT_COOP_NOEDGEFIX` |  | twotowers_manual.c:6606 | int held = 0, push = MEMF(COOP_PADREC(coop_slot_port()) + 0x14u) * MEMF(COOP_PADREC(coop_slot_port()) + 0x14u) + MEMF(COOP_PADREC(coop_slot_port()) + 0x18u) * MEMF(COOP_PADREC(coop_slot_port()) + 0x18u) &gt; 0.09f; /* (past 0.3: in a playtest the bot's stick was… |
| `TT_COOP_NOENEMYBOXSWAP` |  | twotowers_manual.c:15830 |  |
| `TT_COOP_NOENEMYSWAP` |  | twotowers_manual.c:14519 |  |
| `TT_COOP_NOEVREDIRECT` |  | twotowers_manual.c:14434, twotowers_manual.c:14480 |  |
| `TT_COOP_NOEXTRAWPN` |  | twotowers_manual.c:16725 | (player 1's set: nothing of his own's added) |
| `TT_COOP_NOFALLPLACE` |  | twotowers_manual.c:6851 | { /* (and a long fall's own copies, +0x628 and his body's +0xE8 ([+0x494]): the next frame took his place back from them, * 600 units under Weathertop after a cutscene, a playtest; found with TT_COOP_PLACEPROBE. TT_COOP_NOFALLPLACE: as before) |
| `TT_COOP_NOFILEMACHINE` |  | twotowers_manual.c:15087 | static uint32_t m_[COOP_MAXX], rec_[COOP_MAXX], arena_[COOP_MAXX], lw_[COOP_MAXX]; const int ss_ = coop_slot_cur &gt;= 0 && coop_slot_cur &lt; COOP_MAXX ? coop_slot_cur : 0; /* (2.0.1) each extra player's own: one for all, player 3's * machine was built over player… |
| `TT_COOP_NOFIX` |  | twotowers_manual.c:13704 |  |
| `TT_COOP_NOGETUP` |  | twotowers_manual.c:7845, twotowers_manual.c:7852 | (1.9.8: and 52 / 54, the other |
| `TT_COOP_NOGLOWWATCH` |  | twotowers_manual.c:7236 | (1.9.9 merge) a playtest: player 2's own |
| `TT_COOP_NOHEADREDIR` |  | twotowers_manual.c:15238 | player 2's own heading commands: his swings' @LockHeading / @UnlockHeading / @LockHeadingToTarget, run in his step, name * "the player" and found player 1 (the lookup answers him only inside his brain's messages), so his heading stayed locked * through a swin… |
| `TT_COOP_NOHITFLAGS` |  | twotowers_manual.c:7840, twotowers_manual.c:10093 | the death sequence leaves +0x49C bit 0x40 set and +0x110 bit 0x20 clear: no hit reached him after a respawn (observed). Put them back. |
| `TT_COOP_NOHITSWAP` |  | twotowers_manual.c:15906 |  |
| `TT_COOP_NOHPGUARD` |  | twotowers_manual.c:3198, twotowers_manual.c:7914, twotowers_manual.c:11938 (+1) | extern int coop_hero_down(int); extern uint32_t coop_p1_actor(void); /* player 1 too, while player 2 is up (with both down his death is the game's own: game over) |
| `TT_COOP_NOHUD` |  | twotowers_manual.c:12159, twotowers_manual.c:12164, twotowers_manual.c:18720 | the debug panel: only as the sword's fallback or on request |
| `TT_COOP_NOHUDEXCL` |  | twotowers_manual.c:12935 | (Versus' banner: still its box) |
| `TT_COOP_NOJUMPFOLLOW` |  | twotowers_manual.c:6693 |  |
| `TT_COOP_NOLADDERMULT` |  | twotowers_manual.c:15478 |  |
| `TT_COOP_NOLATEACTIVATE` |  | twotowers_manual.c:15266 | for (k_ = 0; k_ &lt; n_; k_++) { if (n_ &gt; 1) coop_slot_set(k_); coop_attach_child_seen = sv_seen_; /* (2.1) for each extra player's twin |
| `TT_COOP_NOLEASH` |  | twotowers_manual.c:14208 | (1.9.9: no leash unless TT_COOP_LEASH sets one -- player 2 roams as he does while player 1 is down, a playtest; P2 Teleport still brings him back past 1.5 x 28 units) |
| `TT_COOP_NOLEVELLOCK` |  | menus.c:111 |  |
| `TT_COOP_NOLOCK` |  | options.c:2040 |  |
| `TT_COOP_NOLOCKMIRROR` |  | twotowers_manual.c:13666 | the level's lock flags (+0x464/+0x465: slot 1 only moves an actor when both are 0) follow player 1 |
| `TT_COOP_NOLURTZSHARE` |  | twotowers_manual.c:7190 | { /* Lurtz: player 2's hits on him count as player 1's (coop_is_lurtz), so the game's award is player 1's; if player 2 hit him in * the fight, the award runs once more in his context (a playtest: "make it so p2 also earn reward on lurtz death"). * TT_COOP_NOL… |
| `TT_COOP_NOOBBSWAP` |  | twotowers_manual.c:14687 | after its collision query the test walks the list at 0x43B0E8 only if attacker == [0x43B15C]: the objects the level * script put there with @ForcePlayerWeaponObbTestOn -- the Watcher's tentacles while they lie stretched (state 9) --, * which the player's weap… |
| `TT_COOP_NOP1WPN` |  | twotowers_manual.c:7659, twotowers_manual.c:18753 | else { /* a level that forces one first (the story's; not in Versus), then the character select's |
| `TT_COOP_NOP2AIMCTX` |  | twotowers_manual.c:16061, twotowers_manual.c:16136 | uint32_t i = MEM32(esp + 4), h = i &lt; 0xC0u ? MEM32(0x411510u + 4 * i) : 0; int sw = 0, pv_ = coop_slot_for(h); /* (2.1: any extra player's slot) |
| `TT_COOP_NOP2AIMTURN` |  | twotowers_manual.c:16114 |  |
| `TT_COOP_NOP2ARB` |  | twotowers_manual.c:16211 | { /* player 1 down: the arbitration runs with player 2 as the player: built round player 1, the enemies on player 2 stood off 20-30 units (closing in 29-44 % of the * time; 88 % on player 1 with player 2 down; a playtest). TT_COOP_NOP2ARB: as before |
| `TT_COOP_NOP2ARROW` |  | twotowers_manual.c:16664 | { extern int tt_heroes_p2_ranged(const char *who, uint32_t *m, uint32_t *t); uint32_t rm = 0, rt = 0; /* (the bowmen -- 1.9.9: any with a bow, Boromir too; Gimli throws) |
| `TT_COOP_NOP2ATKFLAG` |  | twotowers_manual.c:14708 |  |
| `TT_COOP_NOP2AXEHAND` |  | twotowers_manual.c:17613 |  |
| `TT_COOP_NOP2BLADE` |  | twotowers_manual.c:14608, twotowers_manual.c:14929 | psl = a[0] &gt;= 0x10000u && a[0] != coop_first_char && !tt_vs_on() && !getenv("TT_COOP_NOBOXSLOT") ? coop_slot_for_src(a[0]) : -1; /* (2.0.1) player 3's or 4's box: his slot in place (his weapons, his twin) |
| `TT_COOP_NOP2BOWSUB` |  | twotowers_manual.c:17649 |  |
| `TT_COOP_NOP2BOXOWN` |  | twotowers_manual.c:14622 |  |
| `TT_COOP_NOP2CAND` |  | twotowers_manual.c:16187 | { /* player 2 as a candidate target: appended to the engagement list 0x4110C0 (count 0x411394, 32 slots), which the * arbitration reads after [0x43B15C]; so the game itself can give attack slots against him. TT_COOP_NOP2CAND off. |
| `TT_COOP_NOP2DETACH` |  | twotowers_manual.c:17777 | off its bone first: the attach (0x26140) leaves a weapon already on the |
| `TT_COOP_NOP2DOWNCAM` |  | twotowers_manual.c:16508 | { /* while player 1 is down the camera's planes are player 2's: he walks on and the view follows (a playtest). The other triggers stay player 1's |
| `TT_COOP_NOP2DRAW` |  | twotowers_manual.c:17582, twotowers_manual.c:17689 |  |
| `TT_COOP_NOP2EXP` |  | twotowers_manual.c:5673, twotowers_manual.c:7102, twotowers_manual.c:7170 |  |
| `TT_COOP_NOP2FULLHP` |  | twotowers_manual.c:3295 | (1.9.9) and full: with his health |
| `TT_COOP_NOP2GIVEEXP` |  | twotowers_manual.c:15299 |  |
| `TT_COOP_NOP2GLOW` |  | twotowers_manual.c:13003 | (1.9.9) his Perfect glow: the |
| `TT_COOP_NOP2HPUPG` |  | twotowers_manual.c:3120, twotowers_manual.c:3281 | (1.9.9) 0xCCA50: how many health upgrades (0x15-0x1A) the hero |
| `TT_COOP_NOP2HUDINIT` |  | twotowers_manual.c:18198 | (1.9.9) and then his health upgrades' part of the HUD's level-start set-up of the |
| `TT_COOP_NOP2LASTCAM` |  | twotowers_manual.c:7916 | if (tt_vs_on()) return; /* (Versus: the round ends, vs_frame) |
| `TT_COOP_NOP2LASTDEATH` |  | twotowers_manual.c:11853 | player 2 the last one down: the game over is player 1's own death, and coop_down_pose stops with it: he stood there (a playtest). His death: INP_DIE, as coop_down_pose raises it, again if a blow's state took it |
| `TT_COOP_NOP2MASK` |  | twotowers_manual.c:16124 |  |
| `TT_COOP_NOP2METER` |  | twotowers_manual.c:7209 |  |
| `TT_COOP_NOP2MOVES` |  | heroes.c:8735, twotowers_manual.c:3124 | (1.9.9) a retail hero's pick kept: in his context the game picks it from his own hero's bow upgrades (17-20, asked by * 0x9BC30 for him, coop_moves_hero_swap): Legolas with upgrade 20 fires 23, the glowing arrow, and this put it back to 19 -- * a playtest ask… |
| `TT_COOP_NOP2OFFSET` |  | twotowers_manual.c:17597, twotowers_manual.c:17604 |  |
| `TT_COOP_NOP2PFXOWNER` |  | twotowers_manual.c:15358 | if (coop_mode() == 3 && coop_now() - coop_prop_hit_t &lt; 1500u && !coop_depth && !tt_vs_on() && !getenv("TT_COOP_NOPXPROP")) slot_prev = coop_slot_for_src(coop_prop_hit_by); /* (2.0.1: players 3 and 4's lights too) |
| `TT_COOP_NOP2PICKUP` |  | twotowers_manual.c:14554 |  |
| `TT_COOP_NOP2PLACED` |  | twotowers_manual.c:13791 |  |
| `TT_COOP_NOP2POPMOVE` |  | twotowers_manual.c:14089, twotowers_manual.c:14108 |  |
| `TT_COOP_NOP2PROJLIST` |  | twotowers_manual.c:16440 |  |
| `TT_COOP_NOP2PROPCTX` |  | twotowers_manual.c:17507 |  |
| `TT_COOP_NOP2PROPHIT` |  | twotowers_manual.c:18427 |  |
| `TT_COOP_NOP2PROPWPN` |  | twotowers_manual.c:17512 | { /* the record's weapon (+4): his copy ('weaponObj8b') as player 1's own ('weaponObj8') for the call, as the script may name it |
| `TT_COOP_NOP2RANGED` |  | heroes.c:334, twotowers_manual.c:16615, twotowers_manual.c:16679 |  |
| `TT_COOP_NOP2REWARD` |  | twotowers_manual.c:17350 | && self != coop_p2 && self != attacker) { cq9e_slain(self); cqd_kill(coop_now()); } /* (C7H3) the heat, (CQ9E) the revenge |
| `TT_COOP_NOP2RNGFALLBACK` |  | twotowers_manual.c:16632, twotowers_manual.c:16668 | (1.9.9) no ranged weapon in the level to copy (player 1 a guest who throws, Frodo, Gandalf; |
| `TT_COOP_NOP2RUMBLE` |  | twotowers_manual.c:1814, twotowers_manual.c:18461 | if (fb && h &gt; 0xFEED0003u) MEM32(fb) = 0; /* (B12: players 5-8, the CPU: no controller, the request done) |
| `TT_COOP_NOP2SCREENS` |  | twotowers_manual.c:481 | { extern int tt_coop_post_ph; tt_coop_post_ph = ph; } /* (for menus.c: 1 = an extra player's stats screen, 3 his shop) |
| `TT_COOP_NOP2SHOW` |  | twotowers_manual.c:15011, twotowers_manual.c:17108 | player 2's own hero's moves hiding one of his hand |
| `TT_COOP_NOP2SLOTPICK` |  | twotowers_manual.c:17582, twotowers_manual.c:17685 |  |
| `TT_COOP_NOP2STANCE` |  | twotowers_manual.c:18400, twotowers_manual.c:18435 | { extern uint32_t tt_gcall(uint32_t va, uint32_t thisptr, int n, const uint32_t *args); uint32_t c0 = ecx; int q; rc = tt_gcall(0x00098EE0u, 0, 0, NULL); ecx = c0; /* (his record's multipliers: coop_stance; for this hit the stance whose multiplier player 1's… |
| `TT_COOP_NOP2TARGET` |  | twotowers_manual.c:7047 |  |
| `TT_COOP_NOP2TYPE` |  | twotowers_manual.c:3290 |  |
| `TT_COOP_NOP2UNSTICK` |  | twotowers_manual.c:7630 |  |
| `TT_COOP_NOP2UPGITEM` |  | twotowers_manual.c:7680 |  |
| `TT_COOP_NOP2WEAPONARG` |  | twotowers_manual.c:15223, twotowers_manual.c:15244 | player 2's swing with no weapon: his hero's attack script names its weapon through a script variable his own hero's set-up * fills, and only player 1's hero's set-up runs (replayed for him) -- player 2 Aragorn beside player 1 Legolas passed an * empty second… |
| `TT_COOP_NOPASSBRAIN` |  | twotowers_manual.c:15783 |  |
| `TT_COOP_NOPATHPLACE` |  | twotowers_manual.c:6429, twotowers_manual.c:6430 | (no pathmap: his own spot, never blindly to the side) |
| `TT_COOP_NOPENDKILL` |  | twotowers_manual.c:7165 | a blow's damage can wait on the enemy (+0x3F0, its attacker +0x3F4, from 0x849F0) until its state takes it: the death and this * award then come before the threat watch notes the drop, and the last damage noted was an older one -- player 1's killing blow * we… |
| `TT_COOP_NOPERFSWAP` |  | twotowers_manual.c:5600 | int tt_coop_percam(void) { static int v = -1; extern int tt_net_on(void); if (v &lt; 0) v = getenv("TT_COOP_PERCAM") != NULL; return v \|\| (tt_net_on() && !tt_vs_on()); } /* (2.1) each player his own camera (online play) |
| `TT_COOP_NOPFXSWAP` |  | twotowers_manual.c:5601 | (test: those shared, as before) |
| `TT_COOP_NOPLACECALL` |  | twotowers_manual.c:6855 | and the game's own SetPosition (vtable +0x28, 0x865D0, as @TeleportPlayerTo), which takes his model along: with the fields alone it * stayed at the old spot (the Plains of Rohan, a playtest: his weapons 24 units from him after a teleport, then unseen and unmo… |
| `TT_COOP_NOPLAYERINIT` |  | twotowers_manual.c:14178 | the loader's walk inits the twin: as it does the player, with +0x49C bit 0 |
| `TT_COOP_NOPOSTKEEP` |  | twotowers_manual.c:282 |  |
| `TT_COOP_NOPROJDMG` |  | twotowers_manual.c:16330 |  |
| `TT_COOP_NOPROXAGGRO` |  | twotowers_manual.c:7493 | if (coop_thr[k].th[0] &lt; 1 && coop_thr[k].th[1] &lt; 1 && !boss) { /* no threat: the game decides, but for the hero much nearer it: left alone it favoured player 1 * (playtest logs, enemies with player 2 the nearer: 20 on player 1, 9 on him). 2 units of margin, o… |
| `TT_COOP_NOPXMETER` |  | twotowers_manual.c:18300, twotowers_manual.c:18913 |  |
| `TT_COOP_NOPXNAME` |  | twotowers_manual.c:18958 |  |
| `TT_COOP_NOPXPOP` |  | twotowers_manual.c:18935 |  |
| `TT_COOP_NOPXPROJLIST` |  | twotowers_manual.c:16442 | (2.0.1) players 3 and 4's too: their arrows and throws |
| `TT_COOP_NOPXPROP` |  | twotowers_manual.c:15356, twotowers_manual.c:17489 | (2.0.1: players 3 and 4's lights too) |
| `TT_COOP_NOPXSWORD` |  | twotowers_manual.c:18694, twotowers_manual.c:18732, twotowers_manual.c:18735 (+1) | (beside his sword: his number and hero, DOWN and the countdown while down) |
| `TT_COOP_NOREADY` |  | menus.c:1357 |  |
| `TT_COOP_NORETRYKEEP` |  | twotowers_manual.c:5704, twotowers_manual.c:5706 | if (coop_kept && !getenv("TT_COOP_TESTEXP")) { /* a retry of the same level (it used to erase his kills): his level experience * kept when the game kept player 1's, else from 0 as player 1's. TT_COOP_NORETRYKEEP: from 0 always |
| `TT_COOP_NORING` |  | twotowers_manual.c:12062 | while the game shows player 1's gauge (HUD list 1 on), not in a cutscene (they used to show in them) |
| `TT_COOP_NOSCENEFOLLOW` |  | twotowers_manual.c:6747 | in a cutscene that walks player 1 (Gates of Moria's opening: about 46 units in two legs over ~20 s, no jump; * player 2's stick does nothing then), player 2 keeps his offset from player 1 (from his last placement), so they * come out of it side by side; where… |
| `TT_COOP_NOSETPLAYER2` |  | twotowers_manual.c:14402 | for (k_ = 0; k_ &lt; n_; k_++) { coop_slot_set(k_); /* (2.1) each extra player's twin |
| `TT_COOP_NOSHARE50` |  | twotowers_manual.c:6268 |  |
| `TT_COOP_NOSHAREDCAM` |  | twotowers_manual.c:16245 | game over: the game's own death cam, untouched |
| `TT_COOP_NOSMALLID` |  | twotowers_manual.c:14837 |  |
| `TT_COOP_NOSMALLPOOL` |  | twotowers_manual.c:15678, twotowers_manual.c:15689, twotowers_manual.c:15695 | (spawners of 2 only: bigger ones the script sends out again itself) |
| `TT_COOP_NOSTARTPLACE` |  | twotowers_manual.c:6779 |  |
| `TT_COOP_NOSTATS` |  | twotowers_manual.c:13695 | the twin's stats from the same database record |
| `TT_COOP_NOSTUCKPUT` |  | twotowers_manual.c:6827 |  |
| `TT_COOP_NOSWORD` |  | twotowers_manual.c:12159, twotowers_manual.c:12164, twotowers_manual.c:12872 | the debug panel: only as the sword's fallback or on request |
| `TT_COOP_NOTAGHIDE` |  | twotowers_manual.c:12562 |  |
| `TT_COOP_NOTAGS` |  | twotowers_manual.c:12516 | { extern int tt_split_on_now(void); if (tt_split_on_now()) return; } /* (split screen: the markers are for one shared view; PD5 puts them in each view) |
| `TT_COOP_NOTAKE` |  | twotowers_manual.c:13709 | (bisecting) |
| `TT_COOP_NOTEETH` |  | twotowers_manual.c:13173 | (1.9.7) the silver strip under the blade (player 1's sword's elements 1-6, the |
| `TT_COOP_NOTELEKEY` |  | menus.c:1733 | if (tt_net_on()) return 0; /* (2.1, online: no P2 Teleport -- each his own camera; a setting changed on one machine only parts the games) |
| `TT_COOP_NOTGTSWAP` |  | twotowers_manual.c:14517 | (2026-10-20) or whose target (node +8) is the twin: the per-character messages (type 43, about one a frame for each * hero) come from no character, so the twin's ran as player 1's and their scripts named Legolas: he took Gimli's * aiming pitch and swings (TT_… |
| `TT_COOP_NOTHREAT` |  | twotowers_manual.c:7441 |  |
| `TT_COOP_NOTRAIL` |  | twotowers_manual.c:6408 |  |
| `TT_COOP_NOTURNSPEED` |  | twotowers_manual.c:13742 | player 2's turning: each character's movement node (+0x164: +4 the next node, +8 its owner) holds the turn acceleration at * +0x34 and the top turn speed at +0x38 (rad/s; @SetTurnSpeed writes them). Player 1's are 94.2 and 9.4 on Balin's Tomb, the * twin's 40… |
| `TT_COOP_NOTWINTP` |  | twotowers_manual.c:13307 | { /* (2.0.1) the level's script moving "the player" to another floor while it ran in an extra player's context (his kill ended * the floor): the Tower of Orthanc's teleport to its next level took player 3 up to it (399.9) and left player 1 and the others * on… |
| `TT_COOP_NOUNSEENLOG` |  | twotowers_manual.c:6633 | player 2 not drawn (+0x110 bit 0x8000 off: no frame drew him) 2 s outside a cutscene, while player 1 |
| `TT_COOP_NOWAKE` |  | twotowers_manual.c:6501 |  |
| `TT_COOP_NOWEAPONHIT` |  | twotowers_manual.c:17018 |  |
| `TT_COOP_NOWPNID` |  | twotowers_manual.c:3319 |  |
| `TT_COOP_NOWPNSHOW` |  | twotowers_manual.c:11910 | a revived hero's weapons: the get-up left one of player 1's weapons with +0x110 bit |
| `TT_COOP_NOWSINK` |  | twotowers_manual.c:14948 | player 1's weapon he has no copy of, named in player 2's events or context: the sink (coop_p2_weapon_sink) |
| `TT_COOP_NOWTTORCH` |  | twotowers_manual.c:17519 | { extern int coop_on_weathertop; /* (2.0.1) Weathertop: any of his blows on a prop as player 1's torch's (weaponObj8) -- Gimli's swings never bring * his torch to the fire, so as players 2 to 4 he could never light it (a playtest: only some players could * hu… |
| `TT_COOP_OLDBAR` |  | twotowers_manual.c:12917 | { /* (1.9.9) his red bar and fill from his own run of the HUD's health update (sub_000CCF30), placed mirrored: their * lengths, his health upgrades' longer bar, the fill's colour by his health, as player 1's. A playtest: "theres still * a red gauge on it" --… |
| `TT_COOP_OLDBG` |  | options.c:1748, options.c:1764 |  |
| `TT_COOP_OLDCATCHUP` |  | twotowers_manual.c:3817, twotowers_manual.c:6803 | (not while player 1 is off the pathmaps or in a cutscene: a bot run put him |
| `TT_COOP_OLDELMEM` |  | twotowers_manual.c:12189 |  |
| `TT_COOP_OLDHPSCALE` |  | twotowers_manual.c:7951 | { /* (1.9.9) the health scaled against the most with the health upgrades (0x82670: +0x300 + 200 each, not scaled): player 1 * started at (1000 + 600) x 1.5 = 2400 with 2100 the most (a bot run). TT_COOP_OLDHPSCALE: against +0x300, as before |
| `TT_COOP_OLDKILL` |  | twotowers_manual.c:7103, twotowers_manual.c:7170 | (now the game's own award decides, sub_00099D40 below) |
| `TT_COOP_OLDNOPMJUMP` |  | twotowers_manual.c:6698 | (with no pathmap there player 2 stays put until player 1 has one: a cutscene at Weathertop parked player 1 * 32 units under the summit, off the map, player 2 was put beside him and fell into the void, a playtest) |
| `TT_COOP_OLDPROJECT` |  | twotowers_manual.c:12340 | (the frustum, compared with the old way below while TT_COOP_PROJLOG) |
| `TT_COOP_OLDPXNAME` |  | twotowers_manual.c:14093, twotowers_manual.c:14114 | list 1's element 15: the special move's name, raised in his context (0xCCB30: its text 0x4A4A98 and its time 0x4A55B8; * the shown flag 0x4A4A88 only comes on at the HUD's next tick, 0xCD570 -- waiting for it here missed every one) |
| `TT_COOP_OLDSTEPARG` |  | twotowers_manual.c:13726 | the same frame time as player 1's (until 2026-10-18 a stray stack word was passed, about 0: his rating meter and Perfect time never ran down) |
| `TT_COOP_OLDWPN` |  | twotowers_manual.c:16744, twotowers_manual.c:16765, twotowers_manual.c:16769 | if (!extra) for (i = 0; i &lt; coop_nwpn; i++) if (coop_wpn_orig[i] == child) return coop_wpn_copy[i]; /* built already: the same copy again |
| `TT_COOP_ORTHMID` |  | twotowers_manual.c:16227 |  |
| `TT_COOP_ORTHNOCLAMP` |  | twotowers_manual.c:6462 | (2.0.1) the Tower of Orthanc: its floor a disc about 38 units across the middle (0, 0), |
| `TT_COOP_OWNREC` |  | twotowers_manual.c:6154 | (testing) the twin gets its own record, aragornHeroOb2: the level script has no object for that name, and a script event reaching the twin (an enemy's hit on player 1 with player 2 close by) then runs on a garbage VM context and crashes. Default: the twin sha… |
| `TT_COOP_P1CTL` |  | twotowers_manual.c:13648 | (2.0.2, research) player 1's control, logged on each change (at most 4 a second): |
| `TT_COOP_P1CTLKEEP` |  | twotowers_manual.c:13642 | (2.0.2) player 1 is always player-controlled outside a cutscene: |
| `TT_COOP_P1DOWNAT` |  | twotowers_manual.c:13942, twotowers_manual.c:13942 | (testing) |
| `TT_COOP_P1DUMP` |  | twotowers_manual.c:13526 | { /* (research) TT_COOP_P1DUMP=dir: every 250 ms of play, player 1's hero (0x800 bytes), the twin's, and the player * globals 0x43B000-0x43B400 and 0x1B0B00-0x1B0E00 to &lt;dir&gt;/d&lt;n&gt;.bin, with player 1's pad (RY, LT) in the log: what aims |
| `TT_COOP_P1GOTO` |  | twotowers_manual.c:13438 | { /* bot test: TT_COOP_P1GOTO = "x,y,ms": player 1 put at x,y (his height kept) ms after player 2 takes over, once a level |
| `TT_COOP_P1GOTOZ` |  | twotowers_manual.c:13442, twotowers_manual.c:13442 |  |
| `TT_COOP_P1GUARD` |  | options.c:300, options.c:350 | (2.0.1: off, as in 2.0.0 -- the devices as chosen) |
| `TT_COOP_P1LOCKOBJ` |  | twotowers_manual.c:13420, twotowers_manual.c:13421 | (test) player 1's lock held on this object (hex) |
| `TT_COOP_P1MACHINE` |  | twotowers_manual.c:15135 |  |
| `TT_COOP_P1MENUS` |  | menus.c:1683 | (2.0.1: every device drives the menus, as in 2.0.0 -- the player-1-only menus left a |
| `TT_COOP_P1METER` |  | twotowers_manual.c:18309 |  |
| `TT_COOP_P1ON2` |  | twotowers_manual.c:13285 | (testing) player 1 read from the virtual pad |
| `TT_COOP_P1POPSHOT` |  | twotowers_manual.c:13065 | { /* bot test: TT_COOP_P1POPSHOT=file dumps the frame 0.5 s after player 1's popup word first shows |
| `TT_COOP_P1PORT` |  | twotowers_manual.c:438, twotowers_manual.c:441, twotowers_manual.c:5532 | (bot test) player 1 on this port: with |
| `TT_COOP_P1RESPAWNTRAIL` |  | twotowers_manual.c:7828 | (player 1: beside player 2 on his ground; the trail is player 1's own, far behind him at times, a playtest) |
| `TT_COOP_P1RING` |  | twotowers_manual.c:12992 |  |
| `TT_COOP_P1SEEK` |  | twotowers_manual.c:5420, twotowers_manual.c:5452, twotowers_manual.c:5457 | player 1's pad (the only real handle; port record 2 here): zeroed while he is down; with TT_COOP_P1SEEK (bot test) his steering bot |
| `TT_COOP_P1SEEKBTN` |  | twotowers_manual.c:5480, twotowers_manual.c:5480 | if (tt_vs_on() && coop_p2 &gt;= 0x10000u) g = coop_p2; /* (Versus: player 2) |
| `TT_COOP_P1SILVER` |  | twotowers_manual.c:18193 |  |
| `TT_COOP_P1TRACE` |  | twotowers_manual.c:6740 | (testing) player 1 through a level's opening |
| `TT_COOP_P1TRACK` |  | twotowers_manual.c:6670, twotowers_manual.c:6672 | (bot test) player 1 walked along a route taken from a playtest log: "ms x y z" points, ms from player 2's take-over |
| `TT_COOP_P1UPGRADES` |  | twotowers_manual.c:3097 |  |
| `TT_COOP_P1WDUMP` |  | twotowers_manual.c:13477 | { /* (research) TT_COOP_P1WDUMP=dir: every 250 ms, player 1's weapon objects (owner +0x11C, up to 6, 0x300 bytes each) and * the anim machine he shares with the twin (+0x3F8, 0x400) to &lt;dir&gt;/w&lt;n&gt;.bin, logged with whether player 2 aims * (TT_COOP_P2AIMTEST): L… |
| `TT_COOP_P2AIMFILL` |  | twotowers_manual.c:7057 | { /* (1.9.8) nor while player 2 himself aims (LT: bit 0x4000 of his pad record's held buttons, as the aim dot reads it), and * a little after: his lock is the game's own pick then -- an explosive barrel too. Before, this put the nearest orc * back every frame… |
| `TT_COOP_P2AIMTEST` |  | twotowers_manual.c:3796, twotowers_manual.c:3804, twotowers_manual.c:5178 |  |
| `TT_COOP_P2ALLBOWS` |  | twotowers_manual.c:17742 | (the twin too: his set-up, before the take-over, puts one on his back) |
| `TT_COOP_P2AT` |  | twotowers_manual.c:13929, twotowers_manual.c:13929, twotowers_manual.c:13935 (+1) | (test) |
| `TT_COOP_P2ATKFLAGGUEST` |  | twotowers_manual.c:14705 | (1.9.9) the retail three as well: player 2 Legolas, Aragorn or Isildur beside player 1 as another hero moves in that * hero's machine too -- a playtest on the Deeping Wall: player 2 Legolas or Aragorn hit no enemy and kicked no ladder * down (69 boxes, 17 wit… |
| `TT_COOP_P2BOMBTEST` |  | twotowers_manual.c:5191 | (bot test) player 2 shoots at the nearest explosive prop ('prop_*bomb*', role 7, within 45) |
| `TT_COOP_P2BOT` |  | options.c:145, twotowers_manual.c:5172, twotowers_manual.c:9699 | enum { CO_DIFF, CO_ICONS, CO_ZOOM, CO_TELE, CO_BOT, CO_PICK, CO_IMP, CO_PLAYERS, CO_REPLACE, CO_P3BOT, CO_P4BOT, CO_N }; /* (2.1: CO_PLAYERS, 2 to 4: 0 to 2) */ /* (CO_IMP: the solo game's Impossible, 1.9.7) |
| `TT_COOP_P2CAMTRIG` |  | twotowers_manual.c:16513 | (2.1: players 3 and 4 too) |
| `TT_COOP_P2CHAR` |  | net.c:944, net.c:956, twotowers_manual.c:7652 | net_setenv("TT_VS_FFA", s_settings[ST_MODE] && np &gt;= 3 && s_settings[ST_VSKIND] == 2 ? "1" : NULL); /* (or Free-for-all) |
| `TT_COOP_P2COPY` |  | heroes.c:5206 | extern int tt_coop_active(void); /* (2.0.1: only in co-op -- the single-player game's Players setting of 3 or 4 rebuilt its levels with a * player 2: the prologue's ending showed Legolas for Isildur, a playtest) |
| `TT_COOP_P2DIE` |  | twotowers_manual.c:2799, twotowers_manual.c:2812 | { /* player 2: the level script's death check runs in his context (he is [0x43B15C] then) and calls this on him as the player: death animation to state 50, his weapons dropped, the death cam (observed). His going down is ours (coop_death_frame): skipped. TT_C… |
| `TT_COOP_P2DIFF` |  | twotowers_manual.c:13408, twotowers_manual.c:13408 | (research) once a level: the words player 1 and player 2 differ in, and in their components |
| `TT_COOP_P2DRAIN2` |  | twotowers_manual.c:7213 | (the game drains it itself now that enemy boxes on him run in his context, sub_000BAD10: then this call was a second * drain -- a bot run: 5 hits taken, 10 drains, player 1 one a hit; a playtest: "his combo meter never raise") |
| `TT_COOP_P2GAMESTART` |  | heroes.c:8422, twotowers_manual.c:16386 | (1.9.8: his shot leaves his hand now, coop_launch_pre; this only with TT_COOP_P2GAMESTART) |
| `TT_COOP_P2GOTO` |  | twotowers_manual.c:13462 | { /* bot test: TT_COOP_P2GOTO = "x,y,ms": player 2 put at x,y (on player 1's height) ms after he takes over, once a level |
| `TT_COOP_P2GOTOHOLD` |  | twotowers_manual.c:6814, twotowers_manual.c:6814 |  |
| `TT_COOP_P2GOTOZ` |  | twotowers_manual.c:13466, twotowers_manual.c:13466 |  |
| `TT_COOP_P2HERO` |  | twotowers_manual.c:5689, twotowers_manual.c:5689 | if (coop_rec_addr) { /* player 2's record: his hero's (TT_COOP_P2HERO = hero index; default player 1's hero), the level's running experience from 0 |
| `TT_COOP_P2INSCENE` |  | twotowers_manual.c:13329 | { /* player 2 not drawn in an in-game cutscene (a playtest: "he appears sometimes beside p1 and create funny scenarios"): * at once by the game's own test for one, coop_scene_cam (or after 0.4 s of tt_in_scene: that alone left him seen 0.7 s, a playtest), his… |
| `TT_COOP_P2KEEPPROJ` |  | heroes.c:8724 |  |
| `TT_COOP_P2KILLMS` |  | twotowers_manual.c:11843, twotowers_manual.c:11843 |  |
| `TT_COOP_P2NAMETEST` |  | twotowers_manual.c:11733, twotowers_manual.c:11735 | (test) player 2's special move name raised in his context every 5 s, and where it shows |
| `TT_COOP_P2OWNBRAIN` |  | twotowers_manual.c:15142 | (the brain: set, it went back to player 1's within 3 s, observed; the animation machine alone gives the moves) |
| `TT_COOP_P2PROJMAP` |  | heroes.c:8735 | (1.9.9) a retail hero's pick kept: in his context the game picks it from his own hero's bow upgrades (17-20, asked by * 0x9BC30 for him, coop_moves_hero_swap): Legolas with upgrade 20 fires 23, the glowing arrow, and this put it back to 19 -- * a playtest ask… |
| `TT_COOP_P2PROPONLY` |  | twotowers_manual.c:18428 |  |
| `TT_COOP_P2QUIVER` |  | twotowers_manual.c:13822, twotowers_manual.c:13822 | (a quiver: 40, as the game's gave him 1 -&gt; 41) |
| `TT_COOP_P2SCENE` |  | twotowers_manual.c:15329 |  |
| `TT_COOP_P2SHOOTOBJ` |  | twotowers_manual.c:5185, twotowers_manual.c:5186 | (bot test) player 2 shoots at this object (hex address), logging its health |
| `TT_COOP_P2SHOOTPROP` |  | twotowers_manual.c:5179 | (bot test) player 2 aims (LT), turning slowly, and shoots whatever prop (not a character) his lock is on |
| `TT_COOP_P2SHOOTTEST` |  | twotowers_manual.c:5201 | (bot test) player 2 shoots at the nearest living enemy (within 30, his height) and nothing else |
| `TT_COOP_P2SHOTZ` |  | twotowers_manual.c:16388, twotowers_manual.c:16388 |  |
| `TT_COOP_P2TAKEALL` |  | twotowers_manual.c:17750 |  |
| `TT_COOP_P2TOPROP` |  | twotowers_manual.c:13447 | { /* bot test: TT_COOP_P2TOPROP = ms: player 2 put 1.5 before the nearest breakable prop, facing it, once a level, and its health logged each second |
| `TT_COOP_P2TRIGGERS` |  | twotowers_manual.c:16509 | (pickups are his to take; a damage box, fire and the like, burns him too: a playtest; spawns, event scripts and cutscenes stay player 1's) |
| `TT_COOP_P2TURNACC` |  | twotowers_manual.c:13745, twotowers_manual.c:13745 | (no top speed, a request: it never limited him. The acceleration does: 180 degrees in 18 frames at 1x, 16 at 1.3x, player 1's, 14 at 2x, bot runs) |
| `TT_COOP_P2TURNMAX` |  | twotowers_manual.c:13746, twotowers_manual.c:13746 | float acc = MEMF(c + 0x34) * (getenv("TT_COOP_P2TURNACC") ? (float)atof(getenv("TT_COOP_P2TURNACC")) : 1.3f), top = 1000.0f; /* (no top speed, a request: it never limited him. The acceleration does: 180 degrees in 18 frames at 1x, 16 at 1.3x, player 1's, 14 a… |
| `TT_COOP_P2WORDS` |  | twotowers_manual.c:6646 | (research) player 2's small-number words that changed (his and his model instance's), each second |
| `TT_COOP_P2_ROLE1` |  | twotowers_manual.c:13713 | default: keep +114 = 2 (bisecting the HUD hang) |
| `TT_COOP_P3BOTSET` |  | options.c:145 | enum { CO_DIFF, CO_ICONS, CO_ZOOM, CO_TELE, CO_BOT, CO_PICK, CO_IMP, CO_PLAYERS, CO_REPLACE, CO_P3BOT, CO_P4BOT, CO_N }; /* (2.1: CO_PLAYERS, 2 to 4: 0 to 2) */ /* (CO_IMP: the solo game's Impossible, 1.9.7) |
| `TT_COOP_P3CHAR` |  | net.c:945, net.c:956, twotowers_manual.c:18750 | net_setenv(tt_coop_setting_env(3), "0"); /* (no teleport: each his own camera) |
| `TT_COOP_P4BOTSET` |  | options.c:145 | enum { CO_DIFF, CO_ICONS, CO_ZOOM, CO_TELE, CO_BOT, CO_PICK, CO_IMP, CO_PLAYERS, CO_REPLACE, CO_P3BOT, CO_P4BOT, CO_N }; /* (2.1: CO_PLAYERS, 2 to 4: 0 to 2) */ /* (CO_IMP: the solo game's Impossible, 1.9.7) |
| `TT_COOP_P4CHAR` |  | net.c:946, net.c:956, twotowers_manual.c:18750 | net_setenv(tt_coop_setting_env(3), "0"); /* (no teleport: each his own camera) |
| `TT_COOP_PAD2SCRIPT` |  | options.c:293, options.c:294, twotowers_manual.c:3351 (+2) | (P2 Bot Off: a person plays player 2) |
| `TT_COOP_PAD2SEEK` |  | twotowers_manual.c:3389, twotowers_manual.c:3391, twotowers_manual.c:5172 | bot test: steer player 2 to his target and attack |
| `TT_COOP_PADPOLLLOG` |  | twotowers_manual.c:5380 | (research) the handles the game polls, per screen, once a second each |
| `TT_COOP_PADRECLOG` |  | twotowers_manual.c:13894 | (research) each port's pad record: held buttons (+0x34), the analog bytes, the handle (+0x144) |
| `TT_COOP_PAGEONEPAD` |  | menus.c:2088 | (2.1) the menus, the pause, the game over and the Co-op pages: player 1's controller only (a playtest: "only player 1 can control the menus") -- * the others' still on their character select (its own merge, above), their stats and shop after a level (pshop: C… |
| `TT_COOP_PAUSEONEPAD` |  | menus.c:2077, menus.c:2078 | (the pause menu too, screen 6 or 8 with the pause list up: only the pad on player 1's port could leave it) |
| `TT_COOP_PDMGKILL0` |  | twotowers_manual.c:16347, twotowers_manual.c:16354 | (its pending damage gone: not taken twice later) |
| `TT_COOP_PERCAM` |  | twotowers_manual.c:5598 | (2.1) each player his own camera (online play) |
| `TT_COOP_PFXLOG` |  | twotowers_manual.c:15362 |  |
| `TT_COOP_PICKANY` |  | twotowers_manual.c:13957, twotowers_manual.c:13957 |  |
| `TT_COOP_PICKKIND` |  | twotowers_manual.c:13957, twotowers_manual.c:13957 |  |
| `TT_COOP_PICKLOG` |  | twotowers_manual.c:14583, twotowers_manual.c:14593 |  |
| `TT_COOP_PICKOUT` |  | twotowers_manual.c:13963 | (test: as if out) |
| `TT_COOP_PICKP1` |  | twotowers_manual.c:13964 | if (getenv("TT_COOP_PICKOUT")) MEM32(va + 0x3F8) = 2u; /* (test: as if out) |
| `TT_COOP_PICKTEST` |  | twotowers_manual.c:13943 | if (getenv("TT_COOP_P1DOWNAT") && coop_p2 &gt;= 0x10000u && coop_p2_t0 && now - coop_p2_t0 &gt; (uint32_t)atoi(getenv("TT_COOP_P1DOWNAT"))) { extern void coop_p1_down_now(void); static int done; if (!done) { done = 1; coop_p1_down_now(); tt_dbg("[COOPPICK] test: pl… |
| `TT_COOP_PICKUPS` |  | options.c:145 | enum { CO_DIFF, CO_ICONS, CO_ZOOM, CO_TELE, CO_BOT, CO_PICK, CO_IMP, CO_PLAYERS, CO_REPLACE, CO_P3BOT, CO_P4BOT, CO_N }; /* (2.1: CO_PLAYERS, 2 to 4: 0 to 2) */ /* (CO_IMP: the solo game's Impossible, 1.9.7) |
| `TT_COOP_PLACEPROBE` |  | twotowers_manual.c:6763 | (research) the put-beside undone the next frame: where else player 2's old place is kept |
| `TT_COOP_PLAYERS` |  | net.c:947, net.c:956, twotowers_manual.c:18553 (+1) | net_setenv(tt_coop_setting_env(3), "0"); /* (no teleport: each his own camera) |
| `TT_COOP_PLAYERSSET` |  | options.c:145 | enum { CO_DIFF, CO_ICONS, CO_ZOOM, CO_TELE, CO_BOT, CO_PICK, CO_IMP, CO_PLAYERS, CO_REPLACE, CO_P3BOT, CO_P4BOT, CO_N }; /* (2.1: CO_PLAYERS, 2 to 4: 0 to 2) */ /* (CO_IMP: the solo game's Impossible, 1.9.7) |
| `TT_COOP_PMLOG` |  | twotowers_manual.c:6361 |  |
| `TT_COOP_PMPROBE` |  | twotowers_manual.c:6323 |  |
| `TT_COOP_PMTP` |  | twotowers_manual.c:6345, twotowers_manual.c:6346 | (test) TT_COOP_PMTP="ms,w,x,y,z;...": at ms after the first call, hero w (1, 2, or 3 both, player 2 then 3 units east) put at x y z (with TT_COOP_NOJUMPFOLLOW) |
| `TT_COOP_PMTPLOCK` |  | twotowers_manual.c:6356 | (test: player 1 locked as the level's scripted moves leave him) |
| `TT_COOP_POPCW` |  | twotowers_manual.c:13028, twotowers_manual.c:13028, twotowers_manual.c:13055 (+1) | { /* the word is drawn from its box's left edge: mirrored, it ends where player 1's starts from his gauge (about 15 units a letter) |
| `TT_COOP_PROJHITALL` |  | twotowers_manual.c:16406 | (not in Versus: the other hero is the target there) |
| `TT_COOP_PROJLOCKNOW` |  | twotowers_manual.c:16412 |  |
| `TT_COOP_PROJLOG` |  | twotowers_manual.c:12343, twotowers_manual.c:16357, twotowers_manual.c:16358 (+2) | if (MEM32(v + 0x114) == 3) MEM8(v + 0x526) = 1; /* (a hero hurt it: the kill award's flag, as 0x84220 sets it -- sub_00084220) |
| `TT_COOP_PROJSTACK` |  | twotowers_manual.c:15992, twotowers_manual.c:16470 | (research) a projectile's hit: the code addresses on the stack (who called) |
| `TT_COOP_PROPHITLOG` |  | twotowers_manual.c:14481, twotowers_manual.c:15959, twotowers_manual.c:16475 | (research) messages to a prop (an explosive barrel): type, source, its owner |
| `TT_COOP_PROPNAME` |  | twotowers_manual.c:13451 |  |
| `TT_COOP_PROPSCAN` |  | twotowers_manual.c:13924 | (research) the level's props |
| `TT_COOP_PXBOMBCTX` |  | twotowers_manual.c:17495 |  |
| `TT_COOP_PXBOT` |  | twotowers_manual.c:5156 | { int v = tt_coop_setting(coop_slot_cur == 1 ? 9 : 10); /* (options.c: P3 Bot / P4 Bot -- off, on, auto) |
| `TT_COOP_PXCOPY` |  | heroes.c:5218, twotowers_manual.c:18756 | (2.1) his pick player 1's own hero: one of his own instead, as player 2's |
| `TT_COOP_PXELLOG` |  | twotowers_manual.c:18862 |  |
| `TT_COOP_PXINPLOG` |  | twotowers_manual.c:7733 | (research) the inputs each player's machine gets |
| `TT_COOP_PXLIST` |  | heroes.c:6106 | (2.1) players 3 and 4: no list of the level's patched -- their models load |
| `TT_COOP_PXMETERLOG` |  | twotowers_manual.c:18270, twotowers_manual.c:18914 | (the combo ring: his own meter, not player 1's -- 2.1) |
| `TT_COOP_PXNAMECW` |  | twotowers_manual.c:18959, twotowers_manual.c:18959 |  |
| `TT_COOP_PXNAMES` |  | twotowers_manual.c:18732 | (2.1: the "P3 GIMLI" tags under the swords gone -- a playtest; the marks over their heads stay) |
| `TT_COOP_PXPOPCW` |  | twotowers_manual.c:18937, twotowers_manual.c:18937 |  |
| `TT_COOP_PXPOPFONT` |  | twotowers_manual.c:18940, twotowers_manual.c:18940 | if (getenv("TT_COOP_PXPOPSMALL")) MEM32(e + 0x2C) = *(const uint32_t *)(A2 + 26u * 0xDCu + 0x2C); /* (the arrows' count's letters: digits alone, the word came out blank -- the word's own font kept, 2.0.1) |
| `TT_COOP_PXPOPLOG` |  | twotowers_manual.c:18934, twotowers_manual.c:18950 | { /* (2.1) his rating word after a kill of his (Fair, Good, Excellent, Perfect, a move's name: list 1's 14, the popup) -- small, * under his medallion, and not on player 1's gauge (a playtest: "player 3 and 4 huds show the good, excellent ..." ) |
| `TT_COOP_PXPOPSHOT` |  | twotowers_manual.c:18936, twotowers_manual.c:18936, twotowers_manual.c:18968 (+1) | if (MEM32(p15 + 0x34) == ntx) { if (!coop_nm_hid) { coop_nm_saved = MEM8(p15 + 0x24); coop_nm_hid = 1; } MEM8(p15 + 0x24) = 0; } /* (not on player 1's: put back after the draw) |
| `TT_COOP_PXPOPSMALL` |  | twotowers_manual.c:18939 | (the arrows' count's letters: digits alone, the word came out blank -- the word's own font kept, 2.0.1) |
| `TT_COOP_PXPOPXY` |  | twotowers_manual.c:18948, twotowers_manual.c:18948 | (test) |
| `TT_COOP_PXSTLOG` |  | twotowers_manual.c:3394 | (research) an extra player's state changes, with his buttons |
| `TT_COOP_PXUNSTICK` |  | twotowers_manual.c:3398 | (opt-in: the cause found, 0x43B3D8 now each player's, coop_blk) |
| `TT_COOP_RATELOG` |  | twotowers_manual.c:15857 |  |
| `TT_COOP_READYEL` |  | menus.c:1342 | (1.9.9: a language: the element, its words translated -- the picture is drawn from the menu font's own letters) |
| `TT_COOP_RECDUMP` |  | twotowers_manual.c:7258, twotowers_manual.c:16628 |  |
| `TT_COOP_RECHEX` |  | twotowers_manual.c:299 |  |
| `TT_COOP_RECSYNC` |  | twotowers_manual.c:7254 | (opt-in) his copy follows player 1's record (the hero's settings, e.g. +4 set at the level's start) except his own progression: +0x6C..+0x7F experience and level, +0x90..+0x1FF the level's running experience and kill counts |
| `TT_COOP_RECWATCH` |  | twotowers_manual.c:348 | { /* (research) TT_COOP_RECWATCH: both heroes' records (experience +0x6C, level +0x78, the level's +0x90) logged at * each change, with the front-end screen and the hero byte |
| `TT_COOP_REGLOG` |  | twotowers_manual.c:13769, twotowers_manual.c:13770 | (research) every registered object: its class and name (TT_COOP_REGLOG=substring to filter, or 1) |
| `TT_COOP_REMAP` |  | heroes.c:5250 | (co-op: player 2's guest too: re-rigged onto Aragorn's skeleton he came out a mess) |
| `TT_COOP_REPLACESET` |  | options.c:145 | enum { CO_DIFF, CO_ICONS, CO_ZOOM, CO_TELE, CO_BOT, CO_PICK, CO_IMP, CO_PLAYERS, CO_REPLACE, CO_P3BOT, CO_P4BOT, CO_N }; /* (2.1: CO_PLAYERS, 2 to 4: 0 to 2) */ /* (CO_IMP: the solo game's Impossible, 1.9.7) |
| `TT_COOP_REPLAY` |  | twotowers_manual.c:14971, twotowers_manual.c:14971 |  |
| `TT_COOP_RESPAWN` |  | twotowers_manual.c:3016, twotowers_manual.c:3016 | if (tt_vs_on()) return 0xFFFFFFFFu; /* (Versus: no respawn: the round ends, vs_frame) |
| `TT_COOP_RESPAWNID` |  | twotowers_manual.c:17829, twotowers_manual.c:17830 | bot test: start the level from a checkpoint (the respawn id @SetRespawnId keeps at 0x1BB354) |
| `TT_COOP_REVIVESCAN` |  | twotowers_manual.c:11896, twotowers_manual.c:11900 | (research) which state-machine event takes player 1 out of the dead state 47 |
| `TT_COOP_RING` |  | twotowers_manual.c:12062 | while the game shows player 1's gauge (HUD list 1 on), not in a cutscene (they used to show in them) |
| `TT_COOP_RINGLOG` |  | twotowers_manual.c:12085 |  |
| `TT_COOP_RINGOVER` |  | options.c:1176 | (co-op pages: the ring drawn over the |
| `TT_COOP_RINGR` |  | twotowers_manual.c:12064, twotowers_manual.c:12064 | int show = getenv("TT_COOP_RING") && !getenv("TT_COOP_NORING") && coop_mode() == 3 && coop_p2 &gt;= 0x10000u && !coop_depth && coop_rec_addr && MEM8(0x4A559Cu + 1) && !tt_in_scene(); /* while the game shows player 1's gauge (HUD list 1 on), not in a cutscene (th… |
| `TT_COOP_RINGY` |  | twotowers_manual.c:12064, twotowers_manual.c:12064 | int show = getenv("TT_COOP_RING") && !getenv("TT_COOP_NORING") && coop_mode() == 3 && coop_p2 &gt;= 0x10000u && !coop_depth && coop_rec_addr && MEM8(0x4A559Cu + 1) && !tt_in_scene(); /* while the game shows player 1's gauge (HUD list 1 on), not in a cutscene (th… |
| `TT_COOP_RSDY` |  | twotowers_manual.c:12149, twotowers_manual.c:12149 | if (coop_rs_n &gt; 0 && coop_now() - coop_rs_t &lt; 250u) for (i = 0; i &lt; coop_rs_n && i &lt; 3 && n &lt; max; i++) { /* (2.1) the other players' respawn countdowns, under the first |
| `TT_COOP_SAMEHEROES` |  | menus.c:1269 | (2.0.1) one hero to a player |
| `TT_COOP_SCENEOLDBIT` |  | twotowers_manual.c:13343 |  |
| `TT_COOP_SECLOG` |  | twotowers_manual.c:6652 | (research) the words of each hero naming a sector of the level, and the sector his place is in, every 3 s |
| `TT_COOP_SEEKBTN` |  | twotowers_manual.c:3455 |  |
| `TT_COOP_SEEKR` |  | twotowers_manual.c:3433 |  |
| `TT_COOP_SEEKSEQ` |  | twotowers_manual.c:4135 |  |
| `TT_COOP_SEEKWIN1` |  | twotowers_manual.c:3429 | { /* TT_COOP_SEEKWIN1 / TT_COOP_SEEKWIN2 = "from-to" ms after player 2 takes over: the bot is idle outside it |
| `TT_COOP_SEEKWIN2` |  | twotowers_manual.c:3429 | { /* TT_COOP_SEEKWIN1 / TT_COOP_SEEKWIN2 = "from-to" ms after player 2 takes over: the bot is idle outside it |
| `TT_COOP_SELECTOWN` |  | menus.c:1996 | (2.0.1: merged, as 2.0.0 had it for player 2 -- his pad and player 1's; players 3 and 4 the same, each on his own port. |
| `TT_COOP_SHARE118` |  | twotowers_manual.c:6257, twotowers_manual.c:6258 |  |
| `TT_COOP_SHAREDUMP` |  | twotowers_manual.c:13540 | { /* (research) TT_COOP_SHAREDUMP: pointer fields player 1 and the twin share (the same object in both), 5 s into play |
| `TT_COOP_SHIELDLOG` |  | twotowers_manual.c:2228, twotowers_manual.c:17565 |  |
| `TT_COOP_SHOPDUMP` |  | twotowers_manual.c:336 | { /* (research) TT_COOP_SHOPDUMP=dir: while a shop is up (screen 10), every second the save data 0x4AB000-0x4AD000 * (all hero records) and the front end 0x4AD050-0x4B9050 to &lt;dir&gt;/s&lt;n&gt;.bin, logged with the hero byte: where a * bought upgrade is kept |
| `TT_COOP_SHOPLEFTALL` |  | menus.c:2048 | (research: every left let through) |
| `TT_COOP_SHOPLOG` |  | menus.c:2045 | (research) the shop's focus words at each press |
| `TT_COOP_SHOTLOG` |  | heroes.c:8747 |  |
| `TT_COOP_SHOWLOG` |  | twotowers_manual.c:17105 | (research) who shows or hides player 2's weapons |
| `TT_COOP_SKINLISTMESH` |  | heroes.c:6122 | if (s_native && to[1] != hero[1]) G32(va + 8) = to[1]; /* his own animation set (native: his skeleton, his composed moves) |
| `TT_COOP_SKINLISTS` |  | heroes.c:6096, heroes.c:6096 | (2026-10-19) which list: each sits in a type-500 resource (a pack). The pack keyed 0E01E39C is in every * level (Weathertop's, Balin's Tomb's): the player's own; the others are the level's cutscenes'. The first * list found was a cutscene's on Weathertop and… |
| `TT_COOP_SKINPACK` |  | heroes.c:6095, heroes.c:6095 | (2026-10-19) which list: each sits in a type-500 resource (a pack). The pack keyed 0E01E39C is in every * level (Weathertop's, Balin's Tomb's): the player's own; the others are the level's cutscenes'. The first * list found was a cutscene's on Weathertop and… |
| `TT_COOP_SMALLPOOLWAIT` |  | twotowers_manual.c:15690, twotowers_manual.c:15690 |  |
| `TT_COOP_SNDLOG` |  | twotowers_manual.c:366 | { /* (research, a playtest: no character sounds until the cave troll's scene) the sound fade flags: [0x43BD21] set by * 0x000C35E0 (fade out), cleared by 0x000C3610 (fade in); [0x43BD69] gates the script sounds. Each change logged * with the front-end screen… |
| `TT_COOP_SOLODIFF` |  | twotowers_manual.c:17230, twotowers_manual.c:17243 | co-op: its own Difficulty only -- the solo game's Impossible |
| `TT_COOP_SPAWNAMMO` |  | twotowers_manual.c:13792, twotowers_manual.c:13793, twotowers_manual.c:13794 | (test: an arrows pickup put out at player 2's feet, his quiver short) |
| `TT_COOP_STDUMP` |  | twotowers_manual.c:13897 | (research) each player's machine and state words |
| `TT_COOP_STEPSLOG` |  | twotowers_manual.c:4321 |  |
| `TT_COOP_STRIPPLACE` |  | twotowers_manual.c:12892 | (1.9.7) the blade's lower strip: placed, not mirrored -- with a negative width it was never drawn in 4:3, and in widescreen it was drawn beside player 1's sword |
| `TT_COOP_STRIPTEST` |  | twotowers_manual.c:12897 |  |
| `TT_COOP_SWLOG` |  | twotowers_manual.c:13142 | (research) player 2's sword pieces (elements 0-3) each time one's shown flag or place changes |
| `TT_COOP_SWORDLOG` |  | twotowers_manual.c:12850, twotowers_manual.c:12862, twotowers_manual.c:12866 (+1) | (research) player 1's sword's elements |
| `TT_COOP_SWORDMIRROR` |  | twotowers_manual.c:12875, twotowers_manual.c:12875 | if (!ok \|\| !MEM8(COOP_HUD_ON + 0)) return; /* only while the game shows player 1's sword |
| `TT_COOP_SWORDTEST` |  | twotowers_manual.c:12876 | test: cycle 0, 1, 2 |
| `TT_COOP_TAGDIMTEST` |  | twotowers_manual.c:12581 | (bot test: player 2's marker always dimmed, to see it) |
| `TT_COOP_TAGFLIP` |  | twotowers_manual.c:12377, versus_conquest.inc:6015, versus_survival.inc:5698 | x = dx * fy - dy * fx; z = dx * fx + dy * fy; /* (right as coop_project has it: forward x up) |
| `TT_COOP_TAGHIDE` |  | twotowers_manual.c:12562, twotowers_manual.c:12563 |  |
| `TT_COOP_TAGHIGH` |  | twotowers_manual.c:12570 | (1.9.7) kept under the swords: a marker up among them took the pieces near it out of |
| `TT_COOP_TAGLIFT` |  | twotowers_manual.c:12548, twotowers_manual.c:12548 | hh = !who ? 5.6f : !strcmp(who, "gimli") ? 3.6f : (!strcmp(who, "frodo") \|\| !strcmp(who, "sam") \|\| !strcmp(who, "merry") \|\| !strcmp(who, "pippin")) ? 3.4f : 5.6f; /* (tall heroes 4.6 sat at Legolas' chin; hobbits: a guess) |
| `TT_COOP_TAGLOG` |  | twotowers_manual.c:12513, twotowers_manual.c:12534, twotowers_manual.c:12586 (+2) | if (w == 1 && (cq43_solo() \|\| (sv_solo() && !sv_old23()))) continue; /* (B23) Survival alone: no P2 marker |
| `TT_COOP_TAGSOVER` |  | twotowers_manual.c:12589 | drawn now, before the game's lists: under every HUD piece (a playtest) |
| `TT_COOP_TAGZ` |  | twotowers_manual.c:12512, twotowers_manual.c:12512, twotowers_manual.c:12549 | hh = !who ? 5.6f : !strcmp(who, "gimli") ? 3.6f : (!strcmp(who, "frodo") \|\| !strcmp(who, "sam") \|\| !strcmp(who, "merry") \|\| !strcmp(who, "pippin")) ? 3.4f : 5.6f; /* (tall heroes 4.6 sat at Legolas' chin; hobbits: a guess) |
| `TT_COOP_TAKELOG` |  | twotowers_manual.c:17636 | (research) every take: who, what, its model and id |
| `TT_COOP_TAKELOGN` |  | twotowers_manual.c:17638, twotowers_manual.c:17638 | if (getenv("TT_COOP_TAKELOG") && w &gt;= 0x10000u && MEM32(w) == 0x174980u && (ecx == coop_p2 \|\| ecx == coop_first_char)) { /* (research) every take: who, what, its model and id |
| `TT_COOP_TEETHPLACE` |  | twotowers_manual.c:13187 | (placed: a negative width is not drawn here) |
| `TT_COOP_TELEPORT` |  | options.c:145 | enum { CO_DIFF, CO_ICONS, CO_ZOOM, CO_TELE, CO_BOT, CO_PICK, CO_IMP, CO_PLAYERS, CO_REPLACE, CO_P3BOT, CO_P4BOT, CO_N }; /* (2.1: CO_PLAYERS, 2 to 4: 0 to 2) */ /* (CO_IMP: the solo game's Impossible, 1.9.7) |
| `TT_COOP_TENTATKLOG` |  | twotowers_manual.c:4089 | (research) the attack on a stretched tentacle |
| `TT_COOP_TESTAIMALL` |  | twotowers_manual.c:12456 | (bot test: every player aiming) |
| `TT_COOP_TESTALLMOVES` |  | twotowers_manual.c:3105 | (test) every move bought, both heroes |
| `TT_COOP_TESTAMMO` |  | twotowers_manual.c:13574 | { /* bot test: TT_COOP_TESTAMMO = "p1,p2": both heroes' ammo (+0x304) set 5 s after player 2 takes over, once a level; * and (with it) each rise of either hero's ammo logged with where he stands, for the pickups |
| `TT_COOP_TESTBOSSHIT` |  | twotowers_manual.c:6529 | (bot test) a blow of 35 each 2 s |
| `TT_COOP_TESTCKPT` |  | twotowers_manual.c:13512 | { /* bot test: TT_COOP_TESTCKPT = ms: a checkpoint taken ms after the first take-over of the launch, as @SetRespawnId * does it (the id kept, player 1's level experience as an int at +0xC) |
| `TT_COOP_TESTCLEARED` |  | menus.c:106 | (test: as cleared, or not) |
| `TT_COOP_TESTDOWN` |  | twotowers_manual.c:13587 | { /* bot test: TT_COOP_TESTDOWN = "ms1,ms2": player 1 down ms1 after player 2 takes over, player 2 down at ms2 (both: * game over), once a level; for levels with no enemy near |
| `TT_COOP_TESTDOWN_P2ONLY` |  | twotowers_manual.c:13590 |  |
| `TT_COOP_TESTDROP` |  | twotowers_manual.c:6809, twotowers_manual.c:6809 | (bot test) player 2 put off Weathertop's summit, where one fell in a bot run |
| `TT_COOP_TESTDROPALL` |  | twotowers_manual.c:16494 | (test) every plane event dropped, player 1's too: the drop's own stack handling |
| `TT_COOP_TESTDROPOLD` |  | twotowers_manual.c:16495, twotowers_manual.c:16496 | if (getenv("TT_COOP_TESTDROPALL") && h) { /* (test) every plane event dropped, player 1's too: the drop's own stack handling |
| `TT_COOP_TESTEND` |  | twotowers_manual.c:13396 | { /* bot test: TT_COOP_TESTEND = "ms:code": EndMission(code) (0xF1230, as the game-over fallback) ms after player 2 takes * over, once a level -- for the end-of-level screens without playing the level through |
| `TT_COOP_TESTEXP` |  | twotowers_manual.c:5691, twotowers_manual.c:5691, twotowers_manual.c:5701 | bot test: start his level's running experience here, to see the gauge fill |
| `TT_COOP_TESTEXP1` |  | twotowers_manual.c:13566 | { /* bot test: TT_COOP_TESTEXP1 = experience: player 1's level running experience (his record +0x90) set 3 s after * player 2 takes over, once a level -- for his level-up on the post-level screens |
| `TT_COOP_TESTFAR` |  | twotowers_manual.c:6806, twotowers_manual.c:6806 | (bot test) player 2 put 100 units off, for the catch-up to bring back (a playtest: invisible after a long put-beside) |
| `TT_COOP_TESTHP1` |  | twotowers_manual.c:13624 | { /* bot test: TT_COOP_TESTHP1 / TT_COOP_TESTHP2 = "ms:hp": set a hero's health once, ms after player 2 takes over |
| `TT_COOP_TESTHP2` |  | twotowers_manual.c:13624 | { /* bot test: TT_COOP_TESTHP1 / TT_COOP_TESTHP2 = "ms:hp": set a hero's health once, ms after player 2 takes over |
| `TT_COOP_TESTKILLS` |  | twotowers_manual.c:13875 | (test) each 5 s an enemy's kill award as if the next player's blow did it |
| `TT_COOP_TESTMOVENAME` |  | twotowers_manual.c:13867 | (test) each 4 s a special move's name raised in the next extra player's context |
| `TT_COOP_TESTNEAR` |  | twotowers_manual.c:11902, twotowers_manual.c:14013 | bot test: 5 s after a hero goes down, the other one is put 2 units beside him, so the camera (on the one standing) shows the body |
| `TT_COOP_TESTNOTCLEARED` |  | menus.c:106 | (test: as cleared, or not) |
| `TT_COOP_TESTP1HOLD` |  | twotowers_manual.c:13604 | bot test: player 1's health kept full (player 2's tests at a boss) |
| `TT_COOP_TESTP1ZERO` |  | twotowers_manual.c:13602, twotowers_manual.c:13602 | bot test: player 1's health to 0 once |
| `TT_COOP_TESTP2LOCK` |  | twotowers_manual.c:12438, twotowers_manual.c:12439, twotowers_manual.c:12443 (+1) | bot test: player 2's lock held on the living character whose name starts so (e.g. TrollBoss) |
| `TT_COOP_TESTPAD` |  | menus.c:1766, menus.c:2082, menus.c:2092 | (the shop opened from the pause, either player's page: not a turn after a level, so every pad, as the pause; a playtest. Player 2's Start in play pauses * as player 1's: only that button, not in a cutscene, where it would skip the scene) |
| `TT_COOP_TESTPARK` |  | twotowers_manual.c:6683, twotowers_manual.c:6685 | (bot test) player 1 parked off the map 6 s, as a Weathertop cutscene did (28 units off, 32 down, no pathmap), then back |
| `TT_COOP_TESTPERF1` |  | twotowers_manual.c:7231, twotowers_manual.c:7233 | bot test: player 1's meter put past Perfect that many ms into play and every 20 s after (the game's own step starts the mode) |
| `TT_COOP_TESTPERF2` |  | twotowers_manual.c:7246, twotowers_manual.c:7248 | bot test: player 2's the same (his record's copy in the context swap) |
| `TT_COOP_TESTPERFECT` |  | twotowers_manual.c:12065, twotowers_manual.c:12066 | bot test: "ms1,ms2" = player 1's, player 2's meter set just past Perfect at those times (the game's own step then starts Perfect mode) |
| `TT_COOP_TESTPROPHIT` |  | twotowers_manual.c:13455 | (bot test) a hit of his on it, as 0x91AC0 hands it on |
| `TT_COOP_TESTPXDOWN` |  | twotowers_manual.c:18715, twotowers_manual.c:18715 | (test) players 2-4 down at once |
| `TT_COOP_TESTPXMETER` |  | twotowers_manual.c:18267, twotowers_manual.c:18267 | (test) |
| `TT_COOP_TESTSTALE` |  | twotowers_manual.c:529 |  |
| `TT_COOP_TESTUPG` |  | twotowers_manual.c:1956, twotowers_manual.c:13596 | { /* bot test: TT_COOP_TESTUPG = "hero:upgrade,...": those upgrades bought (their byte in 0x4AC5B0 + hero * 0x50), once at * the first take-over (in memory only: a run that doesn't save) |
| `TT_COOP_TESTVOID` |  | twotowers_manual.c:6811, twotowers_manual.c:6811 | (bot test) player 2 put far under the level, the catch-up held 8 s: a long fall, as after Weathertop's cutscene in a playtest |
| `TT_COOP_TESTWEAK` |  | twotowers_manual.c:7389 | (bot test: every enemy at 5 health, any blow a kill) |
| `TT_COOP_TESTXP12` |  | twotowers_manual.c:13551 | { /* bot test: TT_COOP_TESTXP12 = "p1,p2": both players' level experience set 3 s after the first take-over of the * launch only (a checkpoint reload must then keep or restore them by itself) |
| `TT_COOP_TESTXP12B` |  | twotowers_manual.c:13557 | { /* TT_COOP_TESTXP12B = "p1,p2": again 9 s after the first take-over (after a TT_COOP_TESTCKPT checkpoint) |
| `TT_COOP_TESTZEROLV` |  | menus.c:116, menus.c:116 | (test: that level nobody's yet) |
| `TT_COOP_TEXTINLINE` |  | twotowers_manual.c:12214 | static uint32_t pool, slot_el[160]; int i, n, sl; uint16_t u[128]; /* (v2: 160 slots -- with 48 the four players' results, 43 lines, and the HUD's own ran out: the last slot shared) |
| `TT_COOP_TGTLOG` |  | twotowers_manual.c:16041 |  |
| `TT_COOP_THREATHALF` |  | twotowers_manual.c:7383 |  |
| `TT_COOP_THREATHIT` |  | twotowers_manual.c:7377, twotowers_manual.c:7377 | { /* a hit draws the enemy even when it takes no health (blocked, or a phase that takes none): player 2's 129 hits on * Lurtz left him on player 1 (a playtest log). TT_COOP_THREATHIT: per hit (8) |
| `TT_COOP_TRAILLOG` |  | twotowers_manual.c:6401 |  |
| `TT_COOP_TRIGLOG` |  | twotowers_manual.c:3077 | (or a file triglog.on in the game folder: a playtest) |
| `TT_COOP_TROLLDIFF` |  | twotowers_manual.c:16000 | (research) the troll's fields a hit changes |
| `TT_COOP_TROLLLOG` |  | twotowers_manual.c:13606, twotowers_manual.c:15990 | (research) the troll (and other big ones) once a second: state, health, flags, its target |
| `TT_COOP_TURNLOG` |  | twotowers_manual.c:13753 | (research) each hero's facing, state and stick, every frame |
| `TT_COOP_TWINPTR` |  | twotowers_manual.c:6263, twotowers_manual.c:6270 |  |
| `TT_COOP_TWIN_P1` |  | twotowers_manual.c:6180 | TT_COOP_TWIN_P1 (testing): leave it, the twin becomes player 1 |
| `TT_COOP_UNIQUEHEROES` |  | menus.c:1246, menus.c:1269 | player 1's hero: "Unavailable" while player 2 chooses |
| `TT_COOP_UPEV` |  | twotowers_manual.c:7852, twotowers_manual.c:7852 | { uint32_t st = MEM32(a + 0x408); /* the downed pose (dying 44-46, held) or dead 47: INP_RESSURECT (28) gets him up (from 47: 48, then idle; found by an event scan) |
| `TT_COOP_UPSET` |  | twotowers_manual.c:7847, twotowers_manual.c:7847 | death's -- player 1 Aragorn in Fangorn Forest went 54 -&gt; down -&gt; 52 -&gt; 54 and stayed lying there after his respawn, a playtest) */ /* the full death's end (50, lying): no input takes him out (scan of 1-45, observed). The state machine (+0x3D8) ignores inputs… |
| `TT_COOP_VIEW` |  | twotowers_manual.c:16274, twotowers_manual.c:16275, twotowers_manual.c:16275 (+1) | { /* (2.1, online) this machine's hero down: the view on the other player while he stands (player 1 down: player 2's camera) |
| `TT_COOP_WATCHOFF` |  | twotowers_manual.c:14794, twotowers_manual.c:14794 | the running (in-level) experience, or TT_COOP_WATCHOFF |
| `TT_COOP_WEAPONSTATS` |  | twotowers_manual.c:16782 | (testing; gives the hero's stats: @SetWeaponID, replayed, gives the weapon's) |
| `TT_COOP_WLOG` |  | twotowers_manual.c:14905, twotowers_manual.c:17034 | (research) the bone (the handler's ebx: its second argument) and the weapon's model |
| `TT_COOP_WPNCMDLOG` |  | twotowers_manual.c:15199 | (research) the weapon commands in play |
| `TT_COOP_WPNDIST` |  | twotowers_manual.c:13907 | (research) each player's weapons: where, from him |
| `TT_COOP_WPNSCAN` |  | twotowers_manual.c:13371, twotowers_manual.c:17786 | (research) each hero's pointers to weapon objects (vtable 0x174980), every 5 s |
| `TT_COOP_WPNVIS` |  | twotowers_manual.c:13915, twotowers_manual.c:17100 | (research) each player's weapons' draw bit as it changes |
| `TT_COOP_WPNVISMASK` |  | twotowers_manual.c:13918, twotowers_manual.c:13918 |  |
| `TT_COOP_ZOOMSET` |  | options.c:145 | enum { CO_DIFF, CO_ICONS, CO_ZOOM, CO_TELE, CO_BOT, CO_PICK, CO_IMP, CO_PLAYERS, CO_REPLACE, CO_P3BOT, CO_P4BOT, CO_N }; /* (2.1: CO_PLAYERS, 2 to 4: 0 to 2) */ /* (CO_IMP: the solo game's Impossible, 1.9.7) |
| `TT_COOP_ZPROBELOG` |  | twotowers_manual.c:12519, twotowers_manual.c:12522, twotowers_manual.c:12559 | (research) both markers' state each half second, timed from player 2's take-over (to match frames) |

## Other game switches — `TT_*` (604)

| Switch | New | Where | Comment |
|---|---|---|---|
| `TT_ACHLOG` |  | achieve.c:328 |  |
| `TT_ACH_NONOTE` |  | achieve.c:211 | (1.9.9: what it was for, under its name) |
| `TT_ACH_TEST` |  | twotowers_manual.c:11603, twotowers_manual.c:11603 | (test) |
| `TT_ACTLOG` |  | twotowers_manual.c:778 | { /* testing: TT_ACTLOG=n -- every n ms of game time, each actor (vtable 0x001741C0, in the * contiguous window) whose height moved by over 0.5 since the last look ([ACT] t addr x y z) |
| `TT_ADDANIM` |  | heroes.c:5261 |  |
| `TT_ADTLOG` |  | twotowers_manual.c:2598 |  |
| `TT_ALLSPECIAL` |  | heroes.c:1535 | (1.7.3: only the long scene moves, 39 and 136 -- 37 and 38 play * as a fight starts, and the short ones are fight moves: their * own there, as in 1.6) |
| `TT_ALLSTANCE` |  | heroes.c:851, heroes.c:1732 | (TT_ALLSTANCE: testing, every slot of a level's set) |
| `TT_ANIMCYCLE` |  | heroes.c:836, heroes.c:2175, heroes.c:6857 | testing: every motion of his in a free slot, to be shown in turn |
| `TT_ANIMPROBE` |  | heroes.c:7548 |  |
| `TT_ANIMWATCH` |  | heroes.c:6857, heroes.c:6940, heroes.c:6940 (+1) | (1: the set composed this run) |
| `TT_APPIMAGE_HOME` |  | main.c:199, main.c:247 |  |
| `TT_ARROWSWORD` |  | heroes.c:268, heroes.c:268 | Aragorn's arrow (4586A62C): his draw hand holds it as he shoots, while his * sword stands in the ground (13F82514, another record). It stays an arrow -- * as his sword it hung in the guest's raised draw hand -- but for a guest * who shoots from his own weapon… |
| `TT_ASPECT` |  | twotowers_host.h:294, twotowers_host.h:294 |  |
| `TT_ATTACHNOCHECK` |  | twotowers_manual.c:17208, twotowers_manual.c:17212 | esp += 8; /* (thiscall, one argument: ret 4) |
| `TT_AWRESCAN` |  | heroes.c:6947 | testing: holders made later (the pause screen's figure) |
| `TT_BEAMARROW` |  | heroes.c:8470 |  |
| `TT_BEAMFLY` |  | heroes.c:8478 | ... and it is at the end of its flight at once: its last place * the start (+0x3E8), its place a step short of where it is aimed * (+0x3F8), so its first move sweeps the beam's whole length and * strikes what the beam touches -- the bolt the game draws (the *… |
| `TT_BEAMNOPART` |  | heroes.c:8540 | (TT_BEAMNOPART testing: the bolt alone) |
| `TT_BEAMPART` |  | heroes.c:8498, heroes.c:8498 |  |
| `TT_BEAMSTEP` |  | heroes.c:8499, heroes.c:8499 |  |
| `TT_BINKDUMP` |  | menus.c:1035 |  |
| `TT_BOLTRGB` |  | heroes.c:7410, heroes.c:7410 | a = o &gt;&gt; 24; b = (o &gt;&gt; 16) & 255; g = (o &gt;&gt; 8) & 255; r = o & 255; /* (ABGR: measured) |
| `TT_BONEKEEP` |  | heroes.c:616, heroes.c:618 | testing: hero bones not listed become the pelvis (2) |
| `TT_BONEX` |  | heroes.c:620, heroes.c:621 | testing: TT_BONEX=from,to |
| `TT_BOW` |  | heroes.c:254 | if ((slot == 0 \|\| slot == 1) && !strcmp(s_skins[sk].name, "ent") && !getenv("TT_ENTCLUB")) { *src = s_skins[sk].wsrc; *mesh = EMPTY_PROP_KEY; *tex = s_skins[sk].wtex; return 1; } /* (1.9.9) bare-handed |
| `TT_CALLTRACE` |  | heroes.c:6908 |  |
| `TT_CAMLOG` |  | twotowers_manual.c:321 |  |
| `TT_CAMZLOG` |  | twotowers_manual.c:16237, twotowers_manual.c:16288 |  |
| `TT_CBRARE` |  | heroes.c:7183 |  |
| `TT_CHEATLOG` |  | twotowers_manual.c:20164 |  |
| `TT_CHEAT_NOSTICK` |  | menus.c:1860 |  |
| `TT_CINETLOG` |  | twotowers_manual.c:1495 |  |
| `TT_COLLDUMP` |  | twotowers_manual.c:11541 | (research) the level's collision tree (world +0x44) |
| `TT_COVER_INPUT` |  | menus.c:1846 | (1.9.8) under the black cover (the Co-op menu's New / Load, |
| `TT_CPUSTAT` |  | kernel_thread.c:408, nv2a_pb_scan.c:594 |  |
| `TT_CQXDUMP` | new | twotowers_manual.c:5977 |  |
| `TT_CQXDUMP2` | new | versus_conquest.inc:5607 | (CQXDUMP2) actor and brain words: 3 walking soldiers, 3 stuck 6 orders running |
| `TT_CQXRESET` | new | versus_conquest.inc:5579, versus_conquest.inc:5580 | (test) a stuck soldier's combat leftovers reset, by bits |
| `TT_CQXW10N` | new | versus_conquest.inc:5599, versus_conquest.inc:5599 | (CQXW10) |
| `TT_CQXWAKE` | new | versus_conquest.inc:5589, versus_conquest.inc:5590, versus_conquest.inc:5590 | (CQXW) after a fight the brain idles (0/1/2) and input 21 keeps it there; it ignored the march. Clear 21, then 22 (0-&gt;1) and 6 (1/2-&gt;hub 8) |
| `TT_CQXWAKE10` | new | versus_conquest.inc:5602, versus_conquest.inc:5602 | && coop_va_ok(MEM32(c + 0x50u), 0x180u) && MEM32(MEM32(c + 0x50u) + 0x170u) == (getenv("TT_CQXW10N") ? (uint32_t)atoi(getenv("TT_CQXW10N")) : 28u)) { /* (CQXW10) * the Uruk graph (28 states): its hub 8 drops to 10 (t45) whenever input 6 is not held, and 10 ha… |
| `TT_CQXWAKEF` | new | versus_conquest.inc:5590, versus_conquest.inc:5590 | if ((getenv("TT_CQXWAKE") \|\| !getenv("TT_VS_OLDCQXW")) && st[k].n &gt;= (getenv("TT_CQXWAKEN") ? atoi(getenv("TT_CQXWAKEN")) : 0) && MEM32(c + 0x58u) &lt;= 2u) { /* (CQXW) after a fight the brain idles (0/1/2) and input 21 keeps it there; it ignored the march. Clea… |
| `TT_CQXWAKEN` | new | versus_conquest.inc:5589, versus_conquest.inc:5589 | (CQXW) after a fight the brain idles (0/1/2) and input 21 keeps it there; it ignored the march. Clear 21, then 22 (0-&gt;1) and 6 (1/2-&gt;hub 8) |
| `TT_CQXZS` | new | versus_conquest.inc:5540, versus_conquest.inc:5540, versus_conquest.inc:5566 (+1) | (CQXZ) 40 s stuck: even in sight. (CQXZ2) 12 s: there every order dies at once (no path from that spot), it never walks out |
| `TT_CRASH_KEEP` |  | main.c:1008 | (2.1) a crash ends the game at once: left to Windows' error |
| `TT_CREDITS2` |  | credits_music.c:129 |  |
| `TT_CREDITS2_AFTER` |  | credits_music.c:237, credits_music.c:237 | (testing: ours that long after the credits open) |
| `TT_CREDITS2_COARSE` |  | credits_music.c:151 |  |
| `TT_CREDITS2_LOG` |  | credits_music.c:52 |  |
| `TT_CREDITS3` |  | credits_music.c:129 |  |
| `TT_CREDITS_PERFRAME` |  | twotowers_manual.c:17137 | if (MEM32(esp) == 0x000710E1u && sc &gt;= 0x10000u) { extern void tt_credits_music_tick(void); tt_credits_music_tick(); } /* (1.9.9: the credits' second song) |
| `TT_CURSOR_SIZE` |  | twotowers_host.h:320, gfx_menu.c:284 |  |
| `TT_CYCMS` |  | heroes.c:6994, heroes.c:6994 |  |
| `TT_CYCSLOTS` |  | heroes.c:836, heroes.c:2190, heroes.c:2191 (+1) | testing: these composed slots, shown in turn |
| `TT_D3D_DUMP` |  | d3d_native.inc:152 |  |
| `TT_D3D_NATIVE` |  | d3d_native.inc:44 |  |
| `TT_DEBUG` |  | main.c:538 | #endif /* _WIN32 profiler |
| `TT_DEBUG_GOTO` |  | twotowers_manual.c:374 |  |
| `TT_DRAWLOG` |  | twotowers_manual.c:17189 |  |
| `TT_DRAWTREE` |  | twotowers_manual.c:17176, twotowers_manual.c:17181 |  |
| `TT_DRAWTREE2` |  | twotowers_manual.c:17173 |  |
| `TT_DTSCAN` |  | twotowers_manual.c:1193 |  |
| `TT_DUMP_DIR` |  | twotowers_manual.c:816, twotowers_manual.c:17988, twotowers_manual.c:17988 (+2) | if (bylvl) { static uint32_t mx; if (lb == 0 && mx &gt; 30000u && every &gt; 0) every = 0; if (tt_lvl_ms &gt; mx) mx = tt_lvl_ms; before = lb; } /* (until the level clock restarts after 30 s) |
| `TT_DUMP_GAME_MS` |  | twotowers_manual.c:816 | if (bylvl) { static uint32_t mx; if (lb == 0 && mx &gt; 30000u && every &gt; 0) every = 0; if (tt_lvl_ms &gt; mx) mx = tt_lvl_ms; before = lb; } /* (until the level clock restarts after 30 s) |
| `TT_DUMP_LVL` |  | twotowers_manual.c:814 | testing: pictures by the time since the level's load ended |
| `TT_E3HUD` |  | twotowers_host.h:314, gfx_menu.c:282 |  |
| `TT_E3HUD_ELDUMP` |  | e3hud.c:334, e3hud.c:502 | testing: the gauge elements as the game has them |
| `TT_E3HUD_LISTDUMP` |  | e3hud.c:349, e3hud.c:356 | testing: every element of the lists that are on |
| `TT_E3HUD_LISTMS` |  | e3hud.c:351, e3hud.c:351 | if (getenv("TT_E3HUD_LISTDUMP")) { /* testing: every element of the lists that are on |
| `TT_E3HUD_LISTON` |  | e3hud.c:366, e3hud.c:366 | testing: show a list |
| `TT_E3HUD_RATETEST` |  | e3hud.c:374 | testing: show the rating element |
| `TT_E3HUD_TEST` |  | e3hud.c:134, e3hud.c:486 | testing: a fixed orb |
| `TT_E3HUD_VRTEST` |  | e3hud.c:425 | testing: "n" villager pairs left |
| `TT_E3PICKUPS` |  | twotowers_host.h:315, gfx_menu.c:282 |  |
| `TT_E3PICKUP_TEX` |  | e3hud_tex.inc:173, twotowers_host.h:315 | the health vial's texture (64x64: green glass panes in a metal frame) |
| `TT_ELDUMP` |  | menus.c:259, menus.c:259 |  |
| `TT_ENDMISSION_AT` |  | twotowers_manual.c:19090 | { /* (test) TT_ENDMISSION_AT=frame,code: EndMission(code) at that frame of play |
| `TT_ENEMYDMGLOG` |  | twotowers_manual.c:18445 |  |
| `TT_ENEMYHP1` |  | twotowers_manual.c:19362 | (testing) |
| `TT_ENEMYKILL` |  | twotowers_manual.c:19362, twotowers_manual.c:19362 | (testing) |
| `TT_ENG_NOLIMIT` |  | twotowers_manual.c:16153, twotowers_manual.c:16171 |  |
| `TT_ENTCLUB` |  | heroes.c:253 | (1.9.9) bare-handed |
| `TT_ENTSHOWCLUB` |  | twotowers_manual.c:10960 |  |
| `TT_ENV_OLDC3A` | new | main.c:272 | (C3a) as before: 1024 slots, 64 probes |
| `TT_ENV_OLDC3C` | new | main.c:302 | (C3c) options.c, versus.c |
| `TT_ENV_OLDC5H` | new | main.c:274 | (C5h) a hit by the address alone, as before |
| `TT_EXIT_CLEANUP` |  | main.c:1354 | (2.1) gone at once: the cleanup, and the |
| `TT_F5TEST` |  | menus.c:635 | (test: F5 after 4 s on the main menu) |
| `TT_F79LOG` |  | twotowers_manual.c:17153 |  |
| `TT_FAKE_FRAME_MS` |  | twotowers_manual.c:847 | { /* testing: TT_FAKE_FRAME_MS=x -- every frame's time is x ms, as at 1000/x fps |
| `TT_FALLLOG` |  | twotowers_manual.c:2709 |  |
| `TT_FANG_SCENETWICE` |  | twotowers_manual.c:1496 |  |
| `TT_FANG_TESTSKIP` |  | twotowers_manual.c:1508, twotowers_manual.c:1508 | (testing: as if every one had played; 2: all but the first) |
| `TT_FELOG` |  | heroes.c:6777, heroes.c:6779, heroes.c:6788 (+1) | testing |
| `TT_FEWLOG` |  | heroes.c:6459, heroes.c:7164 |  |
| `TT_FE_ARASWORD` |  | heroes.c:6518 | (testing: else Aragorn's sword) |
| `TT_FE_CAP` |  | twotowers_manual.c:1318 | (off by default: Start at the main menu was not this, a playtest) |
| `TT_FE_GUEST` |  | heroes.c:6532, heroes.c:6532 | testing: the select as after playing him |
| `TT_FE_H4EARLY` |  | heroes.c:6545, heroes.c:6686 | testing: the old way |
| `TT_FE_LATE` |  | heroes.c:8781 | testing: as if not loaded yet |
| `TT_FE_OWNANIM` |  | heroes.c:6465 |  |
| `TT_FE_RING` |  | heroes.c:6735, heroes.c:6735 | (testing) |
| `TT_FE_ROOM8` |  | heroes.c:6555 |  |
| `TT_FE_SPIN` |  | heroes.c:8822, heroes.c:8822 | testing: step right every N frames |
| `TT_FE_SPINTO` |  | heroes.c:8824, heroes.c:8824 | if (!spin_ok) { spin_ok = 1; spin = getenv("TT_FE_SPIN") ? atoi(getenv("TT_FE_SPIN")) : 0; } /* testing: step right every N frames |
| `TT_FE_STAB` |  | heroes.c:8837 | testing: the confirm move |
| `TT_FIGDUMP` |  | heroes.c:6860 | testing: the upgrade figures as heroes/fig_&lt;name&gt;.ppm |
| `TT_FIGMOVES` |  | heroes.c:1732 | (TT_ALLSTANCE: testing, every slot of a level's set) |
| `TT_FIGREMAP` |  | heroes.c:4174 | (1.7.2: Lurtz too, on his own skeleton: re-rigged onto Isildur's his legs ran into one) |
| `TT_FIGSCAN` |  | heroes.c:6870, heroes.c:6872 | testing: each guest's figure in each of these slots, heroes/figscan_&lt;name&gt;_&lt;slot&gt;.ppm |
| `TT_FIGSLOT` |  | heroes.c:3750, heroes.c:3759, heroes.c:3759 (+3) | (1.7.2) the bind pose with the arms lowered, for all: each one's * first moment of a motion of his own stood him mid-stride or * twisted (Lurtz's walk: his legs run into one). TT_FIGSTANCE: his * stance as before, TT_FIGSLOT a slot (testing) |
| `TT_FIGSTANCE` |  | heroes.c:3750 | (1.7.2) the bind pose with the arms lowered, for all: each one's * first moment of a motion of his own stood him mid-stride or * twisted (Lurtz's walk: his legs run into one). TT_FIGSTANCE: his * stance as before, TT_FIGSLOT a slot (testing) |
| `TT_FIGT` |  | heroes.c:3762, heroes.c:3762 |  |
| `TT_FIGWRAW` |  | heroes.c:3822 | the weapon hung from the hand: a blade's tip |
| `TT_FILMCLICK` |  | menus.c:2493, menus.c:2495 | { /* a left click on a film before the title has shown: skipped |
| `TT_FIREAREAS` |  | twotowers_manual.c:13912 | (research) the damage areas' list |
| `TT_FIRELOG` |  | twotowers_manual.c:17554 |  |
| `TT_FIREROCK` |  | heroes.c:8328, heroes.c:8328 |  |
| `TT_FIRE_PERFRAME` |  | twotowers_manual.c:17540 |  |
| `TT_FIRSTRUN_PROLOGUE` |  | twotowers_manual.c:2075 | a launch with no save goes to the main menu, not straight into the prologue: at the end of its start-up * screen, if this object's +0x3F8 is 0 and 0xE8300 says first run (no save), the game sets level 0, starts a new * game (0xD1C10) and plays (screen 6); oth… |
| `TT_FOEDEATHLOG` |  | twotowers_manual.c:7984, twotowers_manual.c:13940 | (research) the fallen enemies' states |
| `TT_FOEREVIVE` |  | twotowers_manual.c:13937 | (test) a fallen enemy revived 6 s after it fell |
| `TT_FOEUPEV` |  | twotowers_manual.c:7983, twotowers_manual.c:7983 |  |
| `TT_FOEUPSTATE` |  | twotowers_manual.c:7978, twotowers_manual.c:7978 |  |
| `TT_FORCE_PICKUPS` |  | twotowers_manual.c:217 |  |
| `TT_FPS` |  | net.c:411, net.c:950, net.c:956 (+4) | if (delay &lt; 1) { /* (2.1) the delay in steps from a time, about 90 ms, at this machine's frame rate: 3 steps were 100 ms at 30 fps but * 18 ms at 165 -- under a round trip, so each step waited on the network and the game held near 30 fps online. The host's *… |
| `TT_FPS_CAP` |  | twotowers_manual.c:1309 |  |
| `TT_FRODOAXE` |  | heroes.c:8276 | (1.9.1: the bow's arrows too, the variant he plays now) |
| `TT_FXDBG` |  | twotowers_manual.c:2330 | if ((int32_t)c &gt;= 63 && (int32_t)MEM32(0x43AD2Cu) &gt; 0) { d = c - 63; MEM32(0x43AD1Cu) = 63; } /* (one free: the game takes it) |
| `TT_FXTEST` |  | heroes.c:7767, heroes.c:7771 | testing: many effects at once round the player |
| `TT_GAMELOG` |  | heroes.c:58, twotowers_manual.c:1855, twotowers_manual.c:2320 (+1) | { /* (testing log: the most playing at once, by 32) |
| `TT_GAME_EXE` |  | linux_setup.cpp:472, linux_setup.cpp:472, main.c:245 | (2.0.1) the game that opened the launcher |
| `TT_GANDALF_SHOTSND` |  | heroes.c:1467 | (1.8: his is the bow's again, as asked) |
| `TT_GATELOG` |  | twotowers_manual.c:17357, twotowers_manual.c:17567 |  |
| `TT_GLDEBUG` |  | nv2a_gl.inc:1623 | on by default (the driver's errors cost nothing when there are none); TT_GLDEBUG=0: off, =2: synchronous |
| `TT_GLOWPROBE` |  | twotowers_manual.c:12069 |  |
| `TT_GL_THREADED` |  | main.c:1429, main.c:1429 | (2.0.1) NVIDIA's threaded driver: its own work for each draw on a thread of its own -- the thread sending the draws was * what held the frame rate (a playtest's log). TT_GL_THREADED=0: off |
| `TT_GOD` |  | twotowers_manual.c:807 | { /* testing: TT_GOD -- player 1's health kept full (a level left to run by itself) |
| `TT_GOLOG` |  | menus.c:228 |  |
| `TT_GSLOG` |  | twotowers_manual.c:2676 |  |
| `TT_GTEX` |  | heroes.c:6889 |  |
| `TT_GUEST` |  | heroes.c:6858, heroes.c:6858, net.c:936 (+1) | testing: hero 4 is this one |
| `TT_H3OLD` |  | heroes.c:8867 | (2.0.1) "unlocked from the start" (3): the game's own Isildur test (the final and secret missions finished, 0x00073960) * refused the pick of place 4 and on (Isildur, the guests) on a save that has not finished them -- a playtest: Boromir * could not be chose… |
| `TT_HEADLOG` |  | heroes.c:7951, heroes.c:7965 |  |
| `TT_HEADZ` |  | heroes.c:7987 | { /* the blade's tip (4 along its Y) from the owner |
| `TT_HEROES` |  | heroes.c:301, net.c:949, net.c:956 (+1) | (2.1) online: the Extra heroes mod on and unlocked for testing, on every machine -- any hero for either player |
| `TT_HEROES_NOPLAYERSET` |  | heroes.c:3019 | (1.9.8) Gimli's set (0xAAE0DF66) is only in his own variants of a level (.bfg); Legolas' (0xEE4A9EBA) in his * (.bfl): with player 1 Legolas in the Westfold player 2 Sauron could not be built -- unseen, and leaving the level * froze on the loading screen (a p… |
| `TT_HEROES_UNLOCK` |  | heroes.c:306 | 2: unlocked for testing (only in memory; the save is not changed) |
| `TT_HEROLOG` |  | heroes.c:8192 | testing: who asks for the hero, and what he is told |
| `TT_HEROSTAB` |  | heroes.c:1550 | (131) 't' en rtcls: la estocada del heroe para ese invitado. * Lurtz es espadachin como Isildur: su remate R2 eran tajos de * pie y la hoja nunca bajaba al enemigo caido. |
| `TT_HITBONE` |  | heroes.c:878, heroes.c:878, heroes.c:1987 (+1) | if (getenv("TT_OLDFIN11T")) h += 0x11F7u; /* (FIN11T) the old 0 ms attacks: their own cache |
| `TT_HITLOG` |  | heroes.c:1995, heroes.c:2132 | testing: each strike's bone, the hero's and his, where they sit in the bind pose |
| `TT_HITMSG` |  | heroes.c:8986, heroes.c:9007 |  |
| `TT_HITSTACK` |  | twotowers_manual.c:3174 | (research) who hurts a player |
| `TT_HPFIND` |  | heroes.c:6857, heroes.c:7107, heroes.c:7124 |  |
| `TT_HPFREEZE` |  | heroes.c:6857, heroes.c:7125, heroes.c:7125 |  |
| `TT_HPPCT` |  | twotowers_manual.c:7930, twotowers_manual.c:7930 | (1.9.9) the heroes' full health, % (tt_hero_hp_tick) |
| `TT_HPSOLO` |  | twotowers_manual.c:18012 | (co-op only: the single-player campaign as the game has it, every difficulty -- a playtest) |
| `TT_HUDCOUNT` |  | twotowers_manual.c:1334 | testing: is the HUD drawn (play) or not (a scene)? |
| `TT_HUDFITLOG` | new | twotowers_manual.c:12231 | { /* (REV4M, testing) TT_HUDFITLOG=1: a text that runs past its box, once |
| `TT_IDLEFILL` | new | heroes.c:2046, heroes.c:2046 |  |
| `TT_IDMAP` |  | heroes.c:3090 | testing: the remap's other steps alone |
| `TT_IMPBANNER` |  | menus.c:1667 | if (imp && G32(MM_OBJ + 0x18) != 2) { tt_coop_setting_set(6, 0); imp = 0; } /* (another chosen, by the mouse) |
| `TT_IMPOSSIBLE` |  | options.c:145 | enum { CO_DIFF, CO_ICONS, CO_ZOOM, CO_TELE, CO_BOT, CO_PICK, CO_IMP, CO_PLAYERS, CO_REPLACE, CO_P3BOT, CO_P4BOT, CO_N }; /* (2.1: CO_PLAYERS, 2 to 4: 0 to 2) */ /* (CO_IMP: the solo game's Impossible, 1.9.7) |
| `TT_IMPOSSIBLE_FORCE` |  | twotowers_manual.c:17229 |  |
| `TT_INPALL` |  | heroes.c:8181 |  |
| `TT_INPLOG` |  | heroes.c:8178 | testing: actors' inputs (this, input id), the player's marked |
| `TT_INPLOG2` |  | twotowers_manual.c:7759 | (research) every input to the player, from where |
| `TT_KBPIC_DUMP` |  | prompts_kb.inc:397 | testing: what was recognised |
| `TT_KB_NOTEXT` |  | prompts_kb.inc:606 | int i, ok = 0, extra = tt_lang_on() ? 47 : 0; /* (a language's tables have room after each string: lang.c) |
| `TT_KEEPPROJ` |  | heroes.c:8259 |  |
| `TT_KEEPSHINE` |  | heroes.c:584 | { /* Frodo's model (Balin's Tomb's, made for the cutscenes' close-ups) * has its shine on, white and strong (header +0x14 on, +0x18..0x20 * its colour, +0x24 its strength 6 -- Aragorn's 1.2): played, he * looked wet or metallic on the select and in play. Made… |
| `TT_KEYSWAP` |  | heroes.c:6387 |  |
| `TT_KICKTURN` |  | heroes.c:1069 |  |
| `TT_KICKYAW` |  | heroes.c:854, heroes.c:854, heroes.c:1064 (+1) | testing: the kick's |
| `TT_LABLOG` |  | heroes.c:6627 |  |
| `TT_LADDIFF` |  | heroes.c:7861 |  |
| `TT_LADDUMP` |  | heroes.c:7884 |  |
| `TT_LADFIND` |  | heroes.c:7851, heroes.c:7871 | their blocks' changes (around the name's pointer), twice a second |
| `TT_LADMAT` |  | heroes.c:7833 | testing: each ladder's matrix (its name's pointer +72), when it changes |
| `TT_LANG` |  | lang.c:388 |  |
| `TT_LANGMISS` |  | lang.c:487 |  |
| `TT_LANG_AREAINPOOL` |  | twotowers_manual.c:2490 | (1.9.8) the larger area outside the game's 32 MB pool, in the contiguous window: made in the pool, a language with * many letters (Hindi, Japanese, Chinese, Korean: 5.7 MB in place of 0.85) left a level too little -- Elrond's * Plains of Rohan in co-op ran th… |
| `TT_LANG_NOFONTS` |  | lang.c:982 |  |
| `TT_LANG_NOTEXT` |  | lang.c:979 |  |
| `TT_LANG_NOULTRA` |  | lang.c:284 |  |
| `TT_LANG_ROOM` |  | lang.c:666, lang.c:666 | { /* (testing: TT_LANG_ROOM units of room) |
| `TT_LAUNCHED` |  | main.c:246, main.c:1226, main.c:1227 (+1) | { /* (2.0.1) this game's own file, for the launcher's Play (TwoTowers.sh): it started ./twotowers_recomp, an older build * beside a test build that opened it (a playtest: the FPS counter gone after F5 and Play) |
| `TT_LAUNCHER_KEEPENV` |  | main.c:181 |  |
| `TT_LEGACYMACE` |  | heroes.c:8043, heroes.c:8087 |  |
| `TT_LEGACY_GROUND` |  | heroes.c:1513 |  |
| `TT_LEVELNAMES` |  | menus.c:3071 | (research) the level table 0x17B7A4 (8 bytes per level: name pointer, ?) and the current level [0x1BB2A4] |
| `TT_LJLOG` |  | xbox_memory_layout.c:1320 | (research) each guest longjmp: the value and the code addresses on the guest stack |
| `TT_LKLOG` |  | heroes.c:8659 | testing: every resource lookup |
| `TT_LOADLKLOG` |  | twotowers_manual.c:14858 | (research) every lookup before play: the command's return address, the object |
| `TT_LOCKALPHA` |  | heroes.c:6566, heroes.c:6566 |  |
| `TT_LOCKSTEP` |  | twotowers_manual.c:3333 | (2.1) online play: every machine the same game |
| `TT_LOG_ONLY` |  | twotowers_host.h:503 | also on the terminal when started from one |
| `TT_LURTZOWN21` |  | heroes.c:1761 | (1.9.9) his 21 is a stagger 3.8 units back and a unit up: hit, he left the ground (a playtest) -- his short flinch for both |
| `TT_LVLLOG` |  | twotowers_manual.c:761 | { extern void tt_simhash_frame(void); tt_simhash_frame(); } /* (2.1, online play: TT_SIMHASH, once a step) |
| `TT_LVL_DONE` |  | heroes.c:7778, heroes.c:7779 | testing: the first N levels finished by every hero, in memory |
| `TT_MAP_SMALLEST` |  | menus.c:1130, menus.c:2842 | (2.0.3) a click where |
| `TT_MEMDUMP` |  | twotowers_manual.c:404 |  |
| `TT_MEMDUMP_ALL` |  | twotowers_manual.c:421 | all of RAM from 0x10000, then the contiguous window |
| `TT_MEMDUMP_AT` |  | twotowers_manual.c:729 |  |
| `TT_MEMDUMP_EVERY` |  | twotowers_manual.c:405, twotowers_manual.c:405 |  |
| `TT_MEMDUMP_GAME` |  | twotowers_manual.c:730 |  |
| `TT_MEMLOG` |  | twotowers_manual.c:820 | { /* testing: TT_MEMLOG=addr[,addr...] (hex) -- with each picture, those words and, when one points into memory, * the object's +0x2FC / +0x300 ([MEMLOG]) |
| `TT_MEMSNAP` |  | menus.c:1594 | (research) the game's data area beside the frame, for a diff between steps |
| `TT_MEMSNAPMS` |  | twotowers_manual.c:17985, twotowers_manual.c:17986 | (research) TT_MEMSNAPMS=ms,ms,...: the game's data area (0x400000-0x4D0000) at those game times, to diff |
| `TT_MENUALL` |  | heroes.c:1728 | the select plays only these: with seven guests the menu file grew too big to load |
| `TT_MENULOG` |  | menus.c:323 |  |
| `TT_MENULOG_B8` |  | menus.c:335 |  |
| `TT_MENUWMASK` |  | heroes.c:5171, heroes.c:5171, heroes.c:5180 (+2) | testing |
| `TT_MENU_MOUSE` |  | twotowers_host.h:319, gfx_menu.c:284 |  |
| `TT_MENU_PLAIN` |  | heroes.c:5167, heroes.c:5180 | { /* named by this rebuild's version (the guests' models and moves in it) |
| `TT_MERGE2` |  | heroes.c:636 | a model of several parts keeps its palette as it is: the * later parts' strips use the first part's slots as they * stand (Gandalf's hat tip) |
| `TT_MFLAG` |  | heroes.c:577, heroes.c:577 | testing |
| `TT_MMLOG` |  | menus.c:444, menus.c:641, menus.c:650 |  |
| `TT_MMSEL` |  | menus.c:2463, menus.c:3055 | (research) the menus' chosen item as it changes, with the screen object's words |
| `TT_MM_FULLSTEP` | new | menus.c:379, menus.c:380 | (B28) |
| `TT_MM_GUARDLOG` |  | menus.c:521, menus.c:532 |  |
| `TT_MM_NOFADEGO` |  | menus.c:3114, menus.c:3122 |  |
| `TT_MM_NONEXTFIX` |  | menus.c:533 | (its idle time not out: out, the title comes back, 0x0007A12E) |
| `TT_MM_WIDEHIT` |  | menus.c:778 | (2.1) the main menu's items: their words only (the middle, 95 either side), |
| `TT_MOUSELOG` |  | menus.c:1548, options.c:2450 | testing |
| `TT_MOUSE_AIM` |  | twotowers_host.h:320, gfx_menu.c:285 |  |
| `TT_MOUSE_INVERT` |  | twotowers_host.h:321, gfx_menu.c:285 |  |
| `TT_MOUSE_PLAY` |  | menus.c:2323, menus.c:2323 | (or that front-end screen) |
| `TT_MOUSE_SCRIPT` |  | menus.c:2311, menus.c:2348 |  |
| `TT_MOUSE_SENS` |  | twotowers_host.h:319, gfx_menu.c:284 |  |
| `TT_MOUSE_STEER` |  | twotowers_host.h:321, gfx_menu.c:285 |  |
| `TT_MOUSE_STEPS` |  | menus.c:880, menus.c:893, menus.c:2805 (+1) |  |
| `TT_MSCALE` |  | heroes.c:571, heroes.c:572 | testing: scale part 1's positions |
| `TT_MSGBOX` |  | main.c:1447, main.c:1448 | (1.9.9) TwoTowers.sh's message in a window, when the system has no zenity (an AppImage on a bare desktop) |
| `TT_MSGQLOG` |  | twotowers_manual.c:14286 |  |
| `TT_MSGQSTAT` |  | twotowers_manual.c:13903 | (research) the queue's lists once a second |
| `TT_MSGQ_NOEXTRA` |  | twotowers_manual.c:14289, twotowers_manual.c:14307 | (2.0.1) no slot for it (the queue full): not linked -- a "0" in a type's list lost every earlier message of it |
| `TT_MSG_NOCHECK` |  | twotowers_manual.c:14266 |  |
| `TT_NAMELOG` |  | heroes.c:5776 |  |
| `TT_NAMEONCE` |  | heroes.c:5785 | { /* (2.0.1) looked for again now and then: the menus make copies of the names' tables as they load (one made while the * Berserker's name was set kept it on the wheel for every hero, a playtest) |
| `TT_NAMESHORT` |  | heroes.c:5725 |  |
| `TT_NAMESTRICT` |  | heroes.c:5395, heroes.c:5733 |  |
| `TT_NET` |  | menus.c:556, net.c:392, net.c:926 (+1) | (2.0.1) online play held back for 2.0.2: no Online on the main menu unless TT_ONLINE (or an online game's own restart) |
| `TT_NETDIFF` |  | twotowers_manual.c:18993 |  |
| `TT_NET_4P` |  | net.c:728, net.c:729, net.c:810 | (2.1: online is 2 players -- Co-op, and Versus' Deathmatch or Troll Battle) |
| `TT_NET_CHARDUMP` |  | twotowers_manual.c:19061, twotowers_manual.c:19061 |  |
| `TT_NET_CHATTEST` |  | net.c:474 | { /* (test) TT_NET_CHATTEST=text: said once, 100 steps into play |
| `TT_NET_CLKLOG` |  | twotowers_manual.c:19057 |  |
| `TT_NET_DELAY` |  | net.c:407, net.c:407 |  |
| `TT_NET_DMGE` |  | net.c:948, net.c:956, twotowers_manual.c:17366 (+1) | net_setenv(tt_coop_setting_env(3), "0"); /* (no teleport: each his own camera) |
| `TT_NET_DMGT` |  | net.c:948, net.c:956, twotowers_manual.c:17366 (+1) | net_setenv(tt_coop_setting_env(3), "0"); /* (no teleport: each his own camera) |
| `TT_NET_DROP` |  | net.c:331, net.c:331 | { /* (test) TT_NET_DROP=percent: packets lost on the way, as on a busy network |
| `TT_NET_HERO` |  | net.c:399, net.c:399, net.c:921 |  |
| `TT_NET_LOBBY` |  | menus.c:556, menus.c:1870, net.c:401 (+5) | (2.0.1) online play held back for 2.0.2: no Online on the main menu unless TT_ONLINE (or an online game's own restart) |
| `TT_NET_ME` |  | net.c:398, net.c:398, net.c:918 |  |
| `TT_NET_NEXTSCRIPT` |  | net.c:924, net.c:925 | (tests: the next start's own presses) |
| `TT_NET_NEXTSCRIPT2` |  | net.c:925 | net_setenv("RECOMP_PAD_SCRIPT", getenv("TT_NET_NEXTSCRIPT")); /* (tests: the next start's own presses) |
| `TT_NET_NOHEROESRESTART` |  | net.c:998 |  |
| `TT_NET_NOP1PAUSE` |  | net.c:555 | { /* (2.1) player 1's Start pauses the game, as off line (it goes to the game, the pause the same on every machine); the online menu * is his from the pause, Y (menus.c says so there). The others' Start opens it for them (a playtest) |
| `TT_NET_NOTE` |  | net.c:403, net.c:403, net.c:403 (+4) | if (getenv("TT_NET_POSTWAIT")) s_post_wait = 1; /* (2.1) player 2 back from his upgrades: waiting for the host |
| `TT_NET_PKTLOG` |  | net.c:333 |  |
| `TT_NET_PLAYERS` |  | net.c:406, net.c:406, net.c:919 |  |
| `TT_NET_PORT` |  | net.c:405, net.c:405 |  |
| `TT_NET_POSTWAIT` |  | net.c:402, net.c:759, net.c:931 (+1) | (2.1) player 2 back from his upgrades: waiting for the host |
| `TT_NET_SAVE` |  | net.c:404, net.c:404, net.c:938 (+1) | if (getenv("TT_NET_POSTWAIT")) s_post_wait = 1; /* (2.1) player 2 back from his upgrades: waiting for the host |
| `TT_NET_SEED` |  | net.c:367, net.c:367, net.c:920 |  |
| `TT_NET_SETTINGS` |  | net.c:400, net.c:400, net.c:917 |  |
| `TT_NET_STEPMS` |  | twotowers_manual.c:19079, twotowers_manual.c:19079 | (2.1) online, one step is 1/75 s on every machine (the frame rate held to 75 there): TT_NET_STEPMS to change it |
| `TT_NET_TYPELOG` |  | net.c:847, net.c:873, options.c:419 (+1) |  |
| `TT_NET_WATCHOFF` |  | twotowers_manual.c:19058, twotowers_manual.c:19058 |  |
| `TT_NMLOG` |  | twotowers_manual.c:17982 | (research) the special move's name element (list 1, 15): its text and switch |
| `TT_NOAIM` |  | heroes.c:874, heroes.c:1584 |  |
| `TT_NOAIM2` |  | heroes.c:865, heroes.c:1597 |  |
| `TT_NOALIGN` |  | heroes.c:1887 | his swing's strike at the hero's strike moment: the hero's events * (the strike, the swoosh, the next move's input window) timed by a * piecewise map that puts the hero's strike (its first strike event, * type 5) on his swing's fastest moment |
| `TT_NOBACKLEAF` |  | options.c:1816, options.c:1872, options.c:2031 | if (s_page == PG_P2CTL) draw_pad_line(ROW_Y0 + ROW_SHOWN * ROW_STEP + 14); /* (below the rows) |
| `TT_NOBEAM` |  | heroes.c:8255, heroes.c:8419, heroes.c:8720 (+2) | if (id == 22 && phase == 0) { extern uint32_t coop_p2_actor(void); uint32_t p2a = coop_p2_actor(); s_launch_p2 = p2a && G32(g_esp + 0x18) == p2a; } /* (1.9.9) player 2's shot: none of player 1's guest's ways (player 2 Legolas shot player 1 Saruman's beams) |
| `TT_NOCADENCE` |  | heroes.c:1867 | Sauron conserva su comportamiento de la entrega anterior. |
| `TT_NOCATCH` |  | heroes.c:7466 |  |
| `TT_NOCINE` |  | heroes.c:2678 |  |
| `TT_NOCINESET` |  | heroes.c:6324 | (1.7 final) The cutscenes' copies of the hero (Fangorn's: records * with his model and a set of his own, the hero's skeleton and the * cutscene's moves) kept that set: his model, now the guest's, was * posed on the hero's skeleton and came out torn and stretc… |
| `TT_NOCOMBATLOG` |  | heroes_troll_log.h:30 |  |
| `TT_NOCREDITS2` |  | credits_music.c:232, credits_music.c:246 |  |
| `TT_NODIFFSWOOSH` |  | menus.c:137, menus.c:164 | (2.1) the game's own swoosh for Easy, Normal, Expert at the words diff_layout moved, as the mouse's |
| `TT_NOEASE` |  | heroes.c:873, heroes.c:2018 |  |
| `TT_NOENDLVLSWAP` |  | heroes.c:4215 |  |
| `TT_NOEXIT` |  | menus.c:72 |  |
| `TT_NOFEW` |  | heroes.c:6514 |  |
| `TT_NOFIG` |  | heroes.c:4112 |  |
| `TT_NOFIGW` |  | heroes.c:3697 | his sword-hand weapon: its prop ("prxb": 32-byte vertices from +0x1000, * a strip), at his hand's attach point in the bind pose |
| `TT_NOFILMSKIP` |  | twotowers_manual.c:2896, twotowers_manual.c:2897 |  |
| `TT_NOFIREROCK` |  | heroes.c:8317 | (1.7) a plain stone, as Frodo's, until his ranged weapon's last * upgrade (Lava Rocks): then the burning rock, and every third one * lands as the Orthanc archers' fire pots do (projectile 4: it * bursts and leaves burning ground that hurts whoever stands in i… |
| `TT_NOFRODOSWAP` |  | heroes.c:8279, heroes.c:8294, heroes.c:8737 | (handled as this one when it strikes: below) |
| `TT_NOHELPMOVE` |  | menus.c:608 |  |
| `TT_NOHITBONE` |  | heroes.c:850, heroes.c:1986 |  |
| `TT_NOHUDAMMO` |  | heroes.c:859, heroes.c:2831 |  |
| `TT_NOIDLEFILL` | new | heroes.c:2045 |  |
| `TT_NOIMPWORD` |  | menus.c:138, menus.c:176 | int tt_diff_swoosh_x(int k, int def) { static const int cxs[3] = { 85, 228, 375 }; return diff_here() && k &gt;= 0 && k &lt; 3 && !getenv("TT_NODIFFSWOOSH") ? cxs[k] : def; } /* (2.1) the game's own swoosh for Easy, Normal, Expert at the words diff_layout moved, as… |
| `TT_NOLABELS` |  | heroes.c:6635 |  |
| `TT_NOLAUNCHKEY` |  | menus.c:623 |  |
| `TT_NOMACEVOLUME` |  | heroes.c:8039, heroes.c:8089 |  |
| `TT_NOMAPLOG` |  | menus.c:1098, menus.c:1171 | (research) once: each place's highlight boxes and the map's pictures (640x480) |
| `TT_NOMENUWEAPON` |  | heroes.c:4178, heroes.c:5172 | his weapon in the figure's hand (Isildur's sword, key 10) |
| `TT_NOMERGE` |  | heroes.c:636 | a model of several parts keeps its palette as it is: the * later parts' strips use the first part's slots as they * stand (Gandalf's hat tip) |
| `TT_NOMSGLATCH` |  | menus.c:1904 | { /* a message's "Press Enter to continue": Start as A. (2.0.0) And Start kept from the game until it is let go: the moment the * message closed, the Start still held was a fresh press to the screen under it -- on Load Game with no saves (screen 3) that * was… |
| `TT_NOOPTPAGES` |  | options.c:1890 |  |
| `TT_NOP2SELECT` |  | menus.c:1245, menus.c:1357, menus.c:1360 |  |
| `TT_NOP2UPN` |  | heroes.c:5637, heroes.c:5661 |  |
| `TT_NOPOTBURST` |  | heroes.c:7344 | a fire-pot rock the game put down without bursting it (its * landing on the ground often ends it as a plain rock would): * burst as the pot does, where it lies |
| `TT_NOPTADD` |  | heroes.c:1638 | { /* the attach points every playable hero has and his skeleton lacks * (4 head, 6 the spine turned to the target, 7 head, spine, hands, * pelvis, knees and feet, 8 head): the hero's lists, his bones for * the hero's, at the chunk's end. Sauron's had only 0-3… |
| `TT_NOPTFIX` |  | heroes.c:1675 |  |
| `TT_NOREDBOLT` |  | heroes.c:7430 |  |
| `TT_NORESOVR` |  | heroes.c:2589 |  |
| `TT_NORETARGET` |  | heroes.c:862, heroes.c:1559 |  |
| `TT_NORISING` |  | heroes.c:1560, heroes.c:1755 | (the Uruk-hai's rising attack: his own getting up, below) |
| `TT_NOROCKPOT` |  | heroes.c:8335 |  |
| `TT_NOROOTLOW` |  | heroes.c:1683 |  |
| `TT_NOSCENEARROW` |  | heroes.c:8677 | { /* (1.9.1) in a scene (no HUD) the arrow is nothing for a hero with no * bow: the level's archers draw it (the Plains of Rohan's opening, on * the wall) and drew Sauron's mace back as an arrow |
| `TT_NOSHADOW` |  | heroes.c:660 | What follows the tables (up to the first part's indices) is the * shadow volume's data, laid out by the model's own skeleton: with * a skeleton much unlike the hero's (Gandalf, Lurtz: over 50 bones * in use) the volumes come out torn and the stencil shadow sm… |
| `TT_NOSHIELD` |  | heroes.c:2253, heroes.c:2595 | (Versus) the shield orc's: placed by his left hand 33 (attach point 1, where the prologue's script puts it), on forearm 30 * (1.9.9: skin 12 -- it still said 14, his place before the roster changed: the shield was never his to break, and * Gandalf the White's… |
| `TT_NOSHOTSND` |  | heroes.c:2199, heroes.c:4707, heroes.c:4759 |  |
| `TT_NOSIZE` |  | heroes.c:3207 |  |
| `TT_NOSTRETCH` |  | heroes.c:1843 | { /* a move of his for one of the hero's: played at near the hero's pace * (attacks no slower than a little over his: they must answer the * button as the hero's do) |
| `TT_NOSWORD2` |  | heroes.c:6370, heroes.c:8679 | the sword drawn in his hand |
| `TT_NOTEX2` |  | heroes.c:8709 | its second layer (Sting's glow) |
| `TT_NOTINT` |  | heroes.c:3709, heroes.c:4180, heroes.c:5174 (+1) | if (skin_weapon(g, 1, &ws, &wm, &wt) && wm != EMPTY_PROP_KEY && !getenv("TT_NOMENUWEAPON")) { /* his weapon in the figure's hand (Isildur's sword, key 10) |
| `TT_NOTOUGH` |  | heroes.c:1849, heroes.c:2641 | if(troll_exit)target=ad; /* postura propia durante la salida, reloj del combo intacto |
| `TT_NOTROLL2` |  | heroes.c:5198 |  |
| `TT_NOTROLLBODY` |  | heroes.c:8066 | (134) pegado al troll: tambien el recorrido de su cuerpo a la cabeza |
| `TT_NOTROLLREACH` |  | heroes.c:8054 |  |
| `TT_NOTROLLSLAM` |  | twotowers_manual.c:18069 | { /* (1.9.9) the cave troll's club: as the NPC's, each swing ends in the slam of it striking the ground (Balin's Tomb's * 930; 926 is not in its bank), a moment after the swing's whoosh -- every mode, player 1 or 2 (TT_TROLLSLAM_MS the delay, TT_NOTROLLSLAM o… |
| `TT_NOUPGFIG` |  | heroes.c:4165 |  |
| `TT_NOUPGITEMS` |  | heroes.c:4026 |  |
| `TT_NOUPGNAMES` |  | heroes.c:5683 |  |
| `TT_NOVOICE` |  | heroes.c:4961, heroes.c:4971, heroes.c:5188 | if (getenv("TT_SNDLOG")) tt_dbg("[SND] select voice %d (ok %d)\n", g, s_selv_ok); /* testing |
| `TT_NOWAXIS` |  | heroes.c:8039, heroes.c:8085 | if (ret != 0xBA2AEu && ret != 0xBA314u) return 0; /* the sweep's two samples |
| `TT_NOWDROP` |  | heroes.c:8117 |  |
| `TT_NOWEAPON` |  | heroes.c:252, heroes.c:5271, heroes.c:8634 (+1) | his second hand: once the player's sword is given, the op again * for another slot, with his shield (the lookups swapped below) |
| `TT_NOWHITEBOLT` |  | heroes.c:7432 | if (!strcmp(s_skins[s_guest].name, "saruman")) return s_bolt_blue ? 4 : 3; /* (1.9.9) green-yellow, yellow |
| `TT_NO_ANIMCARRY` |  | twotowers_manual.c:2552 |  |
| `TT_NO_FALLFIX` |  | twotowers_manual.c:2710 |  |
| `TT_NO_FLAT_DISPATCH` |  | main.c:1170 | { /* (1.9.5) indirect calls (C++ virtual functions, the game's function * tables) find their target in one table read instead of a binary * search over the 8,700 functions |
| `TT_NO_GPUDOG` |  | twotowers_manual.c:1251 |  |
| `TT_NO_HOLD2` |  | twotowers_manual.c:1396 |  |
| `TT_NO_MSCARRY` |  | twotowers_manual.c:871 |  |
| `TT_NO_OPENRETRY` |  | menus.c:3150 | { extern volatile int tt_vs_start_pending; if (tt_coop_menu_go \|\| tt_coop_cover \|\| tt_vs_start_pending \|\| s_go_retry) s_coop_opening = 0; } /* (1.9.8: a start under way is never undone) |
| `TT_NO_PRIME` |  | main.c:1424, main.c:1443 |  |
| `TT_NO_STICKPAD` |  | menus.c:1965 |  |
| `TT_NO_UPGCOUNTFIX` |  | twotowers_manual.c:17876 |  |
| `TT_NO_WATCHDOG` |  | main.c:966 |  |
| `TT_OBJDUMP` |  | twotowers_manual.c:11560 | (research) |
| `TT_OBJNEAR` |  | twotowers_manual.c:11166, twotowers_manual.c:11166, twotowers_manual.c:16540 | (research) |
| `TT_OLDCLOCK` | new | twotowers_manual.c:711 | uint32_t tt_net_seed_v = 0x5EED1234u; /* (online: the host's, for every machine's "random" choices) |
| `TT_OLDFIN11T` | new | heroes.c:831, heroes.c:876, heroes_motion_quality.h:57 | (FIN11T) |
| `TT_ONEHAND` |  | heroes.c:1707 | testing: the bow's attach point the sword hand's |
| `TT_ONEPART` |  | heroes.c:593 | testing |
| `TT_ONLINE` |  | menus.c:556 | (2.0.1) online play held back for 2.0.2: no Online on the main menu unless TT_ONLINE (or an online game's own restart) |
| `TT_ONLINE_DX` |  | menus.c:567, menus.c:567 |  |
| `TT_ONLINE_LOG` |  | menus.c:577, menus.c:2625 | float px = pointer_x_for((float)cx, (float)y + hh * 0.5f); /* (the pointer where this word is drawn: in a wide window the HUD's right side is moved out, and * the word with it -- taken as the middle's, the box sat off the word, a playtest) |
| `TT_ONLINE_NOSWOOSH` |  | menus.c:581 | if (s_on_swoosh) { s_on_swoosh = 0; /* (2.1) the swoosh the game's items have, to Online's word: as the game's, at its height (the items' swoosh is * 0x104 + 28 a row; Credits', row 3, by its element's y), across from the middle of the word |
| `TT_ONLINE_WIDEBOX` |  | menus.c:568 | (2.1) its box just the word's (160), its middle kept: as wide as the |
| `TT_OPT_BACKONEPORT` |  | options.c:1960, options.c:1975 | { /* (1.9.8) B or Back on the first page or the Co-op / Versus menu, from any device: every pad the game reads gets * it for a moment. The game leaves Options on the port it listens to (the one that started the game or the pause), * which after a change of co… |
| `TT_OWNKICK` |  | heroes.c:1522 | the kick is the hero's for every guest (1.8): the game's kick * lands where his foot goes (knocking enemies back, and the * Deeping Wall's ladders off the wall), and his own swings in * the kick's place reached nothing -- they keep their own * attacks for eve… |
| `TT_OWNMOVES` |  | heroes.c:1791 |  |
| `TT_OWNPARRY` |  | heroes.c:1525 | and the parry (1.8): his own in its place (a swing, a kick, * a stance) held off fewer blows than the hero's |
| `TT_OWNROOT` |  | heroes.c:872, heroes.c:1934 |  |
| `TT_OWNSPECIAL` |  | heroes.c:1536 | (1.7.3: only the long scene moves, 39 and 136 -- 37 and 38 play * as a fight starts, and the short ones are fight moves: their * own there, as in 1.6) |
| `TT_OWNSTAB` |  | heroes.c:1550 | (131) 't' en rtcls: la estocada del heroe para ese invitado. * Lurtz es espadachin como Isildur: su remate R2 eran tajos de * pie y la hoja nunca bajaba al enemigo caido. |
| `TT_P1MSGLOG` |  | twotowers_manual.c:17381 |  |
| `TT_P1POSLOG` |  | menus.c:3035 | (test) |
| `TT_P1SCRIPT` |  | menus.c:1560, menus.c:1854 | (the menus listen to any pad; in play, co-op's own pads -- TT_P1SCRIPT_INPLAY: player 1's port too) |
| `TT_P1SCRIPT_FROMMENU` |  | menus.c:1565 | { /* times count from the main menu's first appearance (state 0 on screen 4) when TT_P1SCRIPT_FROMMENU is set, else from the launch |
| `TT_P1SCRIPT_FROMPLAY` |  | menus.c:1568 | (test: from play) |
| `TT_P1SCRIPT_INPLAY` |  | menus.c:1853, menus.c:1854 | if ((tt_vs_return \|\| tt_vs_played) && port &lt; 4) vs_return_nav(st); /* (any pad: which one the game reads as player 1's is not known here) |
| `TT_P1SCRIPT_REPEAT` |  | menus.c:1569, menus.c:1569 | (test: the script over and over) |
| `TT_P1SCRIPT_SHOTDIR` |  | menus.c:1586, menus.c:1593 | else if (!strcmp(c, "SHOT")) { /* a frame dump: &lt;smoke dir from TT_P1SCRIPT_SHOTDIR&gt;\p1s_&lt;from&gt;.bmp, once |
| `TT_P1TELE` |  | twotowers_manual.c:13859, twotowers_manual.c:13860 | (testing: "x,y,z,ms" -- player 1 put there once, any mode) |
| `TT_P2DUMP` |  | twotowers_manual.c:11845 |  |
| `TT_PADCLOCK_LVL` |  | twotowers_manual.c:719 | static float tt_real_ms; /* (the frame's time before any TT_FAKE_FRAME_MS) |
| `TT_PADSEEN` |  | menus.c:1855 | (research) each pad as it changes, before our own changes |
| `TT_PADSRC` |  | prompts.inc:708, prompts.inc:709 | testing: "act:src,act:src" -- as if bound so |
| `TT_PAD_STRICTOPEN` |  | twotowers_manual.c:1776 | (1.9.8) the one pad handle is shared: each open counted, each close takes one back, and a read of it is answered even * with none left open (TT_PAD_STRICTOPEN: as before). One flag set by every open and cleared by any close left a * player's title deaf: somet… |
| `TT_PARTDUMP` |  | heroes.c:7810, heroes.c:7812 | testing: a particle effect's emitters (the effects' table at [0x32AF90]) |
| `TT_PARTLOG` |  | heroes.c:7162 |  |
| `TT_PASSBRAIN_NOGUARD` |  | twotowers_manual.c:15774 |  |
| `TT_PB3MB` |  | twotowers_manual.c:19267 |  |
| `TT_PBLOG` |  | twotowers_manual.c:14835, twotowers_manual.c:14836 |  |
| `TT_PBMB` |  | twotowers_manual.c:19268, twotowers_manual.c:19268, twotowers_manual.c:19271 (+1) |  |
| `TT_PERFDIFF` |  | twotowers_manual.c:12071, twotowers_manual.c:12072 | (research) what Perfect mode changes on player 1: his actor before and after |
| `TT_PERFECT10` |  | twotowers_manual.c:15844 |  |
| `TT_PERFECT_SECS` |  | twotowers_manual.c:15844 |  |
| `TT_PKCHUNK` |  | twotowers_manual.c:18127 |  |
| `TT_PLAYAS` |  | heroes.c:371, heroes.c:5193 | (player 1 a guest: the level is his rebuild; player 2 a copy) |
| `TT_POKE8` |  | twotowers_manual.c:380 | TT_POKE8="1B0BFD:1,..." (testing): hold guest bytes at a value every * frame, e.g. the debug menu's switches (0x1B0BFD "DEBUG/Drop Pickups", * 0x43B112 "DEBUG/Display EXP and Runes"). |
| `TT_POOLTRACE` |  | twotowers_manual.c:19213, twotowers_manual.c:19332, twotowers_manual.c:19333 (+1) | (2.1) the game's allocators (0x000E6B50 and 0x000E6BD0 from the bottom, 0x000E6CE0 and 0x000E6D30 from the top): wrapped. * TT_POOLTRACE: what each caller takes from the pool (its "left" word, 0x6B1CE4) and the arena, logged every 10 s |
| `TT_POOL_FLOORKB` |  | twotowers_manual.c:19326 | { /* (2.0.3) with the memory above the console's (plenty, its own): the pool's last 1 MB kept, not 192 KB. * TT_POOL_FLOORKB: that many KB (testing) |
| `TT_POOL_MB` |  | twotowers_manual.c:18347 |  |
| `TT_POOL_NOFLOOR` |  | twotowers_manual.c:19322 |  |
| `TT_POOL_NOSPILL` |  | twotowers_manual.c:19281 | (2.1: 1 MB at most -- the Breached Wall's last asks were sizes read from broken data, 1.9 MB each, and spent it all) |
| `TT_POOL_SPILLEARLY` |  | twotowers_manual.c:5542 | (2.0.1: not by default -- see pool_spill) |
| `TT_POOL_SPILLKEEP` |  | twotowers_manual.c:19306 | (2.0.2) the main menu (4) and the mission select (1) only: 5 is |
| `TT_POOL_SPILLLOW` |  | twotowers_manual.c:19249, twotowers_manual.c:19327 | { /* (2.0.3) with the memory above the console's (plenty, its own): the pool's last 1 MB kept, not 192 KB. * TT_POOL_FLOORKB: that many KB (testing) |
| `TT_POOL_SPILLMB` |  | twotowers_manual.c:19282, twotowers_manual.c:19282 | if (getenv("TT_POOL_NOSPILL") \|\| !size \|\| size &gt; 0x100000u) return 0; /* (2.1: 1 MB at most -- the Breached Wall's last asks were sizes read from broken data, 1.9 MB each, and spent it all) |
| `TT_POOL_TESTDRAIN` |  | twotowers_manual.c:5543, twotowers_manual.c:19354 | if (coop_p2_t0 && coop_mode() == 3 && coop_nx() &gt;= 2 && getenv("TT_POOL_SPILLEARLY")) { static int once; if (!once) { once = 1; extern void tt_pool_spill_ready(void); tt_pool_spill_ready(); } } /* (2.0.1: not by default -- see pool_spill) */ /* (2.1: the spil… |
| `TT_POPLOG` |  | twotowers_manual.c:18002 | (research) the HUD texts that change: every element of the 21 lists, its text |
| `TT_POPSCAN` |  | twotowers_manual.c:17968, twotowers_manual.c:17969 | (research) where a pointer to a text starting with TT_POPSCAN's letters is kept |
| `TT_POPSCAN2` |  | twotowers_manual.c:17992, twotowers_manual.c:17993 | (research) TT_POPSCAN2=word: its UTF-16 copies in memory, then every 300 ms what points at them |
| `TT_POSLOG` |  | heroes.c:6857, heroes.c:7083, heroes.c:7125 (+1) | testing: the player actor's place, twice a second |
| `TT_POSLOGF` |  | heroes.c:7787 | testing: the player's place (0x43B15C +0xF0) every 15 frames |
| `TT_POSPUSH` |  | heroes.c:7611, heroes.c:7612 | testing: his place pushed along x this much each frame (do the writes hold?) |
| `TT_POTEVERY` |  | heroes.c:8335, heroes.c:8335 |  |
| `TT_PPOS` |  | heroes.c:7892 | testing: the player (0x43B15C)'s place (+0xF0) and matrix (+0x60), twice a second |
| `TT_PPOSMS` |  | heroes.c:7894, heroes.c:7894 | if (getenv("TT_PPOS") && G32(0x43B15Cu) &gt;= 0x80000000u) { /* testing: the player (0x43B15C)'s place (+0xF0) and matrix (+0x60), twice a second |
| `TT_PRDUMP` |  | prompts.inc:751 | testing: every pad button in each style, 64 and 32 px, to prdump.bmp |
| `TT_PRIME_NOTE` |  | main.c:1426, main.c:1433, main.c:1445 (+2) |  |
| `TT_PRJSCAN` |  | heroes.c:8355 | (research) the launched object's pointers to models and textures |
| `TT_PROBE_CAMSHIFT` |  | twotowers_manual.c:2918, twotowers_manual.c:2918 |  |
| `TT_PROBE_HP` |  | twotowers_manual.c:2847, twotowers_manual.c:2848, twotowers_manual.c:2849 |  |
| `TT_PROF_ALL` |  | main.c:866 | testing: every function, however small |
| `TT_PROJDUMP` |  | heroes.c:8219 | testing: the projectile database (rows 0x40 at [0x424A50], count [[0x424A4C]+0xC]) |
| `TT_PROJLOG` |  | heroes.c:8548, heroes.c:8559 | testing: projectiles |
| `TT_PROMPTS` |  | twotowers_host.h:316, gfx_menu.c:282 |  |
| `TT_PROMPTS_KIND` |  | prompts.inc:40 | testing |
| `TT_PS3_HIDAPI` |  | xinput_device.c:700, xinput_device.c:700 | Linux: a DualShock 3 through the kernel's own driver (hid-sony, evdev), * as SDL does by default there. Forced onto SDL's HIDAPI driver it was * found and named, but on a system whose hidraw node is readable (a udev * rule) no report ever came: the kernel dri… |
| `TT_PSURVEY` |  | heroes.c:7355 | testing: where it left |
| `TT_PS_PAD` |  | prompts.inc:471, twotowers_host.h:316 |  |
| `TT_PTP` |  | heroes.c:7896, heroes.c:7900, heroes.c:7901 | testing: "x,y,z,deg,frame" -- the player put there (with +0xF0) |
| `TT_PXRINGLOG` |  | twotowers_manual.c:18912 |  |
| `TT_PXRING_DX` |  | twotowers_manual.c:18920, twotowers_manual.c:18920 |  |
| `TT_PXRING_DY` |  | twotowers_manual.c:18920, twotowers_manual.c:18920 |  |
| `TT_PXRING_H` |  | twotowers_manual.c:18919, twotowers_manual.c:18919 | if (q == 5 && getenv("TT_PXRING_OLD")) { /* (2.1) his ring of flames: its size from its width (30 rounds his small medallion; scaled, 15, it was a speck), set * by eye round the medallion; mirrored (player 4) as player 2's is: the same way round, moved across… |
| `TT_PXRING_OLD` |  | twotowers_manual.c:18908, twotowers_manual.c:18916 | (2.0.1) his ring's own place and size (his meter's |
| `TT_PXRING_W` |  | twotowers_manual.c:18919, twotowers_manual.c:18919 | if (q == 5 && getenv("TT_PXRING_OLD")) { /* (2.1) his ring of flames: its size from its width (30 rounds his small medallion; scaled, 15, it was a speck), set * by eye round the medallion; mirrored (player 4) as player 2's is: the same way round, moved across… |
| `TT_QLOG` |  | twotowers_manual.c:14267, twotowers_manual.c:14994, twotowers_manual.c:14995 |  |
| `TT_RANGEDTOP` |  | heroes.c:7258, heroes.c:7258 |  |
| `TT_RECDUMP` |  | twotowers_manual.c:11559, twotowers_manual.c:11559 | (research) |
| `TT_RECLOG` |  | twotowers_manual.c:6116 | (research) |
| `TT_REFLOG` |  | heroes.c:6305 | testing: where the hero's keys stand |
| `TT_RELOCK` |  | heroes.c:8905 | testing: a save that has not finished the game |
| `TT_REMAP` |  | heroes.c:5156, heroes.c:5250 | each on his own skeleton with his own stance, pose and move * (TT_REMAP=1: re-rigged, with Aragorn's) |
| `TT_ROCKAHEAD` |  | heroes.c:8304, heroes.c:8304 | (el troll, mas ancho) |
| `TT_ROCKFLAME` |  | heroes.c:7334, heroes.c:7334 |  |
| `TT_ROCKFROMHAND` |  | heroes.c:8301 | from in front of him: the throw leaves from his empty bow hand, * which in his swing is at his side or behind him, and the rock * would strike his own body first. It leaves from the hand's place * moved ahead along the throw (TT_ROCKAHEAD units) |
| `TT_ROCKLOG` |  | heroes.c:7356 | if (getenv("TT_PSURVEY")) for (c = 0; c &lt; 3; c++) { a[c] = b[c] = GF(o + 0x3E8 + 4 * c); } /* testing: where it left |
| `TT_ROCKOLDFIRE` |  | heroes.c:8325 | { /* (1.8.2) the burning rock's fire: the fire pots' own trail (an effect * the game ties to each shot), not effects of ours made each frame -- * those took over the archers' pots' fire (the effect is one per id: * theirs went out while his rock flew) and sho… |
| `TT_ROCKPART` |  | heroes.c:7333, heroes.c:7333 |  |
| `TT_ROCKPARTS` |  | heroes.c:8374, heroes.c:8375 | testing: a particle per throw, in turn |
| `TT_ROOTKEYS` |  | heroes.c:1404 | testing |
| `TT_ROOTLOG` |  | heroes.c:2019 | testing: how far each move's root and its child go, his and the hero's |
| `TT_RTCLASSES` |  | heroes.c:827, heroes.c:852, heroes.c:1562 (+1) | if (g &gt;= N_SEL) { /* (C7A) the extras: their swing kinds (own or TT_RTCLASSES), else a changed rtcls reused the old set |
| `TT_RTDUMP` |  | heroes.c:1567 | testing |
| `TT_RTNOTURN` |  | heroes.c:868, heroes.c:1069 |  |
| `TT_RTYAW` |  | heroes.c:867, heroes.c:1063, heroes.c:1063 | testing: this turn |
| `TT_RT_GROUNDK` |  | heroes.c:1245, heroes.c:1245 |  |
| `TT_RT_NOBRANCH` |  | heroes.c:869, heroes.c:992 | and a bone the map hangs on another branch of the hero than its * parent's (Boromir's coat panels and belt, under his pelvis, given the * hero's spine) follows its parent's bone: his coat swings with his * hips, not his chest |
| `TT_RT_NOGROUND` |  | heroes.c:1162 | { /* (1.9.9) a fall or a hit: his lowest point kept where the hero's is (in proportion), by his root's height -- turned as * the hero turns, his longer body lay in the air: the Uruk captain knocked down flat at another hero's chest, Lurtz the * same (a playte… |
| `TT_RT_NOHAND` |  | heroes.c:863, heroes.c:1103 | his hands (the weapons' attach points) turn as the hero's * hands do, not as the bone the map gives them (Boromir's sword * hand maps to the hero's wrist): the blade then sweeps where * the hero's does, and the game's hit test (along the blade) * finds the en… |
| `TT_RT_NOROOT` |  | heroes.c:853, heroes.c:1136 | the root's moves |
| `TT_RT_NOVSCALE` |  | heroes.c:870, heroes.c:1123 |  |
| `TT_RT_OLDMAP` |  | heroes.c:864, heroes.c:976, heroes.c:992 (+1) | and a bone the map hangs on another branch of the hero than its * parent's (Boromir's coat panels and belt, under his pelvis, given the * hero's spine) follows its parent's bone: his coat swings with his * hips, not his chest |
| `TT_RUMBLE_LOG` |  | twotowers_manual.c:1810 |  |
| `TT_SAMEKEYS` |  | heroes.c:246, heroes.c:866 | the keys the player's guest model, texture and moves go in under in a * level (not the guest's own: the level's own copy of him keeps those) |
| `TT_SCENEBACK` |  | menus.c:3012, menus.c:3016 | (2.0.1: Back too -- its skip in co-op left the camera |
| `TT_SCENEBACKSKIP` |  | menus.c:3008 | (2.0.1) no cutscene skipping: Back (Tab) skipped a level's cutscene, a playtest |
| `TT_SCENESKIP` |  | twotowers_manual.c:1516 |  |
| `TT_SCENESKIPAT` |  | twotowers_manual.c:18773, twotowers_manual.c:18773 | (test) |
| `TT_SCENESTART` |  | menus.c:3015 | if (port &lt; 4 && (st-&gt;Gamepad.wButtons & (PAD_START \| (getenv("TT_SCENEBACK") ? 0 : PAD_BACK)))) { /* (2.0.1: Back too -- its skip in co-op left the camera * wandering through the rest of the scene, a playtest: Tab at the Gates of Moria's opening) |
| `TT_SCREENLOG` |  | twotowers_manual.c:564 | (research) each front-end screen change: its object, vtable, the screen it came from, the hero byte |
| `TT_SCREEN_NOCHECK` |  | twotowers_manual.c:14250 |  |
| `TT_SCRLOG` |  | menus.c:3051 | (research) |
| `TT_SCRWATCH` |  | twotowers_manual.c:13276, twotowers_manual.c:15628 |  |
| `TT_SDLBOX` |  | win32_compat.c:1723 | (ours first: SDL's may have no message system, or no font on a bare X server -- the AppImage catalog's test) |
| `TT_SEAMLOG` |  | twotowers_manual.c:9816 |  |
| `TT_SELDIFF` |  | menus.c:3160 | (research) the character select's object: its words that change |
| `TT_SELFHIT` |  | twotowers_manual.c:15919 | { /* (1.9.8) a hero's own weapon hitting him (Versus, player 1 as Frodo: his knife's blows landed on him while player 2's * knocked him about -- 20 and 30 units from player 2, a playtest: "Aragorn hits Frodo from anywhere"). Dropped. * TT_SELFHIT: as before |
| `TT_SELLOG` |  | heroes.c:8885 |  |
| `TT_SELVTEST` |  | heroes.c:8818 | testing: each guest's select line in turn |
| `TT_SETPOSLOG` |  | twotowers_manual.c:17381, twotowers_manual.c:17421, twotowers_manual.c:18487 | uint32_t tt_p1_setpos_from; /* (the last SetPosition on player 1: its caller) |
| `TT_SHBONE` |  | heroes.c:847, heroes.c:847, heroes.c:2470 (+2) | testing: other bones |
| `TT_SHLOG` |  | nv2a_d3d11.inc:1533, nv2a_gl.inc:2927 | { /* testing: TT_SHLOG -- the repairs made, once a second |
| `TT_SHOTBURST` | new | menus.c:3088, menus.c:3092 | bot test: "start_ms,count,step_ms,dir" -- a run of frame dumps |
| `TT_SHOTDUMP` |  | heroes.c:7946, heroes.c:8282, heroes.c:8347 (+1) | Gandalf's beam: as his bolt leaves (the launch done: the projectile * holds where it left, +0x3E8, and where it is aimed, +0x3F8), a line * of glowing particles from his staff's head to that point |
| `TT_SHOTDUMP1` |  | heroes.c:7946 |  |
| `TT_SHOTDUMPALL` |  | heroes.c:8401 | Gandalf's beam: as his bolt leaves (the launch done: the projectile * holds where it left, +0x3E8, and where it is aimed, +0x3F8), a line * of glowing particles from his staff's head to that point |
| `TT_SHOTLOG` |  | heroes.c:7296, heroes.c:7349, heroes.c:7351 (+11) | && (G32(g_esp + 16) == 15u \|\| shot_res_is(G32(g_esp + 4), s_bow_res, EMPTY_PROP_KEY)) && !getenv("TT_FRODOAXE")) { /* (1.9.1: the bow's arrows too, the variant he plays now) |
| `TT_SHOTMEM` |  | heroes.c:8346, heroes.c:8396 |  |
| `TT_SHOTS` |  | menus.c:3077, menus.c:3078 | bot test: "ms:file,..." frame dumps timed from the launch (menus too) |
| `TT_SHSKIN` |  | heroes.c:848, heroes.c:848, heroes.c:2470 (+2) | testing: other bones |
| `TT_SHVOL` |  | twotowers_manual.c:20154 |  |
| `TT_SHVOL2` |  | twotowers_manual.c:20137 |  |
| `TT_SIMHASH` |  | twotowers_manual.c:19045, twotowers_manual.c:19070 | { extern int tt_net_on(void), tt_net_active(void); if (tt_net_on() && !tt_net_active()) { inplay = 0; return; } } /* (online: counted from the meeting, the same step everywhere) |
| `TT_SIMHASH_ALL` |  | twotowers_manual.c:19071 |  |
| `TT_SIMHASH_AT` |  | twotowers_manual.c:19052 | { /* TT_SIMHASH_AT=a,b: every character of frames a to b, for finding where two runs part |
| `TT_SINK` |  | heroes.c:7470, heroes.c:7473 | testing: "frame,count[,depth]" -- he sinks depth (3) a frame for count frames from that frame of play (a fall-through, made) |
| `TT_SKINDRAWLOG` |  | twotowers_manual.c:18152, twotowers_manual.c:18158 |  |
| `TT_SKIPMOVIES` |  | net.c:923, kernel_bridge.c:3259 | (testing, coop-anything) TT_SKIPMOVIES: the movie reported missing, so bot runs don't sit through it * (the levels' preloaded death movie kept: the game-over death cam uses it). The host handle is left open. |
| `TT_SKIPPROLOGUE` |  | menus.c:3064 | (off: New Game keeps its prologue; the fix was for a launch with no save going into it) |
| `TT_SLOTLOG` |  | heroes.c:7953, heroes.c:7965 |  |
| `TT_SLOTSCAN` |  | heroes.c:2087 | testing: each motion's top (the highest bone) at its start and end, his and the hero's |
| `TT_SNDBLOCK` |  | twotowers_manual.c:18137, twotowers_manual.c:18137 | (testing; cdecl) |
| `TT_SNDLOG` |  | heroes.c:4970, heroes.c:9018, twotowers_manual.c:18056 (+1) | testing |
| `TT_SNDMEM` |  | heroes.c:9020 | testing: the entry the id finds, and its data |
| `TT_SPAWNLOG` |  | twotowers_manual.c:15421, twotowers_manual.c:15523, twotowers_manual.c:15537 (+8) | if (coop_ladarg[j].done) return; /* (kept already) |
| `TT_SPLOG` |  | twotowers_manual.c:2619 |  |
| `TT_SPLOG_FROM` |  | twotowers_manual.c:2646 |  |
| `TT_SPLOG_TO` |  | twotowers_manual.c:2646 |  |
| `TT_SPRINT` |  | heroes.c:7597, twotowers_host.h:321, gfx_menu.c:285 |  |
| `TT_SPRINTLOG` |  | heroes.c:7649 | testing |
| `TT_SPRINTNOGATE` |  | heroes.c:7640 | (1.9.1: no longer "at his usual running speed" -- that speed, once * overestimated, kept the sprint off; up against a wall his own step is * next to nothing anyway, and the extra is in proportion to it) |
| `TT_STABSCAN` |  | heroes.c:1488 | testing: each hero motion's sword hand, which way its axes point (z: up) |
| `TT_STARTUP_AREA` |  | twotowers_manual.c:2483, twotowers_manual.c:2483 | (testing: TT_STARTUP_AREA=bytes) |
| `TT_STEERLOG` |  | heroes.c:7713, heroes.c:7722 |  |
| `TT_STEERTEST` |  | menus.c:2434, menus.c:2436, menus.c:2439 | (testing: "dx,dy" -- the mouse moved so much every frame) |
| `TT_STEERTURN` |  | heroes.c:7685, heroes.c:7688 | testing: "a,b" -- a steady turn to the right from a to b s into play |
| `TT_STEER_DIR` |  | menus.c:2448 | (2.0.3, later: back as it was -- the mouse's push the stick, a playtest asked for it back; TT_STEER_DIR: the direction only, the 2.0.3 take) |
| `TT_STLOG` |  | twotowers_manual.c:800 | (research) the player's state changes (+0x408), his animation machine (+0x3F8) and the stick |
| `TT_STRIKEKEEP` |  | heroes.c:871, heroes.c:1907 | (1.7: on the hero's moment exactly -- 30% of his own * lateness kept, the blow came after the hit window and * missed; TT_STRIKEKEEP=1 the old way) |
| `TT_STRLOG` |  | twotowers_manual.c:18476 |  |
| `TT_SWAPALL` |  | heroes.c:6299 | only where the hero's model stands close by (his records, * the cutscenes' copies of him, the level's list of his * resources): others share the hero's moves (an elf, Sauron * in the prologue) and keep them |
| `TT_SWAPMESH` |  | heroes.c:6890, heroes.c:6891 | testing: Boromir's slot with Gandalf's model (or texture with =2) |
| `TT_SWEEPLOG` |  | heroes.c:7179, heroes.c:7997 |  |
| `TT_SWEEPT` |  | heroes.c:8002 | testing: each weapon's sweeps, at most one line per 100 ms, with the weapon's model |
| `TT_SWORD2ALL` |  | heroes.c:8680 |  |
| `TT_TABDUMP` |  | heroes.c:8205 | testing: the table at 0x424A0C (rows 0x4C), count [0x424A10]+0xC |
| `TT_TAILDUMP` |  | heroes.c:2112 | testing: the hero's record's header and tail |
| `TT_TELEPORT` |  | heroes.c:7919, heroes.c:7934, heroes.c:7936 | testing: no weapon op seen -- the player found by his start place |
| `TT_TEST49C80` |  | twotowers_manual.c:13656, twotowers_manual.c:13657 | (research) +49C bit 0x80 put on player 1 from this many ms on; his position logged |
| `TT_TESTBACKAT` |  | menus.c:3007, menus.c:3007 | (test) Back pressed three times |
| `TT_TESTHP` |  | heroes.c:861, heroes.c:861, heroes.c:2637 (+3) | testing: his health |
| `TT_TEST_EATNET` |  | menus.c:690 | (testing: the press lost) |
| `TT_TEST_GUESTBEAT` |  | heroes.c:5911, heroes.c:5911 | (test: Boromir's own records with that level finished) |
| `TT_TEST_NONET` |  | menus.c:466 |  |
| `TT_TEST_PXBOMB` |  | twotowers_manual.c:17492, twotowers_manual.c:17493 | (testing: player 1's hit on an explosive prop as if player 3 (0) or 4 (1) had made it) |
| `TT_TEST_RAWCOOP` |  | menus.c:687 | (testing: the game gets the press itself, for the safety net in tt_mm_colors_post) |
| `TT_TIP` |  | heroes.c:8513, heroes.c:8522, heroes.c:8522 | if (shield_on(bg)) { tip[0] = 1.2f; tip[1] = 1.4f; tip[2] = 3.6f; } /* the staff's head, in his left hand |
| `TT_TITLELOG` |  | menus.c:526, menus.c:2021, twotowers_manual.c:1787 (+1) | (1.9.8, research) the title: the game's copy of pad 0 at each poll while anything shows ([TITLEPAD]) |
| `TT_TITLE_GAMEPICK` |  | menus.c:2026 |  |
| `TT_TOASTDUMP` |  | twotowers_manual.c:11604, twotowers_manual.c:11605 | if (getenv("TT_ACH_TEST") && vs_state == 0 && now - vs_round_t0 &gt; 2000u) { COOP_PS int d; extern void tt_ach_unlock(const char *id); if (!d++) tt_ach_unlock(getenv("TT_ACH_TEST")); } /* (test) |
| `TT_TPANY` |  | menus.c:3036, menus.c:3039 | (testing) "x,y,z,ms[,dir]": player 1 put there ms after play starts, then a frame a second into dir |
| `TT_TPHL` |  | heroes.c:7909, heroes.c:7911 | testing: "x,y,z,heading_deg" -- the player put there (once, the first frames the owner is known) |
| `TT_TPIDX` |  | heroes.c:7929, heroes.c:7929 |  |
| `TT_TPNOPM` |  | menus.c:3043 |  |
| `TT_TPSTART` |  | heroes.c:7922, heroes.c:7922 |  |
| `TT_TROLLBOWTHROW` |  | heroes_troll_throw.h:19 |  |
| `TT_TROLLFULLWIND` |  | heroes.c:881, heroes.c:1819 | 126: la opcion cambia el banco generado; separar ambas caches para * que el retorno a la preparacion completa funcione sin borrar nada. |
| `TT_TROLLKIND0` |  | heroes.c:7060 |  |
| `TT_TROLLROCK` |  | heroes.c:2945, heroes.c:5334, heroes.c:8290 | (1.9.9) his log's bark (troll_log_patch) |
| `TT_TROLLROCKHAND` |  | heroes.c:8308 |  |
| `TT_TROLLROCKZ` |  | heroes.c:7277, heroes.c:7277 |  |
| `TT_TROLLSLAMLOG` |  | twotowers_manual.c:18038 | if (!troll_slam_due[w]) { troll_slam_due[w] = (tt_sim_tick() + d) \| 1u; if (tt_vs_on() && w &gt;= 0 && w &lt; 2 && vs_state == 0) tt_vs_st[w].swings++; } /* (Troll Battle's results: club swings) |
| `TT_TROLLSLAM_MS` |  | twotowers_manual.c:18035, twotowers_manual.c:18035 |  |
| `TT_TROLLURUKICON` |  | heroes.c:2824 | (1.9.9: the troll's own, hudammo\\troll.bmp -- was the Uruk-hai's burning rock) |
| `TT_TROLL_LEGACY_KNOCK` |  | heroes.c:1511 |  |
| `TT_TSCAN` | new | heroes.c:830, heroes.c:875, heroes.c:2008 (+1) | (FIN11T, testing) |
| `TT_TWEAKS` |  | net.c:939, net.c:956, twotowers_manual.c:135 (+1) | net_setenv(tt_coop_setting_env(3), "0"); /* (no teleport: each his own camera) |
| `TT_ULTRA_TEX` |  | twotowers_host.h:322, gfx_menu.c:285 |  |
| `TT_UNUSED` |  | options.c:215 | (2.1, online: the host's settings for every machine) |
| `TT_UPGALL` |  | heroes.c:8602 | testing: every upgrade bought, every hero |
| `TT_UPGITEMDUMP` |  | heroes.c:4050 | testing: the pictures as made |
| `TT_UPGXP` |  | twotowers_manual.c:17855 |  |
| `TT_UPG_SELFTEST` |  | heroes.c:4148, heroes.c:6894 | if (end && s_endlvl_g &gt;= 0 && s_endlvl_g &lt; N_SEL) g = s_endlvl_g; /* (2.1) co-op: an extra hero played by player 2-4 -- his picture as hero 4's for his results screen (and the one asked * for by endlvl_pic, player 1 an extra hero too: s_guest is then the next… |
| `TT_UPG_STEPS` |  | menus.c:2805, menus.c:2814 |  |
| `TT_UPNDUMP` |  | heroes.c:7796 | testing: hero 4's upgrade strings now against the game's own (how many differ, the first few) |
| `TT_UPNLOG` |  | heroes.c:5706 | testing |
| `TT_URUKPROJ` |  | heroes.c:8290, heroes.c:8290 | (1.9.9) the troll: Fangorn's trolls' log |
| `TT_USB_HLE` |  | twotowers_manual.c:1688 |  |
| `TT_VEH_STATS` |  | main.c:1049, win32_compat.c:2363 | { /* testing: TT_VEH_STATS=1 -- which device registers trap, every 10 s |
| `TT_VERSUS` |  | net.c:940, net.c:956, twotowers_manual.c:3007 | net_setenv(tt_coop_setting_env(3), "0"); /* (no teleport: each his own camera) |
| `TT_VS` | new | versus_arena_grid.inc:17 |  |
| `TT_VS4LOG` | new | twotowers_manual.c:19823 |  |
| `TT_VS4_CAMPULLLOG` | new | twotowers_manual.c:20039 |  |
| `TT_VS4_CAMSEP` | new | twotowers_manual.c:20005, twotowers_manual.c:20005 | (held at 18: the eye goes back and up with it, and at 35 apart it stood 31 back and 17 up -- over the roof or behind * the walls of an arena with them, a black screen in a bot test) |
| `TT_VS4_DOWNLOG` | new | twotowers_manual.c:19735 |  |
| `TT_VS4_LEASH` | new | twotowers_manual.c:19752, twotowers_manual.c:19752 | (21 units from the others' middle: the camera, held at 18 apart, keeps them in view) |
| `TT_VS4_NOCAMPULL` | new | twotowers_manual.c:20034 |  |
| `TT_VS4_NOHOLD` | new | twotowers_manual.c:19739, twotowers_manual.c:19745 | (v2, AI) the knockdown (47 falling, 48 lying, 52 getting up) raised again while he lies, |
| `TT_VS4_NOHUD` | new | twotowers_manual.c:12114, twotowers_manual.c:12801 |  |
| `TT_VS4_OVLHUD` | new | twotowers_manual.c:12114, twotowers_manual.c:12801 |  |
| `TT_VS4_TAGHP` | new | twotowers_manual.c:20020 | (their gauges show it now, vs4_hud_frame; the game's font drew '%' as "up") |
| `TT_VSNAVLOG` |  | menus.c:1845 |  |
| `TT_W2` |  | heroes.c:256, heroes.c:258, heroes.c:877 | testing: LEVEL,MESH,TEX |
| `TT_WALKCAMPAIGN` |  | menus.c:3034, menus.c:3034 | (test) |
| `TT_WALKGRID` |  | twotowers_manual.c:11161 |  |
| `TT_WATCH` |  | twotowers_manual.c:1175 |  |
| `TT_WDBDUMP` |  | heroes.c:7162 |  |
| `TT_WD_TEST` |  | main.c:708 |  |
| `TT_WHEELLOG` |  | options.c:2331 | } else if (s_page == PG_COOPMENU) { /* (2.1) the Co-op menu's rows: the view moves, the choice kept in it (on New / Load Game: left there) |
| `TT_WHITERGB` |  | heroes.c:7411, heroes.c:7411 |  |
| `TT_WIDE_TRACE` |  | twotowers_manual.c:1075 |  |
| `TT_WINS` |  | heroes.c:3336, heroes.c:3336 |  |
| `TT_WOBJSHOW` |  | heroes.c:6857, heroes.c:7079, heroes.c:7080 (+1) | testing: flag word +0x110 bits off |
| `TT_WOBJWATCH` |  | heroes.c:6857, heroes.c:7087, heroes.c:7087 (+2) |  |
| `TT_WOPDUMP` |  | heroes.c:8609 | the weapon script op: the player's weapon in that hand becomes the * guest's own (resource lookups of type 2 = model, 1 = texture) |
| `TT_WOPLOG` |  | heroes.c:8661, heroes.c:8687 | if (id == 2 && phase == 0 && getenv("TT_LKLOG")) /* testing: every resource lookup |
| `TT_WORLDDUMP` |  | twotowers_manual.c:11552 | (research) the world, its sectors and portals |
| `TT_WREACH` |  | heroes.c:8085, heroes.c:8085 | if (ret != 0xBA2AEu && ret != 0xBA314u) return 0; /* the sweep's two samples |
| `TT_WSLOT` |  | heroes.c:255, heroes.c:255 | if ((slot == 0 \|\| slot == 1) && !strcmp(s_skins[sk].name, "ent") && !getenv("TT_ENTCLUB")) { *src = s_skins[sk].wsrc; *mesh = EMPTY_PROP_KEY; *tex = s_skins[sk].wtex; return 1; } /* (1.9.9) bare-handed |
| `TT_WWATCH` |  | twotowers_manual.c:794 | { /* testing: TT_WATCH=guest address, from TT_WATCH_AT ms of game time ([WATCH] lines: who writes it) |
| `TT_WWATCH_AT` |  | twotowers_manual.c:794 | { /* testing: TT_WATCH=guest address, from TT_WATCH_AT ms of game time ([WATCH] lines: who writes it) |
| `TT_XENT` |  | heroes.c:849, heroes.c:849, heroes.c:1670 (+1) | testing |
| `TT_XSLOT` |  | heroes.c:846, heroes.c:846, heroes.c:1665 (+3) | { /* his third weapon: the weapon op puts script slot 2 on the skeleton's * attach point 8 (the head's) and slot 3 on point 12 (none in the * guests' skeletons) -- point 12 made the bow hand's (point 0's * bone list), so Boromir's shield is on his left arm |
| `TT_YAWFIND` |  | heroes.c:7732 |  |
| `TT_ZSCAN` |  | heroes.c:2022 | testing: each composed move's root height (lowest, and over the lowest bone), his and the hero's |

## Runtime (xboxrecomp) switches — `RECOMP_*` (243)

| Switch | New | Where | Comment |
|---|---|---|---|
| `RECOMP_AA` |  | twotowers_host.h:304, twotowers_host.h:306, gfx_menu.c:270 | fxaa, msaa2, msaa4, msaa8, msaa4+fxaa, msaa8+fxaa |
| `RECOMP_AC97_READY` |  | main.c:1271, twotowers_host.h:428, twotowers_host.h:428 (+1) | Bring up the emulated APU. * * Gated on the same variable that unmaps its registers, because the two * halves are useless apart: a trap with no model declines every access, * and a model nothing traps into never sees a register. The APU walks * Xbox physical… |
| `RECOMP_ACK_SLEEPUS` |  | xbox_memory_layout.c:1142 | { /* (testing, RECOMP_ACK_SLEEPUS=n: a short sleep instead of the yield) |
| `RECOMP_ALL_3D` |  | nv2a_sw3d.inc:213 | Every programmed batch goes through the full pipeline (combiners, * blend equations, masks, stencil); the 2D path approximated them and * The Two Towers' post passes came out black. RECOMP_FAST_2D restores * the old split for the pass-through program. |
| `RECOMP_ANISO` |  | twotowers_host.h:301, twotowers_host.h:301, nv2a_d3d11.inc:131 (+2) |  |
| `RECOMP_APUVOICELOG` |  | nv2a_pb_exec.c:2711 |  |
| `RECOMP_APU_DSP_ACK` |  | apu_dsp.c:61 |  |
| `RECOMP_APU_GSTAT` |  | apu_vp.c:1289 |  |
| `RECOMP_APU_HOLDSKIP` |  | apu_core.c:548 | voice updates, and a method trap waits for the title) holds back the * chip's METHODS; its voices keep playing. Here a frame that came round * while the front end was held used to be skipped -- 32 samples of * silence, 3-10% of all sound -- heard as crackle a… |
| `RECOMP_APU_LIFELOG` |  | apu_vp.c:1319 |  |
| `RECOMP_APU_MIXDOWN_ALL` |  | apu_dsp.c:91 |  |
| `RECOMP_APU_NOPIOLOCK` |  | apu_vp.c:654 |  |
| `RECOMP_APU_NORAMP` |  | apu_vp.c:1346 |  |
| `RECOMP_APU_OFFBT` |  | apu_vp.c:138 | { /* testing: RECOMP_APU_OFFBT=&lt;hex base&gt; -- who turns that sound off (host call stack, offsets from voice_off) |
| `RECOMP_APU_PIOSTAT` |  | apu_vp.c:231 | { /* testing: RECOMP_APU_PIOSTAT=1 -- how often each method is sent, every 10 s |
| `RECOMP_APU_PITCHLOG` |  | apu_vp.c:462 |  |
| `RECOMP_APU_RTRACE` |  | apu_core.c:102, apu_vp.c:624 |  |
| `RECOMP_APU_SITES` |  | apu_mmio_hook.c:341 | RECOMP_APU_SITES=1: which code makes the trapped APU accesses, and * how many a second (each one is an exception round trip). |
| `RECOMP_APU_STREAMLOG` |  | apu_vp.c:1355 | { /* (testing) RECOMP_APU_STREAMLOG: each stream voice's gains, every 2 s |
| `RECOMP_APU_STREAMTEST` |  | apu_vp.c:1363 | (testing: the streams' share of the mix) |
| `RECOMP_APU_TRACE` |  | apu_mmio_hook.c:374, apu_vp.c:864 | What the title actually asks the APU for. The DSPs are stubbed here, so * a title that waits on one waits forever, and the only way to work out * what it is waiting for is to see the register traffic that precedes the * wait. |
| `RECOMP_APU_VOLLOG` |  | apu_vp.c:431 | { /* testing: RECOMP_APU_VOLLOG=1 -- each voice's VOLA as it is sent (ms, voice, value) |
| `RECOMP_APU_VTRACE` |  | apu_vp.c:148, apu_vp.c:210 |  |
| `RECOMP_ASPECT` |  | twotowers_host.h:286, twotowers_host.h:293, nv2a_d3d11.inc:1212 (+4) | Window size: RECOMP_WINDOW_SIZE=WxH, else a picture of the chosen * shape (RECOMP_ASPECT, 4:3 by default) about 960 high, kept inside * the work area. |
| `RECOMP_ASYNC_IO` |  | kernel_bridge.c:3593 |  |
| `RECOMP_AUDIO_CUSHION` |  | apu_core.c:440 |  |
| `RECOMP_AUDIO_DUMP` |  | apu_core.c:310 |  |
| `RECOMP_AUDIO_OUT` |  | twotowers_host.h:419, twotowers_host.h:420, apu_core.c:238 (+2) | { /* (C2) [Audio] output=0 / RECOMP_AUDIO_OUT=0 means no sound at all: before, xa2_init said no and the waveOut fallback * played anyway (the APU is still emulated; nothing reaches the speakers) |
| `RECOMP_BACKGROUND_INPUT` |  | twotowers_host.h:407, twotowers_host.h:408, xinput_device.c:1550 |  |
| `RECOMP_BASE_VERTEX` |  | nv2a_d3d11.inc:2306 | (1.9.5) RECOMP_BASE_VERTEX=1: batches drawn with a base vertex, the ring * bound once. Off by default: on an NVIDIA card it made the driver's share * of the render thread larger, not smaller. |
| `RECOMP_BATCHLOG` |  | nv2a_sw3d.inc:2315 |  |
| `RECOMP_BATCH_SHAPES` |  | nv2a_d3d11.inc:2649, nv2a_d3d11.inc:2752 |  |
| `RECOMP_BIGTRI` |  | nv2a_d3d11.inc:2649, nv2a_d3d11.inc:2791, nv2a_sw3d.inc:1801 | { /* testing: RECOMP_BIGTRI=1 logs batches with screen-spanning triangles, 2 also skips them |
| `RECOMP_BLEND_STATS` |  | nv2a_sw3d.inc:2209 |  |
| `RECOMP_BLT_MODEL` |  | nv2a_d3d11.inc:3497 |  |
| `RECOMP_BRIGHTNESS` |  | twotowers_host.h:313, gfx_menu.c:281 |  |
| `RECOMP_CAPTURE` |  | nv2a_pb_exec.c:3191 |  |
| `RECOMP_CAPTURE_FILE` |  | nv2a_pb_exec.c:3199 |  |
| `RECOMP_CB_GRID` |  | kernel_bridge.c:2712 | (1.9.3) A guest thread that waits on the GPU while a D3D * callback is queued wakes this thread at once instead of * at the next 2 ms tick: at 200+ fps the game waits on * those callbacks every frame, and the tick added about * 1 ms to each. The tick grid sta… |
| `RECOMP_CB_ONE` |  | kernel_bridge.c:2333 | (1.9.3) Every callback queued, at each tick: one a tick (2 ms) made * each frame wait two ticks for its pair of frame-timing callbacks * before the next could start -- 4 ms of every frame spent waiting, and * the frame rate held to about 250. The flush value… |
| `RECOMP_CB_WAKE` |  | kernel_bridge.c:2323, kernel_bridge.c:2689 | static int spaced = -1; /* the old opt-in wake mode kept 2 ms between runs |
| `RECOMP_CHG_HIST` |  | nv2a_pb_exec.c:2272 | { /* testing: RECOMP_CHG_HIST=1 -- which registers change between draws, every 5 s |
| `RECOMP_CMDLINE` |  | kernel_bridge.c:244 | empty string at 0x00772EA7 when the call fails -- which is what a NULL * page produces, so the engine started with no arguments and no map. * * On hardware the launcher fills this in before rebooting into the title. * RECOMP_CMDLINE does the same thing here,… |
| `RECOMP_CONST_JOIN` |  | nv2a_d3d11.inc:2253 |  |
| `RECOMP_CONTIGLOG` |  | kernel_bridge.c:714, kernel_bridge.c:813, kernel_bridge.c:832 | From the contiguous window, not the general heap: the caller is * entitled to assume (VA & 0x0FFFFFFF) \| 0x80000000 == VA, because that * is how a driver converts between the address it holds and the one it * hands the hardware. See xbox_ContiguousAlloc. |
| `RECOMP_CONTIG_FIRSTFIT` |  | xbox_memory_layout.c:3103 | (2.0.1) the smallest free block that holds it (best fit), not the first: sound streams take 20 KB and 36 KB packets * by turns, and first fit cut 20 KB out of each freed 36 KB, leaving 16 KB pieces nothing could use -- after hours of * play megabytes free in… |
| `RECOMP_CONTIG_LOG` |  | xbox_memory_layout.c:3213 |  |
| `RECOMP_CONTIG_NOREUSE` |  | xbox_memory_layout.c:3089 |  |
| `RECOMP_CONTIG_ROUND` |  | xbox_memory_layout.c:3171 | (testing) the sound packets at one size: the game's sound |
| `RECOMP_CONTIG_STRICTREST` |  | xbox_memory_layout.c:3198 | (2.0.1) the window full: a block freed less than the rest time ago rather than none. A level's end frees its * sound and texture blocks and the next screen asks again within the rest, so each level grew the window by its * own, until it was full and a stream'… |
| `RECOMP_CONTIG_TESTFILL` |  | xbox_memory_layout.c:3178, xbox_memory_layout.c:3178 | { /* testing: RECOMP_CONTIG_TESTFILL=KB -- that much of the window taken once the level is up (the screen's first * 6 = play, by a caller's word: xbox_contig_testfill_now), as a long session would have it |
| `RECOMP_CPU_LOCK` |  | kernel_hal.c:185 |  |
| `RECOMP_CS_MODE` |  | kernel_rtl.c:253 |  |
| `RECOMP_CS_TRACE_CRT` |  | kernel_rtl.c:417 |  |
| `RECOMP_CS_WATCH` |  | kernel_rtl.c:438 |  |
| `RECOMP_CULL_FLIP` |  | nv2a_sw3d.inc:1782 |  |
| `RECOMP_D3D_IDLE_EVENT` |  | twotowers_host.h:403, twotowers_host.h:403, kernel_bridge.c:2343 |  |
| `RECOMP_DELAY_STATS` |  | kernel_bridge.c:1754 | Looked up once: this bridge runs millions of times a second when a * title yields in a loop, and getenv() scans the environment under a * CRT lock every time it is called. |
| `RECOMP_DELAY_TRACE` |  | kernel_thread.c:456 |  |
| `RECOMP_DIAG_BATCH` |  | nv2a_sw3d.inc:2112 |  |
| `RECOMP_DPI_UNAWARE` |  | fb_present.c:678 |  |
| `RECOMP_DSP_ACK` |  | twotowers_host.h:432, twotowers_host.h:439, twotowers_host.h:440 (+1) | DirectSound's effect-image download (0x0012C0FF) posts command 3 in the * DSP scratch block and spins until the DSP clears it; the DSP is a stub * here, so the runtime completes that word for it. |
| `RECOMP_FB_CPU_SHOW` |  | fb_present.c:1360 |  |
| `RECOMP_FB_DUMP` |  | nv2a_d3d11.inc:3415, nv2a_gl.inc:3465, nv2a_pb_exec.c:559 (+4) | Frame dumps read the GPU's picture back into guest memory; only on * the frames the dumper will look at (a readback every frame halves the * frame rate). |
| `RECOMP_FB_VA` |  | fb_present.c:115, fb_present.c:143, fb_present.c:918 (+1) | RECOMP_FB_VA pins the window to one guest address instead of following * whichever surface is being drawn into. A black window cannot distinguish * "the read path is broken" from "the title rendered black", and pointing * it at memory known to have content se… |
| `RECOMP_FB_WINDOW` |  | twotowers_host.h:247, twotowers_host.h:248, fb_present.c:842 (+2) |  |
| `RECOMP_FB_WINDOW_DUMP_EVERY` |  | nv2a_d3d11.inc:3418, nv2a_gl.inc:3468, fb_present.c:809 (+1) | RECOMP_FB_WINDOW_DUMP_EVERY=&lt;frames&gt; dumps repeatedly instead. * This window follows the address AvSetDisplayMode gave, which is * what the CRTC scans and therefore what a person sees; the * pushbuffer executor's own dump follows its draw surface. With * doub… |
| `RECOMP_FIND_NAN` |  | nv2a_pb_exec.c:3027 |  |
| `RECOMP_FIND_QUAD` |  | nv2a_pb_exec.c:3033 |  |
| `RECOMP_FMV_DUMP` |  | video_pump.c:140, video_pump.c:143 | A couple of frames to disc as evidence that real pixels were * drawn -- two of them, far enough apart to show the picture moving * rather than one still held for the duration. |
| `RECOMP_FMV_HOST` |  | kernel_bridge.c:3275 | a bring-up where that does not exist yet, the video the game just asked * for can still be shown. The trigger is the title opening the file, so * this plays when the game decides to play it, not on a timer, and it * plays the file the game chose. * * Off unle… |
| `RECOMP_FORCE_RETURN` |  | xbox_memory_layout.c:1802 |  |
| `RECOMP_FRAME_CAP` |  | nv2a_pb_exec.c:2222 | static int force = -1; /* testing: RECOMP_FRAME_CAP=&lt;n&gt; |
| `RECOMP_FS_BACK_EXCLUSIVE` |  | fb_present.c:560 | (exclusive taken again the same way left the films slow, a playtest log: borderless kept for the session. * RECOMP_FS_BACK_EXCLUSIVE: exclusive again 700 ms later, as before) |
| `RECOMP_FS_RES` |  | twotowers_host.h:266, twotowers_host.h:267, gfx_menu.c:232 |  |
| `RECOMP_FULLSCREEN` |  | twotowers_host.h:262, twotowers_host.h:264, fb_present.c:740 (+8) |  |
| `RECOMP_FX_MAX` |  | twotowers_manual.c:2279 |  |
| `RECOMP_GFXMENU_OPEN_AT` |  | gfx_menu.c:585 | { /* testing: RECOMP_GFXMENU_OPEN_AT=ms (from the first pad read) opens it on page RECOMP_GFXMENU_PAGE |
| `RECOMP_GFXMENU_PAGE` |  | gfx_menu.c:586, gfx_menu.c:586 | { /* testing: RECOMP_GFXMENU_OPEN_AT=ms (from the first pad read) opens it on page RECOMP_GFXMENU_PAGE |
| `RECOMP_GL_PERSIST` |  | nv2a_gl.inc:1641, nv2a_gl.inc:1641 |  |
| `RECOMP_GL_RINGTEST` |  | nv2a_gl.inc:442 |  |
| `RECOMP_GL_SYNC_COMPILE` |  | nv2a_gl.inc:1651 |  |
| `RECOMP_GPU_ASYNC` |  | nv2a_pb_scan.c:476 | (not yet tried on a Mac: Cocoa's OpenGL from a second thread) |
| `RECOMP_GPU_CULLFLIP` |  | nv2a_d3d11.inc:1033, nv2a_gl.inc:1829 | Window y grows down in both, so "clockwise" means the same thing * to the NV2A and to D3D's rasteriser. |
| `RECOMP_GPU_DISCARD` |  | nv2a_d3d11.inc:1281 | wined3d maps NO_OVERWRITE slowly |
| `RECOMP_GPU_MARK` |  | nv2a_d3d11.inc:2846 |  |
| `RECOMP_GPU_NOCULL` |  | nv2a_d3d11.inc:1019, nv2a_gl.inc:1820 |  |
| `RECOMP_GPU_NOZCLIP` |  | nv2a_d3d11.inc:1034, nv2a_gl.inc:1834 | NV2A clips z at SET_CLIP_MIN/MAX |
| `RECOMP_GPU_NO_PIPECACHE` |  | nv2a_d3d11.inc:913 |  |
| `RECOMP_GPU_NULL` |  | nv2a_d3d11.inc:2650, nv2a_d3d11.inc:2775, nv2a_d3d11.inc:2831 (+2) | static int nul = -1; /* RECOMP_GPU_NULL: measure the CPU side alone |
| `RECOMP_GPU_SKIP` |  | nv2a_d3d11.inc:2628, nv2a_gl.inc:3011 |  |
| `RECOMP_GPU_SPLIT_VI` |  | nv2a_d3d11.inc:2051, nv2a_d3d11.inc:2649 |  |
| `RECOMP_GPU_SYNC` |  | nv2a_pb_scan.c:473 | (1.9.5) OpenGL too: its context is made current by the first * thread that draws (gpu_init), which is then the render thread |
| `RECOMP_GPU_TRUEGET` | new | nv2a_pb_scan.c:359 |  |
| `RECOMP_GPU_ZFORMAT` |  | nv2a_d3d11.inc:1616, nv2a_gl.inc:1891 | Window z goes to D3D depth as z / zmax, and the D3D rasteriser * clips 0 &lt;= z &lt;= w exactly where the NV2A clips at SET_CLIP_MIN/MAX * (the title sets 0 and the depth format's maximum). |
| `RECOMP_GUEST_AFFINITY` |  | kernel_bridge.c:528, kernel_bridge.c:2802, kernel_thread.c:120 (+1) | It calls the title's ISR: guest code, so it lives on the guest core. |
| `RECOMP_HUDOWNLOG` |  | nv2a_pb_exec.c:2058 | s_own_cur ^= 1; s_own_nb[s_own_cur] = 0; /* (hud_own_piece: this frame's become the last frame's) |
| `RECOMP_HUD_ANCHOR` |  | twotowers_host.h:317, gfx_menu.c:283 |  |
| `RECOMP_HUD_STRETCH` |  | nv2a_d3d11.inc:2648, nv2a_d3d11.inc:2704, nv2a_gl.inc:3060 |  |
| `RECOMP_HWVP_DENY` |  | nv2a_d3d11_vp.inc:357 |  |
| `RECOMP_HW_PS` |  | nv2a_d3d11_ps.inc:264, nv2a_gl.inc:2653 |  |
| `RECOMP_HW_PS_SYNC` |  | nv2a_d3d11_ps.inc:294 |  |
| `RECOMP_HW_VP` |  | twotowers_host.h:371, twotowers_host.h:374, nv2a_d3d11.inc:1224 (+2) |  |
| `RECOMP_HW_VP_SYNC` |  | nv2a_d3d11_vp.inc:377 |  |
| `RECOMP_INLINE_LOG` |  | nv2a_pb_exec.c:2312 |  |
| `RECOMP_INPUT_DIAG` |  | usb_gamepad.c:321 |  |
| `RECOMP_IO_TRACE` |  | kernel_bridge.c:9551 |  |
| `RECOMP_IRQL_TRACE` |  | kernel_hal.c:319 | RECOMP_IRQL_TRACE prints the first few transitions. The pairing is what * matters: a raise to 2 followed by a lower from 2 nets out, and a lower * whose old level is not the level the raise set is a calling-convention * bug upstream of here, not a title doing… |
| `RECOMP_KB_LAYOUT` |  | twotowers_host.h:414, twotowers_host.h:417, input_bind.c:112 (+1) |  |
| `RECOMP_KERNEL_LOG_BUDGET` |  | kernel_bridge.c:398 |  |
| `RECOMP_KERNEL_WATCH` |  | kernel_bridge.c:9431 |  |
| `RECOMP_KERNEL_WATCH_ALL` |  | kernel_bridge.c:9587 | Reporting only on change misses the case that matters most: a value * that was already wrong before the first call sampled it. Printing * every sample under RECOMP_KERNEL_WATCH_ALL shows when it changed * even if no single bridge did it. |
| `RECOMP_KEYBOARD` |  | twotowers_host.h:405, twotowers_host.h:406, xinput_device.c:1143 (+1) |  |
| `RECOMP_KEY_SCRIPT` |  | fb_present.c:980 |  |
| `RECOMP_KEY_SCRIPT_ARM` |  | fb_present.c:976, fb_present.c:983 | (testing: times from the game's mark) |
| `RECOMP_KEY_TRACE` |  | fb_present.c:509, fb_present.c:1307 | The obvious diagnostic -- sampling which keys are held, once a * second, from the input path -- cannot tell a key that was never * pressed from one that was tapped: a 100 ms press is caught about * one time in ten. That ambiguity is expensive when the only wa… |
| `RECOMP_MB_DBG` |  | nv2a_d3d11.inc:2516 | static int dbg = -1; /* testing: RECOMP_MB_DBG=1 -- why unchanged draws did not join |
| `RECOMP_MENU_FILL` |  | twotowers_host.h:318, gfx_menu.c:283 |  |
| `RECOMP_METHOD_HIST` |  | nv2a_pb_exec.c:2299, nv2a_pb_exec.c:2417 |  |
| `RECOMP_MIPMAPS` |  | twotowers_host.h:302, twotowers_host.h:303, nv2a_d3d11.inc:131 (+2) |  |
| `RECOMP_MOVIE_FILL` |  | twotowers_host.h:318, gfx_menu.c:283 |  |
| `RECOMP_NOHIGHMEM` |  | xbox_memory_layout.c:2387 | (2.0.3) The memory above the window (XBOX_CONTIG_HIGH_BASE): plain * zeroed pages, no alias. RECOMP_NOHIGHMEM: not mapped (as before). |
| `RECOMP_NOSPLITVP` | new | nv2a_pb_exec.c:2606 |  |
| `RECOMP_NO_3D` |  | nv2a_pb_exec.c:1471 | A batch the title runs through a vertex program, or object-space * geometry under the fixed-function transform: the 3D path. Screen-space * batches under fixed function keep the original 2D path. |
| `RECOMP_NO_APU_IRQ` |  | kernel_bridge.c:2278 | On by default again now that the guest sees its IRQL (kernel_hal.c, * irql_mirror); RECOMP_NO_APU_IRQ turns it off. |
| `RECOMP_NO_FPS_LOG` |  | nv2a_pb_exec.c:2685 |  |
| `RECOMP_NO_FS_REFRESH` |  | fb_present.c:579 | (1.9.8) coming back in full screen, the films played slowly until the full-screen kind was changed and changed * back (F10, a playtest): done here a moment after coming back. RECOMP_NO_FS_REFRESH: off |
| `RECOMP_NO_HR` |  | kernel_thread.c:187, kernel_thread.c:293 | if (t &gt; 200000) /* long waits: precision does not matter, plain sleep |
| `RECOMP_NO_JSDEV` |  | xinput_device.c:516 |  |
| `RECOMP_NO_MERGE` |  | nv2a_d3d11.inc:2502 |  |
| `RECOMP_NO_SDL_PADS` |  | xinput_device.c:308, xinput_device.c:324 |  |
| `RECOMP_NO_TEARING` |  | nv2a_d3d11.inc:3489 |  |
| `RECOMP_NV2A_TRACE` |  | xbox_memory_layout.c:1102, xbox_memory_layout.c:2425 | The pushbuffer survey rides on the same poll, so either * variable arms it. |
| `RECOMP_OPT_STICK_DEADZONE` |  | gfx_menu.c:304 |  |
| `RECOMP_PADLOG` |  | xinput_device.c:462 | testing: what each pad gives, as it changes |
| `RECOMP_PAD_GAMETIME` |  | xinput_device.c:1306 |  |
| `RECOMP_PAD_PRESS` |  | usb_gamepad.c:253 |  |
| `RECOMP_PAD_PRESS_AFTER` |  | usb_gamepad.c:283 | RECOMP_PAD_PRESS_AFTER=&lt;ms&gt;: start pulsing only after this long. |
| `RECOMP_PAD_SCRIPT` |  | net.c:924, xinput_device.c:1316, xinput_device.c:1551 (+1) | (tests: the next start's own presses) |
| `RECOMP_PAD_SCRIPT_RAW` |  | xinput_device.c:1530, xinput_device.c:1599, xinput_device.c:1614 | (testing: a pad at rest) |
| `RECOMP_PB_EXEC` |  | twotowers_host.h:387, twotowers_host.h:387, nv2a_pb_scan.c:177 (+3) | Execute the NV2A pushbuffer: D3D's kickoff waits for the GPU-time * semaphore the executor writes back (see nv2a_pb_exec.c 0x1D70). |
| `RECOMP_PB_EXEC_VERBOSE` |  | kernel_bridge.c:2358, nv2a_pb_exec.c:1594, nv2a_pb_exec.c:2452 (+4) | Bring-up: the first parameters each surface method carries. A wrong * pitch or clip is indistinguishable from a method never arriving unless * the values are visible. |
| `RECOMP_PB_FLOW` |  | nv2a_pb_scan.c:185, nv2a_pb_scan.c:217, nv2a_pb_scan.c:284 (+1) | end &lt; start: the ring wrapped. Walk from start until the JUMP back to * the ring's beginning, follow it, and stop at end. (Bounding the walk * by the highest PUT ever seen missed whatever D3D wrote between that * PUT and its wrap jump -- a semaphore release a… |
| `RECOMP_PB_INVENTORY` |  | nv2a_pb_scan.c:621 | (1.9.3) the method inventory (a bring-up report) only when surveying * or asked for: executing, it cost a table update per command |
| `RECOMP_PB_NO_RAW` |  | nv2a_pb_scan.c:651 |  |
| `RECOMP_PB_RANGE` |  | twotowers_host.h:394, twotowers_host.h:400, twotowers_host.h:401 (+1) | (split screen, The128ReBits) split screen on (TT_SPLIT=2..4): 6 MB frame pushbuffers unless TT_SPLIT_PBMB says |
| `RECOMP_PB_SCAN` |  | nv2a_pb_scan.c:156, nv2a_pb_scan.c:178, nv2a_pb_scan.c:621 (+2) | (1.9.3) the method inventory (a bring-up report) only when surveying * or asked for: executing, it cost a table update per command |
| `RECOMP_PB_UNHANDLED_ALL` |  | nv2a_pb_exec.c:3098 | seconds, is not worth a better algorithm. * * RECOMP_PB_UNHANDLED_ALL lists every one instead. Ten is the right * default -- the tail is a long list of state registers nobody needs to * read -- but when a title stops and the question is which method it * stop… |
| `RECOMP_PEEK` |  | nv2a_pb_exec.c:2958, xbox_memory_layout.c:1633 |  |
| `RECOMP_PEEK_CHAIN` |  | nv2a_pb_exec.c:2989 |  |
| `RECOMP_PERFRT` |  | nv2a_sw3d.inc:43 | (1.9.5) only when asked (RECOMP_PERFRT=1): reading the processor's clock * a dozen times a draw, and twice for every constant upload, was a few * percent of the render thread's time on its own |
| `RECOMP_PIXWATCH` |  | nv2a_pb_exec.c:633, nv2a_sw3d.inc:1698 |  |
| `RECOMP_POKE` |  | xbox_memory_layout.c:500 |  |
| `RECOMP_PRESENT_DUMP` |  | nv2a_d3d11.inc:3657, nv2a_gl.inc:3543 | RECOMP_PRESENT_DUMP=prefix: every 300th presented frame as a * BMP of the window's back buffer (testing the final picture). |
| `RECOMP_PRESENT_DUMP_EVERY` |  | nv2a_d3d11.inc:3660, nv2a_gl.inc:3544 |  |
| `RECOMP_PRESENT_STRETCH` |  | twotowers_host.h:309, twotowers_host.h:310, nv2a_d3d11.inc:3593 (+3) | if (tn.QuadPart - tq.QuadPart &gt;= tf.QuadPart / 60) { s_texc_frame++; tq = tn; } /* (1.9.5: 16 ms, was 8) |
| `RECOMP_PROFILE` |  | main.c:963, twotowers_host.h:482, twotowers_host.h:483 |  |
| `RECOMP_RASTER_MIN` |  | nv2a_sw3d.inc:1997, nv2a_sw3d.inc:1997 |  |
| `RECOMP_RASTER_TEST` |  | nv2a_pb_exec.c:720 | window. RECOMP_RASTER_TEST draws one known triangle into the surface * just cleared, so a visible triangle rules out the first two and leaves * only the third. On Wreckless it is the third: attribute 0 decodes * correctly (float, size 2, stride 16) and the bu… |
| `RECOMP_RASTER_THREADS` |  | nv2a_sw3d.inc:1979 |  |
| `RECOMP_RAW_VERTS` |  | nv2a_d3d11.inc:2601 |  |
| `RECOMP_RENDERER` |  | twotowers_host.h:376, twotowers_host.h:379, nv2a_d3d11.inc:1109 (+3) |  |
| `RECOMP_RENDER_SCALE` |  | twotowers_host.h:298, twotowers_host.h:299, nv2a_d3d11.inc:1204 (+2) | (a number with a fraction: 4.5 is 2160 lines, 3840 x 2160 at 16:9) |
| `RECOMP_REPLAY` |  | main.c:504, main.c:1258, main.c:1261 |  |
| `RECOMP_REPLAY_CLEARZ` |  | nv2a_pb_exec.c:3239 |  |
| `RECOMP_REPLAY_REPEAT` |  | nv2a_pb_exec.c:3245 |  |
| `RECOMP_REPLAY_SBMP` |  | nv2a_pb_exec.c:3324, nv2a_pb_exec.c:3325 |  |
| `RECOMP_REPLAY_STOP` |  | nv2a_pb_exec.c:3226 |  |
| `RECOMP_REPLAY_TRACE` |  | nv2a_pb_exec.c:3269 |  |
| `RECOMP_REPLAY_ZBMP` |  | nv2a_pb_exec.c:3281, nv2a_pb_exec.c:3290, nv2a_pb_exec.c:3318 (+1) |  |
| `RECOMP_REPLAY_ZETA` |  | nv2a_pb_exec.c:3238, nv2a_pb_exec.c:3238 |  |
| `RECOMP_SATURATION` |  | twotowers_host.h:314, gfx_menu.c:281 |  |
| `RECOMP_SEM_TRACE` |  | twotowers_manual.c:646, nv2a_pb_exec.c:2642, nv2a_pb_exec.c:2651 | case 0x1D6C: /* NV097_SET_SEMAPHORE_OFFSET |
| `RECOMP_SHADER_CACHE` |  | d3dcompile_dyn.h:61 | static int state; /* 0 not tried, 1 ready, -1 off |
| `RECOMP_SHADOW_R` |  | nv2a_d3d11.inc:1503, nv2a_gl.inc:2909 | testing: the radius (0: as the game draws them) |
| `RECOMP_SHARPEN` |  | twotowers_host.h:313, gfx_menu.c:281 |  |
| `RECOMP_SPIN_YIELD` |  | kernel_thread.c:488 |  |
| `RECOMP_SPLITVP_LOG` | new | nv2a_d3d11.inc:1582, nv2a_pb_exec.c:2612 |  |
| `RECOMP_STAGES_ALWAYS` |  | nv2a_d3d11.inc:1840, nv2a_sw3d.inc:2246 |  |
| `RECOMP_STAGE_MODES` |  | nv2a_d3d11.inc:1740 |  |
| `RECOMP_STICK_DEADZONE` |  | twotowers_host.h:179, twotowers_host.h:409, twotowers_host.h:412 (+1) |  |
| `RECOMP_SURF_LOG` |  | nv2a_d3d11.inc:512, nv2a_d3d11.inc:1758, nv2a_gl.inc:890 (+1) | if (!depth) s-&gt;rtv1 = s-&gt;rtv; /* (the plain texture's view; another when multisampled) |
| `RECOMP_SURF_LOG2` |  | nv2a_d3d11.inc:1655 | testing: where the old choice (by binding) differs |
| `RECOMP_SURF_OLDWR` |  | nv2a_d3d11.inc:1643 | Which was last WRITTEN, not last bound: a pass that binds this memory * as its zeta with depth writes off (or as a colour target it then only * clears the depth of) leaves what the memory holds alone. Choosing by * binding sampled the wrong one of the two: th… |
| `RECOMP_SURF_SYNC_RUN` |  | nv2a_d3d11.inc:552 |  |
| `RECOMP_TEST_ALTTAB` |  | fb_present.c:754, fb_present.c:754 |  |
| `RECOMP_TEX_CHECK_KICK` |  | nv2a_sw3d.inc:786 |  |
| `RECOMP_TEX_DUMP` |  | twotowers_host.h:473, twotowers_host.h:479, twotowers_host.h:537 (+2) |  |
| `RECOMP_TEX_DUMP_ALL` |  | nv2a_sw3d.inc:888 |  |
| `RECOMP_TEX_DUMP_EVERY` |  | nv2a_pb_exec.c:388 |  |
| `RECOMP_TEX_NO_MEMO` |  | nv2a_d3d11.inc:682 |  |
| `RECOMP_TEX_REDEC_KEEP` |  | nv2a_sw3d.inc:1127 | (1.9.8) decoded again soon after the last time (a movie's frames, a picture the game keeps rewriting) counts; again * after a while (a menu's or a level's file loaded again into the same memory) starts the count over. Counted * forever, the menus' fonts and p… |
| `RECOMP_TEX_SLOWDEC` |  | nv2a_sw3d.inc:1151 |  |
| `RECOMP_TEX_STATE` |  | nv2a_pb_exec.c:3081 |  |
| `RECOMP_TEX_STATS` |  | nv2a_d3d11.inc:685 |  |
| `RECOMP_TEX_VERIFY` |  | nv2a_sw3d.inc:1151 |  |
| `RECOMP_TIMER_SLEEP` |  | kernel_bridge.c:2704 |  |
| `RECOMP_TRACE_ARGS` |  | recomp_trace.c:163, recomp_trace.c:165 | The stack arguments too, when asked. Registers alone do not say which * argument arrived null, and for a function with a long argument list, * counting pushes back from the call site is guesswork. |
| `RECOMP_TRACE_BUDGET` |  | recomp_trace.c:33 |  |
| `RECOMP_TRACE_DEREF` |  | recomp_trace.c:181 | Follow the pointer arguments one level. A matrix that arrives as * NaN was copied from somewhere, and the object it came from is what * needs looking at -- the value alone says only that it is wrong. |
| `RECOMP_TRACE_PROFILE` |  | recomp_trace.c:103, recomp_trace.c:114 |  |
| `RECOMP_TRAP_NULL` |  | xbox_memory_layout.c:1955 | Note this is separate from moving the TIB off page zero, which is not * optional: with the TIB gone, address 0 reads as plain zero, so a null * check written as a load through the pointer now gets the answer it * expects whether or not the page is trapped. *… |
| `RECOMP_TSC_OFFSET` |  | kernel_hal.c:1203 | { /* testing: RECOMP_TSC_OFFSET=s -- the guest's clock starts s seconds on (a long session's clock at once) |
| `RECOMP_TSC_SCALE` |  | kernel_hal.c:1195 | static double sc = -1, after; /* (RECOMP_TSC_SCALE_AFTER=s: real time first, scaled from then on) |
| `RECOMP_TSC_SCALE_AFTER` |  | kernel_hal.c:1195 | static double sc = -1, after; /* (RECOMP_TSC_SCALE_AFTER=s: real time first, scaled from then on) |
| `RECOMP_ULTRA_ADDCLEAR` |  | nv2a_ultra.inc:273 | { /* (paired again: one looked at before may be one of these). (2.0.1) Only those: the ones not paired before (none) and * the new hashes are looked at again; the pictures paired already keep their pair. A language pairs its fonts again * with each file of th… |
| `RECOMP_ULTRA_BUILDER` |  | twotowers_host.h:271, twotowers_host.h:278, nv2a_ultra.inc:218 | (1.9: the GLOS69 pack made ready when Ultra textures are turned on in the game) |
| `RECOMP_ULTRA_LOG` |  | nv2a_ultra.inc:307 |  |
| `RECOMP_ULTRA_MB` |  | nv2a_ultra.inc:538 |  |
| `RECOMP_ULTRA_NORETRY` |  | nv2a_sw3d.inc:1188 | (looked for once it has stood still: texc_ultra_retry) |
| `RECOMP_ULTRA_ROOT` |  | twotowers_host.h:270, twotowers_host.h:270, nv2a_ultra.inc:87 | (Ultra textures: the pack beside the game) |
| `RECOMP_ULTRA_SKIP` |  | twotowers_host.h:280, twotowers_host.h:284, nv2a_ultra.inc:416 | (Ultra textures leave the health pickup as it is: the orange pickups mod recolours it) |
| `RECOMP_ULTRA_SKY` |  | nv2a_ultra.inc:552 |  |
| `RECOMP_ULTRA_STATELOG` |  | nv2a_d3d11.inc:715 | testing: the draw state of each pack picture's first uses |
| `RECOMP_UNIMPL_TRAP` |  | recomp_manual.c:227 |  |
| `RECOMP_UPTIME_MS` |  | win32_compat.c:1430 | { /* testing: RECOMP_UPTIME_MS=n -- the PC as if up n ms more (a Windows PC up 24.9 days has GetTickCount past 2^31) |
| `RECOMP_USB` |  | twotowers_host.h:426, twotowers_host.h:427, ohci.c:1372 | Controllers: the emulated USB host controller and pad (the game's own * XAPI driver enumerates it; host XInput pads and the keyboard feed it). |
| `RECOMP_USB_DUMP` |  | ohci.c:625, ohci.c:863 | A tick covers twenty frames, and stepping the counter by twenty means * only slots that are multiples of four are ever selected -- gcd(20,32) * is 4, so twenty-four of the thirty-two are never looked at. An * interrupt endpoint that lands in one of those is p… |
| `RECOMP_USB_HC` |  | ohci.c:1378 |  |
| `RECOMP_USB_MISS_FIRST` |  | ohci.c:1136 |  |
| `RECOMP_USB_NDP` |  | ohci.c:1379 |  |
| `RECOMP_USB_OUTLOG` |  | ohci.c:638 | testing: what the host sends the pad |
| `RECOMP_USB_PORT` |  | ohci.c:1130, ohci.c:1149 | Which port the device appears on decides which controller slot * XAPI assigns it, and a title that reads "player 1" looks at slot * 0. RECOMP_USB_PORT picks it (0..1 on this controller) so the * mapping can be found by measurement rather than assumed. |
| `RECOMP_USB_TRACE` |  | ohci.c:1376 |  |
| `RECOMP_VBLANK` |  | twotowers_host.h:384, twotowers_host.h:384, kernel_bridge.c:2200 | D3D waits on the NV2A vertical-blank interrupt; xboxrecomp only * delivers it when RECOMP_VBLANK is set. |
| `RECOMP_VPCDUMP` |  | nv2a_gl.inc:2960, nv2a_gl.inc:2960 | { /* (research, RECOMP_VPCDUMP=frame) a frame's draws: the first vertex's inputs and constants c[0..15] |
| `RECOMP_VPCSHORT` |  | nv2a_gl.inc:2961 |  |
| `RECOMP_VPSRC` |  | nv2a_gl.inc:2437 |  |
| `RECOMP_VP_DUMP` |  | nv2a_sw3d.inc:2114, nv2a_sw3d.inc:2123 |  |
| `RECOMP_VP_SLOW` |  | nv2a_sw3d.inc:2245 |  |
| `RECOMP_VSYNC` |  | twotowers_host.h:307, twotowers_host.h:308, nv2a_d3d11.inc:3691 (+2) | _putenv_s("RECOMP_AA", v); /* fxaa, msaa2, msaa4, msaa8, msaa4+fxaa, msaa8+fxaa |
| `RECOMP_VTX_DIAG` | new | nv2a_pb_exec.c:2856 |  |
| `RECOMP_VTX_THREADS` |  | nv2a_d3d11.inc:1944, nv2a_gl.inc:2149 |  |
| `RECOMP_VULKAN_SYNC` |  | nv2a_d3d11.inc:3702, d3d11_dyn.h:46 | (1.9.3) With vsync off, frames go out unlocked on Vulkan * too, through DXVK's mailbox mode (no tearing, never waits * for the display); immediate mode had left the window black * on some laptops, which is why it used to wait for the * refresh. A dxvk.conf or… |
| `RECOMP_WALK_PART` |  | xinput_device.c:1488 |  |
| `RECOMP_WATCH` |  | xbox_memory_layout.c:1568 |  |
| `RECOMP_WATCHDOG_SECS` |  | xbox_memory_layout.c:1756 |  |
| `RECOMP_WATCH_RAW` |  | xbox_memory_layout.c:1469 | RECOMP_WATCH_RAW also prints the frame unfiltered. The filtered chain * answers "who wrote this"; the raw frame answers "to what object", which * is the next question every time -- saved registers and pointer * arguments live there and look nothing like code. |
| `RECOMP_WFMO_POLL` |  | win32_compat.c:606 |  |
| `RECOMP_WIDE_SCENES` |  | twotowers_host.h:322, gfx_menu.c:285 |  |
| `RECOMP_WINDOW_SIZE` |  | twotowers_host.h:268, twotowers_host.h:269, fb_present.c:711 (+2) | Window size: RECOMP_WINDOW_SIZE=WxH, else a picture of the chosen * shape (RECOMP_ASPECT, 4:3 by default) about 960 high, kept inside * the work area. |
| `RECOMP_WINDOW_TITLE` |  | twotowers_host.h:261, fb_present.c:729, fb_present.c:729 (+4) |  |
| `RECOMP_WORKERS` |  | kernel_bridge.c:618, kernel_bridge.c:7912 | Not a mode to ship a title in -- a worker that blocks * waiting for requests never returns, and the caller never * gets control back. It is a bisecting tool: when something * only goes wrong with two guest threads running, this says so * in one run, and the a… |

