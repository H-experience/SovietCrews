"""Helpers for tests in a running lab game."""
import os, re, sys, time
from pathlib import Path
LAB = Path({"a": "/mnt/games/crews-lab-a", "b": "/mnt/games/crews-lab-b"}[os.environ.get("SC_LAB", "a")]); RUN = LAB / "run"; LOG = LAB / "upper/SovietCrews.log"
n = 0
def do(*cmds, timeout=20):
    """Runs the commands and returns the log lines written meanwhile."""
    global n; n += 1; mark = f"mark{os.getpid()}_{n}"; start = LOG.stat().st_size
    while (RUN / "cmd.txt").exists(): time.sleep(.03)
    (RUN / "cmd.tmp").write_text("\n".join([*cmds, "say " + mark]) + "\n"); (RUN / "cmd.tmp").rename(RUN / "cmd.txt")
    end = time.time() + timeout
    while time.time() < end:
        t = LOG.read_bytes()[start:].decode(errors="replace")
        if "done: say " + mark in t: return [l for l in t.splitlines() if mark not in l]
        time.sleep(.05)
    print("no answer from the game:"); print("\n".join(LOG.read_text(errors="replace").splitlines()[-8:])); os._exit(1)
def road(x, z, dx, dz, n, kind="0 0", stubs=True):
    """n pieces in a row from x,z, with a short mud road at each joint, so that the game cannot join them itself."""
    out = []; L = (dx * dx + dz * dz) ** .5; sx, sz = -dz / L * 22, dx / L * 22
    for i in range(n): out += [f"line f840 {x+dx*i:.1f} {z+dz*i:.1f} {x+dx*(i+1):.1f} {z+dz*(i+1):.1f} {kind}", "wait 4"]
    if stubs: out += sum([[f"line f840 {x+dx*i:.1f} {z+dz*i:.1f} {x+dx*i+sx:.1f} {z+dz*i+sz:.1f} -1 0", "wait 4"] for i in range(1, n)], [])
    return out
