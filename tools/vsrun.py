#!/usr/bin/env python3
"""Run one of Visual Studio's tools (cl, link, rc) in the environment tools/configure.py recorded.

    python tools/vsrun.py TOOL [ARGUMENT ...]

The environment (what vcvarsall.bat x86 sets) is build/env.json, so the build needs no "Native Tools" prompt.
Standard library only.
"""
import json
import shutil
import subprocess
import sys
from pathlib import Path

ENV = Path(__file__).resolve().parent.parent / "build" / "env.json"


def main() -> int:
    if not ENV.exists():
        sys.exit("vsrun.py: build/env.json is missing: run tools/configure.py first")
    env = json.loads(ENV.read_text(encoding="utf-8"))
    tool = shutil.which(sys.argv[1], path=env.get("PATH") or env.get("Path"))
    if tool is None:
        sys.exit(f"vsrun.py: {sys.argv[1]} is not in Visual Studio's environment")
    done = subprocess.run([tool, *sys.argv[2:]], env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    for line in done.stdout.decode("mbcs", "replace").splitlines():
        if "D9035" not in line:  # /Zc:forScope- is deprecated: the game's source needs it
            print(line)
    return done.returncode


if __name__ == "__main__":
    sys.exit(main())
