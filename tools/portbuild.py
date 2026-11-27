#!/usr/bin/env python3
"""Build the port's program on this computer, for the installer (tools/install.py --build, and the windows).

The port's ADVcore.exe is compiled from the game's decompiled code and carries the game's icon: it is not
something to hand out. So the packages of the installer (packaging/) carry no program of the game, but this
repository's source and a compiler, and the program is built where it is installed, from the player's own original
ADVcore.exe. What that takes:

- the compiler: LLVM's clang-cl, lld-link and llvm-rc, and ninja. A package brings them (its `toolchain` folder,
  or `toolchain.zip`, unpacked into the work folder once); from a checkout they are looked for on the PATH.
- Microsoft's part: the headers and libraries of Visual C++'s runtime and of the Windows SDK, for x86. They are
  Microsoft's and are in no package: xwin (https://github.com/Jake-Shadle/xwin, which a package brings as well)
  downloads them from Microsoft's servers, about 350 MB, once the player has accepted Microsoft's licence for them
  (LICENCE_URL). Nothing accepts it for the player: fetch_sdk() refuses without `accepted`, which the windows set
  from a box the player ticks and install.py from --accept-ms-license. A folder that has them already (xwin's
  layout) can be named instead, and nothing is downloaded.
- the source: copied from ROOT to the work folder and built there (tools/configure.py --toolchain clang, ninja), so
  a package's read-only source, or a checkout's own build, is left alone.

Everything goes into one work folder (work_dir(): %LOCALAPPDATA%\\SW1Port, or ~/.cache/sw1port; SW1PORT_WORK names
another): toolchain-*/ (a package's compiler, unpacked), sdk/ (Microsoft's files), xwin-cache/ (what is downloaded,
until it is complete: a download that stops is started again, up to four times, and what arrived whole is
kept), src/ (the source and its build), build.log.
It can be deleted at any time; what is missing is fetched and built again.

Standard library only.
"""
import hashlib
import json
import os
import re
import shutil
import subprocess
import sys
import threading
import time
import zipfile
from pathlib import Path

FROZEN = getattr(sys, "frozen", False)   # (inside the Windows package's one program)
# the repository's files; a package has them in `src`, beside package.json and its toolchain
ROOT = Path(sys._MEIPASS) / "src" if FROZEN else Path(__file__).resolve().parent.parent
BASE = ROOT.parent
EXE = ".exe" if os.name == "nt" else ""
SOURCE = ("game", "port", "compat", "config", "tools", "third_party")   # what a build reads of ROOT
COMPILER = ("clang-cl", "lld-link", "llvm-rc", "ninja")
LICENCE_URL = "https://go.microsoft.com/fwlink/?LinkId=2086102"   # (the one xwin asks about)
LICENCE_NAME = "Microsoft Software License Terms (Visual Studio Build Tools and Windows SDK)"
SDK_INCLUDE = ("crt/include", "sdk/include/ucrt", "sdk/include/shared", "sdk/include/um")
SDK_LIB = ("crt/lib/x86", "sdk/lib/ucrt/x86", "sdk/lib/um/x86")
SDK_PROBES = ("crt/include/vcruntime.h", "sdk/include/ucrt/stdio.h", "sdk/include/um/windows.h",
              "sdk/include/shared/winerror.h", "crt/lib/x86/libcmt.lib", "sdk/lib/ucrt/x86/libucrt.lib",
              "sdk/lib/um/x86/kernel32.lib")
SDK_DOWNLOAD = 345 << 20   # about what xwin downloads for x86
SDK_ROOM = 1500 << 20      # the room it takes while it unpacks (800 MB stay)
BUILD_ROOM = 300 << 20
ORIGINAL_SHA256 = "2a5c088ed987b0fbddaeef54de2c0cca1beb8cbd5922dbe9d5fe5ba07dddd1d9"
ESCAPES = re.compile(r"\x1b\[[0-9;?]*[A-Za-z]")
STEP = re.compile(r"\[(\d+)/(\d+)\]")


class BuildError(Exception):
    pass


class Stopped(BaseException):
    """The player stopped it."""


