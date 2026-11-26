#!/usr/bin/env python3
"""The game's .SPR picture files to PNG and back, for redrawing the pictures that have text in them.

    python tools/spr.py info FILE.SPR
    python tools/spr.py decode FILE.SPR OUT_FOLDER [--game GAME_FOLDER]
    python tools/spr.py encode SIDECAR.json OUT.SPR [--force]
    python tools/spr.py build WORK_FOLDER OUT_FOLDER [--all]
    python tools/spr.py roundtrip FILE_OR_FOLDER ... [--jobs N] [--pixels]

decode writes NAME.png and NAME.json (the sidecar) into OUT_FOLDER. A file with one picture gives that picture; a
file with several gives them side by side on one sheet (the sidecar says where each one is; NAME.guide.png shows
their frames and numbers, and is not read back). encode makes a .SPR again from the sidecar and the PNG beside it;
build does it for every sidecar under WORK_FOLDER whose PNG no longer matches the original, writing each to the
file's own path under OUT_FOLDER (the game folder's ENGLISH folder: the port reads a file from there in preference
to the game's own when it is started with -english). Never point OUT_FOLDER at the game's own data. A picture
build can't use (a PNG of another size or kind, one that can't be read, one without its sidecar, a damaged
sidecar) is named with what is wrong and what was expected, and its .SPR is not written (one written by an
earlier build stays as it is); the others are built, and build ends with the count of those left out and an exit
code of 1.

The format, as the game reads it (game/src/text_0041B880.cpp, text_0043BA10.cpp; everything big-endian):

    0x000  "SEGA SPRED 02.0M"
    0x010  15 chunks: offset, size, id, 0 (4 x 32 bits). The ids: 1 the palette, 2 the pictures, 3 ?, 4 the units
           (pictures put together), 5 the animations, 6..9 and 11 a bust-up's, 10 the faces, 12 the hit areas,
           13 a battle map's.
    chunk 2: count, size mode (1: shown as they are; else doubled), kind (1: 16-bit pixels; 0: through the
           palette), 10 bytes not read; then a 16-byte record a picture: width, height, format, palette (16 bits
           each), offset (from the end of the records), packed size (32 bits). format's bits 4..7 = 1: packed
           (LZSS, a 4,096-byte window that starts as zeros, written from 0xFEE; a flag byte, its bits from the
           lowest: 1 a byte as it is, 0 two bytes: a position's low 8 bits, then its high 4 and a length - 3);
           its low 4 bits the depth (5: 16 bits; 0, 1: 4; 2..4: 8).
    kind 1's pixels: 16 bits, little-endian, row by row: bit 15 transparent, else red, green, blue of 5 bits
           (red highest).

All but one of the game's 2,059 files are kind 1, and this tool edits only those: the PNG is RGBA, any colours
(kept to 5 bits a channel), and a pixel is transparent or not (alpha under 128 is transparent). Pure cyan
(0, 255, 255) is the game's colour key and also comes out transparent on screen: don't paint with it.

A picture whose pixels are unchanged keeps its packed bytes, so a sheet decoded and encoded again gives the file
it came from, byte for byte; --force packs every picture again (roundtrip does, and compares). The sidecar holds
the whole original file (packed, base64), so it and the PNG are all encode needs: it is the game's data, keep it
out of any repository.

PNGs read: 8 bits a channel, grey, RGB, palette (with tRNS) or with alpha, not interlaced. Standard library only.
"""
import argparse
import base64
import hashlib
import json
import os
import struct
import sys
import zlib
from pathlib import Path

MAGIC = b"SEGA SPRED"


class InputError(ValueError):
    """A file given is not what this can read (not a .SPR, a PNG of the wrong kind, a damaged sidecar): the
    message names the file and says what was expected. The commands end with it on one line."""

SHEET_WIDTH = 1024      # a sheet's pictures are put in rows no wider than this (or than the widest picture)
SHEET_GAP = 4


# ---------------------------------------------------------------------------------------------------------- LZSS

def lzss_decode(src: bytes, count: int) -> bytes:
    """As the game's LzssDecode: count bytes out of src."""
    ring = bytearray(4096)
    out = bytearray()
    r = 0xFEE
    i = 0
    n = len(src)
    flags = 0
    bits = 0
    try:
        while len(out) < count:
            if bits == 0:
                flags = src[i]; i += 1
                bits = 8
            if flags & 1:
                c = src[i]; i += 1
                out.append(c)
                ring[r] = c
                r = (r + 1) & 0xFFF
            else:
                j = src[i] | (src[i + 1] & 0xF0) << 4
                length = (src[i + 1] & 15) + 3
                i += 2
                if j + length <= 4096 and r + length <= 4096 and (j + length <= r or j >= r + length):
                    piece = ring[j:j + length]
                    ring[r:r + length] = piece
                    out += piece
                    r = (r + length) & 0xFFF
                else:
                    for _ in range(length):
                        c = ring[j]
                        ring[r] = c
                        out.append(c)
                        j = (j + 1) & 0xFFF
                        r = (r + 1) & 0xFFF
            flags >>= 1
            bits -= 1
    except IndexError:
        pass
    if len(out) < count:
        out += bytes(count - len(out))
    return bytes(out[:count])


