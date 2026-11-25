#!/usr/bin/env python3
"""Give every game symbol one name per address, so the game's objects link, and keep the game's data in the
original program's order.

    python tools/canon.py config/symbols.json OUT_DIR @OBJECTS.rsp [--report FILE]

The game's source is a decompilation: a function or a global is known by its address (func_0041B470, D_0066DDA4)
or by the name config/symbols.json gives that address (func_0043FC00 is WinMain). Files declare each other's
functions with whatever types their own code needs (`int GetInputPressed(...);`), so in C++ one function has
several mangled names. The original build resolved every one of them by address; this does the same for any
32-bit COFF object, whichever compiler made it:

- Names. A symbol that stands for a game address (by the address in its name or by its real name, in C or C++
  spelling) becomes `_func_XXXXXXXX` / `_D_XXXXXXXX`, when some object given here defines that address. A symbol
  that stands for an address nothing here defines is library code or data the original program had linked in
  (rand, sprintf, c_dfDIKeyboard): a C++ spelling of a plain C name (`?sprintf@@YAHPADPBDZZ`, from a block-scope
  declaration) becomes the C name (`_sprintf`); anything else is left to the linker as it is. `keep` in
  symbols.json lists real names that are never renamed (WinMain: the runtime calls it by name).

- Addresses inside a global. Some code names an address in the middle of another file's global (D_00AF2362 is a
  byte of the battle's state, which starts at 0xAE3410). The original link resolved it by address; here the
  object that defines the global gets one more symbol, at the global's symbol plus the distance. Only where the
  global is known to reach that far (compile with /Gw: each global is a section of its own, so its size shows).

- Layout. Each of the game's globals (a section of its own, with /Gw) goes into a section named after its address
  (`.data$g00529468`): the linker sorts those names, so the game's data is laid out in the original's order. The
  gaps the original had between them (other objects' strings, alignment) are filled by sections of padding,
  written to OUT_DIR/_layout.obj, which must be linked too. So every global is as far from every other as in the
  original program (tools/layout.py checks it in the linked program's map), and code that runs past the end of
  one array into the next finds what it found there. A global that is zero here but among the original's
  initialised data (Visual C++ 6 put `= 0` there in some files) gets a section of zeros in its place.

- Bases. The start of each of the original's three blocks of data (constants, initialised data, zero data) gets
  a symbol (BASES below), at the front of the padding. Code can name the game's data by its distance from one
  of them instead of by a global's own symbol (tools/clangcc.py does, and says why). Every such address is
  checked here: it must be where the game's data is laid out. One that isn't (a constant the port defines
  itself, a library's) is given back its own symbol. Such an object lists the globals it means in a section
  (REFERENCES) that is only for this and the linker to see their symbols by: it is marked to be left out of the
  program.

- Narrow results. A function that returns a bool, a char or a short is renamed `_func_X$n`, and `_func_X` becomes
  a stub (OUT_DIR/_narrow.obj, linked too) that calls it and widens its result to 32 bits: the game's callers,
  which declare functions their own way, read the whole register (port/narrow.cpp).

- Checks (the report): an address nothing defines and no global reaches, the same address defined by several
  objects.

The objects are written to OUT_DIR under their own names. Standard library only.
"""
import bisect
import json
import re
import struct
import sys
from pathlib import Path

