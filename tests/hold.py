"""Asphalt road until a machine waits, then: hold.py save | suspend | drop"""
import sys, time
from lab import *
what = sys.argv[1]; OFF = {"bulldozer": "3164 -7573", "excavator": "3158 -7606", "paver": "3100 -7647", "roller": "3195 -7556"}
do("mod 3", "speed 0", "noauto", "active 1", *sum([["manual " + o, "drop " + o] for o in OFF.values()], []))
do(*road(2970.7, -7565.8, -23.03, 59, 3, "1 0")); near = "2936 -7477 97"
do("goods " + near, *[f"assign 2936 -7477 {o} 97" for o in OFF.values()], "speed 3"); start = LOG.stat().st_size; end = time.time() + 40
def new(): return LOG.read_bytes()[start:].decode(errors="replace")
while time.time() < end and "waits" not in new(): time.sleep(.2)
do("speed 0"); print("\n".join(do("held")))
if what == "save": do("save"); time.sleep(6); do("report")
else:
    start = LOG.stat().st_size
    do("suspend " + near + " 0" if what == "suspend" else "say x", *(["drop " + o for o in OFF.values()] if what == "drop" else [])); do("speed 3"); time.sleep(25)
    print("\n".join(l[:170] for l in do("speed 0", "held", "report"))); print("\n".join(l[:170] for l in new().splitlines() if "drive home" in l or "wait" in l or "OFFICE," in l or "RECALL" in l))
