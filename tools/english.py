#!/usr/bin/env python3
"""Makes the port's English data from your own files: the PC game and the Saturn discs of the fan translation.

    python tools/english.py --pc GAME --saturn-jp DISCS --saturn-en DISCS [--out FOLDER] [--extra FILE ...]
                            [--strings FILE ...] [--report FILE] [--ids FILE] [--accept-changed]

GAME is the PC game's folder (with MACRO, SAKURA2 ...). DISCS is a folder holding the Saturn version's disc images
(the data track of each disc, `Track 01.iso`, looked for in its sub-folders), or one image: --saturn-jp the
Japanese discs, --saturn-en the translated ones. Both are needed: the PC's messages are matched to the Saturn's
by their Japanese text, and the English taken from the translation's message of the same number.

It writes FOLDER (by default GAME\\ENGLISH), which the port reads when started with -english:

    ENGLISH\\MACRO\\SSSSTBL.BIN            a scene's messages (docs/english.md has the format)
    ENGLISH\\SAKURA2\\MACRO\\MnnMES.BIN     a battle's or a minigame's
    ENGLISH\\STRINGS.TXT                  the program's own strings (menus, save screens, the minigames' talk):
                                         a list to fill in. The Saturn translation has text for the cooking
                                         minigame's talk only, which is taken from it. What is filled in is
                                         kept when this is run again; --strings FILE takes English from another
                                         such file.

--extra FILE gives translations of your own, for the lines the translation doesn't have or to replace its (UTF-8):

    @0801 60019
    The first line
    the second line

(a scene and a message number, `?` and `*` allowed in the scene; then the lines, up to the next `@`). Or, for a
line that is in several scenes, by its Japanese text as --report shows it after "PC:" (with its `$$`):

    @= the Japanese line
    The first line
    the second line

which is taken for every message with that text, whatever its scene and number; a `@SCENE NUMBER` entry goes
before it. A line starting with `#` is a note.
--report FILE writes what was matched how, line by line, with the text (keep it out of any repository: it is the
game's text). --ids FILE lists the messages left in Japanese by scene and number, without text, and counts them
by scene. --accept-changed takes the Saturn's English also where the PC's line has a word the Saturn's has not
(a name for a title, one thing for another): without it such a line stays Japanese, for its English would say the
other word.

Standard library only. This program holds none of the game's text or of the translation's.
"""
import argparse
import collections
import difflib
import fnmatch
import os
import struct
import sys
import unicodedata

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from english_lib import (find_discs, parse_pc_table, parse_saturn_en_table, parse_saturn_jp_table)

SKIPPED_SCENES = ("0107", "1008", "1009")   # on the PC only, and not part of the game (debug leftovers)
NEW_LINE = 0x0A0D                           # the Saturn's glyph number for a new line
GLYPH_BYTES = 128                           # a glyph of SSSSKNJ.BIN: 16x16, 4 bits a pixel
UNKNOWN = "〓"                          # stands for a glyph no PC text gave a character for
MARK = b"\x01\x01"                          # starts an English text: the port draws what follows as Windows-1252
BOX_COLUMNS = 39                            # half-width characters across the PC's message box
BOX_LINES = 4


def log(*a):
    print(*a, file=sys.stderr)


# ---------------------------------------------------------------------------------------------------------------
# Reading

class Scene:
    """A scene's messages in the three versions, by number: pc and saturn Japanese text (decoded), english."""

    def __init__(self, name, kind="story"):
        self.name = name    # "0101", or a battle's or minigame's "M01"
        self.kind = kind    # "story" (MACRO\SSSSTBL.BIN) or "battle" (SAKURA2\MACRO\MnnMES.BIN)
        self.pc = {}        # id -> Message (bytes, Shift-JIS)
        self.jp = {}        # id -> Message (glyph numbers)
        self.en = {}        # id -> Message (bytes, Windows-1252, 13 between lines)
        self.font = b""


def pc_units(text):
    """The PC's text as the game draws it: two bytes at a time."""
    return tuple(text[i:i + 2] for i in range(0, len(text), 2))


