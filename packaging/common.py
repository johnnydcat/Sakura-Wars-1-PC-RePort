"""What the two package builds share: the files a package carries, and the check that none is the game's."""
import hashlib
import json
import os
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
PACKAGE = ROOT / "build" / "package"
sys.path.insert(0, str(ROOT / "tools"))
import install  # noqa: E402
import portbuild  # noqa: E402

CARRIED = (*portbuild.SOURCE, "LICENSE", "README.md")
# what a package may hold of this repository: source and text. Anything else stops the build.
TEXT = {".cpp", ".c", ".h", ".rc", ".py", ".json", ".txt", ".md", ""}
GAME_SIZES = {1388544, 2772488}   # the game's program, unprotected and as on the DVD


def version() -> str:
    """The version a package is named by: the tag a CI pipeline builds, or what git says of the checkout."""
    if os.environ.get("CI_COMMIT_TAG"):
        return os.environ["CI_COMMIT_TAG"]
    r = subprocess.run(["git", "describe", "--tags", "--always", "--dirty"], cwd=ROOT, capture_output=True, text=True)
    return r.stdout.strip() if r.returncode == 0 and r.stdout.strip() else "dev"


def source_files() -> list[Path]:
    """The repository's files a package carries, relative to ROOT: those git has (or would take: not the ignored
    ones), so that nothing that only lies in a working copy (a build, an original program) can get in."""
    r = subprocess.run(["git", "ls-files", "-z", "--cached", "--others", "--exclude-standard", "--", *CARRIED],
                       cwd=ROOT, capture_output=True)
    if r.returncode:
        sys.exit("packaging: `git ls-files` failed: a package is made from a git checkout\n" + r.stderr.decode(errors="replace"))
    files = [Path(name) for name in r.stdout.decode("utf-8").split("\0") if name and (ROOT / name).is_file()]
    if len(files) < 100:
        sys.exit(f"packaging: git lists only {len(files)} files of the source")
    return sorted(files)


def audit(folder: Path) -> None:
    """Stops unless folder (a package's copy of the repository) holds only source and text, and none of it the
    game's: no program, no picture, no icon, nothing the size or the hash of the game's ADVcore.exe, and nothing
    named in the game's file list."""
    game = {name.rsplit("\\", 1)[-1].upper() for name in install.manifest()}
    bad = []
    for path in sorted(p for p in folder.rglob("*") if p.is_file()):
        data = path.read_bytes()
        if path.suffix.lower() not in TEXT:
            bad.append(f"{path}: a {path.suffix} file")
        elif data[:2] == b"MZ" or data[:4] in (b"\x7fELF", b"\0\0\1\0", b"RIFF", b"\x89PNG") or data[:2] == b"BM":
            bad.append(f"{path}: a program or a picture")
        elif len(data) in GAME_SIZES or hashlib.sha256(data).hexdigest() in (install.UNPROTECTED, install.PROTECTED):
            bad.append(f"{path}: the game's program")
        elif path.name.upper() in game:
            bad.append(f"{path}: named as one of the game's files")
    if bad:
        sys.exit("packaging: these must not be in a package:\n  " + "\n  ".join(bad))


def stage_source(dest: Path) -> int:
    """The repository's files into dest (a package's `src`), checked; how many."""
    shutil.rmtree(dest, ignore_errors=True)
    files = source_files()
    for relative in files:
        out = dest / relative
        out.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(ROOT / relative, out)
    audit(dest)
    return len(files)


def write_info(path: Path, tools: dict, kind: str) -> dict:
    """package.json: what tools/portbuild.py reads to know it runs from a package."""
    info = {"sw1port": version(), "package": kind, "llvm": tools["llvm"], "ninja": tools["ninja"], "xwin": tools["xwin"]}
    path.write_text(json.dumps(info, indent=1) + "\n", encoding="utf-8")
    return info


def run(command: list, **options) -> None:
    print("$ " + " ".join(str(c) for c in command), flush=True)
    r = subprocess.run([str(c) for c in command], **options)
    if r.returncode:
        sys.exit(f"packaging: {command[0]} failed ({r.returncode})")