def lzss_encode(data: bytes) -> bytes:
    """Haruhiko Okumura's LZSS.C (1989), with the window starting as zeros: what the game's files were packed
    with (it gives the files' own bytes back)."""
    N, F, THRESHOLD = 4096, 18, 2
    NIL = N
    text = bytearray(N + F - 1)
    lson = [NIL] * (N + 1)
    rson = [NIL] * (N + 257)
    dad = [NIL] * (N + 1)
    out = bytearray()
    size = len(data)
    if size == 0:
        return b""
    match = [0, 0]   # position, length

    def insert(r):
        p = N + 1 + text[r]
        rson[r] = lson[r] = NIL
        length = 0
        position = 0
        cmp = 1
        key = text[r:r + F]
        while True:
            if cmp >= 0:
                if rson[p] != NIL:
                    p = rson[p]
                else:
                    rson[p] = r; dad[r] = p
                    match[0] = position; match[1] = length
                    return
            else:
                if lson[p] != NIL:
                    p = lson[p]
                else:
                    lson[p] = r; dad[r] = p
                    match[0] = position; match[1] = length
                    return
            other = text[p:p + F]
            if other == key:
                i = F
            else:
                i = 1
                while key[i] == other[i]:
                    i += 1
                cmp = key[i] - other[i]
            if i > length:
                position = p
                length = i
                if i >= F:
                    break
        match[0] = position; match[1] = length
        dad[r] = dad[p]; lson[r] = lson[p]; rson[r] = rson[p]
        dad[lson[p]] = r; dad[rson[p]] = r
        if rson[dad[p]] == p:
            rson[dad[p]] = r
        else:
            lson[dad[p]] = r
        dad[p] = NIL

    def delete(p):
        if dad[p] == NIL:
            return
        if rson[p] == NIL:
            q = lson[p]
        elif lson[p] == NIL:
            q = rson[p]
        else:
            q = lson[p]
            if rson[q] != NIL:
                while True:
                    q = rson[q]
                    if rson[q] == NIL:
                        break
                rson[dad[q]] = lson[q]; dad[lson[q]] = dad[q]
                lson[q] = lson[p]; dad[lson[p]] = q
            rson[q] = rson[p]; dad[rson[p]] = q
        dad[q] = dad[p]
        if rson[dad[p]] == p:
            rson[dad[p]] = q
        else:
            lson[dad[p]] = q
        dad[p] = NIL

    code = bytearray(1)
    mask = 1
    s = 0
    r = N - F
    length = min(F, size)
    text[r:r + length] = data[:length]
    pos = length
    for i in range(1, F + 1):
        insert(r - i)
    insert(r)
    while length > 0:
        if match[1] > length:
            match[1] = length
        if match[1] <= THRESHOLD:
            match[1] = 1
            code[0] |= mask
            code.append(text[r])
        else:
            code.append(match[0] & 0xFF)
            code.append(((match[0] >> 4) & 0xF0) | (match[1] - (THRESHOLD + 1)))
        mask = (mask << 1) & 0xFF
        if mask == 0:
            out += code
            code = bytearray(1)
            mask = 1
        last = match[1]
        i = 0
        while i < last and pos < size:
            delete(s)
            c = data[pos]; pos += 1
            text[s] = c
            if s < F - 1:
                text[s + N] = c
            s = (s + 1) & (N - 1)
            r = (r + 1) & (N - 1)
            insert(r)
            i += 1
        while i < last:
            i += 1
            delete(s)
            s = (s + 1) & (N - 1)
            r = (r + 1) & (N - 1)
            length -= 1
            if length:
                insert(r)
    out += code   # (the packer the game's files were made with writes the last flag byte even with nothing after it)
    return bytes(out)


# ----------------------------------------------------------------------------------------------------------- PNG

def png_write(path, width: int, height: int, rgba: bytes, level: int = 6) -> None:
    Path(path).write_bytes(png_bytes(width, height, rgba, level))


def png_bytes(width: int, height: int, rgba: bytes, level: int = 6) -> bytes:
    def chunk(kind: bytes, body: bytes) -> bytes:
        return struct.pack(">I", len(body)) + kind + body + struct.pack(">I", zlib.crc32(kind + body))
    stride = width * 4
    rows = b"".join(b"\0" + rgba[y * stride:(y + 1) * stride] for y in range(height))
    return (b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", width, height, 8, 6, 0, 0, 0))
            + chunk(b"IDAT", zlib.compress(rows, level)) + chunk(b"IEND", b""))


