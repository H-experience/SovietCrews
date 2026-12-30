#!/bin/sh
# Builds the test version and starts the lab, returns when the save is loaded.
cd "$(dirname "$0")/.."; [ -n "$NOBUILD" ] || LAB=1 ./build.sh > build/build.log 2>&1 || { grep error build/build.log; exit 1; }; rm -f build/run$SC_LAB.log
(tools/run.sh "$@" > build/run$SC_LAB.log 2>&1 &)
i=0; until grep -q ready build/run$SC_LAB.log 2>/dev/null; do sleep .5; i=$((i+1)); [ $i -gt 200 ] && break; done; echo "boot $((i/2)) s"