def glyph_key(font, glyph):
    """What stands for a glyph across scenes: its picture (the fonts differ by scene, the pictures don't)."""
    if 1 <= glyph <= len(font) // GLYPH_BYTES:
        return font[(glyph - 1) * GLYPH_BYTES:glyph * GLYPH_BYTES]
    return glyph


def parsed(parse, data, what):
    """A table's messages, or the end with a line saying which table is not one."""
    try:
        messages = parse(data)
    except (struct.error, IndexError, ValueError):
        messages = None
    if not messages:
        raise SystemExit("english.py: %s is not a message table of the kind expected there "
                         "(are --saturn-jp and --saturn-en the right way round?)" % what)
    return messages


def read_scenes(pc_folder, jp, en):
    scenes = []
    macro = os.path.join(pc_folder, "MACRO")
    for file in sorted(os.listdir(macro)):
        upper = file.upper()
        if not upper.endswith("TBL.BIN") or len(upper) != 11 or upper[:4] in SKIPPED_SCENES:
            continue
        scene = Scene(upper[:4])
        for m in parsed(parse_pc_table, open(os.path.join(macro, file), "rb").read(), os.path.join(macro, file)):
            scene.pc.setdefault(m.id, m)   # (the game takes the first of a number)
        table = "SAKURA1/%sTBL.BIN" % scene.name
        if jp.has(table) and en.has(table):
            scene.jp = {m.id: m for m in parsed(parse_saturn_jp_table, jp.read(table), "the Japanese discs' " + table)}
            scene.en = {m.id: m for m in parsed(parse_saturn_en_table, en.read(table), "the translated discs' " + table)}
            scene.font = jp.read("SAKURA1/%sKNJ.BIN" % scene.name)
        scenes.append(scene)
    # the battles' and minigames' messages: the Saturn's Japanese and English tables are both glyph numbers there
    # (the English font's glyphs are in the order of Windows-1252), the font MnnMES.FNT
    macro = os.path.join(pc_folder, "SAKURA2", "MACRO")
    for file in sorted(os.listdir(macro) if os.path.isdir(macro) else []):
        upper = file.upper()
        if not (upper.startswith("M") and upper.endswith("MES.BIN") and len(upper) == 10):
            continue
        scene = Scene(upper[:3], "battle")
        for m in parse_pc_table(open(os.path.join(macro, file), "rb").read()):
            scene.pc.setdefault(m.id, m)
        table = "SAKURA2/%sMES.BIN" % scene.name
        if jp.has(table) and en.has(table):
            scene.jp = {m.id: m for m in parse_saturn_jp_table(jp.read(table))}
            for m in parse_saturn_jp_table(en.read(table)):
                m.text = b"".join(b"\r" if g == NEW_LINE else bytes([g & 255]) for g in m.text)
                scene.en[m.id] = m
            scene.font = jp.read("SAKURA2/%sMES.FNT" % scene.name)
        scenes.append(scene)
    return scenes


def learn_glyphs(scenes):
    """glyph picture -> the PC's two bytes, from the messages both versions have under one number with the same
    count of characters: each of the Saturn's glyphs is then the PC's character at its place. A glyph gets the
    character most of its places give (a few messages of one number are different lines of the same length)."""
    votes = collections.defaultdict(collections.Counter)
    for scene in scenes:
        for id, m in scene.pc.items():
            other = scene.jp.get(id)
            if other is None:
                continue
            units = pc_units(m.text)
            if len(units) != len(other.text):
                continue
            for unit, glyph in zip(units, other.text):
                votes[glyph_key(scene.font, glyph)][unit] += 1
    return {key: counts.most_common(1)[0][0] for key, counts in votes.items()}


def normal(text):
    """Japanese text as it is compared: no line breaks or spaces, full- and half-width forms alike."""
    text = unicodedata.normalize("NFKC", text.replace("$$", ""))
    return "".join(c for c in text if not c.isspace())