def png_read(source) -> tuple[int, int, bytes]:
    """(width, height, RGBA bytes). 8 bits a channel; grey, RGB, palette, with or without alpha; not interlaced."""
    data = source if isinstance(source, (bytes, bytearray)) else Path(source).read_bytes()
    if data[:8] != b"\x89PNG\r\n\x1a\n":
        raise InputError("not a PNG file")
    at = 8
    idat = []
    palette = b""
    trns = None
    header = None
    while at + 8 <= len(data):
        size, kind = struct.unpack(">I4s", data[at:at + 8])
        body = data[at + 8:at + 8 + size]
        at += 12 + size
        if kind == b"IHDR" and len(body) == 13:
            header = struct.unpack(">IIBBBBB", body)
        elif kind == b"PLTE":
            palette = body
        elif kind == b"tRNS":
            trns = body
        elif kind == b"IDAT":
            idat.append(body)
        elif kind == b"IEND":
            break
    if header is None:
        raise InputError("a damaged PNG file (no header)")
    width, height, depth, colour, _, _, interlace = header
    if depth != 8 or interlace or colour not in (0, 2, 3, 4, 6):
        raise InputError(f"PNG of {depth} bits, colour type {colour}{', interlaced' if interlace else ''}: save it "
                         "with 8 bits a channel (RGB, RGBA, grey or palette), not interlaced")
    channels = {0: 1, 2: 3, 3: 1, 4: 2, 6: 4}[colour]
    stride = width * channels
    try:
        raw = zlib.decompress(b"".join(idat))
    except zlib.error:
        raw = b""
    if len(raw) < (stride + 1) * height:
        raise InputError("a damaged PNG file (cut short, or its pixels can't be unpacked): save it again")
    pixels = bytearray(stride * height)
    previous = bytes(stride)
    at = 0
    for y in range(height):
        kind = raw[at]
        row = bytearray(raw[at + 1:at + 1 + stride])
        at += 1 + stride
        if kind == 1:
            for c in range(channels):   # each channel is a running sum of its own bytes
                acc = 0
                for i in range(c, stride, channels):
                    acc = (acc + row[i]) & 255
                    row[i] = acc
        elif kind == 2:
            for i in range(stride):
                row[i] = (row[i] + previous[i]) & 255
        elif kind == 3:
            for i in range(stride):
                left = row[i - channels] if i >= channels else 0
                row[i] = (row[i] + ((left + previous[i]) >> 1)) & 255
        elif kind == 4:
            for i in range(stride):
                a = row[i - channels] if i >= channels else 0
                b = previous[i]
                c = previous[i - channels] if i >= channels else 0
                p = a + b - c
                pa, pb, pc = abs(p - a), abs(p - b), abs(p - c)
                row[i] = (row[i] + (a if pa <= pb and pa <= pc else b if pb <= pc else c)) & 255
        elif kind != 0:
            raise InputError("a damaged PNG file (unknown filter): save it again")
        pixels[y * stride:(y + 1) * stride] = row
        previous = row
    count = width * height
    rgba = bytearray(count * 4)
    if colour == 6:
        rgba[:] = pixels
    elif colour == 2:
        rgba[0::4] = pixels[0::3]; rgba[1::4] = pixels[1::3]; rgba[2::4] = pixels[2::3]
        if trns and len(trns) >= 6:   # one colour is transparent
            key = bytes((trns[1], trns[3], trns[5]))
            alpha = bytearray(b"\xff") * count
            start = pixels.find(key)
            while start != -1:
                if start % 3 == 0:
                    alpha[start // 3] = 0
                start = pixels.find(key, start + 1)
            rgba[3::4] = alpha
        else:
            rgba[3::4] = b"\xff" * count
    elif colour == 0:
        rgba[0::4] = pixels; rgba[1::4] = pixels; rgba[2::4] = pixels; rgba[3::4] = b"\xff" * count
    elif colour == 4:
        grey = pixels[0::2]
        rgba[0::4] = grey; rgba[1::4] = grey; rgba[2::4] = grey; rgba[3::4] = pixels[1::2]
    else:
        entries = len(palette) // 3
        table = [bytes(palette[i * 3 + c] if i < entries else 0 for i in range(256)) for c in range(3)]
        alpha = bytes((trns[i] if trns and i < len(trns) else 255) for i in range(256))
        pixels = bytes(pixels)
        for c in range(3):
            rgba[c::4] = pixels.translate(table[c])
        rgba[3::4] = pixels.translate(alpha)
    return width, height, bytes(rgba)


# -------------------------------------------------------------------------------------- 16-bit pixels <-> RGBA

_UP5 = [(v << 3) | (v >> 2) for v in range(32)]
_T_RED = bytes(_UP5[(hi >> 2) & 31] for hi in range(256))
_T_ALPHA = bytes(0 if hi & 0x80 else 255 for hi in range(256))
_T_BLUE = bytes(_UP5[lo & 31] for lo in range(256))
_T_GREEN_HI = bytes((hi & 3) << 3 for hi in range(256))
_T_GREEN_LO = bytes(lo >> 5 for lo in range(256))
_T_UP5 = bytes(_UP5[v & 31] for v in range(256))
_T_DOWN = bytes(v >> 3 for v in range(256))
_T_R_HI = bytes((v >> 3) << 2 for v in range(256))
_T_G_HI = bytes(v >> 6 for v in range(256))
_T_G_LO = bytes(((v >> 3) << 5) & 255 for v in range(256))
_T_A_HI = bytes(0x80 if v < 128 else 0 for v in range(256))
_T_OPAQUE_MASK = bytes(0 if hi & 0x80 else 255 for hi in range(256))
_T_HI_CANON = bytes(0x80 if hi & 0x80 else hi for hi in range(256))


def _or(a: bytes, b: bytes) -> bytes:
    return (int.from_bytes(a, "little") | int.from_bytes(b, "little")).to_bytes(len(a), "little")


def _and(a: bytes, b: bytes) -> bytes:
    return (int.from_bytes(a, "little") & int.from_bytes(b, "little")).to_bytes(len(a), "little")


def pixels_to_rgba(data: bytes) -> bytes:
    lo, hi = data[0::2], data[1::2]
    rgba = bytearray(len(lo) * 4)
    rgba[0::4] = hi.translate(_T_RED)
    rgba[1::4] = _or(hi.translate(_T_GREEN_HI), lo.translate(_T_GREEN_LO)).translate(_T_UP5)
    rgba[2::4] = lo.translate(_T_BLUE)
    rgba[3::4] = hi.translate(_T_ALPHA)
    return bytes(rgba)


def rgba_to_pixels(rgba: bytes) -> bytes:
    r, g, b, a = rgba[0::4], rgba[1::4], rgba[2::4], rgba[3::4]
    out = bytearray(len(r) * 2)
    out[0::2] = _or(g.translate(_T_G_LO), b.translate(_T_DOWN))
    out[1::2] = _or(_or(r.translate(_T_R_HI), g.translate(_T_G_HI)), a.translate(_T_A_HI))
    return bytes(out)


def canonical(data: bytes) -> bytes:
    """The pixels with every transparent one made the same: what two pictures are compared by."""
    lo, hi = data[0::2], data[1::2]
    out = bytearray(len(data))
    out[0::2] = _and(lo, hi.translate(_T_OPAQUE_MASK))
    out[1::2] = hi.translate(_T_HI_CANON)
    return bytes(out)


def palette_colours(chunk: bytes) -> list[tuple[int, int, int]]:
    """Chunk 1's colours as the game's DecodeSpr reads them (for the kind 0 pictures)."""
    mode = struct.unpack(">H", chunk[2:4])[0]
    colours = []
    at = 16
    while at + 2 <= min(len(chunk), 0x1000) and len(colours) < 0x800:
        w = struct.unpack(">H", chunk[at:at + 2])[0]
        at += 2
        if mode == 4:
            at += 2
            r, g, b = 0, 0, 0
        elif mode == 3:
            r, g, b = w >> 11, (w >> 6) & 31, w & 31
        elif mode == 2:
            r, g, b = (w >> 10) & 31, (w >> 5) & 31, w & 31
        elif mode == 1:
            r, g, b = (w >> 7) & 30, (w >> 3) & 30, (w >> 2) & 3
        else:
            b, g, r = (w >> 10) & 31, (w >> 5) & 31, w & 31
        colours.append((r << 3, g << 3, b << 3))
    return colours


# ------------------------------------------------------------------------------------------------- the .SPR file

class Picture:
    __slots__ = ("index", "width", "height", "format", "palette", "offset", "packed_size", "state")

    @property
    def packed(self) -> bool:
        return (self.format >> 4) & 15 == 1

    @property
    def bits(self) -> int:
        return {0: 4, 1: 4, 2: 8, 3: 8, 4: 8, 5: 16, 6: 24}.get(self.format & 15, 0)


class Spr:
    def __init__(self, data: bytes):
        if data[:len(MAGIC)] != MAGIC:
            raise InputError("not a .SPR file (it does not start with \"SEGA SPRED\")")
        if len(data) < 0x100:
            raise InputError(f"not a whole .SPR file (only {len(data)} bytes)")
        self.data = data
        self.chunks = [list(struct.unpack(">4i", data[16 + i * 16:32 + i * 16])) for i in range(15)]
        self.by_id = {c[2]: c for c in self.chunks if c[2]}
        for offset, size, cid, _ in self.chunks:    # (every file of the game has its chunks whole)
            if cid and (offset < 0 or size < 0 or offset + size > len(data)
                        or (cid == 2 and (size < 16 or (struct.unpack(">H", data[offset:offset + 2])[0] + 1) * 16 > size))):
                raise InputError(f"not a whole .SPR file (cut short or damaged: chunk {cid} is said to end at "
                                 f"{offset + size}, the file has {len(data)} bytes)")
        self.pictures: list[Picture] = []
        self.count = self.size_mode = self.kind = 0
        self.sound = True       # the picture table makes sense
        if 2 in self.by_id:
            offset, size = self.by_id[2][0], self.by_id[2][1]
            self.count, self.size_mode, self.kind = struct.unpack(">HHH", data[offset:offset + 6])
            base = (self.count + 1) * 16
            for i in range(self.count):
                p = Picture()
                p.index = i
                (p.width, p.height, p.format, p.palette, p.offset,
                 p.packed_size) = struct.unpack(">HHHHii", data[offset + 16 + i * 16:offset + 32 + i * 16])
                if p.width == 0 or p.height == 0:
                    p.state = "empty"
                elif (p.offset < 0 or p.packed_size <= 0 or base + p.offset + p.packed_size > size
                      or (self.kind == 1 and p.packed and p.bits != 16) or self.kind not in (0, 1)
                      or (self.kind == 0 and p.bits not in (4, 8))
                      or (not p.packed and p.packed_size < p.width * p.height * (2 if self.kind else 1)
                          * (1 if p.bits != 4 or self.kind else 0.5))):
                    p.state = "bad"     # (some files' first record is not a picture's: the game never asks for it)
                    self.sound = False
                else:
                    p.state = "ok"
                self.pictures.append(p)

    def packed_bytes(self, p: Picture) -> bytes:
        start = self.by_id[2][0] + (self.count + 1) * 16 + p.offset
        return self.data[start:start + p.packed_size]

    def raw(self, p: Picture) -> bytes:
        """The picture's pixels as the file has them, unpacked."""
        data = self.packed_bytes(p)
        if self.kind == 1:
            size = p.width * p.height * 2
        else:
            size = p.width * p.height * p.bits // 8
        return lzss_decode(data, size) if p.packed else data[:size]

    def rgba(self, p: Picture) -> bytes:
        raw = self.raw(p)
        if self.kind == 1:
            return pixels_to_rgba(raw)
        colours = palette_colours(self.data[self.by_id[1][0]:self.by_id[1][0] + self.by_id[1][1]])
        out = bytearray()
        if p.bits == 4:
            row = (p.width + 1) // 2
            for y in range(p.height):
                for x in range(p.width):
                    v = raw[y * row + x // 2]
                    v = v & 15 if x & 1 else v >> 4
                    out += bytes((*colours[(v + p.palette) % len(colours)], 255)) if v else b"\0\0\0\0"
        else:
            for v in raw:
                out += bytes((*colours[(v + p.palette) % len(colours)], 255)) if v else b"\0\0\0\0"
        return bytes(out)

    def rebuilt(self, packed: dict[int, bytes]) -> bytes:
        """The file with some pictures' packed bytes replaced (index -> bytes, already packed, format kept)."""
        if not packed:
            return self.data
        offset, size = self.by_id[2][0], self.by_id[2][1]
        base = (self.count + 1) * 16
        table = bytearray(self.data[offset:offset + base])
        body = bytearray()
        for p in self.pictures:
            if p.state != "ok":
                continue
            data = packed.get(p.index)
            if data is None:
                data = self.packed_bytes(p)
            body += bytes(-len(body) % 8)   # each picture starts on a multiple of 8, as the game's files have them
            struct.pack_into(">ii", table, 16 + p.index * 16 + 8, len(body), len(data))
            body += data
        chunk = bytes(table) + bytes(body)
        out = bytearray(self.data[:0x100])
        rest = bytearray()
        for i, (o, s, cid, pad) in enumerate(self.chunks):
            if not cid:
                continue
            piece = chunk if cid == 2 else self.data[o:o + s]
            struct.pack_into(">4i", out, 16 + i * 16, 0x100 + len(rest), len(piece), cid, pad)
            rest += piece
        return bytes(out + rest)


# ------------------------------------------------------------------------------------------- sheets and sidecars

def layout(spr: Spr) -> tuple[int, int, dict[int, tuple[int, int]]]:
    """Where each picture goes on the PNG: (width, height, index -> (x, y))."""
    shown = [p for p in spr.pictures if p.state == "ok"]
    if len(shown) == 1:
        return shown[0].width, shown[0].height, {shown[0].index: (0, 0)}
    limit = max([SHEET_WIDTH] + [p.width + 2 * SHEET_GAP for p in shown])
    places = {}
    x = y = SHEET_GAP
    row = 0
    width = 0
    for p in shown:
        if x + p.width + SHEET_GAP > limit and x > SHEET_GAP:
            x = SHEET_GAP
            y += row + SHEET_GAP
            row = 0
        places[p.index] = (x, y)
        x += p.width + SHEET_GAP
        width = max(width, x)
        row = max(row, p.height)
    return max(width, 1), y + row + SHEET_GAP, places


def blit(sheet: bytearray, sheet_width: int, x: int, y: int, width: int, height: int, rgba: bytes) -> None:
    for row in range(height):
        at = ((y + row) * sheet_width + x) * 4
        sheet[at:at + width * 4] = rgba[row * width * 4:(row + 1) * width * 4]


def crop(rgba: bytes, sheet_width: int, x: int, y: int, width: int, height: int) -> bytes:
    return b"".join(rgba[((y + row) * sheet_width + x) * 4:((y + row) * sheet_width + x + width) * 4]
                    for row in range(height))


_DIGITS = {"0": "111101101101111", "1": "010110010010111", "2": "111001111100111", "3": "111001111001111",
           "4": "101101111001001", "5": "111100111001111", "6": "111100111101111", "7": "111001001001001",
           "8": "111101111101111", "9": "111101111001111"}


def guide(width: int, height: int, sheet: bytes, spr: Spr, places: dict[int, tuple[int, int]]) -> bytes:
    """The sheet over grey, each picture framed in red with its number above its corner."""
    out = bytearray(sheet)
    alpha = sheet[3::4]
    for c, shade in enumerate((96, 96, 96)):   # transparent pixels grey
        channel = bytearray(sheet[c::4])
        start = alpha.find(0)
        while start != -1:
            end = start
            while end < len(alpha) and alpha[end] == 0:
                end += 1
            channel[start:end] = bytes([shade]) * (end - start)
            start = alpha.find(0, end)
        out[c::4] = channel
    out[3::4] = b"\xff" * (width * height)

    def dot(x, y, colour=(255, 0, 0, 255)):
        if 0 <= x < width and 0 <= y < height:
            out[(y * width + x) * 4:(y * width + x) * 4 + 4] = bytes(colour)
    for p in spr.pictures:
        if p.index not in places:
            continue
        x, y = places[p.index]
        for i in range(-1, p.width + 1):
            dot(x + i, y - 1); dot(x + i, y + p.height)
        for i in range(-1, p.height + 1):
            dot(x - 1, y + i); dot(x + p.width, y + i)
        if p.width >= 4 * len(str(p.index)) and p.height >= 7:
            for n, digit in enumerate(str(p.index)):
                for i, bit in enumerate(_DIGITS[digit]):
                    dot(x + 1 + n * 4 + i % 3, y + 1 + i // 3, (255, 255, 0, 255) if bit == "1" else (0, 0, 0, 255))
    return bytes(out)


def decode(source: Path, out: Path, game: Path | None = None, level: int = 6) -> dict | None:
    data, spr = read_spr(source)
    shown = [p for p in spr.pictures if p.state == "ok"]
    if not shown:
        return None
    width, height, places = layout(spr)
    sheet = bytearray(width * height * 4)
    for p in shown:
        x, y = places[p.index]
        blit(sheet, width, x, y, p.width, p.height, spr.rgba(p))
    out.mkdir(parents=True, exist_ok=True)
    name = source.stem
    png_write(out / (name + ".png"), width, height, bytes(sheet), level)
    if len(shown) > 1:
        png_write(out / (name + ".guide.png"), width, height, guide(width, height, bytes(sheet), spr, places), level)
    relative = source.name
    if game:
        try:
            relative = str(source.resolve().relative_to(game.resolve()))
        except ValueError:
            pass
    sidecar = {
        "format": "sw1-spr-1",
        "file": relative.replace("/", "\\"),
        "size": len(data),
        "sha1": hashlib.sha1(data).hexdigest(),
        "png": name + ".png",
        "png_size": [width, height],
        "sheet": len(shown) > 1,
        "chunks": [c[2] for c in spr.chunks if c[2]],
        "size_mode": spr.size_mode,
        "kind": spr.kind,
        "editable": spr.kind == 1,
        "colours": "RGBA, 5 bits a channel are kept; alpha under 128 is transparent; pure cyan (0,255,255) is "
                   "the game's colour key and shows transparent" if spr.kind == 1 else "through the file's palette",
        "pictures": [{"index": p.index, "x": places[p.index][0], "y": places[p.index][1], "width": p.width,
                      "height": p.height, "format": p.format} for p in shown],
        "empty_pictures": sum(1 for p in spr.pictures if p.state == "empty"),
        "original": base64.b64encode(zlib.compress(data, 6)).decode("ascii"),
    }
    (out / (name + ".json")).write_text(json.dumps(sidecar, indent=1), encoding="utf-8")
    return sidecar


def read_spr(path: Path) -> tuple[bytes, Spr]:
    """A .SPR file: (its bytes, what is in it). An InputError names the file."""
    if not path.is_file():
        raise InputError(f"{path}: not a file: give one of the game's .SPR files")
    data = path.read_bytes()
    try:
        return data, Spr(data)
    except InputError as error:
        raise InputError(f"{path}: {error}") from None


def read_sidecar(path: Path) -> tuple[dict, Spr]:
    """A sidecar that decode wrote, and the original file kept in it. An InputError says what is wrong with it."""
    again = "decode the .SPR again and put your PNG beside the new sidecar"
    if not path.is_file():
        raise InputError(f"{path}: not a file: give a sidecar (the NAME.json that decode wrote beside NAME.png)")
    try:
        sidecar = json.loads(path.read_text(encoding="utf-8"))
    except ValueError:      # (not UTF-8, or not JSON)
        raise InputError(f"{path}: not a sidecar (it can't be read as JSON): {again}") from None
    if not isinstance(sidecar, dict) or sidecar.get("format") != "sw1-spr-1":
        raise InputError(f"{path}: not a sidecar that decode wrote (no \"format\": \"sw1-spr-1\" in it)")
    try:
        original = zlib.decompress(base64.b64decode(sidecar["original"]))
        whole = hashlib.sha1(original).hexdigest() == sidecar["sha1"]
    except (KeyError, TypeError, ValueError, zlib.error):   # no such entry, not text, not base64, not packed data
        whole = False
    if not whole:
        raise InputError(f"{path}: the original file kept in the sidecar is damaged: {again}")
    try:
        spr = Spr(original)
    except InputError as error:
        raise InputError(f"{path}: the original file kept in the sidecar is {error}: {again}") from None

    def number(value) -> bool:
        return isinstance(value, int) and not isinstance(value, bool) and value >= 0
    size, pictures, name, file = (sidecar.get(key) for key in ("png_size", "pictures", "png", "file"))
    sound = bool(isinstance(name, str) and name and Path(name).name == name and isinstance(file, str) and file
                 and isinstance(size, list) and len(size) == 2 and all(number(v) for v in size)
                 and isinstance(pictures, list))
    if sound:   # the file's path in the game: build writes it under its OUT folder, nowhere else
        sound = ":" not in file and all(part not in ("", ".", "..") for part in file.replace("\\", "/").split("/"))
    for entry in pictures if sound else []:
        sound = bool(isinstance(entry, dict) and all(number(entry.get(key)) for key in ("index", "x", "y"))
                     and entry["index"] < len(spr.pictures) and spr.pictures[entry["index"]].state == "ok"
                     and entry["x"] + spr.pictures[entry["index"]].width <= size[0]
                     and entry["y"] + spr.pictures[entry["index"]].height <= size[1])
        if not sound:
            break
    if not sound:
        raise InputError(f"{path}: the sidecar's entries are damaged (the PNG's name and size, the file's path, "
                         f"the pictures' places): {again}")
    return sidecar, spr


def encode(sidecar_path: Path, force: bool = False) -> tuple[bytes, list[int], Spr]:
    """The .SPR made from a sidecar and its PNG: (the file, the pictures that were packed again, the original).
    An InputError names the PNG or the sidecar that can't be used, and nothing is made."""
    sidecar, spr = read_sidecar(sidecar_path)
    png = sidecar_path.parent / sidecar["png"]
    if not png.is_file():
        raise InputError(f"{png}: not there: the sidecar {sidecar_path.name} goes with a PNG of that name beside it")
    try:
        width, height, rgba = png_read(png)
    except InputError as error:
        raise InputError(f"{png}: {error}") from None
    if [width, height] != sidecar["png_size"]:
        raise InputError(f"{png}: is {width}x{height}, must stay {sidecar['png_size'][0]}x"
                         f"{sidecar['png_size'][1]} (each picture keeps its place and size)")
    changed = {}
    for entry in sidecar["pictures"]:
        p = spr.pictures[entry["index"]]
        piece = crop(rgba, width, entry["x"], entry["y"], p.width, p.height)
        if spr.kind != 1:
            if piece != spr.rgba(p):
                raise InputError(f"{png}: picture {p.index} changed, and this file's pictures go "
                                 "through a palette: not supported (put the picture back as it was)")
            continue
        pixels = rgba_to_pixels(piece)
        raw = spr.raw(p)
        same = canonical(pixels) == canonical(raw)
        if same and not force:
            continue
        if same:
            pixels = raw   # (the transparent pixels' unseen bits as they were)
        changed[p.index] = lzss_encode(pixels) if p.packed else pixels
    if force:   # only the pictures whose bytes come out different are replaced
        changed = {i: d for i, d in changed.items() if d != spr.packed_bytes(spr.pictures[i])}
    return spr.rebuilt(changed), sorted(changed), spr


# ------------------------------------------------------------------------------------------------------ commands

def command_info(args) -> int:
    for name in args.files:
        data, spr = read_spr(Path(name))
        print(f"{name}: {len(data)} bytes, {data[:16]!r}")
        for o, s, cid, pad in spr.chunks:
            if cid:
                print(f"  chunk {cid:2}: offset {o:#x}, {s} bytes")
        print(f"  pictures: {spr.count}, size mode {spr.size_mode}, kind {spr.kind}")
        for p in spr.pictures:
            if p.state != "empty" or args.verbose:
                print(f"    {p.index:4}: {p.width}x{p.height} format {p.format:#x} palette {p.palette} "
                      f"offset {p.offset} packed {p.packed_size} {p.state}")
    return 0


def command_decode(args) -> int:
    for name in args.files:
        sidecar = decode(Path(name), Path(args.out), Path(args.game) if args.game else None)
        print(f"{name}: " + (f"{len(sidecar['pictures'])} pictures, {sidecar['png_size'][0]}x"
                              f"{sidecar['png_size'][1]}" if sidecar else "no pictures"))
    return 0


def command_encode(args) -> int:
    data, changed, _ = encode(Path(args.sidecar), args.force)
    out = Path(args.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    write_whole(out, data)
    print(f"{out}: {len(data)} bytes, {len(changed)} pictures packed again")
    return 0


def write_whole(path: Path, data: bytes) -> None:
    """Write a file so that it is never there half-written: beside it first, then in its place."""
    beside = path.with_name(path.name + ".part")
    beside.write_bytes(data)
    os.replace(beside, path)


def said(error: Exception) -> str:
    """One line for an input that is not what was expected: an InputError says it itself; an OSError is a file that
    can't be read or written."""
    if isinstance(error, OSError):
        return f"ERROR {error.filename or ''}: {error.strerror or error}"
    return f"ERROR {error}"


def command_build(args) -> int:
    work, out = Path(args.work), Path(args.out)
    if not work.is_dir():
        print(f"ERROR {work}: not a folder: give the folder with the PNGs and their sidecars (.json) that decode wrote")
        return 1
    if out.exists() and not out.is_dir():
        print(f"ERROR {out}: not a folder: give the folder the .SPR files are written to (the game's ENGLISH folder)")
        return 1
    # OUT is the folder of replacements (GAME\ENGLISH), never the game's own: files are written and removed there
    if any((out / name).exists() for name in ("SAKURA1", "SAKURA2", "SAKURA3", "ADVcore.exe")) and out.name.upper() != "ENGLISH":
        print(f"ERROR {out} looks like the game's own folder: give its ENGLISH folder ({out / 'ENGLISH'})")
        return 1
    built = same = failed = 0
    with_sidecar = set()    # the PNGs a sidecar goes with
    for path in sorted(work.rglob("*.json")):
        try:
            sidecar = json.loads(path.read_text(encoding="utf-8"))
        except (ValueError, OSError):
            sidecar = None      # (encode says what is wrong with it)
        if sidecar is not None and (not isinstance(sidecar, dict) or sidecar.get("format") != "sw1-spr-1"):
            continue            # another program's .json
        if sidecar and isinstance(sidecar.get("png"), str):
            with_sidecar.add((path.parent / sidecar["png"]).resolve())
        with_sidecar.add(path.with_suffix(".png").resolve())
        try:
            data, changed, _ = encode(path)
        except (InputError, OSError) as error:
            # nothing of this file is written: one made by an earlier build stays as it is
            print(said(error))
            failed += 1
            continue
        target = out / sidecar["file"].replace("\\", "/")
        if not changed and not args.all:
            same += 1
            if target.exists():   # edited once, put back since
                target.unlink()
                print(f"{sidecar['file']}: as the original again, removed from {out}")
            continue
        target.parent.mkdir(parents=True, exist_ok=True)
        write_whole(target, data)
        built += 1
        print(f"{sidecar['file']}: {len(changed)} pictures changed -> {target}")
    for path in sorted(work.rglob("*.png")):   # a picture whose sidecar is gone can't be built: say so
        if not path.name.endswith(".guide.png") and path.resolve() not in with_sidecar:
            print(f"ERROR {path}: no sidecar ({path.stem}.json, written by decode) beside it: decode the .SPR again "
                  "and put this PNG beside the new sidecar, or move the PNG out of the folder")
            failed += 1
    print(f"{built} files written to {out}, {same} unchanged" + (f", {failed} NOT built (see each ERROR above)" if failed else ""))
    return 1 if failed else 0


def roundtrip_one(name: str, pixels_only: bool = False) -> tuple[str, str, int, int]:
    """Decode to a PNG, read the PNG, pack every picture again: (file, result, pictures, pictures packed the same)."""
    import tempfile
    try:
        data = Path(name).read_bytes()
        spr = Spr(data)
        shown = [p for p in spr.pictures if p.state == "ok"]
        if not shown or spr.kind != 1:
            return name, "skipped (no 16-bit pictures)" if shown else "skipped (no picture that can be read)", 0, 0
        with tempfile.TemporaryDirectory() as folder:
            decode(Path(name), Path(folder), level=1)
            sidecar = Path(folder) / (Path(name).stem + ".json")
            plain, changed, _ = encode(sidecar)
            if plain != data or changed:
                return name, "DIFFERENT unedited", len(shown), 0
            if pixels_only:
                return name, "identical (pictures kept)", len(shown), len(shown)
            forced, changed, _ = encode(sidecar, force=True)
        if forced == data:
            return name, "identical", len(shown), len(shown)
        again = Spr(forced)
        for p, q in zip(spr.pictures, again.pictures):
            if p.state == "ok" and (q.state != "ok" or spr.raw(p) != again.raw(q)):
                return name, f"DIFFERENT pixels in picture {p.index}", len(shown), len(shown) - len(changed)
        for cid, (o, s, _, _) in spr.by_id.items():
            if cid != 2 and again.data[again.by_id[cid][0]:again.by_id[cid][0] + again.by_id[cid][1]] != data[o:o + s]:
                return name, f"DIFFERENT chunk {cid}", len(shown), len(shown) - len(changed)
        return name, "same pixels, packed differently", len(shown), len(shown) - len(changed)
    except Exception as error:   # a test: every file gets an answer
        return name, f"ERROR {type(error).__name__}: {error}", 0, 0


def _roundtrip_job(job):
    return roundtrip_one(*job)


def command_roundtrip(args) -> int:
    files = []
    for name in args.files:
        path = Path(name)
        if path.is_dir():
            files += sorted(str(p) for p in path.rglob("*") if p.suffix.upper() == ".SPR")
        else:
            files.append(str(path))
    if args.part:
        index, count = (int(v) for v in args.part.split("/"))
        files = files[index::count]
    results = {}
    log = open(args.log, "a", encoding="utf-8") if args.log else None
    jobs = [(name, args.pixels) for name in files]
    if args.jobs > 1:
        import multiprocessing
        with multiprocessing.Pool(args.jobs) as pool:
            answers = pool.imap_unordered(_roundtrip_job, jobs)
            for name, result, pictures, same in answers:
                results[name] = (result, pictures, same)
                if log:
                    log.write(f"{result}\t{pictures}\t{same}\t{name}\n"); log.flush()
    else:
        for job in jobs:
            name, result, pictures, same = roundtrip_one(*job)
            results[name] = (result, pictures, same)
            if log:
                log.write(f"{result}\t{pictures}\t{same}\t{name}\n"); log.flush()
    counts = {}
    for name, (result, pictures, same) in sorted(results.items()):
        key = result.split(" in picture")[0].split(":")[0]
        counts.setdefault(key, [0, 0, 0])
        counts[key][0] += 1; counts[key][1] += pictures; counts[key][2] += same
        if result.startswith(("DIFFERENT", "ERROR")):
            print(f"{name}: {result}")
    for key, (n, pictures, same) in sorted(counts.items()):
        print(f"{n:5} files {key} ({pictures} pictures, {same} packed to the same bytes)")
    return 1 if any(k.startswith(("DIFFERENT", "ERROR")) for k in counts) else 0


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    commands = parser.add_subparsers(dest="command", required=True)
    c = commands.add_parser("info"); c.add_argument("files", nargs="+"); c.add_argument("--verbose", action="store_true")
    c.set_defaults(run=command_info)
    c = commands.add_parser("decode"); c.add_argument("files", nargs="+"); c.add_argument("out")
    c.add_argument("--game", help="the game's folder: the sidecar names the file relative to it")
    c.set_defaults(run=command_decode)
    c = commands.add_parser("encode"); c.add_argument("sidecar"); c.add_argument("out")
    c.add_argument("--force", action="store_true", help="pack every picture again")
    c.set_defaults(run=command_encode)
    c = commands.add_parser("build"); c.add_argument("work"); c.add_argument("out")
    c.add_argument("--all", action="store_true", help="write the unchanged files too")
    c.set_defaults(run=command_build)
    c = commands.add_parser("roundtrip"); c.add_argument("files", nargs="+")
    c.add_argument("--jobs", type=int, default=1); c.add_argument("--log")
    c.add_argument("--part", help="I/N: every Nth file from the Ith")
    c.add_argument("--pixels", action="store_true", help="don't pack again: only decode, PNG, and compare")
    c.set_defaults(run=command_roundtrip)
    args = parser.parse_args()
    try:
        return args.run(args)
    except (InputError, OSError) as error:      # an input that is not what was expected: one line, not a traceback
        print(said(error))
        return 1


if __name__ == "__main__":
    sys.exit(main())
