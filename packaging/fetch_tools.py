#!/usr/bin/env python3
"""Fetch the compiler a package of the installer carries, from the projects' own release pages.

    python packaging/fetch_tools.py windows|linux [--out DIR] [--downloads DIR]

(packaging/build_windows.py and build_appimage.py call it.) What it puts in DIR (default
build/package/toolchain-windows or -linux):

    bin/clang-cl, lld-link, llvm-rc     LLVM (Apache 2.0 with LLVM exceptions): these three programs and clang's own
    lib/clang/N/include/                headers are all a build needs of it. For Windows from LLVM's own release;
    lib/libLLVM.so..., libclang-cpp...  for Linux from llvm-mingw's build of the same version
                                        (https://github.com/mstorsjo/llvm-mingw), whose programs need nothing a
                                        Linux lacks (LLVM's own want a libxml2.so.2, which current ones have not)
                                        and share LLVM's code in the two libraries
    bin/ninja                           ninja (Apache 2.0)
    bin/xwin                            xwin (MIT or Apache 2.0): downloads Microsoft's headers and libraries on the
                                        player's computer. Those are not fetched here and are in no package.
    licenses/                           their licences
    versions.json

Every download is checked against the SHA-256 written here (the ones the projects publish), and kept in
--downloads (default build/package/dl) so that a second run downloads nothing. LLVM's archive for Windows is large
(0.9 GB; llvm-mingw's is 80 MB): it is read once and only those files are taken out.

SW1PORT_MIRROR may name a place (a URL ending in a folder) where copies of the downloads are kept under the names
they have in --downloads: a file is asked for there first, and from its project if it isn't there. It is checked
against the same SHA-256 wherever it comes from. The releases named here are ones their projects keep; this is for
building where those can't be reached, or should one be removed after all.
Standard library only.
"""
import argparse
import hashlib
import json
import os
import shutil
import subprocess
import sys
import tarfile
import urllib.parse
import urllib.request
import zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
LLVM, NINJA, XWIN = "21.1.8", "1.13.2", "0.10.0"
LLVM_MINGW = "20251216"   # the llvm-mingw release that is LLVM 21.1.8
CLANG_MAJOR = LLVM.split(".")[0]
LLVM_URL = f"https://github.com/llvm/llvm-project/releases/download/llvmorg-{LLVM}/"
NINJA_URL = f"https://github.com/ninja-build/ninja/releases/download/v{NINJA}/"
XWIN_URL = f"https://github.com/Jake-Shadle/xwin/releases/download/{XWIN}/"
# name the download is kept under: (where from, SHA-256)
DOWNLOADS = {
    "windows": {
        "llvm": (f"clang+llvm-{LLVM}-x86_64-pc-windows-msvc.tar.xz", LLVM_URL + f"clang+llvm-{LLVM}-x86_64-pc-windows-msvc.tar.xz",
                 "749d22f565fcd5718dbed06512572d0e5353b502c03fe1f7f17ee8b8aca21a47"),
        "ninja": (f"ninja-{NINJA}-win.zip", NINJA_URL + "ninja-win.zip",
                  "07fc8261b42b20e71d1720b39068c2e14ffcee6396b76fb7a795fb460b78dc65"),
        "xwin": (f"xwin-{XWIN}-x86_64-pc-windows-msvc.tar.gz", XWIN_URL + f"xwin-{XWIN}-x86_64-pc-windows-msvc.tar.gz",
                 "96e83665ef5c1406aabd0be603a8d08e67e604f36fda630b6807ee948a614e26"),
    },
    "linux": {
        "llvm": (f"llvm-mingw-{LLVM_MINGW}-ucrt-ubuntu-22.04-x86_64.tar.xz",
                 f"https://github.com/mstorsjo/llvm-mingw/releases/download/{LLVM_MINGW}/llvm-mingw-{LLVM_MINGW}-ucrt-ubuntu-22.04-x86_64.tar.xz",
                 "db561734a05eb4a0695d5e901aadd6c1cda74bba4c9e102b677f81c6fd59849a"),
        "ninja": (f"ninja-{NINJA}-linux.zip", NINJA_URL + "ninja-linux.zip",
                  "5749cbc4e668273514150a80e387a957f933c6ed3f5f11e03fb30955e2bbead6"),
        "xwin": (f"xwin-{XWIN}-x86_64-unknown-linux-musl.tar.gz", XWIN_URL + f"xwin-{XWIN}-x86_64-unknown-linux-musl.tar.gz",
                 "d870eb4b2f390878af6da1ccd3cf321d22fcb72720984853b4be732ae597fc88"),
    },
}
LICENCES = {
    "LLVM-LICENSE.TXT": (f"LLVM-{LLVM}-LICENSE.TXT", f"https://raw.githubusercontent.com/llvm/llvm-project/llvmorg-{LLVM}/LICENSE.TXT",
                         "8d85c1057d742e597985c7d4e6320b015a9139385cff4cbae06ffc0ebe89afee"),
    "ninja-COPYING": (f"ninja-{NINJA}-COPYING", f"https://raw.githubusercontent.com/ninja-build/ninja/v{NINJA}/COPYING",
                      "eb7e9ab9690124c5c9f42bdc81383d886a3dede26345b6ed15bbad7caf81f7ea"),
}
# in LLVM's archive, under its top folder: the program wanted <- the names it may have there (on Linux clang-cl and
# lld-link are links to these: the program tells from the name it is started by)
LLVM_PROGRAMS = {
    "windows": {"clang-cl.exe": ("bin/clang-cl.exe", "bin/clang.exe"), "lld-link.exe": ("bin/lld-link.exe", "bin/lld.exe"),
                "llvm-rc.exe": ("bin/llvm-rc.exe",)},
    "linux": {"clang-cl": (f"bin/clang-{CLANG_MAJOR}", "bin/clang"), "lld-link": ("bin/lld",), "llvm-rc": ("bin/llvm-rc",)},
}
# and the libraries those programs load from ../lib
LLVM_LIBRARIES = {"windows": (), "linux": (f"lib/libLLVM.so.{LLVM.rsplit('.', 1)[0]}", f"lib/libclang-cpp.so.{LLVM.rsplit('.', 1)[0]}")}
HEADERS = f"lib/clang/{CLANG_MAJOR}/include/"


