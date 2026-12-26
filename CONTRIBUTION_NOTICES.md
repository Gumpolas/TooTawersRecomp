# The128ReBits — R8 contribution: license and attribution

Copyright (c) 2026 The128ReBits.

The code changes, language tools, tests and documentation authored by The128ReBits and supplied in this contribution are made available under the MIT License in `LICENSE-The128ReBits.txt`.

This permits use, modification, integration, redistribution and commercial use, subject to that license, including retention of its copyright and permission notices in copies or substantial portions. This is a contribution under license, not an assignment of ownership of the original port or third-party works.

## Scope and existing notices

- Original port: Gumpolas and The Two Towers Recompiled contributors. Its existing MIT notice and license remain in place.
- xboxrecomp: sp00nz and its contributors, under its existing licenses. The existing MIT and xemu-derived LGPL-2.1-or-later components retain their own notices and terms.
- Original game data and mechanically translated game code are not licensed by this notice. No game data is supplied here.
- The GLOS69 texture pack is not included and is not licensed by this contribution notice. Nor does this notice license the separate installer, Bink tools, DLSS addon/configurator or third-party graphics components that are not supplied here.
- Claude is identified in the existing commit messages as technical assistance/co-authorship. The128ReBits directs the mod project; this does not attribute the original game's models, animations, audio or the original port to The128ReBits or an AI tool.

## Project credit request

Please credit **The128ReBits** for the contributions actually integrated: the six added playable characters and character/combat/progression changes, language integration and tools, runtime changes, and the separately identified post-R8 save migration fix, as applicable. Keep the original port and other contributors credited for their own work.

As discussed in issue #8, the requested project acknowledgments are in README, CHANGES and game credits, with a link to https://github.com/The128ReBits and a reference to the original contribution. These project acknowledgments are a request alongside the MIT license, not additional restrictions on its permissions. Gumpolas' adaptation and integration work should also be credited accurately.

Original project: https://github.com/Gumpolas/TooTawersRecomp

Public collaboration thread: https://github.com/Gumpolas/TooTawersRecomp/issues/8

## Source and review status

The contribution starts from tag 1.9.4, commit `6c091d99150075139885265e3cf2ff9ec54277f6`. R8 game changes, language tools and the later save fix are separate commits. The final documentation-only commit records this licensing decision and attribution.

The supplied build/test reports describe the author's recorded results. This licensing preparation did not rebuild the game or rerun the 31 character tests. This exact build still needs the gameplay checks identified in the delivery notes, including co-op/Versus adaptation. Integration into a released upstream version has not been announced or assumed.

## Later contribution: Survival, Conquest, lighting and disc languages (base: 2.0.5, commit `abf8ecc`)

The same MIT terms (`LICENSE-The128ReBits.txt`) cover what The128ReBits wrote for this contribution: the `versus_*.inc` files and their hooks, `dlss5.inc`, the guard add-on's source and the author's own shaders in `twotowers/lighting/`, the disc tools in `twotowers/tools/regions/` and the documentation.

- The third-party shaders in `twotowers/lighting/` keep their own licenses (MIT, CC0, BSD); the texts are in `twotowers/lighting/licenses/`. The ReShade program itself is not in the repository.
- `versus_zona_data.h` and the tables in the `.inc` files are measurements (coordinates, sizes, hashes, state numbers) made by The128ReBits for the mod. They hold no models, textures, sounds or text of the game.
- The bosses can also use an optional folder of edited animations, `jefes_anim`. It derives from the game's own clips, so it is **not** part of this contribution; without it the bosses use the game's animations.
- `ttfmv.cs` reads the PS2 films from the user's own disc and uses no RAD software. No game data is supplied.
- Claude is again identified in the commits as technical assistance.
