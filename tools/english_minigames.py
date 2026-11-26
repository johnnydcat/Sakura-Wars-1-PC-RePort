"""The minigames' talk, taken from the Saturn fan translation for tools/english.py.

On the PC the talk of three minigames is in the program (game/src: the cooking, the lost children, the card
game). On the Saturn each is in the minigame's own program file, as the scenes' messages are: 16-bit glyph
numbers (0x0A0D a new line, a zero word at the end) into a font of 16x16 pictures that is in the same file,
packed. The translation keeps that: its texts are glyph numbers into a font of its own, each glyph two letters
side by side (the cooking minigame's are plain text instead). So:

- the font is unpacked (`unpack`: the program's own routine, read from its code at 0x6864);
- a Japanese text's glyphs are turned into characters by their pictures, as the scenes' are (the pictures
  tools/english.py learned from the messages both versions share);
- an English text's glyphs are cut in two and each half turned into its letter by its shape (SHAPES: the
  letters of the translation's font, by the SHA-1 of the half's 8x16 pixels; a shape is a letter as it stands
  in one glyph, so a letter has several where its neighbour's edge shows);
- the translation's texts stand in the Japanese ones' order, so the n-th goes with the n-th; and a Japanese
  text is the PC program's string of the same characters (or nearly: the PC has a `\\7` where a name, a colour
  or a number goes, the Saturn a glyph of its own).

Nothing here holds any text of the game or of the translation. The places in the files are those of the
Japanese game and of translation v2.1; a file that doesn't read as expected is passed over, with a line saying so.
"""
import hashlib
import re

NEW_LINE = 0x0A0D
SLOT = "\x07"      # in a PC string: where a name, a colour or a number goes
TILE = 128         # a glyph: 16x16 pixels of 4 bits

# name; the Saturn program; the PC source file its strings are in (game/src); where the packed font is, in the
# Japanese and in the translated file (None: the texts are plain text there); where the texts start; the glyph
# number that stands for a name or a colour put in (None: none); the letters a line may have on the PC (the box's
# width at 12 pixels a letter; None: as the translation has them)
GAMES = (
    ("the cooking minigame", "SAKURA3/MINICOOK.BIN", "text_00459600.cpp", 0xA3B80, None, 0xA60D6, None, None),
    ("the lost children minigame", "SAKURA3/MINIMAIG.BIN", "text_00450F80.cpp", 0x5ECD4, 0x5ECD4, 0x61130, 8, None),
    ("the card game", "SAKURA3/HANAMAIN.BIN", "text_00453680.cpp", 0x5E08C, 0x5E08C, 0x5CE30, None, 18),
)

SHAPES = {
    "845a6f": "p", "384761": "t", "e129f2": " ", "385d6b": "&", "150c8d": "h", "81be70": "r", "edc89f": "s", "8993d8": "1",
    "699989": "2", "156c46": "3", "33e70a": "5", "ab1d67": "y", "bec248": "o", "cfb5a8": "i", "157683": "a", "65f8d4": ".",
    "4f2056": "e", "e8f9f7": "P", "3ff671": "l", "743ddd": "!", "6d13de": "0", "1a5bfe": "b", "741e51": "k", "d44f70": "B",
    "0ccca7": "C", "072eda": "m", "8a0fbb": "'", "3b85be": "n", "da4dd7": "d", "ef2782": "S", "5ff678": "f", "011d66": "V",
    "178a89": "c", "aa29cb": "I", "ad72e8": "h", "364166": "u", "a6fea2": "A", "2e58a5": "n", "f77f79": "R", "0fad5c": "a",
    "c70965": "w", "bb93d3": "e", "a0481e": "4", "da2c59": ",", "d47a84": "K", "f303af": "o", "b8f610": "L", "bffcf9": "g",
    "d52acc": "-", "33f345": "D", "5f71da": "v", "c81098": "x", "7b3ae9": "M", "72ea6a": "i", "76fe15": "N", "96138f": "v",
    "b1861c": "W", "aba3c9": "e", "473467": "O", "ab27b5": "G", "9b388f": " ",
    "7aae34": "u", "5dbd2f": "?", "07efc6": "\u2026", "5d2fe0": "P", "493ca0": "l", "262ce2": "E", "0691e9": "T", "0f10c7": "a",
    "ef42dd": "U", "dc73a2": "a", "6b2f33": "y", "e69edd": "z", "5069c1": "h", "8e2cf2": "k", "2e73cd": "b", "764856": "y",
    "a508aa": "S", "08fef7": "O", "aca95b": "C", "760ab2": " ", "d85f74": "e", "e15ffc": "h", "a4c65a": "o", "045bc8": "w",
    "d77862": "D", "6d95a1": "U", "f03ff2": "h", "179c1e": "F", "d08227": "Y", "042f85": "h", "65caf5": "H", "a048ee": "J",
    "4bd295": "K", "e40ad3": "e", "d52ffe": "i", "1830d2": "o",
    "fd40a1": "6", "5f7fce": "'", "fb51b8": " ", "03d2b0": "G", "1cb443": "t", "e63eba": " ", "a48f1a": "T", "ba79bf": "a",
    "3217b2": "v", "aa6932": "a", "12518c": "w", "8a2ac8": "r", "2dbeae": "i", "ee42f2": " ", "80ec3e": "W", "262905": "Y",
    "f21211": "l", "4f36da": "q", "959d94": "w", "2c29a5": " ", "d0cc50": "d", "136cb5": ",", "5082d6": "?", "415483": "o",
    "feec51": "8", "cda40c": "i", "ea2980": '"', "57918b": '"', "c2c5d3": '"', "1bd5c7": "o", "238bd1": "p", "b46c9b": "a",
}


