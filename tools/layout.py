#!/usr/bin/env python3
"""Check that the game's data is laid out in the built program as in the original.

    python tools/layout.py [build/ADVcore.map]

Every one of the game's globals is `_D_<its address in the original>` in the linker's map. In each of the three
groups tools/canon.py lays out (constants, initialised data, zero data) the difference between a global's address
here and in the original should be one number for all of them. Lists where it isn't. The symbols canon.py gives
the start of each group (`_port_gdata_r`, `_d`, `_z`: the clang build names the game's data by its distance from
them) must be that number from the original's start of the group too. Standard library only.
"""
import re
import sys
from pathlib import Path

INITIALISERS = (0x529000, 0x5290C0)   # the original's list of its global objects' initialisers
DATA_END, RDATA_END = 0x552000, 0x529000   # the original's sections: .rdata to 0x529000, then .data, zero from 0x552000
BASES = {"constants": ("_port_gdata_r", 0x51B000), "initialised data": ("_port_gdata_d", RDATA_END),
         "zero data": ("_port_gdata_z", DATA_END)}   # (tools/canon.py's BASES)


def main() -> int:
    path = Path(sys.argv[1] if len(sys.argv) > 1 else "build/ADVcore.map")
    rows, bases = [], {}
    for line in path.read_text(encoding="latin-1").splitlines():   # (the names wanted are ASCII)
        if m := re.match(r"\s*[0-9a-f]{4}:[0-9a-f]{8}\s+_D_([0-9A-F]{8})\s+(?:0{8})?([0-9a-f]{8})\s+(\S+)", line):   # (lld-link writes 16 digits)
            address = int(m.group(1), 16)
            # not laid out by address, and needn't be: the startup's list of initialisers (the runtime's section),
            # and the constants the port defines itself (port/data.cpp)
            if INITIALISERS[0] <= address < INITIALISERS[1] or m.group(3).startswith("port_"):
                continue
            rows.append((address, int(m.group(2), 16)))
        elif m := re.match(r"\s*[0-9a-f]{4}:[0-9a-f]{8}\s+(_port_gdata_[rdz])\s+(?:0{8})?([0-9a-f]{8})\s", line):
            bases[m.group(1)] = int(m.group(2), 16)
    rows.sort()
    groups = {"constants": [], "initialised data": [], "zero data": []}
    for orig, new in rows:
        name = "constants" if orig < RDATA_END else "initialised data" if orig < DATA_END else "zero data"
        groups[name].append((orig, new))
    bad = 0
    for name, items in groups.items():
        deltas: dict[int, list] = {}
        for orig, new in items:
            deltas.setdefault(new - orig, []).append(orig)
        if not deltas:
            continue
        main_delta = max(deltas, key=lambda d: len(deltas[d]))
        off = sorted(a for d, group in deltas.items() if d != main_delta for a in group)
        bad += len(off)
        print(f"{name}: {len(items)} globals, {len(items) - len(off)} at the original address {main_delta:+#x}"
              + (f"; {len(off)} elsewhere: " + " ".join(f"D_{a:08X}" for a in off[:12]) + (" ..." if len(off) > 12 else "")
                 if off else ""))
        base, origin = BASES[name]
        if base in bases and bases[base] - origin != main_delta:
            bad += 1
            print(f"{name}: {base} is at the original's {origin:#x} {bases[base] - origin:+#x}, not {main_delta:+#x}")
        elif base not in bases:
            print(f"{name}: no {base} in the map")
    print("layout: the original's" if not bad else f"layout: {bad} globals are not where the original has them")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