def package() -> dict | None:
    """What packaging/ wrote about the package this runs from; None in a checkout."""
    try:
        info = json.loads((BASE / "package.json").read_text(encoding="utf-8"))
    except (OSError, ValueError):
        return None
    return info if isinstance(info, dict) and "sw1port" in info else None


def work_dir() -> Path:
    if os.environ.get("SW1PORT_WORK"):
        return Path(os.environ["SW1PORT_WORK"]).resolve() / "sw1port"   # (a folder of its own: it is deleted whole)
    if os.name == "nt":
        return Path(os.environ.get("LOCALAPPDATA") or Path.home() / "AppData" / "Local") / "SW1Port"
    return Path(os.environ.get("XDG_CACHE_HOME") or Path.home() / ".cache") / "sw1port"


def folder_size(folder: Path) -> int:
    total = 0
    for at, _, files in os.walk(folder):
        for name in files:
            try:
                total += os.lstat(os.path.join(at, name)).st_size
            except OSError:
                pass
    return total


def room(wanted: int) -> None:
    at = work_dir()
    while not at.exists() and at != at.parent:
        at = at.parent
    free = shutil.disk_usage(at).free
    if free < wanted:
        raise BuildError(f"{at} has {free >> 20} MB free: building takes {wanted >> 20} MB in {work_dir()}")


# ---- the compiler

def bundled() -> Path | None:
    """A package's compiler: its folder, or the archive it is unpacked from."""
    if package() is None:
        return None
    for name in ("toolchain", "toolchain.zip"):
        if (BASE / name).exists():
            return BASE / name
    return None


def on_path() -> dict[str, str | None]:
    return {tool: shutil.which(tool) for tool in (*COMPILER, "xwin")}


def can_build() -> tuple[bool, str]:
    """Whether a compiler is at hand, and a line that says which, or what is missing."""
    info = package()
    if bundled():
        return True, (f"LLVM {info.get('llvm', '?')} (clang-cl, lld-link, llvm-rc), ninja {info.get('ninja', '?')} "
                      f"and xwin {info.get('xwin', '?')}, which this package brings")
    found = on_path()
    missing = [tool for tool in COMPILER if not found[tool]]
    if missing:
        return False, "not installed: " + ", ".join(missing)
    return True, "clang-cl, lld-link, llvm-rc and ninja, as installed here" + (", and xwin" if found["xwin"] else "")


def has_xwin() -> bool:
    return bundled() is not None or on_path()["xwin"] is not None


def toolchain(ui) -> tuple[Path | None, str | None]:
    """The folder with the compiler's programs (None: they are on the PATH) and xwin. A package's compiler is
    unpacked into the work folder first, the AppImage's as well: where an AppImage is mounted changes from run to
    run, and ninja would build again every file that read one of clang's headers from the old place."""
    source = bundled()
    if source is None:
        found = on_path()
        missing = [tool for tool in COMPILER if not found[tool]]
        if missing:
            raise BuildError("there is no compiler here: " + ", ".join(missing) + " not installed (LLVM's clang, "
                             "lld and llvm, and ninja)")
        return None, found["xwin"]
    info = package()
    stamp = f"{info.get('sw1port')} {info.get('llvm')} {source.stat().st_size if source.is_file() else 'folder'}"
    folder = work_dir() / ("toolchain-" + hashlib.sha256(stamp.encode()).hexdigest()[:10])
    if not (folder / "unpacked").exists():
        ui.phase("Unpacking the compiler")
        room(BUILD_ROOM + (500 << 20))
        shutil.rmtree(folder, ignore_errors=True)
        folder.mkdir(parents=True)
        if source.is_dir():
            files = [path for path in source.rglob("*") if path.is_file()]
            total, done = sum(path.stat().st_size for path in files), 0
            for path in files:
                out = folder / path.relative_to(source)
                out.parent.mkdir(parents=True, exist_ok=True)
                shutil.copyfile(path, out)
                done += path.stat().st_size
                ui.progress(done, total)
        else:
            with zipfile.ZipFile(source) as archive:
                members = archive.infolist()
                total, done = sum(m.file_size for m in members), 0
                for member in members:
                    archive.extract(member, folder)
                    done += member.file_size
                    ui.progress(done, total)
        (folder / "unpacked").write_text(stamp, encoding="utf-8")
        for old in work_dir().glob("toolchain-*"):   # (an older package's)
            if old != folder:
                shutil.rmtree(old, ignore_errors=True)
    for tool in (*COMPILER, "xwin"):
        program = folder / "bin" / (tool + EXE)
        if not program.exists():
            raise BuildError(f"the package's compiler is incomplete: no {program}")
        if os.name != "nt":   # (unpacking keeps no permissions)
            program.chmod(0o755)
    return folder / "bin", str(folder / "bin" / ("xwin" + EXE))


