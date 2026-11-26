#!/usr/bin/env python3
"""Compile one of the game's files with clang-cl, which doesn't take everything Visual C++ takes.

    python tools/clangcc.py OBJECT SOURCE CLANG-CL [ARGUMENT ...]

The game's source is Visual C++ 6's C++, and the decompilation keeps it so (it must still compile there byte for
byte). clang-cl refuses a few of its habits. Where it does, this compiles a copy with them rewritten
(build/clang/NAME.cpp; the file in game/ is not touched), finding the places from clang's own errors:

- a loop's variable used after the loop (`for (int i ...) ...; for (i = 0 ...)`: /Zc:forScope-, which clang has
  not): the declaration is moved out in front of its loop.
- a function declared again with another result (`int F(...)` inside one function, `short F(...)` in another, the
  definition `void F()`): each caller reads the result its own declaration names, which Visual C++ allows. The
  declaration in the way is given a name of its own for its block, bound to the same function (an assembler
  label: tools/canon.py takes any spelling of a game function's name for its address).
- a string given to a `void*` parameter: the parameter is made `const void*`.
- inline assembly clang's assembler reads differently (PATCHES below).

And where the file is compiled optimised, the game's data is named another way (one_object below): the source
defines a global with whatever type suited the decompilation (`short D_00AF5DA0[1]`) and its code reaches past
it on purpose, into what the original program had next (48 bytes of menus, from that one short). To clang's
optimiser a global is an object with the size its type says, apart from every other global, and it reasons from
both: of the six stores `((SlgSubMenu*)&D_00AF5DA0)[n].count = ...` only the last was kept (it "overwrites the
whole object", so the ones before are dead), and a read of one global is not expected to change by a store that
runs over from its neighbour. No flag turns that off. So the file is compiled in two steps, through LLVM's
assembly, and in between every use of a game global in the code becomes its distance from the start of the
original program's data: `port_gdata_z + 0x5A3DA0` for D_00AF5DA0. The three bases (the original's constants,
its initialised data, its zero data: tools/canon.py puts each where the game's data starts in the linked program)
are declared without a size, `extern char port_gdata_z[]`, so the optimiser sees what the original program had:
three blocks of memory, and addresses in them. What it then works out from two addresses (that they are apart,
which is lower) is so, because the data is laid out as the original's (tools/layout.py checks it).

Standard library only.
"""
import json
import os
import re
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import canon   # (what address a symbol stands for, and where the original program's data starts)

ROOT = Path(__file__).resolve().parent.parent
OUT = ROOT / "build" / "clang"

# Inline assembly: (file, what is there, what clang gets).
PATCHES = [
    # MASM's TYPE of a struct's name (its size); clang's assembler knows it only of a variable
    ("*", "TYPE QuadVertex", "16"),
    ("*", "TYPE QuadEdge", "32"),
    # a jump out of an __asm block to the C label after it: clang wants the label inside the block
    ("text_00405390.cpp", "    }\nunlock:\n", "        unlock:\n    }\n"),
]
# `VERTEX(1).x` in assembly, where VERTEX(i) is an array's element by its offset in bytes: clang's assembler finds
# no field after a subscript. The element's and the field's offsets, added up: macro -> (size, fields)
FIELDS = {"VERTEX": (16, {"x": 0, "y": 4, "u": 8, "v": 12}),
          "EDGE": (32, {"x": 0, "dx": 4, "u": 8, "du": 12, "v": 16, "dv": 20})}


def depths(text: str) -> list[int]:
    """The brace depth at each character (strings, character constants and comments skipped), and -1 inside
    those."""
    out = [0] * (len(text) + 1)
    depth, i, n = 0, 0, len(text)
    while i < n:
        c = text[i]
        two = text[i:i + 2]
        if two == "//":
            j = text.find("\n", i)
            j = n if j < 0 else j
        elif two == "/*":
            j = text.find("*/", i + 2)
            j = n if j < 0 else j + 2
        elif c in "\"'":
            j = i + 1
            while j < n and text[j] != c and text[j] != "\n":
                j += 2 if text[j] == "\\" else 1
            j += 1
        else:
            if c == "{":
                depth += 1
            elif c == "}":
                depth -= 1
            out[i] = depth if c != "{" else depth - 1
            i += 1
            continue
        for k in range(i, min(j, n)):
            out[k] = -1
        i = j
    out[n] = depth
    return out


