# Modding guide — Survival, Conquest, split screen and cameras

This folder documents **every line** The128ReBits added on top of the port's code (the reference pages compare against 2.0.5), so anyone can read it, change it, or take pieces of it into their own build.

Start with [`../../SURVIVAL_CONQUEST.md`](../../SURVIVAL_CONQUEST.md) (the short tour). Then use the guides below.

## What is where

| Path | What |
|---|---|
| `twotowers/src/` | all the code: `twotowers_manual.c`, `options.c`, `heroes.c` and the `versus_*.inc` blocks (see [FILES.md](FILES.md)) |
| `twotowers/versus/arenas/` | the Versus arena files (`NN_name.ini`: bounds, spawns, respawns, camera). They ship with the game in its `versus/arenas/` folder |
| `twotowers/tools/testing/` | test builds, the bot runs and their metrics (see [BUILD_AND_TEST.md](BUILD_AND_TEST.md)) |
| `twotowers/tools/arenas/` | `arena_grid_b6.py`: makes an arena file from a survey run |
| `twotowers/tools/mode_i18n/` | the German, Italian and French texts of the modes and their generator |
| `twotowers/tools/docs/` | `gen_docs.py`: regenerates the reference pages below |

## Hand-written guides

| Guide | What it explains |
|---|---|
| [SURVIVAL.md](SURVIVAL.md) | Survival: the frame loop, waves and their kinds, bosses, the horde, loot, upgrades, "lean" mode, every knob worth turning |
| [CONQUEST.md](CONQUEST.md) | Conquest: armies, control points, tickets, reinforcement waves, merit and ascension, the AI hero, damage rules, navigation graph |
| [SPLIT_SCREEN.md](SPLIT_SCREEN.md) | Split screen for 2–4 players: how the world is drawn once per view, the pushbuffer rectangle, per-view HUD, cameras, near plane |
| [CAMERA.md](CAMERA.md) | The bounded arena camera, the Survival/Conquest chase camera, the level's own zone cameras, the split cameras |
| [AI.md](AI.md) | The CPU players (blocks 5 and 9) and the "native AI" layer that drives the game's own brains (IA1–IA8) |
| [BUILD_AND_TEST.md](BUILD_AND_TEST.md) | Building, running a mode from a `.bat`, logs, the automated bot runs and their metrics |

## Generated reference (complete, regenerate after changes)

| Page | Contents |
|---|---|
| [FILES.md](FILES.md) | Every file the mod touches or adds: lines, lines added/removed against 2.0.5, what the file is for |
| [TAGS.md](TAGS.md) | Every change tag (`(C35D)`, `(PD3)`, `(SV12B)`...): where it is, what it does, and its off switch |
| [SWITCHES.md](SWITCHES.md) | Every `TT_*` / `RECOMP_*` environment variable read by the code: new or from 2.0.5, where it is read, and the comment beside it |
| [FUNCTIONS.md](FUNCTIONS.md) | Every function the mod adds, with its file, line and comment |

Regenerate them from the repository root (Python 3, no extra packages):

```
python twotowers/tools/docs/gen_docs.py            # compares against 2.0.5 (commit abf8ecc)
python twotowers/tools/docs/gen_docs.py <commit>   # or against any other base
```

## How to find anything in three steps

1. **You saw something in game** (a notice, a HUD text): search the text in `twotowers/src/`. Texts are written as an English/Spanish pair, e.g. `tt_mode_text("WAVE CLEARED", "OLEADA SUPERADA")`.
2. **Next to that code there is a tag** in a comment, e.g. `(SV12B)`. Look it up in [TAGS.md](TAGS.md): it lists every place the tag appears and whether `TT_VS_OLD<TAG>=1` turns it off.
3. **The log says the same tag**: run with `TT_VS_SVLOG=1` (Survival) or `TT_VS_CQLOG=1` (Conquest) and read `twotowers_log.txt`. Lines start with the tag, e.g. `[SV12A]`, `[CQ13H]`, `[SPLIT]`.

## Quick start: launching a mode without the menu

The modes can be chosen from the Versus menu (Survival, Conquest). For testing it is faster to start straight in, from a `.bat` placed beside `twotowers_recomp.exe`:

