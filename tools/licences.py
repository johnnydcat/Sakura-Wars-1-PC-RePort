#!/usr/bin/env python3
"""What the installer's package carries of others, and on what terms: for the window's Licenses button and for
`--licenses` on the command line.

    python tools/licences.py        (the same as `tools/install.py --licenses`)

Nothing is listed by hand here: it is read from the package this runs in. packaging/ puts every licence text in a
`licenses` folder (the package's own, and the compiler's, which in the Windows package is inside toolchain.zip),
one file for each thing carried, named after it; the names shown are made from the files' names. From a checkout
there is no package, and it says so.

One thing has more than a licence text. The Windows package holds Microsoft's Visual C++ runtime library
(vcruntime140.dll), because python.org's Python is built with it and loads it. It is Microsoft's "Distributable
Code", and Python's licence ("Additional Conditions for this Windows binary build") passes Microsoft's terms for
it on: who hands Python on must have those who get it agree to terms that protect Microsoft's code as Microsoft's
own do. So the package says what the file is and that using the package is agreeing to those terms, and quotes the
conditions from the copy of Python's licence it carries. The file is looked for in the running package too: a
package without it (the AppImage) says nothing of Microsoft.

Standard library only.
"""
import io
import re
import sys
import textwrap
import zipfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import portbuild  # noqa: E402

MS_HEADING = "Additional Conditions for this Windows binary build"
MS_TITLE = "Microsoft's runtime library"
MS_LIST ="https://learn.microsoft.com/visualstudio/releases/2022/redistribution"
# what a licence file's name has besides the name of the thing it is for
ENDING = re.compile(r"(?i)\.(txt|terms|md)$")
NOT_THE_NAME = re.compile(r"(?i)[-._]*(licen[sc]e|copying)[-._]*")
RULE = re.compile(r"^[-=]{20,}\s*$")
ASCII = {"\u00a9": "(c)", "\u2018": "'", "\u2019": "'", "\u201c": '"', "\u201d": '"', "\u2013": "-", "\u2014": "-",
         "\u00a0": " ", "\ufeff": ""}


def named(file: str, info: dict) -> str:
    """The thing a licence file is for, from the file's name ("LLVM-LICENSE.TXT": LLVM), with the version the
    package gives for it, if it gives one."""
    name = " ".join(NOT_THE_NAME.sub(" ", ENDING.sub("", file)).split()) or file
    if name.lower() == "python":
        return f"Python {sys.version.split()[0]}"
    version = info.get(name.split()[0].lower())
    return f"{name.split()[0]} {version} {' '.join(name.split()[1:])}".strip() if isinstance(version, str) else name


def decode(data: bytes) -> str:
    try:
        text = data.decode("utf-8")
    except UnicodeDecodeError:
        text = data.decode("latin-1")
    return text.replace("\r\n", "\n")


def carried() -> list[tuple[str, str, str]]:
    """The licence texts in the package this runs from: (what it is for, where the text is, the text). None in a
    checkout."""
    info = portbuild.package()
    if info is None:
        return []
    found = []
    for folder in (portbuild.BASE / "licenses", portbuild.BASE / "toolchain" / "licenses"):
        if folder.is_dir():
            for path in sorted(folder.iterdir(), key=lambda p: p.name.lower()):
                if path.is_file():
                    found.append((named(path.name, info), str(path.relative_to(portbuild.BASE).as_posix()),
                                  decode(path.read_bytes())))
    archive = portbuild.BASE / "toolchain.zip"
    if archive.is_file():
        with zipfile.ZipFile(archive) as packed:
            for member in sorted(packed.namelist(), key=str.lower):
                if member.startswith("licenses/") and not member.endswith("/"):
                    found.append((named(member.rsplit("/", 1)[-1], info), f"toolchain.zip: {member}",
                                  decode(packed.read(member))))
    return found


def own() -> list[tuple[str, str, str]]:
    """The licences of the source itself (the port's, and the decompilation's): the same three things."""
    found = []
    for relative, what in (("LICENSE", "The port's own work"), ("game/LICENSE", "The decompilation (game/)")):
        path = portbuild.ROOT / relative
        if path.is_file():
            found.append((what, relative, decode(path.read_bytes())))
    return found


def microsoft(texts: list[tuple[str, str, str]]) -> tuple[list[str], str, str] | None:
    """Microsoft's runtime library in the running package: (its files, where Python's licence is, what that
    licence says of them: its section "Additional Conditions for this Windows binary build"). None if the
    package has no such file."""
    if not portbuild.FROZEN:
        return None
    files = sorted(path.name.lower() for path in Path(sys._MEIPASS).glob("vcruntime*.dll"))
    if not files:
        return None
    for _, where, text in texts:
        lines = text.splitlines()
        start = next((n for n, line in enumerate(lines) if line.strip() == MS_HEADING), None)
        if start is not None:
            end = next((n for n in range(start + 2, len(lines)) if RULE.match(lines[n])), len(lines))
            return files, where, "\n".join(lines[start:end]).strip()
    return files, "", ""


