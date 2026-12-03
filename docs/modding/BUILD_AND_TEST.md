# Building and testing

How to build the mod, start a mode straight away, read its log, and run the automated bot matches used to tune it.

## 1. Build

The build is the port's own: CMake + Ninja + the llvm-mingw compiler. Follow the **Building** section of the repository's `README.md` once to configure a build folder (by default `build/`).

After that, every rebuild is just:

```
ninja -C build
```

The result is `build/twotowers_recomp.exe`. Copy it beside your game's `twotowers_recomp.exe` (keep a backup of the original).

### `tools/testing/build.sh` — numbered test builds

When you try several versions of a change it helps to keep every exe:

```
bash twotowers/tools/testing/build.sh my1a          # builds build/
bash twotowers/tools/testing/build.sh my1a build2   # or another build folder
```

It runs `ninja`, writes the compiler output to `_bots/build_my1a.log`, prints `rc=` and the number of warnings plus the first errors, and on success copies the exe to `_bots/exes/my1a.exe` and prints its sha256. The bot runs below record the sha256 of the exe they ran, so you always know which build a result belongs to. `_bots/` is a scratch folder; do not commit it.

## 2. Run a mode without the menu

See "Quick start" in [README.md](README.md): a `.bat` beside the exe sets environment variables and starts the game straight into Survival or Conquest. Every `TT_*` variable is listed in [SWITCHES.md](SWITCHES.md).

Useful ones while testing:

| Variable | Effect |
|---|---|
| `TT_VS_SVLOG=1` | Survival log lines (`[SV…]`) |
| `TT_VS_CQLOG=1` | Conquest log lines (`[CQ…]`) |
| `TT_VS_IALOG=1` | native AI log lines (`[IA1]`…`[IA8]`) |
| `TT_VS_CPUSEED=<n>`, `TT_VS_ARENASEED=<n>` | fixed dice: the same run twice behaves the same |
| `TT_VS_CQTESTSECONDS=<s>` | Conquest match length (default 600) |
| `TT_VS_OLD<TAG>=1` | turns one change off, e.g. `TT_VS_OLDIA1=1` (see [TAGS.md](TAGS.md)) |
| `TT_SHOTS=ms:file.bmp,…` | saves screenshots at those times (used by the bots) |

## 3. The log

With `logging=1` under `[Developer]` in `twotowers_recomp.ini` (the default), everything the game prints goes to **`twotowers_log.txt` beside the exe**. The previous session's log is kept as `twotowers_log_prev.txt`, so a crash's log is not lost when you start the game again.

Each line starts with the tag of the code that wrote it, e.g. `[SV12A]`, `[CQ13H]`, `[SPLIT]`, `[IA2]`. Search the tag in `twotowers/src/` (or in [TAGS.md](TAGS.md)) to find the code.

## 4. Bot runs (automated matches)

The modes were tuned with hundreds of matches played by CPU players, unseen and unheard, several at once. The tools are in `twotowers/tools/testing/`. They are Windows-only (they use `tasklist`, hidden windows and folder junctions).

### Prepare a game copy

**Never point the bots at your real install.** Make a copy of a working game folder (with `twotowers_recomp.ini`, `game_files/`, `saves/`, `versus/`…) and set:

| Variable | Meaning | Default |
|---|---|---|
| `SMOKE_GAME` | the game copy | `_bots/game` |
| `SMOKE_RUNS` | where the worker folders `w1…wN` are made | `_bots/runs` |
| `SMOKE_OUT` | where results go | `_bots/out` |

Each worker folder links the big read-only folders of the copy (junctions), copies the small writable ones and gets its own exe (`twotowers_recomp_par.exe`) and ini. Worker folders are reused between runs; `saves/` is large, so keep the number of workers small (3 is a good start).

### `smoke_par.py` — run cases in parallel

```
python -I -B twotowers/tools/testing/smoke_par.py _bots/exes/my1a.exe my1a 3 surv conq cqr10
```

Arguments: the exe, a prefix for the result folders, the number of games at once, then the case names (none = every case). It refuses to start while your own game is running.

Each game runs hidden, in a 640×360 window at 30 fps, without sound, at low priority. A case ends when the game exits or its time is up. Results go to `SMOKE_OUT/<prefix>_<case>/`:

| File | Contents |
|---|---|
| `log.txt` | the game's log |
| `stdout.txt` | the console output |
| `result.json` | case, worker, exe sha256, natural exit or timeout, exit code, seconds, every `TT_*`/`RECOMP_*` variable used |
| `f_NNN.bmp` | screenshots, every 30 s from 20 s |

More settings:

| Variable | Effect |
|---|---|
| `SMOKE_INI="fps=165;language=es"` | changes the workers' ini (defaults: light settings, no sound) |
| `SMOKE_EXTRA="TT_VS_OLDIA1=1;TT_VS_SVHORDE=32"` | extra variables for every case (A/B tests of a change) |
| `SMOKE_SHOT0`, `SMOKE_SHOTSTEP` | first screenshot and the gap between them, in seconds |
| `SMOKE_W` | the worker folders' name (`w` by default), to run two batches side by side |
| `SMOKE_LAUNCHERS` | a folder of numbered `.bat` launchers (`1_xxx.bat`…) to replay as cases `pb1`…`pb9` |

### `smoke_c2_cases.py` — the cases

Over 600 cases. Each one is a set of environment variables and a time limit, built with the helper `vs(level, arena, players, seconds, heroes=…, **variables)`. A few useful ones:

| Case | What |
|---|---|
| `solo`, `coop4` | the port's single player and 4-player co-op, to check nothing else broke |
| `vs1v1`, `vs2v2`, `vsffa4`, `vs4v4` | Versus |
| `surv`, `survL` | Survival on Amon Hen (150 s / 300 s) |
| `survwf` | Survival on the Westfold |
| `conq` | Conquest on the Deeping Wall |
| `cqr9`, `cqr10`, `cqr11`, `cqr4` | Conquest as the menu starts it, player 1 on Rohan's side, levels 9, 10, 11 and 4 (with ascension) |
| `cqi9`, `cqi10`, `cqi11`, `cqi4` | the same with player 1 on Isengard's side |
| `cqasc10` | Conquest ascension on the Breached Wall |
| `cqx_rw` | Conquest with 10 soldiers a side (`TT_VS_CQSIZE=10`), player 1 a Rohan warrior |
| `svbuy` | Survival, buying upgrades with 2000 points |
| `cqhero` | Conquest, rising to hero at merit 5 |

To add your own, append to `CASES` at the end of the file:

```python
CASES["my1"] = vs("13AMON1", 4, 2, 300, TT_VS_SURVIVAL="1", TT_VS_SVLOG="1", TT_VS_SVHORDE="32")
```

### Reading the results

| Tool | Use |
|---|---|
| `fun_metrics.py LOG…` | the "is it fun" tables: player 1's hits given and taken, deaths, time standing still, enemies near, per mode and per case (reads the `[M49]` and `[CQ48]` lines). Markdown output. |
| `cqsum.py out/PREFIX_case…` | Conquest summary per case: player 1's health over time, hits taken, hunters, walkers, end state, crashes |
| `cqclose.py out/PREFIX_case…` | Conquest pressure: how often the nearest hunter is under 6 / 15 units, soldiers fighting, player 1 hits |

Run them with `python -I -B … < /dev/null` (or just `python …` from a normal console).

A good habit, used for every change in this mod: run the same cases with the old exe and the new one (or with `SMOKE_EXTRA="TT_VS_OLD<TAG>=1"`), then compare the tables. Bots are noisy: compare three or more runs of each case before you trust a difference.

## 5. Other tools

| Tool | Use |
|---|---|
| `tools/docs/gen_docs.py` | regenerates [FILES.md](FILES.md), [TAGS.md](TAGS.md), [SWITCHES.md](SWITCHES.md) and [FUNCTIONS.md](FUNCTIONS.md) from the source. Run it after every change. |
| `tools/arenas/arena_grid_b6.py RUN [OUTDIR]` | builds a Versus arena file (`versus/arenas/NN_name.ini`: bounds, spawns, respawns, camera) from a survey run with `TT_VS_ARENAGRID` (see `versus_arena_grid.inc`). Options as `K=V`, e.g. `MIN=8 MAX=18 STEP=0.8`; see its header. |
| `tools/mode_i18n/gen_mode_i18n.py` | regenerates `src/mode_i18n.h` (German, Italian and French texts of the modes) from `mode_i18n.tsv` |

The arena files the game uses ship in `twotowers/versus/arenas/` and must sit in the game's `versus/arenas/` folder (or point `TT_VS_ARENADIR` at them).