```bat
@echo off
rem Survival on Amon Hen, one human (player 1) and one CPU partner
set TT_COOP=clone
set TT_VERSUS=1
set TT_VS_MENUSTART=1
set TT_TWEAKS=SKIPMAINMENU=1;LEVEL=13AMON1
set TT_VS_ARENA=4
set TT_VS_N=2
set TT_VS_HERO1=aragorn
set TT_VS_HERO2=legolas
set TT_VS_CPU2=3
set TT_VS_SURVIVAL=1
set TT_VS_SVLOG=1
start "" twotowers_recomp.exe
```

- **Conquest:** replace `TT_VS_SURVIVAL=1` with `TT_VS_CONQUEST=1` and `TT_VS_SVLOG` with `TT_VS_CQLOG`. Use a Conquest map, e.g. `LEVEL=17TOP1` with `TT_VS_ARENA=9` (the Deeping Wall) or Amon Hen as above.
- **Split screen:** add `set TT_SPLIT=2` (2–4 views) and leave every player human (drop `TT_VS_CPU2`). See [SPLIT_SCREEN.md](SPLIT_SCREEN.md).
- **More examples:** `twotowers/tools/testing/smoke_c2_cases.py` has over 600 ready-made cases; each one is just a set of environment variables and a duration.

The arena numbers (`TT_VS_ARENA`) are the game's level index, as in the menu's table `s_vs_arenas` in `options.c`:

| # | Map | Survival | Conquest |
|---|---|---|---|
| 1 | Weathertop | | |
| 2 | Gates of Moria | | |
| 3 | Balin's Tomb | only with `TT_VS_SVBALIN=1` (experimental) | |
| 4 | Amon Hen | yes | yes |
| 5 | Fangorn Forest | yes | |
| 6 | Plains of Rohan | yes | |
| 7 | Westfold | yes | |
| 8 | Road to Helm's Deep | | |
| 9 | The Deeping Wall | yes | yes |
| 10 | The Breached Wall | yes | yes |
| 11 | Hornburg Courtyard | yes | yes |
| 12 | Orthanc | | |
| 13 | Orthanc Summit | | |
| 0 | Mount Doom | | |

Which maps each mode offers is decided by `vs_arena_surv()` and `vs_arena_cq()` in `options.c`. Add a map there to offer it, but it also needs spawn points that work in that level (see the mode guides).

## The three rules of this code

1. **Every change has a tag.** Write a new one for your own change, e.g. `(MY1)`, in the comment beside every line you add. The generators above pick it up.
2. **Every change can be undone without rebuilding.** Guard new behaviour with `if (!getenv("TT_VS_OLDMY1")) { ... }`, so a player or tester can bring back the old behaviour with `TT_VS_OLDMY1=1`.
3. **Every change logs.** Use `tt_dbg("[MY1] ...\n", ...)` behind the mode's log switch (`getenv("TT_VS_SVLOG")` / `getenv("TT_VS_CQLOG")`), so a bug report with a log tells you what happened.

## Things to know before you edit

- **Line endings:** the `.inc` files are CRLF, and `versus_conquest_b48_nav.inc` even has `CR CR LF` (git treats it as binary text, `-text`). Keep whatever a file has. `twotowers_manual.c`, `heroes.c` and `options.c` are LF.
- **Memory:** the game is a recompiled Xbox program. `MEM32(addr)` / `MEMF(addr)` read and write the guest's memory, and the `sub_XXXXXXXX` functions are the game's own code at that Xbox address. An actor's fields are listed in `SURVIVAL_CONQUEST.md` §4.
- **Calling the game:** use `tt_gcall(address, this, nargs, args)` (it saves and restores the guest registers). Never call a `sub_` directly from a hook unless you set up `esp`/`ecx` as the existing code does.
- **Randomness:** the mode's rules draw from `sv_rand()`. Purely cosmetic things (voices, HUD) use their own dice, so adding a voice line does not change which waves or drops a test run gets.
- **HUD colours are ABGR**: `0xAABBGGRR`.
- **`#if 0` blocks:** `versus_conquest.inc` starts with an `#if 0` archive (B44) of rejected systems, kept verbatim for reference. They are not compiled.