def pc_text(message):
    return normal(message.text.decode("cp932", "replace"))


def saturn_text(scene, message, glyphs):
    unknown = UNKNOWN.encode("cp932")
    data = b"".join(glyphs.get(glyph_key(scene.font, g), unknown) for g in message.text)
    return normal(data.decode("cp932", "replace"))


# ---------------------------------------------------------------------------------------------------------------
# Matching

class Match:
    __slots__ = ("how", "scene", "id", "ratio")

    def __init__(self, how, scene=None, id=None, ratio=1.0):
        self.how = how        # "id", "text", "revised", "extra"; or untranslated: "changed", "part", "longer", "pc-only"
        self.scene = scene    # the Saturn scene and number the English is taken from
        self.id = id
        self.ratio = ratio


TRANSLATED = ("id", "text", "revised", "extra")


def similarity(a, b):
    """(ratio, how much of a is in b, how much of b is in a)."""
    matcher = difflib.SequenceMatcher(None, a, b, autojunk=False)
    same = sum(block.size for block in matcher.get_matching_blocks())
    return 2.0 * same / max(1, len(a) + len(b)), same / max(1, len(a)), same / max(1, len(b))


def hard(text):
    """How many characters of a piece of Japanese text carry a word: not hiragana (endings, particles, a word's
    reading), punctuation, the long-vowel mark, nor the stand-in for a glyph not known."""
    return sum(not ("\u3040" <= c <= "\u309f" or unicodedata.category(c)[0] in "PSZ" or c in "\u30fc~" + UNKNOWN) for c in text)


def difference(pc, saturn):
    """How a PC line differs from the Saturn line most like it:
    "unknown"  only where the Saturn's glyph is not known (a character no other message gave): the same line
    "reworded" the same words: endings, particles, punctuation, a word written in kana or with another character
               (one for one), a word more or less
    "changed"  a word was replaced by another (a name for a title, one thing for another): the Saturn's English
               says the other word"""
    codes = [c for c in difflib.SequenceMatcher(None, pc, saturn, autojunk=False).get_opcodes() if c[0] != "equal"]
    if all(tag == "replace" and b - a == y - x and set(saturn[x:y]) == {UNKNOWN} for tag, a, b, x, y in codes):
        return "unknown"
    for tag, a, b, x, y in codes:
        if tag == "replace" and hard(pc[a:b]) and hard(saturn[x:y]) and hard(pc[a:b]) + hard(saturn[x:y]) > 2:
            return "changed"
    return "reworded"


