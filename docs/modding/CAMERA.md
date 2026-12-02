# Cameras and arena files

The game has one camera object, a pointer at `[0x43B164]`. Each frame the game's own camera code (`0x68DC0`) moves it. Right after that, the mod may overwrite it with its own camera (`tt_vs_camera_after()`, called from the `0x68DC0` hook in `twotowers_manual.c`). If the mod wrote the camera, the view matrices are rebuilt at once (`0x684C0` on the camera, `0x60960` on its view at `+0x18`). The view's own eye and look-at (`+0xA00`/`+0xA10`, used to cull characters) are copied too, so a hero in the mod's view is never culled by the level's view.

The fields the mod writes:

| Offset | Meaning |
|---|---|
| `+0x40..0x48` (and `+0x64..0x6C`) | look-at point x, y, z |
| `+0x50..0x58` (and `+0x74..0x7C`) | eye x, y, z |
| `+0x60` (and `+0x84`) | heading of the view, in radians, minus a quarter turn |
| `+0x18` | the view object (profile); `+0x150` the profile the level asked for |

Every camera below writes both copies (`+0x40` and `+0x64`, ...), sets `vs_cam_ours = 1`, and calls `vs_b2_audit(cm)`.

`TT_VS_NOCAM=1` turns every mod camera off (the game's own camera stays). `TT_VS_NOCAMREDO=1` keeps the mod camera but skips the matrix rebuild.

## Which camera runs: `vs_camera()`

`vs_camera()` in `twotowers_manual.c` decides, in this order:

1. **Amon Hen (level 4), Survival or solo Conquest** → the level's own campaign camera with its zones (`sv_zonecam(..., native_only=1)`). Turn this off with `TT_VS_OLDAMONCAM=1`, `TT_VS_CQCHASECAM=1` (Conquest only) or `TT_VS_SVCAMFREE=1`.
2. **Solo Conquest, any other map** → the level's camera when `sv_cam_native()` allows it and `sv_zonecam()` does not fall back. Otherwise it uses the chase camera `vs_camera_solo(0)`. Since CQ30 this applies on every map; `TT_VS_OLDCQ30=1` limits it to Amon Hen. `TT_VS_CQCHASECAM=1` always uses the chase camera.
3. **Survival with one human** (`vs_sv_cam_who()` ≥ 0) → the level's camera on Amon Hen, or the chase camera `vs_camera_solo(who)` everywhere else.
4. **Everything else** (Versus, Survival or Conquest with 2+ humans) → the arena camera `vs_camera_arena()`, or the pre-block-2 camera `vs_camera_before_b2()` with `TT_VS_OLD2=1` / `TT_VS_LEGACYCAM=1`.

In split screen, each view then takes the shared camera and moves it to its own player (see "Split-screen cameras" below).

## The arena camera (Versus) — `versus_camera.inc`

It is used when several players have to be seen at once.

**Who is framed** — `vs_b2_selection()`:
- With the menu's **Camera: Follow player** (`[Versus] camera=0` in the ini) and exactly one human, the camera frames that human and their nearest foe.
- With **Whole fight** (`camera=1`), it frames every living player if they fit: they must be within 30 units of each other, or fit from one of 12 headings within the maximum distance. If they do not fit, it frames each human and their nearest foe.

**The search** — `vs_camera_arena()`, every 150 ms:
- **Candidates:** 24 headings around the current one (48 on Balin's Tomb), plus the arena's `pref_heading` list. Each heading is tried at 3 heights (`min_height`, the middle, `max_height`) and 3 distances (24, 36 and `max_dist`, each clamped to `[min_dist, max_dist]`).
- **Cost** (`vs_b2_eval()`), lower is better:
  - turning away from the current heading: 7 per radian;
  - distance from the preferred height and from the maximum distance: small weights;
  - an eye outside `[camera_volume]` or out of distance range: rejected;
  - the look-at line hidden by a wall or an occluder: +900;
  - a player hidden behind another player's body: +900;
  - a player's head or torso hidden by a wall or occluder: +1200 each;
  - a player near the edge of the frame: +160.
  - Balin's Tomb adds a penalty for eyes outside the walkable floor (`vs_b2_balin_walk`).
- **Switching views:** the camera moves to a new view only when it is 60 cheaper and the last move was more than 750 ms ago. The move is a 750 ms smoothstep. Each decision logs `[CAMERA] DECISION`.
- **Veto:** after a view has been settled for 1.25 s, if the game's marker depth test says a player is hidden (`coop_tag_hidden[]`), that heading is vetoed for 8 s (+1600 to views within 0.35 rad of it).
- **The look-at** is the middle of the framed players, 2 units above the highest one. It is kept inside the camera volume, so the camera never looks straight down at a point outside it.
- **The eye** is kept inside the camera volume and in front of walls by `vs_b2_bound_eye()`.

**Wall tests** use `vs_ray()` (twotowers_manual.c), the game's own collision tree, cast both ways. `TT_VS_NORAY=1` turns the rays off (every view looks clear).

## Arena files: `versus/arenas/LL_name.ini`

Each Versus level can have a file that says where the fight happens and how the camera may look at it. These files are loaded by `vs_arena_load()` in `versus_arena.inc`, at every level start.

- **Where:** the `versus/arenas/` folder beside the exe. Set `TT_VS_ARENADIR=<folder>` to use another folder (tests use it to point at a copy, or at a missing folder to get "no arena").
- **Name:** two-digit level index + `_` + the name from `names[]`: `00_mount_doom`, `01_weathertop`, `02_gates_of_moria`, `03_balins_tomb`, `04_amon_hen`, `05_fangorn`, `06_plains_of_rohan`, `07_westfold`, `08_road_to_helms_deep`, `09_deeping_wall`, `10_breached_wall`, `11_hornburg_courtyard`, `12_orthanc`, `13_orthanc_summit`.
- **Missing file:** the old heuristics for everything (log: `[ARENA] n: sin fichero ...`). The mod ships 13 files; Westfold (07) has none.
- **Bad section:** a section with a bad line is dropped and that section alone falls back to the heuristic (log: `linea N [section] invalida`).
- **Wrong level:** if `level` is missing or does not match the file name, the whole file is ignored.

The format (`;` starts a comment; values are comma-separated floats; units are the game's world units; headings in degrees):

```ini
[arena]
level = 4                 ; required, must match the file name
name = Amon Hen           ; only for people
kill_z = -22.750          ; a player below this height has fallen out (ring-out)
ceiling_z = 17.853        ; nothing is placed above this

[bounds]                  ; the fence: a polygon, at least 3 points, up to 64
p = 267.400,-101.500
p = 267.400,-76.500
p = 292.400,-76.500
p = 292.400,-101.500

[spawns2]                 ; exactly 2 points for 2 players: x,y,z,heading
s = 275.900,-93.000,-13.166,45.000
s = 283.900,-85.000,-14.033,-135.000
[spawns3]                 ; exactly 3 for 3 players
...
[spawns4]                 ; exactly 4 for 4 players
...

[respawn]                 ; up to 64 points to put a player back: x,y,z[,heading]
r = 271.900,-97.000,-13.062

[camera]
min_dist = 16             ; required (with max_dist) for this section to count
max_dist = 36             ; at most 45
min_height = 6
max_height = 14
pref_heading = 180,90,270,0   ; optional, up to 16 extra headings to try
fallback = 8,-10,49,8,12,20   ; parsed and stored, not used by the current code

[camera_volume]
box = x0,y0,z0,x1,y1,z1   ; the eye never leaves this box

[occluder]                ; things the collision rays miss (trees, thin pillars), up to 128
cyl = x,y,z,radius,height
box = x0,y0,z0,x1,y1,z1
```

**Defaults without a `[camera]` section:** distance 16–45, height 8–22. Balin's Tomb caps the height at 8.5.

**What uses which section:**
- **Round start:** `vs_place()` puts each player on a `[spawnsN]` point, in an order shuffled per round. `TT_VS_ARENASEED` fixes the shuffle.
- **Fence:** `vs_arena_soft_leash()` pulls a player back inside `[bounds]` at most 8 units/s. After 4 s stuck outside, it puts them back on a curated point (C5R). `TT_VS_OLDC5R=1` turns that off.
- **Camera:** the camera uses `[camera]`, `[camera_volume]` and `[occluder]`.

**Survival and Conquest:**
- With up to 2 players, Survival uses the file's spawns for the first wave only. After that it plays on the whole level, with no fence and no camera box (B20). `TT_VS_SVARENA=1` keeps the arena; `TT_VS_OLD20=1` gives the old behaviour.
- Conquest on Amon Hen ignores the file and uses the whole map (FIN10A).

**Tools to make or check a file:**

| Switch | What it does |
|---|---|
| `TT_VS_ARENAEDIT=1` | press **F7** in game: the log gets `[ARENAEDIT] ... s = x,y,z,heading` for player 1 and the camera, ready to paste into the file |
| `TT_VS_ARENASURVEY=1` | logs candidate spawn points (`[ARENASURVEY]`) on an 8-unit grid inside the fence |
| `TT_VS_ARENAPROBE=1` | in round 1, drops each player below `kill_z` one after another, to test the ring-out |
| `TT_VS_ARENAGRID=R` | once per level, a survey of the ground on a 2-unit grid, R units (default 60) each way from the middle of players 1 and 2 (`versus_arena_grid.inc`; nothing is moved). Turn its log into a whole file with `twotowers/tools/arenas/arena_grid_b6.py RUN_FOLDER [OUTDIR] [K=V...]` (see the script's docstring for the knobs) |

The log samples every player's position once a second (`[ARENA] SAMPLE ... inside=`), which is how the files were checked with bots.

## The chase camera (Survival / Conquest alone) — `vs_camera_solo()`

This is a campaign-style camera behind one player.

- **Distance, pitch and height:** distance `SV_CAM23_LEN` 25, pitch `SV_CAM23_PITCH` 0.32 rad, look-at `SV_CAM23_LOOKZ` 3 units above the feet. These were measured from the game's own camera with `TT_VS_SVCAMMEASURE=1` plus `TT_VS_NOCAM=1`.
  - Override them with `TT_VS_SVCAMLEN`, `TT_VS_SVCAMPITCH` and `TT_VS_SVCAMLOOKZ`.
  - `TT_VS_OLD23=1` gives the older values: 40, 0.6 and 2.
- **Turning:** the heading turns toward where the player walks, at most 1.1 rad/s and softer for small turns. It never spins round a player walking at the camera.
- **Jumps:** a jump of more than 15 units (a new wave's place) is a cut, not a sweep.
- **Walls:** with a wall behind, it first goes steeper (up to 4 × 0.12 rad), and only then moves in. It never comes nearer than `VS_CAM_MIN` (10).
- **Hidden player:** when the marker depth test says the player is hidden (a tree), it pulls in toward the player, to as near as 5 units, and rises a little. After 1.5 s it starts circling them.
- **Logs:** `TT_VS_CAMLOG=1` logs `[SURVCAM] heading len pitch` once a second.

**Who it follows** — `vs_sv_cam_who()`:
- Survival alone: player 1.
- One human with a bot partner: the human, unless the menu says "Whole fight", or `TT_VS_SVCAMBOTH=1` is set.
- `TT_VS_SVCAMFOLLOW=1|2` forces player 1 or player 2.
- `TT_VS_SVCAMOLD=1` goes back to the arena camera.

## The level's own camera and its zones — `sv_zonecam()` (B24)

The campaign levels have invisible **camera planes**: objects whose name contains `cam`. When the player crosses one, the game switches to another fixed or rail camera. Survival moves the player to a new place each wave, without crossing any plane, so the game would keep the camera of the old place.

`sv_zonecam()` fixes this. On a jump of more than 15 units, or at the level start:
1. It finds the 4 nearest camera planes: the node list at `[0x43B068]`, triggers with vtable `0x174C58`, whose name contains `cam`.
2. It makes the game believe the player just crossed the nearest one into their side (`sv_cam_cross()`, which calls the game's `0x93B10`).
3. If the game asks for a new camera profile (`+0x150`), it takes it (`0x611B0`).
4. If after 300 ms there is no new camera and the eye is still more than 50 units off, it tries the next plane.

**Safety net:** if the level's eye is more than 50 units from the player for 0.2 s, the chase camera takes over until the eye is back within 40 for 0.5 s. In Conquest (CQ12E02), an eye behind the ground for 0.3 s also counts (turn off: `TT_VS_OLDCQ12E02=1`). All of it logs `[SURVCAM] zone: ...`.

`sv_cam_native()` allows the level camera only on Amon Hen by default (REV3C): on other maps the planes flipped the stick and hung the eye.
- `TT_VS_OLDREV3C=1` or `TT_VS_CQNATIVECAM=1` allows it everywhere.
- `TT_VS_SVCAMFREE=1` never uses it.
- `TT_VS_SVCAMSWAP=1` swaps the two sides of the crossing (a test switch).

## Split-screen cameras — `split_cam_player()` in `split_probe.inc`

In split screen the cameras above still run once, as the shared camera. Then each view moves it to its own player:
- **Pitch:** the shared camera's pitch, kept within 0.30–0.85 rad.
- **Heading:** the shared heading, or the player's own heading (`TT_SPLIT_CAM`, PD3).
- **Look-at:** the player's position plus 2.5 units (6 for big CPU units), leaned toward the nearest foe with `TT_SPLIT_CAM=1`.
- **Distance:** `TT_SPLIT_DIST` (20). A wall moves it in at once, then it eases out slowly. It never goes nearer than 6.
- **Eye limits:** the eye is bounded by the arena volume, like the arena camera.

The shared camera is restored after the last view (`split_end()`). See [SPLIT_SCREEN.md](SPLIT_SCREEN.md).

## Co-op camera (from earlier versions)

The campaign co-op camera (`TT_COOP_*` switches such as `TT_COOP_CAMZOOM` and the menu's "Camera Zoom") is outside the modes. It is listed in [SWITCHES.md](SWITCHES.md).

## Where to start changing things

| You want to... | Change |
|---|---|
| a closer/farther Survival camera | `SV_CAM23_LEN` / `SV_CAM23_PITCH` (or the `TT_VS_SVCAMLEN/PITCH` switches to try first) |
| the Versus camera to prefer a side of a map | `pref_heading` in that map's `.ini` |
| a tree to stop hiding players in Versus | add an `[occluder]` `cyl` round it (get the point with `TT_VS_ARENAEDIT` + F7) |
| a new map to have a Versus arena | write `LL_name.ini` (start from `arena_grid_b6.py` output), test with bots (`[ARENA] SAMPLE` lines) |
| the level camera on another Survival map | add the level index to `sv_cam_native()` and test that the stick does not flip |
| a calmer arena camera | the 60-point switch margin and the 750 ms transition in `vs_camera_arena()` |
