#!/bin/sh
# The Two Towers Recompiled -- start the game on macOS (double-click in Finder).
#
# First run: if the game files are not installed yet, asks for your disc
# image (The Two Towers, USA, Xbox) and extracts it into game_files/, then
# shows the launcher. Then starts the game. Arguments are passed on to it.
#
#   TwoTowers.command --launcher   the launcher first: mods (extra heroes, ECTS
#                                  2002 HUD, orange health), language, full
#                                  screen, frame rate, button prompts -- then
#                                  Play.
#
# (2.0.5) the macOS twin of linux/TwoTowers.sh: its windows are macOS's own (osascript), and the folder's download block and
# lost run permissions are put right here, so nothing has to be typed in a terminal.

cd "$(dirname "$0")" || exit 1
TITLE="The Two Towers Recompiled"
LAUNCHER=0
[ "$1" = "--launcher" ] && { LAUNCHER=1; shift; }
export TT_LAUNCHED=1   # (the game: started from here, so it does not start this script again when its files are missing)

# macOS's own windows. The text goes in as arguments, never into the script, so quotes in it cannot break anything.
osa() { osascript - "$@" 2>/dev/null; }
say() {
    osa "$TITLE" "$1" <<'EOF' >/dev/null || printf '%s\n' "$1" >&2
on run argv
    display dialog (item 2 of argv) with title (item 1 of argv) buttons {"OK"} default button 1
end run
EOF
}
fail() {
    osa "$TITLE" "$1" <<'EOF' >/dev/null || printf '%s\n' "$1" >&2
on run argv
    display alert (item 1 of argv) message (item 2 of argv) as critical
end run
EOF
    exit 1
}
ask() {   # ask <text>: yes (0) or no (1)
    r=$(osa "$TITLE" "$1" <<'EOF'
on run argv
    try
        display dialog (item 2 of argv) with title (item 1 of argv) buttons {"No", "Yes"} default button 2
        return button returned of result
    on error
        return "No"
    end try
end run
EOF
)
    [ "$r" = "Yes" ]
}

# (2.0.5) started from the disk image (read-only: nothing can be installed there, and macOS keeps asking about each
# program on it): copies the game to a folder of the user's own, ~/Games/TwoTowers-Recompiled (a later version copied
# over it keeps the installed game, saves and settings), and goes on from there
if ! ( : > .tt_write_test ) 2>/dev/null; then
    DEST="$HOME/Games/TwoTowers-Recompiled"
    ask "The game can't be installed or run from the disk image, because it is read-only.

Copy it to your Games folder ($DEST) and start it from there? This takes a moment." || exit 0
    mkdir -p "$DEST" && ditto "$(pwd -P)" "$DEST" || fail "Could not copy the game to $DEST. Drag the game's folder out of the disk image (for example to Downloads) and double-click TwoTowers.command there."
    xattr -dr com.apple.quarantine "$DEST" 2>/dev/null
    chmod 755 "$DEST/twotowers_recomp" "$DEST/twotowers-setup" "$DEST/TwoTowers.command" 2>/dev/null
    open "$DEST" 2>/dev/null   # (Finder shows where it went: start it from TwoTowers.command there from now on)
    exec /bin/sh "$DEST/TwoTowers.command" "$@"
fi
rm -f .tt_write_test

# an Intel (x86-64) build on Apple silicon runs through Rosetta 2 (a native one, or a universal one, does not need it)
if [ "$(uname -m)" = "arm64" ] && ! file twotowers_recomp 2>/dev/null | grep -q arm64 && ! arch -x86_64 /usr/bin/true 2>/dev/null; then
    if ask "This game needs Rosetta 2, Apple's translator for Intel programs. Install it now? (macOS asks for your password.)"; then
        osa <<'EOF' >/dev/null
do shell script "/usr/sbin/softwareupdate --install-rosetta --agree-to-license" with administrator privileges
EOF
    fi
    arch -x86_64 /usr/bin/true 2>/dev/null || fail "Rosetta 2 is needed. In Terminal:  softwareupdate --install-rosetta"
fi

