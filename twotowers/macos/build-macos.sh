#!/bin/sh
# Build The Two Towers Recompiled for macOS, from the generated sources (run generate.py first).
# (2.0.5) Native by default: Apple silicon (arm64) on an Apple silicon Mac, x86-64 on an Intel one. TT_ARCH=x86_64 builds the
# Intel version on Apple silicon (it then runs through Rosetta 2, and needs an x86-64 Homebrew's SDL2).
#
#   brew install cmake ninja sdl2
#   sh twotowers/macos/build-macos.sh [out-folder]
#
# The folder it makes holds twotowers_recomp, twotowers-setup, TwoTowers.command
# and lib/libSDL2-2.0.0.dylib (copied from Homebrew when found).
set -e
here=$(cd "$(dirname "$0")/../.." && pwd)
out=${1:-$here/build-macos/TwoTowers-Recompiled}
arch=${TT_ARCH:-$(uname -m)}
if [ "$arch" = "x86_64" ]; then
    run="arch -x86_64"; min=10.15
    sdl=$( (arch -x86_64 /usr/local/bin/brew --prefix sdl2 || brew --prefix sdl2) 2>/dev/null || true)
else
    run=""; min=11.0
    sdl=$(brew --prefix sdl2 2>/dev/null || true)
fi
$run cmake -S "$here/twotowers" -B "$here/build-macos/b-$arch" -G Ninja -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_OSX_ARCHITECTURES=$arch -DCMAKE_OSX_DEPLOYMENT_TARGET=$min ${sdl:+-DSDL2_DIR=$sdl/lib/cmake/SDL2}
$run ninja -C "$here/build-macos/b-$arch"
mkdir -p "$out/lib"
cp "$here/build-macos/b-$arch/twotowers_recomp" "$here/build-macos/b-$arch/twotowers-setup" "$out/"
cp "$here/twotowers/macos/TwoTowers.command" "$out/"
chmod +x "$out/TwoTowers.command"
[ -n "$sdl" ] && [ -e "$sdl/lib/libSDL2-2.0.0.dylib" ] && cp "$sdl/lib/libSDL2-2.0.0.dylib" "$out/lib/"
# (2.0.5) Homebrew's SDL2 names itself by its own path (/usr/local/opt/sdl2/lib/...), and the game records that path:
# on a Mac without Homebrew the copy in lib/ was never looked at. Both renamed to @rpath (the game's rpaths start with
# @executable_path/lib), then signed again (ad hoc: a changed binary's signature no longer holds)
if [ -e "$out/lib/libSDL2-2.0.0.dylib" ]; then
    chmod u+w "$out/lib/libSDL2-2.0.0.dylib"
    install_name_tool -id @rpath/libSDL2-2.0.0.dylib "$out/lib/libSDL2-2.0.0.dylib"
    for b in "$out/twotowers_recomp" "$out/twotowers-setup"; do
        old=$(otool -L "$b" | awk '/libSDL2-2\.0\.0\.dylib/ {print $1; exit}')
        [ -n "$old" ] && [ "$old" != "@rpath/libSDL2-2.0.0.dylib" ] && install_name_tool -change "$old" @rpath/libSDL2-2.0.0.dylib "$b"
    done
    codesign --force -s - "$out/lib/libSDL2-2.0.0.dylib" "$out/twotowers_recomp" "$out/twotowers-setup" 2>/dev/null || true
fi
# a package that keeps the launcher's run permission (a .zip made elsewhere can lose it)
(cd "$(dirname "$out")" && tar -czf "$(basename "$out")-macos.tar.gz" "$(basename "$out")") && echo "Package: $(dirname "$out")/$(basename "$out")-macos.tar.gz"
echo "Built: $out"
