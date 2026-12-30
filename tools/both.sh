#!/bin/sh
# Boots both labs at the same time with the same build: both.sh [args for lab.py start]
cd "$(dirname "$0")/.."; mkdir -p build; LAB=1 ./build.sh > build/build.log 2>&1 || { grep error build/build.log; exit 1; }
for l in a b; do NOBUILD=1 SC_LAB=$l tools/boot.sh "$@" & done; wait