def offset(text: str, line: int, column: int) -> int:
    at = 0
    for _ in range(line - 1):
        at = text.index("\n", at) + 1
    return at + column - 1


def block_end(text: str, depth: list[int], at: int) -> int:
    """Where the block that `at` is in ends (the file's end at depth 0)."""
    here = depth[at]
    if here <= 0:
        return len(text)
    for i in range(at, len(text)):
        if text[i] == "}" and depth[i] == here - 1:
            return i
    return len(text)


def close_paren(text: str, depth: list[int], at: int) -> int:
    """The index of the ) matching the ( at `at`."""
    level = 0
    for i in range(at, len(text)):
        if depth[i] < 0:
            continue
        if text[i] == "(":
            level += 1
        elif text[i] == ")":
            level -= 1
            if not level:
                return i
    raise ValueError("no matching )")


def rename(text: str, depth: list[int], start: int, end: int, name: str, new: str) -> str:
    """name -> new between start and end, outside strings and comments."""
    out, last = [], start
    for m in re.finditer(r"(?<![\w.>:])%s\b" % re.escape(name), text[start:end]):
        i = start + m.start()
        if depth[i] < 0:
            continue
        out.append(text[last:i] + new)
        last = i + len(name)
    return text[:start] + "".join(out) + text[last:]


def returns_last_call(text: str, name: str) -> str:
    """`void name(...) { ...; call(...); ... }` -> the same, leaving that last call's result in eax at its end.

    For the functions of config/void_results.json: the source has them void, their callers use what they leave in
    eax, which is their last call's result. Visual C++ keeps that with `#pragma optimize("", off)`; clang, told the
    same, still drops a call whose result nothing uses. Here the result is kept in a variable and moved to eax by
    a line of assembly before the function ends (it stays void: its declarations elsewhere still fit). A function
    with no call statement (two of them) is left as it is; where the call itself has no result (a void function
    in turn), clang says so and the variable is made 0."""
    depth = depths(text)
    for m in re.finditer(r"\bvoid(\s+%s\s*)\(" % re.escape(name), text):
        if depth[m.start()] != 0:
            continue
        close = close_paren(text, depth, m.end() - 1)
        body = re.match(r"\s*\{", text[close + 1:])
        if not body:
            continue
        start = close + 1 + body.end()          # after the {
        end = block_end(text, depth, start)     # the }
        statements, begin, level = [], start, 0
        for i in range(start, end):
            if depth[i] < 0:
                continue
            if text[i] in "([":
                level += 1
            elif text[i] in ")]":
                level -= 1
            elif text[i] == ";" and not level and depth[i] == 1:
                statements.append((begin, i))
                begin = i + 1
        for a, b in reversed(statements):
            statement = text[a:b].strip()
            if re.match(r"[A-Za-z_]\w*\s*\(", statement) and statement.endswith(")") and not re.match(r"(?:return|if|while|for|switch)\b", statement):
                lead = len(text[a:b]) - len(text[a:b].lstrip())
                return (text[:a + lead] + "int port_result = (int)" + statement + text[b:end]
                        + " __asm { mov eax, port_result } " + text[end:])
    return text


