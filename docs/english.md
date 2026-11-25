# English

The port can show the game's text in English (`-english`). The English is not in this repository and is not
written here: `tools/english.py` takes it from **your own** copy of the Saturn version's fan translation (v2.1)
and writes it, in the port's formats, into an `ENGLISH` folder in your game folder. This page says how to make
it, what is covered, and the formats.

Pictures with text in them (title cards, name plates, some menus and battle commands) and the movies' subtitles
are another piece of work and are not touched by any of this.

## Making it

You need the PC game's folder, and the data track of both discs of the Saturn game twice: the Japanese original
and the translated one (ISO 9660 images with 2048-byte sectors, or raw 2352-byte ones).

```
python tools/english.py --pc C:\Games\Sakura1 --saturn-jp D:\Saturn\Original --saturn-en D:\Saturn\Translated
ADVcore.exe -english
```

`--saturn-jp` and `--saturn-en` are folders that are searched for `.iso` files (or one image each). The result
goes to `GAME\ENGLISH` (`--out` for elsewhere). `--report FILE` writes every message's match with its text, and
`--ids FILE` the list of what stayed Japanese; `--extra FILE` adds translations of your own (the top of
`tools/english.py` has the format). Standard library only; about fifteen seconds.

Why both Saturn versions: the PC's messages are matched to the Saturn's by their *Japanese* text, and the
English is then the translation's message of the same scene and number.

## What is covered

Counts of 2026-11-25, PC game against translation v2.1. The PC scenes 0107, 1008 and 1009 have no Saturn
counterpart (leftovers that the game never reaches) and are left out.

### Story messages (`MACRO\SSSSTBL.BIN`, 56 scenes, 39,358 messages)