def unpack(data, at):
    """The Saturn program's unpacking (its routine at 0x6864 in the minigames' files). Flag bits are taken from
    the low end of a byte. 1: a byte as it is. 0 0: two more bits (the length - 2), then a byte: how far back
    (-256 to -1). 0 1: two bytes, the low one first: its low 3 bits the length - 2 (0: a third byte, the length
    - 1), the other 13 bits how far back (-8192 to -1); both bytes zero: the end. A ValueError if the data runs
    out or points before its start."""
    out = bytearray()
    state = [0, 0, at]   # the flags, how many are left, the place

    def byte():
        if state[2] >= len(data):
            raise ValueError("packed data runs past the file's end")
        state[2] += 1
        return data[state[2] - 1]

    def bit():
        if state[1] == 0:
            state[0], state[1] = byte(), 8
        b = state[0] & 1
        state[0] >>= 1
        state[1] -= 1
        return b

    while True:
        if bit():
            out.append(byte())
            continue
        if bit():
            low, high = byte(), byte()
            if not (low or high):
                return bytes(out)
            back = ((high << 8 | low) >> 3) - 8192
            length = (low & 7) + 2 if low & 7 else byte() + 1
        else:
            length = bit() << 1
            length = (length | bit()) + 2
            back = byte() - 256
        if len(out) + back < 0:
            raise ValueError("packed data points before its start")
        for _ in range(length):
            out.append(out[len(out) + back])
        if len(out) > 1 << 20:
            raise ValueError("packed data unpacks to more than a font")


