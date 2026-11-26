#!/usr/bin/env python3
"""Build the installer's Linux package: sw1port-setup-VERSION-x86_64.AppImage.

    python3 packaging/build_appimage.py [--out DIR]

Run on Linux (x86-64), with Python 3.10 or newer and git. It downloads what the
package is made of and writes the AppImage to build/package/out:

    a Python with tkinter   python-appimage's (https://github.com/niess/python-appimage): CPython built on
                            manylinux2014, with Tcl/Tk, unpacked and used as the AppImage's frame
    the compiler            packaging/fetch_tools.py: LLVM's clang-cl, lld-link and llvm-rc (llvm-mingw's build), ninja, xwin
    appimagetool            packs it, with the AppImage runtime of a fixed release

In the AppImage, under opt/sw1port: src/ (this repository's files, as git has them; packaging/common.py checks
that none is the game's), toolchain/ and package.json. AppRun starts src/tools/package_main.py: the installer.
It holds no program, data or icon of the game (its icon is drawn here), and none of Microsoft's headers and
libraries: the installer downloads those from Microsoft once the player has accepted Microsoft's licence
(tools/portbuild.py).
"""
import argparse
import math
import os
import shutil
import struct
import sys
import zlib
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import common  # noqa: E402
import fetch_tools  # noqa: E402

# python-appimage has no release that stays: its `python3.12` tag always holds the newest build of 3.12 only, and
# an older one is removed from it. So this URL, and the SHA-256, hold until python-appimage builds again; then the
# download fails (or is another file, which the SHA-256 tells), and either the three lines are changed to the new
# build (and the AppImage tried again) or a kept copy of this file is used: build/package/dl has it after a build,
# and SW1PORT_MIRROR (packaging/fetch_tools.py) names a place where copies are kept.
PYTHON = ("python3.12.15-cp312-cp312-manylinux2014_x86_64.AppImage",
          "https://github.com/niess/python-appimage/releases/download/python3.12/python3.12.15-cp312-cp312-manylinux2014_x86_64.AppImage",
          "a6a9bf619a3e21c5623be144d8ac4e458e1a5b5c133b1cc99b142d6e71b82c76")
APPIMAGETOOL = ("appimagetool-1.9.1-x86_64.AppImage",
                "https://github.com/AppImage/appimagetool/releases/download/1.9.1/appimagetool-x86_64.AppImage",
                "ed4ce84f0d9caff66f50bcca6ff6f35aae54ce8135408b3fa33abfc3cb384eb0")
RUNTIME = ("appimage-runtime-20251108-x86_64",
           "https://github.com/AppImage/type2-runtime/releases/download/20251108/runtime-x86_64",
           "2fca8b443c92510f1483a883f60061ad09b46b978b2631c807cd873a47ec260d")
NAME = "sw1port-setup"
APPRUN = """#!/bin/sh
# The installer of the Sakura Wars (PC) port: tools/package_main.py, with the Python this AppImage carries.
if [ -z "$APPDIR" ]; then
    APPDIR="$(dirname "$(readlink -f "$0")")"
    export APPDIR
fi
export TCL_LIBRARY="$APPDIR/@TCL@"
export TK_LIBRARY="$APPDIR/@TK@"
export TKPATH="$TK_LIBRARY"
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
# of the Python: what an installer has no use for
UNUSED = ("site-packages", "ensurepip", "idlelib", "turtledemo", "test", "lib2to3", "pydoc_data")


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
    python, tool, runtime = (fetch_tools.download(downloads, *entry) for entry in (PYTHON, APPIMAGETOOL, RUNTIME))
    for path in (python, tool):
        path.chmod(0o755)
    # (an AppImage unpacks itself without FUSE, which a container has not)
    common.run([python, "--appimage-extract"], cwd=work, stdout=open(os.devnull, "w"))
    appdir = work / "AppDir"
    (work / "squashfs-root").rename(appdir)

    # the Python's own entries out, the installer's in
    for path in list(appdir.iterdir()):
        if path.is_symlink() or path.is_file():
            path.unlink()
    for folder in ("usr/bin", "usr/share/applications", "usr/share/metainfo", "usr/share/icons"):
        shutil.rmtree(appdir / folder, ignore_errors=True)
    interpreter = next(p for p in sorted(appdir.glob("opt/python3*/bin/python3.*")) if not p.name.endswith("-config"))
    library = next(appdir.glob("opt/python3*/lib/python3.*"))
    for name in UNUSED:
        shutil.rmtree(library / name, ignore_errors=True)
    tcl, tk = (next(appdir.glob(f"usr/share/tcltk/{name}[0-9]*")) for name in ("tcl", "tk"))
    apprun = appdir / "AppRun"
    apprun.write_text(APPRUN.replace("@TCL@", str(tcl.relative_to(appdir))).replace("@TK@", str(tk.relative_to(appdir)))
                      .replace("@PYTHON@", str(interpreter.relative_to(appdir))), encoding="utf-8")
    apprun.chmod(0o755)
    (appdir / f"{NAME}.desktop").write_text(DESKTOP, encoding="utf-8")
    icon(appdir / f"{NAME}.png")
    (appdir / ".DirIcon").symlink_to(f"{NAME}.png")

    package = appdir / "opt" / "sw1port"
    count = common.stage_source(package / "src")
    shutil.copytree(tools_dir, package / "toolchain", ignore=shutil.ignore_patterns("versions.json"))
    info = common.write_info(package / "package.json", tools, "appimage")
    print(f"staged {count} source files; version {info['sw1port']}")
    for path in appdir.rglob("*"):   # (what python-appimage unpacks is closed to all but its owner)
        if not path.is_symlink():
            path.chmod(0o755 if path.is_dir() or os.access(path, os.X_OK) else 0o644)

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
