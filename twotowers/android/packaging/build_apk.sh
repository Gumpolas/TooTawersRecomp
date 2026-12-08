#!/bin/bash
# build_apk.sh <libtwotowers.so> <package folder (the Linux release's)> <out.apk> <version name> <version code>
# Needs: TT_CLANG_DIR (llvm-mingw's or the NDK's bin, for llvm-strip), python3 with "cryptography".
# The signing key: apk-key.pem / apk-cert.der beside this script (made once, kept private, never committed:
# an app signed with another key cannot update it).
set -e
HERE=$(cd "$(dirname "$0")" && pwd)
SO=$1; PKG=$2; OUT=$3; VN=$4; VC=$5
ST=$(mktemp -d)
mkdir -p $ST/assets/g $ST/lib
"$TT_CLANG_DIR/llvm-strip" --strip-debug -o $ST/lib/libtwotowers.so $SO
( cd $PKG && find . -type f ! -path "./textures_ultra/*" ! -name twotowers_recomp ! -name twotowers-setup ! -name TwoTowers.sh ! -name "*.AppImage" | sed 's|^\./||' | sort ) > $ST/assets/files.txt
while read f; do mkdir -p "$ST/assets/g/$(dirname "$f")"; cp "$PKG/$f" "$ST/assets/g/$f"; done < $ST/assets/files.txt
mkdir -p $ST/assets/g/fonts; for f in "$HERE"/fonts/*; do cp "$f" $ST/assets/g/fonts/; echo "fonts/$(basename "$f")" >> $ST/assets/files.txt; done
echo -n "$VN-$(date +%s)" > $ST/assets/version.txt
python3 "$HERE/mkapk.py" $OUT --lib arm64-v8a/libtwotowers.so=$ST/lib/libtwotowers.so \
  --asset files.txt=$ST/assets/files.txt --asset version.txt=$ST/assets/version.txt --assetdir g=$ST/assets/g \
  --label "Two Towers" --vname "$VN" --vcode $VC --icondir "$HERE/icon" \
  --key "$HERE/apk-key.pem" --cert "$HERE/apk-cert.der"
rm -rf $ST
