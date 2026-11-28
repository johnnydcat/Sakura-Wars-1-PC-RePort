#!/usr/bin/env python3
"""The installer's English step (tools/install.py's --english-* options, tools/install_gui.py's English page).

It puts the English resources into a game folder: the folder `ENGLISH` that the port reads with English on. They
are made here, on the player's computer, from the player's own files; the installer brings none of them:

- the text: tools/english.py, from the game's own files and the Saturn version's discs (the Japanese ones and the
  fan translation's), with the player's own translation files (--extra) and string lists (--strings) if given;
- the movies' subtitles: the .srt files of a folder, copied to ENGLISH\\MOVIE;
- redrawn pictures: a work folder that tools/spr.py decode wrote, with the player's PNGs, built into ENGLISH
  (tools/spr.py build: only the pictures whose PNG was changed);
- if asked, `language = english` in SAVE\\port.ini, so that the game starts in English (the file's other lines
  stay as they are).

Running it again on a folder that has English already makes the text again. What else is in ENGLISH (pictures,
sounds or subtitles put there by hand) stays, unless a file of the same name replaces it.

Which programs read English: only a port built with the English code (on the english-patch branch) has the
string READS_ENGLISH in it; a port built without it, and the game's own program, have not. reads_english() looks
for it (port/english.cpp reads that file, so a build that can read English always has it).

Standard library only.
"""
import os
import shutil
import struct
import sys
from dataclasses import dataclass, field
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import portbuild  # noqa: E402

TOOLS = portbuild.ROOT / "tools"   # (a package has the source in its src folder: the scripts are run from there)
AVAILABLE = (TOOLS / "english.py").is_file()
READS_ENGLISH = b"ENGLISH\\STRINGS.TXT"           # in a port that can read English (port/english.cpp)
THE_PORT = "SW1PortInput".encode("utf-16-le")     # in every build of the port (its test input's message)
SETTINGS = Path("SAVE") / "port.ini"
LANGUAGE_LINE = "language = english"


class EnglishError(Exception):
    pass


@dataclass
class Choice:
    """What the player gave for the English: the two sets of Saturn discs (each a folder with disc images, or one
    image), and, if any, translation files, string lists, a folder of subtitles, a folder of redrawn pictures."""
    japanese: Path | None
    translated: Path | None
    extra: list = field(default_factory=list)
    strings: list = field(default_factory=list)
    subtitles: Path | None = None
    pictures: Path | None = None
    start: bool = False


def split_files(text: str) -> list[Path]:
    """Several files typed in one box, separated by ; (a box's text may hold quotes around a name)."""
    return [Path(part.strip().strip('"')) for part in text.split(";") if part.strip().strip('"')]


# ---- which program a folder has

def contains(path: Path, marker: bytes) -> bool:
    try:
        return marker in path.read_bytes()
    except OSError:
        return False


def is_port(program: Path) -> bool:
    return contains(program, THE_PORT)


def reads_english(program: Path) -> bool:
    return contains(program, READS_ENGLISH)


# ---- what can be checked before anything is written

def check_discs(path: Path | None, translated: bool) -> str:
    """What the folder (or image) holds of the Saturn discs, in a few words; an EnglishError if it isn't the discs
    asked for. The Japanese discs' message tables have 16-bit numbers, the translation's 32-bit ones: the first two
    bytes of a table tell which it is."""
    from english_lib import find_discs
    what = "translated" if translated else "Japanese"
    if path is None:
        raise EnglishError(f"Name the {what} Saturn discs (a folder with their images, or an image).")
    if not path.exists():
        raise EnglishError(f"The {what} Saturn discs: {path} is not there.")
    try:
        discs = find_discs(str(path))
    except (ValueError, OSError) as e:
        raise EnglishError(f"The {what} Saturn discs: {e}. Give the folder with the discs' images (.iso, or "
                           "Track 01.bin), or an image.") from None
    tables = [name for name in discs.names("SAKURA1") if name.endswith("TBL.BIN")]
    if not tables:
        raise EnglishError(f"The {what} Saturn discs: {path} has disc images, but none is of Sakura Wars "
                           "(no SAKURA1 folder with message tables in them).")
    try:
        head = discs.read(tables[0])[:2]
    except (OSError, ValueError) as e:
        raise EnglishError(f"The {what} Saturn discs: {tables[0]} can't be read: {e}") from None
    is_translated = len(head) == 2 and struct.unpack(">H", head)[0] == 0
    if is_translated != translated:
        raise EnglishError(f"{path} has the {'translated' if is_translated else 'Japanese'} discs, not the {what} "
                           "ones. Are the two the wrong way round?")
    count = len(discs.isos)
    return f"{count} disc image{'s' if count != 1 else ''}, {len(tables)} scenes"


