#!/usr/bin/env python3
"""What the installer's packages start (packaging/): the Windows program and the AppImage.

    (no arguments)                  the installer's windows (tools/install_gui.py)
    SOURCE FOLDER [options]         the installer on the command line (tools/install.py: its options)
    --licenses                      what the package carries of others, and their licences (tools/licences.py)
    SCRIPT.py [arguments]           runs a Python script

The last is how the Windows package builds the port without a Python installed: the package's one program is the
Python that the build's steps are run by (tools/configure.py writes `sys.executable SCRIPT.py ...` into the
build's commands, and here that is this program).
"""
import os
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))


def streams() -> None:
    """A program without a console has no sys.stdout: give it what it was started with (a build step's output is
    read through a pipe), or nothing to write to."""
    for name, number in (("stdout", 1), ("stderr", 2)):
        if getattr(sys, name) is None:
            try:
                os.fstat(number)   # (what a windowed program is started with may be no file at all)
                stream = open(number, "w", encoding="utf-8", errors="replace", closefd=False)
            except OSError:
                stream = open(os.devnull, "w")
            setattr(sys, name, stream)
        else:   # (a path may have letters the console's code page has not)
            getattr(sys, name).reconfigure(errors="replace")
    if sys.stdin is None:
        sys.stdin = open(os.devnull)


def quietly(job) -> int:
    """job's exit code. What goes wrong is written out and makes the code 1: never a message box, which a program
    without a console would put up (for each failed step of a build)."""
    try:
        return job() or 0
    except SystemExit as e:
        if e.code is None or isinstance(e.code, int):
            return e.code or 0
        print(e.code, file=sys.stderr, flush=True)
    except BaseException:
        import traceback
        traceback.print_exc()
        sys.stderr.flush()
    return 1


def main() -> int:
    arguments = sys.argv[1:]
    if arguments and arguments[0].lower().endswith(".py"):
        import runpy
        streams()
        script = Path(arguments[0]).resolve()
        sys.argv = [str(script), *arguments[1:]]
        sys.path.insert(0, str(script.parent))
        return quietly(lambda: runpy.run_path(str(script), run_name="__main__") and 0)
    if arguments:
        if os.name == "nt" and sys.stdout is None:   # (started from a console: write to it)
            import ctypes
            if ctypes.windll.kernel32.AttachConsole(-1):
                sys.stdout = sys.stderr = open("CONOUT$", "w", encoding="utf-8", errors="replace")
        streams()
        import install
        return quietly(install.main)
    import install_gui
    return install_gui.main()


if __name__ == "__main__":
    sys.exit(main())