REF = re.compile(rb"(func|D)_([0-9A-Fa-f]{8})")
EXTERNAL, STATIC, WEAK = 2, 3, 105
CODE, INIT, UNINIT, COMDAT, READ, WRITE = 0x20, 0x40, 0x80, 0x1000, 0x40000000, 0x80000000
ALIGN = 0x00F00000
PAGE = 4096
DATA_END = 0x552000      # where the original program's initialised data ends and its zero data starts
# The original program's data: (where it starts, where it ends, the symbol that stands for its start in a build)
# of its constants (.rdata), its initialised data and its zero data (both .data).
BASES = ((0x51B000, 0x529000, "port_gdata_r"), (0x529000, DATA_END, "port_gdata_d"), (DATA_END, 0xB32000, "port_gdata_z"))
GROUPS = (b".rdata", b".data", b".bss")   # the section each of them is here, in BASES' order
DIR32 = 0x06
REFERENCES = b".pgnames"   # a section that only names symbols (tools/clangcc.py): not linked in
REMOVE = 0x800             # (IMAGE_SCN_LNK_REMOVE)
LAYOUT = "_layout.obj"   # the padding between the game's globals, written beside the objects
NARROW = "_narrow.obj"   # the stubs that widen the results of functions returning less than 32 bits
# a C++ function's return type in its mangled name (a free function, a method, a static method)
RETURNS = re.compile(rb"^\?[^@?]+(?:@[^@]+)*@@(?:Y[AGI]|[QAIU][AE][AEGI]|S[AG])(_N|[A-Z])")
WIDEN = {b"_N": 0, b"E": 0, b"D": 1, b"C": 1, b"G": 2, b"F": 3}   # bool, unsigned char; char; unsigned short; short


def key_of(name: bytes, real: dict) -> bytes | None:
    """The address key (func_XXXXXXXX / D_XXXXXXXX) a symbol stands for, or None."""
    if name.startswith((b".", b"__imp_", b"??_C@", b"__real@", b"__xmm@")):
        return None
    if m := REF.search(name):
        return m.group(1) + b"_" + m.group(2).upper()
    if name[:3] in (b"??0", b"??1"):  # constructor, destructor: CFoo::CFoo, CFoo::~CFoo
        scopes = name[3:].split(b"@@", 1)[0].split(b"@")[::-1]
        return real.get(b"::".join(scopes) + b"::" + b"~" * (name[2:3] == b"1") + scopes[-1])
    if name.startswith(b"??"):  # other operators and compiler-made things keep their names
        return None
    if name.startswith(b"?"):
        word, _, rest = name[1:].partition(b"@")
        scopes = [] if rest.startswith(b"@") else rest.split(b"@@", 1)[0].split(b"@")[::-1]
        if scopes and (key := real.get(b"::".join([*scopes, word]))) is not None:
            return key
        return real.get(word)
    word = (name[1:] if name[:1] in (b"_", b"@") else name).split(b"@", 1)[0]
    return real.get(word)


def padding(placed: list, lines: list, promoted: list) -> bytes:
    """An object of nothing but padding: one section for every gap between two of the game's globals that are
    neighbours in the original program, named so the linker puts it between them, and one in front of each group
    that reaches from where the original's block of data starts to the group's first global (it starts a page, as
    the original's block does, and has the block's symbol of BASES). With it every global of a group is as far
    from every other, and from its block's start, as in the original program."""
    sections = []   # (name, size, flags, symbols: [(name, offset)])
    # A global that is zero here (.bss) but among the original's initialised data: a section of zeros in its
    # place in .data, with its symbols (the object's own section stays, unnamed).
    for address, size, align, symbols in promoted:
        sections.append((b".data$g%08X" % address, size, INIT | READ | WRITE | align.bit_length() << 20, symbols))
    for group, (origin, _, base) in zip(GROUPS, BASES):
        mine = sorted(p for p in placed if p[0] == group)
        flags = (UNINIT if group == b".bss" else INIT) | READ | (0 if group == b".rdata" else WRITE)
        first = mine[0][1] if mine else origin + PAGE
        sections.append((group + b"$g00000000", first - origin, flags | 13 << 20, [(b"_" + base.encode(), 0)]))   # (13: 4096 bytes)
        for (_, a, size, where), (_, b, _, there) in zip(mine, mine[1:]):
            if b > a + size:
                sections.append((group + b"$g%08X" % (a + size), b - a - size, flags | 1 << 20, []))
            elif b < a + size:
                lines.append(f"OVERLAP: D_{a:08X} ({where}, {size:#x} bytes) reaches past D_{b:08X} ({there})")
    strings = bytearray(4)
    heads, raw, table, count = b"", b"", b"", 0
    at = 20 + 40 * len(sections)
    for number, (name, size, flags, symbols) in enumerate(sections, 1):
        ref = b"/%d" % len(strings)
        strings += name + b"\0"
        data = b"" if flags & UNINIT else bytes(size)
        heads += struct.pack("<8sIIIIIIHHI", ref, 0, 0, size, at + len(raw) if data else 0, 0, 0, 0, 0, flags)
        raw += data
        for symbol, offset in symbols:
            if len(symbol) <= 8:
                named = symbol.ljust(8, b"\0")
            else:
                named = struct.pack("<II", 0, len(strings))
                strings += symbol + b"\0"
            table += named + struct.pack("<IhHBB", offset, number, 0, EXTERNAL, 0)
            count += 1
    struct.pack_into("<I", strings, 0, len(strings))
    return (struct.pack("<HHIIIHH", 0x14C, len(sections), 0, at + len(raw), count, 0, 0) + heads + raw + table
            + bytes(strings))