def sha256_of(path: Path) -> str:
    digest = hashlib.sha256()
    with open(path, "rb") as f:
        while piece := f.read(1 << 20):
            digest.update(piece)
    return digest.hexdigest()


def download(folder: Path, name: str, url: str, sha256: str) -> Path:
    """folder/name, downloaded from url if it isn't there, and checked."""
    path = folder / name
    if not path.exists():
        folder.mkdir(parents=True, exist_ok=True)
        part = path.with_name(name + ".part")
        mirror = os.environ.get("SW1PORT_MIRROR")
        sources = ([mirror.rstrip("/") + "/" + urllib.parse.quote(name)] if mirror else []) + [url]
        for source in sources:
            print(f"downloading {source}", flush=True)
            request = urllib.request.Request(source, headers={"User-Agent": "sw1port-packaging"})
            try:
                with urllib.request.urlopen(request, timeout=120) as response, open(part, "wb") as f:
                    total, done, shown = int(response.headers.get("Content-Length") or 0), 0, -1
                    while piece := response.read(1 << 20):
                        f.write(piece)
                        done += len(piece)
                        if total and done * 10 // total != shown:
                            shown = done * 10 // total
                            print(f"  {shown * 10}% of {total >> 20} MB", flush=True)
                break
            except OSError as e:   # (not there, or no connection)
                part.unlink(missing_ok=True)
                if source == sources[-1]:
                    sys.exit(f"fetch_tools.py: {source} can't be downloaded ({e}). If the project has replaced or "
                             "removed its release, correct the script that names it, or keep a copy of the file "
                             "and name its place with SW1PORT_MIRROR")
                print(f"  not there ({e})", flush=True)
        part.replace(path)
    found = sha256_of(path)
    if found != sha256:
        sys.exit(f"fetch_tools.py: {path} is not the file expected (SHA-256 {found}, wanted {sha256}): delete it to "
                 "download it again, or, if the project has replaced its release, correct this script")
    return path


