# The Two Towers Recompiled v2.0.5

A native PC port of *The Lord of the Rings: The Two Towers* (Xbox, USA, 2002), made by static recompilation. It needs your own copy of the game, either the disc image (ISO) or an extracted folder. No game data is included.

> ⚠ **Work in progress.** The game is fully playable, but not everything works perfectly yet. It is recommended to play the game at no more than 1000 fps. Co-op and Versus are in beta (see [COOP.md](COOP.md) for how these modes work). See known issues at the bottom.

## Downloads

| File | For |
|---|---|
| `TwoTowers-Recompiled-v2.0.5-win64.zip` | Windows 7 SP1, 8.1, 10, 11 (64-bit) |
| `TwoTowers-Recompiled-v2.0.5-linux-x86_64.tar.gz` | 64-bit Linux, glibc 2.27 or newer |
| `TwoTowers-Recompiled-v2.0.5-x86_64.AppImage` | 64-bit Linux, glibc 2.27 or newer, one file |
| `TwoTowers-Recompiled-v2.0.5-macos-universal.dmg` | macOS 10.15 or newer: Apple silicon (native) and Intel Macs, one download |
| `TwoTowers-Recompiled-Android-v1.0-arm64.apk` | Android 8.0 or newer, 64-bit |
| `TwoTowers-Recompiled-v2.0.5-source.zip` | Source code |

**Ultra textures, GameCube pack:** download the GameCube high-resolution texture pack (`GLOS69`) separately from its author. It is not part of this release.
https://www.moddb.com/mods/the-two-towers-textures-4k-ai-remaster/addons/the-two-towers-textures-4k-ai-remaster-575gb-version-native


Updating from 2.0.4 or earlier: unpack over your old folder, or into a new one and copy your `game_files` and `saves` folders. Your saves, settings and achievements carry over.


## What the port adds

