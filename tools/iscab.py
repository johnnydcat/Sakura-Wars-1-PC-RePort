#!/usr/bin/env python3
"""Read the files out of an InstallShield cabinet set (data1.hdr, data1.cab, data2.cab ...), as the game's DVD has.

    python tools/iscab.py FOLDER              lists the files
    python tools/iscab.py FOLDER OUT          writes them all under OUT

For InstallShield 6 and newer (the DVD's is 11). Each file's MD5 is in the cabinet and is checked.
The format is as the unshield project documents it. Standard library only.
"""
import hashlib
import struct
import sys
import zlib
from pathlib import Path

SIGNATURE = 0x28635349   # "ISc("
SPLIT, OBFUSCATED, COMPRESSED, INVALID = 1, 2, 4, 8
CHUNK = 1 << 20


class CabError(Exception):
    pass


class File:
    def __init__(self, index, name, flags, size, packed, offset, md5, volume):
        self.index, self.name, self.flags, self.size, self.packed = index, name, flags, size, packed
        self.offset, self.md5, self.volume = offset, md5, volume


def version_of(data: bytes) -> int:
    signature, version = struct.unpack_from("<II", data, 0)
    if signature != SIGNATURE:
        raise CabError("not an InstallShield cabinet")
    top = version >> 24
    major = (version >> 12) & 15 if top == 1 else (version & 0xffff) // 100 if top in (2, 4) else 0
    if major < 6:
        raise CabError(f"an InstallShield {major} cabinet: only 6 and newer are read")
    return major


def text(data: bytes, at: int) -> str:
    return data[at:data.index(b"\0", at)].decode("cp932")


class Cabinet:
    """The cabinet set in a folder: .files, and read(file) giving its bytes in pieces."""

    def __init__(self, folder: Path, name: str = "data"):
        self.folder, self.name = Path(folder), name
        header = self.folder / f"{name}1.hdr"
        if not header.exists():
            raise CabError(f"{header} is missing")
        data = header.read_bytes()
        self.version = version_of(data)
        desc = struct.unpack_from("<I", data, 12)[0]
        table = desc + struct.unpack_from("<I", data, desc + 0x0c)[0]
        directories, = struct.unpack_from("<I", data, desc + 0x1c)
        count, table2 = struct.unpack_from("<II", data, desc + 0x28)
        folders = [text(data, table + o) for o in struct.unpack_from(f"<{directories}I", data, table)]
        self.files: list[File] = []
        for n in range(count):
            at = table + table2 + n * 0x57
            flags, size, packed, offset = struct.unpack_from("<HQQQ", data, at)
            md5 = data[at + 0x1a:at + 0x2a]
            name_at, directory = struct.unpack_from("<IH", data, at + 0x3a)
            volume, = struct.unpack_from("<H", data, at + 0x55)
            if flags & INVALID or not name_at:
                continue
            path = "\\".join(p for p in (folders[directory], text(data, table + name_at)) if p)
            self.files.append(File(n, path, flags, size, packed, offset, md5, volume))

    def volume(self, number: int, index: int):
        """Volume `number` opened where file `index`'s bytes are in it: (file, bytes of the file here)."""
        path = self.folder / f"{self.name}{number}.cab"
        if not path.exists():
            raise CabError(f"{path} is missing")
        f = open(path, "rb")
        head = f.read(20 + 0x40)
        version_of(head)
        (_, _, first, last, first_at, _, _, _, first_packed, _, last_at, _, _, _, last_packed, _) = \
            struct.unpack_from("<16I", head, 20)
        return f, first, last, first_at, first_packed, last_at, last_packed

    def packed(self, file: File):
        """The file's bytes as they are in the cabinet, across its volumes, in pieces."""
        left, number, seed = file.packed, file.volume, 0
        while left:
            f, first, last, first_at, first_packed, last_at, last_packed = self.volume(number, file.index)
            with f:
                if not file.flags & SPLIT:
                    at, here = file.offset, left
                elif file.index == last and last_at != 0x7fffffff and number == file.volume:
                    at, here = last_at, last_packed
                elif file.index == first:
                    at, here = first_at, first_packed
                else:
                    at, here = file.offset, left
                here = min(here, left)
                f.seek(at)
                while here:
                    piece = f.read(min(here, CHUNK))
                    if not piece:
                        raise CabError(f"{file.name}: its volume ends too soon")
                    here -= len(piece)
                    left -= len(piece)
                    if file.flags & OBFUSCATED:
                        piece = bytes((((b ^ 0xd5) >> 2 | (b ^ 0xd5) << 6) - (seed + n) % 0x47) & 255
                                      for n, b in enumerate(piece))
                        seed += len(piece)
                    yield piece
            number += 1

    def read(self, file: File):
        """The file's own bytes, in pieces; its size and MD5 are checked at the end."""
        digest, total = hashlib.md5(), 0
        if not file.flags & COMPRESSED:
            source = self.packed(file)
        else:
            def blocks():   # each: a 16-bit length, then that much raw deflate data
                buffer = bytearray()
                for piece in self.packed(file):
                    buffer += piece
                    at = 0
                    while len(buffer) - at >= 2:
                        length = buffer[at] | buffer[at + 1] << 8
                        if len(buffer) - at - 2 < length:
                            break
                        yield zlib.decompressobj(-15).decompress(bytes(buffer[at + 2:at + 2 + length]) + b"\0")
                        at += 2 + length
                    del buffer[:at]
                if buffer:
                    raise CabError(f"{file.name}: its compressed data is cut short")
            source = blocks()
        for piece in source:
            digest.update(piece)
            total += len(piece)
            yield piece
        if total != file.size:
            raise CabError(f"{file.name}: {total} bytes come out, {file.size} expected")
        if any(file.md5) and digest.digest() != file.md5:
            raise CabError(f"{file.name}: its checksum (MD5) is wrong: the disc can't be read well")


def main() -> int:
    if len(sys.argv) not in (2, 3):
        sys.exit(__doc__.split("\n\n")[1].rstrip())
    try:
        cab = Cabinet(Path(sys.argv[1]))
        for file in cab.files:
            if len(sys.argv) == 2:
                print(f"{file.size:>11} {file.flags:>2} {file.volume} {file.name}")
            else:
                out = Path(sys.argv[2]) / file.name.replace("\\", "/")
                out.parent.mkdir(parents=True, exist_ok=True)
                with open(out, "wb") as f:
                    for piece in cab.read(file):
                        f.write(piece)
    except CabError as e:
        sys.exit(f"iscab.py: {e}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
