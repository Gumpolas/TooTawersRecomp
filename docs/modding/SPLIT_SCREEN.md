# Split screen (2–4 players) — phases PD0 to PD4

The original Xbox game has no split screen: there is one camera and one frame. This mod draws the world **once per player** each frame, each time from that player's camera and into that player's part of the screen. It works in Versus and in co-op Survival/Conquest with 2–4 people.

> **Status: experimental.** It runs at 30 fps with 2–4 views. It is switched on **only** by an environment variable; it is not in the menu and not in the installer. Little human testing so far.

## Switching it on

```bat
set TT_SPLIT=2        rem 2, 3 or 4 views
set TT_SPLIT_LAYOUT=1 rem (2 players only) one above the other instead of side by side
```

| Players | Layout |
|---|---|
| 2 | side by side, 320×480 each (`TT_SPLIT_LAYOUT=1`: 640×240 each, one above the other) |
| 3 | four quarters; the fourth quarter shows the shared camera (the whole fight) |
| 4 | four quarters |

The rectangles are in the game's 640×480 frame and are scaled to the real window by the runtime (`split_rect()` in `split_probe.inc`).

Split screen is **off** when:
- only one person plays Survival or Conquest (`sv_solo()` / `cq43_solo()`);
- a cutscene is playing (`tt_in_scene()`);
- the screen is not the in-game one (`0x4AD050` is not 6 or 8);
- Versus is not running.

See `split_players()`.

## How it works (the pipeline)

The game draws a frame from `0xF1310`:
1. It calls `0xF1240` to draw the world.
2. It calls `0x8DAC0` to queue the objects.
3. It calls `0x522E0` to draw the queued objects and finish the frame.

The mod hooks `0xF1240` (`sub_000F1240()` at the end of `split_probe.inc`). When it is called from `0xF1310` (return address `0xF135F`) and split screen is on, `split_frame()` runs instead. For each view `v`, it does five things.

1. **Camera** — the game's camera object lives at `[0x43B164]`. The mod saves its 18 words (`split_cam_save`), then moves the eye and the look-at to player `v` (`split_cam_player`, see [CAMERA.md](CAMERA.md)) and rebuilds the view matrices (`split_view_rebuild`: `0x684C0` on the camera, `0x60960` on `+0x18`).
2. **Projection** — the aspect ratio of the view (0.5 for side-by-side halves, 2.0 for stacked halves, 1.0 for quarters) is applied in the `0x4E890` hook in `twotowers_manual.c` through `tt_split_aspect`. The near plane is pushed out per view (PD4, below).
3. **Rectangle** — `split_pb_rect()` writes the view's rectangle into the game's own GPU pushbuffer as two NV2A methods the game never uses:
   - `SET_WINDOW_CLIP_HORIZONTAL[7]` (`0x02DC`) = `x | w << 16`
   - `SET_WINDOW_CLIP_VERTICAL[7]` (`0x02FC`) = `y | h << 16`
   The runtime picks them up in `nv2a_pb_exec.c` (`s_split_vp`). `nv2a_d3d11.inc` then turns them into the D3D11 viewport **and** scissor for every draw that follows, until a rectangle of 0×0 ends the split.
4. **World** — the game's own `sub_000F1240_gen()` draws the world into that rectangle.
5. **Objects** — for every view but the last, the mod runs `0x8DAC0` and its own copy of `0x522E0`, called `split_522(skip4b)`. That copy skips `0x4B570`, the part that ends the frame. The last view's objects are drawn by `0xF1310`'s own calls, as normal.

After the last view, the `0x522E0` hook (`sub_000522E0`) calls `split_end()`. It puts back the whole-frame rectangle and the shared camera. That way the HUD, the sticks and the AI see exactly what they always saw.

### Memory: bigger pushbuffers

Drawing the world 2–4 times fills the GPU pushbuffer faster. With `TT_SPLIT>=2`, `twotowers_host.h` sets `TT_SPLIT_PBMB=6`, so each frame pushbuffer is 6 MB. `split_pb_arg()` applies it when the game creates the pushbuffer. 2.0.3 already wraps that allocation itself (8 MB above the window), so the mod only changes the size when `TT_SPLIT_PBMB` is set.

## Per-view HUD and black bars (PD2)

The HUD is 2D and is drawn once, after the views. The runtime moves each 2D piece into its player's view.

- `split_hud_publish()` (title side) fills `xbox_hud_split[8][8]` every frame with boxes in the 640×480 frame:
  - player 1's sword and name, top left (y < 108);
  - player 2's, top right;
  - players 3 and 4's swords on the row below (y 108–170);
  - the gauges, orbs and arrows, bottom left and right.

  It also fills `xbox_split_bars[4][5]` with the black bars between views, and stamps `xbox_hud_split_t`.
- `nv2a_pb_exec.c` (runtime side): every 2D quad whose centre falls in a box is moved into that player's view. It is scaled by `TT_SPLIT_HUDSCALE` (0.6) and kept in the same corner it had on the whole screen. Quads across the middle (round notices, kill feed, score) stay where they are.
- The boxes expire 250 ms after the last split frame (`hud_split_on()`), so a crash in the title side never leaves the HUD stuck.

