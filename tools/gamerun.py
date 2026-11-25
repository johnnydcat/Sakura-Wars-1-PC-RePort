#!/usr/bin/env python3
"""Run the built game under a debugger: says where it crashed, takes pictures of its window, presses keys.

    python tools/gamerun.py [--dir FOLDER] [--seconds N] [--shot SECONDS:FILE.png ...] [--key SECONDS:NAME ...]
                            [--click SECONDS:X,Y ...] [--pad SECONDS:BUTTON[:HOLD] ...] [--wiggle FROM:TO ...]
                            [--exe build/bin/ADVcore.exe] [--map build/ADVcore.map]
                            [--quiet] [-- the game's own arguments ...]

Starts the game (in --dir, by default build/run) and watches it as a debugger does. When it crashes, prints the
exception and the call stack, each address named from the linker's map (the game is built with frame pointers).
The game's debug output (OutputDebugString) is printed as it comes, unless --quiet. --shot saves a picture of the
game's screen (the port writes it: 640x480, exact) that many seconds after the start; --key presses a key then (enter, esc, space, up, down, left, right,
tab, f1...f12, a letter or a digit), --click clicks the left button at a point of the game's 640x480 screen,
--pad presses a game pad's button (a b x y lb rb lt rt start back up down left right) for HOLD seconds (0.12),
--wiggle moves the cursor in a circle, a hundred times a second, between two times.
The keys and clicks go to the game alone, as messages
to its window (the port's own test input): nothing is typed into other programs, and the game needn't be in
front. After --seconds (20 by default) the game is closed. Exit status: 0 it ran until closed, 1 it crashed or ended by
itself with an error.

Windows only, standard library only (the Windows debugging API through ctypes).
"""
import argparse
import bisect
import ctypes
import re
import struct
import sys
import time
import zlib
from ctypes import wintypes
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
k32 = ctypes.WinDLL("kernel32", use_last_error=True)
u32 = ctypes.WinDLL("user32", use_last_error=True)
g32 = ctypes.WinDLL("gdi32", use_last_error=True)

DEBUG_ONLY_THIS_PROCESS = 0x2
DBG_CONTINUE, DBG_EXCEPTION_NOT_HANDLED = 0x00010002, 0x80010001
EXCEPTION, CREATE_THREAD, CREATE_PROCESS, EXIT_THREAD, EXIT_PROCESS, LOAD_DLL, UNLOAD_DLL, DEBUG_STRING = range(1, 9)
CODES = {0xC0000005: "access violation", 0xC00000FD: "stack overflow", 0xC0000094: "integer division by zero",
         0xC000001D: "illegal instruction", 0xC0000409: "stack buffer overrun / fast fail", 0x80000003: "breakpoint",
         0xC0000374: "heap corruption", 0xC0000096: "privileged instruction", 0xE06D7363: "C++ exception",
         0xC0000420: "assertion", 0x4000001F: "breakpoint (32-bit)", 0x406D1388: "thread name"}
KEYS = {"enter": 0x1C, "esc": 0x01, "space": 0x39, "tab": 0x0F, "up": 0xC8, "down": 0xD0, "left": 0xCB, "right": 0xCD,
        "lshift": 0x2A, "lctrl": 0x1D, "backspace": 0x0E,
        **{f"f{i}": 0x3A + i for i in range(1, 11)}, "f11": 0x57, "f12": 0x58,
        **{c: s for c, s in zip("1234567890", range(2, 12))},
        **{c: s for c, s in zip("qwertyuiop", range(0x10, 0x1A))}, **{c: s for c, s in zip("asdfghjkl", range(0x1E, 0x27))},
        **{c: s for c, s in zip("zxcvbnm", range(0x2C, 0x33))}}
PAD = {name: n for n, name in enumerate("a b x y lb rb lt rt start back up down left right".split())}


