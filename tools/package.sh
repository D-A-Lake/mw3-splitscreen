#!/bin/sh
# package.sh VERSION: builds the mod and makes build/release/mw3-splitscreen-VERSION.zip, one download with everything
# needed in the game folder. Nothing is fetched. Stops when test commands or private paths are inside.
set -e
VER=${1:?usage: package.sh VERSION}
cd "$(dirname "$0")/.."
sh build.sh
R=build/release/mw3-splitscreen-$VER
rm -rf "$R" "$R.zip" && mkdir -p "$R"
cp build/mw3ss.exe build/mw3ss.dll "$R/"
cp packaging/README.txt "$R/README.txt"
(cd "$R" && /c/Windows/System32/tar.exe -a -c -f "../mw3-splitscreen-$VER.zip" *)
ls -la "$R.zip"

# The same as one setup program, everything inside.
BIN=${LLVM_MINGW:-$(ls -d /c/Tools/llvm-mingw-* | head -1)}/bin
S=build/setup
rm -rf "$S" && mkdir -p "$S"
cp "$R/mw3ss.exe" "$R/mw3ss.dll" "$R/README.txt" packaging/setup/setup.manifest packaging/setup/setup.rc "$S/"
(cd "$S" && "$BIN/x86_64-w64-mingw32-windres.exe" setup.rc -o setup.o)
"$BIN/x86_64-w64-mingw32-clang++" -std=c++20 -O2 -Wall -static -s -mwindows -municode "-DSETUP_VERSION=L\"$VER\"" \
  -o "build/release/mw3-splitscreen-setup-$VER.exe" src/setup.cpp "$S/setup.o" -lcomctl32 -lshell32 -lole32 -luuid -ladvapi32
for f in "$R/mw3ss.dll" "$R/mw3ss.exe" "build/release/mw3-splitscreen-setup-$VER.exe"; do
  if tr -d '\000' < "$f" | grep -aqE 'mw3ss_cmd|!pad|!start|!god|[Uu]sers[/\\]'; then echo "NOT FOR RELEASE: $f"; exit 1; fi
done
echo "checked: no test commands, no private paths"
ls -la build/release/

# The installer for Linux loads the zip above from the release; it only has to lie beside it.
cp packaging/linux-installer.sh "build/release/mw3-splitscreen-linux-installer.sh"
bash -n packaging/linux-installer.sh
