#!/usr/bin/env python3
"""Start every script and every battle of the game, one after another, and say which go wrong.

    python tools/sweep.py [--dir FOLDER] [--out build/sweep] [--seconds N] [--only scenes|stages] [NAME ...]

Each script (the game folder's MACRO\\CCPP.BIN, started with -scene CCPP) and each battle (-stage 0 to 26) is run
by tools/gamerun.py for a while, muted, with a click every second and a half to get through its messages. For each
(run in a game folder of the sweep's own, OUT/game: the data linked, the saves copied, so yours aren't touched)
it notes: a crash (where, and the first access violation), a message box, the game ending by itself, a screen left
black, or nothing wrong; the last lines of the game's trace; and a picture of the screen at the end
(OUT/NAME.png). The results are OUT/results.txt, written as it goes. A NAME is a scene (0102) or stageN.

This says that a part starts and runs for N seconds with clicks; it doesn't play the game. A script started in
the middle of the story has none of the variables earlier scripts set, so some oddities are the test's own.
Standard library only (and gamerun.py).
"""
import argparse
import re
import struct
import subprocess
import sys
import time
import zlib
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
# What a part needs of the story before it, as -var N=V. Battle 12 (map 13) takes each unit's health from the
# battle before it (variables 15, 25 ... 75): from nothing they are all 0, every unit is taken off the map at once
# and the game goes on drawing from sprites it has freed.
NEEDS = {"stage12": [f"{n}=100" for n in (15, 25, 35, 45, 55, 65, 75)]}
NOISE = re.compile(r"SpxCache|TEFFECT|^Status=|Driver Open|Stream Open|InitUnit|SePlayStatic|^\s*$")


def darkness(path: Path) -> float:
    """The share of a picture's pixels that are black."""
    data = path.read_bytes()
    at, idat = 8, b""
    while at < len(data):
        size, kind = struct.unpack(">I4s", data[at:at + 8])
        if kind == b"IDAT":
            idat += data[at + 8:at + 8 + size]
        at += 12 + size
    raw = zlib.decompress(idat)
    stride = 640 * 3 + 1
    black = total = 0
    for y in range(0, 480, 4):
        row = raw[y * stride + 1:(y + 1) * stride]
        for x in range(0, 640 * 3, 12):
            total += 1
            black += row[x] < 10 and row[x + 1] < 10 and row[x + 2] < 10
    return black / total


BUILD: list[str] = []   # --exe and --map for gamerun.py, when another build than build/bin's is swept


def run(name: str, option: list[str], seconds: float, folder: Path, out: Path) -> str:
    picture = out / f"{name}.png"
    picture.unlink(missing_ok=True)
    command = [sys.executable, str(ROOT / "tools" / "gamerun.py"), *BUILD, "--dir", str(folder), "--seconds", str(seconds),
               "--shot", f"{seconds - 2}:{picture}"]
    t = 8.0
    while t < seconds - 3:
        command += ["--click", f"{t}:320,400"]
        t += 1.5
    command += ["--", "-scale", "1", "-debug", "-mute", *option]
    for var in NEEDS.get(name, []):
        command += ["-var", var]
    done = subprocess.run(command, capture_output=True)
    text = done.stdout.decode("utf-8", "replace") + done.stderr.decode("utf-8", "replace")
    lines = text.splitlines()
    (out / f"{name}.log").write_text(text, encoding="utf-8")
    trace = [line for line in lines if not NOISE.search(line) and not line.startswith("[")][-4:]
    verdict = "ok"
    detail = ""
    crash = next((n for n, line in enumerate(lines) if "CRASH:" in line), None)
    if crash is not None:
        verdict = "CRASH"
        detail = lines[crash].split("CRASH:", 1)[1].strip()
        first = next((line.strip() for line in lines[crash:] if "first access violation" in line), "")
        stack = [line.strip() for line in lines[crash:] if re.match(r"\s+[0-9A-F]{8}\s+_", line)][:6]
        detail += (" | " + first if first else "") + " | stack: " + " < ".join(s.split("  ")[1] if "  " in s else s for s in stack)
    elif any("MESSAGE BOX:" in line for line in lines):
        verdict = "MESSAGE BOX"
        detail = next(line.split("MESSAGE BOX:", 1)[1].strip() for line in lines if "MESSAGE BOX:" in line)
    elif any("ended by itself" in line for line in lines):
        verdict = "ENDED"
        detail = next(line for line in lines if "ended by itself" in line).split("]", 1)[1].strip()
    elif not picture.exists():
        verdict = "NO PICTURE"
        detail = "the game didn't answer at the end (hung?)"
    elif darkness(picture) > 0.97:
        verdict = "BLACK"
        detail = "the screen is black at the end"
    return f"{name:8s} {verdict:12s} {detail}\n" + "".join(f"             trace: {line.strip()[:150]}\n" for line in trace)


def own_folder(game: Path, out: Path) -> Path:
    """A game folder for the sweep alone: the game's data folders linked, a copy of its saves. The clicks may
    well save over a slot, and the game writes its system data as it goes: not in the user's folder."""
    import shutil
    mine = out / "game"
    mine.mkdir(parents=True, exist_ok=True)
    for item in game.iterdir():
        target = mine / item.name
        if item.name.upper() in ("SAVE", "SHOTS") or target.exists():
            continue
        if item.is_dir():
            subprocess.run(["cmd", "/c", "mklink", "/J", str(target), str(item.resolve())], capture_output=True)
        elif item.suffix.lower() not in (".bmp", ".log", ".exe", ".pdb"):
            shutil.copy2(item, target)
    if not (mine / "SAVE").exists():
        shutil.copytree(game / "SAVE", mine / "SAVE")
    return mine


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("--dir", default=str(ROOT / "build" / "run"))
    parser.add_argument("--out", default=str(ROOT / "build" / "sweep"))
    parser.add_argument("--seconds", type=float, default=40)
    parser.add_argument("--only", choices=["scenes", "stages"])
    parser.add_argument("--exe", help="another build's program (with --map), as gamerun.py takes them")
    parser.add_argument("--map")
    parser.add_argument("names", nargs="*")
    args = parser.parse_args()
    if args.exe:
        BUILD[:] = ["--exe", str(Path(args.exe).resolve())] + (["--map", str(Path(args.map).resolve())] if args.map else [])
    out = Path(args.out).resolve()   # (the game is given its folder: not relative to where it starts)
    out.mkdir(parents=True, exist_ok=True)
    folder = own_folder(Path(args.dir), out)
    scenes = sorted(p.stem for p in (folder / "MACRO").glob("*.BIN") if re.fullmatch(r"\d{4}", p.stem))
    targets = []
    if args.only != "stages":
        targets += [(s, ["-scene", s], args.seconds) for s in scenes]
    if args.only != "scenes":
        targets += [(f"stage{n}", ["-stage", str(n)], args.seconds + 15) for n in range(27)]
    if args.names:
        targets = [t for t in targets if t[0] in args.names]
    results = out / "results.txt"
    started = time.time()
    with results.open("a", encoding="utf-8") as f:
        f.write(f"# sweep of {len(targets)} parts, {time.strftime('%Y-%m-%d %H:%M')}\n")
        for n, (name, option, seconds) in enumerate(targets, 1):
            line = run(name, option, seconds, folder, out)
            f.write(line)
            f.flush()
            print(f"[{n}/{len(targets)}] {line.splitlines()[0]}", flush=True)
        f.write(f"# done in {(time.time() - started) / 60:.0f} minutes\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