class Fixer:
    def __init__(self, text: str):
        self.text, self.count = text, 0

    def loop_variable(self, line: int, column: int, name: str) -> bool:
        text, depth = self.text, depths(self.text)
        at = offset(text, line, column)
        found = None
        for m in re.finditer(r"\bfor\s*\(\s*([^;()]*?[\w\s\*]\b%s\b[^;]*);" % re.escape(name), text[:at]):
            if depth[m.start()] >= 0 and re.match(r"\s*(?:(?:unsigned|signed|const|struct|short|long|int|char|float|double|[A-Z_a-z]\w*)[\s\*]+)+%s\b" % re.escape(name), m.group(1)):
                found = m
        if not found:
            return False
        before = text[:found.start()].rstrip()
        init = found.group(1).strip()
        if before[-1:] in ";{}:" or before.endswith("*/"):
            # where a statement can stand: the declaration goes in front, as /Zc:forScope- has it
            new = f"{init}; for(;"
            self.text = text[:found.start()] + new + text[found.end():]
        else:
            # the loop is another statement's body (`if (x) for (int i ...`): the variable is declared at the top of
            # the function, the loop keeps its initial value
            m = re.match(r"\s*((?:(?:unsigned|signed|const|struct|short|long|int|char|float|double|[A-Z_a-z]\w*)[\s\*]+)+)(%s\b.*)" % re.escape(name), init, re.S)
            top = found.start()
            while top > 0 and not (text[top] == "{" and depth[top] == 0):
                top -= 1
            if not m or not top:
                return False
            self.text = (text[:top + 1] + f" {m.group(1).strip()} {name};" + text[top + 1:found.start()]
                         + "for(" + m.group(2) + ";" + text[found.end():])
        return True

    def alias(self, at: int, name: str, end: int) -> None:
        """The declaration of name at `at` gets a name of its own, with the uses up to `end`."""
        text, depth = self.text, depths(self.text)
        self.count += 1
        new = f"{name}__c{self.count}"
        after = at + len(name)
        rest = text[after:].lstrip()
        if rest.startswith("("):
            close = close_paren(text, depth, text.index("(", after))
            label, where = f"?{name}@@YAHZZ", close + 1
        else:
            label, where = f"?{name}@@3HA", after
        text = text[:where] + f' __asm__("{label}")' + text[where:]
        end += len(text) - len(self.text) if end > where else 0
        self.text = rename(text, depths(text), at, end, name, new)

    def is_definition(self, at: int, name: str) -> bool:
        text, depth = self.text, depths(self.text)
        rest = text[at + len(name):]
        if not rest.lstrip().startswith("("):
            return False
        close = close_paren(text, depth, text.index("(", at + len(name)))
        return bool(re.match(r"\s*(?:const\s*)?\{", text[close + 1:]))

    def other_type(self, line: int, column: int, prev_line: int, prev_column: int) -> bool:
        text, depth = self.text, depths(self.text)
        cur, prev = offset(text, line, column), offset(text, prev_line, prev_column)
        m = re.match(r"[A-Za-z_]\w*", text[cur:])
        if not m or text[prev:prev + len(m.group())] != m.group():
            return False
        name = m.group()
        if depth[prev] > 0:
            self.alias(prev, name, block_end(text, depth, prev))
        elif depth[cur] > 0:
            self.alias(cur, name, block_end(text, depth, cur))
        elif not self.is_definition(prev, name):
            self.alias(prev, name, cur)
        elif not self.is_definition(cur, name):
            self.alias(cur, name, len(text))
        else:
            return False
        return True

    def const_parameter(self, line: int, column: int, number: int | None) -> bool:
        """The void* parameter of the declaration there (the number-th, or the one at the column) -> const void*."""
        text, depth = self.text, depths(self.text)
        at = offset(text, line, column)
        if number is None:
            start = text.rfind("void", max(0, at - 16), at + 1)
        else:
            m = re.match(r"[A-Za-z_]\w*\s*\(", text[at:])
            if not m:
                return False
            open_ = at + m.end() - 1
            close = close_paren(text, depth, open_)
            params, level, begin = [], 0, open_ + 1
            for i in range(open_ + 1, close + 1):
                if text[i] in "(":
                    level += 1
                elif text[i] == ")" and i != close:
                    level -= 1
                elif (text[i] == "," and not level) or i == close:
                    params.append((begin, i))
                    begin = i + 1
            if number > len(params):
                return False
            a, b = params[number - 1]
            found = re.search(r"\bvoid\s*\*", text[a:b])
            start = a + found.start() if found else -1
        if start < 0 or text[max(0, start - 6):start].strip() == "const":
            return False
        self.text = text[:start] + "const " + text[start:]
        return True

    def fix(self, diagnostics: list[tuple[str, int, int, str]]) -> bool:
        """Mends the first of clang's errors it knows how to; False if it knows none."""
        for n, (kind, line, column, message) in enumerate(diagnostics):
            if kind != "error":
                continue
            note = diagnostics[n + 1] if n + 1 < len(diagnostics) and diagnostics[n + 1][0] == "note" else None
            if "cast from 'void' to 'int'" in message:
                start = offset(self.text, line, 1)
                end = self.text.find("\n", start)
                if "int port_result = (int)" in self.text[start:end]:
                    self.text = self.text[:start] + self.text[start:end].replace("int port_result = (int)", "int port_result = 0; ", 1) + self.text[end:]
                    return True
            m = re.match(r"use of undeclared identifier '(\w+)'", message)
            if m and self.loop_variable(line, column, m.group(1)):
                return True
            if (("differ only in their return type" in message or "with a different type" in message) and note
                    and "previous" in note[3] and self.other_type(line, column, note[1], note[2])):
                return True
            if note and "'void *'" in note[3] + message and "const char" in note[3] + message:
                m = re.search(r"for (\d+)\w\w argument", note[3])
                if self.const_parameter(note[1], note[2], int(m.group(1)) if m else None):
                    return True
        return False


