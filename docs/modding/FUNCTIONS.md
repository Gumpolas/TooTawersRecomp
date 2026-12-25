# Functions added by the mod (generated)

Every function this mod adds, file by file, in source order, with the comment written just above it (or on its line). For a file new in this mod that is all its functions; for a file the port already had, only the functions this mod added.
Code inside `#if 0` is skipped (versus_conquest.inc starts with an archive of rejected systems kept for reference).

## `twotowers/src/achieve.c` (6)

| Line | Function | Comment |
|---:|---|---|
| 143 | `ach_out` | (The128ReBits) the Athelas edition has no co-op and no Versus: their achievements are neither shown nor given |
| 152 | `ach_nth` | the page's nth |
| 235 | `a_n` | the panel's page |
| 236 | `a_name` | the panel's page |
| 237 | `a_desc` |  |
| 238 | `a_got` |  |

## `twotowers/src/dlss5.inc` (4)

| Line | Function | Comment |
|---:|---|---|
| 7 | `tt_dlss5_notify_movie` | The better lighting (shadows, bounced light, rays, reflections) and, on a GeForce RTX, DLSS 5 on top of it. Both are * optional folders beside the game; the game's own code is not touched. The game picks by itself: * dlss5\ ReShade + the DLSS feeder + the neu… |
| 23 | `tt_rtx_card` | an NVIDIA RTX among the cards with a screen or without (no DXGI here: ReShade must load its own first) |
| 30 | `tt_reshade_load` |  |
| 64 | `tt_dlss5_init` |  |

## `twotowers/src/heroes.c` (56)

