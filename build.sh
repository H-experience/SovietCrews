#!/bin/sh
# Builds the DLLs into build/. Needs Zig (https://ziglang.org), set ZIG if it is not in the PATH.
set -e
cd "$(dirname "$0")"; mkdir -p build
ZIG=${ZIG:-$(command -v zig || echo "$HOME/.local/opt/zig-x86_64-linux-0.16.0/zig")}
F="-target x86_64-windows-gnu -std=c++17 -O2 -s -shared -fno-exceptions -fno-rtti -Wall"
"$ZIG" c++ $F -o build/SovietCrews.dll src/mod.cpp
"$ZIG" c++ $F -o build/xinput9_1_0.dll src/loader.cpp
[ -n "$LAB" ] && mkdir -p build/lab && "$ZIG" c++ $F -DSC_LAB -o build/lab/SovietCrews.dll src/mod.cpp
ls -l build/*.dll
