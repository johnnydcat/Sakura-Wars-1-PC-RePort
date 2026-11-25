#!/bin/sh
# The installer in windows (tools/install_gui.py). Needs Python 3.10 or newer with tkinter (Debian and Ubuntu:
# the package python3-tk).
exec python3 "$(dirname "$0")/tools/install_gui.py" "$@"
