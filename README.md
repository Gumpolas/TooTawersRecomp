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
- All the mods, Ultra textures (GLOS69 and custom) and unlocked frame rates are supported.
- Installs from your disc image (.iso) or from the `game_files` folder of a PC install, copied to the phone with a USB cable. See the Android section at the bottom.

**macOS**
- Runs natively on Apple silicon, no Rosetta needed. One download for Apple silicon and Intel Macs.
- Ultra textures (the GameCube pack and custom textures) compatibility.
- The \` key (under Esc) opens the F10 settings panel.
- `TwoTowers.command` installs the game from your disc image and shows the launcher in normal macOS windows, like the Linux version.
- Comes as a disk image (.dmg) with its own SDL2, so it starts without Homebrew. See the macOS section at the bottom.

**Windows 7 (64-bit) and older PCs**
- Sound fixes/improvements: sound now works on Windows 7.
- DirectX 10 video card improvements (like the GeForce 9 series):
- Silent crash/startup fixes.

**Other fixes**
- Characters with darker textures (such as Sauron and the Uruk-hai Archer) no longer turn black in shadows with the Ultra textures (custom) setting enabled.
- A character's own shine texture is no longer used on other characters that look similar.
- The launcher's Graphics settings and Controls windows can be resized, minimized and maximized, and scroll, so they can fit lower resolutions like 1024×768 and 720p.

## Tested (2.0.5)
- Windows 7 SP1: Core 2 Duo E8400 with a GeForce 9300 GE and 4 GB of RAM. Core 2 Quad Q6600 with a Radeon HD 7700 and 6 GB of RAM.
- Windows 11.
- Linux Ubuntu.
- macOS: MacBook Air M1 (native, and the Intel version through Rosetta 2).
- Android: Moto G Play (2022), 30–45 fps on average at 1x resolution with the Performance preset. 
- Not tested: an Intel Mac.

## What 2.0.4 added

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



  2.0.0 Credits music: 2.00 added the ability for new music to be played during the credits. for copyright reasons, the new credits songs are not included in this release. There is a new "music" folder added in the 2.0.0 release where two extra .wav files can be added, so the credits don't just loop one song ("Concerning Hobbits"). The two files must be named credits2.wav and credits3.wav, in lowercase (Linux and macOS go by case), as 16-bit PCM .wav. They are designed to work best with two songs composed by Howard Shore:

credits2.wav: "The Road Goes Ever On..., Pt. 2 / In Dreams" (feat. Edward Ross), the last 3 minutes 11 seconds (skipping the first 30 seconds)
credits3.wav: "Rivendell", the first 1 minute 45 seconds

For copyright reasons, these songs are not included with 2.0.0 or any earlier or later release. For the intended experience, buy your own copies of the two songs (or the soundtrack albums they’re on) and edit them yourself into credits2.wav and credits3.wav, for your own use. Without them, the original credits song plays and loops as it normally does.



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
- CPU: dual-core (Core 2 Duo E8400).
- RAM: 2 GB.
- Graphics: a DirectX 10 card with 256 mb video memory., or OpenGL 3.3 on Linux (GeForce 9300 GE or better).
- macOS: 10.15 or newer, any Apple silicon Mac or an Intel Mac.
- Android: Android 8.0 or newer, 64-bit, OpenGL ES 3.2, 3 GB RAM (Moto G Play 2022).
- Storage: about 300 MB for the game plus about 4.3 GB for the game's files from your disc (more with the Ultra texture packs).

**Recommended**
- 64- bit Windows 7 SP1 or newer, 10 or 11, or a current Linux.
- CPU: quad-core (Core 2 Quad Q6600 or newer).
- RAM: 4 GB or more.
- Graphics: a DirectX 11 card with 1 GB of video memory (Radeon HD 5000 series or newer); more video memory for Ultra textures and higher resolutions.
- macOS: an Apple silicon Mac (M1 or newer).
- Android: a phone or tablet with 6 GB of RAM or more.