def match_scenes(scenes, glyphs, accept_changed=False):
    """For every PC message, the Saturn message that is the same line. {(scene name, id): Match}"""
    saturn = {}                                  # (scene name, id) -> normal text
    by_text = collections.defaultdict(list)      # normal text -> [(scene name, id)]
    english = {}
    for scene in scenes:
        for id, m in scene.jp.items():
            if id not in scene.en or not scene.en[id].text.strip():
                continue
            text = saturn_text(scene, m, glyphs)
            saturn[scene.name, id] = text
            by_text[text].append((scene.name, id))
            english[scene.name, id] = scene.en[id].text

    def nearest(name, places):
        """Of several Saturn messages with the same Japanese text: the same scene's, else the same chapter's, else
        the nearest scene's; among those the English most of them have, then the lowest number."""
        def number(scene):
            return int(scene[1:]) + 10000 if scene.startswith("M") else int(scene)

        def distance(place):
            if place[0] == name:
                return 0
            if place[0][:2] == name[:2]:
                return 1
            return 2 + abs(number(place[0]) - number(name))
        best = min(distance(p) for p in places)
        near = [p for p in places if distance(p) == best]
        common = collections.Counter(english[p] for p in near).most_common(1)[0][0]
        return min(p for p in near if english[p] == common)

    texts = list(by_text)
    grams = collections.defaultdict(set)
    for i, text in enumerate(texts):
        for at in range(len(text) - 1):
            grams[text[at:at + 2]].add(i)
    fuzzy = {}

    def closest(text):
        """The Saturn text most like a PC text none equals, and how alike."""
        if text not in fuzzy:
            found = collections.Counter()
            for at in range(len(text) - 1):
                for i in grams.get(text[at:at + 2], ()):
                    found[i] += 1
            best = (0.0, 0.0, 0.0, None)
            for i, _ in found.most_common(40):
                score = similarity(text, texts[i])
                if score[0] > best[0]:
                    best = score + (texts[i],)
            fuzzy[text] = best
        return fuzzy[text]

    matches = {}
    for scene in scenes:
        for id, m in scene.pc.items():
            text = pc_text(m)
            here = (scene.name, id)
            if saturn.get(here) == text:
                matches[here] = Match("id", scene.name, id)
            elif text in by_text:
                place = nearest(scene.name, by_text[text])
                matches[here] = Match("text", place[0], place[1])
            else:
                ratio, of_pc, of_saturn, other = closest(text)
                if other is None:
                    matches[here] = Match("pc-only", ratio=ratio)
                    continue
                place = nearest(scene.name, by_text[other])
                if of_pc >= 0.8 and of_saturn >= 0.8:
                    kind = difference(text, other)
                    if kind == "unknown":
                        matches[here] = Match("id" if place == here else "text", place[0], place[1], ratio)
                    elif kind == "changed" and not accept_changed:
                        matches[here] = Match("changed", place[0], place[1], ratio)   # reworded, and a word replaced
                    else:
                        matches[here] = Match("revised", place[0], place[1], ratio)   # the same line, reworded
                elif of_pc >= 0.9:
                    matches[here] = Match("part", place[0], place[1], ratio)      # a piece of a longer Saturn line
                elif of_saturn >= 0.9:
                    matches[here] = Match("longer", place[0], place[1], ratio)    # a Saturn line with more added
                else:
                    matches[here] = Match("pc-only", place[0], place[1], ratio)
    return matches, english, saturn


# ---------------------------------------------------------------------------------------------------------------
# Writing

def english_lines(text):
    """The translation's text -> its lines (Windows-1252 bytes), trailing spaces off."""
    lines = [line.rstrip(b" \t") for line in text.replace(b"\t", b" ").split(b"\r")]
    while lines and not lines[-1]:
        lines.pop()
    return lines


def game_text(lines):
    """Lines -> the text as the PC game takes it: drawn two bytes at a time, "$$" a new line, so every line is of
    even length (a space is added). MARK first: the port's sign that what follows is not Shift-JIS."""
    out = [MARK]
    for i, line in enumerate(lines):
        if i:
            out.append(b"$$")
        while b"$$" in line:   # ("$$" is the game's new line)
            line = line.replace(b"$$", b"$ $")
        line = line.replace(b"\xff", b"y")[:254]   # (the game's rows for a choice's lines are 256 bytes)
        if len(line) & 1:
            line += b" "
        out.append(line)
    return b"".join(out)


def write_table(path, texts):
    """The port's English table: "SW1E", version 1, count; (id, offset) pairs sorted by id, 32 bits little-endian,
    offsets from the file's start; then the texts, each ended by a zero. No size limit."""
    ids = sorted(texts)
    head = 12 + 8 * len(ids)
    body = bytearray()
    pairs = bytearray()
    for id in ids:
        pairs += struct.pack("<II", id, head + len(body))
        body += texts[id] + b"\0"
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "wb") as f:
        f.write(b"SW1E" + struct.pack("<II", 1, len(ids)) + bytes(pairs) + bytes(body))


