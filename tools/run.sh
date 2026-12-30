#!/bin/sh
# Boots the lab game with the mod and loads the first save in the list. Extra arguments go to lab.py start.
cd "$(dirname "$0")/.."; l() { python3 tools/lab.py "$@"; }
l start "$@"; sleep ${BOOT:-24}; l click 420 594; sleep 4; l click 720 598; sleep 2; l click 1380 979
i=0; while [ $i -lt 30 ]; do sleep 1.5; l do "settings"; sleep .5; l log | grep -q "done: settings" && echo ready && exit; i=$((i+1)); done; echo "not ready"; exit 1
