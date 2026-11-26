#!/usr/bin/env python3
"""The Saturn discs' movies (the file SAKURA4: Sega FILM files one after another, Cinepak video) and the subtitles
the English translation drew into them.

    python tools/saturn_film.py list DISC.iso
    python tools/saturn_film.py frames DISC.iso MOVIE OUT_FOLDER [--every N] [--from S] [--to S]
    python tools/saturn_film.py subtitles ORIGINAL.iso TRANSLATED.iso OUT_FOLDER [--movie N ...] [--jobs N]
    python tools/saturn_film.py srt TIMINGS.csv TEXT.txt OUT.srt [--offset SECONDS] [--scale FACTOR]

The translation has no subtitle text: its movies are the original's encoded again with the words drawn in the
picture (SAKURA4 keeps its size and every movie its place; 19 of disc 1's 31 movies and 13 of disc 2's 19 differ).
`subtitles` decodes each changed movie from both discs, finds where the translated one has text the original
hasn't (dark letters edged in white, low in the picture, standing still), then goes through the translated
movie again for each text's whole time (the frames whose pixels at the text's places are the text's: over a bright
picture, and across a change of scene, the comparison alone loses it), and writes for each movie a timing
table (MOVIEnnn.csv: cue, start and end in seconds), a picture of every cue's text (MOVIEnnn_NN.png, sheets of
twelve, each cue with its number and start) and MOVIEnnn.txt to type the text into. The movies are named as the
PC game's: disc 1's Nth is MOVIE0NN.MPG, disc 2's MOVIE1NN.MPG (--first 100), the same pictures at the same
lengths (within a few tenths of a second). `srt` joins a timing table with the typed text (one cue a paragraph:
its number alone on a line, then its lines; a cue left empty is left out, which is how a false cue is dropped;
"N-M" as the number line makes one subtitle of cues N to M, for a text that a change of scene cut in two) into
a SubRip file for the port (ENGLISH\\MOVIE\\MOVIEnnn.srt), in the order of their times; "@48.0-51.3" as the number
line gives a subtitle its times by hand, in seconds (for one the finder missed: it loses a text over a bright
picture that moves fast, as in the opening song's second half); --offset and --scale move the times if the PC's movie
doesn't start or run as the Saturn's. As in SubRip, a number is a cue's only at the start of the file or after
an empty line: type the text on the lines right under the number, and a line of the text that is only a number
("1920") stays text.

The FILM file: "FILM", the header's length, "1.08"; "FDSC": the codec ("cvid"), height, width, sound; "STAB": the
ticks a second, the count of chunks, then 16 bytes a chunk: its offset after the header, its length, its time in
ticks (0xFFFFFFFF: sound; the top bit set: not a key frame), its duration. Cinepak as everywhere, but for 2 more
bytes in each frame's header. Only the brightness is decoded here (enough to read text). Standard library only.
"""
import argparse
import csv
import struct
import sys
import zlib
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from saturn_iso import InputError, Iso, failure     # noqa: E402

MOVIES = "SAKURA4"


class Film:
    def __init__(self, iso: Iso, offset: int):
        self.iso, self.offset = iso, offset
        head = iso.read(MOVIES, offset, 16)
        if head[:4] != b"FILM":
            raise ValueError("no FILM here")
        self.header = struct.unpack(">I", head[4:8])[0]
        data = iso.read(MOVIES, offset, self.header)
        self.codec = data[24:28]
        self.height, self.width = struct.unpack(">II", data[28:36])
        self.channels, self.bits = data[37], data[38]
        self.rate = struct.unpack(">H", data[40:42])[0]
        at = data.find(b"STAB")
        self.ticks, count = struct.unpack(">II", data[at + 8:at + 16])
        self.video = []     # (offset in SAKURA4, length, seconds, key frame)
        end = 0
        for i in range(count):
            where, length, time, duration = struct.unpack(">IIII", data[at + 16 + i * 16:at + 32 + i * 16])
            end = max(end, where + length)
            if time != 0xFFFFFFFF:
                self.video.append((offset + self.header + where, length, (time & 0x7FFFFFFF) / self.ticks,
                                   not time & 0x80000000))
        self.size = self.header + end
        self.duration = self.video[-1][2] + (self.video[-1][2] - self.video[-2][2]) if len(self.video) > 1 else 0.0

    def frames(self):
        """Each frame's (seconds, rows): the brightness, `height` rows of `width` bytes (the same list each time)."""
        decoder = Cinepak(self.width, self.height)
        for where, length, seconds, _ in self.video:
            decoder.decode(self.iso.read(MOVIES, where, length))
            yield seconds, decoder.rows


