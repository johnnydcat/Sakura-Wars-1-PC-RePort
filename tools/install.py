#!/usr/bin/env python3
"""Set the game's folder up from your own copy: the DVD, or a folder the game is installed in.

    python tools/install.py SOURCE FOLDER [--xdelta PATCH] [--port EXE] [--force]
                            [--build [--accept-ms-license] [--sdk DIR]]
                            [--english-jp DISCS --english-en DISCS [the other --english options]]
    python tools/install.py --add-english FOLDER --english-jp DISCS --english-en DISCS
                            [--english-extra FILE ...] [--english-strings FILE ...]
                            [--english-subtitles DIR] [--english-pictures DIR] [--english-start]
                            [--port EXE] [--build [--accept-ms-license] [--sdk DIR]]
    python tools/install.py --licenses

(tools/install_gui.py does the same in windows, a step at a time.)

--licenses prints what the installer's package carries of others, with every licence's text, and stops
(tools/licences.py; from a checkout nothing is bundled, and it says so).

SOURCE is the DVD (its drive, `D:\\`, or a copy of its files: the folder with data1.hdr) or an installed game (the
folder with ADVcore.exe and SAKURA1). FOLDER is where the game goes; it may be SOURCE itself for an installed game,
which then gets only the programs. What it does:

- the data: MACRO, MOVIE, SAKURA1, SAKURA2, SAKURA3 and SAVE (from an installed game, with your saves), read out of
  the DVD's InstallShield cabinets or copied. The files are checked against the list in config/files.txt first.
  A file already there with the right size is left alone, so it can be run again after an interruption; --force
  writes everything again.
- the original program: the port is built from the unprotected ADVcore.exe (1,388,544 bytes). The DVD's, and an
  installation's that was never patched, is the copy-protected one (2,772,488 bytes): give the xdelta3 patch that
  makes the one from the other with --xdelta. The result is checked (SHA-256) and written to FOLDER as
  ADVcore.original.exe: what tools/configure.py wants as --orig.
- the port: build/bin/ADVcore.exe (or --port EXE), if it is built, is copied to FOLDER as ADVcore.exe.
  --build builds it first, here, from this source and the original program, with clang (tools/portbuild.py: the
  installer's packages bring the compiler, a checkout takes the one on the PATH). That needs Microsoft's headers
  and libraries, which xwin downloads from Microsoft once you accept Microsoft's licence for them
  (--accept-ms-license; https://go.microsoft.com/fwlink/?LinkId=2086102), or which --sdk DIR has already.
  The build takes minutes, so what can stop the installing is looked at before it: SOURCE and its program, the
  patch, the game's files, whether FOLDER can be written to, the compiler and Microsoft's files.

English (where this source has tools/english.py): --english-jp and --english-en put the English resources into
FOLDER's ENGLISH folder as well, after the game and the program (tools/install_english.py). They are made here
from your own files: the text by tools/english.py, from the game and the Saturn version's discs (DISCS: a
folder with the disc images, or one image; --english-jp the Japanese discs, --english-en the fan translation's),
with translation files of yours (--english-extra: english.py's --extra) and string lists (--english-strings:
its --strings), each as often as you like; --english-subtitles DIR copies DIR's .srt files to ENGLISH\\MOVIE;
--english-pictures DIR builds the pictures redrawn in DIR (a folder tools/spr.py decode wrote) into ENGLISH
(tools/spr.py build); --english-start writes `language = english` into SAVE\\port.ini, so that the game starts
in English. If the English can't all be made, the rest of the install stays and the exit code is 2.
--add-english FOLDER does only that, for a game the port is installed in already: its data is left as it is.
If its ADVcore.exe can't read English (a port built without it), the port is built from this source (--build,
as above), or --port EXE is taken if that one can, and it replaces ADVcore.exe; ADVcore.original.exe, the saves
and the settings stay. Run on a folder that has English, it makes the English again (files of yours in ENGLISH
stay, unless one of the same name is made).

It runs on Linux as well, where the port is played with Wine: there it also writes sakura1.sh into FOLDER, which
starts the game.

Nothing is written to the registry, and nothing to SOURCE. Standard library only.
"""
import argparse
import hashlib
import os
import shutil
import stat
import string
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import install_english  # noqa: E402
import iscab  # noqa: E402
import licences  # noqa: E402
import portbuild  # noqa: E402
import vcdiff  # noqa: E402