class STARTUPINFO(ctypes.Structure):
    _fields_ = [("cb", wintypes.DWORD), ("r", wintypes.LPWSTR), ("d", wintypes.LPWSTR), ("t", wintypes.LPWSTR),
                ("x", wintypes.DWORD), ("y", wintypes.DWORD), ("xs", wintypes.DWORD), ("ys", wintypes.DWORD),
                ("xc", wintypes.DWORD), ("yc", wintypes.DWORD), ("fa", wintypes.DWORD), ("flags", wintypes.DWORD),
                ("show", wintypes.WORD), ("r2", wintypes.WORD), ("r3", ctypes.c_void_p), ("i", wintypes.HANDLE),
                ("o", wintypes.HANDLE), ("e", wintypes.HANDLE)]


class PROCESS_INFORMATION(ctypes.Structure):
    _fields_ = [("process", wintypes.HANDLE), ("thread", wintypes.HANDLE), ("pid", wintypes.DWORD), ("tid", wintypes.DWORD)]


class Symbols:
    """Names for addresses, from the linker's map (public symbols and each object's static functions)."""
    def __init__(self, path: Path):
        self.at, self.names = [], []
        rows = []
        if path.exists():
            for line in path.read_text(encoding="mbcs", errors="replace").splitlines():
                m = re.match(r"\s*[0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+(?:0{8})?([0-9a-f]{8})\s+(?:f\s+)?(?:i\s+)?(\S+)?", line)   # (lld-link writes 16 digits)
                if m and int(m.group(2), 16):
                    rows.append((int(m.group(2), 16), m.group(1), m.group(3) or ""))
        rows.sort()
        self.at = [r[0] for r in rows]
        self.names = [(r[1], r[2]) for r in rows]

    def address(self, name: str) -> int | None:
        """Where one of the game's globals is, by the decompilation's name for it or its D_ name."""
        import json
        names = json.loads((ROOT / "config" / "symbols.json").read_text(encoding="utf-8"))["names"]
        key = next((k for k, v in names.items() if v == name), name)
        for at, (symbol, _) in zip(self.at, self.names):
            if symbol == "_" + key:
                return at
        return None

    def name(self, address: int) -> str:
        i = bisect.bisect_right(self.at, address) - 1
        if i < 0 or address - self.at[i] > 0x20000:
            return f"{address:08X}"
        name, where = self.names[i]
        return f"{address:08X}  {name}+{address - self.at[i]:#x}  ({where})"


def read(process, address: int, size: int) -> bytes | None:
    buffer = ctypes.create_string_buffer(size)
    got = ctypes.c_size_t()
    ok = k32.ReadProcessMemory(process, ctypes.c_void_p(address), buffer, size, ctypes.byref(got))
    return buffer.raw[:got.value] if ok else None


def context(thread) -> dict | None:
    raw = ctypes.create_string_buffer(716)   # WOW64_CONTEXT
    struct.pack_into("<I", raw, 0, 0x10007)  # control, integer, segments
    if not k32.Wow64GetThreadContext(thread, raw):
        return None
    edi, esi, ebx, edx, ecx, eax, ebp, eip, _, flags, esp = struct.unpack_from("<11I", raw, 0x9C)
    return dict(eax=eax, ebx=ebx, ecx=ecx, edx=edx, esi=esi, edi=edi, ebp=ebp, esp=esp, eip=eip)