def environment(tools: Path | None) -> dict:
    env = dict(os.environ)
    for name in list(env):   # (what a Visual Studio prompt sets, which clang-cl and lld-link would follow)
        if name.upper() in ("INCLUDE", "LIB", "LIBPATH", "EXTERNAL_INCLUDE", "CL", "_CL_", "LINK", "_LINK_", "CCC_OVERRIDE_OPTIONS"):
            del env[name]
    key = next((name for name in env if name.upper() == "PATH"), "PATH")
    if tools is not None:
        env[key] = str(tools) + os.pathsep + env.get(key, "")
    if FROZEN:   # (xwin.exe wants vcruntime140.dll, which a Windows may lack: Python's own, in this program, will do)
        env[key] = env.get(key, "") + os.pathsep + sys._MEIPASS
    return env


def interpreter() -> str:
    """The Python the build's steps run with, under a name that is the same from run to run: an AppImage is
    mounted in another place each time, and ninja builds again whatever a changed command made."""
    if os.name == "nt" or package() is None:
        return sys.executable   # (the Windows package's one program is that Python: tools/package_main.py)
    link = work_dir() / "python3"
    if not link.exists() or os.path.realpath(link) != os.path.realpath(sys.executable):
        link.unlink(missing_ok=True)
        link.symlink_to(sys.executable)
    return str(link)


# ---- running a program, its output passed on line by line

def run(command: list, cwd: Path, env: dict, ui, log, on_line=None) -> tuple[int, list[str]]:
    """Runs command; every line it prints goes to ui.say (or on_line) and the log. The exit code and the last
    lines. Stops it, and what it started, when the player stops the installer."""
    log.write(f"\n$ {' '.join(str(c) for c in command)}\n")
    log.flush()
    options = {"creationflags": 0x08000000} if os.name == "nt" else {"start_new_session": True}   # (no console window)
    try:
        process = subprocess.Popen([str(c) for c in command], cwd=cwd, env=env, stdin=subprocess.DEVNULL,
                                   stdout=subprocess.PIPE, stderr=subprocess.STDOUT, **options)
    except OSError as e:
        raise BuildError(f"{command[0]} can't be started: {e}") from None
    cancel = getattr(ui, "cancel", None)
    ended = threading.Event()

    def kill():
        if os.name == "nt":
            subprocess.run(["taskkill", "/F", "/T", "/PID", str(process.pid)], capture_output=True, creationflags=0x08000000)
        else:
            import signal
            try:
                os.killpg(process.pid, signal.SIGKILL)
            except OSError:
                pass

    def watch():
        while not ended.wait(0.2):
            if cancel is not None and cancel.is_set():
                kill()
                return
    threading.Thread(target=watch, daemon=True).start()
    last = []
    try:
        for raw in process.stdout:
            line = ESCAPES.sub("", raw.decode("utf-8", "replace")).rstrip()
            if not line:
                continue
            log.write(line + "\n")
            last = (last + [line])[-30:]
            (on_line or ui.say)(line)
        code = process.wait()
    except BaseException:
        kill()
        raise
    finally:
        ended.set()
        log.flush()
    if cancel is not None and cancel.is_set():
        raise Stopped
    return code, last


# ---- Microsoft's headers and libraries

def find(folder: Path, relative: str) -> Path | None:
    """folder/relative, whatever the case of its names."""
    at = folder
    for part in relative.split("/"):
        if (at / part).exists():
            at = at / part
            continue
        try:
            at = next(entry for entry in at.iterdir() if entry.name.lower() == part.lower())
        except (OSError, StopIteration):
            return None
    return at


