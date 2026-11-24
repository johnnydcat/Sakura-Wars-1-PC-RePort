#!/usr/bin/env python3
"""Check the widening of narrow results against the original program.

    python tools/narrow_check.py PATH/TO/ADVcore.exe PATH/TO/sakura-wars-1-pc-decomp [--all] [--write]

tools/canon.py gives every game function that returns a bool, a char or a short a stub that widens its result
from the low byte or word, by the type the source declares. That is right only if it gives the callers (which
often read all of eax) what the original program's function gave them. This reads each such function's code in
the original program and says what eax holds at each of its returns:

    ZERO8, SIGN8, ZERO16, SIGN16   the low part, widened so (movzx, movsx, xor eax,eax then mov al ...)
    CONST n, BOOL                  a number; 0 or 1
    UNDEF8, UNDEF16                only the low part is set: the rest is whatever was there (no caller can rely on it)
    WIDE ...                       a full 32-bit value (a load, arithmetic, another function's result)

and lists the functions where that isn't what the stub does. Most of those set only the low part over
something left in eax ("LOW16 over WIDE ..."): what is above it is no value, and the original's callers don't use
it (they read al or ax, or mask it: checked call by call in the original program). The case that matters is a
function the source declares signed whose code in the original widens without the sign (xor eax, eax then mov al;
mov eax, 65535): a caller that reads all of eax saw 0..255 (0..65535) there. --write puts those in
config/narrow.json, which tools/canon.py reads: their stubs zero-extend. Needs capstone (pip install capstone).
"""
import json
import re
import struct
import sys
from pathlib import Path

import capstone

sys.path.insert(0, str(Path(__file__).resolve().parent))
import canon  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
KINDS = {0: "zero-extended byte", 1: "sign-extended byte", 2: "zero-extended word", 3: "sign-extended word"}
EAX = {"eax": 32, "ax": 16, "al": 8, "ah": 8}
WRITERS = {"mov", "movsx", "movzx", "lea", "add", "sub", "and", "or", "xor", "neg", "not", "sbb", "adc", "shl", "shr",
           "sar", "sal", "imul", "inc", "dec", "pop", "xchg", "rol", "ror", "bswap", "cmovne", "cmove"}


def narrow_functions() -> dict[int, tuple[int, str]]:
    """{address: (how the stub widens, name)} of the functions canon.py widens, from the built objects."""
    info = json.loads((ROOT / "config" / "symbols.json").read_text(encoding="utf-8"))
    real = {v.encode(): k.encode() for k, v in info["names"].items()}
    out = {}
    for path in sorted((ROOT / "build" / "obj").glob("*.obj")):
        obj = canon.Obj(path)
        for _, name, _, section, storage in obj.symbols():
            key = canon.key_of(name, real)
            kind = canon.RETURNS.match(name)
            if storage == 2 and section > 0 and key and key.startswith(b"func_") and kind and kind.group(1) in canon.WIDEN:
                out[int(key[5:], 16)] = (canon.WIDEN[kind.group(1)], info["names"].get(key.decode(), key.decode()))
    return out


def writes_eax(i) -> int:
    """How many bits of eax the instruction writes (0: none)."""
    if i.mnemonic == "call":
        return 32
    if i.mnemonic in ("cwde", "cdq", "cbw", "div", "idiv", "mul") or (i.mnemonic == "imul" and "," not in i.op_str):
        return 16 if i.mnemonic == "cbw" else 32 if i.mnemonic != "cdq" else 0
    first = i.op_str.split(",")[0].strip()
    if i.mnemonic.startswith("set") and first in EAX:
        return 8
    if i.mnemonic in WRITERS and first in EAX:
        return EAX[first]
    if i.mnemonic == "xchg" and i.op_str.split(",")[-1].strip() in EAX:
        return 32
    return 0


