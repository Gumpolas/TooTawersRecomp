#!/bin/bash
# usage: bash twotowers/tools/testing/build.sh NAME [BUILD_DIR]
#   builds with ninja in BUILD_DIR (default: build), writes _bots/build_NAME.log and copies the exe to _bots/exes/NAME.exe
#   so every test build keeps its own exe and sha256 (the bot results record the sha256 of the exe they ran).
# The compiler (llvm-mingw), cmake and ninja must be on PATH; configure BUILD_DIR once as the port's README says.
ROOT="$(cd "$(dirname "$0")/../../.." && pwd)"
BD="${2:-build}"
cd "$ROOT" || exit 9
mkdir -p _bots/exes
ninja -C "$BD" > "_bots/build_$1.log" 2>&1
rc=$?
echo "rc=$rc warnings=$(grep -c 'warning:' "_bots/build_$1.log")"
grep -E 'error:' "_bots/build_$1.log" | head -20
if [ $rc -eq 0 ]; then
  cp "$BD"/twotowers_recomp.exe "_bots/exes/$1.exe" && sha256sum "_bots/exes/$1.exe"
fi
