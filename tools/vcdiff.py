#!/usr/bin/env python3
"""Apply an xdelta3 patch (VCDIFF, RFC 3284, with xdelta3's additions).

    python tools/vcdiff.py SOURCE PATCH TARGET

Reads what xdelta3 writes by default: the standard instruction table, windows that copy from the source file,
their Adler-32 checksums (checked), and sections compressed with LZMA (xdelta3's default "secondary compression").
Not read: xdelta3's two other compressors (-S djw, -S fgk), nor a patch with a table of its own.
Standard library only.
"""
import lzma
import sys
import zlib
from pathlib import Path

MAGIC = b"\xd6\xc3\xc4\x00"
NOOP, ADD, RUN, COPY = range(4)


class PatchError(Exception):
    pass


def code_table() -> list[tuple[int, int, int, int, int, int]]:
    """The 256 pairs of instructions of RFC 3284's default table: (kind, size, mode) twice."""
    table = [(RUN, 0, 0, NOOP, 0, 0)]
    table += [(ADD, size, 0, NOOP, 0, 0) for size in range(18)]
    for mode in range(9):
        table += [(COPY, size, mode, NOOP, 0, 0) for size in (0, *range(4, 19))]
    for mode in range(6):
        table += [(ADD, add, 0, COPY, copy, mode) for add in range(1, 5) for copy in range(4, 7)]
    for mode in range(6, 9):
        table += [(ADD, add, 0, COPY, 4, mode) for add in range(1, 5)]
    table += [(COPY, 4, mode, ADD, 1, 0) for mode in range(9)]
    assert len(table) == 256
    return table


TABLE = code_table()


class Reader:
    def __init__(self, data: bytes, pos: int = 0):
        self.data, self.pos = data, pos

    def byte(self) -> int:
        if self.pos >= len(self.data):
            raise PatchError("the patch ends too soon")
        self.pos += 1
        return self.data[self.pos - 1]

    def number(self) -> int:
        value = 0
        while True:
            b = self.byte()
            value = value << 7 | b & 127
            if not b & 128:
                return value

    def take(self, count: int) -> bytes:
        if self.pos + count > len(self.data):
            raise PatchError("the patch ends too soon")
        self.pos += count
        return self.data[self.pos - count:self.pos]

    def more(self) -> bool:
        return self.pos < len(self.data)


def header(patch: bytes) -> tuple[Reader, int, bytes]:
    """The reader after the file's header, the compressor's number (0: none), the application's header."""
    if patch[:4] != MAGIC:
        raise PatchError("not an xdelta3 (VCDIFF) patch")
    r = Reader(patch, 4)
    flags = r.byte()
    compressor = r.byte() if flags & 1 else 0
    if flags & 2:
        raise PatchError("the patch has an instruction table of its own: not supported")
    app = r.take(r.number()) if flags & 4 else b""
    if compressor not in (0, 2):
        raise PatchError(f"the patch's sections are compressed with xdelta3's compressor {compressor}: only LZMA is "
                         "supported (make the patch with xdelta3's defaults, or with -S none)")
    return r, compressor, app


def apply(source: bytes, patch: bytes) -> bytes:
    r, compressor, _ = header(patch)
    # xdelta3 keeps one LZMA stream per kind of section for the whole file, flushed at each window's end
    streams = [lzma.LZMADecompressor(lzma.FORMAT_XZ) if compressor else None for _ in range(3)]
    target = bytearray()
    while r.more():
        indicator = r.byte()
        if indicator & 2:
            raise PatchError("a window copies from the target file: not supported")
        seg_size, seg_at = (r.number(), r.number()) if indicator & 1 else (0, 0)
        if seg_at + seg_size > len(source):
            raise PatchError("the patch is for a larger file than this one")
        r.number()   # the window's length in the patch
        size = r.number()
        compressed = r.byte()
        lengths = [r.number() for _ in range(3)]
        checksum = int.from_bytes(r.take(4), "big") if indicator & 4 else None
        sections = []
        for n, length in enumerate(lengths):
            raw = r.take(length)
            if compressed & (1 << n):
                if not streams[n]:
                    raise PatchError("a compressed section in a patch that names no compressor")
                s = Reader(raw)
                wanted = s.number()
                try:
                    raw = streams[n].decompress(raw[s.pos:])
                except lzma.LZMAError as e:
                    raise PatchError(f"a section doesn't decompress ({e})") from None
                if len(raw) != wanted:
                    raise PatchError("a section decompresses to the wrong size")
            sections.append(raw)
        data, inst, addr = Reader(sections[0]), Reader(sections[1]), Reader(sections[2])
        out = bytearray()
        near, slot, same = [0] * 4, 0, [0] * 768
        while inst.more():
            entry = TABLE[inst.byte()]
            for kind, count, mode in (entry[:3], entry[3:]):
                if kind == NOOP:
                    continue
                if not count:
                    count = inst.number()
                if kind == ADD:
                    out += data.take(count)
                elif kind == RUN:
                    out += data.take(1) * count
                else:
                    here = seg_size + len(out)
                    if mode == 0:
                        at = addr.number()
                    elif mode == 1:
                        at = here - addr.number()
                    elif mode < 6:
                        at = near[mode - 2] + addr.number()
                    else:
                        at = same[(mode - 6) * 256 + addr.byte()]
                    near[slot] = at
                    slot = (slot + 1) & 3
                    same[at % 768] = at
                    if at < 0 or at >= here:
                        raise PatchError("a copy from outside the file")
                    if at + count <= seg_size:
                        out += source[seg_at + at:seg_at + at + count]
                    else:
                        for _ in range(count):   # (it may run into what it is writing)
                            out.append(source[seg_at + at] if at < seg_size else out[at - seg_size])
                            at += 1
        if len(out) != size:
            raise PatchError("a window comes out the wrong size")
        if checksum is not None and zlib.adler32(bytes(out)) != checksum:
            raise PatchError("the result's checksum is wrong: the patch is for another file than this one")
        target += out
    return bytes(target)


def main() -> int:
    if len(sys.argv) != 4:
        sys.exit(__doc__.split("\n\n")[1].strip())
    try:
        result = apply(Path(sys.argv[1]).read_bytes(), Path(sys.argv[2]).read_bytes())
    except PatchError as e:
        sys.exit(f"vcdiff.py: {e}")
    Path(sys.argv[3]).write_bytes(result)
    print(f"{sys.argv[3]}: {len(result)} bytes")
    return 0


if __name__ == "__main__":
    sys.exit(main())
