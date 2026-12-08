=====================================================================
  textures_custom: your own textures for The Two Towers Recompiled
=====================================================================

This folder is the ONE place for any texture you want to change:
characters, enemies, weapons, menus, the HUD, fonts, the map, the
upgrade and results screens, anything the game draws.

You don't need to touch pairs.txt, the textures_ultra folder or the
GLOS69 folder. Updates never change this folder, so your textures are
safe, and sharing a texture pack is just sharing this folder.

"Ultra textures (custom)" must be ON (the Display settings, the F10
menu, the launcher, or ultra_custom=1 in twotowers_recomp.ini).


---------------------------------------------------------------------
0. THE EASY WAY: A FOLDER PER CHARACTER
---------------------------------------------------------------------

There is a folder here for every character: the heroes, the extra
heroes, every enemy, the bosses, the allies (Orc, Uruk-hai Archer,
Cave Troll (Balin's Tomb), Rohan Warrior, Gandalf ...).

With "Ultra textures (custom)" on, just play. Each time a character
shows up, the game fills in his folder:

  _texture_IDs.txt   every texture he's drawn with: its ID and size
  originals\         the game's own picture of each, named by its ID

To change him:

  1. Open his folder, find the picture in originals.
  2. Copy it into his folder (not into originals), paint it, save it.
     Keep the ID at the start of the name: 24F5177B.png, or
     24F5177B_my_version.png.
  3. That's it. The game picks it up a moment later.

Weapons and shields go in the folder of whoever carries them. A player
playing an extra hero goes in that hero's folder (Gandalf, Sauron ...).
A picture replaces its texture everywhere the game uses it: in the
levels, on the character select wheel, in the upgrade and results
screens. (The folders fill in during play; the menus show the same
characters with the same textures.) The Versus menu's hero and arena
pictures have their own folders in "Versus menu".

The menus fill in folders too, in "Menus": one per screen (Main menu,
Title screen, Options, Map select, Character select, Co-op and Versus
menus, Load and save, Results, Upgrades, Pause menu), each with its
_texture_IDs.txt and originals, the same way: every picture on the
screen, the see-through ones too (frames, outlines, leaves, the map's
icons). A background that moves (a movie) isn't saved.

Each level gets a folder too, in "Levels" (Levels\Amon Hen (13AMON1),
Levels\Fangorn Forest (14FANG2) ...): everything in it that isn't a
character -- the ground, walls, rocks, trees, grass, water, the sky,
fire and other effects -- filled in as you play it. The HUD (health,
ammo, the Perfect meter) goes in Menus\HUD. Something the game redraws
every frame (a reflection, a shadow) isn't saved.

THE GREY PICTURES (LIGHT SHEETS): a grey copy of a hero's skin, mostly
see-through, is his light sheet: the shine. Where it's white and solid
he shines (metal, hair), where it's see-through he doesn't. Only the
game's own heroes have one (Aragorn, Legolas, Gimli, Isildur); everyone
else is drawn with one of theirs, or none, so a sheet can show up in
several folders. _texture_IDs.txt marks them ("light sheet (the
shine): Aragorn's ..."). If you move things around on a hero's skin,
paint his sheet to match (keep it white, paint the shine into its
transparency); a sheet with no solid parts takes his shine away.
Changing one changes everyone drawn with it.

A SHINE OF HIS OWN: any character (heroes, the extra heroes, the people in
the levels) can have a shine of his own: a black and white picture named
after his skin's ID with "_sheet" on the end, for example
Boromir\24F5177B_sheet.png. Black is no shine, white full shine. Each
character folder's originals holds one to start from, <ID>_sheet.png, made
as he is drawn (the heroes' from their own light sheet, everyone else's
from the skin, brighter where it is grey and bright like metal): copy it
out of originals, keep the name, and paint it. It shows wherever that skin
is drawn, in play and on the character select wheel, and nobody else
changes. The game draws most people in the levels with no shine at all;
with a sheet they get one too. The extra heroes come with one made for
them; change or delete it as you like.

Pictures in originals are never used. They are there to start from.
Folders for characters you haven't met yet stay empty until you do. A
character the game hasn't got a name for gets a folder of his own,
named after him, the first time he appears.


---------------------------------------------------------------------
1. QUICK START
---------------------------------------------------------------------

  1. Make a folder called  textures_dump  next to twotowers_recomp.exe.
  2. Play to the screen or level with the texture you want to change.
  3. Close the game. textures_dump now holds the game's textures.
  4. Copy the picture you want into this folder, edit it, save it.
     Keep the ID at the start of its name (see section 2).
  5. Start the game. Your picture is used.
  6. Delete or rename textures_dump when you're done finding textures,
     because the game saves into it every time it's there.


---------------------------------------------------------------------
2. HOW TO NAME YOUR PICTURES
---------------------------------------------------------------------

Every texture in the game has an ID: 8 letters and numbers, like
24F5177B. Name your picture starting with that ID:

    24F5177B.png
    24F5177B_boromir.png
    24F5177B - Boromir with shield.png

Anything after the ID is up to you. The ID replaces exactly that one
texture, wherever it's used.

You can also use GLOS69 pack names (handy for GameCube texture packs):

    tex1_256x256_69e409354e93e563_14.png

That replaces the GLOS69 picture with that name, wherever the game uses
it. This needs the GLOS69 pack installed. If both kinds of name apply
to the same texture, the ID wins.

Subfolders are fine: organize however you like (a folder called
originals is always left out).

    textures_custom\Boromir\24F5177B.png
    textures_custom\Upgrades\...
    textures_custom\My HD pack\...


---------------------------------------------------------------------
3. FINDING IDs: THE TEXTURES_DUMP FOLDER
---------------------------------------------------------------------

While a folder called textures_dump exists next to the game, every
texture the game shows is saved there as a PNG, named by its ID:

    24F5177B_256x256_f0C.png
    (ID)     (size)  (format)

They're sorted into a folder per screen:

    Title screen, Main menu, Options
    Co-op and Versus menus
    Map select
    Character select          (the hero wheel)
    Load and save, Saving
    Results                   (the end-of-level stats)
    Upgrades                  (the upgrade shop)
    Levels\16ROHAN3 ...       (one per level: everything in it, its
                               loading screen and pause menu)
    Movies and start-up

A texture shared by several screens is saved in the first one it shows
up on.

There's also _pictures.txt at the top of textures_dump. It lists every
ID with the picture the game is using for it right now:
  - a GLOS69 file,
  - one of the port's own (textures_ultra/ui/...),
  - one of yours (textures_custom/...),
  - or "the game's own" (no HD picture).

To change a whole screen at once, copy its folder from textures_dump
into this folder and edit the pictures in it. Their names already start
with the right IDs.


---------------------------------------------------------------------
4. SIZE AND FORMAT
---------------------------------------------------------------------

  - Any size. A 256x256 texture can be replaced by a 1024x1024 or
    2048x2048 picture. Keep the same LAYOUT as the dumped picture
    (where each part sits on the sheet), because the game wraps it onto
    the model the same way.
  - PNG, BMP or DDS. The game converts PNG and BMP itself the first
    time (into textures_ultra\custom_cache, which is safe to delete).


---------------------------------------------------------------------
5. TRANSPARENCY (ALPHA)
---------------------------------------------------------------------

Some textures have see-through parts: hair, leaves, fences, letters,
glows. That's the picture's "alpha" (transparency) channel. The dumped
PNGs keep it, so you can see exactly which parts are see-through.

When the game uses your picture:

  - If the game's original texture is fully solid (most characters'
    skins and clothes are), your picture is drawn solid too, whatever
    transparency it has (see-through parts there made characters
    look patchy and flat).

  - If your picture HAS its own transparency and the game's texture
    has see-through parts too, yours is used exactly as you made it.

  - If your picture has NO transparency at all (fully solid, or saved
    without an alpha channel), and the game's original texture DOES
    have see-through parts, the game copies the original's see-through
    parts onto your picture. So if you just paint over a texture and
    save it without alpha, hair, leaves and letters still keep their
    shape.

  - If you really want a picture to be fully solid even where the
    original was see-through, end its name with _solid:

        24F5177B_solid.png
        tex1_256x256_69e409354e93e563_14_solid.png

    A _solid picture is always used exactly as it is.

(The game counts a picture as having no transparency when every pixel
is fully solid. Tiny differences from compression don't count.)


---------------------------------------------------------------------
6. THE SHINE ON THE CHARACTER SELECT WHEEL
---------------------------------------------------------------------

Aragorn, Legolas, Gimli and Isildur each have a "light" picture that
the game lays over them to make them look lit up: a plain white picture
whose transparency is shaped like the hero's body. Where it's less
transparent, more white shows, so that spot looks shiny. The heroes use
it in the levels and on the hero wheel.

  Aragorn  93BF9CC5     Legolas  39BF9CC5
  Gimli    90BF9CC5     Isildur  80BF9CC5

In the levels each hero always gets his own, as in the original game.
On the hero wheel, though, the game drew every hero with the light
picture of the one you had picked, so the shine landed in the wrong
places and showed up as white blobs on the others and on the extra
heroes. Now each hero on the wheel gets his own light picture. A hero
whose light picture hasn't been loaded yet (the game loads it the first
time the wheel turns to him), and an extra hero who has none of his
own, gets no shine instead of someone else's. The same goes for an
extra hero playing in a level.

Nothing new is made: you see the game's own light pictures, or yours
if you replace them here by their IDs. In the dumps they look plain
white, and the shape is in their transparency. A replacement is always
drawn white, with your transparency deciding where the shine goes.


---------------------------------------------------------------------
7. SEEING CHANGES WHILE YOU PLAY
---------------------------------------------------------------------

The game checks this folder every 2 seconds. Save a picture, and the
game shows it a moment later, without restarting. New pictures, edited
pictures and removed pictures are all noticed.


---------------------------------------------------------------------
8. GOOD TO KNOW
---------------------------------------------------------------------

  - Order: this folder comes first, before pairs.txt, the port's own
    UI pictures and the GLOS69 pack.

  - One ID is one texture. The same character can use different
    textures in different places. For example, Boromir as a player
    (24F5177B, with his shield on the sheet) and Boromir as a companion
    (7AF3913B) are separate, so each can have its own picture.

  - Many textures also come in smaller versions (for distance, or in
    other levels). Each has its own ID: dump and replace those too.

  - Two pictures for the same ID or name: the first one by file name
    is used.

  - Button prompts (A, B, X, Y, keyboard keys) aren't textures. The
    game draws them itself, so they can't be replaced here.

  - The GLOS69 pack still works as before. Put it in the GLOS69 folder
    and the launcher prepares it once. Where one of its pictures has
    transparency that doesn't match the game's texture, the game now
    applies the game's own transparency, so the picture is used instead
    of being left out.


---------------------------------------------------------------------
9. IF A TEXTURE DOESN'T CHANGE
---------------------------------------------------------------------

  - Is Ultra textures (custom) on?
  - Does the file name START with the ID (8 characters, nothing
    before it)?
  - Is it .png, .bmp or .dds?
  - Is it the right ID? Check _pictures.txt in textures_dump. The same
    thing may use a different texture on another screen or level.
  - Set RECOMP_ULTRA_LOG=1 and look for [ULTRA] lines in
    twotowers_log.txt: they show which picture each texture gets.

More detail: TEXTURES.md, next to the game.