ROOT = portbuild.ROOT
PORT = ROOT / "build" / "bin" / "ADVcore.exe"
MANIFEST = ROOT / "config" / "files.txt"
UNPROTECTED = "2a5c088ed987b0fbddaeef54de2c0cca1beb8cbd5922dbe9d5fe5ba07dddd1d9"
PROTECTED = "517da5f8c9bcce26fd1c51369c8d34a9cf1b1fbf99b64b218243a4071e3b5a8c"   # the DVD's Sakura1\ADVcore.exe
# the patch that makes the unprotected program from the DVD's (the user's own file; any that gives the right
# result is taken, this is the one known to)
PATCH_NAME, PATCH_SIZE = "sak.xdelta", 624967
PATCH_MD5 = "321ff4d8ca7c0b1c89caa12339981d99"
PATCH_SHA256 = "085a3ee3f9b160df56c942992935dd18a4c7bad5e01007bdb6a52b60c99192ba"
DATA = ("MACRO", "MOVIE", "SAKURA1", "SAKURA2", "SAKURA3")
ORIGINAL = "ADVcore.original.exe"
LAUNCHER = "sakura1.sh"   # (not on Windows) starts the port with Wine
PROTECTED_NAME = "ADVcore.protected.exe"
PIECE = 1 << 20

# What the port's program loads that it doesn't say in its import table, and where to get what Windows may lack.
LOADED_LATER = ("dsound.dll", "msadp32.acm")   # DirectSound; the Microsoft ADPCM codec (the game's .wav files)
VC_REDIST = ("Visual C++ Redistributable (x86)", "https://aka.ms/vs/17/release/vc_redist.x86.exe")
MEDIA_PACK = ("Media Feature Pack (Windows N editions)",
              "https://support.microsoft.com/en-us/topic/media-feature-pack-list-for-windows-n-editions-c1c6fffa-d052-8338-7a79-a4bb980a700a")
LINKS = {
    "vcruntime140.dll": VC_REDIST, "msvcp140.dll": VC_REDIST,
    "dsound.dll": ("DirectX End-User Runtime", "https://www.microsoft.com/download/details.aspx?id=35"),
    "msadp32.acm": MEDIA_PACK, "msacm32.dll": MEDIA_PACK,
}


class InstallError(Exception):
    pass


class Console:
    """Where the steps report: lines, and how far a long one is. The windows have their own."""

    def __init__(self):
        self.shown, self.tty = -1, sys.stdout.isatty()

    def say(self, text: str) -> None:
        print(text, flush=True)

    def phase(self, text: str) -> None:
        """A long step begins (its progress follows)."""
        print(text, flush=True)

    def progress(self, done: int, total: int, unit: str = "MB") -> None:
        if unit != "MB":   # (the build's steps: each prints its own line)
            return
        percent = done * 100 // max(total, 1)
        if percent != self.shown and (self.tty or percent % 10 == 0):
            self.shown = percent
            print(f"\r  {percent:3d}%  {done >> 20} of {total >> 20} MB" if self.tty else f"  {percent:3d}%",
                  end="" if self.tty else "\n", flush=True)
        if done >= total:
            if self.tty and self.shown >= 0:
                print()
            self.shown = -1


