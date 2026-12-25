# Environment switches (generated)

All the `TT_*` / `RECOMP_*` names the code reads with `getenv` (3047 of them). Set them in a `.bat` before starting the game (`set "TT_VS_SURVIVAL=1"`), or in the shell. They are read once (`tt_env.h`), so set them before the game starts.
*Where*: the first places it is read. *Comment*: the comment on that line or just above it — open the file for the whole story.
*New*: not read anywhere in the port's 2.0.5. Some switches are built at run time (`snprintf(k, ..., "TT_VS_OLD%s", tag)`), see TAGS.md for those.

## Off switches: `=1` brings back the behaviour from before that tag — `TT_VS_OLD*` (773)

| Switch | New | Where | Comment |
|---|---|---|---|
| `TT_VS_OLD1` |  | versus_arena.inc:27 | static void vs_arena_grid(void); static void vs_toggles_log(void); /* (block 6, versus_arena_grid.inc) |
| `TT_VS_OLD10` |  | menus.c:1861, options.c:717, options.c:1624 (+5) | static int s_vs_bots_shown; /* (the level the note shows; 0 none) |
| `TT_VS_OLD10BIG` |  | twotowers_manual.c:8796 | static void vs_say_big(const char *t, uint32_t ms) /* (B10a) a round's notice: big letters (vs10_banner); TT_VS_OLD10BIG: as vs_say |
| `TT_VS_OLD10COL` |  | twotowers_manual.c:21604, versus_ui10.inc:12 | (B10a: P4 light blue, P2's side) |
| `TT_VS_OLD10END` |  | twotowers_manual.c:8664 | (The128ReBits v2, B10b) the end of a match's buttons (versus_end10.inc; the pads and the mouse in menus.c): tt_vs_end_choice * 1 Rematch, 2 Swap sides, 3 Change heroes -- live 1.5 s after the match is won (a blow pressed at the end chooses nothing); * the res… |
| `TT_VS_OLD10FEED` |  | versus_ui10.inc:61, versus_ui10.inc:68 |  |
| `TT_VS_OLD10GRID` |  | options.c:1624 | ---- (The128ReBits v2, B10b) the character select's additions: a Random cell after the heroes (one drawn for the player * choosing); Y (the I key, or a click on its hint at the bottom left) fills the places not chosen with the CPU (the level of * the CPU alre… |
| `TT_VS_OLD10NAMES` |  | versus_ui10.inc:34, versus_ui10.inc:50 |  |
| `TT_VS_OLD10PAUSE` |  | menus.c:1861, options.c:717 | static int s_vs_bots_shown; /* (the level the note shows; 0 none) |
| `TT_VS_OLD10TEXT` |  | options.c:1625 |  |
| `TT_VS_OLD13` |  | options.c:733, twotowers_manual.c:13315, twotowers_manual.c:13315 | (B20: out of the row; TT_VS_4V4=1 brings it back) |
| `TT_VS_OLD14` |  | options.c:942 | (B14) rollback: no Uruk-hai |
| `TT_VS_OLD15` |  | options.c:943 | (B15) rollback: no Uruk archer |
| `TT_VS_OLD17` |  | options.c:944 | (B17) rollback: no Rohirrim |
| `TT_VS_OLD18` |  | options.c:945, options.c:1131 | (B18) rollback: no yard troll |
| `TT_VS_OLD19` |  | menus.c:59, options.c:402, options.c:645 | (2.0.4) Survival and Conquest taken out of the release (too much to keep working on every map): since then finished and back in: TT_VS_NEWMODES=0 takes them out |
| `TT_VS_OLD2` |  | versus_camera.inc:3 | The128ReBits mod v2: bounded arena camera. OLD2 retains the pre-block camera. |
| `TT_VS_OLD20` |  | menus.c:59, options.c:402, options.c:496 (+9) | (2.0.4) Survival and Conquest taken out of the release (too much to keep working on every map): since then finished and back in: TT_VS_NEWMODES=0 takes them out |
| `TT_VS_OLD21` |  | menus.c:59, options.c:402, options.c:494 (+2) | (2.0.4) Survival and Conquest taken out of the release (too much to keep working on every map): since then finished and back in: TT_VS_NEWMODES=0 takes them out |
| `TT_VS_OLD22` |  | menus.c:59, options.c:402, versus_survival.inc:120 | (2.0.4) Survival and Conquest taken out of the release (too much to keep working on every map): since then finished and back in: TT_VS_NEWMODES=0 takes them out |
| `TT_VS_OLD23` |  | versus_survival.inc:124 | (B23) a playtest: the orcs on your track (the hunt), one thing a wave at most, said plainly, one event a wave at most; * alone, no P2 on the HUD; the camera nearer and lower, as the game's own. TT_VS_OLD23=1: as in B22 |
| `TT_VS_OLD24` |  | twotowers_manual.c:21450, versus_ai5.inc:48, versus_survival.inc:125 | (B23) a playtest: the orcs on your track (the hunt), one thing a wave at most, said plainly, one event a wave at most; * alone, no P2 on the HUD; the camera nearer and lower, as the game's own. TT_VS_OLD23=1: as in B22 |
| `TT_VS_OLD25` |  | versus_survival.inc:127 | (B25) leave all earlier opt-outs intact, including their historical behaviour. |
| `TT_VS_OLD26` |  | versus_survival.inc:4832, versus_survival.inc:6556 |  |
| `TT_VS_OLD28` |  | menus.c:61, options.c:406 | (B28) Conquest, its own mode under Survival. TT_VS_OLD28=1: not there |
| `TT_VS_OLD28WALL` |  | versus_survival.inc:10604 | (B28) the closed zones' edge, seen and soft: the wall slides the hero along it (the step kept along the edge, only the * part into the closed zone taken off; INVESTIGACION_BARRERAS_B28.md D) instead of putting him back where he last stood, * and the game's ow… |
| `TT_VS_OLD3` |  | heroes.c:808, versus_combat_probe.inc:5 | static void vs_hit_assist_end(VsCombatProbe *p); static int vs_hit_flag_begin(uint32_t box, uint32_t a); static void vs_hit_flag_end(uint32_t a, int on); /* (hits block 1, versus_hit_assist.inc) |
| `TT_VS_OLD4` |  | versus_arrow.inc:8 |  |
| `TT_VS_OLD47` |  | twotowers_manual.c:12447, twotowers_manual.c:12459 | (2.0.1) dead (47) and held there: as from lying -- the block mask cleared, its time 0, INP_RESSURECT. A test: |
| `TT_VS_OLD5` |  | versus_ai5.inc:46 |  |
| `TT_VS_OLD6` |  | versus_arena.inc:67, versus_arena.inc:67 | (block 6) |
| `TT_VS_OLD7` |  | options.c:652 | (The128ReBits v2, block 7) the map selector: Random, an arena of the mode drawn at the start ([Versus] arena_random=1), * and the arenas' pictures (vg_draw_gallery). TT_VS_OLD7=1: the arena row as before (the name only, no Random) |
| `TT_VS_OLD8` |  | options.c:741 |  |
| `TT_VS_OLD9` |  | versus_ai9.inc:29 |  |
| `TT_VS_OLDA10AS` | new | versus_conquest.inc:3903, versus_conquest.inc:3908 | && !cq19_hero() && (!cq_spawn_menu_on() \|\| !cq_asc_on() \|\| !getenv("TT_VS_OLDC34A")) /* (C34A) also with the spawn menu |
| `TT_VS_OLDA10CM` | new | versus_conquest.inc:5842 |  |
| `TT_VS_OLDA10DP` | new | twotowers_manual.c:20674 | (A10DP) 512 entries (256 bodies) by default: the Survival horde goes up to 120 (tt_sv_horde, 8..120) plus the * heroes, the boss and the CQ armies, and two entries a body -- 128 bodies was right at the edge (43 KB more of the * memory above the console's 64 M… |
| `TT_VS_OLDA10G5` | new | twotowers_manual.c:6450 | (A10G5) against player 1 of Isengard, not from a shield orc: the shield orc's set-up and brain hold back at 4.5-5 u from * him and never strike (bots g7s_cqi10: 6 copies of orcShieldObj40 aimed at him -- [CQ14N] melee at 4.55-4.69 u -- and he * took 0 blows i… |
| `TT_VS_OLDA10GR` | new | twotowers_manual.c:20704 | { /* (A10GR) the 36-row group table: sub_00052090_gen matches (k1 = ebp+0x10, k2 = ebp+0x14) against the rows in use * (loc_000520FC..0005211C) and, with no match, opens row 0x18F018 at loc_00052123 with no cap -- row 36 writes the * first list's slot into th… |
| `TT_VS_OLDA10NAN` | new | twotowers_manual.c:9661 |  |
| `TT_VS_OLDA10NS` | new | versus_survival.inc:6121 |  |
| `TT_VS_OLDA10WD` | new | versus_survival.inc:11438 | int i, near = 0, far_i = -1; float far_d = 32.0f; uint32_t far_h = 0; /* (past FIN3's farthest ring, 30 u: one set down is not fetched again) |
| `TT_VS_OLDA9AR` | new | versus_conquest.inc:1762, versus_conquest.inc:1782, versus_conquest_b48_nav.inc:184 |  |
| `TT_VS_OLDA9CB` | new | versus_g8.inc:50 |  |
| `TT_VS_OLDA9DR` | new | twotowers_manual.c:20621 | guards sub_00052090_gen puts in front of its own three lists (R5:20154-20158,20200-20203,20239-20242) and no * check at all against the 36-group table (0x18F018; confirmed by reading the header addresses themselves: * 0x18F01C,0x18F0AC,0x18F13C,0x18F1CC,0x18F… |
| `TT_VS_OLDA9ID` | new | versus_conquest.inc:9932 | static uint32_t cq13h_rec[2], cq13h_gen[2], cq13h_key[2]; /* (A9ID) the title is bound to this reign's actor instance: the placement-record snapshot read when he rises (cq13h_rec), a per-side rise counter as its generation (cq13h_gen) and the model key kept f… |
| `TT_VS_OLDA9OP` | new | versus_conquest.inc:3173 | (A9OP) state for the Amon Hen opening; a9op_open (defined below a9sp_place_ok) does the work. * TT_VS_OLDA9OP=1: skip it entirely, same as not having this task at all. |
| `TT_VS_OLDA9RT` | new | twotowers_manual.c:16734 |  |
| `TT_VS_OLDA9SP` | new | versus_conquest.inc:5093 | (U==1, not -1 "unknown/transient"; ray; zone; vs_spot_ok via sv26_ground26, which already requires * U==1) plus the Breached Wall's side band (cq_hole_band) when it applies. p is adjusted in place to * the ray's actual height (as sv_put's own +0.5 vertical of… |
| `TT_VS_OLDA9SV` | new | versus_survival.inc:5699 |  |
| `TT_VS_OLDAIM` |  | twotowers_manual.c:7363, versus_aim.inc:6 | (1.9.7) not while he draws his bow (LT): then the game's own aim pick (0x5A150, the stick and his heading) locks him * onto the other or onto nothing, as on an enemy -- a shot counts only with that lock (tt_vs_shot_launched): before, * the lock was kept on th… |
| `TT_VS_OLDAIM4` |  | twotowers_manual.c:8905, twotowers_manual.c:8935 | (2.0.1) and he faces him: within TT_VS_SHOTCONE (35) degrees -- a lock kept from before hit from any way he faced |
| `TT_VS_OLDAIMYAW` | new | versus_aim.inc:13 | (AIMYAW, 2026-12-22) our turns did not last: the game keeps a fighter's heading as a yaw (+0xE8, the wanted one +0x158: heading * less 90 degrees) and builds the matrix from it, so a facing written in the matrix alone was undone. jefes40, Amon Hen, 95 s: 44 o… |
| `TT_VS_OLDAMMO` |  | versus_ai5.inc:228 | (2.0.4) arrows (axes, stones) left: its count (+0x304), as player 2's bot reads it. TT_VS_OLDAMMO: not looked at |
| `TT_VS_OLDAMONCAM` |  | twotowers_manual.c:11457 | if (svh5_fallen(0)) { vs_camera_solo(0); return; } /* (SVHUD5) |
| `TT_VS_OLDBACK` |  | twotowers_manual.c:10036, twotowers_manual.c:10048, twotowers_manual.c:20534 | (2.0.1: by number -- his teammate, 1 and 3, 2 and 4) |
| `TT_VS_OLDBAL` |  | twotowers_manual.c:9749 |  |
| `TT_VS_OLDBANLOW` | new | twotowers_manual.c:13743, versus_svtail.inc:449, versus_svtail.inc:529 | (BANLOW, 2026-12-20) a playtest: the notices over the hero's head ("ISENGARD AL ATAQUE" mid-screen), wanted further off: low, under the fight (the gauges keep x &lt; 170 and &gt; 470 there); the top band is the objective's and the boss bar's. TT_VS_OLDBANLOW=1: as… |
| `TT_VS_OLDBOSSBAR` | new | versus_cqboss.inc:396, versus_svtail.inc:30 |  |
| `TT_VS_OLDBOT` |  | twotowers_manual.c:5503 |  |
| `TT_VS_OLDBOTREACH` | new | twotowers_manual.c:4840 |  |
| `TT_VS_OLDBOWCAP` |  | twotowers_manual.c:5287 | (2.0.4) no arrows left, or |
| `TT_VS_OLDC2G` |  | twotowers_manual.c:5279, twotowers_manual.c:5292 | else if (now &gt;= c-&gt;fire_until) { /* (C2g) he kept up: an archer 5 or more off shoots from there, not the sword |
| `TT_VS_OLDC2H` |  | twotowers_manual.c:20990 | (C2h) the CPU's count: every player in the match -- vs_nslots() is 2 up to four (2.0.1's Versus runs 3-4) |
| `TT_VS_OLDC2I` |  | versus_ai5.inc:235, versus_ai5.inc:239 | (C2i: two players too -- the lock on his twin) |
| `TT_VS_OLDC2J` |  | twotowers_manual.c:21061 |  |
| `TT_VS_OLDC2K` |  | twotowers_manual.c:5822 | (C2k) Versus players 5-8 (slots 3-6): the game reads 4 ports, so slots 3 and up share port 4's (port 3) record -- each * his own copy, put in place with his slot (coop_slot_set) and once more for each in the poll (c2k_poll_extra, as B12's * vs8_poll_extra). T… |
| `TT_VS_OLDC2K4` |  | twotowers_manual.c:19877 |  |
| `TT_VS_OLDC33A` |  | versus_conquest.inc:7882 | (C33A) |
| `TT_VS_OLDC33C` |  | versus_conquest.inc:5288 |  |
| `TT_VS_OLDC33E` |  | versus_conquest.inc:3007, versus_conquest.inc:3613 | (C33E) the campaign's start |
| `TT_VS_OLDC34A` |  | versus_conquest.inc:3902 | (C34A) also with the spawn menu |
| `TT_VS_OLDC34F` |  | versus_survival.inc:4516, versus_survival.inc:4530 | (C34F) too far to swing: walk in. (SVSWING) past 3.4 u, was 5: the blow reaches ~3.6 |
| `TT_VS_OLDC34R` |  | versus_conquest.inc:2179 |  |
| `TT_VS_OLDC35D` |  | versus_conquest.inc:1721, versus_conquest.inc:1815, versus_conquest.inc:9924 (+2) | (C35D) was x0.35; (CQTHREAT) 55/75/95 % by the menu difficulty, was 60 |
| `TT_VS_OLDC36L` |  | lang.c:439 |  |
| `TT_VS_OLDC3B` |  | twotowers_manual.c:21684 |  |
| `TT_VS_OLDC5R` |  | versus_arena.inc:253 | { /* (C5r) outside the arena and no nearer for 4 s: held behind something, the pull below undone each frame -- back to a * curated point (FFA8 on Amon Hen: a CPU a minute or more at one spot past the edge). TT_VS_OLDC5R=1: never |
| `TT_VS_OLDC6E` |  | versus_survival.inc:6609 | static int c6e_any; /* (C6E) the shop opened with BACK, away from its spots |
| `TT_VS_OLDC6S` |  | options.c:1168, versus_conquest.inc:1393 | (C6S) the sides by map: the good one and the evil one each level is about. TT_VS_OLDC6S=1: no factions |
| `TT_VS_OLDC6V` |  | versus_voices_c6.inc:65 |  |
| `TT_VS_OLDCLIPFIX` | new | heroes.c:939, heroes.c:947 | { /* (CLIPFIX) clips measured in Blender (atlas todos_los_clips.csv) with defects, swapped for clean ones of the same * body: the scout's 108 sinks a foot 47 cm and his 43 crosses bones 17 % (fierce "43,108" -&gt; "113,91"), his parry 69 * crosses bones and snap… |
| `TT_VS_OLDCOLS` |  | options.c:1406, twotowers_manual.c:21598 | (the match's own red and orange, to the shade) |
| `TT_VS_OLDCOMBOSYNC` | new | twotowers_manual.c:4755 |  |
| `TT_VS_OLDCQ10A` |  | versus_conquest.inc:9044 | (CQ10A) spotting: D-pad right marks the foes ahead for 10 s -- they take more, and slain they pay |
| `TT_VS_OLDCQ10B` |  | versus_conquest.inc:8917 | (CQ10B) "follow me": D-pad left, the allied soldiers near player 1 escort him for 25 s |
| `TT_VS_OLDCQ10D` |  | versus_conquest.inc:8471 |  |
| `TT_VS_OLDCQ10E` |  | versus_conquest.inc:8780 | (CQ10E) the messenger: an allied soldier runs for a point not his -- see him there |
| `TT_VS_OLDCQ10F` |  | versus_conquest.inc:8658 |  |
| `TT_VS_OLDCQ10G` |  | versus_conquest.inc:8463 | static int cqdir_wait(uint32_t now, int self) /* 1: hold this start back; self 1 pennant, 2 messenger, 0 other, -1 objective (no spacing) |
| `TT_VS_OLDCQ10H` |  | versus_conquest.inc:8705, versus_conquest.inc:10992, versus_conquest.inc:10993 | (CQ10H) ours spare our own |
| `TT_VS_OLDCQ10I` |  | versus_conquest.inc:11777 | (CQ10I) to the fight: 12 s with no foe within 25 u -- a mark on the nearest fight |
| `TT_VS_OLDCQ10J` |  | versus_conquest.inc:11795 |  |
| `TT_VS_OLDCQ10L` |  | versus_conquest.inc:10202 |  |
| `TT_VS_OLDCQ10M` |  | versus_conquest.inc:10994 | (CQ10M) |
| `TT_VS_OLDCQ10N` |  | versus_conquest.inc:10298, versus_conquest.inc:10995 | (CQ10N) |
| `TT_VS_OLDCQ10O` |  | versus_conquest.inc:10393 |  |
| `TT_VS_OLDCQ10P` |  | versus_conquest.inc:10494, versus_conquest.inc:10996 | (CQ10P) |
| `TT_VS_OLDCQ10P1` | new | versus_cqempty.inc:44 | (CQ10P1) the Breached Wall's |
| `TT_VS_OLDCQ10P2` | new | versus_conquest.inc:6840 |  |
| `TT_VS_OLDCQ10P3` | new | versus_conquest.inc:6887 |  |
| `TT_VS_OLDCQ10Q` |  | versus_conquest.inc:9784 |  |
| `TT_VS_OLDCQ10R` |  | versus_conquest.inc:10630, versus_conquest.inc:10997 | (CQ10R) |
| `TT_VS_OLDCQ10S` |  | versus_conquest.inc:10687, versus_conquest.inc:10998 | (CQ10S) |
| `TT_VS_OLDCQ10T` |  | versus_conquest.inc:10733 |  |
| `TT_VS_OLDCQ10U` |  | versus_conquest.inc:10757 |  |
| `TT_VS_OLDCQ10V` |  | versus_conquest.inc:8257, versus_conquest.inc:10999 | (CQ10V) the kill milestones |
| `TT_VS_OLDCQ10V10` | new | twotowers_manual.c:6088, twotowers_manual.c:6108, versus_cq10v10.inc:14 (+1) | (CQ12P) |
| `TT_VS_OLDCQ10W` |  | versus_conquest.inc:8261, versus_conquest.inc:10725, versus_conquest.inc:10749 (+1) | (gold; CQ10W forced) |
| `TT_VS_OLDCQ10X` |  | versus_conquest.inc:6931, versus_conquest.inc:7143 | (CQ10X forced) |
| `TT_VS_OLDCQ10Y` |  | versus_conquest.inc:11607 | (CQ10Y) the grade |
| `TT_VS_OLDCQ10Z` |  | versus_conquest.inc:10785 |  |
| `TT_VS_OLDCQ11A` |  | versus_conquest.inc:10806, versus_conquest.inc:10815 |  |
| `TT_VS_OLDCQ11B` |  | versus_conquest.inc:10821, versus_conquest.inc:10849 |  |
| `TT_VS_OLDCQ11C` |  | versus_conquest.inc:10864 |  |
| `TT_VS_OLDCQ11D` |  | versus_conquest.inc:11086, versus_conquest.inc:11105, versus_conquest.inc:11118 |  |
| `TT_VS_OLDCQ11E` |  | versus_conquest.inc:11124 |  |
| `TT_VS_OLDCQ11F` |  | versus_conquest.inc:11140 | (CQ11F) the bow (as SV's F11C): a kill 7 u off within 3 s of an arrow loosed is the bow's; 3, 6, 9... in a row pay arrows and a ticket (a merit at 6, 12...); a bow kill 20 u off is a long shot (45 s apart) |
| `TT_VS_OLDCQ11G` |  | versus_conquest.inc:11188 |  |
| `TT_VS_OLDCQ11H` |  | versus_conquest.inc:11210 | (CQ11H) the sweep (as SV's F11E): 3 or more enemy soldiers player 1's own blows land on, 6 u or nearer, within 0.4 s of the first; 4 or more pay a ticket (30 s apart) |
| `TT_VS_OLDCQ11I` |  | versus_conquest.inc:11243 |  |
| `TT_VS_OLDCQ11J` |  | versus_conquest.inc:11262 |  |
| `TT_VS_OLDCQ11K` |  | versus_conquest.inc:1841, versus_conquest.inc:11288 |  |
| `TT_VS_OLDCQ11L` |  | versus_conquest.inc:11311 |  |
| `TT_VS_OLDCQ11M` |  | versus_conquest.inc:11340 |  |
| `TT_VS_OLDCQ11N` |  | versus_conquest.inc:11365 |  |
| `TT_VS_OLDCQ11O` |  | versus_conquest.inc:11387 |  |
| `TT_VS_OLDCQ11P` |  | versus_conquest.inc:11416 |  |
| `TT_VS_OLDCQ11Q` |  | versus_conquest.inc:11447 |  |
| `TT_VS_OLDCQ11R` |  | versus_conquest.inc:11472 |  |
| `TT_VS_OLDCQ11S` |  | versus_conquest.inc:11504 |  |
| `TT_VS_OLDCQ11T` |  | versus_conquest.inc:11526 |  |
| `TT_VS_OLDCQ11U` |  | versus_conquest.inc:11552 |  |
| `TT_VS_OLDCQ12A` |  | versus_conquest.inc:7100 | (FIN11S, CQ12A: same level only) |
| `TT_VS_OLDCQ12E01` |  | versus_conquest.inc:3414 | { /* (CQ12E01) a Rohan P1 off the walk (the Breached Wall's stair): moved as an Isengard one |
| `TT_VS_OLDCQ12E02` |  | twotowers_manual.c:11374 | (CQ12E02) Conquest: an eye under the ground or behind the slope; (SVCAMBLK, jf3w) Survival too: the level eye behind the Amon Hen ruins walls |
| `TT_VS_OLDCQ12E03` |  | versus_conquest.inc:6287, versus_conquest.inc:6288 | (C7H3) the enemy: two of three attack |
| `TT_VS_OLDCQ12E04` |  | twotowers_manual.c:13361 | (CQ12E04) Conquest: the chest |
| `TT_VS_OLDCQ12E11` |  | menus.c:1871 | (CQ12E11) the game's language, lines that fit |
| `TT_VS_OLDCQ12E9` |  | versus_conquest.inc:3457 | (CQ12E9) |
| `TT_VS_OLDCQ12L` |  | versus_conquest.inc:7311 |  |
| `TT_VS_OLDCQ12P` |  | twotowers_manual.c:6088, twotowers_manual.c:6101, twotowers_manual.c:6107 (+1) | (CQ12P) |
| `TT_VS_OLDCQ13H` |  | versus_conquest.inc:9920 |  |
| `TT_VS_OLDCQ13N` |  | versus_conquest.inc:1540 | (CQ13N) fewer Conquest notices: the ones that tell nothing new or change nothing go quiet; the effects stay. TT_VS_OLDCQ13N=1 all as before |
| `TT_VS_OLDCQ13T` |  | versus_conquest.inc:3512, versus_conquest.inc:3540 | CQ14A: the native dead/inactive bits can flicker with HP left. Preserve a living AI actor's ledger entry until its health actually reaches zero. |
| `TT_VS_OLDCQ14A` |  | versus_conquest.inc:3512 | CQ14A: the native dead/inactive bits can flicker with HP left. Preserve a living AI actor's ledger entry until its health actually reaches zero. |
| `TT_VS_OLDCQ14AA` |  | versus_conquest.inc:6921 |  |
| `TT_VS_OLDCQ14AB` |  | versus_conquest.inc:3129 |  |
| `TT_VS_OLDCQ14AC` |  | twotowers_manual.c:5069 | static uint32_t sb_t[2]; static int sb_on[2]; static uint32_t svbw_wall_e[2], svbw_wall_t[2], svbw_ban_e[2], svbw_ban_t[2]; int k2 = me & 1; extern int tt_vs_sv_solo(void); int solo = tt_vs_sv_solo(); /* (B20) alone: no partner |
| `TT_VS_OLDCQ14AD` |  | versus_ai5.inc:99 |  |
| `TT_VS_OLDCQ14AE` |  | versus_conquest.inc:6254 |  |
| `TT_VS_OLDCQ14AF` |  | versus_conquest.inc:6748 |  |
| `TT_VS_OLDCQ14AG` |  | versus_conquest.inc:6726 |  |
| `TT_VS_OLDCQ14B` |  | twotowers_manual.c:18522 |  |
| `TT_VS_OLDCQ14C` |  | versus_conquest.inc:11321 |  |
| `TT_VS_OLDCQ14D` |  | versus_conquest.inc:3829 |  |
| `TT_VS_OLDCQ14E` |  | versus_conquest.inc:2360 |  |
| `TT_VS_OLDCQ14F` |  | versus_conquest.inc:2346 |  |
| `TT_VS_OLDCQ14G` |  | versus_conquest.inc:10035 |  |
| `TT_VS_OLDCQ14H` |  | versus_conquest.inc:9689 |  |
| `TT_VS_OLDCQ14I` |  | versus_conquest.inc:3377 |  |
| `TT_VS_OLDCQ14J` |  | versus_conquest.inc:9809 |  |
| `TT_VS_OLDCQ14K` |  | versus_conquest.inc:4669 |  |
| `TT_VS_OLDCQ14L` |  | versus_conquest.inc:11696 |  |
| `TT_VS_OLDCQ14M` |  | versus_conquest.inc:3835 | Lower-priority notices wait out the ordinary HUD queue. Captures enter it right away, as they did before CQ14D. |
| `TT_VS_OLDCQ14N` |  | versus_conquest.inc:6083 |  |
| `TT_VS_OLDCQ14O` |  | versus_conquest.inc:5753, versus_conquest.inc:5754 | (IA1) every Conquest, not only the simple one |
| `TT_VS_OLDCQ14P` |  | twotowers_manual.c:4937 |  |
| `TT_VS_OLDCQ14Q` |  | versus_survival.inc:4579 | A target already within swing range and actively fighting is expected to stop advancing. Do not restart its engagement. |
| `TT_VS_OLDCQ14R` |  | twotowers_manual.c:5138 | (v2, AI) contact counts only where a blow reaches: 3-4 players, the judge's reach (vs4_reach) and his body; two, its own * reach and a little (the big ones' bodies more). A playtest log had it at 6-7 units: a tree, or two CPUs holding off * each other, and bo… |
| `TT_VS_OLDCQ14S` |  | twotowers_manual.c:3758 |  |
| `TT_VS_OLDCQ14T` |  | versus_conquest_b48_nav.inc:625 |  |
| `TT_VS_OLDCQ14U` |  | twotowers_manual.c:19880 | if (old_ \|\| !at_ \|\| t_ != at_) { v_ = tt_vs_n(); at_ = t_ ? t_ : 1; } /* (C2k4) once a tick: coop_nx() calls this thousands of times a frame |
| `TT_VS_OLDCQ14V` |  | twotowers_manual.c:4346 |  |
| `TT_VS_OLDCQ14W` |  | versus_survival.inc:4391 | if (sv_old23() \|\| getenv("TT_VS_SVNOHUNT") \|\| now - t &lt; (getenv("TT_VS_OLDSVFAST") ? 500u : 250u)) return; /* (SVFAST) 4 Hz, was 2 |
| `TT_VS_OLDCQ14X` |  | twotowers_manual.c:7852, twotowers_manual.c:8061 |  |
| `TT_VS_OLDCQ14Y` |  | twotowers_manual.c:4937 |  |
| `TT_VS_OLDCQ14Z` |  | twotowers_manual.c:5142 |  |
| `TT_VS_OLDCQ15` | new | options.c:784 | (CQ15) Amon Hen: 15 vs 15 unless picked (TT_VS_OLDCQ15=1: 10) |
| `TT_VS_OLDCQ19A` | new | versus_conquest.inc:1858, versus_conquest.inc:1951, versus_conquest.inc:3373 (+6) | cqs_surge_until = now; /* (C7H4) |
| `TT_VS_OLDCQ19B` | new | versus_conquest.inc:5040, versus_conquest.inc:5243, versus_conquest.inc:5269 (+5) |  |
| `TT_VS_OLDCQ19C` | new | versus_conquest.inc:5637 |  |
| `TT_VS_OLDCQ19H` | new | versus_conquest.inc:1516 |  |
| `TT_VS_OLDCQ19H2` | new | versus_conquest.inc:2620, versus_conquest.inc:4303 |  |
| `TT_VS_OLDCQ19J` | new | versus_conquest.inc:6563, versus_conquest.inc:9924, versus_conquest.inc:10125 (+4) | (CQBOSS: x3 again, his blows taken whole) |
| `TT_VS_OLDCQ19K` | new | options.c:818, versus_conquest.inc:1526, versus_conquest.inc:3354 | (CQ19K2, Claude 19) a match started by TT_VS_CONQUEST=1 (the .bat way, no menu) has tt_vs_menu_on 0: the class picked on * death was deployed (body, weapon) but the class rules stayed the menu's. tt_cq19_class_live answers only inside a * Conquest match of th… |
| `TT_VS_OLDCQ19K2` | new | options.c:818, versus_conquest.inc:3354 | (CQ19K2, Claude 19) a match started by TT_VS_CONQUEST=1 (the .bat way, no menu) has tt_vs_menu_on 0: the class picked on * death was deployed (body, weapon) but the class rules stayed the menu's. tt_cq19_class_live answers only inside a * Conquest match of th… |
| `TT_VS_OLDCQ19P` | new | versus_conquest.inc:1415 |  |
| `TT_VS_OLDCQ19S` | new | twotowers_manual.c:10587, twotowers_manual.c:10591 | static int sw = -1; /* bit 0 TT_VS_OLDSTRIP, bit 1 TT_VS_OLDCQ19S, bit 2 TT_VS_OLDSTRIPC |
| `TT_VS_OLDCQ19U` | new | options.c:992, versus_conquest.inc:3756 |  |
| `TT_VS_OLDCQ2` | new | versus_cq2.inc:8, versus_cq2.inc:10, versus_cq2.inc:309 | (CQ2) Conquest rework, Dec 2026 ("los enemigos reaparecen JUSTO EN TU CARA y no van a A, B o C"): * - CQ2SP: every enemy that comes back to life or jumps more than 15 u in one frame is logged with its distance to the * players and whether a camera sees it (th… |
| `TT_VS_OLDCQ20` |  | twotowers_manual.c:10776 | (CQ20) Conquest: no 3-2-1, 0.5 s to land |
| `TT_VS_OLDCQ28` |  | versus_conquest.inc:4503, versus_conquest.inc:4540 | (CQ28) who bleeds |
| `TT_VS_OLDCQ2A` | new | versus_conquest.inc:7334, versus_conquest.inc:7855, versus_conquest.inc:7869 (+1) | (CQ2A) our own jump: not one for CQ2X to send back to the base |
| `TT_VS_OLDCQ2B` | new | versus_conquest.inc:7559 | (CQ2B) a fall |
| `TT_VS_OLDCQ2D` | new | versus_conquest.inc:9642 | (CQ2D) the Breached Wall's two points sit each by its side's |
| `TT_VS_OLDCQ2E` | new | versus_conquest.inc:7166 | (CQ2E) a foe that fell put back on the nearest node out of the players' reach and sight: as Isengard the * Rohan men falling through by B (335,-110) were put on B's own node, 3-8 u from the player, seen. * TT_VS_OLDCQ2E=1: the nearest node. |
| `TT_VS_OLDCQ2F` | new | versus_conquest.inc:5631 |  |
| `TT_VS_OLDCQ2G` | new | versus_cq2.inc:51 |  |
| `TT_VS_OLDCQ2H` | new | versus_conquest.inc:6997, versus_conquest.inc:7009, versus_conquest.inc:7016 | (CQ2H) Amon Hen: 3-6 of 10 hunted player 1 all match, from 90 u (and the |
| `TT_VS_OLDCQ2I` | new | versus_cq2.inc:309 |  |
| `TT_VS_OLDCQ2IN` | new | versus_conquest_b48_nav.inc:712 | the foe: CQ2R's 50 u (CQ2IN: playing Isengard too, no CQX there) |
| `TT_VS_OLDCQ2IR` | new | versus_cq2.inc:479 |  |
| `TT_VS_OLDCQ2IS` | new | versus_cq2.inc:316 | (CQ2IS, 2026-12-20) a small squad's flag stays its flag for its 20 s: with 5-7 villains alive the second flag's quota went * 0 &lt;-&gt; 2 at every death or spawn (a squad under 2 goes to the front), and the whole squad turned back and forth (jefes7: * A 0+2 -&gt; 0+0… |
| `TT_VS_OLDCQ2J` | new | versus_cq2.inc:155 | (CQ2J) whoever put him there (a jump no code of ours logs: |
| `TT_VS_OLDCQ2K` | new | versus_conquest.inc:11989 | (CQ2K) Amon Hen's points are ~170 u apart: the one midpoint 20-120 u from P1 failed |
| `TT_VS_OLDCQ2L` | new | versus_conquest.inc:9907 | (CQ2L) L8_cq_rohan4_jf3x.png: |
| `TT_VS_OLDCQ2M` | new | versus_cq2.inc:208 |  |
| `TT_VS_OLDCQ2N` | new | versus_conquest_b48_nav.inc:710 | (CQ2N) 15 u was "in your face": L8_L_cq_r10 had 48 of 147 reinforcements 15-30 u from a player (postspawn ring 0 at * 14.6-15.1 u from a base player 1 stood by). 30 u first (the players' foe 50 u, as CQ2R); * 15 u only when no node anywhere passes. TT_VS_OLDC… |
| `TT_VS_OLDCQ2O` | new | versus_conquest.inc:11750 | (CQ2O) last only |
| `TT_VS_OLDCQ2P` | new | twotowers_manual.c:9977 | (CQ2P) the hidden P2 parked at +500 u -100 by cq_swap_roles |
| `TT_VS_OLDCQ2Q` | new | versus_conquest.inc:7766 | (CQ2Q) the foes on the point he |
| `TT_VS_OLDCQ2R` | new | versus_conquest.inc:2129, versus_conquest.inc:3028, versus_conquest.inc:7575 | (CQ2R) |
| `TT_VS_OLDCQ2S` | new | versus_conquest.inc:7750 | (CQ2S) the whole army on the one next flag: |
| `TT_VS_OLDCQ2U` | new | versus_conquest.inc:5619, versus_conquest.inc:7724, versus_conquest.inc:7737 | (CQ2U) 3-4.5 u is a blow's reach: no walk then |
| `TT_VS_OLDCQ2V` | new | versus_conquest.inc:7849 | (CQ2V) a jump in sight by player 1: |
| `TT_VS_OLDCQ2W` | new | versus_cq2.inc:10 | (CQ2W) the watch and its put-back (CQ2J) on every simple Conquest: Amon Hen as Isengard and the other maps too |
| `TT_VS_OLDCQ2X` | new | versus_cq2.inc:144 | (CQ2X) the Breached Wall's bots (L8_L_cq_r10): archers and bombers stuck in a |
| `TT_VS_OLDCQ2Y` | new | twotowers_manual.c:13379 | (CQ2Y) Conquest: under the |
| `TT_VS_OLDCQ2Z` | new | versus_conquest.inc:7837, versus_conquest.inc:7896 | int cq2z_need = 3; /* (CQ2Z) a known trap: the same spot (8 u) put on toward the same node twice this match already. The logs: * one soldier jumped 12 times from 225,-120 (L7_L_cq_r4), 22 of 24 men 5+ times (L6), the base pit at 557,-332 every match; * the ga… |
| `TT_VS_OLDCQ3` | new | options.c:823, options.c:1442 | static int vg_class_row(int r) /* (CQ3) simple Conquest's Class in the Camera row's place (hidden there) |
| `TT_VS_OLDCQ30` |  | twotowers_manual.c:11464 | (CQ30) every map |
| `TT_VS_OLDCQ32` |  | versus_conquest.inc:4109 | (CQ32) one of his side's points: only enemies on it |
| `TT_VS_OLDCQ3A` | new | heroes.c:976 |  |
| `TT_VS_OLDCQ3F` | new | versus_cqboss.inc:34 |  |
| `TT_VS_OLDCQ3T` | new | options.c:1702, versus_cqboss.inc:26 | if (vg_class_row(s_vg_row)) { /* (CQ3) what the class plays like |
| `TT_VS_OLDCQ9A` |  | versus_conquest.inc:8219 |  |
| `TT_VS_OLDCQ9B` |  | versus_conquest.inc:9788 |  |
| `TT_VS_OLDCQ9C` |  | versus_conquest.inc:10920 |  |
| `TT_VS_OLDCQ9D` |  | versus_conquest.inc:11687 |  |
| `TT_VS_OLDCQ9E` |  | versus_conquest.inc:11841 |  |
| `TT_VS_OLDCQ9F` |  | versus_conquest.inc:10983, versus_conquest.inc:11676 |  |
| `TT_VS_OLDCQ9G` |  | versus_conquest.inc:11630 |  |
| `TT_VS_OLDCQ9H` |  | versus_conquest.inc:12218 |  |
| `TT_VS_OLDCQ9I` |  | versus_conquest.inc:12153 |  |
| `TT_VS_OLDCQ9J` |  | versus_conquest.inc:12098 |  |
| `TT_VS_OLDCQ9K` |  | versus_conquest.inc:9778 | (CQ9K) player 1's foes as cq_soldier's side (0 = villain soldiers, 1 = allies) |
| `TT_VS_OLDCQ9L` |  | versus_conquest.inc:10979, versus_conquest.inc:11969 | static int cq9l_mine; static uint32_t cq9l_epoch; /* (CQ9L2) the crates taken (defined with CQ9L) |
| `TT_VS_OLDCQ9M` |  | versus_conquest.inc:9588 | (CQ9M) the blitz: player 1's captures in a chain |
| `TT_VS_OLDCQ9N` |  | versus_conquest.inc:10883 | (CQ9N) the war cry: player 1's third kill in a row heals his soldiers near and fires them up |
| `TT_VS_OLDCQ9O` |  | versus_conquest.inc:8278 | (CQ9O) the dawn: once a match, a side far behind gets its help |
| `TT_VS_OLDCQ9P` |  | versus_conquest.inc:1370, versus_conquest.inc:1517, versus_conquest.inc:1527 (+1) | (CQ9P) the spawn screen: where player 1 comes back |
| `TT_VS_OLDCQ9Q` |  | versus_conquest.inc:4666 |  |
| `TT_VS_OLDCQ9R` |  | versus_conquest.inc:11938 |  |
| `TT_VS_OLDCQ9S` |  | versus_conquest.inc:1546 | static int cq9s_rate(int n) /* (CQ9S) an uncontested capture's step a second, by the men on the point |
| `TT_VS_OLDCQ9T` |  | versus_conquest.inc:9501 |  |
| `TT_VS_OLDCQ9U` |  | versus_conquest.inc:9422 |  |
| `TT_VS_OLDCQ9V` |  | versus_conquest.inc:9365 | (CQ9V) overtime: time up, player 1's side not winning, he on a point not his -- it goes on while he holds there |
| `TT_VS_OLDCQ9W` |  | versus_conquest.inc:9304 | (CQ9W) the forge: the middle point of three or more; its holder hits 20 % harder |
| `TT_VS_OLDCQ9X` |  | versus_conquest.inc:9246 | (CQ9X) wanted: 6 in a row puts a price on player 1's head for 30 s |
| `TT_VS_OLDCQ9Y` |  | versus_conquest.inc:9164 | (CQ9Y) Kill Confirmed: player 1's kills leave a token to pick up; the enemy denies it by stepping on it |
| `TT_VS_OLDCQ9Z` |  | versus_conquest.inc:8406 | (CQ9Z) where a blow on player 1 came from: a red mark at the side of the screen, the foe out of sight |
| `TT_VS_OLDCQALLYHIT` | new | versus_cqduel.inc:35 |  |
| `TT_VS_OLDCQAM3` | new | versus_conquest.inc:1969, versus_conquest.inc:1978 | if (cq_orders[slot].actor == e && ia1_keep(c, e, t)) { /* (IA1) the 4 s re-send cancelled a live chase |
| `TT_VS_OLDCQANSWER` | new | versus_conquest.inc:6030 | (CQANSWER, jefes43 t27) those sent at player 1 (all the near spawns) never answered a soldier hitting them: the rule * above left them out. Now they do while the player is over 5 u away, from 3.8 u. TT_VS_OLDCQANSWER=1 |
| `TT_VS_OLDCQBACK` | new | versus_conquest.inc:5926 |  |
| `TT_VS_OLDCQBFOE` | new | versus_cqboss.inc:50 |  |
| `TT_VS_OLDCQBLEED15` | new | versus_conquest.inc:2009 |  |
| `TT_VS_OLDCQBLEED2` | new | versus_conquest.inc:4146 | if (cqbl_on()) { /* (CQBLEED15) (CQBLEED2, 2026-12-22) at most 2, was 3: the drain took 228 tickets where the fights took 70. TT_VS_OLDCQBLEED2=1: 3 |
| `TT_VS_OLDCQBOCAP` | new | versus_cqboss.inc:300 | (CQBOCAP) one blow takes a tenth of his health at most (150 at least): the kill move |
| `TT_VS_OLDCQBOSS` | new | versus_conquest.inc:9924, versus_cqboss.inc:13 | (CQBOSS: x3 again, his blows taken whole) |
| `TT_VS_OLDCQBOSSHP` | new | versus_conquest.inc:9924 | (CQBOSS: x3 again, his blows taken whole) |
| `TT_VS_OLDCQBOSSHP3` | new | versus_cqboss.inc:509 | { /* (CQBOSSHP3, jefes25) Lurtz at x1.5 the hero's health, was x4: jefes24's playtest, 8000 and some 6 minutes on him * ("demasiado larga"); at 3000 with the tenth-a-blow cap (CQBOCAP) and his openings it is 2 minutes or so. The time * from P1's first blow on… |
| `TT_VS_OLDCQBREACH` | new | versus_cqboss.inc:76 | and no blow of P1's landed on him for 700 ms: the game's own damage call (0x84220, 60, attacker P1 at +0x4BC), so * every Conquest rule (class, openings, the cap, merit, the kill) runs as for a native blow; one each 450 ms; a native * blow that lands within 3… |
| `TT_VS_OLDCQBREACH2` | new | versus_cqboss.inc:119 | his blow's hit window (as jf2_foe_blow lets it through), else the impact phase |
| `TT_VS_OLDCQBSWING` | new | versus_conquest.inc:5920 | (CQBSWING, 2026-12-20) the boss in |
| `TT_VS_OLDCQCHARGE` | new | versus_cqduel.inc:79 | (CQCHARGE, J38 2026-12-21) P1 of Isengard, cq_i11: 13 blows of his Uruk-hai on Rohan against 321. 40 s of the * running game: Rohan's 11 men began 465 swings, the Uruk-hai 22; with their rival held at 4-6 u they stood in state 10 of their * graph (28 states)… |
| `TT_VS_OLDCQCLASS` | new | versus_cqboss.inc:19 |  |
| `TT_VS_OLDCQCONTACT` | new | versus_contact.inc:45 |  |
| `TT_VS_OLDCQCOPYWPN` | new | twotowers_manual.c:7930 |  |
| `TT_VS_OLDCQCUSTOMCOMBOS` | new | heroes.c:996 | (CQCUSTOMCOMBOS) a guest's own attack clip is used only if it is a real motion: a record inside the set, with a * length (a 0 ms clip froze him in its first pose and the hero's strike times collapsed onto one frame). A clip that * fails gives way to the next… |
| `TT_VS_OLDCQDIR2` | new | versus_cqduel.inc:393 | (CQDIR2, jefes25) one director. CQ2I shares each side's men out over the flags every 2 s (the flags held under attack * first, then the front, a cap per flag), and CQXD and cq33 march them by it; but CQMIND's Conquerors and Defenders chose * their own flag, a… |
| `TT_VS_OLDCQDOM10` | new | versus_conquest.inc:9647, versus_conquest.inc:9678 | (CQDOM10, J38 2026-12-21) cq_i11: Rohan held all |
| `TT_VS_OLDCQDOMFLOOR` | new | versus_conquest.inc:9634, versus_conquest.inc:9647, versus_conquest.inc:9684 | (CQDOMFLOOR, jefes38) bots J36 cq_i11 (the Patio): Rohan took all three points by |
| `TT_VS_OLDCQDUEL` | new | versus_cqduel.inc:40 |  |
| `TT_VS_OLDCQDUEL2` | new | versus_cqduel.inc:66 | (CQDUEL2, J38 2026-12-21) cq_r4 (Amon Hen, P1 Rohan): most of the duel's time was "far": a man stepped in 3 u at * most, or was blocked once, and then stood 3.3-8 u from his rival for good (never again at that rival). Every blow took its kind * from one count… |
| `TT_VS_OLDCQDUELWHY` | new | versus_cqduel.inc:301 | (CQDUELWHY) frames: no token / +108 / state 4 / +466 / brain off / out of reach / waiting the blow / patience |
| `TT_VS_OLDCQEMPTY` | new | versus_cqempty.inc:15 |  |
| `TT_VS_OLDCQEVEN` | new | versus_conquest.inc:1820 | (CQEVEN, J35 2026-12-21) soldier against |
| `TT_VS_OLDCQFAST` | new | versus_conquest.inc:7606 | cqv25_frame(now); /* (CQVIA, jefes25) the stuck ones on their way again |
| `TT_VS_OLDCQFIFO` | new | versus_conquest.inc:2249 |  |
| `TT_VS_OLDCQFLANK` | new | versus_cqflank.inc:16 | than a third of them by the second (occupancy), never under player 1's CQ9U order to that point, not within 25 u * of the point, and only if his own way by it is &lt;= 135 % of the first. Kept 8 s (hysteresis), then picked again. * - Defence: a point of the side… |
| `TT_VS_OLDCQFLOAT` | new | versus_conquest.inc:5576 | (CQFLOAT, 2026-12-20) soldiers in the air (jefes7, a playtest: "enemigos y aliados que estan en el aire"). A soldier put on a * node by a jump (C33A: 81F57800 and 81F55A00 at node 11, 411 -118, z -17) walked on at that height: 490 -122 and 517 -131 at * -15.8… |
| `TT_VS_OLDCQFLURRY` | new | versus_cqduel.inc:477 | static unsigned cqfu_n[2][5]; /* begun from the decision (24), from the march (3, 4), from elsewhere, stopped at three, stopped with nobody near |
| `TT_VS_OLDCQFOE` | new | versus_conquest.inc:5977 | (CQSENSE2) CQSENSE knew only player 1: the bots of the party (vs_twin_of 2/3) were hit from behind by foes * busy elsewhere just the same, and every foe within 4.5 u of player 1 dropped his fight to go at him (eight round him while * his soldiers stood idle).… |
| `TT_VS_OLDCQFOEHALF` | new | versus_conquest_b48_nav.inc:688 | (CQFOEHALF, 2026-12-21) a reinforcement in the foe's base (J36 bots, the Breached Wall, L8 cq_r10f): Isengard's front is B, * its own flag; with a player at B, every node within 60 u of it was seen or too near, and FIN10B's last ring (the whole walk, * neares… |
| `TT_VS_OLDCQGND` | new | versus_cq2.inc:70 | (CQGND, 2026-12-20) the soldiers in the air (jefes15, a playtest video: "estan en el aire los enemigos"). vs_set_position sets * an actor 1.2 u over the ground (TT_VS_PLACEUP: a short drop, for a hero, who falls it); a soldier does not: he walked on at * that… |
| `TT_VS_OLDCQHEROEVEN` | new | versus_conquest.inc:9924 | (CQBOSS: x3 again, his blows taken whole) |
| `TT_VS_OLDCQHITFIX` | new | versus_cqduel.inc:43 |  |
| `TT_VS_OLDCQHL` | new | versus_conquest.inc:4382 |  |
| `TT_VS_OLDCQHOP` | new | versus_conquest.inc:5369 | (CQHOP, 2026-12-22) J41I_cq_r4 (jefes40, 17 min): Uruk12 stood 236 s at 515.1 -181.0 with the order to march, 43 of the 150 reports of a * soldier over 20 s in place, 115 refusals for 16 soldiers: CQ2A holds the jump to the next node while a player is within… |
| `TT_VS_OLDCQHUD3` | new | versus_conquest.inc:4411 | (CQHUD3, jefes25) the score as one framed strip, top right where the box was (the native health bar is top left): * the two sides' names over their tickets, the clock always between them (red, blinking, the last minute), the * bleeding side's -N beside its ti… |
| `TT_VS_OLDCQHUNT` | new | versus_conquest.inc:7718 | (CQHUNT) 28 u, was 20 |
| `TT_VS_OLDCQHUNTALL` | new | versus_cqduel.inc:402 | if (pt == -1) { /* (CQHUNTALL, jefes43) every flag is his side's: a Conqueror had none to take and chose another each second (355 of 900 choices * in the match of t17), so he turned about on the spot. The spare men hunt the nearest foes. TT_VS_OLDCQHUNTALL=1:… |
| `TT_VS_OLDCQLAYOUT` | new | versus_conquest.inc:4364, versus_conquest.inc:4401, versus_conquest.inc:4693 (+1) | (CQLAYOUT) 10 apart, not glued: a playtest |
| `TT_VS_OLDCQLEN15` | new | versus_conquest.inc:2009, versus_conquest.inc:3714 | (CQLEN15, jefes38) 15 minutes a match, not 10: "partidas en plan de 15 minutos" (the user, 2026-12-21); bots J36 had * every match over by the clock or before it (Patio 135 s, the Breached Wall a draw at 600 s), a fight hardly started. * TT_VS_CQTESTSECONDS s… |
| `TT_VS_OLDCQMARCH` | new | versus_cqmarch.inc:15 |  |
| `TT_VS_OLDCQMIND` | new | versus_cqmind.inc:29 |  |
| `TT_VS_OLDCQMINDA` | new | versus_cqmind.inc:30 |  |
| `TT_VS_OLDCQMINDH` | new | versus_cqmind.inc:32 |  |
| `TT_VS_OLDCQMINDU` | new | versus_cqmind.inc:31 |  |
| `TT_VS_OLDCQOV` | new | versus_conquest.inc:5315 | (CQOV, 2026-12-20) soldiers inside one another (jefes15, a playtest video). The rescues put a soldier on a route node itself * when cqx_jit found no spot round it: 81F60E00, 81F60680 and 81F7EC40 all at 477.0 -116.0 (node 12, 0.00 u, CQ2U/CQ2F), two at * 551.… |
| `TT_VS_OLDCQPATROL` | new | versus_conquest.inc:7786 | (CQPATROL) |
| `TT_VS_OLDCQPERSON` | new | versus_cqduel.inc:276 |  |
| `TT_VS_OLDCQPHASE` | new | versus_cqphase.inc:17 |  |
| `TT_VS_OLDCQPICK` | new | options.c:1726 |  |
| `TT_VS_OLDCQPMX` | new | versus_conquest.inc:5688 | stretch past B on 5 (P2 put back at 409 -115 "pathmap 5"), C on 6. An order to a node on another map walks nowhere, so the * allies sent to C at t 16 s stood at 324-440 until the stuck rescue jumped them a node on (C33A 30+ times "stuck ... next * node", 13-1… |
| `TT_VS_OLDCQPROF` | new | versus_conquest.inc:3204 | static void cqpr_update(uint32_t now) /* once a second |
| `TT_VS_OLDCQPUSH` | new | versus_cq2.inc:322 | (CQPUSH, 2026-12-22) one side held six flags for five minutes with 6-7 men on the other's last one (Q19A i4: deaths 65 * and 70, tickets 228 to 2: all of it the flags' drain) and the cornered side split its few men over two flags. Now, until * the last charge… |
| `TT_VS_OLDCQREFUND` | new | versus_conquest.inc:8232 | (CQREFUND, 2026-12-22) some 40 rewards give tickets back, nearly all to player 1's side: in Q21A as Isengard 65 men * died and 110 tickets came back, so its count stood at 290 of 300 after 15 minutes. Each side now gets back at most half of all it has * lost.… |
| `TT_VS_OLDCQRISKDIR` | new | versus_conquest.inc:7365 | (CQRISKDIR, 2026-12-21) jefes35's bots: CQ19B's exit node goes by where the soldier is, not where he walks. * The big box (285-325) lies across the road between B and C: an Isengard soldier walking west who stepped in at 322 was set * back on node 10 (342 -10… |
| `TT_VS_OLDCQRISKWALK` | new | versus_conquest.inc:7328 | node 9 (280 -95) or 10 (342 -102), unlogged: 30 such puts in jefes34's log (28 in the one before), on the main road, often * before P1's eyes. And cq2_watch, run next, took each put for a native jump (over 15 u in a frame): within 40 u of a player * and in vi… |
| `TT_VS_OLDCQROLES` | new | versus_cqroles.inc:14 |  |
| `TT_VS_OLDCQROLESA` | new | versus_cqroles.inc:13 |  |
| `TT_VS_OLDCQROLESC` | new | versus_cqroles.inc:13 |  |
| `TT_VS_OLDCQROLESR` | new | versus_cqroles.inc:13 |  |
| `TT_VS_OLDCQRUN` | new | versus_cqduel.inc:159 |  |
| `TT_VS_OLDCQSENSE` | new | versus_conquest.inc:5965 |  |
| `TT_VS_OLDCQSENSE2` | new | versus_conquest.inc:5976 | (CQSENSE2) CQSENSE knew only player 1: the bots of the party (vs_twin_of 2/3) were hit from behind by foes * busy elsewhere just the same, and every foe within 4.5 u of player 1 dropped his fight to go at him (eight round him while * his soldiers stood idle).… |
| `TT_VS_OLDCQSHARE` | new | versus_conquest.inc:1595 | static int cqshare_low[2]; /* 0 heroes, 1 villains: cornered (written by the drain, below) |
| `TT_VS_OLDCQSP2` | new | versus_conquest.inc:5388 | static int cqpmx_pm_at(const float *q); /* (below) |
| `TT_VS_OLDCQSP2G` | new | versus_cq2.inc:130 | if (cq2_tr[slot].hp &lt;= 0 && hp &gt; 0) { kind = 1; memcpy(cq2_tr[slot].dp, cq2_tr[slot].p, sizeof p); cq2_tr[slot].rt = now \| 1u; } /* (CQSP2) |
| `TT_VS_OLDCQSP2S` | new | versus_conquest.inc:5389 | static int cqpmx_pm_at(const float *q); /* (below) |
| `TT_VS_OLDCQSP3` | new | versus_conquest.inc:5411 |  |
| `TT_VS_OLDCQSP4` | new | versus_conquest.inc:5463 | (CQSP4, jefes43 t27) more places. The 18 route nodes gave the same one 64 times in a match (Q25A). Now up to 26 points of the ring * 52-84 u round player 1 are drawn as well (ten of them round the squad's own site when its next man is due) and stand beside th… |
| `TT_VS_OLDCQSTEPIN` | new | versus_cqduel.inc:480 | static unsigned cqsi_n[2][6]; /* own blows, already the duel's, at his foe, at another, at a hero, nobody near |
| `TT_VS_OLDCQTHREAT` | new | versus_conquest.inc:1693 | (CQTHREAT, 2026-12-20) see cqth_frame below; TT_VS_OLDCQTHREAT=1: as before |
| `TT_VS_OLDCQTIMEWIN` | new | versus_conquest.inc:9370 | static uint32_t cqtw_won; /* the match (cq44_start) player 1 took in overtime |
| `TT_VS_OLDCQVAR` | new | heroes.c:5509, twotowers_manual.c:6348, twotowers_manual.c:6419 |  |
| `TT_VS_OLDCQVARARC` | new | heroes.c:5517, twotowers_manual.c:6348 |  |
| `TT_VS_OLDCQVARN` | new | twotowers_manual.c:6350 | (CQVARN: 3 = to come) |
| `TT_VS_OLDCQVIA` | new | versus_cqduel.inc:324 |  |
| `TT_VS_OLDCQVIABOW` | new | versus_cqduel.inc:350 | (CQVIABOW: a bowman shooting from 22 u is not stuck) |
| `TT_VS_OLDCQW10ALL` | new | versus_conquest.inc:5779 | (CQW10ALL, J35 2026-12-21) CQXW10's wake on every Conquest map, not only inside Amon Hen's director: on the Breached * Wall (j35_cq_r10) the marches to A were accepted (CQ46 assign A 6-7) but the Uruk-hai stood 100-200 s around B, and * 182 of the 295 "still… |
| `TT_VS_OLDCQWAKE` | new | versus_conquest.inc:7384 | (CQWAKE, 2026-12-22) most of the soldiers standing still 5 s (Q20A: 554 lines as Rohan, 272 as Isengard) had a flag or a foe to go to * and a sleeping brain: idle 0/1/2 (or 8/9/10 of the Uruk graph), or a foe within 28 u behind a corner, which the reorder bel… |
| `TT_VS_OLDCQWALKUP` | new | versus_cqmarch.inc:13 |  |
| `TT_VS_OLDCQX` |  | heroes.c:5468, heroes.c:5509, options.c:1176 (+1) | (CQX, 2026-12-01: Amon Hen made from scratch is Rohan against Isengard) |
| `TT_VS_OLDCQX3` |  | versus_conquest.inc:1602 | (CQX3) Amon Hen CQX: the three middle points (the old B, C, D, now A, B, C), the same walk from both bases. TT_VS_OLDCQX3: five |
| `TT_VS_OLDCQX5` | new | versus_conquest.inc:1608 | (CQX5, 2026-12-20) the user: "aprovecharlo todo y que hayan 5 puntos", 15 vs 15. Five flags along the whole walk between * the bases (nodes 4 and 17, 727 u of chain): nodes 6, 8, 10, 12, 14 = 92, 216, 341, 478, 600 u from Rohan's base (127 u * from Isengard's… |
| `TT_VS_OLDCQXD` |  | versus_conquest.inc:5600, versus_conquest.inc:5601 |  |
| `TT_VS_OLDCQXD2` |  | versus_conquest.inc:7827 | (CQXD2) stuck twice: the chase walks where the march does not |
| `TT_VS_OLDCQXDEF` |  | versus_conquest.inc:7755 | (CQXDEF) nobody defended: a point of ours with foes on it still counted as ours, so all |
| `TT_VS_OLDCQXDEF2` |  | versus_conquest.inc:7774 | (CQXDEF2) one at 119-121 u went A, B, A, B |
| `TT_VS_OLDCQXDV` | new | versus_conquest.inc:5601 |  |
| `TT_VS_OLDCQXE` |  | versus_conquest.inc:1818 | { extern int tt_cqx_on(void); /* (CQXE) Amon Hen CQX: soldier against soldier, both sides hit alike (the edge left * 30-hit Rohan against 125-hit Uruk-hai); blows on player 1 keep it. TT_VS_OLDCQXE: as before |
| `TT_VS_OLDCQXF` |  | versus_conquest.inc:7551 | { /* (CQX)(CQXF) Amon Hen's soldiers start in the level's holding place under the map (z -212) and fall: every frame, * one below z -100 goes to his own side's base (C7H4's rescue put them at the nearest node: Rohan's base) |
| `TT_VS_OLDCQXF2` |  | versus_conquest.inc:7579 | (CQXF2) set as a hero is set (SetPosition and every copy) and his fall stopped: |
| `TT_VS_OLDCQXH` |  | versus_conquest.inc:7797 | (CQXH) all three flags ours: the hunt of a foe 400 u off went |
| `TT_VS_OLDCQXJ` |  | versus_conquest.inc:5030, versus_conquest.inc:7930 | (CQXJ) already there |
| `TT_VS_OLDCQXK` |  | versus_conquest.inc:7722 | (CQXK) a foe at hand: never a march to the flag over the chase (it cancelled it in the |
| `TT_VS_OLDCQXM` |  | options.c:520 | static int vs_cqxm_on(void) /* (CQXM) Army size for non-classic Conquest. |
| `TT_VS_OLDCQXP` |  | versus_conquest.inc:7676 | (CQXP) a live soldier |
| `TT_VS_OLDCQXPM2` |  | twotowers_manual.c:9875 | (CQXPM2) keep it only when his cell is walkable on it: inside its box but off its cells (Amon Hen's Rohan base pit, * pathmap 7, holds node 16 in its box) the engine pulled a soldier put there straight back onto it; TT_VS_OLDCQXPM2=1 |
| `TT_VS_OLDCQXPUT` |  | versus_survival.inc:1238 | (CQXPUT) and the other copies of his place, as vs_set_position writes them: a Rohan soldier |
| `TT_VS_OLDCQXQ` |  | twotowers_manual.c:6501 |  |
| `TT_VS_OLDCQXR` |  | versus_conquest.inc:2124 | (CQXR) Amon Hen CQX: a soldier comes back at his own side's base, spread around it, out of sight when it can (the * respawns at the front, around player 1 or by the points stood in pits and on rocks: 60 % still against 20 % for * the first life, walked from t… |
| `TT_VS_OLDCQXR2` |  | versus_conquest.inc:2127 | (CQXR2) Rohan's base never passed (0 of 20): a low ray, and the base itself at last |
| `TT_VS_OLDCQXW` |  | versus_conquest.inc:7941 | (CQXW) after a fight the brain idles (0/1/2) and input 21 keeps it there; it ignored the march. Clear 21, then 22 (0-&gt;1) and 6 (1/2-&gt;hub 8) |
| `TT_VS_OLDCQXW10` |  | versus_conquest.inc:7950 |  |
| `TT_VS_OLDCQXWPN` |  | twotowers_manual.c:17987 | (C34W) a Rohan soldier: the Rohirrim's sword |
| `TT_VS_OLDCQXZ` |  | versus_conquest.inc:7120, versus_conquest.inc:7811, versus_conquest.inc:7877 | (CQXZ) the CQX director walks them; still on a flag is taking it |
| `TT_VS_OLDCQXZ2` |  | versus_conquest.inc:7848 |  |
| `TT_VS_OLDCQXZ3` |  | versus_conquest.inc:7913 | (CQXZ3) stuck by the point itself (its nearest node is the point's): |
| `TT_VS_OLDCTOVER` | new | versus_contact.inc:29 | static int ctr_on(void) { static int v = -1; if (v &lt; 0) v = !getenv("TT_VS_OLDCTREACH"); return v; } /* (CTREACH) |
| `TT_VS_OLDCTREACH` | new | versus_contact.inc:27 | (CTREACH) |
| `TT_VS_OLDDROPLIFE` | new | versus_survival.inc:1770 |  |
| `TT_VS_OLDDSPACK` | new | twotowers_manual.c:1160 |  |
| `TT_VS_OLDEQP1` | new | heroes.c:361, heroes.c:361 |  |
| `TT_VS_OLDF10A` |  | versus_survival.inc:8015 |  |
| `TT_VS_OLDF10B` |  | versus_survival.inc:8657 |  |
| `TT_VS_OLDF10D` |  | versus_survival.inc:8743 | (F10D) the named nemesis (Shadow of Mordor): the orc you did not avenge comes back, stronger each time he wins |
| `TT_VS_OLDF10E` |  | versus_survival.inc:8893 | static float sv10e_p[3]; static uint32_t sv10e_out; /* (F10F) where to hold, since when out of it |
| `TT_VS_OLDF10F` |  | versus_survival.inc:8894 | static float sv10e_p[3]; static uint32_t sv10e_out; /* (F10F) where to hold, since when out of it |
| `TT_VS_OLDF10G` |  | versus_survival.inc:6712 | (F10G) the event director: a few specials a wave, 8 s apart |
| `TT_VS_OLDF10H` |  | versus_survival.inc:11797, versus_survival.inc:11871 | (F10H) the F10 feats |
| `TT_VS_OLDF10J` |  | versus_survival.inc:8126, versus_survival.inc:11801 | (F10J) |
| `TT_VS_OLDF10K` |  | versus_survival.inc:1722 | (F10K) late, one a wave |
| `TT_VS_OLDF10L` |  | versus_survival.inc:8272 |  |
| `TT_VS_OLDF10M` |  | versus_survival.inc:11802, versus_survival.inc:11803 | (F10M) F10L |
| `TT_VS_OLDF10N` |  | versus_survival.inc:8359 |  |
| `TT_VS_OLDF10O` |  | versus_survival.inc:8560, versus_survival.inc:11804 | (F10O) |
| `TT_VS_OLDF10P` |  | versus_survival.inc:92 |  |
| `TT_VS_OLDF10Q` |  | versus_survival.inc:1667 |  |
| `TT_VS_OLDF10R` |  | versus_survival.inc:7262 |  |
| `TT_VS_OLDF10S` |  | versus_survival.inc:8453, versus_survival.inc:11805 | (F10S) |
| `TT_VS_OLDF10T` |  | versus_survival.inc:8520, versus_survival.inc:11806 | (F10T) |
| `TT_VS_OLDF10U` |  | versus_survival.inc:733 | (F10U) the record, live |
| `TT_VS_OLDF10V` |  | versus_survival.inc:8534, versus_survival.inc:11807 | (F10V) |
| `TT_VS_OLDF10W` |  | versus_survival.inc:8546 |  |
| `TT_VS_OLDF10X` |  | versus_survival.inc:11856 | (F10X) the grade |
| `TT_VS_OLDF10Y` |  | versus_survival.inc:11825 |  |
| `TT_VS_OLDF10Z` |  | versus_survival.inc:11300 |  |
| `TT_VS_OLDF11A` |  | versus_survival.inc:10723, versus_survival.inc:10733, versus_survival.inc:11873 | (F11A) |
| `TT_VS_OLDF11B` |  | versus_survival.inc:10746, versus_survival.inc:10757, versus_survival.inc:11874 | (F11B) |
| `TT_VS_OLDF11C` |  | versus_survival.inc:10775, versus_survival.inc:11875 | (F11C) the bow: a kill 7 u off within 3 s of an arrow loosed is the bow's; 3, 6, 9... in a row (no blade kill between) pay points and 2 arrows back; one bow kill 20 u off a wave is a long shot |
| `TT_VS_OLDF11D` |  | versus_survival.inc:10826, versus_survival.inc:11876 | (F11D) the flank: a hero's first blow on an orc still whole, struck from behind (its back to him, 6 u or nearer), lands twice and pays 40 |
| `TT_VS_OLDF11E` |  | versus_survival.inc:10865, versus_survival.inc:11877 | (F11E) the sweep: 3 or more orcs a hero strikes or slays 6 u or nearer within 0.4 s of the first |
| `TT_VS_OLDF11F` |  | versus_survival.inc:10907, versus_survival.inc:11878 | (F11F) adrenaline: a hero at a quarter of his health or less strikes half again as hard |
| `TT_VS_OLDF11G` |  | versus_survival.inc:10937, versus_survival.inc:11879 | (F11G) the counter: the orc that has just struck a hero, struck back by him within 1.5 s, takes the blow twice |
| `TT_VS_OLDF11H` |  | versus_survival.inc:10972, versus_survival.inc:11880 | (F11H) the finishing blow: a hero's blow that leaves an orc at 15 % of its health or less finishes it |
| `TT_VS_OLDF11I` |  | versus_survival.inc:11004, versus_survival.inc:11881 | (F11I) the clean rhythm: every 8th blow a hero lands in a row without losing health lands twice |
| `TT_VS_OLDF11J` |  | versus_survival.inc:11041, versus_survival.inc:11882 | (F11J) the last one standing (coop): while his partner is down, a hero strikes half again as hard |
| `TT_VS_OLDF11K` |  | versus_survival.inc:11071, versus_survival.inc:11883 | (F11K) |
| `TT_VS_OLDF11L` |  | versus_survival.inc:11101, versus_survival.inc:11884 | (F11L) |
| `TT_VS_OLDF11M` |  | versus_survival.inc:11133 |  |
| `TT_VS_OLDF11N` |  | versus_survival.inc:11152, versus_survival.inc:11885 | (F11N) |
| `TT_VS_OLDF11O` |  | versus_survival.inc:11183 |  |
| `TT_VS_OLDF11P` |  | versus_survival.inc:11216 |  |
| `TT_VS_OLDF11Q` |  | versus_survival.inc:11241, versus_survival.inc:11886 | (F11S) grit |
| `TT_VS_OLDF11R` |  | versus_survival.inc:11272, versus_survival.inc:11887 | (F11S) covering fire |
| `TT_VS_OLDF11S` |  | versus_survival.inc:11886, versus_survival.inc:11887 | (F11S) grit |
| `TT_VS_OLDF1A` |  | versus_conquest.inc:2992, versus_conquest.inc:2993, versus_conquest.inc:6409 (+1) | if (cq7h_on()) { /* (C7H2) Amon Hen: a short ray around the spawn center |
| `TT_VS_OLDF1W` |  | versus_conquest.inc:3332 | (F1W) points and bases on walkable ground |
| `TT_VS_OLDF1X` |  | versus_conquest.inc:2472, versus_conquest.inc:3663, versus_conquest.inc:6201 | (F1X) |
| `TT_VS_OLDF1Y` |  | versus_conquest.inc:2352, versus_conquest.inc:3063, versus_conquest_b48_nav.inc:704 | memcpy(v, q, sizeof v); v[2] += 0.5f; /* (F1Y) the spread spot not in view either |
| `TT_VS_OLDF4B` |  | versus_survival.inc:6221 | Only a mature life owned by this ledger may clear corpse retirement. * Never revive an actor still present in a native spawner ready list. |
| `TT_VS_OLDF4C` |  | versus_survival.inc:4506 | (F4C) circling close (native turn-taking): into attack mode, a few at a time |
| `TT_VS_OLDF4D` |  | versus_survival.inc:484 | (F4D) the 5.4 curve in normal play |
| `TT_VS_OLDF4E` |  | versus_survival.inc:3690, versus_survival.inc:4508, versus_survival.inc:6108 | (F4E) state 4: attacking |
| `TT_VS_OLDF4F` |  | versus_survival.inc:492, versus_survival.inc:4508 | (F4F) quick until 6 are up (was 3) |
| `TT_VS_OLDF4G` |  | versus_survival.inc:4627 | { /* (F4G) the blow's reach and cadence; circling far off: the walk order too |
| `TT_VS_OLDF4H` |  | versus_survival.inc:5380 | static struct { uint32_t q, t; int c, r, ok, reached; unsigned char *m; int *queue; uint32_t cap; unsigned short *d; } sv_f4h[2]; /* d (SPAWNSCORE): steps to the hero |
| `TT_VS_OLDF4I` |  | versus_survival.inc:2666, versus_survival.inc:6094, versus_survival.inc:11776 | (F4I) 8 + 4R: rounds 1-4 a little longer |
| `TT_VS_OLDF4J` |  | versus_survival.inc:5137 | (F4J) spawn spots whose orc got stuck, banned for 45 s |
| `TT_VS_OLDF4K` |  | versus_survival.inc:11718 | (F4K) the round's slow tail |
| `TT_VS_OLDF4L` |  | versus_survival.inc:4632 | (F4L) any state, not only circling |
| `TT_VS_OLDF4M` |  | versus_survival.inc:5237, versus_survival.inc:9886 |  |
| `TT_VS_OLDF8A` |  | versus_survival.inc:2556 | (F8A) alone: every kill is P1's |
| `TT_VS_OLDF8B` |  | versus_survival.inc:3533, versus_survival.inc:11690 | (F8B) the lives left, said |
| `TT_VS_OLDF8C` |  | versus_sv_bloque3.inc:172 | { /* (F8C) the 6 nearest within 18 u, not the first 6 of the ledger |
| `TT_VS_OLDF8D` |  | versus_survival.inc:9553, versus_survival.inc:9826 | char f8d[48]; /* (F8D) how many points are missing |
| `TT_VS_OLDF8E` |  | versus_survival.inc:491, versus_survival.inc:3003, versus_survival.inc:4914 (+3) | (F8E) the ambush: they pour in |
| `TT_VS_OLDF8F` |  | versus_survival.inc:9624 | sv_wave, sv_need &gt; sv_kills ? sv_need - sv_kills : 0, (int)sv30_points); /* (C6E: the points shown; an extra argument unused before) |
| `TT_VS_OLDF8G` |  | versus_survival.inc:6678, versus_survival.inc:9544 | (F8G) the newest zone pays x1.5 |
| `TT_VS_OLDF8H` |  | versus_survival.inc:6686, versus_survival.inc:6700, versus_survival.inc:9697 (+1) | (F8H) add up the gains that come close together |
| `TT_VS_OLDF8I` |  | versus_survival.inc:11782 | static const char *sv8i(const char *en, const char *es) /* (F8I) the panel in the game's language |
| `TT_VS_OLDF8J` |  | versus_survival.inc:1988 | (F8J) an element colour is ABGR; TT_VS_OLDF8J=1: the old (red and blue swapped) value |
| `TT_VS_OLDF9A` |  | versus_survival.inc:1599 | (F9A) Black Ops' power-ups: the loot on the ground, taken by stepping on it; new kinds. TT_VS_OLDF9A=1: off |
| `TT_VS_OLDF9B` |  | versus_survival.inc:6709 | static int sv9b_chain[2], sv9b_kind, sv9b_ready, sv9b_state, sv9b_goal, sv9b_ri, sv9b_best; /* state: 0 running, 1 done, 2 failed |
| `TT_VS_OLDF9C` |  | versus_survival.inc:1552, versus_survival.inc:1623 | (F9C) BO: points for the revive |
| `TT_VS_OLDF9D` |  | versus_survival.inc:1626 | static int sv9d_sharp, sv9d_carriers; /* (F9D) the blade's level (player 1), carriers slain |
| `TT_VS_OLDF9E` |  | versus_survival.inc:1630 | static void sv9e_frame(uint32_t now); /* (F9E) |
| `TT_VS_OLDF9F` |  | versus_survival.inc:7255 | static int sv10r_blk[SV_MAXF], sv10r_broke; /* (F10R) the shield: blows blocked; shields broken |
| `TT_VS_OLDF9G` |  | versus_survival.inc:7343 |  |
| `TT_VS_OLDF9H` |  | versus_survival.inc:11868 |  |
| `TT_VS_OLDF9I` |  | versus_survival.inc:7434 | (F9I) the nemesis |
| `TT_VS_OLDF9J` |  | versus_survival.inc:7510 |  |
| `TT_VS_OLDF9K` |  | versus_survival.inc:7561, versus_survival.inc:11666, versus_survival.inc:11835 | (F9K) |
| `TT_VS_OLDF9K2` |  | versus_survival.inc:7562, versus_survival.inc:7607 | (F9K2) up, they stay |
| `TT_VS_OLDF9L` |  | versus_survival.inc:7770 |  |
| `TT_VS_OLDF9M` |  | versus_survival.inc:9183 | (F9M) the banner bearer |
| `TT_VS_OLDF9N` |  | versus_survival.inc:7652, versus_survival.inc:11869 | (F9N2) the pacts, the banners |
| `TT_VS_OLDF9O` |  | versus_survival.inc:3600 |  |
| `TT_VS_OLDF9P` |  | versus_survival.inc:11787 |  |
| `TT_VS_OLDF9Q` |  | versus_survival.inc:2588, versus_survival.inc:2599 | (SVPACE) from the 3rd wave, each 10; said once a wave |
| `TT_VS_OLDF9R` |  | versus_survival.inc:1721, versus_survival.inc:1879 | (F9R) |
| `TT_VS_OLDF9S` |  | versus_survival.inc:1727 | if (k == SV9_BLESS) { /* (F9S) late, and something left to give |
| `TT_VS_OLDF9T` |  | versus_survival.inc:1724, versus_survival.inc:6974 | if (k == SV9_FAIR) /* (F9T) the box for sale, from the 3rd wave, one fair at a time |
| `TT_VS_OLDF9U` |  | versus_survival.inc:7818 | (F9U) the Phial of Galadriel (Cold War's field upgrade): player 1's kills fill it, D-pad down spends it |
| `TT_VS_OLDF9V` |  | versus_survival.inc:9104 | (F9V) the Shield of Rohan (Black Ops' buildable): three pieces from elites and bosses, then a shield that soaks blows |
| `TT_VS_OLDF9W` |  | versus_survival.inc:9273 | (F9W) the sapper of Isengard (Helm's Deep's bomb; Black Ops' exploding zombie): kill him far off, or he goes off by you |
| `TT_VS_OLDF9X` |  | versus_survival.inc:7871 | (F9X) the Ents' elixirs (Black Ops' GobbleGum): one every 3 waves from the 4th, D-pad left drinks it |
| `TT_VS_OLDF9Y` |  | versus_survival.inc:7925 | (F9Y) the last breath: a deadly blow leaves 1, then 3 s untouched and 30 % back; once in 2 waves a hero, from the 3rd |
| `TT_VS_OLDF9Z` |  | versus_survival.inc:7959 | (F9Z) where a blow came from: a red mark at the side of the screen, the orc out of sight |
| `TT_VS_OLDFALL` |  | twotowers_manual.c:10027, twotowers_manual.c:10034 | (landed lower, not falling still: his new ground becomes |
| `TT_VS_OLDFFACOL` |  | twotowers_manual.c:21595 |  |
| `TT_VS_OLDFFASPOT` |  | twotowers_manual.c:10548 | (2.1) one of the level's points |
| `TT_VS_OLDFIN1` |  | versus_survival.inc:3448 | (FIN1) the status line lost its tail (a word that does not fit is not drawn): wider, then two lines |
| `TT_VS_OLDFIN10A` |  | versus_arena.inc:66 | { extern int tt_vs_conquest(void); /* (FIN10A) Amon Hen's Conquest: the whole river walk, not the duel ring (its fence pulled P1 back), as the old .bat's empty folder; TT_VS_OLDFIN10A=1 |
| `TT_VS_OLDFIN10B` |  | versus_conquest_b48_nav.inc:704 | (F1Y) 15 u from the heroes; a wider ring when the first has none |
| `TT_VS_OLDFIN10C` |  | versus_conquest.inc:3384 | (FIN10C) each base on the battlefield's walk: the Courtyard's Rohan base sat cut off on the keep, so P1 and the allies came back where nobody can play; TT_VS_OLDFIN10C=1 |
| `TT_VS_OLDFIN10D` |  | versus_conquest_b48_nav.inc:419 | { extern int tt_cqx_soldier(uint32_t e); /* (G5) Rohan's own men made: no orc turns |
| `TT_VS_OLDFIN10E` |  | versus_conquest.inc:6993 | { /* (FIN10E) one hunter at a quiet heat left the rest of the army on its points, "the orcs stand dumb and never come for * you": two at least, a third with 10 or more of them about, and from 90 u; TT_VS_OLDFIN10E=1 |
| `TT_VS_OLDFIN10F` |  | versus_conquest.inc:6541 | (FIN10F) a villain player 1 kept the heroes' role 1, and |
| `TT_VS_OLDFIN10G` |  | versus_conquest.inc:7016 | (FIN10G) Amon Hen is wide: nobody of theirs within reach and he walked alone the |
| `TT_VS_OLDFIN10H` |  | versus_conquest.inc:6938, versus_conquest.inc:7039 | static uint32_t rw; /* (FIN10H) the walkers keep walking between the picks |
| `TT_VS_OLDFIN10I` |  | versus_conquest.inc:6947, versus_conquest.inc:6975 | if (pt &lt; 0) { /* (FIN10I) the engine's chase stops a hunter 10-15 u short of player 1 (Amon Hen: one stood at * 14.6 u for a minute, never swinging); no gain in 2 s, he steps right up, then the attack again |
| `TT_VS_OLDFIN10J` |  | versus_conquest.inc:6948, versus_conquest.inc:6982 | (FIN10J) a wall between: the route again, to 10 u |
| `TT_VS_OLDFIN10K` |  | versus_conquest.inc:6626, versus_conquest.inc:6643 | (FIN10K) no target at all is no fight: Breached Wall, one stood 70 s at 23.9 u with the target 0, left as busy |
| `TT_VS_OLDFIN10L` |  | versus_conquest.inc:6980, versus_conquest.inc:7073 | (FIN10L) cq7h_route leaves p as it is one node short of the point |
| `TT_VS_OLDFIN11R` |  | versus_conquest.inc:3447 | (FIN11R) |
| `TT_VS_OLDFIN11S` |  | versus_conquest.inc:7099 |  |
| `TT_VS_OLDFIN2` |  | versus_survival.inc:7094, versus_survival.inc:7121, versus_sv_bloque3.inc:142 | (FIN2) world labels hide under the health swords strip |
| `TT_VS_OLDFIN3` |  | versus_survival.inc:1428 |  |
| `TT_VS_OLDFIN4` |  | versus_survival.inc:3500 | if (!getenv("TT_VS_OLDSVNOTEW") && n4 * 10 + 20 &lt;= 300) { /* (SVNOTEW) bots L8: the 340-wide box ran over P1's arrows * with a short line ("P1 REANIMADO POR P2"): as wide as its text, centred |
| `TT_VS_OLDFIN5` |  | versus_conquest.inc:9631 |  |
| `TT_VS_OLDFIN6` |  | versus_conquest.inc:8900, versus_conquest.inc:11008, versus_survival.inc:11866 (+2) | (FIN6) too wide for the line: drop the title |
| `TT_VS_OLDFIN7` |  | versus_survival.inc:3449, versus_survival.inc:3606, versus_survival.inc:9045 | (FIN7) 11 px a letter |
| `TT_VS_OLDFIN8` |  | versus_conquest.inc:4395, versus_conquest.inc:4437, versus_conquest.inc:4653 (+3) | (FIN8) the corners' gauges, also when moved down |
| `TT_VS_OLDFIN9` |  | options.c:1183 | (FIN9) simple Conquest's menu: only the side (no hero grid) -- P1 that side's soldier, ascending to its hero. TT_VS_OLDFIN9: the grid |
| `TT_VS_OLDFLOOR` |  | twotowers_manual.c:20502, twotowers_manual.c:20517, twotowers_manual.c:20520 | (2.1: standing still |
| `TT_VS_OLDG1` | new | twotowers_manual.c:20668 |  |
| `TT_VS_OLDG2A` | new | versus_conquest.inc:3306, versus_conquest.inc:6373 | (G2A) the Breached Wall's bases inside the play (Gumpolas, 2.0.4): |
| `TT_VS_OLDG2B` | new | versus_conquest.inc:6382 |  |
| `TT_VS_OLDG2C` | new | versus_conquest.inc:6403 |  |
| `TT_VS_OLDG3A` | new | versus_conquest.inc:1762, versus_conquest.inc:1778, versus_conquest_b48_nav.inc:184 (+2) | (A9AR) a real blow clears the clock before the bonus filters below can hide or zero it |
| `TT_VS_OLDG3B` | new | twotowers_manual.c:6117 | (G3B) the archers one kind: the Hornburg's yard (11) names them orcArcher#, orcArcherObj#, orcArcher11s -- three kinds, so 6 of Isengard's 10 were archers (E0 census, e0_cqr11) |
| `TT_VS_OLDG3C` | new | versus_ia_nativa.inc:51 | (G3C) ammo alone is not a bow: Amon Hen's Uruk-hai (and the Rohan copies of Uruk01) |
| `TT_VS_OLDG4A` | new | versus_conquest.inc:9941 |  |
| `TT_VS_OLDG4B` | new | versus_conquest.inc:9942, versus_conquest.inc:9950 | (G4B) the Deeping Wall's "elf" was variableFellowObj, the fellow the player |
| `TT_VS_OLDG5` | new | heroes.c:5469, twotowers_manual.c:6440, versus_conquest_b48_nav.inc:418 | (G5) the Breached Wall's Rohan men (either side for P1) |
| `TT_VS_OLDG5B` | new | versus_conquest.inc:6142 | (G5B) the Breached Wall's G5 men: copies of a level orc that |
| `TT_VS_OLDG7B` | new | versus_conquest.inc:2377 |  |
| `TT_VS_OLDG7Q` | new | versus_survival.inc:4564 | (G7Q) "15 s without a kill" only in the wave's tail (a third left, 4 at least): the long bot runs had it in the * middle of a wave of captains (22 left, two heroes swamped, no kill) -- then every orc within 30 u swung at once, * no turn-taking, and both heroe… |
| `TT_VS_OLDG7R` | new | versus_conquest.inc:2403 | if (!cq_soldier(e, 0)) { /* (G7R) one already dead when first seen (the Breached Wall with P1 of Isengard: the opening blast kills 5 before the battle starts, cqi10) was never on the roster, so never came back |
| `TT_VS_OLDG7S` | new | versus_survival.inc:4558 | (G7S) the wave's tail: the last 3, or 15 s without a kill -&gt; whoever is within 30 u walks in and swings, no turn-taking |
| `TT_VS_OLDG8C` | new | versus_g8.inc:70 |  |
| `TT_VS_OLDG8D` | new | versus_survival.inc:3768, versus_survival.inc:3871, versus_survival.inc:4243 (+1) | if (svhd_on()) pat = wv &gt;= 11 ? 1200u : 5000u - 380u * (uint32_t)(wv - 1); /* (SVHARD) |
| `TT_VS_OLDG8G` | new | twotowers_manual.c:16969 |  |
| `TT_VS_OLDG8P` | new | versus_g8.inc:77 |  |
| `TT_VS_OLDG8P2` | new | versus_g8.inc:358 | (G8P2) players 2-4: slot p-1's actor (Conquest co-op has up to 4; it stopped at 2, so player 3 stayed at 50 %) |
| `TT_VS_OLDG8R` | new | versus_g8.inc:89 |  |
| `TT_VS_OLDGALHOVER` |  | options.c:2505 | (2.0.4) the arenas' pictures open (the Arena row chosen): passing over the other rows on the way to them leaves them open -- * the rows between closed them and the heroes' grid came back under the pointer, a click there chose a hero (a playtest: the * arena s… |
| `TT_VS_OLDGLOWRESET` | new | twotowers_manual.c:19020 | (jefes22 GLOWRESET) the Perfect glow's nodes (0x43B240/244/25C/260, 0x43B3DA) are the last level's objects: a |
| `TT_VS_OLDGRAVBACK` | new | versus_gravity.inc:8 | GRAVBACK (2026-12-22): every character that moves is on one of the game's lists (the object at [0x49E8D8], run once a * frame by 0x000C79B0), and only the ones on it fall, land and follow the ground (0x000B9530). OnSpawn (0x80E50 -&gt; * 0xB8E40) puts him there;… |
| `TT_VS_OLDGRAVCATCH` | new | versus_gravity.inc:90 |  |
| `TT_VS_OLDGRAVHOLD` | new | versus_gravity.inc:91 |  |
| `TT_VS_OLDGRID` |  | options.c:1462 | static int vg_list(int *out) { int h, n = 0; for (h = 0; h &lt; VS_NHERO; h++) if (vs_hero_mode_ok(1, h)) out[n++] = h; return n; } /* (the mode's heroes; block 8: the other side's dimmed) |
| `TT_VS_OLDGRIDNAMES` |  | options.c:1812, options.c:1826 | (B16) |
| `TT_VS_OLDHOLESPAWN` |  | versus_conquest.inc:3306, versus_conquest.inc:3586 | (G2A) the Breached Wall's bases inside the play (Gumpolas, 2.0.4): |
| `TT_VS_OLDI18NMODES` | new | lang.c:487 |  |
| `TT_VS_OLDIA1` |  | versus_conquest.inc:5754, versus_conquest_b48_nav.inc:37, versus_ia_nativa.inc:109 | (IA1) every Conquest, not only the simple one |
| `TT_VS_OLDIA2` |  | versus_ia_nativa.inc:167, versus_ia_nativa.inc:181, versus_ia_nativa.inc:221 | ia6_tick(now); /* (IA6) |
| `TT_VS_OLDIA3` |  | versus_conquest_b48_nav.inc:77, versus_conquest_b48_nav.inc:99, versus_conquest_b48_nav.inc:110 |  |
| `TT_VS_OLDIA4` |  | versus_ia_nativa.inc:48 |  |
| `TT_VS_OLDIA5` |  | versus_conquest_b48_nav.inc:135 |  |
| `TT_VS_OLDIA6` |  | versus_ia_nativa.inc:250 |  |
| `TT_VS_OLDIA7` |  | versus_conquest_b48_nav.inc:178, versus_conquest_b48_nav.inc:272 | (IA7) |
| `TT_VS_OLDIA8` |  | versus_conquest_b48_nav.inc:259, versus_ia_nativa.inc:297 | (IA8) |
| `TT_VS_OLDJF1` | new | versus_jefes.inc:114 |  |
| `TT_VS_OLDJF2` | new | versus_jefes.inc:388 |  |
| `TT_VS_OLDJF2PICK` | new | versus_jefes.inc:558 |  |
| `TT_VS_OLDJF3` | new | versus_cqboss.inc:499 |  |
| `TT_VS_OLDJF3K` | new | versus_jefes.inc:674, versus_jefes.inc:701 | (JF3K) only back to standing / walking / running: a blow's reaction that had taken his roar (slot 172 in the * long bot run) played again from its start stood still at 35 ms for two minutes, sliding, never hit |
| `TT_VS_OLDJF3N` | new | versus_jefes.inc:455, versus_jefes.inc:545, versus_jefes.inc:678 (+3) | jf2_stolen = (int)MEM32(jf1_inst + 0x248u); /* (JF3) what he was doing (standing, walking): back to it after |
| `TT_VS_OLDJF3STUCK` | new | versus_jefes.inc:667 |  |
| `TT_VS_OLDJFAGGR` | new | versus_cqboss.inc:128, versus_jefes.inc:424, versus_jefes.inc:437 (+3) |  |
| `TT_VS_OLDJFAGGR2` | new | versus_jefes.inc:426, versus_jefes.inc:753 | (JFAGGR2, jefes24) every 0.8 s, was 1.15 |
| `TT_VS_OLDJFCLOCK` | new | versus_jefes.inc:497 |  |
| `TT_VS_OLDJFCOUNTER` | new | versus_jefes.inc:849 |  |
| `TT_VS_OLDJFGUARDBREAK` | new | versus_jefes.inc:824, versus_sv_bo2.inc:122 | (JFGUARDBREAK) 5 blows, blocked ones too (svcl_apply) |
| `TT_VS_OLDJFIDLE` | new | versus_jefes.inc:475 | (JFIDLE, jefes30, COMMON) jefes23's Survival log: of 120 one-second looks at Lurtz in his 132 s fight, 22 in slot 74 (a stance * transition) and 13 in slot 110 (a tired slump), most 4.5-12 u from P1 -- and both the forced blow (SVBOSSATK) and the attack * ord… |
| `TT_VS_OLDJFLVL` | new | versus_jefes.inc:177 | static void jfpre_forget(void); /* (JFPREARM) |
| `TT_VS_OLDJFNATATK` | new | versus_jefes.inc:272, versus_jefes.inc:319 | (jefes23 JFNATATK) his own attacks, not ours: |
| `TT_VS_OLDJFPREARM` | new | versus_jefes.inc:380 |  |
| `TT_VS_OLDJFRATK` | new | versus_jefes.inc:524 |  |
| `TT_VS_OLDJFRATK2` | new | versus_jefes.inc:525 |  |
| `TT_VS_OLDJFRATK3` | new | versus_jefes.inc:526 | (JFRATK3, jf4o) any |
| `TT_VS_OLDJFSTOLEN` | new | versus_jefes.inc:678 | (JFSTOLEN, jf4o) a blow reaction had taken it: standing left the game's AI waiting for that reaction's end * (40 s, jefes7). With JF3N (end/loop flags cleared) it is played again from its start, one-shot; the * frozen-at-35-ms case of JF3K came from the old e… |
| `TT_VS_OLDJFTELL` | new | versus_jefes.inc:776 |  |
| `TT_VS_OLDJFVARY` | new | versus_jefes.inc:570 |  |
| `TT_VS_OLDJFVARY2` | new | versus_jefes.inc:580 |  |
| `TT_VS_OLDJFVARYBODY` | new | versus_jefes.inc:591 | (JFVARYBODY, J36 2026-12-21) the pool above is Lurtz's (by his clips), but every boss body took it: the Westfold * captain (UrukHaiMelee_Moe, body urukhai) had 2 of 3 of his 41/43 blows turned into his slot 69 = "Bloqueo o impacto en * guardia" (a parry, A2 U… |
| `TT_VS_OLDJIGGLE` |  | twotowers_manual.c:9632 | { /* (2.0.4) at most 30 times a second: a step every frame at a high frame rate was a quick slide to and fro, and a hero * standing in a long move (the kill move's thrust) went skating off with it (a playtest at an unlocked frame rate, Weathertop). * TT_VS_OL… |
| `TT_VS_OLDJUDGE` |  | twotowers_manual.c:9132 | (1.9.9) judged on every arena, not only where the game's own contact never lands: that contact needs the blade to * sweep through the other, so a blow from the side or behind -- or on Frodo, small and close -- often missed (a playtest: * "only if their oppone… |
| `TT_VS_OLDLG1` | new | versus_survival.inc:4531 | { extern int tt_sv_horde(void); if (!getenv("TT_VS_OLDC34F") && tt_sv_horde()) { /* (C34F) the horde: more at once |
| `TT_VS_OLDLG2` | new | versus_survival.inc:4908 | (LG2) by the wave: the long bot runs had all 64 up in wave 1 (12 kills |
| `TT_VS_OLDMENU206` | new | menu_modes.inc:18 |  |
| `TT_VS_OLDMENUCOL` |  | options.c:1406 | (the match's own red and orange, to the shade) |
| `TT_VS_OLDMODELCENTRE` |  | twotowers_manual.c:9921, twotowers_manual.c:9951 | (2.0.4) every character's: the enemies were gone too |
| `TT_VS_OLDNOBOW` |  | versus_ai5.inc:241 | (2.0.4: 5 s -- at him with the blade between, not arrow after arrow) |
| `TT_VS_OLDNPC` | new | options.c:946 | (NPC1) rollback: no playable extras |
| `TT_VS_OLDORDSTALE` | new | versus_survival.inc:2223 |  |
| `TT_VS_OLDP34` |  | twotowers_manual.c:20975, versus_arrow.inc:111 | (2.0.4: player 3 or 4 hit by an arrow, as by a blow) |
| `TT_VS_OLDPLACE` |  | twotowers_manual.c:9690 | tt_gcall(0x000865D0u, a, 3, a3); /* (the character's SetPosition) |
| `TT_VS_OLDPORT` | new | heroes.c:10265 |  |
| `TT_VS_OLDPXPAIRS` |  | heroes.c:6994 | (2.0.4 hotfix) players 3 and 4 of their own while player 2 is player 1's copy (players 1 and 2 the shield orc, 3 and 4 * Eomer: 3 and 4 came in as the shield orc, a playtest). The co-op's machinery that builds their twins wears s_slot_pairs, * filled only whe… |
| `TT_VS_OLDRESPAWN` |  | twotowers_manual.c:10696 | (1.9.9) he was down: back at one of the level's own points, on its main ground |
| `TT_VS_OLDRESPAWNOK` | new | versus_respawn.inc:9 | floor a hero can reach, and does a body fit. Until now each chooser had its own tests and none asked the heroes' floor of the * Blender export (versus_zona.inc, only the pulls did) nor for room round the body: soldiers and orcs came up past the map's * edge,… |
| `TT_VS_OLDRETURN` |  | menus.c:1773 | (2.0.4) the mode chosen here, as tt_mm_input does for a press on it (the game left as for Options, item 2), and the * press given on item 2 itself: the menu's item was set to Versus' (5) each poll, and a press the game read before * tt_mm_input turned it into… |
| `TT_VS_OLDREV1` |  | versus_conquest.inc:1838, versus_survival.inc:1045 |  |
| `TT_VS_OLDREV2B` |  | versus_conquest.inc:7259, versus_conquest.inc:7261 | static const uint32_t rv2_in[2][3] = { { 11u, 5u, 30u }, { 30u, 5u, 11u } }; /* (REV2B) the ways out, in turn |
| `TT_VS_OLDREV3A` |  | twotowers_manual.c:5689 | (REV3A) no bow: no aiming stance (the M / T pose, turning on the spot) |
| `TT_VS_OLDREV3C` |  | twotowers_manual.c:11291, versus_conquest.inc:6540 | (B24) the level's own camera, its zones; (REV3C) only on Amon Hen -- elsewhere its planes flipped the stick and hung the eye |
| `TT_VS_OLDREV3D` |  | versus_conquest.inc:3029, versus_conquest.inc:3953, versus_conquest.inc:8096 | (REV3D) |
| `TT_VS_OLDREV3P` |  | twotowers_manual.c:9444, twotowers_manual.c:9460 | (2.0.1: Versus' own most health -- players 3 and 4's records said more, so at full health they "took" it; REV3P: up to twice it -- Conquest's +1/3 upgrade) |
| `TT_VS_OLDREV3S` |  | versus_survival.inc:4912, versus_survival.inc:5161, versus_survival.inc:6095 (+5) | (F4D) 6+3R, at most 24 (+6 with two heroes); (REV3S) 8+4R, 30/36 |
| `TT_VS_OLDREV4A` |  | versus_conquest.inc:4367, versus_conquest.inc:4371 |  |
| `TT_VS_OLDREV4F` |  | versus_conquest.inc:7275 | static uint32_t rev4g_low; static float rev4g_d0[2]; static int rev4g_turned; /* (REV4G) the stick's first way, turned since |
| `TT_VS_OLDREV4G` |  | versus_conquest.inc:7279, versus_conquest.inc:7298 | (REV4G) let go a moment: flicked through the middle |
| `TT_VS_OLDREV4H` |  | twotowers_manual.c:13772, versus_conquest.inc:4633, versus_conquest.inc:9579 (+1) | (REV4H) the whole box: a label crossing the exclusion box is pulled apart by the widescreen grouping |
| `TT_VS_OLDREV4I` |  | twotowers_manual.c:13025, twotowers_manual.c:13031 | { int j = 0; for (i = 0; t[i] && i &lt; 40; i++) { uint16_t c = n ? u[i] : (uint8_t)t[i]; /* (REV4I) no '%' |
| `TT_VS_OLDREV4J` |  | twotowers_manual.c:13764 | (REV4J) a long notice: its end was lost past ~38 letters |
| `TT_VS_OLDREV4K` |  | versus_ui10.inc:99 | (REV4K) too long for the big letters: the rest in the small line |
| `TT_VS_OLDREV4L` |  | versus_conquest.inc:4473, versus_conquest.inc:4557, versus_conquest.inc:4701 | (REV4L) half the box each: FELLOWSHIP did not fit 105 and was not drawn |
| `TT_VS_OLDREV4M` |  | versus_survival.inc:9044 | (REV4M) its seconds did not fit 300 |
| `TT_VS_OLDREV4N` |  | versus_conquest.inc:8302, versus_conquest.inc:9857 |  |
| `TT_VS_OLDREV4O` |  | versus_survival.inc:3445, versus_survival.inc:8265 | (REV4O) its last word did not fit |
| `TT_VS_OLDROHANSEC` |  | twotowers_manual.c:12316 | (2.0.0: Westfold too -- its lost ground and player 1 were the heroes set under the ground, vs_place now) |
| `TT_VS_OLDROWHIT` |  | options.c:2498 | (2.0.4) the row's box on its words: they sit 16 below the row's top |
| `TT_VS_OLDRUTA` | new | versus_ruta.inc:31 |  |
| `TT_VS_OLDRUTA2` | new | versus_ruta.inc:37 |  |
| `TT_VS_OLDSAMEHERO` |  | heroes.c:5748, heroes.c:5761 | extern int tt_vs_on(void); /* (2.0.4) not in Versus: there the same hero for everyone is a choice (a playtest: Aragorn chosen for all four * in a free-for-all, the others came in as Legolas, Gimli and Isildur) -- players 3 and 4 of their own come by vsx_decid… |
| `TT_VS_OLDSIDE` |  | twotowers_manual.c:10560 |  |
| `TT_VS_OLDSITE2` | new | versus_survival.inc:5556, versus_survival.inc:5970 | (SITE2) 6 s each: one orc every 6 s |
| `TT_VS_OLDSOLOZOOM` |  | twotowers_manual.c:17465 | (2.0.4) Survival alone (P2 benched far off) and Conquest (P2 the CPU's rival hero): no partner |
| `TT_VS_OLDSPAWNSCORE` | new | versus_svspawn.inc:11 |  |
| `TT_VS_OLDSPREAD` |  | twotowers_manual.c:21476 |  |
| `TT_VS_OLDSTABGUARD` |  | twotowers_manual.c:9026 | (2.0.4: no stab guard then, nor its banner -- the thrust only misses: a |
| `TT_VS_OLDSTABWHO` |  | twotowers_manual.c:9001 | (2.0.4) the thrust known by the hit itself: its kind (+0x18, 6 the kill move) and its source (the |
| `TT_VS_OLDSTRIP` | new | twotowers_manual.c:10587, twotowers_manual.c:10591 | static int sw = -1; /* bit 0 TT_VS_OLDSTRIP, bit 1 TT_VS_OLDCQ19S, bit 2 TT_VS_OLDSTRIPC |
| `TT_VS_OLDSTRIPC` | new | twotowers_manual.c:10587 | static int sw = -1; /* bit 0 TT_VS_OLDSTRIP, bit 1 TT_VS_OLDCQ19S, bit 2 TT_VS_OLDSTRIPC |
| `TT_VS_OLDSV12` |  | versus_survival.inc:1590 |  |
| `TT_VS_OLDSV12B` |  | versus_survival.inc:916, versus_survival.inc:919, versus_survival.inc:2002 (+2) | if (tb &gt;= 0) return tb; /* (SV50R) the table says |
| `TT_VS_OLDSV12C` |  | versus_survival.inc:2593 | (SV12C) the reward said, once in 10 s |
| `TT_VS_OLDSV13A` |  | versus_survival.inc:2997, versus_survival.inc:3397, versus_survival.inc:3400 (+1) |  |
| `TT_VS_OLDSV13B` |  | versus_survival.inc:3236 | (SV13B) a boss wave says so, not "CAPITANES" |
| `TT_VS_OLDSV13C` |  | versus_survival.inc:2508 | (SV13C) sv42 already says "JEFE: &lt;name&gt;": one notice, not two |
| `TT_VS_OLDSV13D` |  | versus_sv_bloque3.inc:132 |  |
| `TT_VS_OLDSV13E` |  | versus_survival.inc:738, versus_survival.inc:7072 | (SV13E) "record in sight": a notice that changes nothing, off |
| `TT_VS_OLDSV13F` |  | versus_survival.inc:2002, versus_survival.inc:2079, versus_survival.inc:7917 (+1) | (SV13F) sv_heal halves: 60 = the 30 % the log and report promise |
| `TT_VS_OLDSV13G` |  | versus_survival.inc:2398, versus_survival.inc:2490, versus_survival.inc:10252 | (SV13G) |
| `TT_VS_OLDSV13I` |  | versus_survival.inc:7189 |  |
| `TT_VS_OLDSV50` | new | versus_sv50.inc:43 |  |
| `TT_VS_OLDSV50BOSS` | new | versus_sv50b.inc:20 | static uint32_t svb5_reel[SV_MAXF], svb5_reel_e[SV_MAXF]; /* reeling: until when, who |
| `TT_VS_OLDSV50EYE` | new | versus_sv50r.inc:106 | (SV50EYE) past round 50 the Eye weighs on the heroes too: -1.5 % of their blows a round (half at most), -2 % of the shield of Rohan (30 % left at least); TT_VS_OLDSV50EYE=1 as before |
| `TT_VS_OLDSV50GAP` | new | versus_sv50r.inc:128 |  |
| `TT_VS_OLDSV50WARG` | new | versus_sv50.inc:68 |  |
| `TT_VS_OLDSVAIRSWING` | new | versus_survival.inc:3682 | (SVAIRSWING, 2026-12-21) the J35 bot runs, Amon Hen wave 4 (le_ah): the last two orcs circled the hero 25 s at 5-9 u in the * brain's state 4 (attacking) and no blow landed either way; SVDIR's turns stood at 70 for 30 s, its longest wait 3.7 s against * a pat… |
| `TT_VS_OLDSVAM3` | new | versus_survival.inc:2913, versus_survival.inc:4600, versus_survival.inc:4610 (+2) | (SVAM3) mode 3 = attack, as the campaign's 0xC6010 |
| `TT_VS_OLDSVARMT` | new | versus_sv_bo2.inc:447 | (SVARMT, jf4n) its own switch: was TT_VS_OLDJFLVL |
| `TT_VS_OLDSVBACK` | new | versus_survival.inc:4543 | { /* (SVBACK, 2026-12-21) one standing in the hero's back arc within 3.4 u swings past the turn-taking (one every 2 s a * hero, cap + 1 at most): "esta el enemigo detras tuyo y no se entera". TT_VS_OLDSVBACK=1: off |
| `TT_VS_OLDSVBADPARK` | new | versus_survival.inc:5257 | A boss no put can move (Westfold L8: brought 20 times, walking on 160 u from the heroes): out, * SV13G hands his health to the next captain, as when one falls under the map. TT_VS_OLDSVBADPARK=1: only not waited for |
| `TT_VS_OLDSVBADPUT` | new | versus_survival.inc:5176, versus_survival.inc:6179, versus_survival.inc:6344 (+2) | (SVBADPUT) |
| `TT_VS_OLDSVBAN` | new | versus_survival.inc:5148, versus_survival.inc:5160 |  |
| `TT_VS_OLDSVBITS` | new | versus_survival.inc:6257, versus_survival.inc:6387 | (SVBITS, 2026-12-20) jefes18 video: Lurtz, parked with bits 0 at the |
| `TT_VS_OLDSVBO2` | new | versus_sv_bo2.inc:29 |  |
| `TT_VS_OLDSVBOMB` | new | versus_svbomb.inc:10 |  |
| `TT_VS_OLDSVBOPM` | new | versus_sv_bo2.inc:249, versus_sv_bo2.inc:355 |  |
| `TT_VS_OLDSVBOSSARM` | new | versus_sv_bo2.inc:445 | svcl_frame(e, now); /* (SVBOSSCHIPLATE) |
| `TT_VS_OLDSVBOSSATK` | new | versus_survival.inc:2349 |  |
| `TT_VS_OLDSVBOSSCAP10` | new | versus_sv_bo2.inc:62, versus_sv_bo2.inc:76 | (SVBOSSCAP10, jefes24) 10 %, was 7 |
| `TT_VS_OLDSVBOSSCHIP` | new | versus_sv_bo2.inc:149 |  |
| `TT_VS_OLDSVBOSSCHIP2` | new | versus_sv_bo2.inc:103, versus_sv_bo2.inc:149, versus_sv_bo2.inc:164 | (SVBOSSCHIP2) the last chip kills |
| `TT_VS_OLDSVBOSSCHIPLATE` | new | versus_sv_bo2.inc:159 | (SVBOSSCHIPLATE) decided 150 ms later, in svcl_frame |
| `TT_VS_OLDSVBOSSDRAW` | new | versus_survival.inc:335 | (jefes22 SVBOSSDRAW) the wave's boss is no stray variant: "lurtz/ugluk/sharku" |
| `TT_VS_OLDSVBOSSDROP` | new | versus_svtail.inc:304 |  |
| `TT_VS_OLDSVBOSSDROP2` | new | versus_svtail.inc:311, versus_svtail.inc:312 | (SVBOSSDROP, J35 2026-12-21) the boss still standing when his wave is given up falls with it, by the game's own * damage call. Left standing he came back in the next waves as an ordinary enemy refilled to full (J35 bots, * Aragorn on Amon Hen: Lurtz at 1 poin… |
| `TT_VS_OLDSVBOSSEXEC` | new | versus_sv_bo2.inc:147 |  |
| `TT_VS_OLDSVBOSSFACE` | new | versus_survival.inc:2205 | (SVBOSSFACE, 2026-12-22) jefes40 bots, Lurtz in wave 9 at 24 fps: 126 s of fight, 22 ways in, 1 reached the hero, no blow landed * (the common orcs, at the same 5 u/s, reach him 47 % of the time). Sampled, each swing of his began facing 88-177 degrees off the… |
| `TT_VS_OLDSVBOSSFARBRING` | new | versus_sv_bo2.inc:415 | (SVBOSSFARBRING, J36 2026-12-21) j36_sv_duo wave 6: Lurtz on pathmap 2 (the hero's 10) walked 9 min at 90-130 u, * 'no site ... step20 0' 48 times, the wave 545 s; this branch never tried the tail's bring that the old path * below uses (and that brought him a… |
| `TT_VS_OLDSVBOSSHP` | new | versus_survival.inc:837 |  |
| `TT_VS_OLDSVBOSSHP2` | new | versus_survival.inc:839 | (SVBOSSHP2, jefes24) shorter: 22 blows +5 a boss, at most 50, at least 14 (jefes23: Lurtz |
| `TT_VS_OLDSVBOSSIN` | new | versus_survival.inc:2474, versus_survival.inc:6181, versus_survival.inc:6301 (+2) | (SV50R) the table's boss was let in off sight already |
| `TT_VS_OLDSVBOSSIN2` | new | versus_survival.inc:2477, versus_sv_bo2.inc:309 | if (r19 &lt;= 0) { /* (SVBOSSIN2, Claude 19) no endless wait and no orc in sight carried off: see versus_sv_bo2.inc |
| `TT_VS_OLDSVBOSSKILL` | new | versus_sv_bo2.inc:73 | (SVBO3) the kill move on him (down + R2): 3 % of his health, not |
| `TT_VS_OLDSVBOSSLIVE` | new | versus_survival.inc:2159 | static int jf2_hold; /* (tentative, versus_jefes.inc) his roar / stun |
| `TT_VS_OLDSVBOSSPM` | new | versus_sv_bo2.inc:361, versus_sv_bo2.inc:370, versus_sv_bo2.inc:382 (+2) | { int bo2 = svbo2_on(); /* (SVBO2) past 30 u for 6 s (was 40 / 8), to the nearest hidden site; passive: brought too |
| `TT_VS_OLDSVBOSSREACH` | new | versus_survival.inc:2125, versus_survival.inc:2359 |  |
| `TT_VS_OLDSVBOSSSEAM` | new | versus_sv_bo2.inc:400 | (SVBOSSSEAM, J36 2026-12-21) a seam step that only relabels his pathmap (the game puts the old one back * next frame) reset this clock every second: j36_sv_le_ah's Uruk captain stood 150 s at 16.7 u on pathmap 9 * (hero 11), 'seam step 1' each second, until S… |
| `TT_VS_OLDSVBOSSUP` | new | versus_survival.inc:2524 | (SVBOSSUP, J35 2026-12-21) the game's own finisher |
| `TT_VS_OLDSVBOSSWARP` | new | versus_survival.inc:2175 |  |
| `TT_VS_OLDSVBOTWALL` | new | twotowers_manual.c:5096 | (SVBOTWALL, jf3u) a "wall" at sword's reach was rubble or the slope: it walked round |
| `TT_VS_OLDSVBOW` | new | versus_survival.inc:4333 | static unsigned svbow_n[4]; /* arrived, bolts, forced, bolts within 1.5 s of a forced one |
| `TT_VS_OLDSVBRINGCAP` | new | versus_svtail.inc:198 |  |
| `TT_VS_OLDSVBRINGFAR` | new | versus_svtail.inc:209 | (SVBRINGFAR) and far: the horde's spots 42-101 u off, out of sight, a way to him (not the ring by his face) |
| `TT_VS_OLDSVBWREPEAT` | new | versus_survival.inc:2174 |  |
| `TT_VS_OLDSVCAMBLK` | new | twotowers_manual.c:11374 | (CQ12E02) Conquest: an eye under the ground or behind the slope; (SVCAMBLK, jf3w) Survival too: the level eye behind the Amon Hen ruins walls |
| `TT_VS_OLDSVCAPT` | new | versus_sv_class.inc:49 | (SVCAPT) a captain stands over the Uruks: he came in with less life than one |
| `TT_VS_OLDSVCHARGE` | new | versus_survival.inc:4237 | holds. Now an Uruk (28-state graph) charging a hero from under 9 u, on his level, keeps mode 3 and input 6 every frame until the * blow, while fewer than the director's cap are at that hero (2 + wave, 3 to 10; hard +2, easy -1). TT_VS_OLDSVCHARGE=1: as before… |
| `TT_VS_OLDSVCHARGE2` | new | versus_survival.inc:4242 |  |
| `TT_VS_OLDSVCLASS` | new | versus_sv_class.inc:15 | static int svcl_told; /* the classes already announced this match (bits) |
| `TT_VS_OLDSVCLOSEDNEAR` | new | versus_survival.inc:5217 |  |
| `TT_VS_OLDSVCOMBOS` | new | twotowers_manual.c:3225 |  |
| `TT_VS_OLDSVCONTACT` | new | versus_contact.inc:45 |  |
| `TT_VS_OLDSVDBGUP` | new | versus_svtail.inc:529 | (SVDBGUP, 2026-12-20) video 07-14: BANLOW's low notices (y 352-430, as wide as 600) sat on the lines at 294-444 ("DON - PIEL DE HIERRO" over them): up to 170-305, as co-op's |
| `TT_VS_OLDSVDIR` | new | versus_ia_nativa.inc:112, versus_survival.inc:3707 | (SVDIR) only coming closer counts: circling is moving too |
| `TT_VS_OLDSVDIRREACH` | new | versus_survival.inc:3713, versus_survival.inc:3719, versus_survival.inc:3749 (+4) | static int svdr_real(uint32_t e, uint32_t c) /* (SVDIRREACH) swinging for real: the brain's swing or @FlagAttacking, not state 4 alone |
| `TT_VS_OLDSVFAR` | new | versus_survival.inc:5902 | if (best &gt;= 0 && (bk = svbo2_choose((const float (*)[3])bq, bdv, bn, who)) &gt;= 0) { /* (SVBO2) far off, at random: not the nearest |
| `TT_VS_OLDSVFAST` | new | versus_survival.inc:4390 | (SVFAST) 4 Hz, was 2 |
| `TT_VS_OLDSVFROZEN` | new | versus_survival.inc:10160 | (SVFROZEN, 2026-12-21) jefes31, |
| `TT_VS_OLDSVFROZEN2` | new | versus_survival.inc:10173 | (SVFROZEN2, 2026-12-22) state, pose and life alone also match a healthy orc that circles or waits his turn 5 s: J38, at * 20-30 fps, 15-35 a game were readied, parked in the player's view or had their kill given away, their clips running all * the while. Froz… |
| `TT_VS_OLDSVGHOSTKILL` | new | versus_survival.inc:2550, versus_survival.inc:3111, versus_survival.inc:11503 (+1) | if (boss && svbup_try(e)) return; /* (SVBOSSUP) |
| `TT_VS_OLDSVGR` | new | versus_survival.inc:5002 |  |
| `TT_VS_OLDSVGRDEEP` | new | versus_survival.inc:4963 |  |
| `TT_VS_OLDSVGROUND` | new | versus_survival.inc:5055 |  |
| `TT_VS_OLDSVGRZ` | new | versus_survival.inc:5027 | (SVGRZ) No floor seen, yet standing: the ray misses floors the game itself walks on (Amon Hen solo: 365 orcs * hidden in 22 min, half of them in a fight, all on walkable cells, none falling). Only an orc whose height drops * (more than 4 u between two checks,… |
| `TT_VS_OLDSVHARD` | new | versus_survival.inc:208 | 8-11 on: SVPRESS halved the blows of a hero under attack, 10 orcs at most took turns, SVTHREAT's blows * stopped at x1.5, the base blow grew by 4 a wave past 20. Waves 1-3 stay near what they were; from there on nothing levels off: * - SVPRESS's cut fades: ha… |
| `TT_VS_OLDSVHOG` | new | versus_survival.inc:3847 | (SVHOG, 2026-12-22) the turn goes to the longest-waiting orc within 9 u, but only svai_step hands turns out, and the hunt skips it * for an archer who shoots from where he stands (SVBOW) and for an orc on his way to a seam (SVPMX). Such a one never took his *… |
| `TT_VS_OLDSVHOVER` | new | versus_survival.inc:4405 | if (!sv_standing(e) \|\| (coop_is_lurtz(e) && !(svlz_is(e) && e == sv_boss_e)) \|\| (!sv_oldhunt25() && e == sv_boss_e && (!svbo2_on() \|\| sv42_boss_on()))) { sv_f[i].stall_t = 0; sv_chase25[i].e = 0; svpmx_mt[i] = 0; svpmx_t0[i] = 0; continue; } /* (SVPMX) a park… |
| `TT_VS_OLDSVHUD2` | new | versus_survival.inc:2963 |  |
| `TT_VS_OLDSVHUD5` | new | versus_svhud5.inc:14 |  |
| `TT_VS_OLDSVJUMP` | new | versus_survival.inc:10127 | (SVJUMP, from Conquest's CQ2J) a foe that jumps 15 u+ in one tick (a native revive |
| `TT_VS_OLDSVLAST` | new | versus_survival.inc:11457 | (SVLAST, 2026-12-21) one orc left: fetched from |
| `TT_VS_OLDSVLEFTBOSS` | new | versus_survival.inc:9648 |  |
| `TT_VS_OLDSVLEN` | new | versus_survival.inc:2664 | (SVLEN, 2026-12-22) past wave 10 +2 orcs a wave (was +6): wave 30 had 126 alone, 30 waves over 3 h; health and * blows keep climbing. TT_VS_OLDSVLEN=1: as before. Log [SVLEN] |
| `TT_VS_OLDSVLOGTHR` | new | versus_survival.inc:5918 | { /* (SVLOGTHR, jefes25) with no valid site this line came three times a frame (701 of 738 in jefes23's log, the * Lurtz fight): one in 100 then. TT_VS_OLDSVLOGTHR=1: every one |
| `TT_VS_OLDSVLONG` | new | versus_survival.inc:11725 | (SVLONG, J38 2026-12-21) the cap cut nearly every round of the bots' games, wave 13 from 50 kills to 12 at * 160 s with orcs still falling, and "QUEDAN" fell from 22 to 3 at once. Now it grows with the kills wanted (40 s + 4.5 s * each), waits while a kill is… |
| `TT_VS_OLDSVLULL` | new | versus_survival.inc:5945 |  |
| `TT_VS_OLDSVLUNGE` | new | versus_survival.inc:3749 | - a frame with no time passed is no failure; * - from up to 9 u (it was 7: 7-9 u was one more walk order), with the time that way takes at 5 u/s plus 0.4 s; * - the brain is told too (the attack edge 0x14: its charge, state 4), so he runs instead of sliding,… |
| `TT_VS_OLDSVLURTZ` | new | twotowers_manual.c:6146, versus_survival.inc:2409 | (SVLURTZ) the boss of Amon Hen |
| `TT_VS_OLDSVMARK2` | new | versus_conquest.inc:4733, versus_conquest.inc:4736, versus_cqboss.inc:405 (+1) | cq9q_edge(tmpl); /* (CQ9Q) the points out of sight |
| `TT_VS_OLDSVMARKLOW` | new | versus_svtail.inc:449 | (SVMARKLOW, 2026-12-20) video 07-14: pinned at the bottom (boss below or off the side) the mark sat in BANLOW's notice band (y 342-452); and on SVDBG's lines at the right |
| `TT_VS_OLDSVMARKTOP` | new | versus_svtail.inc:447 | { /* (SVMARKTOP) solo, the wave's line (and its second line) sits under the bar: bots L8 had JEFE on "FURIA 4" |
| `TT_VS_OLDSVNEAR` | new | versus_survival.inc:4454 |  |
| `TT_VS_OLDSVNEARBRING` | new | versus_svtail.inc:103 | (SVNEARBRING, 2026-12-21) jefes34's log: of 32 "passive orc" brings, 17 left the orc FARTHER from his hero * than before (20 -&gt; 94 u, 25 -&gt; 77, 26 -&gt; 69): SVBRINGFAR turns svbo2_near off inside every bring, so sv26_spot26 picks the * horde's spots 42-101 u of… |
| `TT_VS_OLDSVNEARBRING2` | new | versus_svtail.inc:150 | (SVNEARBRING2, 2026-12-21) jefes35's bots (Gimli, Amon Hen): SVNEARBRING refused an orc on another pathmap * than his hero's: Uruk01 set down on the ledge at 55 -78 (pathmap 12, the hero on 9) stood 16-22 u off, so only the 16 u * ring was "nearer", hidden sp… |
| `TT_VS_OLDSVNEARKEEP` | new | versus_survival.inc:5226 | (SVNEARKEEP, 2026-12-22) the J39 bot hour: 47 live orcs parked 'standoff' 9 u off the hero on average, every one behind the * camera: the orc at your back was gone. Within 15 u an unseen orc is now brought in like a seen one (sv_f4m_step, over checked * groun… |
| `TT_VS_OLDSVNOFULLHP` | new | versus_survival.inc:3212, versus_survival.inc:11509 |  |
| `TT_VS_OLDSVNOTEW` | new | versus_survival.inc:3497 | (SVNOTEW) bots L8: the 340-wide box ran over P1's arrows |
| `TT_VS_OLDSVPACE` | new | versus_g8.inc:300, versus_survival.inc:922 | (SVPACE) the run's pace: few gifts and few words in the first waves, more as they climb (Black Ops: a few drops a round, the strong ones later; Gears' Horde: the bonus waves later; Halo's Firefight: one thing at a time). TT_VS_OLDSVPACE=1: as before |
| `TT_VS_OLDSVPAY` | new | versus_survival.inc:787 | (SVPAY, jefes28) the shop was useless (jefes23 log: wave 2, 21 kills and points for 1; wave 3, 32 kills and points * for 1): the shop's points came only from the native experience, which most kills never give, and the wave bonus went * to the score alone. Now… |
| `TT_VS_OLDSVPMFLOOR` | new | versus_sv_bo2.inc:222 | kills in 221 s, wave 6 352 s): the hero up on the rock at 100 -103 (z 11, pathmap 11) and the orcs at its foot, 10 u lower, * inside the rock's grid on the map. SVBO2's join (and SVPMX's (a)) gave them the rock's map every 1.7 s; the engine cannot * walk them… |
| `TT_VS_OLDSVPMJ` | new | versus_svtail.inc:28 | (SVPMJ) a brought orc / the boss takes the hero's pathmap when his spot lies on it: else he walks back into his own (L6 coop * Amon Hen: the captain on pathmap 2, the heroes on 9/10, brought by them 26 times in 3 min, each time back to 90 -65, the wave * 404… |
| `TT_VS_OLDSVPMX` | new | versus_survival.inc:3934 | (sub_00056260: 0.9 against 1.0, 0.0 when he has none). jefes10's log: of 137 "still passive" checks, 104 had the orc on * another map than the hero (37.5 u off on average, 79 walking away), 33 on the same (12.7 u). Amon Hen's survival ground is * four maps (1… |
| `TT_VS_OLDSVPMXFAR` | new | versus_survival.inc:4188 | (SVPMXFAR, jefes27) none within 48 u: within 128 u (coarser). jefes23's log (SV Amon Hen, 5 waves): no seam 276 * against 53 brings -- an orc in sight of the hero (no bring) with no seam near him stood on his own map: "los enemigos * no te persiguen si estas… |
| `TT_VS_OLDSVPRESS` | new | versus_survival.inc:1090 | d *= sv10l_foe_mult(); /* (F10L) the horn sounded |
| `TT_VS_OLDSVPROF` | new | versus_survival.inc:236 |  |
| `TT_VS_OLDSVPULLEDGE` | new | versus_survival.inc:1485 | (seen kept: no pull till floor again) |
| `TT_VS_OLDSVPULLHOLE` | new | versus_survival.inc:1478 | (SVPULLHOLE) ...unless the floor is seen where he stands and not where he would go: an edge, a hole (Westfold: 36 * of 53 orcs that fell through the world had just been pulled there). Where the ray sees no floor at either spot the * ray is blind there (Amon H… |
| `TT_VS_OLDSVPUTNAT` | new | versus_survival.inc:1246 |  |
| `TT_VS_OLDSVREACT` | new | versus_survival.inc:4487, versus_survival.inc:4575 | if (MEM32(c + 0x98) != want) engage = 1; /* (0x53AE0 would hide the change from the brain) |
| `TT_VS_OLDSVROCK` | new | versus_survival.inc:4011 |  |
| `TT_VS_OLDSVROHAN` | new | versus_survival.inc:4824 | static int svrohan_on(void) /* (SVROHAN) 16ROHAN1 Survival by five phases; TT_VS_OLDSVROHAN=1: the old free arena |
| `TT_VS_OLDSVROLE` | new | versus_sv50r.inc:176, versus_svrole.inc:13 | (SVROLE) three with bows at once, four from round 31; 15 s without a kill: as many as come |
| `TT_VS_OLDSVSEEDS` | new | versus_survival.inc:5451, versus_survival.inc:5451 |  |
| `TT_VS_OLDSVSEEDZ` | new | versus_survival.inc:5541 |  |
| `TT_VS_OLDSVSEEDZ2` | new | versus_survival.inc:5556 | (SITE2) 6 s each: one orc every 6 s |
| `TT_VS_OLDSVSEENPARK` | new | versus_survival.inc:5237, versus_survival.inc:5243 |  |
| `TT_VS_OLDSVSETTLE` | new | versus_survival.inc:4938 | (SVSETTLE, 2026-12-20; from the CQ session's CQGND) vs_set_position leaves an actor at floor + 1.2 u (TT_VS_PLACEUP: a hero drops it, * an orc does not, he walks on floating at that height): the game's SetPosition at z itself, and every copy of his place |
| `TT_VS_OLDSVSHOP2` | new | versus_survival.inc:6611 | static uint32_t svshop2_buy_t; /* (SVSHOP2) the last buy press: its answer is shown for a moment, then the shop again |
| `TT_VS_OLDSVSHOP3` | new | versus_survival.inc:6618 | (SVSHOP3, jefes25) the jefes23 playtest ("la tienda no vale para nada", log: "press 6" = A and the stick down in one frame, * so the row moved before the buy; BACK pressed again and again: the open shop was one line among the notices): * a buy press moves no… |
| `TT_VS_OLDSVSHOP4` | new | versus_survival.inc:9455 |  |
| `TT_VS_OLDSVSHOPLOG` | new | versus_survival.inc:9499 | (jefes23 SVSHOPLOG) every press in the shop: jefes22 showed it open twice |
| `TT_VS_OLDSVSHOPRAW` | new | menus.c:3223 | (SVSHOPRAW, jefes42) the stamp is `tick \| 1`: on an even tick it was 1 ms ahead, the unsigned age huge and the read refused, so the shop saw the * held-back pad (nothing pressed) and one tick later the same press again: BACK opened and closed the shop, one A… |
| `TT_VS_OLDSVSPLIT` | new | versus_survival.inc:4396 | (SVSPLIT, 2026-12-21) "que te persigan en este modo todos los enemigos o a x jugador si hay 2 jugadores": two heroes, and * all the orcs went at the nearer -- the other hero stood alone. The orcs a hero has now (the chase table) weigh on him: past * an even s… |
| `TT_VS_OLDSVSPOTREACH` | new | versus_survival.inc:5995 | (SVSPOTREACH, jf4s) not where his map's |
| `TT_VS_OLDSVSPREAD` | new | versus_svtail.inc:113, versus_svtail.inc:138 | if (svsp_taken(q)) { if (!have) { memcpy(spare, q, sizeof spare); have = 1; } continue; } /* (SVSPREAD) |
| `TT_VS_OLDSVSTATES` | new | versus_svstates.inc:20 |  |
| `TT_VS_OLDSVSTAY` | new | versus_survival.inc:6578, versus_survival.inc:11495 | (SVSTAY, 2026-12-20) jefes18: "each round you respawn in |
| `TT_VS_OLDSVSTG` | new | versus_survival.inc:5929 | (SVSTG) a playtest of jf4j: "between rounds every enemy pops out of thin air at once". The horde refilled every * 250 ms, up to 6 a refill, all 6 at the refill's one site (sv26_admit reuses a site within the same tick): a wave * of 12-20 appeared in about a s… |
| `TT_VS_OLDSVSTGCUT` | new | versus_survival.inc:5930 | (SVSTGCUT, jf4n) the far-only tries: 30 of 40, 18 of 24 (was 30 of 24: never the nearer fallback) |
| `TT_VS_OLDSVSWING` | new | versus_survival.inc:4324 |  |
| `TT_VS_OLDSVTAIL1` | new | versus_svtail.inc:29 | (SVPMJ) a brought orc / the boss takes the hero's pathmap when his spot lies on it: else he walks back into his own (L6 coop * Amon Hen: the captain on pathmap 2, the heroes on 9/10, brought by them 26 times in 3 min, each time back to 90 -65, the wave * 404… |
| `TT_VS_OLDSVTAIL2` | new | versus_survival.inc:11456, versus_svtail.inc:271 | (SVTAIL2) the tail fetched from 14 s (was 20), the wave closed at 40 s (was 60), 90 s with none near (was 120) |
| `TT_VS_OLDSVTAILBACK` | new | versus_svtail.inc:285 | (SVTAILBACK, 2026-12-21) no site for him: tried again in 1.5 s, not every frame |
| `TT_VS_OLDSVTAILFAST` | new | versus_survival.inc:11455 | { /* (SVTAILFAST) the wave's last 1-2 kills: the tail fetched from 20 s with no kill (not 40) and the wave closed at 60 s (not * 120/180: an orc standing near a hero for a minute without a blow is one no one can see or reach -- a playtest, Amon Hen * wave 1 a… |
| `TT_VS_OLDSVTAILPARK` | new | versus_svtail.inc:290, versus_svtail.inc:292 | (SVTAILPARK2) |
| `TT_VS_OLDSVTAILPARK2` | new | versus_svtail.inc:41 | (SVTAILPARK2) one counter for all: a failed bring does not break the loop, so with two orcs no site could take * the next one reset it (A, B, A, B: never 6) and neither was parked; and a parked mark left on a dead orc parked the copy that * reused him waves l… |
| `TT_VS_OLDSVTHREAT` | new | versus_survival.inc:860, versus_sv_class.inc:30 | (jefes23 SVTHREAT) more brutes and veterans as the run goes: brute 14+4/wave |
| `TT_VS_OLDSVTRAP2` | new | versus_survival.inc:10320 | (SVTRAP2, 2026-12-22) J38: 283 of 330 'trapped' orcs had walked more than 20 u from where they were let in -- they chased * a hero who runs, or SVTAIL1 had just brought them -- and yet both spots were barred (SVBAN: at the third time for the * whole level), s… |
| `TT_VS_OLDSVTRICKLE` | new | versus_survival.inc:6159 | (SVTRICKLE, 2026-12-20) jefes18: "20 in my face at once even when the round is |
| `TT_VS_OLDSVTURN` | new | versus_survival.inc:3759 | way blocked) cost the orc his whole patience again and kept the swinger's place for 1.2 s; a lunge was begun with a rock or a * comrade's ledge between; and the next one waited for the lunge clock whatever his own wait. Now: * - a failed turn gives the place… |
| `TT_VS_OLDSVUNSEEN` | new | versus_survival.inc:10140 | (SVUNSEEN) an orc in |
| `TT_VS_OLDSVUPT` | new | versus_survival.inc:2008 | (SVUPT) both players' on one line ran off the screen's right ("P1 MEJORA: ROBO DE VIDA |
| `TT_VS_OLDSVVAR` | new | versus_svvar.inc:12, versus_svvar.inc:638 |  |
| `TT_VS_OLDSVVARHIT` | new | versus_svvar.inc:311 |  |
| `TT_VS_OLDSVVARIETY` | new | versus_survival.inc:349 | (jefes22 SVVARIETY) "always the same enemies": 2 distinct variants (uruk archers...) |
| `TT_VS_OLDSVW` |  | versus_survival.inc:4501, versus_survival.inc:4503, versus_svstates.inc:36 | (B25) idle 1/2 -&gt; combat 8. (SVW) at any distance, from 0 too, and input 21 (back to idle) cleared first |
| `TT_VS_OLDSVW10` | new | versus_survival.inc:2429, versus_survival.inc:4593 | (SVW10) 45 of 84 passive orcs that did not move sat in state 10: out to the hub, and held there |
| `TT_VS_OLDSVWAKEUP` | new | twotowers_manual.c:8275 | (SVWAKEUP, 2026-12-22) R50F, wargs: P1 lay or was rising 57 % of the time and P2 77 %, knocked down again while he * stood up (52 -&gt; 49 -&gt; 52, 81 times): he could not play. In Survival one fall by a foe each 5 s (4 s from wave 25, * 3.2 s from 40): meanwhile,… |
| `TT_VS_OLDSVWARG` | new | versus_sv_class.inc:47, versus_svwarg.inc:15 | (SVWARG) quick and frail |
| `TT_VS_OLDSVWARGTAIL` | new | versus_survival.inc:11437 | int i, near = 0, far_i = -1; float far_d = 32.0f; uint32_t far_h = 0; /* (past FIN3's farthest ring, 30 u: one set down is not fetched again) |
| `TT_VS_OLDSVWRATHBOSS` | new | versus_survival.inc:11615 | (WRATH; SVWRATHBOSS jf4l: not the boss, it left him at 1 health) |
| `TT_VS_OLDTAS` | new | versus_tas.inc:182 |  |
| `TT_VS_OLDTDMSPOT` |  | twotowers_manual.c:12192 | { extern int tt_vs_spot_from(float x0, float y0, float lo, float want, float hi, float *p); extern int tt_vs_spot_from_good(float x0, float y0, float lo, float want, float hi, float *p); float q[3]; /* (1.9.9) player 2 at one of the level's own points that fa… |
| `TT_VS_OLDTGT` |  | twotowers_manual.c:7461 | int idle = !vs_atk_t[w] \|\| coop_now() - vs_atk_t[w] &gt; hold; /* (and only while he fights: a lock at rest is the stance's loop) |
| `TT_VS_OLDU203H` |  | versus_conquest.inc:4650, versus_survival.inc:3446 | int k, moved, guard = 0; float step = *y &gt; 240.0f ? -30.0f : 30.0f; /* (FIN8) one way |
| `TT_VS_OLDU203M` |  | options.c:634 | (U203M) the new maps: Conquest on Amon Hen, Survival on Westfold |
| `TT_VS_OLDU203N` |  | versus_conquest.inc:8740 | (U203N) no catapults off Helm's Deep (Amon Hen): a volley |
| `TT_VS_OLDU203W` |  | versus_survival.inc:1417 |  |
| `TT_VS_OLDUI11C` |  | twotowers_manual.c:8727, twotowers_manual.c:8784 | (UI11C) others wait: shorter |
| `TT_VS_OLDUI9A` |  | twotowers_manual.c:8714 | (UI9A) stale |
| `TT_VS_OLDVSLEARN` | new | twotowers_manual.c:4668 |  |
| `TT_VS_OLDW10HUB` | new | versus_aim.inc:57 | static unsigned w10h_n[5]; /* noted, marched, retried, back in 10 after the march, ran out on the hub |
| `TT_VS_OLDWALKDUMP` | new | versus_walkdump.inc:42 |  |
| `TT_VS_OLDWARGFLOOR` | new | versus_svwarg.inc:41 |  |
| `TT_VS_OLDWARGPUT` | new | twotowers_manual.c:9642 |  |
| `TT_VS_OLDWARGWAY` | new | versus_svspawn.inc:38 |  |
| `TT_VS_OLDZONA` | new | versus_zona.inc:14 | cells), with the lowest/highest floor of every 4 u block. Cells a hero has stood on this level count too (doors, bridges, * ladders: not in the static collision). * zona_check: 0 inside, 1 off the heroes' floor, 2 under it (4.5 u), 3 over it (6 u); -1 no data… |
| `TT_VS_OLDZONA2` | new | versus_zona.inc:17 | (ZONA2, jefes33) from jefes32's playtest log: two cells of slack, falls only below 30 u, and no put-back to a spot more than * 16 u away (a soldier the game moved, a respawn, a rescue: one went back 263 u). TT_VS_OLDZONA2=1: as jefes32 |
| `TT_VS_OLDZONA3` | new | versus_zona.inc:22 | (ZONA3) zona_guard kept each fighter in slot (e &gt;&gt; 4) & 127 of 128: two fighters on one slot wiped each other's * record every frame (good_t 0 = "never inside lately"), so neither was ever put back -- with 60 fighters about a third of them * had no guard at a… |
| `TT_VS_OLD_SVCPU` |  | options.c:675 |  |

## Survival — `TT_VS_SV*` (137)

| Switch | New | Where | Comment |
|---|---|---|---|
| `TT_VS_SV26CANDLOG` |  | versus_survival.inc:5368 | (RESPAWNOK) |
| `TT_VS_SV26CAP` |  | versus_survival.inc:4907, versus_survival.inc:4908, versus_survival.inc:4919 | { extern int tt_sv_horde(void); if (tt_sv_horde()) { /* (C34H) the whole wave |
| `TT_VS_SV26K` |  | versus_survival.inc:2661, versus_survival.inc:2673, versus_survival.inc:2674 | (F4D) short first rounds, then steeper |
| `TT_VS_SV26NOWALL` |  | versus_survival.inc:10677, versus_survival.inc:10680 | (B28) |
| `TT_VS_SV26OPEN` |  | versus_survival.inc:6905, versus_survival.inc:9611, versus_survival.inc:9844 (+2) |  |
| `TT_VS_SV26REFILL` |  | versus_survival.inc:768, versus_survival.inc:5777, versus_survival.inc:10387 (+1) | (SVSTG) |
| `TT_VS_SV28FX` |  | versus_survival.inc:10613, versus_survival.inc:10613, versus_survival.inc:10620 |  |
| `TT_VS_SV41PLAY` |  | options.c:537, versus_survival.inc:417 |  |
| `TT_VS_SV48DIAG` |  | versus_survival.inc:5872, versus_survival.inc:10094, versus_survival.inc:10438 (+2) | if (sv_on()) { svseeds_tick(); svrohan_tick(); } /* (SVSEEDS) extra wave sites, checked on the loaded level; (SVROHAN) its rows' log |
| `TT_VS_SVARENA` |  | versus_arena.inc:126, versus_survival.inc:121 | { extern int tt_vs_survival(void); const char *o = getenv("TT_VS_OLD20"); /* (B20) Survival: the start as the file says, then the whole level -- no fence nor camera box |
| `TT_VS_SVBALIN` |  | options.c:635, twotowers_manual.c:6136, versus_survival.inc:4836 | static int vs_u203m(void) { return getenv("TT_VS_OLDU203M") == NULL; } /* (U203M) the new maps: Conquest on Amon Hen, Survival on Westfold |
| `TT_VS_SVBOON` |  | versus_survival.inc:2652, versus_survival.inc:2652 |  |
| `TT_VS_SVBOSSCAP` | new | versus_sv_bo2.inc:61 |  |
| `TT_VS_SVBOSSKILLCAP` | new | versus_sv_bo2.inc:75 | if (MEM32(msg + 0x18u) == 6u && !getenv("TT_VS_OLDSVBOSSKILL")) { /* (SVBO3) the kill move on him (down + R2): 3 % of his health, not * the 7 % of a blow -- "tirandolo al suelo y r2 lo matas como 1 enemigo normal" (a playtest); TT_VS_SVBOSSKILLCAP the percent |
| `TT_VS_SVCACHED` |  | versus_survival.inc:3305, versus_survival.inc:3305 |  |
| `TT_VS_SVCAMBOTH` |  | twotowers_manual.c:11285 |  |
| `TT_VS_SVCAMFOLLOW` |  | twotowers_manual.c:11286, twotowers_manual.c:11286 |  |
| `TT_VS_SVCAMFREE` |  | twotowers_manual.c:11290 | return n == 1 ? w : -1; /* (two people: the Versus camera) |
| `TT_VS_SVCAMLEN` |  | twotowers_manual.c:11394, twotowers_manual.c:11394 | (B23: nearer and lower, as the game's own) |
| `TT_VS_SVCAMLOOKZ` |  | twotowers_manual.c:11403, twotowers_manual.c:11403 |  |
| `TT_VS_SVCAMMEASURE` |  | twotowers_manual.c:11396 | (B23, research) the camera's numbers (TT_VS_NOCAM: the game's own) |
| `TT_VS_SVCAMOLD` |  | twotowers_manual.c:11283 |  |
| `TT_VS_SVCAMPITCH` |  | twotowers_manual.c:11394, twotowers_manual.c:11394 | (B23: nearer and lower, as the game's own) |
| `TT_VS_SVCAMSWAP` |  | twotowers_manual.c:11310 |  |
| `TT_VS_SVCAP` |  | versus_survival.inc:3258, versus_survival.inc:3258 | cap += (sv_mod == SVM_HORDE ? (sv_solo() ? 2 : 3) : 0) - (sv_mod == SVM_BRUTES ? 1 : 0) + (sv_patrol() ? (sv_solo() ? 2 : 3) : 0); /* preserve the B21 adjustments |
| `TT_VS_SVDEBUG` | new | versus_survival.inc:3552, versus_svtail.inc:467 | (SVDBG, 2026-12-20) Survival's test lines on screen, as Conquest's (TT_VS_CQDEBUG): a playtest asked for them "where they do * not get in the way". TT_VS_SVDEBUG=1 (or TT_VS_CQDEBUG=1): ten short lines (14 letters at most, ~10 HUD units a letter), * right-ali… |
| `TT_VS_SVDIAG` |  | versus_survival.inc:11550 | (research) each orc's record, words 0..0x5FC |
| `TT_VS_SVDIFF` |  | options.c:564, options.c:571, versus_survival.inc:464 |  |
| `TT_VS_SVDONOR` | new | versus_svvar.inc:6, versus_svvar.inc:11, versus_svvar.inc:119 (+2) | on unless =0 |
| `TT_VS_SVDROP` |  | versus_survival.inc:2022, versus_survival.inc:2022, versus_survival.inc:2058 (+1) | (SVPACE) |
| `TT_VS_SVEV` |  | versus_survival.inc:3319, versus_survival.inc:3319 |  |
| `TT_VS_SVEVFAR` |  | versus_survival.inc:2867 |  |
| `TT_VS_SVEVT` |  | versus_survival.inc:3150, versus_survival.inc:3150, versus_survival.inc:3151 | sv_ev = SVE_NONE; sv_ev_n = 0; sv_patrol_until = 0; sv_dread_until = 0; /* (B21) the events: the first 18-35 s in |
| `TT_VS_SVFARCAP` | new | versus_survival.inc:5907 | (SVFAR, jf3y) the bots (L7 Westfold): a new game put the heroes at zone 5, and with no site 34-120 u off the nearest * valid one was kept -- checkpoint seeds of zones 3/4, 167-335 u off ("screen 0"): the orc wandered 15 s and SVTAIL1 * brought it back, "they… |
| `TT_VS_SVFETCHVIEW` |  | versus_survival.inc:1387 | (B25) never in front of a hero |
| `TT_VS_SVGATEFREE` |  | versus_survival.inc:6897, versus_survival.inc:6901 |  |
| `TT_VS_SVGATEPILOT` |  | versus_survival.inc:6927 |  |
| `TT_VS_SVGATES` |  | versus_survival.inc:182 |  |
| `TT_VS_SVGNDLOG` | new | versus_survival.inc:10213 | (SVGND) which test said bad ground, and would a longer ray have found the floor |
| `TT_VS_SVGRAPH` |  | versus_survival.inc:4493, versus_survival.inc:4505, versus_survival.inc:4639 (+3) | (B25 research) |
| `TT_VS_SVHOLDMAX` |  | versus_survival.inc:2940, versus_survival.inc:2940 | (B25 fix) never hang a wave |
| `TT_VS_SVHORDE` |  | twotowers_manual.c:6463 |  |
| `TT_VS_SVKEEPD` |  | versus_survival.inc:4622, versus_survival.inc:4622 |  |
| `TT_VS_SVKEEPMS` |  | versus_survival.inc:4623, versus_survival.inc:4623 |  |
| `TT_VS_SVLIVES` |  | versus_survival.inc:757, versus_survival.inc:3108, versus_survival.inc:3108 | sv41_score = sv41_record = sv41_saved = 0; sv41_newrecord = 0; sv10u_near = 0; /* (F10U) |
| `TT_VS_SVLOG` |  | options.c:563, options.c:632, twotowers_host.h:510 (+299) | if (!getenv("TT_VS_OLDSVLURTZ") && tt_vs_survival() && MEM32(0x1BB2A4u) == 4u && !strcmp(n, "lurtzobj1")) { /* (SVLURTZ) the boss of Amon Hen |
| `TT_VS_SVMIX` | new | versus_svvar.inc:6, versus_svvar.inc:11 | on unless =0 |
| `TT_VS_SVMOD` |  | versus_survival.inc:2627, versus_survival.inc:2627, versus_survival.inc:2640 (+3) | sv_boon = bn[sv_rand() % 3u]; /* (SV12B) a plain wave from the 2nd played, and a boss wave: a boon always |
| `TT_VS_SVMOVE` |  | versus_survival.inc:129 |  |
| `TT_VS_SVNEED` |  | versus_survival.inc:2656, versus_survival.inc:2656, versus_survival.inc:2659 (+2) | if (sv_solo()) sv_need = (sv_need * 2 + 2) / 3; /* (B20) alone: two thirds |
| `TT_VS_SVNO30` |  | versus_survival.inc:6638 |  |
| `TT_VS_SVNO41` |  | options.c:531, versus_survival.inc:456 |  |
| `TT_VS_SVNO42A` |  | versus_survival.inc:469 | B42A safety has its own rollback, independent from score and pace. |
| `TT_VS_SVNO42MENU` |  | options.c:532 |  |
| `TT_VS_SVNOALERT` |  | versus_survival.inc:4613 | the alert, as 0x54C50 loc_00054DDF |
| `TT_VS_SVNOALLYFIX` |  | versus_survival.inc:278, versus_survival.inc:286 |  |
| `TT_VS_SVNOB49` |  | versus_survival.inc:5586, versus_survival.inc:6016, versus_survival.inc:6092 (+2) | if (sv_r3_n && !(sv49_no_site_since && coop_now() - sv49_no_site_since &gt;= 8000u) && sv_r3_banned(p)) { ++sv_f4j_rej; return 0; } /* (REV3S) |
| `TT_VS_SVNOBARS` |  | versus_sv_bloque3.inc:166 |  |
| `TT_VS_SVNOBOSS` |  | versus_survival.inc:3139, versus_survival.inc:3227 |  |
| `TT_VS_SVNOBOSS42` |  | versus_survival.inc:458, versus_survival.inc:904 |  |
| `TT_VS_SVNOCHASE` |  | versus_survival.inc:6317, versus_survival.inc:6321, versus_survival.inc:10236 |  |
| `TT_VS_SVNOCURVE` |  | versus_survival.inc:457, versus_survival.inc:466, versus_survival.inc:490 (+10) | (F4D) 2 s x 0.95^(R-1), at least 0.3 s; quick while fewer than 3 are up |
| `TT_VS_SVNODROUGHT` |  | versus_survival.inc:458, versus_survival.inc:5773, versus_survival.inc:6444 |  |
| `TT_VS_SVNOEV_AMBUSH` |  | versus_survival.inc:145 |  |
| `TT_VS_SVNOEV_BRUTES` |  | versus_survival.inc:144 |  |
| `TT_VS_SVNOEV_CAPTAINS` |  | versus_survival.inc:145 |  |
| `TT_VS_SVNOEV_FURY` |  | versus_survival.inc:144 |  |
| `TT_VS_SVNOEV_HOLD` |  | versus_survival.inc:145 |  |
| `TT_VS_SVNOEV_HORDE` |  | versus_survival.inc:144 |  |
| `TT_VS_SVNOEV_HUNT` |  | versus_survival.inc:145 |  |
| `TT_VS_SVNOEXIT5` |  | versus_survival.inc:4642 |  |
| `TT_VS_SVNOFETCH` |  | versus_survival.inc:11603 |  |
| `TT_VS_SVNOFULLHP` | new | versus_survival.inc:3212, versus_survival.inc:3212, versus_survival.inc:11509 |  |
| `TT_VS_SVNOFURYKILL` |  | versus_survival.inc:1682, versus_survival.inc:1693, versus_survival.inc:1935 (+1) |  |
| `TT_VS_SVNOGAPS` |  | versus_survival.inc:457, versus_survival.inc:5641, versus_survival.inc:6035 (+4) | a/b: 30-40 open; c: 40-70; d: 70-90; e: ingress 30-40, 40-70. * f: 20-30 open only after 8s without admission and no active within 15u. |
| `TT_VS_SVNOGATEHINT` |  | versus_survival.inc:9603, versus_survival.inc:9792, versus_survival.inc:9817 (+1) |  |
| `TT_VS_SVNOGATES` |  | versus_survival.inc:6896, versus_survival.inc:6900 | if (!sv44_play()) { /* B44: 28a17be gameplay; sound counters are observational. |
| `TT_VS_SVNOHALFHEAL` |  | versus_survival.inc:1525 |  |
| `TT_VS_SVNOHUD41` |  | versus_survival.inc:3562 |  |
| `TT_VS_SVNOHUNT` |  | versus_survival.inc:4390 | (SVFAST) 4 Hz, was 2 |
| `TT_VS_SVNOIN8` |  | versus_survival.inc:4613 | the alert, as 0x54C50 loc_00054DDF |
| `TT_VS_SVNOKEEP` |  | versus_survival.inc:4622 |  |
| `TT_VS_SVNOLAST` |  | versus_sv_bloque3.inc:104 |  |
| `TT_VS_SVNOLOOT` |  | versus_survival.inc:373 |  |
| `TT_VS_SVNOMUTE` |  | versus_survival.inc:402 |  |
| `TT_VS_SVNOORDER` |  | versus_survival.inc:4634 | (B25) the move order and the blow, as the script natives 0xC6060 / 0xC60D0 |
| `TT_VS_SVNOP2FIX` |  | versus_survival.inc:258 |  |
| `TT_VS_SVNOPOINTS` |  | twotowers_manual.c:7619, versus_survival.inc:6674, versus_survival.inc:6698 (+4) | static void sv9_bonus(double pts) /* (F9A) points given outright, shown as "+N" (F8H) |
| `TT_VS_SVNOPULL` |  | versus_survival.inc:10278, versus_survival.inc:10477, versus_survival.inc:11533 (+1) | sv_a10wd(now); /* (A10WD) no kill for long: the tail brought, seen or not; then the wave closed |
| `TT_VS_SVNORAREDROP` |  | versus_survival.inc:6659 | (B38) 8FB60 is asked every frame while a hero is hurt (b32_t01: ~700 a second), so a roll per call let * one through within a few frames: one roll per 15 s now, a won roll answering yes for 1.5 s |
| `TT_VS_SVNOREACH` |  | versus_survival.inc:10067 |  |
| `TT_VS_SVNOREC` |  | options.c:601, versus_survival.inc:597, versus_survival.inc:701 (+4) | (F10U) the record, live |
| `TT_VS_SVNORESET` |  | versus_survival.inc:11589 | (B24) out of his death's pose: risen, he stood frozen in it (+0x41C 0x16/0x18, b24_t23/t26); 0x53000 on +0x3D8 with 0, as the game readies a character (0x81427) |
| `TT_VS_SVNOROUNDPICKUPS` |  | twotowers_manual.c:9522 |  |
| `TT_VS_SVNOSCORE` |  | options.c:601, versus_survival.inc:597, versus_survival.inc:701 (+9) | svpay_give((double)(bonus / 2u), "wave cleared"); /* (SVPAY) |
| `TT_VS_SVNOSFX` |  | versus_survival.inc:2779 |  |
| `TT_VS_SVNOSHOP` |  | twotowers_manual.c:3246, twotowers_manual.c:3247, versus_survival.inc:1724 (+5) | (test) every move bought, both heroes |
| `TT_VS_SVNOSIDE` |  | versus_survival.inc:3730, versus_survival.inc:4174, versus_survival.inc:4518 (+5) | sv_chase25[i].e = 0; /* a fresh engage with the next tick |
| `TT_VS_SVNOSITES` |  | versus_survival.inc:4776 |  |
| `TT_VS_SVNOSNDFIX` |  | versus_survival.inc:10560 |  |
| `TT_VS_SVNOSOUNDSTAT` |  | versus_survival.inc:10549, versus_survival.inc:10589 |  |
| `TT_VS_SVNOSTALL` |  | versus_survival.inc:4420 | (B24) stuck after a blow: the same state (0xD-0x14), pose and spot for 5 s (b24_t24/t29/t30: frozen for good in 0xD/0x13, pose 3) |
| `TT_VS_SVNOUP` |  | versus_survival.inc:372 |  |
| `TT_VS_SVNOVAR` |  | twotowers_manual.c:6136, twotowers_manual.c:6149, twotowers_manual.c:19469 (+7) | (B28: Conquest from the menu) |
| `TT_VS_SVNOVOX` |  | versus.c:436, versus_sv_bloque3.inc:50 |  |
| `TT_VS_SVNOWAKE` |  | versus_survival.inc:3707, versus_survival.inc:3934, versus_survival.inc:4501 (+2) | - a walk order is "kept" while the orc has moved 1 u (IA1), circling counts as moving: 6 s of no orders. * Now every standing orc keeps a clock of his last act (a swing seen, a turn, a walk in). Within 9 u: past the wave's * patience (5 s, 0.3 s less a wave,… |
| `TT_VS_SVNOWARN` |  | versus_survival.inc:805, versus_survival.inc:3224, versus_survival.inc:3248 (+3) | svpay_give((double)(bonus / 2u), "wave cleared"); /* (SVPAY) |
| `TT_VS_SVNOZONES` |  | versus_survival.inc:158 |  |
| `TT_VS_SVOLD43SOUND` |  | versus_survival.inc:10587 | if (!sv26_foe26(e)) return 0; /* preserve positional effects with no proven enemy owner |
| `TT_VS_SVOLDBOTTARGET` |  | twotowers_manual.c:5088, twotowers_manual.c:5095, twotowers_manual.c:7446 | if (svbw_ban_e[k2] == e && now - svbw_ban_t[k2] &lt; 6000u) continue; /* (SVBOTWALL) walled off for 5 s: another for 6 s |
| `TT_VS_SVOLDHUD` |  | twotowers_manual.c:8654, versus_hit_feel.inc:92, versus_survival.inc:2005 (+11) | if (sv_on()) svshop3_draw(tmpl); /* (SVSHOP3) |
| `TT_VS_SVOLDHUNT` |  | versus_survival.inc:128 | (B25) leave all earlier opt-outs intact, including their historical behaviour. |
| `TT_VS_SVOLDIDLE` |  | versus_survival.inc:10256 |  |
| `TT_VS_SVOLDORDER` |  | versus_survival.inc:4647 |  |
| `TT_VS_SVPAIDGATES` |  | versus_survival.inc:6901 |  |
| `TT_VS_SVPM` |  | versus_survival.inc:1211, versus_survival.inc:1260, versus_survival.inc:3672 | static int sv_pm_ok25(const float *p) /* (B25) on the hero's pathmap (any spot when he has none) |
| `TT_VS_SVPROF` | new | versus_survival.inc:235 | static void svpr_wave(int fresh) /* sv_wave is set, its size not yet: a restarted wave keeps its theme |
| `TT_VS_SVPULLHIDDEN` |  | versus_survival.inc:1462, versus_survival.inc:1492 | (B25) on screen too, unless TT_VS_SVPULLHIDDEN |
| `TT_VS_SVPULLNEAR` |  | versus_survival.inc:1457, versus_survival.inc:1457 |  |
| `TT_VS_SVPULLSPEED` |  | versus_survival.inc:1444, versus_survival.inc:1444 | static void sv_pull25(uint32_t now) /* (B25) an orc that does not come is walked to the hero by us, off screen only |
| `TT_VS_SVPUT865` |  | versus_survival.inc:1246, versus_survival.inc:1261 | (B25 research) |
| `TT_VS_SVPUTHOME` |  | versus_survival.inc:1264 | (B25 research) the point c+10.. goes with the orc |
| `TT_VS_SVPUTRESET` |  | versus_survival.inc:1262 | (B25 research) the running order and path, cancelled as 0x53C50 does |
| `TT_VS_SVREL` |  | versus_survival.inc:4611 | relation (ret 4) |
| `TT_VS_SVS2RECOVERY` |  | versus_survival.inc:5202, versus_survival.inc:6202, versus_survival.inc:10110 | zona_learn_heroes(); /* (ZONA) |
| `TT_VS_SVSIDE` |  | options.c:851, options.c:851 | static const char *const ise[8] = { "lurtz", "uruk", "urukcap", "saruman", "urukhai", "urukarcher", "bomber", "scout" }; const char *n; int i; /* (NPC1: the Uruk bomber and scout) |
| `TT_VS_SVSOLO` |  | options.c:497, options.c:497 |  |
| `TT_VS_SVSTARTPTS` |  | versus_survival.inc:6647 | (C6E) |
| `TT_VS_SVSTAY` |  | versus_survival.inc:3153, versus_survival.inc:3196 | (B20) the wave somewhere else: another of the level's points, 40-120 off |
| `TT_VS_SVTRICKLE` | new | versus_survival.inc:6162 | (SV50R) the round itself, also when started from it |
| `TT_VS_SVVARMAX` |  | twotowers_manual.c:6152, twotowers_manual.c:6152, versus_survival.inc:348 (+2) | (jefes22 SVVARIETY) "always the same enemies": 2 distinct variants (uruk archers...) |
| `TT_VS_SVVARWAKE` | new | versus_svvar.inc:6, versus_svvar.inc:434 | on unless =0 |
| `TT_VS_SVWAKE` |  | versus_survival.inc:11592, versus_survival.inc:11592 | (B20) not back to the spawner's pool, awake |
| `TT_VS_SVWAKE9` |  | versus_survival.inc:4502 | if (!getenv("TT_VS_SVNOWAKE") && (bd &lt; 25.0f \|\| !getenv("TT_VS_OLDSVW")) && svst_wake(e, MEM32(c + 0x58))) { static uint32_t wk[SV_MAXF]; /* (B25) idle 1/2 -&gt; combat 8. (SVW) at any distance, from 0 too, and input 21 (back to idle) cleared first |
| `TT_VS_SVWALK19` |  | versus_survival.inc:1502 | static void sv_walktrace25(uint32_t now) /* (B25 research, B25_CAMINAR.md 8) |
| `TT_VS_SVWALKTRACE` |  | versus_survival.inc:1502 | static void sv_walktrace25(uint32_t now) /* (B25 research, B25_CAMINAR.md 8) |
| `TT_VS_SVWAVE` |  | versus_survival.inc:316, versus_survival.inc:316, versus_survival.inc:3058 (+1) | (B20: the menu's first wave) |

## Conquest — `TT_VS_CQ*` (111)

| Switch | New | Where | Comment |
|---|---|---|---|
| `TT_VS_CQ10V10N` | new | versus_cq10v10.inc:19 |  |
| `TT_VS_CQ10V10WALL` | new | twotowers_manual.c:6088, twotowers_manual.c:6108, versus_cq10v10.inc:15 (+1) | (CQ12P) |
| `TT_VS_CQ19F` | new | versus_conquest.inc:1416, versus_conquest.inc:1416 |  |
| `TT_VS_CQACAP` |  | versus_conquest.inc:976, versus_conquest.inc:6141, versus_cq10v10.inc:82 |  |
| `TT_VS_CQACTIVE` |  | versus_conquest.inc:1141, versus_conquest.inc:1155, versus_conquest.inc:1156 (+2) |  |
| `TT_VS_CQALLIES` |  | twotowers_manual.c:6087, twotowers_manual.c:6087, twotowers_manual.c:6088 (+2) | (CQ12P) |
| `TT_VS_CQARMY` |  | twotowers_manual.c:6106, twotowers_manual.c:6106, twotowers_manual.c:6107 (+3) | (C7H3) Amon Hen 20 |
| `TT_VS_CQARMYDIV` |  | twotowers_manual.c:6105, twotowers_manual.c:6105 | (C7L1b) 6 -&gt; 3 |
| `TT_VS_CQARMYLESSER` |  | twotowers_manual.c:6115, versus_cqempty.inc:65 |  |
| `TT_VS_CQASCEND` |  | versus_conquest.inc:2576 |  |
| `TT_VS_CQASCENDAT` |  | versus_conquest.inc:2768 |  |
| `TT_VS_CQBOSSMUL` | new | versus_cqboss.inc:509 | { /* (CQBOSSHP3, jefes25) Lurtz at x1.5 the hero's health, was x4: jefes24's playtest, 8000 and some 6 minutes on him * ("demasiado larga"); at 3000 with the tenth-a-blow cap (CQBOCAP) and his openings it is 2 minutes or so. The time * from P1's first blow on… |
| `TT_VS_CQCENSUS` |  | versus_conquest.inc:2517 |  |
| `TT_VS_CQCHASECAM` |  | twotowers_manual.c:11458, twotowers_manual.c:11464 | if (svh5_fallen(0)) { vs_camera_solo(0); return; } /* (SVHUD5) |
| `TT_VS_CQCLASS` | new | options.c:822, options.c:1726 |  |
| `TT_VS_CQCLASSIC` |  | options.c:515, versus_conquest.inc:1352 |  |
| `TT_VS_CQCOMBOS` | new | heroes.c:936 | { /* (CQCUSTOMCOMBOS) TT_VS_CQCOMBOS=1, experimental: the brief's candidate chains where they differ from the pools * (the orc warrior ends his light chain on his overhead smash, the scout on his low sweep); not a balance change approved |
| `TT_VS_CQDEBUG` | new | versus_conquest.inc:8403, versus_cqboss.inc:559, versus_cqboss.inc:559 (+4) | (gold, ABGR) |
| `TT_VS_CQDIFF` |  | options.c:564, options.c:571, versus_conquest.inc:191 (+3) | (CQTHREAT, 2026-12-20) see cqth_frame below; TT_VS_OLDCQTHREAT=1: as before |
| `TT_VS_CQDUEL` |  | versus_conquest.inc:13 |  |
| `TT_VS_CQEDGE` |  | versus_conquest.inc:1589 |  |
| `TT_VS_CQEMPTYLV` | new | versus_cqempty.inc:14 |  |
| `TT_VS_CQEMPTYMIX` | new | versus_cqempty.inc:30 |  |
| `TT_VS_CQFLAGH` |  | versus_conquest.inc:4613, versus_conquest.inc:4613 |  |
| `TT_VS_CQFOEKILL` |  | versus_conquest.inc:7513, versus_conquest.inc:7514 | (C34T) test: fell an enemy every N s |
| `TT_VS_CQFREECOMBO` |  | versus_conquest.inc:6568 | cq_rev3c_masks(who); /* (REV3C) |
| `TT_VS_CQFRIENDLYFIRE` |  | versus_conquest.inc:1376 |  |
| `TT_VS_CQFROZENCOUNT` |  | versus_conquest.inc:7119 |  |
| `TT_VS_CQHEROSECS` |  | versus_conquest.inc:2768 |  |
| `TT_VS_CQHOLD` |  | versus_conquest.inc:664, versus_conquest.inc:800, versus_conquest.inc:809 (+1) |  |
| `TT_VS_CQHOLEALLY` |  | versus_conquest_b48_nav.inc:414 |  |
| `TT_VS_CQHOLEMEN` | new | twotowers_manual.c:6454, twotowers_manual.c:6454 |  |
| `TT_VS_CQHUDLOG` |  | versus_conquest.inc:4348 |  |
| `TT_VS_CQKEEPFELLOWS` |  | twotowers_manual.c:6095 | (C7H3) Amon Hen's second Legolas and Gimli (legolasObj1, gimliObj1) |
| `TT_VS_CQKEEPOBJ` |  | versus_conquest.inc:1179, versus_conquest.inc:8022 | Optional (TT_VS_CQKEEPOBJ=1): keep the elves (side 23, 'ElvenWarriorObj*') topped up. * Off by default: the Eye came from a Fellowship companion of type 2 * ('variableFellowObj2'), now blocked in cq_block_failcam (b27_t7). |
| `TT_VS_CQKEEPTGT` |  | versus_conquest.inc:7186 | { /* (C7I2) a target he can never reach: the hidden twin, a dead or gone actor, or one far off |
| `TT_VS_CQLOG` |  | options.c:563, twotowers_host.h:511, twotowers_host.h:511 (+317) | while (vs_notice_count && !vs_notices[0].big && now - vs_notices[0].posted &gt; 6000u && !getenv("TT_VS_OLDUI9A")) { /* (UI9A) stale |
| `TT_VS_CQMEMLOG` |  | versus_metrics.inc:27, versus_metrics.inc:89 |  |
| `TT_VS_CQNATIVECAM` |  | twotowers_manual.c:11291, twotowers_manual.c:11464 | (B24) the level's own camera, its zones; (REV3C) only on Amon Hen -- elsewhere its planes flipped the stick and hung the eye |
| `TT_VS_CQNO41` |  | options.c:531, options.c:639, versus_conquest.inc:117 (+2) |  |
| `TT_VS_CQNO42` |  | versus_conquest.inc:223 |  |
| `TT_VS_CQNO42A` |  | versus_conquest.inc:185 |  |
| `TT_VS_CQNO42MENU` |  | options.c:532 |  |
| `TT_VS_CQNOAMON` |  | options.c:641, versus_conquest.inc:1401 | #define CQ_MAXPTS 5 /* (C7H) Amon Hen's five |
| `TT_VS_CQNOARMYBASE` |  | versus_conquest.inc:8012, versus_conquest.inc:8014 | (C7L2) |
| `TT_VS_CQNOB40` |  | versus_conquest.inc:123, versus_conquest.inc:2026 |  |
| `TT_VS_CQNOBONUS` |  | versus_conquest.inc:277, versus_conquest.inc:290, versus_conquest.inc:770 (+2) |  |
| `TT_VS_CQNOCLASSDMG` |  | versus_conquest.inc:1709, versus_conquest.inc:1718 |  |
| `TT_VS_CQNOCOUNTER` |  | versus_conquest.inc:295, versus_conquest.inc:310 |  |
| `TT_VS_CQNODEFEND` |  | versus_conquest.inc:1055, versus_conquest.inc:6343 |  |
| `TT_VS_CQNODYN` |  | versus_conquest.inc:1587, versus_conquest.inc:1588, versus_conquest.inc:6922 |  |
| `TT_VS_CQNOEDGE` |  | versus_conquest.inc:1774 |  |
| `TT_VS_CQNOEND` |  | versus_conquest.inc:656, versus_conquest.inc:3721 |  |
| `TT_VS_CQNOENGAGE` |  | versus_conquest.inc:7197 | (C7I2) a foe at hand: fight him, not the order |
| `TT_VS_CQNOFACTIONS` |  | options.c:860, options.c:951, options.c:954 | (The128ReBits v2) the battles by size: Deathmatch the heroes of a man's size, Troll Battle the giants -- the cave troll and * the Ent (1.9.9 had the Ent in Deathmatch, but his blows go over a man's head: a playtest, "the Ent doesn't hit Aragorn"). * The troll… |
| `TT_VS_CQNOFAR` |  | versus_conquest.inc:1103, versus_conquest.inc:7508 |  |
| `TT_VS_CQNOFIX1` |  | versus_conquest.inc:117 |  |
| `TT_VS_CQNOFLAGS` |  | versus_conquest.inc:4615 |  |
| `TT_VS_CQNOGUARD` |  | twotowers_manual.c:3342, twotowers_manual.c:8445 | extern int coop_hero_down(int); extern uint32_t coop_p1_actor(void); /* player 1 too, while player 2 is up (with both down his death is the game's own: game over) |
| `TT_VS_CQNOHOLEHELP` |  | versus_conquest.inc:125, versus_conquest.inc:696 |  |
| `TT_VS_CQNOHOLEMAJORITY` |  | versus_conquest.inc:4080 |  |
| `TT_VS_CQNOHOLEPOINT` |  | versus_conquest_b48_nav.inc:468 | O3 Q2: nearest graph cell actually visited continuously from both * ends; old B has no witnessed walk from the south. |
| `TT_VS_CQNOHUD41` |  | versus_conquest.inc:888 |  |
| `TT_VS_CQNOMAPS` |  | options.c:639 |  |
| `TT_VS_CQNONOTICE` |  | versus_conquest.inc:197, versus_conquest.inc:270, versus_conquest.inc:376 (+2) |  |
| `TT_VS_CQNOP1BASE` |  | versus_conquest.inc:6494 | (C7L3) player 1 at his side's base, not the arena's duel spawn |
| `TT_VS_CQNOPACE` |  | versus_conquest.inc:125, versus_conquest.inc:192, versus_conquest.inc:245 (+10) | A fixed third of pushes attacks rather than endlessly defending. * Only existing allies move; HOLE has no safe ally donor. |
| `TT_VS_CQNOPOSTSPAWN` |  | versus_conquest.inc:1370, versus_conquest.inc:1517, versus_conquest.inc:1527 (+11) | if (cqsp2_spot(-1, p)) found = near2 = 1; /* (CQSP2) 50-85 u from the players, unseen, on their pathmap |
| `TT_VS_CQNORECYCLE` |  | versus_conquest.inc:319 |  |
| `TT_VS_CQNOREPLENISH` |  | versus_conquest.inc:2446, versus_conquest_b48_nav.inc:400 | if (alive &gt;= 24 \|\| cq29_tickets[1] &lt;= 0 \|\| (cqw_on() ? !cqw_open(0, now) \|\| now - cq44_recycle_at &lt; 200u : /* (C7W) by waves |
| `TT_VS_CQNOSOLDIER` |  | versus_conquest.inc:1382 |  |
| `TT_VS_CQNOSOUND41` |  | versus_conquest.inc:495 |  |
| `TT_VS_CQNOSTUCK` |  | versus_conquest.inc:7129 |  |
| `TT_VS_CQNOUNSTICK` |  | versus_conquest.inc:7245 |  |
| `TT_VS_CQNOWAVES` |  | versus_conquest.inc:2309 | (C7W) Conquest's armies by squads and the fallen by waves. Side: 0 the villains, 1 the heroes (cq_soldier's) |
| `TT_VS_CQOLDARMY` |  | twotowers_manual.c:6082, twotowers_manual.c:6100, versus_cqempty.inc:15 | (C7P2) the allies (elves, type 23): one of two of each kind, at most TT_VS_CQALLIES (the Wall 10 + the 2 fellows) |
| `TT_VS_CQOLDBLEED` |  | versus_conquest.inc:4152 | if (cq9b_last_min(now)) { dh *= 2; dv *= 2; } /* (CQ9B) the last minute bleeds double |
| `TT_VS_CQOLDCPUAIM` |  | twotowers_manual.c:5021 | if (vs_br_on()) { o-&gt;lx = o-&gt;ly = 0; vs_cpu_melee(c, o, now, nm, lvl, self, ex, ey, 10000.0f, ma); } /* (BOTREACH) |
| `TT_VS_CQOLDCPUPATH` |  | versus_conquest_b48_nav.inc:589 | Falling vertically is not forward progress along a walking path. |
| `TT_VS_CQOLDCPUPOINT` |  | versus_conquest.inc:2078, versus_conquest.inc:2103 |  |
| `TT_VS_CQOLDHOLEPARTY` |  | options.c:952, versus_conquest.inc:1667, versus_conquest.inc:2196 (+1) |  |
| `TT_VS_CQOLDHUD` |  | options.c:223, twotowers_manual.c:215, twotowers_manual.c:13519 (+4) | { extern void tt_coop_hud_pre(void); tt_coop_hud_pre(); } /* (coop-anything: player 2's health sword, after the E3 HUD took its slot) |
| `TT_VS_CQOLDPLAYERALIVE` |  | versus_conquest.inc:1630 |  |
| `TT_VS_CQOLDPOINTORDERS` |  | versus_conquest.inc:2230, versus_conquest.inc:6296 |  |
| `TT_VS_CQOLDPOINTS` |  | versus_conquest.inc:3250 | (C7P) the Wall: one end, the middle, the other end |
| `TT_VS_CQOLDTHREAT` |  | twotowers_manual.c:7928 | The army director owns Conquest targets, including the friendly * orcs when the player joins the villains. |
| `TT_VS_CQONLYTOP` |  | options.c:641, versus_conquest.inc:521, versus_conquest.inc:3247 | (C7H) Amon Hen |
| `TT_VS_CQPARTYPILOT` |  | heroes.c:5559, twotowers_manual.c:6441, twotowers_manual.c:6518 |  |
| `TT_VS_CQPARTYRESPAWNPILOT` |  | versus_conquest.inc:4221 |  |
| `TT_VS_CQPLAYERPARTY` |  | options.c:772 |  |
| `TT_VS_CQPMXALL` | new | versus_conquest.inc:5688 | stretch past B on 5 (P2 put back at 409 -115 "pathmap 5"), C on 6. An order to a node on another map walks nowhere, so the * allies sent to C at t 16 s stood at 324-440 until the stuck rescue jumped them a node on (C33A 30+ times "stuck ... next * node", 13-1… |
| `TT_VS_CQPOINTS` |  | versus_conquest.inc:523, versus_conquest.inc:3274 |  |
| `TT_VS_CQPROF` | new | versus_conquest.inc:3194 |  |
| `TT_VS_CQPUSH` |  | versus_conquest.inc:1041, versus_conquest.inc:6329 |  |
| `TT_VS_CQRADIUS` |  | versus_conquest.inc:534, versus_conquest.inc:3285 |  |
| `TT_VS_CQRANGE` |  | versus_conquest.inc:1145, versus_conquest.inc:7984 |  |
| `TT_VS_CQREINFMS` |  | versus_conquest.inc:1149, versus_conquest.inc:1158, versus_conquest.inc:1225 (+1) |  |
| `TT_VS_CQRESPAWNPILOT` |  | versus_conquest.inc:4001 |  |
| `TT_VS_CQSIZE` |  | twotowers_manual.c:6294 |  |
| `TT_VS_CQSOLDIERHITS` |  | versus_conquest.inc:6570 |  |
| `TT_VS_CQSQUAD` |  | versus_conquest.inc:6476 | if (cqw_on()) { /* (C7W) by squads: the first goes at once, the others wait at the base |
| `TT_VS_CQTESTSECONDS` |  | versus_conquest.inc:3709 |  |
| `TT_VS_CQTICKETS` |  | versus_conquest.inc:245, versus_conquest.inc:536, versus_conquest.inc:3287 | (CQBLEED15) |
| `TT_VS_CQTROLL` |  | twotowers_manual.c:6101, versus_cqempty.inc:64 | (CQ12P) the campaign troll: not in this balance |
| `TT_VS_CQVBASE` |  | versus_conquest.inc:1160, versus_conquest.inc:7992 |  |
| `TT_VS_CQWAVE` |  | versus_conquest.inc:2323 |  |
| `TT_VS_CQXFROM` |  | twotowers_manual.c:6414, twotowers_manual.c:6414, twotowers_manual.c:6581 (+1) | uint32_t sv = eax; cqvar_build_archers(w, rec, key, coop_last_char); eax = sv; } /* (CQVAR) Rohan's archers |
| `TT_VS_CQXGIMLI` |  | twotowers_manual.c:6383 |  |
| `TT_VS_CQXNOCOPY` |  | twotowers_manual.c:6382, twotowers_manual.c:6396 |  |
| `TT_VS_CQXNOLURTZ` |  | twotowers_manual.c:6311 |  |
| `TT_VS_CQXSLOW` |  | versus_conquest.inc:7790, versus_conquest.inc:7790 | (test) fewer re-orders |

## Versus (also used by Survival and Conquest) — `TT_VS_*` (494)

| Switch | New | Where | Comment |
|---|---|---|---|
| `TT_VS_4V4` |  | options.c:733 | (B20: out of the row; TT_VS_4V4=1 brings it back) |
| `TT_VS_A9IDLOG` | new | versus_conquest.inc:10054, versus_conquest.inc:10115 | { extern uint32_t tt_actor_rec(uint32_t e); cq13h_gen[s]++; cq13h_rec[s] = tt_actor_rec(best); /* (A9ID) bind the title to this instance: actor + generation |
| `TT_VS_A9OPCQI` | new | versus_conquest.inc:3319 | (A9OP) trial only, off by default: Isengard closer in than G2A1 (y 0), still behind cq_hole_band * (checked here through the shared A9SP gate, side 0 = villain). Two candidates (puntos.tsv * testA/testB near the stair), first one that passes wins; if neither… |
| `TT_VS_AIMCONE` |  | twotowers_manual.c:7413, twotowers_manual.c:7413 | if (vs_aiming(w)) { /* the bow up: locked on the other only while he aims at him -- within TT_VS_AIMCONE (30) degrees of * where he faces, 35 units at most (the game's own aim pick never runs for the other hero) |
| `TT_VS_AIMLOG` |  | twotowers_manual.c:7424, twotowers_manual.c:7433, twotowers_manual.c:7465 (+4) | if(vs_b4_on())return; /* native contact owns projectile damage and shot statistics |
| `TT_VS_ALLBOMBS` |  | twotowers_manual.c:6270 |  |
| `TT_VS_ALLOBJCOLL` |  | twotowers_manual.c:12329 | (test) |
| `TT_VS_AMMO` |  | twotowers_manual.c:9447, twotowers_manual.c:9447, twotowers_manual.c:9478 (+7) | if (h &gt;= mx \|\| h &lt;= 0 \|\| h &gt; 50000) continue; /* (not at full health, nor in a hit's guard) |
| `TT_VS_ANYSPOT` |  | twotowers_manual.c:18080 |  |
| `TT_VS_ANYSTART` |  | twotowers_manual.c:18102 |  |
| `TT_VS_ARENA` |  | options.c:1166 | (the game's level index, table 0x17B7A4) |
| `TT_VS_ARENACAMALL` |  | twotowers_manual.c:10839, twotowers_manual.c:11473 | (2.0.4) the Versus maps open to explore again, as in 2.0.3: Gates of Moria, Amon Hen, Fangorn, the Plains of Rohan (2.0.3's camera * and ground rules, not the arena's). TT_VS_ARENACAMALL: the arena's on every map |
| `TT_VS_ARENADIR` |  | versus_arena.inc:68 | if (getenv("TT_VS_OLD6") && atoi(getenv("TT_VS_OLD6")) == 1 && lv != 2u && lv != 5u && lv != 6u) { tt_dbg("[ARENA] %u: TT_VS_OLD6=1, sin perfil del bloque 6, heuristica completa\n", lv); return; } /* (block 6) |
| `TT_VS_ARENAEDIT` |  | versus_arena.inc:284 |  |
| `TT_VS_ARENAGRID` |  | versus_arena_grid.inc:29 |  |
| `TT_VS_ARENAPROBE` |  | versus_arena.inc:279 |  |
| `TT_VS_ARENAR` |  | twotowers_manual.c:11486, twotowers_manual.c:11486 | (1.9.9: none -- Amon Hen had 50 units, the rest of its map drawn now, every sector and its props out of the way) |
| `TT_VS_ARENAROLL` |  | options.c:1016 |  |
| `TT_VS_ARENASEED` |  | versus_arena.inc:164, versus_arena.inc:164 |  |
| `TT_VS_ARENASURVEY` |  | versus_arena.inc:205 |  |
| `TT_VS_ARROWCOUNT4` |  | versus_arrow_probe.inc:43, versus_arrow_probe.inc:43 |  |
| `TT_VS_ARROWCYCLE4` |  | versus_arrow_probe.inc:26, versus_arrow_probe.inc:32, versus_arrow_probe.inc:45 |  |
| `TT_VS_ARROWDIST4` |  | versus_arrow_probe.inc:29, versus_arrow_probe.inc:29, versus_arrow_probe.inc:40 (+1) |  |
| `TT_VS_ARROWDMG` |  | twotowers_manual.c:8809, twotowers_manual.c:8809 | (C2g) the 40 was for 1000 health: scaled by the round's (2000: 80), as "ten shots, at most half" meant |
| `TT_VS_ARROWLOG4` |  | versus_arrow.inc:53, versus_arrow.inc:76, versus_arrow_probe.inc:6 (+2) |  |
| `TT_VS_ARROWMOVE4` |  | versus_arrow.inc:109, versus_arrow.inc:113, versus_arrow_probe.inc:40 (+3) | training dummy keeps walking, only in the explicit test |
| `TT_VS_ARROWPREP4` |  | versus_arrow_probe.inc:61 |  |
| `TT_VS_ARROWPROBE4` |  | versus_arrow.inc:93, versus_arrow.inc:93, versus_arrow.inc:109 (+4) | training dummy keeps walking, only in the explicit test |
| `TT_VS_ARROWSPAN4` |  | versus_arrow_probe.inc:41 |  |
| `TT_VS_ATBOMB` |  | twotowers_manual.c:12211, twotowers_manual.c:12212 | (test) the heroes started beside an explosive prop: player 1 TT_VS_ATBOMB units from it, player 2 that and 3 more the other side |
| `TT_VS_ATBOMB2` |  | twotowers_manual.c:12215, twotowers_manual.c:12215 |  |
| `TT_VS_ATBOMBN` |  | twotowers_manual.c:12212, twotowers_manual.c:12212 | if (getenv("TT_VS_ATBOMB")) { /* (test) the heroes started beside an explosive prop: player 1 TT_VS_ATBOMB units from it, player 2 that and 3 more the other side |
| `TT_VS_ATBOMBNAME` |  | twotowers_manual.c:12213, twotowers_manual.c:12213 | if (getenv("TT_VS_ATBOMB")) { /* (test) the heroes started beside an explosive prop: player 1 TT_VS_ATBOMB units from it, player 2 that and 3 more the other side |
| `TT_VS_B5LOG` |  | twotowers_manual.c:3770, twotowers_manual.c:4357, twotowers_manual.c:5045 (+18) | (block 5, log only: the CPU's frame, off him) |
| `TT_VS_B5SWEEP` |  | versus_ai_probe.inc:52, versus_ai_probe.inc:63, versus_ai_probe.inc:69 | static void vs_b5_inp(uint32_t a, uint32_t in) /* from 0x53090: player 1's inputs while the sweep runs |
| `TT_VS_BALINANY` |  | twotowers_manual.c:18044 | (Balin's Tomb: the hall's floor only -- its spawner at the south end stands by the ledges, a playtest: "no one can spawn on the ledge/catwalk") |
| `TT_VS_BIGCAM` |  | twotowers_manual.c:10953, twotowers_manual.c:10953, twotowers_manual.c:10955 (+1) |  |
| `TT_VS_BLASTVOL` |  | versus.c:388, versus.c:388 |  |
| `TT_VS_BLINDCOMBO` |  | twotowers_manual.c:4755, twotowers_manual.c:4787 |  |
| `TT_VS_BLOWTRACE` | new | versus_svring.inc:41 |  |
| `TT_VS_BOARDTEST` |  | twotowers_manual.c:11632, twotowers_manual.c:11632 |  |
| `TT_VS_BODY` |  | twotowers_manual.c:9088, twotowers_manual.c:9088 |  |
| `TT_VS_BODYCONE3` |  | versus_combat.inc:33, versus_combat.inc:33 | Native contact tests the animated weapon/target geometry. Torso facing is not the weapon arc during a spin. Keep a torso cone for aimed stabs; BODYCONE3 re-enables the extra restriction for controlled comparisons. |
| `TT_VS_BOMBANY` |  | twotowers_manual.c:9326 |  |
| `TT_VS_BOMBMELEE` |  | twotowers_manual.c:5524, twotowers_manual.c:5792 | (test: his fierce blows at it) |
| `TT_VS_BOMBNEAR` |  | twotowers_manual.c:9331 | (research) what stands by each |
| `TT_VS_BOMBNOLOS` |  | twotowers_manual.c:7388 | { float t = d &gt; 1.6f ? (d - 1.5f) / d : 0.0f; /* (in sight: the line to 1.5 units short of it -- its own body stops the line) |
| `TT_VS_BOMBPCT` |  | twotowers_manual.c:6278, twotowers_manual.c:6278 | h ^= h &gt;&gt; 16; h *= 0x85EBCA6Bu; h ^= h &gt;&gt; 13; h *= 0xC2B2AE35u; h ^= h &gt;&gt; 16; /* (a full mix: names a letter apart -- "..cartB_gate", "..cartC_gate" -- came out alike) |
| `TT_VS_BOMBPCT0` |  | twotowers_manual.c:9263, twotowers_manual.c:9263 |  |
| `TT_VS_BOMBPCT1` |  | twotowers_manual.c:9264, twotowers_manual.c:9264 |  |
| `TT_VS_BOMBR` |  | twotowers_manual.c:9263, twotowers_manual.c:9263 |  |
| `TT_VS_BOMBSHOTS` |  | twotowers_manual.c:9268, twotowers_manual.c:9268 |  |
| `TT_VS_BOMBWALK` |  | twotowers_manual.c:5791, twotowers_manual.c:5791 | (test: walk to it first, TT_VS_BOMBWALK units) |
| `TT_VS_BOTNOPATH` |  | twotowers_manual.c:3645, twotowers_manual.c:3646 | ((v2) Versus: the way round, for the CPU) |
| `TT_VS_BOTNOREST` |  | twotowers_manual.c:5197, twotowers_manual.c:5444 | if (vs_b5_norest(ma, lvl, c-&gt;chain)) c-&gt;chain = 0; /* (block 5) |
| `TT_VS_BOTPATH` |  | twotowers_manual.c:5317 | (stuck lately: the pathmap way round) |
| `TT_VS_BOTSHOOT` |  | twotowers_manual.c:5421, twotowers_manual.c:5503 | (testing) the bot only shoots at player 1, from where it stands |
| `TT_VS_BOWLOG` |  | twotowers_manual.c:5295 |  |
| `TT_VS_C7KBTN` |  | versus_conquest.inc:2896 | if (press) { /* (C7C2b) A by default: X makes no attack box |
| `TT_VS_C7KNOSWAP` |  | versus_conquest.inc:2802 |  |
| `TT_VS_C7KPROBE` |  | versus_conquest.inc:2791 |  |
| `TT_VS_C7KXDIST` |  | versus_conquest.inc:2797 |  |
| `TT_VS_C7T6SCAN` |  | versus_conquest.inc:7249, versus_conquest.inc:7250 | (C7T6, research) which input takes him out of 22 |
| `TT_VS_C7TBTN` |  | versus_conquest.inc:2840 | (C7T) bot test: each button in turn |
| `TT_VS_C7TGAP` |  | versus_conquest.inc:2858, versus_conquest.inc:2858 | if (ph &gt;= 3 && getenv("TT_VS_C7TSEQ")) { /* (C7T5) a pair of buttons per phase: a, then b |
| `TT_VS_C7THOLD` |  | versus_conquest.inc:2867 | (C7T4) held |
| `TT_VS_C7TSEQ` |  | versus_conquest.inc:2856, versus_conquest.inc:2857 | (C7T5) a pair of buttons per phase: a, then b |
| `TT_VS_C7TSTICK` |  | versus_conquest.inc:2847, versus_conquest.inc:2848 | (C7T2) stick directions, one per phase from 2 |
| `TT_VS_CAM` |  | twotowers_manual.c:10909 | (1.9.9: the Hornburg Courtyard too -- the level's own drew in close by its walls, a playtest) |
| `TT_VS_CAMANGNEG` |  | twotowers_manual.c:11034 | (1.9.7) the level camera's turn (+0x60, last +0x84; about 0 elsewhere): on the Road to Helm's Deep it swung all about without the level's camera records, and the stick goes by it -- every hero ran in circles there |
| `TT_VS_CAMANGOFS` |  | twotowers_manual.c:11034, twotowers_manual.c:11034 | (1.9.7) the level camera's turn (+0x60, last +0x84; about 0 elsewhere): on the Road to Helm's Deep it swung all about without the level's camera records, and the stick goes by it -- every hero ran in circles there |
| `TT_VS_CAMDIST` |  | twotowers_manual.c:10946, twotowers_manual.c:10946 |  |
| `TT_VS_CAMDUMP` |  | twotowers_manual.c:11019 |  |
| `TT_VS_CAMERASURVEY` |  | versus_camera_audit.inc:39, versus_camera_audit.inc:43, versus_camera_audit.inc:44 |  |
| `TT_VS_CAMFALL` |  | twotowers_manual.c:10913 | (1.9.9) a hero falling through the world: the camera at the height of his last |
| `TT_VS_CAMFREE` |  | twotowers_manual.c:10965 | { /* (1.9.7) the eye kept inside the level: past its edge (the pathmaps' grids end) stands the brown wall the level * is walled in by, and an eye behind it saw only that wall -- the map "cut off", the heroes in it unseen (Amon Hen). * (1.9.9) Any of the level… |
| `TT_VS_CAMKEEPDIST` |  | twotowers_manual.c:11006 |  |
| `TT_VS_CAMLOG` |  | twotowers_manual.c:10998, twotowers_manual.c:11022, twotowers_manual.c:11026 (+5) | if (!getenv("TT_VS_CAMNOCOPY")) { /* (1.9.9) the camera's second look-at and eye (+0x64..+0x6C, +0x74..+0x7C: the game's, from its own update and its * wall test) set to ours too -- on the Hornburg Courtyard the view came in close and stayed, ours still far (… |
| `TT_VS_CAMLOS` |  | twotowers_manual.c:10892, twotowers_manual.c:10892, twotowers_manual.c:10978 |  |
| `TT_VS_CAMLOSFLAT` |  | twotowers_manual.c:10895 | (1.9.9) at the heroes' height: an eye over the ramparts looked |
| `TT_VS_CAMNOCEIL` |  | twotowers_manual.c:11190 | (Balin's Tomb; the campaign's own eye there is 7.2 up) |
| `TT_VS_CAMNOCOPY` |  | twotowers_manual.c:11028 | (1.9.9) the camera's second look-at and eye (+0x64..+0x6C, +0x74..+0x7C: the game's, from its own update and its |
| `TT_VS_CAMNODEPTH` |  | twotowers_manual.c:11194 | the ones framed behind something drawn (the depth probe): see above |
| `TT_VS_CAMP1` |  | twotowers_manual.c:10929, twotowers_manual.c:10930 | (test: on player 1 alone) |
| `TT_VS_CAMPLANES` |  | twotowers_manual.c:17672 | (1.9.9) Versus on the Hornburg Courtyard: the level's camera planes |
| `TT_VS_CAMSHRINK` |  | twotowers_manual.c:10975 | (1.9.9: never drawn in now -- the Plains of Rohan still came in, a playtest: "zoomed out permanently") |
| `TT_VS_CAMUP` |  | twotowers_manual.c:10947, twotowers_manual.c:10947 |  |
| `TT_VS_CAMW` |  | twotowers_manual.c:11018 |  |
| `TT_VS_CDEL` |  | twotowers_manual.c:13756, twotowers_manual.c:13756 | else if (big && !getenv("TT_VS_SMALLCD")) { /* the countdown in the rating word's big letters, in the middle |
| `TT_VS_CDFONT` |  | twotowers_manual.c:13759, twotowers_manual.c:13759 |  |
| `TT_VS_CHAINR` |  | twotowers_manual.c:9271, twotowers_manual.c:9271 | { /* the explosive props near it go off too, a quarter of a second on (TT_VS_CHAINR, 4.5 units) |
| `TT_VS_CLEAR` |  | twotowers_manual.c:18026, twotowers_manual.c:18026 | (the Plains of Rohan: 8 units of open ground round a start) |
| `TT_VS_COLLFLIP` |  | twotowers_manual.c:12343 | if (getenv("TT_VS_COLLTEST") && vs_state == 0 && now - vs_round_t0 &gt; 3000u && coop_first_char &gt;= 0x10000u) { /* (test) a platform of our own in the level's collision tree, 3 over player 1, and him set 6 over |
| `TT_VS_COLLH` |  | twotowers_manual.c:12343, twotowers_manual.c:12343 | if (getenv("TT_VS_COLLTEST") && vs_state == 0 && now - vs_round_t0 &gt; 3000u && coop_first_char &gt;= 0x10000u) { /* (test) a platform of our own in the level's collision tree, 3 over player 1, and him set 6 over |
| `TT_VS_COLLTEST` |  | twotowers_manual.c:12341 | (test) a platform of our own in the level's collision tree, 3 over player 1, and him set 6 over |
| `TT_VS_COMBATLOG` |  | twotowers_manual.c:5216, versus_ai5.inc:146, versus_ai5.inc:157 (+10) | if (vs9_cue_on(lvl) && df &gt;= reach + 0.8f && df &lt; reach + 6.0f && !allin && c-&gt;plan != 2 && c-&gt;plan != 4 && vs_b5_cue(ma, fi, df, reach) && vs9_cue_lvl(c, ma, lvl, df)) { /* (block 5: a swing at no one; block 9: Normal too, vs9_cue_lvl) |
| `TT_VS_COMBOGAP` |  | twotowers_manual.c:4787 |  |
| `TT_VS_COMBOLOG` |  | twotowers_manual.c:4735, twotowers_manual.c:4741, twotowers_manual.c:14964 | vs_lrn_note(me, nm, c-&gt;ci, ok ? 2 : 1, c-&gt;cv, now); /* (VSLEARN) |
| `TT_VS_COMBOTRACE` |  | twotowers_manual.c:4791 | (tuning: player 1's trackers against his presses) |
| `TT_VS_CONQUEST` |  | options.c:818, options.c:1157, options.c:1185 (+4) | (CQ19K2, Claude 19) a match started by TT_VS_CONQUEST=1 (the .bat way, no menu) has tt_vs_menu_on 0: the class picked on * death was deployed (body, weapon) but the class rules stayed the menu's. tt_cq19_class_live answers only inside a * Conquest match of th… |
| `TT_VS_COOPPLACE` |  | twotowers_manual.c:7024 | if (a &gt;= 0x10000u && a == coop_twin) { coop_p2_own_type("in play"); coop_p2_weapon_ids("in play"); } /* (something after the take-over set player 1's type on him again: kept his own) |
| `TT_VS_CPURISE` |  | twotowers_manual.c:5057 |  |
| `TT_VS_CPUSEED` |  | twotowers_manual.c:4986, twotowers_manual.c:5047 | if (foe != c-&gt;foe_obj) { c-&gt;foe_obj = foe; c-&gt;live_t = 0; } /* (another opponent: what it knew of him starts again) |
| `TT_VS_CTRLNOSAVE` |  | options.c:688 | (B10b: test runs keep the ini's) |
| `TT_VS_CULL` |  | twotowers_manual.c:18335 |  |
| `TT_VS_CULLIN` |  | twotowers_manual.c:18339 | start field went unseen now and then, their markers and weapons over nothing (a playtest; with the level's test, seen every frame) */ /* (0x485FA: the ground's own pieces, 0x485D0) |
| `TT_VS_DIEMASK` |  | twotowers_manual.c:10823 | (2.0.1) the death's input let through: a mask left from the blow before held it back -- he stood on, a playtest |
| `TT_VS_DIESET` |  | twotowers_manual.c:10824, twotowers_manual.c:10827, twotowers_manual.c:10827 | (2.0.1) Versus: the death's first state (44) set -- INP_DIE |
| `TT_VS_DISTLOG` |  | twotowers_manual.c:12275 | if (getenv("TT_VS_POSLOG")) { COOP_PS uint32_t tl; if (now - tl &gt; 500u) { tl = now; tt_dbg("[VSPOS] t %u P1 %.1f %.1f st %u \| P2 %.1f %.1f st %u\n", now, MEMF(coop_first_char + 0xF0), MEMF(coop_first_char + 0xF4), MEM32(coop_first_char + 0x408), MEMF(coop_p2… |
| `TT_VS_DMGLOG` |  | twotowers_manual.c:18522, twotowers_manual.c:21083 |  |
| `TT_VS_DOOMANY` |  | twotowers_manual.c:18043 | (1.9.9, Mount Doom: not the points at the lava's edge -- one put a hero into it, a playtest; the far side is in reach now, vs_doom_walk) |
| `TT_VS_DOOMCOLL` |  | twotowers_manual.c:2859, twotowers_manual.c:15055, twotowers_manual.c:15057 | (skipped: its ret 4 done here) |
| `TT_VS_DOOMDBG` |  | twotowers_manual.c:2858, twotowers_manual.c:10146, twotowers_manual.c:10168 (+2) |  |
| `TT_VS_DOOMKEEP` |  | twotowers_manual.c:10125, twotowers_manual.c:10348, twotowers_manual.c:10461 | (Mount Doom: vs_doom_walk carries them instead -- this one put player 2 back where he began pushing, every time) |
| `TT_VS_DOOMLOG` |  | twotowers_manual.c:10129 |  |
| `TT_VS_DOOMSPD` |  | twotowers_manual.c:10120, twotowers_manual.c:10120 | (open ground on the pathmap's own cells: not vs_pm_walk_at's -- its overlay (0x418C00) marks the cells round a character, and round a * troll player 2 found none open ahead of him, so was never carried, a playtest: "Player 2 doesn't seem to be able to walk ov… |
| `TT_VS_DOWN4TEST` |  | twotowers_manual.c:12574, twotowers_manual.c:12574 | (test) player 4 down alone; his state each second |
| `TT_VS_DOWNP` |  | twotowers_manual.c:12576, twotowers_manual.c:12576, twotowers_manual.c:12577 (+1) | if (getenv("TT_VS_DOWN4TEST") && tt_vs_tdm() && vs_state == 0 && vs_round == 1 && now - vs_round_t0 &gt; (uint32_t)atoi(getenv("TT_VS_DOWN4TEST"))) { /* (test) player 4 down alone; his state each second |
| `TT_VS_DOWNSHOT` |  | twotowers_manual.c:10803, twotowers_manual.c:10806 | (test) frames while he is down: every 400 ms to 4 s |
| `TT_VS_DOWNSHOTMS` |  | twotowers_manual.c:10806, twotowers_manual.c:10806 |  |
| `TT_VS_DRAWLOG` |  | twotowers_host.h:512, twotowers_host.h:512, twotowers_manual.c:9954 (+5) | (research) each hero's place and his model's copies of it, once a second |
| `TT_VS_DRAWLOG2` | new | twotowers_manual.c:19412 | (G1R3) the draw method's caller and its caller: the list's walk |
| `TT_VS_EDGELOG` |  | twotowers_manual.c:4895, twotowers_manual.c:4899 |  |
| `TT_VS_ENDCODE` |  | twotowers_manual.c:12636, twotowers_manual.c:12636, twotowers_manual.c:12644 | the match over: back to the Versus menu (the level ended as a quit, EndMission(code); the front end's * screens on the way skipped, menus.c tt_vs_return) |
| `TT_VS_ENDTEST` |  | twotowers_manual.c:8677 |  |
| `TT_VS_ENDTESTALL` | new | twotowers_manual.c:8678, twotowers_manual.c:8679 | (LARGO) ENDTESTALL: after every match (long bot runs) |
| `TT_VS_ENEMYANY` |  | twotowers_manual.c:6136 | (B28: Conquest from the menu) |
| `TT_VS_ENEMYPCT` |  | twotowers_manual.c:6163, twotowers_manual.c:6163, versus_svvar.inc:112 |  |
| `TT_VS_ENTHIDELOG` |  | twotowers_manual.c:11841, twotowers_manual.c:11843, twotowers_manual.c:11877 |  |
| `TT_VS_ENTNOSHIELD` |  | twotowers_manual.c:11744 | for (j = 0; j &lt; coop_nwobjs; j++) { uint32_t q = coop_wobjs[j]; if (q &gt;= 0x10000u && MEM32(q) == 0x174980u && MEM32(q + 0x11C) == e && (MEM32(q + 0x5EC) & 1u) && (int32_t)MEM32(q + 0x2FC) &gt; 0 && (!sh \|\| (int32_t)MEM32(q + 0x2FC) &gt; (int32_t)MEM32(sh + 0x2FC)))… |
| `TT_VS_ENTR` |  | twotowers_manual.c:11728, twotowers_manual.c:11728 |  |
| `TT_VS_ENTSHIELDLOG` |  | twotowers_manual.c:11743 | for (j = 0; j &lt; coop_nwobjs; j++) { uint32_t q = coop_wobjs[j]; if (q &gt;= 0x10000u && MEM32(q) == 0x174980u && MEM32(q + 0x11C) == e && (MEM32(q + 0x5EC) & 1u) && (int32_t)MEM32(q + 0x2FC) &gt; 0 && (!sh \|\| (int32_t)MEM32(q + 0x2FC) &gt; (int32_t)MEM32(sh + 0x2FC)))… |
| `TT_VS_ENTSWEEP` |  | twotowers_manual.c:15596 | (1.9.9) the Ent's blow: his hands hold a prop of no |
| `TT_VS_F4C53` |  | versus_survival.inc:4550 | if (svaim_reach()) { aim_turn(e, want, 1000u, 1000.0f); ++aim_snaps; } /* (SVSWING) faces him as the blow starts |
| `TT_VS_F4CIN` |  | versus_survival.inc:4551, versus_survival.inc:4551 | (F4E) the graph's attack edge |
| `TT_VS_F4FGAP` |  | versus_survival.inc:4527, versus_survival.inc:4527 | if (f4f) { /* (F4F) more often: 1.4 s - 90 ms a round, 0.5 s from round 10; 2 + (R-1)/2 attackers, 6 at most |
| `TT_VS_F4FNOA0` |  | versus_survival.inc:4553 | (F4F) the attack target too |
| `TT_VS_F4GBLOWD` |  | versus_survival.inc:4628, versus_survival.inc:4628 |  |
| `TT_VS_F4IGAP` |  | versus_survival.inc:11777, versus_survival.inc:11777 |  |
| `TT_VS_F4KCAP` |  | versus_survival.inc:11719, versus_survival.inc:11719, versus_survival.inc:11730 | if (!getenv("TT_VS_OLDF4K") && !sv44_play() && !sv_boss_required && sv_kills &lt; sv_need - 3) { /* (F4K) the round's slow tail |
| `TT_VS_FALLDROP` |  | twotowers_manual.c:10034, twotowers_manual.c:10034 |  |
| `TT_VS_FARHITLOG` |  | twotowers_manual.c:17132 |  |
| `TT_VS_FEELLOG` |  | versus_hit_feel.inc:59, versus_hit_feel.inc:76 | { static int k; char bys[8]; snprintf(bys, sizeof bys, by &gt;= 0 ? "P%d" : "?", by + 1); /* (? : no blow of ours on him in the last 250 ms) |
| `TT_VS_FFA` |  | net.c:945, net.c:959, twotowers_manual.c:7738 (+1) | (or Free-for-all) |
| `TT_VS_FFAPLAYERS` |  | net.c:946, net.c:959, twotowers_manual.c:7739 | net_setenv("TT_VS_FFA", s_settings[ST_MODE] && np &gt;= 3 && s_settings[ST_VSKIND] == 2 ? "1" : NULL); /* (or Free-for-all) |
| `TT_VS_FIGDUMP` |  | heroes.c:10232 | (U203) test runs: the whole render as fig_&lt;name&gt;.bmp, its numbers in fig_dump.txt, beside the exe |
| `TT_VS_FIXEDDELAY` |  | twotowers_manual.c:9107, twotowers_manual.c:9136 | (one swing makes several boxes: the same move state within 450 ms. (v2, AI) Another state is the string's next blow, as * with three or four; one still due is kept, not replaced) |
| `TT_VS_FIXEDMUSIC` |  | versus.c:164 |  |
| `TT_VS_FIXEDSTART` |  | twotowers_manual.c:12032, twotowers_manual.c:12181 | (a new random start, as a new match's -- a playtest: "the same as if you started another game") |
| `TT_VS_FLEESHOT` |  | twotowers_manual.c:11900, twotowers_manual.c:11903 | (testing) frames of the flight |
| `TT_VS_FOEALL` |  | twotowers_manual.c:12265 |  |
| `TT_VS_FOEDIEOLD` |  | twotowers_manual.c:9159 |  |
| `TT_VS_FOEDIETEST` |  | twotowers_manual.c:12470, twotowers_manual.c:12470, twotowers_manual.c:12475 | (test: vs_foe_die on the two nearest player 1) |
| `TT_VS_FOEDMG` |  | twotowers_manual.c:8621, twotowers_manual.c:8621, versus_survival.inc:1074 (+1) | float d = sv_old21() \|\| sv_wave &lt;= 20 \|\| svhd_on() ? 50.0f + 10.0f * (float)sv_wave : 250.0f + 4.0f * (float)(sv_wave - 20); int i = sv_find(be); /* (B21: slower past 20) |
| `TT_VS_FOEHP1` |  | twotowers_manual.c:12474 | (test) |
| `TT_VS_FOEHPLOG` |  | twotowers_manual.c:12484 | (research) the enemies' health as it drops, and who stood by |
| `TT_VS_FOEKILL` |  | twotowers_manual.c:12494, twotowers_manual.c:12496 | (test: the enemies felled) |
| `TT_VS_FOELOG` |  | twotowers_manual.c:8594, twotowers_manual.c:8610, twotowers_manual.c:12263 | rev4f_watch(now); /* (REV4F) player 1 frozen |
| `TT_VS_FOELOG2` |  | twotowers_manual.c:8534 |  |
| `TT_VS_FOENEAR` |  | twotowers_manual.c:12242, twotowers_manual.c:12242 | (test) |
| `TT_VS_FOEPREROUND` |  | twotowers_manual.c:3374, twotowers_manual.c:15495 | (1.9.9: no blow counts before the round begins) |
| `TT_VS_FOERESET` |  | twotowers_manual.c:10722, twotowers_manual.c:12041 | (1.9.9: off -- a playtest saw no enemies on the map with it; TT_VS_FOERESET: on, testing) |
| `TT_VS_FOESFX` |  | versus.c:373, versus.c:373 |  |
| `TT_VS_FORCESTR` |  | twotowers_manual.c:4815, twotowers_manual.c:4819, twotowers_manual.c:4819 | (VSLEARN) |
| `TT_VS_FREERANGED` |  | twotowers_manual.c:5700 | if (MEM8(st + 6 + 5) &gt; 64) vs_guard_t[who] = coop_now() \| 1u; } /* ((v2) a new attack press, a new knock back, the guard held: the CPU's cues) |
| `TT_VS_FRIENDLYFIRE` |  | twotowers_manual.c:17085 | { /* (2.1) Team Deathmatch: a teammate's blow or shot doesn't hurt (players 1 and 3, 2 and 4) |
| `TT_VS_G1POOL` | new | twotowers_manual.c:20674 | (A10DP) 512 entries (256 bodies) by default: the Survival horde goes up to 120 (tt_sv_horde, 8..120) plus the * heroes, the boss and the CQ armies, and two entries a body -- 128 bodies was right at the edge (43 KB more of the * memory above the console's 64 M… |
| `TT_VS_G2DUMP` | new | versus_conquest.inc:3398 | (research) |
| `TT_VS_G3LOG` | new | versus_conquest.inc:1784, versus_conquest.inc:1790, versus_conquest_b48_nav.inc:194 (+3) | (G3R, research) blows landed per attacker: who never hits (Amon Hen, Gumpolas) |
| `TT_VS_G8C` | new | versus_g8.inc:70 |  |
| `TT_VS_GAMEFOESOUNDS` |  | versus.c:367 |  |
| `TT_VS_GAMEPROPSOUNDS` |  | twotowers_manual.c:19366 | (not ours, tt_gcall) |
| `TT_VS_GAMESOUNDS` |  | versus.c:335 |  |
| `TT_VS_GAMEVOICETEST` |  | twotowers_manual.c:12062, twotowers_manual.c:12063 |  |
| `TT_VS_GIVE` |  | twotowers_manual.c:9775 |  |
| `TT_VS_GLIDE` |  | twotowers_manual.c:12370, twotowers_manual.c:12373 | (test) "x,y;x,y;...": both heroes carried along these points, 8 units a second, |
| `TT_VS_GOAL` |  | twotowers_manual.c:9715, twotowers_manual.c:9715 | (1.9.7: the Versus menu's Rounds to win -- first to 3, 5 (the default: a match of up to 9) or 7) |
| `TT_VS_GUARDN` |  | twotowers_manual.c:8251, twotowers_manual.c:8251, twotowers_manual.c:21247 (+3) |  |
| `TT_VS_GUARDPCT` |  | twotowers_manual.c:12055, twotowers_manual.c:12055, twotowers_manual.c:21251 (+3) | for (w = 0; w &lt; 2; w++) if (vs_guard_broke[w]) { /* a guard broken (sub_00053090): the blow's harm |
| `TT_VS_HDIFF` |  | twotowers_manual.c:12278 |  |
| `TT_VS_HEADLOG` |  | twotowers_manual.c:12271 |  |
| `TT_VS_HEADMS` |  | twotowers_manual.c:12271, twotowers_manual.c:12271 |  |
| `TT_VS_HEALTHN` |  | twotowers_manual.c:9550, twotowers_manual.c:9550 | want = span &lt; 30.0f ? 2 : span &lt; 60.0f ? 3 : 4; /* (extra to the middle's: 3, 4 or 5 in all) |
| `TT_VS_HERO1` |  | versus_conquest.inc:2582 |  |
| `TT_VS_HERO2` |  | versus_conquest.inc:2582 |  |
| `TT_VS_HEROBYARENA` |  | options.c:964, options.c:977 | (with the Extra heroes mod: he is hero 4 there wearing the pick, heroes.c) |
| `TT_VS_HEROPCT` |  | twotowers_manual.c:21063, twotowers_manual.c:21064 |  |
| `TT_VS_HEROSFX` |  | versus.c:355, versus.c:355 | (3000: his steps, a little softer; 1.9.9: 0.75, was 0.4 -- "way too quiet") |
| `TT_VS_HITARC` |  | twotowers_manual.c:8857, twotowers_manual.c:8857, twotowers_manual.c:17099 (+3) | { /* (2.0.1) Versus: a player's blow or kick lands only in front of him -- within TT_VS_HITARC (100) degrees either side of where he * faces. A playtest: the Ent's kick (his moves fitted to his size) missed Gimli before him and threw player 2 behind him off *… |
| `TT_VS_HITDOWN` |  | twotowers_manual.c:5181, twotowers_manual.c:9116 | (v2, AI) him on the ground (falling, lying): the string under way ends there, as it does once he is well out of reach -- * the blows after a throw down went at the air or at a body lying (a fallen one is not hit, vs_on_ground). TT_VS_STRKEEP: * as before |
| `TT_VS_HITSCAN` |  | twotowers_manual.c:3324 | (research) who in the hit's argument |
| `TT_VS_HITSND` |  | twotowers_manual.c:9170, twotowers_manual.c:9170, twotowers_manual.c:9173 (+1) | (1.9.9: the flesh hit the game last played, as the comment says -- 0xE1 is the parry's clang) |
| `TT_VS_HITSTOPALL` |  | versus_hit_feel.inc:52 |  |
| `TT_VS_HITSTOPK` |  | versus_hit_feel.inc:30, versus_hit_feel.inc:30 |  |
| `TT_VS_HITSTOPMS` |  | versus_hit_feel.inc:53, versus_hit_feel.inc:53 |  |
| `TT_VS_HITTIME` |  | twotowers_manual.c:8957, twotowers_manual.c:9123, twotowers_manual.c:12491 |  |
| `TT_VS_HP` |  | twotowers_manual.c:8488, twotowers_manual.c:8488 | #define VS_TROLL_HP 4000 /* (1.9.9) Troll Battle: twice the health -- the clubs fell a troll in a few blows (a playtest). TT_VS_TROLLHP |
| `TT_VS_HPLOG` |  | twotowers_manual.c:7018 | (research) each hero's health going down, and how far apart they were |
| `TT_VS_HVV` |  | options.c:865 |  |
| `TT_VS_HWORDS` |  | twotowers_manual.c:12286 | (research) P1's words that changed (small integers only) |
| `TT_VS_I18NLOG` | new | lang.c:487 |  |
| `TT_VS_IA2NOLEAD` |  | versus_conquest_b48_nav.inc:299, versus_ia_nativa.inc:198, versus_ia_nativa.inc:288 |  |
| `TT_VS_IA6BUDGET` |  | versus_ia_nativa.inc:252 |  |
| `TT_VS_IA6ENGAGE` |  | versus_ia_nativa.inc:252 |  |
| `TT_VS_IA7MAX` |  | versus_conquest_b48_nav.inc:273 | if (!getenv("TT_VS_OLDIA7") && now - last7 &gt;= 1000u) { /* (IA7) |
| `TT_VS_IALOG` |  | versus_ia_nativa.inc:18 | remembers the admission; ia2_tick, 120 ms / 700 ms / 1.5 s later, puts the target back, drops a leader * that is not a character and refills the arrows (OnSpawn does not: word +0x304, max +0x306). * ia2_recent lets the order dedupes (IA1, CQ14O, cq_engage) re… |
| `TT_VS_JEFESDIR` | new | versus_jefes.inc:120 |  |
| `TT_VS_JF0LOG` | new | versus_jefes.inc:52, versus_jefes.inc:52, versus_jefes.inc:115 | if (e && coop_va_ok(e, 0x600u)) { jf1_boss(e, now); jf1_force_test(now); jf2_frame(e, now); } /* (JF1) his own set, (JF2) his fight on it |
| `TT_VS_JF1FORCE` | new | versus_jefes.inc:337, versus_jefes.inc:337 |  |
| `TT_VS_JF1LOG` | new | versus_jefes.inc:115 |  |
| `TT_VS_JF2STUNHITS` | new | versus_jefes.inc:824 | (JFGUARDBREAK) 5 blows, blocked ones too (svcl_apply) |
| `TT_VS_JF2TESTHITS` | new | versus_jefes.inc:796, versus_jefes.inc:796 | { /* (testing, TT_VS_JF2TESTHITS = ms) a 40-point blow on him by the game's own damage call every so often, while above 30 % |
| `TT_VS_JF2TESTKILL` | new | versus_jefes.inc:797 |  |
| `TT_VS_JF2VUL` | new | versus_jefes.inc:835 |  |
| `TT_VS_JF3DUMP` | new | versus_jefes.inc:724 | (JF3K) the instance around the clip words: what stops a clip from moving on |
| `TT_VS_JF3FAR` | new | versus_cqboss.inc:402, versus_cqboss.inc:534, versus_cqboss.inc:539 (+1) | (TT_VS_JF3FAR: testing, any distance) |
| `TT_VS_KDLOG` |  | twotowers_manual.c:21216 | if (h &lt;= 0) { MEM32(f + 0x2FC) = 1; vs4_set_down(v, now); tt_dbg("[VS4] P%d down (by P%d)\n", v + 1, by + 1); } /* (his fall counted once, vs4_frame) |
| `TT_VS_KEEPCAMANGLE` |  | twotowers_manual.c:11034 | (1.9.7) the level camera's turn (+0x60, last +0x84; about 0 elsewhere): on the Road to Helm's Deep it swung all about without the level's camera records, and the stick goes by it -- every hero ran in circles there |
| `TT_VS_KEEPCAST` |  | twotowers_manual.c:6558 | if (tt_vs_on() && rec &gt;= 0x10000u && vs_cq_army_cut(rec)) { eax = 0; esp += 12; return; } /* (C7L1) |
| `TT_VS_KEEPNAME` |  | twotowers_manual.c:6069 | static int vs_keep_type(uint32_t t, const char *n) /* (research) TT_VS_KEEPTYPES=5,11 keeps those types; TT_VS_KEEPNAME=prefix,prefix |
| `TT_VS_KEEPNULLMSG` |  | twotowers_manual.c:15162 |  |
| `TT_VS_KEEPORIGINPROPS` |  | twotowers_manual.c:9315 |  |
| `TT_VS_KEEPPM` |  | twotowers_manual.c:9867 |  |
| `TT_VS_KEEPPUSH` |  | twotowers_manual.c:10231 |  |
| `TT_VS_KEEPROHIRRIM` |  | twotowers_manual.c:6271 |  |
| `TT_VS_KEEPSEAMS` |  | twotowers_manual.c:10407 |  |
| `TT_VS_KEEPSECTORS` |  | twotowers_manual.c:12316 | (2.0.0: Westfold too -- its lost ground and player 1 were the heroes set under the ground, vs_place now) |
| `TT_VS_KEEPSTART` |  | twotowers_manual.c:6559, twotowers_manual.c:12015 | if (tt_vs_on() && rec &gt;= 0x10000u && vs_cq_army_cut(rec)) { eax = 0; esp += 12; return; } /* (C7L1) |
| `TT_VS_KEEPTHIN` |  | twotowers_manual.c:10444 | (1.9.9) not on the Hornburg Courtyard: its pathmap's walls round the yard are one cell thick with (unwalkable) open cells * past them, so they were taken for thin walls and opened -- the heroes walked out through the west wall into the stone and * fell, and t… |
| `TT_VS_KEEPTYPES` |  | twotowers_manual.c:6069 | static int vs_keep_type(uint32_t t, const char *n) /* (research) TT_VS_KEEPTYPES=5,11 keeps those types; TT_VS_KEEPNAME=prefix,prefix |
| `TT_VS_KEEPUPGRADES` |  | twotowers_manual.c:5716 | (Versus) the pause list (cursor 0x4B5800, items 0x4B5808: Options, Exit to Menu, |
| `TT_VS_KICKFALLMS` |  | twotowers_manual.c:10075, twotowers_manual.c:10075 | (1.9.9) only a kick off a ledge ends the round: a hero who walks or falls off on his own is just put back * (a playtest: "it should only register a round as won if someone is kicked off a ledge") |
| `TT_VS_KICKPCT` |  | twotowers_manual.c:3384, twotowers_manual.c:3384, twotowers_manual.c:21100 (+1) | { /* (1.9.7) a kick (the knock back, B) all but harmless: it throws him back, the blows do the harm -- at most * TT_VS_KICKPCT (2) per cent of his health a kick, whatever the game's contact said (Eomer's felled the * Uruk-hai at a blow, reported) |
| `TT_VS_KICKTEST` |  | twotowers_manual.c:12580, twotowers_manual.c:12580 | (test) player 1 "kicks" player 4: the game's knock back on him |
| `TT_VS_KILLLOG` |  | twotowers_manual.c:11625 | else { uint32_t h = coop_hero_n(w); int q = h &gt;= 0x10000u ? vs_src_player(MEM32(h + 0x4BC)) : 0; if (q &gt; 0 && q - 1 != w) k = q - 1; } /* (2.0.1: the game's own last attacker of his) |
| `TT_VS_KNOCK1V1` |  | twotowers_manual.c:10828 | (2.0.1: one on one too -- the death, not a knockdown; the next round stands him up, vs_frame) |
| `TT_VS_KNOCKDIST` |  | twotowers_manual.c:9074, twotowers_manual.c:9074, twotowers_manual.c:21189 (+1) |  |
| `TT_VS_KODEATHSHOTS` |  | versus_ko.inc:47, versus_ko.inc:50 |  |
| `TT_VS_KOHIDE` |  | versus_ko.inc:12, versus_ko.inc:66, versus_ko.inc:66 |  |
| `TT_VS_KOPROBE` |  | twotowers_manual.c:21356, twotowers_manual.c:21358 |  |
| `TT_VS_LEASH` |  | twotowers_manual.c:11503, twotowers_manual.c:11503 | (2.0.1: none -- every player free to go anywhere on the map; player 1 rubber-banded far from player 2, a playtest) |
| `TT_VS_LEASHON` |  | twotowers_manual.c:11500 | (2.0.4) Versus without a leash for any player (a playtest: they were put back by each other, player 1 the most): the arenas' * soft pull and 4 s put-back (versus_arena.inc) and three and four players' 21 units off -- only the map's edge holds them. * TT_VS_LE… |
| `TT_VS_LEGACYCAM` |  | twotowers_manual.c:11159, twotowers_manual.c:11482 | { /* (2.0.4) Gates of Moria, Amon Hen, Fangorn and the Plains of Rohan: 2.0.3's camera again (vs_camera_legacy, with its 3 and 4 * players), following the fight over the whole map -- the bounded arena camera stopped short of players who went too far * (a play… |
| `TT_VS_LIFT` |  | twotowers_manual.c:10083, twotowers_manual.c:10083 | (1.9.9) a hero set on a new spot: so far above the height he came from (TT_VS_LIFT, 8 units) that he drops onto the ground * there -- the ground's height is not known, and set under a rise he sank through it |
| `TT_VS_LOG` |  | twotowers_manual.c:6568 | (Versus) the level's cast and story are not made: its other characters (type 2 companions, 3 enemies), the * story's logic (5 damage zones, 11 the script's objects: triggers, waypoints, the battle manager; 19 trigger * volumes), its cut-scenes (16) and the co… |
| `TT_VS_LONGSTR` |  | twotowers_manual.c:4815, twotowers_manual.c:4817, twotowers_manual.c:4818 | (VSLEARN) |
| `TT_VS_LOOP` |  | twotowers_manual.c:12632 | (B10b: 30 s with the buttons, or one chosen) |
| `TT_VS_MATLOG` |  | twotowers_manual.c:12294 |  |
| `TT_VS_MENUSTART` |  | twotowers_manual.c:19112 |  |
| `TT_VS_MODE` |  | options.c:1154 | (Find the Shield: TT_VS_MODE=1, testing only) |
| `TT_VS_MOVIES` |  | twotowers_manual.c:8538 | int tt_vs_frozen(void) { return tt_vs_on() && (vs_state == 3 \|\| !vs_have); } /* (and before the first round: nobody moves until the countdown ends) |
| `TT_VS_MUSDUMP` |  | twotowers_manual.c:12366 | (research) |
| `TT_VS_MUSICGAIN` |  | twotowers_manual.c:12051, twotowers_manual.c:12051 | { /* (1.9.7) the arena's battle music under the fight: its streams at TT_VS_MUSICGAIN (0.45), the characters' 3D * sounds at TT_VS_SFXGAIN (1.4); back to 1 out of Versus (tt_vs_audio_restore from the main tick) |
| `TT_VS_MUSICLOG` |  | twotowers_manual.c:19139 |  |
| `TT_VS_MUSIDX` |  | versus.c:165, versus.c:165 | (test) |
| `TT_VS_N` |  | options.c:701, options.c:834, options.c:842 (+1) | (test runs of three or four: the extra players the CPU unless told) |
| `TT_VS_NAMEY` |  | versus_ui10.inc:41, versus_ui10.inc:41 |  |
| `TT_VS_NBOMB` |  | twotowers_manual.c:6278, twotowers_manual.c:6278 | h ^= h &gt;&gt; 16; h *= 0x85EBCA6Bu; h ^= h &gt;&gt; 13; h *= 0xC2B2AE35u; h ^= h &gt;&gt; 16; /* (a full mix: names a letter apart -- "..cartB_gate", "..cartC_gate" -- came out alike) |
| `TT_VS_NENEMY` |  | twotowers_manual.c:6160, twotowers_manual.c:6160, versus_svvar.inc:112 | (B19 Survival: 8, every one of them) |
| `TT_VS_NEWMODES` |  | options.c:646 | Survival and Conquest (menus.c mm_sv_on): on; TT_VS_NEWMODES=0: not there |
| `TT_VS_NO4P` |  | options.c:773, twotowers_manual.c:20940 |  |
| `TT_VS_NO8P` |  | options.c:835 | (B12: 5 to 8, a probe) |
| `TT_VS_NO9HUMAN` |  | versus_ai9.inc:29, versus_ai9.inc:70 |  |
| `TT_VS_NO9RETREAT` |  | versus_ai9.inc:29, versus_ai9.inc:125 |  |
| `TT_VS_NO9SEP` |  | versus_ai9.inc:29, versus_ai9.inc:93 |  |
| `TT_VS_NO9SPLIT` |  | versus_ai9.inc:29, versus_ai9.inc:48, versus_ai9.inc:53 | 1 the split: does q count on a target of me's (with sides, its own side only) |
| `TT_VS_NO9TACT` |  | versus_ai9.inc:29, versus_ai9.inc:85, versus_ai9.inc:152 (+2) |  |
| `TT_VS_NOALLPROPHIT` |  | twotowers_manual.c:19744 |  |
| `TT_VS_NOANYCAM` |  | twotowers_manual.c:6561 |  |
| `TT_VS_NOASSIST` |  | versus_hit_assist.inc:10 | its maker's @FlagAttacking (+0x466) is up: player 1's from the box's first frame, the others' (their own motions in * player 1's hero machine) for 100-150 ms of it. Bot runs (b9an): 2 swings in 3 by players 2-4 passed a foe within reach * in front, untouched;… |
| `TT_VS_NOATKFLAG` |  | versus_hit_assist.inc:11 | its maker's @FlagAttacking (+0x466) is up: player 1's from the box's first frame, the others' (their own motions in * player 1's hero machine) for 100-150 ms of it. Bot runs (b9an): 2 swings in 3 by players 2-4 passed a foe within reach * in front, untouched;… |
| `TT_VS_NOBATTLEMGR` |  | twotowers_manual.c:6560 |  |
| `TT_VS_NOBLAST` |  | twotowers_manual.c:9269 |  |
| `TT_VS_NOBOMBAIM` |  | twotowers_manual.c:7379 |  |
| `TT_VS_NOBOMBSHAKE` |  | twotowers_manual.c:9276 | the level's own camera shake by it (camShakeObj, kept with the camera's objects; the story set them off): its @Activate |
| `TT_VS_NOCAM` |  | twotowers_manual.c:10907, twotowers_manual.c:11160, twotowers_manual.c:11401 (+1) |  |
| `TT_VS_NOCAMLOS` |  | twotowers_manual.c:10978 |  |
| `TT_VS_NOCAMREDO` |  | twotowers_manual.c:3047 | (Versus: ours, before the frame's view is made of it) |
| `TT_VS_NOCAMS` |  | twotowers_manual.c:6562 | (the level's camera: its paths, parameters, transitions and trigger planes; 1.9.7: the display changes as the heroes move between parts (dfxChange*: left out, the parts past where they began were never shown -- Gates of Moria, Fangorn); and Orthanc's CenterCa… |
| `TT_VS_NOCOVER` |  | menus.c:1764 |  |
| `TT_VS_NODFX` |  | twotowers_manual.c:6561 |  |
| `TT_VS_NODMGNUM` |  | versus_hit_feel.inc:46, versus_hit_feel.inc:90 |  |
| `TT_VS_NODROP` |  | versus_ai5.inc:273 |  |
| `TT_VS_NODZ` |  | twotowers_manual.c:4535 | (25 degrees off him) |
| `TT_VS_NOEDGE` |  | twotowers_manual.c:4968, twotowers_manual.c:5033, twotowers_manual.c:5075 (+3) | (block 5, log: the edge stopped it) |
| `TT_VS_NOEDGEGUARD` |  | twotowers_manual.c:9985, twotowers_manual.c:10034, twotowers_manual.c:20510 |  |
| `TT_VS_NOENEMIES` |  | twotowers_manual.c:6136, versus.c:186, versus_survival.inc:2788 | (B28: Conquest from the menu) |
| `TT_VS_NOENTHANDS` |  | twotowers_manual.c:11855 |  |
| `TT_VS_NOENTHIDE` |  | twotowers_manual.c:11828 |  |
| `TT_VS_NOENTJUDGE` |  | twotowers_manual.c:11729 |  |
| `TT_VS_NOENTREACH` |  | twotowers_manual.c:11868 | (2.0.0) the level's enemies keep off his bulk -- 4.5 units off, past the sweep's 3 -- and his |
| `TT_VS_NOEXTRASKIN` |  | heroes.c:5577 |  |
| `TT_VS_NOFALLLOSS` |  | twotowers_manual.c:9986, twotowers_manual.c:10003, twotowers_manual.c:10014 (+2) | if (zmax - z &lt; 2.5f && (z &gt; vs_safe[w][2] - 40.0f \|\| (!getenv("TT_VS_OLDFALL") && z &gt; vs_floor(x, y)))) { /* (landed lower, not falling still: his new ground becomes * safe once he stands -- 1.9.9: any drop, so long as he is above the level's lowest ground th… |
| `TT_VS_NOFEEL` |  | versus_hit_feel.inc:11, versus_hit_feel.inc:73 | - TT_VS_NOHITSTOP: a hit-stop -- the world's time slowed to TT_VS_HITSTOPK (0.15) for TT_VS_HITSTOPMS (60 ms; a heavy * blow, 12 per cent of his health or more, 1.6 times that), only when a person struck or was struck (TT_VS_HITSTOPALL: the * CPU's blows amon… |
| `TT_VS_NOFIGPORT` |  | heroes.c:10199 |  |
| `TT_VS_NOFLANK` |  | versus_ai5.inc:251 |  |
| `TT_VS_NOFLEE` |  | twotowers_manual.c:11893 | if (on[w] && (who[w] != h \|\| !coop_down[w])) { if (hid[w]) vs_show(who[w], 1); on[w] = hid[w] = 0; } /* (stood up again: seen again) |
| `TT_VS_NOFOEHITSND` |  | twotowers_manual.c:12476 | (2.0.0) an enemy's health dropping (any blow, any shot): the hit's sound at him, through the port's |
| `TT_VS_NOFOERESET` |  | twotowers_manual.c:8525 |  |
| `TT_VS_NOFREE` |  | twotowers_manual.c:12081 | if (getenv("TT_VS_STUCKFIX")) { vs_pushloop_frame(); vs_turnfix_frame(); } /* (2.0.3, later: the stuck troll's helps off -- a playtest asked for them gone; TT_VS_STUCKFIX: on) |
| `TT_VS_NOFREEPUT` |  | twotowers_manual.c:12117 | (still held: back on his last safe ground) |
| `TT_VS_NOGATES` |  | twotowers_manual.c:10485 | static int in[VS_MAXP][8]; static unsigned lv = ~0u; uint32_t lvl = MEM32(0x1BB2A4u); int w, g, nh = tt_coop_nplayers() &gt; VS_MAXP ? VS_MAXP : tt_coop_nplayers(), ng = (int)(sizeof vs_gate_tab / sizeof vs_gate_tab[0]); /* (C2: every player) |
| `TT_VS_NOGRIDSPOTS` |  | twotowers_manual.c:18058 |  |
| `TT_VS_NOGROUNDPLACE` |  | twotowers_manual.c:9652 |  |
| `TT_VS_NOGUARD4` |  | twotowers_manual.c:21246, versus_hit_assist.inc:41 | { /* his guard held, facing the striker: parried |
| `TT_VS_NOGUARDBREAK` |  | twotowers_manual.c:8246 |  |
| `TT_VS_NOHEAVYDOWN` |  | twotowers_manual.c:21199 | (v2, AI) the blows that throw him down |
| `TT_VS_NOHITFLASH` |  | versus_hit_feel.inc:50 |  |
| `TT_VS_NOHITRUMBLE` |  | versus_hit_feel.inc:35, versus_hit_feel.inc:60 | { static int k; char bys[8]; snprintf(bys, sizeof bys, by &gt;= 0 ? "P%d" : "?", by + 1); /* (? : no blow of ours on him in the last 250 ms) |
| `TT_VS_NOHITSND` |  | twotowers_manual.c:9169 |  |
| `TT_VS_NOHITSTOP` |  | versus_hit_feel.inc:52 |  |
| `TT_VS_NOINTRO` |  | twotowers_manual.c:10733, versus_conquest.inc:3453, versus_conquest.inc:3462 (+3) | if (sv_on()) sv8e_hint(); /* (F8E) |
| `TT_VS_NOJIGGLE` |  | twotowers_manual.c:9621 |  |
| `TT_VS_NOKEEP` |  | menus.c:526 |  |
| `TT_VS_NOKNOCKPUSH` |  | twotowers_manual.c:9060, twotowers_manual.c:21182 |  |
| `TT_VS_NOLEASH` |  | twotowers_manual.c:11514, twotowers_manual.c:21342 | (v2: with three or four, vs4_leash's rule for all) |
| `TT_VS_NOMAPWALL` |  | twotowers_manual.c:11528, twotowers_manual.c:21346 | (not one knocked flying: a kick off a ledge still throws him off) |
| `TT_VS_NOMODELCENTRE` |  | twotowers_manual.c:9919 |  |
| `TT_VS_NOMOREHEALTH` |  | twotowers_manual.c:9541 | (2.0.1) more health about the map: 3 to 5 in all by its size, at the level's own good standing places, |
| `TT_VS_NOMSGQUEUE` |  | twotowers_manual.c:8756, versus_conquest.inc:3829, versus_survival.inc:9784 (+3) | n.posted = now; /* (UI9A) |
| `TT_VS_NOMUSIC` |  | twotowers_manual.c:10759, versus.c:178 | (1.9.9) once a level load (coop_level_n), not once a level index: the second match on an arena (Amon Hen twice * running, a playtest) had no music at all |
| `TT_VS_NOMUSICWATCH` |  | twotowers_manual.c:12067 | (2.0.3) the music gone quiet in a round: started again. A playtest: no |
| `TT_VS_NOP1SKIN` |  | heroes.c:10146, heroes.c:10151 | Mount Doom: Isildur's level -- hero 4 there, wearing the pick |
| `TT_VS_NOPARRYSND` |  | twotowers_manual.c:9186 |  |
| `TT_VS_NOPATHROOM` |  | twotowers_manual.c:12365 | (test) |
| `TT_VS_NOPICKUPS` |  | twotowers_manual.c:9526 |  |
| `TT_VS_NOPORTHOLD` |  | twotowers_manual.c:12163 |  |
| `TT_VS_NOPROJ` |  | twotowers_manual.c:7483 |  |
| `TT_VS_NOPVP` |  | twotowers_manual.c:15502 |  |
| `TT_VS_NORAY` |  | twotowers_manual.c:11064, versus_walkdump.inc:314 |  |
| `TT_VS_NOREDIE` |  | twotowers_manual.c:8423 | (B9) Versus: the level script's death (@ObjectDie) of the round's last blow can come after the round's revival, him at * full health then: taken as his going down, the countdown waited on him for good (bots: 5 runs stuck). Passed over while he * has more than… |
| `TT_VS_NORESPIC` |  | twotowers_manual.c:13442 |  |
| `TT_VS_NORESTART` |  | menus.c:1866, menus.c:1950, menus.c:2878 | (1.9.9) the restart note at the top: its title the match, its line the round (B10b: its third line the bots' level) |
| `TT_VS_NORESULTS` |  | twotowers_manual.c:8543, twotowers_manual.c:8664, twotowers_manual.c:8671 (+4) | (The128ReBits v2, B10b) the end of a match's buttons (versus_end10.inc; the pads and the mouse in menus.c): tt_vs_end_choice * 1 Rematch, 2 Swap sides, 3 Change heroes -- live 1.5 s after the match is won (a blow pressed at the end chooses nothing); * the res… |
| `TT_VS_NORIM` |  | twotowers_manual.c:4878 |  |
| `TT_VS_NORINGOUT` |  | twotowers_manual.c:9068, twotowers_manual.c:11550 | { /* (2.0.1) at a ledge with a rim the game's push stops at: on Orthanc's top (no further than 33 units from its middle, the * parapet's ring; the summit's square is walled: none there), a kick that finds him within 9 units of it carries him over (a playtest:… |
| `TT_VS_NOSFXVOL` |  | twotowers_manual.c:6562 | (the level's camera: its paths, parameters, transitions and trigger planes; 1.9.7: the display changes as the heroes move between parts (dfxChange*: left out, the parts past where they began were never shown -- Gates of Moria, Fangorn); and Orthanc's CenterCa… |
| `TT_VS_NOSHIELDSND` |  | twotowers_manual.c:11679 | { /* (1.9.9) the shield's own sounds, as on the campaign's shield orcs: the blow rings on it (0x82EB0's clang for a * blocked blow, 0xDD), the orc grunts under it; its breaking, the heavier crack (0xE1 with it) and his cry. * TT_VS_NOSHIELDSND: none |
| `TT_VS_NOSPREAD` |  | twotowers_manual.c:12036, twotowers_manual.c:12192, twotowers_manual.c:12197 (+1) | { extern int tt_vs_spot_from(float x0, float y0, float lo, float want, float hi, float *p); extern int tt_vs_spot_from_good(float x0, float y0, float lo, float want, float hi, float *p); float q[3]; /* (1.9.9) player 2 at one of the level's own points that fa… |
| `TT_VS_NOSTABRULE` |  | twotowers_manual.c:9000 |  |
| `TT_VS_NOSTANCEFIX` |  | twotowers_manual.c:19711 |  |
| `TT_VS_NOSTATS` |  | versus_ai9.inc:238 |  |
| `TT_VS_NOSTRAIM` |  | twotowers_manual.c:5346 | (v2, AI: him off to its side mid-string -- the next blow turned on him; |
| `TT_VS_NOSWINGJUDGE` |  | twotowers_manual.c:8865, twotowers_manual.c:9133, twotowers_manual.c:21156 | (1.9.9) judged on every arena, not only where the game's own contact never lands: that contact needs the blade to * sweep through the other, so a blow from the side or behind -- or on Frodo, small and close -- often missed (a playtest: * "only if their oppone… |
| `TT_VS_NOTGT` |  | twotowers_manual.c:7403, versus_arrow.inc:50 | (test) |
| `TT_VS_NOTURN` |  | twotowers_manual.c:5340 | (v2, AI) a string's first button only facing him: a third of the swings were at no one, him behind (the stick let go * after its step back or its circling). Turned to him with the stick for up to 0.5 s, then the string goes anyway |
| `TT_VS_NOTURNFIX` |  | twotowers_manual.c:10329 |  |
| `TT_VS_NOUNSTICK` |  | twotowers_manual.c:10347 | COOP_PS float px[VS_MAXP], py[VS_MAXP], sx[VS_MAXP], sy[VS_MAXP], sz2[VS_MAXP]; COOP_PS uint32_t tmv[VS_MAXP], tstep[VS_MAXP], hold[VS_MAXP]; COOP_PS int steps[VS_MAXP]; COOP_PS unsigned lv = ~0u; /* (C2: every player) |
| `TT_VS_NOUPFIX` |  | versus_ai9.inc:218 |  |
| `TT_VS_NOVIEWEYE` |  | twotowers_manual.c:3051 |  |
| `TT_VS_NOVOICES` |  | versus.c:463 |  |
| `TT_VS_NOVSHOTS` |  | twotowers_manual.c:8896, versus_arrow.inc:8 | if(vs_b4_on())return; /* native contact owns projectile damage and shot statistics |
| `TT_VS_NOWALKFREE` |  | twotowers_manual.c:10261 |  |
| `TT_VS_ORTHFLOOR` |  | twotowers_manual.c:10006, twotowers_manual.c:10006 |  |
| `TT_VS_ORTHLEVELCAM` |  | twotowers_manual.c:10936, twotowers_manual.c:11208 | (1.9.7) Orthanc: the story's own circling camera |
| `TT_VS_ORTHLOG` |  | twotowers_manual.c:11546, twotowers_manual.c:11547 |  |
| `TT_VS_ORTHMAX` |  | twotowers_manual.c:11544, twotowers_manual.c:11544 | if (MEM32(0x1BB2A4u) == 12u && vs_have && !getenv("TT_VS_ORTHNOWALL")) { /* (1.9.9) Orthanc's summit: no further than TT_VS_ORTHMAX (33) units * from the tower's middle. Its pathmap has no edge there (open all round, the parapet's ring half walkable), so a he… |
| `TT_VS_ORTHNOWALL` |  | twotowers_manual.c:9994, twotowers_manual.c:10006, twotowers_manual.c:10674 (+2) | (1.9.9) Orthanc's summit (level 13): inside its walls, 15.8 units each way -- |
| `TT_VS_ORTHR` |  | twotowers_manual.c:12206, twotowers_manual.c:12206 | if (MEM32(0x1BB2A4u) == 12u && !getenv("TT_VS_ORTHSTART")) { /* (1.9.7) Orthanc: its camera circles the tower's middle * (0, 0), looking in from outside the hero (as in the story, observed: the eye 20 units further out, 8.5 up), so * the stick's left and righ… |
| `TT_VS_ORTHSQ` |  | twotowers_manual.c:11536, twotowers_manual.c:11536 | if (MEM32(0x1BB2A4u) == 13u && vs_have && !getenv("TT_VS_ORTHNOWALL")) { /* (1.9.9) Orthanc's summit (level 13): inside its walls, 15.8 units each way -- * a kick or a push that would carry him through them stops there |
| `TT_VS_ORTHSTART` |  | twotowers_manual.c:12202 | (1.9.7) Orthanc: its camera circles the tower's middle |
| `TT_VS_OUT` |  | twotowers_manual.c:6063 | (snprintf: declared near the top) |
| `TT_VS_OWNEXP` |  | twotowers_manual.c:7712, twotowers_manual.c:11923 | (1.9.7, Versus: at the top level, the bar full) |
| `TT_VS_OWNUPGRADES` |  | twotowers_manual.c:3226, twotowers_manual.c:3246, versus_g8.inc:70 (+1) |  |
| `TT_VS_P1MOVELOG` |  | twotowers_manual.c:12166 | (research) |
| `TT_VS_P1SKIN` |  | heroes.c:7678, heroes.c:7678 | testing: Versus on Mount Doom, player 1 a retail hero |
| `TT_VS_P1TELE` |  | twotowers_manual.c:12077, twotowers_manual.c:12078 | (testing: "x,y,z,ms" -- player 1 put there once) |
| `TT_VS_P2AT` |  | twotowers_manual.c:12499, twotowers_manual.c:12500 | (test: player 2 put on a spot, his ammo 3) |
| `TT_VS_P2FOLLOW` |  | twotowers_manual.c:12066 | (test) |
| `TT_VS_PACE` |  | twotowers_manual.c:4755, twotowers_manual.c:4787 |  |
| `TT_VS_PARRYSND` |  | twotowers_manual.c:9185, twotowers_manual.c:9185 |  |
| `TT_VS_PICKLOG` |  | twotowers_manual.c:6571, twotowers_manual.c:9361, twotowers_manual.c:9396 (+2) | (research) the level's pickups' records |
| `TT_VS_PICKTEST` |  | twotowers_manual.c:9529, twotowers_manual.c:9529 |  |
| `TT_VS_PICKTEST2` |  | twotowers_manual.c:12512 | (test) each 4 s a pickup of the next kind under player 1, his health and ammo lowered first |
| `TT_VS_PKAGE0` |  | twotowers_manual.c:9437, twotowers_manual.c:12493 | (test: its age kept new -- the item never grew in: only the glow showed) |
| `TT_VS_PKAMMO` |  | twotowers_manual.c:9521, twotowers_manual.c:9521 |  |
| `TT_VS_PKATSTART` |  | twotowers_manual.c:9533, twotowers_manual.c:10717, twotowers_manual.c:10782 | (where they stand now) |
| `TT_VS_PKGLOW` |  | twotowers_manual.c:9506, twotowers_manual.c:9506 | (2.0.1: 3, was 4 -- the level's pool of drops shared by more of them) |
| `TT_VS_PKHEALTH` |  | twotowers_manual.c:9521, twotowers_manual.c:9521 |  |
| `TT_VS_PKTEST3` |  | twotowers_manual.c:12507 | (test) player 1 hurt and short, put on the health then an ammo pickup |
| `TT_VS_PKTEST4` |  | twotowers_manual.c:12502 | (test) player 1 at full health on the health pickup (not taken), then hurt there (taken) |
| `TT_VS_PKTEST5` |  | twotowers_manual.c:9490 | (test) the level's pickups that show, and player 1 hurt on the first health one |
| `TT_VS_PLACEUP` |  | twotowers_manual.c:9680, twotowers_manual.c:9680 | (a short drop onto it: set on it exactly the model was often never drawn, below) |
| `TT_VS_PLAINSALLIN` |  | twotowers_manual.c:18336 | (2.1) not on the Plains of Rohan: there the level's own test -- with every part "in", the heroes on its |
| `TT_VS_PLTEST` |  | twotowers_manual.c:10211, twotowers_manual.c:10242, twotowers_manual.c:10242 (+3) | (under 1.25 units in the half second: 2.5 a second) |
| `TT_VS_PMDUMP` |  | twotowers_manual.c:10409, twotowers_manual.c:10411, twotowers_manual.c:10474 (+1) | (test) each pathmap's cells, a PGM |
| `TT_VS_PMGRID` |  | twotowers_manual.c:21391, twotowers_manual.c:21392 | (research) the open ground over a box, once a level |
| `TT_VS_PMLIST` |  | twotowers_manual.c:10850 |  |
| `TT_VS_PMNEAR` |  | twotowers_manual.c:12151 | (research) the pathmap's own cells round each hero |
| `TT_VS_PMRAW` |  | twotowers_manual.c:21382, twotowers_manual.c:21383 | (research) one pathmap's cells |
| `TT_VS_POSLOG` |  | twotowers_manual.c:11511, twotowers_manual.c:12274, twotowers_manual.c:12321 | if (lvl != coop_level_n \|\| vs_state == 3) { lvl = coop_level_n; for (w = 0; w &lt; 2; w++) { px[w] = MEMF(h[w] + 0xF0); py[w] = MEMF(h[w] + 0xF4); } memset(was_walk, 0, sizeof was_walk); return; } /* (2.0.0: was_walk too -- left at 1 from * the last arena, on th… |
| `TT_VS_PROJFLIP` |  | twotowers_manual.c:2232 | (Versus) a hero's arrow or thrown axe: the update skips any character of the shooter's side (roles 1, 2, 0x17) * it touches. For its update the other hero is an enemy (role 3), then a hero again |
| `TT_VS_PROPDEACT` |  | twotowers_manual.c:12334 | (test: @Deactivate, vtable +0x30 with 0) |
| `TT_VS_PROPLIST` |  | twotowers_manual.c:12076 | (testing) |
| `TT_VS_PROPLOG` |  | twotowers_manual.c:12332 | { uint32_t a1[1]; a1[0] = o; tt_gcall(0x000C67B0u, 0x0043C5E8u, 1, a1); } /* (@ObjectCollisionOff: out of the collision world, 0x43C5E8) |
| `TT_VS_PROPSINK` |  | twotowers_manual.c:12335, twotowers_manual.c:12335, twotowers_manual.c:12335 | if (getenv("TT_VS_PROPDEACT")) { uint32_t a1[1]; a1[0] = 0; tt_gcall(MEM32(MEM32(o) + 0x30u), o, 1, a1); } /* (test: @Deactivate, vtable +0x30 with 0) |
| `TT_VS_PROPSOFF` |  | twotowers_manual.c:12327 | (1.9.9: off unless asked -- the props are the level's breakables, the log across Amon Hen's path too: without their collision no blow broke anything, a playtest) |
| `TT_VS_PXDROP` |  | twotowers_manual.c:20511, twotowers_manual.c:20511 |  |
| `TT_VS_PXRING` |  | twotowers_manual.c:20228 | (2.0.4) no Perfect ring in Versus, as players 1 and 2 have none there (co-op keeps it) |
| `TT_VS_RAYLOG` |  | twotowers_manual.c:11272 |  |
| `TT_VS_REACH` |  | twotowers_manual.c:9095, twotowers_manual.c:9095, twotowers_manual.c:21043 (+1) |  |
| `TT_VS_REALDEATH` |  | twotowers_manual.c:10828, twotowers_manual.c:12429, twotowers_manual.c:20549 | (2.0.1: one on one too -- the death, not a knockdown; the next round stands him up, vs_frame) |
| `TT_VS_REC7` | new | heroes.c:957, heroes.c:1068 | { /* (REC7) anim_jefes/auditoria/recambios.tsv: the seven swaps measured in Blender (a slot with a defect taken * out of its own pool, the clean one of the same list kept). Low/medium confidence: A/B only, TT_VS_REC7=1 turns * them on (default off: the old po… |
| `TT_VS_RESETSPOTS` |  | twotowers_manual.c:9811, twotowers_manual.c:10673 | (2.0.0: Westfold) |
| `TT_VS_RESOVL` |  | twotowers_manual.c:13589 | int tt_vs_res_overlay(CoopOvlQuad *q) /* (coop_overlay) the panel behind the results |
| `TT_VS_RESTARTTEST` |  | twotowers_manual.c:12024, twotowers_manual.c:12024 | (test) the restart asked once |
| `TT_VS_RINGOUT` |  | twotowers_manual.c:9069, twotowers_manual.c:9069 |  |
| `TT_VS_RINGR` |  | twotowers_manual.c:9068, twotowers_manual.c:9068 | { /* (2.0.1) at a ledge with a rim the game's push stops at: on Orthanc's top (no further than 33 units from its middle, the * parapet's ring; the summit's square is walled: none there), a kick that finds him within 9 units of it carries him over (a playtest:… |
| `TT_VS_ROHANANY` |  | twotowers_manual.c:18039, twotowers_manual.c:18058 | (1.9.9, the Plains of Rohan: the |
| `TT_VS_SAFEWIN` |  | twotowers_manual.c:10025, twotowers_manual.c:10025 | (2.0.0: 1 s, was 0.45 -- under 35 frames a second the eight samples, 50 ms apart at least, spanned more and none ever counted) |
| `TT_VS_SECBOX` |  | twotowers_manual.c:12284 |  |
| `TT_VS_SECLOG` |  | twotowers_manual.c:12289 | (research) which sector each hero is in |
| `TT_VS_SFXGAIN` |  | twotowers_manual.c:12052, twotowers_manual.c:12052 |  |
| `TT_VS_SHAREDCPU` |  | twotowers_manual.c:4924, twotowers_manual.c:5397 |  |
| `TT_VS_SHIELDBREAKTEST` |  | twotowers_manual.c:12551, twotowers_manual.c:12551 | (test) blows on the shield |
| `TT_VS_SHIELDHITS` |  | twotowers_manual.c:11664, twotowers_manual.c:11664, twotowers_manual.c:11671 (+1) |  |
| `TT_VS_SHIELDKIND` |  | twotowers_manual.c:9737, twotowers_manual.c:9737 |  |
| `TT_VS_SHIELDTEST` |  | twotowers_manual.c:9782 | (testing: player 1 to the shield) |
| `TT_VS_SHOTCONE` |  | twotowers_manual.c:8909, twotowers_manual.c:8909, twotowers_manual.c:8936 (+1) | else { /* (2.0.1) only one he aims at: within TT_VS_SHOTCONE (35) degrees of where he faces and 40 units -- the one he has locked * on if he is so, else the best in line. A playtest: player 1's arrows found player 4 from anywhere, any way he faced * (the near… |
| `TT_VS_SHOTS` |  | twotowers_manual.c:12407, twotowers_manual.c:12407, twotowers_manual.c:12415 (+1) | if (getenv("TT_VS_SPOTTOUR") && vs_state == 0 && now - vs_round_t0 &gt; 2000u) { /* (test) the heroes taken to each start point in turn, a frame at each |
| `TT_VS_SHOTSMS` |  | twotowers_manual.c:12416, twotowers_manual.c:12416 | if (getenv("TT_VS_SHOTS") && vs_state == 0) { COOP_PS uint32_t nx; COOP_PS int k; extern void xbox_PresentDumpRequest(const char *path); char pth[300]; uint32_t el = now - vs_round_t0; /* (test) a frame each second of play |
| `TT_VS_SHOTSN` |  | twotowers_manual.c:12416, twotowers_manual.c:12416 | if (getenv("TT_VS_SHOTS") && vs_state == 0) { COOP_PS uint32_t nx; COOP_PS int k; extern void xbox_PresentDumpRequest(const char *path); char pth[300]; uint32_t el = now - vs_round_t0; /* (test) a frame each second of play |
| `TT_VS_SHSHOT` |  | twotowers_manual.c:11673, twotowers_manual.c:11673, twotowers_manual.c:12422 (+1) | (testing) |
| `TT_VS_SMALLCD` |  | twotowers_manual.c:13755 | the countdown in the rating word's big letters, in the middle |
| `TT_VS_SNDFAR` |  | twotowers_manual.c:19336 |  |
| `TT_VS_SNDNEAR` |  | twotowers_manual.c:19337, twotowers_manual.c:19337 |  |
| `TT_VS_SPAWNLOG` | new | twotowers_manual.c:14894 | (E0, research) what a mode's level loads: every placed record, for the empty-map loader |
| `TT_VS_SPOTIDX` |  | twotowers_manual.c:18088, twotowers_manual.c:18088, twotowers_manual.c:18125 | (test) |
| `TT_VS_SPOTLOG` |  | twotowers_manual.c:18036, twotowers_manual.c:18042, twotowers_manual.c:18065 (+1) | if (MEM32(0x1BB2A4u) == 6u && !getenv("TT_VS_ROHANANY") && (x &lt; -156.0f \|\| x &gt; -7.0f \|\| y &lt; -317.0f \|\| y &gt; -212.0f)) return 0; /* (1.9.9, the Plains of Rohan: the * start's field only (its Sector_01, south of the village's Sector_02 that overlaps it) -- a her… |
| `TT_VS_SPOTPICK` |  | twotowers_manual.c:18085, twotowers_manual.c:18085, twotowers_manual.c:18125 | (test) the point nearest x,y |
| `TT_VS_SPOTS` |  | twotowers_manual.c:12210, twotowers_manual.c:12210 | (test: the heroes' starts) |
| `TT_VS_SPOTTOUR` |  | twotowers_manual.c:12405, twotowers_manual.c:12406 | (test) the heroes taken to each start point in turn, a frame at each |
| `TT_VS_SPOTUP` |  | twotowers_manual.c:18037, twotowers_manual.c:18037 | (the ground near its lowest: Fangorn's spawners up in the trees, 40 over it, were taken -- the heroes fell into a cleft) |
| `TT_VS_SPREAD` |  | twotowers_manual.c:9806, twotowers_manual.c:9806 | (2.1: four players -- the teams, or everyone, well apart) |
| `TT_VS_STABPCT` |  | twotowers_manual.c:9036, twotowers_manual.c:9036, twotowers_manual.c:9042 (+11) | vs_b5_stab(a, w); /* (block 5: log only) |
| `TT_VS_STALEDIE` |  | twotowers_manual.c:8493 | (2.0.3) a round not yet begun or just begun |
| `TT_VS_STATELOG` |  | twotowers_manual.c:12465 |  |
| `TT_VS_STRICTSTART` |  | twotowers_manual.c:19113 | (1.9.8) |
| `TT_VS_STRIPALL` |  | twotowers_manual.c:13691 |  |
| `TT_VS_STRIPDUMP` |  | twotowers_manual.c:13693 |  |
| `TT_VS_STRIPLOG` |  | twotowers_manual.c:13691 |  |
| `TT_VS_STRKEEP` |  | twotowers_manual.c:5185, twotowers_manual.c:5344 | behind = bh_t[k] && now - bh_t[k] &gt;= 300u && c-&gt;c && c-&gt;ck &lt; (int)strlen(c-&gt;c); /* (all pressed: the verdict is waited on) |
| `TT_VS_STRSTICK` |  | twotowers_manual.c:5345 | if (c-&gt;plan == 1 && fgnd && !getenv("TT_VS_STRKEEP")) { if (df &gt; approach) vs_cpu_stick(o, dx, dy, vs_b5_dz(6000.0f, fcos, ma)); else if (df &lt; approach - 1.2f) vs_cpu_stick(o, -dx, -dy, 8000.0f); } /* (v2, AI: him down -- it waits by him for him to get up) |
| `TT_VS_STUCKFIX` |  | twotowers_manual.c:10704, twotowers_manual.c:12080, twotowers_manual.c:12097 (+3) | (2.0.3, later: the stuck troll's helps off -- a playtest asked for them gone; TT_VS_STUCKFIX: on) |
| `TT_VS_SURVIVAL` |  | options.c:1156 | (B19) Survival |
| `TT_VS_SURVN` |  | twotowers_manual.c:6160, twotowers_manual.c:6160, versus_svvar.inc:112 | (B19 Survival: 8, every one of them) |
| `TT_VS_SWAPMUSIC` |  | versus.c:186, versus_survival.inc:2788 | Native bank sound, same six arguments as the existing pickup calls. * Boss uses local PCM to guarantee the documented 0.75 rate, without * guessing the native pitch parameter's units. |
| `TT_VS_SWINGLOG` |  | twotowers_manual.c:5059, twotowers_manual.c:5186, twotowers_manual.c:5350 (+11) | behind = bh_t[k] && now - bh_t[k] &gt;= 300u && c-&gt;c && c-&gt;ck &lt; (int)strlen(c-&gt;c); /* (all pressed: the verdict is waited on) |
| `TT_VS_TAKE` |  | twotowers_manual.c:9768 |  |
| `TT_VS_TDM` |  | net.c:944, net.c:959, twotowers_manual.c:7741 | (Versus with four: Team Deathmatch) |
| `TT_VS_TDMKEEP` |  | twotowers_manual.c:10675 | (2.1) four players: every round from the match's two far spots, the teams apart (going on from |
| `TT_VS_TDMKNOCK` |  | twotowers_manual.c:10828 | (2.0.1: one on one too -- the death, not a knockdown; the next round stands him up, vs_frame) |
| `TT_VS_TDMTEST` |  | twotowers_manual.c:12582, twotowers_manual.c:12582 | (test) team 2 (players 2 and 4) down now |
| `TT_VS_TEAMS` |  | options.c:842 |  |
| `TT_VS_TESTEND` |  | twotowers_manual.c:12539, twotowers_manual.c:12539 | (test) the match won by player 1 now |
| `TT_VS_TESTNATIVEDEATH` |  | twotowers_manual.c:12554 | if (getenv("TT_VS_TESTROUND") && vs_state == 0) { int tw = getenv("TT_VS_TESTROUNDP") ? atoi(getenv("TT_VS_TESTROUNDP")) & 1 : 1; /* (test) player 2 (or TT_VS_TESTROUNDP's) down now |
| `TT_VS_TESTPXPROP` |  | twotowers_manual.c:12525, twotowers_manual.c:12525 | (test) player 3's hit, 95, on the nearest breakable object, once a round |
| `TT_VS_TESTRESPAWN_BUTTONS` |  | versus_survival.inc:11315 |  |
| `TT_VS_TESTRESTART` |  | twotowers_manual.c:12537, twotowers_manual.c:12538 | (test) Restart Match once, that long into the first round |
| `TT_VS_TESTROUND` |  | twotowers_manual.c:12552, twotowers_manual.c:12553 | (test) player 2 (or TT_VS_TESTROUNDP's) down now |
| `TT_VS_TESTROUNDP` |  | twotowers_manual.c:12552, twotowers_manual.c:12552 | (test) player 2 (or TT_VS_TESTROUNDP's) down now |
| `TT_VS_TEXTMENU` |  | options.c:1428 |  |
| `TT_VS_TGTMS` |  | twotowers_manual.c:7451, twotowers_manual.c:7451, twotowers_manual.c:7459 (+1) | { /* (1.9.9) the lock only with the other near (TT_VS_TGTR, 7 units: a blow's reach and a step): held on him from * anywhere, the hero stood in the engage stance's first frames over and over at rest -- "humping the air" -- and * his part push of the stick did… |
| `TT_VS_TGTR` |  | twotowers_manual.c:7458, twotowers_manual.c:7458 | { /* (1.9.9) the lock only with the other near (TT_VS_TGTR, 7 units: a blow's reach and a step): held on him from * anywhere, the hero stood in the engage stance's first frames over and over at rest -- "humping the air" -- and * his part push of the stick did… |
| `TT_VS_THIN11` |  | twotowers_manual.c:10444 | (1.9.9) not on the Hornburg Courtyard: its pathmap's walls round the yard are one cell thick with (unwalkable) open cells * past them, so they were taken for thin walls and opened -- the heroes walked out through the west wall into the stone and * fell, and t… |
| `TT_VS_TOMAP` |  | twotowers_manual.c:12643 | (4: straight to the main menu, as the game does when there is nothing to save) |
| `TT_VS_TOPCAM` |  | twotowers_manual.c:11009, twotowers_manual.c:11011 | (research) "x0,y0,x1,y1,step,h": the eye straight above each tile of the map in turn, 2.5 s each, a frame of each |
| `TT_VS_TOPDIR` |  | twotowers_manual.c:11015, twotowers_manual.c:11015 |  |
| `TT_VS_TPNOPM` |  | twotowers_manual.c:12419 | if (getenv("TT_VS_TPTO") && vs_state == 0 && now - vs_round_t0 &gt; 2000u && now - vs_round_t0 &lt; 2600u) { /* (testing) both heroes to x,y,z |
| `TT_VS_TPTO` |  | twotowers_manual.c:12417, twotowers_manual.c:12418 | (testing) both heroes to x,y,z |
| `TT_VS_TRACK` |  | versus.c:197, versus.c:197, versus.c:197 |  |
| `TT_VS_TRIGDUMP` |  | twotowers_manual.c:10639, versus_survival.inc:11542 | (B24, research) the level's triggers and cameras |
| `TT_VS_TROLL` |  | net.c:940, net.c:959, options.c:932 (+3) | net_setenv(tt_coop_setting_env(3), "0"); /* (no teleport: each his own camera) |
| `TT_VS_TROLLHP` |  | twotowers_manual.c:8488, twotowers_manual.c:8488 | #define VS_TROLL_HP 4000 /* (1.9.9) Troll Battle: twice the health -- the clubs fell a troll in a few blows (a playtest). TT_VS_TROLLHP |
| `TT_VS_TROLLPLAYERS` |  | options.c:929 |  |
| `TT_VS_TROLLWHOOSH` |  | versus.c:342 | (1.9.9: the whoosh his own; the slam after it, tt_troll_slam_tick) |
| `TT_VS_TURNLOG` |  | twotowers_manual.c:10239 |  |
| `TT_VS_TURNTEST` |  | twotowers_manual.c:10316 | (testing: a facing that never changes) |
| `TT_VS_UI10LOG` |  | versus_ui10.inc:88, versus_ui10.inc:90 |  |
| `TT_VS_UNSTICK` |  | twotowers_manual.c:10351 | for (w = 0; w &lt; vs_nslots(); w++) { /* (v2: players 3 and 4 too, their pads at ports 2 and 3) |
| `TT_VS_UNSTICKLOG` |  | twotowers_manual.c:10361, twotowers_manual.c:10380, twotowers_manual.c:10385 |  |
| `TT_VS_UPCUT` |  | twotowers_manual.c:12443, twotowers_manual.c:12443 | { /* (2.0.1) the other death's states too (52 / 54 lying, 53 on the way, as coop_respawn's) and no 8 s cut-off -- a playtest: * player 2 in a free-for-all lay dead on through the next round |
| `TT_VS_V150LOG` |  | twotowers_manual.c:3044 |  |
| `TT_VS_VIEWLOG` |  | twotowers_manual.c:3056 | (2.0.0) the view's own eye and look-at (+0xA00, +0xA10) stayed the level camera's: the characters are culled by them (+0x240 of * a model), and a hero in our view but out of the level camera's was never drawn -- his weapon and marker shown, his body not * (th… |
| `TT_VS_VOGAP` |  | versus_voices_c6.inc:110 | static uint32_t c6v_due, c6v_quiet_until, c6v_end; /* (C6Vd: c6v_end, the line's end by the clock) |
| `TT_VS_VOICETEST` |  | twotowers_manual.c:12065 |  |
| `TT_VS_VOVOL` |  | versus_voices_c6.inc:147 |  |
| `TT_VS_VOXRATE1` |  | versus.c:316, versus_survival.inc:2740 | (1.9.7: the bank's rate field is half the rate the game plays them at -- measured, the same voice an octave apart: every hero sounded like an orc) |
| `TT_VS_WAITSCENE` |  | twotowers_manual.c:12177 | (1.9.9: at most 10 s -- an arena whose HUD stayed off |
| `TT_VS_WALKDUMP` | new | versus_walkdump.inc:42 |  |
| `TT_VS_WALKDUMP_DIR` | new | versus_walkdump.inc:244 |  |
| `TT_VS_WALKDUMP_MS` | new | versus_walkdump.inc:313 |  |
| `TT_VS_WALKTO` |  | twotowers_manual.c:11942, twotowers_manual.c:11946, twotowers_manual.c:12369 | { /* (test) "x,y;x,y;...": player 1 walks (his stick, menus.c) to each point in turn, * along a route over the walkable cells of all the level's pathmaps (a 2-unit grid, BFS), steered by the camera's heading; * stuck 4 s: routed again from where he is; 4 time… |
| `TT_VS_WALLLOG` |  | twotowers_manual.c:11527 | if (hw &lt; 0x10000u) continue; /* (1.9.9: by every pathmap over the spot -- the hero's own alone held player 1 where two met --, for both * heroes: player 2 is not held by the pathmaps at all and walked off the map, a playtest: "don't allow a player to just wal… |

## Split screen — `TT_SPLIT*` (15)

| Switch | New | Where | Comment |
|---|---|---|---|
| `TT_SPLIT` |  | split_probe.inc:36, twotowers_host.h:410, twotowers_host.h:410 | (split screen, The128ReBits) split screen on (TT_SPLIT=2..4): 6 MB frame pushbuffers unless TT_SPLIT_PBMB says |
| `TT_SPLIT_CAM` |  | split_probe.inc:148 |  |
| `TT_SPLIT_DBG` |  | split_probe.inc:41 |  |
| `TT_SPLIT_DIST` |  | split_probe.inc:40 |  |
| `TT_SPLIT_HUDSCALE` |  | split_probe.inc:331 |  |
| `TT_SPLIT_LAYOUT` |  | split_probe.inc:39 |  |
| `TT_SPLIT_LEASH` |  | twotowers_manual.c:11494 |  |
| `TT_SPLIT_MARKS` |  | split_probe.inc:370 |  |
| `TT_SPLIT_NEAR` |  | split_probe.inc:95 |  |
| `TT_SPLIT_NEARMAX` |  | split_probe.inc:95 |  |
| `TT_SPLIT_OLD1` |  | split_probe.inc:36 |  |
| `TT_SPLIT_OLD2` |  | split_probe.inc:331 |  |
| `TT_SPLIT_PBMB` |  | split_probe.inc:476, twotowers_host.h:410, twotowers_host.h:410 (+2) | (split screen, The128ReBits) split screen on (TT_SPLIT=2..4): 6 MB frame pushbuffers unless TT_SPLIT_PBMB says |
| `TT_SPLIT_PROBE` |  | split_probe.inc:440 |  |
| `TT_SPLIT_TURN` |  | split_probe.inc:148 |  |

## Co-op — `TT_COOP*` (574)

| Switch | New | Where | Comment |
|---|---|---|---|
| `TT_COOP` |  | net.c:942, net.c:959, twotowers_manual.c:2895 (+4) | net_setenv(tt_coop_setting_env(3), "0"); /* (no teleport: each his own camera) |
| `TT_COOP4LOG` |  | twotowers_manual.c:18499 | if (coop_fire_skip(self)) { eax = 0; esp += 12; return; } /* (thiscall, ret 8) |
| `TT_COOPPOST_TRACE` |  | twotowers_manual.c:575 |  |
| `TT_COOPPROBE` |  | twotowers_manual.c:2886 |  |
| `TT_COOP_250PLACE` |  | twotowers_manual.c:7302 | and the game's own SetPosition (vtable +0x28, 0x865D0, as @TeleportPlayerTo), which takes his model along: with the fields alone it * stayed at the old spot (the Plains of Rohan, a playtest: his weapons 24 units from him after a teleport, then unseen and unmo… |
| `TT_COOP_AIMALLIES` |  | twotowers_manual.c:17234 | (not in Versus: there the other hero is the one to aim at) |
| `TT_COOP_AIMALLYLOG` |  | twotowers_manual.c:17243 |  |
| `TT_COOP_AIMDOTLIFT` |  | twotowers_manual.c:13283, twotowers_manual.c:13283 | sz[w] = 18.0f * 20.0f / (d &gt; 1.0f ? d : 1.0f); /* (18 HUD units at 20 units from the camera) |
| `TT_COOP_AIMDOTLOG` |  | twotowers_manual.c:13284 |  |
| `TT_COOP_AIMDOTZ` |  | twotowers_manual.c:13277, twotowers_manual.c:13277 | z = coop_boss_kind(t) == 3 ? 6.5f : 3.0f; /* (1.9.8: on its chest, where the shots go, not lifted: at its head and lifted 10 frame units it was over the enemy, off it as the camera went out -- "make sure the dot lines up", a playtest. Before, a height above t… |
| `TT_COOP_AIMHEAD` |  | twotowers_manual.c:6981 | (research) each hero while he aims: his heading and turn fields against the bearing to his lock |
| `TT_COOP_AIMLISTLOG` |  | twotowers_manual.c:17350 | (research) every 5 s: the arbitration 0x411510's actors (count |
| `TT_COOP_AIMLOG` |  | twotowers_manual.c:13266 | if (getenv("TT_COOP_TESTAIMALL")) aim = 1; /* (bot test: every player aiming) |
| `TT_COOP_AIMSTATE` |  | twotowers_manual.c:6985 | (research) each hero's state, lock and pad record, 4 times a second |
| `TT_COOP_AIMTGTLOG` |  | twotowers_manual.c:3796 | (research) what his lock is while he aims |
| `TT_COOP_ALLSECTORS` |  | twotowers_manual.c:6945 | { /* (test only, TT_COOP_ALLSECTORS) every sector drawn on a level with portals. It keeps a hero past the camera's sectors drawn and * updated, but a drawn sector is a live one: on the Plains of Rohan, a playtest, the door Gandalf breaks stayed standing (no w… |
| `TT_COOP_ALLYDY` |  | twotowers_manual.c:13931, twotowers_manual.c:13931 |  |
| `TT_COOP_ALLYRIGHTONLY` |  | twotowers_manual.c:13942 | (1.9.9: every top piece of such a list, not only those at the right -- the |
| `TT_COOP_AMMOLOG` |  | twotowers_manual.c:13890, twotowers_manual.c:14800 | (research) the quiver's texture |
| `TT_COOP_ARENANOSETUP` |  | twotowers_manual.c:16043 | (2.1: its set-up's memory its own too) |
| `TT_COOP_ARENARESERVE` |  | twotowers_manual.c:6201, twotowers_manual.c:6201 |  |
| `TT_COOP_ARENAWPN` |  | twotowers_manual.c:16036 | (2.1: not by default -- a weapon's copy out of the level's memory |
| `TT_COOP_ARROWX` |  | twotowers_manual.c:13885, twotowers_manual.c:13885 | { /* the arrows (list 0: 24 the quiver, 25 its flash, 26 the count "30" from [0x4A82BC] = the hero's +0x304, 16 bits): * retail's sit at the bottom right, where player 2's gauge now is. Player 1's move beside his gauge for this draw, * player 2's (13 quiver,… |
| `TT_COOP_ATBOMB` |  | twotowers_manual.c:14675, twotowers_manual.c:14675 | (testing: player 1 put 3 units from the k-th explosive prop) |
| `TT_COOP_ATBOMBNAME` |  | twotowers_manual.c:14676, twotowers_manual.c:14676 | if (getenv("TT_COOP_ATBOMB") && coop_first_char &gt;= 0x10000u && coop_p2_t0 && coop_now() - coop_p2_t0 &gt; 12000u) { static int done; extern uint32_t coop_wobjs[]; extern int coop_nwobjs; extern int tt_vs_is_bomb(uint32_t o); int i, k = atoi(getenv("TT_COOP_ATBOM… |
| `TT_COOP_ATKLOG` |  | twotowers_manual.c:16059, twotowers_manual.c:16064 | (research) its script arguments: how many, and which are objects (3) / numbers (2) |
| `TT_COOP_BEAMAIMZ` |  | heroes.c:9336, heroes.c:9336 |  |
| `TT_COOP_BEAMGAMEAIM` |  | heroes.c:9331 | (1.9.8) ... and its end at his lock: the shot's aim (+0x3F8) is worked out in his context from player 1's * (a playtest: Gandalf's bolts hit nothing; a test, at the enemy's feet 130 units under or 100 units past it). * With his lock on a living enemy: its che… |
| `TT_COOP_BEAMGAMESTART` |  | heroes.c:9321 | (1.9.8: his shot leaves his hand now, coop_launch_pre; this only with TT_COOP_P2GAMESTART) |
| `TT_COOP_BEAMLIFE` |  | heroes.c:9067, heroes.c:9067, heroes.c:9444 (+1) | (its last argument: -1 kept them for good for player 2, observed) |
| `TT_COOP_BEAMLOCKONLY` |  | twotowers_manual.c:17583 | (a beam: any enemy; TT_COOP_BEAMLOCKONLY: its lock only, as arrows) |
| `TT_COOP_BEAMLOG` |  | heroes.c:9070, heroes.c:9320, heroes.c:9343 (+1) | (research) player 2's bolts as they update |
| `TT_COOP_BEAMNOW` |  | heroes.c:9435 | player 2's: spawned outside his context (coop_beam_flush) |
| `TT_COOP_BEAMZ` |  | heroes.c:9324, heroes.c:9324 | if (p2b && getenv("TT_COOP_P2GAMESTART") && !getenv("TT_COOP_BEAMGAMESTART")) { /* (1.9.8: his shot leaves his hand now, coop_launch_pre; this only with TT_COOP_P2GAMESTART) */ /* player 2's shot starts where player 1's bow is held (5 units over his head, bes… |
| `TT_COOP_BESIDELOG` |  | twotowers_manual.c:3877 | (research) every 250 ms: both places, his state, the stick |
| `TT_COOP_BGLOG` |  | options.c:1924 |  |
| `TT_COOP_BIGNAME` |  | twotowers_manual.c:14437, twotowers_manual.c:14437 |  |
| `TT_COOP_BMLOG3` |  | twotowers_manual.c:15319 | (research) messages to players 2-4's machines, by type |
| `TT_COOP_BMTGT` |  | twotowers_manual.c:15358 | (research) messages to the shared brain: by source and by target (node +8), per type |
| `TT_COOP_BOSSBAR7` |  | twotowers_manual.c:13096 |  |
| `TT_COOP_BOSSBARDX` |  | twotowers_manual.c:13965, twotowers_manual.c:13965 | (2.1: under player 4's row) |
| `TT_COOP_BOSSBARDY` |  | twotowers_manual.c:13965, twotowers_manual.c:13965 | (2.1: under player 4's row) |
| `TT_COOP_BOSSBARLOG` |  | twotowers_manual.c:13981, twotowers_manual.c:13986 |  |
| `TT_COOP_BOSSBARSLIDE` |  | twotowers_manual.c:13980 |  |
| `TT_COOP_BOSSCMDLOG` |  | twotowers_manual.c:15717 | (research) the script commands that look up a tentacle |
| `TT_COOP_BOSSLOG` |  | twotowers_manual.c:14307, twotowers_manual.c:15342, twotowers_manual.c:15346 (+2) | (research) each state change of the Watcher and its tentacles, timed, with |
| `TT_COOP_BOTALLATK` |  | twotowers_manual.c:3821 | if (!c) { extern int coop_on_weathertop; static const char *const fierce[] = { "Y", "YY", "Y", "YYY" }; /* (Weathertop: fierce attacks only, a playtest: "he should only perform heavy attack") |
| `TT_COOP_BOTFIRSTIN` |  | twotowers_manual.c:4027, twotowers_manual.c:4031 |  |
| `TT_COOP_BOTFOOTSTEPS` |  | twotowers_manual.c:3647, twotowers_manual.c:4465 | (TT_COOP_BOTFOOTSTEPS: player 1's footsteps instead, coop_steps -- tried, the owner went back to this) |
| `TT_COOP_BOTLEARN` |  | twotowers_manual.c:3699 | { /* the shared camera [0x43B164] (+0x40 what it looks at, +0x50 its eye, Z up, as coop_project): stick up = its * forward on the ground, stick right = its right; the learnt rotation only without it |
| `TT_COOP_BOTMELEER` |  | twotowers_manual.c:4006, twotowers_manual.c:4006 |  |
| `TT_COOP_BOTNEAR` |  | twotowers_manual.c:4062, twotowers_manual.c:4062 |  |
| `TT_COOP_BOTNOBOSS` |  | twotowers_manual.c:4167 |  |
| `TT_COOP_BOTNOPATH` |  | twotowers_manual.c:3647 | (TT_COOP_BOTFOOTSTEPS: player 1's footsteps instead, coop_steps -- tried, the owner went back to this) |
| `TT_COOP_BOTNOPUT` |  | twotowers_manual.c:3962 | (not while player 1 is off the pathmaps or in a cutscene: a bot run put him |
| `TT_COOP_BOTNORANGED` |  | twotowers_manual.c:4305, twotowers_manual.c:4374 |  |
| `TT_COOP_BOTNOROAM` |  | twotowers_manual.c:4124 |  |
| `TT_COOP_BOTNOTENTLOCK` |  | twotowers_manual.c:4232 |  |
| `TT_COOP_BOTNOTORCH` |  | twotowers_manual.c:4091 |  |
| `TT_COOP_BOTNOTROLL` |  | twotowers_manual.c:4393 |  |
| `TT_COOP_BOTOLDPICK` |  | twotowers_manual.c:4007 |  |
| `TT_COOP_BOTPATH` |  | twotowers_manual.c:3645 | ((v2) Versus: the way round, for the CPU) |
| `TT_COOP_BOTPRESS` |  | twotowers_manual.c:3558, twotowers_manual.c:3558 | (test) a button pulsed over the bot's driving |
| `TT_COOP_BOTPUTALWAYS` |  | twotowers_manual.c:3962, twotowers_manual.c:4456 | (not while player 1 is off the pathmaps or in a cutscene: a bot run put him |
| `TT_COOP_BOTSTAYFIGHT` |  | twotowers_manual.c:5545 | { /* (2.0.3) player 1 run on ahead -- over 16 units away: the bot leaves the fight and runs after him, back to fighting once * within 10 (a playtest, P2 Teleport off: the bots stayed fighting on the Deeping Wall and never followed; with the * teleport they we… |
| `TT_COOP_BOTSTOPR` |  | twotowers_manual.c:3873, twotowers_manual.c:3873 |  |
| `TT_COOP_BOTTENTREACH` |  | twotowers_manual.c:4226, twotowers_manual.c:4226, twotowers_manual.c:4253 (+1) | { /* (where: on the line from its root toward where it struck, TT_COOP_BOTTENTREACH (8) units from the root, or the * strike point if nearer -- player 1's sword hit a stretched tentacle 8.9 units from its root; at the strike * point, 24-34 units out when the… |
| `TT_COOP_BOTTROLLREACH` |  | twotowers_manual.c:4399, twotowers_manual.c:4399 |  |
| `TT_COOP_BOTUNSEEN` |  | twotowers_manual.c:3992 |  |
| `TT_COOP_BOWFLAGS` |  | twotowers_manual.c:18927 |  |
| `TT_COOP_BOWLOG` |  | twotowers_manual.c:3236, twotowers_manual.c:15978 | (TT_COOP_BOWLOG: every kind of ask, below, and MOVELOG's) |
| `TT_COOP_BOWLOGALL` |  | twotowers_manual.c:15988 |  |
| `TT_COOP_BOXLOG` |  | twotowers_manual.c:15493 | (research) |
| `TT_COOP_BOXSTAT` |  | twotowers_manual.c:15491, twotowers_manual.c:15574 | (research) each player's boxes: tested, as his (w), contacts, a target |
| `TT_COOP_BOXSWAP` |  | twotowers_manual.c:15535 | if (a &gt;= 0x10000u && a == coop_troll_seen) coop_troll_box_t = coop_now() \| 1; /* (the P2 Bot: the troll's attack box, its swing) |
| `TT_COOP_CAMBASE` |  | twotowers_manual.c:17472, twotowers_manual.c:17472 |  |
| `TT_COOP_CAMCALLLOG` |  | twotowers_manual.c:3039 |  |
| `TT_COOP_CAMDUMP` |  | twotowers_manual.c:3037 |  |
| `TT_COOP_CAMJUMP` |  | twotowers_manual.c:6990 | (research) the camera's eye (+0x50) or look-at (+0x40) moving more than 1.5 units in a frame |
| `TT_COOP_CAMLOG` |  | twotowers_manual.c:1096, twotowers_manual.c:17482 | coop_cam_zoom += (z - coop_cam_zoom) * 0.08f; /* eased, about half a second |
| `TT_COOP_CAMMAX` |  | twotowers_manual.c:17476, twotowers_manual.c:17476 | { static const float zmax[3] = { 1.0f, 1.3f, 1.5f }; /* the Co-op Options' Camera Zoom: off, normal, wide (normal 1.5 was "a bit intense" in play: 1.3, wide 1.5) |
| `TT_COOP_CAMMIDALWAYS` |  | twotowers_manual.c:17418, twotowers_manual.c:17464 | one hero down: the camera is on the other, no zoom-out |
| `TT_COOP_CAMMIDFAR` |  | twotowers_manual.c:17414 | (1.9.9) no leash now: heroes far apart -- past 30 units the camera goes over |
| `TT_COOP_CAMOBJLOG` |  | twotowers_manual.c:13164 | (research) the shot's camera (SetPerspective's object) against the player camera [0x43B164] |
| `TT_COOP_CAMPER` |  | twotowers_manual.c:17473, twotowers_manual.c:17473 | (was 14) |
| `TT_COOP_CAMZOOM` |  | twotowers_manual.c:17478, twotowers_manual.c:17478 |  |
| `TT_COOP_CHARDUMP` |  | twotowers_manual.c:14228, twotowers_manual.c:14231 | (research) every 3 s: the characters whose name has this in it: where, health, role, target |
| `TT_COOP_CLONELEVELS` |  | twotowers_manual.c:6186 |  |
| `TT_COOP_CLONEMAX` |  | twotowers_manual.c:6232, twotowers_manual.c:6232 | (2.1: with 3 and 4 players 70 -- Westfold with |
| `TT_COOP_CLONES` |  | twotowers_manual.c:6235, twotowers_manual.c:6235 | int n = coop_enemy_mult() - 1, i, mx = getenv("TT_COOP_CLONEMAX") ? atoi(getenv("TT_COOP_CLONEMAX")) : (coop_mode() == 3 && !tt_vs_on() && tt_coop_nplayers() &gt; 2 ? 70 : 80); /* (2.1: with 3 and 4 players 70 -- Westfold with * 93 copies and more (some 175 enem… |
| `TT_COOP_CNTY` |  | twotowers_manual.c:13740, twotowers_manual.c:13740 | (the boss bar moved under the swords: the counter under it) |
| `TT_COOP_COMBOLOG` |  | twotowers_manual.c:8264 | (research) INP_COMBO1-5: whose, from where, the combo block |
| `TT_COOP_CONTACTLOG` |  | twotowers_manual.c:15577 | (research) a box that made contact: who, the box's words, the |
| `TT_COOP_COPYARENA` |  | twotowers_manual.c:6212 | (off by default: the Westfold with four players crashed calling into a copy built there -- a playtest) |
| `TT_COOP_COPYHURTSVILLAGERS` |  | twotowers_manual.c:17061 | { /* an enemy copy's hit on a civilian (team 23): dropped. Copies are there for the heroes; since their weapons took real damage (f3fdd0b) three enemies stood where the level has one, * and villagers it gives time to save were gone first (Plains of Rohan, a p… |
| `TT_COOP_COPYMB` |  | twotowers_manual.c:6213, twotowers_manual.c:6213 | if (s_oc_on \|\| getenv("TT_COOP_NOCOPYARENA") \|\| !getenv("TT_COOP_COPYARENA")) return s_oc_on; /* (off by default: the Westfold with four players crashed calling into a copy built there -- a playtest) |
| `TT_COOP_CTLLOG` |  | twotowers_manual.c:14479, twotowers_manual.c:14662 | (2.0.2, research) each player's control: component c+0 (0x8000 player-controlled, 0x10000 locked), state, lock flags |
| `TT_COOP_CTLMIRROR` |  | twotowers_manual.c:14496 | (2.0.2) an extra player is always player-controlled: a grab took it off player 1's (or his own), the mirror took |
| `TT_COOP_CTLTEST` |  | twotowers_manual.c:14663, twotowers_manual.c:14663 | (testing) |
| `TT_COOP_DEADSCAN` |  | twotowers_manual.c:12696 | (research) player 2 down in the full death (50): which input takes him out. Each 2 s one input; out of 50 -&gt; logged, then INP_DIE again and a 7 s wait |
| `TT_COOP_DEBUGPANEL` |  | twotowers_manual.c:12967, twotowers_manual.c:12972 | the debug panel: only as the sword's fallback or on request |
| `TT_COOP_DIENODOWN` |  | twotowers_manual.c:2918, twotowers_manual.c:2928 | (2.0.2) a grab's kill (0xAB272) on a player with health left: not down, he stayed in the troll's hold (52) and the troll's |
| `TT_COOP_DIETWICE` |  | twotowers_manual.c:8418 |  |
| `TT_COOP_DIFF23` |  | twotowers_manual.c:14730, twotowers_manual.c:14730 | (research) players 2 and 3's actors side by side |
| `TT_COOP_DIFFICULTY` |  | options.c:149 | enum { CO_DIFF, CO_ICONS, CO_ZOOM, CO_TELE, CO_BOT, CO_PICK, CO_IMP, CO_PLAYERS, CO_REPLACE, CO_P3BOT, CO_P4BOT, CO_N }; /* (2.1: CO_PLAYERS, 2 to 4: 0 to 2) */ /* (CO_IMP: the solo game's Impossible, 1.9.7) |
| `TT_COOP_DMGSCALE` |  | twotowers_manual.c:3140, twotowers_manual.c:3140 |  |
| `TT_COOP_DOWNAGGRO` |  | twotowers_manual.c:7941 | a downed hero is left alone, by everyone: Lurtz and the trolls too (a playtest) |
| `TT_COOP_DOWNDUMP` |  | twotowers_manual.c:10807 | (research) his words while down, every 60 ms |
| `TT_COOP_DOWNEV1` |  | twotowers_manual.c:10828, twotowers_manual.c:10828 | (2.0.1: one on one too -- the death, not a knockdown; the next round stands him up, vs_frame) |
| `TT_COOP_DOWNHOLD` |  | twotowers_manual.c:10818, twotowers_manual.c:10818 | if (st == 44 \|\| st == 45 \|\| st == 46) { /* dying (the death's first states; 44/45 are also the hit reactions) |
| `TT_COOP_DOWNLOG` |  | twotowers_manual.c:10811, twotowers_manual.c:10823 | (2.0.1) the death's input let through: a mask left from the blow before held it back -- he stood on, a playtest |
| `TT_COOP_DOWNSCAN` |  | twotowers_manual.c:12684 | (research) player 1 held down: each 3.5 s raise event e, record the states over 2 s, then event 28 (get up from 47), record again |
| `TT_COOP_E3ORB` |  | e3hud.c:583, e3hud.c:592 | { /* (co-op: the orb out, the Perfect rings of the co-op code in its place; drawn again when that changes) |
| `TT_COOP_ELLOG` |  | options.c:1954 |  |
| `TT_COOP_ENEMYMULT` |  | twotowers_manual.c:16410, twotowers_manual.c:16414, twotowers_manual.c:16415 (+1) | (1.9.8) not in Fangorn Forest (level 5): its script waits on the orcs it spawned -- the extras taken early from the * spawners' pools and the revived ones put back left its log unbreakable and later orcs unspawned (a playtest). * TT_COOP_MULTFANGORN: multipli… |
| `TT_COOP_EVLOG` |  | twotowers_manual.c:17652 | (research) every event posted: its type, sender (and its name, if an object's) and argument |
| `TT_COOP_EVLOG9E` |  | twotowers_manual.c:2273 | (research) events by object: 0-2 slot k's file machine, 3 player 1's machine, 4-6 a player 2-4 actor |
| `TT_COOP_EXPADDLOG` |  | twotowers_manual.c:16169, twotowers_manual.c:16171 |  |
| `TT_COOP_FIREKEEP` |  | twotowers_manual.c:18483 |  |
| `TT_COOP_FMDELAY` |  | twotowers_manual.c:16010, twotowers_manual.c:16010 | no companion of his hero within 3 s of the level's start |
| `TT_COOP_FMKEYS` |  | twotowers_manual.c:15912, twotowers_manual.c:15913 |  |
| `TT_COOP_FMNOSLOT` |  | twotowers_manual.c:2283 | (2.0.1) and his slot in place: player 3's machine's events ran on player 2's (a playtest) |
| `TT_COOP_FMSTRICT` |  | twotowers_manual.c:15906 | (2.0.1) his variant's hero under another number (21ORTH1.bfg's Gimli, beside player 1's 'aragornHero7424794'): its one |
| `TT_COOP_GAMEOVERWAIT` |  | twotowers_manual.c:12667, twotowers_manual.c:12667 | the death cam didn't end it: EndMission(5) (0xF1230) |
| `TT_COOP_GAUGEPROBE` |  | twotowers_manual.c:13796, twotowers_manual.c:13872, twotowers_manual.c:14028 | MEM32(COOP_EL + 6 * 0xDC + 0xC) = (uint32_t)(0x195 - h); MEM32(COOP_EL + 6 * 0xDC + 0x14) = (uint32_t)h; /* the fill |
| `TT_COOP_GOALSCAN` |  | twotowers_manual.c:7157, twotowers_manual.c:7159 | (testing) "x,y": where in player 1 (and one pointer deep) a pair of floats within 1 unit of x, y sits |
| `TT_COOP_HEADLOG` |  | twotowers_manual.c:16057 | if (getenv("TT_COOP_WPNCMDLOG") && coop_p2_t0 && (!strcmp(name, "Activate") \|\| !strcmp(name, "Deactivate") \|\| !strcmp(name, "SetRenderable") \|\| !strcmp(name, "AttachToBone") \|\| !strcmp(name, "SetRenderOffset"))) mlog = 2; /* (research) the weapon commands in… |
| `TT_COOP_HEROMSG` |  | twotowers_manual.c:15169 | (research) messages to the heroes: type, source, poster |
| `TT_COOP_HIT4ALL` |  | twotowers_manual.c:17048 |  |
| `TT_COOP_HITLISTENERS` |  | twotowers_manual.c:7343 | off by default: the list holds the hero's weapons |
| `TT_COOP_HITLOG` |  | twotowers_manual.c:17142, twotowers_manual.c:17142 | 1: player 2's hits, 2: all |
| `TT_COOP_HITSRCLOG` |  | twotowers_manual.c:17122, twotowers_manual.c:17167 | (research) each hit on an enemy: its source, the source's owner, whose |
| `TT_COOP_HPBOTH` |  | twotowers_manual.c:19214 | (merge with coop-199) co-op: coop_diff_health applies it with the difficulty's |
| `TT_COOP_HPSCALE` |  | twotowers_manual.c:3147, twotowers_manual.c:3147 |  |
| `TT_COOP_HUDLISTDUMP` |  | twotowers_manual.c:13054 |  |
| `TT_COOP_HUDLISTS` |  | twotowers_manual.c:14760 | (research) the HUD's lists |
| `TT_COOP_HUDNOMOVE` |  | twotowers_manual.c:13110 | (2026-10-26: below player 2's bar |
| `TT_COOP_HUDSHOT` |  | twotowers_manual.c:12967, twotowers_manual.c:12967, twotowers_manual.c:12974 | { /* bot test: frame dumps |
| `TT_COOP_HUDSHOTDIR` |  | twotowers_manual.c:14165 | { /* (research) TT_COOP_HUDSHOTDIR=dir: a frame the third time each element shows (dir/hudel&lt;k&gt;.bmp) |
| `TT_COOP_HUDSHOTEL` |  | twotowers_manual.c:14166, twotowers_manual.c:14166 | { /* (research) TT_COOP_HUDSHOTDIR=dir: a frame the third time each element shows (dir/hudel&lt;k&gt;.bmp) |
| `TT_COOP_HUDVISLOG` |  | twotowers_manual.c:14162 | (research) HUD list 1 (0x4A3D80, 0xDC each): each element's shown flag +0x24 as it changes |
| `TT_COOP_ICONS` |  | options.c:149 | enum { CO_DIFF, CO_ICONS, CO_ZOOM, CO_TELE, CO_BOT, CO_PICK, CO_IMP, CO_PLAYERS, CO_REPLACE, CO_P3BOT, CO_P4BOT, CO_N }; /* (2.1: CO_PLAYERS, 2 to 4: 0 to 2) */ /* (CO_IMP: the solo game's Impossible, 1.9.7) |
| `TT_COOP_INPLOG` |  | twotowers_manual.c:8285 | (37 INP_ARROWS: every frame) |
| `TT_COOP_INSTPLACE` |  | twotowers_manual.c:7303 | (research: the model instance's copies) |
| `TT_COOP_KEEP49C` |  | twotowers_manual.c:6049 | and player 1's other +0x49C bits (the twin has 0x8000 set, player 1 0x4000) |
| `TT_COOP_KEEPALLIES` |  | twotowers_manual.c:20122 |  |
| `TT_COOP_KEEPDROPS` |  | twotowers_manual.c:18443 |  |
| `TT_COOP_KEEPNOCTL` |  | twotowers_manual.c:14664 | if (getenv("TT_COOP_CTLTEST") && coop_p2_t0 && now - coop_p2_t0 &gt; (uint32_t)atoi(getenv("TT_COOP_CTLTEST"))) { static int done; if (!done) { uint32_t a = 0xBF800000u; done = 1; MEM8(0x43B1C0u) = 1; tt_gcall(0x000CC3A0u, 0, 1, &a); tt_dbg("[COOPCTL] test: the… |
| `TT_COOP_KEEPPOTIONS` |  | twotowers_manual.c:9408, twotowers_manual.c:18432 |  |
| `TT_COOP_KEEPREC48` |  | twotowers_manual.c:17929 | the record's +0x44..+0x4C go with the model: Aragorn's bow 0 044F7822 C51F591F, Legolas' |
| `TT_COOP_KILLBYLAST` |  | twotowers_manual.c:7605 | (whose damage brought it to 0; not known: its last attacker) |
| `TT_COOP_KILLLOG` |  | twotowers_manual.c:7618, twotowers_manual.c:7645 |  |
| `TT_COOP_KILLSHOT` |  | twotowers_manual.c:13876 | { /* bot test: TT_COOP_KILLSHOT=file dumps the frame 0.5 s into player 2's first popup |
| `TT_COOP_KNIFEWATCH` |  | twotowers_manual.c:15666 | (research) player 1's weapons' attachment pose (+0x48): where it changes, in whose context |
| `TT_COOP_LADDERDELAY` |  | twotowers_manual.c:16382, twotowers_manual.c:16382 |  |
| `TT_COOP_LAUNCHLOG` |  | twotowers_manual.c:17547, twotowers_manual.c:17568 |  |
| `TT_COOP_LEASH` |  | twotowers_manual.c:7318, twotowers_manual.c:15060 | (1.9.9: 28, was 20 -- a little more room for player 2, a playtest) |
| `TT_COOP_LEASHDOWN` |  | twotowers_manual.c:15060 | (1.9.9: no leash unless TT_COOP_LEASH sets one -- player 2 roams as he does while player 1 is down, a playtest; P2 Teleport still brings him back past 1.5 x 28 units) |
| `TT_COOP_LOCKALLIES` |  | twotowers_manual.c:13252 | (not in Versus) |
| `TT_COOP_LOCKH4OLD` |  | menus.c:119 | (2.0.1) hero 4's row only while it is Isildur's: an extra hero's records |
| `TT_COOP_LOCKLOG` |  | options.c:2235, twotowers_manual.c:14236 | (research) both heroes' locks every 500 ms: object, vtable, name, where |
| `TT_COOP_LURTZOWN` |  | twotowers_manual.c:7805 |  |
| `TT_COOP_MACHEVENT` |  | twotowers_manual.c:16002 | (queued: never taken in play, observed) |
| `TT_COOP_MACHLOG` |  | twotowers_manual.c:15976, twotowers_manual.c:16014, twotowers_manual.c:16055 |  |
| `TT_COOP_MAPJUMP` |  | menus.c:2195, menus.c:2198 | (test) TT_COOP_MAPJUMP=n: the map's place n chosen 2 s after the map shows |
| `TT_COOP_MAPLOG` |  | menus.c:1140 |  |
| `TT_COOP_METERLOG` |  | twotowers_manual.c:19648 |  |
| `TT_COOP_MOVELOG` |  | twotowers_manual.c:3236 | (TT_COOP_BOWLOG: every kind of ask, below, and MOVELOG's) |
| `TT_COOP_MULTALL` |  | twotowers_manual.c:16311 |  |
| `TT_COOP_MULTDELAY` |  | twotowers_manual.c:16584, twotowers_manual.c:16584 | (4 s: revived during his death sequence, whose end set +0x3B8 again, and the spawner took him back: observed) |
| `TT_COOP_MULTFANGORN` |  | twotowers_manual.c:16410 | (1.9.8) not in Fangorn Forest (level 5): its script waits on the orcs it spawned -- the extras taken early from the * spawners' pools and the revived ones put back left its log unbreakable and later orcs unspawned (a playtest). * TT_COOP_MULTFANGORN: multipli… |
| `TT_COOP_MULTNOSPAWN` |  | twotowers_manual.c:16378, twotowers_manual.c:16572 |  |
| `TT_COOP_MULTORCS` |  | twotowers_manual.c:16314 |  |
| `TT_COOP_MULTORTHANC` |  | twotowers_manual.c:16414 | (2.0.1) nor in the Tower of Orthanc (levels 12, 13): each floor's script waits on the orcs its spawners sent out, and the extras * and the revived ones left a floor that never ended -- floor 6 with four players, every enemy cleared and the next never came * (… |
| `TT_COOP_NEARLOG` |  | twotowers_manual.c:14197, twotowers_manual.c:14242 | (research) the characters within 40 units of player 1, every 2 s |
| `TT_COOP_NO5A450` |  | twotowers_manual.c:16677 | for (k_ = 0; k_ &lt; n_; k_++) { if (n_ &gt; 1) coop_slot_set(k_); /* (2.1) each extra player's |
| `TT_COOP_NOACTIVEMIRROR` |  | twotowers_manual.c:6997 |  |
| `TT_COOP_NOAIMDOT` |  | twotowers_manual.c:13220 | int np = coop_mode() == 3 && !tt_vs_on() ? coop_nx() + 1 : 2; /* (2.1) players 3 and 4 too: their dots green and violet, as their head markers |
| `TT_COOP_NOAMMOICON` |  | heroes.c:3233 |  |
| `TT_COOP_NOBOSSAGGRO` |  | twotowers_manual.c:7948, twotowers_manual.c:8048 | the cave trolls, the Watcher's tentacles and Lurtz: by threat with a lower bar, their last target kept when it fades (the game's own * pick is always player 1), and now and then the other hero for 5 s (a third of the times, each 8-16 s) (a playtest: they "onl… |
| `TT_COOP_NOBOSSBARMOVE` |  | twotowers_manual.c:13113, twotowers_manual.c:13961 | static int coop_hud_move_on(void) { static int v = -1; if (v &lt; 0) v = getenv("TT_COOP_HUDNOMOVE") == NULL; return v; } /* (2026-10-26: below player 2's bar * again, at fixed offsets -- a playtest screenshot: the enemy counter and Frodo's ring on his bar; the… |
| `TT_COOP_NOBOSSHP` |  | twotowers_manual.c:6964 |  |
| `TT_COOP_NOBOXSLOT` |  | twotowers_manual.c:15459, twotowers_manual.c:15526 | (2.0.1) player 3's or 4's box: his slot in place (his weapons, his twin) |
| `TT_COOP_NOBRAINSWAP` |  | twotowers_manual.c:15332 |  |
| `TT_COOP_NOCAMZOOM` |  | twotowers_manual.c:17459 |  |
| `TT_COOP_NOCASTBACK` |  | heroes.c:6830, heroes.c:6831 |  |
| `TT_COOP_NOCATCHUP` |  | twotowers_manual.c:7250 | (the Co-op menu's P2 Teleport) |
| `TT_COOP_NOCHEATS` |  | twotowers_manual.c:15096 | { /* (2.0.3) co-op: the pause's cheat entry (both triggers held, four buttons) as in single player -- the co-op pause never * reached the game's own (0x0007B950, which checks the cheats first). TT_COOP_NOCHEATS: as before |
| `TT_COOP_NOCLONEFOLLOW` |  | twotowers_manual.c:16517 |  |
| `TT_COOP_NOCLONES` |  | twotowers_manual.c:6187 |  |
| `TT_COOP_NOCOMBOSWAP` |  | twotowers_manual.c:5926 | int tt_coop_percam(void) { static int v = -1; extern int tt_net_on(void); if (v &lt; 0) v = getenv("TT_COOP_PERCAM") != NULL; return v \|\| (tt_net_on() && !tt_vs_on()); } /* (2.1) each player his own camera (online play) |
| `TT_COOP_NOCOPYARENA` |  | twotowers_manual.c:6212 | (off by default: the Westfold with four players crashed calling into a copy built there -- a playtest) |
| `TT_COOP_NOCOPYBREAK` |  | twotowers_manual.c:7902 | { /* a copy's weapon breaks as its original does: a shield breaks with +0x5EC bit 1 (0x92000), and its OnDie runs by name, which a copy's has no entry for: copies' shields never broke (a * playtest). The bit is taken; at 0 health the original's OnDie runs wit… |
| `TT_COOP_NOCOPYDETACH` |  | twotowers_manual.c:7891 | a copy has its original's weapons on its model's list too (the instance +0x3D0: objects +0x74, 8 bytes each, count +0x174), besides its own: one weapon on several |
| `TT_COOP_NOCOPYWPN` |  | twotowers_manual.c:7914 | { /* a copy's weapon (coop_oc_weapon) has no id: @SetWeaponID's numbers never reached it (+0x2F4 -1, +0x374 its damage 1), so copies swung for 1 where their * originals swing for 35 (a playtest: attacks that did nothing to either hero). Each second it takes i… |
| `TT_COOP_NOCOPYWPN2` |  | twotowers_manual.c:16039 | if (wo && fn == 0x000A0DB0u && MEM32(0x6B1CE4u) &gt;= 0x100000u && getenv("TT_COOP_ARENAWPN")) coop_oc_arena_on(); /* (2.1: not by default -- a weapon's copy out of the level's memory * crashed Amon Hen with four players when the level's script came to it, its o… |
| `TT_COOP_NODEATH` |  | twotowers_manual.c:8419, twotowers_manual.c:12659 |  |
| `TT_COOP_NODEATHCAMON` |  | twotowers_manual.c:8402 | { /* (the death cam allowed: Amon Hen's script turns it off (@AllowDeathCam, camera +0x18B) and the camera's player-died * then ends the mission at once -- the game over menu straight away, no slow motion, no Eye; a playtest. * TT_COOP_NODEATHCAMON: as the le… |
| `TT_COOP_NODOWNPOSE` |  | twotowers_manual.c:10812 |  |
| `TT_COOP_NODRAWMIRROR` |  | twotowers_manual.c:7011 | { /* (1.9.8) and drawn (+0x110 bit 0x20000) whenever player 1 is, outside a cutscene: the cutscene hiding put back the bit * it found, and at the Westfold's and Fangorn Forest's intros (player 2 set up during them) that was "not drawn" -- * his marker over an… |
| `TT_COOP_NOEDGEFIX` |  | twotowers_manual.c:7052 | int held = 0, push = MEMF(COOP_PADREC(coop_slot_port()) + 0x14u) * MEMF(COOP_PADREC(coop_slot_port()) + 0x14u) + MEMF(COOP_PADREC(coop_slot_port()) + 0x18u) * MEMF(COOP_PADREC(coop_slot_port()) + 0x18u) &gt; 0.09f; /* (past 0.3: in a playtest the bot's stick was… |
| `TT_COOP_NOENEMYBOXSWAP` |  | twotowers_manual.c:16981 |  |
| `TT_COOP_NOENEMYSWAP` |  | twotowers_manual.c:15371 |  |
| `TT_COOP_NOEVREDIRECT` |  | twotowers_manual.c:15286, twotowers_manual.c:15332 |  |
| `TT_COOP_NOEXTRAWPN` |  | twotowers_manual.c:17898 | (player 1's set: nothing of his own's added) |
| `TT_COOP_NOFALLPLACE` |  | twotowers_manual.c:7297 | { /* (and a long fall's own copies, +0x628 and his body's +0xE8 ([+0x494]): the next frame took his place back from them, * 600 units under Weathertop after a cutscene, a playtest; found with TT_COOP_PLACEPROBE. TT_COOP_NOFALLPLACE: as before) |
| `TT_COOP_NOFILEMACHINE` |  | twotowers_manual.c:15944 | static uint32_t m_[COOP_MAXX], rec_[COOP_MAXX], arena_[COOP_MAXX], lw_[COOP_MAXX]; const int ss_ = coop_slot_cur &gt;= 0 && coop_slot_cur &lt; COOP_MAXX ? coop_slot_cur : 0; /* (2.0.1) each extra player's own: one for all, player 3's * machine was built over player… |
| `TT_COOP_NOFIX` |  | twotowers_manual.c:14524 |  |
| `TT_COOP_NOGETUP` |  | twotowers_manual.c:8368, twotowers_manual.c:8375 | (1.9.8: and 52 / 54, the other |
| `TT_COOP_NOGLOWWATCH` |  | twotowers_manual.c:7682 | (1.9.9 merge) a playtest: player 2's own |
| `TT_COOP_NOHEADREDIR` |  | twotowers_manual.c:16095 | player 2's own heading commands: his swings' @LockHeading / @UnlockHeading / @LockHeadingToTarget, run in his step, name * "the player" and found player 1 (the lookup answers him only inside his brain's messages), so his heading stayed locked * through a swin… |
| `TT_COOP_NOHITFLAGS` |  | twotowers_manual.c:8363, twotowers_manual.c:10802 | the death sequence leaves +0x49C bit 0x40 set and +0x110 bit 0x20 clear: no hit reached him after a respawn (observed). Put them back. |
| `TT_COOP_NOHITSWAP` |  | twotowers_manual.c:17057 |  |
| `TT_COOP_NOHPGUARD` |  | twotowers_manual.c:3343, twotowers_manual.c:8437, twotowers_manual.c:12746 (+1) | extern int coop_hero_down(int); extern uint32_t coop_p1_actor(void); /* player 1 too, while player 2 is up (with both down his death is the game's own: game over) |
| `TT_COOP_NOHUD` |  | twotowers_manual.c:12967, twotowers_manual.c:12972, twotowers_manual.c:20043 | the debug panel: only as the sword's fallback or on request |
| `TT_COOP_NOHUDEXCL` |  | twotowers_manual.c:13749 | (Versus' banner: still its box) |
| `TT_COOP_NOJUMPFOLLOW` |  | twotowers_manual.c:7139 |  |
| `TT_COOP_NOLADDERMULT` |  | twotowers_manual.c:16335 |  |
| `TT_COOP_NOLATEACTIVATE` |  | twotowers_manual.c:16123 | for (k_ = 0; k_ &lt; n_; k_++) { if (n_ &gt; 1) coop_slot_set(k_); coop_attach_child_seen = sv_seen_; /* (2.1) for each extra player's twin |
| `TT_COOP_NOLEASH` |  | twotowers_manual.c:15060 | (1.9.9: no leash unless TT_COOP_LEASH sets one -- player 2 roams as he does while player 1 is down, a playtest; P2 Teleport still brings him back past 1.5 x 28 units) |
| `TT_COOP_NOLEVELLOCK` |  | menus.c:118 |  |
| `TT_COOP_NOLOCK` |  | options.c:2236 |  |
| `TT_COOP_NOLOCKMIRROR` |  | twotowers_manual.c:14486 | the level's lock flags (+0x464/+0x465: slot 1 only moves an actor when both are 0) follow player 1 |
| `TT_COOP_NOLURTZSHARE` |  | twotowers_manual.c:7636 | { /* Lurtz: player 2's hits on him count as player 1's (coop_is_lurtz), so the game's award is player 1's; if player 2 hit him in * the fight, the award runs once more in his context (a playtest: "make it so p2 also earn reward on lurtz death"). * TT_COOP_NOL… |
| `TT_COOP_NOOBBSWAP` |  | twotowers_manual.c:15543 | after its collision query the test walks the list at 0x43B0E8 only if attacker == [0x43B15C]: the objects the level * script put there with @ForcePlayerWeaponObbTestOn -- the Watcher's tentacles while they lie stretched (state 9) --, * which the player's weap… |
| `TT_COOP_NOP1WPN` |  | twotowers_manual.c:8168, twotowers_manual.c:20076 | else { /* a level that forces one first (the story's; not in Versus), then the character select's |
| `TT_COOP_NOP2AIMCTX` |  | twotowers_manual.c:17214, twotowers_manual.c:17289 | uint32_t i = MEM32(esp + 4), h = i &lt; 0xC0u ? MEM32(0x411510u + 4 * i) : 0; int sw = 0, pv_ = coop_slot_for(h); /* (2.1: any extra player's slot) |
| `TT_COOP_NOP2AIMTURN` |  | twotowers_manual.c:17267 |  |
| `TT_COOP_NOP2ARB` |  | twotowers_manual.c:17364 | { /* player 1 down: the arbitration runs with player 2 as the player: built round player 1, the enemies on player 2 stood off 20-30 units (closing in 29-44 % of the * time; 88 % on player 1 with player 2 down; a playtest). TT_COOP_NOP2ARB: as before |
| `TT_COOP_NOP2ARROW` |  | twotowers_manual.c:17837 | { extern int tt_heroes_p2_ranged(const char *who, uint32_t *m, uint32_t *t); uint32_t rm = 0, rt = 0; /* (the bowmen -- 1.9.9: any with a bow, Boromir too; Gimli throws) |
| `TT_COOP_NOP2ATKFLAG` |  | twotowers_manual.c:15564 |  |
| `TT_COOP_NOP2AXEHAND` |  | twotowers_manual.c:18808 |  |
| `TT_COOP_NOP2BLADE` |  | twotowers_manual.c:15460, twotowers_manual.c:15786 | psl = a[0] &gt;= 0x10000u && a[0] != coop_first_char && !tt_vs_on() && !getenv("TT_COOP_NOBOXSLOT") ? coop_slot_for_src(a[0]) : -1; /* (2.0.1) player 3's or 4's box: his slot in place (his weapons, his twin) |
| `TT_COOP_NOP2BOWSUB` |  | twotowers_manual.c:18844 |  |
| `TT_COOP_NOP2BOXOWN` |  | twotowers_manual.c:15474 |  |
| `TT_COOP_NOP2CAND` |  | twotowers_manual.c:17340 | { /* player 2 as a candidate target: appended to the engagement list 0x4110C0 (count 0x411394, 32 slots), which the * arbitration reads after [0x43B15C]; so the game itself can give attack slots against him. TT_COOP_NOP2CAND off. |
| `TT_COOP_NOP2DETACH` |  | twotowers_manual.c:18972 | off its bone first: the attach (0x26140) leaves a weapon already on the |
| `TT_COOP_NOP2DOWNCAM` |  | twotowers_manual.c:17681 | { /* while player 1 is down the camera's planes are player 2's: he walks on and the view follows (a playtest). The other triggers stay player 1's |
| `TT_COOP_NOP2DRAW` |  | twotowers_manual.c:18777, twotowers_manual.c:18884 |  |
| `TT_COOP_NOP2EXP` |  | twotowers_manual.c:6000, twotowers_manual.c:7548, twotowers_manual.c:7616 |  |
| `TT_COOP_NOP2FULLHP` |  | twotowers_manual.c:3440 | (1.9.9) and full: with his health |
| `TT_COOP_NOP2GIVEEXP` |  | twotowers_manual.c:16156 |  |
| `TT_COOP_NOP2GLOW` |  | twotowers_manual.c:13817 | (1.9.9) his Perfect glow: the |
| `TT_COOP_NOP2HPUPG` |  | twotowers_manual.c:3264, twotowers_manual.c:3426 | (1.9.9) 0xCCA50: how many health upgrades (0x15-0x1A) the hero |
| `TT_COOP_NOP2HUDINIT` |  | twotowers_manual.c:19520 | (1.9.9) and then his health upgrades' part of the HUD's level-start set-up of the |
| `TT_COOP_NOP2LASTCAM` |  | twotowers_manual.c:8439 | if (tt_vs_on()) return; /* (Versus: the round ends, vs_frame) |
| `TT_COOP_NOP2LASTDEATH` |  | twotowers_manual.c:12661 | player 2 the last one down: the game over is player 1's own death, and coop_down_pose stops with it: he stood there (a playtest). His death: INP_DIE, as coop_down_pose raises it, again if a blow's state took it |
| `TT_COOP_NOP2MASK` |  | twotowers_manual.c:17277 |  |
| `TT_COOP_NOP2METER` |  | twotowers_manual.c:7655 |  |
| `TT_COOP_NOP2MOVES` |  | heroes.c:9635, twotowers_manual.c:3268 | (1.9.9) a retail hero's pick kept: in his context the game picks it from his own hero's bow upgrades (17-20, asked by * 0x9BC30 for him, coop_moves_hero_swap): Legolas with upgrade 20 fires 23, the glowing arrow, and this put it back to 19 -- * a playtest ask… |
| `TT_COOP_NOP2OFFSET` |  | twotowers_manual.c:18792, twotowers_manual.c:18799 |  |
| `TT_COOP_NOP2PFXOWNER` |  | twotowers_manual.c:16215 | if (coop_mode() == 3 && coop_now() - coop_prop_hit_t &lt; 1500u && !coop_depth && !tt_vs_on() && !getenv("TT_COOP_NOPXPROP")) slot_prev = coop_slot_for_src(coop_prop_hit_by); /* (2.0.1: players 3 and 4's lights too) |
| `TT_COOP_NOP2PICKUP` |  | twotowers_manual.c:15406 |  |
| `TT_COOP_NOP2PLACED` |  | twotowers_manual.c:14611 |  |
| `TT_COOP_NOP2POPMOVE` |  | twotowers_manual.c:14935, twotowers_manual.c:14954 |  |
| `TT_COOP_NOP2PROJLIST` |  | twotowers_manual.c:17610 |  |
| `TT_COOP_NOP2PROPCTX` |  | twotowers_manual.c:18702 |  |
| `TT_COOP_NOP2PROPHIT` |  | twotowers_manual.c:19749 |  |
| `TT_COOP_NOP2PROPWPN` |  | twotowers_manual.c:18707 | { /* the record's weapon (+4): his copy ('weaponObj8b') as player 1's own ('weaponObj8') for the call, as the script may name it |
| `TT_COOP_NOP2RANGED` |  | heroes.c:452, twotowers_manual.c:17788, twotowers_manual.c:17852 |  |
| `TT_COOP_NOP2REWARD` |  | twotowers_manual.c:18545 | && self != coop_p2 && self != attacker) { cq9e_slain(self); cqd_kill(coop_now()); } /* (C7H3) the heat, (CQ9E) the revenge |
| `TT_COOP_NOP2RNGFALLBACK` |  | twotowers_manual.c:17805, twotowers_manual.c:17841 | (1.9.9) no ranged weapon in the level to copy (player 1 a guest who throws, Frodo, Gandalf; |
| `TT_COOP_NOP2RUMBLE` |  | twotowers_manual.c:1854, twotowers_manual.c:19783 | if (fb && h &gt; 0xFEED0003u) MEM32(fb) = 0; /* (B12: players 5-8, the CPU: no controller, the request done) |
| `TT_COOP_NOP2SCREENS` |  | twotowers_manual.c:500 | { extern int tt_coop_post_ph; tt_coop_post_ph = ph; } /* (for menus.c: 1 = an extra player's stats screen, 3 his shop) |
| `TT_COOP_NOP2SHOW` |  | twotowers_manual.c:15868, twotowers_manual.c:18286 | player 2's own hero's moves hiding one of his hand |
| `TT_COOP_NOP2SLOTPICK` |  | twotowers_manual.c:18777, twotowers_manual.c:18880 |  |
| `TT_COOP_NOP2STANCE` |  | twotowers_manual.c:19722, twotowers_manual.c:19757 | { extern uint32_t tt_gcall(uint32_t va, uint32_t thisptr, int n, const uint32_t *args); uint32_t c0 = ecx; int q; rc = tt_gcall(0x00098EE0u, 0, 0, NULL); ecx = c0; /* (his record's multipliers: coop_stance; for this hit the stance whose multiplier player 1's… |
| `TT_COOP_NOP2TARGET` |  | twotowers_manual.c:7493 |  |
| `TT_COOP_NOP2TYPE` |  | twotowers_manual.c:3435 |  |
| `TT_COOP_NOP2UNSTICK` |  | twotowers_manual.c:8139 |  |
| `TT_COOP_NOP2UPGITEM` |  | twotowers_manual.c:8189 |  |
| `TT_COOP_NOP2WEAPONARG` |  | twotowers_manual.c:16080, twotowers_manual.c:16101 | player 2's swing with no weapon: his hero's attack script names its weapon through a script variable his own hero's set-up * fills, and only player 1's hero's set-up runs (replayed for him) -- player 2 Aragorn beside player 1 Legolas passed an * empty second… |
| `TT_COOP_NOPASSBRAIN` |  | twotowers_manual.c:16660 |  |
| `TT_COOP_NOPATHPLACE` |  | twotowers_manual.c:6875, twotowers_manual.c:6876 | (no pathmap: his own spot, never blindly to the side) |
| `TT_COOP_NOPENDKILL` |  | twotowers_manual.c:7611 | a blow's damage can wait on the enemy (+0x3F0, its attacker +0x3F4, from 0x849F0) until its state takes it: the death and this * award then come before the threat watch notes the drop, and the last damage noted was an older one -- player 1's killing blow * we… |
| `TT_COOP_NOPERFSWAP` |  | twotowers_manual.c:5927 | int tt_coop_percam(void) { static int v = -1; extern int tt_net_on(void); if (v &lt; 0) v = getenv("TT_COOP_PERCAM") != NULL; return v \|\| (tt_net_on() && !tt_vs_on()); } /* (2.1) each player his own camera (online play) |
| `TT_COOP_NOPFXSWAP` |  | twotowers_manual.c:5928 | (test: those shared, as before) |
| `TT_COOP_NOPLACECALL` |  | twotowers_manual.c:7301 | and the game's own SetPosition (vtable +0x28, 0x865D0, as @TeleportPlayerTo), which takes his model along: with the fields alone it * stayed at the old spot (the Plains of Rohan, a playtest: his weapons 24 units from him after a teleport, then unseen and unmo… |
| `TT_COOP_NOPLAYERINIT` |  | twotowers_manual.c:15030 | the loader's walk inits the twin: as it does the player, with +0x49C bit 0 |
| `TT_COOP_NOPOSTKEEP` |  | twotowers_manual.c:301 |  |
| `TT_COOP_NOPROJDMG` |  | twotowers_manual.c:17500 |  |
| `TT_COOP_NOPROXAGGRO` |  | twotowers_manual.c:7953 | if (coop_thr[k].th[0] &lt; 1 && coop_thr[k].th[1] &lt; 1 && !boss) { /* no threat: the game decides, but for the hero much nearer it: left alone it favoured player 1 * (playtest logs, enemies with player 2 the nearer: 20 on player 1, 9 on him). 2 units of margin, o… |
| `TT_COOP_NOPXMETER` |  | twotowers_manual.c:19622, twotowers_manual.c:20237 |  |
| `TT_COOP_NOPXNAME` |  | twotowers_manual.c:20302 |  |
| `TT_COOP_NOPXPOP` |  | twotowers_manual.c:20279 |  |
| `TT_COOP_NOPXPROJLIST` |  | twotowers_manual.c:17612 | (2.0.1) players 3 and 4's too: their arrows and throws |
| `TT_COOP_NOPXPROP` |  | twotowers_manual.c:16213, twotowers_manual.c:18684 | (2.0.1: players 3 and 4's lights too) |
| `TT_COOP_NOPXSWORD` |  | twotowers_manual.c:20017, twotowers_manual.c:20055, twotowers_manual.c:20058 (+1) | (beside his sword: his number and hero, DOWN and the countdown while down) |
| `TT_COOP_NOREADY` |  | menus.c:1486 |  |
| `TT_COOP_NORETRYKEEP` |  | twotowers_manual.c:6031, twotowers_manual.c:6033 | if (coop_kept && !getenv("TT_COOP_TESTEXP")) { /* a retry of the same level (it used to erase his kills): his level experience * kept when the game kept player 1's, else from 0 as player 1's. TT_COOP_NORETRYKEEP: from 0 always |
| `TT_COOP_NORING` |  | twotowers_manual.c:12870 | while the game shows player 1's gauge (HUD list 1 on), not in a cutscene (they used to show in them) |
| `TT_COOP_NOSCENEFOLLOW` |  | twotowers_manual.c:7193 | in a cutscene that walks player 1 (Gates of Moria's opening: about 46 units in two legs over ~20 s, no jump; * player 2's stick does nothing then), player 2 keeps his offset from player 1 (from his last placement), so they * come out of it side by side; where… |
| `TT_COOP_NOSETPLAYER2` |  | twotowers_manual.c:15254 | for (k_ = 0; k_ &lt; n_; k_++) { coop_slot_set(k_); /* (2.1) each extra player's twin |
| `TT_COOP_NOSHARE50` |  | twotowers_manual.c:6714 |  |
| `TT_COOP_NOSHAREDCAM` |  | twotowers_manual.c:17398 | game over: the game's own death cam, untouched |
| `TT_COOP_NOSMALLID` |  | twotowers_manual.c:15694 |  |
| `TT_COOP_NOSMALLPOOL` |  | twotowers_manual.c:16555, twotowers_manual.c:16566, twotowers_manual.c:16572 | (spawners of 2 only: bigger ones the script sends out again itself) |
| `TT_COOP_NOSTARTPLACE` |  | twotowers_manual.c:7225 |  |
| `TT_COOP_NOSTATS` |  | twotowers_manual.c:14515 | the twin's stats from the same database record |
| `TT_COOP_NOSTUCKPUT` |  | twotowers_manual.c:7273 |  |
| `TT_COOP_NOSWORD` |  | twotowers_manual.c:12967, twotowers_manual.c:12972, twotowers_manual.c:13684 | the debug panel: only as the sword's fallback or on request |
| `TT_COOP_NOTAGHIDE` |  | twotowers_manual.c:13370 |  |
| `TT_COOP_NOTAGS` |  | twotowers_manual.c:13324 | { extern int tt_split_on_now(void); if (tt_split_on_now()) return; } /* (split screen: the markers are for one shared view; PD5 puts them in each view) |
| `TT_COOP_NOTAKE` |  | twotowers_manual.c:14529 | (bisecting) |
| `TT_COOP_NOTEETH` |  | twotowers_manual.c:13987 | (1.9.7) the silver strip under the blade (player 1's sword's elements 1-6, the |
| `TT_COOP_NOTELEKEY` |  | menus.c:1890 | if (tt_net_on()) return 0; /* (2.1, online: no P2 Teleport -- each his own camera; a setting changed on one machine only parts the games) |
| `TT_COOP_NOTGTSWAP` |  | twotowers_manual.c:15369 | (2026-10-20) or whose target (node +8) is the twin: the per-character messages (type 43, about one a frame for each * hero) come from no character, so the twin's ran as player 1's and their scripts named Legolas: he took Gimli's * aiming pitch and swings (TT_… |
| `TT_COOP_NOTHREAT` |  | twotowers_manual.c:7925 |  |
| `TT_COOP_NOTRAIL` |  | twotowers_manual.c:6854 |  |
| `TT_COOP_NOTURNSPEED` |  | twotowers_manual.c:14562 | player 2's turning: each character's movement node (+0x164: +4 the next node, +8 its owner) holds the turn acceleration at * +0x34 and the top turn speed at +0x38 (rad/s; @SetTurnSpeed writes them). Player 1's are 94.2 and 9.4 on Balin's Tomb, the * twin's 40… |
| `TT_COOP_NOTWINTP` |  | twotowers_manual.c:14121 | { /* (2.0.1) the level's script moving "the player" to another floor while it ran in an extra player's context (his kill ended * the floor): the Tower of Orthanc's teleport to its next level took player 3 up to it (399.9) and left player 1 and the others * on… |
| `TT_COOP_NOUNSEENLOG` |  | twotowers_manual.c:7079 | player 2 not drawn (+0x110 bit 0x8000 off: no frame drew him) 2 s outside a cutscene, while player 1 |
| `TT_COOP_NOWAKE` |  | twotowers_manual.c:6947 |  |
| `TT_COOP_NOWEAPONHIT` |  | twotowers_manual.c:18196 |  |
| `TT_COOP_NOWPNID` |  | twotowers_manual.c:3464 |  |
| `TT_COOP_NOWPNSHOW` |  | twotowers_manual.c:12718 | a revived hero's weapons: the get-up left one of player 1's weapons with +0x110 bit |
| `TT_COOP_NOWSINK` |  | twotowers_manual.c:15805 | player 1's weapon he has no copy of, named in player 2's events or context: the sink (coop_p2_weapon_sink) |
| `TT_COOP_NOWTTORCH` |  | twotowers_manual.c:18714 | { extern int coop_on_weathertop; /* (2.0.1) Weathertop: any of his blows on a prop as player 1's torch's (weaponObj8) -- Gimli's swings never bring * his torch to the fire, so as players 2 to 4 he could never light it (a playtest: only some players could * hu… |
| `TT_COOP_OLDBAR` |  | twotowers_manual.c:13729 | { /* (1.9.9) his red bar and fill from his own run of the HUD's health update (sub_000CCF30), placed mirrored: their * lengths, his health upgrades' longer bar, the fill's colour by his health, as player 1's. A playtest: "theres still * a red gauge on it" --… |
| `TT_COOP_OLDBG` |  | options.c:1935, options.c:1951 |  |
| `TT_COOP_OLDCATCHUP` |  | twotowers_manual.c:3962, twotowers_manual.c:7249 | (not while player 1 is off the pathmaps or in a cutscene: a bot run put him |
| `TT_COOP_OLDELMEM` |  | twotowers_manual.c:12997 |  |
| `TT_COOP_OLDHPSCALE` |  | twotowers_manual.c:8474 | { /* (1.9.9) the health scaled against the most with the health upgrades (0x82670: +0x300 + 200 each, not scaled): player 1 * started at (1000 + 600) x 1.5 = 2400 with 2100 the most (a bot run). TT_COOP_OLDHPSCALE: against +0x300, as before |
| `TT_COOP_OLDKILL` |  | twotowers_manual.c:7549, twotowers_manual.c:7616 | (now the game's own award decides, sub_00099D40 below) |
| `TT_COOP_OLDNOPMJUMP` |  | twotowers_manual.c:7144 | (with no pathmap there player 2 stays put until player 1 has one: a cutscene at Weathertop parked player 1 * 32 units under the summit, off the map, player 2 was put beside him and fell into the void, a playtest) |
| `TT_COOP_OLDPROJECT` |  | twotowers_manual.c:13148 | (the frustum, compared with the old way below while TT_COOP_PROJLOG) |
| `TT_COOP_OLDPXNAME` |  | twotowers_manual.c:14939, twotowers_manual.c:14966 | list 1's element 15: the special move's name, raised in his context (0xCCB30: its text 0x4A4A98 and its time 0x4A55B8; * the shown flag 0x4A4A88 only comes on at the HUD's next tick, 0xCD570 -- waiting for it here missed every one) |
| `TT_COOP_OLDSTEPARG` |  | twotowers_manual.c:14546 | the same frame time as player 1's (until 2026-10-18 a stray stack word was passed, about 0: his rating meter and Perfect time never ran down) |
| `TT_COOP_OLDWPN` |  | twotowers_manual.c:17917, twotowers_manual.c:17938, twotowers_manual.c:17942 | if (!extra) for (i = 0; i &lt; coop_nwpn; i++) if (coop_wpn_orig[i] == child) return coop_wpn_copy[i]; /* built already: the same copy again |
| `TT_COOP_ORTHMID` |  | twotowers_manual.c:17380 |  |
| `TT_COOP_ORTHNOCLAMP` |  | twotowers_manual.c:6908 | (2.0.1) the Tower of Orthanc: its floor a disc about 38 units across the middle (0, 0), |
| `TT_COOP_OWNREC` |  | twotowers_manual.c:6600 | (testing) the twin gets its own record, aragornHeroOb2: the level script has no object for that name, and a script event reaching the twin (an enemy's hit on player 1 with player 2 close by) then runs on a garbage VM context and crashes. Default: the twin sha… |
| `TT_COOP_P1CTL` |  | twotowers_manual.c:14468 | (2.0.2, research) player 1's control, logged on each change (at most 4 a second): |
| `TT_COOP_P1CTLKEEP` |  | twotowers_manual.c:14462 | (2.0.2) player 1 is always player-controlled outside a cutscene: |
| `TT_COOP_P1DOWNAT` |  | twotowers_manual.c:14771, twotowers_manual.c:14771 | (testing) |
| `TT_COOP_P1DUMP` |  | twotowers_manual.c:14340 | { /* (research) TT_COOP_P1DUMP=dir: every 250 ms of play, player 1's hero (0x800 bytes), the twin's, and the player * globals 0x43B000-0x43B400 and 0x1B0B00-0x1B0E00 to &lt;dir&gt;/d&lt;n&gt;.bin, with player 1's pad (RY, LT) in the log: what aims |
| `TT_COOP_P1GOTO` |  | twotowers_manual.c:14252 | { /* bot test: TT_COOP_P1GOTO = "x,y,ms": player 1 put at x,y (his height kept) ms after player 2 takes over, once a level |
| `TT_COOP_P1GOTOZ` |  | twotowers_manual.c:14256, twotowers_manual.c:14256 |  |
| `TT_COOP_P1GUARD` |  | options.c:307, options.c:357 | (2.0.1: off, as in 2.0.0 -- the devices as chosen) |
| `TT_COOP_P1LOCKOBJ` |  | twotowers_manual.c:14234, twotowers_manual.c:14235 | (test) player 1's lock held on this object (hex) |
| `TT_COOP_P1MACHINE` |  | twotowers_manual.c:15992 |  |
| `TT_COOP_P1MENUS` |  | menus.c:1838 | (2.0.1: every device drives the menus, as in 2.0.0 -- the player-1-only menus left a |
| `TT_COOP_P1METER` |  | twotowers_manual.c:19631 |  |
| `TT_COOP_P1ON2` |  | twotowers_manual.c:14099 | (testing) player 1 read from the virtual pad |
| `TT_COOP_P1POPSHOT` |  | twotowers_manual.c:13879 | { /* bot test: TT_COOP_P1POPSHOT=file dumps the frame 0.5 s after player 1's popup word first shows |
| `TT_COOP_P1PORT` |  | twotowers_manual.c:457, twotowers_manual.c:460, twotowers_manual.c:5859 | (bot test) player 1 on this port: with |
| `TT_COOP_P1RESPAWNTRAIL` |  | twotowers_manual.c:8351 | (player 1: beside player 2 on his ground; the trail is player 1's own, far behind him at times, a playtest) |
| `TT_COOP_P1RING` |  | twotowers_manual.c:13806 |  |
| `TT_COOP_P1SEEK` |  | twotowers_manual.c:5747, twotowers_manual.c:5779, twotowers_manual.c:5784 | player 1's pad (the only real handle; port record 2 here): zeroed while he is down; with TT_COOP_P1SEEK (bot test) his steering bot |
| `TT_COOP_P1SEEKBTN` |  | twotowers_manual.c:5807, twotowers_manual.c:5807 | if (tt_vs_on() && coop_p2 &gt;= 0x10000u) g = coop_p2; /* (Versus: player 2) |
| `TT_COOP_P1SILVER` |  | twotowers_manual.c:19515 |  |
| `TT_COOP_P1TRACE` |  | twotowers_manual.c:7186 | (testing) player 1 through a level's opening |
| `TT_COOP_P1TRACK` |  | twotowers_manual.c:7116, twotowers_manual.c:7118 | (bot test) player 1 walked along a route taken from a playtest log: "ms x y z" points, ms from player 2's take-over |
| `TT_COOP_P1UPGRADES` |  | twotowers_manual.c:3239 |  |
| `TT_COOP_P1WDUMP` |  | twotowers_manual.c:14291 | { /* (research) TT_COOP_P1WDUMP=dir: every 250 ms, player 1's weapon objects (owner +0x11C, up to 6, 0x300 bytes each) and * the anim machine he shares with the twin (+0x3F8, 0x400) to &lt;dir&gt;/w&lt;n&gt;.bin, logged with whether player 2 aims * (TT_COOP_P2AIMTEST): L… |
| `TT_COOP_P2AIMFILL` |  | twotowers_manual.c:7503 | { /* (1.9.8) nor while player 2 himself aims (LT: bit 0x4000 of his pad record's held buttons, as the aim dot reads it), and * a little after: his lock is the game's own pick then -- an explosive barrel too. Before, this put the nearest orc * back every frame… |
| `TT_COOP_P2AIMTEST` |  | twotowers_manual.c:3941, twotowers_manual.c:3949, twotowers_manual.c:5505 |  |
| `TT_COOP_P2ALLBOWS` |  | twotowers_manual.c:18937 | (the twin too: his set-up, before the take-over, puts one on his back) |
| `TT_COOP_P2AT` |  | twotowers_manual.c:14758, twotowers_manual.c:14758, twotowers_manual.c:14764 (+1) | (test) |
| `TT_COOP_P2ATKFLAGGUEST` |  | twotowers_manual.c:15561 | (1.9.9) the retail three as well: player 2 Legolas, Aragorn or Isildur beside player 1 as another hero moves in that * hero's machine too -- a playtest on the Deeping Wall: player 2 Legolas or Aragorn hit no enemy and kicked no ladder * down (69 boxes, 17 wit… |
| `TT_COOP_P2BOMBTEST` |  | twotowers_manual.c:5518 | (bot test) player 2 shoots at the nearest explosive prop ('prop_*bomb*', role 7, within 45) |
| `TT_COOP_P2BOT` |  | options.c:149, twotowers_manual.c:5499, twotowers_manual.c:10313 | enum { CO_DIFF, CO_ICONS, CO_ZOOM, CO_TELE, CO_BOT, CO_PICK, CO_IMP, CO_PLAYERS, CO_REPLACE, CO_P3BOT, CO_P4BOT, CO_N }; /* (2.1: CO_PLAYERS, 2 to 4: 0 to 2) */ /* (CO_IMP: the solo game's Impossible, 1.9.7) |
| `TT_COOP_P2CAMTRIG` |  | twotowers_manual.c:17686 | (2.1: players 3 and 4 too) |
| `TT_COOP_P2CHAR` |  | net.c:947, net.c:959, twotowers_manual.c:8161 | net_setenv("TT_VS_FFA", s_settings[ST_MODE] && np &gt;= 3 && s_settings[ST_VSKIND] == 2 ? "1" : NULL); /* (or Free-for-all) |
| `TT_COOP_P2COPY` |  | heroes.c:5749 | extern int tt_vs_on(void); /* (2.0.4) not in Versus: there the same hero for everyone is a choice (a playtest: Aragorn chosen for all four * in a free-for-all, the others came in as Legolas, Gimli and Isildur) -- players 3 and 4 of their own come by vsx_decid… |
| `TT_COOP_P2DIE` |  | twotowers_manual.c:2913, twotowers_manual.c:2926 | { /* player 2: the level script's death check runs in his context (he is [0x43B15C] then) and calls this on him as the player: death animation to state 50, his weapons dropped, the death cam (observed). His going down is ours (coop_death_frame): skipped. TT_C… |
| `TT_COOP_P2DIFF` |  | twotowers_manual.c:14222, twotowers_manual.c:14222 | (research) once a level: the words player 1 and player 2 differ in, and in their components |
| `TT_COOP_P2DRAIN2` |  | twotowers_manual.c:7659 | (the game drains it itself now that enemy boxes on him run in his context, sub_000BAD10: then this call was a second * drain -- a bot run: 5 hits taken, 10 drains, player 1 one a hit; a playtest: "his combo meter never raise") |
| `TT_COOP_P2GAMESTART` |  | heroes.c:9321, twotowers_manual.c:17556 | (1.9.8: his shot leaves his hand now, coop_launch_pre; this only with TT_COOP_P2GAMESTART) |
| `TT_COOP_P2GOTO` |  | twotowers_manual.c:14276 | { /* bot test: TT_COOP_P2GOTO = "x,y,ms": player 2 put at x,y (on player 1's height) ms after he takes over, once a level |
| `TT_COOP_P2GOTOHOLD` |  | twotowers_manual.c:7260, twotowers_manual.c:7260 |  |
| `TT_COOP_P2GOTOZ` |  | twotowers_manual.c:14280, twotowers_manual.c:14280 |  |
| `TT_COOP_P2HERO` |  | twotowers_manual.c:6016, twotowers_manual.c:6016 | if (coop_rec_addr) { /* player 2's record: his hero's (TT_COOP_P2HERO = hero index; default player 1's hero), the level's running experience from 0 |
| `TT_COOP_P2INSCENE` |  | twotowers_manual.c:14143 | { /* player 2 not drawn in an in-game cutscene (a playtest: "he appears sometimes beside p1 and create funny scenarios"): * at once by the game's own test for one, coop_scene_cam (or after 0.4 s of tt_in_scene: that alone left him seen 0.7 s, a playtest), his… |
| `TT_COOP_P2KEEPPROJ` |  | heroes.c:9623 |  |
| `TT_COOP_P2KILLMS` |  | twotowers_manual.c:12651, twotowers_manual.c:12651 |  |
| `TT_COOP_P2NAMETEST` |  | twotowers_manual.c:12541, twotowers_manual.c:12543 | (test) player 2's special move name raised in his context every 5 s, and where it shows |
| `TT_COOP_P2OWNBRAIN` |  | twotowers_manual.c:15999 | (the brain: set, it went back to player 1's within 3 s, observed; the animation machine alone gives the moves) |
| `TT_COOP_P2PROJMAP` |  | heroes.c:9635 | (1.9.9) a retail hero's pick kept: in his context the game picks it from his own hero's bow upgrades (17-20, asked by * 0x9BC30 for him, coop_moves_hero_swap): Legolas with upgrade 20 fires 23, the glowing arrow, and this put it back to 19 -- * a playtest ask… |
| `TT_COOP_P2PROPONLY` |  | twotowers_manual.c:19750 |  |
| `TT_COOP_P2QUIVER` |  | twotowers_manual.c:14642, twotowers_manual.c:14642 | (a quiver: 40, as the game's gave him 1 -&gt; 41) |
| `TT_COOP_P2SCENE` |  | twotowers_manual.c:16186 |  |
| `TT_COOP_P2SHOOTOBJ` |  | twotowers_manual.c:5512, twotowers_manual.c:5513 | (bot test) player 2 shoots at this object (hex address), logging its health |
| `TT_COOP_P2SHOOTPROP` |  | twotowers_manual.c:5506 | (bot test) player 2 aims (LT), turning slowly, and shoots whatever prop (not a character) his lock is on |
| `TT_COOP_P2SHOOTTEST` |  | twotowers_manual.c:5528 | (bot test) player 2 shoots at the nearest living enemy (within 30, his height) and nothing else |
| `TT_COOP_P2SHOTZ` |  | twotowers_manual.c:17558, twotowers_manual.c:17558 |  |
| `TT_COOP_P2TAKEALL` |  | twotowers_manual.c:18945 |  |
| `TT_COOP_P2TOPROP` |  | twotowers_manual.c:14261 | { /* bot test: TT_COOP_P2TOPROP = ms: player 2 put 1.5 before the nearest breakable prop, facing it, once a level, and its health logged each second |
| `TT_COOP_P2TRIGGERS` |  | twotowers_manual.c:17682 | (pickups are his to take; a damage box, fire and the like, burns him too: a playtest; spawns, event scripts and cutscenes stay player 1's) |
| `TT_COOP_P2TURNACC` |  | twotowers_manual.c:14565, twotowers_manual.c:14565 | (no top speed, a request: it never limited him. The acceleration does: 180 degrees in 18 frames at 1x, 16 at 1.3x, player 1's, 14 at 2x, bot runs) |
| `TT_COOP_P2TURNMAX` |  | twotowers_manual.c:14566, twotowers_manual.c:14566 | float acc = MEMF(c + 0x34) * (getenv("TT_COOP_P2TURNACC") ? (float)atof(getenv("TT_COOP_P2TURNACC")) : 1.3f), top = 1000.0f; /* (no top speed, a request: it never limited him. The acceleration does: 180 degrees in 18 frames at 1x, 16 at 1.3x, player 1's, 14 a… |
| `TT_COOP_P2WORDS` |  | twotowers_manual.c:7092 | (research) player 2's small-number words that changed (his and his model instance's), each second |
| `TT_COOP_P2_ROLE1` |  | twotowers_manual.c:14533 | default: keep +114 = 2 (bisecting the HUD hang) |
| `TT_COOP_P3BOTSET` |  | options.c:149 | enum { CO_DIFF, CO_ICONS, CO_ZOOM, CO_TELE, CO_BOT, CO_PICK, CO_IMP, CO_PLAYERS, CO_REPLACE, CO_P3BOT, CO_P4BOT, CO_N }; /* (2.1: CO_PLAYERS, 2 to 4: 0 to 2) */ /* (CO_IMP: the solo game's Impossible, 1.9.7) |
| `TT_COOP_P3CHAR` |  | net.c:948, net.c:959, twotowers_manual.c:20073 | net_setenv(tt_coop_setting_env(3), "0"); /* (no teleport: each his own camera) |
| `TT_COOP_P4BOTSET` |  | options.c:149 | enum { CO_DIFF, CO_ICONS, CO_ZOOM, CO_TELE, CO_BOT, CO_PICK, CO_IMP, CO_PLAYERS, CO_REPLACE, CO_P3BOT, CO_P4BOT, CO_N }; /* (2.1: CO_PLAYERS, 2 to 4: 0 to 2) */ /* (CO_IMP: the solo game's Impossible, 1.9.7) |
| `TT_COOP_P4CHAR` |  | net.c:949, net.c:959, twotowers_manual.c:20073 | net_setenv(tt_coop_setting_env(3), "0"); /* (no teleport: each his own camera) |
| `TT_COOP_PAD2SCRIPT` |  | options.c:300, options.c:301, twotowers_manual.c:3496 (+2) | (P2 Bot Off: a person plays player 2) |
| `TT_COOP_PAD2SEEK` |  | twotowers_manual.c:3534, twotowers_manual.c:3536, twotowers_manual.c:5499 | bot test: steer player 2 to his target and attack |
| `TT_COOP_PADPOLLLOG` |  | twotowers_manual.c:5707 | (research) the handles the game polls, per screen, once a second each |
| `TT_COOP_PADRECLOG` |  | twotowers_manual.c:14723 | (research) each port's pad record: held buttons (+0x34), the analog bytes, the handle (+0x144) |
| `TT_COOP_PAGEONEPAD` |  | menus.c:2275 | (2.1) the menus, the pause, the game over and the Co-op pages: player 1's controller only (a playtest: "only player 1 can control the menus") -- * the others' still on their character select (its own merge, above), their stats and shop after a level (pshop: C… |
| `TT_COOP_PAUSEONEPAD` |  | menus.c:2264, menus.c:2265 | (the pause menu too, screen 6 or 8 with the pause list up: only the pad on player 1's port could leave it) |
| `TT_COOP_PDMGKILL0` |  | twotowers_manual.c:17517, twotowers_manual.c:17524 | (its pending damage gone: not taken twice later) |
| `TT_COOP_PERCAM` |  | twotowers_manual.c:5925 | (2.1) each player his own camera (online play) |
| `TT_COOP_PFXLOG` |  | twotowers_manual.c:16219 |  |
| `TT_COOP_PICKANY` |  | twotowers_manual.c:14786, twotowers_manual.c:14786 |  |
| `TT_COOP_PICKKIND` |  | twotowers_manual.c:14786, twotowers_manual.c:14786 |  |
| `TT_COOP_PICKLOG` |  | twotowers_manual.c:15435, twotowers_manual.c:15445 |  |
| `TT_COOP_PICKOUT` |  | twotowers_manual.c:14792 | (test: as if out) |
| `TT_COOP_PICKP1` |  | twotowers_manual.c:14793 | if (getenv("TT_COOP_PICKOUT")) MEM32(va + 0x3F8) = 2u; /* (test: as if out) |
| `TT_COOP_PICKTEST` |  | twotowers_manual.c:14772 | if (getenv("TT_COOP_P1DOWNAT") && coop_p2 &gt;= 0x10000u && coop_p2_t0 && now - coop_p2_t0 &gt; (uint32_t)atoi(getenv("TT_COOP_P1DOWNAT"))) { extern void coop_p1_down_now(void); static int done; if (!done) { done = 1; coop_p1_down_now(); tt_dbg("[COOPPICK] test: pl… |
| `TT_COOP_PICKUPS` |  | options.c:149 | enum { CO_DIFF, CO_ICONS, CO_ZOOM, CO_TELE, CO_BOT, CO_PICK, CO_IMP, CO_PLAYERS, CO_REPLACE, CO_P3BOT, CO_P4BOT, CO_N }; /* (2.1: CO_PLAYERS, 2 to 4: 0 to 2) */ /* (CO_IMP: the solo game's Impossible, 1.9.7) |
| `TT_COOP_PLACEPROBE` |  | twotowers_manual.c:7209 | (research) the put-beside undone the next frame: where else player 2's old place is kept |
| `TT_COOP_PLAYERS` |  | net.c:950, net.c:959, twotowers_manual.c:19875 (+1) | net_setenv(tt_coop_setting_env(3), "0"); /* (no teleport: each his own camera) |
| `TT_COOP_PLAYERSSET` |  | options.c:149 | enum { CO_DIFF, CO_ICONS, CO_ZOOM, CO_TELE, CO_BOT, CO_PICK, CO_IMP, CO_PLAYERS, CO_REPLACE, CO_P3BOT, CO_P4BOT, CO_N }; /* (2.1: CO_PLAYERS, 2 to 4: 0 to 2) */ /* (CO_IMP: the solo game's Impossible, 1.9.7) |
| `TT_COOP_PMLOG` |  | twotowers_manual.c:6807 |  |
| `TT_COOP_PMPROBE` |  | twotowers_manual.c:6769 |  |
| `TT_COOP_PMTP` |  | twotowers_manual.c:6791, twotowers_manual.c:6792 | (test) TT_COOP_PMTP="ms,w,x,y,z;...": at ms after the first call, hero w (1, 2, or 3 both, player 2 then 3 units east) put at x y z (with TT_COOP_NOJUMPFOLLOW) |
| `TT_COOP_PMTPLOCK` |  | twotowers_manual.c:6802 | (test: player 1 locked as the level's scripted moves leave him) |
| `TT_COOP_POPCW` |  | twotowers_manual.c:13842, twotowers_manual.c:13842, twotowers_manual.c:13869 (+1) | { /* the word is drawn from its box's left edge: mirrored, it ends where player 1's starts from his gauge (about 15 units a letter) |
| `TT_COOP_PROJHITALL` |  | twotowers_manual.c:17576 | (not in Versus: the other hero is the target there) |
| `TT_COOP_PROJLOCKNOW` |  | twotowers_manual.c:17582 |  |
| `TT_COOP_PROJLOG` |  | twotowers_manual.c:13151, twotowers_manual.c:17527, twotowers_manual.c:17528 (+2) | if (MEM32(v + 0x114) == 3) MEM8(v + 0x526) = 1; /* (a hero hurt it: the kill award's flag, as 0x84220 sets it -- sub_00084220) |
| `TT_COOP_PROJSTACK` |  | twotowers_manual.c:17143, twotowers_manual.c:17643 | (research) a projectile's hit: the code addresses on the stack (who called) |
| `TT_COOP_PROPHITLOG` |  | twotowers_manual.c:15333, twotowers_manual.c:17110, twotowers_manual.c:17648 | (research) messages to a prop (an explosive barrel): type, source, its owner |
| `TT_COOP_PROPNAME` |  | twotowers_manual.c:14265 |  |
| `TT_COOP_PROPSCAN` |  | twotowers_manual.c:14753 | (research) the level's props |
| `TT_COOP_PXBOMBCTX` |  | twotowers_manual.c:18690 |  |
| `TT_COOP_PXBOT` |  | twotowers_manual.c:5483 | { int v = tt_coop_setting(coop_slot_cur == 1 ? 9 : 10); /* (options.c: P3 Bot / P4 Bot -- off, on, auto) |
| `TT_COOP_PXCOPY` |  | heroes.c:5761, twotowers_manual.c:20079 | (2.1) his pick player 1's own hero: one of his own instead, as player 2's |
| `TT_COOP_PXELLOG` |  | twotowers_manual.c:20185 |  |
| `TT_COOP_PXINPLOG` |  | twotowers_manual.c:8242 | (research) the inputs each player's machine gets |
| `TT_COOP_PXLIST` |  | heroes.c:6864 | (2.1) players 3 and 4: no list of the level's patched -- their models load |
| `TT_COOP_PXMETERLOG` |  | twotowers_manual.c:19592, twotowers_manual.c:20238 | (the combo ring: his own meter, not player 1's -- 2.1) |
| `TT_COOP_PXNAMECW` |  | twotowers_manual.c:20303, twotowers_manual.c:20303 |  |
| `TT_COOP_PXNAMES` |  | twotowers_manual.c:20055 | (2.1: the "P3 GIMLI" tags under the swords gone -- a playtest; the marks over their heads stay) |
| `TT_COOP_PXPOPCW` |  | twotowers_manual.c:20281, twotowers_manual.c:20281 |  |
| `TT_COOP_PXPOPFONT` |  | twotowers_manual.c:20284, twotowers_manual.c:20284 | if (getenv("TT_COOP_PXPOPSMALL")) MEM32(e + 0x2C) = *(const uint32_t *)(A2 + 26u * 0xDCu + 0x2C); /* (the arrows' count's letters: digits alone, the word came out blank -- the word's own font kept, 2.0.1) |
| `TT_COOP_PXPOPLOG` |  | twotowers_manual.c:20278, twotowers_manual.c:20294 | { /* (2.1) his rating word after a kill of his (Fair, Good, Excellent, Perfect, a move's name: list 1's 14, the popup) -- small, * under his medallion, and not on player 1's gauge (a playtest: "player 3 and 4 huds show the good, excellent ..." ) |
| `TT_COOP_PXPOPSHOT` |  | twotowers_manual.c:20280, twotowers_manual.c:20280, twotowers_manual.c:20312 (+1) | if (MEM32(p15 + 0x34) == ntx) { if (!coop_nm_hid) { coop_nm_saved = MEM8(p15 + 0x24); coop_nm_hid = 1; } MEM8(p15 + 0x24) = 0; } /* (not on player 1's: put back after the draw) |
| `TT_COOP_PXPOPSMALL` |  | twotowers_manual.c:20283 | (the arrows' count's letters: digits alone, the word came out blank -- the word's own font kept, 2.0.1) |
| `TT_COOP_PXPOPXY` |  | twotowers_manual.c:20292, twotowers_manual.c:20292 | (test) |
| `TT_COOP_PXSTLOG` |  | twotowers_manual.c:3539 | (research) an extra player's state changes, with his buttons |
| `TT_COOP_PXUNSTICK` |  | twotowers_manual.c:3543 | (opt-in: the cause found, 0x43B3D8 now each player's, coop_blk) |
| `TT_COOP_RATELOG` |  | twotowers_manual.c:17008 |  |
| `TT_COOP_READYEL` |  | menus.c:1471 | (1.9.9: a language: the element, its words translated -- the picture is drawn from the menu font's own letters) |
| `TT_COOP_RECDUMP` |  | twotowers_manual.c:7704, twotowers_manual.c:17801 |  |
| `TT_COOP_RECHEX` |  | twotowers_manual.c:318 |  |
| `TT_COOP_RECSYNC` |  | twotowers_manual.c:7700 | (opt-in) his copy follows player 1's record (the hero's settings, e.g. +4 set at the level's start) except his own progression: +0x6C..+0x7F experience and level, +0x90..+0x1FF the level's running experience and kill counts |
| `TT_COOP_RECWATCH` |  | twotowers_manual.c:367 | { /* (research) TT_COOP_RECWATCH: both heroes' records (experience +0x6C, level +0x78, the level's +0x90) logged at * each change, with the front-end screen and the hero byte |
| `TT_COOP_REGLOG` |  | twotowers_manual.c:14589, twotowers_manual.c:14590 | (research) every registered object: its class and name (TT_COOP_REGLOG=substring to filter, or 1) |
| `TT_COOP_REMAP` |  | heroes.c:5793 | (co-op: player 2's guest too: re-rigged onto Aragorn's skeleton he came out a mess) |
| `TT_COOP_REPLACESET` |  | options.c:149 | enum { CO_DIFF, CO_ICONS, CO_ZOOM, CO_TELE, CO_BOT, CO_PICK, CO_IMP, CO_PLAYERS, CO_REPLACE, CO_P3BOT, CO_P4BOT, CO_N }; /* (2.1: CO_PLAYERS, 2 to 4: 0 to 2) */ /* (CO_IMP: the solo game's Impossible, 1.9.7) |
| `TT_COOP_REPLAY` |  | twotowers_manual.c:15828, twotowers_manual.c:15828 |  |
| `TT_COOP_RESPAWN` |  | twotowers_manual.c:3131, twotowers_manual.c:3131 | if (tt_vs_on()) return 0xFFFFFFFFu; /* (Versus: no respawn: the round ends, vs_frame) |
| `TT_COOP_RESPAWNID` |  | twotowers_manual.c:19029, twotowers_manual.c:19030 | bot test: start the level from a checkpoint (the respawn id @SetRespawnId keeps at 0x1BB354) |
| `TT_COOP_REVIVESCAN` |  | twotowers_manual.c:12704, twotowers_manual.c:12708 | (research) which state-machine event takes player 1 out of the dead state 47 |
| `TT_COOP_RING` |  | twotowers_manual.c:12870 | while the game shows player 1's gauge (HUD list 1 on), not in a cutscene (they used to show in them) |
| `TT_COOP_RINGLOG` |  | twotowers_manual.c:12893 |  |
| `TT_COOP_RINGOVER` |  | options.c:1282 | (co-op pages: the ring drawn over the |
| `TT_COOP_RINGR` |  | twotowers_manual.c:12872, twotowers_manual.c:12872 | int show = getenv("TT_COOP_RING") && !getenv("TT_COOP_NORING") && coop_mode() == 3 && coop_p2 &gt;= 0x10000u && !coop_depth && coop_rec_addr && MEM8(0x4A559Cu + 1) && !tt_in_scene(); /* while the game shows player 1's gauge (HUD list 1 on), not in a cutscene (th… |
| `TT_COOP_RINGY` |  | twotowers_manual.c:12872, twotowers_manual.c:12872 | int show = getenv("TT_COOP_RING") && !getenv("TT_COOP_NORING") && coop_mode() == 3 && coop_p2 &gt;= 0x10000u && !coop_depth && coop_rec_addr && MEM8(0x4A559Cu + 1) && !tt_in_scene(); /* while the game shows player 1's gauge (HUD list 1 on), not in a cutscene (th… |
| `TT_COOP_RSDY` |  | twotowers_manual.c:12957, twotowers_manual.c:12957 | if (coop_rs_n &gt; 0 && coop_now() - coop_rs_t &lt; 250u) for (i = 0; i &lt; coop_rs_n && i &lt; 3 && n &lt; max; i++) { /* (2.1) the other players' respawn countdowns, under the first |
| `TT_COOP_SAMEHEROES` |  | menus.c:1384 | (2.0.1) one hero to a player |
| `TT_COOP_SCENEOLDBIT` |  | twotowers_manual.c:14157 |  |
| `TT_COOP_SECLOG` |  | twotowers_manual.c:7098 | (research) the words of each hero naming a sector of the level, and the sector his place is in, every 3 s |
| `TT_COOP_SEEKBTN` |  | twotowers_manual.c:3600 |  |
| `TT_COOP_SEEKR` |  | twotowers_manual.c:3578 |  |
| `TT_COOP_SEEKSEQ` |  | twotowers_manual.c:4280 |  |
| `TT_COOP_SEEKWIN1` |  | twotowers_manual.c:3574 | { /* TT_COOP_SEEKWIN1 / TT_COOP_SEEKWIN2 = "from-to" ms after player 2 takes over: the bot is idle outside it |
| `TT_COOP_SEEKWIN2` |  | twotowers_manual.c:3574 | { /* TT_COOP_SEEKWIN1 / TT_COOP_SEEKWIN2 = "from-to" ms after player 2 takes over: the bot is idle outside it |
| `TT_COOP_SELECTOWN` |  | menus.c:2182 | (2.0.1: merged, as 2.0.0 had it for player 2 -- his pad and player 1's; players 3 and 4 the same, each on his own port. |
| `TT_COOP_SHARE118` |  | twotowers_manual.c:6703, twotowers_manual.c:6704 |  |
| `TT_COOP_SHAREDUMP` |  | twotowers_manual.c:14354 | { /* (research) TT_COOP_SHAREDUMP: pointer fields player 1 and the twin share (the same object in both), 5 s into play |
| `TT_COOP_SHARKUOLD` |  | twotowers_manual.c:7995 |  |
| `TT_COOP_SHIELDLOG` |  | twotowers_manual.c:2271, twotowers_manual.c:18760 |  |
| `TT_COOP_SHOPDUMP` |  | twotowers_manual.c:355 | { /* (research) TT_COOP_SHOPDUMP=dir: while a shop is up (screen 10), every second the save data 0x4AB000-0x4AD000 * (all hero records) and the front end 0x4AD050-0x4B9050 to &lt;dir&gt;/s&lt;n&gt;.bin, logged with the hero byte: where a * bought upgrade is kept |
| `TT_COOP_SHOPLEFTALL` |  | menus.c:2235 | (research: every left let through) |
| `TT_COOP_SHOPLOG` |  | menus.c:2232 | (research) the shop's focus words at each press |
| `TT_COOP_SHOTLOG` |  | heroes.c:9647 |  |
| `TT_COOP_SHOWLOG` |  | twotowers_manual.c:18283 | (research) who shows or hides player 2's weapons |
| `TT_COOP_SKINLISTMESH` |  | heroes.c:6880 | if (s_native && to[1] != hero[1]) G32(va + 8) = to[1]; /* his own animation set (native: his skeleton, his composed moves) |
| `TT_COOP_SKINLISTS` |  | heroes.c:6854, heroes.c:6854 | (2026-10-19) which list: each sits in a type-500 resource (a pack). The pack keyed 0E01E39C is in every * level (Weathertop's, Balin's Tomb's): the player's own; the others are the level's cutscenes'. The first * list found was a cutscene's on Weathertop and… |
| `TT_COOP_SKINPACK` |  | heroes.c:6853, heroes.c:6853 | (2026-10-19) which list: each sits in a type-500 resource (a pack). The pack keyed 0E01E39C is in every * level (Weathertop's, Balin's Tomb's): the player's own; the others are the level's cutscenes'. The first * list found was a cutscene's on Weathertop and… |
| `TT_COOP_SMALLPOOLWAIT` |  | twotowers_manual.c:16567, twotowers_manual.c:16567 |  |
| `TT_COOP_SNDLOG` |  | twotowers_manual.c:385 | { /* (research, a playtest: no character sounds until the cave troll's scene) the sound fade flags: [0x43BD21] set by * 0x000C35E0 (fade out), cleared by 0x000C3610 (fade in); [0x43BD69] gates the script sounds. Each change logged * with the front-end screen… |
| `TT_COOP_SOLODIFF` |  | twotowers_manual.c:18408, twotowers_manual.c:18421 | co-op: its own Difficulty only -- the solo game's Impossible |
| `TT_COOP_SPAWNAMMO` |  | twotowers_manual.c:14612, twotowers_manual.c:14613, twotowers_manual.c:14614 | (test: an arrows pickup put out at player 2's feet, his quiver short) |
| `TT_COOP_STDUMP` |  | twotowers_manual.c:14726 | (research) each player's machine and state words |
| `TT_COOP_STEPSLOG` |  | twotowers_manual.c:4466 |  |
| `TT_COOP_STRIPPLACE` |  | twotowers_manual.c:13704 | (1.9.7) the blade's lower strip: placed, not mirrored -- with a negative width it was never drawn in 4:3, and in widescreen it was drawn beside player 1's sword |
| `TT_COOP_STRIPTEST` |  | twotowers_manual.c:13709 |  |
| `TT_COOP_SWLOG` |  | twotowers_manual.c:13956 | (research) player 2's sword pieces (elements 0-3) each time one's shown flag or place changes |
| `TT_COOP_SWORDLOG` |  | twotowers_manual.c:13662, twotowers_manual.c:13674, twotowers_manual.c:13678 (+1) | (research) player 1's sword's elements |
| `TT_COOP_SWORDMIRROR` |  | twotowers_manual.c:13687, twotowers_manual.c:13687 | if (!ok \|\| !MEM8(COOP_HUD_ON + 0)) return; /* only while the game shows player 1's sword |
| `TT_COOP_SWORDTEST` |  | twotowers_manual.c:13688 | test: cycle 0, 1, 2 |
| `TT_COOP_TAGDIMTEST` |  | twotowers_manual.c:13392 | (bot test: player 2's marker always dimmed, to see it) |
| `TT_COOP_TAGFLIP` |  | twotowers_manual.c:13185, versus_conquest.inc:8416, versus_survival.inc:7969 (+1) | x = dx * fy - dy * fx; z = dx * fx + dy * fy; /* (right as coop_project has it: forward x up) |
| `TT_COOP_TAGHIDE` |  | twotowers_manual.c:13370, twotowers_manual.c:13371 |  |
| `TT_COOP_TAGHIGH` |  | twotowers_manual.c:13378, twotowers_manual.c:13379 | (CQ2Y) Conquest: under the |
| `TT_COOP_TAGLIFT` |  | twotowers_manual.c:13356, twotowers_manual.c:13356 | hh = !who ? 5.6f : !strcmp(who, "gimli") ? 3.6f : (!strcmp(who, "frodo") \|\| !strcmp(who, "sam") \|\| !strcmp(who, "merry") \|\| !strcmp(who, "pippin")) ? 3.4f : 5.6f; /* (tall heroes 4.6 sat at Legolas' chin; hobbits: a guess) |
| `TT_COOP_TAGLOG` |  | twotowers_manual.c:13321, twotowers_manual.c:13342, twotowers_manual.c:13397 (+2) | if (w == 1 && (cq43_solo() \|\| (sv_solo() && !sv_old23()))) continue; /* (B23) Survival alone: no P2 marker |
| `TT_COOP_TAGSOVER` |  | twotowers_manual.c:13400 | drawn now, before the game's lists: under every HUD piece (a playtest) |
| `TT_COOP_TAGZ` |  | twotowers_manual.c:13320, twotowers_manual.c:13320, twotowers_manual.c:13357 | hh = !who ? 5.6f : !strcmp(who, "gimli") ? 3.6f : (!strcmp(who, "frodo") \|\| !strcmp(who, "sam") \|\| !strcmp(who, "merry") \|\| !strcmp(who, "pippin")) ? 3.4f : 5.6f; /* (tall heroes 4.6 sat at Legolas' chin; hobbits: a guess) |
| `TT_COOP_TAKELOG` |  | twotowers_manual.c:18831 | (research) every take: who, what, its model and id |
| `TT_COOP_TAKELOGN` |  | twotowers_manual.c:18833, twotowers_manual.c:18833 | if (getenv("TT_COOP_TAKELOG") && w &gt;= 0x10000u && MEM32(w) == 0x174980u && (ecx == coop_p2 \|\| ecx == coop_first_char)) { /* (research) every take: who, what, its model and id |
| `TT_COOP_TEETHPLACE` |  | twotowers_manual.c:14001 | (placed: a negative width is not drawn here) |
| `TT_COOP_TELEPORT` |  | options.c:149 | enum { CO_DIFF, CO_ICONS, CO_ZOOM, CO_TELE, CO_BOT, CO_PICK, CO_IMP, CO_PLAYERS, CO_REPLACE, CO_P3BOT, CO_P4BOT, CO_N }; /* (2.1: CO_PLAYERS, 2 to 4: 0 to 2) */ /* (CO_IMP: the solo game's Impossible, 1.9.7) |
| `TT_COOP_TENTATKLOG` |  | twotowers_manual.c:4234 | (research) the attack on a stretched tentacle |
| `TT_COOP_TESTAIMALL` |  | twotowers_manual.c:13264 | (bot test: every player aiming) |
| `TT_COOP_TESTALLMOVES` |  | twotowers_manual.c:3247, versus_g8.inc:70, versus_g8.inc:77 | (test) every move bought, both heroes |
| `TT_COOP_TESTAMMO` |  | twotowers_manual.c:14388 | { /* bot test: TT_COOP_TESTAMMO = "p1,p2": both heroes' ammo (+0x304) set 5 s after player 2 takes over, once a level; * and (with it) each rise of either hero's ammo logged with where he stands, for the pickups |
| `TT_COOP_TESTBOSSHIT` |  | twotowers_manual.c:6975 | (bot test) a blow of 35 each 2 s |
| `TT_COOP_TESTCKPT` |  | twotowers_manual.c:14326 | { /* bot test: TT_COOP_TESTCKPT = ms: a checkpoint taken ms after the first take-over of the launch, as @SetRespawnId * does it (the id kept, player 1's level experience as an int at +0xC) |
| `TT_COOP_TESTCLEARED` |  | menus.c:113 | (test: as cleared, or not) |
| `TT_COOP_TESTDOWN` |  | twotowers_manual.c:14401 | { /* bot test: TT_COOP_TESTDOWN = "ms1,ms2": player 1 down ms1 after player 2 takes over, player 2 down at ms2 (both: * game over), once a level; for levels with no enemy near |
| `TT_COOP_TESTDOWN_P2ONLY` |  | twotowers_manual.c:14404 |  |
| `TT_COOP_TESTDROP` |  | twotowers_manual.c:7255, twotowers_manual.c:7255 | (bot test) player 2 put off Weathertop's summit, where one fell in a bot run |
| `TT_COOP_TESTDROPALL` |  | twotowers_manual.c:17667 | (test) every plane event dropped, player 1's too: the drop's own stack handling |
| `TT_COOP_TESTDROPOLD` |  | twotowers_manual.c:17668, twotowers_manual.c:17669 | if (getenv("TT_COOP_TESTDROPALL") && h) { /* (test) every plane event dropped, player 1's too: the drop's own stack handling |
| `TT_COOP_TESTEND` |  | twotowers_manual.c:14210 | { /* bot test: TT_COOP_TESTEND = "ms:code": EndMission(code) (0xF1230, as the game-over fallback) ms after player 2 takes * over, once a level -- for the end-of-level screens without playing the level through |
| `TT_COOP_TESTEXP` |  | twotowers_manual.c:6018, twotowers_manual.c:6018, twotowers_manual.c:6028 | bot test: start his level's running experience here, to see the gauge fill |
| `TT_COOP_TESTEXP1` |  | twotowers_manual.c:14380 | { /* bot test: TT_COOP_TESTEXP1 = experience: player 1's level running experience (his record +0x90) set 3 s after * player 2 takes over, once a level -- for his level-up on the post-level screens |
| `TT_COOP_TESTFAR` |  | twotowers_manual.c:7252, twotowers_manual.c:7252 | (bot test) player 2 put 100 units off, for the catch-up to bring back (a playtest: invisible after a long put-beside) |
| `TT_COOP_TESTHP1` |  | twotowers_manual.c:14444 | { /* bot test: TT_COOP_TESTHP1 / TT_COOP_TESTHP2 = "ms:hp": set a hero's health once, ms after player 2 takes over |
| `TT_COOP_TESTHP2` |  | twotowers_manual.c:14444 | { /* bot test: TT_COOP_TESTHP1 / TT_COOP_TESTHP2 = "ms:hp": set a hero's health once, ms after player 2 takes over |
| `TT_COOP_TESTKILLS` |  | twotowers_manual.c:14704 | (test) each 5 s an enemy's kill award as if the next player's blow did it |
| `TT_COOP_TESTMOVENAME` |  | twotowers_manual.c:14696 | (test) each 4 s a special move's name raised in the next extra player's context |
| `TT_COOP_TESTNEAR` |  | twotowers_manual.c:12710, twotowers_manual.c:14842 | bot test: 5 s after a hero goes down, the other one is put 2 units beside him, so the camera (on the one standing) shows the body |
| `TT_COOP_TESTNOTCLEARED` |  | menus.c:113 | (test: as cleared, or not) |
| `TT_COOP_TESTP1HOLD` |  | twotowers_manual.c:14418 | bot test: player 1's health kept full (player 2's tests at a boss) |
| `TT_COOP_TESTP1ZERO` |  | twotowers_manual.c:14416, twotowers_manual.c:14416 | bot test: player 1's health to 0 once |
| `TT_COOP_TESTP2LOCK` |  | twotowers_manual.c:13246, twotowers_manual.c:13247, twotowers_manual.c:13251 (+1) | bot test: player 2's lock held on the living character whose name starts so (e.g. TrollBoss) |
| `TT_COOP_TESTPAD` |  | menus.c:1923, menus.c:2269, menus.c:2279 | (the shop opened from the pause, either player's page: not a turn after a level, so every pad, as the pause; a playtest. Player 2's Start in play pauses * as player 1's: only that button, not in a cutscene, where it would skip the scene) |
| `TT_COOP_TESTPARK` |  | twotowers_manual.c:7129, twotowers_manual.c:7131 | (bot test) player 1 parked off the map 6 s, as a Weathertop cutscene did (28 units off, 32 down, no pathmap), then back |
| `TT_COOP_TESTPERF1` |  | twotowers_manual.c:7677, twotowers_manual.c:7679 | bot test: player 1's meter put past Perfect that many ms into play and every 20 s after (the game's own step starts the mode) |
| `TT_COOP_TESTPERF2` |  | twotowers_manual.c:7692, twotowers_manual.c:7694 | bot test: player 2's the same (his record's copy in the context swap) |
| `TT_COOP_TESTPERFECT` |  | twotowers_manual.c:12873, twotowers_manual.c:12874 | bot test: "ms1,ms2" = player 1's, player 2's meter set just past Perfect at those times (the game's own step then starts Perfect mode) |
| `TT_COOP_TESTPROPHIT` |  | twotowers_manual.c:14269 | (bot test) a hit of his on it, as 0x91AC0 hands it on |
| `TT_COOP_TESTPXDOWN` |  | twotowers_manual.c:20038, twotowers_manual.c:20038 | (test) players 2-4 down at once |
| `TT_COOP_TESTPXMETER` |  | twotowers_manual.c:19589, twotowers_manual.c:19589 | (test) |
| `TT_COOP_TESTSTALE` |  | twotowers_manual.c:548 |  |
| `TT_COOP_TESTUPG` |  | twotowers_manual.c:1996, twotowers_manual.c:14410 | { /* bot test: TT_COOP_TESTUPG = "hero:upgrade,...": those upgrades bought (their byte in 0x4AC5B0 + hero * 0x50), once at * the first take-over (in memory only: a run that doesn't save) |
| `TT_COOP_TESTVOID` |  | twotowers_manual.c:7257, twotowers_manual.c:7257 | (bot test) player 2 put far under the level, the catch-up held 8 s: a long fall, as after Weathertop's cutscene in a playtest |
| `TT_COOP_TESTWEAK` |  | twotowers_manual.c:7835 | (bot test: every enemy at 5 health, any blow a kill) |
| `TT_COOP_TESTXP12` |  | twotowers_manual.c:14365 | { /* bot test: TT_COOP_TESTXP12 = "p1,p2": both players' level experience set 3 s after the first take-over of the * launch only (a checkpoint reload must then keep or restore them by itself) |
| `TT_COOP_TESTXP12B` |  | twotowers_manual.c:14371 | { /* TT_COOP_TESTXP12B = "p1,p2": again 9 s after the first take-over (after a TT_COOP_TESTCKPT checkpoint) |
| `TT_COOP_TESTZEROLV` |  | menus.c:123, menus.c:123 | (test: that level nobody's yet) |
| `TT_COOP_TEXTINLINE` |  | twotowers_manual.c:13022 | static uint32_t pool, slot_el[160]; int i, n, sl; uint16_t u[128]; /* (v2: 160 slots -- with 48 the four players' results, 43 lines, and the HUD's own ran out: the last slot shared) |
| `TT_COOP_TGTLOG` |  | twotowers_manual.c:17194 |  |
| `TT_COOP_THREATHALF` |  | twotowers_manual.c:7829 |  |
| `TT_COOP_THREATHIT` |  | twotowers_manual.c:7823, twotowers_manual.c:7823 | { /* a hit draws the enemy even when it takes no health (blocked, or a phase that takes none): player 2's 129 hits on * Lurtz left him on player 1 (a playtest log). TT_COOP_THREATHIT: per hit (8) |
| `TT_COOP_TRAILLOG` |  | twotowers_manual.c:6847 |  |
| `TT_COOP_TRIGLOG` |  | twotowers_manual.c:3201 | (or a file triglog.on in the game folder: a playtest) |
| `TT_COOP_TROLLDIFF` |  | twotowers_manual.c:17151 | (research) the troll's fields a hit changes |
| `TT_COOP_TROLLLOG` |  | twotowers_manual.c:14426, twotowers_manual.c:17141 | (research) the troll (and other big ones) once a second: state, health, flags, its target |
| `TT_COOP_TURNLOG` |  | twotowers_manual.c:14573 | (research) each hero's facing, state and stick, every frame |
| `TT_COOP_TWINPTR` |  | twotowers_manual.c:6709, twotowers_manual.c:6716 |  |
| `TT_COOP_TWIN_P1` |  | twotowers_manual.c:6626 | TT_COOP_TWIN_P1 (testing): leave it, the twin becomes player 1 |
| `TT_COOP_UNIQUEHEROES` |  | menus.c:1361, menus.c:1384 | player 1's hero: "Unavailable" while player 2 chooses |
| `TT_COOP_UPEV` |  | twotowers_manual.c:8375, twotowers_manual.c:8375 | { uint32_t st = MEM32(a + 0x408); /* the downed pose (dying 44-46, held) or dead 47: INP_RESSURECT (28) gets him up (from 47: 48, then idle; found by an event scan) |
| `TT_COOP_UPSET` |  | twotowers_manual.c:8370, twotowers_manual.c:8370 | death's -- player 1 Aragorn in Fangorn Forest went 54 -&gt; down -&gt; 52 -&gt; 54 and stayed lying there after his respawn, a playtest) */ /* the full death's end (50, lying): no input takes him out (scan of 1-45, observed). The state machine (+0x3D8) ignores inputs… |
| `TT_COOP_VIEW` |  | twotowers_manual.c:17427, twotowers_manual.c:17428, twotowers_manual.c:17428 (+1) | { /* (2.1, online) this machine's hero down: the view on the other player while he stands (player 1 down: player 2's camera) |
| `TT_COOP_WATCHOFF` |  | twotowers_manual.c:15651, twotowers_manual.c:15651 | the running (in-level) experience, or TT_COOP_WATCHOFF |
| `TT_COOP_WEAPONSTATS` |  | twotowers_manual.c:17955 | (testing; gives the hero's stats: @SetWeaponID, replayed, gives the weapon's) |
| `TT_COOP_WLOG` |  | twotowers_manual.c:15762, twotowers_manual.c:18212 | (research) the bone (the handler's ebx: its second argument) and the weapon's model |
| `TT_COOP_WPNCMDLOG` |  | twotowers_manual.c:16056 | (research) the weapon commands in play |
| `TT_COOP_WPNDIST` |  | twotowers_manual.c:14736 | (research) each player's weapons: where, from him |
| `TT_COOP_WPNSCAN` |  | twotowers_manual.c:14185, twotowers_manual.c:18981 | (research) each hero's pointers to weapon objects (vtable 0x174980), every 5 s |
| `TT_COOP_WPNVIS` |  | twotowers_manual.c:14744, twotowers_manual.c:18278 | (research) each player's weapons' draw bit as it changes |
| `TT_COOP_WPNVISMASK` |  | twotowers_manual.c:14747, twotowers_manual.c:14747 |  |
| `TT_COOP_ZOOMSET` |  | options.c:149 | enum { CO_DIFF, CO_ICONS, CO_ZOOM, CO_TELE, CO_BOT, CO_PICK, CO_IMP, CO_PLAYERS, CO_REPLACE, CO_P3BOT, CO_P4BOT, CO_N }; /* (2.1: CO_PLAYERS, 2 to 4: 0 to 2) */ /* (CO_IMP: the solo game's Impossible, 1.9.7) |
| `TT_COOP_ZPROBELOG` |  | twotowers_manual.c:13327, twotowers_manual.c:13330, twotowers_manual.c:13367 | (research) both markers' state each half second, timed from player 2's take-over (to match frames) |

## Other game switches — `TT_*` (668)

| Switch | New | Where | Comment |
|---|---|---|---|
| `TT_ACHLOG` |  | achieve.c:339 |  |
| `TT_ACH_NONOTE` |  | achieve.c:222 | (1.9.9: what it was for, under its name) |
| `TT_ACH_TEST` |  | twotowers_manual.c:12411, twotowers_manual.c:12411 | (test) |
| `TT_ACTLOG` |  | twotowers_manual.c:801 | { /* testing: TT_ACTLOG=n -- every n ms of game time, each actor (vtable 0x001741C0, in the * contiguous window) whose height moved by over 0.5 since the last look ([ACT] t addr x y z) |
| `TT_ADDANIM` |  | heroes.c:5804 |  |
| `TT_ADTLOG` |  | twotowers_manual.c:2710 |  |
| `TT_ALLSPECIAL` |  | heroes.c:1773 | (1.7.3: only the long scene moves, 39 and 136 -- 37 and 38 play * as a fight starts, and the short ones are fight moves: their * own there, as in 1.6) |
| `TT_ALLSTANCE` |  | heroes.c:1084, heroes.c:1980 | (TT_ALLSTANCE: testing, every slot of a level's set) |
| `TT_ANDROID_DIR` |  | win32_compat_host.c:300 | { /* (Android) the process is the system's app_process: the game's folder (the app's files folder), set by android_main.c |
| `TT_ANIMCYCLE` |  | heroes.c:1069, heroes.c:2464, heroes.c:7676 | { const char *r7 = getenv("TT_VS_REC7"); if (r7 && atoi(r7) == 1) h = h * 31u + 0x7E57u; } /* (REC7) a swapped pool, not the cached set |
| `TT_ANIMPROBE` |  | heroes.c:8445 |  |
| `TT_ANIMWATCH` |  | heroes.c:7676, heroes.c:7759, heroes.c:7759 (+1) | (1: the set composed this run) |
| `TT_APPIMAGE_HOME` |  | main.c:205, main.c:260 |  |
| `TT_ARROWSWORD` |  | heroes.c:305, heroes.c:305 | Aragorn's arrow (4586A62C): his draw hand holds it as he shoots, while his * sword stands in the ground (13F82514, another record). It stays an arrow -- * as his sword it hung in the guest's raised draw hand -- but for a guest * who shoots from his own weapon… |
| `TT_ASPECT` |  | twotowers_host.h:303, twotowers_host.h:303 |  |
| `TT_ATHELAS` | new | heroes.c:409 |  |
| `TT_ATTACHNOCHECK` |  | twotowers_manual.c:18386, twotowers_manual.c:18390 | esp += 8; /* (thiscall, one argument: ret 4) |
| `TT_AWRESCAN` |  | heroes.c:7766 | testing: holders made later (the pause screen's figure) |
| `TT_BEAMARROW` |  | heroes.c:9369 |  |
| `TT_BEAMFLY` |  | heroes.c:9377 | ... and it is at the end of its flight at once: its last place * the start (+0x3E8), its place a step short of where it is aimed * (+0x3F8), so its first move sweeps the beam's whole length and * strikes what the beam touches -- the bolt the game draws (the *… |
| `TT_BEAMNOPART` |  | heroes.c:9439 | (TT_BEAMNOPART testing: the bolt alone) |
| `TT_BEAMPART` |  | heroes.c:9397, heroes.c:9397 |  |
| `TT_BEAMSTEP` |  | heroes.c:9398, heroes.c:9398 |  |
| `TT_BINKDUMP` |  | menus.c:1068 |  |
| `TT_BOLTRGB` |  | heroes.c:8306, heroes.c:8306 | a = o &gt;&gt; 24; b = (o &gt;&gt; 16) & 255; g = (o &gt;&gt; 8) & 255; r = o & 255; /* (ABGR: measured) |
| `TT_BONEKEEP` |  | heroes.c:734, heroes.c:736 | testing: hero bones not listed become the pelvis (2) |
| `TT_BONEX` |  | heroes.c:738, heroes.c:739 | testing: TT_BONEX=from,to |
| `TT_BOW` |  | heroes.c:291 | if ((slot == 0 \|\| slot == 1) && !strcmp(s_skins[sk].name, "ent") && !getenv("TT_ENTCLUB")) { *src = s_skins[sk].wsrc; *mesh = EMPTY_PROP_KEY; *tex = s_skins[sk].wtex; return 1; } /* (1.9.9) bare-handed |
| `TT_CALLTRACE` |  | heroes.c:7727 |  |
| `TT_CAMLOG` |  | twotowers_manual.c:340 |  |
| `TT_CAMZLOG` |  | twotowers_manual.c:17390, twotowers_manual.c:17456 |  |
| `TT_CBRARE` |  | heroes.c:8077 |  |
| `TT_CHEATLOG` |  | twotowers_manual.c:21755 |  |
| `TT_CHEAT_NOSTICK` |  | menus.c:2046 |  |
| `TT_CINETLOG` |  | twotowers_manual.c:1535 |  |
| `TT_COLLDUMP` |  | twotowers_manual.c:12349 | (research) the level's collision tree (world +0x44) |
| `TT_COVER_INPUT` |  | menus.c:2032 | (1.9.8) under the black cover (the Co-op menu's New / Load, |
| `TT_CPUSTAT` |  | kernel_thread.c:409, nv2a_pb_scan.c:593 |  |
| `TT_CQGNDUP` | new | versus_cq2.inc:80, versus_cq2.inc:80 |  |
| `TT_CQXDUMP` |  | twotowers_manual.c:6308 |  |
| `TT_CQXDUMP2` |  | versus_conquest.inc:7959 | (CQXDUMP2) actor and brain words: 3 walking soldiers, 3 stuck 6 orders running |
| `TT_CQXRESET` |  | versus_conquest.inc:7931, versus_conquest.inc:7932 | (test) a stuck soldier's combat leftovers reset, by bits |
| `TT_CQXW10N` |  | versus_conquest.inc:7951, versus_conquest.inc:7951 | (CQXW10) |
| `TT_CQXWAKE` |  | versus_conquest.inc:7941, versus_conquest.inc:7942, versus_conquest.inc:7942 | (CQXW) after a fight the brain idles (0/1/2) and input 21 keeps it there; it ignored the march. Clear 21, then 22 (0-&gt;1) and 6 (1/2-&gt;hub 8) |
| `TT_CQXWAKE10` |  | versus_conquest.inc:7954, versus_conquest.inc:7954 | && coop_va_ok(MEM32(c + 0x50u), 0x180u) && MEM32(MEM32(c + 0x50u) + 0x170u) == (getenv("TT_CQXW10N") ? (uint32_t)atoi(getenv("TT_CQXW10N")) : 28u)) { /* (CQXW10) * the Uruk graph (28 states): its hub 8 drops to 10 (t45) whenever input 6 is not held, and 10 ha… |
| `TT_CQXWAKEF` |  | versus_conquest.inc:7942, versus_conquest.inc:7942 | if ((getenv("TT_CQXWAKE") \|\| !getenv("TT_VS_OLDCQXW")) && st[k].n &gt;= (getenv("TT_CQXWAKEN") ? atoi(getenv("TT_CQXWAKEN")) : 0) && MEM32(c + 0x58u) &lt;= 2u) { /* (CQXW) after a fight the brain idles (0/1/2) and input 21 keeps it there; it ignored the march. Clea… |
| `TT_CQXWAKEN` |  | versus_conquest.inc:7941, versus_conquest.inc:7941 | (CQXW) after a fight the brain idles (0/1/2) and input 21 keeps it there; it ignored the march. Clear 21, then 22 (0-&gt;1) and 6 (1/2-&gt;hub 8) |
| `TT_CQXZS` |  | versus_conquest.inc:7848, versus_conquest.inc:7848, versus_conquest.inc:7918 (+1) |  |
| `TT_CRASH_KEEP` |  | main.c:1053 | (2.1) a crash ends the game at once: left to Windows' error |
| `TT_CREDITS2` |  | credits_music.c:129 |  |
| `TT_CREDITS2_AFTER` |  | credits_music.c:237, credits_music.c:237 | (testing: ours that long after the credits open) |
| `TT_CREDITS2_COARSE` |  | credits_music.c:151 |  |
| `TT_CREDITS2_LOG` |  | credits_music.c:52 |  |
| `TT_CREDITS3` |  | credits_music.c:129 |  |
| `TT_CREDITS_PERFRAME` |  | twotowers_manual.c:18315 | if (MEM32(esp) == 0x000710E1u && sc &gt;= 0x10000u) { extern void tt_credits_music_tick(void); tt_credits_music_tick(); } /* (1.9.9: the credits' second song) |
| `TT_CURSOR_SIZE` |  | twotowers_host.h:329, gfx_menu.c:333 |  |
| `TT_CYCMS` |  | heroes.c:7813, heroes.c:7813 |  |
| `TT_CYCSLOTS` |  | heroes.c:1069, heroes.c:2479, heroes.c:2480 (+1) | { const char *r7 = getenv("TT_VS_REC7"); if (r7 && atoi(r7) == 1) h = h * 31u + 0x7E57u; } /* (REC7) a swapped pool, not the cached set |
| `TT_D3D_DUMP` |  | d3d_native.inc:152 |  |
| `TT_D3D_NATIVE` |  | d3d_native.inc:44 |  |
| `TT_DEBUG` |  | main.c:551 | #endif /* _WIN32 profiler |
| `TT_DEBUG_GOTO` |  | twotowers_manual.c:393 |  |
| `TT_DLSS5` | new | dlss5.inc:71 |  |
| `TT_DRAWLOG` |  | twotowers_manual.c:18367 |  |
| `TT_DRAWTREE` |  | twotowers_manual.c:18354, twotowers_manual.c:18359 |  |
| `TT_DRAWTREE2` |  | twotowers_manual.c:18351 |  |
| `TT_DTSCAN` |  | twotowers_manual.c:1233 |  |
| `TT_DUMP_DIR` |  | twotowers_manual.c:841, twotowers_manual.c:19189, twotowers_manual.c:19189 (+2) | if (bylvl) { static uint32_t mx; if (lb == 0 && mx &gt; 30000u && every &gt; 0) every = 0; if (tt_lvl_ms &gt; mx) mx = tt_lvl_ms; before = lb; } /* (until the level clock restarts after 30 s) |
| `TT_DUMP_GAME_MS` |  | twotowers_manual.c:841 | if (bylvl) { static uint32_t mx; if (lb == 0 && mx &gt; 30000u && every &gt; 0) every = 0; if (tt_lvl_ms &gt; mx) mx = tt_lvl_ms; before = lb; } /* (until the level clock restarts after 30 s) |
| `TT_DUMP_LVL` |  | twotowers_manual.c:839 | testing: pictures by the time since the level's load ended |
| `TT_E3HUD` |  | twotowers_host.h:323, gfx_menu.c:331 |  |
| `TT_E3HUD_ELDUMP` |  | e3hud.c:334, e3hud.c:502 | testing: the gauge elements as the game has them |
| `TT_E3HUD_LISTDUMP` |  | e3hud.c:349, e3hud.c:356 | testing: every element of the lists that are on |
| `TT_E3HUD_LISTMS` |  | e3hud.c:351, e3hud.c:351 | if (getenv("TT_E3HUD_LISTDUMP")) { /* testing: every element of the lists that are on |
| `TT_E3HUD_LISTON` |  | e3hud.c:366, e3hud.c:366 | testing: show a list |
| `TT_E3HUD_RATETEST` |  | e3hud.c:374 | testing: show the rating element |
| `TT_E3HUD_TEST` |  | e3hud.c:134, e3hud.c:486 | testing: a fixed orb |
| `TT_E3HUD_VRTEST` |  | e3hud.c:425 | testing: "n" villager pairs left |
| `TT_E3PICKUPS` |  | twotowers_host.h:324, gfx_menu.c:331 |  |
| `TT_E3PICKUP_TEX` |  | e3hud_tex.inc:173, twotowers_host.h:324 | the health vial's texture (64x64: green glass panes in a metal frame) |
| `TT_ELDUMP` |  | menus.c:277, menus.c:277 |  |
| `TT_ENDMISSION_AT` |  | twotowers_manual.c:20437 | { /* (test) TT_ENDMISSION_AT=frame,code: EndMission(code) at that frame of play |
| `TT_ENEMYDMGLOG` |  | twotowers_manual.c:19767 |  |
| `TT_ENEMYHP1` |  | twotowers_manual.c:20920 | (testing) |
| `TT_ENEMYKILL` |  | twotowers_manual.c:20920, twotowers_manual.c:20920 | (testing) |
| `TT_ENG_NOLIMIT` |  | twotowers_manual.c:17306, twotowers_manual.c:17324 |  |
| `TT_ENTCLUB` |  | heroes.c:290 | (1.9.9) bare-handed |
| `TT_ENTSHOWCLUB` |  | twotowers_manual.c:11711 |  |
| `TT_ENV_OLDC3A` |  | main.c:285 | (C3a) as before: 1024 slots, 64 probes |
| `TT_ENV_OLDC3C` |  | main.c:315 | (C3c) options.c, versus.c |
| `TT_ENV_OLDC5H` |  | main.c:287 | (C5h) a hit by the address alone, as before |
| `TT_EXIT_CLEANUP` |  | main.c:1425 | (2.1) gone at once: the cleanup, and the |
| `TT_F5TEST` |  | menus.c:659 | (test: F5 after 4 s on the main menu) |
| `TT_F79LOG` |  | twotowers_manual.c:18331 |  |
| `TT_FAKE_FRAME_MS` |  | twotowers_manual.c:873, versus_tas.inc:267 | { /* testing: TT_FAKE_FRAME_MS=x -- every frame's time is x ms, as at 1000/x fps |
| `TT_FALLLOG` |  | twotowers_manual.c:2822 |  |
| `TT_FANG_SCENETWICE` |  | twotowers_manual.c:1536 |  |
| `TT_FANG_TESTSKIP` |  | twotowers_manual.c:1548, twotowers_manual.c:1548 | (testing: as if every one had played; 2: all but the first) |
| `TT_FASTCORES` |  | twotowers_host.h:350, twotowers_host.h:350, win32_compat.c:2637 (+1) | (Android) fast cores only: on unless turned off |
| `TT_FELOG` |  | heroes.c:7581, heroes.c:7596, heroes.c:7598 (+2) | testing |
| `TT_FEWLOG` |  | heroes.c:7241, heroes.c:8058 |  |
| `TT_FE_ARASWORD` |  | heroes.c:7301 | (testing: else Aragorn's sword) |
| `TT_FE_CAP` |  | twotowers_manual.c:1358 | (off by default: Start at the main menu was not this, a playtest) |
| `TT_FE_GUEST` |  | heroes.c:7315, heroes.c:7315 | testing: the select as after playing him |
| `TT_FE_H4EARLY` |  | heroes.c:7328, heroes.c:7481 | testing: the old way |
| `TT_FE_LATE` |  | heroes.c:9681 | testing: as if not loaded yet |
| `TT_FE_OLDLEGOLAS` |  | heroes.c:7571 | Legolas (2.0.4): his idle stopped after its first run and he stood still once he had been shown (a playtest, his * place hovered). His idle as the game first plays it (0x22 until it is known), started again looping when nothing * plays, when a move of the sel… |
| `TT_FE_OWNANIM` |  | heroes.c:7247 |  |
| `TT_FE_RING` |  | heroes.c:7533, heroes.c:7533 | (testing) |
| `TT_FE_ROOM8` |  | heroes.c:7338 |  |
| `TT_FE_SPIN` |  | heroes.c:9725, heroes.c:9725 | testing: step right every N frames |
| `TT_FE_SPINTO` |  | heroes.c:9727, heroes.c:9727 | if (!spin_ok) { spin_ok = 1; spin = getenv("TT_FE_SPIN") ? atoi(getenv("TT_FE_SPIN")) : 0; } /* testing: step right every N frames |
| `TT_FE_STAB` |  | heroes.c:9741 | testing: the confirm move |
| `TT_FIGDUMP` |  | heroes.c:7679 | testing: the upgrade figures as heroes/fig_&lt;name&gt;.ppm |
| `TT_FIGMOVES` |  | heroes.c:1980 | (TT_ALLSTANCE: testing, every slot of a level's set) |
| `TT_FIGREMAP` |  | heroes.c:4630 | (1.7.2: Lurtz too, on his own skeleton: re-rigged onto Isildur's his legs ran into one) |
| `TT_FIGSCAN` |  | heroes.c:7689, heroes.c:7691 | testing: each guest's figure in each of these slots, heroes/figscan_&lt;name&gt;_&lt;slot&gt;.ppm |
| `TT_FIGSLOT` |  | heroes.c:4193, heroes.c:4202, heroes.c:4202 (+3) | (1.7.2) the bind pose with the arms lowered, for all: each one's * first moment of a motion of his own stood him mid-stride or * twisted (Lurtz's walk: his legs run into one). TT_FIGSTANCE: his * stance as before, TT_FIGSLOT a slot (testing) |
| `TT_FIGSTANCE` |  | heroes.c:4193 | (1.7.2) the bind pose with the arms lowered, for all: each one's * first moment of a motion of his own stood him mid-stride or * twisted (Lurtz's walk: his legs run into one). TT_FIGSTANCE: his * stance as before, TT_FIGSLOT a slot (testing) |
| `TT_FIGT` |  | heroes.c:4205, heroes.c:4205 |  |
| `TT_FIGWRAW` |  | heroes.c:4269 | the weapon hung from the hand: a blade's tip |
| `TT_FILMCLICK` |  | menus.c:2682, menus.c:2684 | { /* a left click on a film before the title has shown: skipped |
| `TT_FIREAREAS` |  | twotowers_manual.c:14741 | (research) the damage areas' list |
| `TT_FIRELOG` |  | twotowers_manual.c:18749 |  |
| `TT_FIREROCK` |  | heroes.c:9227, heroes.c:9227 |  |
| `TT_FIRE_PERFRAME` |  | twotowers_manual.c:18735 |  |
| `TT_FIRSTRUN_PROLOGUE` |  | twotowers_manual.c:2115 | a launch with no save goes to the main menu, not straight into the prologue: at the end of its start-up * screen, if this object's +0x3F8 is 0 and 0xE8300 says first run (no save), the game sets level 0, starts a new * game (0xD1C10) and plays (screen 6); oth… |
| `TT_FOEDEATHLOG` |  | twotowers_manual.c:8507, twotowers_manual.c:14769 | (research) the fallen enemies' states |
| `TT_FOEREVIVE` |  | twotowers_manual.c:14766 | (test) a fallen enemy revived 6 s after it fell |
| `TT_FOEUPEV` |  | twotowers_manual.c:8506, twotowers_manual.c:8506 |  |
| `TT_FOEUPSTATE` |  | twotowers_manual.c:8501, twotowers_manual.c:8501 |  |
| `TT_FORCE_PICKUPS` |  | twotowers_manual.c:236 |  |
| `TT_FPS` |  | net.c:411, net.c:953, net.c:959 (+4) | if (delay &lt; 1) { /* (2.1) the delay in steps from a time, about 90 ms, at this machine's frame rate: 3 steps were 100 ms at 30 fps but * 18 ms at 165 -- under a round trip, so each step waited on the network and the game held near 30 fps online. The host's *… |
| `TT_FPS_CAP` |  | twotowers_manual.c:1349 |  |
| `TT_FRODOAXE` |  | heroes.c:9175 | (1.9.1: the bow's arrows too, the variant he plays now) |
| `TT_FXDBG` |  | twotowers_manual.c:2421 | if ((int32_t)c &gt;= 63 && (int32_t)MEM32(0x43AD2Cu) &gt; 0) { d = c - 63; MEM32(0x43AD1Cu) = 63; } /* (one free: the game takes it) |
| `TT_FXTEST` |  | heroes.c:8664, heroes.c:8668 | testing: many effects at once round the player |
| `TT_FXWATCH` | new | twotowers_manual.c:2403 |  |
| `TT_G8C_ALLPICKERS` | new | versus_g8.inc:148 | (test) the G8C way: every picker gated (crashes) |
| `TT_G8C_FORCE` | new | versus_g8.inc:156 | (test) every picker answer fixed |
| `TT_G8C_START` | new | versus_g8.inc:123 | (test) start with more |
| `TT_GAMELOG` |  | heroes.c:59, twotowers_manual.c:1895, twotowers_manual.c:2364 (+1) | { /* (testing log: the most playing at once, by 32) |
| `TT_GAME_EXE` |  | linux_setup.cpp:342, linux_setup.cpp:342, main.c:254 (+1) | (2.0.1) the game that opened the launcher |
| `TT_GANDALF_SHOTSND` |  | heroes.c:1703 | (1.8: his is the bow's again, as asked) |
| `TT_GATELOG` |  | twotowers_manual.c:18552, twotowers_manual.c:18762 |  |
| `TT_GLDEBUG` |  | nv2a_gl.inc:1763 | on by default (the driver's errors cost nothing when there are none); TT_GLDEBUG=0: off, =2: synchronous |
| `TT_GLOWPROBE` |  | twotowers_manual.c:12877 |  |
| `TT_GL_THREADED` |  | main.c:1504, main.c:1504 | (2.0.1) NVIDIA's threaded driver: its own work for each draw on a thread of its own -- the thread sending the draws was * what held the frame rate (a playtest's log). TT_GL_THREADED=0: off |
| `TT_GOD` |  | twotowers_manual.c:832 | { /* testing: TT_GOD -- player 1's health kept full (a level left to run by itself) |
| `TT_GOLOG` |  | menus.c:246 |  |
| `TT_GSLOG` |  | twotowers_manual.c:2788 |  |
| `TT_GTEX` |  | heroes.c:7708 |  |
| `TT_GUEST` |  | heroes.c:7677, heroes.c:7677, net.c:939 (+1) | testing: hero 4 is this one |
| `TT_H3OLD` |  | heroes.c:9772 | (2.0.6) and for Isildur himself, place 3: he was neither shown nor to be chosen; shown as a shadow in the ring from the other places too |
| `TT_HEADLOG` |  | heroes.c:8848, heroes.c:8862 |  |
| `TT_HEADZ` |  | heroes.c:8884 | { /* the blade's tip (4 along its Y) from the owner |
| `TT_HEROES` |  | heroes.c:390, net.c:952, net.c:959 (+1) | (2.1) online: the Extra heroes mod on and unlocked for testing, on every machine -- any hero for either player |
| `TT_HEROES_NOPLAYERSET` |  | heroes.c:3345 | (1.9.8) Gimli's set (0xAAE0DF66) is only in his own variants of a level (.bfg); Legolas' (0xEE4A9EBA) in his * (.bfl): with player 1 Legolas in the Westfold player 2 Sauron could not be built -- unseen, and leaving the level * froze on the loading screen (a p… |
| `TT_HEROES_UNLOCK` |  | heroes.c:395 | 2: unlocked for testing (only in memory; the save is not changed) |
| `TT_HEROLOG` |  | heroes.c:9091 | testing: who asks for the hero, and what he is told |
| `TT_HEROSTAB` |  | heroes.c:1788 | (131) 't' en rtcls: la estocada del heroe para ese invitado. * Lurtz es espadachin como Isildur: su remate R2 eran tajos de * pie y la hoja nunca bajaba al enemigo caido. |
| `TT_HIRES_TEXT` |  | twotowers_host.h:332, gfx_menu.c:334 |  |
| `TT_HITBONE` |  | heroes.c:1111, heroes.c:1111, heroes.c:2269 (+1) | if (getenv("TT_OLDFIN11T")) h += 0x11F7u; /* (FIN11T) the old 0 ms attacks: their own cache |
| `TT_HITLOG` |  | heroes.c:2277, heroes.c:2421 | testing: each strike's bone, the hero's and his, where they sit in the bind pose |
| `TT_HITMSG` |  | heroes.c:9891, heroes.c:9912 |  |
| `TT_HITSTACK` |  | twotowers_manual.c:3319 | (research) who hurts a player |
| `TT_HPFIND` |  | heroes.c:7676, heroes.c:8001, heroes.c:8018 |  |
| `TT_HPFREEZE` |  | heroes.c:7676, heroes.c:8019, heroes.c:8019 |  |
| `TT_HPPCT` |  | twotowers_manual.c:8453, twotowers_manual.c:8453 | (1.9.9) the heroes' full health, % (tt_hero_hp_tick) |
| `TT_HPSOLO` |  | twotowers_manual.c:19213 | (co-op only: the single-player campaign as the game has it, every difficulty -- a playtest) |
| `TT_HUDCOUNT` |  | twotowers_manual.c:1374 | testing: is the HUD drawn (play) or not (a scene)? |
| `TT_HUDFITLOG` |  | twotowers_manual.c:13039 | { /* (REV4M, testing) TT_HUDFITLOG=1: a text that runs past its box, once |
| `TT_IDLEFILL` |  | heroes.c:2335, heroes.c:2335 |  |
| `TT_IDMAP` |  | heroes.c:3416 | testing: the remap's other steps alone |
| `TT_IMP2HITS` |  | twotowers_manual.c:18458, twotowers_manual.c:18506 | (2.0.4: the last tier, a third, falls; imp_rule) |
| `TT_IMPBANNER` |  | menus.c:1822 | if (imp && G32(MM_OBJ + 0x18) != 2) { tt_coop_setting_set(6, 0); imp = 0; } /* (another chosen, by the mouse) |
| `TT_IMPOSSIBLE` |  | options.c:149 | enum { CO_DIFF, CO_ICONS, CO_ZOOM, CO_TELE, CO_BOT, CO_PICK, CO_IMP, CO_PLAYERS, CO_REPLACE, CO_P3BOT, CO_P4BOT, CO_N }; /* (2.1: CO_PLAYERS, 2 to 4: 0 to 2) */ /* (CO_IMP: the solo game's Impossible, 1.9.7) |
| `TT_IMPOSSIBLE_FORCE` |  | twotowers_manual.c:18407 |  |
| `TT_INPALL` |  | heroes.c:9080 |  |
| `TT_INPLOG` |  | heroes.c:9077 | testing: actors' inputs (this, input id), the player's marked |
| `TT_INPLOG2` |  | twotowers_manual.c:8282 | (research) every input to the player, from where |
| `TT_KBPIC_DUMP` |  | prompts_kb.inc:397 | testing: what was recognised |
| `TT_KB_NOTEXT` |  | prompts_kb.inc:606 | int i, ok = 0, extra = tt_lang_on() ? 47 : 0; /* (a language's tables have room after each string: lang.c) |
| `TT_KEEPPROJ` |  | heroes.c:9158 |  |
| `TT_KEEPSHINE` |  | heroes.c:702 | { /* Frodo's model (Balin's Tomb's, made for the cutscenes' close-ups) * has its shine on, white and strong (header +0x14 on, +0x18..0x20 * its colour, +0x24 its strength 6 -- Aragorn's 1.2): played, he * looked wet or metallic on the select and in play. Made… |
| `TT_KEYSWAP` |  | heroes.c:7164 |  |
| `TT_KICKTURN` |  | heroes.c:1303 |  |
| `TT_KICKYAW` |  | heroes.c:1087, heroes.c:1087, heroes.c:1298 (+1) | testing: the kick's |
| `TT_LABLOG` |  | heroes.c:7418 |  |
| `TT_LADDIFF` |  | heroes.c:8758 |  |
| `TT_LADDUMP` |  | heroes.c:8781 |  |
| `TT_LADFIND` |  | heroes.c:8748, heroes.c:8768 | their blocks' changes (around the name's pointer), twice a second |
| `TT_LADMAT` |  | heroes.c:8730 | testing: each ladder's matrix (its name's pointer +72), when it changes |
| `TT_LANG` |  | lang.c:396 |  |
| `TT_LANGMISS` |  | lang.c:608 |  |
| `TT_LANG_AREAINPOOL` |  | twotowers_manual.c:2602 | (1.9.8) the larger area outside the game's 32 MB pool, in the contiguous window: made in the pool, a language with * many letters (Hindi, Japanese, Chinese, Korean: 5.7 MB in place of 0.85) left a level too little -- Elrond's * Plains of Rohan in co-op ran th… |
| `TT_LANG_NOFONTS` |  | lang.c:1104 |  |
| `TT_LANG_NOTEXT` |  | lang.c:1101 |  |
| `TT_LANG_NOULTRA` |  | lang.c:292 |  |
| `TT_LANG_ROOM` |  | lang.c:788, lang.c:788 | { /* (testing: TT_LANG_ROOM units of room) |
| `TT_LAUNCHED` |  | main.c:259, main.c:1275, main.c:1276 (+3) | (2.0.5) macOS: TwoTowers.command (through /bin/sh: readable is enough) -- the game started straight from Finder or a * terminal asks for the disc image as the .command does |
| `TT_LAUNCHER_KEEPENV` |  | main.c:182 |  |
| `TT_LEGACYMACE` |  | heroes.c:8940, heroes.c:8984 |  |
| `TT_LEGACY_GROUND` |  | heroes.c:1751 |  |
| `TT_LEVELNAMES` |  | menus.c:3319 | (research) the level table 0x17B7A4 (8 bytes per level: name pointer, ?) and the current level [0x1BB2A4] |
| `TT_LIGHTING` | new | dlss5.inc:71 |  |
| `TT_LJLOG` |  | xbox_memory_layout.c:1359 | (research) each guest longjmp: the value and the code addresses on the guest stack |
| `TT_LKLOG` |  | heroes.c:9558 | testing: every resource lookup |
| `TT_LOADLKLOG` |  | twotowers_manual.c:15715 | (research) every lookup before play: the command's return address, the object |
| `TT_LOCKALPHA` |  | heroes.c:7349, heroes.c:7349 |  |
| `TT_LOCKSTEP` |  | twotowers_manual.c:3478 | (2.1; TAS) online play: every machine the same game |
| `TT_LOG_ONLY` |  | twotowers_host.h:533 | also on the terminal when started from one |
| `TT_LURTZOWN21` |  | heroes.c:2011 | (1.9.9) his 21 is a stagger 3.8 units back and a unit up: hit, he left the ground (a playtest) -- his short flinch for both |
| `TT_LVLLOG` |  | twotowers_manual.c:784 | { extern void tt_simhash_frame(void); tt_simhash_frame(); } /* (2.1, online play: TT_SIMHASH, once a step) |
| `TT_LVL_DONE` |  | heroes.c:8675, heroes.c:8676 | testing: the first N levels finished by every hero, in memory |
| `TT_MAP_SMALLEST` |  | menus.c:1165, menus.c:3051 | (2.0.3) a click where |
| `TT_MEMDUMP` |  | twotowers_manual.c:423 |  |
| `TT_MEMDUMP_ALL` |  | twotowers_manual.c:440 | all of RAM from 0x10000, then the contiguous window |
| `TT_MEMDUMP_AT` |  | twotowers_manual.c:751 |  |
| `TT_MEMDUMP_EVERY` |  | twotowers_manual.c:424, twotowers_manual.c:424 |  |
| `TT_MEMDUMP_GAME` |  | twotowers_manual.c:752 |  |
| `TT_MEMLOG` |  | twotowers_manual.c:845 | { /* testing: TT_MEMLOG=addr[,addr...] (hex) -- with each picture, those words and, when one points into memory, * the object's +0x2FC / +0x300 ([MEMLOG]) |
| `TT_MEMSNAP` |  | menus.c:1734 | (research) the game's data area beside the frame, for a diff between steps |
| `TT_MEMSNAPMS` |  | twotowers_manual.c:19186, twotowers_manual.c:19187 | (research) TT_MEMSNAPMS=ms,ms,...: the game's data area (0x400000-0x4D0000) at those game times, to diff |
| `TT_MENUALL` |  | heroes.c:1970 | the select plays only these: with seven guests the menu file grew too big to load |
| `TT_MENULOG` |  | menus.c:342 |  |
| `TT_MENULOG_B8` |  | menus.c:354 |  |
| `TT_MENUWMASK` |  | heroes.c:5710, heroes.c:5710, heroes.c:5719 (+2) | testing |
| `TT_MENU_MOUSE` |  | twotowers_host.h:328, gfx_menu.c:333 |  |
| `TT_MENU_PLAIN` |  | heroes.c:5706, heroes.c:5719 | { /* named by this rebuild's version (the guests' models and moves in it) |
| `TT_MERGE2` |  | heroes.c:754 | a model of several parts keeps its palette as it is: the * later parts' strips use the first part's slots as they * stand (Gandalf's hat tip) |
| `TT_MFLAG` |  | heroes.c:695, heroes.c:695 | testing |
| `TT_MMLOG` |  | menus.c:468, menus.c:665, menus.c:677 (+1) |  |
| `TT_MMSEL` |  | menus.c:2652, menus.c:3303 | (research) the menus' chosen item as it changes, with the screen object's words |
| `TT_MM_GUARDLOG` |  | menus.c:545, menus.c:556 |  |
| `TT_MM_NOFADEGO` |  | menus.c:3376, menus.c:3384 |  |
| `TT_MM_NONEXTFIX` |  | menus.c:557 | (its idle time not out: out, the title comes back, 0x0007A12E) |
| `TT_MM_WIDEHIT` |  | menus.c:806 | (2.1) the main menu's items: their words only (the middle, 95 either side), |
| `TT_MOUSELOG` |  | menus.c:1677, options.c:2460, options.c:2690 | testing |
| `TT_MOUSE_AIM` |  | twotowers_host.h:329, gfx_menu.c:334 |  |
| `TT_MOUSE_INVERT` |  | twotowers_host.h:330, gfx_menu.c:334 |  |
| `TT_MOUSE_PLAY` |  | menus.c:2512, menus.c:2512 | (or that front-end screen) |
| `TT_MOUSE_SCRIPT` |  | menus.c:2500, menus.c:2537 |  |
| `TT_MOUSE_SENS` |  | twotowers_host.h:328, gfx_menu.c:333 |  |
| `TT_MOUSE_STEER` |  | twotowers_host.h:330, gfx_menu.c:334 |  |
| `TT_MOUSE_STEPS` |  | menus.c:909, menus.c:926, menus.c:3014 (+1) |  |
| `TT_MSCALE` |  | heroes.c:689, heroes.c:690 | testing: scale part 1's positions |
| `TT_MSGBOX` |  | main.c:1522, main.c:1523 | (1.9.9) TwoTowers.sh's message in a window, when the system has no zenity (an AppImage on a bare desktop) |
| `TT_MSGQLOG` |  | twotowers_manual.c:15138 |  |
| `TT_MSGQSTAT` |  | twotowers_manual.c:14732 | (research) the queue's lists once a second |
| `TT_MSGQ_NOEXTRA` |  | twotowers_manual.c:15141, twotowers_manual.c:15159 | (2.0.1) no slot for it (the queue full): not linked -- a "0" in a type's list lost every earlier message of it |
| `TT_MSG_NOCHECK` |  | twotowers_manual.c:15118 |  |
| `TT_NAMELOG` |  | heroes.c:6488 |  |
| `TT_NAMEONCE` |  | heroes.c:6497 | { /* (2.0.1) looked for again now and then: the menus make copies of the names' tables as they load (one made while the * Berserker's name was set kept it on the wheel for every hero, a playtest) |
| `TT_NAMESHORT` |  | heroes.c:6437 |  |
| `TT_NAMESTRICT` |  | heroes.c:5939, heroes.c:6445 |  |
| `TT_NET` |  | menus.c:580, net.c:392, net.c:926 (+1) | (2.0.1) online play held back for 2.0.2: no Online on the main menu unless TT_ONLINE (or an online game's own restart) |
| `TT_NETDIFF` |  | twotowers_manual.c:20337 |  |
| `TT_NET_4P` |  | net.c:728, net.c:729, net.c:810 | (2.1: online is 2 players -- Co-op, and Versus' Deathmatch or Troll Battle) |
| `TT_NET_CHARDUMP` |  | twotowers_manual.c:20408, twotowers_manual.c:20408 |  |
| `TT_NET_CHATTEST` |  | net.c:474 | { /* (test) TT_NET_CHATTEST=text: said once, 100 steps into play |
| `TT_NET_CLKLOG` |  | twotowers_manual.c:20404 |  |
| `TT_NET_DELAY` |  | net.c:407, net.c:407 |  |
| `TT_NET_DMGE` |  | net.c:951, net.c:959, twotowers_manual.c:18561 (+1) | net_setenv(tt_coop_setting_env(3), "0"); /* (no teleport: each his own camera) |
| `TT_NET_DMGT` |  | net.c:951, net.c:959, twotowers_manual.c:18561 (+1) | net_setenv(tt_coop_setting_env(3), "0"); /* (no teleport: each his own camera) |
| `TT_NET_DROP` |  | net.c:331, net.c:331 | { /* (test) TT_NET_DROP=percent: packets lost on the way, as on a busy network |
| `TT_NET_HERO` |  | net.c:399, net.c:399, net.c:921 |  |
| `TT_NET_LOBBY` |  | menus.c:580, menus.c:2056, net.c:401 (+5) | (2.0.1) online play held back for 2.0.2: no Online on the main menu unless TT_ONLINE (or an online game's own restart) |
| `TT_NET_ME` |  | net.c:398, net.c:398, net.c:918 |  |
| `TT_NET_NEXTSCRIPT` |  | net.c:924, net.c:925 | (tests: the next start's own presses) |
| `TT_NET_NEXTSCRIPT2` |  | net.c:925 | net_setenv("RECOMP_PAD_SCRIPT", getenv("TT_NET_NEXTSCRIPT")); /* (tests: the next start's own presses) |
| `TT_NET_NOHEROESRESTART` |  | net.c:1001 |  |
| `TT_NET_NOP1PAUSE` |  | net.c:555 | { /* (2.1) player 1's Start pauses the game, as off line (it goes to the game, the pause the same on every machine); the online menu * is his from the pause, Y (menus.c says so there). The others' Start opens it for them (a playtest) |
| `TT_NET_NOTE` |  | net.c:403, net.c:403, net.c:403 (+4) | if (getenv("TT_NET_POSTWAIT")) s_post_wait = 1; /* (2.1) player 2 back from his upgrades: waiting for the host |
| `TT_NET_PKTLOG` |  | net.c:333 |  |
| `TT_NET_PLAYERS` |  | net.c:406, net.c:406, net.c:919 |  |
| `TT_NET_PORT` |  | net.c:405, net.c:405 |  |
| `TT_NET_POSTWAIT` |  | net.c:402, net.c:759, net.c:931 (+1) | (2.1) player 2 back from his upgrades: waiting for the host |
| `TT_NET_SAVE` |  | net.c:404, net.c:404, net.c:941 (+1) | if (getenv("TT_NET_POSTWAIT")) s_post_wait = 1; /* (2.1) player 2 back from his upgrades: waiting for the host |
| `TT_NET_SEED` |  | net.c:367, net.c:367, net.c:920 |  |
| `TT_NET_SETTINGS` |  | net.c:400, net.c:400, net.c:917 |  |
| `TT_NET_STEPMS` |  | twotowers_manual.c:20426, twotowers_manual.c:20426 | (2.1) online, one step is 1/75 s on every machine (the frame rate held to 75 there): TT_NET_STEPMS to change it |
| `TT_NET_TYPELOG` |  | net.c:847, net.c:873, options.c:426 (+1) |  |
| `TT_NET_WATCHOFF` |  | twotowers_manual.c:20405, twotowers_manual.c:20405 |  |
| `TT_NMLOG` |  | twotowers_manual.c:19183 | (research) the special move's name element (list 1, 15): its text and switch |
| `TT_NOACCENTS` | new | lang.c:547 |  |
| `TT_NOAIM` |  | heroes.c:1107, heroes.c:1825 |  |
| `TT_NOAIM2` |  | heroes.c:1098, heroes.c:1838 |  |
| `TT_NOALIGN` |  | heroes.c:2169 | his swing's strike at the hero's strike moment: the hero's events * (the strike, the swoosh, the next move's input window) timed by a * piecewise map that puts the hero's strike (its first strike event, * type 5) on his swing's fastest moment |
| `TT_NOBACKLEAF` |  | options.c:2003, options.c:2059, options.c:2227 | if (s_page == PG_P2CTL) draw_pad_line(ROW_Y0 + ROW_SHOWN * ROW_STEP + 14); /* (below the rows) |
| `TT_NOBEAM` |  | heroes.c:9154, heroes.c:9318, heroes.c:9619 (+2) | if (id == 22 && phase == 0) { extern uint32_t coop_p2_actor(void); uint32_t p2a = coop_p2_actor(); s_launch_p2 = p2a && G32(g_esp + 0x18) == p2a; } /* (1.9.9) player 2's shot: none of player 1's guest's ways (player 2 Legolas shot player 1 Saruman's beams) |
| `TT_NOCADENCE` |  | heroes.c:2149 | Sauron conserva su comportamiento de la entrega anterior. |
| `TT_NOCATCH` |  | heroes.c:8363 |  |
| `TT_NOCINE` |  | heroes.c:3004 |  |
| `TT_NOCINESET` |  | heroes.c:7101 | (1.7 final) The cutscenes' copies of the hero (Fangorn's: records * with his model and a set of his own, the hero's skeleton and the * cutscene's moves) kept that set: his model, now the guest's, was * posed on the hero's skeleton and came out torn and stretc… |
| `TT_NOCOMBATLOG` |  | heroes_troll_log.h:30 |  |
| `TT_NOCOMBOFX` | new | heroes.c:5986 |  |
| `TT_NOCREDITS2` |  | credits_music.c:232, credits_music.c:246 |  |
| `TT_NODIFFSWOOSH` |  | menus.c:144, menus.c:171 | (2.1) the game's own swoosh for Easy, Normal, Expert at the words diff_layout moved, as the mouse's |
| `TT_NOEASE` |  | heroes.c:1106, heroes.c:2307 |  |
| `TT_NOENDLVLSWAP` |  | heroes.c:4672 |  |
| `TT_NOENTJUDGE` | new | twotowers_manual.c:11779 |  |
| `TT_NOEXIT` |  | menus.c:79 |  |
| `TT_NOFEW` |  | heroes.c:7297 |  |
| `TT_NOFIG` |  | heroes.c:4568 |  |
| `TT_NOFIGW` |  | heroes.c:4139 | his sword-hand weapon: its prop ("prxb": 32-byte vertices from +0x1000, * a strip), at his hand's attach point in the bind pose |
| `TT_NOFILMSKIP` |  | twotowers_manual.c:3010, twotowers_manual.c:3011 |  |
| `TT_NOFIREROCK` |  | heroes.c:9216 | (1.7) a plain stone, as Frodo's, until his ranged weapon's last * upgrade (Lava Rocks): then the burning rock, and every third one * lands as the Orthanc archers' fire pots do (projectile 4: it * bursts and leaves burning ground that hurts whoever stands in i… |
| `TT_NOFRODOSWAP` |  | heroes.c:9178, heroes.c:9193, heroes.c:9637 | (handled as this one when it strikes: below) |
| `TT_NOHELPMOVE` |  | menus.c:632 |  |
| `TT_NOHITBONE` |  | heroes.c:1083, heroes.c:2268 |  |
| `TT_NOHUDAMMO` |  | heroes.c:1092, heroes.c:3157 |  |
| `TT_NOIDLEFILL` |  | heroes.c:2334 |  |
| `TT_NOIMPWORD` |  | menus.c:145, menus.c:186 | int tt_diff_swoosh_x(int k, int def) { static const int cxs[3] = { 85, 228, 375 }; return diff_here() && k &gt;= 0 && k &lt; 3 && !getenv("TT_NODIFFSWOOSH") ? cxs[k] : def; } /* (2.1) the game's own swoosh for Easy, Normal, Expert at the words diff_layout moved, as… |
| `TT_NOKIT` | new | heroes.c:1067, heroes_kits.h:53 | (2.0.7) the campaign's kits, not Versus' set |
| `TT_NOLABELS` |  | heroes.c:7426 |  |
| `TT_NOLAUNCHKEY` |  | menus.c:647 |  |
| `TT_NOMACEVOLUME` |  | heroes.c:8936, heroes.c:8986 |  |
| `TT_NOMAPLOG` |  | menus.c:1133, menus.c:1206 | (research) once: each place's highlight boxes and the map's pictures (640x480) |
| `TT_NOMENUWEAPON` |  | heroes.c:4635, heroes.c:5711 | his weapon in the figure's hand (Isildur's sword, key 10) |
| `TT_NOMERGE` |  | heroes.c:754 | a model of several parts keeps its palette as it is: the * later parts' strips use the first part's slots as they * stand (Gandalf's hat tip) |
| `TT_NOMSGLATCH` |  | menus.c:2090 | { /* a message's "Press Enter to continue": Start as A. (2.0.0) And Start kept from the game until it is let go: the moment the * message closed, the Start still held was a fresh press to the screen under it -- on Load Game with no saves (screen 3) that * was… |
| `TT_NOOPTPAGES` |  | options.c:2078 |  |
| `TT_NOP2SELECT` |  | menus.c:1360, menus.c:1437, menus.c:1439 (+2) |  |
| `TT_NOP2UPN` |  | heroes.c:6332, heroes.c:6362 |  |
| `TT_NOPICCACHE` | new | heroes.c:10043, heroes.c:10065 |  |
| `TT_NOPOTBURST` |  | heroes.c:8240 | a fire-pot rock the game put down without bursting it (its * landing on the ground often ends it as a plain rock would): * burst as the pot does, where it lies |
| `TT_NOPTADD` |  | heroes.c:1879 | { /* the attach points every playable hero has and his skeleton lacks * (4 head, 6 the spine turned to the target, 7 head, spine, hands, * pelvis, knees and feet, 8 head): the hero's lists, his bones for * the hero's, at the chunk's end. Sauron's had only 0-3… |
| `TT_NOPTFIX` |  | heroes.c:1916 |  |
| `TT_NOREDBOLT` |  | heroes.c:8326 |  |
| `TT_NORESOVR` |  | heroes.c:2878 |  |
| `TT_NORETARGET` |  | heroes.c:1095, heroes.c:1800, heroes.c:2026 | KitBlow kb; int kit = s_compose_menu ? KIT_NONE : kit_blow(g, s, &kb); /* (2.0.7) his kit has the last word |
| `TT_NORISING` |  | heroes.c:1801, heroes.c:2005 | (the Uruk-hai's rising attack: his own getting up, below) |
| `TT_NOROCKPOT` |  | heroes.c:9234 |  |
| `TT_NOROOTLOW` |  | heroes.c:1924 |  |
| `TT_NOROSTER` | new | roster.inc:333 |  |
| `TT_NOSCENEARROW` |  | heroes.c:9576 | { /* (1.9.1) in a scene (no HUD) the arrow is nothing for a hero with no * bow: the level's archers draw it (the Plains of Rohan's opening, on * the wall) and drew Sauron's mace back as an arrow |
| `TT_NOSHADOW` |  | heroes.c:778 | What follows the tables (up to the first part's indices) is the * shadow volume's data, laid out by the model's own skeleton: with * a skeleton much unlike the hero's (Gandalf, Lurtz: over 50 bones * in use) the volumes come out torn and the stencil shadow sm… |
| `TT_NOSHIELD` |  | heroes.c:2542, heroes.c:2884 | (Versus) the shield orc's: placed by his left hand 33 (attach point 1, where the prologue's script puts it), on forearm 30 * (1.9.9: skin 12 -- it still said 14, his place before the roster changed: the shield was never his to break, and * Gandalf the White's… |
| `TT_NOSHOTSND` |  | heroes.c:2488, heroes.c:5169, heroes.c:5221 |  |
| `TT_NOSIGNATURE` | new | heroes_signature.inc:50 |  |
| `TT_NOSIZE` |  | heroes.c:3533 |  |
| `TT_NOSTRETCH` |  | heroes.c:2123 | { /* a move of his for one of the hero's: played at near the hero's pace * (attacks no slower than a little over his: they must answer the * button as the hero's do) |
| `TT_NOSWORD2` |  | heroes.c:7147, heroes.c:9578 | the sword drawn in his hand |
| `TT_NOTEX2` |  | heroes.c:9608 | its second layer (Sting's glow) |
| `TT_NOTINT` |  | heroes.c:4151, heroes.c:4637, heroes.c:5713 (+1) | if (skin_weapon(g, 1, &ws, &wm, &wt) && wm != EMPTY_PROP_KEY && !getenv("TT_NOMENUWEAPON")) { /* his weapon in the figure's hand (Isildur's sword, key 10) |
| `TT_NOTOUGH` |  | heroes.c:2131, heroes.c:2966 | if(troll_exit)target=ad; /* postura propia durante la salida, reloj del combo intacto |
| `TT_NOTROLL2` |  | heroes.c:5737 |  |
| `TT_NOTROLLBODY` |  | heroes.c:8963 | (134) pegado al troll: tambien el recorrido de su cuerpo a la cabeza |
| `TT_NOTROLLREACH` |  | heroes.c:8951 |  |
| `TT_NOTROLLSLAM` |  | twotowers_manual.c:19326 | { /* (1.9.9) the cave troll's club: as the NPC's, each swing ends in the slam of it striking the ground (Balin's Tomb's * 930; 926 is not in its bank), a moment after the swing's whoosh -- every mode, player 1 or 2 (TT_TROLLSLAM_MS the delay, TT_NOTROLLSLAM o… |
| `TT_NOUPFAM` | new | heroes.c:6240, heroes.c:6389 | if (fam[0] && !strcmp(fam[0], "nazgul")) fam[0] = fam[1] = NULL; /* (his own list has them all) |
| `TT_NOUPGFIG` |  | heroes.c:4621 |  |
| `TT_NOUPGITEMS` |  | heroes.c:4482 |  |
| `TT_NOUPGNAMES` |  | heroes.c:6386 |  |
| `TT_NOVOICE` |  | heroes.c:5423, heroes.c:5433, heroes.c:5727 | if (getenv("TT_SNDLOG")) tt_dbg("[SND] select voice %d (ok %d)\n", g, s_selv_ok); /* testing |
| `TT_NOWAXIS` |  | heroes.c:8936, heroes.c:8982 | if (ret != 0xBA2AEu && ret != 0xBA314u) return 0; /* the sweep's two samples |
| `TT_NOWDROP` |  | heroes.c:9014 |  |
| `TT_NOWEAPON` |  | heroes.c:289, heroes.c:5815, heroes.c:9533 (+1) | his second hand: once the player's sword is given, the op again * for another slot, with his shield (the lookups swapped below) |
| `TT_NOWHITEBOLT` |  | heroes.c:8328, heroes.c:8329 | (2.0.6) the White: always |
| `TT_NOWHITEPOWER` | new | heroes.c:7895 |  |
| `TT_NO_ANIMCARRY` |  | twotowers_manual.c:2664 |  |
| `TT_NO_FALLFIX` |  | twotowers_manual.c:2823 |  |
| `TT_NO_FLAT_DISPATCH` |  | main.c:1216 | { /* (1.9.5) indirect calls (C++ virtual functions, the game's function * tables) find their target in one table read instead of a binary * search over the 8,700 functions |
| `TT_NO_GPUDOG` |  | twotowers_manual.c:1291 |  |
| `TT_NO_HOLD2` |  | twotowers_manual.c:1436 |  |
| `TT_NO_MSCARRY` |  | twotowers_manual.c:897 |  |
| `TT_NO_OPENRETRY` |  | menus.c:3412 | { extern volatile int tt_vs_start_pending; if (tt_coop_menu_go \|\| tt_coop_cover \|\| tt_vs_start_pending \|\| s_go_retry) s_coop_opening = 0; } /* (1.9.8: a start under way is never undone) |
| `TT_NO_PRIME` |  | main.c:1499, main.c:1518 |  |
| `TT_NO_STICKPAD` |  | menus.c:2151 |  |
| `TT_NO_UPGCOUNTFIX` |  | twotowers_manual.c:19076 |  |
| `TT_NO_WATCHDOG` |  | main.c:985 |  |
| `TT_OBJDUMP` |  | twotowers_manual.c:12368 | (research) |
| `TT_OBJNEAR` |  | twotowers_manual.c:11972, twotowers_manual.c:11972, twotowers_manual.c:17713 | (research) |
| `TT_OLDCLOCK` |  | twotowers_manual.c:731 | uint32_t tt_net_seed_v = 0x5EED1234u; /* (online: the host's, for every machine's "random" choices) |
| `TT_OLDCOOPCINE` |  | heroes.c:3313 | if (adds[k].compose) cap += 0x400000; /* (B15) 2 MB was short: the Uruk archer's are 2.4 MB |
| `TT_OLDEXTRAS` | new | heroes.c:337 |  |
| `TT_OLDFIN11T` |  | heroes.c:1052, heroes.c:1109, heroes_motion_quality.h:57 | (FIN11T) |
| `TT_OLDGOCLICK` |  | menus.c:2905 | (2.0.4) General Options' Difficulty: |
| `TT_OLDIMPHOVER` |  | menus.c:2882 | (2.0.4) Impossible only shown under the pointer: off again once it goes (a click keeps it) -- |
| `TT_OLDIMPKEYS` |  | menus.c:1799 | (2.0.4: the row seen this moment, and |
| `TT_OLDSENSDRAG` |  | options.c:2751 |  |
| `TT_OLDTEXTGUARD` |  | twotowers_manual.c:2538, twotowers_manual.c:2548, twotowers_manual.c:14956 | (2.0.4) a text that is no text (a pointer outside the Xbox's memory: a 4-player Versus' special move name read from * past the game's table, 0xFFFF4A36, a Linux playtest's crash) left undrawn. TT_OLDTEXTGUARD: as before |
| `TT_OLDVSGAL` |  | menus.c:2866 | (2.0.4) our pages (the Versus menu: its |
| `TT_ONEHAND` |  | heroes.c:1948 | testing: the bow's attach point the sword hand's |
| `TT_ONEPART` |  | heroes.c:711 | testing |
| `TT_ONLINE` |  | menus.c:580 | (2.0.1) online play held back for 2.0.2: no Online on the main menu unless TT_ONLINE (or an online game's own restart) |
| `TT_ONLINE_DX` |  | menus.c:591, menus.c:591 |  |
| `TT_ONLINE_LOG` |  | menus.c:601, menus.c:2814 | float px = pointer_x_for((float)cx, (float)y + hh * 0.5f); /* (the pointer where this word is drawn: in a wide window the HUD's right side is moved out, and * the word with it -- taken as the middle's, the box sat off the word, a playtest) |
| `TT_ONLINE_NOSWOOSH` |  | menus.c:605 | if (s_on_swoosh) { s_on_swoosh = 0; /* (2.1) the swoosh the game's items have, to Online's word: as the game's, at its height (the items' swoosh is * 0x104 + 28 a row; Credits', row 3, by its element's y), across from the middle of the word |
| `TT_ONLINE_WIDEBOX` |  | menus.c:592 | (2.1) its box just the word's (160), its middle kept: as wide as the |
| `TT_OPT_BACKONEPORT` |  | options.c:2156, options.c:2171 | { /* (1.9.8) B or Back on the first page or the Co-op / Versus menu, from any device: every pad the game reads gets * it for a moment. The game leaves Options on the port it listens to (the one that started the game or the pause), * which after a change of co… |
| `TT_OPT_NOFORCEEXIT` |  | options.c:2605 | (2.0.4) B not taken (after a match and the way back): left |
| `TT_OPT_OLDEXIT` |  | options.c:2146, options.c:2600 | { /* (2.0.4) the choice made and Options still up 1.5 s on: B again (a black screen otherwise, the cover on and no way on) |
| `TT_OWNKICK` |  | heroes.c:1760 | the kick is the hero's for every guest (1.8): the game's kick * lands where his foot goes (knocking enemies back, and the * Deeping Wall's ladders off the wall), and his own swings in * the kick's place reached nothing -- they keep their own * attacks for eve… |
| `TT_OWNMOVES` |  | heroes.c:2058 |  |
| `TT_OWNPARRY` |  | heroes.c:1763 | and the parry (1.8): his own in its place (a swing, a kick, * a stance) held off fewer blows than the hero's |
| `TT_OWNROOT` |  | heroes.c:1105, heroes.c:2216 |  |
| `TT_OWNSPECIAL` |  | heroes.c:1774 | (1.7.3: only the long scene moves, 39 and 136 -- 37 and 38 play * as a fight starts, and the short ones are fight moves: their * own there, as in 1.6) |
| `TT_OWNSTAB` |  | heroes.c:1788 | (131) 't' en rtcls: la estocada del heroe para ese invitado. * Lurtz es espadachin como Isildur: su remate R2 eran tajos de * pie y la hoja nunca bajaba al enemigo caido. |
| `TT_P1MSGLOG` |  | twotowers_manual.c:18576 |  |
| `TT_P1PATH` |  | twotowers_manual.c:14679, twotowers_manual.c:14681, twotowers_manual.c:14682 | (testing: "ms;x,y,z;x,y,z;..." -- after ms, player 1 carried along the points at 8 units a second) |
| `TT_P1POSLOG` |  | menus.c:3283 | (test) |
| `TT_P1SCRIPT` |  | menus.c:1694, menus.c:2040 | (the menus listen to any pad; in play, co-op's own pads -- TT_P1SCRIPT_INPLAY: player 1's port too) |
| `TT_P1SCRIPT_FROMMENU` |  | menus.c:1699 | { /* times count from the main menu's first appearance (state 0 on screen 4) when TT_P1SCRIPT_FROMMENU is set, else from the launch |
| `TT_P1SCRIPT_FROMPLAY` |  | menus.c:1707 | (test: from play) |
| `TT_P1SCRIPT_INPLAY` |  | menus.c:1701, menus.c:2039, menus.c:2040 | (test) a level's loading screen does not run the script's clock: it ticks there as fast as the machine asks |
| `TT_P1SCRIPT_REPEAT` |  | menus.c:1708, menus.c:1708 | (test: the script over and over) |
| `TT_P1SCRIPT_SHOTDIR` |  | menus.c:1726, menus.c:1733, menus.c:3336 (+2) | else if (!strcmp(c, "SHOT")) { /* a frame dump: &lt;smoke dir from TT_P1SCRIPT_SHOTDIR&gt;\p1s_&lt;from&gt;.bmp, once |
| `TT_P1SCRIPT_SIM` | new | menus.c:1683, menus.c:1701, menus.c:1707 | (test) the script's clock: TT_P1SCRIPT_SIM=1 the game's own steps (with TT_FAKE_FRAME_MS, the same frames at any speed of the machine) |
| `TT_P1TELE` |  | twotowers_manual.c:14688, twotowers_manual.c:14689 | (testing: "x,y,z,ms" -- player 1 put there once, any mode) |
| `TT_P2DUMP` |  | twotowers_manual.c:12653 |  |
| `TT_PADCLOCK_LVL` |  | twotowers_manual.c:741 | #include "versus_tas.inc" /* (TAS) a person's Survival or Conquest match recorded, and played again the same |
| `TT_PADSEEN` |  | menus.c:2041 | (research) each pad as it changes, before our own changes |
| `TT_PADSRC` |  | prompts.inc:708, prompts.inc:709 | testing: "act:src,act:src" -- as if bound so |
| `TT_PAD_STRICTOPEN` |  | twotowers_manual.c:1816 | (1.9.8) the one pad handle is shared: each open counted, each close takes one back, and a read of it is answered even * with none left open (TT_PAD_STRICTOPEN: as before). One flag set by every open and cleared by any close left a * player's title deaf: somet… |
| `TT_PARTDUMP` |  | heroes.c:8707, heroes.c:8709 | testing: a particle effect's emitters (the effects' table at [0x32AF90]) |
| `TT_PARTLOG` |  | heroes.c:8056 |  |
| `TT_PASSBRAIN_NOGUARD` |  | twotowers_manual.c:16651 |  |
| `TT_PB3MB` |  | twotowers_manual.c:20825 |  |
| `TT_PBLOG` |  | twotowers_manual.c:15692, twotowers_manual.c:15693 |  |
| `TT_PBMB` |  | twotowers_manual.c:20826, twotowers_manual.c:20826, twotowers_manual.c:20829 (+1) |  |
| `TT_PERFCOOP` |  | twotowers_manual.c:201 |  |
| `TT_PERFDIFF` |  | twotowers_manual.c:12879, twotowers_manual.c:12880 | (research) what Perfect mode changes on player 1: his actor before and after |
| `TT_PERFECT10` |  | twotowers_manual.c:16995 |  |
| `TT_PERFECT_SECS` |  | twotowers_manual.c:16995 |  |
| `TT_PKCHUNK` |  | twotowers_manual.c:19384 |  |
| `TT_PLAYAS` |  | heroes.c:489, heroes.c:5732 | (player 1 a guest: the level is his rebuild; player 2 a copy) |
| `TT_POKE8` |  | twotowers_manual.c:399 | TT_POKE8="1B0BFD:1,..." (testing): hold guest bytes at a value every * frame, e.g. the debug menu's switches (0x1B0BFD "DEBUG/Drop Pickups", * 0x43B112 "DEBUG/Display EXP and Runes"). |
| `TT_POOLTRACE` |  | twotowers_manual.c:20560, twotowers_manual.c:20890, twotowers_manual.c:20891 (+1) | (2.1) the game's allocators (0x000E6B50 and 0x000E6BD0 from the bottom, 0x000E6CE0 and 0x000E6D30 from the top): wrapped. * TT_POOLTRACE: what each caller takes from the pool (its "left" word, 0x6B1CE4) and the arena, logged every 10 s |
| `TT_POOL_FLOORKB` |  | twotowers_manual.c:20884 | { /* (2.0.3) with the memory above the console's (plenty, its own): the pool's last 1 MB kept, not 192 KB. * TT_POOL_FLOORKB: that many KB (testing) |
| `TT_POOL_MB` |  | twotowers_manual.c:19669 |  |
| `TT_POOL_NOFLOOR` |  | twotowers_manual.c:20880 |  |
| `TT_POOL_NOSPILL` |  | twotowers_manual.c:20839 | (2.1: 1 MB at most -- the Breached Wall's last asks were sizes read from broken data, 1.9 MB each, and spent it all) |
| `TT_POOL_SPILLEARLY` |  | twotowers_manual.c:5869 | (2.0.1: not by default -- see pool_spill) |
| `TT_POOL_SPILLKEEP` |  | twotowers_manual.c:20864 | (2.0.2) the main menu (4) and the mission select (1) only: 5 is |
| `TT_POOL_SPILLLOW` |  | twotowers_manual.c:20596, twotowers_manual.c:20885 | { /* (2.0.3) with the memory above the console's (plenty, its own): the pool's last 1 MB kept, not 192 KB. * TT_POOL_FLOORKB: that many KB (testing) |
| `TT_POOL_SPILLMB` |  | twotowers_manual.c:20840, twotowers_manual.c:20840 | if (getenv("TT_POOL_NOSPILL") \|\| !size \|\| size &gt; 0x100000u) return 0; /* (2.1: 1 MB at most -- the Breached Wall's last asks were sizes read from broken data, 1.9 MB each, and spent it all) |
| `TT_POOL_TESTDRAIN` |  | twotowers_manual.c:5870, twotowers_manual.c:20912 | if (coop_p2_t0 && coop_mode() == 3 && coop_nx() &gt;= 2 && getenv("TT_POOL_SPILLEARLY")) { static int once; if (!once) { once = 1; extern void tt_pool_spill_ready(void); tt_pool_spill_ready(); } } /* (2.0.1: not by default -- see pool_spill) */ /* (2.1: the spil… |
| `TT_POPLOG` |  | twotowers_manual.c:19203 | (research) the HUD texts that change: every element of the 21 lists, its text |
| `TT_POPSCAN` |  | twotowers_manual.c:19169, twotowers_manual.c:19170 | (research) where a pointer to a text starting with TT_POPSCAN's letters is kept |
| `TT_POPSCAN2` |  | twotowers_manual.c:19193, twotowers_manual.c:19194 | (research) TT_POPSCAN2=word: its UTF-16 copies in memory, then every 300 ms what points at them |
| `TT_POSLOG` |  | heroes.c:7676, heroes.c:7977, heroes.c:8019 (+1) | testing: the player actor's place, twice a second |
| `TT_POSLOGF` |  | heroes.c:8684 | testing: the player's place (0x43B15C +0xF0) every 15 frames |
| `TT_POSPUSH` |  | heroes.c:8508, heroes.c:8509 | testing: his place pushed along x this much each frame (do the writes hold?) |
| `TT_POTEVERY` |  | heroes.c:9234, heroes.c:9234 |  |
| `TT_PPOS` |  | heroes.c:8789 | testing: the player (0x43B15C)'s place (+0xF0) and matrix (+0x60), twice a second |
| `TT_PPOSMS` |  | heroes.c:8791, heroes.c:8791 | if (getenv("TT_PPOS") && G32(0x43B15Cu) &gt;= 0x80000000u) { /* testing: the player (0x43B15C)'s place (+0xF0) and matrix (+0x60), twice a second |
| `TT_PRDUMP` |  | prompts.inc:751 | testing: every pad button in each style, 64 and 32 px, to prdump.bmp |
| `TT_PRIME_NOTE` |  | main.c:1501, main.c:1508, main.c:1520 (+2) |  |
| `TT_PRJSCAN` |  | heroes.c:9254 | (research) the launched object's pointers to models and textures |
| `TT_PROBE_CAMSHIFT` |  | twotowers_manual.c:3032, twotowers_manual.c:3032 |  |
| `TT_PROBE_HP` |  | twotowers_manual.c:2961, twotowers_manual.c:2962, twotowers_manual.c:2963 |  |
| `TT_PROF_ALL` |  | main.c:879 | testing: every function, however small |
| `TT_PROJDUMP` |  | heroes.c:9118 | testing: the projectile database (rows 0x40 at [0x424A50], count [[0x424A4C]+0xC]) |
| `TT_PROJLOG` |  | heroes.c:9447, heroes.c:9458 | testing: projectiles |
| `TT_PROMPTS` |  | twotowers_host.h:325, gfx_menu.c:331 |  |
| `TT_PROMPTS_KIND` |  | prompts.inc:40 | testing |
| `TT_PS3_HIDAPI` |  | xinput_device.c:700, xinput_device.c:700 | Linux: a DualShock 3 through the kernel's own driver (hid-sony, evdev), * as SDL does by default there. Forced onto SDL's HIDAPI driver it was * found and named, but on a system whose hidraw node is readable (a udev * rule) no report ever came: the kernel dri… |
| `TT_PSURVEY` |  | heroes.c:8251 | testing: where it left |
| `TT_PS_PAD` |  | prompts.inc:471, twotowers_host.h:325 |  |
| `TT_PTP` |  | heroes.c:8793, heroes.c:8797, heroes.c:8798 | testing: "x,y,z,deg,frame" -- the player put there (with +0xF0) |
| `TT_PXRINGANG` |  | twotowers_manual.c:20253, twotowers_manual.c:20253, twotowers_manual.c:20270 (+1) | (test) |
| `TT_PXRINGLOG` |  | twotowers_manual.c:20236, twotowers_manual.c:20271 | if (q == 5 && getenv("TT_PXRINGANG")) MEMF(e + 0xD4) = (float)atof(getenv("TT_PXRINGANG")); /* (test) |
| `TT_PXRINGSHOT` |  | twotowers_manual.c:20272, twotowers_manual.c:20272 | if (q == 5 && getenv("TT_PXRINGANG")) MEMF(e + 0xD4) = (float)atof(getenv("TT_PXRINGANG")); /* (test) |
| `TT_PXRINGXY` |  | twotowers_manual.c:20269, twotowers_manual.c:20269 | (test) |
| `TT_PXRING_DX` |  | twotowers_manual.c:20260, twotowers_manual.c:20260 |  |
| `TT_PXRING_DY` |  | twotowers_manual.c:20260, twotowers_manual.c:20260 |  |
| `TT_PXRING_H` |  | twotowers_manual.c:20259, twotowers_manual.c:20259 | if (q == 5 && getenv("TT_PXRING_OLD")) { /* (2.1) his ring of flames: its size from its width (30 rounds his small medallion; scaled, 15, it was a speck), set * by eye round the medallion; mirrored (player 4) as player 2's is: the same way round, moved across… |
| `TT_PXRING_OLD` |  | twotowers_manual.c:20232, twotowers_manual.c:20241, twotowers_manual.c:20256 | (2.0.1) his ring's own place and size (his meter's |
| `TT_PXRING_OLD2` |  | twotowers_manual.c:20241 | (2.0.4) round his medallion. The ring is drawn |
| `TT_PXRING_W` |  | twotowers_manual.c:20259, twotowers_manual.c:20259 | if (q == 5 && getenv("TT_PXRING_OLD")) { /* (2.1) his ring of flames: its size from its width (30 rounds his small medallion; scaled, 15, it was a speck), set * by eye round the medallion; mirrored (player 4) as player 2's is: the same way round, moved across… |
| `TT_QLOG` |  | twotowers_manual.c:15119, twotowers_manual.c:15851, twotowers_manual.c:15852 |  |
| `TT_RANGEDTOP` |  | heroes.c:8154, heroes.c:8154 |  |
| `TT_RECDUMP` |  | twotowers_manual.c:12367, twotowers_manual.c:12367 | (research) |
| `TT_RECLOG` |  | twotowers_manual.c:6553 | (research) |
| `TT_REFLOG` |  | heroes.c:7082 | testing: where the hero's keys stand |
| `TT_RELOCK` |  | heroes.c:9810 | testing: a save that has not finished the game |
| `TT_REMAP` |  | heroes.c:5695, heroes.c:5793 | each on his own skeleton with his own stance, pose and move * (TT_REMAP=1: re-rigged, with Aragorn's) |
| `TT_ROCKAHEAD` |  | heroes.c:9203, heroes.c:9203 | (el troll, mas ancho) |
| `TT_ROCKFLAME` |  | heroes.c:8230, heroes.c:8230 |  |
| `TT_ROCKFROMHAND` |  | heroes.c:9200 | from in front of him: the throw leaves from his empty bow hand, * which in his swing is at his side or behind him, and the rock * would strike his own body first. It leaves from the hand's place * moved ahead along the throw (TT_ROCKAHEAD units) |
| `TT_ROCKLOG` |  | heroes.c:8252 | if (getenv("TT_PSURVEY")) for (c = 0; c &lt; 3; c++) { a[c] = b[c] = GF(o + 0x3E8 + 4 * c); } /* testing: where it left |
| `TT_ROCKOLDFIRE` |  | heroes.c:9224 | { /* (1.8.2) the burning rock's fire: the fire pots' own trail (an effect * the game ties to each shot), not effects of ours made each frame -- * those took over the archers' pots' fire (the effect is one per id: * theirs went out while his rock flew) and sho… |
| `TT_ROCKPART` |  | heroes.c:8229, heroes.c:8229 |  |
| `TT_ROCKPARTS` |  | heroes.c:9273, heroes.c:9274 | testing: a particle per throw, in turn |
| `TT_ROOTKEYS` |  | heroes.c:1640 | testing |
| `TT_ROOTLOG` |  | heroes.c:2308 | testing: how far each move's root and its child go, his and the hero's |
| `TT_ROSTERMODE` | new | heroes.c:433 |  |
| `TT_RTCLASSES` |  | heroes.c:1048, heroes.c:1085, heroes.c:1803 (+1) | if (g &gt;= N_SEL) { /* (C7A) the extras: their swing kinds (own or TT_RTCLASSES), else a changed rtcls reused the old set |
| `TT_RTDUMP` |  | heroes.c:1808 | testing |
| `TT_RTNOTURN` |  | heroes.c:1101, heroes.c:1303 |  |
| `TT_RTYAW` |  | heroes.c:1100, heroes.c:1297, heroes.c:1297 | testing: this turn |
| `TT_RT_GROUNDK` |  | heroes.c:1481, heroes.c:1481 |  |
| `TT_RT_NOBRANCH` |  | heroes.c:1102, heroes.c:1226 | and a bone the map hangs on another branch of the hero than its * parent's (Boromir's coat panels and belt, under his pelvis, given the * hero's spine) follows its parent's bone: his coat swings with his * hips, not his chest |
| `TT_RT_NOGROUND` |  | heroes.c:1396 | { /* (1.9.9) a fall or a hit: his lowest point kept where the hero's is (in proportion), by his root's height -- turned as * the hero turns, his longer body lay in the air: the Uruk captain knocked down flat at another hero's chest, Lurtz the * same (a playte… |
| `TT_RT_NOHAND` |  | heroes.c:1096, heroes.c:1337 | his hands (the weapons' attach points) turn as the hero's * hands do, not as the bone the map gives them (Boromir's sword * hand maps to the hero's wrist): the blade then sweeps where * the hero's does, and the game's hit test (along the blade) * finds the en… |
| `TT_RT_NOROOT` |  | heroes.c:1086, heroes.c:1370 | the root's moves |
| `TT_RT_NOVSCALE` |  | heroes.c:1103, heroes.c:1357 |  |
| `TT_RT_OLDMAP` |  | heroes.c:1097, heroes.c:1210, heroes.c:1226 (+1) | and a bone the map hangs on another branch of the hero than its * parent's (Boromir's coat panels and belt, under his pelvis, given the * hero's spine) follows its parent's bone: his coat swings with his * hips, not his chest |
| `TT_RUMBLE_LOG` |  | twotowers_manual.c:1850 |  |
| `TT_SAMEKEYS` |  | heroes.c:281, heroes.c:1099 | the keys the player's guest model, texture and moves go in under in a * level (not the guest's own: the level's own copy of him keeps those) |
| `TT_SCENEBACK` |  | menus.c:3255, menus.c:3259 | (2.0.1: Back too -- its skip in co-op left the camera |
| `TT_SCENEBACKSKIP` |  | menus.c:3251 | (2.0.1) no cutscene skipping: Back (Tab) skipped a level's cutscene, a playtest |
| `TT_SCENESKIP` |  | twotowers_manual.c:1556 |  |
| `TT_SCENESKIPAT` |  | twotowers_manual.c:20096, twotowers_manual.c:20096 | (test) |
| `TT_SCENESTART` |  | menus.c:3258 | if (port &lt; 4 && (st-&gt;Gamepad.wButtons & (PAD_START \| (getenv("TT_SCENEBACK") ? 0 : PAD_BACK)))) { /* (2.0.1: Back too -- its skip in co-op left the camera * wandering through the rest of the scene, a playtest: Tab at the Gates of Moria's opening) |
| `TT_SCREENLOG` |  | twotowers_manual.c:583 | (research) each front-end screen change: its object, vtable, the screen it came from, the hero byte |
| `TT_SCREEN_NOCHECK` |  | twotowers_manual.c:15102 |  |
| `TT_SCRLOG` |  | menus.c:3299 | (research) |
| `TT_SCRWATCH` |  | twotowers_manual.c:14090, twotowers_manual.c:16505 |  |
| `TT_SDLBOX` |  | win32_compat.c:1749 | (ours first: SDL's may have no message system, or no font on a bare X server -- the AppImage catalog's test) |
| `TT_SEAMLOG` |  | twotowers_manual.c:10430 |  |
| `TT_SELDIFF` |  | menus.c:3422 | (research) the character select's object: its words that change |
| `TT_SELFHIT` |  | twotowers_manual.c:17070 | { /* (1.9.8) a hero's own weapon hitting him (Versus, player 1 as Frodo: his knife's blows landed on him while player 2's * knocked him about -- 20 and 30 units from player 2, a playtest: "Aragorn hits Frodo from anywhere"). Dropped. * TT_SELFHIT: as before |
| `TT_SELLOG` |  | heroes.c:9790 |  |
| `TT_SELVTEST` |  | heroes.c:9721 | testing: each guest's select line in turn |
| `TT_SETPOSLOG` |  | twotowers_manual.c:18576, twotowers_manual.c:18616, twotowers_manual.c:19809 | uint32_t tt_p1_setpos_from; /* (the last SetPosition on player 1: its caller) |
| `TT_SHBONE` |  | heroes.c:1080, heroes.c:1080, heroes.c:2759 (+2) | testing: other bones |
| `TT_SHLOG` |  | nv2a_d3d11.inc:1696, nv2a_gl.inc:3265 | { /* testing: TT_SHLOG -- the repairs made, once a second |
| `TT_SHOTBURST` |  | menus.c:3345, menus.c:3349 | bot test: "start_ms,count,step_ms,dir" -- a run of frame dumps |
| `TT_SHOTDRAWS` |  | twotowers_manual.c:19482, twotowers_manual.c:19482 | (test) |
| `TT_SHOTDUMP` |  | heroes.c:8843, heroes.c:9181, heroes.c:9246 (+1) | Gandalf's beam: as his bolt leaves (the launch done: the projectile * holds where it left, +0x3E8, and where it is aimed, +0x3F8), a line * of glowing particles from his staff's head to that point |
| `TT_SHOTDUMP1` |  | heroes.c:8843 |  |
| `TT_SHOTDUMPALL` |  | heroes.c:9300 | Gandalf's beam: as his bolt leaves (the launch done: the projectile * holds where it left, +0x3E8, and where it is aimed, +0x3F8), a line * of glowing particles from his staff's head to that point |
| `TT_SHOTLOG` |  | heroes.c:8192, heroes.c:8245, heroes.c:8247 (+11) | && (G32(g_esp + 16) == 15u \|\| shot_res_is(G32(g_esp + 4), s_bow_res, EMPTY_PROP_KEY)) && !getenv("TT_FRODOAXE")) { /* (1.9.1: the bow's arrows too, the variant he plays now) |
| `TT_SHOTMEM` |  | heroes.c:9245, heroes.c:9295 |  |
| `TT_SHOTPATH` |  | twotowers_manual.c:19482, twotowers_manual.c:19482 | (test) |
| `TT_SHOTS` |  | menus.c:3325, menus.c:3326 | bot test: "ms:file,..." frame dumps timed from the launch (menus too) |
| `TT_SHSKIN` |  | heroes.c:1081, heroes.c:1081, heroes.c:2759 (+2) | testing: other bones |
| `TT_SHVOL` |  | twotowers_manual.c:21745 |  |
| `TT_SHVOL2` |  | twotowers_manual.c:21728 |  |
| `TT_SIGBAR` | new | twotowers_manual.c:19249, twotowers_manual.c:19249 | if (!w && !(more &gt; 0.0f) && bar_ != 1) { /* testing: TT_SIGBAR=ms, the campaign's skill bar past Perfect that often (as TT_COOP_TESTPERF1) |
| `TT_SIGTEST` | new | twotowers_manual.c:19253 |  |
| `TT_SIMHASH` |  | twotowers_manual.c:20390, twotowers_manual.c:20402, twotowers_manual.c:20417 |  |
| `TT_SIMHASH_ALL` |  | twotowers_manual.c:20418 |  |
| `TT_SIMHASH_AT` |  | twotowers_manual.c:20397 | { /* TT_SIMHASH_AT=a,b: every character of frames a to b, for finding where two runs part |
| `TT_SINK` |  | heroes.c:8367, heroes.c:8370 | testing: "frame,count[,depth]" -- he sinks depth (3) a frame for count frames from that frame of play (a fall-through, made) |
| `TT_SKINDRAWLOG` |  | twotowers_manual.c:19473, twotowers_manual.c:19479 |  |
| `TT_SKIPMOVIES` |  | net.c:923, kernel_bridge.c:3260 | (testing, coop-anything) TT_SKIPMOVIES: the movie reported missing, so bot runs don't sit through it * (the levels' preloaded death movie kept: the game-over death cam uses it). The host handle is left open. |
| `TT_SKIPPROLOGUE` |  | menus.c:3312 | (off: New Game keeps its prologue; the fix was for a launch with no save going into it) |
| `TT_SLOTLOG` |  | heroes.c:7940, heroes.c:8850, heroes.c:8862 (+4) | { /* testing: TT_SLOTLOG, player 1's own moves as they change |
| `TT_SLOTLOG2` | new | heroes.c:8122 |  |
| `TT_SLOTSCAN` |  | heroes.c:2376 | testing: each motion's top (the highest bone) at its start and end, his and the hero's |
| `TT_SNDBLOCK` |  | twotowers_manual.c:19394, twotowers_manual.c:19394 | (testing; cdecl) |
| `TT_SNDLOG` |  | heroes.c:5432, heroes.c:9923, twotowers_manual.c:19313 (+1) | testing |
| `TT_SNDMEM` |  | heroes.c:9925 | testing: the entry the id finds, and its data |
| `TT_SPAWNLOG` |  | twotowers_manual.c:16278, twotowers_manual.c:16380, twotowers_manual.c:16394 (+8) | if (coop_ladarg[j].done) return; /* (kept already) |
| `TT_SPLOG` |  | twotowers_manual.c:2731 |  |
| `TT_SPLOG_FROM` |  | twotowers_manual.c:2758 |  |
| `TT_SPLOG_TO` |  | twotowers_manual.c:2758 |  |
| `TT_SPRINT` |  | heroes.c:8494, twotowers_host.h:330, gfx_menu.c:334 |  |
| `TT_SPRINTLOG` |  | heroes.c:8546 | testing |
| `TT_SPRINTNOGATE` |  | heroes.c:8537 | (1.9.1: no longer "at his usual running speed" -- that speed, once * overestimated, kept the sprint off; up against a wall his own step is * next to nothing anyway, and the extra is in proportion to it) |
| `TT_STABSCAN` |  | heroes.c:1726 | testing: each hero motion's sword hand, which way its axes point (z: up) |
| `TT_STARTUP_AREA` |  | twotowers_manual.c:2595, twotowers_manual.c:2595 | (testing: TT_STARTUP_AREA=bytes) |
| `TT_STEERLOG` |  | heroes.c:8610, heroes.c:8619 |  |
| `TT_STEERTEST` |  | menus.c:2623, menus.c:2625, menus.c:2628 | (testing: "dx,dy" -- the mouse moved so much every frame) |
| `TT_STEERTURN` |  | heroes.c:8582, heroes.c:8585 | testing: "a,b" -- a steady turn to the right from a to b s into play |
| `TT_STEER_DIR` |  | menus.c:2637 | (2.0.3, later: back as it was -- the mouse's push the stick, a playtest asked for it back; TT_STEER_DIR: the direction only, the 2.0.3 take) |
| `TT_STLOG` |  | twotowers_manual.c:825 | (research) the player's state changes (+0x408), his animation machine (+0x3F8) and the stick |
| `TT_STRIKEKEEP` |  | heroes.c:1104, heroes.c:2189 | (1.7: on the hero's moment exactly -- 30% of his own * lateness kept, the blow came after the hit window and * missed; TT_STRIKEKEEP=1 the old way) |
| `TT_STRLOG` |  | twotowers_manual.c:19798 |  |
| `TT_SV50_BRAIN` | new | versus_sv50.inc:360 |  |
| `TT_SV50_HWATCH` | new | versus_sv50.inc:401 |  |
| `TT_SV50_HWJUMP` | new | versus_svwarg.inc:66 | { /* testing (TT_SV50_HWJUMP=1): who moves the first warg more than 12 u at once |
| `TT_SV50_KINDS` | new | versus_sv50.inc:48 |  |
| `TT_SVHUD5_DEMO` | new | versus_svhud5.inc:20 |  |
| `TT_SVLADDER_CAPTURE` | new | twotowers_manual.c:16443 | (SVLADDER) the climb as the campaign's script gives it, kept for Survival, |
| `TT_SVVAR_DUMP` | new | versus_svvar.inc:16 |  |
| `TT_SWAPALL` |  | heroes.c:7076 | only where the hero's model stands close by (his records, * the cutscenes' copies of him, the level's list of his * resources): others share the hero's moves (an elf, Sauron * in the prologue) and keep them |
| `TT_SWAPMESH` |  | heroes.c:7709, heroes.c:7710 | testing: Boromir's slot with Gandalf's model (or texture with =2) |
| `TT_SWEEPLOG` |  | heroes.c:8073, heroes.c:8894 |  |
| `TT_SWEEPT` |  | heroes.c:8899 | testing: each weapon's sweeps, at most one line per 100 ms, with the weapon's model |
| `TT_SWORD2ALL` |  | heroes.c:9579 |  |
| `TT_TABDUMP` |  | heroes.c:9104 | testing: the table at 0x424A0C (rows 0x4C), count [0x424A10]+0xC |
| `TT_TAILDUMP` |  | heroes.c:2401 | testing: the hero's record's header and tail |
| `TT_TALLZOOM` | new | twotowers_manual.c:17442, twotowers_manual.c:17442 |  |
| `TT_TAS` | new | versus_tas.inc:187 | tas_mode = 2; tas_pads = tas_key_u("pads"); tt_net_ms = tas_t0 - 600000u; /* (all the menus' stamps older than the match) |
| `TT_TAS_DIR` | new | versus_tas.inc:92 |  |
| `TT_TAS_EXIT` | new | versus_tas.inc:184, versus_tas.inc:212 |  |
| `TT_TAS_FAKEPAD` | new | versus_tas.inc:310 |  |
| `TT_TAS_PLAY` | new | versus_tas.inc:183 |  |
| `TT_TELEPORT` |  | heroes.c:8816, heroes.c:8831, heroes.c:8833 | testing: no weapon op seen -- the player found by his start place |
| `TT_TEST49C80` |  | twotowers_manual.c:14476, twotowers_manual.c:14477 | (research) +49C bit 0x80 put on player 1 from this many ms on; his position logged |
| `TT_TESTBACKAT` |  | menus.c:3250, menus.c:3250 | (test) Back pressed three times |
| `TT_TESTBACKTAPS` | new | menus.c:3242, menus.c:3243 | (test, jefes42) every 6 s BACK tapped twice, 30, 80 or 150 ms apart, then an A held 300 ms, then B: the shop opens once, buys once, closes once |
| `TT_TESTHP` |  | heroes.c:1094, heroes.c:1094, heroes.c:2962 (+3) | testing: his health |
| `TT_TEST_EATNET` |  | menus.c:718 | (testing: the press lost) |
| `TT_TEST_GUESTBEAT` |  | heroes.c:6669, heroes.c:6669 | (test: Boromir's own records with that level finished) |
| `TT_TEST_KILLFOES` |  | twotowers_manual.c:14420, twotowers_manual.c:14420 | (test) every enemy but the boss downed, once a second: the level's script moves on |
| `TT_TEST_KILLHP` |  | twotowers_manual.c:14424, twotowers_manual.c:14424 |  |
| `TT_TEST_NONET` |  | menus.c:490 |  |
| `TT_TEST_PXBOMB` |  | twotowers_manual.c:18687, twotowers_manual.c:18688 | (testing: player 1's hit on an explosive prop as if player 3 (0) or 4 (1) had made it) |
| `TT_TEST_RAWCOOP` |  | menus.c:714 | (testing: the game gets the press itself, for the safety net in tt_mm_colors_post) |
| `TT_TEXCAT` |  | twotowers_manual.c:21785 |  |
| `TT_TEXCAT_MENUS` |  | twotowers_manual.c:21857 | (2.0.4: in play only -- the marks written in the front end's draws (the Options |
| `TT_TEXCAT_NOMENUS` |  | menus.c:1286 |  |
| `TT_TIP` |  | heroes.c:9412, heroes.c:9421, heroes.c:9421 | if (shield_on(bg)) { tip[0] = 1.2f; tip[1] = 1.4f; tip[2] = 3.6f; } /* the staff's head, in his left hand |
| `TT_TITLELOG` |  | menus.c:550, menus.c:2207, twotowers_manual.c:1827 (+1) | (1.9.8, research) the title: the game's copy of pad 0 at each poll while anything shows ([TITLEPAD]) |
| `TT_TITLE_GAMEPICK` |  | menus.c:2212 |  |
| `TT_TOASTDUMP` |  | twotowers_manual.c:12412, twotowers_manual.c:12413 | if (getenv("TT_ACH_TEST") && vs_state == 0 && now - vs_round_t0 &gt; 2000u) { COOP_PS int d; extern void tt_ach_unlock(const char *id); if (!d++) tt_ach_unlock(getenv("TT_ACH_TEST")); } /* (test) |
| `TT_TPANY` |  | menus.c:3284, menus.c:3287 | (testing) "x,y,z,ms[,dir]": player 1 put there ms after play starts, then a frame a second into dir |
| `TT_TPHL` |  | heroes.c:8806, heroes.c:8808 | testing: "x,y,z,heading_deg" -- the player put there (once, the first frames the owner is known) |
| `TT_TPIDX` |  | heroes.c:8826, heroes.c:8826 |  |
| `TT_TPNOPM` |  | menus.c:3291 |  |
| `TT_TPSTART` |  | heroes.c:8819, heroes.c:8819 |  |
| `TT_TROLLBOWTHROW` |  | heroes_troll_throw.h:19 |  |
| `TT_TROLLFULLWIND` |  | heroes.c:1114, heroes.c:2086 | 126: la opcion cambia el banco generado; separar ambas caches para * que el retorno a la preparacion completa funcione sin borrar nada. |
| `TT_TROLLKIND0` |  | heroes.c:7879 |  |
| `TT_TROLLROCK` |  | heroes.c:3271, heroes.c:5878, heroes.c:9189 | (1.9.9) his log's bark (troll_log_patch) |
| `TT_TROLLROCKHAND` |  | heroes.c:9207 |  |
| `TT_TROLLROCKZ` |  | heroes.c:8173, heroes.c:8173 |  |
| `TT_TROLLSLAMLOG` |  | twotowers_manual.c:19239 | if (!troll_slam_due[w]) { troll_slam_due[w] = (tt_sim_tick() + d) \| 1u; if (tt_vs_on() && w &gt;= 0 && w &lt; 2 && vs_state == 0) tt_vs_st[w].swings++; } /* (Troll Battle's results: club swings) |
| `TT_TROLLSLAM_MS` |  | twotowers_manual.c:19236, twotowers_manual.c:19236 |  |
| `TT_TROLLURUKICON` |  | heroes.c:3150 | (1.9.9: the troll's own, hudammo\\troll.bmp -- was the Uruk-hai's burning rock) |
| `TT_TROLL_LEGACY_KNOCK` |  | heroes.c:1749 |  |
| `TT_TSCAN` |  | heroes.c:1051, heroes.c:1108, heroes.c:2290 (+1) | (FIN11T, testing) |
| `TT_TWEAKS` |  | net.c:942, net.c:959, twotowers_manual.c:149 (+1) | net_setenv(tt_coop_setting_env(3), "0"); /* (no teleport: each his own camera) |
| `TT_ULTRA_CUSTOM` |  | twotowers_host.h:332, twotowers_host.h:339, twotowers_host.h:340 (+1) | { /* (2.0.4) an ini from before the three texture settings: textures_custom as Ultra textures was (it turned them on) |
| `TT_ULTRA_TEX` |  | twotowers_host.h:331, twotowers_host.h:338, gfx_menu.c:334 | { /* (2.0.4) an ini from before the three texture settings: textures_custom as Ultra textures was (it turned them on) |
| `TT_UNUSED` |  | options.c:219 | (2.1, online: the host's settings for every machine) |
| `TT_UPGALL` |  | heroes.c:9501 | testing: every upgrade bought, every hero |
| `TT_UPGITEMDUMP` |  | heroes.c:4506 | testing: the pictures as made |
| `TT_UPGXP` |  | twotowers_manual.c:19055 |  |
| `TT_UPG_SELFTEST` |  | heroes.c:4604, heroes.c:7713 | if (end && s_endlvl_g &gt;= 0 && s_endlvl_g &lt; N_EXTRA) g = s_endlvl_g; /* (2.1) co-op: an extra hero played by player 2-4 -- his picture as hero 4's for his results screen (and the one asked * for by endlvl_pic, player 1 an extra hero too: s_guest is then the ne… |
| `TT_UPG_STEPS` |  | menus.c:3014, menus.c:3023 |  |
| `TT_UPNDUMP` |  | heroes.c:8693 | testing: hero 4's upgrade strings now against the game's own (how many differ, the first few) |
| `TT_UPNLOG` |  | heroes.c:6418 | testing |
| `TT_URUKPROJ` |  | heroes.c:9189, heroes.c:9189 | (1.9.9) the troll: Fangorn's trolls' log |
| `TT_USB_HLE` |  | twotowers_manual.c:1728 |  |
| `TT_VEH_STATS` |  | main.c:1094, win32_compat.c:2501 | { /* testing: TT_VEH_STATS=1 -- which device registers trap, every 10 s |
| `TT_VERSUS` |  | net.c:943, net.c:959, twotowers_manual.c:3122 | net_setenv(tt_coop_setting_env(3), "0"); /* (no teleport: each his own camera) |
| `TT_VS` |  | versus_arena_grid.inc:17 |  |
| `TT_VS4LOG` |  | twotowers_manual.c:21400 |  |
| `TT_VS4_CAMPULLLOG` |  | twotowers_manual.c:21630 |  |
| `TT_VS4_CAMSEP` |  | twotowers_manual.c:21582, twotowers_manual.c:21582 | (held at 18: the eye goes back and up with it, and at 35 apart it stood 31 back and 17 up -- over the roof or behind * the walls of an arena with them, a black screen in a bot test) |
| `TT_VS4_DOWNLOG` |  | twotowers_manual.c:21312 |  |
| `TT_VS4_LEASH` |  | twotowers_manual.c:21329, twotowers_manual.c:21329 | (21 units from the others' middle: the camera, held at 18 apart, keeps them in view) |
| `TT_VS4_NOCAMPULL` |  | twotowers_manual.c:21625 |  |
| `TT_VS4_NOHOLD` |  | twotowers_manual.c:21316, twotowers_manual.c:21322 | (v2, AI) the knockdown (47 falling, 48 lying, 52 getting up) raised again while he lies, |
| `TT_VS4_NOHUD` |  | twotowers_manual.c:12922, twotowers_manual.c:13613 |  |
| `TT_VS4_OVLHUD` |  | twotowers_manual.c:12922, twotowers_manual.c:13613 |  |
| `TT_VS4_TAGHP` |  | twotowers_manual.c:21611 | (their gauges show it now, vs4_hud_frame; the game's font drew '%' as "up") |
| `TT_VSNAVLOG` |  | menus.c:2031 |  |
| `TT_W2` |  | heroes.c:293, heroes.c:295, heroes.c:1110 | testing: LEVEL,MESH,TEX |
| `TT_WALKCAMPAIGN` |  | menus.c:3282, menus.c:3282 | (test) |
| `TT_WALKGRID` |  | twotowers_manual.c:11967 |  |
| `TT_WATCH` |  | twotowers_manual.c:1215 |  |
| `TT_WDBDUMP` |  | heroes.c:8056 |  |
| `TT_WD_TEST` |  | main.c:721 |  |
| `TT_WHEELLOG` |  | options.c:2559 | } else if (s_page == PG_COOPMENU) { /* (2.1) the Co-op menu's rows: the view moves, the choice kept in it (on New / Load Game: left there) |
| `TT_WHITERGB` |  | heroes.c:8307, heroes.c:8307 |  |
| `TT_WIDE_TRACE` |  | twotowers_manual.c:1102 |  |
| `TT_WINS` |  | heroes.c:3670, heroes.c:3670 |  |
| `TT_WOBJSHOW` |  | heroes.c:7676, heroes.c:7973, heroes.c:7974 (+1) | testing: flag word +0x110 bits off |
| `TT_WOBJWATCH` |  | heroes.c:7676, heroes.c:7981, heroes.c:7981 (+2) |  |
| `TT_WOPDUMP` |  | heroes.c:9508 | the weapon script op: the player's weapon in that hand becomes the * guest's own (resource lookups of type 2 = model, 1 = texture) |
| `TT_WOPLOG` |  | heroes.c:9560, heroes.c:9586 | if (id == 2 && phase == 0 && getenv("TT_LKLOG")) /* testing: every resource lookup |
| `TT_WORLDDUMP` |  | twotowers_manual.c:12360 | (research) the world, its sectors and portals |
| `TT_WREACH` |  | heroes.c:8982, heroes.c:8982 | if (ret != 0xBA2AEu && ret != 0xBA314u) return 0; /* the sweep's two samples |
| `TT_WSLOT` |  | heroes.c:292, heroes.c:292 | if ((slot == 0 \|\| slot == 1) && !strcmp(s_skins[sk].name, "ent") && !getenv("TT_ENTCLUB")) { *src = s_skins[sk].wsrc; *mesh = EMPTY_PROP_KEY; *tex = s_skins[sk].wtex; return 1; } /* (1.9.9) bare-handed |
| `TT_WWATCH` |  | twotowers_manual.c:817 | { /* testing: TT_WATCH=guest address, from TT_WATCH_AT ms of game time ([WATCH] lines: who writes it) |
| `TT_WWATCH_AT` |  | twotowers_manual.c:817 | { /* testing: TT_WATCH=guest address, from TT_WATCH_AT ms of game time ([WATCH] lines: who writes it) |
| `TT_XENT` |  | heroes.c:1082, heroes.c:1082, heroes.c:1911 (+1) | testing |
| `TT_XSLOT` |  | heroes.c:1079, heroes.c:1079, heroes.c:1906 (+3) | { /* his third weapon: the weapon op puts script slot 2 on the skeleton's * attach point 8 (the head's) and slot 3 on point 12 (none in the * guests' skeletons) -- point 12 made the bow hand's (point 0's * bone list), so Boromir's shield is on his left arm |
| `TT_YAWFIND` |  | heroes.c:8629 |  |
| `TT_ZSCAN` |  | heroes.c:2311 | testing: each composed move's root height (lowest, and over the lowest bone), his and the hero's |

## Runtime (xboxrecomp) switches — `RECOMP_*` (275)

| Switch | New | Where | Comment |
|---|---|---|---|
| `RECOMP_AA` |  | twotowers_host.h:313, twotowers_host.h:315, gfx_menu.c:319 | fxaa, msaa2, msaa4, msaa8, msaa4+fxaa, msaa8+fxaa |
| `RECOMP_AC97_READY` |  | main.c:1328, twotowers_host.h:445, twotowers_host.h:445 (+1) | Bring up the emulated APU. * * Gated on the same variable that unmaps its registers, because the two * halves are useless apart: a trap with no model declines every access, * and a model nothing traps into never sees a register. The APU walks * Xbox physical… |
| `RECOMP_ACK_SLEEPUS` |  | xbox_memory_layout.c:1181 | { /* (testing, RECOMP_ACK_SLEEPUS=n: a short sleep instead of the yield) |
| `RECOMP_ALL_3D` |  | nv2a_sw3d.inc:217 | Every programmed batch goes through the full pipeline (combiners, * blend equations, masks, stencil); the 2D path approximated them and * The Two Towers' post passes came out black. RECOMP_FAST_2D restores * the old split for the pass-through program. |
| `RECOMP_ANISO` |  | twotowers_host.h:310, twotowers_host.h:310, nv2a_d3d11.inc:274 (+2) |  |
| `RECOMP_APUVOICELOG` |  | nv2a_pb_exec.c:2712 |  |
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
| `RECOMP_APU_SITES` |  | apu_mmio_hook.c:353 | RECOMP_APU_SITES=1: which code makes the trapped APU accesses, and * how many a second (each one is an exception round trip). |
| `RECOMP_APU_STREAMLOG` |  | apu_vp.c:1355 | { /* (testing) RECOMP_APU_STREAMLOG: each stream voice's gains, every 2 s |
| `RECOMP_APU_STREAMTEST` |  | apu_vp.c:1363 | (testing: the streams' share of the mix) |
| `RECOMP_APU_TRACE` |  | apu_mmio_hook.c:386, apu_vp.c:864 | What the title actually asks the APU for. The DSPs are stubbed here, so * a title that waits on one waits forever, and the only way to work out * what it is waiting for is to see the register traffic that precedes the * wait. |
| `RECOMP_APU_VOLLOG` |  | apu_vp.c:431 | { /* testing: RECOMP_APU_VOLLOG=1 -- each voice's VOLA as it is sent (ms, voice, value) |
| `RECOMP_APU_VTRACE` |  | apu_vp.c:148, apu_vp.c:210 |  |
| `RECOMP_ASPECT` |  | twotowers_host.h:295, twotowers_host.h:302, nv2a_d3d11.inc:1372 (+4) | Window size: RECOMP_WINDOW_SIZE=WxH, else a picture of the chosen * shape (RECOMP_ASPECT, 4:3 by default) about 960 high, kept inside * the work area. |
| `RECOMP_ASYNC_IO` |  | kernel_bridge.c:3594 |  |
| `RECOMP_AUDIO_CUSHION` |  | apu_core.c:440 |  |
| `RECOMP_AUDIO_DUMP` |  | apu_core.c:310 |  |
| `RECOMP_AUDIO_OUT` |  | twotowers_host.h:436, twotowers_host.h:437, apu_core.c:238 (+2) | { /* (C2) [Audio] output=0 / RECOMP_AUDIO_OUT=0 means no sound at all: before, xa2_init said no and the waveOut fallback * played anyway (the APU is still emulated; nothing reaches the speakers) |
| `RECOMP_AUDIO_SDL` |  | apu_xaudio2.c:522 |  |
| `RECOMP_BACKGROUND_INPUT` |  | twotowers_host.h:424, twotowers_host.h:425, xinput_device.c:1550 |  |
| `RECOMP_BASE_VERTEX` |  | nv2a_d3d11.inc:2634 | (1.9.5) RECOMP_BASE_VERTEX=1: batches drawn with a base vertex, the ring * bound once. Off by default: on an NVIDIA card it made the driver's share * of the render thread larger, not smaller. |
| `RECOMP_BATCHLOG` |  | nv2a_sw3d.inc:2703 |  |
| `RECOMP_BATCH_SHAPES` |  | nv2a_d3d11.inc:2982, nv2a_d3d11.inc:3085 |  |
| `RECOMP_BIGTRI` |  | nv2a_d3d11.inc:2982, nv2a_d3d11.inc:3124, nv2a_sw3d.inc:2189 | { /* testing: RECOMP_BIGTRI=1 logs batches with screen-spanning triangles, 2 also skips them |
| `RECOMP_BLEND_STATS` |  | nv2a_sw3d.inc:2597 |  |
| `RECOMP_BLT_MODEL` |  | nv2a_d3d11.inc:3887 |  |
| `RECOMP_BRIGHTNESS` |  | twotowers_host.h:322, gfx_menu.c:330 |  |
| `RECOMP_CAPTURE` |  | nv2a_pb_exec.c:3204 |  |
| `RECOMP_CAPTURE_FILE` |  | nv2a_pb_exec.c:3212 |  |
| `RECOMP_CB_GRID` |  | kernel_bridge.c:2713 | (1.9.3) A guest thread that waits on the GPU while a D3D * callback is queued wakes this thread at once instead of * at the next 2 ms tick: at 200+ fps the game waits on * those callbacks every frame, and the tick added about * 1 ms to each. The tick grid sta… |
| `RECOMP_CB_ONE` |  | kernel_bridge.c:2334 | (1.9.3) Every callback queued, at each tick: one a tick (2 ms) made * each frame wait two ticks for its pair of frame-timing callbacks * before the next could start -- 4 ms of every frame spent waiting, and * the frame rate held to about 250. The flush value… |
| `RECOMP_CB_WAKE` |  | kernel_bridge.c:2324, kernel_bridge.c:2690 | static int spaced = -1; /* the old opt-in wake mode kept 2 ms between runs |
| `RECOMP_CHG_HIST` |  | nv2a_pb_exec.c:2272 | { /* testing: RECOMP_CHG_HIST=1 -- which registers change between draws, every 5 s |
| `RECOMP_CMDLINE` |  | kernel_bridge.c:244 | empty string at 0x00772EA7 when the call fails -- which is what a NULL * page produces, so the engine started with no arguments and no map. * * On hardware the launcher fills this in before rebooting into the title. * RECOMP_CMDLINE does the same thing here,… |
| `RECOMP_COMBLOG` |  | nv2a_sw3d.inc:1748 |  |
| `RECOMP_CONST_JOIN` |  | nv2a_d3d11.inc:2504 |  |
| `RECOMP_CONST_JOIN_SIDE` |  | nv2a_d3d11.inc:2518 | (2.0.5) there, on a Direct3D 11 card: the constant sets and the per-vertex list go into a buffer of * their own, written with UpdateSubresource once a batch (allowed on 11.0), not into the vertex ring. * On a Windows 7 PC with a quad core most of a level's fr… |
| `RECOMP_CONTIGLOG` |  | kernel_bridge.c:715, kernel_bridge.c:814, kernel_bridge.c:833 | From the contiguous window, not the general heap: the caller is * entitled to assume (VA & 0x0FFFFFFF) \| 0x80000000 == VA, because that * is how a driver converts between the address it holds and the one it * hands the hardware. See xbox_ContiguousAlloc. |
| `RECOMP_CONTIG_FIRSTFIT` |  | xbox_memory_layout.c:3187 | (2.0.1) the smallest free block that holds it (best fit), not the first: sound streams take 20 KB and 36 KB packets * by turns, and first fit cut 20 KB out of each freed 36 KB, leaving 16 KB pieces nothing could use -- after hours of * play megabytes free in… |
| `RECOMP_CONTIG_LOG` |  | xbox_memory_layout.c:3297 |  |
| `RECOMP_CONTIG_NOREUSE` |  | xbox_memory_layout.c:3173 |  |
| `RECOMP_CONTIG_ROUND` |  | xbox_memory_layout.c:3255 | (testing) the sound packets at one size: the game's sound |
| `RECOMP_CONTIG_STRICTREST` |  | xbox_memory_layout.c:3282 | (2.0.1) the window full: a block freed less than the rest time ago rather than none. A level's end frees its * sound and texture blocks and the next screen asks again within the rest, so each level grew the window by its * own, until it was full and a stream'… |
| `RECOMP_CONTIG_TESTFILL` |  | xbox_memory_layout.c:3262, xbox_memory_layout.c:3262 | { /* testing: RECOMP_CONTIG_TESTFILL=KB -- that much of the window taken once the level is up (the screen's first * 6 = play, by a caller's word: xbox_contig_testfill_now), as a long session would have it |
| `RECOMP_CPU_LOCK` |  | kernel_hal.c:185 |  |
| `RECOMP_CS_MODE` |  | kernel_rtl.c:253 |  |
| `RECOMP_CS_TRACE_CRT` |  | kernel_rtl.c:417 |  |
| `RECOMP_CS_WATCH` |  | kernel_rtl.c:438 |  |
| `RECOMP_CULL_FLIP` |  | nv2a_sw3d.inc:2170 |  |
| `RECOMP_D3D_IDLE_EVENT` |  | twotowers_host.h:420, twotowers_host.h:420, kernel_bridge.c:2344 |  |
| `RECOMP_D3D_SPLIT` |  | nv2a_d3d11.inc:205 |  |
| `RECOMP_DELAY_STATS` |  | kernel_bridge.c:1755 | Looked up once: this bridge runs millions of times a second when a * title yields in a loop, and getenv() scans the environment under a * CRT lock every time it is called. |
| `RECOMP_DELAY_TRACE` |  | kernel_thread.c:457 |  |
| `RECOMP_DIAG_BATCH` |  | nv2a_sw3d.inc:2500 |  |
| `RECOMP_DPI_UNAWARE` |  | fb_present.c:678 |  |
| `RECOMP_DSP_ACK` |  | twotowers_host.h:449, twotowers_host.h:456, twotowers_host.h:457 (+1) | DirectSound's effect-image download (0x0012C0FF) posts command 3 in the * DSP scratch block and spins until the DSP clears it; the DSP is a stub * here, so the runtime completes that word for it. |
| `RECOMP_FB_CPU_SHOW` |  | fb_present.c:1383 |  |
| `RECOMP_FB_DUMP` |  | nv2a_d3d11.inc:3804, nv2a_gl.inc:3890, nv2a_pb_exec.c:559 (+4) | Frame dumps read the GPU's picture back into guest memory; only on * the frames the dumper will look at (a readback every frame halves the * frame rate). |
| `RECOMP_FB_VA` |  | fb_present.c:115, fb_present.c:143, fb_present.c:918 (+1) | RECOMP_FB_VA pins the window to one guest address instead of following * whichever surface is being drawn into. A black window cannot distinguish * "the read path is broken" from "the title rendered black", and pointing * it at memory known to have content se… |
| `RECOMP_FB_WINDOW` |  | twotowers_host.h:256, twotowers_host.h:257, fb_present.c:842 (+2) |  |
| `RECOMP_FB_WINDOW_DUMP_EVERY` |  | nv2a_d3d11.inc:3807, nv2a_gl.inc:3893, fb_present.c:809 (+1) | RECOMP_FB_WINDOW_DUMP_EVERY=&lt;frames&gt; dumps repeatedly instead. * This window follows the address AvSetDisplayMode gave, which is * what the CRTC scans and therefore what a person sees; the * pushbuffer executor's own dump follows its draw surface. With * doub… |
| `RECOMP_FIND_NAN` |  | nv2a_pb_exec.c:3040 |  |
| `RECOMP_FIND_QUAD` |  | nv2a_pb_exec.c:3046 |  |
| `RECOMP_FIXEDBASE` |  | xbox_memory_layout.c:1967 | (2.0.3) The guest's fixed views -- RAM mirrors, the contiguous window and the memory above it, the device * apertures -- sit at the base + their Xbox address. Where the base landed (0x10000000 on Windows 10 and 11), * Windows 7 has its own system DLLs and oth… |
| `RECOMP_FMV_DUMP` |  | video_pump.c:140, video_pump.c:143 | A couple of frames to disc as evidence that real pixels were * drawn -- two of them, far enough apart to show the picture moving * rather than one still held for the duration. |
| `RECOMP_FMV_HOST` |  | kernel_bridge.c:3276 | a bring-up where that does not exist yet, the video the game just asked * for can still be shown. The trigger is the title opening the file, so * this plays when the game decides to play it, not on a timer, and it * plays the file the game chose. * * Off unle… |
| `RECOMP_FORCE_RETURN` |  | xbox_memory_layout.c:1841 |  |
| `RECOMP_FRAME_CAP` |  | nv2a_pb_exec.c:2222 | static int force = -1; /* testing: RECOMP_FRAME_CAP=&lt;n&gt; |
| `RECOMP_FS_BACK_EXCLUSIVE` |  | fb_present.c:560 | (exclusive taken again the same way left the films slow, a playtest log: borderless kept for the session. * RECOMP_FS_BACK_EXCLUSIVE: exclusive again 700 ms later, as before) |
| `RECOMP_FS_RES` |  | twotowers_host.h:275, twotowers_host.h:276, gfx_menu.c:250 |  |
| `RECOMP_FULLSCREEN` |  | twotowers_host.h:271, twotowers_host.h:273, fb_present.c:740 (+8) |  |
| `RECOMP_FX_MAX` |  | twotowers_manual.c:2323 |  |
| `RECOMP_GFXMENU_OPEN_AT` |  | gfx_menu.c:686 | { /* testing: RECOMP_GFXMENU_OPEN_AT=ms (from the first pad read) opens it on page RECOMP_GFXMENU_PAGE |
| `RECOMP_GFXMENU_PAGE` |  | gfx_menu.c:687, gfx_menu.c:687 | { /* testing: RECOMP_GFXMENU_OPEN_AT=ms (from the first pad read) opens it on page RECOMP_GFXMENU_PAGE |
| `RECOMP_GLES` |  | fb_present.c:1219, fb_present.c:1219 | (testing the Android path) |
| `RECOMP_GL_CHECK` |  | nv2a_gl.inc:3374 |  |
| `RECOMP_GL_FBOSTAT` |  | nv2a_gl.inc:264, nv2a_gl.inc:303 |  |
| `RECOMP_GL_FP16` |  | nv2a_gl.inc:2862 | { /* (2.1, a phone's GPU) half precision for the combiners' colour arithmetic -- twice the rate on Adreno / Mali, fewer * registers -- and full precision kept for the texture coordinates, fog depth and the constants (sscale can be a * texture's size). RECOMP_… |
| `RECOMP_GL_NOTEXMEMO` |  | nv2a_gl.inc:1099 |  |
| `RECOMP_GL_OLDPACK` |  | nv2a_gl.inc:2727 |  |
| `RECOMP_GL_OLDTEXCHECK` |  | nv2a_gl.inc:3987 | { /* the swizzled textures' check tick (nv2a_sw3d.inc texc_epoch), as the Direct3D 11 renderer's: every 16 ms. * (Never advanced here before: every texture was checked again on every run of commands -- several a frame -- * the largest part of the drawing thre… |
| `RECOMP_GL_OLDWALK` |  | nv2a_gl.inc:3374 |  |
| `RECOMP_GL_PERSIST` |  | nv2a_gl.inc:1781, nv2a_gl.inc:1781 |  |
| `RECOMP_GL_RINGTEST` |  | nv2a_gl.inc:508 |  |
| `RECOMP_GL_SYNC_COMPILE` |  | nv2a_gl.inc:1798 |  |
| `RECOMP_GPU_CULLFLIP` |  | nv2a_d3d11.inc:1186, nv2a_gl.inc:1976 | Window y grows down in both, so "clockwise" means the same thing * to the NV2A and to D3D's rasteriser. |
| `RECOMP_GPU_DISCARD` |  | nv2a_d3d11.inc:1441 | wined3d maps NO_OVERWRITE slowly |
| `RECOMP_GPU_MARK` |  | nv2a_d3d11.inc:3179 |  |
| `RECOMP_GPU_NOCULL` |  | nv2a_d3d11.inc:1172, nv2a_gl.inc:1967 |  |
| `RECOMP_GPU_NOZCLIP` |  | nv2a_d3d11.inc:1187, nv2a_gl.inc:1981 | NV2A clips z at SET_CLIP_MIN/MAX |
| `RECOMP_GPU_NO_PIPECACHE` |  | nv2a_d3d11.inc:1061 |  |
| `RECOMP_GPU_NULL` |  | nv2a_d3d11.inc:2983, nv2a_d3d11.inc:3108, nv2a_d3d11.inc:3164 (+2) | static int nul = -1; /* RECOMP_GPU_NULL: measure the CPU side alone |
| `RECOMP_GPU_SKIP` |  | nv2a_d3d11.inc:2961, nv2a_gl.inc:3378 |  |
| `RECOMP_GPU_SPLIT_VI` |  | nv2a_d3d11.inc:2302, nv2a_d3d11.inc:2982 |  |
| `RECOMP_GPU_SYNC` |  | nv2a_pb_scan.c:474 | (1.9.5) OpenGL too: its context is made current by the first * thread that draws (gpu_init), which is then the render thread |
| `RECOMP_GPU_TRUEGET` |  | nv2a_pb_scan.c:359 |  |
| `RECOMP_GPU_ZFORMAT` |  | nv2a_d3d11.inc:1779, nv2a_gl.inc:2038 | Window z goes to D3D depth as z / zmax, and the D3D rasteriser * clips 0 &lt;= z &lt;= w exactly where the NV2A clips at SET_CLIP_MIN/MAX * (the title sets 0 and the depth format's maximum). |
| `RECOMP_GUEST_AFFINITY` |  | kernel_bridge.c:529, kernel_bridge.c:2803, kernel_thread.c:121 (+1) | It calls the title's ISR: guest code, so it lives on the guest core. |
| `RECOMP_HUDOWNLOG` |  | nv2a_pb_exec.c:2058 | s_own_cur ^= 1; s_own_nb[s_own_cur] = 0; /* (hud_own_piece: this frame's become the last frame's) |
| `RECOMP_HUD_ANCHOR` |  | twotowers_host.h:326, gfx_menu.c:332 |  |
| `RECOMP_HUD_STRETCH` |  | nv2a_d3d11.inc:2981, nv2a_d3d11.inc:3037, nv2a_gl.inc:3485 |  |
| `RECOMP_HWVP_DENY` |  | nv2a_d3d11_vp.inc:395 |  |
| `RECOMP_HW_PS` |  | nv2a_d3d11_ps.inc:292, nv2a_gl.inc:2991 |  |
| `RECOMP_HW_PS_SYNC` |  | nv2a_d3d11_ps.inc:267 |  |
| `RECOMP_HW_VP` |  | twotowers_host.h:388, twotowers_host.h:391, nv2a_d3d11.inc:1384 (+2) |  |
| `RECOMP_HW_VP_SYNC` |  | nv2a_d3d11_vp.inc:354 |  |
| `RECOMP_INLINE_LOG` |  | nv2a_pb_exec.c:2312 |  |
| `RECOMP_INPUT_DIAG` |  | usb_gamepad.c:321 |  |
| `RECOMP_IO_TRACE` |  | kernel_bridge.c:9557 |  |
| `RECOMP_IRQL_TRACE` |  | kernel_hal.c:319 | RECOMP_IRQL_TRACE prints the first few transitions. The pairing is what * matters: a raise to 2 followed by a lower from 2 nets out, and a lower * whose old level is not the level the raise set is a calling-convention * bug upstream of here, not a title doing… |
| `RECOMP_KB_LAYOUT` |  | twotowers_host.h:431, twotowers_host.h:434, input_bind.c:112 (+1) |  |
| `RECOMP_KERNEL_LOG_BUDGET` |  | kernel_bridge.c:398 |  |
| `RECOMP_KERNEL_WATCH` |  | kernel_bridge.c:9437 |  |
| `RECOMP_KERNEL_WATCH_ALL` |  | kernel_bridge.c:9593 | Reporting only on change misses the case that matters most: a value * that was already wrong before the first call sampled it. Printing * every sample under RECOMP_KERNEL_WATCH_ALL shows when it changed * even if no single bridge did it. |
| `RECOMP_KEYBOARD` |  | twotowers_host.h:422, twotowers_host.h:423, xinput_device.c:1143 (+1) |  |
| `RECOMP_KEY_SCRIPT` |  | fb_present.c:980 |  |
| `RECOMP_KEY_SCRIPT_ARM` |  | fb_present.c:976, fb_present.c:983 | (testing: times from the game's mark) |
| `RECOMP_KEY_TRACE` |  | fb_present.c:509, fb_present.c:1330 | The obvious diagnostic -- sampling which keys are held, once a * second, from the input path -- cannot tell a key that was never * pressed from one that was tapped: a 100 ms press is caught about * one time in ten. That ambiguity is expensive when the only wa… |
| `RECOMP_MB_DBG` |  | nv2a_d3d11.inc:2849 | static int dbg = -1; /* testing: RECOMP_MB_DBG=1 -- why unchanged draws did not join |
| `RECOMP_MENU_FILL` |  | twotowers_host.h:327, gfx_menu.c:332 |  |
| `RECOMP_METHOD_HIST` |  | nv2a_pb_exec.c:2299, nv2a_pb_exec.c:2417 |  |
| `RECOMP_MIPMAPS` |  | twotowers_host.h:311, twotowers_host.h:312, nv2a_d3d11.inc:274 (+2) |  |
| `RECOMP_MOVEBASE` |  | xbox_memory_layout.c:1972 | (RECOMP_MOVEBASE: moved anyway, to test) |
| `RECOMP_MOVIE_FILL` |  | twotowers_host.h:327, gfx_menu.c:332 |  |
| `RECOMP_NOHIGHMEM` |  | xbox_memory_layout.c:2471 | (2.0.3) The memory above the window (XBOX_CONTIG_HIGH_BASE): plain * zeroed pages, no alias. RECOMP_NOHIGHMEM: not mapped (as before). |
| `RECOMP_NOSPLITVP` |  | nv2a_pb_exec.c:2606 |  |
| `RECOMP_NO_3D` |  | nv2a_pb_exec.c:1471 | A batch the title runs through a vertex program, or object-space * geometry under the fixed-function transform: the 3D path. Screen-space * batches under fixed function keep the original 2D path. |
| `RECOMP_NO_APU_IRQ` |  | kernel_bridge.c:2279 | On by default again now that the guest sees its IRQL (kernel_hal.c, * irql_mirror); RECOMP_NO_APU_IRQ turns it off. |
| `RECOMP_NO_FPS_LOG` |  | nv2a_pb_exec.c:2686 |  |
| `RECOMP_NO_FS_REFRESH` |  | fb_present.c:579 | (1.9.8) coming back in full screen, the films played slowly until the full-screen kind was changed and changed * back (F10, a playtest): done here a moment after coming back. RECOMP_NO_FS_REFRESH: off |
| `RECOMP_NO_HR` |  | kernel_thread.c:188, kernel_thread.c:294 | if (t &gt; 200000) /* long waits: precision does not matter, plain sleep |
| `RECOMP_NO_JSDEV` |  | xinput_device.c:516 |  |
| `RECOMP_NO_MERGE` |  | nv2a_d3d11.inc:2835 |  |
| `RECOMP_NO_SDL_PADS` |  | xinput_device.c:308, xinput_device.c:324 |  |
| `RECOMP_NO_TEARING` |  | nv2a_d3d11.inc:3879 |  |
| `RECOMP_NPCSHEET_OFF` |  | nv2a_sw3d.inc:1831 |  |
| `RECOMP_NV2A_TRACE` |  | xbox_memory_layout.c:1141, xbox_memory_layout.c:2509 | The pushbuffer survey rides on the same poll, so either * variable arms it. |
| `RECOMP_OPT_FAST_CORES` |  | twotowers_host.h:350, twotowers_host.h:350 | (Android) fast cores only: on unless turned off |
| `RECOMP_OPT_STICK_DEADZONE` |  | gfx_menu.c:354 |  |
| `RECOMP_PADLOG` |  | xinput_device.c:462 | testing: what each pad gives, as it changes |
| `RECOMP_PAD_GAMETIME` |  | xinput_device.c:1306 |  |
| `RECOMP_PAD_PRESS` |  | usb_gamepad.c:253 |  |
| `RECOMP_PAD_PRESS_AFTER` |  | usb_gamepad.c:283 | RECOMP_PAD_PRESS_AFTER=&lt;ms&gt;: start pulsing only after this long. |
| `RECOMP_PAD_SCRIPT` |  | net.c:924, xinput_device.c:1316, xinput_device.c:1551 (+1) | (tests: the next start's own presses) |
| `RECOMP_PAD_SCRIPT_RAW` |  | xinput_device.c:1530, xinput_device.c:1599, xinput_device.c:1614 | (testing: a pad at rest) |
| `RECOMP_PB_EXEC` |  | twotowers_host.h:404, twotowers_host.h:404, nv2a_pb_scan.c:177 (+3) | Execute the NV2A pushbuffer: D3D's kickoff waits for the GPU-time * semaphore the executor writes back (see nv2a_pb_exec.c 0x1D70). |
| `RECOMP_PB_EXEC_VERBOSE` |  | kernel_bridge.c:2359, nv2a_pb_exec.c:1594, nv2a_pb_exec.c:2452 (+4) | Bring-up: the first parameters each surface method carries. A wrong * pitch or clip is indistinguishable from a method never arriving unless * the values are visible. |
| `RECOMP_PB_FLOW` |  | nv2a_pb_scan.c:185, nv2a_pb_scan.c:217, nv2a_pb_scan.c:284 (+1) | end &lt; start: the ring wrapped. Walk from start until the JUMP back to * the ring's beginning, follow it, and stop at end. (Bounding the walk * by the highest PUT ever seen missed whatever D3D wrote between that * PUT and its wrap jump -- a semaphore release a… |
| `RECOMP_PB_INVENTORY` |  | nv2a_pb_scan.c:620 | (1.9.3) the method inventory (a bring-up report) only when surveying * or asked for: executing, it cost a table update per command |
| `RECOMP_PB_NO_RAW` |  | nv2a_pb_scan.c:650 |  |
| `RECOMP_PB_RANGE` |  | twotowers_host.h:411, twotowers_host.h:417, twotowers_host.h:418 (+1) | (split screen, The128ReBits) split screen on (TT_SPLIT=2..4): 6 MB frame pushbuffers unless TT_SPLIT_PBMB says |
| `RECOMP_PB_SCAN` |  | nv2a_pb_scan.c:156, nv2a_pb_scan.c:178, nv2a_pb_scan.c:620 (+2) | (1.9.3) the method inventory (a bring-up report) only when surveying * or asked for: executing, it cost a table update per command |
| `RECOMP_PB_UNHANDLED_ALL` |  | nv2a_pb_exec.c:3111 | seconds, is not worth a better algorithm. * * RECOMP_PB_UNHANDLED_ALL lists every one instead. Ten is the right * default -- the tail is a long list of state registers nobody needs to * read -- but when a title stops and the question is which method it * stop… |
| `RECOMP_PEEK` |  | nv2a_pb_exec.c:2971, xbox_memory_layout.c:1672 |  |
| `RECOMP_PEEK_CHAIN` |  | nv2a_pb_exec.c:3002 |  |
| `RECOMP_PERFRT` |  | nv2a_sw3d.inc:47 | (1.9.5) only when asked (RECOMP_PERFRT=1): reading the processor's clock * a dozen times a draw, and twice for every constant upload, was a few * percent of the render thread's time on its own |
| `RECOMP_PIXWATCH` |  | nv2a_pb_exec.c:633, nv2a_sw3d.inc:2086 |  |
| `RECOMP_POKE` |  | xbox_memory_layout.c:539 |  |
| `RECOMP_PRESENT_DUMP` |  | nv2a_d3d11.inc:4048, nv2a_gl.inc:3968 | RECOMP_PRESENT_DUMP=prefix: every 300th presented frame as a * BMP of the window's back buffer (testing the final picture). |
| `RECOMP_PRESENT_DUMP_EVERY` |  | nv2a_d3d11.inc:4051, nv2a_gl.inc:3969 |  |
| `RECOMP_PRESENT_STRETCH` |  | twotowers_host.h:318, twotowers_host.h:319, nv2a_d3d11.inc:3984 (+3) | if (tn.QuadPart - tq.QuadPart &gt;= tf.QuadPart / 60) { s_texc_frame++; tq = tn; } /* (1.9.5: 16 ms, was 8) |
| `RECOMP_PROFILE` |  | main.c:982, twotowers_host.h:499, twotowers_host.h:500 |  |
| `RECOMP_PSSRC` |  | nv2a_gl.inc:3022 |  |
| `RECOMP_RASTER_MIN` |  | nv2a_sw3d.inc:2385, nv2a_sw3d.inc:2385 |  |
| `RECOMP_RASTER_TEST` |  | nv2a_pb_exec.c:720 | window. RECOMP_RASTER_TEST draws one known triangle into the surface * just cleared, so a visible triangle rules out the first two and leaves * only the third. On Wreckless it is the third: attribute 0 decodes * correctly (float, size 2, stride 16) and the bu… |
| `RECOMP_RASTER_THREADS` |  | nv2a_sw3d.inc:2367 |  |
| `RECOMP_RAW_VERTS` |  | nv2a_d3d11.inc:2934 |  |
| `RECOMP_RENDERER` |  | dlss5.inc:71, twotowers_host.h:393, twotowers_host.h:396 (+4) |  |
| `RECOMP_RENDER_SCALE` |  | twotowers_host.h:307, twotowers_host.h:308, nv2a_d3d11.inc:1364 (+2) | (a number with a fraction: 4.5 is 2160 lines, 3840 x 2160 at 16:9) |
| `RECOMP_REPLAY` |  | main.c:517, main.c:1315, main.c:1318 |  |
| `RECOMP_REPLAY_CLEARZ` |  | nv2a_pb_exec.c:3252 |  |
| `RECOMP_REPLAY_REPEAT` |  | nv2a_pb_exec.c:3258 |  |
| `RECOMP_REPLAY_SBMP` |  | nv2a_pb_exec.c:3338, nv2a_pb_exec.c:3339 |  |
| `RECOMP_REPLAY_STOP` |  | nv2a_pb_exec.c:3239 |  |
| `RECOMP_REPLAY_TRACE` |  | nv2a_pb_exec.c:3282 |  |
| `RECOMP_REPLAY_ZBMP` |  | nv2a_pb_exec.c:3294, nv2a_pb_exec.c:3304, nv2a_pb_exec.c:3332 (+1) |  |
| `RECOMP_REPLAY_ZETA` |  | nv2a_pb_exec.c:3251, nv2a_pb_exec.c:3251 |  |
| `RECOMP_RS_NOSCREENCAP` |  | nv2a_gl.inc:340 |  |
| `RECOMP_SATURATION` |  | twotowers_host.h:323, gfx_menu.c:330 |  |
| `RECOMP_SEM_TRACE` |  | twotowers_manual.c:665, nv2a_pb_exec.c:2643, nv2a_pb_exec.c:2652 | case 0x1D6C: /* NV097_SET_SEMAPHORE_OFFSET |
| `RECOMP_SHADER_CACHE` |  | d3dcompile_dyn.h:61 | static int state; /* 0 not tried, 1 ready, -1 off |
| `RECOMP_SHADOW_R` |  | nv2a_d3d11.inc:1666, nv2a_gl.inc:3247 | testing: the radius (0: as the game draws them) |
| `RECOMP_SHARPEN` |  | twotowers_host.h:322, gfx_menu.c:330 |  |
| `RECOMP_SHEETLOG` |  | nv2a_d3d11.inc:1860, nv2a_d3d11.inc:1892, nv2a_d3d11.inc:2016 (+5) |  |
| `RECOMP_SHEET_NOBASE` |  | nv2a_d3d11.inc:2002, nv2a_gl.inc:2218 | (2.0.5) the game's sheet is not only the shine: its transparency is light itself (the program: skin x * light 1 + 2 x light 2 x the sheet's alpha; in a level most of a hero's light comes that way, the shared * sheet about half everywhere). A sheet of one's ow… |
| `RECOMP_SHEET_OLD` |  | nv2a_sw3d.inc:886 |  |
| `RECOMP_SPIN_YIELD` |  | kernel_thread.c:489 |  |
| `RECOMP_SPLITVP_LOG` |  | nv2a_d3d11.inc:1745, nv2a_pb_exec.c:2612 |  |
| `RECOMP_STAGES_ALWAYS` |  | nv2a_d3d11.inc:2090, nv2a_sw3d.inc:2634 |  |
| `RECOMP_STAGE_MODES` |  | nv2a_d3d11.inc:1931 |  |
| `RECOMP_STICK_DEADZONE` |  | twotowers_host.h:188, twotowers_host.h:426, twotowers_host.h:429 (+1) |  |
| `RECOMP_SURF_LOG` |  | nv2a_d3d11.inc:655, nv2a_d3d11.inc:1949, nv2a_gl.inc:956 (+1) | if (!depth) s-&gt;rtv1 = s-&gt;rtv; /* (the plain texture's view; another when multisampled) |
| `RECOMP_SURF_LOG2` |  | nv2a_d3d11.inc:1818 | testing: where the old choice (by binding) differs |
| `RECOMP_SURF_OLDWR` |  | nv2a_d3d11.inc:1806 | Which was last WRITTEN, not last bound: a pass that binds this memory * as its zeta with depth writes off (or as a colour target it then only * clears the depth of) leaves what the memory holds alone. Choosing by * binding sampled the wrong one of the two: th… |
| `RECOMP_SURF_SYNC_RUN` |  | nv2a_d3d11.inc:695 |  |
| `RECOMP_TEST_ALTTAB` |  | fb_present.c:754, fb_present.c:754 |  |
| `RECOMP_TEXCAT_DYN` |  | nv2a_sw3d.inc:1169 |  |
| `RECOMP_TEX_CHECK_KICK` |  | nv2a_sw3d.inc:801 |  |
| `RECOMP_TEX_DUMP` |  | twotowers_host.h:490, twotowers_host.h:496, twotowers_host.h:567 (+2) |  |
| `RECOMP_TEX_DUMP_ALL` |  | nv2a_sw3d.inc:999 |  |
| `RECOMP_TEX_DUMP_BMP` |  | nv2a_sw3d.inc:1030 |  |
| `RECOMP_TEX_DUMP_EVERY` |  | nv2a_pb_exec.c:388 |  |
| `RECOMP_TEX_DUMP_FLAT` |  | nv2a_sw3d.inc:1016 |  |
| `RECOMP_TEX_NO_MEMO` |  | nv2a_d3d11.inc:825 |  |
| `RECOMP_TEX_REDEC_KEEP` |  | nv2a_sw3d.inc:1459 | (1.9.8) decoded again soon after the last time (a movie's frames, a picture the game keeps rewriting) counts; again * after a while (a menu's or a level's file loaded again into the same memory) starts the count over. Counted * forever, the menus' fonts and p… |
| `RECOMP_TEX_SLOWDEC` |  | nv2a_sw3d.inc:1483 |  |
| `RECOMP_TEX_STATE` |  | nv2a_pb_exec.c:3094 |  |
| `RECOMP_TEX_STATS` |  | nv2a_d3d11.inc:828 |  |
| `RECOMP_TEX_VERIFY` |  | nv2a_sw3d.inc:1483 |  |
| `RECOMP_TIMER_SLEEP` |  | kernel_bridge.c:2705 |  |
| `RECOMP_TRACE_ARGS` |  | recomp_trace.c:163, recomp_trace.c:165 | The stack arguments too, when asked. Registers alone do not say which * argument arrived null, and for a function with a long argument list, * counting pushes back from the call site is guesswork. |
| `RECOMP_TRACE_BUDGET` |  | recomp_trace.c:33 |  |
| `RECOMP_TRACE_DEREF` |  | recomp_trace.c:181 | Follow the pointer arguments one level. A matrix that arrives as * NaN was copied from somewhere, and the object it came from is what * needs looking at -- the value alone says only that it is wrong. |
| `RECOMP_TRACE_PROFILE` |  | recomp_trace.c:103, recomp_trace.c:114 |  |
| `RECOMP_TRAP_NULL` |  | xbox_memory_layout.c:2039 | Note this is separate from moving the TIB off page zero, which is not * optional: with the TIB gone, address 0 reads as plain zero, so a null * check written as a load through the pointer now gets the answer it * expects whether or not the page is trapped. *… |
| `RECOMP_TSC_OFFSET` |  | kernel_hal.c:1203 | { /* testing: RECOMP_TSC_OFFSET=s -- the guest's clock starts s seconds on (a long session's clock at once) |
| `RECOMP_TSC_SCALE` |  | kernel_hal.c:1195 | static double sc = -1, after; /* (RECOMP_TSC_SCALE_AFTER=s: real time first, scaled from then on) |
| `RECOMP_TSC_SCALE_AFTER` |  | kernel_hal.c:1195 | static double sc = -1, after; /* (RECOMP_TSC_SCALE_AFTER=s: real time first, scaled from then on) |
| `RECOMP_ULTRA_ADDCLEAR` |  | nv2a_ultra.inc:443 | { /* (paired again: one looked at before may be one of these). (2.0.1) Only those: the ones not paired before (none) and * the new hashes are looked at again; the pictures paired already keep their pair. A language pairs its fonts again * with each file of th… |
| `RECOMP_ULTRA_ALPHA_OLD` |  | nv2a_ultra.inc:200 |  |
| `RECOMP_ULTRA_BUILDER` |  | twotowers_host.h:280, twotowers_host.h:287, nv2a_ultra.inc:388 | (1.9: the GLOS69 pack made ready when Ultra textures are turned on in the game) |
| `RECOMP_ULTRA_CUSTOM_NOWATCH` |  | nv2a_ultra.inc:654 |  |
| `RECOMP_ULTRA_CUSTOM_OFF` |  | nv2a_ultra.inc:653 |  |
| `RECOMP_ULTRA_FLATPARTICLES` |  | nv2a_ultra.inc:1079 | (a picture drawn in the world once -- a leaf, a spark, a glow: the game draws some of its particles flat too -- is * the world's from then on, flat or not) |
| `RECOMP_ULTRA_LOG` |  | nv2a_ultra.inc:707 |  |
| `RECOMP_ULTRA_MAXSIZE` |  | nv2a_ultra.inc:919 |  |
| `RECOMP_ULTRA_MB` |  | nv2a_ultra.inc:1053, nv2a_ultra.inc:1055 | (a phone's memory) |
| `RECOMP_ULTRA_NORETRY` |  | nv2a_sw3d.inc:1520 | (looked for once it has stood still: texc_ultra_retry) |
| `RECOMP_ULTRA_OLDALPHA2` |  | nv2a_ultra.inc:854 | (2.0.4) a game texture that is solid (the characters' skins: their alpha all 255, which their lighting and shine take as * full) gets a picture drawn solid too: a pack picture's own alpha (the GameCube's, meant for something else) made them * see-through in p… |
| `RECOMP_ULTRA_OLDCATS` |  | nv2a_ultra.inc:131 |  |
| `RECOMP_ULTRA_ROOT` |  | twotowers_host.h:279, twotowers_host.h:279, nv2a_sw3d.inc:1003 (+1) | (Ultra textures: the pack beside the game) |
| `RECOMP_ULTRA_SKIP` |  | twotowers_host.h:289, twotowers_host.h:293, nv2a_ultra.inc:822 | (Ultra textures leave the health pickup as it is: the orange pickups mod recolours it) |
| `RECOMP_ULTRA_SKY` |  | nv2a_ultra.inc:1085 |  |
| `RECOMP_ULTRA_STATELOG` |  | nv2a_d3d11.inc:863 | testing: the draw state of each pack picture's first uses |
| `RECOMP_ULTRA_UIALLTEXT` |  | nv2a_ultra.inc:130 |  |
| `RECOMP_UNIMPL_TRAP` |  | recomp_manual.c:230 |  |
| `RECOMP_UPTIME_MS` |  | win32_compat.c:1449 | { /* testing: RECOMP_UPTIME_MS=n -- the PC as if up n ms more (a Windows PC up 24.9 days has GetTickCount past 2^31) |
| `RECOMP_USB` |  | twotowers_host.h:443, twotowers_host.h:444, ohci.c:1372 | Controllers: the emulated USB host controller and pad (the game's own * XAPI driver enumerates it; host XInput pads and the keyboard feed it). |
| `RECOMP_USB_DUMP` |  | ohci.c:625, ohci.c:863 | A tick covers twenty frames, and stepping the counter by twenty means * only slots that are multiples of four are ever selected -- gcd(20,32) * is 4, so twenty-four of the thirty-two are never looked at. An * interrupt endpoint that lands in one of those is p… |
| `RECOMP_USB_HC` |  | ohci.c:1378 |  |
| `RECOMP_USB_MISS_FIRST` |  | ohci.c:1136 |  |
| `RECOMP_USB_NDP` |  | ohci.c:1379 |  |
| `RECOMP_USB_OUTLOG` |  | ohci.c:638 | testing: what the host sends the pad |
| `RECOMP_USB_PORT` |  | ohci.c:1130, ohci.c:1149 | Which port the device appears on decides which controller slot * XAPI assigns it, and a title that reads "player 1" looks at slot * 0. RECOMP_USB_PORT picks it (0..1 on this controller) so the * mapping can be found by measurement rather than assumed. |
| `RECOMP_USB_TRACE` |  | ohci.c:1376 |  |
| `RECOMP_VBLANK` |  | twotowers_host.h:401, twotowers_host.h:401, kernel_bridge.c:2201 | D3D waits on the NV2A vertical-blank interrupt; xboxrecomp only * delivers it when RECOMP_VBLANK is set. |
| `RECOMP_VPCDUMP` |  | nv2a_gl.inc:3308, nv2a_gl.inc:3308 | { /* (research, RECOMP_VPCDUMP=frame) a frame's draws: the first vertex's inputs and constants c[0..15] |
| `RECOMP_VPCSHORT` |  | nv2a_gl.inc:3309 |  |
| `RECOMP_VPSRC` |  | nv2a_gl.inc:2713 |  |
| `RECOMP_VP_DUMP` |  | nv2a_sw3d.inc:2502, nv2a_sw3d.inc:2511 |  |
| `RECOMP_VP_SLOW` |  | nv2a_sw3d.inc:2633 |  |
| `RECOMP_VRAM_LOG` |  | nv2a_d3d11.inc:3759 |  |
| `RECOMP_VSYNC` |  | twotowers_host.h:316, twotowers_host.h:317, nv2a_d3d11.inc:4083 (+2) | _putenv_s("RECOMP_AA", v); /* fxaa, msaa2, msaa4, msaa8, msaa4+fxaa, msaa8+fxaa |
| `RECOMP_VTX_DIAG` |  | nv2a_pb_exec.c:2869 |  |
| `RECOMP_VTX_THREADS` |  | nv2a_d3d11.inc:2194, nv2a_gl.inc:2397 |  |
| `RECOMP_VULKAN_SYNC` |  | nv2a_d3d11.inc:4094, d3d11_dyn.h:46 | (1.9.3) With vsync off, frames go out unlocked on Vulkan * too, through DXVK's mailbox mode (no tearing, never waits * for the display); immediate mode had left the window black * on some laptops, which is why it used to wait for the * refresh. A dxvk.conf or… |
| `RECOMP_WALK_PART` |  | xinput_device.c:1488 |  |
| `RECOMP_WATCH` |  | xbox_memory_layout.c:1607 |  |
| `RECOMP_WATCHDOG_SECS` |  | xbox_memory_layout.c:1795 |  |
| `RECOMP_WATCH_RAW` |  | xbox_memory_layout.c:1508 | RECOMP_WATCH_RAW also prints the frame unfiltered. The filtered chain * answers "who wrote this"; the raw frame answers "to what object", which * is the next question every time -- saved registers and pointer * arguments live there and look nothing like code. |
| `RECOMP_WFMO_POLL` |  | win32_compat.c:611 |  |
| `RECOMP_WIDE_SCENES` |  | twotowers_host.h:331, gfx_menu.c:334 |  |
| `RECOMP_WINDOW_SIZE` |  | twotowers_host.h:277, twotowers_host.h:278, fb_present.c:711 (+2) | Window size: RECOMP_WINDOW_SIZE=WxH, else a picture of the chosen * shape (RECOMP_ASPECT, 4:3 by default) about 960 high, kept inside * the work area. |
| `RECOMP_WINDOW_TITLE` |  | twotowers_host.h:270, fb_present.c:729, fb_present.c:729 (+4) |  |
| `RECOMP_WORKERS` |  | kernel_bridge.c:619, kernel_bridge.c:7918 | Not a mode to ship a title in -- a worker that blocks * waiting for requests never returns, and the caller never * gets control back. It is a bisecting tool: when something * only goes wrong with two guest threads running, this says so * in one run, and the a… |