class Function:
    def __init__(self, code: bytes, address: int, md):
        self.ins = list(md.disasm(code, address))
        self.index = {i.address: n for n, i in enumerate(self.ins)}
        self.sources: dict[int, list[int]] = {}   # an instruction -> the jumps to it
        for n, i in enumerate(self.ins):
            if i.mnemonic.startswith("j") and re.fullmatch(r"0x[0-9a-f]+", i.op_str):
                target = self.index.get(int(i.op_str, 16))
                if target is not None:
                    self.sources.setdefault(target, []).append(n)

    def before(self, n: int, seen: set) -> list[int]:
        """The instructions that can run just before instruction n."""
        out = [s for s in self.sources.get(n, []) if s not in seen]
        if n > 0 and self.ins[n - 1].mnemonic not in ("jmp", "ret", "retn", "int3"):
            out.append(n - 1)
        return out

    def value(self, n: int, need: int, seen: frozenset = frozenset(), depth: int = 0) -> set[str]:
        """What the top `need` ... of eax hold on arriving after instruction n (walking back from it)."""
        if n in seen or depth > 400:
            return set()
        seen = seen | {n}
        i = self.ins[n]
        bits = writes_eax(i)
        if bits == 32:
            return {describe(self, n)}
        if bits in (8, 16) and i.op_str.split(",")[0].strip() != "ah":
            below = set()
            for p in self.before(n, seen):
                below |= self.upper(p, seen, depth + 1)
            return {f"{u}{bits}" if u in ("ZERO", "UNDEF") else f"LOW{bits} over {u}" for u in (below or {"UNDEF"})}
        out = set()
        prev = self.before(n, seen)
        if not prev:
            return {"UNDEF (nothing sets eax)"}
        for p in prev:
            out |= self.value(p, need, seen, depth + 1)
        return out

    def upper(self, n: int, seen: frozenset, depth: int) -> set[str]:
        """What the upper bits of eax hold after instruction n, when a later instruction sets only the low part."""
        if n in seen or depth > 400:
            return set()
        seen = seen | {n}
        i = self.ins[n]
        bits = writes_eax(i)
        if bits == 32:
            d = describe(self, n)
            return {"ZERO"} if d in ("CONST 0", "BOOL") or d.startswith(("ZERO", "MASK")) or re.fullmatch(r"CONST \d{1,3}", d) else {d}
        out = set()
        prev = self.before(n, seen)
        if not prev:
            return {"UNDEF"}
        for p in prev:
            out |= self.upper(p, seen, depth + 1)
        return out


def describe(f: Function, n: int) -> str:
    i = f.ins[n]
    ops = [o.strip() for o in i.op_str.split(",")]
    m = i.mnemonic
    if m in ("movsx", "movzx"):
        size = 8 if "byte" in ops[1] or ops[1] in ("al", "bl", "cl", "dl", "ah", "bh", "ch", "dh") else 16
        return ("SIGN" if m == "movsx" else "ZERO") + str(size)
    if m == "cwde":
        return "SIGN16"
    if m == "mov" and re.fullmatch(r"-?(0x)?[0-9a-f]+", ops[1]):
        v = int(ops[1], 0)
        return f"CONST {v - (1 << 32) if v >= 1 << 31 else v}"
    if m in ("xor", "sub") and ops[1] == "eax":
        return "CONST 0"
    if m == "or" and ops[1] in ("0xffffffff", "-1"):
        return "CONST -1"
    if m == "and" and re.fullmatch(r"(0x)?[0-9a-f]+", ops[1]):
        v = int(ops[1], 0)
        return f"MASK {v:#x}" if v <= 0xFFFF else f"WIDE and {v:#x}"
    if m == "sbb" and ops[1] == "eax":
        return "CONST 0 or -1"
    if m in ("neg", "inc") and n > 0 and f.ins[n - 1].mnemonic in ("sbb", "neg") and f.ins[n - 1].op_str.startswith("eax"):
        return "BOOL"
    if m == "call":
        return f"WIDE call {i.op_str}"
    return f"WIDE {m} {i.op_str}"