GLOBAL = r'@(?:"[^"]*"|[-\w$.]+)'   # a global's name in LLVM assembly (a quoted one has no quote in it: \22)


def one_object(ll: str) -> tuple[str, int]:
    """LLVM assembly (not yet optimised) -> the same, its functions naming the game's globals by their place in
    the original program's data (the top of this file says why), and how many globals that was.

    Only the code changes: a global's definition stays as it is (tools/canon.py lays it out by its name), and so
    do the addresses in other globals' initial values. Which symbol is the game's data, and at what address, is
    canon.py's to say (key_of: `D_XXXXXXXX`, or a name config/symbols.json has for one); canon.py also checks, for
    each address used this way, that the game's data is really laid out there.

    The globals renamed are listed, by their symbols, in a table of their addresses in a section of its own
    (canon.REFERENCES), which canon.py marks as not for the linked program. It is there so that the object still
    names each of them: a global of this file alone that the code no longer names is kept (it is the data), and
    one that nothing defines is still found missing by canon.py and by the linker, not read from the padding."""
    info = json.loads((ROOT / "config" / "symbols.json").read_text(encoding="utf-8"))
    real = {v.encode(): k.encode() for k, v in info["names"].items()}
    lines = ll.split("\n")
    place, bases = {}, set()
    for line in lines:
        m = re.match(r"(%s) = (.*?)\b(?:global|constant) " % GLOBAL, line)
        if not m or "thread_local" in m.group(2) or "dllimport" in m.group(2):
            continue
        name = m.group(1)[1:].strip('"')
        # (\01 in front: a name the compiler is not to decorate)
        raw = re.sub(r"\\([0-9A-Fa-f]{2})", lambda c: chr(int(c.group(1), 16)), name).lstrip("\x01").encode("latin-1")
        key = canon.key_of(raw, real)
        if key is None or not key.startswith(b"D_"):
            continue
        address = int(key[2:], 16)
        for origin, end, base in canon.BASES:
            if origin <= address < end:
                place[m.group(1)] = f"getelementptr (i8, ptr @{base}, i32 {address - origin})"
                bases.add(base)
    if not place:
        return ll, 0
    inside = False
    for n, line in enumerate(lines):
        if inside:
            if line == "}":
                inside = False
            elif "@" in line:
                lines[n] = re.sub(GLOBAL, lambda use: place.get(use.group(), use.group()), line)
        elif line.startswith("define "):
            inside = True
    for base in sorted(bases):
        lines.append(f"@{base} = external dso_local global [0 x i8]")
    if any(line.startswith("@llvm.used ") for line in lines):
        raise ValueError("the file has an @llvm.used of its own")
    lines.append("@port_gdata_names = private constant [%d x ptr] [%s], section \"%s\", align 4"
                 % (len(place), ", ".join("ptr " + name for name in sorted(place)), canon.REFERENCES.decode()))
    lines.append("@llvm.used = appending global [1 x ptr] [ptr @port_gdata_names], section \"llvm.metadata\"")
    return "\n".join(lines), len(place)


def optimised(arguments: list[str]) -> bool:
    level = [a for a in arguments if re.fullmatch(r"/O[d12x]", a)]
    return bool(level) and level[-1] != "/Od"


def quiet() -> dict:
    """How the compiler is started (subprocess's options). Run by a program that has no console (the installer's
    Windows package: its one program is a windowed one), a console program gets a console window of its own, and
    the compiler is started three times for every file: hundreds of windows, each handed to the terminal program
    where Windows 11 has one set as its default, which can use up the computer's memory and stop the build. So
    there it is started without a window. Where there is a console (a build from a checkout) nothing changes."""
    if os.name != "nt":
        return {}
    import ctypes
    return {} if ctypes.windll.kernel32.GetConsoleCP() else {"creationflags": 0x08000000}   # CREATE_NO_WINDOW


QUIET = quiet()