class Obj:
    def __init__(self, path: Path):
        self.path = path
        data = path.read_bytes()
        machine, self.nsec = struct.unpack_from("<HH", data, 0)
        if machine != 0x14C:
            sys.exit(f"canon.py: {path}: not a 32-bit x86 COFF object (machine {machine:#x}; /GL or /bigobj?)")
        sym_at, self.count = struct.unpack_from("<II", data, 8)
        str_at = sym_at + 18 * self.count
        self.head = bytearray(data[:sym_at])
        self.table = bytearray(data[sym_at:str_at])
        self.strings = bytearray(data[str_at:])

    def symbols(self):
        """(index, name, value, section, storage class) of every symbol."""
        i = 0
        while i < self.count:
            at = 18 * i
            raw = self.table[at:at + 8]
            if raw[:4] == b"\0\0\0\0":
                off = struct.unpack_from("<I", raw, 4)[0]
                name = bytes(self.strings[off:self.strings.index(b"\0", off)])
            else:
                name = bytes(raw).rstrip(b"\0")
            value, section = struct.unpack_from("<Ih", self.table, at + 8)
            yield i, name, value, section, self.table[at + 16]
            i += 1 + self.table[at + 17]

    def section(self, number: int) -> tuple[int, int]:
        """(raw size, characteristics) of a section, numbered from 1."""
        at = 20 + 40 * (number - 1)
        return struct.unpack_from("<I", self.head, at + 16)[0], struct.unpack_from("<I", self.head, at + 36)[0]

    def name_section(self, number: int, name: bytes) -> None:
        at = 20 + 40 * (number - 1)
        self.head[at:at + 8] = b"/%d" % len(self.strings) + b"\0" * (8 - len(b"/%d" % len(self.strings)))
        self.strings += name + b"\0"

    def limit_alignment(self, number: int, most: int) -> None:
        """A section's alignment no stricter than `most` bytes (the original program had it at an address the
        original compiler chose: a stricter alignment would move it)."""
        at = 20 + 40 * (number - 1) + 36
        flags, = struct.unpack_from("<I", self.head, at)
        align = 1 << (((flags & ALIGN) >> 20) - 1) if flags & ALIGN else 16
        if align > most:
            struct.pack_into("<I", self.head, at, flags & ~ALIGN | most.bit_length() << 20)

    def retarget(self, old: int, new: int) -> None:
        """Every relocation of the code and the data that names symbol `old` names symbol `new` instead."""
        for n in range(self.nsec):
            at = 20 + 40 * n
            name = bytes(self.head[at:at + 8])
            if name.startswith(b"/"):
                off = int(name[1:].rstrip(b"\0"))
                name = bytes(self.strings[off:self.strings.index(b"\0", off)])
            if name.startswith(b".debug"):
                continue
            relocs, = struct.unpack_from("<I", self.head, at + 24)
            count, = struct.unpack_from("<H", self.head, at + 32)
            for i in range(count):
                if struct.unpack_from("<I", self.head, relocs + 10 * i + 4)[0] == old:
                    struct.pack_into("<I", self.head, relocs + 10 * i + 4, new)

    def relocations(self):
        """(where its symbol index is in the head, where the 4 bytes it applies to are, symbol, type) of every
        relocation of the code and the data."""
        for n in range(self.nsec):
            at = 20 + 40 * n
            name = bytes(self.head[at:at + 8])
            if name.startswith(b"/"):
                off = int(name[1:].rstrip(b"\0"))
                name = bytes(self.strings[off:self.strings.index(b"\0", off)])
            if name.startswith(b".debug"):
                continue
            raw, relocs = struct.unpack_from("<II", self.head, at + 20)
            count, = struct.unpack_from("<H", self.head, at + 32)
            first = 0
            if count == 0xFFFF and struct.unpack_from("<I", self.head, at + 36)[0] & 0x01000000:
                count, first = struct.unpack_from("<I", self.head, relocs)[0], 1   # (more than 65535: the first holds the count)
            for i in range(first, count):
                where, symbol, kind = struct.unpack_from("<IIH", self.head, relocs + 10 * i)
                yield relocs + 10 * i + 4, raw + where, symbol, kind

    def leave_out(self, section: bytes) -> None:
        """The sections of that name are marked as not part of the linked program."""
        for n in range(self.nsec):
            at = 20 + 40 * n
            if bytes(self.head[at:at + 8]).rstrip(b"\0") == section:
                flags, = struct.unpack_from("<I", self.head, at + 36)
                struct.pack_into("<I", self.head, at + 36, flags | REMOVE)

    def name_ref(self, new: bytes) -> bytes:
        if len(new) <= 8:
            return new.ljust(8, b"\0")
        ref = struct.pack("<II", 0, len(self.strings))
        self.strings += new + b"\0"
        return ref

    def rename(self, i: int, new: bytes) -> None:
        self.table[18 * i:18 * i + 8] = self.name_ref(new)

    def add_symbol(self, name: bytes, value: int, section: int, function: bool = False) -> int:
        self.table += self.name_ref(name) + struct.pack("<IhHBB", value, section, 0x20 if function else 0, EXTERNAL, 0)
        self.count += 1
        return self.count - 1

    def write(self, to: Path) -> None:
        struct.pack_into("<I", self.head, 12, self.count)
        struct.pack_into("<I", self.strings, 0, len(self.strings))
        out = bytes(self.head) + bytes(self.table) + bytes(self.strings)
        if not to.exists() or to.read_bytes() != out:
            to.write_bytes(out)