Survival's on-screen marks and the damage numbers are placed **once per view** (`tt_split_mark_begin/end`, `tt_split_project`), each through that view's own camera. `TT_SPLIT_MARKS=0` turns this off.

## Cameras (PD3) and trees (PD4)

- `TT_SPLIT_CAM` sets how each view's camera turns:
  - `0`: all views use the shared camera's heading (PD1).
  - `1` (default): each player's camera turns to keep them in front of their nearest standing foe (within 45 units), with the look-at leaning a little toward that foe.
  - `2`: each player's camera turns slowly to where they face.
- `TT_SPLIT_TURN` (100) is the most the camera turns, in degrees per second. It eases in and ignores errors under 8°.
- **Sticks follow the view.** `tt_split_stick()` is called from the pad read in `twotowers_manual.c` (`vs_pad_rules`). It rotates each human's stick by the difference between their view's heading and the shared heading, so "up" is forward in their own view. CPU players are not touched.
- **Trees and leaves (PD4).** The camera's collision ray (`vs_ray`) hits walls but not tree trunks and leaves, so on Amon Hen a tree could fill a view. Each view's near plane is pushed out:
  - to `TT_SPLIT_NEAR` (0.45) times the eye-to-player distance;
  - at most `TT_SPLIT_NEARMAX` (9) units.

  Anything nearer the eye is not drawn. `TT_SPLIT_NEAR=0` turns this off.
- `TT_SPLIT_DIST` (20) is the eye's distance from the player. The eye is kept inside the arena's eye box and in front of walls, as with the arena camera.

## All the switches

| Variable | Default | Effect |
|---|---|---|
| `TT_SPLIT` | off | number of views, 2–4 |
| `TT_SPLIT_LAYOUT` | 0 | 2 players: 0 side by side, 1 stacked |
| `TT_SPLIT_DIST` | 20 | camera distance from each player |
| `TT_SPLIT_CAM` | 1 | 0 shared heading, 1 toward nearest foe, 2 where the player faces |
| `TT_SPLIT_TURN` | 100 | max camera turn, degrees/second |
| `TT_SPLIT_NEAR` | 0.45 | near plane as a fraction of the eye distance (0 = off) |
| `TT_SPLIT_NEARMAX` | 9 | near plane cap, units |
| `TT_SPLIT_HUDSCALE` | 0.6 | size of each player's HUD in their view |
| `TT_SPLIT_MARKS` | 1 | world marks / damage numbers per view |
| `TT_SPLIT_PBMB` | 6 (auto) | frame pushbuffer size, MB (max 16) |
| `TT_SPLIT_OLD1` | — | `=1`: no split at all (as before PD1) |
| `TT_SPLIT_OLD2` | — | `=1`: whole-screen HUD, no black bars (as PD1) |
| `TT_SPLIT_LEASH` | — | keep the Versus leash in split screen (off by default: each player has their own view) |
| `TT_SPLIT_DBG` | 0 | test bits: 1 no rectangles, 2 no extra object passes, 4 no per-player camera, 8 no projection change, 16 pushbuffer log, 64 do not skip `0x4B570` in the extra passes, 128 projection log |
| `TT_SPLIT_PROBE` | 0 | PD0 measuring probe: draw the world N times per frame without splitting and log the cost |
| `RECOMP_NOSPLITVP` | — | runtime: ignore the rectangles |
| `RECOMP_SPLITVP_LOG` | — | runtime: log the first rectangles and draws (stderr) |
| `RECOMP_VTX_DIAG`, `RECOMP_GPU_TRUEGET` | — | runtime diagnostics used while building PD0 |

The log tag is `[SPLIT]`.

## Known issues and where to start

- **Foliage** can still block a view on some maps, where the near-plane trick is not enough. Start in `split_near_for()`.
- **Quadrants.** An early version showed each quadrant as a crop of the full screen instead of its own view. The viewport is now applied in `nv2a_d3d11.inc`, but it needs more testing on every map. If you see it, run with `RECOMP_SPLITVP_LOG=1` and check that `split 1` appears on the draws.
- **Performance:** each view costs one full world draw. The 30 fps target was met in tests with 4 views. At higher fps, the cost shows first in the object passes (`split_522`).
- **Menu option:** a menu entry would only need to set `split_env` (see `split_req()`). The installer leaves it out until it is better tested.

## Files

| File | Part |
|---|---|
| `twotowers/src/split_probe.inc` | everything on the title side (PD0–PD4) |
| `twotowers/src/twotowers_manual.c` | the aspect ratio in the `0x4E890` hook; `tt_split_stick` call in the pad read; split-aware leash (`vs_split_free`) |
| `twotowers/src/twotowers_host.h` | 6 MB pushbuffers with `TT_SPLIT` |
| `xboxrecomp-0.12.0/src/kernel/nv2a_pb_exec.c` | reading the rectangle (`0x02DC`/`0x02FC`), HUD boxes and black bars |
| `xboxrecomp-0.12.0/src/kernel/nv2a_d3d11.inc` | applying the rectangle as the viewport and scissor |
