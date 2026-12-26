# Conquest — how the mode works and where to change it

> **Written for 2.0.3, still the base of the mode.** What came after it is in ["Since 2.0.5"](#since-205) at the end; where the two differ, the end counts.

Conquest is a battle of two armies over control points, in the style of Battlefront: each side has **tickets** (reinforcements), soldiers come in by **waves** from their base, holding more points makes the other side **bleed** tickets, and player 1 starts as a soldier who can **rise to hero**.

> **Status:** the base works (points, tickets, waves, merit, AI heroes, Amon Hen rebuilt as "CQX"), but balance and the AI's routes still need work. Treat it as a foundation to build on.

| File | Part |
|---|---|
| `twotowers/src/versus_conquest.inc` (~9 700 lines) | the whole mode. Lines 1–1338 are an `#if 0` archive (B44) of rejected systems, kept verbatim and **not compiled**. The live code starts at `cq_on()` |
| `twotowers/src/versus_conquest_b48_nav.inc` | B48 routes: shortest paths over a walk graph (Dijkstra), stuck detection, the move order sent to the game |
| `twotowers/src/versus_conquest_b48_graph.inc` | the walk graphs, **generated** from bot runs (`b48_graph_data.json`): levels 9 (421 nodes), 10 (495) and 11 (421). Do not edit by hand. Line endings are `CR CR LF`; keep them |
| `twotowers/src/versus_voices_c6.inc` | spoken lines (C6), shared with Survival |
| `twotowers/src/twotowers_manual.c` | hooks into the mode, `tt_cqx_on()` / `tt_cqx_size()` (~5956, Amon Hen CQX) |
| `twotowers/src/options.c` | the menu: side, army size, factions by map `tt_cq_faction_at()` (~1063), maps offered `vs_arena_cq()` |

Line numbers are for the 2.0.3 branch; search the name.

## When Conquest is on, and which kind

- `cq_on()` (~1343): `TT_VS_CONQUEST=1`, or Versus with the Conquest mode picked in the menu.
- `cq44_simple()`: the normal ("simple") Conquest — **player 1 alone** with the armies (`cq43_solo()`). `TT_VS_CQCLASSIC=1` brings back the older 2-hero version (commit 28a17be's behaviour).
- `cq_player_villain()`: player 1 plays the evil side (the menu's Side row).
- **Maps** (`cq29_reset()` ~2773): the Deeping Wall (9), the Breached Wall's culvert (10), the Hornburg Courtyard (11) and Amon Hen (4). `TT_VS_CQONLYTOP=1` keeps only the Wall.
- **CQX** — Amon Hen rebuilt from scratch (`tt_cqx_on()`): Rohan against Isengard, player 1 on the good side, `TT_VS_CQSIZE` soldiers per side (menu "Army size", 4–15). `TT_VS_OLDCQX=1` turns it off.
- **Factions** (C6S): `tt_cq_faction_at(level, villain)` names the sides by map — Rohan/Isengard on the Rohan and Helm's Deep maps and Amon Hen, Fellowship/Moria in Moria, Fellowship/Mordor on Weathertop, Last Alliance/Mordor on Mount Doom. Shown in the menu, the HUD and the capture notices.

## The frame — `cq_frame()` (~5302)

Called by `vs_frame` every frame:

1. `cq12_lean_init()` (lean mode, below).
2. Simple Conquest: player 2's body is kept hidden and down; nobody targets it.
3. `cq48_safety()`, **`cq29_frame()`** (deaths, captures, tickets — every frame, the capture math at 1 Hz), `c7k_frame()` (a probe), `cq_unstick()` (frees player 1 if the game leaves him in a T-pose).
4. CQX: a soldier that fell under the map is put back at its base (CQXF).
5. Then once a second: the **march director** (CQXD on Amon Hen — wakes parked soldiers, gives each one its target point), the orders to engage (`cq_engage()`), the reinforcement waves, and the many `cq9*/cq10*/cq11*` specials.

## Control points — `cq29_frame()` (~3221)

- Points are in `cq29_points[]`, at most `CQ_MAXPTS` = 5. Their positions come from tables in `cq29_reset()`: three per Helm's Deep map (the Wall spread end–middle–end since C7P), five on Amon Hen placed on a walking chain `cq7h_chain` (three with CQX3, `TT_VS_OLDCQX3=1` for five). `TT_VS_CQPOINTS="x,y,z;x,y,z;x,y,z"` sets three points of your own.
- A man is **on** a point within `TT_VS_CQRADIUS` (8 units). Heroes count double.
- Each point has a **bar** from −100 (villains) to +100 (heroes). Every second it moves toward the side that has men on it alone: 20 a second, 25 with 2 men, 30 with 3 or more (`cq9s_rate()`, CQ9S). A fortified point moves at half speed (`cq9i_bar()`, CQ9I). At ±100 the point changes owner; crossing 0 makes it neutral.
- A capture calls `cq6s_capture()` (notice with the faction's name), `cq9_capture()` (rewards) and a voice line.

## Tickets and how a match ends

- **Start**: `TT_VS_CQTICKETS` or 240 per side in simple Conquest (150 in classic).
- **Deaths**: every soldier who dies costs his side one ticket (CQ13T; `TT_VS_OLDCQ13T=1` for the older rule). Player 1's death costs 2.
- **Bleed**: every 6 s, the side holding fewer points loses the difference. The key point counts double (CQ9J); in the last minute the bleed doubles (CQ9B).
- **The end** (`cq29_end()` ~3108):
  - a side's tickets reach 0;
  - one side holds every point for `TT_VS_CQHOLD` seconds (60);
  - domination (`cq9_frame()`, CQ9A);
  - the clock: `TT_VS_CQTESTSECONDS` (600 = 10 min), then the side with more tickets wins, unless overtime is running (`cq9v_overtime()`, CQ9V: a point still being fought over).
- `cq38_results()` shows the end panel; records go to `tt_conquest_records.txt`.

## Armies and reinforcement waves (C7W)

- Each side's soldiers are the level's own enemies and allies (`cq_soldier(e, side)`; side 0 = villains, 1 = heroes). On Amon Hen CQX they are built for the mode.
- A soldier who dies waits (`cqd_wait()`): 10 s minus 1.5 s per difficulty level for player 1's foes, 12 s for his allies. Then he comes back **with his side's next wave**.
- Waves (`cqw_on()` ~2061): every `TT_VS_CQWAVE` ms (10 000, range 3 000–60 000); the two sides are half a period apart; a wave comes in during the first 2 s of its period (`cqw_open()`), spread around the base with the golden angle (`cqw_spread()`). `TT_VS_CQNOWAVES=1`: the fallen come back one by one, as before.
- Where they spawn: their base (`cq29_bases[]`, or `cqx_base_spawn()` on CQX), or the side's front point.
- How they walk: `cq33_move()` sends a move order; on the Helm's Deep maps the B48 graph gives the route (`versus_conquest_b48_nav.inc`); on Amon Hen the `cq7h` chain and the CQX director. Reinforcements on the way take `cq14e_reinforce_route()`.

## Player 1: spawning, merit, rising to hero

- **Spawn menu** (CQ9P, `cq_spawn_menu_on()`): on CQX with a human player 1, after dying he picks where to come back: the front, the base, or a point he holds. `TT_VS_CQNOPOSTSPAWN=1` turns it off.
- **Merit** (`cq_earn_merit()` ~1383, `TT_VS_CQNOSOLDIER=1` off): player 1 starts as a soldier of his side with **half health**. He earns merit (max 5) by:
  - taking a point himself: +2;
  - kill milestones (10th kill, then every 25th): +1;
  - the specials that reward him (capturing a captain, felling the enemy's AI hero +2, and the CQ9/CQ10 events).
- **Rising** (C7C3, `cq_asc_promote()` ~2360): at merit 5 his body is swapped for his side's hero (`cq_swap_roles()`, the hero from the menu or `TT_VS_HERO1/2`, by default Aragorn), with full health; "PROMOTED TO HERO". `cq_asc_demote()` takes it back (merit to 0) when the hero dies. `TT_VS_CQASCEND=0` turns rising off.

## The AI hero (CQ13H)

`cq13h_frame()` (~7526): from 45 s into the match, on each side, the soldier with the most kills (at least 2) is **raised to hero**: health ×5 (`CQ13H_MUL`, C35D), his blows ×1.5 (`cq13h_damage()`), his name over his head (gold for the enemy's, green for ours, `cq13h_draw()`). Not in the last 45 s. Felling the enemy's hero gives merit +2. If player 1 rose, he is his side's hero. `TT_VS_OLDCQ13H=1` turns it off.

## Damage rules

Every blow in Conquest goes through `cq_class_damage()` (~1713), a chain of small filters, each one tagged, each one can be turned off:

- **C35D** — the enemy's soldiers hit ours ×1.5, ours hit theirs ×0.6; enemy soldiers hit player 1 ×0.6 (was ×0.35); `c35d_hero_blow()`: a hero fells a soldier in 2 blows. `TT_VS_OLDC35D=1` for the old numbers.
- **CQXE** — on CQX both sides hit alike.
- **CQ9C** — a short shield after spawning; the "last stand".
- **REV1** — player 1's bonuses on one blow are capped at ×2 (`cq_rev1_cap()`).
- **C35FF** — no friendly fire on player 1's side (`tt_cq_friendly_hit()`); `TT_VS_CQFRIENDLYFIRE=1` turns it back on.
- The `cq9*/cq10*/cq11*_damage()` filters of the specials (flank, sweep, adrenaline, counter, finishing blow…), most off in lean mode.

## Lean mode (CQ12L) and the specials

Like Survival, Conquest gathered many small specials (CQ9A…CQ11U). `cq12_lean_init()` (~5288) turns these off by default by setting `TT_VS_OLD<tag>=1`: CQ10D, CQ10E, CQ10F, CQ10G, CQ10L, CQ10N, CQ10O, CQ10P, CQ10R, CQ10S, CQ10T, CQ10U, CQ10Z, CQ11C, CQ11E–CQ11U.

- `TT_VS_OLDCQ12L=1` keeps them all on.
- `TT_VS_OLD<tag>=0` brings back one.
- Still on in lean mode: domination (CQ9A), the captain (CQ9B), the spawn shield (CQ9C), the key point (CQ9J), the supply crate (CQ9L), the war cry (CQ9N), overtime (CQ9V) and the AI hero (CQ13H), among others.

## HUD

`cq29_draw()` (~3851) and `cq_hud_live()` (~3674) draw the points' letters and bars, the tickets and the faction names (C6S); the specials draw their own marks (`cq9b_draw`, `cq13h_draw`…). Text helpers: `cq_hud_text()`, `cq_hud_wtext()`, `cq_hud_bar()` (~3615–3654). Colours are ABGR. Notices go through `vs_notice_post(text, ms, priority, colour, force)` — in Conquest use `force = 1`, a notice with `force = 0` is dropped.

## Where to start changing things

| I want to… | Change |
|---|---|
| more/fewer tickets | `TT_VS_CQTICKETS`, or the defaults in `cq29_reset()` |
| faster/slower captures | `cq9s_rate()`, `TT_VS_CQRADIUS` |
| a harsher/softer bleed | the bleed block in `cq29_frame()` (every 6 s) |
| longer/shorter matches | `cq_match_ms()`, `cq38_hold_ms()` |
| waves more/less often | `cqw_period()` / `TT_VS_CQWAVE`, `cqd_wait()` |
| move or add points | the tables in `cq29_reset()` (`maps`, `mapbases`), `CQ_MAXPTS` |
| Conquest on another map | `cq29_reset()` (points and bases), `cq29_enabled`, `vs_arena_cq()` in `options.c`; if the soldiers get stuck, record a walk graph (below) |
| tune damage | the `cq_class_damage()` chain, C35D first |
| make rising easier | `cq_earn_merit()` calls, the 5 in `cq29_frame()` |

## The walk graphs (B48)

The soldiers could not find their way on the Helm's Deep maps, so the routes are **recorded from real walking**: with `TT_VS_CQLOG=1`, `cq_frame()` logs every soldier's position once a second (`[CQ48] walk …`). Consecutive positions become graph edges; the graphs in `versus_conquest_b48_graph.inc` were built that way from many bot runs, with no made-up edges. To add a map, run bot matches on it with the log on, build the nodes and edges from the `[CQ48] walk` lines, and add a `Cq48Graph` entry to `cq48_graphs[]`.

## Logs

`TT_VS_CQLOG=1`. Tags: `[CQ44]` captures and ticket debits, `[CQ49]` merit, `[C7ASC]` rising, `[CQ13H]` AI heroes, `[CQ48]` walking, `[CQX…]` Amon Hen, `[CQ12L]` lean mode. Test helpers: `TT_VS_CQTESTSECONDS=60` (short match), `TT_VS_CQFOEKILL=n` (fell an enemy every n s). See [SWITCHES.md](SWITCHES.md) for every `TT_VS_CQ*` switch and [BUILD_AND_TEST.md](BUILD_AND_TEST.md) for the match summaries (`cqsum`).

## Since 2.0.5

- **Length** (CQLEN15, CQBLEED15): a match lasts 15 minutes, with 300 tickets a side and a bleed every 10 s, 3 at most. `TT_VS_OLDCQLEN15=1`: 10 minutes, 240 tickets, every 6 s.
- **Prophecy** (CQPROF): one rule for both sides, drawn at the start and changed half way (`TT_VS_OLDCQPROF`).

| File | What it does | Off |
|---|---|---|
| `versus_cqphase.inc` | the battle in five acts by the clock: soldiers, captains, champions, Lurtz, the last charge | `TT_VS_OLDCQPHASE` |
| `versus_cqboss.inc` | Lurtz with a health bar and an end; what sword, pike and archer are good at | `TT_VS_OLDCQBOSS`, `TT_VS_OLDCQCLASS` |
| `versus_cq2.inc` | nobody returns within 50 units of a player or in view when another site will do | `TT_VS_OLDCQ2` |
| `versus_cqduel.inc` | a soldier walks into reach of his rival and strikes; before, they mostly hit the air | `TT_VS_OLDCQDUEL` |
| `versus_cqmind.inc` | each soldier is a hunter, a conqueror or a defender | `TT_VS_OLDCQMIND` |
| `versus_cqroles.inc` | archer posts, retreat of the wounded, captains' groups | `TT_VS_OLDCQROLES` |
| `versus_cqflank.inc` | second routes to a flag, and defenders for one in danger (maps 9, 10 and 11) | `TT_VS_OLDCQFLANK` |
| `versus_cqmarch.inc` | a man stuck on the march goes round the obstacle | `TT_VS_OLDCQMARCH` |
| `versus_cqempty.inc`, `versus_cq10v10.inc` | armies built from templates on maps 9, 10 and 11; bigger battles where they fit | `TT_VS_OLDCQEMPTY`, `TT_VS_OLDCQ10V10` |

Careful: the first part of `versus_conquest.inc` is an `#if 0` archive with functions of the same name as live ones. Edit the copy after `cq_on()`.