def films(iso: Iso) -> list[Film]:
    """The movies of a disc, in the order they are in the file."""
    out = []
    size = iso.entry(MOVIES)[1]
    at = 0
    while at < size:
        if iso.read(MOVIES, at, 4) == b"FILM":
            film = Film(iso, at)
            out.append(film)
            at += (film.size + 2047) // 2048 * 2048
        else:
            at += 2048
    if not out:
        raise InputError(f"{iso.path}: no movie in its {MOVIES}: give a Sakura Wars disc's data track")
    return out


def film_at(iso: Iso, index: int) -> Film:
    """The disc's movie of that number (as `list` numbers them)."""
    all_films = films(iso)
    if not 0 <= index < len(all_films):
        raise InputError(f"{iso.path}: no movie {index}: it has movies 0 to {len(all_films) - 1}")
    return all_films[index]


class Cinepak:
    """Cinepak's brightness only: the rows of the picture, kept from frame to frame."""

    def __init__(self, width: int, height: int):
        self.width, self.height = width, height
        self.rows = [bytearray(width) for _ in range(height)]
        self.v1 = []    # a strip's codebooks: 256 entries of 4 bytes of brightness
        self.v4 = []

    def decode(self, data: bytes) -> None:
        flags = data[0]
        strips = struct.unpack(">H", data[8:10])[0]
        at = 12             # (10, and the Saturn's 2 more)
        y0 = 0
        for i in range(strips):
            if at + 12 > len(data):
                break
            size = int.from_bytes(data[at + 1:at + 4], "big")
            y1, x1, y2, x2 = struct.unpack(">HHHH", data[at + 4:at + 12])
            if y1 == 0:
                y1, y2 = y0, y0 + y2
            while len(self.v1) <= i:
                self.v1.append([bytes(4)] * 256)
                self.v4.append([bytes(4)] * 256)
            if i > 0 and not flags & 1:
                self.v1[i] = list(self.v1[i - 1])
                self.v4[i] = list(self.v4[i - 1])
            self.strip(i, data[at + 12:at + size], x1, y1, min(x2, self.width), min(y2, self.height))
            at += size
            y0 = y2

    def strip(self, index: int, data: bytes, x1: int, y1: int, x2: int, y2: int) -> None:
        at = 0
        while at + 4 <= len(data):
            kind = data[at]
            size = int.from_bytes(data[at + 1:at + 4], "big")
            if size < 4:
                break
            body = data[at + 4:at + size]
            at += size
            if kind & 0xF0 == 0x20:
                self.codebook(self.v1[index] if kind & 2 else self.v4[index], kind, body)
            elif kind & 0xF0 == 0x30:
                self.vectors(index, kind, body, x1, y1, x2, y2)

    @staticmethod
    def codebook(book: list, kind: int, data: bytes) -> None:
        n = 4 if kind & 4 else 6
        at = 0
        if kind & 1:
            i = 0
            while i < 256 and at + 4 <= len(data):
                flag = int.from_bytes(data[at:at + 4], "big")
                at += 4
                for bit in range(31, -1, -1):
                    if i >= 256:
                        break
                    if flag >> bit & 1:
                        if at + n > len(data):
                            return
                        book[i] = data[at:at + 4]
                        at += n
                    i += 1
        else:
            i = 0
            while i < 256 and at + n <= len(data):
                book[i] = data[at:at + 4]
                at += n
                i += 1

    def vectors(self, index: int, kind: int, data: bytes, x1: int, y1: int, x2: int, y2: int) -> None:
        v1, v4 = self.v1[index], self.v4[index]
        rows = self.rows
        at = 0
        flag = 0
        mask = 0
        selective, only_v1 = kind & 1, kind & 2
        size = len(data)
        try:
            for y in range(y1, y2, 4):
                if y + 4 > self.height:
                    break
                r0, r1, r2, r3 = rows[y], rows[y + 1], rows[y + 2], rows[y + 3]
                for x in range(x1, x2, 4):
                    if selective:
                        mask >>= 1
                        if not mask:
                            flag = int.from_bytes(data[at:at + 4], "big"); at += 4
                            mask = 0x80000000
                            if at > size:
                                return
                        if not flag & mask:
                            continue
                    if only_v1:
                        small = True
                    else:
                        mask >>= 1
                        if not mask:
                            flag = int.from_bytes(data[at:at + 4], "big"); at += 4
                            mask = 0x80000000
                            if at > size:
                                return
                        small = not flag & mask
                    if small:
                        e = v1[data[at]]; at += 1
                        top = bytes((e[0], e[0], e[1], e[1]))
                        low = bytes((e[2], e[2], e[3], e[3]))
                        r0[x:x + 4] = top; r1[x:x + 4] = top; r2[x:x + 4] = low; r3[x:x + 4] = low
                    else:
                        a, b, c, d = v4[data[at]], v4[data[at + 1]], v4[data[at + 2]], v4[data[at + 3]]
                        at += 4
                        r0[x:x + 4] = a[0:2] + b[0:2]; r1[x:x + 4] = a[2:4] + b[2:4]
                        r2[x:x + 4] = c[0:2] + d[0:2]; r3[x:x + 4] = c[2:4] + d[2:4]
        except IndexError:
            pass