def check_files(paths: list[Path], what: str) -> list[str]:
    """A line for each file of the list that is not there or can't be read as text (UTF-8)."""
    problems = []
    for path in paths:
        if not path.is_file():
            problems.append(f"{what}: {path} is not there." if not path.exists() else f"{what}: {path} is not a file.")
            continue
        try:
            path.read_text(encoding="utf-8-sig")
        except (OSError, UnicodeDecodeError) as e:
            problems.append(f"{what}: {path} can't be read as text (UTF-8): {e}")
    return problems


def subtitle_files(folder: Path) -> list[Path]:
    try:
        return sorted(p for p in folder.iterdir() if p.is_file() and p.suffix.lower() == ".srt")
    except OSError:
        return []


def sidecars(folder: Path) -> list[Path]:
    """The sidecars tools/spr.py decode wrote under the folder (the .json files that start as one does)."""
    found = []
    for path in sorted(folder.rglob("*.json")):
        try:
            with open(path, "rb") as f:
                head = f.read(200)
        except OSError:
            continue
        if b'"sw1-spr-1"' in head:
            found.append(path)
    return found


def check(choice: Choice) -> tuple[list[str], list[str]]:
    """Everything that can be checked quickly: (what is wrong, what was found). The discs are opened and read."""
    problems, found = [], []
    for path, translated in ((choice.japanese, False), (choice.translated, True)):
        try:
            found.append(("Translated" if translated else "Japanese") + f" discs: {check_discs(path, translated)}")
        except EnglishError as e:
            problems.append(str(e))
    if choice.japanese and choice.translated and choice.japanese.exists() and choice.translated.exists():
        try:
            if choice.japanese.resolve() == choice.translated.resolve():
                problems.append("The Japanese and the translated discs are the same folder: name each set.")
        except OSError:
            pass
    problems += check_files(choice.extra, "Translation file")
    problems += check_files(choice.strings, "Strings file")
    if choice.extra:
        found.append(f"Translation files: {len(choice.extra)}")
    if choice.strings:
        found.append(f"Strings files: {len(choice.strings)}")
    if choice.subtitles is not None:
        if not choice.subtitles.is_dir():
            problems.append(f"Subtitles: {choice.subtitles} is not a folder.")
        elif not subtitle_files(choice.subtitles):
            problems.append(f"Subtitles: {choice.subtitles} has no .srt files.")
        else:
            found.append(f"Subtitles: {len(subtitle_files(choice.subtitles))} .srt files")
    if choice.pictures is not None:
        if not choice.pictures.is_dir():
            problems.append(f"Pictures: {choice.pictures} is not a folder.")
        elif not sidecars(choice.pictures):
            problems.append(f"Pictures: {choice.pictures} has no sidecars (the .json files tools/spr.py decode "
                            "writes beside each PNG). Give the folder that decode wrote.")
        else:
            found.append(f"Pictures: {len(sidecars(choice.pictures))} pictures with their sidecars")
    return problems, found


# ---- making it

def run_script(script: str, arguments: list, cwd: Path, ui, log, on_line=None) -> tuple[int, list[str]]:
    """Runs one of the tools with the Python the installer runs with (in a package: the package's own program,
    which runs a script it is given: tools/package_main.py)."""
    env = portbuild.environment(None)
    env["PYTHONDONTWRITEBYTECODE"] = "1"
    env["PYTHONIOENCODING"] = "utf-8"
    env["PYTHONUTF8"] = "1"
    return portbuild.run([portbuild.interpreter(), TOOLS / script, *arguments], cwd, env, ui, log, on_line)


