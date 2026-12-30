#!/bin/sh
# Fresh start of both labs, then one test in each at the same time: pair.sh NAME "test args for a" "test args for b"
cd "$(dirname "$0")/.."; mkdir -p build/out
for l in a b; do SC_LAB=$l python3 tools/lab.py stop & done; wait
for l in a b; do NOBUILD=1 SC_LAB=$l tools/boot.sh $LABARGS > /dev/null & done; wait
SC_LAB=a python3 tests/$2 > build/out/$1-a.txt 2>&1 & SC_LAB=b python3 tests/$3 > build/out/$1-b.txt 2>&1 & wait