def read_extra(paths):
    """[(scene pattern, id, lines)] from the --extra files; an entry by its Japanese text has the pattern None and
    the text, as it is compared, for its id."""
    out = []
    for path in paths:
        entry = None
        for raw in open(path, encoding="utf-8-sig"):
            line = raw.rstrip("\r\n")
            if line.startswith("@="):
                if not normal(line[2:]):
                    raise SystemExit("%s: an @= line is `@= THE JAPANESE LINE`, not %r" % (path, line))
                entry = (None, normal(line[2:]), [])
                out.append(entry)
            elif line.startswith("@"):
                parts = line[1:].split()
                if len(parts) < 2 or not parts[1].isdigit():
                    raise SystemExit("%s: an @ line is `@SCENE NUMBER`, not %r" % (path, line))
                entry = (parts[0], int(parts[1]), [])
                out.append(entry)
            elif entry is not None and not line.startswith("#"):
                entry[2].append(line.encode("cp1252", "replace"))
    for entry in out:
        while entry[2] and not entry[2][-1]:
            entry[2].pop()
    return out


def build_scenes(args, jp, en, stats, report, left):
    scenes = read_scenes(args.pc, jp, en)
    glyphs = learn_glyphs(scenes)
    matches, english, saturn = match_scenes(scenes, glyphs, args.accept_changed)
    extra = read_extra(args.extra or [])
    by_text = {number: own for pattern, number, own in extra if pattern is None}
    wide = collections.Counter()
    for scene in scenes:
        texts = {}
        for id in sorted(scene.pc):
            match = matches[scene.name, id]
            lines = None
            for pattern, number, own in extra:
                if pattern is not None and number == id and fnmatch.fnmatch(scene.name, pattern):
                    lines, match = own, Match("extra")
            if lines is None and by_text:
                own = by_text.get(pc_text(scene.pc[id]))
                if own is not None:
                    lines, match = own, Match("extra")
            if lines is None and match.how in TRANSLATED:
                lines = english_lines(english[match.scene, match.id])
            if scene.kind == "battle":
                stats["M", "battle", match.how] += 1
            else:
                stats[scene.name[:2], "60000+" if id >= 60000 else "story", match.how] += 1
            if report:
                report.write("%s %d %s" % (scene.name, id, match.how))
                if match.scene:
                    report.write(" <- %s %d (%.2f)" % (match.scene, match.id, match.ratio))
                report.write("\n  PC: %s\n" % scene.pc[id].text.decode("cp932", "replace"))
                if match.scene and match.how != "id":
                    report.write("  SS: %s\n" % saturn[match.scene, match.id])
                if match.scene:
                    report.write("  EN: %s\n" % english[match.scene, match.id].decode("cp1252", "replace").replace("\r", " / "))
            if lines is None:
                left.append((scene.name, id, match.how, match.scene, match.id))
                continue
            wide[min(len(lines), BOX_LINES + 1), max([len(line) for line in lines] or [0]) > BOX_COLUMNS] += 1
            texts[id] = game_text(lines)
        if scene.kind == "battle":
            write_table(os.path.join(args.out, "SAKURA2", "MACRO", "%sMES.BIN" % scene.name), texts)
        else:
            write_table(os.path.join(args.out, "MACRO", "%sTBL.BIN" % scene.name), texts)
    return scenes, wide


# ---------------------------------------------------------------------------------------------------------------
# The program's own strings

DEBUG_SOURCES = ("text_0040D410.cpp",)   # the debug menu's: left as they are
# a string given to one of these is not drawn: a trace, a sign compared with the text, another window's title
NOT_DRAWN = ("Debug", "OutputDebug", "lstrcmp", "strcmp", "FindWindow")
FONT_NAMES = (b"\x82\x6c\x82\x72 \x83\x53\x83\x56\x83\x62\x83\x4e",)   # "MS Gothic", as the game names it


def unescape(literal):
    """A C string literal's inside -> its bytes."""
    out = bytearray()
    i = 0
    while i < len(literal):
        c = literal[i]
        if c != 0x5C:
            out.append(c)
            i += 1
            continue
        i += 1
        c = literal[i:i + 1]
        if c in b"01234567":
            end = i
            while end < i + 3 and literal[end:end + 1] in (b"0", b"1", b"2", b"3", b"4", b"5", b"6", b"7") and literal[end:end + 1]:
                end += 1
            out.append(int(literal[i:end], 8) & 255)
            i = end
        elif c == b"x":
            end = i + 1
            while end < i + 3 and literal[end:end + 1] and literal[end:end + 1] in b"0123456789abcdefABCDEF":
                end += 1
            out.append(int(literal[i + 1:end], 16))
            i = end
        else:
            out += {b"n": b"\n", b"r": b"\r", b"t": b"\t"}.get(c, c)
            i += 1
    return bytes(out)


