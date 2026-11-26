#!/usr/bin/env python3
"""Build the installer's Linux package: sw1port-setup-VERSION-x86_64.AppImage.

    python3 packaging/build_appimage.py [--out DIR]

Run on Linux (x86-64), with Python 3.10 or newer and git. It downloads what the
package is made of and writes the AppImage to build/package/out:

    a Python with tkinter   python-build-standalone's (https://github.com/astral-sh/python-build-standalone):
                            CPython with Tcl/Tk and the other libraries it uses linked into it, so that it needs
                            only a Linux's glibc (2.17 or newer). One release, named by its date
    the compiler            packaging/fetch_tools.py: LLVM's clang-cl, lld-link and llvm-rc (llvm-mingw's build), ninja, xwin
    appimagetool            packs it, with the AppImage runtime of a fixed release

The AppImage's folder (the AppDir) is put together here: AppRun, the .desktop file and the icon, opt/python (the
Python) and, under opt/sw1port: src/ (this repository's files, as git has them; packaging/common.py checks that
none is the game's), toolchain/, licenses/ (the Python's, those of what is linked into it, and the AppImage runtime's) and package.json.
The installer shows them all (tools/licences.py).
AppRun starts src/tools/package_main.py: the installer.
It holds no program, data or icon of the game (its icon is drawn here), and none of Microsoft's headers and
libraries: the installer downloads those from Microsoft once the player has accepted Microsoft's licence
(tools/portbuild.py).
"""
import argparse
import math
import os
import re
import shutil
import struct
import sys
import tarfile
import zlib
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import common  # noqa: E402
import fetch_tools  # noqa: E402

# python-build-standalone's releases are named by their date and stay as they are. To move to another one, change
# PBS, PYTHON (the file's name has Python's version) and every SHA-256 here: the release's page gives the file's,
# and its LICENSE.*.txt files are in the project's repository at the release's tag (they are the `licenses` folder
# of the release's full archive). TK is the Tk in that Python: the build stops if it is another.
# `install_only_stripped`: only what a Python needs to run, without debug symbols.
PBS = "20261110"
PBS_URL = f"https://github.com/astral-sh/python-build-standalone/releases/download/{PBS}/"
PBS_RAW = f"https://raw.githubusercontent.com/astral-sh/python-build-standalone/{PBS}/"
PYTHON = (f"cpython-3.12.16+{PBS}-x86_64-unknown-linux-gnu-install_only_stripped.tar.gz",
          PBS_URL + f"cpython-3.12.16%2B{PBS}-x86_64-unknown-linux-gnu-install_only_stripped.tar.gz",
          "6a9e62dad033790aef722dbd370e0ce76ce17b73627ba3ae679f537049350b39")
TK = "9.0.4"
# the licences of what is linked into that Python (Python's own is in the archive: lib/python3.12/LICENSE.txt)
PYTHON_LICENCES = {
    "LICENSE.bdb.txt": "3bdff06e69991c94664f2ef5c5f8096f60b7dbec071756ea6cc26b445e06ec5b",
    "LICENSE.bzip2.txt": "1f38bbc7caacafd65169276d759c0d88c991b753b643ce35d0e45ea1971dd441",
    "LICENSE.expat.txt": "122f2c27000472a201d337b9b31f7eb2b52d091b02857061a8880371612d9534",
    "LICENSE.libX11.txt": "2daec087a88e7c9b8082557cdeebad5bbb8155a4137472f0b22e269cd99d0c1e",
    "LICENSE.libXau.txt": "56abe29bb1d9806a9e04fa9f80fed2c0f18027594df3f098148d814aef6bddfa",
    "LICENSE.libedit.txt": "29cea33c32bbc9785142386377915612a2fa786482c46843383384aded2e09b1",
    "LICENSE.libffi.txt": "deaf3a42effb551a5b140fa9afefed183a27f1341c6d1bf430d106a5e6931fc0",
    "LICENSE.liblzma.txt": "9a4062de0a2c388a98cf35a35d348b62fa97c838a71c3c28ee1a2d7d0a565b02",
    "LICENSE.libuuid.txt": "122ee1f7e258f2c3c0e538a75c037684f420454bf3850ddc74ce750bbf5fe86b",
    "LICENSE.libxcb.txt": "c5ffbfeaa501071ceeb97b7de2c0d703fdaa35de01c0fb6cbac1c28453a3e9fd",
    "LICENSE.mpdecimal.txt": "669512af7219f58be03a398766d7c9da11a3b3df9d3f05cb74c5ceca25c8da3b",
    "LICENSE.ncurses.txt": "87a4c4442337b8968ef956031c406b74f9cb7149b7ba87311bdaba534816201c",
    "LICENSE.openssl-3.txt": "7d5450cb2d142651b8afa315b5f238efc805dad827d91ba367d8516bc9d49e7a",
    "LICENSE.sqlite.txt": "38bef3d28b24f145ea293bd3b6eb4b20396982abc8303128fb493986ea5bc719",
    "LICENSE.tcl.txt": "c0a69a2bfd757361ec7e6143973b103c90409316b49e9c88db26ad6388e79f16",
    "LICENSE.tix.txt": "3ac5cdd0bef6c43ce34c6a7ced452081d9e5a0bf94082b9f9147d23ec9e214f5",
    "LICENSE.zlib-ng.txt": "6c9f0d975b41afaa34d22f55bb8986ce69e5cb7ad327cb2b28820cd425edf5ee",
    "LICENSE.zlib.txt": "e32ff4e00d9d94930537635291da39e7e612703334bf6fde8c7f1686fe8a45a2",
    "LICENSE.zstd.txt": "7055266497633c9025b777c78eb7235af13922117480ed5c674677adc381c9d8",
}
# (python-build-standalone has Tcl's licence and none for Tk, whose terms are the same: Tk's own, from Tk)
TK_LICENCE = (f"tk-{TK}-license.terms", f"https://raw.githubusercontent.com/tcltk/tk/core-{TK.replace('.', '-')}/license.terms",
              "2cde822b93ca16ae535c954b7dfe658b4ad10df2a193628d1b358f1765e8b198")
