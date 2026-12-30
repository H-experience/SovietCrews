"""One bulldozer office, one gravel road of three pieces with the goods already there: who drives where, how long does it take?"""
import sys, time
from lab import *
n = int(sys.argv[1]); office = "3164 -7573"; mid = "2918 -7430 170"; d = 270 / 282
total = (-105.7, 270.8)
auto = "auto" in sys.argv
mod = next((a[4:] for a in sys.argv if a.startswith("mod=")), "3")
do("mod " + mod, "speed 0", "noauto", ("auto " if auto else "manual ") + office, "drop " + office, "active 1"); do(*road(2970.7, -7565.8, total[0] / n, total[1] / n, n, stubs=n > 1))
print("\n".join(l[12:] for l in do("phases " + mid))); do("goods " + mid, *(["all"] if 0 else []), f"assign 2918 -7430 {office} 170", "watch " + office); print(do("report")[-2])
t0 = float(do("report")[-2][1:10]); start = LOG.stat().st_size; do("speed 3"); end = time.time() + 70
while time.time() < end:
    t = LOG.read_bytes()[start:].decode(errors="replace")
    if t.count("site LINE") >= n: break
    time.sleep(.5)
time.sleep(4); do("report", "speed 0"); t = LOG.read_bytes()[start:].decode(errors="replace").splitlines()
print("\n".join(re.sub(r"\(vehicles/service_(\w+)[^)]*\)", r"(\1)", l) for l in t if "lab:" not in l and "done:" not in l))