def program_strings(source):
    """The Japanese string literals of the game's source (game/src), in their order: [(file, text)]."""
    import re
    literal = re.compile(rb'"((?:[^"\\\n]|\\.)*)"')
    call = re.compile(rb"([A-Za-z_][A-Za-z0-9_:]*)\s*\((?:[^()]|\([^()]*\))*$")   # the call a place in a line is inside
    out, seen = [], set()
    for file in sorted(os.listdir(source)):
        if not file.endswith(".cpp") or file in DEBUG_SOURCES:
            continue
        for line in open(os.path.join(source, file), "rb").read().split(b"\n"):
            if line.lstrip().startswith(b"/*") or b"lfFaceName" in line:
                continue
            for found in literal.finditer(line):
                data = unescape(found.group(1))
                if not any(c >= 0x80 for c in data) or data in seen or data in FONT_NAMES:
                    continue
                inside = call.search(line[:found.start()])
                if inside and inside.group(1).decode("ascii").startswith(NOT_DRAWN):
                    continue
                try:
                    text = data.decode("cp932")
                except UnicodeDecodeError:
                    continue
                seen.add(data)
                out.append((file, text))
    return out


# The cooking minigame's talk is the one piece of the program's text the Saturn translation has as text: its
# program SAKURA3/MINICOOK.BIN holds the English lines one after another, each ended by zeros, where the Japanese
# program has glyph numbers. The PC program's lines (COOK_SOURCE, in their order) are the same lines; six of them
# stand in another order on the Saturn. COOK_ORDER: for the Saturn's line n, the PC's line.
COOK_FILE = "SAKURA3/MINICOOK.BIN"
COOK_SOURCE = "text_00459600.cpp"
COOK_ORDER = list(range(13)) + [15, 18, 16, 14, 17, 19, 13] + list(range(20, 41))


def saturn_cook_lines(en):
    """The translation's lines of the cooking minigame, in the Saturn's order (Windows-1252 text), or None."""
    import re
    if not en.has(COOK_FILE):
        return None
    data = en.read(COOK_FILE)
    line = rb"[\x20-\x7e\n]{4,}\x00+"
    words = re.compile(rb"[a-z]{3,} [a-z]{2,}")   # (a line of talk has words: the program's pictures have such runs of bytes too)

    def talk(block):
        return [part for part in block.group().split(b"\0") if words.search(part)]
    best = max(re.finditer(rb"(?:" + line + rb"){20,}", data), key=lambda m: len(talk(m)), default=None)
    if best is None:
        return None
    return [part.decode("cp1252") for part in best.group().split(b"\0") if re.search(rb"[a-z]", part)]


def cook_strings(en, strings):
    """{the PC's Japanese string: the translation's English} for the cooking minigame's talk. The PC string's
    leading \\r and \\t are kept, the Saturn's `@` is an ellipsis, and where the PC has a place for a number (\\7, %d)
    the English gets it where the Saturn program writes the number: after a colon, or at the start."""
    lines = saturn_cook_lines(en)
    pc = [text for file, text in strings if file == COOK_SOURCE]
    if lines is None or len(lines) != len(COOK_ORDER) or len(pc) != len(COOK_ORDER):
        log("The cooking minigame's talk: not taken from the translation (%s lines there, %d in the PC program; %d expected)"
            % ("no" if lines is None else len(lines), len(pc), len(COOK_ORDER)))
        return {}
    out = {}
    for line, at in zip(lines, COOK_ORDER):
        japanese = pc[at]
        english = "\n".join(part.rstrip() for part in line.replace("@", "\u2026").split("\n")).rstrip("\n")
        slots = japanese.count("\x07")
        if slots:
            if english.count(": ") + english.count(":\n") + english.endswith(":") != slots:
                continue
            english = english.replace(": ", ": \x07").replace(":\n", ": \x07\n")
            if english.endswith(":"):
                english += " \x07"
            english = english.replace("\x07,", "\x07,").replace("\x07 ,", "\x07,")
        if "%d" in japanese:
            english = "%d" + (english if english.startswith(" ") else " " + english)
        lead = japanese[:len(japanese) - len(japanese.lstrip("\r\t"))]
        out[japanese] = lead + english
    return out