APPIMAGETOOL = ("appimagetool-1.9.1-x86_64.AppImage",
                "https://github.com/AppImage/appimagetool/releases/download/1.9.1/appimagetool-x86_64.AppImage",
                "ed4ce84f0d9caff66f50bcca6ff6f35aae54ce8135408b3fa33abfc3cb384eb0")
RUNTIME = ("appimage-runtime-20251108-x86_64",
           "https://github.com/AppImage/type2-runtime/releases/download/20251108/runtime-x86_64",
           "2fca8b443c92510f1483a883f60061ad09b46b978b2631c807cd873a47ec260d")
# the runtime's licence (MIT), which also names what is linked into the runtime and where those licences are
RUNTIME_LICENCE = ("appimage-runtime-20251108-LICENSE", "https://raw.githubusercontent.com/AppImage/type2-runtime/20251108/LICENSE",
                   "aa154fc9070614bbe7921f89db11efd1dba7a1f3a41685958110e2230f9c0ca1")
NAME = "sw1port-setup"
APPRUN = """#!/bin/sh
# The installer of the Sakura Wars (PC) port: tools/package_main.py, with the Python this AppImage carries.
if [ -z "$APPDIR" ]; then
    APPDIR="$(dirname "$(readlink -f "$0")")"
    export APPDIR
fi
# (Tcl and Tk find their scripts beside this Python by themselves, unless these name another Tcl's)
export TCL_LIBRARY="$APPDIR/@TCL@"
export TK_LIBRARY="$APPDIR/@TK@"
unset TCLLIBPATH
exec "$APPDIR/@PYTHON@" -I "$APPDIR/opt/sw1port/src/tools/package_main.py" "$@"
"""
DESKTOP = f"""[Desktop Entry]
Type=Application
Name=Sakura Wars (PC) port: install
Comment=Sets the game up for the port from your own copy, and builds the port's program
Exec=AppRun
Icon={NAME}
Categories=Game;
Terminal=false
"""
# of the Python: what an installer has no use for. In its library (site-packages is pip),
UNUSED = ("site-packages", "ensurepip", "idlelib", "turtledemo", "test", "lib2to3", "pydoc_data")
# and beside it: C headers, manual pages and terminal descriptions, two Tcl packages tkinter does not load, and
# the Python as a library for other programs (30 MB: the interpreter has it linked into itself)
UNUSED_BESIDE = ("include", "share", "lib/pkgconfig", "lib/itcl*", "lib/thread*", "lib/libpython3*")
# run by AppRun once the AppDir is whole: the Python starts, and has tkinter with its own Tcl (no window is
# opened: where a package is built there may be no display)
CHECK = """import sys, tkinter
tcl = tkinter.Tcl()
print("Python", sys.version.split()[0], "with Tcl", tcl.eval("info patchlevel"), "from", tcl.eval("info library"))
"""


