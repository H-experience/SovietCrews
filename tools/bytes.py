"""Prints the first instructions (14 bytes or more) of game functions, for the hook table: bytes.py ADDR.."""
import subprocess, sys, re
EXE = __import__("os").path.expanduser("~/.steam/debian-installation/steamapps/common/SovietRepublic/SOVIET64.exe")
for a in sys.argv[1:]:
    s = int(a, 16); o = subprocess.run(["objdump", "-d", "-M", "intel", f"--start-address={s}", f"--stop-address={s+40}", EXE], capture_output=True, text=True).stdout
    n, out, asm = 0, [], []
    for l in o.splitlines():
        m = re.match(r"\s*([0-9a-f]+):\t((?:[0-9a-f]{2} )+)\s*\t?(.*)", l)
        if m and n < 14:
            b = m[2].split(); n += len(b); out += b; asm.append(m[3])
    print(a, " ".join(out), "|", "; ".join(asm))
