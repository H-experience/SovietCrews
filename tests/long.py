"""Lets a real save run and counts: long.py mod=3|1|0 [verify] [secs=60]"""
import sys, time
from lab import *
arg = dict(a.split("=") for a in sys.argv[1:] if "=" in a)
do("speed 0", "mod " + arg.get("mod", "3"), *(["verify"] if "verify" in sys.argv else []), "settings")
(do("goods 0 0 99999") if "goods" in sys.argv else 0); start = LOG.stat().st_size; r0 = do("report")[-2]; do("speed 3")
end = time.time() + float(arg.get("secs", 60))
while time.time() < end: do("say alive"); time.sleep(3)
r1 = do("speed 0", "report")[-2]; t = LOG.read_bytes()[start:].decode(errors="replace").splitlines()
print("from", r0); print("to  ", r1)
c = lambda w: sum(w in l for l in t)
print({w: c(w) for w in ("WRONG", "RECALL", "sent on", "turns round", "waits", "stops waiting, has work", "goes ahead", "drive home", "result 1", "result 0")})
print("\n".join([l[:190] for l in t if "WRONG" in l][:6]))