def strings_escape(text):
    return text.replace("\\", "\\\\").replace("\n", "\\n").replace("\r", "\\r").replace("\t", "\\t")


def strings_unescape(text):
    out, i = [], 0
    while i < len(text):
        if text[i] == "\\" and i + 1 < len(text):
            out.append({"n": "\n", "r": "\r", "t": "\t"}.get(text[i + 1], text[i + 1]))
            i += 2
        else:
            out.append(text[i])
            i += 1
    return "".join(out)


def read_strings(path):
    """{japanese: english} of a STRINGS.TXT (the format is in port/english.cpp and docs/english.md)."""
    out, japanese = {}, None
    if not os.path.isfile(path):
        return out
    for raw in open(path, encoding="utf-8-sig"):
        line = raw.rstrip("\r\n")
        if not line[:1] in ("[", "=") or "]" not in line:
            continue
        inside = strings_unescape(line[line.index("[") + 1:line.rindex("]")])
        if line[0] == "[":
            japanese = inside
        elif japanese is not None:
            if inside:
                out[japanese] = inside
            japanese = None
    return out


def build_strings(args, en=None):
    """ENGLISH\\STRINGS.TXT: every Japanese string of the program with its English, where one is known (from the
    file as it is, and from --strings files); the others with an empty English, to be filled in."""
    source = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "game", "src")
    path = os.path.join(args.out, "STRINGS.TXT")
    known = read_strings(path)
    for extra in args.strings or []:
        known.update(read_strings(extra))
    strings = program_strings(source)
    taken = cook_strings(en, strings) if en is not None else {}
    for text, english in taken.items():   # (what is filled in already stays)
        known.setdefault(text, english)
    os.makedirs(args.out, exist_ok=True)
    done = 0
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write("# The program's own strings: [Japanese] and, on the next line, =[English]. The text is what stands between\n"
                "# the first [ and the last ]; \\n is a new line (\\r, \\t likewise), \\\\ a backslash. An empty =[] leaves the Japanese.\n"
                "# The game places a string by its Japanese length, 12 pixels a byte (a Japanese character is two): an\n"
                "# English text of as many letters as the Japanese has bytes stands where it stood.\n"
                "# tools/english.py writes this file again keeping what you filled in.\n")
        last = None
        for file, text in strings:
            if file != last:
                f.write("\n# %s\n" % file)
                last = file
            english = known.pop(text, "")
            done += bool(english)
            f.write("[%s]\n=[%s]\n" % (strings_escape(text), strings_escape(english)))
        if known:
            f.write("\n# not strings of the program's source (kept: the port takes any text drawn)\n")
            for text, english in known.items():
                f.write("[%s]\n=[%s]\n" % (strings_escape(text), strings_escape(english)))
    log("Program strings: %d, in English: %d, %d of them the translation's cooking minigame lines (%s)"
        % (len(strings), done, len(taken), path))