def make_text(dest: Path, choice: Choice, ui, log) -> None:
    arguments = ["--pc", dest, "--saturn-jp", choice.japanese, "--saturn-en", choice.translated,
                 "--out", dest / "ENGLISH", "--progress"]
    for path in choice.extra:
        arguments += ["--extra", path]
    for path in choice.strings:
        arguments += ["--strings", path]

    def line(text):
        if text.startswith("progress "):   # (english.py --progress: how far it is, not shown as a line)
            try:
                done, total = (int(n) for n in text.split()[1:3])
            except ValueError:
                return
            ui.progress(done, total, "steps")
            return
        ui.say(text)
    ui.phase("Making the English text (tools/english.py)")
    code, last = run_script("english.py", arguments, dest, ui, log, line)
    if code:
        raise EnglishError("tools/english.py stopped: " + (last[-1] if last else f"exit code {code}"))


def copy_subtitles(dest: Path, folder: Path, ui) -> None:
    files = subtitle_files(folder)
    if not files:
        raise EnglishError(f"{folder} has no .srt files")
    movies = {p.stem.upper() for p in (dest / "MOVIE").glob("*")} if (dest / "MOVIE").is_dir() else set()
    out = dest / "ENGLISH" / "MOVIE"
    out.mkdir(parents=True, exist_ok=True)
    for path in files:
        shutil.copyfile(path, out / path.name)
    ui.say(f"Subtitles: {len(files)} files copied to {out}")
    alone = [p.name for p in files if p.stem.upper() not in movies]
    if movies and alone:
        ui.say(f"  {len(alone)} have no movie of their name in {dest / 'MOVIE'} and are not shown: "
               + ", ".join(alone[:6]) + (" ..." if len(alone) > 6 else ""))


def build_pictures(dest: Path, folder: Path, ui, log) -> None:
    ui.phase("Building the redrawn pictures (tools/spr.py build)")
    code, last = run_script("spr.py", ["build", folder, dest / "ENGLISH"], dest, ui, log)
    if code:
        raise EnglishError("some could not be built (the log names each, and why); the others were built"
                           if last and "NOT built" in last[-1] else
                           "tools/spr.py stopped: " + (last[-1] if last else f"exit code {code}"))


def set_language(dest: Path, ui) -> None:
    """`language = english` in SAVE\\port.ini: the line there is changed, or one is added; the others stay."""
    path = dest / SETTINGS
    try:
        data = path.read_bytes().decode("latin-1")
    except FileNotFoundError:
        data = ""
    lines = data.splitlines(keepends=True)
    done = False
    for n, raw in enumerate(lines):
        body = raw.rstrip("\r\n")
        setting = body.split(";")[0].split("#")[0]
        if "=" in setting and setting.split("=", 1)[0].strip().lower() == "language":
            comment = body[len(setting):]   # (a comment after the value stays)
            lines[n] = LANGUAGE_LINE + (" " + comment.lstrip() if comment else "") + raw[len(body):]
            done = True
    if not done:
        newline = "\r\n" if "\r\n" in data else "\n"
        if lines and not lines[-1].endswith(("\n", "\r")):
            lines[-1] += newline
        lines.append(LANGUAGE_LINE + newline)
    path.parent.mkdir(parents=True, exist_ok=True)
    beside = path.with_name(path.name + ".tmp")
    beside.write_bytes("".join(lines).encode("latin-1"))
    os.replace(beside, path)
    ui.say(f"Wrote {LANGUAGE_LINE} into {path}: the game starts in English")


def make(dest: Path, choice: Choice, ui) -> list[str]:
    """Puts the English into the game's folder dest: what could not be done, a line each (nothing: all done).
    A part that fails doesn't stop the others; the game's own files and program are never touched."""
    failed = []
    work = portbuild.work_dir()
    work.mkdir(parents=True, exist_ok=True)
    with open(work / "english.log", "a", encoding="utf-8", errors="replace") as log:
        parts = [("The English text", lambda: make_text(dest, choice, ui, log))]
        if choice.subtitles is not None:
            parts.append(("The subtitles", lambda: copy_subtitles(dest, choice.subtitles, ui)))
        if choice.pictures is not None:
            parts.append(("The pictures", lambda: build_pictures(dest, choice.pictures, ui, log)))
        if choice.start:
            parts.append(("The language setting", lambda: set_language(dest, ui)))
        for what, part in parts:
            try:
                part()
            except (EnglishError, portbuild.BuildError) as e:
                failed.append(f"{what}: {e}")
            except OSError as e:
                failed.append(f"{what}: {e.filename or ''} {e.strerror or e}".replace("  ", " "))
            if failed and failed[-1].startswith(what):
                ui.say(f"NOT done: {failed[-1]}")
    return failed
