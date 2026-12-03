# Functions added by the mod (generated)

Every function this mod adds, file by file, in source order, with the comment written just above it (or on its line). For a file new in this mod that is all its functions; for a file the port already had, only the functions this mod added.
Code inside `#if 0` is skipped (versus_conquest.inc starts with an archive of rejected systems kept for reference).

## `twotowers/src/heroes.c` (23)

| Line | Function | Comment |
|---:|---|---|
| 360 | `c2k_pairs_mirror` | (C2k) players 5-8 (slots 3-6): P1's copy, then player 2's, 3's and 4's pairs (with slot 0 in place) |
| 386 | `coop_ctx_skin` | (2.1) the co-op player in place's own skin: player 2's (slot 0), or player 3's or 4's in theirs (-1: a copy of player 1's hero) |
| 688 | `heroes_ko3_mode` | The128ReBits: FFA KO uses a real prone/death motion, not Nazgul's flight. |
| 693 | `heroes_ko3` |  |
| 3663 | `figure_render` |  |
| 3664 | `figure_render_wh` |  |
| 4501 | `tt_bank_voice` | (C6V) a voice line of a streamed bank by name (the caller keeps it: malloc'd PCM, mono), and a path beside the exe |
| 4502 | `tt_c6v_file` | (C6V) a voice line of a streamed bank by name (the caller keeps it: malloc'd PCM, mono), and a path beside the exe |
| 4995 | `cqx_wants_rohan` | (CQX) Amon Hen's Conquest from scratch: its Rohan soldiers need the rohanwarrior hero's model in the level. Player 1's * own when he plays him; else added in player 3's place (Conquest has no player 3 there) |
| 5002 | `tt_cqx_rohan_weapon` | (C34W) the rohanwarrior hero's sword: model, texture |
| 5008 | `tt_cqx_skin_keys` |  |
| 5015 | `vsx_decide` |  |
| 5053 | `vsx_put` |  |
| 5064 | `vsx_adds` | players 3 and 4's own heroes into the rebuild: each on his own skeleton with his own moves (as player 2's), his weapons * and his ranged weapon |
| 5086 | `vsx_sub` |  |
| 5097 | `yard_on` |  |
| 6155 | `vsx_apply` | (v2) players 3 and 4's own heroes: their pairs (the hero's record's keys as they are now -&gt; theirs) for their twins, and * their resources named on a list (only what a list names gets loaded, coop_pairs_apply). The hero's list has room on no * level, but hold… |
| 6230 | `tt_heroes_vsx` | players 3 and 4 (j 0, 1): how they look this level (s_vsx_how); their own: his name and pairs |
| 6237 | `tt_cq_party_resources` |  |
| 9131 | `fig_portrait` | (U203) a portrait for a hero with no picture of his own: his model drawn (figure_render_wh, 256 x 512, the bind pose * with the arms lowered, a quarter turn) and his head and shoulders cut from it, on the grid's dark panel with a soft * light behind; out 64 x… |
| 9188 | `tt_vs_portrait_pixels` |  |
| 9235 | `dxt5_decode` | (The128ReBits v2, block 7) an arena's picture for the Versus menu's map selector (options.c, vg_atex): 64 x 64, * swizzled 32-bit, opaque. The player's own versus\arenas\&lt;level&gt;.bmp (24/32-bit) first; else the game's own art: the * level select's coloured med… |
| 9257 | `tt_vs_arena_pixels` |  |

## `twotowers/src/lang.c` (5)

| Line | Function | Comment |
|---:|---|---|
| 420 | `tt_mode_cmp` | #include "mode_i18n.h" /* (C36L) |
| 422 | `tt_mode_i18n_get` | (C36L) the German/Italian/French text for an English mode text, or NULL (TT_VS_OLDC36L=1: off) |
| 435 | `tt_vs_mode_label` | Built-in labels for screens that can run without an installed language pack. |
| 444 | `tt_mode_text` |  |
| 451 | `tt_mode_fallback` |  |

## `twotowers/src/main.c` (1)

| Line | Function | Comment |
|---:|---|---|
| 302 | `tt_env_old_c3c` | (C3c) options.c, versus.c |

## `twotowers/src/menus.c` (6)

| Line | Function | Comment |
|---:|---|---|
| 57 | `mm_sv_on` | (B22) Survival, its own mode under Versus: Exit moves down to item 7. TT_VS_OLD22=1 (or OLD21/OLD20, OLD19): not there |
| 60 | `mm_cq_on` | (B28) Conquest, its own mode under Survival: Exit moves down to item 8. TT_VS_OLD28=1: not there |
| 379 | `mm_ostep` | (B28) |
| 548 | `tt_mm_colors_pre` |  |
| 1706 | `vs_bots_on` | static int s_vs_bots_shown; /* (the level the note shows; 0 none) |
| 1805 | `vs_end_pad` | (The128ReBits v2, B10b) the results' buttons (twotowers_manual.c, versus_end10.inc): A Rematch, X Swap sides, B Change heroes * from any pad; while the buttons show, A, B and X do nothing else (no blows at the end) |

## `twotowers/src/options.c` (117)

| Line | Function | Comment |
|---:|---|---|
| 395 | `vs_b22` | volatile int tt_sv_menu_on; /* (B22) the menu screen opened from the main menu's Survival: Survival only |
| 396 | `vs_svm` | volatile int tt_sv_menu_on; /* (B22) the menu screen opened from the main menu's Survival: Survival only |
| 399 | `vs_cqm` | (B28) Conquest, its own item in the main menu: the same menu screen, mode 3 only (the Deeping Wall). TT_VS_OLD28=1: not there |
| 470 | `tt_vs_hero_title_of` | (B10a) a hero's title by its key, for the HUD's names; NULL: not in the list |
| 484 | `vs_old21` |  |
| 485 | `vs_sv_start_name` |  |
| 486 | `vs_old20` |  |
| 487 | `tt_vs_sv_solo` |  |
| 488 | `tt_vs_sv_start` |  |
| 503 | `vs44_cqclassic` | (B19) Survival: the arenas with the level's own orcs (tt_vs_enemies_on) |
| 508 | `vs_cqxm_on` | (CQXM) Army size for non-classic Conquest. |
| 516 | `vs42_menu_on` |  |
| 525 | `vs44_menu_diff` |  |
| 530 | `vs42_load` |  |
| 541 | `tt_vs_mode_diff42` |  |
| 546 | `vs42_change` |  |
| 556 | `vs42_diff_text` |  |
| 565 | `vs42_decimal` |  |
| 576 | `vs42_accept_record` |  |
| 587 | `vs42_read_record` |  |
| 624 | `vs_u203m` | (U203M) the new maps: Conquest on Amon Hen, Survival on Westfold |
| 625 | `vs_arena_surv` | static int vs_u203m(void) { return getenv("TT_VS_OLDU203M") == NULL; } /* (U203M) the new maps: Conquest on Amon Hen, Survival on Westfold |
| 627 | `vs_arena_cq` | (B28) Conquest: the Deeping Wall (17TOP1), the one with its armies tried (B27) |
| 633 | `vs_arena_mode` |  |
| 635 | `vs_old19` | (B19) rollback: no Survival |
| 636 | `vs_mode_open` | (B22: Survival from the main menu, the Versus menu without it) |
| 641 | `vs_b7_on` | (The128ReBits v2, block 7) the map selector: Random, an arena of the mode drawn at the start ([Versus] arena_random=1), * and the arenas' pictures (vg_draw_gallery). TT_VS_OLD7=1: the arena row as before (the name only, no Random) |
| 648 | `vs_ctrl_load` |  |
| 659 | `vs_ctrl_change` |  |
| 671 | `vs_cpu_base` | a side's control in the match: 0 a person, 1-4 the CPU's level. Only in a match started from the Versus menu (or with the * test switches TT_VS_CPU1..4) |
| 689 | `tt_vs_cpu` | (The128ReBits v2, B10b) the pause's bot level (menus.c: X, the J key, or a click on the note's third line): every CPU player * of this match at that level from now on (tt_vs_cpu is read every frame), and the Versus menu's controls set to it when it * opens ag… |
| 691 | `tt_vs_bots_level` |  |
| 692 | `tt_vs_bots_cycle` |  |
| 700 | `tt_vs_ctrl_name` | volatile int tt_vs_after_match; /* (B10b) the results' choice: 1 Change heroes, 2 Swap sides (twotowers_manual.c) |
| 711 | `vs_b13_on` | (B20: out of the row; TT_VS_4V4=1 brings it back) |
| 719 | `vs_b8_on` |  |
| 720 | `vs_hvv_open` |  |
| 722 | `vs_format_load` |  |
| 732 | `vs_format_cur` | if (s_vs_format == VS_4V4 && !vs_b13_on()) s_vs_format = 1; /* (B13: TT_VS_OLD13, 2 vs 2) |
| 733 | `vs_format_change` |  |
| 745 | `tt_vs_cq_party` |  |
| 756 | `tt_vs_cqx_menu_size` | (CQX) Amon Hen's Conquest from scratch: each army's size, 10 or 15 a side (the ini's [Versus] cqsize; the Versus menu's * "Army" item sets it; TT_VS_CQSIZE overrides) |
| 763 | `tt_vs_cqx_menu_set` |  |
| 769 | `tt_vs_n` |  |
| 778 | `tt_vs_teams` | return s_vs_format == 0 ? 2 : s_vs_format == 2 ? 3 : s_vs_format == VS_4V4 ? 8 : 4; /* (B13: 4 vs 4, eight) |
| 786 | `tt_vs_sv_side` | (B21) Survival's side by P1's hero: 0 the Free Peoples, 1 Isengard's, 2 Mordor's; TT_VS_SVSIDE; TT_VS_OLD21=1: 0 |
| 795 | `vs_villain_name` |  |
| 796 | `tt_cq_player_villain` |  |
| 800 | `tt_vs_hvv` |  |
| 809 | `tt_vs_side_name` | the side's name for the score: team 0 player 1's, team 1 player 2's (HEROES or VILLAINS); NULL: not Heroes vs Villains, * or both the same side (a test run so set) |
| 818 | `tt_vs_camera_mode` |  |
| 869 | `tt_vs_team_mode` | (C1) 2.0.1's Team Deathmatch: our 2 vs 2, Heroes vs Villains, 4 vs 4 |
| 870 | `tt_vs_ffa_mode` | (C1) 2.0.1's Free-for-all: our Free for all 3 / 4 |
| 871 | `tt_vs_ffa_players` | int tt_vs_ffa_mode(void) { int f = s_vs_mode == 0 ? vs_format_cur() : -1; return f == 2 \|\| f == 3 \|\| ((s_vs_mode == 1 \|\| getenv("TT_VS_TROLL")) && vs_troll_np() &gt; 2); } /* (C1) 2.0.1's Free-for-all: our Free for all 3 / 4 |
| 875 | `vs_hero_mode_ok` | who may be which: the extra heroes with the Extra heroes mod on; player 1 on Weathertop as Aragorn or an extra * hero (the level has no Legolas, Gimli or Isildur of its own); never both the same |
| 899 | `vs_hero_ok` | (block 8) Heroes vs Villains: player 1 any; player 3 of his side, players 2 and 4 of the other |
| 909 | `vs_arena_list` | (block 7: the mode's arenas open to player 1's hero) |
| 912 | `vs_arena_roll` | (block 7) Random: one of them drawn at the start (TT_VS_ARENAROLL=n: a fixed draw, testing) |
| 974 | `vs_picks_load` | (The128ReBits v2) the picks kept: [Versus] p1_hero..p4_hero (the heroes' names), arena (the level), rounds (3, 5, 7), * mode (0 Deathmatch, 1 Troll Battle) -- read when the Versus menu opens, written as they change and at Start |
| 996 | `vs_picks_save` |  |
| 1011 | `vs_hero_raw` | (TT_VS_HERO1..4: test runs; a test run of three or four without HERO3/4: players 1 and 2's) |
| 1025 | `tt_vs_hero_yard` | (B18) the yard troll: the cave troll ("troll") to the game, his look apart (tt_vs_hero_yard, heroes.c) |
| 1026 | `tt_vs_hero_name` | (B18) the yard troll: the cave troll ("troll") to the game, his look apart (tt_vs_hero_yard, heroes.c) |
| 1050 | `tt_vs_survival` | (B19) Survival |
| 1051 | `tt_vs_conquest` | (B28) Conquest: from its own menu item (TT_VS_CONQUEST=1 for the bots) |
| 1052 | `tt_vs_surv_best` | (B19) the waves survived: the best on record before ([Versus] survival_best); a better one kept |
| 1060 | `tt_vs_arena_level` | (the game's level index, table 0x17B7A4) |
| 1062 | `c6s_on` | (C6S) the sides by map: the good one and the evil one each level is about. TT_VS_OLDC6S=1: no factions |
| 1063 | `tt_cq_faction_at` | (C6S) the sides by map: the good one and the evil one each level is about. TT_VS_OLDC6S=1: no factions |
| 1074 | `c6s_menu` | (simple Conquest's menu) |
| 1075 | `c6s_menu_faction` | static int c6s_menu(void) { return c6s_on() && s_vs_mode == 3 && vs_cqm() && !vs44_cqclassic(); } /* (simple Conquest's menu) |
| 1077 | `fin9_on` | (FIN9) simple Conquest's menu: only the side (no hero grid) -- P1 that side's soldier, ascending to its hero. TT_VS_OLDFIN9: the grid |
| 1078 | `fin9_side` | (FIN9) simple Conquest's menu: only the side (no hero grid) -- P1 that side's soldier, ascending to its hero. TT_VS_OLDFIN9: the grid |
| 1079 | `tt_vs_cq_side_menu` |  |
| 1086 | `cm_rows` |  |
| 1311 | `vg_on` |  |
| 1322 | `vg_side_row` | (CQXM) Use the spare Rounds row for Side when Army is shown. |
| 1327 | `vg_hide` | (B22) the Survival menu: no Mode row, no rows for players not playing; the rest packed up |
| 1337 | `vg_vy` |  |
| 1338 | `vg_n` |  |
| 1341 | `vg_list` | (the mode's heroes; block 8: the other side's dimmed) |
| 1342 | `vg_pos` | static int vg_list(int *out) { int h, n = 0; for (h = 0; h &lt; VS_NHERO; h++) if (vs_hero_mode_ok(1, h)) out[n++] = h; return n; } /* (the mode's heroes; block 8: the other side's dimmed) |
| 1343 | `vg_compact` | static int vg_list(int *out) { int h, n = 0; for (h = 0; h &lt; VS_NHERO; h++) if (vs_hero_mode_ok(1, h)) out[n++] = h; return n; } /* (the mode's heroes; block 8: the other side's dimmed) |
| 1344 | `vg_reset` |  |
| 1352 | `vg_b_local` | B kept on the page (a choice to give back, or the settings to leave): menus' B (tt_opt_filter) goes to the main menu |
| 1365 | `vg_tex` | the pictures: a 64 x 64 swizzled 32-bit texture each, made once -- a copy of the Options markers' texture object and * header (64 x 64) with our own pixels, as the background's (draw_coopmenu); never written again (the renderer knows a * texture by a few hund… |
| 1391 | `vg_quad` |  |
| 1399 | `vg_frame` |  |
| 1405 | `vg_value` |  |
| 1428 | `vg_atex` | static uint32_t s_vg_atex[VS_NARENA + 1]; static signed char s_vg_atex_st[VS_NARENA + 1]; /* ([VS_NARENA]: Random's) |
| 1451 | `vg_gallery` |  |
| 1452 | `vg_gallery_list` | the mode's arenas, then Random (VS_NARENA); *cur the chosen one's place |
| 1460 | `vg_draw_gallery` |  |
| 1483 | `vb_grid_on` | ---- (The128ReBits v2, B10b) the character select's additions: a Random cell after the heroes (one drawn for the player * choosing); Y (the I key, or a click on its hint at the bottom left) fills the places not chosen with the CPU (the level of * the CPU alre… |
| 1484 | `vb_text_on` |  |
| 1485 | `vb_ncell` |  |
| 1486 | `vb_random` |  |
| 1487 | `vb_side` |  |
| 1493 | `vg_choice_status` |  |
| 1505 | `vb_taken` |  |
| 1506 | `vb_fill` |  |
| 1535 | `vb_lock` | (vg_row_change) 1: the change not made, its reason shown |
| 1548 | `vb_lockval` |  |
| 1554 | `vb_reason` |  |
| 1570 | `vb_help_draw` |  |
| 1582 | `vb_hint` |  |
| 1593 | `vb_after_match` | (the Versus menu opened) |
| 1625 | `vg_name` | (B16) a name with no picture in its cell: a word a line; one word with a hyphen ("Uruk-hai"), split after it |
| 1637 | `vg_draw` |  |
| 2121 | `vg_start` | (The128ReBits v2) the Versus character select's input (vg_draw): the pad's presses and the mouse |
| 2133 | `vg_unready` | (block 8) a chosen hero changed by vs_fix (player 1 to the other side in Heroes vs Villains): that player chooses again |
| 2141 | `vg_pick` |  |
| 2168 | `vg_undo` | B: the settings left, or the last choice given back |
| 2178 | `c6s_side_change` | (C6S) the other side: the hero he last had there, else the first open one (no giants) |
| 2192 | `vg_row_change` |  |
| 2217 | `vg_tick` |  |
| 2245 | `vg_mouse` |  |

## `twotowers/src/split_probe.inc` (33)

| Line | Function | Comment |
|---:|---|---|
| 33 | `split_req` |  |
| 47 | `split_players` | players with a view now (0: no split screen this frame) |
| 55 | `tt_split_on_now` |  |
| 56 | `split_rect` |  |
| 64 | `split_pb_rect` | the view's rectangle into the game's own pushbuffer (D3D's way: room made by 0x11ABA0 when the write pointer * [dev] reaches [dev+4], which keeps 0x200 bytes spare); 0 0 0 0 = the whole frame |
| 77 | `split_view_rebuild` |  |
| 93 | `split_near_for` |  |
| 104 | `split_persp_near` | the projection's shape for the views (the shot's own arguments again, as coop_persp_reapply does); near: the * view's near plane (0: the game's) |
| 117 | `split_persp` |  |
| 131 | `split_cam_save` |  |
| 132 | `split_cam_restore` |  |
| 145 | `split_cam_cfg` |  |
| 153 | `split_foe` |  |
| 164 | `split_heading_step` | each frame of views: every player's heading a step on (sf: the shared camera's forward heading) |
| 192 | `tt_split_stick` | (pad read, vs_pad_rules) a person's sticks turned to his own camera; slot: the player the pad is read for |
| 210 | `split_cam_player` | player p's camera from the shared one (saved): its pitch; the heading his own (PD3) or the shared one; centred on him |
| 237 | `split_end` | back to one view: the whole frame, the shared camera |
| 249 | `split_pblog` |  |
| 255 | `sub_0011AFC0` |  |
| 256 | `sub_0011B030` |  |
| 257 | `sub_0011AD50` |  |
| 264 | `split_522` |  |
| 296 | `sub_000522E0` | F1310's 0x522E0 (after the last view's objects): the frame whole again |
| 317 | `split_hud_box` |  |
| 322 | `split_bar` |  |
| 326 | `split_hud_publish` |  |
| 366 | `tt_split_marks_views` |  |
| 373 | `tt_split_mark_begin` |  |
| 374 | `tt_split_mark_end` |  |
| 376 | `tt_split_project` | coop_project_old's way, through view tt_split_mark_v's camera |
| 394 | `split_frame` | the frame drawn as n players' views (in place of one F1240 call from F1310; ret 4 done by the caller below) |
| 432 | `sub_000F1240` |  |
| 471 | `split_pb_arg` | (U203) 2.0.3 wraps CreatePushBuffer itself (8 MB above the window): this only changes the asked size when TT_SPLIT_PBMB is set, then the 2.0.3 path stays out |

## `twotowers/src/twotowers_manual.c` (159)

| Line | Function | Comment |
|---:|---|---|
| 710 | `tt_sim_tick` | uint32_t tt_net_seed_v = 0x5EED1234u; /* (online: the host's, for every machine's "random" choices) |
| 3491 | `coop_bot_route` |  |
| 4195 | `coop14v_melee_detour` | CQ14V: companions check the wall before committing to melee. For a blocked * enemy, take a real detour or give the next enemy a chance. |
| 4387 | `vs_b5_dz` | static char vs_b5_why[VS_MAXP]; /* (block 5, log only: each frame's way out of vs_cpu_drive, [B5] IDLE) |
| 4407 | `now_edge_log` | static int vs_round; /* (below: the round) |
| 4408 | `vs_cpu_rand` |  |
| 4410 | `vs_cpu_stick` | the stick toward a way on the ground (camera-relative) |
| 4469 | `vs_style` | { "rohanarcher", 1.8f, -5, 0, 30, 0.2f, 150, { "AAY", "AAA", "YY", "AAY", 0 }, 100, 0, "Rohan archer (bow, keeps off)" } }; /* (B17) |
| 4477 | `vs_combo_ix` | (v2) a string's combo tracker (0x43B264 + 4 i: the five strings the trackers complete, read from 0x99EF0 / 0x99FE0): after its * k-th button taken the tracker holds k; the last one taken pays the string and puts the trackers to 100 (0x98B70). -1: none |
| 4499 | `vs_award_str` | (the strings' awards: Codex's sweep) |
| 4500 | `vs_cpu_judge` | static int vs_award_str(uint32_t id) { return id == 2 \|\| id == 3 \|\| id == 27 \|\| id == 28 \|\| id == 30; } /* (the strings' awards: Codex's sweep) |
| 4521 | `vs_cpu_attack` |  |
| 4563 | `vs_cpu_ranged_pref` | how much a hero's fight is his ranged weapon |
| 4564 | `vs_cpu_big` | static float vs_cpu_ranged_pref(const char *n) { return vs_style(n)-&gt;ranged; } /* how much a hero's fight is his ranged weapon |
| 4565 | `vs_cpu_paused` | static float vs_cpu_ranged_pref(const char *n) { return vs_style(n)-&gt;ranged; } /* how much a hero's fight is his ranged weapon |
| 4566 | `tt_vs_cpu_shots` |  |
| 4568 | `vs_edge_ok` |  |
| 4572 | `vs_cpu_edge` | (v2, AI) the CPU kept on the ground: the stick's way (back from camera-relative) probed on the level's pathmaps 1.2 and 2.4 * units on; walled or off them, the nearest way that is open (30-degree steps either side, to 120), else it stands. Only from * open gr… |
| 4599 | `vs14r_has_barrier` | CQ14R: a close XY distance across a wall or a floor is not melee contact. |
| 4616 | `vs_b5_drive_in` | one frame of side me's CPU at level lvl into o (zeroed by the caller). 1: the frame is the CPU's |
| 5049 | `vs_cpu_drive` | (The128ReBits, block 5, log only: TT_VS_B5LOG) a CPU within 0.5 units of one spot for 1 s while the round is live: [B5] IDLE * with each frame's way out of vs_b5_drive_in in that time (N no one standing, R no round / down, D thrown down, F its target * down,… |
| 5137 | `vs_b5_lat` | (block 5, log only) a CPU's press and its actor's answer: the first change of state after it, in ms |
| 5158 | `c2k_cpu_env` |  |
| 5264 | `vs_b5_tgtlog` | uint8_t tt_vs_lt[2]; /* (Versus) each player's left trigger (the bow drawn) this frame |
| 5281 | `vs_b5_facelog` |  |
| 5303 | `vs_b5_movelog` |  |
| 5495 | `c2k_old` | (C2k) Versus players 5-8 (slots 3-6): the game reads 4 ports, so slots 3 and up share port 4's (port 3) record -- each * his own copy, put in place with his slot (coop_slot_set) and once more for each in the poll (c2k_poll_extra, as B12's * vs8_poll_extra). T… |
| 5497 | `c2k_pad_res` |  |
| 5508 | `coop_slot_port` | (C2k) the port of the slot in place |
| 5510 | `c2k_poll_extra` | static uint32_t coop_slot_port(void) { return coop_slot_cur &gt;= 3 ? 3u : (uint32_t)coop_slot_cur + 1u; } /* (C2k) the port of the slot in place |
| 5613 | `vs_combo_ctr` | (v2) player me's (0 player 1, 1 the one whose identity is in place) combo tracker i: live when his state is the one in * play (player 1 outside player 2's context, the other inside it), else from his saved state |
| 5750 | `vs_cq_army_cut` | (C7L1) Conquest from a clean level: of the campaign's villains, one of each kind in TT_VS_CQARMYDIV (6), at most * TT_VS_CQARMY (20) in all; the rest are not made. TT_VS_CQOLDARMY=1: all of them, as before |
| 5956 | `tt_cqx_on` | (CQX) Conquest on Amon Hen from scratch (2026-12-01, the user's design: none of the level's own cast, the armies made * from 0; Rohan vs Isengard). Of the level's cast only the two fellows are made (gimliObj and legolasObj: the side's 2 * heroes) and, for Ise… |
| 5961 | `tt_cqx_size` |  |
| 5966 | `cqx_cut` | 1 cut, 0 kept, -1 not ours |
| 5992 | `cqx_rohan_keys` | the Rohan soldier's model: player 1's record when he is the rohanwarrior hero, else the skin heroes.c added to the level |
| 6001 | `cqx_build_rohan` |  |
| 6025 | `tt_cqx_soldier` |  |
| 6027 | `tt_sv_horde` | (C34H) Survival's horde: how many orcs in all (the level's 8 and their copies) -- TT_VS_SVHORDE (64, 8..120; 0: as before) |
| 6033 | `tt_sv_horde_clone` |  |
| 6034 | `sv_build_horde` |  |
| 6062 | `sub_000B6D80` | (CQXQ) 0x000B6D80, a timed queue item's step (queue 0x47BFF0): it reads the facing (+0xE8) of the character its * +0x18 block's +4 points at. With Amon Hen's from-scratch armies one of those pointed at junk after ~140 s and the game * crashed (cqx3, fault 0xC… |
| 6077 | `cq_build_hole_party` |  |
| 7299 | `vs4_note_attacker` | (free-for-all: each his own side) |
| 7300 | `c2k_vs_np` | (C2k2) the players 2.0.1's loops go over: 5-8 too |
| 7400 | `coop14x_threat_target` | CQ14X: an ordinary campaign enemy can finish the fight on its * floor instead of pursuing a co-op hero directly above or below it. |
| 8124 | `tt_vs_banner` |  |
| 8139 | `vs10e_off` | (The128ReBits v2, B10b) the end of a match's buttons (versus_end10.inc; the pads and the mouse in menus.c): tt_vs_end_choice * 1 Rematch, 2 Swap sides, 3 Change heroes -- live 1.5 s after the match is won (a blow pressed at the end chooses nothing); * the res… |
| 8142 | `tt_vs_results_age` |  |
| 8143 | `tt_vs_end_shown` |  |
| 8144 | `vs10e_live` |  |
| 8145 | `tt_vs_end_live` |  |
| 8146 | `vs10e_wait` |  |
| 8147 | `vs10e_frame` |  |
| 8167 | `vs_notice_end` |  |
| 8174 | `vs_notice_start` |  |
| 8185 | `vs_notice_tick` |  |
| 8209 | `vs_notice_reset` |  |
| 8218 | `vs_notice_post` |  |
| 8268 | `vs_say` |  |
| 8269 | `vs_say_big` | (B10a) a round's notice: big letters (vs10_banner); TT_VS_OLD10BIG: as vs_say |
| 8284 | `vs_shot_dmg` | (C2g) the 40 was for 1000 health: scaled by the round's (2000: 80), as "ten shots, at most half" meant |
| 8548 | `vs_blow_ms` | (v2, AI) when a judged blow lands after its box: the game's own hits measured (two-player Amon Hen, [HITTIME]) -- a light * blow ~265 ms, a heavy ~344, the string's finisher ~550, the rising attack ~560; one 450 for all had the light ones felt late * and the… |
| 8560 | `vs_on_ground` | (v2, AI) a hero falling or lying (47, 48) is not hit: the game's own blows almost never land there (2 of ~60 measured); ours * did, and a fallen hero took the next blows of a three- or four-player crowd. TT_VS_HITDOWN: as before |
| 9075 | `vs_set_position` |  |
| 9122 | `vs_shield_mode` | (v2: not with 3 or 4) |
| 9153 | `vs_hero_pct` | (B16) each hero's share of the damage he takes in Versus, from the bot leagues (B11, B13b, B15): the strong take more, * the weak less. TT_VS_OLDBAL: everyone 100. TT_VS_TAKE="key:pct,...": overrides (tuning) |
| 9171 | `vs_take_pct` |  |
| 9178 | `vs_give_pct` | (B16) a duel only: the attacker is the other player |
| 9185 | `tt_vs_dmg_scale_pct` |  |
| 10163 | `vs_union_rim_z` | (v2, AI) 1: a pathmap at that height has a rim cell (open, byte&3 set) there |
| 10192 | `vs_camera_legacy` |  |
| 10334 | `vs_ray1` | The game's own ray query (0x44760, the one its geometry tests use): one ray a-&gt;b against the level's triangles. * The record (guest memory): +0 start, +0x10 end, +0x20 end-start (w 1), +0x30 radius, +0x44 mask, +0x48 ~0; * out: +0x6C bit 0 hit, +0x5C t (0..1)… |
| 10347 | `vs_ray` |  |
| 10361 | `vs_cam_live` |  |
| 10366 | `vs_cam_fit` |  |
| 10391 | `vs_cam_pitch_cap` | A ceiling the level's collision triangles do not have (Balin's Tomb: an eye above it saw the roof from outside, * the ray going through): the eye kept at most this far above the look-at, the view flatter rather than nearer. |
| 10404 | `vs_cam_eval` |  |
| 10438 | `vs_camera_before_b2` |  |
| 10567 | `vs_sv_cam_who` | the one the campaign camera follows, or -1 (B21: alone; or a person with a bot partner, on "Follow player") |
| 10577 | `sv_cam_native` | return n == 1 ? w : -1; /* (two people: the Versus camera) |
| 10579 | `sv_cam_name` | a plane named ...cam...: a camera's |
| 10586 | `sv_cam_plane_d` | his distance from a plane's quad (squared), the foot's place along it |
| 10594 | `sv_cam_cross` | the plane crossed again, from the other side into his (0x93B10) |
| 10612 | `sv_zonecam` | (B24) the level's camera on his zone after a jump; 1: B23's camera this frame (the safety net) |
| 10674 | `vs_camera_solo` |  |
| 10734 | `vs_camera` |  |
| 10750 | `tt_vs_camera_after` |  |
| 10751 | `vs_arena_r` | (1.9.9: none -- Amon Hen had 50 units, the rest of its map drawn now, every sector and its props out of the way) |
| 10756 | `vs_split_free` | (PD3) in split screen each one has his own view: no leash between the players (the map's and the arena's edges stay). * TT_SPLIT_LEASH=1 keeps it |
| 10917 | `tt_vs_shield_take` | (the game's blow: "player 2" is the slot in his place) |
| 10918 | `vs_shield_take_abs` | int tt_vs_shield_take(int v, int dmg) { return vs_shield_take_abs(v == 1 && vs_cur_slot &gt;= 2 ? vs_cur_slot : v, dmg); } /* (the game's blow: "player 2" is the slot in his place) |
| 12097 | `vs4_hud_rect` |  |
| 12101 | `vs4_hud_text` |  |
| 12108 | `vs4_hud_frame` | once a frame, game side |
| 12507 | `vs13_ntags` | (B13) the head markers drawn: all the players (5-8 too, 8 elements); TT_VS_OLD13=1: 4 at most, as before |
| 12787 | `vs4_swords_post` |  |
| 12796 | `vs4_swords_pre` |  |
| 16597 | `coop_is_rng_copy` | (v2) every player's ranged copies this level, whoever's identity is in place (coop_rng_* are each player's: vs_id_vars), * so player 3's build does not take player 2's copy for a level weapon |
| 16604 | `coop_rng_note` |  |
| 16986 | `vs_b2_decor_survey` |  |
| 17121 | `vs_army_owns_death` |  |
| 19370 | `coop_slot_ptr` | slot k's copy of the slot variable at p, to read or write (p itself: the slot in place, or not one) |
| 19379 | `vs_nslots` | the players our vs4 module runs (2: none of its own -- 2.0.1's Versus up to four) |
| 19386 | `tt_vs_nslots` |  |
| 19387 | `tt_vs_cur_slot` |  |
| 19388 | `vs_slot_var` |  |
| 19389 | `vs_actor` |  |
| 19390 | `vs_twin_of` |  |
| 19391 | `tt_vs_actor` |  |
| 19392 | `vs_down_abs` |  |
| 19393 | `tt_vs_down_abs` |  |
| 19394 | `vs_skin_abs` |  |
| 19401 | `tt_vs_skin_abs` |  |
| 19402 | `tt_vs_take_port` |  |
| 19404 | `vs_slot_swap` | static int vs_swap_prev = -1; /* (C2) our old swap, on 2.0.1's slots: the first call puts player k's slot in place, the second puts the previous one back |
| 19412 | `vs_ai_n` | (C2h) the CPU's count: every player in the match -- vs_nslots() is 2 up to four (2.0.1's Versus runs 3-4) |
| 19415 | `vs_pick_foe` |  |
| 19445 | `vs4_foes` | (C2h: 2.0.1's sides) |
| 19447 | `vs4_slot_of` | the player (0-3) whose actor or twin o is; -1 none |
| 19456 | `vs4_set_down` |  |
| 19461 | `vs4_guard_t` |  |
| 19462 | `vs4_body` |  |
| 19463 | `vs4_reach` |  |
| 19473 | `vs4_alive` |  |
| 19481 | `tt_vs_hero_pct` |  |
| 19491 | `tt_vs_guess_attacker` | the game's own hit on player v (0-based): who landed it; -1 unknown |
| 19502 | `tt_vs_hero_dmg` | damage dmg landed by player p (0-based, -1 unknown): his per cent |
| 19515 | `vs_b3_guard_damage` | static int vs4_out_was[VS_MAXP]; /* (v2, B5: out of the round, last frame) |
| 19547 | `vs4_ready` | (v2, B5) every player's hero built (FFA3 is not started as two); one built late set out now |
| 19562 | `vs4_front_foe` | the other side's player nearest in front of player me, within r units (cosine at least cmin); -1 none |
| 19575 | `v8_swing` |  |
| 19602 | `vs4_push_start` |  |
| 19610 | `vs4_push_frame` |  |
| 19622 | `vs_heavy_kind` | (v2, AI) the blows that throw him down |
| 19625 | `v8_hurt` | static uint32_t vs4_kd_t[VS_MAXP]; static int vs4_kd_k[VS_MAXP]; /* (v2, AI, a look) when each was thrown down; the next of the state checks |
| 19642 | `v8_swings_due` |  |
| 19697 | `vs4_shot` | #include "split_probe.inc" /* (PD0: split screen probe) |
| 19713 | `vs4_shots_due` |  |
| 19728 | `vs4_down_pose` | players 3 and 4 down: their fall, as coop_down_pose's for players 1 and 2 (INP_KNOCKDOWN, lying until the next round) |
| 19749 | `vs4_leash` | players 3 and 4 kept on the map's walkable ground and within the leash of the others (as vs_leash does players 1 and 2) |
| 19775 | `vs4_frame` | every frame of a 3- or 4-player match (vs_frame) |
| 19829 | `vs4_side` | (block 8) the sides' names: HEROES / VILLAINS in Heroes vs Villains (options.c, tt_vs_side_name), else TEAM 1 / TEAM 2 |
| 19830 | `vs4_win_head` |  |
| 19835 | `vs4_score_text` |  |
| 19843 | `vs4_round_end` | else { int k; size_t L; snprintf(t, sz, "%s", head); for (k = 0; k &lt; n && (L = strlen(t)) + 1 &lt; sz; k++) snprintf(t + L, sz - L, "%sP%d %d", k ? " " : "", k + 1, vs4_score[k]); } /* (B13: 5 to 8) |
| 19870 | `vs4_level_spot` | (The128ReBits, block 5, build 24) player k's start at one of the level's own points (as the random starts'): on its ground * at its own height, 6 units at least from those set already, the nearest to x0, y0 within 20. Set at the others' height + 8 * while pla… |
| 19896 | `vs4_spread_spot` | (B13b) 5 to 8 players, free for all: a start as far as can be from those already set. The level's points ran out after * 3 or 4 of them, and the rest went to the fallbacks, the first of which is out past player 1, 8 units from him: bots, 8 heroes, * 33 rounds… |
| 19924 | `vs4_round_start` | the round's start for players 3 and 4 (vs_round_start, after players 1 and 2's): up again, full health and ammo; on the * first round (or after a fall) set beside his side's player (2 vs 2) or across the middle from the other two |
| 19973 | `vs4_banner_round` |  |
| 19980 | `vs4_other` | the lock (vs_targets) and a shot's homing (tt_vs_proj_foe) with more than two: the other side's nearest |
| 19989 | `vs4_cam_mid` | the camera on the players standing (all of them, if none is) |
| 19997 | `vs4_cam_sep` |  |
| 20009 | `vs4_tag_col` | the head markers' colours (ABGR) for players 3 and 4: 2 vs 2, a lighter shade of their side's (P1 red, P2 orange); * free for all, green and blue |
| 20017 | `vs4_tag_text` | players 3 and 4 have no gauge of their own: their health in their head marker's words, "P3 72%" ("P3 KO" down) |
| 20029 | `vs4_cam_pull` | the camera drawn in while a wall hides most of those standing: their head markers' depth probes (coop_tags; with the * markers off there are none, and the camera stays as it is). With four the eye is held well back, and the arena's walls * stood between it an… |
| 20043 | `vs4_big_extra` | a big hero (troll, Ent) among players 3 and 4 with none among 1 and 2: the eye back and up as vs_camera does for theirs |
| 20051 | `vs4_results` | the results for three and four (vs_results_hud): the winner, then each player's numbers in his column, his marker's colour |
| 20089 | `sub_0005C160` | (C3b) sub_0005C160 adds the object [esp+4] to a list of the object in ecx: 64 slots at +0x7C, count at +0x17C, * with no check. Conquest puts more than 64 in it: entry 65 overwrote the count with a pointer and the next one * wrote outside memory (c3b_conq). N… |

## `twotowers/src/versus.c` (1)

| Line | Function | Comment |
|---:|---|---|
| 427 | `tt_vs_sv32_vox` | B32: bridge to the PRIVATE named-bank decoder; no foreign-bank fallback. |

## `twotowers/src/versus_ai5.inc` (23)

| Line | Function | Comment |
|---:|---|---|
| 37 | `vs_b5_body` | { "Gimli's", { 0, 59, 30, 10 }, { 2, 3 }, { 60, 59, 33, 37, 17, 30, 9, 10, 12, 13, 14 } } }; /* (press 60; B 17; Y 9&gt;12&gt;13, held 9&gt;10) |
| 44 | `vs_b5_busy` |  |
| 46 | `vs_b5_off` |  |
| 47 | `vs_b5_human` |  |
| 48 | `vs_b5_b24` |  |
| 50 | `vs_b5_los` | the ground between them: points on the pathmaps (off them: a wall, a gap), and a step up or down |
| 60 | `vs14ad_los` | CQ14AD: nearby pad polls share the same line-of-sight probes for * this pair. Refresh early if either fighter moves to another spot. |
| 94 | `vs_b5_pick` |  |
| 129 | `vs_b5_lock` | the lock and a shot's homing for a CPU (vs4_other): the one it fights, not the nearest (its bow waits for its lock on him) |
| 135 | `vs_b5_cue` | his swing seen from df: 1 a miss to run in on (no one of his foes in his reach); else logged, no run in |
| 151 | `vs_b5_strgo` | mid-string, the next button: while he is in reach (before: up to reach + 2.5, a third of those at the air) |
| 161 | `vs_b5_norest` | Hard and Expert: no rest after a run of blows. 1: none |
| 168 | `vs_b5_pid` | a projectile's id for its damage: player 1's non-caster 15 as the others' 13 |
| 176 | `vs_b5_hit1` | (log, TT_VS_B5LOG) two players: each hit that counts |
| 183 | `vs_b5_round1` | (log, TT_VS_B5LOG) two players: a round's end, its winner and its length |
| 189 | `vs_b5_round_tick` | a round's sums of the techniques, once it is over (the next round's first CPU frame) |
| 200 | `vs_b5_stab` | (log) a kill move's thrust reached him (two players: from the stab rule, before its guard and cap) |
| 209 | `vs_b5_guard` | his swing seen: the guard (its reaction after). Its level's chance, as before; from Hard up also mid-string once its own blow is * out -- its last press 250 ms back or more: a player sees the swing coming and leaves the rest of the string (before: no guard *… |
| 226 | `vs_b5_bow_ok` | (build 24) the bow: with more than two, a lock on any of its foes counts (the cone's best was seldom the one it fights: it * aimed up to 2.9 s for nothing, standing -- a playtest: "it stands still, then reacts"); given up with no lock 0.8 s after LT, * after… |
| 227 | `vs_b5_bow_quit` |  |
| 245 | `vs_b5_flank` | (build 24, from the game's own enemies: they come at a hero from round him, not in a file) two or more CPUs on one foe with * more than two players: the further one (14 off at most) goes for his side away from the nearer one's -- round him on its own * side -… |
| 267 | `vs_b5_drop` | (build 24) off a ledge to him: the edge check held it 1.5 s within half a unit (turned back or stopped at every way down), * him 2-12 units under it and 16 off at most -- 1.2 s with no edge check (a bot test: Legolas on a ledge of Balin's Tomb, * 4.8 over the… |
| 285 | `vs_b5_tech_run` | a technique under way: its buttons, and the game's state watched for it. 1: the frame is its |

## `twotowers/src/versus_ai9.inc` (23)

| Line | Function | Comment |
|---:|---|---|
| 25 | `vs9_lv` | static const Vs9Level vs9_levels[5] = { /* (index 0: Normal, as vs_b5_levels) |
| 26 | `vs9_off` |  |
| 35 | `vs9_part` |  |
| 38 | `vs9_dist` |  |
| 44 | `vs9_pct` |  |
| 45 | `vs9_mate` |  |
| 46 | `vs9_piled` |  |
| 48 | `vs9_counts` | 1 the split: does q count on a target of me's (with sides, its own side only) |
| 50 | `vs9_full` | 1 enough on p already (on: those counted, cap5: block 5's cap) |
| 67 | `vs9_guard` | 2 its human: points off foe p's score (p after the human of its side nearest it) |
| 83 | `vs9_finish` | 5 one under a quarter: points off his score (Normal up) |
| 89 | `vs9_sep` | 3 room: off a team mate too near, off the line of his blow. Its stick only, never its buttons, nor mid-string |
| 120 | `vs9_retreat` | 4 low health: to its team mate. 1: the frame is the retreat's |
| 149 | `vs9_cue_lvl` | 5 his swing at the air: Normal runs in too (40 %); Hard and Expert always, as before. 1: in |
| 156 | `vs9_cue_on` |  |
| 158 | `vs9_hold` | 5 where it would stand (its plan "hold"), near him: circling him (Normal up). 1: the stick set |
| 168 | `vs9_rp` | 5 an archer's bow on a foe its team mate fights: its chance times 2.5 |
| 179 | `vs9_swing` | [STATS] a new press of an attack button (vs_pad_rules): at the air when no foe of his is within his reach + 1 |
| 186 | `vs9_add` |  |
| 191 | `vs9_print` |  |
| 201 | `vs9_winner` |  |
| 214 | `vs9_upfix` | (block 9b) a fighter lying in the fight (state 50, the death's end) with health and not KO'd: stood up as the round * start does players 1 and 2 (47, block mask cleared, INP_RESSURECT 28). Seen: P3 Legolas, down at a round's end in 57, * revived, then the dea… |
| 233 | `vs9_stats_frame` |  |

## `twotowers/src/versus_ai_probe.inc` (4)

| Line | Function | Comment |
|---:|---|---|
| 8 | `vs_b5_swing_seen` | The128ReBits: block 5 traces, log only. (1) Each attack press of an opponent a CPU sees (vs_swing_t: any new press of * A, B, X or Y), classed by where the presser's blow could go: at the observer, at a third player within the presser's * reach (4 players), o… |
| 49 | `vs_b5_meter` |  |
| 50 | `vs_b5_inp` | from 0x53090: player 1's inputs while the sweep runs |
| 60 | `vs_b5_sweep_pad` |  |

## `twotowers/src/versus_arena.inc` (14)

| Line | Function | Comment |
|---:|---|---|
| 7 | `vs_arena_n` | (C2e) every player in the match: vs_nslots() is 2 up to four (2.0.1's Versus runs 3-4), but the arena -- ours -- * places, frames and leashes them all |
| 27 | `vs_arena_old` | static void vs_arena_grid(void); static void vs_toggles_log(void); /* (block 6, versus_arena_grid.inc) |
| 28 | `vs_arena_floats` |  |
| 42 | `vs_arena_trim` |  |
| 48 | `vs_arena_load` |  |
| 137 | `vs_arena_inside` |  |
| 149 | `vs_arena_ground` |  |
| 160 | `vs_arena_spawns` | (B12: 5-8, no spawn table yet) |
| 161 | `vs_arena_defer_revive` | static int vs_arena_spawns(void) { return vs_arena_n() &lt;= 4 && vs_arena.loaded && vs_arena.ns[vs_arena_n()] == vs_arena_n(); } /* (B12: 5-8, no spawn table yet) |
| 162 | `vs_arena_spawn_index` | static int vs_arena_spawns(void) { return vs_arena_n() &lt;= 4 && vs_arena.loaded && vs_arena.ns[vs_arena_n()] == vs_arena_n(); } /* (B12: 5-8, no spawn table yet) |
| 171 | `vs_place` | Separate low-level SetPosition from the single policy entry point vs_place(slot, reason). |
| 196 | `vs_arena_ready` |  |
| 237 | `vs_arena_soft_leash` |  |
| 269 | `vs_arena_edit` |  |

## `twotowers/src/versus_arena_grid.inc` (2)

| Line | Function | Comment |
|---:|---|---|
| 8 | `vs_toggles_log` | (block 6) once: the TT_VS* variables set (docs/modding/SWITCHES.md lists them all) |
| 26 | `vs_arena_grid` |  |

## `twotowers/src/versus_arrow.inc` (11)

| Line | Function | Comment |
|---:|---|---|
| 8 | `vs_b4_on` |  |
| 9 | `vs_b4_height` |  |
| 10 | `vs_b4_capture` |  |
| 16 | `vs_b4_direction` |  |
| 24 | `vs_b4_pick` |  |
| 46 | `vs_b4_target` |  |
| 61 | `vs_b4_launch_pre` |  |
| 78 | `vs_b4_finish` |  |
| 83 | `vs_b4_launched` |  |
| 96 | `vs_b4_contact` |  |
| 118 | `vs_b4_frame` | return 1; /* own normalized damage; never double with native hero damage |

## `twotowers/src/versus_arrow_probe.inc` (5)

| Line | Function | Comment |
|---:|---|---|
| 4 | `vs_b4_trace_launch` |  |
| 11 | `vs_b4_trace_step` |  |
| 18 | `vs_b4_trace_hit` |  |
| 24 | `vs_b4_probe_pad` |  |
| 57 | `vs_b4_trace_pre` |  |

## `twotowers/src/versus_camera.inc` (11)

| Line | Function | Comment |
|---:|---|---|
| 3 | `vs_b2_old` | The128ReBits mod v2: bounded arena camera. OLD2 retains the pre-block camera. |
| 4 | `vs_b2_min` |  |
| 5 | `vs_b2_max` |  |
| 6 | `vs_b2_head` |  |
| 13 | `vs_b2_box_hit` |  |
| 22 | `vs_b2_occ` |  |
| 37 | `vs_b2_bound_eye` |  |
| 54 | `vs_b2_balin_walk` |  |
| 64 | `vs_b2_eval` |  |
| 105 | `vs_b2_selection` |  |
| 130 | `vs_camera_arena` |  |

## `twotowers/src/versus_camera_audit.inc` (3)

| Line | Function | Comment |
|---:|---|---|
| 5 | `vs_b2_depth_point` |  |
| 19 | `vs_b2_view_audit` |  |
| 29 | `vs_b2_audit` |  |

## `twotowers/src/versus_combat.inc` (2)

| Line | Function | Comment |
|---:|---|---|
| 4 | `vs_b3_native` |  |
| 5 | `vs_b3_contact` |  |

## `twotowers/src/versus_combat_probe.inc` (6)

| Line | Function | Comment |
|---:|---|---|
| 5 | `vs_b3_old` | static void vs_hit_assist_end(VsCombatProbe *p); static int vs_hit_flag_begin(uint32_t box, uint32_t a); static void vs_hit_flag_end(uint32_t a, int on); /* (hits block 1, versus_hit_assist.inc) |
| 6 | `vs_b3_probe_finish` | static void vs_hit_assist_end(VsCombatProbe *p); static int vs_hit_flag_begin(uint32_t box, uint32_t a); static void vs_hit_flag_end(uint32_t a, int on); /* (hits block 1, versus_hit_assist.inc) |
| 14 | `vs_b3_probe_box` |  |
| 26 | `vs_b3_probe_active` |  |
| 39 | `vs_b3_probe_frame` |  |
| 50 | `vs_b3_probe_hit` |  |

## `twotowers/src/versus_conquest.inc` (370)

| Line | Function | Comment |
|---:|---|---|
| 1343 | `cq_on` | (The128ReBits v2, B27) Conquista fase 1: motor de batalla; * off unless TT_VS_CONQUEST=1. |
| 1350 | `cq44_simple` | B44: the only gameplay selector. CLASSIC=1 projects to 28a17be. |
| 1355 | `cq43_solo` |  |
| 1356 | `cq_player_villain` |  |
| 1366 | `cq_spawn_menu_on` |  |
| 1371 | `tt_cq_friendly_hit` | (C35FF) v is on player 1's side (not player 1) |
| 1379 | `cq_merit_enabled` |  |
| 1383 | `cq_earn_merit` |  |
| 1392 | `cq6s_on` | (C6S) the factions by map (options.c) |
| 1393 | `cq_fac` | (C6S) the factions by map (options.c) |
| 1400 | `cq7h_on` | #define CQ_MAXPTS 5 /* (C7H) Amon Hen's five |
| 1501 | `cq13n_quiet` | (CQ13N) fewer Conquest notices: the ones that tell nothing new or change nothing go quiet; the effects stay. TT_VS_OLDCQ13N=1 all as before |
| 1505 | `cq9s_rate` | (CQ9S) an uncontested capture's step a second, by the men on the point |
| 1547 | `cqd_kill` |  |
| 1548 | `cqd_level` |  |
| 1549 | `cqd_edge_pct` |  |
| 1550 | `cqd_wait` | a dead soldier's wait before his side's wave takes him back |
| 1552 | `cqd_hunting` | static uint32_t cqd_wait(int villains) /* a dead soldier's wait before his side's wave takes him back |
| 1555 | `cqx3_on` | (CQX3) Amon Hen CQX: the three middle points (the old B, C, D, now A, B, C), the same walk from both bases. TT_VS_OLDCQX3: five |
| 1556 | `cq45_npoints` | (CQX3) Amon Hen CQX: the three middle points (the old B, C, D, now A, B, C), the same walk from both bases. TT_VS_OLDCQX3: five |
| 1563 | `cq_party_actor` |  |
| 1568 | `cq_alive` |  |
| 1581 | `cq_soldier` | Side 0: villain soldiers; side 1: ally soldiers. |
| 1587 | `cq_hole_troll` |  |
| 1593 | `cq_hole_companion` |  |
| 1602 | `cq_outcome_text` |  |
| 1608 | `cq_hole_roster` |  |
| 1636 | `cq_class_damage0` |  |
| 1713 | `cq_class_damage` | (CQ9C) the spawn shield, the last stand |
| 1720 | `cq_distance2` |  |
| 1727 | `cq_nearest` |  |
| 1749 | `cq_engage` |  |
| 1811 | `cq40_bleed_ms` | (B40) Map-specific heroes' point bleed; actor lives stay with B29. |
| 1833 | `cq29_up` |  |
| 1842 | `cq29_d2` |  |
| 1849 | `cq44_cpu_goal` | CPU-only objective target. Human movement is never changed here. |
| 1895 | `cq29_in` |  |
| 1908 | `cqx_r_on` | (CQXR) Amon Hen CQX: a soldier comes back at his own side's base, spread around it, out of sight when it can (the * respawns at the front, around player 1 or by the points stood in pits and on rocks: 60 % still against 20 % for * the first life, walked from t… |
| 1909 | `cqx_base_spawn` | (CQXR) Amon Hen CQX: a soldier comes back at his own side's base, spread around it, out of sight when it can (the * respawns at the front, around player 1 or by the points stood in pits and on rocks: 60 % still against 20 % for * the first life, walked from t… |
| 1942 | `c34r_ground` | (C34R) the respawn's last ground test: sv26_ground26 (Survival's zones, pathmap heights) turned down every Amon Hen base * site; now the base spawn's own -- a walkable cell and a floor 1 over / 3 under. TT_VS_OLDC34R: as before |
| 1957 | `cq_hole_admit_troll` |  |
| 1990 | `cq_point_rival` |  |
| 2013 | `cq48_observe` |  |
| 2061 | `cqw_on` | (C7W) Conquest's armies by squads and the fallen by waves. Side: 0 the villains, 1 the heroes (cq_soldier's) |
| 2066 | `cqw_held` | a squad still waiting at its base |
| 2073 | `cqw_period` |  |
| 2078 | `cqw_id` |  |
| 2079 | `cqw_open` | the first 2 s of each period: the wave comes in |
| 2083 | `cqw_spread` | the wave's k-th around its site (the golden angle), not on one spot |
| 2107 | `cq14e_reinforce_route` |  |
| 2123 | `cq44_recycle` |  |
| 2199 | `c7c0_on` |  |
| 2204 | `c7c0_base` |  |
| 2211 | `c7c0_dump` |  |
| 2257 | `cq_asc_on` |  |
| 2263 | `cq_asc_skin` |  |
| 2269 | `cq_asc_log` |  |
| 2277 | `cq_swap_roles` | P1 &lt;-&gt; hidden twin. tag: the log prefix. Returns 0 (nothing changed) when an actor is missing. |
| 2346 | `sv_rise_swap` |  |
| 2360 | `cq_asc_promote` |  |
| 2367 | `cq_asc_demote` |  |
| 2376 | `cq_asc_frame` |  |
| 2398 | `c7k_on` | static int c7k_xprev, c7k_xcount; /* (C7C2) press edge + log budget |
| 2404 | `c7k_xdist` | (C7C2) TT_VS_C7KXDIST: X distance threshold (default 6.0). TT_VS_C7KNOSWAP=1: same probe, no swap. |
| 2409 | `c7k_noswap` |  |
| 2414 | `c7k_log` |  |
| 2444 | `c7k_pad` | The normal pad entry point supplies these test inputs only during the probe. |
| 2514 | `c7k_frame` |  |
| 2572 | `cq7h_snap` | static int cq7h_at[CQ_MAXPTS] = { 0, 7, 10, 14, 16 }; /* (CQX3) not const: CQX uses { 7, 10, 14 } |
| 2578 | `cq7h_route` | the next node of the chain towards the point: the one past his nearest when he is already between them |
| 2609 | `c33e_start_spot` | (C33E) Amon Hen CQX: P1's Rohan base respawn by the campaign start, where its camera frames him |
| 2629 | `cq7h_spawn` |  |
| 2674 | `cq7h_owned` |  |
| 2678 | `cq_f1w_frac` | (F1W) the share of a ring around p (radius r) the pathmaps leave open |
| 2687 | `cq_f1w_fix1` | (F1W) a point or base walled in (or most of its ring): to the best open spot within 16 u; 1 when moved |
| 2711 | `cq_f1w_fix` |  |
| 2725 | `cq14ab_party_start` | CQ14AB: set the companions' initial formation on the same walk as P1. * The generic Versus grid was set around the old P1 position. |
| 2773 | `cq29_reset` |  |
| 2943 | `cq29_front` | Own point nearest a non-owned or contested point; enemy base breaks the * all-owned/no-front case. Stable A/B/C order breaks equal distances. |
| 2962 | `cq29_death` | Pointer-keyed, bounded ledger; no charge on first observation or on * disappearance. Keep missing entries so a roster reorder cannot double debit. |
| 3002 | `cq_respawn_threat` |  |
| 3021 | `cq_respawn_log` |  |
| 3031 | `cq_player_spawn` |  |
| 3059 | `cq29_respawn` |  |
| 3108 | `cq29_end` | (B38) the end: 5 s of VICTORIA/DERROTA, then the match's results and the menu (vs_state 2, as Survival's end) |
| 3124 | `cq_match_ms` |  |
| 3130 | `cq38_results` |  |
| 3145 | `cq38_hold_ms` |  |
| 3162 | `cq14d_post` |  |
| 3200 | `cq14d_tick` |  |
| 3221 | `cq29_frame` |  |
| 3515 | `cq_party_respawn` |  |
| 3551 | `cq29_round` | Suppress ordinary Versus round scoring/automatic menu exit. Use the same * resurrection helper as sv_revive/sv_rise; phase 2 has two hero slots. |
| 3636 | `rev4a_cq_low` | (REV4A) the Versus banner's text box (HUD units, set where it is drawn, w 0: none) and the labels under it not drawn |
| 3637 | `rev4a_hide` |  |
| 3644 | `cq_hud_wtext` |  |
| 3654 | `cq_hud_bar` |  |
| 3668 | `rev4l_bw` | (REV4L) the score box's width: room for both names |
| 3674 | `cq_hud_live` |  |
| 3751 | `cq7f_flags` | (C7F) the points' flags in the world: a pole, a cloth in the owner's colour with the letter, the capture's progress |
| 3791 | `cq9q_avoid` | (U203H) a label not over a point's letter at the edge ("FOES 60" on "B 71") |
| 3800 | `cq9q_edge` |  |
| 3851 | `cq29_draw` |  |
| 3943 | `f1a_level` |  |
| 3951 | `f1a_pm` |  |
| 3956 | `f1a_cell` |  |
| 3963 | `f1a_byte` |  |
| 3970 | `f1a_walk` |  |
| 3975 | `f1a_at` |  |
| 3983 | `f1a_pos` |  |
| 3990 | `f1a_grid` |  |
| 4040 | `f1a_dump` |  |
| 4072 | `f1a_order` |  |
| 4097 | `f1a_follow` |  |
| 4133 | `cqx_pmq` | (CQXPM) the pathmap whose open cell holds q (-1: none) |
| 4138 | `cqx_jit` |  |
| 4149 | `cqx_ground_near` |  |
| 4165 | `cqx_pm_any` | (C33C) the rescue's ground: sv26_ground26's chain, but the pathmap test takes the cell's pathmap over its whole height * range (vs_spot_ok keeps a start near a pathmap's lowest height: Amon Hen's slope by C, z -39, was out of every one) |
| 4179 | `cqx_rescue_ground` |  |
| 4196 | `cqx_rescue_spot` | (C33A) the node rescue's spot: the next node toward the goal, else the ones past it (never past the goal), each first with the * tight search, then a wider one (ground up to 8 over / 12 under the node). The CQX32 rescue tried one spot only: a Rohan soldier *… |
| 4215 | `cqx_lane_spot` |  |
| 4230 | `cqx_reseat` |  |
| 4237 | `cqx_dir_on` |  |
| 4238 | `cq33_move` |  |
| 4274 | `cq33_pushing` | B27 side numbering: 0 villains, 1 allies. |
| 4285 | `cq14n_clear_melee` | CQ14N: a reachable rival in melee range takes priority over march orders. |
| 4294 | `cq14n_contact` |  |
| 4317 | `cq14ae_other_order` | CQ14AE: the periodic march refresh respects a later assignment * from the hunter, escort, counterattack or held-reinforcement logic. |
| 4323 | `cq33_frame` |  |
| 4548 | `cql2_spot` | (C7L2) Conquest's armies in their bases: once a level, every soldier of each side on the wall at its base, spread * over the walk graph's nodes 3-20 units from it (a ground grid without a graph), woken and sent to its attack point |
| 4610 | `cql2_place` |  |
| 4652 | `cq_rev3c_masks` | (REV3C) player 1 a villain: he strikes Rohan and the elves, not the orcs (+0x3A4, 1 &lt;&lt; role) |
| 4674 | `cq_soldier_pad` |  |
| 4701 | `fin10p_node` | (FIN10P probe) the graph node under an actor, -1 none |
| 4708 | `fin10i_step` | (FIN10I) a straight step to 2 u short of player 1 |
| 4751 | `fin10k_field` |  |
| 4775 | `fin10k_left` | the walk left to player 1 on the graph, 1e30 none |
| 4784 | `fin10k_step` | the next node on the walk to player 1, a few short ones skipped |
| 4802 | `cq14af_hop_clear` | CQ14AF: the next graph node can lie across a corner from where a * companion is standing. Try a reachable entrance to the same route. |
| 4811 | `cq14af_party_detour` |  |
| 4832 | `cq14ag_party_short_clear` | CQ14AG: a pathmap rim is a hint. A short graph step can cross it * when the actual collision floor is present all the way to its endpoint. |
| 4854 | `cq14p_party_goal` | CQ14P: co-op allies in the Wall follow the existing field rooted at P1. |
| 4892 | `fin10k_hop_next` | the next node toward a point, or toward player 1 (FIN10K_P1); -1 none |
| 4929 | `cqd_frame` | (C7H3) |
| 5115 | `cqs_frozen` | (C7I2) stuck 16 s away from his point: not counted at a point |
| 5124 | `cqs_frame` | (C7H4) Amon Hen: the stuck, the fallen, the stalemate. TT_VS_CQNOSTUCK off |
| 5224 | `cq_unstick` | (C7T6) player 1 held in a state waiting for INP_EXPIRED: the T-pose |
| 5252 | `rev4f_watch` | (REV4F) player 1 frozen: the stick held, no press, no blow taken, the same state, not moving -- logged, and the ways out raised |
| 5288 | `cq12_lean_init` | (CQ12L) the lean Conquest: the CQ10/CQ11 specials off through their own switches; TT_VS_OLDCQ12L=1 all on as before |
| 5302 | `cq_frame` |  |
| 5822 | `cq_block_end` |  |
| 5840 | `cq_block_failcam` | (B27) The mission-failed camera (Eye, mode 20) is prepared by sub_000695F0, called from the * damage code (0x843B0) when a protected actor of type 2 dies. In conquest, with P1 alive, skip * it (the override pops ret 16 = 20 bytes). Args: [esp+4] the actor tha… |
| 5855 | `cq9_on` |  |
| 5856 | `cq9_sync` | a new match: all afresh |
| 5864 | `cq9_add` | tickets given, never past the start |
| 5873 | `cq9_kill` |  |
| 5902 | `cq9o_on` | (CQ9O) the dawn: once a match, a side far behind gets its help |
| 5903 | `cq9o_frame` |  |
| 5933 | `cq9p_on` | (CQ9P) the spawn screen: where player 1 comes back |
| 5934 | `cq9p_down` |  |
| 5935 | `cq9p_get` |  |
| 5944 | `cq9p_frame` |  |
| 5974 | `cq9p_hud` |  |
| 6005 | `cq9z_on` | (CQ9Z) where a blow on player 1 came from: a red mark at the side of the screen, the foe out of sight |
| 6006 | `cq9z_edge` | (CQ9Z) where a blow on player 1 came from: a red mark at the side of the screen, the foe out of sight |
| 6022 | `cq9z_damage` |  |
| 6034 | `cq9z_draw` |  |
| 6060 | `cqdir_wait` | 1: hold this start back; self 1 pennant, 2 messenger, 0 other, -1 objective (no spacing) |
| 6069 | `cqdir_mark` |  |
| 6070 | `cq10d_on` |  |
| 6071 | `cq10d_own` |  |
| 6072 | `cq10d_damage` |  |
| 6080 | `cq10d_goal` | his nearest own point, or -1 |
| 6092 | `cq10d_end` |  |
| 6098 | `cq10d_place` |  |
| 6126 | `cq10d_frame` |  |
| 6215 | `cq10d_draw` |  |
| 6254 | `cq10f_on` |  |
| 6255 | `cq10f_hash` |  |
| 6261 | `cq10f_aim` | the next stone's place; 0: none to aim at |
| 6293 | `cq10f_land` |  |
| 6321 | `cq10f_frame` |  |
| 6352 | `cq10f_draw` |  |
| 6376 | `cq10e_on` | (CQ10E) the messenger: an allied soldier runs for a point not his -- see him there |
| 6377 | `cq10e_is` |  |
| 6382 | `cq10e_damage` |  |
| 6390 | `cq10e_end` |  |
| 6396 | `cq10e_start` | cq33_push = now - 4001u; /* (back to the point orders at once) |
| 6426 | `cq10e_frame` |  |
| 6480 | `cq10e_draw` |  |
| 6509 | `cq10b_on` | (CQ10B) "follow me": D-pad left, the allied soldiers near player 1 escort him for 25 s |
| 6510 | `cq10b_live` |  |
| 6511 | `cq10b_follows` |  |
| 6518 | `cq10b_damage` |  |
| 6528 | `cq10b_end` |  |
| 6536 | `cq10b_frame` | cq33_push = now - 4001u; /* (back to the points at once) |
| 6614 | `cq10b_draw` |  |
| 6636 | `cq10a_on` | (CQ10A) spotting: D-pad right marks the foes ahead for 10 s -- they take more, and slain they pay |
| 6637 | `cq10a_sync` |  |
| 6642 | `cq10a_marked` |  |
| 6649 | `cq10a_damage` |  |
| 6657 | `cq10a_slain` |  |
| 6669 | `cq10a_frame` |  |
| 6734 | `cq10a_draw` |  |
| 6756 | `cq9y_on` | (CQ9Y) Kill Confirmed: player 1's kills leave a token to pick up; the enemy denies it by stepping on it |
| 6757 | `cq9y_sync` |  |
| 6762 | `cq9y_drop` |  |
| 6775 | `cq9y_frame` |  |
| 6816 | `cq9y_draw` |  |
| 6838 | `cq9x_on` | (CQ9X) wanted: 6 in a row puts a price on player 1's head for 30 s |
| 6839 | `cq9x_live` | (CQ9X) wanted: 6 in a row puts a price on player 1's head for 30 s |
| 6840 | `cq9x_damage` |  |
| 6848 | `cq9x_mark` |  |
| 6856 | `cq9x_frame` |  |
| 6879 | `cq9x_draw` |  |
| 6891 | `cq9w_on` | (CQ9W) the forge: the middle point of three or more; its holder hits 20 % harder |
| 6892 | `cq9w_point` | (CQ9W) the forge: the middle point of three or more; its holder hits 20 % harder |
| 6893 | `cq9w_owner` |  |
| 6899 | `cq9w_damage` |  |
| 6912 | `cq9w_frame` |  |
| 6932 | `cq9w_draw` |  |
| 6951 | `cq9v_on` | (CQ9V) overtime: time up, player 1's side not winning, he on a point not his -- it goes on while he holds there |
| 6952 | `cq9v_overtime` | (CQ9V) overtime: time up, player 1's side not winning, he on a point not his -- it goes on while he holds there |
| 6993 | `cq9u_on` |  |
| 6994 | `cq9u_frame` |  |
| 7051 | `cq9u_draw` |  |
| 7072 | `cq9t_on` |  |
| 7073 | `cq9t_ok` |  |
| 7074 | `cq9t_fall` |  |
| 7080 | `cq9t_frame` |  |
| 7131 | `cq9t_draw` |  |
| 7159 | `cq9m_on` | (CQ9M) the blitz: player 1's captures in a chain |
| 7160 | `cq9m_capture` |  |
| 7181 | `cq9m_count` |  |
| 7182 | `cq9_capture` |  |
| 7199 | `fin5_need` | (FIN5) domination needs longer (45 s, 60 s with &lt;=2 points) and can't end a match before 90 s of play |
| 7208 | `cq9_frame` | 1: the match won by domination |
| 7321 | `cq9k_foe` | (CQ9K) player 1's foes as cq_soldier's side (0 = villain soldiers, 1 = allies) |
| 7325 | `cq10q_taken` | (CQ10Q) one role per foe: is he already the captain, the horn blower, the healer or the veteran? |
| 7331 | `cq9b_on` |  |
| 7332 | `cq9b_sync` |  |
| 7338 | `cq9b_last_min` |  |
| 7345 | `cq9b_multi` |  |
| 7366 | `cq9b_cap_end` |  |
| 7376 | `cq9b_frame` |  |
| 7436 | `cq9b_draw` | "CAPITAN" over his head, gold |
| 7460 | `cq13h_on` |  |
| 7462 | `cq13h_name` | #define CQ13H_MUL (getenv("TT_VS_OLDC35D") ? 3 : 5) /* (C35D) the AI hero's health: x5 (was x3) |
| 7463 | `cq13h_restore` | his health as before, if he is still the one we raised |
| 7473 | `cq13h_sync` |  |
| 7482 | `cq13h_tally` |  |
| 7483 | `cq13h_credit` | k felled someone: one more on his tally |
| 7497 | `cq13h_watch` | everyone who fights: up -&gt; down, and who did it |
| 7520 | `cq13h_real_lurtz` |  |
| 7526 | `cq13h_frame` |  |
| 7598 | `cq13h_damage` | the hero's blows x1.5 |
| 7608 | `c35d_hero_blow` | (C35D) a hero fells a soldier in 2 blows |
| 7626 | `cq13h_draw` | the hero's name over his head: gold for theirs, green for ours |
| 7662 | `cq10l_on` |  |
| 7663 | `cq10l_sync` |  |
| 7669 | `cq10l_damage` |  |
| 7678 | `cq10l_frame` |  |
| 7734 | `cq10l_draw` | "CORNETA n" over his head, orange; at the screen's edge when out of sight |
| 7758 | `cq10n_on` |  |
| 7759 | `cq10n_sync` |  |
| 7765 | `cq10n_damage` | (the wounded one takes half: time to reach him) |
| 7771 | `cq10n_frame` |  |
| 7828 | `cq10n_draw` | "HERIDO n" over him, green; "SALVANDO n%" while player 1 is by him; at the edge out of sight |
| 7853 | `cq10o_on` |  |
| 7854 | `cq10o_sync` |  |
| 7860 | `cq10o_heal` |  |
| 7877 | `cq10o_frame` |  |
| 7931 | `cq10o_draw` | "CHAMAN" over him, purple (pale while he heals); at the screen's edge out of sight |
| 7954 | `cq10p_on` |  |
| 7955 | `cq10p_sync` |  |
| 7963 | `cq10p_restore` | his health as before |
| 7973 | `cq10p_credit` | one of ours fell to k |
| 7992 | `cq10p_watch` | our soldiers: up -&gt; down, and who did it |
| 8013 | `cq10p_frame` |  |
| 8069 | `cq10p_draw` | "VETERANO n" over him, red-orange; at the screen's edge out of sight |
| 8090 | `cq10r_on` |  |
| 8091 | `cq10r_assist` |  |
| 8106 | `cq10r_frame` |  |
| 8147 | `cq10s_on` |  |
| 8148 | `cq10s_pay` |  |
| 8157 | `cq10s_frame` |  |
| 8190 | `cq10t_frame` | (CQ10T) the lead changes, called: by 3 tickets or more, 25 s apart at least |
| 8214 | `cq10u_frame` | (CQ10U) the capture's last seconds: one of ours falling (red), one almost ours (green) |
| 8242 | `cq10z_frame` | (CQ10Z) the half-time report: tickets and points held, once, at half the battle |
| 8262 | `cq11a_frame` | (CQ11A) the battle's arc: the widest lead and the deepest hole in tickets, for the results |
| 8275 | `cq11a_ok` |  |
| 8278 | `cq11b_frame` | (CQ11B) player 1's lives: time alive in play, the 3 and 6 minute marks, the longest and the average for the results |
| 8309 | `cq11b_ok` |  |
| 8310 | `cq11b_line` |  |
| 8320 | `cq11c_last` | (CQ11C) the last point: one short of domination, either way -- told 2.5 s late, 40 s between two of a kind |
| 8343 | `cq9n_on` | (CQ9N) the war cry: player 1's third kill in a row heals his soldiers near and fires them up |
| 8344 | `cq9n_cry` |  |
| 8364 | `cq9n_damage` | (in cq9c_damage: the blow's maker already found) |
| 8380 | `cq9c_on` |  |
| 8381 | `cq9c_sync` |  |
| 8389 | `cq9c_frame` |  |
| 8419 | `cq9c_damage` |  |
| 8439 | `cq9l_count` | static int cq9l_mine; static uint32_t cq9l_epoch; /* (CQ9L2) the crates taken (defined with CQ9L) |
| 8440 | `cq9f_medals` | (CQ9F) "MEDALLAS: A, B, C" or 0 |
| 8478 | `cq11d_parse` |  |
| 8486 | `cq11d_io` | 0: read the file (none: an empty table); 1: write it whole. 1 if it went well |
| 8535 | `cq11d_find` |  |
| 8543 | `cq11d_kills` |  |
| 8544 | `cq11d_frame` |  |
| 8562 | `cq11d_end` |  |
| 8578 | `cq11d_ok` |  |
| 8581 | `cq11e_first` | (CQ11E) first blood: the battle's first death, told once |
| 8600 | `cq11f_on` | (CQ11F) the bow (as SV's F11C): a kill 7 u off within 3 s of an arrow loosed is the bow's; 3, 6, 9... in a row pay arrows and a ticket (a merit at 6, 12...); a bow kill 20 u off is a long shot (45 s apart) |
| 8601 | `cq11f_frame` |  |
| 8611 | `cq11f_slain` |  |
| 8645 | `cq11g_damage` | (CQ11G) the flank (as SV's F11D): player 1's own blow on an enemy soldier still whole, struck from behind (its back to him, 6 u or nearer), lands twice; every 5th pays a ticket |
| 8670 | `cq11h_on` | (CQ11H) the sweep (as SV's F11E): 3 or more enemy soldiers player 1's own blows land on, 6 u or nearer, within 0.4 s of the first; 4 or more pay a ticket (30 s apart) |
| 8671 | `cq11h_damage` |  |
| 8684 | `cq11h_frame` |  |
| 8700 | `cq11i_damage` | (CQ11I) adrenaline (as SV's F11F): player 1 at a quarter of his health or less strikes half again as hard |
| 8719 | `cq11j_damage` | (CQ11J) the counter (as SV's F11G): the one whose blow just landed on player 1, struck back by him within 1.5 s, takes the blow twice; one counter a blow taken; every 10th pays a ticket |
| 8745 | `cq11k_damage` | (CQ11K) the finishing blow (as SV's F11H): player 1's own blow that would leave an enemy soldier at 15 % of its health or less finishes it; every 25th pays a ticket |
| 8768 | `cq11l_damage` | (CQ11L) the clean rhythm (as SV's F11I): every 8th blow player 1 lands on enemy soldiers in a row without taking one himself lands twice; every 10th critical pays a ticket |
| 8797 | `cq11m_damage` | (CQ11M) the bastion: inside a point his own side holds, player 1 takes a quarter less and strikes a quarter harder |
| 8822 | `cq11n_damage` | (CQ11N) the opening blow (as SV's F11K): player 1's first blow on an untouched enemy soldier lands half again as hard; every 30th pays a ticket |
| 8844 | `cq11o_damage` | (CQ11O) the pincer (as SV's F11L): player 1's blow on an enemy soldier one of his own soldiers struck less than 1.5 s ago lands 30 % harder; every 30th pays a ticket |
| 8873 | `cq11p_damage` | (CQ11P) in formation (as SV's F11M): with 2 or more of his own soldiers within 6 units, a blow on player 1 lands 15 % softer |
| 8904 | `cq11q_damage` | (CQ11Q) no let up (as SV's F11N): player 1's third and later blow in a row on the same enemy soldier (less than 2 s apart) lands 20 % harder; every 40th pays a ticket |
| 8929 | `cq11r_frame` | (CQ11R) the breather (as SV's F11O): player 1 below half health, no blow for 8 s and no enemy soldier within 10 units: 1 % of his health back a second, up to half |
| 8961 | `cq11s_damage` | (CQ11S) the charge (as SV's F11P): player 1's first blow on an enemy soldier in each life opens 10 s in which his blows land 25 % harder |
| 8983 | `cq11t_damage` | (CQ11T) grit (as SV's F11Q): player 1 struck 3 times with less than 1.5 s between blows takes half damage for 3 s (then 10 s before it can come again) |
| 9009 | `cq11u_damage` | (CQ11U) covering fire (as SV's F11R): player 1's blow on an enemy soldier that struck one of his side's soldiers in the last 3 s lands 30 % harder |
| 9041 | `cq10y_grade` |  |
| 9048 | `cq9c_line` | the results' i-th line: its colour, 0 past the last |
| 9090 | `cq9g_on` |  |
| 9091 | `cq9g_sync` |  |
| 9092 | `cq9g_arm` |  |
| 9102 | `cq9g_frame` |  |
| 9136 | `cq9f_on` |  |
| 9137 | `cq9f_watch` | a point of ps' lost since the last frame, or -1 |
| 9147 | `cq9d_on` |  |
| 9148 | `cq9d_sync` |  |
| 9154 | `cq14l_objective_stamp` | cq9d_kind = 0; cq9f_end = 0; cq9f_retaken = 0; memset(cq9f_prev, 0x7F, sizeof cq9f_prev); /* (CQ9F) |
| 9161 | `cq9d_frame` |  |
| 9213 | `cq9d_hud` |  |
| 9227 | `cq10i_on` | (CQ10I) to the fight: 12 s with no foe within 25 u -- a mark on the nearest fight |
| 9228 | `cq10i_frame` |  |
| 9266 | `cq10i_draw` |  |
| 9291 | `cq9e_on` |  |
| 9292 | `cq9e_sync` |  |
| 9297 | `cq9e_who` | a blow's maker: an arrow's, its owner |
| 9303 | `cq9e_frame` |  |
| 9350 | `cq9e_slain` | an enemy player 1 slew |
| 9364 | `cq9e_draw` | "VENGANZA" over the nemesis, red |
| 9382 | `cq9r_hud` | (CQ9R) low health: where to heal |
| 9417 | `cq9l_on` |  |
| 9418 | `cq9l_place` |  |
| 9439 | `cq9l_frame` |  |
| 9492 | `cq9l_draw` |  |
| 9517 | `cq9j_on` |  |
| 9518 | `cq9j_update` |  |
| 9542 | `cq9j_extra` |  |
| 9547 | `cq9j_draw` |  |
| 9571 | `cq9i_on` |  |
| 9572 | `cq9i_sync` |  |
| 9576 | `cq9i_bar` | once a second, each point: the bar it moves to |
| 9605 | `cq9i_draw` |  |
| 9630 | `cq9h_draw` | (CQ9H) the objective's mark in the world |
| 9652 | `cq6s_capture` |  |
| 9662 | `cq6s_low_check` | (C6S) a quarter of the tickets left: once per side |

## `twotowers/src/versus_conquest_b48_nav.inc` (3)

| Line | Function | Comment |
|---:|---|---|
| 31 | `cq48_move_record` |  |
| 341 | `ia_side` |  |
| 343 | `ia7_bomber` |  |

## `twotowers/src/versus_end10.inc` (1)

| Line | Function | Comment |
|---:|---|---|
| 6 | `vs10e_draw` | (The128ReBits v2, B10b) the end of a match: under the results' panel the MVP and three buttons -- A Rematch (the same * match again, tt_vs_restart_req = 1), X Swap sides (back to the Versus menu, the heroes of the two sides swapped, all ready), * B Change her… |

## `twotowers/src/versus_hit_assist.inc` (5)

| Line | Function | Comment |
|---:|---|---|
| 10 | `vs_hit_assist_on` | its maker's @FlagAttacking (+0x466) is up: player 1's from the box's first frame, the others' (their own motions in * player 1's hero machine) for 100-150 ms of it. Bot runs (b9an): 2 swings in 3 by players 2-4 passed a foe within reach * in front, untouched;… |
| 11 | `vs_hit_flag_on` | its maker's @FlagAttacking (+0x466) is up: player 1's from the box's first frame, the others' (their own motions in * player 1's hero machine) for 100-150 ms of it. Bot runs (b9an): 2 swings in 3 by players 2-4 passed a foe within reach * in front, untouched;… |
| 13 | `vs_hit_flag_begin` | sub_000BE0D0: player 2-4's box tested with the flag up (1), to be put back after (vs_hit_flag_end) |
| 23 | `vs_hit_flag_end` |  |
| 24 | `vs_hit_assist_end` |  |

## `twotowers/src/versus_hit_feel.inc` (8)

| Line | Function | Comment |
|---:|---|---|
| 11 | `vs_feel_off` | - TT_VS_NOHITSTOP: a hit-stop -- the world's time slowed to TT_VS_HITSTOPK (0.15) for TT_VS_HITSTOPMS (60 ms; a heavy * blow, 12 per cent of his health or more, 1.6 times that), only when a person struck or was struck (TT_VS_HITSTOPALL: the * CPU's blows amon… |
| 16 | `vs_feel_col` | (a slot's head marker colour, ABGR, as coop_tags) |
| 23 | `vs_feel_timek` | the world's time this frame (tt_frametime): 1, or the hit-stop's |
| 31 | `vs_feel_rumble` |  |
| 38 | `vs_feel_hit` |  |
| 62 | `vs_feel_frame` | each frame, after the blows (vs4_frame): the health each fighter lost |
| 78 | `vs_feel_tagcol` | a head marker's colour (coop_tags): white for a moment when he is hit |
| 85 | `vs_feel_draw` | the numbers (after the head markers, tt_coop_hud_pre): the template a HUD text element |

## `twotowers/src/versus_ia_nativa.inc` (17)

| Line | Function | Comment |
|---:|---|---|
| 18 | `ia_log` | remembers the admission; ia2_tick, 120 ms / 700 ms / 1.5 s later, puts the target back, drops a leader * that is not a character and refills the arrows (OnSpawn does not: word +0x304, max +0x306). * ia2_recent lets the order dedupes (IA1, CQ14O, cq_engage) re… |
| 19 | `ia_is_char` | remembers the admission; ia2_tick, 120 ms / 700 ms / 1.5 s later, puts the target back, drops a leader * that is not a character and refills the arrows (OnSpawn does not: word +0x304, max +0x306). * ia2_recent lets the order dedupes (IA1, CQ14O, cq_engage) re… |
| 40 | `ia4_archer` | IA4 An archer (arrows left: word +0x304, max +0x306) chased into melee never shoots: its brain's MOVEOUT walks to a * fire point and only aims on ARRIVED, and every chase cancels that walk. With the target 3-25 u away, in sight * and less than 8 u above/below… |
| 47 | `ia4_in_range` |  |
| 58 | `ia1_live` |  |
| 65 | `ia1_slot` |  |
| 84 | `ia1_keep` | 1: the running chase of this brain already goes to this hero, is younger than 6 s and is making progress (or is * younger than 1.5 s): re-sending it would only cancel it. |
| 101 | `ia1_chase` |  |
| 130 | `ia2_note` |  |
| 144 | `ia2_recent` |  |
| 153 | `ia2_fix` |  |
| 182 | `ia2_tick` |  |
| 212 | `ia6_tick` | IA6 Three engine rules only ever served P1 (INFORME_IA_NATIVA): * - the 15 u bubble (float 0x43B1C8, set at 0x97DDA): inside it a candidate of the attacker's own team scores x0.1 * (0x58A99), so soldiers near P1 ignore each other; 0 turns it off (the test ski… |
| 236 | `ia8_bad_target` | IA8 A soldier whose brain target (+0x98) is not a character - the Courtyard's escuderos get BarricadeTargetMelee2, * a @SetDamageProxy stand-in, and swing at the air - gets a real one: in Survival the nearer hero, in Conquest * the nearest rival (versus_conqu… |
| 244 | `ia8_alive` | return MEM32(t) != 0x1741C0u; /* a character of a class the lists missed is left alone |
| 249 | `ia8_retarget` | Target, alert, leader and chase on t. |
| 259 | `ia8_sv_tick` |  |

## `twotowers/src/versus_ko.inc` (7)

| Line | Function | Comment |
|---:|---|---|
| 3 | `vs_b3_draw` | The128ReBits mod: settled KO actors stop updating until the next round. |
| 4 | `vs_b3_read_alpha` |  |
| 5 | `vs_b3_alpha` |  |
| 10 | `vs_b3_ko_step` |  |
| 52 | `vs_b3_ko_hidden` |  |
| 53 | `vs_b3_ko_frozen` |  |
| 59 | `vs_b3_unko_all` |  |

## `twotowers/src/versus_metrics.inc` (3)

| Line | Function | Comment |
|---:|---|---|
| 10 | `vs_metrics_reset` |  |
| 16 | `vs_metrics_hit` |  |
| 39 | `vs_metrics_frame` |  |

## `twotowers/src/versus_survival.inc` (449)

| Line | Function | Comment |
|---:|---|---|
| 23 | `sv_old20` |  |
| 78 | `sv10p` |  |
| 86 | `sv_cleared` | (B20) the last wave cleared; none: 0 |
| 103 | `sv_old21` |  |
| 106 | `sv_old22` | (B22) the whole map (no arena profile), a new wave anywhere on it, and lives: a fall with no one to stand by you spends one, * up again at a random point of the map. TT_VS_OLD22=1: as in B21; TT_VS_SVARENA=1: the arena kept; TT_VS_SVLIVES: how many (2) |
| 107 | `tt_vs_sv_whole` | (B22) the whole map (no arena profile), a new wave anywhere on it, and lives: a fall with no one to stand by you spends one, * up again at a random point of the map. TT_VS_OLD22=1: as in B21; TT_VS_SVARENA=1: the arena kept; TT_VS_SVLIVES: how many (2) |
| 110 | `sv_old23` | (B23) a playtest: the orcs on your track (the hunt), one thing a wave at most, said plainly, one event a wave at most; * alone, no P2 on the HUD; the camera nearer and lower, as the game's own. TT_VS_OLD23=1: as in B22 |
| 111 | `sv_old24` | (B23) a playtest: the orcs on your track (the hunt), one thing a wave at most, said plainly, one event a wave at most; * alone, no P2 on the HUD; the camera nearer and lower, as the game's own. TT_VS_OLD23=1: as in B22 |
| 113 | `sv_old25` | (B25) leave all earlier opt-outs intact, including their historical behaviour. |
| 114 | `sv_oldhunt25` | (B25) leave all earlier opt-outs intact, including their historical behaviour. |
| 115 | `sv_move25` |  |
| 128 | `sv_event_enabled25` |  |
| 136 | `sv_hold_active25` |  |
| 144 | `sv_zones` |  |
| 145 | `sv_zone_open` |  |
| 154 | `sv_gate_open` |  |
| 169 | `sv_evil` |  |
| 171 | `sv_patrol` |  |
| 173 | `sv_rand` |  |
| 174 | `sv_on` |  |
| 175 | `sv_solo` | (B20) alone: P2 out |
| 177 | `sv_fix25` | B25 fixes: selection is valid before vs_have/countdown/placed_lv. |
| 179 | `sv_p2_block25` |  |
| 189 | `sv_p2_hide25` |  |
| 199 | `sv_ally25` |  |
| 206 | `sv_allies25` |  |
| 232 | `sv_variant_kind25` | Names come from local placement/actor objects, never a donor model. * Captain admission is conservative: only a run starting on a boss wave. * At most VARMAX distinct actors per wave; survival never recycles variants. |
| 248 | `sv_variant_actor25` |  |
| 254 | `sv_variant_ok25` |  |
| 273 | `sv_variants25` |  |
| 286 | `sv_noup` |  |
| 287 | `sv_noloot` |  |
| 289 | `sv_dn` | down in the game (alone, P2's own downing is no fall) |
| 290 | `sv_bench` | (B20) alone: P2 out of the game -- held down (his hits off), not drawn, set far off at each wave |
| 301 | `sv_bench_away` |  |
| 308 | `sv_msg` |  |
| 309 | `sv_find` |  |
| 310 | `sv_is_foe` |  |
| 314 | `tt_sv_mute_emitter` | No camera/frustum test: an ordinary orc behind the camera still speaks. * Only the caller with a proven actor in ESI may call this predicate. * This prevents NEW emissions; already-started voices have no actor handle here. |
| 329 | `sv44_play` | B44: experimental gameplay requires an explicit exact value of 1. |
| 336 | `sv44_notice` |  |
| 368 | `sv41_on` |  |
| 375 | `sv41_diff` |  |
| 383 | `sv42_safe` | B42A safety has its own rollback, independent from score and pace. |
| 384 | `sv41_cap` | B42A safety has its own rollback, independent from score and pace. |
| 398 | `sv_f4d` | (F4D) the 5.4 curve in normal play |
| 399 | `sv_f4d_wave` | static int sv_f4d(void) { return !getenv("TT_VS_OLDF4D") && !sv44_play(); } /* (F4D) the 5.4 curve in normal play |
| 400 | `sv41_refill` | static int sv_f4d(void) { return !getenv("TT_VS_OLDF4D") && !sv44_play(); } /* (F4D) the 5.4 curve in normal play |
| 423 | `sv42_number` |  |
| 435 | `sv42_record_line` |  |
| 446 | `sv42_record_merge` |  |
| 494 | `sv44_records_impl` |  |
| 605 | `sv41_records` |  |
| 636 | `sv41_award` | static int sv10u_near; /* (F10U) "in sight" said this run |
| 660 | `sv41_begin` |  |
| 682 | `sv41_health` |  |
| 694 | `sv41_clear` |  |
| 709 | `sv_note` | the level's enemies as they are first seen standing: their own health kept |
| 719 | `sv_owner` | (B24) the spawner whose ready list holds him (a node: +4 the next, +0xC the character), or 0 |
| 726 | `sv_hp_for` | an orc's health this wave |
| 757 | `sv42_boss_on` |  |
| 758 | `sv42_boss_say` |  |
| 765 | `sv12b_boss_wave` | (SV12B) the boss waves: every third wave played (TT_VS_OLDSV12B=1: every fifth wave) |
| 771 | `sv12b_boss_n` | (SV12B) which boss of the run: 1, 2... |
| 772 | `sv42_boss_name` | static int sv12b_boss_n(void) { return getenv("TT_VS_OLDSV12B") ? sv_wave / 5 : (sv_wave - sv_base) / 3; } /* (SV12B) which boss of the run: 1, 2... |
| 778 | `sv42_boss_reset` |  |
| 784 | `sv42_boss_percent` | sv42_escorts = sv42_escort_goal = sv42_boss_on() && sv_boss_required ? 2 + ((sv12b_boss_n() &gt; 0 ? sv12b_boss_n() : 1) - 1) % 3 : 0; /* (SV12B) |
| 791 | `sv42_escort` |  |
| 899 | `sv_foe_dmg` | (tt_vs_hit_by_foe) an orc's blow on a hero this wave |
| 928 | `sv_alive` |  |
| 933 | `sv_spot_add_pt` | Where the slain get up: ground a character has stood on -- the orcs where the level put them, then where orcs and heroes * walked (every 2.5 s, 3 units apart at least, 64 kept). (The arenas' few points of their own put them all on one spot, * and a random poi… |
| 942 | `sv_spot_add` |  |
| 943 | `sv_spot_sample` |  |
| 953 | `sv_spot_pick` | a place lo..hi from the nearer hero, at random (else the nearest to lo past lo/2) |
| 979 | `sv_spot` |  |
| 990 | `sv_pm_walk25` | (B25) walkable cell (0 or 2, as tt_vs_set_pm) on pathmap pm |
| 1001 | `sv_pm_near25` | (B25) the pathmap of the hero nearest p (~0: none) |
| 1010 | `sv_pm_ok25` | (B25) on the hero's pathmap (any spot when he has none) |
| 1012 | `sv_gdump25` | (B25 research, TT_VS_SVGRAPH) one dump per brain graph |
| 1034 | `sv_put` |  |
| 1058 | `sv_ruins_ok25` | (B25) heroes stay put now: only the closed ruins are kept out, not the zones |
| 1060 | `sv_distance25` | static int sv_ruins_ok25(const float *p) /* (B25) heroes stay put now: only the closed ruins are kept out, not the zones |
| 1070 | `sv_ground25` |  |
| 1076 | `sv_hidden25` |  |
| 1099 | `sv_candidate25` |  |
| 1107 | `sv_spot25` |  |
| 1160 | `sv_fetch25` | static unsigned sv_fetchnone25; /* (B25) fetch rounds with no spot found |
| 1180 | `sv_fin3_spot` | (FIN3) by a hero, behind him if it can, on ground a ray finds at his height and his pathmap |
| 1199 | `sv_u203w` | (U203W) an orc dropping through the floor (Westfold) goes back to a hidden spot at once |
| 1220 | `sv_onscreen25` |  |
| 1227 | `sv_pull25` | (B25) an orc that does not come is walked to the hero by us, off screen only |
| 1269 | `sv_walktrace25` | (B25 research, B25_CAMINAR.md 8) |
| 1289 | `sv_heal` |  |
| 1300 | `sv_ammo` |  |
| 1306 | `sv_ammo_add` |  |
| 1315 | `sv_revive` | a fallen hero up, at half health |
| 1325 | `sv_rise` | (B22) a life spent: the fallen up again at a random point of the map, away from the orcs |
| 1353 | `sv12_lean_init` | (SV12A) the lean Survival: the F9-F11 specials off through their own switches; TT_VS_OLDSV12=1 all on as before |
| 1368 | `sv9_on` | (F9A) Black Ops' power-ups: the loot on the ground, taken by stepping on it; new kinds. TT_VS_OLDF9A=1: off |
| 1392 | `sv9c_on` | static int sv9c_bcombo[2], sv9c_trials, sv9c_boxes; /* (F9C) the end's stats |
| 1395 | `sv9d_on` | static int sv9d_sharp, sv9d_carriers; /* (F9D) the blade's level (player 1), carriers slain |
| 1399 | `sv9e_on` | static void sv9e_frame(uint32_t now); /* (F9E) |
| 1433 | `sv10q_taken` | (F10Q) one role per orc: is he already a special (carrier, banner, sapper, named nemesis, horn, shaman)? |
| 1447 | `sv9d_hit` | a blow player 1 landed: the blade's extra; the health after |
| 1458 | `sv9x_hit` | (F9X) MIRUVOR: a blow player 1 landed +50 %; the health after |
| 1469 | `sv9_name` |  |
| 1476 | `sv9_col` | ABGR |
| 1481 | `sv9_ok` |  |
| 1499 | `sv9_roll` |  |
| 1514 | `sv9_spawn` | the loot laid where the orc fell |
| 1531 | `sv9_frame` | taken by stepping on it; gone after 25 s |
| 1558 | `sv9_apply_new` | the kinds Black Ops lent: WRATH, BOUNTY, ATHELAS |
| 1615 | `sv_loot_end` | Finish timed loot also on replacement, wave reset and run end: no lost measurements. |
| 1625 | `sv_loot_clear` |  |
| 1634 | `sv9r_shield` | (F9R) 1: a blow on a hero under the cloak, to be 0 |
| 1640 | `sv_loot_frame` |  |
| 1744 | `sv_upgrade` | (F8J) an element colour is ABGR; TT_VS_OLDF8J=1: the old (red and blue swapped) value |
| 1766 | `sv_loot` |  |
| 1804 | `sv_drop` | a slain orc's reward, now and then (an elite: always) |
| 1817 | `sv_boss_slain` |  |
| 1839 | `sv42_boss_tick` |  |
| 1876 | `sv13g_keep` | (SV13G) the boss parked/lost mid-fight: the next one keeps the health left, not a full new bar. TT_VS_OLDSV13G=1: the old full bar. |
| 1885 | `sv_boss_frame` |  |
| 1927 | `sv_mech3_announcements` |  |
| 1940 | `sv_kill` | (the slain tracker) an orc slain: whose, the kill counted |
| 1998 | `sv_note_hit` |  |
| 2007 | `sv_pick_wave` | the wave's kind and boon, drawn |
| 2061 | `sv_tone25` | B25: a short brass-like horn, generated once, no external WAV dependency. * Host APU only; all guest game calls below go through tt_gcall. |
| 2084 | `sv_snd_rd25` |  |
| 2086 | `sv_snd_file25` |  |
| 2098 | `sv_snd_load25` |  |
| 2134 | `sv_snd_play25` |  |
| 2148 | `sv_sfx25` |  |
| 2178 | `sv_event_horn25` |  |
| 2184 | `sv_event_hero25` |  |
| 2191 | `sv_event_begin25` |  |
| 2209 | `sv_event_spots25` | Exact radius for AMBUSH; compact files for the others. A rear arc is the * camera-safe part of the ring: a full 360-degree circle would be visible. * HORDE saves a world direction, never picks another side for later batches. |
| 2233 | `sv_event_batch25` |  |
| 2305 | `sv_event_frame25` |  |
| 2340 | `sv8e_hint` | (F8E) after "WAVE N: KIND", what the kind does |
| 2355 | `sv_wave_start` | (vs_round_start) the next wave: its text in t |
| 2525 | `sv_cap` | at most so many standing (the first waves lighter); (B20) alone: 2 + N |
| 2534 | `sv_hero` |  |
| 2535 | `sv_near_d` | (B21) the nearer hero standing to p: how far, which |
| 2542 | `sv_dir` | (B21) which way p is from hero w, as the camera looks (as vs_cpu_stick) |
| 2552 | `sv_cache_name` |  |
| 2553 | `sv_say_ev` |  |
| 2554 | `sv_standing` |  |
| 2555 | `sv_ev_start` |  |
| 2585 | `sv_ev_frame` | (B21, sv_frame) the wave's events: one drawn when due, the one under way followed |
| 2630 | `sv_ev_line` | (B21) the line on screen while an event is under way |
| 2647 | `sv_hold_draw25` |  |
| 2667 | `sv13_status` | (SV13A) the wave's line said only "QUEDAN N": the boss (name, health, rage) and this wave's boon now stay on it. * Playtest 11-28: "no hay bosses, no hay bonificacion por rondas" -- both existed, neither was on screen. TT_VS_OLDSV13A=1: off |
| 2679 | `sv41_draw` |  |
| 2825 | `sv9o_nudge` | (F9O) none on another |
| 2840 | `sv_draw` | (B21, the HUD as the damage numbers) the event's mark: "!" over the banner-bearer, "V" over the cache |
| 2889 | `sv_far_d` | (B23) the hunt (a playtest: "the enemies should know where you are and come after you, as the zombies of Black Ops"): * every 0.5 s each orc standing is set on the nearer hero in the game (the game's target setter 0x53AE0, thiscall, as the * co-op's threat st… |
| 2890 | `sv_pm_join25` | (B25) the orc onto its hero's pathmap, when that one has its spot |
| 2898 | `sv_f4c_busy` | (F4C) the attackers a hero has now: standing orcs within 14 u whose brain is in attack mode on him (c+0x108 set) |
| 2909 | `sv_hunt` | static float sv_f4g_reach = 2.5f; static uint32_t sv_f4g_gap = 1500u; static int sv_f4g_far; /* (F4G) |
| 3172 | `sv45_sites` |  |
| 3188 | `sv26_skip26` |  |
| 3189 | `sv26_skipdump26` |  |
| 3213 | `sv26_gate26` |  |
| 3214 | `sv26_checkpoint26` |  |
| 3216 | `sv26_option26` |  |
| 3221 | `sv26_on` |  |
| 3233 | `sv26_total26` |  |
| 3235 | `sv26_zone` |  |
| 3255 | `sv26_open_point` |  |
| 3259 | `sv26_reachable26` | Enemy eligibility only; the heroes still use sv26_open_point unchanged. |
| 3270 | `sv26_enemy_point26` |  |
| 3272 | `sv26_xyz26` |  |
| 3274 | `sv26_distance` |  |
| 3281 | `sv26_nearest26` |  |
| 3283 | `sv26_foe26` |  |
| 3286 | `sv26_find26` |  |
| 3288 | `sv26_active` |  |
| 3295 | `sv26_count` |  |
| 3297 | `sv26_cap` |  |
| 3309 | `vs_bad_npc_ground` | Require a persistent bad position before recovering an actor. |
| 3314 | `sv26_ground26` |  |
| 3332 | `sv_f4e_hidden` | static int sv_f4e_occl; /* (F4E) set: a spot the frustum holds but a wall or the ground hides counts as unseen |
| 3341 | `sv26_seen` |  |
| 3363 | `sv26_weapons26` |  |
| 3385 | `sv_f4j_on` | (F4J) spawn spots whose orc got stuck, banned for 45 s |
| 3387 | `sv_r3_trap` | static struct { float p[3]; unsigned lv; } sv_r3_ban[32]; static unsigned sv_r3_n; /* (REV3S) spots where an orc was trapped: banned for the level |
| 3389 | `sv_r3_banned` |  |
| 3398 | `sv26_park26` |  |
| 3426 | `sv26_register26` |  |
| 3445 | `sv26_scan26` |  |
| 3468 | `sv26_view26` |  |
| 3485 | `sv26_credit` |  |
| 3495 | `sv26_assigned26` |  |
| 3508 | `sv26_candidate26` | (B35) TT_VS_SV26CANDLOG: each candidate site and why it failed (first 4000) |
| 3523 | `sv_f4h_on` |  |
| 3524 | `sv_f4h_open` |  |
| 3525 | `sv_f4h_reach` | 1 reachable, 0 not, -1 unknown |
| 3564 | `sv26_candraw26` |  |
| 3658 | `sv41_drought_candidate` |  |
| 3662 | `sv41_drought` |  |
| 3763 | `sv45_pick` | {5u, {-13.010f, -460.140f, 21.830f}}, /* successes 1; cell -3,-77,3 |
| 3791 | `sv26_spot26` |  |
| 3924 | `sv26_admit` |  |
| 4200 | `sv26_reset` |  |
| 4234 | `sv26_place` |  |
| 4295 | `sv26_round26` |  |
| 4330 | `sv26_hit26` |  |
| 4334 | `sv26_invalidate26` |  |
| 4348 | `c6e_on` | static int c6e_any; /* (C6E) the shop opened with BACK, away from its spots |
| 4354 | `sv30_restore` |  |
| 4365 | `sv30_enabled` |  |
| 4373 | `sv30_reset` |  |
| 4384 | `sv30_drop` |  |
| 4401 | `sv30_xp` | static double sv8h_gain; static uint32_t sv8h_t; /* (F8H) the points just gained, and when |
| 4425 | `sv9_bonus` | (F9A) points given outright, shown as "+N" (F8H) |
| 4433 | `sv9_pts_ok` |  |
| 4438 | `sv9b_on` | static int sv9b_chain[2], sv9b_kind, sv9b_ready, sv9b_state, sv9b_goal, sv9b_ri, sv9b_best; /* state: 0 running, 1 done, 2 failed |
| 4441 | `svdir_on` | (F10G) the event director: a few specials a wave, 8 s apart |
| 4442 | `svdir_sync` |  |
| 4443 | `svdir_hold` | 1: another special began under 8 s ago |
| 4449 | `svdir_full` | 1: the wave has its specials (F9B's trial counts) |
| 4459 | `svdir_mark` |  |
| 4460 | `sv9b_reward` |  |
| 4475 | `sv9b_fail` |  |
| 4481 | `sv9b_wave_start` |  |
| 4488 | `sv9b_frame` |  |
| 4512 | `sv9b_kill` |  |
| 4542 | `sv9b_wave_done` |  |
| 4549 | `sv9b_hud` | never more than it wrote |
| 4557 | `sv9b_hud1` |  |
| 4577 | `sv30_observe` | Learn only IDs actually queried by native combat branches, never arbitrary * shop IDs (life/arrow capacity are not established). The ranges are already * documented by coop_moves_hero_swap in manual.c. |
| 4590 | `sv30_combo` |  |
| 4600 | `sv30_shop_point` | Reuse the same seed order, ray, rings and angles as placement, without * editing it. Exactly three sites: Z1, Z2 and last zone, for each B26 map. |
| 4621 | `sv30_gatefree` |  |
| 4632 | `sv30_gate_ready` |  |
| 4641 | `sv30_atgate` | Detect the actual zone boundary from the unchanged zone classifier. * No hardcoded portal coordinates; probe 4 u around P1, at his own height. * Restrict to the current frontier: an old shared border cannot open remotely. |
| 4652 | `sv30_probe_gate` |  |
| 4701 | `sv9t_price` | (F9T) the box's price now: 100 at the fair |
| 4706 | `sv9c_isbox` |  |
| 4707 | `sv9c_up` | one random upgrade for P1: its index, or -1 when none is left |
| 4717 | `sv9c_box` |  |
| 4756 | `sv9d_rows` | static int sv9l_on(void); /* (F9L) the oil trap's row |
| 4757 | `sv9d_issharp` | static int sv9l_on(void); /* (F9L) the oil trap's row |
| 4758 | `sv9d_price` |  |
| 4759 | `sv9d_buy` |  |
| 4772 | `sv9d_text` |  |
| 4778 | `sv9d_frame` |  |
| 4826 | `sv9d_kill` |  |
| 4838 | `sv9d_draw` | "BOTIN" over the carrier, gold |
| 4862 | `sv9e_up` | one random upgrade for w: its index, or -1 |
| 4872 | `sv9e_place` |  |
| 4892 | `sv9e_frame` |  |
| 4946 | `sv9e_hud` | " - RELIQUIAS 1/3 52 S", never more than it wrote |
| 4955 | `sv9e_draw` |  |
| 4984 | `sv9f_on` | static int sv10r_blk[SV_MAXF], sv10r_broke; /* (F10R) the shield: blows blocked; shields broken |
| 4985 | `sv9f_trait` | 0 BLINDADO, 1 REGENERA, 2 FURIOSO, 3 ESCUDO (F10R); -1 none |
| 4993 | `sv9f_hit` | the health after the trait |
| 5035 | `sv9f_label` | the trait's name over the bar |
| 5072 | `sv9g_on` |  |
| 5073 | `sv9g_place` |  |
| 5092 | `sv9g_frame` |  |
| 5124 | `sv9g_kill` |  |
| 5130 | `sv9g_hud` | " - EN PODER", never more than it wrote |
| 5138 | `sv9g_draw` |  |
| 5163 | `sv9i_on` | (F9I) the nemesis |
| 5164 | `sv9i_who` | a blow's maker among the orcs: an arrow's, its owner |
| 5171 | `sv9i_frame` |  |
| 5200 | `sv9i_kill` |  |
| 5211 | `sv9i_draw` |  |
| 5239 | `sv9j_on` |  |
| 5240 | `sv9j_blow` |  |
| 5247 | `sv9j_frame` |  |
| 5290 | `sv9k_on` |  |
| 5291 | `sv9k_wave_start` | (F9K2) up, they stay |
| 5292 | `sv9k_place` | static void sv9k_wave_start(void) { if (getenv("TT_VS_OLDF9K2")) { sv9k_up = 0; sv9k_in = 0; sv9k_held = 0; sv9k_t = 0; } sv9k_wave = -1; } /* (F9K2) up, they stay |
| 5309 | `sv9k_frame` |  |
| 5343 | `sv9k_hud` | " - AGUILAS 62 S" / " - EXTRACCION 8 S" |
| 5352 | `sv9k_draw` |  |
| 5381 | `sv9n_on` |  |
| 5382 | `sv9n_live` |  |
| 5383 | `sv9n_foe_mult` |  |
| 5384 | `sv9n_pts_mult` |  |
| 5385 | `sv9n_wave_start` |  |
| 5386 | `sv9n_heroes` |  |
| 5387 | `sv9n_place` |  |
| 5404 | `sv9n_frame` |  |
| 5448 | `sv9n_wave_done` |  |
| 5460 | `sv9n_hud` | " - PALANTIR 25" / " - PACTO" |
| 5470 | `sv9n_draw` |  |
| 5499 | `sv9l_on` |  |
| 5500 | `sv9l_istrap` |  |
| 5501 | `sv9l_text` |  |
| 5506 | `sv9l_buy` |  |
| 5522 | `sv9l_frame` |  |
| 5547 | `sv9u_on` | (F9U) the Phial of Galadriel (Cold War's field upgrade): player 1's kills fill it, D-pad down spends it |
| 5548 | `sv9u_kill` |  |
| 5559 | `sv9u_frame` |  |
| 5600 | `sv9x_on` | (F9X) the Ents' elixirs (Black Ops' GobbleGum): one every 3 waves from the 4th, D-pad left drinks it |
| 5601 | `sv9x_short` | (F9X) the Ents' elixirs (Black Ops' GobbleGum): one every 3 waves from the 4th, D-pad left drinks it |
| 5605 | `sv9x_long` |  |
| 5609 | `sv9x_guard` |  |
| 5614 | `sv9x_frame` |  |
| 5654 | `sv9y_on` | (F9Y) the last breath: a deadly blow leaves 1, then 3 s untouched and 30 % back; once in 2 waves a hero, from the 3rd |
| 5655 | `sv9y_last` | (F9Y) the last breath: a deadly blow leaves 1, then 3 s untouched and 30 % back; once in 2 waves a hero, from the 3rd |
| 5669 | `sv9y_frame` |  |
| 5688 | `sv9z_on` | (F9Z) where a blow came from: a red mark at the side of the screen, the orc out of sight |
| 5689 | `sv9z_edge` | (F9Z) where a blow came from: a red mark at the side of the screen, the orc out of sight |
| 5704 | `sv9z_note` |  |
| 5714 | `sv9z_draw` |  |
| 5744 | `sv10a_on` |  |
| 5745 | `sv10a_name` |  |
| 5752 | `sv10a_place` |  |
| 5771 | `sv10a_frame` |  |
| 5828 | `sv10a_draw` |  |
| 5855 | `sv10j_on` |  |
| 5856 | `sv10j_name` |  |
| 5860 | `sv10j_place` |  |
| 5880 | `sv10j_shoot` | one bolt from the engine: the orcs struck (0: none in its line, no bolt) |
| 5929 | `sv10j_frame` |  |
| 5972 | `sv10j_draw` |  |
| 6001 | `sv10l_on` |  |
| 6002 | `sv10l_foe_mult` |  |
| 6007 | `sv10l_frame` |  |
| 6050 | `sv10l_kill` |  |
| 6061 | `sv10l_draw` |  |
| 6088 | `sv10n_on` |  |
| 6089 | `sv10n_hero` |  |
| 6090 | `sv10n_aim` | the next volley at its hero, give or take 2.5 u; 0: he is gone |
| 6100 | `sv10n_land` |  |
| 6131 | `sv10n_frame` |  |
| 6155 | `sv10n_draw` |  |
| 6182 | `sv10s_on` |  |
| 6183 | `sv10s_pay` |  |
| 6197 | `sv10s_frame` |  |
| 6239 | `sv10s_reset` | (F10S) a new game |
| 6245 | `sv10t_wave_done` | (F10T) the swift wave: cleared under par (2.5 s an orc needed + 15 s), points |
| 6259 | `sv10v_kill` | (F10V) the run's kill milestones: 50, then each 100 -- a notice and points |
| 6271 | `sv10w_wave_done` | (F10W) the co-op rivalry: at a wave cleared, a change of kill leader (a lead of 3+) is told |
| 6288 | `sv10o_on` |  |
| 6289 | `sv10o_heal` |  |
| 6314 | `sv10o_frame` |  |
| 6349 | `sv10o_kill` |  |
| 6360 | `sv10o_draw` |  |
| 6385 | `sv10b_on` |  |
| 6386 | `sv10b_name` |  |
| 6390 | `sv10b_volley` |  |
| 6420 | `sv10b_frame` |  |
| 6471 | `sv10d_on` | (F10D) the named nemesis (Shadow of Mordor): the orc you did not avenge comes back, stronger each time he wins |
| 6472 | `sv10d_nm` | (F10D) the named nemesis (Shadow of Mordor): the orc you did not avenge comes back, stronger each time he wins |
| 6479 | `sv10d_ep` |  |
| 6492 | `sv10d_foe_mult` |  |
| 6499 | `sv10d_drop` |  |
| 6510 | `sv10d_up` | a level more (and his life up by 30 % if he stands) |
| 6522 | `sv10d_kill` |  |
| 6540 | `sv10d_frame` |  |
| 6593 | `sv10d_draw` |  |
| 6621 | `sv10e_on` | static float sv10e_p[3]; static uint32_t sv10e_out; /* (F10F) where to hold, since when out of it |
| 6622 | `sv10f_on` | static float sv10e_p[3]; static uint32_t sv10e_out; /* (F10F) where to hold, since when out of it |
| 6623 | `sv10e_short` |  |
| 6634 | `sv10e_close` |  |
| 6654 | `sv10e_kill` |  |
| 6668 | `sv10e_hit` |  |
| 6677 | `sv10e_frame` |  |
| 6747 | `sv10e_draw` |  |
| 6797 | `sv9l_hud` |  |
| 6805 | `sv9l_draw` |  |
| 6825 | `sv9v_on` | (F9V) the Shield of Rohan (Black Ops' buildable): three pieces from elites and bosses, then a shield that soaks blows |
| 6826 | `sv9v_kill` | (F9V) the Shield of Rohan (Black Ops' buildable): three pieces from elites and bosses, then a shield that soaks blows |
| 6838 | `sv9v_frame` |  |
| 6870 | `sv9v_absorb` |  |
| 6883 | `sv9v_draw` |  |
| 6904 | `sv9m_on` | (F9M) the banner bearer |
| 6905 | `sv9m_frame` |  |
| 6952 | `sv9m_kill` |  |
| 6973 | `sv9m_draw` |  |
| 6994 | `sv9w_on` | (F9W) the sapper of Isengard (Helm's Deep's bomb; Black Ops' exploding zombie): kill him far off, or he goes off by you |
| 6995 | `sv9w_kill` | (in sv_kill: the blast waits for the next frame) |
| 7002 | `sv9w_blast` |  |
| 7044 | `sv9w_frame` |  |
| 7101 | `sv9w_draw` |  |
| 7122 | `sv30_buy` |  |
| 7157 | `sv30_frame` |  |
| 7348 | `sv30_banner` |  |
| 7368 | `sv30_text16` |  |
| 7377 | `sv30_gate_draw` |  |
| 7408 | `sv26_complete` |  |
| 7422 | `sv26_hud` |  |
| 7451 | `sv_f4m_on` |  |
| 7452 | `sv_f4m_step` |  |
| 7479 | `sv26_pullstep26` |  |
| 7549 | `sv48_hide` | O3 S1/S2: gameplay is independent of SV48DIAG. |
| 7561 | `sv48_height` |  |
| 7577 | `sv48_reconcile` |  |
| 7607 | `sv48_reach` |  |
| 7634 | `sv26_tick` |  |
| 7960 | `sv26_sound` |  |
| 8009 | `sv28_old` | (B28) the closed zones' edge, seen and soft: the wall slides the hero along it (the step kept along the edge, only the * part into the closed zone taken off; INVESTIGACION_BARRERAS_B28.md D) instead of putting him back where he last stood, * and the game's ow… |
| 8010 | `sv28_flame` | (B28) the closed zones' edge, seen and soft: the wall slides the hero along it (the step kept along the edge, only the * part into the closed zone taken off; INVESTIGACION_BARRERAS_B28.md D) instead of putting him back where he last stood, * and the game's ow… |
| 8030 | `sv28_edge_pt` | the edge between open p and closed a (XY; p's height): 6 halvings |
| 8038 | `sv28_marks` | every 250 ms: of 12 ways around the hero, those whose ground 4.5 units off is a closed zone get a flame on the edge (3 at most) |
| 8054 | `sv28_ok` | an XY point open and standing (ground within 1.5 of z) |
| 8056 | `sv26_wall` |  |
| 8125 | `sv11a_watch` | (F11A) waves without falling: who went down this wave, the run paid at 3, 5, 10, 15... |
| 8135 | `sv11a_wave_done` |  |
| 8149 | `sv11b_watch` | (F11B) the boss on the clock: his coming seen here, his fall timed in sv11b_slain, the notice 2.5 s late |
| 8159 | `sv11b_slain` |  |
| 8180 | `sv11c_on` | (F11C) the bow: a kill 7 u off within 3 s of an arrow loosed is the bow's; 3, 6, 9... in a row (no blade kill between) pay points and 2 arrows back; one bow kill 20 u off a wave is a long shot |
| 8181 | `sv11c_watch` | (F11C) the bow: a kill 7 u off within 3 s of an arrow loosed is the bow's; 3, 6, 9... in a row (no blade kill between) pay points and 2 arrows back; one bow kill 20 u off a wave is a long shot |
| 8193 | `sv11c_kill` |  |
| 8231 | `sv11d_on` | (F11D) the flank: a hero's first blow on an orc still whole, struck from behind (its back to him, 6 u or nearer), lands twice and pays 40 |
| 8232 | `sv11d_hit` | (F11D) the flank: a hero's first blow on an orc still whole, struck from behind (its back to him, 6 u or nearer), lands twice and pays 40 |
| 8270 | `sv11e_on` | (F11E) the sweep: 3 or more orcs a hero strikes or slays 6 u or nearer within 0.4 s of the first |
| 8271 | `sv11e_note` | (F11E) the sweep: 3 or more orcs a hero strikes or slays 6 u or nearer within 0.4 s of the first |
| 8283 | `sv11e_hit` | (in the health loop: struck, still standing) |
| 8291 | `sv11e_frame` |  |
| 8312 | `sv11f_on` | (F11F) adrenaline: a hero at a quarter of his health or less strikes half again as hard |
| 8313 | `sv11f_hit` | (F11F) adrenaline: a hero at a quarter of his health or less strikes half again as hard |
| 8342 | `sv11g_on` | (F11G) the counter: the orc that has just struck a hero, struck back by him within 1.5 s, takes the blow twice |
| 8343 | `sv11g_hit` | (F11G) the counter: the orc that has just struck a hero, struck back by him within 1.5 s, takes the blow twice |
| 8377 | `sv11h_on` | (F11H) the finishing blow: a hero's blow that leaves an orc at 15 % of its health or less finishes it |
| 8378 | `sv11h_hit` | (F11H) the finishing blow: a hero's blow that leaves an orc at 15 % of its health or less finishes it |
| 8409 | `sv11i_on` | (F11I) the clean rhythm: every 8th blow a hero lands in a row without losing health lands twice |
| 8410 | `sv11i_hit` | (F11I) the clean rhythm: every 8th blow a hero lands in a row without losing health lands twice |
| 8446 | `sv11j_on` | (F11J) the last one standing (coop): while his partner is down, a hero strikes half again as hard |
| 8447 | `sv11j_hit` | (F11J) the last one standing (coop): while his partner is down, a hero strikes half again as hard |
| 8473 | `sv11k_hit` | (F11K) the opening blow: a hero's first blow on an untouched orc lands half again as hard |
| 8503 | `sv11l_hit` | (F11L) the pincer (coop): a blow on the orc the partner struck less than 1.5 s ago lands a third harder |
| 8535 | `sv11m_close` | (F11M) back to back (coop): both heroes up and within 6 units of each other: an orc's blow lands 20 % softer |
| 8554 | `sv11n_hit` | (F11N) no let up: a hero's third and later blow in a row on the same orc (less than 2 s apart) lands 20 % harder |
| 8585 | `sv11o_frame` | (F11O) the breather: below half health, no blow for 8 s and no orc within 10 units: 1 % of his health back a second, up to half |
| 8618 | `sv11p_hit` | (F11P) the charge: the heroes' first blow of each wave opens 10 s in which their blows land 25 % harder |
| 8643 | `sv11q_grit` | (F11Q) grit: a hero struck 3 times with less than 1.5 s between blows takes half damage for 3 s (then 10 s before it can come again) |
| 8666 | `sv11r_note` | (F11R) covering fire (coop): a hero's blow on an orc that struck his partner in the last 3 s lands 30 % harder |
| 8674 | `sv11r_hit` |  |
| 8702 | `sv10z_gap` | (F10Z) the next wave's warning: 3 s before the pause ends |
| 8716 | `vs_respawn_buttons` | These menus read the real pad, which stays available while a hero is down. |
| 8744 | `sv_rise_rows` |  |
| 8750 | `sv_rise_menu` |  |
| 8813 | `sv_frame` | (vs_frame, the enemies placed) the wave: the slain back, revives, rewards, the line on screen |
| 8964 | `sv9k_end` | (F9K) the eagles took them: the end, won |
| 8983 | `sv_round_end` | (vs_frame, state 0) both down: the end; the kills made: the wave cleared |
| 9053 | `sv_f4i_gap` | (F4I) the pause between rounds; 0: the old one |
| 9058 | `sv8i` | (F8I) the panel in the game's language |
| 9062 | `sv9p_medals` | (F9P) the medals; how many |
| 9092 | `sv10x_grade` | (F10X) the run's rating: a grade from the waves and the feats |
| 9100 | `sv10y_secs` | (F10Y) the run's clock: seconds from the new game to the end (0 if unknown) |
| 9107 | `sv_results` | (vs_results_hud) Survival's own panel |
| 9235 | `tt_vs_surv_kills` |  |

## `twotowers/src/versus_sv_bloque3.inc` (8)

| Line | Function | Comment |
|---:|---|---|
| 4 | `sv32_on` |  |
| 10 | `sv32_off` |  |
| 16 | `sv32_noaim` |  |
| 27 | `sv32_events` | Bounded FIFO: preserve simultaneous start/boss/clear across the cooldown. |
| 68 | `sv32_box` |  |
| 78 | `sv9_draw` | (F9A) the loot on the ground: its name over it, in its colour (blinking its last 6 s); the wave's last 3 orcs: a red V |
| 124 | `sv13_boss_tag` | (SV13D) the boss marked over his head while in view (up to 80 u): "JEFE 80%", gold; red blinking once enraged. * Before, only a gold frame on his small bar within 18 u told him apart -- the same as any elite. TT_VS_OLDSV13D=1: off |
| 152 | `sv32_draw` |  |

## `twotowers/src/versus_ui10.inc` (10)

| Line | Function | Comment |
|---:|---|---|
| 5 | `vs10_off` | B10a (the Versus interface, in the match): the sides' colours (2 vs 2: player 2's side blue, apart from player 1's reds), each * player's hero by his sword ("P1 ARAGORN"), a knockout feed under player 4's sword (3 and 4 players), the round's notices in big *… |
| 8 | `vs10_p2col` | player 2's colour (ABGR) for his marker, numbers and name: orange; 2 vs 2 (and Heroes vs Villains) blue, his side's, and * player 4 light blue (vs4_tag_col) -- red and pink against orange and yellow were told apart only by looking hard |
| 13 | `vs10_col` |  |
| 15 | `vs10_name` | "P3 LEGOLAS": the player and his hero's title (options.c's list; the key itself if not in it), in capitals as the HUD's text |
| 22 | `vs10_hud_ok` |  |
| 29 | `vs10_names_draw` | players 1 and 2: the name over his sword, in his colour (a shade off the marker's, ^040404: told by its colour the renderer * would keep it centred, away from the sword it belongs to, in widescreen; so it goes with the sword's group), grey while down |
| 46 | `vs10_tag34` | players 3 and 4: their sword's label (vs4_swords_pre) with the hero's name; 0: as before ("P3") |
| 57 | `vs10_feed_add` | the knockout feed: "P2 ISILDUR &gt; P1 ARAGORN" (the knocker's colour), "P3 LEGOLAS FELL" (off an edge, his own), newest on * top, 5 s each, 4 at most; under player 4's sword (the right edge's group in widescreen). From vs4_frame's "out of the round" |
| 65 | `vs10_feed_draw` |  |
| 93 | `vs10_banner` | a round's notice (vs_say_big): its first part (up to two spaces) in the countdown's big letters, in the winner's colour, in * the middle; the rest (the score) under it in the HUD's text. 0: not one (the banner as before) |

## `twotowers/src/versus_voices_c6.inc` (8)

| Line | Function | Comment |
|---:|---|---|
| 39 | `c6v_load` |  |
| 61 | `c6v_on` |  |
| 70 | `c6v_log` |  |
| 72 | `c6v_rand` | (local: never the match's sv_rand) |
| 83 | `c6v_get` |  |
| 110 | `c6v_gap` | static uint32_t c6v_due, c6v_quiet_until, c6v_end; /* (C6Vd: c6v_end, the line's end by the clock) |
| 113 | `c6v_event` | an event: a line chosen a moment later (c6v_tick). evil: the player on the evil side (silent) |
| 122 | `c6v_tick` |  |

## `xboxrecomp-0.12.0/src/kernel/nv2a_d3d11.inc` (1)

| Line | Function | Comment |
|---:|---|---|
| 3263 | `gpu_draw_split_bars` | (The128ReBits, split screen PD2) the black bars between the views (xbox_split_bars, 640x480 frame units, as the * views themselves: not narrowed in a widened frame), drawn on the finished frame with a 1x1 black texture |

## `xboxrecomp-0.12.0/src/kernel/nv2a_pb_exec.c` (4)

| Line | Function | Comment |
|---:|---|---|
| 440 | `vtx_diag_note` |  |
| 457 | `vtx_diag_bad` |  |
| 2008 | `hud_split_on` |  |
| 2009 | `hud_split_find` |  |

## `xboxrecomp-0.12.0/src/kernel/nv2a_pb_scan.c` (4)

| Line | Function | Comment |
|---:|---|---|
| 357 | `xbox_pb_trueget` |  |
| 362 | `cp_advance` |  |
| 374 | `cp_push` |  |
| 565 | `xbox_pb_ring_fill` | (RECOMP_VTX_DIAG) |

## `xboxrecomp-0.12.0/src/kernel/xbox_memory_layout.c` (1)

| Line | Function | Comment |
|---:|---|---|
| 938 | `xbox_Nv2aSetGet` | (split screen, The128ReBits) RECOMP_GPU_TRUEGET: the render thread, having executed up to the end of a run, * publishes the GET that run was scanned to. Not under pb_lock: a title spinning on GET may hold it. |

## `xboxrecomp-0.12.0/src/video/gfx_menu.c` (2)

| Line | Function | Comment |
|---:|---|---|
| 1079 | `xbox_BannerSet3` | static char s_ban_t[96], s_ban_l[160], s_ban_d[160]; /* (The128ReBits v2, B10b: d, a third smaller line -- the Versus pause's bots) |
| 1090 | `xbox_BannerSet` |  |