def sha256(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def child(folder: Path, name: str) -> Path | None:
    """The entry of folder called name, whatever its letters' case."""
    try:
        if (folder / name).exists():
            return folder / name
        for entry in folder.iterdir():
            if entry.name.lower() == name.lower():
                return entry
    except OSError:
        pass
    return None


def kind_of(source: Path) -> str | None:
    """"dvd", "installed", or None: what the folder is."""
    try:
        if not source.is_dir():
            return None
    except OSError:
        return None
    if child(source, "data1.hdr"):
        return "dvd"
    if child(source, "SAKURA1"):
        return "installed"
    return None


def find_dvds() -> list[Path]:
    """The drives (elsewhere: the mounted discs) that hold the game's DVD."""
    if os.name != "nt":
        found = []
        for pattern in ("/media/*", "/media/*/*", "/run/media/*/*", "/mnt/*", "/Volumes/*"):
            found += [p for p in sorted(Path("/").glob(pattern[1:])) if kind_of(p) == "dvd" and child(p, "Sakura1")]
        return found
    import ctypes
    ctypes.windll.kernel32.SetErrorMode(1)   # no "there is no disk in the drive" box
    mask = ctypes.windll.kernel32.GetLogicalDrives()
    drives = [Path(f"{letter}:\\") for n, letter in enumerate(string.ascii_uppercase) if mask >> n & 1]
    return [d for d in drives if kind_of(d) == "dvd" and child(d, "Sakura1")]


def programs(source: Path, kind: str) -> list[Path]:
    """Where the original program may be in the source, the likeliest first."""
    if kind == "dvd":
        sub = child(source, "Sakura1")
        found = [child(sub, "ADVcore.exe")] if sub else []
    else:
        found = [child(source, ORIGINAL), child(source, "ADVcore.exe"), child(source, PROTECTED_NAME)]
    return [p for p in found if p]


def manifest() -> dict[str, tuple[int, str]]:
    """The game's data files: path (upper case, with \\) -> size, MD5."""
    files = {}
    for line in MANIFEST.read_text(encoding="utf-8").splitlines():
        if line and not line.startswith("#"):
            md5, size, name = line.split(" ", 2)
            files[name] = (int(size), md5)
    return files


def target_of(name: str) -> str | None:
    """Where a file of the DVD's cabinets goes in the game's folder (None: not the game's data)."""
    if name.split("\\")[0].upper() in DATA:
        return name
    if name.upper() == "INDEX.DAT":   # the saves' index: the installer puts it in SAVE
        return "SAVE\\INDEX.DAT"
    return None


def open_cabinet(source: Path) -> iscab.Cabinet:
    try:
        return iscab.Cabinet(source)
    except (iscab.CabError, OSError, struct.error, ValueError) as e:
        raise InstallError(f"the DVD's cabinets can't be read: {e}") from None


def check_dvd(source: Path) -> tuple[list[str], list[str]]:
    """The DVD's cabinets against the list: the files they lack, the ones that differ. (What is in the files is
    checked as they are read out.)"""
    cab = open_cabinet(source)
    for number in sorted({f.volume for f in cab.files if target_of(f.name)}):
        if not child(source, f"data{number}.cab"):
            raise InstallError(f"{source} has no data{number}.cab")
    have = {target_of(f.name).upper(): f for f in cab.files if target_of(f.name)}
    wanted = manifest()
    missing = sorted(set(wanted) - set(have))
    differ = sorted(n for n in set(wanted) & set(have)
                    if have[n].size != wanted[n][0] or have[n].md5.hex() != wanted[n][1])
    return missing, differ


def check_installed(source: Path, ui, deep: bool) -> tuple[list[str], list[str]]:
    """An installed game's files against the list: the missing ones, the ones that differ (by size; deep: by
    what is in them too)."""
    wanted = manifest()
    have = {}
    for top in (*DATA, "SAVE"):
        folder = child(source, top)
        if folder:
            for path in folder.rglob("*"):
                if path.is_file():
                    have["\\".join((top, *path.relative_to(folder).parts)).upper()] = path
    missing = sorted(set(wanted) - set(have))
    differ = []
    total, done = sum(size for size, _ in wanted.values()), 0
    for name in sorted(set(wanted) & set(have)):
        size, md5 = wanted[name]
        if have[name].stat().st_size != size:
            differ.append(name)
        elif deep:
            digest = hashlib.md5()
            with open(have[name], "rb") as f:
                while piece := f.read(PIECE):
                    digest.update(piece)
                    done += len(piece)
                    ui.progress(done, total)
            if digest.hexdigest() != md5:
                differ.append(name)
    return missing, differ


def needed(out: Path, size: int, dest: Path, force: bool) -> bool:
    """Whether out is to be written: it is missing, or not the size it should be. A save that is there stays."""
    if force or not out.exists():
        return True
    if out.relative_to(dest).parts[0].upper() == "SAVE":
        return False
    return out.stat().st_size != size


def room(folder: Path, wanted: int) -> None:
    at = folder
    while not at.exists() and at != at.parent:
        at = at.parent
    free = shutil.disk_usage(at).free
    if free < wanted + (64 << 20):
        raise InstallError(f"{at} has {free >> 20} MB free: {wanted >> 20} MB are needed")


def writable(folder: Path) -> None:
    """Stops unless files can be written into folder; makes it if it isn't there."""
    probe = folder / ".sw1port-write-test"
    try:
        folder.mkdir(parents=True, exist_ok=True)
        probe.write_bytes(b"")
        probe.unlink()
    except OSError as e:
        raise InstallError(f"{folder} can't be written to: {e.strerror or e}") from None


def write(path: Path, data: bytes) -> None:
    """Writes the file, over one that is read-only too (what is copied off a disc is)."""
    if path.exists():
        os.chmod(path, stat.S_IWRITE | stat.S_IREAD)
    path.write_bytes(data)


def copy_dvd(source: Path, dest: Path, force: bool, ui) -> None:
    cab = open_cabinet(source)
    wanted = [(f, dest / Path(*target_of(f.name).split("\\"))) for f in cab.files if target_of(f.name)]
    if not wanted:
        raise InstallError(f"{source}: the cabinets hold none of the game's data")
    todo = [(f, out) for f, out in wanted if needed(out, f.size, dest, force)]
    ui.say(f"Data: {len(wanted)} files on the DVD, {len(todo)} to write")
    total, done = sum(f.size for f, _ in todo), 0
    room(dest, total)
    for file, out in todo:
        out.parent.mkdir(parents=True, exist_ok=True)
        try:
            with open(out, "wb") as f:
                for piece in cab.read(file):
                    f.write(piece)
                    done += len(piece)
                    ui.progress(done, total)
        except iscab.CabError as e:
            out.unlink(missing_ok=True)
            raise InstallError(str(e)) from None
        except BaseException:
            out.unlink(missing_ok=True)   # no half-written file left looking whole
            raise
    (dest / "SAVE").mkdir(parents=True, exist_ok=True)


def copy_installed(source: Path, dest: Path, force: bool, ui) -> None:
    wanted = []
    for name in (*DATA, "SAVE"):
        top = child(source, name)
        if top is None:
            if name == "SAVE":
                continue
            raise InstallError(f"{source} has no {name} folder: not a whole installation")
        for path in top.rglob("*"):
            if path.is_file():
                wanted.append((path, dest / name / path.relative_to(top)))
    todo = [(path, out) for path, out in wanted if needed(out, path.stat().st_size, dest, force)]
    ui.say(f"Data: {len(wanted)} files in {source}, {len(todo)} to copy")
    total, done = sum(path.stat().st_size for path, _ in todo), 0
    room(dest, total)
    for path, out in todo:
        out.parent.mkdir(parents=True, exist_ok=True)
        try:
            with open(path, "rb") as src, open(out, "wb") as f:
                while piece := src.read(PIECE):
                    f.write(piece)
                    done += len(piece)
                    ui.progress(done, total)
        except BaseException:
            out.unlink(missing_ok=True)
            raise
        os.utime(out, (path.stat().st_atime, path.stat().st_mtime))
    (dest / "SAVE").mkdir(parents=True, exist_ok=True)


def original(candidates: list[Path]) -> tuple[Path, bytes, str]:
    """The source's original program: its path, its bytes, and "unprotected", "protected" (the DVD's) or
    "unknown". An unprotected one is preferred."""
    found = [(p, p.read_bytes()) for p in candidates if p.exists()]
    if not found:
        raise InstallError("there is no ADVcore.exe in the source")
    for path, data in found:
        if sha256(data) == UNPROTECTED:
            return path, data, "unprotected"
    for path, data in found:
        if sha256(data) == PROTECTED:
            return path, data, "protected"
    return (*found[0], "unknown")


def patched(path: Path, data: bytes, patch: Path) -> bytes:
    """The program with the xdelta3 patch applied: the unprotected one, or an InstallError that says why not."""
    try:
        delta = patch.read_bytes()
    except OSError as e:
        raise InstallError(f"{patch} can't be read: {e.strerror}") from None
    try:
        result = vcdiff.apply(data, delta)
    except vcdiff.PatchError as e:
        raise InstallError(f"{patch.name} doesn't apply to {path}: {e}") from None
    if sha256(result) != UNPROTECTED:
        raise InstallError(f"{patch.name} applies to {path}, but what it makes is not the program the port is built "
                           f"from (SHA-256 {sha256(result)[:12]}..., {len(result):,} bytes; wanted "
                           f"{UNPROTECTED[:12]}..., 1,388,544 bytes)")
    return result


def finish(dest: Path, program: bytes, port: Path, ui) -> bool:
    """The programs into the game's folder; whether the port's was there to copy."""
    dest.mkdir(parents=True, exist_ok=True)
    built = port.read_bytes() if port.exists() else None
    if built is not None and sha256(built) in (UNPROTECTED, PROTECTED):
        raise InstallError(f"{port} is the original program, not the port's")
    write(dest / ORIGINAL, program)
    ui.say(f"Wrote {dest / ORIGINAL}")
    if built is None:
        return False
    there = dest / "ADVcore.exe"
    if there.exists() and sha256(there.read_bytes()) == PROTECTED:
        os.chmod(there, stat.S_IWRITE | stat.S_IREAD)
        there.replace(dest / PROTECTED_NAME)   # (FOLDER is the installed game itself: its program is kept)
        ui.say(f"Kept the copy-protected program as {dest / PROTECTED_NAME}")
    write(there, built)
    ui.say(f"Wrote {there} (the port, from {port})")
    if os.name != "nt":
        launcher = dest / LAUNCHER
        launcher.write_text('#!/bin/sh\n# Starts the port with Wine; options as ADVcore.exe takes them (-fullscreen, -scale N ...).\n'
                            'cd "$(dirname "$0")" && exec wine ADVcore.exe "$@"\n', encoding="utf-8", newline="\n")
        launcher.chmod(0o755)
        ui.say(f"Wrote {launcher} (starts it with Wine)")
    return True


def imports(program: Path) -> list[str]:
    """The libraries a Windows program names in its import table."""
    d = program.read_bytes()
    pe, = struct.unpack_from("<I", d, 0x3c)
    count, = struct.unpack_from("<H", d, pe + 6)
    optional, = struct.unpack_from("<H", d, pe + 20)
    sections = [struct.unpack_from("<IIII", d, pe + 24 + optional + 40 * n + 8) for n in range(count)]

    def at(rva: int) -> int:
        for size, start, raw, offset in sections:
            if start <= rva < start + max(size, raw):
                return rva - start + offset
        raise ValueError(rva)

    names, entry = [], at(struct.unpack_from("<I", d, pe + 24 + 96 + 8)[0])
    while struct.unpack_from("<I", d, entry + 12)[0]:
        name = at(struct.unpack_from("<I", d, entry + 12)[0])
        names.append(d[name:d.index(b"\0", name)].decode("ascii"))
        entry += 20
    return names


def requirements(port: Path) -> list[tuple[str, bool, tuple[str, str] | None]]:
    """What the port's program needs of the system: (file, whether Windows has it, (name, link) of what brings
    it if known). The port links its C++ runtime in and brings its own DirectDraw, DirectInput and movie
    decoder, so this is what Windows itself comes with. Elsewhere the port runs with Wine: Wine, and a Japanese
    font for the game's text (Wine draws it with what the system has)."""
    if os.name != "nt":
        fonts = ""
        if shutil.which("fc-list"):
            import subprocess
            fonts = subprocess.run(["fc-list", ":lang=ja", "family"], capture_output=True, text=True).stdout.strip()
        return [("Wine", shutil.which("wine") is not None,
                 ("Wine, with its 32-bit part (Debian and Ubuntu: the packages wine and wine32:i386)", "https://gitlab.winehq.org/wine/wine/-/wikis/Download")),
                ("a Japanese font", bool(fonts),
                 ("IPA Gothic (Debian and Ubuntu: the package fonts-ipafont-gothic)", "https://moji.or.jp/ipafont/"))]
    names = ["KERNEL32.dll", "USER32.dll", "GDI32.dll", "ADVAPI32.dll", "ole32.dll", "SHELL32.dll", "WINMM.dll",
             "MSACM32.dll"]
    if port.exists():
        try:
            names = imports(port)
        except (ValueError, struct.error, OSError):
            pass
    names += [n for n in LOADED_LATER if n.lower() not in {x.lower() for x in names}]
    windows = Path(os.environ.get("SystemRoot", r"C:\Windows"))
    folder = windows / "SysWOW64" if (windows / "SysWOW64").is_dir() else windows / "System32"   # the port is 32-bit
    return [(n, (folder / n).exists() or n.lower().startswith("api-ms-"), LINKS.get(n.lower())) for n in names]


def port_folder(folder: Path) -> tuple[bool, tuple | None, bool]:
    """For adding English to a game the port is installed in: whether its ADVcore.exe reads English already, the
    original program the port is built from if it doesn't (path, bytes, what: as original() gives them; None if
    there is none), and whether the folder has English already. An InstallError if it isn't such a folder."""
    if not folder.is_dir():
        raise InstallError(f"{folder} is not a folder.")
    if kind_of(folder) != "installed":
        raise InstallError(f"{folder} is not a game folder: it has no SAKURA1 folder.")
    for name in ("MACRO", "SAKURA2"):
        if child(folder, name) is None:
            raise InstallError(f"{folder} has no {name} folder: not a whole game.")
    program = child(folder, "ADVcore.exe")
    if program is None or not install_english.is_port(program):
        raise InstallError(f"{folder} has no ADVcore.exe: " if program is None else
                           f"{program} is not the port's program (it is the game's own, or another): "
                           "the port is not installed there. Install it first, with English.")
    found = [p for p in (child(folder, ORIGINAL), child(folder, PROTECTED_NAME)) if p]
    try:
        before = original(found) if found else None
    except OSError as e:
        raise InstallError(f"{found[0]} can't be read: {e.strerror}") from None
    return install_english.reads_english(program), before, child(folder, "ENGLISH") is not None


def english_choice(args):
    """The --english-* options as an install_english.Choice (None: no English asked for); stops if they don't
    make one."""
    others = (args.english_extra or args.english_strings or args.english_subtitles or args.english_pictures
              or args.english_start)
    if not (args.english_jp or args.english_en or others or args.add_english):
        return None
    if not (args.english_jp and args.english_en):
        raise InstallError("the English needs both --english-jp DISCS (the Japanese Saturn discs) and --english-en "
                           "DISCS (the translated ones)")
    return install_english.Choice(args.english_jp.resolve(), args.english_en.resolve(),
                                  [p.resolve() for p in args.english_extra or []],
                                  [p.resolve() for p in args.english_strings or []],
                                  args.english_subtitles.resolve() if args.english_subtitles else None,
                                  args.english_pictures.resolve() if args.english_pictures else None,
                                  bool(args.english_start))


def check_english(choice, ui) -> None:
    problems, found = install_english.check(choice)
    if problems:
        raise InstallError("the English can't be made as asked:\n  " + "\n  ".join(problems))
    for line in found:
        ui.say(f"English: {line}")


def make_english(dest: Path, choice, ui) -> int:
    """The English into dest; the exit code (2: not all of it was made)."""
    failed = install_english.make(dest, choice, ui)
    if failed:
        ui.say("The English could not all be made (the rest of the install is done):\n  " + "\n  ".join(failed))
        return 2
    ui.say(f"English: ready in {dest / 'ENGLISH'}" + ("" if choice.start else
           " (start the game with -english, or choose English in its settings)"))
    return 0


def add_english(args, ui) -> int:
    """--add-english FOLDER: the English, and the port's program if the one there can't read it."""
    dest = args.add_english.resolve()
    choice = english_choice(args)
    reads, before, has = port_folder(dest)
    ui.say(f"Game: {dest}, with the port" + ("; it has English already, which is made again" if has else ""))
    check_english(choice, ui)
    program, port = None, args.port.resolve() if args.port else PORT
    sdk = args.sdk.resolve() if args.sdk else None
    if reads:
        ui.say(f"Program: {dest / 'ADVcore.exe'} reads English: it stays as it is")
    else:
        if before is None or before[2] != "unprotected":
            raise InstallError(f"{dest / 'ADVcore.exe'} can't read English, and the port that can is built from the "
                               f"unprotected original program, which {dest} doesn't have as {ORIGINAL}")
        program = before[1]
        if args.build:
            portbuild.check(args.accept_ms_license, sdk)
        elif not port.exists() or not install_english.reads_english(port):
            raise InstallError(f"{dest / 'ADVcore.exe'} can't read English (it was built without it). Add --build to "
                               "build the port from this source (with --accept-ms-license or --sdk DIR for "
                               "Microsoft's files), or give one that can with --port EXE")
        ui.say(f"Program: {dest / 'ADVcore.exe'} can't read English: it is replaced by "
               + ("the port built from this source" if args.build else str(port)))
    writable(dest)
    if program is not None:
        if args.build:
            port = portbuild.build(program, ui, args.accept_ms_license, sdk)
        finish(dest, program, port, ui)
    return make_english(dest, choice, ui)


class Licences(argparse.Action):
    """--licenses: prints them and stops, as --help does (SOURCE and FOLDER are not asked for)."""

    def __call__(self, parser, namespace, values, option_string=None):
        print(licences.report(), end="", flush=True)
        parser.exit()


def main() -> int:
    parser = argparse.ArgumentParser(
        description=__doc__.split("\n")[0], epilog="See the top of tools/install.py.",
        usage="%(prog)s SOURCE FOLDER [options]" + (
            "\n       %(prog)s --add-english FOLDER --english-jp DISCS --english-en DISCS [options]"
            if install_english.AVAILABLE else "") + "\n       %(prog)s --licenses")
    parser.add_argument("--licenses", action=Licences, nargs=0,
                        help="print what the installer's package carries of others and on what terms (every "
                             "licence's text), and stop")
    parser.add_argument("source", type=Path, nargs="?", help="the DVD (D:\\) or an installed game's folder")
    parser.add_argument("folder", type=Path, nargs="?", help="where the game goes")
    parser.add_argument("--xdelta", type=Path, metavar="PATCH",
                        help=f"the xdelta3 patch that unprotects the DVD's ADVcore.exe ({PATCH_NAME})")
    parser.add_argument("--port", type=Path, metavar="EXE",
                        help="the port's program (default: build/bin/ADVcore.exe)")
    parser.add_argument("--force", action="store_true", help="write the files that are already there again")
    parser.add_argument("--build", action="store_true", help="build the port's program first, with clang (tools/portbuild.py)")
    parser.add_argument("--accept-ms-license", action="store_true",
                        help=f"with --build: you accept Microsoft's licence ({portbuild.LICENCE_URL}) for the headers "
                             "and libraries the build downloads from Microsoft")
    parser.add_argument("--sdk", type=Path, metavar="DIR",
                        help="with --build: a folder that has Microsoft's headers and libraries already (xwin's layout)")
    if install_english.AVAILABLE:
        english = parser.add_argument_group("English", "the English resources, made here from your own files (see "
                                            "the top of tools/install.py)")
        english.add_argument("--english-jp", type=Path, metavar="DISCS",
                             help="the Japanese Saturn discs: a folder with their images, or an image")
        english.add_argument("--english-en", type=Path, metavar="DISCS",
                             help="the fan translation's Saturn discs: a folder with their images, or an image")
        english.add_argument("--english-extra", type=Path, metavar="FILE", action="append",
                             help="a file of translations of your own (tools/english.py's --extra); again for more")
        english.add_argument("--english-strings", type=Path, metavar="FILE", action="append",
                             help="a STRINGS.TXT of your own (tools/english.py's --strings); again for more")
        english.add_argument("--english-subtitles", type=Path, metavar="DIR",
                             help="a folder of subtitles (.srt files named as the movies): copied to ENGLISH\\MOVIE")
        english.add_argument("--english-pictures", type=Path, metavar="DIR",
                             help="a folder that tools/spr.py decode wrote, with your redrawn PNGs: built into ENGLISH")
        english.add_argument("--english-start", action="store_true",
                             help="start the game in English (language = english in SAVE\\port.ini)")
        english.add_argument("--add-english", type=Path, metavar="FOLDER",
                             help="only add the English to FOLDER, a game the port is installed in (no SOURCE)")
    args = parser.parse_args()
    for name in ("english_jp", "english_en", "english_extra", "english_strings", "english_subtitles",
                 "english_pictures", "english_start", "add_english"):
        if not hasattr(args, name):   # (a source without tools/english.py)
            setattr(args, name, None)
    ui = Console()
    if args.add_english:
        if args.source or args.folder:
            parser.error("--add-english FOLDER takes no SOURCE or FOLDER")
    elif args.source is None or args.folder is None:
        parser.error("SOURCE and FOLDER are needed" + (" (or --add-english FOLDER)" if install_english.AVAILABLE else ""))
    code = 0
    try:
        if args.add_english:
            return add_english(args, ui)
        if args.port is None:
            args.port = PORT
        source, dest = args.source.resolve(), args.folder.resolve()
        choice = english_choice(args)
        kind = kind_of(source)
        if kind is None:
            raise InstallError(f"{source} is neither the game's DVD (no data1.hdr) nor an installed game (no SAKURA1)"
                               if source.is_dir() else f"{source} isn't a folder (is the disc in?)")
        ui.say(f"Source: {'the DVD' if kind == 'dvd' else 'an installed game'}, {source}")
        if kind == "dvd" and dest == source:
            raise InstallError("the game can't be set up on its own disc: name another folder")
        # the program first: what can go wrong goes wrong before the port is built and a gigabyte is copied
        path, program, what = original(programs(source, kind))
        if what == "unprotected":
            ui.say(f"Original program: {path} is the unprotected one" + (" (the patch isn't needed)" if args.xdelta else ""))
        elif args.xdelta is None:
            raise InstallError(f"{path} is " + ("the copy-protected program of the DVD" if what == "protected" else
                               f"not a program this knows (SHA-256 {sha256(program)[:12]}..., {len(program):,} bytes)") +
                               ". The port is built from the unprotected one: give the xdelta3 patch that makes it "
                               f"with --xdelta PATCH ({PATCH_NAME}, {PATCH_SIZE:,} bytes, SHA-256 {PATCH_SHA256[:12]}...)")
        else:
            program = patched(path, program, args.xdelta)
            ui.say(f"Original program: {path} patched with {args.xdelta.name}: the unprotected one")
        missing, differ = check_dvd(source) if kind == "dvd" else check_installed(source, ui, deep=False)
        for name in differ[:10]:
            ui.say(f"  differs from the game's own: {name}")
        if missing:
            raise InstallError(f"{len(missing)} of the game's files are missing from {source}: "
                               + ", ".join(missing[:5]) + (" ..." if len(missing) > 5 else ""))
        sdk = args.sdk.resolve() if args.sdk else None
        if args.build:
            portbuild.check(args.accept_ms_license, sdk)
        if choice is not None:
            check_english(choice, ui)
        writable(dest)
        if args.build:   # (after all else that can stop it: it takes minutes)
            args.port = portbuild.build(program, ui, args.accept_ms_license, sdk)
        if kind == "dvd":
            copy_dvd(source, dest, args.force, ui)
        elif dest != source:
            copy_installed(source, dest, args.force, ui)
        else:
            ui.say("Data: already here")
        if finish(dest, program, args.port, ui):
            ui.say(f"Ready: run {dest / 'ADVcore.exe'}" if os.name == "nt" else f"Ready: run {dest / LAUNCHER}")
        else:
            ui.say(f"The port isn't built yet ({args.port} is missing). Run this again with --build, or build it:\n"
                   f"  python tools/configure.py --orig \"{dest / ORIGINAL}\"\n  ninja\n"
                   f"and copy build\\bin\\ADVcore.exe to {dest} (or run this again: the data is left as it is).")
        if choice is not None:
            if not install_english.reads_english(dest / "ADVcore.exe"):
                ui.say("Note: the port's program here can't read English (it is not there yet, or was built "
                       "without it): the English is made, and is read once the port there is one that can")
            code = make_english(dest, choice, ui)
        lacking = [name for name, there, _ in requirements(args.port) if not there]
        if lacking:
            ui.say(("Windows lacks what the port needs: " if os.name == "nt" else "To play, this system still needs: ")
                   + ", ".join(lacking) + " (tools/install_gui.py's Requirements step has links)")
    except (InstallError, portbuild.BuildError) as e:
        sys.exit(f"install.py: {e}")
    except OSError as e:
        sys.exit(f"install.py: {e}")
    except KeyboardInterrupt:
        sys.exit("\ninstall.py: stopped; run it again to go on")
    return code


if __name__ == "__main__":
    sys.exit(main())