def icon(path: Path, size: int = 256) -> None:
    """The package's icon, drawn here: a five-petalled blossom on a dark disc (nothing of the game's)."""
    rows = []
    for y in range(size):
        row = bytearray([0])
        for x in range(size):
            dx, dy = (x + 0.5) / size * 2 - 1, (y + 0.5) / size * 2 - 1
            r, angle = math.hypot(dx, dy), math.atan2(dx, -dy)
            petal = 0.30 + 0.48 * abs(math.cos(2.5 * angle)) ** 0.6
            if r > 0.96:
                colour = (0, 0, 0, 0)
            elif r < 0.10:
                colour = (0xd9, 0x4f, 0x7c, 255)
            elif r < petal:
                colour = (0xff, 0xd7 - int(40 * r), 0xe4 - int(30 * r), 255)
            else:
                colour = (0x2b, 0x1d, 0x3a, 255)
            row += bytes(colour)
        rows.append(bytes(row))

    def chunk(kind: bytes, data: bytes) -> bytes:
        return struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data))
    path.write_bytes(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", size, size, 8, 6, 0, 0, 0))
                     + chunk(b"IDAT", zlib.compress(b"".join(rows), 9)) + chunk(b"IEND", b""))


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("--out", type=Path, default=common.PACKAGE / "out")
    args = parser.parse_args()
    if not sys.platform.startswith("linux"):
        sys.exit("build_appimage.py: run it on Linux")
    downloads = common.PACKAGE / "dl"
    work = common.PACKAGE / "linux"
    shutil.rmtree(work, ignore_errors=True)
    work.mkdir(parents=True)

    tools_dir = common.PACKAGE / "toolchain-linux"
    tools = fetch_tools.fetch("linux", tools_dir, downloads)
    archive, tool, runtime = (fetch_tools.download(downloads, *entry) for entry in (PYTHON, APPIMAGETOOL, RUNTIME))
    licences = {name: fetch_tools.download(downloads, f"python-build-standalone-{PBS}-{name}", PBS_RAW + name, sha256)
                for name, sha256 in PYTHON_LICENCES.items()}
    licences["LICENSE.tk.txt"] = fetch_tools.download(downloads, *TK_LICENCE)
    licences["AppImage-runtime-LICENSE.txt"] = fetch_tools.download(downloads, *RUNTIME_LICENCE)
    tool.chmod(0o755)

    # the Python: its archive is one folder, `python`
    appdir = work / "AppDir"
    python = appdir / "opt" / "python"
    python.parent.mkdir(parents=True)
    with tarfile.open(archive, "r:gz") as tar:
        if any(not (member.name + "/").startswith("python/") for member in tar):
            sys.exit(f"build_appimage.py: {archive.name} is not laid out as expected")
        tar.extractall(python.parent, **({"filter": "data"} if hasattr(tarfile, "data_filter") else {}))
    interpreter = next((p for p in sorted(python.glob("bin/python3.*")) if not p.name.endswith("-config")), None)
    library = next(python.glob("lib/python3.*"), None)
    tcl, tk = (next(python.glob(f"lib/{name}"), None) for name in ("tcl*/init.tcl", "tk*/tk.tcl"))
    if not (interpreter and library and tcl and tk and (library / "LICENSE.txt").is_file()):
        sys.exit(f"build_appimage.py: {archive.name} has no Python, or one without Tcl/Tk or its licence")
    found = re.search(r"^package require -exact tk\s+(\S+)", tk.read_text(encoding="utf-8", errors="replace"), re.M)
    if not found or found.group(1) != TK:
        sys.exit(f"build_appimage.py: the Python's Tk is {found.group(1) if found else 'not told'}, not {TK}: "
                 "correct TK and TK_LICENCE")
    for path in python.glob("bin/*"):
        if path != interpreter:
            path.unlink()
    for path in [library / name for name in UNUSED] + [p for pattern in UNUSED_BESIDE for p in python.glob(pattern)]:
        if path.is_dir() and not path.is_symlink():
            shutil.rmtree(path)
        else:
            path.unlink(missing_ok=True)

    apprun = appdir / "AppRun"
    apprun.write_text(APPRUN.replace("@TCL@", str(tcl.parent.relative_to(appdir))).replace("@TK@", str(tk.parent.relative_to(appdir)))
                      .replace("@PYTHON@", str(interpreter.relative_to(appdir))), encoding="utf-8")
    apprun.chmod(0o755)
    (appdir / f"{NAME}.desktop").write_text(DESKTOP, encoding="utf-8")
    icon(appdir / f"{NAME}.png")
    (appdir / ".DirIcon").symlink_to(f"{NAME}.png")

    package = appdir / "opt" / "sw1port"
    count = common.stage_source(package / "src")
    shutil.copytree(tools_dir, package / "toolchain", ignore=shutil.ignore_patterns("versions.json"))
    info = common.write_info(package / "package.json", tools, "appimage")
    (package / "licenses").mkdir()
    shutil.copyfile(library / "LICENSE.txt", package / "licenses" / "Python-LICENSE.txt")
    for name, path in licences.items():
        shutil.copyfile(path, package / "licenses" / name)
    print(f"staged {count} source files; version {info['sw1port']}")
    for path in appdir.rglob("*"):   # (open to every user, whatever the archives and this computer's umask say)
        if not path.is_symlink():
            path.chmod(0o755 if path.is_dir() or os.access(path, os.X_OK) else 0o644)
    (work / "check.py").write_text(CHECK, encoding="utf-8")
    common.run([apprun, work / "check.py"], env={**os.environ, "APPDIR": str(appdir)})
    for path in list(appdir.rglob("__pycache__")):   # (what that run has left)
        shutil.rmtree(path)

    args.out.mkdir(parents=True, exist_ok=True)
    out = args.out.resolve() / f"{NAME}-{info['sw1port']}-x86_64.AppImage"
    out.unlink(missing_ok=True)
    common.run([tool, "--appimage-extract-and-run", "--no-appstream", "--runtime-file", runtime, "--comp", "zstd",
                "--mksquashfs-opt", "-Xcompression-level", "--mksquashfs-opt", "19", appdir, out],
               env={**os.environ, "ARCH": "x86_64"})
    out.chmod(0o755)
    print(f"{out}: {out.stat().st_size / (1 << 20):.1f} MB")
    return 0


if __name__ == "__main__":
    sys.exit(main())