- **Runs natively** on Windows, Linux, macOS (Apple silicon and Intel) and Android, from your own disc.
- **Languages** *(new)*: 38 languages besides English for every text in the game, subtitles included, plus the launcher and the F10 menu.
- **Resolution and widescreen**: internal resolution 1x–12x, 4:3 to 32:9 with the HUD at the screen's edges, widescreen cutscenes, menus that fill the screen.
- **Picture**: Direct3D 11, Vulkan (DXVK), OpenGL, or OpenGL ES on Android; MSAA and FXAA, anisotropic filtering, brightness, sharpening and color.
- **Ultra textures**: sharper menus, text and HUD, and every texture with the GameCube pack.
- **Frame rate**: 30 fps as on the Xbox, or 60, 75, 90, 100, 120, 144, 165, 200, 240, 300 or unlocked (experimental).
- **Keyboard and mouse**: every action rebindable, a Walk key, a mouse pointer in every menu, mouse aiming and mouse steering.
- **Controllers**: Xbox, PlayStation, Switch Pro and others with rumble, wired or Bluetooth on Android too, plus touch controls on Android; prompts that match what you play with.
- **Menus**: Display and Controls options pages in game, the F10 settings panel, an Exit item.
- **Couch co-op** *(beta)*: two to four players on one PC, each with their own hero, controller, weapons, health, ammo, combos, experience and upgrades. With thanks in part to [Volverine-Dude](https://github.com/Volverine-Dude); see [COOP.md](COOP.md).
- **Versus** *(alpha)*: one on one, Team Deathmatch (two against two) and Free-for-all for up to four players, on every level, with any hero, enemies in some arenas, and Troll Battle for up to four; see [COOP.md](COOP.md). More modes, characters and maps to come in future updates.
- **Achievements**: earned as you play, listed on the F10 panel's Achievements page.
- **Mods**: the ECTS 2002 demo's HUD, orange health pickups, and seven new playable heroes (more in Versus).
- **Difficulties**: New difficulty (impossible difficulty) added to the game.

## What's new in 2.0.5

**Android 1.0**
- The game now runs on Android phones and tablets (Android 8.0 or newer, 64-bit), and scales to any screen size.
- Touch controls, hidden automatically when a controller is in use, with adjustable size and opacity.
- Up to four controllers, wired or Bluetooth, for four-player co-op and Versus, with rumble.
- Its own launcher before the game: mods, language, frame rate, button prompts, textures, graphics and controls.
- The F10 settings panel with an Android page: quality presets (Performance, Balanced, Quality), touch controls and a "fast cores only" option.
- All the mods, Ultra textures (GLOS69 and custom) and unlocked frame rates.
- Installs from your disc image (.iso) or from the `game_files` folder of a PC install, copied to the phone with a USB cable. See the Android section at the bottom.

**macOS**
- Runs natively on Apple silicon, no Rosetta needed. One download for Apple silicon and Intel Macs.
- Ultra textures (the GameCube pack and custom textures) now work on the Mac.
- The \` key (under Esc) opens the F10 settings panel.
- `TwoTowers.command` installs the game from your disc image and shows the launcher in normal macOS windows, like the Linux version.
- Comes as a disk image (.dmg) with its own SDL2, so it starts without Homebrew. See the macOS section at the bottom.

**Windows 7 (64-bit) and older PCs**
- Sound fixes: sound now works on Windows 7.
- DirectX 10 video card improvements (like the GeForce 9 series): menus are fast again and there is far less stutter when new effects first show up.
- Smoother on Windows 7 graphics drivers: more draws are joined together.
- Smoother on two-core CPUs.

**Other fixes**
- Darker characters such as Sauron and the Uruk-hai Archer no longer turn black in shadows with Ultra textures (custom).
- A character's own shine texture is no longer used on other characters that look similar.
- The launcher's Graphics settings and Controls windows can be resized, minimized and maximized, and scroll, so they fit small screens like 1024×768 and 720p.

## Tested (2.0.5)
- Windows 7: Core 2 Duo E8400 with a GeForce 9300 GE and 4 GB of RAM, and Core 2 Quad Q6600 with a Radeon HD 7700 and 6 GB of RAM.
- Windows 11.
- macOS: MacBook Air M1 (native, and the Intel version through Rosetta 2).
- Android: Moto G Play (2022), 30–45 fps on average at 1x resolution with the Performance preset; four controllers, with rumble.
- Not tested: an Intel Mac.

## What's new in 2.0.4

**Versus improvements** (with thanks to [The128ReBits](https://github.com/The128ReBits), PR #25)
- New Versus menu with improved character and map selection. Includes four new Versus characters such as the Uruk and Rohan Archer's, and also the Rohan Warrior and the Uruk-Hai.
- Hero's Vs. Villain's mode. 
- Damage counters in Versus mode
- Camera improvements
- Spawn improvements
- New end of match screen: Rematch, Swap sides or Change heroes
- Improved CPU bots: they move around and attack more often
- The stab/finishing move only works on players who have been downed; player 3 and 4 stab guard improvements
- Versus text in German, Italian and French

**Co-op**
- Sharku/Warg boss can now attack every player and not just player 1
- Cut scene improvements for extra hero's 
- Players 3 and 4's Perfect meter texture improvements

**Texture Improvements** (idea and credit to [markaddo-stack](https://github.com/markaddo-stack))
- New `textures_custom` folder: replace any texture in the game
- A folder for every character, level and menu screen, listing its texture IDs
- Texture dumping to find any texture's ID
- Custom textures keep the game's lighting and shine
- The texture setting is now three: High resolution menu text, Ultra textures (GLOS69) and Ultra textures (custom)
- No more white shine blobs on the character select wheel
- Every character can have its own shine texture, and the extra heroes come with one

**Menus**
- Frame rate choices in Display options match the F10 menu
- Smoother mouse sensitivity slider
- Impossible difficulty can no longer turns itself on when hovering over it
- Faster Versus menu

**Other fixes**
- Impossible Difficulty: Players now go down with three hits instead of 2. 

## Known issues (2.0.4)
- Versus: the maps were not made for these modes, so a player's start can sometimes land inside a wall or other scenery. Restart the round if it happens.

## What 2.0.3 added

**Co-op fixes:**
- Memory improvements: increased the game's memory to make room for all the 3-4 player co-op systems.
- Fixes an issue in Fangorn Forest where the cutscene after breaking the first log could play twice if you died before the next checkpoint.
- Fixes an issue in 3-4 player co-op where a cutscene could end with the black bars still up and nobody able to move (seen at the start of Fangorn Forest).
- Cheats now work in co-op.

**Versus fixes:**
- Interactable objects around the maps have sounds (like breaking the water barrels).
- Music is applied to the Deeping Wall level.
- A player no longer dies a second time right as the next round starts.
- Players 3 and 4 now go through the gates with everyone else instead of being left behind.

**Menus and controls:**
- Cheats can be entered with keyboard and mouse.
- Hovering with the mouse on the main menu and the save list is instant.
- The Secret Codes ring on the mission select is easier to hover over with the mouse and less likely to jump back to the Orthanc mission.

Includes every 2.0.2 hotfix.

## What 2.0.2 added

- **Character shadows fix.** Fixed missing triangles in character shadows, which left gaps and broken pieces in the shadows of heroes and enemies, most visible while moving.
- **Higher resolution text now stays on all menus, including the newer co-op options.** With Ultra textures on, menu text, the Co-op and Versus text on the main menu and the names on the character wheel no longer drop back to lower resolution letters after leaving a game, or while scrolling through the character wheel. Also accounts for every language, Old English and its runes included.

## What 2.0.1 added

### Co-op for up to four players
- **Every player is a full hero:** each of the four has his own hero with that hero's own weapons and ranged weapon, moves, combos and combo names, health, ammo, Perfect meter, upgrades, experience and levels. What each player earns goes to his own results and upgrade screens and into the save, so his unlocked combos and upgrades carry on to the next level.
- **Every player's own HUD:** health, experience, Perfect meter and markers for players 3 and 4 too, with the Fair / Good / Excellent / Perfect rating and special move names on each player's side of the screen (players 1 and 3 on the left, players 2 and 4 on the right).
- **Each player's device:** P1 Device to P4 Device (the keyboard and mouse, or a controller). In play each hero answers only to his own device; 
- **Each player's controls and rumble:** players 3 and 4 have their own controller layouts, and their controllers vibrate.
- **Weathertop:** every player has a torch for the fire, so all of them can fight the Nazgul.
- **The story's levels stay open once the game is finished** (completing the Hornburg Courtyard counts). Credit to [Volverine-Dude](https://github.com/Volverine-Dude) (PR #18). 

### Versus for up to four players
- **Team Deathmatch:** players 1 and 3 against players 2 and 4.
- **Free-for-all:** three or four players, each for himself (Player 4 Plays: Yes / No).
- **Troll Battle for up to four:** Player 3 Plays and Player 4 Plays. Players 1 and 3 are the black cave troll, players 2 and 4 the grey one.
- **The match's board:** hold F7 (player 1) for the round, the rounds left, and each player's rounds, kills and deaths.
- **Results for every mode:** every player's rounds, kills, deaths, kills per death and most kills, for Team Deathmatch, Free-for-all and Troll Battle.
- **A fallen player stays down** with his death animation until the next round, then gets up.
- **Health pickups:** About 3 to 5 for each map, can only be picked up when damaged.
- **Kicks off ledges count:** a player kicked off a ledge or off the map is out, a kill for the kicker. Walking or falling off on your own just puts you back on the ground.
- **No leash:** every player can go anywhere on the map.

### Achievements
- **Free-for-all:** win a match; win 5 matches; win a match as player 1, 2, 3 and 4.
- **Team Deathmatch:** win a match; win 5 matches; win as the orange team (players 1 and 3) and as the red team (players 2 and 4); win a match as player 1, 2, 3 and 4.
- **Troll Battle:** win with four trolls.
- **Co-op:** win a level with three players and with four, 5 different levels with three or four, the Tower of Orthanc with four.

### Linux Fixes
- **The dedicated graphics card, however the game is started:** with NVIDIA's driver the NVIDIA card is used/selected first; on a PC with a second AMD card beside built-in graphics, the AMD card is used/selected first. `TT_NO_PRIME=1` leaves it to the system.
- **MSAA with fog and snow:** the Gates of Moria's fog and snow show with MSAA enabled.
- **The F5 launcher:** F5 on the main menu opens the launcher (mods, language, settings), and Play starts the same build again (It could switch to previous settings before) with the new settings, mods included.

### Other Fixes 
- **Launcher settings apply from the first start**, on a fresh install (Windows and Linux). Graphics settings set in the launcher now stay applied upon first launching the game. 
- **The game closes completely** when you quit the game or it is shut down, no process is left running in the background.

## Tested (2.0.1)
- Linux: playtests of co-op with four players and Versus with four players. Versus bot runs of Team Deathmatch, Free-for-all and Troll Battle with four players; co-op runs with three and four players (the character wheel, Load Game, the opening scenes, Weathertop, the Tower of Orthanc, players 3 and 4's attacks, bows, combos and rating words).
- Windows: playtests of co-op with four players and Versus with four players. Versus bot runs of Team Deathmatch, Free-for-all and Troll Battle with four players; co-op runs with three and four players (the character wheel, Load Game, the opening scenes, Weathertop, the Tower of Orthanc, players 3 and 4's attacks, bows, combos and rating words).
- Windows and Linux builds compile.
- Not tested: the macOS build on a Mac.

## Known issues (2.0.1)
- Some players' starts in a four-player versus match can spawn close together.

## What 2.0.0 added

### Co-op, by [Volverine-Dude](https://github.com/Volverine-Dude) (PRs #16 and #17)
Thank you!
- **Player 2's own character:** his own stats, damage and turning, his own combo meter and Perfect; his health upgrades, sword segments and upgraded arrows count. His heavy blows break shields.
- **Player 2's aim:** his lock holds and no longer blinks, he turns to it while aiming, and he can lock the **cave troll**.
- **Enemies** share their attention between both players. The extra enemy copies on some levels stay asleep until their originals come, and their blows spare the villagers (Plains of Rohan).
- **Expert** in co-op.
- **P2 Bot: Off or On** (When Idle is gone; it cut in on a controller). A gentle stick push counts as player 2 playing.
- **Show Upgrades Player 2** on the pause menu. Player 2's controller works on both upgrade pages, his shop and his stats screen after a level, and his Start pauses the game.
- **Button prompts** follow whichever controller was used last, on any port.
- Gimli as player 2 holds his throwing axe in his left hand while aiming; player 2 is hidden at a cutscene's very start.
- Fixes: the Weathertop freeze, the cutscenes' casts, the max health's scaling.

### Languages
- **Welsh** (Cymraeg), **Old English** (Ænglisc), **Old English in the Anglo-Saxon runes**, **Old Norse** (Norrœnt mál) and **Latin** (Latina): 38 languages besides English.
- Every language: the Versus and co-op menus, the notes, the ECTS HUD's labels and the achievements are translated, and so is the launcher.
- **Ultra textures:** every language's text is upscaled, all session long. It used to go blurry later in a session, or stay blurry in a language first played before the pack was made ready.

### Launcher (Linux and macOS)
- **F5 on the main menu** opens the launcher (mods, language, settings): on Linux the AppImage and `TwoTowers.sh` go straight to the game, so the mods were out of reach. (Windows has its own launcher, which starts the game.)
- **Linux launcher window** (zenity or kdialog, else the terminal menu): `TwoTowers.sh --launcher`, the AppImage with `--launcher`, or the menu entry's right-click **Launcher** action. It also opens once after the first install.

### Versus
- **Westfold is a Versus arena:** the whole map to fight over, with random starts, some of its orcs and Uruk-hai about, their own sounds and the level's own music, and the health and ammo pickups.
- **Exploding bomb stacks and carts on Westfold:** a few of them (not every one the level has), set off by either player with a blow or a shot (aim at one and the bow locks onto it). The blast hurts whoever stands near, the enemies too, and sets off the ones beside it. A blast you set off that catches the other player counts as your hit.
- **Plains of Rohan:** the players are drawn at their starts (their markers showed, but not them).
- **The Ent** now hurts the enemies on the Versus maps, light and heavy blows too, and breaks their shields; the enemies he fells fall and die as by any other blow (his blows hit nothing before).
- **Enemy sounds in Versus:** their grunts, cries, blows and deaths, and the sound of being hit, play as in the campaign (they were silent).
- **Orthanc Summit:** players no longer get stuck running on the spot at their starts (it happened after playing another arena first; only restarting the game cleared it). A player pushing the stick who still cannot move for 2.5 s is released, and put back on his last safe ground if need be.

### Other
- **Load Game with no saves:** Enter on "No saved games" takes you back to the main menu (it kept showing the message again).
- The **level 5 and level 10 achievements** need a real level-up (finishing the prologue earned both).
- **Linux, laptops with an NVIDIA card** beside the built-in graphics: the game runs on the NVIDIA card (it ran slowly on the built-in chip). `TT_NO_PRIME=1` leaves the choice to the system.
- **Linux with an NVIDIA card: no more flickering.** Surfaces flickered grey and broke into flat patches, in the menus and in game and most when paused: the OpenGL renderer kept reading shader settings from graphics memory the NVIDIA driver had already handed back. Also: the characters' shadows repaired as on Windows, and graphics driver errors, if any, written to the log.
- **Linux: no more stutter every second** with the keyboard's button prompts (a search for the hints' words ran on the game's own thread).
- **Linux: the More page's Colour grading, Grading amount, Movie sharpness and Distant texture detail** now work (they did only on Windows).
- 2.0.0 Credits music: 2.00 adds the ability for new music to be added to the games credits. for copyright reasons, the new credits songs are not included in this release. There is a new music folder added in the 2.0.0 release where two extra .wav files can be added, so the credits don't just loop one song ("Concerning Hobbits"). The two files must be named credits2.wav and credits3.wav, in lowercase (Linux and macOS go by case), as 16-bit PCM .wav. They are designed to work best with two songs composed by Howard Shore:

credits2.wav: "The Road Goes Ever On..., Pt. 2 / In Dreams" (feat. Edward Ross), the last 3 minutes 11 seconds (skipping the first 30 seconds)
credits3.wav: "Rivendell", the first 1 minute 45 seconds

For copyright reasons, these songs are not included with 2.0.0 or any earlier or later release. For the intended experience, buy your own copies of the two songs (or the soundtrack albums they’re on) and edit them yourself into credits2.wav and credits3.wav, for your own use. Without them, the original credits song plays and loops as it normally does.


## Tested (2.0.0)
- Linux: Versus bot runs on Westfold (the arena, the bomb stacks by blows and shots from both players), the Plains of Rohan and the Orthanc Summit (Restart Match); co-op bot runs on Balin's Tomb and the Plains of Rohan; the F5 launcher and the Linux launcher window; every language's upscaled fonts at the main menu.
- Windows: the co-op changes were tested by their author with bots.
- Windows, Linux and macOS builds compile.
- Not tested: co-op with two real controllers; the macOS build on a Mac; both co-op players as Gimli.

## Known issues (2.0.0)
- Co-op is still in **beta**. Player 2 has no death animation when he goes down last; levels with extra enemy copies are harder.
- In Versus, an enemy that fells a player gives the round to the other player.
- In Versus, a player can still show without his body for about a second as a round starts.
- Frame rates above 30 are experimental. Use 30 if something seems off, and please report it.

## What 1.9.9 added

### The128ReBits' improvements
Made possible by [The128ReBits](https://github.com/The128ReBits).
- **More versus exclusive heroes:** the **Elven Warrior**, the **Uruk Captain** the **Cave Troll**, the **Ent** and **Saruman**, each with his own moves and weapons.
- **Animation improvements** for all the extra heroes. 

### Versus: new heroes and a new mode
- **New Versus heroes:** **Saruman** (his own staff casts), the **Ent** (Treebeard from Fangorn Forest: his walk, his blows, thrown rocks and sounds), the **Elven Warrior**, the **Uruk Captain**.
- **Troll Battle** (Mode: on the Versus menu): cave troll against cave troll in Balin's Tomb or Amon Hen, with twice the health, thrown logs, its own end picture, its own sounds for FIGHT and the match's end, its own results table and kept records.
- **Both players may pick the same hero** in Deathmatch.
- **Enemies in the arenas:** a few of the level's own orcs and Uruk-hai on **Amon Hen**, **Fangorn Forest**, the **Plains of Rohan**, the **Breached Wall** and the **Hornburg Courtyard**, spread over the map. They attack both players with their own sounds and hit as hard as a player does. 
- **Random starts:** each match begins somewhere else on the map, and later rounds go on where the players stand. Starts are always on the map's ground (Balin's Tomb: its hall floor, no ledges).
- **Explore the whole map:** the levels' parts are joined (Amon Hen from the start to Lurtz's ruins), every part is drawn, and the map's edges hold both players. The props keep their collision and still break.
- **The camera** keeps both players in view by the map's walls, and stands further back when the Ent or a troll is fighting.
- **Hits from any side:** blows land on a hero's side or back, and on the trolls' and the Ent's bulk.
- A horn at the end of each round and **a random level's music** each match (arenas with enemies keep their own).
- **Mount Doom** in Versus: the whole arena is playable for both players, over the lava and on its far side, with its music.
- **Restart Match** and **Restart Round** in the pause menu (Back / Y, or a click on the note at the top): either starts again from a new random spot; Restart Round keeps the score.
- The enemies' blows don't count before a round begins (the countdown and between rounds).
- The round's ammo and health pickups lie on the ground, where both players can take them.
- **Plains of Rohan:** starts on the open field, and both players are always shown.
- **Hornburg Courtyard:** the camera no longer zooms in by the west wall and stays zoomed (the level's own close view took over), and the players can't walk out through the yard's wall.
- The Versus bot rests after landing a hit (it could keep player 1 down in Troll Battle).


### Achievements
- **25 new achievements for Versus:** Troll Battle (win 3 or 10 matches, a flawless match, a 400 smash, 25,000 damage, a round under 20 seconds, 25 logs or rocks landed), the arenas' enemies (slay 25 and 150, win on all five enemy arenas), win 3 matches as each of the newer heroes (Saruman, the Ent, the Uruk Captain, the Elven Warrior, Lurtz, Sauron, Gandalf, Elrond, Boromir, Frodo, the Berserker), the Ent's rocks and a mirror match.
- **The note says why:** an achievement's note now shows what it was for, so there is no need to open F10 each time.

### Co-op Fixes
- **Player 2's bow** (or his own ranged weapon) shows for every hero.
- **Player 2's Perfect glow** shows on his gauge, as player 1's does.
- Player 2's weapons are drawn again after he respawns.
- Player 2 can kick the ladders down again beside a different player 1 hero.
- Player 2's special move names on his side, his own rumble on the second controller.
- The heroes take more hits in co-op (125% health).
- Player 2's arrows and blows hit the **Watcher in the Water**.
- Player 2 picks up the level's own arrows and health (the arrows by Balin's Tomb's cave troll), not only the enemies' drops.
- **No leash:** player 2 can roam the level on his own; when the two are far apart the camera goes over to player 1.
- **P2 Teleport on/off from the pause menu:** a note at the top while paused; Y (the I key) or a click on it switches it, without going to the settings.
- A stuck player 2 is moved beside player 1 only with P2 Teleport on.
- **Player 2 breaks what player 1 can:** boxes, Fangorn Forest's log, the Breached Wall's catapult, and the enemies' shields with heavy attacks.
- The Breached Wall's catapult bar is drawn whole under player 2's health bar (half of it was on top of his bar).

### Other Fixes
- **Linux, PlayStation 3 controller:** a DualShock 3 is read through the system's own driver. It was found and named but sent no input on some systems (issue #14).
- Versus starts no longer leave the screen black (Fangorn Forest, the Gates of Moria).
- A player stuck by a wall after a round can step back out.
- New Game: Easy, Normal, Expert and Impossible can be clicked with the mouse.
- The Walk key works for both players in co-op and Versus.
- Lurtz and the Uruk Captain fall onto the ground (their falls no longer float), and Lurtz's hit no longer lifts him.
- The Uruk extra hero is renamed to "Berserker"

### Linux AppImage
- `TwoTowers-Recompiled-v1.9.9-x86_64.AppImage`: one file with SDL2 inside (used when your system has none). Make it executable (`chmod +x`, or Properties > Permissions) and run it; the first time it asks for your disc image.
- The game's folder (settings, saves, log, game files) is `TwoTowers-Recompiled` beside the AppImage, or `~/.local/share/TwoTowers-Recompiled` when that can't be written. A newer AppImage updates the program there and keeps your saves and settings.

## Tested (1.9.9)
- Linux (OpenGL): Versus bot runs on Amon Hen, Fangorn Forest, the Plains of Rohan, the Breached Wall, the Hornburg Courtyard, Balin's Tomb and the Gates of Moria (random starts, enemies fighting both players, the Ent felling orcs); co-op runs in Fangorn Forest (player 2's respawn, his Perfect glow).
- Windows: played by hand on the developer's PC through the 1.9.9 test builds.
- Windows, Linux and macOS builds compile.
- Not tested: the macOS build on a Mac; the PlayStation 3 controller fix on the reporter's Linux system; the trolls breaking props.

## Known issues (1.9.9)
- Co-op is not fully playable with the extra heroes mod. It is recommended to play co op with only the four main heroes. The extra characters are playable, but they do not show up in cut scenes properly yet. Even with player 1 as a main hero and player 2 as an extra hero, the in game cut scenes don't show the proper animations for both hero's. Some HUD elements might not show correctly with the extra heros as well (Sauron as player 2 shows his ammo hud for both players)
- Singleplayer/Co-op: Singleplayer is entirely unaffected by co op or versus mode except for the co op setting for double pickups. If the setting is enabled in the co op setting, it also applies in singleplayer. It is recommended to disable the setting while playing the base game, unless you prefer to have more health pickups. 
- macOS (OpenGL) is still experimental
- Versus spawns are made random for each map, but sometimes a player can still get stuck in a spawn. A "reset game/round" setting has been added to the pause menu for when this occurs. It resets the entire match or the specific round while also putting both players in different spawns/locations.
- Enemies/random NPC's around versus maps don't respawn entirely if a match is reset. If they were killed off during one of the rounds, they will stay that way until returning to the main menu and starting the match again. 


Known issues

    - Visual bugs: Some visual bugs with lighting may occur. With the extra heros mod enabled, replaying the second level can sometimes show an odd texture covering the top of the upgrades screen after completing the level. This can be fixed temporarily by turning the mod off.
        - Vulkan: If you get any black screens when using the Vulkan rendering option, switch back to DX11. Also make sure that the dxvk folder is in the same folder as the games executable.
    - Extra Heroes: Kicking animations and their range during the Deepening level can be off. Kicking works fine against enemies, but some of the new characters have to be angled to the side to kick down the ladders. Again kicking works fine against enemies but not the ladders during this level. NPC's like Sauron, Frodo, and Lurtz can kick them just fine, but Elrond, Boromir, the Uruk and Gandalf may have some trouble and need to be angled to the side.
    - Extra heroes: Sauron and Lurtz are too tall for the end-of-level upgrade screen and are cut off.
    - Extra heroes: Currently the models used for the upgrade menu in the in game pause menu show up mangled. The models in the actual upgrade screen after a level is completed appear normal and play their animations.
    - Co-op is in beta: play the levels with Camera Zoom on Normal or Wide. 
    - Widescreen is experimental: a few full-screen effects may not line up at the edges.
     - Chinese, Japanese and Korean use about 5–6 MB more of the game's memory for their letters; the largest levels load, but report anything that fails to load in those languages.
     - The "Loading..." picture and other text drawn into pictures stay English.
     - Versus: Most of the bigger maps in Versus mode can end up being cut off or not render properly after a certain point. It's recommended to keep fights in the playable area until the rest of the map can be used for future game modes.
     - FMV's can sometimes appear slow after alt-tabbing out of the game then back in. A temporary fix for this is to open the f10 menu or press start + back on controller and change the display from borderless to fullscreen and back, or vice versa.
     - Versus/co op black screen: If you ever experience a black screen when clicking on co op from the main menu or starting a game in versus mode, wait a few seconds and then press select on keyboard/A on controller, then wait another second and press select or A again, and it will load you into the versus map. Press it too fast/soon and it will load the first level and its cutscene and you won't be able to skip it, so be careful. Once loaded into a versus game, backing out to the versus menu will not cause this problem to happen again when pressing "start".


Bug reports are welcome, especially for Mac and Linux users. Please include twotowers_log.txt, which is next to the game.

Screenshots and Gameplay:

<img width="3840" height="2160" alt="New folder (14) Screenshot 2026 10 24 - 02 00 33 07" src="https://github.com/user-attachments/assets/35a356e3-651a-4a39-8d08-a72952829d13" />


<img width="3840" height="2160" alt="Screenshot 2026-10-16 11-55-43" src="https://github.com/user-attachments/assets/5c4c73fe-d546-4551-bac5-64c1f05abbdd" />



<img width="3840" height="2160" alt="Screenshot 2026-10-16 11-56-39" src="https://github.com/user-attachments/assets/d4c031fa-852d-4448-95fd-0143d080b8d5" />


<img width="3840" height="2160" alt="Screenshot 2026-10-16 11-56-43" src="https://github.com/user-attachments/assets/882c535a-8f86-4078-a121-a02b1fd3760e" />

<img width="3840" height="2160" alt="Screenshot 2026-10-16 11-56-56" src="https://github.com/user-attachments/assets/b96fb9ba-cd0e-4372-a379-3bebd560968e" />



https://github.com/user-attachments/assets/5f94968f-4495-4255-bf60-1e4cf17cf93e




https://github.com/user-attachments/assets/449a0282-e7a1-411b-b408-3d6efe263bc8









https://github.com/user-attachments/assets/ac6a6be2-0a31-4150-a950-2fe51930cd3e




https://github.com/user-attachments/assets/b3eb1f43-a06b-4e18-8734-1e3cc1443df6




https://github.com/user-attachments/assets/00546d04-6453-4923-9260-b53e81e554df


https://github.com/user-attachments/assets/5fd31b9a-4d86-4f92-b8f9-b0e9238b8d4b




<img width="3840" height="2160" alt="image" src="https://github.com/user-attachments/assets/1b11ae21-d9d8-495d-a56b-872ac8aaf93b" />


<img width="1920" height="1080" alt="New folder (8) Screenshot 2026 10 16 - 11 50 36 24" src="https://github.com/user-attachments/assets/cd27127e-3580-4620-928b-2710676de681" />

<img width="1920" height="1080" alt="New folder (8) Screenshot 2026 10 16 - 12 16 28 12" src="https://github.com/user-attachments/assets/5e621dc1-031b-4191-b3af-47542d20ac47" />

<img width="4608" height="1296" alt="Untitled3" src="https://github.com/user-attachments/assets/c9254d2a-92aa-44ca-8b0d-40faea7f567a" />

<img width="4608" height="1408" alt="Untitle33d" src="https://github.com/user-attachments/assets/e4df0b16-506f-488c-ad76-4aafbfaf8b5f" />


<img width="3840" height="2160" alt="Screenshot 2026-10-16 12-00-37" src="https://github.com/user-attachments/assets/11b96e05-570a-4d35-ad20-39f3a484b7af" />

## Linux: AppImage and PlayStation 3 controller
If clicking the AppImage does nothing, start it from a terminal in the folder it is located in:

```
chmod +x TwoTowers-Recompiled-v2.0.5-x86_64.AppImage
./TwoTowers-Recompiled-v2.0.5-x86_64.AppImage
```

If that fails with an error about FUSE or libfuse.so.2, either install libfuse2 or skip FUSE entirely:
```
sh ./TwoTowers-Recompiled-v2.0.5-x86_64.AppImage --appimage-extract-and-run
```
The libfuse2 package is called libfuse2 (or libfuse2t64) on Ubuntu/Mint, fuse-libs on Fedora and fuse2 on Arch. The AppImage keeps the game files, saves and settings in a TwoTowers-Recompiled folder next to it.

To launch the regular Linux version (tar.gz)
```
sh tar xzf TwoTowers-Recompiled-v2.0.5-linux-x86_64.tar.gz 
```
```
cd TwoTowers-Recompiled-v2.0.5-linux-x86_64 
```
```
chmod +x TwoTowers.sh twotowers_recomp twotowers-setup 
```
```
./TwoTowers.sh
```
**PlayStation 3 controller (DualShock 3)**: the game also reads it through the system's joystick device (`/dev/input/js0`), for when it shows up but its buttons do nothing. To set that up and check it:

1. Install the joystick tools: `sudo apt install joystick` (Fedora: `sudo dnf install linuxconsoletools`; Arch: `sudo pacman -S joyutils`).
2. Start the game with the controller already connected and switched on.




## macOS: first start and backup commands

1. Open the `.dmg` and double-click `TwoTowers.command` inside it. It copies the game to `~/Games/TwoTowers-Recompiled` (your home folder's Games folder) and starts it from there; from then on, start the game with `TwoTowers.command` in that folder. You can also drag the folder out of the disk image yourself and start it there.
2. The first time, it asks for your disc image, installs the game files, and shows the launcher.

**Allowing the game to run.** The game is not signed by an Apple developer account, so macOS blocks it the first time. If you see "cannot be opened" or "Apple could not verify", allow it once:

1. Open **System Settings → Privacy & Security**.
2. Scroll down to the message about `TwoTowers.command` and click **Open Anyway**, then confirm.

That is the only one you need to allow: once it runs, it unblocks the rest of the game's programs itself.

**Backup commands.** If double-clicking does nothing, or macOS says you do not have permission to run it, open Terminal and type:

```
cd ~/Games/TwoTowers-Recompiled
```
(change the folder to wherever you put the game, or type `cd ` and drag the folder into Terminal), then:
```
sh TwoTowers.command
```
That starts the game without needing run permission, and fixes the permissions for next time. If it still does not start:
```
xattr -dr com.apple.quarantine .
chmod +x TwoTowers.command twotowers_recomp twotowers-setup
./TwoTowers.command
```
On an Intel Mac, or to use the Intel version on Apple silicon, macOS may ask to install Rosetta 2; you can also install it with `softwareupdate --install-rosetta`.

**Keys on a Mac.** Press the \` key (under Esc) for the F10 settings panel. To get back to the launcher, quit the game and double-click `TwoTowers.command` again (or run `sh TwoTowers.command --launcher`).

## Android: installing the game

The Android version needs the game's disc files, the same as the PC versions. They are not part of the app.

1. Install `TwoTowers-Recompiled-Android-v1.0-arm64.apk` on the phone. Android asks to allow installing apps from your browser or file manager the first time; allow it.
   - The app is not from the Play Store, so Google Play Protect may offer to scan it or say it is blocked. Skip the scan and install it anyway: tap **More details** (or the arrow), then **Install anyway** (or **Install without scanning**).
2. Open the app once, so it makes its folder, then connect the phone to your PC with a USB cable and choose **File transfer** on the phone.
3. Copy the game's files to the phone, one of two ways:
   - **If the game is already installed on your PC:** copy the whole `game_files` folder from your Two Towers Recompiled folder into `Internal storage/Android/data/com.twotowers.recomp/files/`, so that `default.xbe` ends up in `.../files/game_files/`.
   - **Or the disc image:** copy your `.iso` (The Two Towers, USA, Xbox) into `Internal storage/Android/data/com.twotowers.recomp/files/`. The app installs the game from it the next time it opens (a few minutes); you can delete the `.iso` afterwards.
4. Open the app (or tap OK if it is still showing the message). The launcher opens; tap Play.

Your saves stay in the app's folder. Uninstalling the app deletes that folder, saves included, so copy `saves` to your PC first if you want to keep them.

## Building from source

The game's code is not included. You translate it from **your own copy** of the game, then compile it. Nothing leaves your machine.

**You need:** Python 3.10+, CMake 3.20+ and Ninja, plus a compiler for your platform (below).

**1. Translate the game** (every platform). Point it at your extracted disc folder or its `default.xbe`. It checks that the file is the USA retail game and takes a few minutes:

    python generate.py "path/to/extracted/game"

**2. Build for your platform:**

- **Windows**: install [llvm-mingw](https://github.com/mstorsjo/llvm-mingw) and put its `bin` folder on your PATH, then run:

      cmake -S twotowers -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++
      cmake --build build

  This gives you `build/twotowers_recomp.exe` and `build/The Two Towers Recompiled.exe`. Copy both into a folder, together with `SDL2.dll` and the folders from a release download (`dxvk`, `lang`, `textures_ultra`, …).
  *Cross-compiling from Linux or WSL* (how the releases are made): with llvm-mingw on your PATH, configure with
  `-DCMAKE_TOOLCHAIN_FILE=$PWD/xboxrecomp-0.12.0/cmake/mingw-w64-x86_64.cmake` instead of the two compiler options.

- **Linux**: install a compiler and SDL2's development files, e.g. `sudo apt install build-essential cmake ninja-build libsdl2-dev` (on Fedora: `sudo dnf install gcc-c++ cmake ninja-build SDL2-devel`), then run:

      cmake -S twotowers -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
      cmake --build build

  This gives you `build/twotowers_recomp` and `build/twotowers-setup`. Put them in a folder with `twotowers/linux/TwoTowers.sh` and run that.

- **macOS** (Apple silicon or Intel, built for the Mac you build on): install the Xcode command line tools (`xcode-select --install`), then `brew install cmake ninja sdl2 python`. Then run:

      sh twotowers/macos/build-macos.sh

  It builds into `build-macos/TwoTowers-Recompiled`, with SDL2 copied into `lib`. Double-click `TwoTowers.command` there.

**3. Play:** on first start the game asks for your disc image, or copy your extracted game into `game_files` beside the program.

## System requirements

**Minimum**
- Windows: 64-bit Windows 7 SP1 or newer. Linux: 64-bit, glibc 2.27 or newer.
- CPU: dual-core around 3 GHz (Core 2 Duo E8400).
- RAM: 4 GB.
- Graphics: a DirectX 10 card, or OpenGL 3.3 on Linux (GeForce 9300 GE or better).
- macOS: 10.15 or newer, any Apple silicon Mac or an Intel Mac.
- Android: Android 8.0 or newer, 64-bit, OpenGL ES 3.2, 3 GB RAM (Moto G Play 2022).
- Storage: about 300 MB for the game plus about 4.3 GB for the game's files from your disc (more with the Ultra texture packs).

**Recommended**
- Windows 10 or 11, or a current Linux.
- CPU: quad-core (Core 2 Quad Q6600 or newer).
- RAM: 6 GB or more.
- Graphics: a DirectX 11 card with 2 GB of video memory (Radeon HD 7700 or newer); more video memory for Ultra textures and higher resolutions.
- macOS: an Apple silicon Mac (M1 or newer).
- Android: a phone or tablet with 6 GB of RAM or more.
