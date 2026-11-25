#!/usr/bin/env python3
"""Build the installer's Windows package: one program, sw1port-setup-VERSION-windows-x64.exe.

    python packaging/build_windows.py [--out DIR]

Run on Windows (64-bit), with Python 3.10 or newer (with tkinter, as python.org's has) and git. It makes its own
Python environment in build/package/venv-windows and installs PyInstaller there, downloads the compiler the
package carries (packaging/fetch_tools.py: LLVM, ninja, xwin), and writes the program to build/package/out.

What the program is: PyInstaller's one-file form of tools/package_main.py (the installer, and the Python the
build's steps run by), with
    src/            this repository's files, as git has them (packaging/common.py checks that none is the game's)
    toolchain.zip   the compiler, unpacked on the player's computer the first time it builds
    package.json    the versions
It holds no program, data or icon of the game, and none of Microsoft's headers and libraries: the installer
downloads those from Microsoft once the player has accepted Microsoft's licence (tools/portbuild.py).
"""
import argparse
import shutil
import subprocess
import sys
import zipfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import common  # noqa: E402
import fetch_tools  # noqa: E402

PYINSTALLER = "6.22.3"
# the scripts the build's steps run (by `this-program SCRIPT.py`): PyInstaller is told of them so that it brings
# the standard modules they import
STEPS = ("configure", "icon", "clangcc", "canon", "rcutf8")


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("--out", type=Path, default=common.PACKAGE / "out")
    args = parser.parse_args()
    if sys.platform != "win32":
        sys.exit("build_windows.py: run it on Windows (PyInstaller makes a program for the system it runs on)")
    work = common.PACKAGE / "windows"
    stage = work / "stage"
    shutil.rmtree(work, ignore_errors=True)
    stage.mkdir(parents=True)

    tools_dir = common.PACKAGE / "toolchain-windows"
    tools = fetch_tools.fetch("windows", tools_dir, common.PACKAGE / "dl")
    count = common.stage_source(stage / "src")
    info = common.write_info(stage / "package.json", tools, "windows")
    print(f"staged {count} source files; version {info['sw1port']}")
    print("packing the compiler", flush=True)
    with zipfile.ZipFile(stage / "toolchain.zip", "w", zipfile.ZIP_LZMA) as archive:
        for path in sorted(p for p in tools_dir.rglob("*") if p.is_file() and p.name != "versions.json"):
            archive.write(path, path.relative_to(tools_dir).as_posix())

    venv = common.PACKAGE / "venv-windows"
    python = venv / "Scripts" / "python.exe"
    if not python.exists():
        common.run([sys.executable, "-m", "venv", venv])
    if subprocess.run([python, "-c", f"import PyInstaller, sys; sys.exit(PyInstaller.__version__ != '{PYINSTALLER}')"],
                      capture_output=True).returncode:
        common.run([python, "-m", "pip", "install", "--disable-pip-version-check", f"pyinstaller=={PYINSTALLER}"])
    name = f"sw1port-setup-{info['sw1port']}-windows-x64"
    command = [python, "-m", "PyInstaller", "--noconfirm", "--clean", "--onefile", "--windowed", "--name", name,
               "--distpath", args.out.resolve(), "--workpath", work / "pyinstaller", "--specpath", work,
               "--paths", common.ROOT / "tools",
               "--add-data", f"{stage / 'src'};src", "--add-data", f"{stage / 'toolchain.zip'};.",
               "--add-data", f"{stage / 'package.json'};."]
    for module in STEPS:
        command += ["--hidden-import", module]
    common.run([*command, common.ROOT / "tools" / "package_main.py"], cwd=work)
    out = args.out.resolve() / (name + ".exe")
    print(f"{out}: {out.stat().st_size / (1 << 20):.1f} MB")
    return 0


if __name__ == "__main__":
    sys.exit(main())
