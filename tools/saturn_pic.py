#!/usr/bin/env python3
"""The Saturn discs' pictures with text, drawn as PNGs: the reference for redrawing the PC game's (tools/english_set.py).

    python tools/saturn_pic.py streams DISC.iso FILE [--least BYTES]
    python tools/saturn_pic.py probe DISC.iso FILE OUT.png --at OFFSET [--packed] [--skip N] [--size N]
                               --kind bitmap|glyphs|cells|screen|rgb|sheet [--width W] [--bits 4|8] [--map OFFSET] [--scale N]
    python tools/saturn_pic.py set ORIGINAL_DISC1.iso TRANSLATED_DISC1.iso OUT_FOLDER
                               [--original2 ORIGINAL_DISC2.iso --translated2 TRANSLATED_DISC2.iso] [--only NAME ...]

What the pictures are kept as on the Saturn (worked out from the discs; places are those of the Japanese game and
of the English translation v2.1):

- packed: the programs (SAKURA, SAKURA1/LOGO.SH2, SAKURA2/SLG.BIN and WKLnn.BIN, SAKURA3/*.BIN) and the .DAT
  files (ICATALL.DAT, OMALL.DAT: packed pieces, each from a multiple of 0x800; LOADBGR.DAT: one) pack their
  pictures with one routine (`unpack`: flag bits from a byte's low end; 1: a byte as it is; 0 0: two bits of
  length - 2 and a byte back; 0 1: 13 bits back and 3 of length - 2, or a third byte; two zero bytes: the end).
  `streams` finds every packed piece of a file (slow: it tries each even place).
- a screen: a piece of 8x8 cells of 4 bits a pixel, then a piece of 40x28 32-bit numbers, the cell of each place
  (bit 30: mirrored, bit 31: upside down). The seven cautions and the two staff screens of LOGO.SH2.
  (TITLEn.BIN and LOAD.BIN are screens of 8 bits a pixel, not packed, with their colours: tools/english_set.py.)
- glyphs: 16x16 pictures of 4 bits a pixel one after another: the letters and words the programs write their
  menus with (the translation made English words of them, two or more glyphs a word).
- a bitmap: rows of 4 or 8 bits a pixel, of a width the program knows (found here by trying).
- a sheet: a table (count; 16 bytes a picture: width, height, 4 or 8 bits, a colour number, place, size) and
  the pictures' rows after it: the battles' pictures in WKLnn.BIN, most as they are, some packed.
- rgb: 16 bits a pixel (bit 15 set, then blue, green, red of 5 bits): LOADBGR.DAT, 320x224.

The colours of the 4- and 8-bit pictures are set by the programs and are not looked for: those are drawn in
greys (the darkest is the pictures' transparent 0). They are a reference for the words and their layout, not for
the colours. `set` writes every picture of the table below, the translation's and (where it has one in the same
form) the original's, as OUT_FOLDER/saturn_en/NAME.png and saturn_jp/NAME.png, and returns what it wrote to
tools/english_set.py. The pictures are the discs' owner's: OUT_FOLDER must be outside any repository.
Standard library only.
"""
import argparse
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import spr                                          # noqa: E402
from saturn_iso import InputError, Iso, failure     # noqa: E402


def unpack(data: bytes, at: int, limit: int = 1 << 21) -> tuple[bytes, int]:
    """The Saturn programs' unpacking (as tools/english_minigames.py has it): (the bytes, where the packed piece
    ends). A ValueError if the data runs out, points before its start or gives more than `limit`."""
    out = bytearray()
    flags = left = 0
    try:
        while True:
            if not left:
                flags, left = data[at], 8
                at += 1
            left -= 1
            if flags & 1:
                flags >>= 1
                out.append(data[at])
                at += 1
                continue
            flags >>= 1
            if not left:
                flags, left = data[at], 8
                at += 1
            left -= 1
            far = flags & 1
            flags >>= 1
            if far:
                low, high = data[at], data[at + 1]
                at += 2
                if not (low or high):
                    return bytes(out), at
                back = ((high << 8 | low) >> 3) - 8192
                if low & 7:
                    length = (low & 7) + 2
                else:
                    length = data[at] + 1
                    at += 1
            else:
                length = 0
                for _ in range(2):
                    if not left:
                        flags, left = data[at], 8
                        at += 1
                    left -= 1
                    length = length << 1 | flags & 1
                    flags >>= 1
                length += 2
                back = data[at] - 256
                at += 1
            if len(out) + back < 0:
                raise ValueError("packed data points before its start")
            for _ in range(length):
                out.append(out[back])
            if len(out) > limit:
                raise ValueError("packed data unpacks to too much")
    except IndexError:
        raise ValueError("packed data runs past the file's end") from None


