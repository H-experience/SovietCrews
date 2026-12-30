"""A road of n short pieces built by the real specialised offices: chain.py mod=3|1|0 kind=0|1|2 n=5 [auto] [secs=70]"""
import sys, time
from lab import *
arg = dict(a.split("=") for a in sys.argv[1:] if "=" in a); n = int(arg.get("n", 5)); L = 190
OFF = {"bulldozer": "3164 -7573", "excavator": "3158 -7606", "paver": "3100 -7647", "roller": "3195 -7556"}
do("mod " + arg.get("mod", "3"), "speed 0", "noauto", "active 1", *sum([[("auto " if "auto" in sys.argv else "manual ") + o, "drop " + o] for o in OFF.values()], []))
dx, dz = -.3636 * L / n, .9315 * L / n; x, z = 2970.7, -7565.8
do(*road(x, z, dx, dz, n, arg.get("kind", "0") + " 0")); mx, mz = x + dx * n / 2, z + dz * n / 2
near = f"{mx:.0f} {mz:.0f} {L/2+2:.0f}"
ph = [l[12:] for l in do("phases " + near) if "LINE" in l]; print(len(ph), "sites:", *[p[:60] for p in ph], sep="\n  ")
do("goods " + near, *[f"assign {mx:.0f} {mz:.0f} {o} {L/2+2:.0f}" for o in OFF.values()])
names = {re.search(r"LINE @(\S+)", p)[1] for p in ph}
start = LOG.stat().st_size; t0 = float(do("report")[-2][1:10]); do("speed 3"); end = time.time() + float(arg.get("secs", 70)); gone = {}
while time.time() < end and len(gone) < len(names):
    for l in LOG.read_bytes()[start:].decode(errors="replace").splitlines():
        m = re.match(r"\[\s*([\d.]+)\] site LINE @(\S+) goes", l)
        if m and m[2] in names: gone[m[2]] = float(m[1]) - t0
    time.sleep(.5)
time.sleep(1.5); rep = do("speed 0", "report")[-2]; t = LOG.read_bytes()[start:].decode(errors="replace").splitlines()
print("finished", len(gone), "of", len(names), "after days", [round(v / 60, 1) for v in gone.values()]); print(rep[12:])
print("came home:", sum("in OFFICE, goes to OFFICE" in l for l in t), " jumps:", sum("RECALL" in l for l in t), " WRONG:", sum("WRONG" in l for l in t))
if "v" in sys.argv: print("\n".join(re.sub(r"\(vehicles/service_(\w+)[^)]*\)", r"(\1)", l) for l in t if "lab:" not in l and "done:" not in l))
