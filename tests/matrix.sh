#!/bin/sh
cd "$(dirname "$0")/.."
A="chain.py kind=1 n=3 secs=110 v"; G="chain.py kind=0 n=5 secs=80 v"
tests/pair.sh m1 "$A mod=0" "$A mod=0 auto"
tests/pair.sh m2 "$A mod=3 auto" "$A mod=1 auto"
tests/pair.sh m3 "$G mod=3 auto" "$G mod=0 auto"
tests/pair.sh m4 "$A mod=0 n=1" "$A mod=3 n=1"
