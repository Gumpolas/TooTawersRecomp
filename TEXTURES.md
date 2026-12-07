# Custom textures

Everything you add or change goes in **one folder: `textures_custom`**, next to `twotowers_recomp.exe`. Characters, enemies, weapons, menus, the HUD, fonts and transparency fixes all go there. You never need to touch `textures_ultra`, `pairs.txt` or the `GLOS69` folder.

**Ultra textures (custom)** must be turned on (the Display settings, the F10 menu, the launcher, or `ultra_custom=1` in `twotowers_recomp.ini`).

**A folder per character:** `textures_custom` has a folder for every hero, extra hero, enemy, boss and ally. With the setting on, each fills in as the character appears in play: `_texture_IDs.txt` lists his textures' IDs and sizes, and `originals` holds the game's own picture of each. Copy one out of `originals` into his folder, keep the ID at the start of its name, and paint it. Weapons and shields go with their carrier; an extra hero played by a player goes in that hero's folder. A folder called `originals` is never read.

## Two ways to name a picture

A picture in `textures_custom` (or any folder inside it) is used based on its name:

| Name | What it replaces |
|---|---|
| **The game's texture ID** first: `24F5177B.png`, `24F5177B_boromir.png` | That one texture of the game, whatever it is (a character, a menu, the HUD...) |
| **A GLOS69 pack name**: `tex1_256x256_69e409354e93e563_14.png` | That GLOS69 picture, wherever the game uses it |

- The **ID** is the simplest way and works for everything, UI included, with or without the GLOS69 pack.
- The **GLOS69 name** is handy for texture packs made for the GameCube version. The game finds where each one belongs the same way it does for the GLOS69 pack, so the GLOS69 pack needs to be installed for these.

If both apply to the same texture, the ID wins.

## Finding a texture's ID

1. Make a folder named **`textures_dump`** next to `twotowers_recomp.exe`.
2. Play the part of the game with the texture you want to change.
3. Close the game. `textures_dump` now holds every texture the game used, as a PNG named by its ID (`24F5177B_256x256_f0C.png`), **transparency included**, **sorted into a folder per screen**:

   | Folder | What's in it |
   |---|---|
   | `Title screen`, `Main menu`, `Options` | The front menus |
   | `Co-op and Versus menus` | The mode menus |
   | `Map select`, `Character select` | The level map and the hero wheel |
   | `Load and save`, `Saving` | The save screens |
   | `Results` | The end-of-level stats |
   | `Upgrades` | The upgrade shop |
   | `Levels/16ROHAN3` (one per level, by its file name) | Everything drawn in that level, its loading screen and pause menu included |

   It also holds **`_pictures.txt`**: for each ID, the picture the game is using for it right now. That's a GLOS69 file, one of the port's own (`textures_ultra/ui/...`), one of yours, or "the game's own" when no Ultra picture is used.

   To change a whole screen, copy its folder into `textures_custom` and edit the pictures in it. The names already start with the IDs.

Delete or rename `textures_dump` when you're done, because the game saves into it every time it exists.

## Making the picture

- Start from the dumped PNG, or from the picture `_pictures.txt` lists for that ID, and keep the same layout (where each part sits on the sheet).
- **Any size**, **PNG, BMP or DDS**. They're converted automatically the first time they're used.
- **Transparency:**
  - your picture's own transparency is used as it is;
  - if your picture has **none** (saved without an alpha channel) and the game's texture does, the game's transparency is applied automatically, so hair, leaves and letters keep their shape.
  - to keep a picture **fully solid** even where the game's texture is see-through, end its name with **`_solid`** (`24F5177B_solid.png`, `tex1_..._14_solid.png`). It's then always used exactly as it is.
- Subfolders are fine. Organize however you like: `textures_custom/Boromir/`, `textures_custom/My HD pack/`...

## Seeing it in the game

Save the picture. The game checks `textures_custom` every 2 seconds, so changes show up while you play.

## Things to know

- **`textures_custom` comes first.** It's used before `pairs.txt`, the port's own UI pictures and the GLOS69 pack.
- **One ID is one texture.** The same character can have different textures in different places. For example, Boromir as a player (24F5177B, with his shield on the sheet) and as a companion (7AF3913B) each get their own picture.
- **Some textures come in several sizes**, for distance or for other levels. Each size has its own ID, so dump and replace each one.
- **The heroes' light layers** (93BF9CC5 Aragorn, 39BF9CC5 Legolas, 90BF9CC5 Gimli, 80BF9CC5 Isildur) are white, and their transparency is the shine. On the character select wheel each hero now gets his own instead of the chosen hero's; an extra hero gets none. In levels they are drawn as in the original game. You can replace them by ID.
- **Updates leave it alone.** `textures_custom` is never part of a release, so updating the game won't overwrite it. Sharing a texture pack is just sharing the folder.
- **Two pictures for the same ID or name:** the first by name is used.
- **Button prompts** aren't textures. The port draws them itself.

## What the game does on its own

- The **GLOS69 pack** works as before. Put it in `GLOS69` and the launcher prepares it once.
- Where a GLOS69 picture's transparency doesn't match the game's texture, the game's transparency is applied, so the picture is used instead of being left out.
- Fixes like these are made once and kept in `textures_ultra/alpha_cache` and `textures_ultra/custom_cache`. They're safe to delete, and will be made again.

## Advanced

| Setting (environment variable) | Effect |
|---|---|
| `RECOMP_TEX_DUMP=<folder>` | Dump into another folder instead of `textures_dump` |
| `RECOMP_TEX_DUMP_BMP=1` | Dump as BMP instead of PNG |
| `RECOMP_TEX_DUMP_FLAT=1` | Dump everything into one folder (no folder per screen) |
| `RECOMP_ULTRA_LOG=1` | Log which picture each texture gets (`[ULTRA]` lines in `twotowers_log.txt`) |
| `RECOMP_ULTRA_CUSTOM_NOWATCH=1` | Look at `textures_custom` only at start-up |
| `RECOMP_ULTRA_CUSTOM_OFF=1` | Ignore `textures_custom` |
| `RECOMP_ULTRA_ALPHA_OLD=1` | No automatic transparency (as in 2.0.4) |
| `RECOMP_SHEET_OLD=1` | The heroes' light layers as the original game draws them on the wheel |