| How the English was found | Messages |
|---|---|
| the Saturn message of the same scene and number has the same Japanese text | 24,855 |
| another Saturn message has the same Japanese text (another number, another scene, or a battle's) | 12,254 |
| the nearest Saturn text is the same line reworded (at least 80% of each is in the other) | 1,621 |
| **in English** | **38,730 (98.4%)** |
| a piece of a longer Saturn line (the PC cut a line in two for its voices) | 270 |
| a Saturn line with more added | 46 |
| nothing like it on the Saturn | 312 |
| **left in Japanese** | **628** (about 115 different texts) |

A message's number is *not* enough to match by: 27,678 PC messages have a Saturn message of their number, but
for about 2,800 of them it is another line (items and their descriptions renumbered, lines moved), so every
match is by text.

The block numbered 60000 and up: the PC adds it to every scene of chapters 8 to 10 (11,386 messages there, 1,758
different texts; they are voiced on the PC). They are the Saturn's lines of those chapters under other numbers
(10xxx and 5xxxx, in whichever scene has them): 9,337 are found with identical text and 1,550 reworded (the PC
changed how Ogami is addressed, and small words); 499 stay Japanese, of which 299 have nothing like them on the
Saturn (about 50 different texts: lines written for the PC version).

`--ids` gives the list of what is left by scene and number; `--extra` takes your own translation of them.

### Battles' and minigames' messages (`SAKURA2\MACRO\MnnMES.BIN`, 27 files, 3,765 messages)

The Saturn has 25 of the 27 files (not M27, a copy of the PC's M06, nor M13, its M12 with some lines
changed); they are matched like the story's, all together.

| | Messages |
|---|---|
| same file and number, same Japanese text | 3,422 |
| the same Japanese text elsewhere | 314 |
| the same line reworded | 10 |
| **in English** | **3,746 (99.5%)** |
| **left in Japanese** | **19** (9 of them in M13) |

The speaker's name: the tables have none. The field after a message's voice, which looks like a name's offset,
is its lip timing (`a i u e o n`, a `.` between characters), in both versions; the speaker is the face shown.

## How the text is shown

- A message's English text replaces the Japanese one after the game has found the message in its own table, so
  voices and lip timing are the original's. A message without English stays Japanese, in the game's own font.
- The English message font is MS Gothic with a line of 18 pixels and letters 10 wide, each in a cell of 12: the
  Japanese font is 24 high with half-width characters of 12. **Every** English message is drawn so, not only
  the long ones: the box holds three Japanese lines (72 pixels), the translation has up to four lines a message
  (as the Saturn's box did; 3,196 messages), and four lines of 18 fill the same 72 pixels. One size for all
  messages reads better than a box whose letters shrink for some of them, it is what the Saturn translation
  does, and the game needs no change for it: it steps down a line by the height the text measures and checks
  that the line fits its text area by the same number. The face and the "wait" arrow are where they were (the
  arrow is below the text area).
- A line is at most 31 characters in the translation; the PC's box takes 39 of these cells.
- The byte 0x85 is an ellipsis: three dots on the base line in one cell (the font's own ellipsis is a
  full-width, centred one). The text is Windows-1252, so `è` and the like are drawn too.
- Choices (LIPS, SELECT) are a message whose lines are the answers; they are drawn in the game's own size (24),
  centred as the game centres them. All 518 have as many lines in English as in Japanese.

## Formats

### The PC's message table (`MACRO\SSSSTBL.BIN`, `SAKURA2\MACRO\MnnMES.BIN`)

Big-endian 16-bit words. Word 0: the length in words of the pairs' area (so the number of pairs, the first one
being this header, is half of it); word 1: the offset of the lip timings. Then pairs (message number, position).
At `pairs' end + position` (words): the voice's number (0: none; 0xFFFF: number 0), the offset of the lip
timing (from word 1's place), then the text: Shift-JIS, `$$` a new line, a zero byte at its end. The game draws
it two bytes at a time. Every offset is in words of 16 bits: a table cannot pass 128 KB.

### The Saturn's (`SAKURA1/SSSSTBL.BIN`, Japanese)

The same layout, but the text is 16-bit glyph numbers, ended by a zero word, 0x0A0D a new line. Glyph `n`
(from 1) is the n-th picture of the scene's font `SSSSKNJ.BIN`: 128 bytes each, 16x16 pixels of 4 bits. Each
scene's font has its own order, but the pictures are the same from scene to scene: `tools/english.py` gives
each picture the PC's character that stands at its place in the messages both versions share (1,601 pictures),
which turns the Saturn's text into Shift-JIS to compare.

### The translation's (`SAKURA1/SSSSTBL.BIN`, translated discs)

The same again with 32-bit big-endian numbers and offsets in bytes: long 0 is half the pairs' length in bytes,
long 1 the lip timings' offset; pairs (number, position) of two longs; at `2 * long 0 + position`: the voice
and the timing's offset (16 bits each), then the text in Windows-1252, 13 a new line, 0x85 an ellipsis, a zero
at its end. The numbers and their order are the Japanese table's.

### The Saturn's battle tables (`SAKURA2/MnnMES.BIN`, both versions)

The PC's layout in 16-bit words, the text glyph numbers into `MnnMES.FNT` (0x0A0D a new line, a zero word at the
end). The Japanese font is as the scenes' (128 bytes a glyph, numbered from 1). The translation's text is glyph
numbers too, one 16-bit word a letter, the font (the same 12,240 bytes in every file) being in the order of
Windows-1252: the word is the character's code, 0x85 the ellipsis.

### The port's (`ENGLISH\MACRO\SSSSTBL.BIN`, `ENGLISH\SAKURA2\MACRO\MnnMES.BIN`)

Little-endian 32-bit: `SW1E`, the version (1), the count; then pairs (number, offset from the file's start)
sorted by number; then the texts, each ended by a zero. No size limit. A text starts with the bytes 1, 1 (the
sign that it is not Shift-JIS), has `$$` between lines, and every line is of even length (a space added),
because the game takes its text two bytes at a time.

## In the port

`port/english.cpp` (tables, fonts, drawing) and the text functions of `port/win.cpp`. The game's source has
six lines for it, each marked `PORT:`: the two places a message table is loaded and the one a message is found
(`text_00424140.cpp`), the font of a message's characters (`text_00401000.cpp`), and a choice's text and font
(`text_00422800.cpp`, `text_0041B880.cpp`). Without `-english` each of them does what it did.
