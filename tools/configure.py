#!/usr/bin/env python3
"""Set the build up: finds the compiler, checks your copy of the original program, writes build.ninja.

    python tools/configure.py --orig PATH/TO/ADVcore.exe [--opt od|o1|o2] [--vs PATH/TO/VisualStudio]
    python tools/configure.py --orig PATH/TO/ADVcore.exe --toolchain clang --winsdk-include DIR ... --winsdk-lib DIR ...

Then `ninja` builds build/bin/ADVcore.exe. --orig is your copy of the original program (the unprotected
ADVcore.exe, SHA-256 2a5c088e...): only its icon is taken from it. --opt is how hard the compiler optimises the
game's code (o2 the default; od: not at all. The decompiled code leans on things today's optimiser doesn't keep:
tools/void_check.py finds them, and they are marked in the game's source).
Needs Visual Studio 2017 or newer with the C++ x86 tools and a Windows SDK, Python 3.10+ and ninja.

--toolchain clang (the default where there is no Windows) builds the same Windows program with clang-cl, lld-link
and llvm-rc instead, on Linux for one. It needs the headers and libraries of Visual C++'s runtime and of the
Windows SDK, for x86: give each folder of headers with --winsdk-include (the compiler's include, the SDK's ucrt,
shared and um) and each folder of libraries with --winsdk-lib (the compiler's lib/x86, the SDK's ucrt/x86 and
um/x86). They can be a Windows installation's own folders, or what a tool such as xwin fetches from Microsoft.
tools/clangcc.py compiles the game's files, mending what clang-cl refuses of Visual C++'s C++ in a copy, and,
optimised, naming the game's data so that clang's optimiser can't reason from the sizes the source gives it.
Standard library only.
"""
import argparse
import hashlib
import json
import os
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SHA256 = "2a5c088ed987b0fbddaeef54de2c0cca1beb8cbd5922dbe9d5fe5ba07dddd1d9"

# game sources clang compiles optimised whatever --opt says (with --opt od, that is), and why
CLANG_OPTIMISED = {
    "text_00405390.cpp": "its screen-fade loop is assembly that uses every register: unoptimised, clang keeps some "
                         "for itself and has none left for it (\"inline assembly requires more registers than available\")",
}
# game sources the port replaces with a file of its own (port/), and why
REPLACED = {
    "text_00415AD0.cpp": "the movie player's DirectShow renderer, built on base classes no current SDK has: port/movie.cpp",
}
CHARSET = ["/source-charset:.932", "/execution-charset:.932"]   # (cl; clang-cl reads bytes as they are)
# (/X: only the headers named with --winsdk-include, not those of a Visual Studio that happens to be installed)
CLANG = ["--target=i686-pc-windows-msvc", "-fms-compatibility-version=19.28", "/X"]
COMMON = ["/nologo", "/c", "/MT", "/Z7", "/Gy", "/Gw", "/EHsc", "/arch:IA32", "/Oy-", "/GS-",
          "/D_CRT_SECURE_NO_WARNINGS", "/D_CRT_NONSTDC_NO_WARNINGS", "/DWIN32", "/D_WINDOWS", "/D_MBCS",
          "/D_WIN32_WINNT=0x0601"]
# the game's source is Visual C++ 6's C++: loop variables live on after the loop, wchar_t is unsigned short
GAME = ["/W0", "/permissive", "/Zc:forScope-", "/Zc:wchar_t-", "/Icompat", "/Igame/include", "/FIport_pre.h"]
PORT = ["/W3", "/Iport"]
OPT = {"od": ["/Od"], "o1": ["/O1", "/Ob0"], "o2": ["/O2", "/Ob0"]}
LIBS = ["kernel32.lib", "user32.lib", "gdi32.lib", "advapi32.lib", "ole32.lib", "oleaut32.lib", "shell32.lib", "dxguid.lib", "winmm.lib", "msacm32.lib", "strmiids.lib", "uuid.lib",
        "legacy_stdio_definitions.lib"]
LINK = ["/nologo", "/SUBSYSTEM:WINDOWS", "/MACHINE:X86", "/OPT:NOREF", "/OPT:NOICF", "/INCREMENTAL:NO",
        "/SAFESEH:NO", "/DEBUG", "/BASE:0x400000", "/FIXED", "/DYNAMICBASE:NO", "/LARGEADDRESSAWARE:NO"]


