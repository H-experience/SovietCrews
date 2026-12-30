#!/bin/sh
cd "$(dirname "$0")/.."
SC_LAB=$1 python3 tests/chain.py mod=$2 kind=0 n=5 secs=72; SC_LAB=$1 python3 tools/lab.py do "focus 2936 -7477"; sleep 5; SC_LAB=$1 python3 tools/lab.py shot photo
