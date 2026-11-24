#!/usr/bin/env python3
"""Set the game's folder up from your own copy: the DVD, or a folder the game is installed in.

    python tools/install.py SOURCE FOLDER [--xdelta PATCH] [--port EXE] [--force]

SOURCE is the DVD (its drive, `D:\\`, or a copy of its files: the folder with data1.hdr) or an installed game (the
folder with ADVcore.exe and SAKURA1). FOLDER is where the game goes; it may be SOURCE itself for an installed game,
which then gets only the programs. What it does:

- the data: MACRO, MOVIE, SAKURA1, SAKURA2, SAKURA3 and SAVE (from an installed game, with your saves), read out of
  the DVD's InstallShield cabinets or copied. A file already there with the right size is left alone, so it can be
  run again after an interruption; --force writes everything again.
- the original program: the port is built from the unprotected ADVcore.exe (1,388,544 bytes). The DVD's, and an
  installation's that was never patched, is the copy-protected one (2,772,488 bytes): give the xdelta3 patch that
  makes the one from the other with --xdelta. The result is checked (SHA-256) and written to FOLDER as
  ADVcore.original.exe: what tools/configure.py wants as --orig.
- the port: build/bin/ADVcore.exe (or --port EXE), if it is built, is copied to FOLDER as ADVcore.exe.

Nothing is written to the registry, and nothing to SOURCE. Standard library only.
"""
import argparse
import hashlib
import os
import shutil
import stat
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import iscab  # noqa: E402
import vcdiff  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
UNPROTECTED = "2a5c088ed987b0fbddaeef54de2c0cca1beb8cbd5922dbe9d5fe5ba07dddd1d9"
PROTECTED = "517da5f8c9bcce26fd1c51369c8d34a9cf1b1fbf99b64b218243a4071e3b5a8c"   # the DVD's Sakura1\ADVcore.exe
DATA = ("MACRO", "MOVIE", "SAKURA1", "SAKURA2", "SAKURA3")
ORIGINAL = "ADVcore.original.exe"
PROTECTED_NAME = "ADVcore.protected.exe"
PIECE = 1 << 20


class InstallError(Exception):
    pass


def child(folder: Path, name: str) -> Path | None:
    """The entry of folder called name, whatever its letters' case."""
    if (folder / name).exists():
        return folder / name
    for entry in folder.iterdir():
        if entry.name.lower() == name.lower():
            return entry
    return None


class Progress:
    def __init__(self, total: int):
        self.total, self.done, self.shown, self.tty = max(total, 1), 0, -1, sys.stdout.isatty()

    def add(self, count: int) -> None:
        self.done += count
        percent = self.done * 100 // self.total
        if percent != self.shown and (self.tty or percent % 10 == 0):
            self.shown = percent
            print(f"\r  {percent:3d}%  {self.done >> 20} of {self.total >> 20} MB" if self.tty
                  else f"  {percent:3d}%", end="" if self.tty else "\n", flush=True)

    def end(self) -> None:
        if self.tty:
            print()


def room(folder: Path, needed: int) -> None:
    free = shutil.disk_usage(folder).free
    if free < needed + (64 << 20):
        raise InstallError(f"{folder} has {free >> 20} MB free: {needed >> 20} MB are needed")


def needed(out: Path, size: int, dest: Path, force: bool) -> bool:
    """Whether out is to be written: it is missing, or not the size it should be. A save that is there stays."""
    if force or not out.exists():
        return True
    if out.relative_to(dest).parts[0].upper() == "SAVE":
        return False
    return out.stat().st_size != size


def from_dvd(source: Path, dest: Path, force: bool) -> None:
    try:
        cab = iscab.Cabinet(source)
    except iscab.CabError as e:
        raise InstallError(str(e)) from None
    wanted = []
    for file in cab.files:
        top = file.name.split("\\")[0].upper()
        if top in DATA:
            wanted.append((file, dest / Path(*file.name.split("\\"))))
        elif file.name.upper() == "INDEX.DAT":   # the saves' index: the installer puts it in SAVE
            wanted.append((file, dest / "SAVE" / "INDEX.DAT"))
    if not wanted:
        raise InstallError(f"{source}: the cabinets hold none of the game's data")
    todo = [(f, out) for f, out in wanted if needed(out, f.size, dest, force)]
    print(f"Data: {len(wanted)} files on the DVD, {len(todo)} to write")
    total = sum(f.size for f, _ in todo)
    room(dest, total)
    progress = Progress(total)
    for file, out in todo:
        out.parent.mkdir(parents=True, exist_ok=True)
        try:
            with open(out, "wb") as f:
                for piece in cab.read(file):
                    f.write(piece)
                    progress.add(len(piece))
        except iscab.CabError as e:
            out.unlink(missing_ok=True)
            raise InstallError(str(e)) from None
        except BaseException:
            out.unlink(missing_ok=True)   # no half-written file left looking whole
            raise
    progress.end()
    (dest / "SAVE").mkdir(exist_ok=True)


def from_install(source: Path, dest: Path, force: bool) -> None:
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
    print(f"Data: {len(wanted)} files in {source}, {len(todo)} to copy")
    total = sum(path.stat().st_size for path, _ in todo)
    room(dest, total)
    progress = Progress(total)
    for path, out in todo:
        out.parent.mkdir(parents=True, exist_ok=True)
        try:
            with open(path, "rb") as src, open(out, "wb") as f:
                while piece := src.read(PIECE):
                    f.write(piece)
                    progress.add(len(piece))
        except BaseException:
            out.unlink(missing_ok=True)
            raise
        os.utime(out, (path.stat().st_atime, path.stat().st_mtime))
    progress.end()
    (dest / "SAVE").mkdir(exist_ok=True)


