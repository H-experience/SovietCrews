#!/bin/sh
# asphalt with the mod, by hand and automatic; then all mods together on gravel and a long run of the city
cd "$(dirname "$0")/.."
A="chain.py kind=1 n=3 secs=110 v"
tests/pair.sh n1 "$A mod=3" "$A mod=3 auto"
LABARGS="--with-mp --with-undo --with-signals" tests/pair.sh n2 "chain.py kind=0 n=5 secs=80 v mod=3" "$A mod=3"
export SC_SAVE=city; tests/pair.sh n3 "long.py mod=3 verify goods secs=100" "long.py mod=0 goods secs=100"
