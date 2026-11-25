#!/usr/bin/env python3
"""A resource script in Shift-JIS (code page 932) written out in UTF-8, for llvm-rc, which reads only that.

    python tools/rcutf8.py IN.rc OUT.rc

The compiled resources are the same either way: their strings are UTF-16. Standard library only.
"""
import sys
from pathlib import Path


def main() -> int:
    text = Path(sys.argv[1]).read_bytes().decode("cp932")
    Path(sys.argv[2]).parent.mkdir(parents=True, exist_ok=True)
    Path(sys.argv[2]).write_bytes(text.replace("#pragma code_page(932)", "#pragma code_page(65001)").encode("utf-8"))
    return 0


if __name__ == "__main__":
    sys.exit(main())