def write(path: Path, data: bytes) -> None:
    """Writes the file, over one that is read-only too (what is copied off a disc is)."""
    if path.exists():
        os.chmod(path, stat.S_IWRITE | stat.S_IREAD)
    path.write_bytes(data)


def original(candidates: list[Path], patch: Path | None) -> bytes:
    """The unprotected program: one of the candidates as it is, or patched."""
    found = [p for p in candidates if p and p.exists()]
    if not found:
        raise InstallError("no ADVcore.exe in the source")
    programs = [(p, p.read_bytes()) for p in found]
    for path, data in programs:
        if hashlib.sha256(data).hexdigest() == UNPROTECTED:
            print(f"Original program: {path} is the unprotected one" + (" (the patch isn't needed)" if patch else ""))
            return data
    if patch is None:
        path, data = programs[0]
        what = ("the copy-protected program of the DVD" if hashlib.sha256(data).hexdigest() == PROTECTED
                else f"not a program this knows (SHA-256 {hashlib.sha256(data).hexdigest()[:12]}..., {len(data):,} bytes)")
        raise InstallError(f"{path} is {what}. The port is built from the unprotected one: give the xdelta3 patch "
                           "that makes it with --xdelta PATCH")
    if not patch.exists():
        raise InstallError(f"{patch} is missing")
    delta = patch.read_bytes()
    problems = []
    for path, data in programs:
        try:
            result = vcdiff.apply(data, delta)
        except vcdiff.PatchError as e:
            problems.append(f"{path}: {e}")
            continue
        digest = hashlib.sha256(result).hexdigest()
        if digest == UNPROTECTED:
            print(f"Original program: {path} patched with {patch.name}: the unprotected one")
            return result
        problems.append(f"{path}: patched, it is not the program the port is built from (SHA-256 {digest[:12]}..., "
                        f"{len(result):,} bytes; wanted {UNPROTECTED[:12]}..., 1,388,544 bytes)")
    raise InstallError(f"{patch.name} doesn't give the unprotected program:\n  " + "\n  ".join(problems))


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0], epilog="See the top of tools/install.py.")
    parser.add_argument("source", type=Path, help="the DVD (D:\\) or an installed game's folder")
    parser.add_argument("folder", type=Path, help="where the game goes")
    parser.add_argument("--xdelta", type=Path, metavar="PATCH", help="the xdelta3 patch that unprotects the DVD's ADVcore.exe")
    parser.add_argument("--port", type=Path, metavar="EXE", default=ROOT / "build" / "bin" / "ADVcore.exe",
                        help="the port's program (default: build/bin/ADVcore.exe)")
    parser.add_argument("--force", action="store_true", help="write the files that are already there again")
    args = parser.parse_args()
    source, dest = args.source.resolve(), args.folder.resolve()
    try:
        if not source.is_dir():
            raise InstallError(f"{source} isn't a folder (is the disc in?)")
        dvd = child(source, "data1.hdr") is not None
        installed = child(source, "SAKURA1") is not None
        if not dvd and not installed:
            raise InstallError(f"{source} is neither the game's DVD (no data1.hdr) nor an installed game (no SAKURA1)")
        if dvd:
            print(f"Source: the DVD, {source}")
            sub = child(source, "Sakura1")
            candidates = [child(sub, "ADVcore.exe")] if sub else []
        else:
            print(f"Source: an installed game, {source}")
            candidates = [child(source, ORIGINAL), child(source, "ADVcore.exe")]
        if dvd and dest == source:
            raise InstallError("the game can't be set up on its own disc: name another folder")
        # the program first: what can go wrong goes wrong before a gigabyte is copied
        program = original(candidates, args.xdelta)
        dest.mkdir(parents=True, exist_ok=True)
        if dvd:
            from_dvd(source, dest, args.force)
        elif dest != source:
            from_install(source, dest, args.force)
        else:
            print("Data: already here")
        write(dest / ORIGINAL, program)
        print(f"Wrote {dest / ORIGINAL}")
        if args.port.exists():
            if hashlib.sha256(args.port.read_bytes()).hexdigest() in (UNPROTECTED, PROTECTED):
                raise InstallError(f"{args.port} is the original program, not the port's")
            there = dest / "ADVcore.exe"
            if there.exists() and hashlib.sha256(there.read_bytes()).hexdigest() == PROTECTED:
                os.chmod(there, stat.S_IWRITE | stat.S_IREAD)
                there.replace(dest / PROTECTED_NAME)   # (FOLDER is the installed game itself: its program is kept)
                print(f"Kept the copy-protected program as {dest / PROTECTED_NAME}")
            write(there, args.port.read_bytes())
            print(f"Wrote {dest / 'ADVcore.exe'} (the port, from {args.port})\nReady: run {dest / 'ADVcore.exe'}")
        else:
            print(f"The port isn't built yet ({args.port} is missing). Build it:\n"
                  f"  python tools/configure.py --orig \"{dest / ORIGINAL}\"\n  ninja\n"
                  f"and copy build\\bin\\ADVcore.exe to {dest} (or run this again: the data is left as it is).")
    except InstallError as e:
        sys.exit(f"install.py: {e}")
    except OSError as e:
        sys.exit(f"install.py: {e}")
    except KeyboardInterrupt:
        sys.exit("\ninstall.py: stopped; run it again to go on")
    return 0


if __name__ == "__main__":
    sys.exit(main())