# ---------------------------------------------------------------------------------------------------- pictures

def png_grey(path, width: int, height: int, rows) -> None:
    def chunk(kind: bytes, body: bytes) -> bytes:
        return struct.pack(">I", len(body)) + kind + body + struct.pack(">I", zlib.crc32(kind + body))
    raw = b"".join(b"\0" + bytes(row) for row in rows)
    Path(path).write_bytes(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", width, height, 8, 0, 0, 0, 0))
                           + chunk(b"IDAT", zlib.compress(raw, 6)) + chunk(b"IEND", b""))


_FONT = {"0": "111101101101111", "1": "010110010010111", "2": "111001111100111", "3": "111001111001111",
         "4": "101101111001001", "5": "111100111001111", "6": "111100111101111", "7": "111001001001001",
         "8": "111101111101111", "9": "111101111001111", ".": "000000000000010", "-": "000000111000000",
         " ": "000000000000000"}


def label(rows, x: int, y: int, text: str, scale: int = 2) -> None:
    for n, letter in enumerate(text):
        bits = _FONT.get(letter, _FONT[" "])
        for i, bit in enumerate(bits):
            for dy in range(scale):
                for dx in range(scale):
                    px, py = x + (n * 4 + i % 3) * scale + dx, y + (i // 3) * scale + dy
                    if py < len(rows) and px < len(rows[py]):
                        rows[py][px] = 255 if bit == "1" else 0


# ---------------------------------------------------------------------------------------------------- subtitles

BRIGHT = 200        # a subtitle's edge is at least this bright in the translated movie, its letters under DARK
DARK = 70
QUIET = 12          # this many pixels of text the original hasn't make a frame "with text"

_IS_BRIGHT = bytes(1 if v >= BRIGHT else 0 for v in range(256))
_NOT_BRIGHT = bytes(1 if v < BRIGHT - 50 else 0 for v in range(256))
_IS_DARK = bytes(1 if v <= DARK else 0 for v in range(256))
_NOT_DARK = bytes(1 if v > DARK + 50 else 0 for v in range(256))


def text_mask(en_rows, jp_rows, top: int, bottom: int) -> tuple[int, bytes]:
    """The pixels of rows top..bottom that the translated frame has bright (or dark) and the original's clearly
    hasn't: the drawn text (dark letters edged in white). (Their count, a byte a pixel.)"""
    count = 0
    parts = []
    for y in range(top, bottom):
        en, jp = bytes(en_rows[y]), bytes(jp_rows[y])
        n = len(en)
        row = ((int.from_bytes(en.translate(_IS_BRIGHT), "little") & int.from_bytes(jp.translate(_NOT_BRIGHT), "little"))
               | (int.from_bytes(en.translate(_IS_DARK), "little") & int.from_bytes(jp.translate(_NOT_DARK), "little"))
               ).to_bytes(n, "little")
        count += row.count(1)
        parts.append(row)
    return count, b"".join(parts)


def find_cues(en: Film, jp: Film, region: float = 0.36):
    """The translated movie's subtitles: [start, end, the frame's rows at their middle], from the frames where it
    has bright text low in the picture that the original hasn't. A cue ends when the text goes or changes."""
    top = int(en.height * (1 - region))
    cues = []
    current = None      # [start, last, mask, frames kept]
    jp_frames = jp.frames()
    last_time = 0.0
    for seconds, rows in en.frames():
        try:
            _, jp_rows = next(jp_frames)
        except StopIteration:
            break
        count, mask = text_mask(rows, jp_rows, top, en.height)
        step = seconds - last_time
        last_time = seconds
        if count >= QUIET:
            same = False
            if current:
                both = (int.from_bytes(mask, "little") & int.from_bytes(current[2], "little")).to_bytes(len(mask), "little").count(1)
                same = both * 10 >= min(count, current[5]) * 6      # most of the text is where it was
            if same:
                current[1] = seconds
                if count > current[5]:
                    current[2], current[5] = mask, count
                    current[3] = [bytearray(r) for r in rows]
                continue
            if current:
                cues.append(current)
            current = [seconds, seconds, mask, [bytearray(r) for r in rows], step, count]
        elif current:
            cues.append(current)
            current = None
    if current:
        cues.append(current)
    frame = en.video[1][2] - en.video[0][2] if len(en.video) > 1 else 1 / 15
    out = []
    for start, last, mask, rows, _, count in cues:
        if last - start < 0.3:      # a flash of white, not text
            continue
        out.append((start, last + frame, rows, mask))
    return whole_cues(en, out, top, frame), top


SAME = 60           # a pixel of text is the same in another frame if its brightness is within this
LIKE = 72           # of a hundred of a text's pixels, this many the same: the text is in the frame (40 to 65 are
                    # the same by chance in another picture; the movie's packing leaves 75 to 100 of a text)
SURE = 85           # two cues' own frames this much the same at each other's text: one text
GAP = 0.45          # a text lost for no longer than this (a flash, a cut) is still the same cue
REACH = 12.0        # a cue's text is looked for this many seconds before and after where it was found


def whole_cues(en: Film, cues: list, top: int, frame: float) -> list:
    """The cues with their whole times. The first pass finds a text only where the original's picture lets it
    show (it loses it over a bright or busy picture, and cuts it where the scene changes). So: two cues that
    follow each other with the same text (the second's frame has the first's text's pixels) become one; then the
    translated movie is gone through again, and a cue's time becomes the whole run of frames around it that
    have its text's pixels, up to the cues before and after it."""
    marks = []      # per cue: the places of its text (every second one), the brightness there, its frame's rows
    for start, end, rows, mask in cues:
        places = [i for i, v in enumerate(mask) if v][::2]
        flat = b"".join(bytes(row) for row in rows[top:])
        marks.append((places, bytes(flat[i] for i in places), flat))

    def like(n: int, flat: bytes) -> int:
        places, values, _ = marks[n]
        return sum(1 for i, v in zip(places, values) if -SAME < flat[i] - v < SAME) * 100 // max(1, len(places))

    groups = []     # [first cue, last cue] of one text
    for n, cue in enumerate(cues):
        if groups and cue[0] - cues[groups[-1][1]][1] <= 1.5 and like(groups[-1][0], marks[n][2]) >= SURE \
                and like(n, marks[groups[-1][0]][2]) >= SURE:
            groups[-1][1] = n
        else:
            groups.append([n, n])
    seen = [[] for _ in groups]     # per text: the times of the frames it is in
    for seconds, rows in en.frames():
        near = [g for g, (first, last) in enumerate(groups)
                if cues[first][0] - REACH <= seconds <= cues[last][1] + REACH]
        if not near:
            continue
        flat = b"".join(bytes(row) for row in rows[top:])
        for g in near:
            if like(groups[g][0], flat) >= LIKE:
                seen[g].append(seconds)
    out = []
    for g, (first_cue, last_cue) in enumerate(groups):
        start, last = cues[first_cue][0], cues[last_cue][1] - frame
        low = cues[groups[g - 1][1]][1] if g else 0.0
        high = cues[groups[g + 1][0]][0] if g + 1 < len(groups) else 1e9
        for t in sorted((t for t in seen[g] if low <= t < start), reverse=True):    # back, without a gap
            if start - t > GAP:
                break
            start = t
        for t in (t for t in seen[g] if last < t < high):
            if t - last > GAP:
                break
            last = t
        if out and start < out[-1][1]:
            start = out[-1][1]
        out.append((start, last + frame, cues[first_cue][2], cues[first_cue][3]))
    return out


def write_cues(folder: Path, name: str, film: Film, cues, top: int, per_sheet: int = 12) -> None:
    folder.mkdir(parents=True, exist_ok=True)
    with open(folder / f"{name}.csv", "w", newline="", encoding="utf-8") as out:
        writer = csv.writer(out)
        writer.writerow(["cue", "start", "end"])
        for i, (start, end, _, _) in enumerate(cues, 1):
            writer.writerow([i, f"{start:.3f}", f"{end:.3f}"])
    # the pictures: the lower part of the frame at twice its size, a number beside it
    crop = film.height - top
    for sheet in range(0, len(cues), per_sheet):
        group = cues[sheet:sheet + per_sheet]
        width = film.width * 2 + 60
        rows = []
        for i, (start, end, frame, _) in enumerate(group, sheet + 1):
            block = [bytearray(width) for _ in range(crop * 2 + 4)]
            for y in range(crop):
                line = bytes(frame[top + y])
                doubled = bytearray(len(line) * 2)
                doubled[0::2] = line; doubled[1::2] = line
                block[y * 2][60:] = doubled
                block[y * 2 + 1][60:] = doubled
            label(block, 2, 4, str(i), 3)
            label(block, 2, 26, f"{start:.1f}", 2)
            rows += block
        png_grey(folder / f"{name}_{sheet // per_sheet + 1:02}.png", width, len(rows), rows)


def subtitles_job(job):
    original, translated, index, out, first = job
    jp, en = film_at(Iso(original), index), film_at(Iso(translated), index)
    cues, top = find_cues(en, jp)
    name = f"MOVIE{first + index:03}"       # the PC game's name for it
    write_cues(Path(out), name, en, cues, top)
    template = Path(out) / f"{name}.txt"
    if not template.exists():               # where the text is typed: never written over
        template.write_text("".join(f"{i}\n\n\n" for i in range(1, len(cues) + 1)), encoding="utf-8")
    return index, len(cues), en.duration


def differs(a: Film, b: Film) -> bool:
    for (wa, la, _, _), (wb, lb, _, _) in zip(a.video[:40], b.video[:40]):
        if la != lb or a.iso.read(MOVIES, wa, la) != b.iso.read(MOVIES, wb, lb):
            return True
    step = max(1, len(a.video) // 60)
    for (wa, la, _, _), (wb, lb, _, _) in zip(a.video[::step], b.video[::step]):
        if la != lb or a.iso.read(MOVIES, wa, la) != b.iso.read(MOVIES, wb, lb):
            return True
    return False


def read_text(path: Path) -> dict:
    """The typed text: a cue's number (or N-M) alone on a line, then its lines: (first, last) -> text. As SubRip
    has it, a line of digits is a cue's number only at the start or after an empty line (the typed text has no
    line of times after it to tell by); anywhere else it is a line of the cue's text."""
    if not path.is_file():
        raise InputError(f"{path}: not a file: give the typed text (MOVIEnnn.txt, as `subtitles` writes it)")
    try:
        text = path.read_text(encoding="utf-8-sig")
    except UnicodeDecodeError:
        raise InputError(f"{path}: not UTF-8 text: save the typed text as UTF-8") from None
    cues = {}
    number = None
    fresh = True        # at the start, or after an empty line: where a cue's number can be
    for line in text.splitlines():
        line = line.rstrip()
        first, _, last = line.strip().partition("-")
        if fresh and first.startswith("@"):     # times given by hand, for a subtitle the finder missed
            try:
                number = ("@", float(first[1:]), float(last))
            except ValueError:
                raise InputError(f"{path}: '{line.strip()}' is not a line of times: write @START-END in seconds, "
                                 "as @48.0-51.3") from None
            cues.setdefault(number, [])
        elif fresh and first.isascii() and first.isdigit() and (not last or last.isascii() and last.isdigit()):
            number = (int(first), int(last or first))
            cues.setdefault(number, [])
        elif line and number is not None:
            cues[number].append(line)
        fresh = not line
    return {n: "\n".join(lines) for n, lines in cues.items() if lines}


def read_timings(path: Path) -> dict:
    """The timing table `subtitles` wrote: cue -> (start, end) in seconds."""
    if not path.is_file():
        raise InputError(f"{path}: not a file: give the timing table (MOVIEnnn.csv, as `subtitles` writes it)")
    try:
        with open(path, newline="", encoding="utf-8-sig") as source:
            return {int(r["cue"]): (float(r["start"]), float(r["end"])) for r in csv.DictReader(source)}
    except (KeyError, TypeError, ValueError):   # a column is not there, a row is short, a value is not a number
        raise InputError(f"{path}: not a timing table: its first line must be cue,start,end and each line after "
                         "a cue's number and its two times in seconds (MOVIEnnn.csv, as `subtitles` writes it)") from None


def stamp(seconds: float) -> str:
    ms = max(0, round(seconds * 1000))
    return f"{ms // 3600000:02}:{ms // 60000 % 60:02}:{ms // 1000 % 60:02},{ms % 1000:03}"


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    commands = parser.add_subparsers(dest="command", required=True)
    c = commands.add_parser("list"); c.add_argument("iso")
    c = commands.add_parser("frames"); c.add_argument("iso"); c.add_argument("movie", type=int); c.add_argument("out")
    c.add_argument("--every", type=int, default=15); c.add_argument("--from", dest="start", type=float, default=0)
    c.add_argument("--to", dest="end", type=float, default=1e9)
    c = commands.add_parser("subtitles"); c.add_argument("original"); c.add_argument("translated"); c.add_argument("out")
    c.add_argument("--movie", type=int, action="append"); c.add_argument("--jobs", type=int, default=1)
    c.add_argument("--first", type=int, default=0,
                   help="the PC movie's number that the disc's first is: 0 for disc 1, 100 for disc 2")
    c = commands.add_parser("srt"); c.add_argument("timings"); c.add_argument("text"); c.add_argument("out")
    c.add_argument("--offset", type=float, default=0.0); c.add_argument("--scale", type=float, default=1.0)
    args = parser.parse_args()
    try:
        return run(args)
    except (InputError, OSError) as error:
        print(failure(error))
        return 1


def run(args) -> int:
    if args.command == "list":
        for i, film in enumerate(films(Iso(args.iso))):
            print(f"{i:2}  at {film.offset:#010x}  {film.size:9} bytes  {film.width}x{film.height}  "
                  f"{len(film.video):5} frames  {film.duration:7.2f} s  {film.codec.decode()}  "
                  f"sound {film.rate} Hz x{film.channels} {film.bits} bits")
    elif args.command == "frames":
        film = film_at(Iso(args.iso), args.movie)
        out = Path(args.out)
        out.mkdir(parents=True, exist_ok=True)
        for n, (seconds, rows) in enumerate(film.frames()):
            if seconds > args.end:
                break
            if seconds >= args.start and n % args.every == 0:
                png_grey(out / f"movie{args.movie:02}_{seconds:07.2f}.png", film.width, film.height, rows)
    elif args.command == "subtitles":
        a, b = films(Iso(args.original)), films(Iso(args.translated))
        if len(a) != len(b):
            raise InputError(f"{args.original} has {len(a)} movies and {args.translated} {len(b)}: give the same "
                             "disc (1 or 2) of the original and of the translation")
        for i in args.movie or []:
            if not 0 <= i < len(a):
                raise InputError(f"{args.original}: no movie {i}: it has movies 0 to {len(a) - 1}")
        which = args.movie if args.movie else [i for i in range(len(a)) if differs(a[i], b[i])]
        jobs = [(args.original, args.translated, i, args.out, args.first) for i in which]
        if args.jobs > 1:
            import multiprocessing
            with multiprocessing.Pool(args.jobs) as pool:
                results = list(pool.imap_unordered(subtitles_job, jobs))
        else:
            results = [subtitles_job(job) for job in jobs]
        for index, count, duration in sorted(results):
            print(f"movie {index:2}: {duration:7.2f} s, {count} cues")
    else:
        text = read_text(Path(args.text))
        times = read_timings(Path(args.timings))
        timed = []
        for key, words in text.items():
            if key[0] == "@":
                timed.append((key[1], key[2], words))
            elif key[0] not in times or key[1] not in times:
                print(f"cue {key[0]}-{key[1]}: not in {args.timings}")
            else:
                timed.append((times[key[0]][0], times[key[1]][1], words))
        lines = []
        n = 0
        for start, end, words in sorted(timed):
            n += 1
            lines.append(f"{n}\n{stamp(start * args.scale + args.offset)} --> {stamp(end * args.scale + args.offset)}\n"
                         f"{words}\n")
        Path(args.out).parent.mkdir(parents=True, exist_ok=True)
        Path(args.out).write_text("\n".join(lines), encoding="utf-8")
        print(f"{args.out}: {n} subtitles")
    return 0


if __name__ == "__main__":
    sys.exit(main())
