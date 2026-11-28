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

The installer runs it for you (README, "Installing the English"): in the same install as the port, with its
English page ticked, or into a game the port is installed in already (the Source page's "Add English to a game
the port is installed in"; `tools/install.py --add-english FOLDER`). It takes the same discs, your `--extra` and
`--strings` files, and can also copy your subtitles and build your pictures into `ENGLISH`, and set the game to
start in English. Run again, it makes the text again.

## What is covered

Counts of 2026-11-26, PC game against translation v2.1. The PC scenes 0107, 1008 and 1009 have no Saturn
counterpart (leftovers that the game never reaches) and are left out.

### Story messages (`MACRO\SSSSTBL.BIN`, 56 scenes, 39,358 messages)

| How the English was found | Messages |
|---|---|
| the Saturn message of the same scene and number has the same Japanese text | 24,855 |
| another Saturn message has the same Japanese text (another number, another scene, or a battle's) | 12,499 |
| the nearest Saturn text is the same line reworded (see below) | 1,319 |
| the nearest Saturn text is the same line with one word replaced by another (see below) | 57 |
| **in English** | **38,730 (98.4%)** |
| the nearest Saturn text is the same line with two or more words replaced (see below) | 0 |
| a piece of a longer Saturn line (the PC cut a line in two for its voices) | 270 |
| a Saturn line with more added | 46 |
| nothing like it on the Saturn | 312 |
| **left in Japanese** | **628** (about 120 different texts) |

A message's number is *not* enough to match by: 27,678 PC messages have a Saturn message of their number, but
for about 2,800 of them it is another line (items and their descriptions renumbered, lines moved), so every
match is by text.

The block numbered 60000 and up: the PC adds it to every scene of chapters 8 to 10 (11,386 messages there, 1,758
different texts; they are voiced on the PC). They are the Saturn's lines of those chapters under other numbers
(10xxx and 5xxxx, in whichever scene has them): 9,543 are found with identical text, 1,304 reworded and 40
with one word replaced; 499 stay Japanese, of which 299 have nothing like them on the Saturn (about 50 different
texts: lines written for the PC version).

### The reworded lines

A PC line that no Saturn line equals is compared with the Saturn line most like it (the Saturn's Japanese text
is its glyphs turned into the PC's characters: see the formats below). Where at least 80% of each is in the
other, the two are taken for one line, and what differs decides:

- **Only glyphs not known** (the Saturn line has a character that no shared message gave a PC character for, 62
  pictures of 1,713): the same line. 246 messages; they are counted with the identical ones above.
- **Reworded**: endings, particles, punctuation, a word written in kana or with another character of the same
  place, a word more or less (the PC's text follows what the voices say). 1,328 messages with the battles',
  222 different lines. They get the Saturn line's English.
- **One word replaced by another**: a name where the Saturn has a title, a brooch for a pendant, "soon" for
  "in the autumn", and one line used for three choices with another word in each. 57 messages, 20 different
  lines (`word` in the tool's counts). The Saturn's English says the other word; they get it **all the same**
  (so the three choices' lines read alike, and the pendant is still one: `--extra` takes your own wording). What
  counts as one word: the two lines differ in one run of characters that has a word's characters on both sides
  (kanji, katakana, digits, letters: not hiragana or punctuation), and otherwise only as the reworded lines do.
- **Two or more words replaced**: such a line is **left in Japanese** and listed (`changed`); `--accept-changed`
  takes the Saturn's English for it all the same. No line of the game is one today: every line with a word
  replaced has one.

Can such a match be checked inside the PC version? Mostly not. The Saturn line a reworded PC line goes back to
is itself in the PC's text for only 92 of the 310 different pairs: for the others the PC has the reworded line
*instead* of the Saturn's. The voices do not help either: the PC's reworded lines have voice numbers of their
own (1,550 of 1,631 messages have a voice that no message matched by its text shares). What does hold is the
order: for 1,301 of the 1,631 messages the line before and the line after are matched to the Saturn lines just
before and after in the same Saturn scene, and the next-best Saturn line with another English is far less like
it. The lines where neither holds are the ones with a word replaced, above, and a few short ones.

`--ids` gives the list of what is left by scene and number; `--extra` takes your own translation of them. An
`--extra` entry can name a scene and number, or the Japanese line itself (`@= the line`), which then covers every
scene the line is in.

### Battles' and minigames' messages (`SAKURA2\MACRO\MnnMES.BIN`, 27 files, 3,765 messages)

The Saturn has 25 of the 27 files (not M27, a copy of the PC's M06, nor M13, its M12 with some lines
changed); they are matched like the story's, all together.

| | Messages |
|---|---|
| same file and number, same Japanese text | 3,422 |
| the same Japanese text elsewhere | 315 |
| the same line reworded | 9 |
| **in English** | **3,746 (99.5%)** |
| **left in Japanese** | **19** (9 of them in M13) |

### The program's own strings (menus, the save screens, the minigames' talk): a list to fill in

The PC program has 610 Japanese strings in its source, 514 outside the debug menu, and 499 of those are drawn
(the others are traces, signs the text is compared with, a window's title and the font's name). Where they are:

| Where (the game's source file) | Strings |
|---|---|
| the option menu, with the keys' and the pad's names (`text_00437650.cpp`) | 127 |
| the extras: the scenes' and movies' titles, "insert disc" (`text_00430EC0.cpp`) | 85 |
| the save menu (`text_004172F0.cpp`) | 45 |
| the trust panel: the names, the words for a change, the numbers' pieces (`text_0043E090.cpp`) | 28 |
| the title's menu: its lines (`text_00434C30.cpp`) | 7 |
| the eye-catch's menu: save, the members, go on (`text_00421090.cpp`) | 3 |
| the errors' boxes: DirectX, a file missing, not installed, already running | 5 |
| the lost children minigame's talk (`text_00450F80.cpp`) | 87 |
| the card game's talk (`text_00453680.cpp`) | 69 |
| the cooking minigame's talk (`text_00459600.cpp`) | 41 |
| elsewhere | 2 |

The three minigames' talk is in the program and not in a message table.

**The minigames' talk is taken from the translation** (`tools/english_minigames.py`): all 197 strings. On the
Saturn each minigame's talk is in its own program file, as glyph numbers into a font that is in the same file,
packed; the translation keeps that with a font of its own, two letters a glyph (the cooking minigame's texts
are plain text instead):

| Minigame | Saturn file | Texts there | PC strings they are |
|---|---|---|---|
| the cooking | `SAKURA3/MINICOOK.BIN` | 41 | 41 of 41 |
| the lost children | `SAKURA3/MINIMAIG.BIN` | 88 | 87 of 87 |
| the card game | `SAKURA3/HANAMAIN.BIN` | 70 | 69 of 69 |

How a text is read: the font is unpacked with the program's own routine (read from its code: flag bits, a
byte as it is, or a copy from up to 256 or 8,192 bytes back); a Japanese glyph is the character its picture
has in the scenes' fonts; a translated glyph is cut in two and each half is the letter of its shape (129 shapes
named, by the SHA-1 of their pixels: the tool holds the letters of the font, no text). The translation's texts
stand in the Japanese ones' order, and a Japanese text is the PC's string of the same characters, so each PC
string gets its English. The glyph that stands for a child's name or a colour becomes the PC's place for it;
the cooking's numbers go after their colons. The story's card game (`MINIHANA.BIN`, 20 short texts) is another
program: the PC draws those as pictures.

What comes from the translation goes over what `STRINGS.TXT` has; a `--strings` file goes over both.

A minigame draws its text itself, a character a step, so the port's strings never see a whole line. The game
asks the port for the English of a line before it prints it (and of the pieces the lost children minigame builds
its lines of: the names, the colours), and draws an English line's characters 12 pixels wide in the choices'
font, a line 24 pixels below the last: four English lines take what three Japanese ones took. A line of the
lost children minigame is built in 128 bytes: its English, with a name and a colour put in, must stay under
that. `-minigame N` starts in a minigame (3 the cooking, 4 the cards, 6 the lost children), for tests.

The minigames' object files (`sakura3\od\mg_*.od`, read by `MgGetString`) have **no text** to translate. Each
has a table of up to 256 strings (474 in the sixteen files), and none has a Japanese character: they are the
names of voice files (the card game's lines against each partner, and one voice in each other minigame), of
a tune and of the partner's pictures (`file.spr,number`), and the lip timings of the voiced lines (letters
`a i u e o n`, given to `MgStartTalk`). The other minigames (the shooting, the slot machine, the cleaning, the
swimming, the koi-koi menu) have no Japanese string in their source and never call `MgPrintf`: the words they
show can only be pictures. On the Saturn their programs (`MINISHOT.BIN`, `MINISLOT.BIN`,
`MINISOJI.BIN`, `MINISWIM.BIN`) differ from the Japanese ones in a block of 6 to 9 KB that reads as pictures
drawn again (runs of pixel values, not packed), in four blocks all the minigames' programs share, and, in
`MINISHOT.BIN`, in three short texts of glyph numbers: nothing the PC has a string for, so
`tools/english_minigames.py` leaves them out.

Apart from that, the Saturn translation has **no text** to take them from. The Saturn program does not hold these strings
as Shift-JIS (one of 495 is found in its files), and the translated program files hold next to no English
text: `SAKURA` 1 new string, `SLG.BIN` and `0SLG.BIN` none, each `WKLnn.BIN` 6 or 7. Its menus are pictures and
tiles, redrawn. Only two minigames have English strings in their programs (`MINICOOK.BIN` 98, `HANAMAIN.BIN` 49),
in a text encoding of their own on the Japanese side that was not worked out.

So the tool writes a list, `ENGLISH\STRINGS.TXT`: every one of the 499 strings, with the minigames' English and
for the other 302 an empty English to fill in. The port draws any text that is exactly one of them as its English (but a string of a single character: messages are drawn a character at a time, and one still in Japanese would be caught). What is filled in is kept when
the tool runs again, and `--strings FILE` takes English from another file of the format:

```
[the Japanese string]
=[the English one]
```

The text is what stands between the first `[` and the last `]`, so that spaces at its ends show (the game
centres its labels with them); `\n` is a new line (`\r`, `\t` likewise), `\\` a backslash; an empty `=[]`
leaves the Japanese. The game places a string by its Japanese length, 12 pixels a byte, a Japanese character
being two: an English text of as many letters as the Japanese has bytes stands where it stood. Strings the
program builds from pieces (`%s` and the like) are drawn as built, and are found only if the whole is listed;
the trust panel's are the exception (below). The file is UTF-8 and can hold any language the font has.

The trust panel (the eye-catch's "members" choice: a panel a member, 128 pixels of text across, three lines).
Its first side is a name and two words, each a string of the list. Its other side is three lines of numbers
that the game builds with `wsprintf` from a format (`%s`, a plus sign, `%s`; another for two digits), a
character for the kind and full-width digits: the built line is in no list. So the game tells the port what it
built and of what, and the port builds the line's English the same way: the format's English with each `%s`
replaced by the next piece's English (a format or a piece without English is taken as it is). Fill in the two
formats, the three kinds and the ten digits; a piece of one character is used only so, never drawn for a
character of the same look elsewhere. A line of English wider than the panel's 128 pixels (eight letters of
this font) is drawn with narrower letters, as narrow as it takes (fourteen letters were tried and read well). Only
the trust panel does this.

Many labels are not text at all but pictures (the battle's commands, most headings, the title menu's heading and
ribbon): those belong with the other pictures. The title menu's lines themselves are text: the seven strings of
`text_00434C30.cpp` are drawn by `DrawTitleMenu` (`WindowDrawSpriteText`, the 32-pixel font; those the game's
state calls for, four of them in the test's picture), and their English shows at the title.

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

`port/english.cpp` (tables, fonts, drawing, the strings) and the text functions of `port/win.cpp`, which ask it
for the English of each text they are given. A table is read when its first message is asked for in English,
so the language can be changed in the middle of a scene (the settings page): the next message is in the other
language. An English table has the path of the game's table it goes with; the files of the `ENGLISH` folder
that stand in for the game's own (`docs/english-assets.md`) leave it out by its first bytes, `SW1E`: the game
reads its own table. The game's source has
lines for it, each marked `PORT:`: the two places a message table is loaded and the one a message is found
(`text_00424140.cpp`), the font of a message's characters (`text_00401000.cpp`), a choice's text and font
(`text_00422800.cpp`, `text_0041B880.cpp`), the minigames' text (`text_0044A260.cpp`: `MgPrintf` and
`MgUpdateText`; `text_00450F80.cpp`: the lost children's pieces), and the trust panel (`text_0043E090.cpp`: the
lines `FormatTrustValue` builds, and the width its text is to fit in). Without `-english` each of them does what
it did.

## What is left in Japanese

`docs/english-untranslated.txt` lists the 647 messages without English by scene (or battle file) and number,
with the reason (`changed`, `part`, `longer`, `pc-only`, as in the tables above) and the Saturn message most
like each, and counts them by scene; it is what `--ids` writes. Most are one line in several scenes: the 60000
block is the same in every scene of a chapter, so chapter 8's 31 lines are 218 messages in its seven scenes,
chapter 9's 33 are 188 in six, chapter 10's 24 are 96 in four; the items' texts (20, cut from longer Saturn
lines) are in six scenes, 0202 to 0206 and 0301. Chapter 1 has 5 (the trial's scenes 0108 and 0109), the
battles and minigames 19, 9 of them in M13. Their text is
in your own `--report`. `--extra` takes translations for them.
