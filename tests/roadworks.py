"""Fresh planned lab map, one Roadworks Traffic version at a time.
Run with 'active' for working Roadworks or 'closed' without it / disabled.
Assign only the last two of five gravel sections. The approach must stay unbuilt.
"""
from lab import *

if sys.argv[1:] not in (["active"], ["closed"]):
    sys.exit("usage: roadworks.py active|closed")
active = sys.argv[1] == "active"
checks = [l for l in do("testtraffic") if "traffic test " in l]
assert len(checks) == 10 and all(": ok" in l for l in checks), checks

offices = ["3164 -7573", "3158 -7606", "3100 -7647", "3195 -7556"]
do("mod 3", "speed 0", "noauto", "active 1",
   *[cmd + o for o in offices for cmd in ("manual ", "drop ")])
do(*road(2970.7, -7565.8, -.3636 * 38, .9315 * 38, 5))
near, far = "2936 -7477 97", "2915 -7424 30"

def sites(area):
    return {l.split("LINE @")[1].split()[0]: float(l.split("progress ")[1].split()[0])
            for l in do("phases " + area) if "LINE @" in l and "progress " in l}

before, targets = sites(near), sites(far)
assert len(before) == 5 and len(targets) == 2 and targets.keys() <= before.keys()
start = LOG.stat().st_size
do("goods " + near, *["assign 2915 -7424 " + office + " 30" for office in offices])
do("speed 3")
try:
    end = time.monotonic() + 180
    while time.monotonic() < end:
        time.sleep(2)
        report = next(l for l in do("report") if "REPORT day" in l)
        if float(report.split("REPORT day ")[1].split()[0]) >= 18:
            break
        if active and not sites(far):
            break
    else:
        sys.exit("simulation timed out")
finally:
    do("speed 0")
events = LOG.read_bytes()[start:].decode(errors="replace")
assert ("Roadworks Traffic active:" in LOG.read_text(errors="replace")) == active
assert " RECALL " not in events and "WRONG:" not in events
done = set(re.findall(r"site LINE @(\S+) goes, progress 1\.000", events))
assert done & before.keys() == (set(targets) if active else set()), done
assert sites(near) == {s: 0 for s in before if not active or s not in targets}
print("PASS", sys.argv[1], report)