def main() -> int:
    obj, source, compiler, *arguments = sys.argv[1:]
    source = Path(source)
    original = source.read_bytes().decode("latin-1")   # (a byte a character: clang's columns count bytes)
    text = original.replace("\r\n", "\n")
    for name, old, new in PATCHES:
        if name in ("*", source.name):
            text = text.replace(old, new)
    for macro, (size, fields) in FIELDS.items():
        array = re.search(r"#define %s\(i\) (\w+)\[" % macro, text)
        if array:
            # (and an element's address, `mov ebx, offset VERTEX(1)`: lea of the same place)
            text = re.sub(r"\bmov (\w+), offset %s\((\d+)\)" % macro,
                          lambda use: f"lea {use.group(1)}, {array.group(1)}[{int(use.group(2)) * size}]", text)
            text = re.sub(r"\b%s\((\d+)\)\.(\w+)" % macro,
                          lambda use: f"{array.group(1)}[{int(use.group(1)) * size + fields[use.group(2)]}]", text)
    for name in json.loads((ROOT / "config" / "void_results.json").read_text(encoding="utf-8"))["files"].get(source.name, []):
        text = returns_last_call(text, name)
    # `push offset LABEL` in assembly (the address a later ret comes back to): clang's assembler has no address of
    # a label. A call over a jump pushes the jump's address, and the ret then lands on the jump to the label
    text = re.sub(r"^([ \t]*)push offset (L\w+)[ \t]*$",
                  lambda use: f"{use.group(1)}call Lcc_{use.group(2)}\n{use.group(1)}jmp {use.group(2)}\nLcc_{use.group(2)}:",
                  text, flags=re.M)
    fixer = Fixer(text)
    copy = OUT / source.name
    use = source if text == original.replace("\r\n", "\n") else None
    for _ in range(200):
        if use is None:
            OUT.mkdir(parents=True, exist_ok=True)
            copy.write_bytes(fixer.text.encode("latin-1"))
            use = copy
        check = subprocess.run([compiler, *arguments, "-fsyntax-only", "-fno-caret-diagnostics", "-ferror-limit=0",
                                f"-I{source.parent}", str(use)], capture_output=True, text=True, errors="replace", **QUIET)
        diagnostics = []
        for line in (check.stdout + check.stderr).splitlines():
            m = re.search(r"([^/\\(]+)\((\d+),(\d+)\): (error|note): (.*)", line)
            if m and m.group(1) == use.name:
                diagnostics.append((m.group(4), int(m.group(2)), int(m.group(3)), m.group(5)))
            elif m and m.group(4) == "error":
                diagnostics.append(("error", 0, 0, m.group(5)))
        if not any(kind == "error" for kind, *_ in diagnostics) and check.returncode == 0:
            break
        if not fixer.fix(diagnostics):
            sys.stdout.write(check.stdout + check.stderr)
            print(f"clangcc.py: {source.name}: clang-cl refuses it and none of the rewrites applies (the copy: {use})")
            return 1
        use = None
    else:
        print(f"clangcc.py: {source.name}: still errors after 200 rewrites")
        return 1
    if not optimised(arguments):
        done = subprocess.run([compiler, *arguments, f"-I{source.parent}", f"/Fo{obj}", str(use)],
                              stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, errors="replace", **QUIET)
        sys.stdout.write(done.stdout)
        return done.returncode
    # optimised: to LLVM's assembly as the compiler's front end leaves it, the game's globals renamed in it
    # (one_object), and from that to the object
    OUT.mkdir(parents=True, exist_ok=True)
    first, second = OUT / (source.stem + ".0.ll"), OUT / (source.stem + ".ll")
    done = subprocess.run([compiler, *arguments, f"-I{source.parent}", "-Xclang", "-disable-llvm-passes",
                           "-Xclang", "-emit-llvm", f"/Fo{first}", str(use)],
                          stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, errors="replace", **QUIET)
    sys.stdout.write(done.stdout)
    if done.returncode:
        return done.returncode
    text, count = one_object(first.read_bytes().decode("latin-1"))
    second.write_bytes(text.encode("latin-1"))
    first.unlink()
    done = subprocess.run([compiler, *(a for a in arguments if a != "/showIncludes"), "-Wno-unused-command-line-argument",
                           f"/Fo{obj}", str(second)],
                          stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, errors="replace", **QUIET)
    sys.stdout.write(done.stdout)
    return done.returncode


if __name__ == "__main__":
    sys.exit(main())