def microsoft_text(found: tuple[list[str], str, str]) -> str:
    files, where, conditions = found
    text = (f"Microsoft's Visual C++ runtime library: {', '.join(files)}\n\n"
            "This package holds " + ("this file" if len(files) == 1 else "these files") + " of Microsoft's. "
            "The Python in the package (python.org's Python for Windows) is built with Microsoft's Visual C++ and "
            "loads the library, so it comes with Python. "
            "It is Microsoft's, not Python's and not the port's: Microsoft calls it \"Distributable Code\" and "
            "lets it be passed on with a program under its terms for Visual C++ runtime files. Python's "
            "licence passes those terms on to everyone who gets this Python.\n\n"
            "By using this package you agree to those terms for Microsoft's code in it.\n\n")
    if conditions:
        text += (f"What Python's licence says of it ({where}):\n\n"
                 + "\n".join("    " + line if line else "" for line in conditions.splitlines()) + "\n\n")
    else:
        text += "Python's licence, below, says on what terms.\n\n"
    return text + f"Microsoft's list of these files, and its terms: {MS_LIST}\n"


def sections() -> list[tuple[str, str]]:
    """All of it, as (title, text): an overview first, then Microsoft's part if the package has one, then each
    licence text."""
    info = portbuild.package()
    texts, source = carried(), own()
    ms = microsoft(texts)
    lines = []
    if info is None:
        lines += ["This runs from a checkout of the port's source. Nothing of others is bundled with it: the Python, "
                  "the compiler and the other programs it uses are the ones installed on this computer, each under "
                  "its own licence.", ""]
    else:
        kind = {"windows": "the Windows package", "appimage": "the AppImage"}.get(info.get("package"), "a package")
        lines += [f"Sakura Wars (PC) port: the installer {info.get('sw1port', '')} ({kind})", "",
                  "This package carries programs and libraries of others. Each is under its own licence, and "
                  "every licence's text is in the package:", ""]
        width = max((len(name) for name, _, _ in texts), default=0)
        lines += [f"  {name:<{width}}  {where}" for name, where, _ in texts]
        if not texts:
            lines.append("  (no licence text was found in this package: it is not whole)")
        lines.append("")
        if ms:
            lines += [f"It also holds a runtime library of Microsoft's ({', '.join(ms[0])}), which comes with Python. "
                      "By using this package you agree to Microsoft's terms for it: see \"" + MS_TITLE + "\".", ""]
        else:
            lines += ["It holds nothing of Microsoft's.", ""]
    if source:
        lines += ["The port's source" + (", which the package carries as well:" if info else ":"), ""]
        rows = [(what, where) for what, where, _ in source]
        if (portbuild.ROOT / "third_party" / "pl_mpeg" / "pl_mpeg.h").is_file():
            rows.append(("pl_mpeg (the MPEG-1 decoder)", "third_party/pl_mpeg/pl_mpeg.h: MIT, as the file says"))
        width = max(len(what) for what, _ in rows)
        lines += [f"  {what:<{width}}  {where}" for what, where in rows]
        lines.append("")
    lines += ["Not here, and in no package: the game, which is SEGA's and comes from your own copy; and Microsoft's "
              "headers and libraries, which a build downloads from Microsoft once you have accepted Microsoft's "
              f"licence for them ({portbuild.LICENCE_URL})."]
    result = [("Overview", "\n".join(lines) + "\n")]
    if ms:
        result.append((MS_TITLE, microsoft_text(ms)))
    result += [(name, f"{name}\n({where})\n\n{text.strip()}\n") for name, where, text in texts]
    result += [(what, f"{what}\n({where})\n\n{text.strip()}\n") for what, where, text in source]
    return result


def plain(text: str) -> str:
    """text in ASCII, for the window: the AppImage's Tk draws no letter its one font lacks."""
    for letter, ascii_letter in ASCII.items():
        text = text.replace(letter, ascii_letter)
    return text.encode("ascii", "replace").decode("ascii")


def report() -> str:
    """All of it as one text, for the command line (the window folds its own lines; here the long ones of the
    first parts, which are written as paragraphs, are folded)."""
    out = io.StringIO()
    for number, (title, text) in enumerate(sections()):
        if number:
            out.write("\n" + "=" * 100 + "\n")
        if title in ("Overview", MS_TITLE):
            text = "\n".join(textwrap.fill(line, 100) if len(line) > 100 and not line.startswith(" ") else line
                             for line in text.split("\n"))
        out.write(text)
    return out.getvalue()


if __name__ == "__main__":
    sys.stdout.reconfigure(errors="replace")
    print(report(), end="")
