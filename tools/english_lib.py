"""What tools/english.py is built from: reading the Saturn discs and the two games' message tables.

Standard library only. Nothing here holds any of the game's text: it is all read from the user's own files.
"""
import os
import struct


# ---------------------------------------------------------------------------------------------------------------
# ISO 9660 (the Saturn discs' data track, 2048-byte sectors)

class Iso:
    """A disc image's files by path ("SAKURA1/0101TBL.BIN"), upper case, without the ";1"."""

    def __init__(self, path):
        self.path = path
        self.file = open(path, "rb")
        self.sector = 2048
        self.offset = 0
        head = self._read(16 * 2048, 2048)
        if head[1:6] != b"CD001":
            # a raw image: 2352-byte sectors, the data 16 bytes in
            self.sector, self.offset = 2352, 16
            head = self._read_sectors(16, 2048)
            if head[1:6] != b"CD001":
                raise ValueError("%s: not an ISO 9660 image" % path)
        root = head[156:190]
        self.files = {}
        self._walk(struct.unpack_from("<I", root, 2)[0], struct.unpack_from("<I", root, 10)[0], "")

    def _read(self, at, size):
        self.file.seek(at)
        return self.file.read(size)

    def _read_sectors(self, lba, size):
        if self.sector == 2048:
            return self._read(lba * 2048, size)
        out = bytearray()
        while len(out) < size:
            part = self._read(lba * self.sector + self.offset, 2048)
            if not part:
                raise ValueError("%s: the image ends before sector %d (cut short, or not a disc image)" % (self.file.name, lba))
            out += part
            lba += 1
        return bytes(out[:size])

    def _walk(self, lba, size, prefix):
        data = self._read_sectors(lba, size)
        at = 0
        while at < len(data):
            length = data[at]
            if length == 0:
                at = (at // 2048 + 1) * 2048   # (records don't cross sectors)
                continue
            record = data[at:at + length]
            at += length
            name = record[33:33 + record[32]]
            if name in (b"\x00", b"\x01"):
                continue
            name = name.decode("ascii", "replace").split(";")[0].rstrip(".").upper()
            extent, = struct.unpack_from("<I", record, 2)
            length, = struct.unpack_from("<I", record, 10)
            if record[25] & 2:
                self._walk(extent, length, prefix + name + "/")
            else:
                self.files[prefix + name] = (extent, length)

    def names(self, folder=None):
        if folder is None:
            return sorted(self.files)
        folder = folder.upper().rstrip("/") + "/"
        return sorted(n for n in self.files if n.startswith(folder) and "/" not in n[len(folder):])

    def has(self, name):
        return name.upper() in self.files

    def read(self, name):
        extent, length = self.files[name.upper()]
        return self._read_sectors(extent, length)


class Discs:
    """Several disc images taken as one: a file is read from the first that has it."""

    def __init__(self, paths):
        self.isos = [Iso(p) for p in paths]

    def names(self, folder=None):
        out = set()
        for iso in self.isos:
            out.update(iso.names(folder))
        return sorted(out)

    def has(self, name):
        return any(iso.has(name) for iso in self.isos)

    def read(self, name):
        for iso in self.isos:
            if iso.has(name):
                return iso.read(name)
        raise KeyError(name)

    def read_all(self, name):
        """The file from every disc that has it."""
        return [iso.read(name) for iso in self.isos if iso.has(name)]


def find_discs(folder):
    """The data tracks under a folder (one of "Saturn/Original", "Saturn/Translated"), or a list of images."""
    if isinstance(folder, (list, tuple)):
        return Discs(folder)
    if os.path.isfile(folder):
        return Discs([folder])
    found = []
    for root, _, files in sorted(os.walk(folder)):
        for name in sorted(files):
            lower = name.lower()
            if lower.endswith(".iso") or (lower.endswith(".bin") and "track 01" in lower) or lower.endswith(".img"):
                found.append(os.path.join(root, name))
    if not found:
        raise ValueError("%s: no disc image (.iso) found" % folder)
    return Discs(found)


# ---------------------------------------------------------------------------------------------------------------
# Message tables

class Message:
    __slots__ = ("id", "voice", "name", "text", "raw")

    def __init__(self, id, voice, name, text, raw=None):
        self.id = id          # the number the script asks for
        self.voice = voice    # None, or the voice's number
        self.name = name      # None, or the speaker's name (lip timing on the PC: see docs/english.md)
        self.text = text      # as the table has it (bytes; for the Saturn's Japanese tables a tuple of glyphs)
        self.raw = raw


def _words(data):
    return struct.unpack(">%dH" % (len(data) // 2), data[:len(data) // 2 * 2])


def _zstring16(data, at):
    """The bytes from at to a 16-bit zero on a word boundary... the PC's texts are read by lstrlen: to a zero byte."""
    end = data.find(b"\0", at)
    if end < 0:
        end = len(data)
    return data[at:end]


def parse_pc_table(data):
    """The PC's SSSSTBL.BIN / MnnMES.BIN: big-endian words. Word 0 the pairs' length in words (count * 2), word 1
    the names' offset (in words, after the pairs); then (id, position) pairs from word 2; at pairs' end + position:
    the voice (0: none, 0xFFFF: number 0), the name's offset (in words, from the names), then the text, to a zero
    byte. Returns the messages in the table's order."""
    w = _words(data)
    count, names = w[0], w[1]
    out = []
    for i in range(1, count // 2):
        id, pos = w[i * 2], w[i * 2 + 1]
        at = pos + count
        if at + 2 > len(w):
            continue
        voice = w[at]
        text = _zstring16(data, (at + 2) * 2)
        if voice == 0:
            out.append(Message(id, None, None, text))
        else:
            name = _zstring16(data, (w[at + 1] + names) * 2)
            out.append(Message(id, 0 if voice == 0xFFFF else voice, name, text))
    return out


def parse_saturn_jp_table(data):
    """The Saturn's Japanese SSSSTBL.BIN: the PC's layout, but the text is 16-bit glyph numbers into the scene's
    font (SSSSKNJ.BIN), ended by a zero word."""
    w = _words(data)
    count, names = w[0], w[1]
    out = []
    for i in range(1, count // 2):
        id, pos = w[i * 2], w[i * 2 + 1]
        at = pos + count
        if at + 2 > len(w):
            continue
        voice = w[at]
        end = at + 2
        while end < len(w) and w[end] != 0:
            end += 1
        text = tuple(w[at + 2:end])
        if voice == 0:
            out.append(Message(id, None, None, text))
        else:
            name = _zstring16(data, (w[at + 1] + names) * 2)
            out.append(Message(id, 0 if voice == 0xFFFF else voice, name, text))
    return out


def parse_saturn_en_table(data):
    """The translation's SSSSTBL.BIN: 32-bit big-endian. Long 0 half the pairs' length in bytes (count * 4), long 1
    the names' offset in bytes (after the pairs); then (id, position) pairs; at pairs' end + position (bytes): the
    voice and the name's offset (16 bits each), then the text: ASCII, 13 a new line, 0x85 an ellipsis, to a zero."""
    count, names = struct.unpack_from(">II", data, 0)
    base = count * 2
    out = []
    for i in range(1, count // 4):
        id, pos = struct.unpack_from(">II", data, i * 8)
        at = base + pos
        if at + 4 > len(data):
            continue
        voice, name_at = struct.unpack_from(">HH", data, at)
        text = _zstring16(data, at + 4)
        if voice == 0:
            out.append(Message(id, None, None, text))
        else:
            name = _zstring16(data, base + names + name_at)
            out.append(Message(id, 0 if voice == 0xFFFF else voice, name, text))
    return out
