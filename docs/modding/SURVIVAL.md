# Survival — how the mode works and where to change it

> **Written for 2.0.3, still the base of the mode.** What came after it is in ["Since 2.0.5"](#since-205) at the end; where the two differ, the end counts.

Survival is a Versus match of 1 or 2 heroes (human or CPU) against endless waves of the level's own enemies. Kill the wave's target to clear it; when every hero is down, the run ends and the score goes on the record table.

All the code is in `twotowers/src/`:

| File | Part |
|---|---|
| `versus_survival.inc` (~9 200 lines) | the whole mode: waves, enemies, zones, bosses, loot, shop, score, HUD text |
| `versus_sv_bloque3.inc` | drawing only (B32): the loot marks, the boss tag over its head (SV13D), event boxes. It reads Survival's state and never changes it |
| `versus_voices_c6.inc` | the spoken lines (C6), shared with Conquest |
| `twotowers_manual.c` | the hooks that call into Survival (`sv_frame`, `sv_round_end`, `sv_results`) and the horde builder `sv_build_horde()` (~line 6034) |
| `options.c` | the menu: mode, which maps offer Survival (`vs_arena_surv()`) |

Line numbers below are for the 2.0.3 branch and drift as you edit; search the function name.

## When Survival is on

- `sv_on()` (line ~174): Versus is on, the Survival mode is picked, and there are at most 2 player slots.
- `sv_solo()`: only one hero (B20). The second slot is benched by `sv_bench()`: held down, not drawn, its hits off.
- `sv26_on()` (~3221): the **zone ledger** (B26, below) runs on levels 4, 5, 9, 10 and 11 (Amon Hen, Fangorn, Deeping Wall, Breached Wall, Hornburg Courtyard), and on 3 (Balin's Tomb) only with `TT_VS_SVBALIN=1`. `TT_VS_OLD26=1` switches it off everywhere and brings back the older free-for-all placement.
- `sv41_on(key)` (~368): several B41/B42 systems (`NOCURVE`, `NOGAPS`, `NODROUGHT`, `NOBOSS42`) are **off by default** and only run with `TT_VS_SV41PLAY=1` (experimental).
- The arena's bounds and camera volume are dropped in Survival with ≤2 players (B20) so the heroes can use the whole level; `TT_VS_SVARENA=1` keeps the arena file's bounds.

Randomness: `sv_rand()` (~173) is a small LCG seeded from `GetTickCount()`. Every rule (wave kind, drops, elites) draws from it. Voices and HUD use their own dice, so adding a voice line does not change a test run.

## The frame loop — `sv_frame()` (~8813)

`vs_frame` in `twotowers_manual.c` calls `sv_frame(now)` every frame once the enemies are placed. In order:

1. **Setup checks**: `sv12_lean_init()` (lean mode, below), `c6v_tick` (voices), `sv_bench()` (solo), the F11 watchers.
2. **Bookkeeping**: `sv41_health()` (score and health curve), `sv_note()` — remembers each level enemy the first time it is seen standing (its own health, its record), so it can be brought back later.
3. **Enemies and zones**: `sv26_tick()` (the ledger), `sv9_frame()` (loot on the ground), `sv_hunt()` (HUNT waves), `sv30_frame()` (shop and economy), `sv_pull25()` (walk a stuck orc to the hero).
4. **Wave content**: `sv_boss_frame()`, `sv_event_frame25()`, `sv_ev_frame()` (B21 events).
5. **Risers**: every dead enemy that the wave still needs is brought back at a spot from `sv_spot25()`, revived with the game's own `tt_foe_revive`, its flags `+0x110 |= 0x9000` and its order `+0x3B8 = 0` reset.
6. `sv_fetch25()` / `sv_pull25()` (enemies far away are fetched nearer), the end of WRATH, hero revives.
7. **HUD line**, by priority: the zone line (`sv26_hud`), HOLD, the boss, FURY/DOUBLE, events, the wave kind/boon notice (7 s), "P1 DOWN", and by default `WAVE n  KILLS k/need  LIVES l`.

## A wave from start to end

### 1. Picking its kind — `sv_pick_wave()` (~2007)

- Waves 1 and 2 are plain.
- **Boss waves** — `sv12b_boss_wave()` (~765): every 3rd wave played (SV12B). `TT_VS_OLDSV12B=1` brings back every 5th. A boss wave is `SVM_CAPTAINS`.
- Otherwise there is a 40 % chance of a **twist**, never the same as the last one:

| Kind | Effect |
|---|---|
| `SVM_HORDE` | more, weaker orcs |
| `SVM_BRUTES` | fewer, tougher orcs |
| `SVM_FURY` | "Berserkers": orcs hit 1.5× harder |
| `SVM_AMBUSH` | orcs rise close by |
| `SVM_HUNT` | more elite orcs (30 %), gold frame, 250 points each (`sv_hunt`) |
| `SVM_HOLD` | "Hold the ground": 30 s inside the circle |

Their names and HUD texts are `sv_mod_name[]`, `sv_mod_says[]` and `sv_mod_short[]` at the top of `versus_survival.inc`.

- A plain wave has a 25 % chance of a **boon** for the heroes, drawn from `QUIVER` (arrows), `IRON` (tougher) and `LEECH` (life on hit). The enum also has `SWIFT` and `WEAK` (weaker orcs), used only when forced with `TT_VS_SVBOON`. From the 2nd wave played, a plain or boss wave **always** gets a boon (SV12B).
- Test switches: `TT_VS_SVMOD=<n>` forces the kind, `TT_VS_SVBOON=<n>` forces the boon, `TT_VS_SVWAVE=<n>` starts at that wave.

### 2. How many kills — `sv_need` (~2039–2056)

| Path | Formula |
|---|---|
| Zone ledger on (`sv26_on`, F4D) | `6 + 4W` up to wave 10, then `46 + 6(W−10)`; horde ×5/4, brutes ×4/5, captains ×7/10, solo ×3/4; never under 6 |
| Older path (no ledger) | `4 + 3W` (past wave 20: `64 + (W−20)`); horde ×3/2, brutes ×7/10, captains ×6/10, solo ×2/3 |
| Overrides | `TT_VS_SVNEED=n` (n × wave on the ledger path, exactly n otherwise), `TT_VS_SV26K=n` (n × wave) |

A kill is counted in the kill handler (~1951). In a DOUBLE loot window a kill counts twice (older path only).

### 3. Enemy health — `sv_hp_for()` (~726)

The level's own health for that enemy, multiplied by:

- the wave curve (F4D): `1 + 0.12(W−1)` up to wave 10, then `2.08 × 1.06^(W−10)`, capped at ×5;
- the kind: horde ×0.6, brutes ×1.8, captains ×1.6; the `WEAK` boon ×0.75;
- **elite** ×2.2, **boss** ×4.

Elite chance: every enemy in a captains wave; from wave 3, `2W` % capped at 20 % (30 % in HUNT).

### 4. How many at once — `sv26_cap()` (~3297)

- If the **horde** is on, the cap is `tt_sv_horde()`: `TT_VS_SVHORDE` (default 64, range 8–120; 0 switches the horde off).
- Otherwise (REV3S) `8 + 4W`, capped at 30 solo / 36 co-op; +3 for horde and ambush waves, −3 for brutes, never under 4 (F8E).
- `TT_VS_SV26CAP=n` overrides it.

### The horde — `sv_build_horde()` (`twotowers_manual.c` ~6034, C34H)

A level only has so many enemy records. When the level loads, the horde builder **clones** the level's uruk and orc records (never archers, bombers, captains or bosses) through the game's own constructor `0xF5BC0`, `(h − 8 + 7) / 8` clones per record, until there are about `h` (= the horde cap) bodies. Clones are marked `army = 2` so the rest of the code knows they are Survival's own. Log tag `[C34H]`.

## The zone ledger (B26) and soft walls (B28)

On the `sv26_on` levels, each enemy is in one of four states: **RESERVE** (not yet used), **PARKED** (alive but put away), **ACTIVE** (fighting), **CORPSE**. `sv26_register26()` adds an enemy, `sv26_park26()` puts one away, `sv26_tick()` moves them between states every frame so that only `sv26_cap()` are active.

The level is split into **zones**: `sv26_seeds26[]` is a table of seed points per level, and `sv26_zone(p)` returns the zone of the nearest seed (with special cases for the Deeping Wall's height and the Hornburg Courtyard's upper terrace). Zones open one by one as waves are cleared (`sv26_open26`); `sv26_open_point(p)` says if a point is in an open zone. Enemies are only placed in open zones that can be reached (`sv26_reachable26`, the level's pathmaps).

**Soft walls** (`sv26_wall()`, B28) push a hero back from a zone that is not open yet. `TT_VS_SV26NOWALL=1` turns them off, `TT_VS_SV26OPEN=n` opens n zones from the start, `TT_VS_SVNOZONES=1` drops zones entirely.

To add a level: add its seeds to `sv26_seeds26[]`, make `sv26_on()` accept it, and offer it in `vs_arena_surv()` (`options.c`). Run with `TT_VS_SVLOG=1` and check the `[SV26]` lines for "no spot" skips (`sv26_skipdump26`).

## Bosses

- Every boss wave has one named boss (`GARRA NEGRA`, `DIENTE DE HIERRO`, `SOMBRA ROJA`, `ROMPEESCUDOS`, in turn) with `2 + (n−1) % 3` escorts. Health ×4 (above).
- `sv_boss_frame()` (~1885) runs it; the HUD warns when it arrives (F11B decides when in the wave).
- `sv_boss_slain()` (~1817): +500 score, every hero healed fully (SV13F), +30 arrows.
- If the heroes fall before the boss, it keeps the health it had left next time (SV13G).
- A mark is drawn over its head (`sv13_boss_tag()` in `versus_sv_bloque3.inc`, SV13D).
- `TT_VS_SVNOBOSS=1` removes bosses.

## Between waves: upgrades — `sv_upgrade()` (~1744)

When a wave is cleared, each hero gets one random upgrade (each up to level 3) and 30 % of their health back (SV12B/SV13F):

| Upgrade | Effect |
|---|---|
| TOUGHER | −10 % damage taken per level |
| LIFE LEECH | +3 % health per kill per level |
| ARCHER | +10 arrows per level at each wave |
| QUICK REVIVER | revives a partner 0.5 s faster per level (never under 0.5 s); not offered when playing alone |

**Reviving**: stand next to a fallen partner for 3 s (`sv_revive()`, ~1315; QUICK REVIVER shortens it). The partner gets up at half health. `TT_VS_SVLIVES=n` sets the lives.

## Loot — `sv9_*` (F9A)

A killed orc may drop loot (`sv9_roll()` ~1499, `sv9_spawn()` ~1514). It lies where the orc fell for 25 s and is taken by stepping on it (`sv9_frame()` ~1531). Kinds: FURY, HORN, ARROWS, DOUBLE, IRA (wrath), BONUS, ATHELAS (heal), CAPA (cloak), BLESS, FAIR, HUORN. `sv9_ok(k)` decides which kinds can drop now; `sv9_name()` and `sv9_col()` (ABGR) are the text and colour. `TT_VS_SVNOLOOT=1` or `TT_VS_OLDF9A=1` turns loot off.

## Shop and score

- **Shop** (B30, `sv30_frame()` ~7157): points are earned by kills and waves. Press BACK to open it (C6E). Prices: COMBO 400, 1 POTION 900, ARMOUR 350, LIFE STEAL 500, ARROWS 250, REVIVE 300. Closed zone gates can also be bought. `TT_VS_SVNOSHOP=1` turns it off.
- **Score** (B41): `sv41_award(amount, why)` (~636) adds score with a reason that is logged. Leaving through the exit gives `1000 + 100W`; an eagle rescue ends the run (F9K).
- **Records**: `sv41_records()` (~605) reads and writes the record table. `TT_VS_SVNOREC=1` does not save.

## Events (B21)

During a wave, events can be drawn (`sv_ev_frame()` ~2585, `sv_event_frame25()` ~2305): a patrol, a Nazgûl pass, an arrow volley, a banner-bearer, a cache of supplies. `TT_VS_SVEV=<n>` forces one, `TT_VS_SVEVT=<ms>` sets the gap between them, `TT_VS_SVNOEV=1` turns them off. `TT_VS_SVSIDE=1` lets the heroes play the evil side (`sv_side`).

## "Lean" mode (SV12A) and the F9–F11 specials

Over many rounds a lot of small specials were added (F9B … F11S: streak bonuses, cover, back-to-back, pincer, criticals, comebacks…). Together they made the screen noisy, so **SV12A turns most of them off by default**: `sv12_lean_init()` (~1353) sets `TT_VS_OLD<tag>=1` for F9B, F9E, F9G, F9I, F9K, F9N, F9L, F9Y, F9V, F9M, F9W, F10A/B/D/E/F/J/L/N/O/S/T/V/W, F11A and F11C–F11S, unless you already set that variable yourself.

- `TT_VS_OLDSV12=1` keeps them **all on** (the full, noisy set).
- To bring back one special only, set its variable to 0, e.g. `TT_VS_OLDF10T=0`.
- The code of every special is still there; search its tag in the file, and see [TAGS.md](TAGS.md).

## End of a run

- `sv_round_end()` (~8983) handles both cases: every hero down (save records, show the results), and the wave cleared (upgrades, and the F9B/F9N/F10T/F10W/F11A hooks).
- `sv_results()` (~9107) draws Survival's own results panel: kills, waves, medals (`sv9p`) and a grade (`sv10x`).

## Where to start changing things

| I want to… | Change |
|---|---|
| make waves bigger or smaller | `sv_need` formulas in `sv_pick_wave()`; or run with `TT_VS_SVNEED` |
| make enemies tougher | the curve in `sv_hp_for()` |
| more/fewer at once | `sv26_cap()`, or `TT_VS_SVHORDE` / `TT_VS_SV26CAP` |
| a new wave kind | add an `SVM_` value, draw it in `sv_pick_wave()`, apply it in `sv_need`, `sv_hp_for()` and `sv26_cap()`, add its HUD text near the "wave kind" notice in `sv_frame()` |
| a new loot kind | add it to `sv9_name/sv9_col/sv9_ok`, give its effect in `sv9_frame()` |
| a new upgrade | `sv_upgrade()` and where its effect is read (search `sv_up[`) |
| a new boss | the name list near `sv_boss_frame()` |
| offer Survival on another map | `sv26_seeds26[]`, `sv26_on()`, `vs_arena_surv()` in `options.c` |
| bring back a removed special | `TT_VS_OLD<tag>=0` (lean mode above) |

## Logs

Run with `TT_VS_SVLOG=1`. Lines start with the tag: `[SURV]` (kills, waves), `[SV26]` (ledger, zones, skips), `[SV12A]` (lean mode), `[C34H]` (horde), `[B30]` (shop), `[SV13]`… Every `TT_VS_SV*` switch is listed with its comment in [SWITCHES.md](SWITCHES.md).

## Since 2.0.5

Each part has its own file with a longer comment at the top, its log tag and its off switch.

### The 50 rounds (Amon Hen, good side)

- `versus_sv50.inc` brings other levels' enemies to Amon Hen: orcs, shield orcs, berserkers, trolls, wargs, Nazgul. It writes a copy of the level's archive beside the exe, made from the player's own files; the originals are not touched. `TT_VS_OLDSV50=1`: as before.
- `versus_sv50r.inc` is the table: who comes in each round and who the boss is. **To change a round, change its line in `sv50r_tab`.** After 50 the blocks of five come again, mixed and harder.
- `versus_sv50b.inc` is how each boss fights: charges, ground blows, the Nazgul's cry, the phases of round 50.
- `versus_jefes.inc` plays the bosses' attacks. An optional `jefes_anim` folder beside the exe (`TT_VS_JEFESDIR`) holds edited animations; it is not in the repository, and without it the game's own are used.
- The other maps and the evil side keep the open-ended waves described above.

### Enemies

| File | What it does | Off |
|---|---|---|
| `versus_sv_class.inc` | plain, brute, quick and veteran orcs, with their own health and blows | `TT_VS_OLDSVCLASS` |
| `versus_svrole.inc` | scouts go for the back, archers keep away, and the horde answers to how you play | `TT_VS_OLDSVROLE` |
| `versus_svwarg.inc`, `versus_svbomb.inc` | wargs that make their pass, bombers that can be shot from afar | `TT_VS_OLDSVWARG`, `TT_VS_OLDSVBOMB` |
| `versus_svspawn.inc` | scores up to 8 spawn sites and takes the best | `TT_VS_OLDSPAWNSCORE` |
| `versus_sv_bo2.inc`, `versus_svtail.inc` | orcs come from afar; the boss hunts; a wave does not hang on orcs that went away | see the files |
| `versus_svstates.inc` | the brain's state numbers of each kind | `TT_VS_OLDSVSTATES` |

### Rules and screen

- **SVHARD**: the difficulty no longer levels off after wave 8 (`TT_VS_OLDSVHARD`).
- **SVPROF**: a "prophecy", one rule for the whole game, drawn again after each boss (`TT_VS_OLDSVPROF`; `TT_VS_SVPROF=1..6` forces one).
- **SVPAY / SVSHOP3**: points for each kill, and the shop's own panel.
- **SVHUD5**: the new screen, alone and not split (`TT_VS_OLDSVHUD5`).