def fits(kind: int, what: str) -> bool:
    """Whether a value so described is what the stub's widening gives."""
    if what in ("BOOL", "CONST 0") or what.startswith("UNDEF"):
        return True
    if m := re.fullmatch(r"CONST (-?\d+)", what):
        v = int(m.group(1))
        return {0: 0 <= v <= 255, 1: -128 <= v <= 127, 2: 0 <= v <= 65535, 3: -32768 <= v <= 32767}[kind]
    if m := re.fullmatch(r"MASK (0x[0-9a-f]+)", what):
        v = int(m.group(1), 16)
        return {0: v <= 0xFF, 1: v <= 0x7F, 2: v <= 0xFFFF, 3: v <= 0x7FFF}[kind]
    if what == "CONST 0 or -1":
        return kind in (1, 3)
    return what in {0: {"ZERO8"}, 1: {"SIGN8"}, 2: {"ZERO16", "ZERO8"}, 3: {"SIGN16", "SIGN8", "ZERO8"}}[kind]


def unsigned_in_original(kind: int, found: set) -> bool:
    """Whether a function declared signed (char, short) is widened without the sign by the original's code."""
    if kind not in (1, 3):
        return False
    bits = 8 if kind == 1 else 16
    zero = any(w in ("ZERO8", "ZERO16")[:1 + (bits == 16)] or w == f"ZERO{bits}" for w in found)
    for w in found:
        if m := re.fullmatch(r"CONST (-?\d+)", w):
            v = int(m.group(1))
            if v < 0:
                return False
            zero = zero or v >= 1 << (bits - 1)
        if w in (f"SIGN{bits}", "CONST 0 or -1"):
            return False
    return zero


def main() -> int:
    exe, decomp = Path(sys.argv[1]), Path(sys.argv[2])
    show_all = "--all" in sys.argv
    data = exe.read_bytes()
    funcs = json.loads((decomp / "config" / "advcore" / "functions.json").read_text(encoding="utf-8"))
    sizes = {fn["addr"]: fn["size"] for unit in funcs["units"].values() for fn in unit}
    base = funcs["image_base"]
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    narrow = narrow_functions()
    odd = 0
    overrides = {}
    for address, (kind, name) in sorted(narrow.items()):
        size = sizes.get(address)
        if not size:
            print(f"{address:08X} {name}: not in functions.json")
            continue
        f = Function(data[address - base:address - base + size], address, md)   # (.text: file offset = address - base)
        found = set()
        for n, i in enumerate(f.ins):
            if i.mnemonic in ("ret", "retn"):
                for p in f.before(n, set()):
                    found |= f.value(p, 32)
        if unsigned_in_original(kind, found):
            overrides[f"func_{address:08X}"] = {"widen": kind - 1, "name": name, "original": sorted(found)}
            kind -= 1   # (as the stub will do)
        bad = sorted(w for w in found if not fits(kind, w))
        if bad or show_all:
            odd += bool(bad)
            print(f"{address:08X} {name}: stub gives a {KINDS[kind]}; the original leaves: "
                  + ", ".join(sorted(found)) + ("   <-- " + "; ".join(bad) if bad else ""))
    print(f"{len(narrow)} functions widened, {odd} where the original's eax may differ from the stub's; "
          f"{len(overrides)} declared signed that the original widens without the sign")
    if "--write" in sys.argv:
        out = {"about": "Functions the source declares as returning a char or a short whose code in the original program "
                        "widens the result without the sign: their stubs zero-extend (widen 0: a byte, 2: a word). "
                        "Written by tools/narrow_check.py --write; tools/canon.py reads it.",
               "functions": overrides}
        (ROOT / "config" / "narrow.json").write_text(json.dumps(out, indent=1) + "\n", encoding="utf-8")
    return 0


if __name__ == "__main__":
    sys.exit(main())
