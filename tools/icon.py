#!/usr/bin/env python3
"""Write the game's icon (group 125) from your copy of the original program to an .ico file.

    python tools/icon.py PATH/TO/ADVcore.exe OUT.ico

The icon is the game's artwork, so it is never in this repository: the build takes it from your copy.
Standard library only.
"""
import struct
import sys
from pathlib import Path

RT_ICON, RT_GROUP_ICON = 3, 14


def resources(data: bytes) -> dict:
    """{(type, id): bytes} of a PE file's resources (the first language of each)."""
    pe = struct.unpack_from("<I", data, 0x3C)[0]
    count, opt = struct.unpack_from("<H", data, pe + 6)[0], struct.unpack_from("<H", data, pe + 20)[0]
    rva, _ = struct.unpack_from("<II", data, pe + 24 + 96 + 8 * 2)
    sections = [struct.unpack_from("<IIII", data, pe + 24 + opt + 40 * i + 8) for i in range(count)]

    def offset(address: int) -> int:
        for vsize, vaddr, rsize, rptr in sections:
            if vaddr <= address < vaddr + max(vsize, rsize):
                return rptr + address - vaddr
        raise ValueError(hex(address))

    root = offset(rva)

    def entries(at: int):
        named, ids = struct.unpack_from("<HH", data, at + 12)
        for i in range(named + ids):
            yield struct.unpack_from("<II", data, at + 16 + 8 * i)

    out = {}
    for kind, a in entries(root):
        for name, b in entries(root + (a & 0x7FFFFFFF)):
            for _, c in entries(root + (b & 0x7FFFFFFF)):
                where, size = struct.unpack_from("<II", data, root + c)
                out.setdefault((kind, name), data[offset(where):offset(where) + size])
    return out


def main() -> int:
    exe, out = Path(sys.argv[1]), Path(sys.argv[2])
    found = resources(exe.read_bytes())
    groups = [v for (kind, _), v in sorted(found.items()) if kind == RT_GROUP_ICON]
    if not groups:
        sys.exit(f"icon.py: {exe} has no icon")
    group = groups[0]
    _, _, count = struct.unpack_from("<HHH", group, 0)
    head, images = struct.pack("<HHH", 0, 1, count), b""
    at = 6 + 16 * count
    for i in range(count):
        entry = group[6 + 14 * i:6 + 14 * i + 14]
        image = found[(RT_ICON, struct.unpack_from("<H", entry, 12)[0])]
        head += entry[:12] + struct.pack("<I", at + len(images))
        images += image
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_bytes(head + images)
    return 0


if __name__ == "__main__":
    sys.exit(main())