def backtrace(process, regs: dict, symbols: Symbols, limit: int = 40, arguments: bool = False) -> list[str]:
    out = [symbols.name(regs["eip"])]
    ebp = regs["ebp"]
    for depth in range(limit):
        frame = read(process, ebp, 8)
        if not frame or len(frame) < 8:
            break
        up, ret = struct.unpack("<II", frame)
        if not ret:
            break
        if arguments and depth < 6:   # what the function was called with (the build keeps a frame per function)
            raw = read(process, ebp + 8, 24) or b""
            out[-1] += "   (" + " ".join(f"{w:08X}" for w in struct.unpack(f"<{len(raw) // 4}I", raw[:len(raw) // 4 * 4])) + ")"
            if depth < 3:   # and what those point to
                for w in struct.unpack(f"<{len(raw) // 4}I", raw[:len(raw) // 4 * 4])[:3]:
                    at = read(process, w, 48) if w >= 0x10000 else None
                    if at and len(at) == 48:
                        out[-1] += f"\n        {w:08X}: " +" ".join(f"{v:08X}" for v in struct.unpack("<12I", at))
        out.append(symbols.name(ret))
        if up <= ebp:
            break
        ebp = up
    return out


def windows_of(pid: int) -> list[int]:
    found = []

    @ctypes.WINFUNCTYPE(wintypes.BOOL, wintypes.HWND, wintypes.LPARAM)
    def each(window, _):
        owner = wintypes.DWORD()
        u32.GetWindowThreadProcessId(window, ctypes.byref(owner))
        if owner.value == pid and u32.IsWindowVisible(window):
            found.append(window)
        return True
    u32.EnumWindows(each, 0)
    return found


def message_boxes(pid: int) -> list[str]:
    """The texts of the message boxes the game has up (a box stops the game until it is answered)."""
    out = []
    for window in windows_of(pid):
        name = ctypes.create_unicode_buffer(64)
        u32.GetClassNameW(window, name, 64)
        if name.value != "#32770":
            continue
        parts = []
        title = ctypes.create_unicode_buffer(256)
        u32.GetWindowTextW(window, title, 256)
        parts.append(title.value)

        @ctypes.WINFUNCTYPE(wintypes.BOOL, wintypes.HWND, wintypes.LPARAM)
        def each(child, _):
            text = ctypes.create_unicode_buffer(512)
            u32.GetWindowTextW(child, text, 512)
            if text.value and text.value not in ("OK",):
                parts.append(text.value.replace("\n", " / "))
            return True
        u32.EnumChildWindows(window, each, 0)
        out.append(" | ".join(parts))
    return out


def bmp_to_png(source: Path, to: Path) -> str:
    """The port's picture of the game's screen (a 24-bit .bmp) as a PNG file."""
    data = source.read_bytes()
    offset, = struct.unpack_from("<I", data, 10)
    width, height = struct.unpack_from("<ii", data, 18)
    stride = (width * 3 + 3) & ~3
    rows = b"".join(b"\0" + bytes(c for i in range(0, width * 3, 3) for c in (row[i + 2], row[i + 1], row[i]))
                    for row in (data[offset + y * stride:offset + y * stride + width * 3] for y in range(height - 1, -1, -1)))

    def chunk(kind: bytes, body: bytes) -> bytes:
        return struct.pack(">I", len(body)) + kind + body + struct.pack(">I", zlib.crc32(kind + body))
    to.parent.mkdir(parents=True, exist_ok=True)
    to.write_bytes(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", width, height, 8, 2, 0, 0, 0))
                   + chunk(b"IDAT", zlib.compress(rows, 6)) + chunk(b"IEND", b""))
    return f"{to} ({width}x{height})"


def post(pid: int, kind: int, value: int, other: int) -> None:
    """Input for the game alone: the port's window takes this message as a key, a mouse button or the cursor."""
    message = u32.RegisterWindowMessageW("SW1PortInput")
    for window in windows_of(pid):
        u32.PostMessageW(window, message, kind, (value & 0xFFFF) | (other & 0xFFFF) << 16)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("--exe", default=str(ROOT / "build" / "bin" / "ADVcore.exe"))
    parser.add_argument("--map", default=str(ROOT / "build" / "ADVcore.map"))
    parser.add_argument("--dir", default=str(ROOT / "build" / "run"))
    parser.add_argument("--seconds", type=float, default=20)
    parser.add_argument("--shot", action="append", default=[])
    parser.add_argument("--key", action="append", default=[])
    parser.add_argument("--click", action="append", default=[])
    parser.add_argument("--pad", action="append", default=[])
    parser.add_argument("--wiggle", action="append", default=[])
    parser.add_argument("--peek", action="append", default=[], help="SECONDS:NAME[+OFFSET] prints 4 bytes of the game's global")
    parser.add_argument("--quiet", action="store_true")
    parser.add_argument("--stack", action="append", default=[], help="SECONDS: prints the main thread's call stack then")
    parser.add_argument("--times", action="store_true", help="the time before each line of the game's trace")
    parser.add_argument("rest", nargs=argparse.REMAINDER)
    args = parser.parse_args()
    extra = args.rest[1:] if args.rest[:1] == ["--"] else args.rest
    symbols = Symbols(Path(args.map))
    u32.SetProcessDPIAware()

    events = []   # (seconds, kind, value)
    for item in args.shot:
        t, _, path = item.partition(":")
        events.append((float(t), "shot", Path(path)))
    for item in args.key:
        t, _, name = item.partition(":")
        if name.lower() not in KEYS:
            sys.exit(f"gamerun.py: no key called {name}: " + " ".join(KEYS))
        events.append((float(t), "keydown", KEYS[name.lower()]))
        events.append((float(t) + 0.12, "keyup", KEYS[name.lower()]))
    for item in args.wiggle:
        import math
        start, _, end = item.partition(":")
        for n in range(int((float(end) - float(start)) * 100)):
            events.append((float(start) + n / 100, "move", (int(320 + 200 * math.cos(n / 30)), int(240 + 150 * math.sin(n / 30)))))
    for item in args.pad:
        t, name, hold = (item.split(":") + ["0.12"])[:3]
        if name.lower() not in PAD:
            sys.exit(f"gamerun.py: no pad button called {name}: " + " ".join(PAD))
        events += [(float(t), "paddown", PAD[name.lower()]), (float(t) + float(hold), "padup", PAD[name.lower()])]
    for item in args.click:
        t, _, at = item.partition(":")
        x, y = at.split(",")
        events += [(float(t), "move", (int(x), int(y))), (float(t) + 0.15, "down", 0), (float(t) + 0.3, "up", 0)]
    for item in args.stack:
        events.append((float(item), "stack", None))
    for item in args.peek:
        t, _, name = item.partition(":")
        events.append((float(t), "peek", name))
    events.sort(key=lambda e: e[0])

    import os
    os.environ.setdefault("_NO_DEBUG_HEAP", "1")   # the heap an ordinary run has, not the debugger's filled one
    command = subprocess_list([args.exe, "-dir", args.dir, "-background", *extra])
    startup, info = STARTUPINFO(), PROCESS_INFORMATION()
    startup.cb = ctypes.sizeof(startup)
    k32.CreateProcessW.argtypes = [wintypes.LPCWSTR, wintypes.LPWSTR, ctypes.c_void_p, ctypes.c_void_p, wintypes.BOOL,
                                   wintypes.DWORD, ctypes.c_void_p, wintypes.LPCWSTR, ctypes.c_void_p, ctypes.c_void_p]
    for f in (k32.ReadProcessMemory, k32.Wow64GetThreadContext, k32.TerminateProcess, k32.CloseHandle):
        f.argtypes = None
    k32.ReadProcessMemory.argtypes = [wintypes.HANDLE, ctypes.c_void_p, ctypes.c_void_p, ctypes.c_size_t, ctypes.c_void_p]
    k32.Wow64GetThreadContext.argtypes = [wintypes.HANDLE, ctypes.c_void_p]
    k32.TerminateProcess.argtypes = [wintypes.HANDLE, wintypes.UINT]
    k32.CloseHandle.argtypes = [wintypes.HANDLE]
    if not k32.CreateProcessW(None, ctypes.create_unicode_buffer(command), None, None, False, DEBUG_ONLY_THIS_PROCESS,
                              None, args.dir, ctypes.byref(startup), ctypes.byref(info)):
        sys.exit(f"gamerun.py: can't start {args.exe}: {ctypes.WinError(ctypes.get_last_error())}")
    process, pid = info.process, info.pid
    threads = {info.tid: info.thread}
    start = time.monotonic()
    event = ctypes.create_string_buffer(176)
    crashed, exit_code, closing = False, None, False
    first_fault = None
    shot_file, pending = Path(args.dir) / "port_shot.bmp", []
    seen_breakpoint = 0
    while True:
        now = time.monotonic() - start
        while events and events[0][0] <= now:
            _, kind, value = events.pop(0)
            if kind == "shot":
                shot_file.unlink(missing_ok=True)
                post(pid, 4, 0, 0)
                pending.append((now + 3, value))
            elif kind == "peek":
                base, _, offset = value.partition("+")
                where = symbols.address(base)
                where = where + int(offset, 0) if where and offset else where
                raw = read(process, where, 4) if where else None
                print(f"[{now:5.1f}s] {value} = " + (str(struct.unpack('<i', raw)[0]) if raw and len(raw) == 4 else "?"), flush=True)
            elif kind == "stack":   # what the game's main thread (the first) is doing now
                thread = next(iter(threads.values()), None)
                if thread:
                    k32.SuspendThread(wintypes.HANDLE(thread))
                    regs = context(thread)
                    lines = backtrace(process, regs, symbols, limit=40) if regs else []
                    k32.ResumeThread(wintypes.HANDLE(thread))
                    print(f"[{now:6.2f}] stack: " + " < ".join(" ".join(line.split()[1:2]) or line.split()[0] for line in lines), flush=True)
            elif kind == "move":
                post(pid, 3, *value)
            elif kind in ("down", "up"):
                post(pid, 2, value, kind == "down")
            elif kind in ("paddown", "padup"):
                post(pid, 5, value, kind == "paddown")
            else:
                post(pid, 1, value, kind == "keydown")
        if pending and shot_file.exists():
            try:
                said = bmp_to_png(shot_file, pending[0][1])
                shot_file.unlink(missing_ok=True)
                pending.pop(0)
                print(f"[{now:5.1f}s] picture: {said}", flush=True)
            except (OSError, struct.error):
                pass   # (the game is still writing it: the next turn of the loop)
        elif pending and now > pending[0][0]:
            print(f"[{now:5.1f}s] no picture: the game didn't answer ({pending.pop(0)[1]})", flush=True)
        if now > args.seconds and not closing and not pending:
            closing = True
            for text in message_boxes(pid):
                print(f"[{now:5.1f}s] MESSAGE BOX: {text}", flush=True)
            k32.TerminateProcess(process, 0)
        if not k32.WaitForDebugEvent(event, 5 if events and events[0][0] - (time.monotonic() - start) < 0.05 else 50):
            continue
        code, _, tid = struct.unpack_from("<III", event, 0)
        status = DBG_CONTINUE
        if code == CREATE_PROCESS:
            file, _, thread = struct.unpack_from("<QQQ", event, 16)
            threads[tid] = thread
            if file:
                k32.CloseHandle(file)
        elif code == CREATE_THREAD:
            threads[tid] = struct.unpack_from("<Q", event, 16)[0]
        elif code == EXIT_THREAD:
            threads.pop(tid, None)
        elif code == LOAD_DLL:
            file = struct.unpack_from("<Q", event, 16)[0]
            if file:
                k32.CloseHandle(file)
        elif code == DEBUG_STRING:
            address, unicode, length = struct.unpack_from("<QHH", event, 16)
            text = read(process, address, length * (2 if unicode else 1)) or b""
            if not args.quiet:
                said = text.decode("utf-16-le" if unicode else "cp932", "replace").rstrip("\0")
                if args.times:
                    said = "".join(f"[{now:6.2f}] {line}\n" for line in said.splitlines())
                sys.stdout.write(said if said.endswith("\n") else said + "\n")
                sys.stdout.flush()
        elif code == EXCEPTION:
            what, _, _, address, count = struct.unpack_from("<IIQQI", event, 16)
            params = struct.unpack_from("<15Q", event, 16 + 32)[:count]
            first = struct.unpack_from("<I", event, 16 + 152)[0]
            if what in (0x80000003, 0x4000001F) and seen_breakpoint < 2:
                seen_breakpoint += 1   # the loader's own, when a debugger starts a program
            elif what == 0x406D1388:
                pass
            else:
                status = DBG_EXCEPTION_NOT_HANDLED
                fatal = not first or what in (0xC00000FD, 0xC0000409, 0xC0000374)
                if first and what == 0xC0000005 and first_fault is None:
                    # where it first went wrong: by the time nobody has handled it, the stack is the handlers'
                    regs = context(threads.get(tid))
                    if regs:
                        raw = read(process, regs["esp"], 4 * 64) or b""
                        words = struct.unpack(f"<{len(raw) // 4}I", raw[:len(raw) // 4 * 4])
                        first_fault = (address, params, regs, backtrace(process, regs, symbols, arguments=True),
                                       [w for w in words if symbols.at and symbols.at[0] <= w <= symbols.at[-1] + 0x1000])
                if fatal and not crashed:
                    crashed = True
                    regs = context(threads.get(tid))
                    print(f"\n[{now:5.1f}s] CRASH: {CODES.get(what, 'exception')} ({what:#010x}) at {symbols.name(address)}")
                    if what == 0xC0000005 and len(params) >= 2:
                        print(f"  {'writing' if params[0] == 1 else 'executing' if params[0] == 8 else 'reading'} address {params[1]:#010x}")
                    if regs:
                        print("  " + " ".join(f"{k}={v:08X}" for k, v in regs.items()))
                        print("  call stack:")
                        for line in backtrace(process, regs, symbols):
                            print("    " + line)
                        raw = read(process, regs["esp"], 4 * 48) or b""
                        words = struct.unpack(f"<{len(raw) // 4}I", raw[:len(raw) // 4 * 4])
                        code = [w for w in words if symbols.at and symbols.at[0] <= w <= symbols.at[-1] + 0x1000]
                        if code:
                            print("  code addresses on the stack (the nearest first; some are stale):")
                            for w in code[:16]:
                                print("    " + symbols.name(w))
                    if first_fault:
                        _, _, regs1, trace1, code1 = first_fault
                        print(f"  the first access violation: at {symbols.name(first_fault[0])}, touching {first_fault[1][1] if len(first_fault[1]) > 1 else 0:#010x}")
                        print("  " + " ".join(f"{k}={v:08X}" for k, v in regs1.items()))
                        for line in trace1:
                            print("    " + line)
                        print("  code addresses on the stack then (the nearest first; some are stale):")
                        for w in code1[:20]:
                            print("    " + symbols.name(w))
                    sys.stdout.flush()
                    k32.TerminateProcess(process, 3)
                elif first and not args.quiet and what not in (0xE06D7363,):
                    print(f"[{now:5.1f}s] (handled?) {CODES.get(what, 'exception')} ({what:#010x}) at {symbols.name(address)}", flush=True)
        elif code == EXIT_PROCESS:
            exit_code = struct.unpack_from("<I", event, 16)[0]
            k32.ContinueDebugEvent(pid, tid, DBG_CONTINUE)
            break
        k32.ContinueDebugEvent(pid, tid, status)
    took = time.monotonic() - start
    if crashed:
        return 1
    if closing:
        print(f"[{took:5.1f}s] closed after {args.seconds:g} seconds: it was still running")
        return 0
    print(f"[{took:5.1f}s] the game ended by itself, exit code {exit_code:#x}")
    return 0 if exit_code == 0 else 1


def subprocess_list(arguments: list[str]) -> str:
    import subprocess
    return subprocess.list2cmdline(arguments)


if __name__ == "__main__":
    sys.exit(main())