def take_llvm(archive: Path, platform: str, out: Path) -> None:
    """The three programs and clang's headers out of LLVM's archive."""
    print(f"reading {archive.name} (a few minutes)", flush=True)
    wanted = LLVM_PROGRAMS[platform]
    found: dict[str, str] = {}   # program -> the name it was taken from
    headers, libraries = 0, 0
    with tarfile.open(archive, "r|xz") as tar:
        for member in tar:
            name = member.name.split("/", 1)[1] if "/" in member.name else ""
            if member.isfile() and (name.startswith(HEADERS) or name in LLVM_LIBRARIES[platform]):
                libraries += name in LLVM_LIBRARIES[platform]
                target = out / name
                target.parent.mkdir(parents=True, exist_ok=True)
                with tar.extractfile(member) as src, open(target, "wb") as f:
                    shutil.copyfileobj(src, f)
                headers += 1
                continue
            for program, names in wanted.items():
                # (a regular file only: of two names for one program the archive has one as a link to the other)
                if name in names and member.isfile() and (program not in found or names.index(name) < names.index(found[program])):
                    target = out / "bin" / program
                    target.parent.mkdir(parents=True, exist_ok=True)
                    with tar.extractfile(member) as src, open(target, "wb") as f:
                        shutil.copyfileobj(src, f, 1 << 20)
                    target.chmod(0o755)
                    found[program] = name
    missing = sorted(set(wanted) - set(found))
    if missing or not headers or libraries != len(LLVM_LIBRARIES[platform]):
        sys.exit(f"fetch_tools.py: {archive.name} has no {', '.join(missing) or HEADERS + ' or not the libraries'}")


def fetch(platform: str, out: Path, downloads: Path) -> dict:
    versions = {"llvm": LLVM, "ninja": NINJA, "xwin": XWIN, "platform": platform, "from": DOWNLOADS[platform]["llvm"][0]}
    stamp = out / "versions.json"
    if stamp.exists() and json.loads(stamp.read_text()) == versions:
        print(f"{out} is up to date")
        return versions
    files = {key: download(downloads, *entry) for key, entry in DOWNLOADS[platform].items()}
    licences = {key: download(downloads, *entry) for key, entry in LICENCES.items()}
    shutil.rmtree(out, ignore_errors=True)
    (out / "bin").mkdir(parents=True)
    (out / "licenses").mkdir()
    exe = ".exe" if platform == "windows" else ""
    take_llvm(files["llvm"], platform, out)
    with zipfile.ZipFile(files["ninja"]) as archive:
        (out / "bin" / ("ninja" + exe)).write_bytes(archive.read("ninja" + exe))
    with tarfile.open(files["xwin"], "r:gz") as tar:
        for member in tar:
            base = member.name.rsplit("/", 1)[-1]
            if member.isfile() and base == "xwin" + exe:
                (out / "bin" / base).write_bytes(tar.extractfile(member).read())
            elif member.isfile() and base.startswith("LICENSE"):
                (out / "licenses" / ("xwin-" + base)).write_bytes(tar.extractfile(member).read())
    for name, path in licences.items():
        shutil.copyfile(path, out / "licenses" / name)
    for path in (out / "bin").iterdir():
        path.chmod(0o755)
    if not (out / "bin" / ("xwin" + exe)).exists() or len(list((out / "licenses").iterdir())) < 4:
        sys.exit("fetch_tools.py: xwin's archive is not laid out as expected")
    if (platform == "windows") == (os.name == "nt"):   # they run here: do they?
        for tool in ("clang-cl", "lld-link", "llvm-rc", "ninja", "xwin"):
            r = subprocess.run([str(out / "bin" / (tool + exe)), "/?" if tool == "llvm-rc" else "--version"], capture_output=True, text=True)
            if r.returncode:
                sys.exit(f"fetch_tools.py: {tool} --version fails: {(r.stdout + r.stderr).strip()[:300]}")
            print(f"  {tool}: {(r.stdout + r.stderr).strip().splitlines()[0]}")
    stamp.write_text(json.dumps(versions), encoding="utf-8")
    size = sum(p.stat().st_size for p in out.rglob("*") if p.is_file())
    print(f"{out}: {size >> 20} MB")
    return versions


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("platform", choices=("windows", "linux"))
    parser.add_argument("--out", type=Path)
    parser.add_argument("--downloads", type=Path, default=ROOT / "build" / "package" / "dl")
    args = parser.parse_args()
    fetch(args.platform, args.out or ROOT / "build" / "package" / f"toolchain-{args.platform}", args.downloads)
    return 0


if __name__ == "__main__":
    sys.exit(main())