def sdk_lacks(folder: Path) -> list[str]:
    """What folder lacks of Microsoft's headers and libraries, in xwin's layout (none: it will do)."""
    return [name for name in (*SDK_INCLUDE, *SDK_LIB, *SDK_PROBES) if find(folder, name) is None]


def sdk_default() -> Path:
    return work_dir() / "sdk"


SDK_ATTEMPTS = 4   # (xwin started this many times at most, if the connection goes)


def fetch_sdk(xwin: str | None, ui, log, accepted: bool) -> Path:
    """Has xwin download Microsoft's headers and libraries into the work folder; the folder."""
    if not accepted:
        raise BuildError(f"Microsoft's headers and libraries are downloaded only once you have accepted Microsoft's "
                         f"licence for them: {LICENCE_URL}")
    if xwin is None:
        raise BuildError("xwin isn't installed (https://github.com/Jake-Shadle/xwin): it downloads Microsoft's "
                         "headers and libraries. Or name a folder that has them")
    work = work_dir()
    room(SDK_ROOM)
    cache, partial, final = work / "xwin-cache", work / "sdk.partial", sdk_default()
    shutil.rmtree(partial, ignore_errors=True)
    shutil.rmtree(final, ignore_errors=True)
    ui.phase("Downloading and unpacking Microsoft's headers and libraries (from Microsoft, with xwin)")
    command = [xwin, "--accept-license", "--arch", "x86", "--cache-dir", cache, "--http-retry", "5", "--timeout", "3600s",
               "splat", "--output", partial]
    if os.name == "nt":
        command.append("--disable-symlinks")   # (they mend the names' case, which Windows doesn't mind)
    ended = threading.Event()

    def measure():   # xwin says nothing of how far it is: what has arrived says it (the unpacking follows)
        while not ended.wait(1.0):
            ui.progress(min(folder_size(cache / "dl"), SDK_DOWNLOAD * 99 // 100), SDK_DOWNLOAD)
    threading.Thread(target=measure, daemon=True).start()
    # A connection lost for a while makes xwin stop: it is started again, a few times, a little later each time.
    # What has arrived whole is kept in its cache and not fetched again (a package cut off midway is).
    try:
        for attempt in range(SDK_ATTEMPTS):
            if attempt:
                wait = 20 * attempt
                ui.say(f"The download stopped (is the connection there?). Trying again in {wait} seconds: what "
                       f"has arrived is kept ({attempt + 1} of {SDK_ATTEMPTS}).")
                cancel = getattr(ui, "cancel", None)   # (a press of Cancel ends the wait at once)
                if cancel.wait(wait) if cancel is not None else time.sleep(wait):
                    raise Stopped
                shutil.rmtree(partial, ignore_errors=True)
            code, last = run(command, work, environment(None), ui, log)
            if not code and not sdk_lacks(partial):
                break
    finally:
        ended.set()
    if code or sdk_lacks(partial):
        raise BuildError("Microsoft's headers and libraries could not be downloaded (is there a connection?). What "
                         "has arrived is kept: installing again goes on from there.\n" + "\n".join(last[-6:]))
    ui.progress(SDK_DOWNLOAD, SDK_DOWNLOAD)
    partial.rename(final)
    shutil.rmtree(cache, ignore_errors=True)
    ui.say(f"Microsoft's headers and libraries are in {final}")
    return final


# ---- the build

def same(a: Path, b: Path) -> bool:
    try:
        return a.stat().st_size == b.stat().st_size and a.read_bytes() == b.read_bytes()
    except OSError:
        return False


def sync_source(dest: Path) -> None:
    """The source into the work folder: what differs is written, what is gone from ROOT is removed; the build's own
    files (build/, build.ninja) stay."""
    for top in SOURCE:
        wanted = set()
        for path in (ROOT / top).rglob("*"):
            if path.is_file() and "__pycache__" not in path.parts:
                relative = path.relative_to(ROOT)
                wanted.add(relative)
                out = dest / relative
                if not same(path, out):
                    out.parent.mkdir(parents=True, exist_ok=True)
                    shutil.copyfile(path, out)
        if (dest / top).is_dir():
            for path in list((dest / top).rglob("*")):
                if path.is_file() and "__pycache__" not in path.parts and path.relative_to(dest) not in wanted:
                    path.unlink()


def check(accepted: bool = False, sdk: Path | None = None) -> None:
    """Stops (a BuildError) if a build can't begin: no compiler, sdk not a folder with Microsoft's headers and
    libraries, or none at all and Microsoft's licence not accepted. It is quick, and build() does it first: a
    caller that has other things to check does this with them, before the minutes a build takes."""
    able, why = can_build()
    if not able:
        raise BuildError(f"there is no compiler here: {why} (LLVM's clang, lld and llvm, and ninja)")
    if sdk is not None:
        if sdk_lacks(sdk):
            raise BuildError(f"{sdk} doesn't have Microsoft's headers and libraries as xwin lays them out: no "
                             + ", ".join(sdk_lacks(sdk)[:4]))
    elif sdk_lacks(sdk_default()):
        if not accepted:
            raise BuildError(f"Microsoft's headers and libraries are downloaded only once you have accepted Microsoft's "
                             f"licence for them: {LICENCE_URL}")
        if not has_xwin():
            raise BuildError("xwin isn't installed (https://github.com/Jake-Shadle/xwin): it downloads Microsoft's "
                             "headers and libraries. Or name a folder that has them")


def build(original: bytes, ui, accepted: bool = False, sdk: Path | None = None) -> Path:
    """Builds the port's program from the source in ROOT and the player's original program (its bytes); the
    program built. sdk: a folder with Microsoft's headers and libraries; without one they are the work folder's,
    downloaded first if they aren't there (accepted: the player has accepted Microsoft's licence)."""
    if hashlib.sha256(original).hexdigest() != ORIGINAL_SHA256:
        raise BuildError("the port is built from the unprotected ADVcore.exe, and this is not it")
    check(accepted, sdk)   # (said before anything is unpacked)
    work = work_dir()
    try:
        work.mkdir(parents=True, exist_ok=True)
        log = open(work / "build.log", "a", encoding="utf-8", errors="replace")
    except OSError as e:
        raise BuildError(f"the work folder {work} can't be written: {e.strerror}") from None
    with log:
        log.write(f"\n==== {time.strftime('%Y-%m-%d %H:%M:%S')} {package() or 'a checkout'}\n")
        tools, xwin = toolchain(ui)
        if sdk is None:
            sdk = sdk_default() if not sdk_lacks(sdk_default()) else fetch_sdk(xwin, ui, log, accepted)
        room(BUILD_ROOM)
        ui.phase("Building the port's program")
        src = work / "src"
        sync_source(src)
        orig = work / "orig" / "ADVcore.exe"
        if not orig.exists() or orig.read_bytes() != original:
            orig.parent.mkdir(parents=True, exist_ok=True)
            orig.write_bytes(original)
        env = environment(tools)
        built = src / "build" / "bin" / "ADVcore.exe"
        built.unlink(missing_ok=True)   # (so that what is there afterwards is what this run made)
        configure = [interpreter(), src / "tools" / "configure.py", "--orig", orig, "--toolchain", "clang"]
        for name in SDK_INCLUDE:
            configure += ["--winsdk-include", find(sdk, name)]
        for name in SDK_LIB:
            configure += ["--winsdk-lib", find(sdk, name)]
        code, last = run(configure, src, env, ui, log)
        if code:
            raise BuildError("the build could not be set up:\n" + "\n".join(last[-8:]))

        def line(text):
            step = STEP.match(text)
            if step:
                ui.progress(int(step[1]), int(step[2]), "steps")
            ui.say(text)
        # (by its path: Windows looks a program up on this program's PATH, not on the one it is given)
        ninja = shutil.which("ninja", path=next(value for name, value in env.items() if name.upper() == "PATH"))
        code, last = run([ninja or "ninja"], src, env, ui, log, line)
        if code or not built.exists():
            raise BuildError(f"the build failed (the whole of it is in {work / 'build.log'}):\n" + "\n".join(last[-12:]))
        ui.say(f"Built {built} ({built.stat().st_size:,} bytes)")
        return built