# a folder downloaded from the internet is quarantined, and a copy or an unzip can lose the programs' run permission:
# both put right (the game's own files only)
xattr -dr com.apple.quarantine . 2>/dev/null
chmod 755 twotowers_recomp twotowers-setup TwoTowers.command 2>/dev/null

# SDL2 (window, sound, controllers): lib/ beside the game (a dylib, or SDL's own universal framework), or Homebrew's
if [ ! -e lib/libSDL2-2.0.0.dylib ] && [ ! -e lib/SDL2.framework/Versions/A/SDL2 ] && [ ! -e /usr/local/lib/libSDL2-2.0.0.dylib ] && [ ! -e /opt/homebrew/lib/libSDL2-2.0.0.dylib ]; then
    fail "SDL2 was not found. Put libSDL2-2.0.0.dylib in the lib folder beside the game, or install it with Homebrew:  brew install sdl2"
fi

# the launcher: the Windows launcher's settings, in macOS's own list window. Returns when Play is chosen; Quit ends the script.
get() { v=$(./twotowers-setup get "$1" "$2"); echo "${v:-$3}"; }
L() { ./twotowers-setup tr "$1"; }   # (the launcher's words in the chosen language: the Windows launcher's own)
lang_name() {
    [ "$1" = "en" ] && { echo "English"; return; }
    n=$(sed -n 's/^name=//p' "lang/$1/info.txt" 2>/dev/null | head -n 1); echo "${n:-$1}"
}
pick() {   # pick <text> <tag> <label> ... : the tag chosen (none: Quit)
    r=$(osa "$TITLE" "$(L Select)" "$(L Quit)" "$@" <<'EOF'
on run argv
    set labels to {}
    set n to count of argv
    repeat with i from 6 to n by 2
        set end of labels to item i of argv
    end repeat
    set c to choose from list labels with title (item 1 of argv) with prompt (item 4 of argv) OK button name (item 2 of argv) cancel button name (item 3 of argv)
    if c is false then return ""
    set c to item 1 of c
    repeat with i from 6 to n by 2
        if item i of argv is c then return item (i - 1) of argv
    end repeat
    return ""
end run
EOF
)
    [ -n "$r" ] || return 1
    echo "$r"
}
launcher() {
    while :; do
        eh=$(get Mods extra_heroes 0); hud=$(get Mods e3_hud 0); pk=$(get Mods e3_pickups 0)
        fs=$(get Display fullscreen 0); fps=$(get Display fps 30); pr=$(get Input prompts auto); lg=$(get Language language en)
        case "$eh" in 1) ehn=$(L "Unlock through Isildur and Orthanc victories (progress counts)");; 2) ehn=$(L "On, unlocked for testing (save not changed)");;
                      3) ehn=$(L "Extras unlocked from the start (progress counts)");; *) ehn=$(L "Off (four heroes, as retail)");; esac
        [ "$hud" = 1 ] && hudn=$(L "On (ECTS 2002 demo HUD)") || hudn=$(L "Off (retail HUD)")
        [ "$pk" = 1 ] && pkn=$(L "On (orange health pickups)") || pkn=$(L "Off (green, as retail)")
        case "$fs" in 1) fsn=$(L "Full screen (borderless)");; 2) fsn=$(L "Exclusive full screen");; *) fsn=$(L "Windowed");; esac
        case "$fps" in 30) fpsn=$(L "30 fps (as on the Xbox)");; 60) fpsn=$(L "60 fps (experimental)");; unlocked) fpsn=$(L "Unlocked (experimental)");; *) fpsn="$fps fps";; esac
        case "$pr" in xbox) prn=Xbox;; xboxone) prn="Xbox One";; playstation) prn=PlayStation;; keyboard) prn=$(L "Keyboard / mouse (your bound keys)");;
                      *) prn=$(L "Automatic (follows the pad or keys you use)");; esac
        c=$(pick "$(L "Choose a setting to change it, then Play.") $(L "Press F10 in game for more settings.") (Mac: the \` key, under Esc)" \
            play "▶  $(L Play)" \
            eh "$(L "Mod: 13 extra heroes"):  $ehn" \
            hud "$(L "Mod: ECTS 2002 HUD (experimental)"):  $hudn" \
            pk "$(L "Mod: Orange health pickups (shown in pre-release & making-of videos)"):  $pkn" \
            lang "$(L "Language (game and launcher):")  $(lang_name "$lg")" \
            fs "$(L "Display mode"):  $fsn" \
            fps "$(L "Frame rate"):  $fpsn" \
            pr "$(L "Button prompts"):  $prn") || exit 0
        case "$c" in
            play|"") return 0;;
            eh) case "$eh" in 0) n=1;; 1) n=2;; 2) n=3;; *) n=0;; esac; ./twotowers-setup set Mods extra_heroes $n;;
            hud) [ "$hud" = 1 ] && n=0 || n=1; ./twotowers-setup set Mods e3_hud $n;;
            pk) [ "$pk" = 1 ] && n=0 || n=1; ./twotowers-setup set Mods e3_pickups $n;;
            fs) case "$fs" in 0) n=1;; 1) n=2;; *) n=0;; esac; ./twotowers-setup set Display fullscreen $n;;
            fps) n=30; set -- 30 60 75 90 100 120 144 165 200 240 300 unlocked 30
                 while [ $# -gt 1 ]; do [ "$1" = "$fps" ] && { n=$2; break; }; shift; done
                 ./twotowers-setup set Display fps $n;;
            pr) case "$pr" in auto) n=xbox;; xbox) n=xboxone;; xboxone) n=playstation;; playstation) n=keyboard;; *) n=auto;; esac
                ./twotowers-setup set Input prompts $n;;
            lang) set -- en "English"
                  for d in lang/*/info.txt; do [ -f "$d" ] || continue; k=${d#lang/}; k=${k%/info.txt}; set -- "$@" "$k" "$(lang_name "$k")"; done
                  n=$(pick "$(L "Language (game and launcher):")" "$@") && [ -n "$n" ] && ./twotowers-setup set Language language "$n";;
        esac
    done
}

if ! ./twotowers-setup status -q; then
    say "Welcome to The Two Towers Recompiled!

Before the first game, the game's files are copied from your own disc image (The Two Towers, USA, Xbox ISO). Choose it in the next window."
    iso=$(osa <<'EOF'
POSIX path of (choose file with prompt "Select your The Two Towers (USA) Xbox disc image (.iso)")
EOF
) || exit 0
    [ -n "$iso" ] || exit 0
    [ -t 1 ] || osa "$TITLE" <<'EOF' >/dev/null
on run argv
    display notification "Copying the game files from your disc image (a minute or two)..." with title (item 1 of argv)
end run
EOF
    log=$(mktemp)
    ./twotowers-setup install "$iso" 2>"$log" | sed -n 's/^# //p'
    if ! ./twotowers-setup status -q; then
        msg=$(cat "$log"); rm -f "$log"
        fail "The game files could not be installed.

${msg:-Extraction was cancelled.}"
    fi
    rm -f "$log"
    LAUNCHER=1   # (the first time: the launcher, where the mods are)
fi

[ "$LAUNCHER" = 1 ] && launcher

# Ultra textures on, and the GLOS69 pack put here but not made ready yet:
# made ready once (a few minutes)
if [ "$(./twotowers-setup get Display ultra_textures)" = "1" ] && ./twotowers-setup ultra-needed; then
    [ -t 1 ] || osa "$TITLE" <<'EOF' >/dev/null
on run argv
    display notification "Building the Ultra textures from the GLOS69 pack (once; a few minutes)..." with title (item 1 of argv)
end run
EOF
    echo "Building the Ultra textures from the GLOS69 pack (once; a few minutes)..."
    ./twotowers-setup ultra | sed -n 's/^# //p'
fi

# the game that opened the launcher (F5) started again -- not always ./twotowers_recomp (a test build beside it)
GAME_EXE=./twotowers_recomp
if [ -n "$TT_GAME_EXE" ] && [ -f "$TT_GAME_EXE" ]; then [ -x "$TT_GAME_EXE" ] || chmod u+x "$TT_GAME_EXE" 2>/dev/null; [ -x "$TT_GAME_EXE" ] && GAME_EXE=$TT_GAME_EXE; fi
unset TT_GAME_EXE
exec "$GAME_EXE" "$@"
