#!/usr/bin/env python3
"""Build the installer's Windows package: one program, sw1port-setup-VERSION-windows-x64.exe.

    python packaging/build_windows.py [--out DIR]

Run on Windows (64-bit), with python.org's Python 3.10 or newer (it has tkinter, and its LICENSE.txt) and git. It
makes its own Python environment in build/package/venv-windows and installs PyInstaller there (the versions and
the files' SHA-256 in packaging/requirements-windows.txt, and nothing else), downloads the compiler the package
carries (packaging/fetch_tools.py: LLVM, ninja, xwin), and writes the program to build/package/out.

What the program is: PyInstaller's one-file form of tools/package_main.py (the installer, and the Python the
build's steps run by), with
    src/            this repository's files, as git has them (packaging/common.py checks that none is the game's)
    toolchain.zip   the compiler, unpacked on the player's computer the first time it builds
    package.json    the versions
    licenses/       Python's licence and PyInstaller's (its bootloader is the program's frame); the compiler's
                    are in toolchain.zip. The installer shows them all (tools/licences.py)
It holds no program, data or icon of the game, and none of Microsoft's headers and libraries: the installer
downloads those from Microsoft once the player has accepted Microsoft's licence (tools/portbuild.py).

It does hold one thing of Microsoft's, because Python does: the Visual C++ runtime library that python.org's
Python is built with and comes with (vcruntime140.dll, and vcruntime140_1.dll where that Python's files load it).
python3*.dll and Python's modules load it, and a Windows 10 or 11 does not have it of itself. It is Microsoft's
"Distributable Code": Python's licence (licenses/Python-LICENSE.txt, "Additional Conditions for this Windows
binary build") says on what terms it is passed on with Python, and Microsoft lists it under "Visual C++ Runtime
Files" at https://learn.microsoft.com/visualstudio/releases/2022/redistribution. Leaving it out would stop the
program from starting where no other program has installed it, so it stays. (That licence also says that
Python's own .exe, .dll and .pyd files have Microsoft's code linked into them.)
Windows' own C runtime (ucrtbase.dll and the api-ms-win-*.dll names for it) is left out, though PyInstaller packs
a copy if it finds one beside some program on the PATH: it is a part of Windows 10 and 11, which use their own
whatever a program brings (https://learn.microsoft.com/cpp/windows/universal-crt-deployment).
"""
import argparse
import ast
import hashlib
import shutil
import sys
import zipfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import common  # noqa: E402
import fetch_tools  # noqa: E402
import licences as licences_ms  # noqa: E402  (tools/licences.py: common puts tools on the path)

REQUIREMENTS = Path(__file__).resolve().parent / "requirements-windows.txt"
# the scripts the build's steps run (by `this-program SCRIPT.py`), and those of the English step
# (tools/install_english.py): PyInstaller is told of them so that it brings the standard modules they import
STEPS = ("configure", "icon", "clangcc", "canon", "rcutf8", "english", "spr")
# Microsoft's files a package may hold (lower case): the Visual C++ runtime Python comes with. See the top.
MICROSOFT = ("vcruntime140.dll", "vcruntime140_1.dll")
# and names of Microsoft's that it must not: Windows' C runtime, and the rest of Visual C++'s
NOT_PACKED = ("api-ms-", "ucrtbase", "msvcp", "msvcr", "concrt", "vccorlib", "vcomp", "vcamp", "mfc")
# What PyInstaller is given (a "spec"), rather than its command line: that has no way to leave a library out.
SPEC = """# written by packaging/build_windows.py
a = Analysis([{main!r}], pathex=[{tools!r}], datas={datas!r}, hiddenimports={steps!r})
# Windows' own C runtime is not packed (build_windows.py says why)
a.binaries = [b for b in a.binaries
              if not (b[0].lower().startswith("api-ms-win-") or b[0].lower() == "ucrtbase.dll")]
pyz = PYZ(a.pure)
exe = EXE(pyz, a.scripts, a.binaries, a.datas, [], name={name!r}, console=False, upx=False)
"""