def main():
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("--pc", required=True, help="the PC game's folder")
    parser.add_argument("--saturn-jp", required=True, help="the Japanese Saturn discs (a folder, or an image)")
    parser.add_argument("--saturn-en", required=True, help="the translated Saturn discs (a folder, or an image)")
    parser.add_argument("--out", help="where the English data goes (default: GAME\\ENGLISH)")
    parser.add_argument("--extra", action="append", help="a file of translations of your own")
    parser.add_argument("--strings", action="append", help="a STRINGS.TXT of your own to take English from")
    parser.add_argument("--accept-changed", action="store_true",
                        help="take the Saturn's English also for a line in which the PC replaced a word by another")
    parser.add_argument("--report", help="write every message's match here, with its text")
    parser.add_argument("--ids", help="list the messages left in Japanese here (scene, number, why)")
    args = parser.parse_args()
    if not args.out:
        args.out = os.path.join(args.pc, "ENGLISH")
    if not os.path.isdir(os.path.join(args.pc, "MACRO")):
        raise SystemExit("english.py: %s is not the PC game's folder (it has no MACRO folder)" % args.pc)
    for path in (args.extra or []) + (args.strings or []):
        if not os.path.isfile(path):
            raise SystemExit("english.py: %s: no such file" % path)
    try:
        jp, en = find_discs(args.saturn_jp), find_discs(args.saturn_en)
    except (ValueError, OSError) as error:
        raise SystemExit("english.py: %s" % error)
    for discs, what, option in ((jp, "Japanese", "--saturn-jp"), (en, "translated", "--saturn-en")):
        if not discs.names("SAKURA1"):
            raise SystemExit("english.py: %s: no SAKURA1 folder on the %s Saturn discs given" % (option, what))
    stats = collections.Counter()
    left = []
    report = open(args.report, "w", encoding="utf-8") if args.report else None

    scenes, wide = build_scenes(args, jp, en, stats, report, left)

    if report:
        report.close()
    hows = ("id", "text", "revised", "extra", "changed", "part", "longer", "pc-only")
    log("Messages (PC), the story's by chapter and the battles' and minigames' (M): how each got its English")
    log("  %-10s %7s " % ("", "all") + " ".join("%8s" % how for how in hows))
    total = collections.Counter()
    for key in sorted({(chapter, block) for chapter, block, _ in stats}):
        row = [stats[key[0], key[1], how] for how in hows]
        log("  %-2s %-7s %7d " % (key[0], key[1], sum(row)) + " ".join("%8d" % n for n in row))
        for how, n in zip(hows, row):
            total[how] += n
    row = [total[how] for how in hows]
    log("  %-10s %7d " % ("all", sum(row)) + " ".join("%8d" % n for n in row))
    done = sum(total[how] for how in TRANSLATED)
    log("  in English: %d of %d (%.1f%%); left in Japanese: %d" % (done, sum(row), 100.0 * done / max(1, sum(row)), sum(row) - done))
    log("  lines per message: " + ", ".join("%d: %d" % (n, sum(c for (k, _), c in wide.items() if k == n)) for n in range(1, BOX_LINES + 2))
        + "; wider than the box: %d" % sum(c for (_, w), c in wide.items() if w))
    if args.ids:
        with open(args.ids, "w", encoding="ascii") as f:
            f.write("# The PC's messages the Saturn translation has no line for: scene, number, why, and the Saturn message\n"
                    "# most like it (its scene and number), where there is one\n"
                    "# (changed: a Saturn line with a word replaced; part: a piece of a longer Saturn line; longer: a Saturn\n"
                    "# line with more added; pc-only: none like it)\n")
            count = collections.Counter((scene, how) for scene, _, how, _, _ in left)
            f.write("#\n# by scene:\n")
            for scene in sorted({scene for scene, _ in count}):
                f.write("#   %-5s %4d  %s\n" % (scene, sum(n for (s, _), n in count.items() if s == scene),
                                                ", ".join("%s %d" % (how, n) for (s, how), n in sorted(count.items()) if s == scene)))
            f.write("\n")
            for scene, id, how, from_scene, from_id in left:
                f.write("%s %d %s%s\n" % (scene, id, how, " %s %d" % (from_scene, from_id) if from_scene else ""))
    build_strings(args, en)
    log("written to %s" % args.out)


if __name__ == "__main__":
    try:
        main()
    except (OSError, UnicodeDecodeError) as error:   # (a file that can't be read or written, a text file not UTF-8)
        raise SystemExit("english.py: %s" % error)