def main() -> int:
    args = sys.argv[1:]
    report = None
    if "--report" in args:
        at = args.index("--report")
        report = Path(args[at + 1])
        del args[at:at + 2]
    if args and args[-1].startswith("@"):  # a response file: one object per line
        args[-1:] = Path(args[-1][1:]).read_text(encoding="utf-8").split("\n")
    config, out_dir, paths = Path(args[0]), Path(args[1]), [Path(p.strip()) for p in args[2:] if p.strip()]
    info = json.loads(config.read_text(encoding="utf-8"))
    real = {v.encode(): k.encode() for k, v in info["names"].items()}
    keep = {k.encode() for k in info.get("keep", [])}
    by_key = {k.encode(): v.encode() for k, v in info["names"].items()}
    out_dir.mkdir(parents=True, exist_ok=True)
    said = lambda key: key.decode() + (f" ({by_key[key].decode()})" if key in by_key else "")

    objs = [Obj(p) for p in paths]
    defined: dict[bytes, list] = {}   # key -> [(object's name, symbol)]
    data_at: dict[int, tuple] = {}    # address -> (object, section, value, bytes from there to the section's end)
    lines = []
    placed = []                       # (section group, address, size, object's name) of each global's own section
    promote = []                      # (object, section, address, size): zero here, initialised in the original
    for obj in objs:
        own: dict[int, int] = {}      # section -> the lowest address of the game's data in it
        for _, name, value, section, storage in obj.symbols():
            if storage == EXTERNAL and section > 0 and obj.path.name.startswith("text_") and key_of(name, real) is None \
                    and re.match(rb"\?\w+@@3", name) and not obj.section(section)[1] & CODE:
                # one of the game's globals whose address isn't known: it can't be laid out where the original has it
                lines.append(f"NO ADDRESS for the game's global {name.split(b'@')[0][1:].decode()} ({obj.path.name}): "
                             "config/symbols.json has no name for it (config/extra_names.json can give one)")
            if storage not in (EXTERNAL, WEAK, STATIC) or section <= 0 or (key := key_of(name, real)) is None:
                continue
            if by_key.get(key) in keep:
                continue
            size, flags = obj.section(section)
            if key.startswith(b"D_") and not flags & CODE:
                address = int(key[2:], 16)
                own[section] = min(own.get(section, address), address)
                if storage != STATIC:
                    data_at[address] = (obj, section, value, size - value)
            if storage != STATIC:
                defined.setdefault(key, []).append((obj.path.name, name))
        for section, address in own.items():
            size, flags = obj.section(section)
            if flags & COMDAT:
                group = b".bss" if flags & UNINIT else b".data" if flags & WRITE else b".rdata"
                original = next((g for g, (origin, end, _) in zip(GROUPS, BASES) if origin <= address < end), None)
                if group == b".bss" and original == b".data":
                    promote.append((obj, section, address, size))
                    placed.append((b".data", address, size, obj.path.name))
                    continue
                if group != original:
                    # Its kind here is not the original's (a constant of the original's that can be written here:
                    # the port's own in port/data.cpp). It can't go between its neighbours in the original, which
                    # are in another section here, so it stays where the linker puts it, and is named by its symbol.
                    lines.append(("NOT LAID OUT: " if obj.path.name.startswith("text_") else "not laid out, and needn't be: ")
                                 + f"D_{address:08X} ({obj.path.name}) is in {group.decode()} here, the original has it "
                                 + ("nowhere in its data" if original is None else f"in its {original.decode()}"))
                    continue
                obj.name_section(section, group + b"$g%08X" % address)
                obj.limit_alignment(section, address & -address)
                placed.append((group, address, size, obj.path.name))

    for key, where in sorted(defined.items()):
        files = sorted({f for f, _ in where})
        if len(files) > 1 and not any(n.startswith(b"??") or b"@@Q" in n for _, n in where):
            lines.append(f"defined in several objects: {said(key)}: {', '.join(files)}")

    # addresses inside another object's global
    addresses = sorted(data_at)
    wanted = set()
    for obj in objs:
        for _, name, _, section, storage in obj.symbols():
            if storage == EXTERNAL and section == 0 and (key := key_of(name, real)) is not None:
                if key.startswith(b"D_") and key not in defined:
                    wanted.add(key)
    inside = 0
    for key in sorted(wanted):
        address = int(key[2:], 16)
        at = bisect.bisect_right(addresses, address) - 1
        if at < 0:
            continue
        base = addresses[at]
        obj, section, value, left = data_at[base]
        if address - base < left:
            obj.add_symbol(b"_" + key, value + address - base, section)
            defined[key] = [(obj.path.name, b"_" + key)]
            inside += 1
            lines.append(f"inside a global: {said(key)} = D_{base:08X} + {address - base:#x} ({obj.path.name})")
        elif key not in by_key:   # (one with a name is a library's: c_dfDIKeyboard, IID_IGraphBuilder)
            lines.append(f"NOT DEFINED and inside no global: {said(key)} (the nearest below, D_{base:08X}, "
                         f"has {left:#x} bytes)")

    # Addresses given as a distance from the start of one of the original's blocks of data (BASES): right if the
    # address is in one of the game's globals as laid out here. One that isn't gets the symbol of that address
    # back, if it has one (it is defined elsewhere: the port's own, a library's). Without one, it is still right
    # between the block's start and its last global here, in the padding (the end a loop runs to; and the
    # compiler may add an address up in parts, the block's start in one register, the distance in another).
    spans = []
    for group, (origin, end, base) in zip(GROUPS, BASES):
        mine = sorted((a, a + size) for g, a, size, _ in placed if g == group)
        spans.append((b"_" + base.encode(), origin, mine, max((b for _, b in mine), default=origin)))
    based = by_symbol = 0
    for obj in objs:
        bases = {i: span for i, name, _, section, storage in obj.symbols() if storage == EXTERNAL and section == 0
                 for span in spans if span[0] == name}
        if not bases:
            continue
        obj.leave_out(REFERENCES)
        own: dict[bytes, int] = {}
        for at, where, symbol, kind in obj.relocations():
            if symbol not in bases:
                continue
            name, origin, mine, last = bases[symbol]
            if kind != DIR32:
                lines.append(f"NOT LAID OUT: {obj.path.name} uses {name[1:].decode()} in a relocation of type {kind:#x}")
                continue
            address = origin + struct.unpack_from("<i", obj.head, where)[0]
            based += 1
            key = b"D_%08X" % (address & 0xFFFFFFFF)
            at_global = bisect.bisect_right(mine, (address, 1 << 32)) - 1
            if at_global >= 0 and address < mine[at_global][1]:
                continue
            if key in defined or key in by_key:
                # (named as the rest of this does: `_D_X` if an object here defines it, else the library's name)
                new = b"_" + (key if key in defined else by_key[key])
                if new not in own:
                    own[new] = obj.add_symbol(new, 0, 0)
                struct.pack_into("<I", obj.head, at, own[new])
                struct.pack_into("<i", obj.head, where, 0)
                by_symbol += 1
            elif not origin <= address <= last:
                lines.append(f"NOT LAID OUT: {obj.path.name} uses the address {address:#x}, which is outside the game's "
                             f"data as it is laid out ({origin:#x} to {last:#x})")

    library: dict[bytes, set] = {}
    widen = []   # (object, symbol, key, how) of the functions that return less than 32 bits
    as_original = {}   # the ones the original program widens another way than their declared type says
    if (config.parent / "narrow.json").exists():
        as_original = json.loads((config.parent / "narrow.json").read_text(encoding="utf-8"))["functions"]
    for obj in objs:
        for i, name, _, section, storage in obj.symbols():
            if storage not in (EXTERNAL, WEAK):
                continue
            key = key_of(name, real)
            if key is None or by_key.get(key) in keep:
                continue
            if key in defined:
                new = b"_" + key
                kind = RETURNS.match(name)
                if section > 0 and kind and kind.group(1) in WIDEN:
                    widen.append((obj, i, key, as_original.get(key.decode(), {}).get("widen", WIDEN[kind.group(1)])))
                    continue
            else:
                plain = by_key.get(key, b"")
                library.setdefault(key, set()).add(name)
                if not (name.startswith(b"?") and plain.decode().isidentifier() and not REF.search(name)):
                    continue
                new = b"_" + plain
            if new != name:
                obj.rename(i, new)
    # A function that returns less than 32 bits gets the name `_func_X$n`; whatever names it, in its own object too,
    # names `_func_X`, the stub that widens its result (port/narrow.cpp says why).
    stubs: dict[bytes, int] = {}
    for obj, i, key, how in widen:
        obj.rename(i, b"_" + key + b"$n")
        obj.retarget(i, obj.add_symbol(b"_" + key, 0, 0, function=True))
        stubs[key] = how
    code, relocs, strings, symbols = b"", b"", bytearray(4), b""

    def named(name: bytes) -> bytes:
        nonlocal strings
        if len(name) <= 8:
            return name.ljust(8, b"\0")
        ref = struct.pack("<II", 0, len(strings))
        strings += name + b"\0"
        return ref
    symbols += named(b"_Port_NarrowEnter") + struct.pack("<IhHBB", 0, 0, 0x20, EXTERNAL, 0)
    for n, (key, how) in enumerate(sorted(stubs.items())):
        at = len(code)
        code += b"\x68\0\0\0\0" + b"\x6a" + bytes([how]) + b"\xe9\0\0\0\0" + b"\xcc" * 4   # push function; push how; jmp
        relocs += struct.pack("<IIH", at + 1, 1 + 2 * n, 0x06) + struct.pack("<IIH", at + 8, 0, 0x14)
        symbols += named(b"_" + key + b"$n") + struct.pack("<IhHBB", 0, 0, 0x20, EXTERNAL, 0)
        symbols += named(b"_" + key) + struct.pack("<IhHBB", at, 1, 0x20, EXTERNAL, 0)
    struct.pack_into("<I", strings, 0, len(strings))
    head = struct.pack("<HHIIIHH", 0x14C, 1, 0, 60 + len(code) + len(relocs), 1 + 2 * len(stubs), 0, 0)
    head += struct.pack("<8sIIIIIIHHI", b".text", 0, 0, len(code), 60, 60 + len(code), 0, min(len(stubs) * 2, 0xFFFF), 0,
                        0x60500020)   # code, executable, readable, 16-byte alignment
    if len(stubs) * 2 > 0xFFFF:
        sys.exit("canon.py: too many functions to widen for one section")
    narrow = head + code + relocs + symbols + bytes(strings)
    if not (out_dir / NARROW).exists() or (out_dir / NARROW).read_bytes() != narrow:
        (out_dir / NARROW).write_bytes(narrow)
    promoted = []
    for obj, section, address, size in promote:
        symbols = []
        for i, name, value, sec, storage in obj.symbols():
            if sec == section and storage == EXTERNAL and not name.endswith(b"$z"):
                # the object's own section keeps its symbol under another name (a COMDAT must have one); what
                # named it names the one in .data
                symbols.append((name, value))
                obj.rename(i, name + b"$z")
                obj.retarget(i, obj.add_symbol(name, 0, 0))
        _, flags = obj.section(section)
        align = 1 << (((flags & ALIGN) >> 20) - 1) if flags & ALIGN else 4
        promoted.append((address, size, min(align, address & -address), symbols))
    layout = padding(placed, lines, promoted)
    for obj in objs:
        obj.write(out_dir / obj.path.name)
    if not (out_dir / LAYOUT).exists() or (out_dir / LAYOUT).read_bytes() != layout:
        (out_dir / LAYOUT).write_bytes(layout)
    for key, names in sorted(library.items()):
        lines.append(f"not the game's (left to the libraries): {said(key)}: "
                     + " ".join(sorted(n.decode() for n in names)))
    if report:
        report.write_text("\n".join(sorted(set(lines), key=lines.index)) + "\n", encoding="utf-8")
    count = lambda start: sum(line.startswith(start) for line in set(lines))
    print(f"canon: {len(objs)} objects, {len(defined)} game addresses ({inside} inside another's global), "
          f"{len(library)} left to the libraries, {len(stubs)} results widened, {based} addresses from the data's start "
          f"({by_symbol} given their symbol); {count('NOT DEFINED')} not defined, {count('NO ADDRESS')} globals without an address, "
          f"{count('defined in several')} defined twice, {count('NOT LAID OUT')} not laid out"
          + (f" (see {report})" if report else ""))
    return 0


if __name__ == "__main__":
    sys.exit(main())