def find_vs(given: str | None) -> Path:
    if given:
        return Path(given)
    where = Path(os.environ.get("ProgramFiles(x86)", r"C:\Program Files (x86)")) / "Microsoft Visual Studio" / "Installer" / "vswhere.exe"
    if not where.exists():
        sys.exit("configure.py: Visual Studio isn't installed (no vswhere.exe); give --vs")
    out = subprocess.run([str(where), "-latest", "-products", "*", "-requires",
                          "Microsoft.VisualStudio.Component.VC.Tools.x86.x64", "-property", "installationPath"],
                         capture_output=True, text=True).stdout.strip()
    if not out:
        sys.exit("configure.py: no Visual Studio with the C++ tools found; give --vs")
    return Path(out.splitlines()[0])


def vs_env(vs: Path) -> dict:
    bat = vs / "VC" / "Auxiliary" / "Build" / "vcvarsall.bat"
    r = subprocess.run(f'"{bat}" x86 >nul 2>&1 && set', shell=True, capture_output=True, text=True)
    env = dict(line.split("=", 1) for line in r.stdout.splitlines() if "=" in line)
    if "INCLUDE" not in env:
        sys.exit(f"configure.py: {bat} set no compiler environment up")
    return env


def esc(path) -> str:
    return str(path).replace("\\", "/").replace(" ", "$ ").replace(":", "$:")


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("--orig", required=True)
    parser.add_argument("--opt", choices=sorted(OPT))
    parser.add_argument("--vs")
    parser.add_argument("--toolchain", choices=("msvc", "clang"), default="msvc" if os.name == "nt" else "clang")
    parser.add_argument("--winsdk-include", action="append", default=[], metavar="DIR")
    parser.add_argument("--winsdk-lib", action="append", default=[], metavar="DIR")
    args = parser.parse_args()
    os.chdir(ROOT)
    orig = Path(args.orig).resolve()
    if not orig.is_file():
        sys.exit(f"configure.py: {orig}: no such file")
    digest = hashlib.sha256(orig.read_bytes()).hexdigest()
    if digest != SHA256:
        sys.exit(f"configure.py: {orig} isn't the program this port is made from (SHA-256 {digest[:12]}..., "
                 f"wanted {SHA256[:12]}...): it must be the unprotected ADVcore.exe, 1,388,544 bytes")
    build = ROOT / "build"
    build.mkdir(exist_ok=True)
    clang = args.toolchain == "clang"
    # The game's code reaches from one global into the next (the data keeps the original's layout so that it finds
    # what it found there). clang's optimiser takes each global for an object of its own, of the size its type
    # says, and dropped such code (stores it took for dead: 13 of the 27 battles crashed at their start). So
    # tools/clangcc.py compiles an optimised file in two steps and has its code name the game's data by its place
    # in the original's data instead (the top of that file); with that, o2 is the default for both compilers.
    # Visual C++'s optimiser doesn't reason from a global's size.
    if args.opt is None:
        args.opt = "o2"
    if clang:
        import shutil
        for tool in ("clang-cl", "lld-link", "llvm-rc"):
            if not shutil.which(tool):
                sys.exit(f"configure.py: {tool} isn't installed (LLVM's clang, lld and llvm packages)")
        if not args.winsdk_include or not args.winsdk_lib:
            sys.exit("configure.py: --toolchain clang needs --winsdk-include and --winsdk-lib (see the top of this file)")
        for folder in args.winsdk_include + args.winsdk_lib:
            if not Path(folder).is_dir():
                sys.exit(f"configure.py: {folder}: no such folder")
    else:
        (build / "env.json").write_text(json.dumps(vs_env(find_vs(args.vs))), encoding="utf-8")
    subprocess.run([sys.executable, "tools/icon.py", str(orig), "build/res/advcore.ico"], check=True)

    game = sorted(p for p in (ROOT / "game" / "src").glob("*.cpp") if p.name not in REPLACED)
    port = sorted((ROOT / "port").glob("*.cpp")) + sorted((ROOT / "port").glob("*.c"))
    py = f'"{sys.executable}"'
    again = f' --toolchain {args.toolchain}' + "".join(f' --winsdk-include "{d}"' for d in args.winsdk_include) \
        + "".join(f' --winsdk-lib "{d}"' for d in args.winsdk_lib)
    if clang:
        includes = " ".join(f'-imsvc "{Path(d).resolve()}"' for d in args.winsdk_include)
        libpaths = " ".join(f'"/libpath:{Path(d).resolve()}"' for d in args.winsdk_lib)
        common = " ".join(CLANG + COMMON) + " " + includes
        compile_rules = [
            "rule cc", "  command = clang-cl $common $flags /showIncludes /Fo$out $in",
            "  deps = msvc", "  description = clang-cl $in", "",
            "rule gamecc", "  command = $py tools/clangcc.py $out $in clang-cl $common $flags /showIncludes",
            "  deps = msvc", "  description = clang-cl $in", ""]
        # (llvm-rc reads no Shift-JIS: tools/rcutf8.py writes the script out in UTF-8 first; a step of its own,
        # as ninja on Windows runs a command without a shell to chain two with)
        compile_rules += ["rule rcutf8", "  command = $py tools/rcutf8.py $in $out", "  description = rcutf8 $in", ""]
        rc_rule = ("  command = llvm-rc /C 65001 /I build/res /I game/res "
                   + " ".join(f'/I "{Path(d).resolve()}"' for d in args.winsdk_include) + " /FO $out $in")
        # (/ignore:4099: Microsoft's libraries name debug files of theirs that nobody has, a warning for each)
        link_rule = f"  command = lld-link {' '.join(LINK)} /ignore:4099 {libpaths} /OUT:$out /PDB:build/bin/ADVcore.pdb "
    else:
        common = " ".join(COMMON + CHARSET)
        compile_rules = [
            "rule cc", "  command = $py tools/vsrun.py cl $common $flags /showIncludes /Fo$out $in",
            "  deps = msvc", "  description = cl $in", ""]
        rc_rule = "  command = $py tools/vsrun.py rc /nologo /c932 /Ibuild/res /fo$out $in"
        link_rule = f"  command = $py tools/vsrun.py link {' '.join(LINK)} /OUT:$out /PDB:build/bin/ADVcore.pdb "
    n = [f"# written by tools/configure.py --opt {args.opt}{again}; don't edit",
         "ninja_required_version = 1.7", "builddir = build", f"py = {py}", "msvc_deps_prefix = Note: including file:",
         f"common = {common}",
         # (clang-cl has no /Zc:forScope-: tools/clangcc.py moves the loops' variables out instead)
         f"gameflags = {' '.join([f for f in GAME if not (clang and f == '/Zc:forScope-')] + OPT[args.opt])}",
         f"portflags = {' '.join(PORT)} /O2", "",
         *compile_rules,
         "rule canon",
         "  command = $py tools/canon.py config/symbols.json build/canon @build/objects.rsp --report build/canon.txt",
         "  rspfile = build/objects.rsp", "  rspfile_content = $in_newline", "  restat = 1",
         "  description = canon (one name per game address, the game's data in order)", "",
         "rule rc", rc_rule, "  description = rc $in", "",
         "rule link",
         link_rule + "/MAP:build/ADVcore.map @build/link.rsp",
         "  rspfile = build/link.rsp", f"  rspfile_content = $in_newline {' '.join(LIBS)}",
         "  description = link $out", "",
         "rule configure", f"  command = $py tools/configure.py --orig \"{orig}\" --opt {args.opt}"
         + (f' --vs "{args.vs}"' if args.vs else "") + again, "  generator = 1", "  description = configure", "",
         "build build.ninja: configure | tools/configure.py", ""]
    objs = []
    for src in game:
        obj = f"build/obj/{src.stem}.obj"
        objs.append(obj)
        n += [f"build {obj}: {'gamecc' if clang else 'cc'} game/src/{src.name}"
              + (" | tools/clangcc.py" if clang else ""),
              "  flags = $gameflags" + (" /O2 /Ob0" if clang and src.name in CLANG_OPTIMISED else "")]
    for src in port:
        obj = f"build/obj/port_{src.stem}.obj"
        objs.append(obj)
        n += [f"build {obj}: cc port/{src.name}", "  flags = $portflags"]
    canon = [o.replace("build/obj/", "build/canon/") for o in objs]
    canon.append("build/canon/_layout.obj")
    canon.append("build/canon/_narrow.obj")
    n += ["", f"build {' '.join(canon)}: canon {' '.join(objs)} | tools/canon.py config/symbols.json config/narrow.json",
          *(["build build/res/advcore.utf8.rc: rcutf8 game/res/advcore.rc | tools/rcutf8.py"] if clang else []),
          f"build build/res/advcore.res: rc {'build/res/advcore.utf8.rc' if clang else 'game/res/advcore.rc'} | build/res/advcore.ico",
          f"build build/bin/ADVcore.exe | build/ADVcore.map: link {' '.join(canon)} build/res/advcore.res",
          "default build/bin/ADVcore.exe", ""]
    (ROOT / "build.ninja").write_text("\n".join(n), encoding="utf-8")
    print(f"configured: {len(game)} game files, {len(port)} port files, --opt {args.opt}, {args.toolchain}; now run ninja")
    return 0


if __name__ == "__main__":
    sys.exit(main())