def environment() -> Path:
    """The Python environment with PyInstaller: its python.exe. It is made again whenever the requirements, or the
    Python this runs with, have changed, so that it holds what the requirements name and nothing older."""
    venv = common.PACKAGE / "venv-windows"
    python = venv / "Scripts" / "python.exe"
    stamp = venv / "requirements.stamp"
    wanted = f"{hashlib.sha256(REQUIREMENTS.read_bytes()).hexdigest()} {sys.version}"
    if not python.exists() or not stamp.exists() or stamp.read_text(encoding="utf-8") != wanted:
        shutil.rmtree(venv, ignore_errors=True)
        common.run([sys.executable, "-m", "venv", venv])
        common.run([python, "-m", "pip", "install", "--disable-pip-version-check", "--require-hashes",
                    "--only-binary", ":all:", "-r", REQUIREMENTS])
        stamp.write_text(wanted, encoding="utf-8")
    return python


def packed(toc: Path) -> list[str]:
    """The programs and libraries PyInstaller packed (from the list it writes of the package), lower case."""
    entries = ast.literal_eval(toc.read_text(encoding="utf-8"))
    files = next(part for part in entries if isinstance(part, list))
    return sorted(entry[0].lower() for entry in files if entry[2] in ("BINARY", "EXTENSION", "EXECUTABLE"))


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

    licence = Path(sys.base_prefix) / "LICENSE.txt"
    if not licence.is_file():
        sys.exit(f"build_windows.py: there is no {licence}: run this with python.org's Python, whose licence goes "
                 "into the package")
    (stage / "licenses").mkdir()
    shutil.copyfile(licence, stage / "licenses" / "Python-LICENSE.txt")
    if licences_ms.MS_HEADING not in licence.read_text(encoding="utf-8", errors="replace"):
        sys.exit(f"build_windows.py: {licence} does not say on what terms Microsoft's runtime library is passed on "
                 f"(\"{licences_ms.MS_HEADING}\"), which the installer shows: is it python.org's Python?")

    python = environment()
    # PyInstaller's own licence (the bootloader, which is the program's frame, is under it), from where pip put it
    found = sorted((python.parent.parent / "Lib" / "site-packages").glob("pyinstaller-*.dist-info/**/COPYING.txt"))
    if len(found) != 1:
        sys.exit("build_windows.py: PyInstaller's COPYING.txt is not where it was expected in " + str(python.parent.parent))
    shutil.copyfile(found[0], stage / "licenses" / "PyInstaller-bootloader-COPYING.txt")
    name = f"sw1port-setup-{info['sw1port']}-windows-x64"
    spec = work / (name + ".spec")
    spec.write_text(SPEC.format(
        main=str(common.ROOT / "tools" / "package_main.py"), tools=str(common.ROOT / "tools"), steps=list(STEPS), name=name,
        datas=[(str(stage / "src"), "src"), (str(stage / "toolchain.zip"), "."), (str(stage / "package.json"), "."),
               (str(stage / "licenses"), "licenses")]), encoding="utf-8")
    common.run([python, "-m", "PyInstaller", "--noconfirm", "--clean", "--distpath", args.out.resolve(),
                "--workpath", work / "pyinstaller", spec], cwd=work)
    libraries = packed(work / "pyinstaller" / name / "PKG-00.toc")
    unwanted = [n for n in libraries if n.startswith(NOT_PACKED)]
    if unwanted:
        sys.exit("build_windows.py: the package would hold these of Microsoft's: " + ", ".join(unwanted))
    print(f"packed {len(libraries)} programs and libraries; of Microsoft's: "
          + (", ".join(n for n in libraries if n in MICROSOFT) or "none"))
    out = args.out.resolve() / (name + ".exe")
    print(f"{out}: {out.stat().st_size / (1 << 20):.1f} MB")
    return 0


if __name__ == "__main__":
    sys.exit(main())
