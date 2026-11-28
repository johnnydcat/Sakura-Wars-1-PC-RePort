#!/usr/bin/env python3
"""Bring the game's source over from the decompilation repository (sakura-wars-1-pc-decomp).

    python tools/sync_decomp.py PATH/TO/sakura-wars-1-pc-decomp

The port builds the decompilation's own source (game/src, game/include, game/res), changed as little as possible:
every change the port makes to one of those files is marked with a `PORT:` comment. This copies the decompilation's
current files over them, and keeps the port's changes with a three-way merge (`git merge-file`): the common
ancestor is the file at the decompilation's revision the port last synced from (game/DECOMP_REVISION), read from
the decompilation's git history. A file with conflicts is listed and left with conflict markers to resolve by hand.

It also writes config/symbols.json: the name the decompilation gives each address (functions.json's "names"),
which tools/canon.py needs to link the objects, with the port's corrections (config/extra_names.json) laid over it. Standard library and git only.
"""
import json
import subprocess
import sys
import tempfile
from pathlib import Path

PORT = Path(__file__).resolve().parent.parent
MAP = [("src/auto", "game/src", "*.cpp"), ("include", "game/include", "*.h"), ("src/res", "game/res", "*.rc")]
KEEP = []  # real names never renamed (none: the port has its own entry point, which calls the game's WinMain)


def git(decomp: Path, *args: str) -> bytes | None:
    r = subprocess.run(["git", "-C", str(decomp), *args], capture_output=True)
    return r.stdout if r.returncode == 0 else None


def main() -> int:
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    decomp = Path(sys.argv[1]).resolve()
    head = git(decomp, "rev-parse", "HEAD")
    if head is None:
        sys.exit(f"sync_decomp.py: {decomp} is not a git repository")
    head = head.decode().strip()
    if git(decomp, "status", "--porcelain", "--", "src", "include", "config"):
        print("sync_decomp.py: warning: the decompilation has uncommitted changes; syncing its committed files only")
    stamp = PORT / "game" / "DECOMP_REVISION"
    base = stamp.read_text().strip() if stamp.exists() else None
    if base and git(decomp, "cat-file", "-e", f"{base}^{{commit}}") is None:
        # (without its files there is nothing to tell the port's changes from: every file would be taken for
        # unchanged and copied over them)
        sys.exit(f"sync_decomp.py: the decompilation has no commit {base} (game/DECOMP_REVISION), the one the port "
                 "was last synced from: its history was rewritten, or it is another clone. Write in "
                 "game/DECOMP_REVISION the decompilation's commit whose files game/ was synced from, and run again")
    copied = merged = 0
    conflicts, gone = [], []
    for src, dst, pattern in MAP:
        (PORT / dst).mkdir(parents=True, exist_ok=True)
        listed = git(decomp, "ls-tree", "--name-only", f"{head}:{src}").decode().split("\n")
        names = {n for n in listed if Path(n).match(pattern)}
        for name in sorted(names):
            new = git(decomp, "show", f"{head}:{src}/{name}")
            mine = PORT / dst / name
            old = git(decomp, "show", f"{base}:{src}/{name}") if base else None
            if not mine.exists() or old is None or mine.read_bytes() == old:
                if not mine.exists() or mine.read_bytes() != new:
                    mine.write_bytes(new)
                    copied += 1
                continue
            if old == new:
                continue  # the port's changes stand
            with tempfile.TemporaryDirectory() as tmp:
                o, n = Path(tmp) / "base", Path(tmp) / "theirs"
                o.write_bytes(old)
                n.write_bytes(new)
                r = subprocess.run(["git", "merge-file", "-L", "port", "-L", "base", "-L", "decomp",
                                    str(mine), str(o), str(n)])
            merged += 1
            if r.returncode:
                conflicts.append(f"{dst}/{name}")
        for mine in (PORT / dst).glob(pattern):
            if mine.name not in names:
                gone.append(f"{dst}/{mine.name}")
    info = json.loads(git(decomp, "show", f"{head}:config/advcore/functions.json"))
    names = dict(info["names"])
    extra_file = PORT / "config" / "extra_names.json"
    if extra_file.exists():   # the port's own corrections to the map (the file says why each one)
        extra = json.loads(extra_file.read_text(encoding="utf-8-sig"))
        for key in extra.get("drop", []):
            names.pop(key, None)
        names.update(extra.get("names", {}))
    info["names"] = names
    symbols = {"about": "The name the decompilation gives each address of the original program (func_ code, D_ data). "
                        "Written by tools/sync_decomp.py; tools/canon.py reads it.",
               "keep": KEEP, "names": dict(sorted(info["names"].items()))}
    (PORT / "config").mkdir(exist_ok=True)
    (PORT / "config" / "symbols.json").write_text(json.dumps(symbols, indent=0) + "\n", encoding="utf-8")
    stamp.write_text(head + "\n")
    print(f"synced to {head[:12]}: {copied} files copied, {merged} merged with the port's changes")
    for name in gone:
        print(f"  no longer in the decompilation (delete it if the port doesn't need it): {name}")
    for name in conflicts:
        print(f"  CONFLICT, resolve by hand: {name}")
    return 1 if conflicts else 0


if __name__ == "__main__":
    sys.exit(main())