def streams(data: bytes, least: int = 256) -> list[tuple[int, int, bytes]]:
    """Every packed piece of a file that unpacks to `least` bytes or more: (where, its end, the bytes)."""
    found = []
    at = 0
    while at < len(data) - 4:
        if data[at] & 1:        # (a piece starts with a byte as it is)
            try:
                out, end = unpack(data, at)
            except ValueError:
                out = b""
            if len(out) >= least and len(out) > (end - at) * 1.2:
                found.append((at, end, out))
                at = (end + 1) // 2 * 2
                continue
        at += 2
    return found


# ------------------------------------------------------------------------------------------------- drawing

def nibbles(data: bytes) -> bytes:
    out = bytearray(len(data) * 2)
    out[0::2] = bytes(b >> 4 for b in data)
    out[1::2] = bytes(b & 15 for b in data)
    return bytes(out)


def bitmap(data: bytes, width: int, bits: int) -> tuple[int, int, bytes]:
    """(width, height, a byte a pixel)"""
    pixels = nibbles(data) if bits == 4 else data
    height = len(pixels) // width
    return width, height, pixels[:width * height]


def tiles(data: bytes, bits: int, side: int, columns: int) -> tuple[int, int, bytes]:
    """Pictures of side x side one after another, put on a sheet `columns` wide."""
    pixels = nibbles(data) if bits == 4 else data
    count = len(pixels) // (side * side)
    rows = (count + columns - 1) // columns
    out = bytearray(columns * side * rows * side)
    for i in range(count):
        for y in range(side):
            at = ((i // columns) * side + y) * columns * side + (i % columns) * side
            out[at:at + side] = pixels[(i * side + y) * side:(i * side + y + 1) * side]
    return columns * side, rows * side, bytes(out)


def screen(cells: bytes, places: bytes, columns: int = 40) -> tuple[int, int, bytes]:
    """A screen of 8x8 cells of 4 bits a pixel and its map of 32-bit numbers."""
    pixels = nibbles(cells)
    count = len(places) // 4
    rows = count // columns
    out = bytearray(columns * 8 * rows * 8)
    for i, word in enumerate(struct.unpack(f">{count}I", places[:count * 4])[:rows * columns]):
        cell = pixels[(word & 0xFFFF) * 64:(word & 0xFFFF) * 64 + 64]
        if len(cell) < 64:
            continue
        for y in range(8):
            row = cell[y * 8:y * 8 + 8]
            if word & 0x40000000:
                row = row[::-1]
            at = ((i // columns) * 8 + (7 - y if word & 0x80000000 else y)) * columns * 8 + (i % columns) * 8
            out[at:at + 8] = row
    return columns * 8, rows * 8, bytes(out)


def sprites(data: bytes) -> list[tuple[int, int, int, bytes]]:
    """A sheet with its table (the battles' WKLnn.BIN, raw or packed): a count (16 bits) and 14 bytes, then 16 bytes
    a picture: width, height, 4 (8 bits a pixel) or 0 (4), a colour number (16 bits each), where its pixels are
    after the table and how many bytes (32 bits each). -> (width, height, bits, a byte a pixel) each; [] if the
    data is not such a sheet."""
    count = struct.unpack(">H", data[:2])[0]
    out = []
    if not count or 16 + count * 16 > len(data) or any(data[2:16]):
        return []
    for i in range(count):
        width, height, _, _, where, size = struct.unpack(">HHHHII", data[16 + i * 16:32 + i * 16])
        if not width or not height or size not in (width * height // 2, width * height):
            return []
        body = data[16 + count * 16 + where:16 + count * 16 + where + size]
        if len(body) < size:
            return []
        bits = 8 if size == width * height else 4
        out.append((width, height, bits, nibbles(body) if bits == 4 else body))
    return out


def sheet(data: bytes, across: int = 640) -> tuple[int, int, bytes]:
    """The pictures of a sheet side by side in rows (RGBA, each in its own greys)."""
    places = []
    x = y = row = 0
    for width, height, bits, pixels in sprites(data):
        if x and x + width > across:
            x, y, row = 0, y + row + 2, 0
        places.append((x, y, width, height, grey_rgba(pixels, bits)))
        x += width + 2
        row = max(row, height)
    if not places:
        return 0, 0, b""
    total_w = max(p[0] + p[2] for p in places)
    total_h = max(p[1] + p[3] for p in places)
    out = bytearray(bytes((40, 40, 70, 255)) * total_w * total_h)
    for x, y, width, height, rgba in places:
        spr.blit(out, total_w, x, y, width, height, rgba)
    return total_w, total_h, bytes(out)


def grey_rgba(pixels: bytes, bits: int) -> bytes:
    """Greys: 0 (transparent on the Saturn) black, the others from dark to white."""
    top = 15 if bits == 4 else 255
    table = [bytes((0, 0, 0, 255))] + [bytes((v, v, v, 255)) for v in (40 + min(i, top) * 215 // top for i in range(1, 256))]
    return b"".join(table[v] for v in pixels)


def rgb(data: bytes, width: int) -> tuple[int, int, bytes]:
    count = len(data) // 2 // width * width
    out = bytearray()
    for word in struct.unpack(f">{count}H", data[:count * 2]):
        out += bytes(((word & 31) * 33 >> 2, (word >> 5 & 31) * 33 >> 2, (word >> 10 & 31) * 33 >> 2, 255))
    return width, count // width, bytes(out)


def enlarge(width: int, height: int, rgba: bytes, scale: int) -> tuple[int, int, bytes]:
    if scale == 1:
        return width, height, rgba
    out = bytearray()
    for y in range(height):
        row = rgba[y * width * 4:(y + 1) * width * 4]
        wide = b"".join(row[x:x + 4] * scale for x in range(0, len(row), 4))
        out += wide * scale
    return width * scale, height * scale, bytes(out)


def colours(data: bytes) -> list[bytes]:
    """256 colours of 15 bits (blue highest), as the full-screen pictures have them."""
    out = []
    for word in struct.unpack(">256H", data[:512]):
        out.append(bytes(((word & 31) * 33 >> 2, (word >> 5 & 31) * 33 >> 2, (word >> 10 & 31) * 33 >> 2, 255)))
    return out


def draw(data: bytes, kind: str, width: int = 0, bits: int = 4, places: bytes = b"", scale: int = 1, palette=None):
    """(width, height, RGBA) of a piece of picture data."""
    if kind == "rgb":
        w, h, rgba = rgb(data, width or 320)
    elif kind == "sheet":
        w, h, rgba = sheet(data, width or 640)
    else:
        if kind == "screen":
            w, h, pixels = screen(data, places)
            bits = 4
        elif kind == "glyphs":
            w, h, pixels = tiles(data, 4, 16, width or 16)
            bits = 4
        elif kind == "cells":
            w, h, pixels = tiles(data, bits, 8, width or 40)
        else:
            w, h, pixels = bitmap(data, width, bits)
        rgba = b"".join(palette[v] for v in pixels) if palette else grey_rgba(pixels, bits)
    return enlarge(w, h, rgba, scale)


def stack(pictures: list) -> tuple[int, int, bytes]:
    """Pictures one under another (a thin line between them)."""
    width = max(w for w, _, _ in pictures)
    out = bytearray()
    height = 0
    for n, (w, h, rgba) in enumerate(pictures):
        if n:
            out += bytes((90, 90, 120, 255)) * width * 2
            height += 2
        for y in range(h):
            out += rgba[y * w * 4:(y + 1) * w * 4] + bytes((0, 0, 0, 255)) * (width - w)
        height += h
    return width, height, bytes(out)


# ------------------------------------------------------------------------------------------------- the table

# A piece: (the file, where in the translation, where in the original (None: it has none in this form), packed,
#           bytes to pass over, how many to take (0: all), kind, width, bits, the map's place (screens: en, jp), scale)
def piece(file, en, jp, kind, width=0, bits=4, packed=True, skip=0, size=0, places=None, scale=1, palette=None):
    return {"file": file, "en": en, "jp": jp, "kind": kind, "width": width, "bits": bits, "packed": packed,
            "skip": skip, "size": size, "places": places, "scale": scale, "palette": palette}


L, S, I = "SAKURA1/LOGO.SH2", "SAKURA", "SAKURA1/ICATALL.DAT"

# name -> (what it is, its pieces). tools/english_set.py's list names these beside the PC files.
PICTURES = {
    **{f"caution{n}": ("a caution screen (memory, discs)", [piece(L, at, at, "screen", places=(places, places))])
       for n, (at, places) in enumerate(((0x6700, 0x7C8C), (0x819C, 0x9248), (0x962C, 0xA6B8), (0xAAA0, 0xB7D8),
                                         (0xBB00, 0xCB40), (0xCF18, 0xE224), (0xE6F4, 0xF990)), 1)},
    "staff1": ("the staff screen shown with the opening", [piece(L, 0x32EDC, 0x32EDC, "screen", places=(0x349C8, 0x349C8))]),
    "staff2": ("the title's line shown with the opening", [piece(L, 0x35924, 0x35924, "screen", places=(0x35C30, 0x35C30))]),
    "title_menu": ("the title menu's words (glyphs)", [piece(L, 0xFF20, 0xFF20, "glyphs", 20, scale=2)]),
    "playbill": ("the playbill window", [piece(L, 0x10808, 0x10808, "bitmap", 208, 8, scale=2)]),
    "system_windows": ("the item and system windows' frames, with their tabs",
                       [piece(S, 0x5940C, 0x5940C, "bitmap", 224, scale=2), piece(S, 0x595BC, 0x595BC, "bitmap", 112, scale=2)]),
    "system_words": ("the system menu's and the options' words (glyphs)",
                     [piece(S, 0x59700, 0x59700, "glyphs", 20, scale=2), piece(S, 0x59878, 0x59878, "glyphs", 20, scale=2),
                      piece(S, 0x5B320, 0x5B320, "glyphs", 20, scale=2)]),
    "eyecatch_words": ("the eye-catch's menu words (glyphs)", [piece(I, 0x2800, 0x2800, "glyphs", 15, scale=2)]),
    "trust_plates": ("the trust display's plates", [piece(I, 0x8800, 0x8800, "bitmap", 144, 8, scale=2)]),
    "trust_words": ("the trust display's names and words (glyphs)", [piece(I, 0x13800, 0x13800, "glyphs", 16, scale=2)]),
    "loading": ("the loading screen's picture", [piece("SAKURA1/LOADBGR.DAT", 0, 0, "rgb", 320)]),
    "ending_text": ("the ending pictures' small text picture (the same in the five xx_CG.BIN)",
                    [piece("SAKURA1/AI_CG.BIN", 0x552A4, 0x552A4, "cells", 16, 8, packed=False, size=0x1000, scale=2,
                           palette=0x54F64)]),
}

# The minigames' programs keep their pictures as they are, rows of 4 bits a pixel, with no table this tool reads:
# each run of bytes the translation changed is drawn at the width that fits its rows best (`changed`).
MINIGAMES = ("MINICOOK", "MINIHANA", "MINIMAIG", "MINISHOT", "MINISLOT", "MINISOJI", "MINISWIM", "HANAMAIN")


# ------------------------------------------------------------------------------- pictures found by comparing

def best_width(pixels: bytes, widths) -> int:
    """The width at which a row is most like the one under it; of two that fit alike, the narrower."""
    scored = []
    for width in widths:
        rows = len(pixels) // width
        if rows < 2:
            continue
        upper, lower = pixels[:(rows - 1) * width:3], pixels[width:rows * width:3]
        scored.append((sum(1 for x, y in zip(upper, lower) if x != y) / max(1, len(upper)), width))
    if not scored:
        return 0
    scored.sort()
    score, width = scored[0]
    for other_score, other in scored[1:4]:
        if width % other == 0 and other_score < score * 1.25:
            score, width = other_score, other
    return width


def changed(original: bytes, translated: bytes, least: int = 300, gap: int = 256) -> list[tuple[int, int, str, int]]:
    """The runs of bytes two files of one size differ in, as pictures of 4 bits a pixel: (start, size, kind,
    width). The width is found by trying; the start is put where the emptiest columns come to the edge (or, for
    16x16 glyphs, where their first and last rows are emptiest). A guess: a picture may come out cut or sheared."""
    if len(original) != len(translated):
        return []
    runs = []
    start = last = None
    for i in (i for i in range(len(original)) if original[i] != translated[i]):
        if start is None:
            start = last = i
        elif i - last > gap:
            runs.append((start, last + 1))
            start = last = i
        else:
            last = i
    if start is not None:
        runs.append((start, last + 1))
    out = []
    for a, b in runs:
        if b - a < least:
            continue
        width = best_width(nibbles(translated[a:b]), range(16, 330, 8))
        if not width:
            continue
        if width == 16:
            edges = []
            for k in range(16):
                at = max(0, a - 128 + k * 8)
                pixels = nibbles(translated[at:b + 128])
                edges.append((sum(1 for t in range(len(pixels) // 256) for x in range(16)
                                  if pixels[t * 256 + x] or pixels[t * 256 + 240 + x]), at))
            at = min(edges)[1]
            out.append((at, (b - at + 127) // 128 * 128, "glyphs", 20))
        else:
            row = width // 2
            at = max(0, a - row)
            pixels = nibbles(translated[at:b + row])
            columns = [0] * width
            for y in range(len(pixels) // width):
                for x, v in enumerate(pixels[y * width:(y + 1) * width]):
                    if v:
                        columns[x] += 1
            cut = min(range(0, width, 8), key=lambda x: sum(columns[(x + k) % width] for k in range(-4, 4)))
            at = max(0, at + cut // 2 - row)
            out.append((at, ((b - at + row - 1) // row + 1) * row, "bitmap", width))
    return out


def minigame(original: Iso, translated: Iso, name: str):
    """The pictures the translation changed in a minigame's program: {"saturn_en": picture, "saturn_jp": picture}."""
    file = f"SAKURA3/{name}.BIN"
    if file not in original.files or file not in translated.files:
        return {}
    jp, en = original.read(file), translated.read(file)
    packed = [(at, end) for at, end, _ in streams(en)]      # (the packed pieces are the talk's fonts: not drawn)
    found = [run for run in changed(jp, en) if not any(run[0] < end and at < run[0] + run[1] for at, end in packed)]
    out = {}
    for which, data in (("saturn_en", en), ("saturn_jp", jp)):
        drawn = [draw(data[at:at + size], kind, width, 4, scale=2) for at, size, kind, width in found]
        if drawn:
            out[which] = stack(drawn)
    return out


def tables(data: bytes) -> list[int]:
    """Where the sheets with a table are in a battle's file (not packed): each one's start."""
    found = []
    at = 16
    while at + 16 <= len(data):
        count = 0
        total = 0
        k = at
        while k + 16 <= len(data):
            width, height, _, _, where, size = struct.unpack(">HHHHII", data[k:k + 16])
            if not (width and width % 8 == 0 and width <= 512 and 0 < height <= 512
                    and size in (width * height // 2, width * height) and where == total):
                break
            total += size
            count += 1
            k += 16
        if count >= 3 and struct.unpack(">H", data[at - 16:at - 14])[0] == count:
            found.append(at - 16)
            at = k + total
            at += at % 2
        else:
            at += 2
    return found


def battle(originals: list, translateds: list) -> dict:
    """The battles' pictures the translation changed, from every SAKURA2/WKLnn.BIN and FACEnn.BIN of the discs
    given: the sheets that are there as they are (the commands, the status panel, the windows: "battle_panels")
    and the pictures of the packed ones (the names of the units and of their special attacks, a set a battle:
    "battle_names"), each once. name -> {"saturn_en": picture, "saturn_jp": picture}."""
    import hashlib
    panels = {"saturn_en": [], "saturn_jp": []}
    names = {"saturn_en": [], "saturn_jp": []}
    seen = set()
    for original, translated in zip(originals, translateds):
        for file in sorted(translated.files):
            if not file.startswith(("SAKURA2/WKL", "SAKURA2/FACE")) or file not in original.files:
                continue
            jp, en = original.read(file), translated.read(file)
            if jp == en:
                continue
            for at_jp, at_en in zip(tables(jp), tables(en)):
                one = {}
                for which, data, at in (("saturn_jp", jp, at_jp), ("saturn_en", en, at_en)):
                    count = struct.unpack(">H", data[at:at + 2])[0]
                    last = struct.unpack(">II", data[at + count * 16 + 8:at + count * 16 + 16])
                    one[which] = data[at:at + 16 + count * 16 + last[0] + last[1]]
                mark = hashlib.sha1(one["saturn_en"]).digest()
                if one["saturn_jp"] == one["saturn_en"] or mark in seen:
                    continue
                seen.add(mark)
                for which in one:
                    panels[which].append(sheet(one[which]))
            packed = {}
            for which, data in (("saturn_jp", jp), ("saturn_en", en)):
                packed[which] = [p for _, _, out in streams(data, 64) for p in sprites(out)]
            for which, other in (("saturn_en", "saturn_jp"), ("saturn_jp", "saturn_en")):
                others = {p[3] for p in packed[other]}
                for width, height, bits, pixels in packed[which]:
                    mark = hashlib.sha1(which.encode() + pixels).digest()
                    if pixels in others or mark in seen:
                        continue
                    seen.add(mark)
                    names[which].append((width, height, grey_rgba(pixels, bits)))
    out = {}
    for which in panels:
        if panels[which]:
            out.setdefault("battle_panels", {})[which] = stack(panels[which])
        if names[which]:
            x = y = row = 0
            places = []
            for width, height, rgba in names[which]:
                if x and x + width > 400:
                    x, y, row = 0, y + row + 2, 0
                places.append((x, y, width, height, rgba))
                x += width + 4
                row = max(row, height)
            total_w, total_h = max(p[0] + p[2] for p in places), max(p[1] + p[3] for p in places)
            page = bytearray(bytes((40, 40, 70, 255)) * total_w * total_h)
            for x, y, width, height, rgba in places:
                spr.blit(page, total_w, x, y, width, height, rgba)
            out.setdefault("battle_names", {})[which] = enlarge(total_w, total_h, bytes(page), 2)
    return out


def read(iso: Iso, part: dict, which: str) -> bytes | None:
    """A piece's bytes from a disc (None: the original has none, or the disc is not as the table expects)."""
    at = part[which]
    if at is None or part["file"] not in iso.files:
        return None
    data = iso.read(part["file"])
    try:
        if part["packed"]:
            data, _ = unpack(data, at)
        else:
            data = data[at:]
    except ValueError:
        return None
    data = data[part["skip"]:]
    return data[:part["size"]] if part["size"] else data


def picture(iso: Iso, parts: list, which: str):
    """(width, height, RGBA) of a table entry from a disc, or None."""
    drawn = []
    for part in parts:
        data = read(iso, part, which)
        if not data:
            continue
        places = b""
        if part["places"]:
            places = read(iso, dict(part, en=part["places"][0], jp=part["places"][1], skip=0, size=0), which) or b""
        palette = None
        if part["palette"] is not None:
            palette = colours(iso.read(part["file"], part["palette"], 512))
        drawn.append(draw(data, part["kind"], part["width"], part["bits"], places, part["scale"], palette))
    return stack(drawn) if drawn else None


def write_set(originals: list, translateds: list, out: Path, only=None) -> dict:
    """Writes the table's pictures (from the first disc given), the minigames' and the battles' (from all);
    name -> {"saturn_en": path, "saturn_jp": path} (relative to out)."""
    made = {}
    for name, (_, parts) in PICTURES.items():
        for which, iso in (("saturn_en", translateds[0]), ("saturn_jp", originals[0])):
            drawn = picture(iso, parts, which[-2:])
            if drawn:
                made.setdefault(name, {})[which] = drawn
    for name in MINIGAMES:
        made[name] = minigame(originals[0], translateds[0], name)
    made.update(battle(originals, translateds))
    written = {}
    for name, pictures in made.items():
        if only and name not in only:
            continue
        for which, drawn in pictures.items():
            path = out / which / (name + ".png")
            path.parent.mkdir(parents=True, exist_ok=True)
            spr.png_write(path, *drawn)
            written.setdefault(name, {})[which] = path.relative_to(out).as_posix()
    return written


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    commands = parser.add_subparsers(dest="command", required=True)
    c = commands.add_parser("streams"); c.add_argument("iso"); c.add_argument("file")
    c.add_argument("--least", type=int, default=256)
    c = commands.add_parser("probe"); c.add_argument("iso"); c.add_argument("file"); c.add_argument("out")
    c.add_argument("--at", type=lambda v: int(v, 0), default=0); c.add_argument("--packed", action="store_true")
    c.add_argument("--skip", type=lambda v: int(v, 0), default=0); c.add_argument("--size", type=lambda v: int(v, 0), default=0)
    c.add_argument("--kind", default="bitmap", choices=["bitmap", "glyphs", "cells", "screen", "rgb", "sheet"])
    c.add_argument("--width", type=int, default=0); c.add_argument("--bits", type=int, default=4, choices=[4, 8])
    c.add_argument("--map", type=lambda v: int(v, 0)); c.add_argument("--scale", type=int, default=1)
    c = commands.add_parser("set"); c.add_argument("original"); c.add_argument("translated"); c.add_argument("out")
    c.add_argument("--original2"); c.add_argument("--translated2"); c.add_argument("--only", nargs="*")
    args = parser.parse_args()
    try:
        return run(args)
    except (InputError, OSError) as error:
        print(failure(error))
        return 1


def run(args) -> int:
    if args.command == "streams":
        for at, end, out in streams(Iso(args.iso).read(args.file), args.least):
            print(f"{at:#08x}  to {end:#08x}  {len(out):7} bytes")
    elif args.command == "probe":
        if args.kind == "bitmap" and not args.width:
            raise InputError("probe: a bitmap needs --width")
        part = piece(args.file, args.at, args.at, args.kind, args.width, args.bits, args.packed, args.skip, args.size,
                     (args.map, args.map) if args.map is not None else None, args.scale)
        made = picture(Iso(args.iso), [part], "en")
        if not made:
            raise InputError(f"{args.iso}: nothing that can be read at {args.at:#x} of {args.file}")
        Path(args.out).parent.mkdir(parents=True, exist_ok=True)
        spr.png_write(Path(args.out), *made)
        print(f"{args.out}: {made[0]}x{made[1]}")
    else:
        if bool(args.original2) != bool(args.translated2):
            raise InputError("set: give both --original2 and --translated2 (disc 2 of each), or neither")
        originals, translateds = [Iso(args.original)], [Iso(args.translated)]
        if args.original2:
            originals.append(Iso(args.original2)); translateds.append(Iso(args.translated2))
        written = write_set(originals, translateds, Path(args.out), args.only)
        print(f"{sum(len(v) for v in written.values())} pictures of {len(written)} in {args.out}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
