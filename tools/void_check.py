#!/usr/bin/env python3
"""Find the functions the source says return nothing whose callers, in the original program, use what they leave in eax.

    python tools/void_check.py PATH/TO/ADVcore.exe PATH/TO/sakura-wars-1-pc-decomp [--write]

The source matches the original program's code byte for byte, and for some functions that took writing them as
`void`: one that only calls another and passes its result on in eax, say. Their callers declare them with a result
and read eax. Built without optimisation that still works, since nothing touches eax in between. An optimiser may
drop a call whose result "isn't used", or leave something else in eax.

This reads the original program: at every call of a function the source defines as void, whether eax is read
before anything writes it. A caller that returns straight after such a call passes eax on to its own callers:
that counts if the caller has a result, or is itself such a void function whose callers use it. A call
through a pointer shows no target: the void functions in TABLES (the tables of functions whose caller reads the
result: the battles' conditions, which yyparse calls) count too. Lists them;
--write puts them in config/void_results.json. Each of them is marked in the game's source: between
`#pragma optimize("", off)` and `#pragma optimize("", on)`, with a PORT comment, so the compiler leaves it as written
whatever the build's optimisation. A function this lists that isn't marked yet needs the same.
Needs capstone, and the objects of a build (build/obj).
"""
import json
import struct
import sys
from pathlib import Path

import capstone
from capstone import x86_const as x86

sys.path.insert(0, str(Path(__file__).resolve().parent))
import canon  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
# The tables of functions whose caller reads eax, and their size in bytes. In the original program only yyparse
# reads the result of a call through a pointer into the game's own code (the others are COM and Windows calls):
# the conditions' functions, g_conditionKeywords (62 of name, token, value).
TABLES = {"g_conditionKeywords": 62 * 12}
EAX = {x86.X86_REG_EAX, x86.X86_REG_AX, x86.X86_REG_AL, x86.X86_REG_AH}


def defined() -> tuple[dict[int, tuple[str, str]], set[int]]:
    """({address: (name, source file)} of the functions defined void, the addresses of every defined function with a result)."""
    info = json.loads((ROOT / "config" / "symbols.json").read_text(encoding="utf-8"))
    real = {v.encode(): k.encode() for k, v in info["names"].items()}
    void, valued = {}, set()
    for path in sorted((ROOT / "build" / "obj").glob("text_*.obj")):
        obj = canon.Obj(path)
        for _, name, _, section, storage in obj.symbols():
            if storage != 2 or section <= 0:
                continue
            key = canon.key_of(name, real)
            kind = canon.RETURNS.match(name)
            if not key or not key.startswith(b"func_") or not kind:
                continue
            address = int(key[5:], 16)
            if kind.group(1) == b"X":
                void[address] = (info["names"].get(key.decode(), key.decode()), path.stem + ".cpp")
            else:
                valued.add(address)
    return void, valued


def after_call(md, code: bytes, at: int) -> str:
    """What happens to eax after a call returns to `at`: 'read', 'ret' (the caller returns with it), 'no'."""
    for count, i in enumerate(md.disasm(code, at)):
        if count > 12:
            break
        if i.id == x86.X86_INS_CALL:
            return "no"
        if i.id in (x86.X86_INS_RET, x86.X86_INS_RETF):
            return "ret"
        if i.id == x86.X86_INS_JMP or i.mnemonic.startswith("j"):
            return "no" if i.id != x86.X86_INS_JMP else "jmp"
        read, written = i.regs_access()
        # (xor eax, eax and sub eax, eax read nothing really; a push of eax is a read)
        if i.id in (x86.X86_INS_XOR, x86.X86_INS_SUB) and i.op_str.replace(" ", "") in ("eax,eax", "al,al", "ax,ax"):
            return "no"
        if EAX & set(read):
            return "read"
        if EAX & set(written):
            return "no"
    return "no"


