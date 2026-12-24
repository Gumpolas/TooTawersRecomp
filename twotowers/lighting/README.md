# Better lighting (optional, Direct3D 11, Windows)

Contact shadows, bounced light, fire that lights its surroundings, light rays and reflections, all worked out from the
game's real depth buffer. It is ReShade plus the shaders in this folder; the game's own code is not touched. Without the
folder next to the game nothing changes. It uses nothing of NVIDIA's.

The game side is `src/dlss5.inc` (`tt_dlss5_init`, called once before the renderer starts):

| Folder beside the exe | When | Setting |
|---|---|---|
| `lighting\` | any Direct3D 11 card | `[Display] lighting=1` (default; `TT_LIGHTING=0/1` for one run) |
| `dlss5\` | a GeForce RTX card, and only if the player asks | `[DLSS5] enabled=1` (default 0; `TT_DLSS5=0/1`) |

F8 turns the effects on and off while playing, Home opens ReShade's own panel. Films and menus are left alone: `menus.c`
tells the guard add-on what is on screen (`TT_DLSS5_SetSceneState`: 0 a 3D scene, 1 a film, 2 a menu). The gauges and
subtitles are taken from the untreated picture.

## Putting the folder together

No binaries are kept here. `lighting\` beside the exe needs:

1. `dxgi.dll`: ReShade 6 **with add-on support** (64 bit), from https://reshade.me, renamed to `dxgi.dll`.
2. `ReShade.ini`, `TT_DLSS5.ini` and `reshade-shaders\` from this folder.
3. `tt_dlss5_guard.addon64`, built from `guard/tt_dlss5_guard.cpp` with the headers of the ReShade source (MSVC, x64):

       cl /nologo /LD /std:c++20 /EHsc /O2 /MT /W4 /I<reshade>\include tt_dlss5_guard.cpp /link user32.lib /OUT:tt_dlss5_guard.addon64

If `dxgi.dll`, `ReShade.ini` or the guard is missing the game says so in its log (`[LIGHT] ...`) and starts as always.

The `dlss5\` folder is not described here on purpose: it needs NVIDIA's own files, which cannot be redistributed.

## What is what

| File | What it is | By |
|---|---|---|
| `TT_Luz.fxh` | the lighting | The128ReBits (MIT) |
| `TT_Sombra.fx`, `TT_Sombra_math.fxh` | the pass that runs it, tone and gauge protection | The128ReBits (MIT) |
| `TT_Acabado.fx`, `TT_Acabado_math.fxh` | an extra finish, off by default | The128ReBits (MIT) |
| `guard/tt_dlss5_guard.cpp` | the add-on that leaves films and menus alone | The128ReBits (MIT) |
| `DLSS5_Feed.fx` | hands over depth and motion | DLSS5-Feeder, J.-L. Rouzies, parts by NIGos (MIT, `licenses/`) |
| `ReShade.fxh`, `ReShadeUI.fxh` | ReShade's shader headers | crosire (CC0) |

The occlusion by sectors follows the method of Therrien, Levesque and Gilet, *Screen Space Indirect Lighting with
Visibility Bitmask* (2023); the code was written from scratch. The comments and slider names in the `TT_*` shaders are
in Spanish.