| Line | Function | Comment |
|---:|---|---|
| 271 | `skin_npc1` | (NPC1) the extras made playable: 1 a blade and a throw (as the Uruk-hai), 2 an archer (the Uruk archer's way); 0 not one |
| 334 | `extras2_on` | (2.0.6) the extra heroes' reworked blows, health and weight: the campaign and co-op only (Versus, Survival and * Conquest keep the balance they were tested with). TT_OLDEXTRAS=1: as they were |
| 357 | `eqp1_apply` | measured, 27CA6034 is the Rohirrim's round SHIELD and 77760CF4 an ARROW (the archers' shot, not their bow). The native * archers hold DD0320B0 (orcArcherObj 21ORTH1, RohanArcherObj 20YARD1: 1.73 x 5.63 u), the Uruk archers the crossbow * 801F087C (UrukHaiArch… |
| 406 | `tt_athelas` | (The128ReBits) the edition handed out for the Athelas launcher ([Mods] athelas=1; TT_ATHELAS for tests): it holds only its own author's * work, so the port's own seven extra heroes and Versus (Gumpolas) and the co-op campaign (Volverine-Dude) are left out of… |
| 412 | `tt_not_ours` |  |
| 431 | `tt_roster_mode` | (The128ReBits) the character select's own choice, kept in the ini ([Mods] roster_free): 0 the original characters (the game's four and its * own way to Isildur), 1 free mode (everybody), -1 not chosen yet (as free; the select asks once). Online everybody has… |
| 438 | `free_on` |  |
| 996 | `cqcc_on` | (CQCUSTOMCOMBOS) a guest's own attack clip is used only if it is a real motion: a record inside the set, with a * length (a 0 ms clip froze him in its first pose and the hero's strike times collapsed onto one frame). A clip that * fails gives way to the next… |
| 997 | `cqcc_clip_ok` | (CQCUSTOMCOMBOS) a guest's own attack clip is used only if it is a real motion: a record inside the set, with a * length (a 0 ms clip froze him in its first pose and the hero's strike times collapsed onto one frame). A clip that * fails gives way to the next… |
| 1028 | `extras_mix` | (2.0.6) Boromir, Elrond and Frodo have two swings or one of their own, so a whole chain was the same cut again and * again. A few steps of it now take the hero's blow fitted to them (retarget_rec keeps its length and strike times); the * first blow of each ch… |
| 3661 | `unlock_need` | the roster's others: Gandalf the White with the Grey, Eomer first of all, the rest once the ring is complete |
| 3836 | `upg_figure_picture` | (2.0.6) the roster beyond the seven has no still from the films' menus: his own model, head and chest, on a warm dark ground |
| 4058 | `fig_one_part` | a mesh of several parts (the retail heroes': the arms are one of their own) made one: every part's vertices, their bones by number, * and the strips joined. NULL: it has one part, or is not as expected. |
| 4964 | `tt_jf_read_all` | (JF1) the boss clips, for versus_jefes.inc |
| 5458 | `vsx_any` |  |
| 5481 | `tt_fellow_by_key` | (G4B) a model key (a placement record's +0x44) that is one of the Fellowship's: its name ("aragorn", "legolas", "gimli"), * the level's own key or the copy's made for a player; else NULL |
| 5506 | `cqvar_on` | (CQVAR) a playtest: "no hay diferencia entre piquero arquero o espada, sale el mismo personaje". Amon Hen's CQX Rohan * was fifteen copies of Uruk01 wearing the rohanwarrior hero, no archer among them (so player 1's bow class found no body * to take, cq19_bod… |
| 5512 | `cqvar_decide` |  |
| 5528 | `tt_cqx_class_keys` | (CQVAR) a class's keys (PLAYER_KEYs of the slot's skin), when its slot made it onto the level's list: cls 1 Rohan's * archers (rohanarcher, slot 1), 2 Isengard's heavy Uruk-hai (urukhai, slot 2). 0: none (the copy keeps its own look) |
| 5538 | `tt_cqx_class_weapon` | (CQVAR) a Rohan archer copy's weapon (it was built from an Uruk archer's record): the Uruk archer's prop in the same hand * (slot 0 the crossbow's, slot 1 the blade's) traded for the rohanarcher hero's (his bow, the Rohirrim's sword). old: the * weapon record… |
| 5976 | `cmb_hash` |  |
| 5982 | `cmb_key` |  |
| 5983 | `cmb_fx` |  |
| 5991 | `cmb_text` | guest g's words for the string of that hash (Latin-1): their length, 0 when the game's (or an older list's) stay |
| 6231 | `up_fams` | (2.0.6) The names the rest of the extra heroes' upgrades take: bow, fury, wrath, strengths, sword (tools/mode_i18n/upgrades.txt). * A hero has the names of his people and those of what he throws. The kin whose names the game's guests already have * (Lurtz', t… |
| 6244 | `up_fam_text` | his words for the string of this hash, in the language of this column (en es fr de it), or NULL |
| 6254 | `up_fam16` | the same in the game's letters: a name or a sentence of the table, or one of the game's own "(Requires &lt;name&gt;)" with * the name changed in it. Its length, or 0 |
| 6563 | `recx_path` |  |
| 6564 | `recx_save_file` |  |
| 6584 | `recx_load_file` |  |
| 7227 | `guest_place` |  |
| 7363 | `place_guest` | the guest a place stands for: -1 Isildur / not hero 4 |
| 7379 | `guest_off` | hero 4 is Isildur again, and whoever is in front if it was not one of the other three: Aragorn |
| 7890 | `white_hit_apply` | (2.0.6) Gandalf the White fights from afar: his bolts 50 % harder than the bow they stand for, his blows in reach 15 % * softer (the Grey keeps the hero's own numbers in both). The same call as the troll's, by its return: 0xBECFF a blow, * 0xDA95C and 0xDB102… |
| 7911 | `cmb_slot` | (2.0.6) What an extra hero's bought combos do (heroes_combos.inc). The blow in course is his clip's slot: the actor's * animation (+0x3D0), its slot (+0x248) and time (+0x24C), its bank (+0x208, "aniz"). Slots 193, 191, 35, 54 and 48 open * only with the comb… |
| 7919 | `cmb_hit_apply` |  |
| 9034 | `select_drawn` | the character select is up, for a level that is not itself the final or the secret one (their own "finished" stays true there) |
| 9938 | `roster_spot` | where the roster character's figure goes: hero 4's place in the ring, seen on the screen (feet, height) |
| 9958 | `tt_roster_front` | options.c: the character from outside the ring at hero 4's place (NULL: none, or the select is not up) |
| 9985 | `tt_select_tex_template` | ---- the roster (options.c draws it and takes its buttons) ---- * Named by skin, with "aragorn", "legolas", "gimli" and "isildur" for the game's four. |
| 9986 | `roster_retail` | ---- the roster (options.c draws it and takes its buttons) ---- * Named by skin, with "aragorn", "legolas", "gimli" and "isildur" for the game's four. |
| 9993 | `tt_roster_ready` |  |
| 9994 | `tt_roster_locked` |  |
| 10002 | `tt_roster_level` |  |
| 10010 | `tt_roster_need` | the finishes of the secret level a character asks for (0: none of ours) |
| 10012 | `tt_roster_pick` | character n taken to the front of the select. 0: not now, or locked |
| 10026 | `tt_roster_set_mode` | the select's choice between the original characters (0) and free mode (1); 0: not now |
| 10039 | `pic_cached` | out NULL: is it there |
| 10050 | `pic_keep` |  |
| 10059 | `tt_picture_ready` |  |
| 10060 | `tt_figure_ready` |  |
| 10062 | `tt_pictures_next` | a menu with nothing to do (options.c): the next one not made yet. 0: all there |
| 10079 | `tt_figure_pixels` | his whole figure, standing, as large as it goes with his feet at the bottom: 256 x 512 swizzled 32-bit with its alpha |
| 10252 | `tt_vs_portrait_pixels` | (2.0.6) N x N, 64 or 128: the player's own picture first, then the character's bust (heroes_busts.inc: all in one style), * then what there was before it (TT_VS_OLDPORT=1: without the busts) |
| 10253 | `tt_vs_portrait_pixels_n` |  |
| 10330 | `tt_vs_arena_pixels_n` | N x N, a power of two |

## `twotowers/src/heroes_busts.inc` (4)

| Line | Function | Comment |
|---:|---|---|
| 38 | `bust_tex` | his texture as fig_tex, and the swizzled 32-bit one of Aragorn and Gimli |
| 47 | `bust_find` |  |
| 55 | `bust_tri` | one triangle, normals and texture by the pixel; img: r, g, b floats a pixel (r &lt; 0: nothing there) |
| 87 | `bust_pixels` | character g's bust, N x N (128 at most) linear, opaque, into out; 0: it could not be made |

## `twotowers/src/heroes_kits.h` (1)

| Line | Function | Comment |
|---:|---|---|
| 50 | `kit_blow` | what slot s is for guest g, and the piece of motion it plays |

## `twotowers/src/heroes_signature.inc` (7)

| Line | Function | Comment |
|---:|---|---|
| 47 | `sig_of` | the power is the move's, not the blow's: in Perfect a bought combo that comes to its strike (280 ms in) gives it whether * or not somebody stands there; once a move, and 3.5 s of rest between one and the next |
| 55 | `sig_note` | a bought blow of guest g's landed (once a blow): noted here, inside the game's damage, and done on its next step |
| 67 | `sig_move` |  |
| 92 | `sig_part` |  |
| 101 | `tt_sig_light` |  |
| 106 | `sig_rain` |  |
| 123 | `tt_sig_tick` |  |

## `twotowers/src/heroes_troll_log.h` (1)

| Line | Function | Comment |
|---:|---|---|
| 42 | `clog_active` |  |

## `twotowers/src/lang.c` (11)

| Line | Function | Comment |
|---:|---|---|
| 113 | `load_lines2` | (more: its lines only fill what is missing: a second file read after the first) |
| 152 | `load_lines` |  |
| 429 | `tt_lang_code` | (a pack made from a PAL disc is "pal-es": the language is what comes after) |
| 476 | `tt_i18nmodes_find` |  |
| 483 | `tt_mode_text_i18nmodes` |  |
| 541 | `acc_letter` | our own words are written plain ("CAPITAN", "SCHLAEGE"); the game's fonts do have the Latin-1 letters, so what is shown gets * them back: whole words (or phrases) of tt_accents[], in the case they were written in. In place, up to max units with the * ending 0… |
| 542 | `tt_accents16` | our own words are written plain ("CAPITAN", "SCHLAEGE"); the game's fonts do have the Latin-1 letters, so what is shown gets * them back: whole words (or phrases) of tt_accents[], in the case they were written in. In place, up to max units with the * ending 0… |
| 583 | `tt_own16` | one of our texts in the game's characters, with its accents |
| 593 | `tt_own8` | the same for the port's own fonts, which read UTF-8 (the pause's note) |
| 1273 | `redirect_all_base` | (SVDONOR) existing hero/language redirects |
| 1287 | `redirect_all` | (SVDONOR) Opt-in final overlay, after heroes and localization. |

## `twotowers/src/menu_modes.inc` (35)

| Line | Function | Comment |
|---:|---|---|
| 18 | `vm_on` |  |
| 21 | `vm_measure` | the game's own measure; were it not there, a guess on the wide side |
| 30 | `vm_width` |  |
| 32 | `vm_text` | al 0: from x; 1: in the middle of x..x+w; 2: ending at x+w. w 0: no limit. The width it took |
| 53 | `vm_wrap` | the lines used |
| 73 | `vm_panel` |  |
| 76 | `vm_hero` | ---- pictures ---- |
| 77 | `vm_pic` | h &lt; 0: the unknown one's |
| 86 | `vm_how` |  |
| 92 | `vm_name` | (the two Gandalfs told apart) |
| 98 | `vm_side_name` |  |
| 107 | `vm_cw` | ---- the players' cards' places (the mouse's too) ---- |
| 108 | `vm_cx` | ---- the players' cards' places (the mouse's too) ---- |
| 109 | `vm_cy` |  |
| 110 | `vm_ch` |  |
| 112 | `vm_gcols` | the arenas' pictures, larger than the characters': 5 across |
| 113 | `vm_gpitch` | the arenas' pictures, larger than the characters': 5 across |
| 114 | `vm_gcell` |  |
| 117 | `vm_grid` | ---- the grid, and who is under the cursor ---- |
| 150 | `vm_gallery` |  |
| 170 | `vm_soldier_key` | the class's soldier (the pike's of Rohan has the warrior's look) |
| 174 | `vm_class_name` |  |
| 180 | `vm_conquest` |  |
| 207 | `vm_card_conquest` |  |
| 224 | `vm_ctrl` | who plays; small: the short name, for four cards |
| 233 | `vm_card` |  |
| 279 | `vm_label` | ---- the settings, and what the chosen one does ---- |
| 298 | `vm_arena` | the arenas' names for the narrow column (the whole name is at the top of the page), by the level's index |
| 310 | `vm_value` |  |
| 337 | `vm_help` |  |
| 383 | `vm_settings` |  |
| 427 | `vm_class_page` | ---- the class page and the rules ---- |
| 452 | `vm_rules` |  |
| 485 | `vm_hint` | Y's, at the bottom left |
| 497 | `vm_draw` |  |

## `twotowers/src/menus.c` (9)

| Line | Function | Comment |
|---:|---|---|
| 229 | `tt_menu_kb` |  |
| 1347 | `pick_keep` |  |
| 1431 | `tt_roster_allowed` | (2.0.6) may the roster be opened now: the ring up and nobody's choice made, none of our own presses under way; and whose * turn it is (0: one player) |
| 1439 | `tt_roster_turn` |  |
| 1683 | `p1s_now` | (test) the script's clock: TT_P1SCRIPT_SIM=1 the game's own steps (with TT_FAKE_FRAME_MS, the same frames at any speed of the machine) |
| 1687 | `p1s_level` | (test) the level is there to be played: its flag, or the HUD on screen (Fangorn's stays 0 after its film) |
| 3217 | `tt_svshop_eat` | (jefes22 SVSHOP2) Survival's shop open: player 1's presses go to the shop, not to his hero (X bought and swung, B closed and * rolled, the stick moved the row and the hero). The shop reads them raw (tt_svshop_raw); the game gets Start and the camera * stick o… |
| 3218 | `tt_svshop_raw` |  |
| 3229 | `svshop_filter` |  |

## `twotowers/src/options.c` (18)

| Line | Function | Comment |
|---:|---|---|
| 371 | `hub_n` | (the Athelas edition: no co-op) |
| 646 | `tt_newmodes_on` | Survival and Conquest (menus.c mm_sv_on): on; TT_VS_NEWMODES=0: not there |
| 798 | `cq3_menu_class` |  |
| 803 | `cq3_menu_set` |  |
| 811 | `tt_vs_cq_class` |  |
| 827 | `cq3_class_name` |  |
| 857 | `vs_villain_name` |  |
| 983 | `cq19u_cursor` | CQ19U: pointer_frame owns the cursor each frame. Override only while the * CQ loading screen owns focus. Do not change the Win32 ShowCursor counter. |
| 1013 | `tt_cq19u_loaded` |  |
| 1440 | `vg_class_row` | (CQ3) simple Conquest's Class in the Camera row's place (hidden there) |
| 1463 | `vg_seven` | (2.0.6) a sixth row would run under the players' cards: 7 across at 48 |
| 1464 | `vg_eight` | (2.0.6) the new page has two lines of text under the grid: 8 across, five rows at most |
| 1498 | `vg_tex_have` | static uint32_t ro_tex_have(const char *vskey); /* (2.0.6, roster.inc) the campaign's select has made it already |
| 1724 | `cqpick_on` | (CQPICK, 2026-12-20) the user: picking the class in a menu row is "muy cutre", he wants it "al iniciar la partida y que te * diga las cosas". Start Match in simple Conquest (the Class row shown) opens this page first, in the rules' place * (s_vg_help 2, so ev… |
| 1728 | `cqpick_draw` |  |
| 2318 | `vg_go` | (CQPICK) Start Match: the class page first; 1 when the page opened |
| 2796 | `tt_tas_menu` | (TAS, versus_tas.inc) every choice of the menus a match is made from, as numbers: set 0 into w (their count returned), * 1 from it (n of them; a file with fewer leaves the rest). New ones go at the end |
| 2819 | `tt_tas_ini` |  |

## `twotowers/src/roster.inc` (39)

| Line | Function | Comment |
|---:|---|---|
| 19 | `ro_t` |  |
| 73 | `ro_index` |  |
| 74 | `ro_vskey` | (the Versus list's name for him) |
| 75 | `ro_name` | static const char *ro_vskey(int i) { return !strcmp(s_ro[i].key, "troll2") ? "yardtroll" : s_ro[i].key; } /* (the Versus list's name for him) |
| 102 | `tt_roster_title` | (heroes.c: the name over the character wheel) |
| 110 | `ro_up` | (open, a stall of the disc's must not shut it) |
| 111 | `tt_roster_open` | static int ro_up(void) { return s_ro_t && (int32_t)((uint32_t)GetTickCount() - (uint32_t)s_ro_t) &lt; (s_ro_open ? 3000 : 400); } /* (open, a stall of the disc's must not shut it) |
| 113 | `ro_count` | extern int tt_not_ours(const char *n); /* (the Athelas edition: heroes.c) |
| 114 | `ro_at` | extern int tt_not_ours(const char *n); /* (the Athelas edition: heroes.c) |
| 116 | `ro_all` |  |
| 118 | `ro_side` | the sides with somebody in them, in order: the k-th; how many; and where side g stands |
| 119 | `ro_sides` | the sides with somebody in them, in order: the k-th; how many; and where side g stands |
| 120 | `ro_side_at` |  |
| 126 | `ro_tex_ok` | #define RO_F256 0x09810629u /* 256 x 512 |
| 127 | `ro_tex_make` | #define RO_F256 0x09810629u /* 256 x 512 |
| 143 | `ro_tex_have` | static uint32_t s_ro_tex[RO_N + 1]; static signed char s_ro_tex_st[RO_N + 1]; /* [RO_N]: white |
| 145 | `ro_tex` | static int s_ro_made; /* a picture made this frame: the next ones wait theirs, no hitch |
| 161 | `ro_figure` |  |
| 183 | `ro_el` | the Options page's elements as they are in the executable, until that page has been made |
| 184 | `ro_quad` | the Options page's elements as they are in the executable, until that page has been made |
| 192 | `ro_fill` |  |
| 193 | `ro_frame` |  |
| 216 | `ro_hint_y` | (co-op: its two lines are at 84 and 110) |
| 217 | `ro_key` | what is pressed for it: the pad's button or the key |
| 222 | `ro_draw_grid` |  |
| 292 | `ro_draw_mode` |  |
| 327 | `ro_mode_ok` | may the mode be chosen: on the ring, by the first player, and not online (there everybody has everybody) |
| 328 | `ro_free` | may the mode be chosen: on the ring, by the first player, and not online (there everybody has everybody) |
| 330 | `tt_roster_draw` | menus.c: after the character select's last element |
| 356 | `tt_roster_filter` | the controller: the grid's while it is up, and Y on the select (any player's: menus.c has put them together) |
| 374 | `ro_open_now` |  |
| 381 | `ro_close` | (the pick may have stalled a while -- the names' search, the discs -- and the press that made it is still not the ring's: it went through to Continue, "Aragorn" over the Ent) |
| 382 | `ro_choose` | static void ro_close(void) { s_ro_open = 0; s_ro_block = 1; s_ro_t = GetTickCount() \| 1; } /* (the pick may have stalled a while -- the names' search, the discs -- and the press that made it is still not the ring's: it went through to Continue, "Aragorn" over… |
| 390 | `ro_mode_open` | static int s_ro_from, s_ro_wait; /* the choice of mode was called up from the grid; the buttons are to be let go of first |
| 391 | `ro_mode_choose` | (everybody: straight to them) |
| 392 | `ro_mode_back` | static void ro_mode_choose(void) { if (tt_roster_set_mode(s_ro_card)) { if (s_ro_card) ro_open_now(); else { move_sound(); ro_close(); } } } /* (everybody: straight to them) |
| 393 | `ro_group` | static void ro_mode_choose(void) { if (tt_roster_set_mode(s_ro_card)) { if (s_ro_card) ro_open_now(); else { move_sound(); ro_close(); } } } /* (everybody: straight to them) |
| 395 | `tt_roster_tick` | a frame (menus.c's tick) |
| 446 | `tt_roster_mouse` | the pointer, in 640 x 480 (menus.c): 1 = ours |

## `twotowers/src/tt_hwatch.inc` (6)

| Line | Function | Comment |
|---:|---|---|
| 10 | `hw_veh` |  |
| 24 | `hw_set` |  |
| 32 | `tt_hwatch` |  |
| 40 | `tt_hwatch_jump` |  |
| 42 | `tt_hwatch` |  |
| 43 | `tt_hwatch_jump` |  |

## `twotowers/src/twotowers_manual.c` (72)

| Line | Function | Comment |
|---:|---|---|
| 733 | `tt_sim_tick64` | (TAS: its start may be under 0) |
| 738 | `coop_rand` | (2.1) the co-op code's own "random" numbers: the same on every machine online (the C library's rand() is not the same * on Windows and Linux -- an enemy turned on a different player on each, and the games parted) |
| 1158 | `tt_dspack` | (DSPACK) DirectSound's effect-image download (0x0012BF9A) writes command 3 at its block + 0x810 and spins until the * sound chip clears it. The runtime clears one fixed address (RECOMP_DSP_ACK, 0x82E90810); the block is a heap * allocation, and when it lands… |
| 2370 | `fx_node_ok` | (FXBAD) a free emitter whose memory was written over (its vtable gone: Conquest in Isengard, 2.0.5 build): starting it * skipped three virtual calls, which left the stack off by their arguments, and the hit's code then read junk and crashed. * Such an emitter… |
| 2378 | `fx_bad_log` |  |
| 2386 | `fx_drop_bad` |  |
| 2400 | `tt_fx_watch` |  |
| 3222 | `svcombos_yes` | (SVCOMBOS, J38U 2026-12-21) Survival's combos were never the hero's: SV30's shop sold them one by one, so the * line below that gives Versus and Conquest every move left Survival out; then G8P (combos from the start, their power earned) * turned the shop's CO… |
| 3478 | `tt_net_lockstep` | (2.1; TAS) online play: every machine the same game |
| 4665 | `vs_lrn_on` | (VSLEARN, jefes38) the bot learns its strings: "currate la IA ... que sepan los ataques" (the user, 2026-12-21). Bots J35/J36: * one gap for every string (Hard 300 ms) and a blind pick from the style's list -- Gimli's YY taken whole most times, his AAY * brok… |
| 4671 | `vs_lrn_hero` |  |
| 4678 | `vs_lrn_note` | res 2 whole, 1 broken, 0 not taken |
| 4702 | `vs_lrn_pick` | static int vs_br_on(void); /* (BOTREACH) below |
| 4752 | `vs_cs_on` | (COMBOSYNC, J38U 2026-12-21) the game keeps ONE press: a third button given before it has taken the second * (its tracker still 0) writes over it, and the string breaks. J38U's traces, Gimli's AAY: all 6 broken had the Y in with the * tracker at 0, both whole… |
| 4759 | `vs_cs_gate` | 0: press now, 1: wait, 2: the string is gone |
| 4837 | `vs_br_on` | (BOTREACH, J38 2026-12-21) the bot fights in Survival and Conquest as in Versus. There it lets the stick go in * reach and through a string and turns to its foe before the first button; in SV and CQ it held the stick at him all along, * from 5.5 u: J38's AAY… |
| 4843 | `vs_cpu_melee` |  |
| 6344 | `cqx_arc_keys` | (CQVARN) player 1 the rohanarcher and Uruk01 made before him (his record not set yet): no archers were counted * and the archers made later came on top (n + n/5 of Rohan). Now counted all the same: his record will give them. And the count * a missing archer l… |
| 6355 | `cqx_build_class` |  |
| 6380 | `cqx_build_rohan` |  |
| 6394 | `cqvar_build_archers` | (CQVAR) the first kept Uruk archer of Amon Hen's CQX: Rohan's archers from it |
| 6410 | `cqvar_dress` | (CQVAR) Isengard's heavy Uruk-hai: every other kept swordsman of Amon Hen's CQX (not the Rohan soldiers' template, not * the archers or the bosses) is made wearing the urukhai hero heroes.c added (slot 2: Helm's Deep's Uruk-hai) in place of * the scout's mode… |
| 6424 | `cqvar_undress` |  |
| 6435 | `g5_take` | (G5) the Breached Wall's Rohan men, made from nothing (the user's "empty map" design, Gumpolas 2.0.4): the level has no Rohan * soldier, so player 1 of Rohan fought alone (0 allies) and one of Isengard against orcs turned Rohan (FIN10D) -- the "Aragorn" * who… |
| 7889 | `coop_oc_weapons` | (CQCOPYWPN, 2026-12-22) the copies' own weapons, once a frame: the original's weapon out of their list, breaking, the original's * numbers. These three parts stood inside coop_threat_apply past its Conquest return, so in Conquest (nearly every soldier a copy)… |
| 7922 | `coop_threat_apply` | after the game's arbitration: point each enemy at its top-threat player |
| 9639 | `vs_put628` | (WARGPUT, 2026-12-22) one of the copies of an actor's place set by our own movers is +0x628: his brain's +0xE8, the brain right after a * body of 0x540. A warg's body is 0x560 long: the place landed on another field of his brain (+0xC8). For him the brain's +… |
| 10575 | `tas_seed_modes` | (TAS, versus_tas.inc) |
| 10583 | `vs_strip_on` | (STRIPC, Claude 19) cq_soldier asks this for every pair of soldiers each frame: the two switches read once, the mode * tests live. TT_VS_OLDSTRIPC=1: read on every call, as Codex 19 wrote it. |
| 10594 | `vs_strip_actor` |  |
| 10608 | `vs_strip_script` |  |
| 10617 | `vs_strip_log` |  |
| 10626 | `vs_strip_level` |  |
| 11290 | `sv_cam_native` | return n == 1 ? w : -1; /* (two people: the Versus camera) |
| 11778 | `judged_as` | one with a club put back in his hand). His hands are placed and kept out of the way as in Versus, so that what breaks * breaks, and his attack boxes strike the enemies before him: the game's own message of a blow (0xC7610, as its * contact test sends it), so… |
| 11779 | `ent_campaign` |  |
| 11780 | `tt_ent_judged` | (heroes.c) this one's blows on the enemies are judged here |
| 11785 | `ent_send` |  |
| 11801 | `ent_blow` |  |
| 14879 | `tt_actor_rec` | (G4B) each character the loader builds and its placement record (+0x44: its model key), newest last: what a raised * Conquest hero wears (the Deeping Wall's variableFellowObj is the fellow the player did not pick) |
| 16734 | `a9rt_on` |  |
| 16735 | `a9rt_note` |  |
| 16740 | `a9rt_dump` | the last 64 operations, oldest first; 6 dumps a run at most |
| 16748 | `a9rt_pool_of` |  |
| 16755 | `a9rt_pool_base` |  |
| 16763 | `a9rt_gen_of` |  |
| 16764 | `a9rt_live_order` |  |
| 16766 | `a9rt_route_check` | 0 = the brain's own route; else the reason (a9rt_why) |
| 16779 | `a9rt_conflict` | return 0; /* linked outside the wrapped makers: header and owner alone |
| 16793 | `a9rt_endmark` | the route's 0x40 set by one of the wrapped functions |
| 16799 | `a9rt_link` | after 0xB71B0/0xB72F0: order o of brain br, its route in br+0xC |
| 16809 | `a9rt_sweep` | after a list pass: the linked entries retired or reused since |
| 16824 | `a9rt_stats` |  |
| 16835 | `sub_000C7860` | 0x000C7860: the pool's allocator (ecx = pool, no args, plain ret); eax = the entry, 0 when the pool is full |
| 16849 | `sub_000C79B0` | 0x000C79B0: one list's pass (ecx = list: +4 head, +8 pool), retiring the entries marked 0x40 |
| 16860 | `sub_000B64C0` | 0x000B64C0: makes a route (ret 40; [esp+4] = actor); eax = the route |
| 16869 | `sub_000B71B0` | 0x000B71B0: an order after a target (ret 36; [esp+4] brain, [esp+8] target, byte [esp+0x14] = with a route). With a * route it marks the brain's old route 0x40 unchecked: checked first, a foreign one unlinked instead of marked |
| 16882 | `sub_000B72F0` | 0x000B72F0: an order after a position (ret 48; [esp+4] brain); with a route it overwrites br+0xC (the old one not marked) |
| 16892 | `sub_000B7420` | 0x000B7420: an order's step (ret 4; [esp+4] = order, brain = order+0x18). It marks/clears brain+0xC on its timer * (0xB7440..), copies the actor's and the target's positions into route+0x14/+0x24 at 0xB7751 and marks route and order * at its end (0xB7A6A). (C… |
| 17438 | `tt_tall_camera` | the campaign alone, as one far taller than the four heroes: the view opened, so that his head is in it (TT_TALLZOOM=&lt;x&gt;: another, 1 none) |
| 19244 | `tt_sig_perfect` | (2.0.7) for heroes_signature.inc: is player w in Perfect mode (his record's +0x5C, the seconds left of it), "more" seconds * added to it (never past a whole one, +0x60) |
| 19262 | `tt_sig_foes` | the foes within r of him (not the one he just struck): dmg of damage by the game's own, in his name, and down -- or stopped, the * heavy ones (a troll, a captain) neither. How many it reached |
| 19276 | `tt_sig_near` | the foes within r of him, the nearest first, up to max (the archers' rain, heroes_signature.inc) |
| 19288 | `tt_sig_arrow` | one of his own arrows let fly from a place at a speed (0xD4460: the game's shot with no one locked). 0: no projectile free |
| 20621 | `a9dr_enabled` | guards sub_00052090_gen puts in front of its own three lists (R5:20154-20158,20200-20203,20239-20242) and no * check at all against the 36-group table (0x18F018; confirmed by reading the header addresses themselves: * 0x18F01C,0x18F0AC,0x18F13C,0x18F1CC,0x18F… |
| 20630 | `a9dr_vbucket` | static int a9dr_grpfull_warned; /* one-shot: the 36-group table reached its structural limit |
| 20631 | `a9dr_note` | static int a9dr_grpfull_warned; /* one-shot: the 36-group table reached its structural limit |
| 20645 | `a9dr_log` |  |
| 20664 | `sub_0004FCD0` |  |
| 20691 | `sub_00052090` |  |
| 20775 | `sub_00052230` |  |
| 20794 | `sub_00051B20` |  |

## `twotowers/src/versus_aim.inc` (10)

| Line | Function | Comment |
|---:|---|---|
| 6 | `aim_on` | (AIM, 2026-12-21) "esta el enemigo detras tuyo y no se entera o ataca al aire": nobody turned a fighter toward his foe -- the * native turn is slow, and an orc whose hero stepped round him swung at where the hero had been. Shared by Survival and Conquest: * a… |
| 13 | `aimyaw_on` | (AIMYAW, 2026-12-22) our turns did not last: the game keeps a fighter's heading as a yaw (+0xE8, the wanted one +0x158: heading * less 90 degrees) and builds the matrix from it, so a facing written in the matrix alone was undone. jefes40, Amon Hen, 95 s: 44 o… |
| 14 | `aim_face` | (AIMYAW, 2026-12-22) our turns did not last: the game keeps a fighter's heading as a yaw (+0xE8, the wanted one +0x158: heading * less 90 degrees) and builds the matrix from it, so a facing written in the matrix alone was undone. jefes40, Amon Hen, 95 s: 44 o… |
| 19 | `aim_turn` |  |
| 30 | `aim_behind` | e in h's back arc (more than ~105 degrees off his facing) |
| 37 | `aim_log` |  |
| 57 | `w10h_on` | static unsigned w10h_n[5]; /* noted, marched, retried, back in 10 after the march, ran out on the hub |
| 58 | `w10h_uruk` |  |
| 59 | `w10h_note` | p: a march to a point (CQ); else the chase of hero (SV) |
| 70 | `w10h_frame` |  |

## `twotowers/src/versus_conquest.inc` (113)

| Line | Function | Comment |
|---:|---|---|
| 1415 | `cq19_seven` |  |
| 1416 | `cq19_east` |  |
| 1516 | `cq19_hero` |  |
| 1518 | `cq19_menu_on` |  |
| 1524 | `cq19_classes` |  |
| 1529 | `tt_cq19_class_live` |  |
| 1595 | `cqshare_on` | static int cqshare_low[2]; /* 0 heroes, 1 villains: cornered (written by the drain, below) |
| 1608 | `cqx5_on` | (CQX5, 2026-12-20) the user: "aprovecharlo todo y que hayan 5 puntos", 15 vs 15. Five flags along the whole walk between * the bases (nodes 4 and 17, 727 u of chain): nodes 6, 8, 10, 12, 14 = 92, 216, 341, 478, 600 u from Rohan's base (127 u * from Isengard's… |
| 1693 | `cqth_on` | (CQTHREAT, 2026-12-20) see cqth_frame below; TT_VS_OLDCQTHREAT=1: as before |
| 1694 | `cqth_diff` | (CQTHREAT, 2026-12-20) see cqth_frame below; TT_VS_OLDCQTHREAT=1: as before |
| 1746 | `g3_slot` |  |
| 1759 | `g3_window_open` | (A9AR) 1 while actor e may move instead of being held for shooting rival; read by ia_cq_hold (N) and * ia1_keep/ia1_chase (I). Conquest-only; off under TT_VS_OLDG3A/TT_VS_OLDA9AR. Does not create the window: only * ia_cq_hold opens it, from its own per-tick d… |
| 1855 | `cq19_hit` | static void cqd25_hit(uint32_t v, uint32_t a, int d); /* (CQHITFIX, jefes25) versus_cqduel.inc |
| 1875 | `cqdw_hit` | who hits: by the attacker's name, blows and arrows apart (the first t19 match: Rohan's soldiers 175 blows, 42 of them forced by CQDUEL) |
| 1883 | `cqdm_hit` |  |
| 2006 | `cqbl_on` | (CQBLEED15, J38 2026-12-21) the tickets for the 15 minutes of CQLEN15: they were still the 10-minute ones, 240 * and the point difference (the key point counting two) every 6 s. J38 cq_r4, 2 flags to 5: 4-5 tickets every 6 s, over by * tickets at 519 s of 900… |
| 2246 | `cqfifo_sort` | (CQFIFO, jefes43) a wave took the first of the list who had waited enough, so those at its end were passed over: one came back 3 times * in 15 minutes, 56 s of mean wait, while others came back 14 times after 17 (Q20A r4, up to 110 s). Longest dead first, bot… |
| 2374 | `g7b_out` | (G7B) Survival's "variants" (archers, berserkers, the captain) were left out of Conquest's recycling, so a dead archer * never came back: on the Breached Wall 4 of the 6 orcs kept are archers or the captain (g7a10_cqr10: 42 [G7R] "variant"). * Only the named… |
| 2573 | `cq19_default_class` |  |
| 2597 | `cq19_park` | static uint32_t cq19_hold_e; static float cq19_hold_p[3]; /* (CQ19H2) the last actor parked and his bench |
| 2617 | `cq19_hold` | (CQ19H2, Claude 19) the soldier who accepted the hero menu is parked under the base with his body still simulated: with no * floor under him he may fall, be taken for "fell off the map" and be set back, unseen, in the fight. While the voluntary * menu is open… |
| 2732 | `cq19_open` |  |
| 2741 | `cq19_choice` |  |
| 3173 | `a9op_old` | (A9OP) state for the Amon Hen opening; a9op_open (defined below a9sp_place_ok) does the work. * TT_VS_OLDA9OP=1: skip it entirely, same as not having this task at all. |
| 3191 | `cqpr_is` |  |
| 3192 | `cqpr_draw` |  |
| 3202 | `cqpr_update` | once a second |
| 3213 | `cqpr_blow` | x1.3, both sides |
| 3214 | `cqpr_bar` | the bar's step doubled, whoever takes it (cq29_points[j].bar: where it was) |
| 3219 | `cqpr_gap` | the wait to the next crate (CRATES) or key point (KEY) |
| 3753 | `cq19u_on` | CQ19U: use the native slot and its existing pending array, including G8. * One transient headline, one contextual line. Never build a second backlog. |
| 3759 | `cq19u_menu` |  |
| 3760 | `cq19u_loading_bow` |  |
| 3764 | `cq19u_rank` |  |
| 3776 | `cq19u_hint` | Only one secondary line survives a frame. The highest priority wins. |
| 3782 | `cq19u_select` |  |
| 3800 | `cq19u_push` |  |
| 3811 | `cq19u_y` |  |
| 3812 | `cq19u_log` |  |
| 4361 | `cqlay_notice_y` | (CQLAYOUT2, 2026-12-20) the capture panel (bar 371-416, "CAPTURING A" at 375) was drawn this frame: BANLOW's low notice * (y 400, twotowers_manual.c) would sit on it; cqlay_notice_y() gives the y under it (424) while it shows, else 0 (BANLOW's own) |
| 4382 | `cqhl_enabled` |  |
| 4383 | `cqhl_glyphs` |  |
| 4389 | `cqhl_add` |  |
| 4390 | `cqhl_place` |  |
| 4411 | `cqhud3_on` | (CQHUD3, jefes25) the score as one framed strip, top right where the box was (the native health bar is top left): * the two sides' names over their tickets, the clock always between them (red, blinking, the last minute), the * bleeding side's -N beside its ti… |
| 4412 | `cqhl_begin` | (CQHUD3, jefes25) the score as one framed strip, top right where the box was (the native health bar is top left): * the two sides' names over their tickets, the clock always between them (red, blinking, the last minute), the * bleeding side's -N beside its ti… |
| 4476 | `cqhud3_strip` |  |
| 5038 | `cq19_risk` |  |
| 5077 | `g2v_note` | (G2V, research) every Conquest reinforcement's spot checked against the level's pathmaps: the count, and each one off them |
| 5093 | `a9sp_old` | (U==1, not -1 "unknown/transient"; ray; zone; vs_spot_ok via sv26_ground26, which already requires * U==1) plus the Breached Wall's side band (cq_hole_band) when it applies. p is adjusted in place to * the ray's actual height (as sv_put's own +0.5 vertical of… |
| 5095 | `a9sp_place_ok` |  |
| 5128 | `a9op_open` | instead of the native march across most of the map (puntos.tsv testA/testB, both already union=1 * with a short dz there). Both centers are re-validated here through the very same gate the other * six A9SP sites use (ground + union + hole_band): if either fai… |
| 5191 | `a9op_hit` | (A9OP, review) the first exchange, as the task measures it: battle time of P1's first blow on an enemy soldier * and of the first enemy blow on P1, once per battle on Amon Hen. Observer only: never changes the damage. * Logged also when the opening did not fi… |
| 5221 | `cq19_node` | C33A already probes three nodes. Probe the actual walk grid first, * then a legal transfer to a different grid, with a ray in both cases. |
| 5234 | `cq19_safe_spawn` |  |
| 5240 | `cq19_detour` |  |
| 5265 | `cqx_rescue_spot` | (C33A) the node rescue's spot: the next node toward the goal, else the ones past it (never past the goal), each first with the * tight search, then a wider one (ground up to 8 over / 12 under the node). The CQX32 rescue tried one spot only: a Rohan soldier *… |
| 5315 | `cqov_on` | (CQOV, 2026-12-20) soldiers inside one another (jefes15, a playtest video). The rescues put a soldier on a route node itself * when cqx_jit found no spot round it: 81F60E00, 81F60680 and 81F7EC40 all at 477.0 -116.0 (node 12, 0.00 u, CQ2U/CQ2F), two at * 551.… |
| 5316 | `cqov_busy` | (CQOV, 2026-12-20) soldiers inside one another (jefes15, a playtest video). The rescues put a soldier on a route node itself * when cqx_jit found no spot round it: 81F60E00, 81F60680 and 81F7EC40 all at 477.0 -116.0 (node 12, 0.00 u, CQ2U/CQ2F), two at * 551.… |
| 5327 | `cqov_spread` |  |
| 5369 | `cqhop_on` | (CQHOP, 2026-12-22) J41I_cq_r4 (jefes40, 17 min): Uruk12 stood 236 s at 515.1 -181.0 with the order to march, 43 of the 150 reports of a * soldier over 20 s in place, 115 refusals for 16 soldiers: CQ2A holds the jump to the next node while a player is within… |
| 5370 | `cqhop_spot` | (CQHOP, 2026-12-22) J41I_cq_r4 (jefes40, 17 min): Uruk12 stood 236 s at 515.1 -181.0 with the order to march, 43 of the 150 reports of a * soldier over 20 s in place, 115 refusals for 16 soldiers: CQ2A holds the jump to the next node while a player is within… |
| 5388 | `cqsp2_on` | static int cqpmx_pm_at(const float *q); /* (below) |
| 5389 | `cqsp2_settle_on` | static int cqpmx_pm_at(const float *q); /* (below) |
| 5391 | `cqsp2_near_player` |  |
| 5411 | `cqsp3_on` |  |
| 5412 | `cqsp3_score` |  |
| 5431 | `cqsp3_free` | nobody standing there |
| 5439 | `cqsp3_pick` | the node taken, -1 none |
| 5463 | `cqsp4_on` | (CQSP4, jefes43 t27) more places. The 18 route nodes gave the same one 64 times in a match (Q25A). Now up to 26 points of the ring * 52-84 u round player 1 are drawn as well (ten of them round the squad's own site when its next man is due) and stand beside th… |
| 5465 | `cqsp4_note` |  |
| 5466 | `cqsp4_was_near` |  |
| 5468 | `cqsp4_spot` |  |
| 5521 | `cqsp2_spot` |  |
| 5560 | `cqsp2_charge` |  |
| 5576 | `cqfl_on` | (CQFLOAT, 2026-12-20) soldiers in the air (jefes7, a playtest: "enemigos y aliados que estan en el aire"). A soldier put on a * node by a jump (C33A: 81F57800 and 81F55A00 at node 11, 411 -118, z -17) walked on at that height: 490 -122 and 517 -131 at * -15.8… |
| 5577 | `cqfl_drop` | (CQFLOAT, 2026-12-20) soldiers in the air (jefes7, a playtest: "enemigos y aliados que estan en el aire"). A soldier put on a * node by a jump (C33A: 81F57800 and 81F55A00 at node 11, 411 -118, z -17) walked on at that height: 490 -122 and 517 -131 at * -15.8… |
| 5597 | `cqx_dir_on` | (CQXDV, 2026-12-22) the director only ran when player 1 was of Rohan (tt_cqx_on). As Isengard, on the same map with the same * flags and squads, the soldiers were walked by the older marches: Q19A i4 had 777 idle samples against 198 in r4, three * quarters of… |
| 5615 | `cq2u_frame` | ~150 hp): no blow lands on a foe at the same spot. Two soldiers under 0.8 u apart for 2 s: the later one steps 2 u away * (away from the other, else round), on walkable ground at his height, and is sent at his foe again. * TT_VS_OLDCQ2U=1: as before. * (CQ2F)… |
| 5688 | `cqpmx_on` | stretch past B on 5 (P2 put back at 409 -115 "pathmap 5"), C on 6. An order to a node on another map walks nowhere, so the * allies sent to C at t 16 s stood at 324-440 until the stuck rescue jumped them a node on (C33A 30+ times "stuck ... next * node", 13-1… |
| 5689 | `cqpmx_pm_at` | the pathmap with an open cell at q, the nearest to its height (4 u slack; -1 none) |
| 5701 | `cqpmx_seam` | the cell open on both maps (and a step inside the goal's) within 64 u of him that makes the shortest way him -&gt; cell -&gt; goal |
| 5724 | `cqpmx_fix` | 1: walk to out (a seam) instead of p; 2: now on the goal's map |
| 5825 | `a10cm_busy` |  |
| 5838 | `a10cm_swing` |  |
| 5880 | `cqth_step` |  |
| 5899 | `cqth_frame` |  |
| 5956 | `cqaim_frame` | (CQAIM, 2026-12-21) every frame, a soldier whose target (a soldier or player 1) is within 5.5 u (archers 25 u) turns to him at * about 400 deg/s, 520 in the first quarter second of a swing. (CQSENSE) four times a second, a foe of player 1 within 4.5 u * of hi… |
| 6508 | `cql2_retry` | (A9SP) cql2_place's leftovers, one bounded try per side per call (this file's own 1 Hz cadence * in cq_frame already paces it -- never a blocking loop here). |
| 6825 | `cq10p2_slot` | (CQ10P2) Breached Wall, bots L_cq_r10: "[CQ14AA] hunter keeps walking the route at 14.7 u" hundreds of times; CQ14AA keeps a * FIN10K walker on the walk while 10 u or more of it is left and never asks whether it shrinks; three hunters stood 10-15 u * from pla… |
| 6840 | `cq10p2_on` |  |
| 6841 | `cq10p2_noroute` | 1: no FIN10K walk for this hunter now |
| 6846 | `cq10p2_banned` | 1: not to be picked as a hunter now |
| 6851 | `cq10p2_stalled` | the FIN10K walk gains nothing |
| 6868 | `cq10p2_release` | the straight step failed too, inside the no-walk time |
| 6882 | `cq10p3_frame` | (CQ10P3) Breached Wall, bots L_cq_r10: two Isengard soldiers stood the whole match at (-4.6, 7.0) / (-2, 3), 15 u short of B. * The walking graph has them on component 2, three cells (152, 153, 192 at x -6..-3, y 2..7) with no walk out to the main * component… |
| 7328 | `cqrw_on` | node 9 (280 -95) or 10 (342 -102), unlogged: 30 such puts in jefes34's log (28 in the one before), on the main road, often * before P1's eyes. And cq2_watch, run next, took each put for a native jump (over 15 u in a frame): within 40 u of a player * and in vi… |
| 7330 | `cqrw_mark` |  |
| 7338 | `cqrw_walk` |  |
| 7365 | `cqrd_on` | (CQRISKDIR, 2026-12-21) jefes35's bots: CQ19B's exit node goes by where the soldier is, not where he walks. * The big box (285-325) lies across the road between B and C: an Isengard soldier walking west who stepped in at 322 was set * back on node 10 (342 -10… |
| 7367 | `cqrd_seen_out` | the side of the crossing he came from: kept while he walks the north strip over the box |
| 7368 | `cqrd_pick` | static void cqrd_seen_out(int i, uint32_t e, const float *p) { if (i &gt;= 0 && i &lt; COOP_MAXCHARS && (cqrd_e[i] != e \|\| p[0] &gt; 325.0f \|\| p[0] &lt; 285.0f)) { cqrd_e[i] = e; cqrd_x[i] = p[0]; } } /* the side of the crossing he came from: kept while he walks the nort… |
| 7384 | `cqwk_on` | (CQWAKE, 2026-12-22) most of the soldiers standing still 5 s (Q20A: 554 lines as Rohan, 272 as Isengard) had a flag or a foe to go to * and a sleeping brain: idle 0/1/2 (or 8/9/10 of the Uruk graph), or a foe within 28 u behind a corner, which the reorder bel… |
| 7385 | `cqwk_go` | (CQWAKE, 2026-12-22) most of the soldiers standing still 5 s (Q20A: 554 lines as Rohan, 272 as Isengard) had a flag or a foe to go to * and a sleeping brain: idle 0/1/2 (or 8/9/10 of the Uruk graph), or a foe within 28 u behind a corner, which the reorder bel… |
| 7414 | `cq19_watch` |  |
| 7470 | `cqpat_walk` | (CQPATROL, 2026-12-21) "que no esten quietos cuando esten en el punto que vayan paseando sabes? y buscando enemigos": a soldier on * his flag (the director's "on the flag, taking it") stood still up to 15 s. Now every 3.5-6.5 s he walks to another spot of the… |
| 8232 | `cqrf_on` | (CQREFUND, 2026-12-22) some 40 rewards give tickets back, nearly all to player 1's side: in Q21A as Isengard 65 men * died and 110 tickets came back, so its count stood at 290 of 300 after 15 minutes. Each side now gets back at most half of all it has * lost.… |
| 8309 | `cq9p_down` | (CQ9P) the spawn screen: where player 1 comes back |
| 9370 | `cqtw_on` | static uint32_t cqtw_won; /* the match (cq44_start) player 1 took in overtime |
| 9371 | `cqtw_winner` | static uint32_t cqtw_won; /* the match (cq44_start) player 1 took in overtime |
| 9932 | `a9id_old` | static uint32_t cq13h_rec[2], cq13h_gen[2], cq13h_key[2]; /* (A9ID) the title is bound to this reign's actor instance: the placement-record snapshot read when he rises (cq13h_rec), a per-side rise counter as its generation (cq13h_gen) and the model key kept f… |
| 9935 | `cq13h_look` | static int a9id_n_look, a9id_n_drop; /* (A9ID) rate-limited log counters: resolutions (rise) and drops (stale instance) |
| 9956 | `cq13h_name` | : (strstr(n, "lurtz") ? 0 : 4); /* (A9ID) a generic Uruk-hai captain is not Lurtz: EL CAPITAN ORCO unless truly unambiguous |

## `twotowers/src/versus_conquest_b48_nav.inc` (29)

| Line | Function | Comment |
|---:|---|---|
| 16 | `cq48_move_record` |  |
| 19 | `cq14o_move_slot` | 0x53CC0 flags the previous move as canceled before queuing a replacement. |
| 27 | `cq14o_native_move` |  |
| 33 | `cq14o_same_move` |  |
| 52 | `cq14o_move_store` |  |
| 72 | `ia3_point` | { 11u, { 39.342f, -63.994f, 13.815f }, { 39.0f, -65.0f, 12.917f } } /* Courtyard A, low |
| 96 | `ia3_goal` | The approach cell when p is a capture centre that has one. |
| 105 | `ia3_bases` | Two bases whose grid has a walk out to the flags but none back (Amon Hen base 0, Deeping Wall west). |
| 128 | `ia5_spot` | (IA5) The last 20 u of a march to a flag: every soldier aimed at the same cell and the side piled up on it. * Each soldier now gets its own spot 1-2.8 u around the cell (fixed per actor, so the CQ14O dedupe still matches), * on ground, in sight of the cell an… |
| 171 | `ia_side` | (IA7) The 62 Breached Wall bombers (urukHaiBomber*, profile 12) follow WaypointObj37 to the wall whatever the flags * say. Up to TT_VS_IA7MAX (12) live ones at a time get their own job: the leader becomes the nearest rival and * they chase it; the flag march… |
| 172 | `ia7_bomber` |  |
| 175 | `ia_cq_hold` | 1: cq33_move must not send this soldier to a flag now (a bomber on its job, or an archer that has a rival to shoot). |
| 255 | `ia_cq_tick` |  |
| 307 | `cq48_nearest` |  |
| 322 | `cq48_unit` | B48 A3'/A5: one identity ledger survives replans and reinforcements. |
| 337 | `cq48_retire` |  |
| 347 | `cq48_wake` |  |
| 354 | `cq48_recover_allowed` |  |
| 365 | `cq48_recovered` |  |
| 374 | `cq48_safety` |  |
| 412 | `cq48_hole_allies` | A6(a): +114 is the faction used by native actor filters and CQ's B33 roster. |
| 448 | `cq48_prepare` |  |
| 526 | `cq14t_step_clear` | CQ14T: a move that ends inside the engine's 2 u arrival disc cannot * carry a soldier down a chain of short edges. Only join witnessed graph * nodes when the direct walk has floor and is clear at body height. |
| 540 | `cq14t_short_step` |  |
| 556 | `cq48_route` |  |
| 668 | `cq48_cpu_waypoint` |  |
| 688 | `cqfh_on` | (CQFOEHALF, 2026-12-21) a reinforcement in the foe's base (J36 bots, the Breached Wall, L8 cq_r10f): Isengard's front is B, * its own flag; with a player at B, every node within 60 u of it was seen or too near, and FIN10B's last ring (the whole walk, * neares… |
| 690 | `cqfh_foe_half` |  |
| 697 | `cq48_spawn` |  |

## `twotowers/src/versus_contact.inc` (6)

| Line | Function | Comment |
|---:|---|---|
| 27 | `ctr_on` | (CTREACH) |
| 29 | `cto_on` | static int ctr_on(void) { static int v = -1; if (v &lt; 0) v = !getenv("TT_VS_OLDCTREACH"); return v; } /* (CTREACH) |
| 30 | `ct_apart` | (CTOVER) |
| 41 | `ct_on` |  |
| 50 | `ct_blow` | called as an ordered blow starts |
| 64 | `ct_frame` |  |

## `twotowers/src/versus_cq10v10.inc` (9)

| Line | Function | Comment |
|---:|---|---|
| 11 | `cq10v10_on` | Rohan allies were capped at the 7 alive at the start of a roster of 10. Here, on the yard and Amon Hen (4) -- and on the * Deeping Wall (9) only with TT_VS_CQ10V10WALL=1, an experiment: its necks are 5-8 u --: * + a wave takes back by pressure: up to 2 when 1… |
| 17 | `cq10v10_preset` |  |
| 26 | `cqv_id` |  |
| 27 | `cqv_quota` |  |
| 28 | `cqv_reset_level` |  |
| 39 | `cq10v10_more` | one taken back (side as cq_soldier's: 0 Isengard, 1 Rohan); in_call = how many this call has taken so far, this one * included. 1: the caller may take another in the same call |
| 54 | `cq10v10_open` | may a wave still take one more (the old rule took one a call; the quota is checked here for the first of a call too) |
| 61 | `cq10v10_census` |  |
| 79 | `cq10v10_ally_cap` | the yard's ally cap: the preset within the roster (the men not alive at the start come in as reinforcements) |

## `twotowers/src/versus_cq2.inc` (22)

| Line | Function | Comment |
|---:|---|---|
| 8 | `cq2_on` | (CQ2) Conquest rework, Dec 2026 ("los enemigos reaparecen JUSTO EN TU CARA y no van a A, B o C"): * - CQ2SP: every enemy that comes back to life or jumps more than 15 u in one frame is logged with its distance to the * players and whether a camera sees it (th… |
| 10 | `cq2w_on` | (CQ2W) the watch and its put-back (CQ2J) on every simple Conquest: Amon Hen as Isengard and the other maps too |
| 14 | `cq2_player_d` | the nearest human player to p |
| 28 | `cq2_owner_hostile` | owner as the spawns have it (+1 Rohan, -1 Isengard): the players' foes? |
| 30 | `cq2_actor_hostile` | an actor of the players' foes (by its side, alive or not) |
| 38 | `cq2_spawn_fit` | a spot fit for a foe's spawn: far from every player and (strict) out of every camera's view |
| 48 | `cq2_reseat_ok` | (CQ2G) a rescue's teleport of a foe: 0 when it would land in front of a player |
| 70 | `cqgnd_on` | (CQGND, 2026-12-20) the soldiers in the air (jefes15, a playtest video: "estan en el aire los enemigos"). vs_set_position sets * an actor 1.2 u over the ground (TT_VS_PLACEUP: a short drop, for a hero, who falls it); a soldier does not: he walked on at * that… |
| 72 | `cqgnd_settle` | down onto the floor right under him |
| 99 | `cqgnd_put` | static void cqov_spread(uint32_t e, float *p); /* (CQOV) versus_conquest.inc: not on top of another soldier |
| 112 | `cq2_watch` |  |
| 192 | `cq2m_home` | (CQ2M) a rematch starts on the battlefield as the last match left it (no level load: L8_L_cq_r10f, matches 3-6 opened * with all 6 Rohan men standing on B, Isengard's point, and won by domination at 150 s, the earliest). At each match's * start every soldier… |
| 205 | `cq2m_frame` |  |
| 230 | `cq2_census` | (CQ2C) the census |
| 264 | `cq2_anchor_spawn` | (CQ2R) a player camps the side's base: the foe comes back by another point the side holds, far from the players and * out of view, the one nearest the side's own base first (behind its lines) |
| 306 | `cq2i_on` |  |
| 316 | `cq2is_on` | (CQ2IS, 2026-12-20) a small squad's flag stays its flag for its 20 s: with 5-7 villains alive the second flag's quota went * 0 &lt;-&gt; 2 at every death or spawn (a squad under 2 goes to the front), and the whole squad turned back and forth (jefes7: * A 0+2 -&gt; 0+0… |
| 322 | `cqpush_on` | (CQPUSH, 2026-12-22) one side held six flags for five minutes with 6-7 men on the other's last one (Q19A i4: deaths 65 * and 70, tickets 228 to 2: all of it the flags' drain) and the cornered side split its few men over two flags. Now, until * the last charge… |
| 324 | `cq2i_foes_on` |  |
| 325 | `cq2i_plan` |  |
| 456 | `cq2i_pick` | (CQ2I) his job: the flag (-1 the hunt, -3 none: the old orders); def 1 to hold it; flank 1 when bound for a flag * that is not the front one and still 40+ u from it |
| 473 | `cq2i_spawn` | (CQ2IR) a fallen man back by the flag of his side's nearest the front (held 10 s, no foe on it or within 40 u, * nearer the front than the base), out of the ring like CQ2R; the players' foes 50+ u from them and unseen. * Every spawn was at the base, 150-200 u… |

## `twotowers/src/versus_cqboss.inc` (31)

| Line | Function | Comment |
|---:|---|---|
| 13 | `cqb_on` | - P1's blows on a boss (the enemy AI hero, Lurtz) are whole, not halved (promoted: x2.5 as before); * - the AI hero's health x3 (TT_VS_OLDCQBOSSHP=1: x5); * - his name and health bar at the top while he is near (45 u) or for 8 s after P1 hit him. * CQCLASS (T… |
| 17 | `cq3_cls` | (CQ3) the menu's class (options.c tt_vs_cq_class: 0 sword, 1 archer, 2 pike; -1 none) -- the stats then on either side, * the respawn menu or not; PIKE: blows x0.85 at reach (the victim 2.5 u or more away: the lunge's tip), x0.55 close in, * takes 60 %, healt… |
| 18 | `cq3_pike` | (CQ3) the menu's class (options.c tt_vs_cq_class: 0 sword, 1 archer, 2 pike; -1 none) -- the stats then on either side, * the respawn menu or not; PIKE: blows x0.85 at reach (the victim 2.5 u or more away: the lunge's tip), x0.55 close in, * takes 60 %, healt… |
| 19 | `cqb_class_on` |  |
| 26 | `cq3t_on` | (CQ3T) the three classes as a triangle (LOTR Conquest's warrior/archer/scout, Chivalry's footman/vanguard/archer, Mount & Blade's * spears against the big ones): the sword's shield takes the arrows and he cuts archers down, the pike outreaches and fells * bos… |
| 31 | `cq3f_say` | (CQ3F, 2026-12-20) the class you can feel: a playtest (jefes7) "no he visto una diferencia entre uno y otro" -- the CQ3T * edges are numbers in the damage only. Now each one says so when it works, a short line (one kind each 12 s, any 5 s): * the sword's shie… |
| 40 | `cq3t_archer_foe` |  |
| 41 | `cqb_boss` |  |
| 56 | `cqb_name` |  |
| 76 | `cqbr_on` | and no blow of P1's landed on him for 700 ms: the game's own damage call (0x84220, 60, attacker P1 at +0x4BC), so * every Conquest rule (class, openings, the cap, merit, the kill) runs as for a native blow; one each 450 ms; a native * blow that lands within 3… |
| 77 | `cqbr_note` | (from cqb_damage) |
| 84 | `cqbr_hit` |  |
| 92 | `cqbr_facing` | a's forward on (dx,dy) |
| 98 | `cqbr_frame` |  |
| 143 | `cq19_body` |  |
| 166 | `cq19_change` |  |
| 213 | `cq19_run` |  |
| 231 | `cq19_bonus` |  |
| 238 | `cqb_damage` |  |
| 343 | `cqb_frame` | once a life: the class's health |
| 371 | `cqb_class_line` |  |
| 392 | `cqb_draw` | the bar: the boss P1 hit in the last 8 s, else the enemy AI hero within 45 u |
| 418 | `cq19_escort` | CQ19J. Keep a phase clock per opponent. Movement never jumps over a * blocked ray, an unwalkable tile or an edge. Damage uses the normal hook. |
| 438 | `cq19_threat` |  |
| 496 | `jf_cq_frame` |  |
| 559 | `cqdbg_on` | (CQDBG, 2026-12-20) test lines on the screen for a recorded playtest: what the code believes (P1, the boss and his * logical distance, the blows that counted, where each side's men are), so the video shows it next to what is drawn. * Off unless TT_VS_CQDEBUG=… |
| 561 | `cqdbg_match` |  |
| 567 | `cqdbg_hit` | from cq_class_damage: every Conquest blow that landed (in: as the game dealt it, out: after Conquest's rules) |
| 582 | `cqdbg_side` | "H15 A3 B2 C1 b4 x5": alive, at each point, at the base, elsewhere |
| 599 | `cqdbg_side2` | (CQLAYOUT) the same counts in two short lines for the screen's corner: "H15 b4 x5" and "A3*B2C1D0E0" |
| 615 | `cqdbg_draw` |  |

## `twotowers/src/versus_cqduel.inc` (32)

| Line | Function | Comment |
|---:|---|---|
| 35 | `cqah_on` |  |
| 37 | `cqd25_on` |  |
| 43 | `cqd25_fixon` |  |
| 44 | `cqd25_hash` |  |
| 45 | `cqd25_hit` | from cq19_hit: a soldier's blow reached v's damage |
| 54 | `cqd25_dmg` |  |
| 66 | `cqd2_on` | (CQDUEL2, J38 2026-12-21) cq_r4 (Amon Hen, P1 Rohan): most of the duel's time was "far": a man stepped in 3 u at * most, or was blocked once, and then stood 3.3-8 u from his rival for good (never again at that rival). Every blow took its kind * from one count… |
| 67 | `cqd2_dmg` | a saved blow |
| 79 | `cqch_on` | (CQCHARGE, J38 2026-12-21) P1 of Isengard, cq_i11: 13 blows of his Uruk-hai on Rohan against 321. 40 s of the * running game: Rohan's 11 men began 465 swings, the Uruk-hai 22; with their rival held at 4-6 u they stood in state 10 of their * graph (28 states)… |
| 80 | `cqd25_attackers` |  |
| 86 | `cqd25_fit` |  |
| 93 | `cqd25_pick` |  |
| 107 | `cqd25_step` |  |
| 130 | `cqd25_face` |  |
| 137 | `cqd25_owns` | the duel has this soldier: A10CM's push leaves him |
| 144 | `cqd25_rival` |  |
| 159 | `cqrn_on` |  |
| 160 | `cqrn_go` |  |
| 177 | `cqrn_there` | he is at his rival |
| 182 | `cqd25_frame` |  |
| 324 | `cqv25_on` |  |
| 325 | `cqv25_ground` |  |
| 334 | `cqv25_frame` |  |
| 393 | `cqd25_dir_on` | (CQDIR2, jefes25) one director. CQ2I shares each side's men out over the flags every 2 s (the flags held under attack * first, then the front, a cap per flag), and CQXD and cq33 march them by it; but CQMIND's Conquerors and Defenders chose * their own flag, a… |
| 394 | `cqd25_dir_flag` | (CQDIR2, jefes25) one director. CQ2I shares each side's men out over the flags every 2 s (the flags held under attack * first, then the front, a cap per flag), and CQXD and cq33 march them by it; but CQMIND's Conquerors and Defenders chose * their own flag, a… |
| 412 | `cqsw_near` | the nearest living foe (soldier or hero), flat distance; 0 = none in 12 u |
| 426 | `cqsw_count` | static unsigned cqsw_arch[2], cqsw_cd[2][6]; /* contacts by the distance to who was touched: &lt;2.5, &lt;3.6, &lt;5, &lt;6, &lt;8, more |
| 477 | `cqfu_on` | static unsigned cqfu_n[2][5]; /* begun from the decision (24), from the march (3, 4), from elsewhere, stopped at three, stopped with nobody near |
| 478 | `cqfu_hold` | static unsigned cqfu_n[2][5]; /* begun from the decision (24), from the march (3, 4), from elsewhere, stopped at three, stopped with nobody near |
| 480 | `cqsi_on` | static unsigned cqsi_n[2][6]; /* own blows, already the duel's, at his foe, at another, at a hero, nobody near |
| 481 | `cqsi_fit` | static unsigned cqsi_n[2][6]; /* own blows, already the duel's, at his foe, at another, at a hero, nobody near |
| 486 | `cqsi_frame` |  |

## `twotowers/src/versus_cqempty.inc` (9)

| Line | Function | Comment |
|---:|---|---|
| 11 | `cqe_on` | melee, archer, special (shield, bomber, captain, berserker) -- and the army is copies of those templates, so the size and the * mix no longer hang on how the mission names its men (the Yard's 6 archers of 10: orcArcher#, orcArcherObj#, orcArcher11s). * Size:… |
| 23 | `cqe_level` |  |
| 36 | `cqe_want` | the side's size: Isengard (0) as CQ12P's orcs, Rohan (1) as its allies; 0 = this side is not ours (the Breached Wall's Rohan: G5) |
| 57 | `cqe_side` |  |
| 59 | `cqe_role` | -1 not a soldier of the army (cut as before: trolls, Lurtz, the lesser orcs), else 0 melee / 1 archer / 2 special |
| 71 | `cqe_count` | how many of a role, the template included |
| 80 | `cqe_cut` | the loader's record: 1 = not made (cut), 0 = made (a template), -1 = not ours (the old path decides) |
| 102 | `cqe_build` | after the template is made (coop_last_char = orig): its copies |
| 130 | `tt_cqempty_copy` |  |

## `twotowers/src/versus_cqflank.inc` (10)

| Line | Function | Comment |
|---:|---|---|
| 15 | `cqf_on` | than a third of them by the second (occupancy), never under player 1's CQ9U order to that point, not within 25 u * of the point, and only if his own way by it is &lt;= 135 % of the first. Kept 8 s (hysteresis), then picked again. * - Defence: a point of the side… |
| 28 | `cqf_log` |  |
| 31 | `cqf_dijkstra` | static int cqr_post_pick(uint32_t e, int point, uint32_t now, const int **nx, const float **ds); /* (CQROLES) versus_cqroles.inc |
| 49 | `cqf_walk` | the true length from node a along a next table to goal; &lt;0: no way (or a loop) |
| 61 | `cqf_prepare` |  |
| 117 | `cqf_side` |  |
| 118 | `cqf_fighting` |  |
| 121 | `cqf_pick` | cq48_route, for a soldier (not the CPU's P1 waypoint): the next-hop and distance tables of his route |
| 159 | `cqf_defending` |  |
| 165 | `cqf_frame` | cq33_frame, after the planner: the reserve for a threatened flag, and the stats |

## `twotowers/src/versus_cqmarch.inc` (6)

| Line | Function | Comment |
|---:|---|---|
| 15 | `cqmr_on` |  |
| 16 | `cqmr_goal` | cq33_move took or keeps this march |
| 26 | `cqmr_open` |  |
| 37 | `cqmr_search` |  |
| 80 | `cqmr_step` |  |
| 97 | `cqmr_frame` |  |

## `twotowers/src/versus_cqmind.inc` (26)

| Line | Function | Comment |
|---:|---|---|
| 29 | `cqm_all_on` |  |
| 30 | `cqm_a_on` |  |
| 31 | `cqm_u_on` |  |
| 32 | `cqm_h_on` |  |
| 33 | `cqm_rand` |  |
| 40 | `cqm_reset` |  |
| 53 | `cqm_bind` |  |
| 80 | `cqm_enemy` |  |
| 84 | `cqm_is_enemy` |  |
| 88 | `cqm_enemy_count_for` |  |
| 96 | `cqm_pick_enemy` |  |
| 114 | `cqm_flag_foes` |  |
| 115 | `cqm_pick_flag` |  |
| 132 | `cqm_log_choice` |  |
| 139 | `cqm_choose` |  |
| 145 | `cqm_crowded` |  |
| 155 | `cqm_priority` |  |
| 161 | `cqm_target_valid` |  |
| 170 | `cqm_route_flag` |  |
| 179 | `cqm_near_enemy` |  |
| 190 | `cqm_send_enemy` |  |
| 198 | `cqm_attacking` |  |
| 203 | `cqm_unstack` |  |
| 233 | `cqm_apply` |  |
| 241 | `cqm_frame` |  |
| 273 | `cqm_damage` |  |

## `twotowers/src/versus_cqphase.inc` (12)

| Line | Function | Comment |
|---:|---|---|
| 14 | `cqph_on` |  |
| 20 | `cqph_live` |  |
| 21 | `cqph_act` |  |
| 22 | `cqph_held` | Lurtz before his act |
| 26 | `cqph_home` | the flag nearest the side's base |
| 32 | `cqph_middle` |  |
| 42 | `cqph_horn` |  |
| 53 | `cqph_lurtz` |  |
| 60 | `cqph_enter` |  |
| 80 | `cqph_big` | the great one of side s (cq_soldier's side) |
| 96 | `cqph_veterans` | 3 of the losing side's soldiers with twice the health |
| 116 | `cqph_frame` |  |

## `twotowers/src/versus_cqroles.inc` (10)

| Line | Function | Comment |
|---:|---|---|
| 11 | `cqr_part` | to 45 s, then the flag itself for 30 s. Log at release: time held, a rival in range seen, a blow landed (G3A). * R retreat: a soldier at &lt;= 25 % health walks to a flag of his side with no foe on it (&gt;= 15 u away), 8 s, then the * planner again; never the last… |
| 17 | `cqr_log` |  |
| 27 | `cqr_prepare` |  |
| 72 | `cqr_retreating` |  |
| 74 | `cqr_following` |  |
| 81 | `cqr_busy` |  |
| 82 | `cqr_release` |  |
| 94 | `cqr_post_pick` | cqf_pick, first: an archer marching to a flag takes its post's tables near it. 1: tables replaced. |
| 130 | `cqr_fight_since` |  |
| 132 | `cqr_frame` | cq33_frame, next to cqf_frame |

## `twotowers/src/versus_g8.inc` (28)

| Line | Function | Comment |
|---:|---|---|
| 47 | `a9cb_old` | TT_VS_OLDA9CB=1: keep g8s's G8R (shared budget, hashed cooldown cache, cooldown marked before acting, queue never cleared on its own) exactly, for before/after comparison. Default (0): the fixes below. |
| 58 | `a9cb_log` | one [A9CB] log line, rate-limited and counted apart per player (J1-J4); -1 in a field means "not applicable here" |
| 66 | `g8_mode` |  |
| 67 | `g8c_on` |  |
| 74 | `g8p_on` |  |
| 81 | `g8_prog` | (G8C or G8P: the steps are counted) |
| 86 | `g8r_on` | static void g8r_reset(const char *why); /* (A9CB, review) forward declaration: g8c_newgame calls it before the G8R section |
| 92 | `g8_diff` | (Conquest: its menu difficulty -- cq41_diff sits in the B44 archive, #if 0) |
| 99 | `g8c_total` |  |
| 104 | `g8c_next` |  |
| 110 | `g8c_reset` |  |
| 118 | `g8c_goal` | how many combos player p has earned so far |
| 126 | `g8c_catchup` |  |
| 143 | `g8c_answer` | sub_0009CAB0: the answer for a move picker's ask, or -1 (leave it) |
| 163 | `g8c_shop` | the Survival shop's COMBO: one more combo (1: done, 0: none left) |
| 164 | `g8c_buy` |  |
| 171 | `g8c_newgame` | (A9CB) isolate G8R by match too |
| 182 | `g8r_reset` | (A9CB) G8R's own level/round tracking: independent of g8c_level/g8c_vst, so the queue and cooldown cache are cleared on a level or round change even with both G8C and G8P off (g8c_reset was never called then) |
| 190 | `g8r_cool` | (A9CB) e's cooldown: an exact address match (replaces (e&gt;&gt;4)&63, where two actors 0x400 apart could evict each other's entry and lose the cooldown early). mark=1 only when the caller is about to actually emit the swing/walk-in (see g8r_react below), not merel… |
| 207 | `g8_foe` |  |
| 212 | `g8r_react` |  |
| 230 | `g8_hit` | sub_00084220, after the hit: kills for G8C, the hurt enemy for G8R |
| 245 | `g8r_frame` |  |
| 290 | `g8p_pct` | ---------------- G8P ---------------- |
| 291 | `g8p_catchup` | ---------------- G8P ---------------- |
| 309 | `g8p_note` | (sub_00053090) a player's machine gets INP_COMBO1-4 |
| 319 | `g8p_dmg` | (sub_00084220, before the hurt) a player's combo hit on an enemy: its damage at the earned power |
| 343 | `g8_frame` |  |

## `twotowers/src/versus_gravity.inc` (5)

| Line | Function | Comment |
|---:|---|---|
| 8 | `gvb_on` | GRAVBACK (2026-12-22): every character that moves is on one of the game's lists (the object at [0x49E8D8], run once a * frame by 0x000C79B0), and only the ones on it fall, land and follow the ground (0x000B9530). OnSpawn (0x80E50 -&gt; * 0xB8E40) puts him there;… |
| 9 | `gvb_floor` | the floor to stand on: just below, else the one he is buried under |
| 19 | `gravback_run` |  |
| 72 | `gvc_set` | GRAVCATCH (2026-12-22): a soldier back on the list whose feet are a hair under the floor (carried up a slope with an old * height, or put down across a seam) starts the ball sweep of 0xB9530 beneath it, meets nothing and falls for ever: from 6 * to 49 a match… |
| 83 | `gvc_step` | GRAVHOLD (2026-12-22): in the i4 match of t25 the net brought one man (Gimli) back 1461 times in 9 minutes: the ball sweep never met * the floor for him, though it was there. Now the place kept as "where he stood" must have a floor under it, and after three f… |

## `twotowers/src/versus_ia_nativa.inc` (1)

| Line | Function | Comment |
|---:|---|---|
| 128 | `ia1_forget` | (SVDIR) the next chase is sent |

## `twotowers/src/versus_jefes.inc` (42)

| Line | Function | Comment |
|---:|---|---|
| 8 | `jf0_find` |  |
| 29 | `jf0_dump_bank` |  |
| 48 | `jf_boss_frame` |  |
| 108 | `jf_hp_max` | (JF3) Conquest: its boss (versus_cqboss.inc jf_cq_frame picks him: the enemy AI hero or Lurtz, near P1 or hit by him) |
| 114 | `jf1_on` |  |
| 115 | `jf1_log` |  |
| 116 | `jf1_clip_bytes` |  |
| 130 | `jf1_rd32` |  |
| 132 | `jf1_bad_clip` | the clip's own checks: why it cannot be used, or NULL |
| 151 | `jf1_name_match` |  |
| 164 | `jf1_pick_body` |  |
| 177 | `jf_lvl_on` | static void jfpre_forget(void); /* (JFPREARM) |
| 178 | `jf_level_check` | static void jfpre_forget(void); /* (JFPREARM) |
| 189 | `jf1_bank_ok` | (JFLVL) a bank still a bank: header, table inside it |
| 197 | `jf1_give_back` |  |
| 217 | `jf1_release` |  |
| 228 | `jf1_tick` | every Survival frame: the bosses no longer bosses get their native bank back (3 s on, after their fall) |
| 236 | `jf1_boss` |  |
| 327 | `jf1_slot_ms` |  |
| 334 | `jf1_force_test` | (testing, TT_VS_JF1FORCE) how to make him play a slot: 1 the request words (+0x2D4 slot, +0x2CC flag), 2 the playing words |
| 368 | `jf2_unswap` | the slot that showed his charge gets its own clip back |
| 380 | `jfpre_on` |  |
| 381 | `jfpre_forget` |  |
| 382 | `jfpre_undo` | slots 41 and 43 get their own clips back |
| 388 | `jf2_on` |  |
| 389 | `jf2_kind_now` |  |
| 400 | `jf2_phase_now` | 0 not his own clip, 1 telegraph, 2 impact, 3 vulnerable, 4 recovery, 5 roar, 6 stun, 7 death |
| 416 | `jf19_stats` |  |
| 421 | `jf2_boss_start` |  |
| 434 | `jf2_boss_end` |  |
| 448 | `jf2_loops` | (JF3N) the instance: +0x258 set by the game at a one-shot clip's end (it moves on no more), +0x25C the clip loops. * A clip we start took both from the one before: the roar looped (walking's flag), standing after a clip's end stood * at 35 ms (the end flag) -… |
| 449 | `jf2_loco` | (JFRATK3) stand / walk / run / turn |
| 450 | `jf2_play` | static int jf2_loco(uint32_t s) { return s == 0u \|\| s == 1u \|\| s == 2u \|\| s == 9u \|\| s == 10u \|\| s == 33u \|\| s == 34u; } /* (JFRATK3) stand / walk / run / turn |
| 462 | `jf2_free` | free to be made to roar / be stunned: standing, walking or running (his native idle / walk slots), not knocked |
| 475 | `jfidle_on` | (JFIDLE, jefes30, COMMON) jefes23's Survival log: of 120 one-second looks at Lurtz in his 132 s fight, 22 in slot 74 (a stance * transition) and 13 in slot 110 (a tired slump), most 4.5-12 u from P1 -- and both the forced blow (SVBOSSATK) and the attack * ord… |
| 476 | `jfidle_slot` |  |
| 485 | `jf_boss_can_swing` | (SVBOSSATK) not in his roar, stun or one of his own clips |
| 493 | `jf2_frame` |  |
| 813 | `jf2_boss_hit` | a blow on the boss (the damage call, SVBO2's hook): counted for the stun; its factor (1.5 in an opening) |
| 840 | `jf2_gb_stat` | (JFGUARDBREAK) for versus_sv_bo2.inc |
| 847 | `jf2_counter` | (JFCOUNTER, 2026-12-21) after his guard, his blow back: the next attack order (JFAGGR, one every 0.8 s) comes 0.2 s after a * blocked blow. Taken from the Versus CPU (twotowers_manual.c, vs_cpu: "after either it goes straight back at him (the * counter)" -- a… |
| 855 | `jf2_foe_blow` | his blow on a hero: nothing in his roar, stun or death, nor out of his attack's hit window |

## `twotowers/src/versus_respawn.inc` (3)

| Line | Function | Comment |
|---:|---|---|
| 9 | `rsok_on` | floor a hero can reach, and does a body fit. Until now each chooser had its own tests and none asked the heroes' floor of the * Blender export (versus_zona.inc, only the pulls did) nor for room round the body: soldiers and orcs came up past the map's * edge,… |
| 12 | `rsok_room_at` | 0 fits, 1 a wall by him, 2 a roof on him |
| 20 | `rsok` |  |

## `twotowers/src/versus_ruta.inc` (8)

| Line | Function | Comment |
|---:|---|---|
| 28 | `ruta_on` |  |
| 34 | `ruta2_on` |  |
| 40 | `ruta_shut` |  |
| 47 | `ruta_fill` | every cell reachable from a (stops at b); the count, the cells in ruta_q, where each was come from in ruta_par |
| 66 | `ruta_line` | a straight line from (x0,y0) to (x1,y1), in cells, that goes through no wall |
| 83 | `ruta_solve` | whole = 1 (another map than the game asked for): only a full way between two points on it |
| 141 | `ruta_other` | the map the game asked for does not hold both: one that does, with a whole way between them |
| 153 | `sub_0005F130` |  |

## `twotowers/src/versus_survival.inc` (121)

| Line | Function | Comment |
|---:|---|---|
| 198 | `sv_rand` |  |
| 208 | `svhd_on` | 8-11 on: SVPRESS halved the blows of a hero under attack, 10 orcs at most took turns, SVTHREAT's blows * stopped at x1.5, the base blow grew by 4 a wave past 20. Waves 1-3 stay near what they were; from there on nothing levels off: * - SVPRESS's cut fades: ha… |
| 232 | `svpr_k` |  |
| 233 | `svpr_wave` | sv_wave is set, its size not yet: a restarted wave keeps its theme |
| 245 | `svpr_elite` | beside the wave's own elites, never the boss (he is chosen later, from any of them) |
| 485 | `sv_wave_now` | (SVWAKEUP) |
| 787 | `svpay_on` | (SVPAY, jefes28) the shop was useless (jefes23 log: wave 2, 21 kills and points for 1; wave 3, 32 kills and points * for 1): the shop's points came only from the native experience, which most kills never give, and the wave bonus went * to the score alone. Now… |
| 788 | `svpay_give` |  |
| 834 | `svbhp_boss` | (jefes23 SVBOSSHP) the boss's health: was his wave's health x4 (Lurtz 7936 at wave 3 = some 200 blows of a hero's ~40, * "infinite health", a playtest). Now x1.25, kept between 18 and 36 blows (+8 a boss after the first, at most 80; x1.6 with * two heroes) of… |
| 857 | `svth_mult` | (jefes23 SVTHREAT) every wave played makes the orcs harder on top of the old curves (the climb was hard to feel, a * playtest: "more health, more strength every round"): health x(1 + 0.07 a wave after the first, at most x1.8), blows * x(1 + 0.05 a wave, at mo… |
| 922 | `svpace_on` | (SVPACE) the run's pace: few gifts and few words in the first waves, more as they climb (Black Ops: a few drops a round, the strong ones later; Gears' Horde: the bonus waves later; Halo's Firefight: one thing at a time). TT_VS_OLDSVPACE=1: as before |
| 923 | `svpace_p` | the waves played, this one counted |
| 924 | `svpace_drop_pct` | was 15 % a kill |
| 925 | `svpace_drop_cap` | the loot a wave (was 4, elites 8) |
| 930 | `svpace_specials` | the director's specials a wave |
| 932 | `svpace_once` | 1 the first time this wave (the rest: done, unsaid) |
| 1767 | `droplife_over` | (DROPLIFE, jefes42) the frame's `now` is taken at its start and an orc slain later in the same frame stamped its loot some ms ahead: the unsigned age was * huge and the loot was gone two lines later, untaken (20 and more in the bots' matches, 2 in a played on… |
| 2100 | `svbr_step` | minutes), outside both reaches -- SVBOSSATK swings at 3.4 u, the hero's sword reaches about 3 -- so his blows fell short and * the hero hit him 9 times in 80 s ("muchos golpes tuyos no le encajan", "la pelea es demasiado larga"). Two closings, on the * boss o… |
| 2122 | `svbr_pull_frame` | #include "versus_contact.inc" /* (SVCONTACT, CQCONTACT) blows that reach |
| 2159 | `svbl_on` | static int jf2_hold; /* (tentative, versus_jefes.inc) his roar / stun |
| 2170 | `svbw_tick` | static uint32_t jf1_inst; /* (tentative, versus_jefes.inc) |
| 2205 | `svbf_on` | (SVBOSSFACE, 2026-12-22) jefes40 bots, Lurtz in wave 9 at 24 fps: 126 s of fight, 22 ways in, 1 reached the hero, no blow landed * (the common orcs, at the same 5 u/s, reach him 47 % of the time). Sampled, each swing of his began facing 88-177 degrees off the… |
| 2206 | `svbf_face` | (SVBOSSFACE, 2026-12-22) jefes40 bots, Lurtz in wave 9 at 24 fps: 126 s of fight, 22 ways in, 1 reached the hero, no blow landed * (the common orcs, at the same 5 u/s, reach him 47 % of the time). Sampled, each swing of his began facing 88-177 degrees off the… |
| 2223 | `ords_on` |  |
| 2225 | `ords_blow` |  |
| 2243 | `svbl_tick` |  |
| 2409 | `svlz_on` | (SVLURTZ, 2026-12-20) the boss of Amon Hen is Lurtz, not a promoted orc ("los jefes no valen para nada es la misma skin de * orco normal... estaria bien que fueran pues villanos", a playtest of jefes7). His placement record (lurtzObj1) is kept at the * load (… |
| 2410 | `svlz_is` | (SVLURTZ, 2026-12-20) the boss of Amon Hen is Lurtz, not a promoted orc ("los jefes no valen para nada es la misma skin de * orco normal... estaria bien que fueran pues villanos", a playtest of jefes7). His placement record (lurtzObj1) is kept at the * load (… |
| 2411 | `svlz_pass` |  |
| 2412 | `svlz_wait` |  |
| 2425 | `svw10_hold` | (SVW10, 2026-12-21) jefes23's log: of 59 "still passive" orcs within 12 u that went AWAY from the hero, * 20 sat in brain state 10. Conquest's CQXW10 found the Uruk graph (28 states) drops its hub 8 to 10 whenever input 6 * is not held, and 10 has no way back… |
| 2522 | `svbup_try` | static int32_t svbo2_cap(uint32_t v); /* (SVBOSSUP) versus_sv_bo2.inc |
| 2960 | `sv19_hud` | static int sv_cap(void); /* (B24) wave-start modifier log uses the actual cap |
| 2969 | `sv19_bar` |  |
| 2975 | `sv19_shop_panel` |  |
| 2980 | `sv19_phase_log` |  |
| 3008 | `sv19_intro_draw` | sv_draw runs during the countdown, before sv_frame is available. The host * posts its long introduction after sv8e_hint. Never queue it ahead of 3-2-1. |
| 3682 | `svair_on` | (SVAIRSWING, 2026-12-21) the J35 bot runs, Amon Hen wave 4 (le_ah): the last two orcs circled the hero 25 s at 5-9 u in the * brain's state 4 (attacking) and no blow landed either way; SVDIR's turns stood at 70 for 30 s, its longest wait 3.7 s against * a pat… |
| 3707 | `svai_on` | - a walk order is "kept" while the orc has moved 1 u (IA1), circling counts as moving: 6 s of no orders. * Now every standing orc keeps a clock of his last act (a swing seen, a turn, a walk in). Within 9 u: past the wave's * patience (5 s, 0.3 s less a wave,… |
| 3711 | `svdr_real` | (SVDIRREACH) swinging for real: the brain's swing or @FlagAttacking, not state 4 alone |
| 3716 | `svai_busy` | return ords_blow(e, c, 0, coop_now()); /* (ORDSTALE) |
| 3730 | `svai_walk` |  |
| 3749 | `svlg_on` | - a frame with no time passed is no failure; * - from up to 9 u (it was 7: 7-9 u was one more walk order), with the time that way takes at 5 u/s plus 0.4 s; * - the brain is told too (the attack edge 0x14: its charge, state 4), so he runs instead of sliding,… |
| 3759 | `svtn_on` | way blocked) cost the orc his whole patience again and kept the swinger's place for 1.2 s; a lunge was begun with a rock or a * comrade's ledge between; and the next one waited for the lunge clock whatever his own wait. Now: * - a failed turn gives the place… |
| 3763 | `svai_pat` | how long an orc beside a hero waits for his turn |
| 3772 | `svtn_fail` |  |
| 3777 | `svtn_clear` | 1: floor and air all the way to the hero |
| 3784 | `svtn_round` | to the emptiest side of his hero |
| 3804 | `svdr_swing` |  |
| 3811 | `svdr_frame` | 1: the lunge has this frame |
| 3847 | `svhog_on` | (SVHOG, 2026-12-22) the turn goes to the longest-waiting orc within 9 u, but only svai_step hands turns out, and the hunt skips it * for an archer who shoots from where he stands (SVBOW) and for an orc on his way to a seam (SVPMX). Such a one never took his *… |
| 3848 | `svai_step` |  |
| 3934 | `svpmx_on` | (sub_00056260: 0.9 against 1.0, 0.0 when he has none). jefes10's log: of 137 "still passive" checks, 104 had the orc on * another map than the hero (37.5 u off on average, 79 walking away), 33 on the same (12.7 u). Amon Hen's survival ground is * four maps (1… |
| 3938 | `svpmx_hold` | 1: walking to a seam just now, leave his order alone |
| 3948 | `svpmx_zok` | his height inside the pathmap's (4 u slack): not a map of another floor |
| 3954 | `svpmx_move` | cq33_move: walk to a spot, his own pathmap |
| 3964 | `svpmx_seam` | the cell on both maps (walkable on pe and ph) within 48 u of the orc that makes the shortest way orc -&gt; cell -&gt; hero |
| 4011 | `svrk_on` |  |
| 4012 | `svrk_cx` |  |
| 4013 | `svrk_cy` |  |
| 4014 | `svrk_get` | the field to use, NULL none |
| 4024 | `svrk_active` |  |
| 4025 | `svrk_tick` | each frame: the field made or kept up |
| 4071 | `svrk_cell` | his cell on the field, or one beside it, at his height; -1 |
| 4080 | `svrk_pm` | a pathmap that holds both spots: the hero's, his own, any; ~0 |
| 4088 | `svrk_spot` | a spot on the field out of sight, 16-60 u of way from the hero, the shortest of a few |
| 4104 | `svrk_spot_any` |  |
| 4105 | `svrk_hold` |  |
| 4111 | `svrk_drop` |  |
| 4113 | `svrk_step` | 1: this tick is his (on the way by the ground, or set down on it) |
| 4155 | `svpmx_step` | 1: this tick is his (walking to a seam, or just brought), the rest of the hunt leaves him |
| 4237 | `svch_on` | holds. Now an Uruk (28-state graph) charging a hero from under 9 u, on his level, keeps mode 3 and input 6 every frame until the * blow, while fewer than the director's cap are at that hero (2 + wave, 3 to 10; hard +2, easy -1). TT_VS_OLDSVCHARGE=1: as before… |
| 4238 | `svch_frame` | holds. Now an Uruk (28-state graph) charging a hero from under 9 u, on his level, keeps mode 3 and input 6 every frame until the * blow, while fewer than the director's cap are at that hero (2 + wave, 3 to 10; hard +2, easy -1). TT_VS_OLDSVCHARGE=1: as before… |
| 4273 | `svdr_tick` | (SVDIRREACH) each frame: the lunges under way (the hunt itself is a 0.5 s tick) |
| 4292 | `svpmx_log` |  |
| 4301 | `svaim_frame` | (SVAIM, 2026-12-21) every frame, an orc after a hero within 5.5 u (archers 25 u) turns to him at about 400 deg/s, and in the * first quarter second of his swing at 520 deg/s (later in the swing he keeps his line: the hero can still step out of it). * Not the… |
| 4324 | `svaim_reach` |  |
| 4333 | `svbow_on` | static unsigned svbow_n[4]; /* arrived, bolts, forced, bolts within 1.5 s of a forced one |
| 4334 | `svbow_recent` | shot in the last 8 s: SVFROZEN leaves him |
| 4340 | `svbow_note` | from svvar_note_shot: a real bolt |
| 4348 | `svbow_step` | 1: he shoots from here, the hunt lets him be |
| 4823 | `svrohan_on` | (SVROHAN) 16ROHAN1 Survival by five phases; TT_VS_OLDSVROHAN=1: the old free arena |
| 4938 | `sv_settle_on` | (SVSETTLE, 2026-12-20; from the CQ session's CQGND) vs_set_position leaves an actor at floor + 1.2 u (TT_VS_PLACEUP: a hero drops it, * an orc does not, he walks on floating at that height): the game's SetPosition at z itself, and every copy of his place |
| 4939 | `sv_settle_at` | (SVSETTLE, 2026-12-20; from the CQ session's CQGND) vs_set_position leaves an actor at floor + 1.2 u (TT_VS_PLACEUP: a hero drops it, * an orc does not, he walks on floating at that height): the game's SetPosition at z itself, and every copy of his place |
| 4959 | `svgr_deep` | (SVGRDEEP, J36 2026-12-21) An orc knocked down on Amon Hen's slopes (x 130-180, y -140..-173) ends 1.1-6 u under the * floor the heroes stand on, often on a cell off the walk union (0/-1). SVGR's snap needs a walkable cell and casts its ray * from only 3 u ov… |
| 4998 | `vs_ground_rescue` |  |
| 5145 | `sv_r3_trap2` | (SVBAN) REV3S banned those spots for the whole level, for good (and across matches on the same level: coop_level_n * stays). "Trapped" also fires on an orc that only stood idle, so a good site got banned too; up to 32 spots of 8 u * piled up and the longer on… |
| 5157 | `sv_r3_trap` |  |
| 5214 | `sv_closed_near` | (SVCLOSEDNEAR) the Westfold runs: 292 of 431 'closed' parks were within 20 u of a hero (the boss three times, full life). * Zones are the nearest seed, so 15 u off a hero can read as a shut zone, and a hero who goes down drops out of the * reachable count at… |
| 5226 | `sv_nearkeep_on` | (SVNEARKEEP, 2026-12-22) the J39 bot hour: 47 live orcs parked 'standoff' 9 u off the hero on average, every one behind the * camera: the orc at your back was gone. Within 15 u an unseen orc is now brought in like a seen one (sv_f4m_step, over checked * groun… |
| 5227 | `sv_nearkeep` | (SVNEARKEEP, 2026-12-22) the J39 bot hour: 47 live orcs parked 'standoff' 9 u off the hero on average, every one behind the * camera: the orc at your back was gone. Within 15 u an unseen orc is now brought in like a seen one (sv_f4m_step, over checked * groun… |
| 5234 | `sv_seen_hold` |  |
| 5251 | `sv_badput_mark` | (SVBADPUT) from sv_tail_bring |
| 5318 | `sv19_ghost` |  |
| 5331 | `sv19_react` |  |
| 5434 | `svseeds_pm` | the first pathmap whose open cell holds p (its Z range too), -1 none |
| 5449 | `svseeds_on` |  |
| 5454 | `svseeds_init` |  |
| 5475 | `svseeds_off` | back to the old table for this row |
| 5481 | `svseeds_tick` | sv_frame, every frame: cheap unless the level changed |
| 5514 | `svrohan_tick` | (SVROHAN) once per level 7 load: each row's ground, label and reach, for the log only |
| 5534 | `sv19_seed_ok` | SVSEEDZ: a path test of -1 is not proof of connectivity across floors. * Check both the seed/substitute and the final ground returned by the ray. |
| 5696 | `a9sv_old26` |  |
| 5718 | `a9sv_sub_lookup26` | which-th substitute row for (level, origxy); 0 when exhausted. |
| 5929 | `svstg_on` | (SVSTG) a playtest of jf4j: "between rounds every enemy pops out of thin air at once". The horde refilled every * 250 ms, up to 6 a refill, all 6 at the refill's one site (sv26_admit reuses a site within the same tick): a wave * of 12-20 appeared in about a s… |
| 5930 | `svstg_cut` | (SVSTGCUT, jf4n) the far-only tries: 30 of 40, 18 of 24 (was 30 of 24: never the nearer fallback) |
| 5932 | `svstg_close_recent` | static int svstg_cut(int bo2) { return getenv("TT_VS_OLDSVSTGCUT") ? 30 : (bo2 ? 30 : 18); } /* (SVSTGCUT, jf4n) the far-only tries: 30 of 40, 18 of 24 (was 30 of 24: never the nearer fallback) |
| 5939 | `svstg_note_site` |  |
| 5942 | `svll_now` | (SVLULL, 2026-12-22) no orc within 26 u of any standing hero for 3 s with kills still to come: the reinforcement comes every 0.2 s, * from 40 u (still out of sight) and the short walks first, until one is on him again. TT_VS_OLDSVLULL=1: as before. Log [SVLUL… |
| 5956 | `svstg_gap` |  |
| 5978 | `sv26_spot26b` |  |
| 6600 | `svpay_points_now` | (SVPAY) for its log, above |
| 6611 | `svshop2_on` | static uint32_t svshop2_buy_t; /* (SVSHOP2) the last buy press: its answer is shown for a moment, then the shop again |
| 6618 | `svshop3_on` | (SVSHOP3, jefes25) the jefes23 playtest ("la tienda no vale para nada", log: "press 6" = A and the stick down in one frame, * so the row moved before the buy; BACK pressed again and again: the open shop was one line among the notices): * a buy press moves no… |
| 9455 | `svshop4_on` |  |
| 9456 | `svshop4_watch` | the opening and the closing, whoever did it |
| 9710 | `svshop3_panel` | (SVSHOP3, jefes25) the open shop as a panel: title and points, one row per item (name; price green if it can be * paid, red if not, grey if sold out), the chosen row lit, the keys (or the last buy's answer) in its foot. * Split screen keeps the old line (the… |
| 9715 | `svshop3_draw` |  |
| 9761 | `sv19_shop` |  |
| 11418 | `a10wd_bring` | ledge, a pathmap apart) nothing ever moves them, and "WAVE N" sits on screen with nobody to fight (user: "tras 3 rondas * no salen enemigos"). So, a kill clock of its own: * 40 s with no kill: every 3 s the farthest standing orc past 32 u is set down by a her… |
| 11429 | `sv_a10wd` |  |

## `twotowers/src/versus_sv50.inc` (28)

| Line | Function | Comment |
|---:|---|---|
| 40 | `sv50_on` | static unsigned char sv50_in_file[16]; /* the rows the last archive copy holds |
| 46 | `sv50_wanted` |  |
| 54 | `sv50_row_name` | the row of an object's name, or -1 |
| 61 | `sv50_live` |  |
| 65 | `sv50_big_body` | (SV50WARG) the game builds the warg kinds (+2F0 = 0B or 5E) as 0x560 bytes: sub_000BC750 keeps the last two places of * their run at +540..+54C and counts from +550. A warg put on an orc's 0x540 wrote those over the brain that sits right * after him (round 26… |
| 71 | `tt_sv50_body` |  |
| 72 | `sv50_body_made` |  |
| 80 | `sv50_row` |  |
| 86 | `sv50_keep` | -2 this does not apply; else what svvar_keep_placement answers |
| 101 | `sv50_copies` | sv_build_horde: how many more of this placement, or -1 when the rows are not in use |
| 110 | `sv50_record` | ---- the archive ---- |
| 128 | `sv50_want` | the resource `key` of any of the types, from `src`, into the set unless the level has it already |
| 142 | `sv50_redirect` |  |
| 208 | `sv50_reset` |  |
| 217 | `sv50_contig` |  |
| 225 | `sv50_str` | a string of the state, made there when it has none; 0 without room |
| 239 | `sv50_find` |  |
| 245 | `sv50_global` |  |
| 261 | `sv50_state` |  |
| 296 | `sv50_ready` | the row's table in the other level's state, under this level's name and with this level's objects in it |
| 326 | `sv50_mask` |  |
| 332 | `sv50_machine` |  |
| 360 | `sv50_brain_own` |  |
| 362 | `sv50_machine_swap` | the queue's "this movement/brain machine to this actor": the row's own |
| 372 | `sv50_event` | a script event (sub_0009E9D0): 1 when it ran in the other level's state |
| 397 | `sv50_hw_ptr` | testing (TT_SV50_HWATCH=&lt;address&gt;): the processor watches that word (a brain's first); a coordinate written * there is logged with who wrote it. Costs nothing when unset. |
| 398 | `sv50_hw_arm` | testing (TT_SV50_HWATCH=&lt;address&gt;): the processor watches that word (a brain's first); a coordinate written * there is logged with who wrote it. Costs nothing when unset. |
| 408 | `sub_00054450` | the brain's frame (sub_00054450, ECX the brain): his pointers to other objects are sound, whatever machine runs him. The warg of * Rohan crashed the game here with a coordinate in one of them. Says which, once a second, and clears it. |

## `twotowers/src/versus_sv50b.inc` (38)

| Line | Function | Comment |
|---:|---|---|
| 20 | `sv50b_on` | static uint32_t svb5_reel[SV_MAXF], svb5_reel_e[SV_MAXF]; /* reeling: until when, who |
| 21 | `sv50b_row` | static uint32_t svb5_reel[SV_MAXF], svb5_reel_e[SV_MAXF]; /* reeling: until when, who |
| 22 | `svb5_is_boss` |  |
| 23 | `svb5_min` |  |
| 25 | `sv50b_big` | he is one of those with a fight of his own |
| 26 | `svb5_slot` | he is one of those with a fight of his own |
| 35 | `svb5_pct` |  |
| 42 | `svb5_hero` | the nearest hero who stands |
| 52 | `svb5_sees` |  |
| 53 | `svb5_brain` |  |
| 54 | `svb5_busy` |  |
| 55 | `svb5_snd` |  |
| 56 | `svb5_say` | one of these at a time; the same warnings do not pile up |
| 61 | `svb5_cap_hp` |  |
| 69 | `sv50b_cap` | (sv_foe_dmg) the last word on a boss's or a big one's blow |
| 77 | `svb5_cap_near` | a captain within 20 u of him |
| 86 | `sv50b_mult` | (sv_foe_dmg) |
| 95 | `sv50b_partner_hp` | the partner's life: a brother or a second chief is no common soldier |
| 105 | `sv50b_gap` | (svbl_tick) the rest between blows of THE boss |
| 115 | `sv50b_hold` | (svbl_tick) 1: his own move has him now |
| 122 | `sv50b_blow` | (svbl_tick) THE boss has given a blow |
| 127 | `svb5_open` |  |
| 133 | `svb5_strike` | a boss's own blow on a hero: a guard takes 60 % of it |
| 145 | `svb5_orc` | an orc or another big one in the way |
| 156 | `svb5_place` | a place on the floor r u from the hero, k eighths of a turn from where he stands |
| 166 | `svb5_away` | he draws off a while, and comes back |
| 172 | `svb5_cry` | the Nazgul's cry: a flinch for those near who do not guard, harder blows for 6 s |
| 183 | `svb5_new_wave` |  |
| 189 | `svb5_charges` |  |
| 190 | `svb5_slams` |  |
| 192 | `svb5_one` | a big one's frame. dt in ms |
| 275 | `svb5_turns` | several Nazgul: one attacks at a time, 6 s each (hard menu 4.5); the others go round |
| 283 | `svb5_circle` |  |
| 290 | `sv50b_step` | (sv_hunt, each 0.5 s) a big one who is not THE boss: 1, his own move or his turn has him |
| 301 | `sv50b_killed` | (sv50r_killed) |
| 321 | `sv50b_quota` | (sv50r_want) how many of a "so many in the round" row may be in by now: the lord of the Nazgul calls them himself |
| 328 | `sv50b_late` | (sv50r_boss_ok, sv50r_want) Mauhur comes with the fight begun, not first |
| 329 | `sv50b_frame` | (sv50r_boss_ok, sv50r_want) Mauhur comes with the fight begun, not first |

## `twotowers/src/versus_sv50r.inc` (27)

| Line | Function | Comment |
|---:|---|---|
| 66 | `sv50r_on` | static int32_t sv50b_partner_hp(uint32_t e); static int sv50b_quota(int i, int n), sv50b_late(uint32_t now), sv50b_row(void); static void sv50b_killed(uint32_t e); /* (SV50BOSS) versus_sv50b.inc |
| 67 | `sv50r_row` | static int32_t sv50b_partner_hp(uint32_t e); static int sv50b_quota(int i, int n), sv50b_late(uint32_t now), sv50b_row(void); static void sv50b_killed(uint32_t e); /* (SV50BOSS) versus_sv50b.inc |
| 76 | `sv50r_res` |  |
| 82 | `sv50r_boss` | -1 the table does not apply |
| 83 | `sv50r_boss_k` | static int sv50r_boss(int w) { return sv50r_on() ? sv50r_row(w)-&gt;boss &gt;= 0 : -1; } /* -1 the table does not apply |
| 84 | `sv50r_lurtz` | static int sv50r_boss(int w) { return sv50r_on() ? sv50r_row(w)-&gt;boss &gt;= 0 : -1; } /* -1 the table does not apply |
| 85 | `sv50r_boss_name` |  |
| 86 | `sv50r_title` |  |
| 87 | `sv50r_zone` |  |
| 88 | `sv50r_kind` |  |
| 90 | `sv50r_own_boss` | a boss of another level: his own moves, not the boss sets made for the uruk's body |
| 92 | `sv50r_big` | a wraith or a troll who is not THE boss: a big one all the same |
| 93 | `sv50r_boss_hp` | a wraith or a troll who is not THE boss: a big one all the same |
| 103 | `sv50r_late` |  |
| 106 | `sv50r_past` | (SV50EYE) past round 50 the Eye weighs on the heroes too: -1.5 % of their blows a round (half at most), -2 % of the shield of Rohan (30 % left at least); TT_VS_OLDSV50EYE=1 as before |
| 107 | `sv50r_mine` | (SV50EYE) past round 50 the Eye weighs on the heroes too: -1.5 % of their blows a round (half at most), -2 % of the shield of Rohan (30 % left at least); TT_VS_OLDSV50EYE=1 as before |
| 108 | `sv50r_shield` |  |
| 109 | `sv50r_eye` | the health a blow leaves him, the weight on the hero counted |
| 117 | `sv50r_begin` | the wave has begun: the numbers, in sight |
| 126 | `sv50r_gap` | (SV50GAP) the rest after a round: 20 s, 30 after a boss, 40 before the two hard blocks' bosses, 60 before the last one |
| 133 | `sv50r_pick_wave` | the wave's number: SVHARD's, by the hardness of who comes (at the end of sv_pick_wave) |
| 153 | `sv50r_killed` |  |
| 154 | `sv50r_admitted` |  |
| 162 | `sv50r_want` | the kind whose turn it is, or -1 nobody's |
| 195 | `sv50r_allow` |  |
| 201 | `sv50r_boss_ok` | the boss is one of his kind; after 15 s without him, whoever there is |
| 208 | `sv50r_refill` | -2 the table does not apply; else what svvar_refill answers |

## `twotowers/src/versus_sv_bo2.inc` (23)

| Line | Function | Comment |
|---:|---|---|
| 26 | `svbo2_on` | static int svbo2_near; /* 1 while the boss / a tail orc is brought: the nearest site, the old way |
| 33 | `svbo2_choose` | (1) among sv45_pick's valid sites: a random one 40-85 u off he can reach, then 34-120; -1: none (the nearest stays) |
| 54 | `svbo2_is_boss` | (4) the boss's cap |
| 58 | `svbo2_cap` |  |
| 66 | `tt_sv_boss_hit` | the hit message (0x103) on its way in, as the Versus kill-move rule: +0x14 the damage, +0x18 the kind (6: the kill move) |
| 99 | `svcl_apply` | static void jf2_counter(void); /* (JFCOUNTER) versus_jefes.inc: his attack order soon after a blocked blow |
| 130 | `svcl_frame` | jf2_counter(); /* (JFCOUNTER) a stun just given (jf2_hold) leaves it out |
| 144 | `tt_sv_boss_after` |  |
| 199 | `svbo2_dmg` | the same cap on the damage call itself (0x84220), for blows that come another way |
| 222 | `svpmf_on` | kills in 221 s, wave 6 352 s): the hero up on the rock at 100 -103 (z 11, pathmap 11) and the orcs at its foot, 10 u lower, * inside the rock's grid on the map. SVBO2's join (and SVPMX's (a)) gave them the rock's map every 1.7 s; the engine cannot * walk them… |
| 223 | `svpmf_roof` | stone within 23 u over his head |
| 228 | `svpmf_other_floor` | 1: the orc is not on the hero's floor, whatever the grid says |
| 246 | `svbo2_pm_join` | (2) a passive orc's pathmap: the hero's, when the orc's spot lies on it (sv_pm_join25 without its research switch) |
| 259 | `svbo2_passive` | (2) passive three times running, out of sight, past 20 u: a nearer hidden site |
| 277 | `sv19_site` | Shared floor and connectivity test. Do not reuse the infantry's site cache. |
| 309 | `sv19_in2` | reachable site at 25-40 u (a narrow map, the hero in a corner) = no boss ever and the wave waiting for him; * - the candidate was an orc already standing, set down 25-40 u away even when he was in sight or trading blows; * - the search (up to 37 ground and re… |
| 310 | `sv19_enter` | reachable site at 25-40 u (a narrow map, the hero in a corner) = no boss ever and the wave waiting for him; * - the candidate was an orc already standing, set down 25-40 u away even when he was in sight or trading blows; * - the search (up to 37 ground and re… |
| 330 | `sv19_enter2` | Lurtz's admission: 1 a hidden site in p, 0 wait, -1 (SVBOSSIN2) 5 s without one: the ledger's ordinary site |
| 339 | `sv19_promote` | 1 set down at a hidden site and sent in, 0 no site yet, -1 (SVBOSSIN2) in sight or in combat: not moved |
| 351 | `svbopm_step` |  |
| 377 | `svbo2_boss` | (3) the boss passive: not 3 u nearer in 10 s, more than 12 u off, out of sight -&gt; brought by the hero |
| 434 | `svbo2_near_set` |  |
| 441 | `svarm_frame` | (SVBOSSARM, 2026-12-20) the boss's health, whatever the way of the blow: jefes7's playtest "mueren de 3 golpes". The cap above * holds the blow (83 of 1192), but Survival's own extras (fury, criticals, finishers, oil...) take their share straight off * his he… |

## `twotowers/src/versus_sv_class.inc` (7)

| Line | Function | Comment |
|---:|---|---|
| 15 | `svcl_on` | static int svcl_told; /* the classes already announced this match (bits) |
| 16 | `svcl_kind` | static int svcl_told; /* the classes already announced this match (bits) |
| 45 | `svcl_hp_mult` |  |
| 52 | `svcl_dmg_mult` |  |
| 56 | `svcl_gap` | the blow cadence |
| 66 | `svcl_label` | the class over the bar (no trait there) |
| 91 | `svcl_wave_log` | how the wave came out, once a wave |

## `twotowers/src/versus_svbomb.inc` (9)

| Line | Function | Comment |
|---:|---|---|
| 10 | `svbm_on` |  |
| 11 | `svbm_is` |  |
| 12 | `svbm_slot` |  |
| 20 | `svbm_hp` | (svcl_hp_mult) his own base health is 1 or 2: a shot from anyone |
| 26 | `svbm_blast` |  |
| 53 | `svbm_kill` | (sv_kill) slain before his fuse: he goes off where he fell, on the next frame |
| 63 | `svbm_frame` | each frame: the fuses and the blasts put off |
| 83 | `svbomb_step` | 1: he is a bomber, the hunt's sword rules pass him by |
| 105 | `svbm_draw` | "BOMB" over him, quick with the fuse lit |

## `twotowers/src/versus_svhud5.inc` (21)

| Line | Function | Comment |
|---:|---|---|
| 11 | `svh5_on` | - under it one box per live effect (WRATH, X2, PHIAL...), its own box emptying or filling; * - the boss at the bottom centre: name in gold, a thin red bar between two bronze rhombs, no number; what he has just * lost stays pale for a moment; the second one of… |
| 18 | `svh5_demo` | TT_SVHUD5_DEMO=1 (tests): 12 s of play with invented effects and boss, 12 s with the shop open, and round again |
| 23 | `svh5_shop_open` |  |
| 24 | `svh5_use` |  |
| 25 | `svh5_bar_on` |  |
| 26 | `svh5_fallen` |  |
| 34 | `svh5_tw` | the font's own widths, measured on the captures of H43B (MANO 56, ARMADURA 100, COFRE MISTERIOSO 160): the box centres its words, * so left and right edges need them, and a word that does not fit is not drawn (MANO BLANCA lost its second with 11 px a letter) |
| 43 | `svh5_t` | align -1: from x, 0: about x, 1: up to x |
| 48 | `svh5_rhomb` |  |
| 54 | `svh5_frame` | the bar's picture fades at its top and bottom: three make it even |
| 62 | `svh5_notice` | the frame behind a notice |
| 69 | `svh5_share` | "PHIAL 45%", "PIECES 1/3", "WRATH 7": how full its box is |
| 86 | `svh5_panel` | the panel; returns the y under it |
| 154 | `svh5_behind` |  |
| 156 | `svh5_lag` | the boss, bottom centre between the corner gauges (x 170..470) |
| 165 | `svh5_one` |  |
| 179 | `svh5_boss` |  |
| 199 | `svh5_item` | struct svh5_row { char name[40]; const char *what; int price, ok, lvl; }; /* ok: 1 can be paid, 0 not enough, -1 sold out; lvl: -1 no levels |
| 227 | `svh5_wrap` | words into lines of maxw px |
| 244 | `svh5_shop` |  |
| 304 | `svh5_block` | the block's name each five rounds; past 50 how much stronger they are |

## `twotowers/src/versus_svring.inc` (4)

| Line | Function | Comment |
|---:|---|---|
| 10 | `svrg_blow` | static struct { unsigned blows, live, reach, hit, other, near_s, still, act, w[4]; uint32_t wmax; } svrg_m, svrg_w; /* since the log / this wave |
| 21 | `svrg_hit` | from sv_foe_dmg: his blow, shot or kick did reach a hero |
| 27 | `svrg_near` | the hunt's tick, each orc |
| 38 | `svrg_frame` |  |

## `twotowers/src/versus_svrole.inc` (7)

| Line | Function | Comment |
|---:|---|---|
| 13 | `svrole_on` |  |
| 14 | `svrl_hero_ok` |  |
| 15 | `svrole_low` |  |
| 16 | `svrl_go` |  |
| 26 | `svrl_floor` |  |
| 33 | `svrole_step` | (sv_hunt, 4 a second) 1: he has something of his own to do now |
| 92 | `svrole_frame` | every frame: how the heroes play, and the heavy blow |

## `twotowers/src/versus_svspawn.inc` (8)

| Line | Function | Comment |
|---:|---|---|
| 11 | `svss_on` |  |
| 12 | `svss_death` |  |
| 17 | `svss_note` |  |
| 22 | `svss_way` | the walk from there to him in u over his flood; -1 none, -2 not known |
| 38 | `svss_wway_on` |  |
| 39 | `svss_warg_turn` |  |
| 40 | `svss_line` | open floor all along |
| 47 | `svss_score` |  |

## `twotowers/src/versus_svstates.inc` (8)

| Line | Function | Comment |
|---:|---|---|
| 20 | `svst_on` |  |
| 21 | `svst_row` |  |
| 28 | `svst_charge` |  |
| 29 | `svst_stand` |  |
| 30 | `svst_circ` |  |
| 31 | `svst_leave` |  |
| 32 | `svst_wake` | the input that wakes him; 0: he is awake |
| 38 | `svst_kind_walks` | he circles: not a bomber nor an archer |

## `twotowers/src/versus_svtail.inc` (28)

| Line | Function | Comment |
|---:|---|---|
| 28 | `svpmj_on` | (SVPMJ) a brought orc / the boss takes the hero's pathmap when his spot lies on it: else he walks back into his own (L6 coop * Amon Hen: the captain on pathmap 2, the heroes on 9/10, brought by them 26 times in 3 min, each time back to 90 -65, the wave * 404… |
| 29 | `sv_tail_on` | (SVPMJ) a brought orc / the boss takes the hero's pathmap when his spot lies on it: else he walks back into his own (L6 coop * Amon Hen: the captain on pathmap 2, the heroes on 9/10, brought by them 26 times in 3 min, each time back to 90 -65, the wave * 404… |
| 30 | `sv_tail_bar_on` |  |
| 41 | `svtp2_on` | (SVTAILPARK2) one counter for all: a failed bring does not break the loop, so with two orcs no site could take * the next one reset it (A, B, A, B: never 6) and neither was parked; and a parked mark left on a dead orc parked the copy that * reused him waves l… |
| 42 | `svtp2_take` | parks him now? (the mark goes either way) |
| 48 | `svtp2_try` | one more failed try for sv_f[i]; 1 = the sixth this wave: marked |
| 60 | `sv_tail_boss_name` |  |
| 73 | `sv_tail_hero` | the nearest hero still up, and how far |
| 85 | `sv_tail_chase` |  |
| 93 | `now_ms_svtail` | static void sv_badput_mark(uint32_t e); /* (SVBADPUT) versus_survival.inc, after the ledger |
| 96 | `sv_badput_last` |  |
| 103 | `svnb_on` | (SVNEARBRING, 2026-12-21) jefes34's log: of 32 "passive orc" brings, 17 left the orc FARTHER from his hero * than before (20 -&gt; 94 u, 25 -&gt; 77, 26 -&gt; 69): SVBRINGFAR turns svbo2_near off inside every bring, so sv26_spot26 picks the * horde's spots 42-101 u of… |
| 110 | `svsp_taken` | (SVSPREAD, J36 2026-12-21) svnb_spot takes the first good cell of a fixed ring order, so orcs brought in the same breath * all land on one point: j36_sv_le_ah wave 3, 6 orcs and Lurtz set down at 77 -107 within 2 s, a stack that walks in as * one and blocks i… |
| 119 | `svsp_note` |  |
| 120 | `svnb_spot` |  |
| 150 | `svnb2_on` | (SVNEARBRING2, 2026-12-21) jefes35's bots (Gimli, Amon Hen): SVNEARBRING refused an orc on another pathmap * than his hero's: Uruk01 set down on the ledge at 55 -78 (pathmap 12, the hero on 9) stood 16-22 u off, so only the 16 u * ring was "nearer", hidden sp… |
| 152 | `svnb_pick` | sv26_spot26, never farther (SVNEARBRING) |
| 177 | `sv_tail_bring` | out of sight, set him down at a hidden reachable spot by the hero and send him in |
| 222 | `sv_tail_new_wave` |  |
| 229 | `sv_tail_boss` | sv_boss_frame, the boss standing (when sv42 is not driving him) |
| 260 | `sv_tail_frame` | (SVBOSSDROP2, J36 2026-12-21) SVBOSSDROP's blow goes by the game's damage call, and that call's hook caps a blow on the boss * (svbo2_dmg, 7 % of his health): the blow meant to end him took 172 of 1729 and he stood on. J36 bots, Aragorn + Eomer on Amon * Hen:… |
| 321 | `tt_bossbar_draw` | (BOSSBAR) a name and a health bar at the top, centred; y0 from the caller |
| 342 | `sv19_mark` |  |
| 424 | `sv_tail_draw` |  |
| 467 | `svdbg_on` | (SVDBG, 2026-12-20) Survival's test lines on screen, as Conquest's (TT_VS_CQDEBUG): a playtest asked for them "where they do * not get in the way". TT_VS_SVDEBUG=1 (or TT_VS_CQDEBUG=1): ten short lines (14 letters at most, ~10 HUD units a letter), * right-ali… |
| 472 | `svdbg_match` |  |
| 479 | `svdbg_hit` | from the damage call (sub_00084220): every blow that landed in Survival, hb the victim's health before it |
| 490 | `svdbg_draw` |  |

## `twotowers/src/versus_svvar.inc` (43)

| Line | Function | Comment |
|---:|---|---|
| 3 | `svvar_switch` | (SVVAR) Native survival variants. All changes are opt-in. The placement * quotas were measured in every retail BFA/BFL/BFG/BFI for the SV arenas. |
| 9 | `svvar_on` |  |
| 14 | `svvar_dump_on` |  |
| 61 | `svvar_tpl` |  |
| 68 | `svvar_package` |  |
| 75 | `svvar_lower_name` |  |
| 81 | `svvar_kind_name` |  |
| 96 | `svvar_log_placement` |  |
| 106 | `svvar_keep_placement` |  |
| 146 | `svvar_is_enemy` |  |
| 151 | `svvar_actor_name` |  |
| 156 | `svvar_kept_index` |  |
| 164 | `svvar_model` |  |
| 169 | `svvar_native_approved` |  |
| 197 | `svvar_role_index` |  |
| 207 | `svvar_wave_start` |  |
| 232 | `svvar_life` |  |
| 251 | `svvar_class` |  |
| 259 | `svvar_admitted` |  |
| 278 | `svvar_note_shot` | Native launch and 0x103 message telemetry. A contact alone is not damage. |
| 287 | `svvar_source_actor` | Resolve the exact owner carried by the game's hit message. |
| 293 | `svvar_note_contact` |  |
| 308 | `svvar_contact_attacker` |  |
| 320 | `svvar_foe_candidate` |  |
| 324 | `svvar_hit_before` |  |
| 330 | `svvar_hit_after` |  |
| 360 | `svvar_draw_entry_ok` | #define SVVAR_DRAW_COUNT 1000u /* 0x42900: 0x11940-byte table, 0x3E7 links |
| 365 | `svvar_draw_entry` |  |
| 372 | `svvar_relink_draw` |  |
| 391 | `svvar_legacy_visibility` |  |
| 417 | `svvar_frame` |  |
| 470 | `svvar_refill` | static int sv50r_refill(uint32_t now); /* (SV50R) versus_sv50r.inc |
| 516 | `svvar_rd32` |  |
| 520 | `svvar_wr32` |  |
| 524 | `svvar_read_host` |  |
| 537 | `svvar_archive_open` |  |
| 552 | `svvar_archive_entry` |  |
| 556 | `svvar_archive_end` |  |
| 565 | `svvar_archive_find` |  |
| 576 | `svvar_archive_has` |  |
| 585 | `svvar_archive_placement` |  |
| 601 | `svvar_cache_file` |  |
| 629 | `tt_svvar_redirect` | Called by lang.c after its existing redirects, before the game reads bytes. * The retail archives, hero caches and language caches are never edited. |

## `twotowers/src/versus_svwarg.inc` (7)

| Line | Function | Comment |
|---:|---|---|
| 15 | `svwg_on` |  |
| 16 | `svwg_is` |  |
| 23 | `svwg_in` |  |
| 24 | `svwg_engage` |  |
| 37 | `svwg_floor` | (WARGFLOOR) R50F round 26: put right now, but 15-120 s later one in three was 30-300 u under the floor at the map's edge (his * runs carry him with no pathmap) and was parked, his turn lost. His last two firm places a second apart are kept; 4 u under * the la… |
| 61 | `svwg_ptr` | 1: he is a warg, the hunt's orc rules pass him by |
| 62 | `svwarg_step` |  |

## `twotowers/src/versus_tas.inc` (33)

| Line | Function | Comment |
|---:|---|---|
| 49 | `tas_ms` |  |
| 50 | `tas_play_screen` |  |
| 53 | `tas_key` | the header's "k=" value, or NULL |
| 59 | `tas_key_u` |  |
| 60 | `tas_load` |  |
| 81 | `tas_exe_id` | the exe's file summed up (its link stamp is 0): another sum is another build |
| 89 | `tas_dir` |  |
| 97 | `tas_add` |  |
| 98 | `tas_open` |  |
| 137 | `tas_f32` | ---- one step's record ---- |
| 138 | `tas_u32` | ---- one step's record ---- |
| 140 | `tas_predict` | the clock word k as the game makes it from those before it in tas_order: only the ones not so are written |
| 148 | `tas_write` |  |
| 161 | `tas_take` |  |
| 162 | `tas_read` | 0: no whole record left |
| 177 | `tas_init` | ---- the state ---- |
| 189 | `tt_tas_active` |  |
| 190 | `tt_tas_on` |  |
| 191 | `tt_tas_entry` |  |
| 192 | `tas_seeds` |  |
| 201 | `tas_end` |  |
| 217 | `tas_arm` | a match chosen, before it is set up (sub_000D1C10) |
| 233 | `tas_enter` |  |
| 248 | `tas_step` | once a step, before its times |
| 273 | `tas_times` | the clock's words, once the game has made them |
| 280 | `tas_clock` | the sim clock's part of this step: 1 when it is ours |
| 288 | `tas_fake` | (test) TT_TAS_FAKEPAD=1: a hand on player 1's pad while recording, never the same twice; a pause at 40 s |
| 302 | `tas_pad_filter` |  |
| 324 | `tas_pad_hook` |  |
| 337 | `tas_cam_cut` | ---- the camera's search, cut by the real time: at the same view again. k views tried, late: over its time ---- |
| 343 | `tas_cam_done` |  |
| 351 | `tas_hash_due` | ---- the check: the characters' state every 16 steps ---- |
| 352 | `tas_hash` | ---- the check: the characters' state every 16 steps ---- |

## `twotowers/src/versus_walkdump.inc` (28)

| Line | Function | Comment |
|---:|---|---|
| 39 | `wd_enabled` |  |
| 46 | `wd_freq` |  |
| 52 | `wd_free` |  |
| 60 | `wd_pmsum` |  |
| 66 | `wd_abort` |  |
| 72 | `wd_ready` | the rays answer: the arena is up and playing |
| 78 | `wd_add_anchor` |  |
| 86 | `wd_add_actor` |  |
| 93 | `wd_new_job` |  |
| 118 | `wd_pm_site` | the pathmaps over a point at its height (3 units either way, as vs_union_walk_z) and over it at any height |
| 136 | `wd_push` |  |
| 143 | `wd_ray` |  |
| 144 | `wd_sample_col` |  |
| 163 | `wd_find` |  |
| 164 | `wd_union` |  |
| 165 | `wd_has` |  |
| 166 | `wd_link_pair` |  |
| 179 | `wd_link_col` |  |
| 188 | `wd_anchor_find` |  |
| 206 | `wd_anchors` |  |
| 228 | `wd_anchor_ix` |  |
| 229 | `wd_put` |  |
| 237 | `wd_reach` |  |
| 242 | `wd_open_file` |  |
| 258 | `wd_write_col` |  |
| 278 | `wd_summary` | the largest components of the ext and geo graphs |
| 292 | `wd_finish` |  |
| 309 | `wd_tick` |  |

## `twotowers/src/versus_zona.inc` (10)

| Line | Function | Comment |
|---:|---|---|
| 14 | `zona_on` | cells), with the lowest/highest floor of every 4 u block. Cells a hero has stood on this level count too (doors, bridges, * ladders: not in the static collision). * zona_check: 0 inside, 1 off the heroes' floor, 2 under it (4.5 u), 3 over it (6 u); -1 no data… |
| 17 | `zona2_on` | (ZONA2, jefes33) from jefes32's playtest log: two cells of slack, falls only below 30 u, and no put-back to a spot more than * 16 u away (a soldier the game moved, a respawn, a rescue: one went back 263 u). TT_VS_OLDZONA2=1: as jefes32 |
| 22 | `zona3_on` | (ZONA3) zona_guard kept each fighter in slot (e &gt;&gt; 4) & 127 of 128: two fighters on one slot wiped each other's * record every frame (good_t 0 = "never inside lately"), so neither was ever put back -- with 60 fighters about a third of them * had no guard at a… |
| 24 | `zona_map` |  |
| 38 | `zona_bit` |  |
| 45 | `zona_learn_heroes` | the cells the heroes stand on (alive, on the floor: not in a jump) |
| 57 | `zona_check` |  |
| 79 | `zona_hero_near` | a hero within 6 u at that height: he is there, so it is floor |
| 90 | `zona_reject` |  |
| 100 | `zona_guard` | 0 as he is, 1 put back, 2 put back the third time (send him away) |