def letters(tile):
    """A glyph of the translation's font -> its two letters (a `?` for a shape not known)."""
    out = ""
    for side in (0, 4):
        rows = bytearray()
        for r in range(16):
            four = tile[r * 8 + side:r * 8 + side + 4]
            bits = 0
            for i in range(8):
                if (four[i // 2] >> (4 if i % 2 == 0 else 0)) & 15:
                    bits |= 1 << (7 - i)
            rows.append(bits)
        out += SHAPES.get(hashlib.sha1(bytes(rows)).hexdigest()[:6], "?")
    return out


def texts(data, at, plain=False):
    """The texts from `at`, one after another: lists of glyph numbers ended by a zero word (plain: byte strings
    ended by zero bytes), up to the first that is not one."""
    out = []
    if plain:
        block = re.match(rb"(?:[\x20-\x7e\n]+\x00+)+", data[at:at + 0x4000])
        return [part.decode("cp1252") for part in block.group().split(b"\0") if part] if block else []
    while at + 2 <= len(data):
        words = []
        while at + 2 <= len(data):
            word = data[at] << 8 | data[at + 1]
            at += 2
            if word == 0:
                break
            words.append(word)
        if not words:
            if at + 2 <= len(data) and data[at] << 8 | data[at + 1] == 0:
                break            # (two empty ones: the texts' end)
            continue
        if any(not (word < 0x400 or word == NEW_LINE) for word in words):
            break
        out.append(words)
    return out


def shape(english, japanese, columns, exact):
    """A translated text -> what goes with the PC's string `japanese`: its lines without spaces at their ends,
    its leading \\r and \\t the PC string's. None if the PC string has places for a name or a number and the
    text has not as many (exact), or has none, or has some where the PC string has none (the lost children's
    lines: the game puts a name in wherever the line has a place, so the translation may name it once where the
    Japanese names it twice)."""
    lines = [re.sub(r"  +", " ", line).strip() for line in english.split("\n")]
    while lines and not lines[-1]:
        lines.pop()
    if columns and any(len(line) > columns for line in lines):
        words, lines = " ".join(lines).split(), [""]
        for word in words:
            if lines[-1] and len(lines[-1]) + 1 + len(word) > columns:
                lines.append("")
            lines[-1] += (" " if lines[-1] else "") + word
    text = "\n".join(lines)
    text = re.sub(" ?" + SLOT + " ?(?=[,.!?'])", SLOT, text)   # (the place for a name is a glyph of two spaces)
    if (text.count(SLOT) != japanese.count(SLOT)) if exact else (bool(text.count(SLOT)) != bool(japanese.count(SLOT))):
        return None
    if "%d" in japanese:
        text = "%d " + text.lstrip()
    return japanese[:len(japanese) - len(japanese.lstrip("\r\t"))] + text


def minigame_strings(jp, en, strings, glyphs, normal, similarity, unknown, log):
    """{the PC program's Japanese string: the translation's English} for the minigames' talk. strings: the PC
    program's [(source file, text)]; glyphs: {a glyph's picture: the PC's two bytes}; normal, similarity,
    unknown: tools/english.py's comparing of Japanese texts and its sign for a glyph not known."""
    out = {}
    for name, file, source, japanese_font, english_font, at, slot, columns in GAMES:
        pc = {}
        for where, text in strings:
            if where == source:
                pc.setdefault(normal(text.replace(SLOT, "").replace("%d", "")), text)
        try:
            if not (jp.has(file) and en.has(file)):
                raise ValueError("no %s on the discs" % file)
            japanese, english = jp.read(file), en.read(file)
            font = unpack(japanese, japanese_font)
            theirs = texts(japanese, at)
            if english_font is None:
                ours = texts(english, at, plain=True)
            else:
                tiles = unpack(english, english_font)
                pairs = [letters(tiles[i:i + TILE]) for i in range(0, len(tiles) - TILE + 1, TILE)]
                ours = []
                for words in texts(english, at):
                    if any(word != NEW_LINE and not 1 <= word <= len(pairs) for word in words):
                        raise ValueError("a text names a glyph the font has not")
                    ours.append("".join("\n" if word == NEW_LINE else SLOT if word == slot else pairs[word - 1] for word in words))
            if not theirs or len(theirs) != len(ours):
                raise ValueError("%d Japanese texts and %d translated ones" % (len(theirs), len(ours)))
            if sum(text.count("?") for text in ours) > sum(len(text) for text in ours) // 20:
                raise ValueError("the translation's letters are not the ones known")
        except (ValueError, IndexError) as error:
            log("%s: its talk is not taken from the translation (%s)" % (name[0].upper() + name[1:], error))
            continue
        taken = 0
        order = [text for where, text in strings if where == source]
        matched = []      # for each of the Saturn's texts: the PC string it is, or None
        for words in theirs:
            mine = ""
            for word in words:
                if word == NEW_LINE or word == slot:
                    continue
                character = glyphs.get(font[(word - 1) * TILE:word * TILE])
                mine += character.decode("cp932", "replace") if character else unknown
            key = normal(mine)
            if key not in pc:   # (the PC's string differs by a character or two: the nearest, if it is near)
                near = max(pc, key=lambda other: similarity(key, other)[0], default=None)
                key = near if near is not None and similarity(key, near)[0] >= 0.8 else None
            matched.append(pc[key] if key is not None else None)
        # a text not matched (a single character whose picture is not known) between two that are the PC's
        # strings before and after one string: it is that string
        for n in range(1, len(matched) - 1):
            if matched[n] is None and matched[n - 1] in order and matched[n + 1] in order:
                before, after = order.index(matched[n - 1]), order.index(matched[n + 1])
                if after - before == 2 and order[before + 1] not in matched:
                    matched[n] = order[before + 1]
        for mine, text in zip(matched, ours):
            if mine is None:
                continue
            if english_font is None:   # (plain text: `@` is the ellipsis; a number is written after a colon)
                text = "\n".join(line.rstrip() for line in text.replace("@", "\u2026").split("\n"))
                text = re.sub(r": ?(?=[,\n\u2026]|  |$)", ": " + SLOT, text) if SLOT in mine else text
            shaped = shape(text, mine, columns, english_font is None)
            if shaped is not None and mine not in out:
                out[mine] = shaped
                taken += 1
        log("%s: %d of the PC's %d strings have the translation's English" % (name[0].upper() + name[1:], taken, len(pc)))
    return out