def in_tables(data: bytes, base: int, wanted: set[int]) -> dict[int, list[int]]:
    """{function: where} for the functions whose address is in one of TABLES."""
    info = json.loads((ROOT / "config" / "symbols.json").read_text(encoding="utf-8"))
    at = {name: int(key[2:], 16) for key, name in info["names"].items() if key.startswith("D_")}
    pe = struct.unpack_from("<I", data, 0x3C)[0]
    count, optional = struct.unpack_from("<H", data, pe + 6)[0], struct.unpack_from("<H", data, pe + 20)[0]
    sections = [struct.unpack_from("<IIII", data, pe + 24 + optional + 40 * n + 8) for n in range(count)]
    found: dict[int, list[int]] = {}
    for table, size in TABLES.items():
        start = at[table]
        raw = next(r + start - base - va for vs, va, rs, r in sections if va <= start - base < va + vs)
        for n in range(0, size, 4):
            value = struct.unpack_from("<I", data, raw + n)[0]
            if value in wanted:
                found.setdefault(value, []).append(start + n)
    return found


def main() -> int:
    exe, decomp = Path(sys.argv[1]), Path(sys.argv[2])
    data = exe.read_bytes()
    funcs = json.loads((decomp / "config" / "advcore" / "functions.json").read_text(encoding="utf-8"))
    base = funcs["image_base"]
    spans = sorted((fn["addr"], fn["size"]) for unit in funcs["units"].values() for fn in unit)
    void, valued = defined()
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail = True
    used: dict[int, list[int]] = {}      # void function -> the call sites that read its eax
    passed: dict[int, set[int]] = {}     # void function -> the functions that return straight after calling it
    for start, size in spans:
        code = data[start - base:start - base + size]
        for i in md.disasm(code, start):
            target = None
            if i.id == x86.X86_INS_CALL and i.operands[0].type == x86.X86_OP_IMM:
                target = i.operands[0].imm & 0xFFFFFFFF
                what = after_call(md, code[i.address + i.size - start:], i.address + i.size) if target in void else None
            elif i.id == x86.X86_INS_JMP and i.operands[0].type == x86.X86_OP_IMM:
                target = i.operands[0].imm & 0xFFFFFFFF   # a tail call
                what = "ret" if target in void and not start <= target < start + size else None
            else:
                continue
            if what == "read":
                used.setdefault(target, []).append(i.address)
            elif what in ("ret", "jmp") and what == "ret":
                passed.setdefault(target, set()).add(start)
    changed = True
    while changed:   # a caller that passes eax on: used if that caller's result is
        changed = False
        for target, callers in passed.items():
            if target in used:
                continue
            sites = [c for c in callers if c in valued or c in used]
            if sites:
                used[target] = sites
                changed = True
    pointed = in_tables(data, base, set(void) - set(used))
    files: dict[str, list[str]] = {}
    for address in sorted(set(used) | set(pointed)):
        name, source = void[address]
        files.setdefault(source, []).append(name)
        how = "eax used at" if address in used else "called through the table at"
        sites = used.get(address) or pointed[address]
        print(f"{address:08X} {name} ({source}): {how} " + " ".join(f"{s:08X}" for s in sites[:6])
              + (" ..." if len(sites) > 6 else ""))
    print(f"{len(void)} functions defined void: {len(used)} whose callers use eax, {len(pointed)} more in a table "
          f"whose caller does, in {len(files)} files")
    if "--write" in sys.argv:
        out = {"about": "Functions the source defines as void whose callers in the original program use what they leave in "
                        "eax. Each is between #pragma optimize(\"\", off) and on in the game's source (a PORT edit). "
                        "Written by tools/void_check.py --write.",
               "files": files}
        (ROOT / "config" / "void_results.json").write_text(json.dumps(out, indent=1) + "\n", encoding="utf-8")
    return 0


if __name__ == "__main__":
    sys.exit(main())
