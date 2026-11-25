#!/usr/bin/env python3
"""Read the Saturn discs' data tracks (ISO 9660, 2,048-byte sectors) and compare two discs file by file.

    python tools/saturn_iso.py list DISC.iso
    python tools/saturn_iso.py extract DISC.iso OUT_FOLDER [NAME ...]
    python tools/saturn_iso.py diff ORIGINAL.iso TRANSLATED.iso [--csv OUT.csv]

diff lists the files that are only on one disc or differ, with how much of each differs: what the English
translation of the Saturn game changed. The discs are the owner's; what is read out of them stays out of the
repository. Standard library only.
"""
import argparse
import csv
import hashlib
import struct
import sys
from pathlib import Path

SECTOR = 2048


class Iso:
    def __init__(self, path):
        self.file = open(path, "rb")
        self.file.seek(16 * SECTOR)
        volume = self.file.read(SECTOR)
        if volume[1:6] != b"CD001":
            raise ValueError(f"{path}: not an ISO 9660 image with 2,048-byte sectors")
        root = volume[156:190]
        self.files = {}     # path -> (sector, size)
        self._walk("", struct.unpack("<I", root[2:6])[0], struct.unpack("<I", root[10:14])[0])

    def _walk(self, prefix, sector, size):
        self.file.seek(sector * SECTOR)
        data = self.file.read(size)
        at = 0
        while at < len(data):
            length = data[at]
            if length == 0:     # the rest of this sector is empty
                at = (at // SECTOR + 1) * SECTOR
                continue
            record = data[at:at + length]
            at += length
            where, count = struct.unpack("<I", record[2:6])[0], struct.unpack("<I", record[10:14])[0]
            flags = record[25]
            name = record[33:33 + record[32]]
            if name in (b"\0", b"\1"):
                continue
            name = name.decode("ascii", "replace").split(";")[0]
            if flags & 2:
                self._walk(prefix + name + "/", where, count)
            else:
                self.files[prefix + name] = (where, count)

    def read(self, name, offset=0, size=None):
        sector, total = self.files[name]
        if size is None:
            size = total - offset
        self.file.seek(sector * SECTOR + offset)
        return self.file.read(size)


def compare(a: Iso, b: Iso, name: str) -> tuple[int, int]:
    """(bytes that differ, runs of them) between the two discs' file."""
    size = min(a.files[name][1], b.files[name][1])
    differ = runs = 0
    step = 1 << 20
    inside = False
    for offset in range(0, size, step):
        x, y = a.read(name, offset, min(step, size - offset)), b.read(name, offset, min(step, size - offset))
        if x == y:
            inside = False
            continue
        for i in range(len(x)):
            if x[i] != y[i]:
                differ += 1
                if not inside:
                    runs += 1
                    inside = True
            else:
                inside = False
    return differ, runs


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    commands = parser.add_subparsers(dest="command", required=True)
    c = commands.add_parser("list"); c.add_argument("iso")
    c = commands.add_parser("extract"); c.add_argument("iso"); c.add_argument("out"); c.add_argument("names", nargs="*")
    c = commands.add_parser("diff"); c.add_argument("original"); c.add_argument("translated"); c.add_argument("--csv")
    args = parser.parse_args()
    if args.command == "list":
        iso = Iso(args.iso)
        for name, (sector, size) in sorted(iso.files.items()):
            print(f"{size:10} {sector:7} {name}")
        print(f"{len(iso.files)} files")
    elif args.command == "extract":
        iso = Iso(args.iso)
        names = args.names or sorted(iso.files)
        for name in names:
            target = Path(args.out) / name
            target.parent.mkdir(parents=True, exist_ok=True)
            with open(target, "wb") as out:
                size = iso.files[name][1]
                for offset in range(0, size, 1 << 22):
                    out.write(iso.read(name, offset, min(1 << 22, size - offset)))
        print(f"{len(names)} files to {args.out}")
    else:
        a, b = Iso(args.original), Iso(args.translated)
        rows = []
        for name in sorted(set(a.files) | set(b.files)):
            if name not in a.files:
                rows.append((name, "", b.files[name][1], "only on the translation", "", ""))
            elif name not in b.files:
                rows.append((name, a.files[name][1], "", "only on the original", "", ""))
            else:
                sa, sb = a.files[name][1], b.files[name][1]
                same = sa == sb
                if same:
                    ha, hb = hashlib.sha1(), hashlib.sha1()
                    for offset in range(0, sa, 1 << 22):
                        ha.update(a.read(name, offset, min(1 << 22, sa - offset)))
                        hb.update(b.read(name, offset, min(1 << 22, sa - offset)))
                    same = ha.digest() == hb.digest()
                if not same:
                    differ, runs = compare(a, b, name) if min(sa, sb) <= (64 << 20) else ("", "")
                    rows.append((name, sa, sb, "differs", differ, runs))
        for row in rows:
            print("\t".join(str(v) for v in row))
        print(f"{len(a.files)} files on the original, {len(b.files)} on the translation, {len(rows)} differ")
        if args.csv:
            with open(args.csv, "w", newline="", encoding="utf-8") as out:
                writer = csv.writer(out)
                writer.writerow(["file", "original size", "translated size", "what", "bytes that differ", "runs"])
                writer.writerows(rows)
    return 0


if __name__ == "__main__":
    sys.exit(main())
