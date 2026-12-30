"""After hold.py save and a restart with SC_KEEP=1: does the machine that waited go on? reload.py mod=3|0"""
import sys, time
from lab import *
do(sys.argv[1].replace("=", " "), "speed 0"); near = "2936 -7477 97"
print("\n".join(l[12:150] for l in do("phases " + near))); start = LOG.stat().st_size; do("speed 3"); time.sleep(50); do("speed 0", "report")
print("\n".join(re.sub(r"\(vehicles/service_(\w+)[^)]*\)", r"(\1)", l)[:150] for l in LOG.read_bytes()[start:].decode(errors="replace").splitlines() if "lab:" not in l and "done:" not in l and "exv" not in l))
