#!/bin/sh
# Builds release/SovietCrews-VERSION.zip and workshop/item. Publishes nothing.
set -e
cd "$(dirname "$0")/.."
V=$(sed -n 's/^#define VERSION "\(.*\)"/\1/p' src/mod.cpp); D=release/SovietCrews-$V
./build.sh >/dev/null 2>&1; rm -rf "$D" "$D.zip"; mkdir -p "$D/loader"
cp build/SovietCrews.dll assets/SovietCrews.ini README.md LICENSE "$D/"; cp build/xinput9_1_0.dll "$D/loader/"; printf 'SovietCrews.dll\r\n' > "$D/loader/mods.txt"
(cd release && python3 -c "import shutil,sys; shutil.make_archive(sys.argv[1],'zip','.',sys.argv[1])" "SovietCrews-$V"); python3 -m zipfile -l "$D.zip"
[ ! -f workshop/OWNER ] || tools/item.sh  # only on the machine that uploads to the Workshop
