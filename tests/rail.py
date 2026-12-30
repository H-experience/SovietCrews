"""Track in n pieces, assigned by hand to the rail office of the city save: rail.py mod=3|0 n=3 [x= z= dz=] [secs=60] [v]"""
import sys, time
from lab import *
arg = dict(a.split("=") for a in sys.argv[1:] if "=" in a); n = int(arg.get("n", 3)); x = float(arg.get("x", 276.2)); z = float(arg.get("z", -1481)); dx = float(arg.get("dx", -32.1)); dz = float(arg.get("dz", -23.8)); office = "538 -1387"
do("mod " + arg.get("mod", "3"), "speed 0", "real 1", "active 1", "drop " + office, *(["manual " + office] if "auto" not in sys.argv else []))
for i in range(n):
    do(f"line f9a8 {x+dx*i:.1f} {z+dz*i:.1f} {x+dx*(i+1):.1f} {z+dz*(i+1):.1f} {1 - i % 2} 0", "wait 6")
mx, mz = x + dx * n / 2, z + dz * n / 2; R = abs(dz * n / 2) + abs(dx * n / 2) + 5
ph = [l[12:] for l in do(f"phases {mx} {mz} {R}")]; print("\n".join(p[:110] for p in ph if "RAIL" in p or "from" in p))
names = {m[1] for p in ph if (m := re.search(r"RAIL @(\S+)", p))}
do(f"release {mx} {mz} {R}", f"assign {mx} {mz} {office} {R}", "watch " + office); start = LOG.stat().st_size; t0 = float(do("report")[-2][1:10]); do("speed 3"); end = time.time() + float(arg.get("secs", 60)); gone = {}
while time.time() < end and len(gone) < len(names):
    for l in LOG.read_bytes()[start:].decode(errors="replace").splitlines():
        m = re.match(r"\[\s*([\d.]+)\] site RAIL @(\S+) goes", l)
        if m and m[2] in names: gone[m[2]] = float(m[1]) - t0
    time.sleep(.5)
time.sleep(1.5); do("speed 0", "report", "offices"); t = LOG.read_bytes()[start:].decode(errors="replace").splitlines()
print("finished", len(gone), "of", len(names), "after days", [round(v / 60, 1) for v in gone.values()])
keep = [l for l in t if "OFFICE LIST" in l or re.search(r"\] v15\d", l) or "site RAIL" in l or "REPORT" in l or re.search(r"  v15[35]", l)]
print("\n".join(re.sub(r"\(trains/[^)]*\)", "", l)[:230] for l in keep[:60]))
