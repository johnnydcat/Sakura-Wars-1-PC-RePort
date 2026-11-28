# English patch: pictures with text, sounds, and the movies' subtitles

The message text is another part of the work. This is about what text can't reach: the pictures that have words
drawn in them, the sounds, and the movies. Nothing of the game's or of the Saturn translation's is in this repository; the
tools below read your own copies and write to a folder of yours outside it.

## How it works in the game

Start the port with `-english` (`PortOptions::english`). Then:

- a file the game opens to read is taken from the game folder's `ENGLISH` folder if it is there, by the same
  relative path (`ENGLISH\SAKURA1\TITLE\TITLE1.SPR` for `SAKURA1\TITLE\TITLE1.SPR`). This is in
  `port/english_assets.cpp`: `compat/port_win.h` gives the game's calls that open a file to the port's functions
  there, and all of them ask one function, `PortEnglishPath`, which file to open. `game/` is not changed. The
  next part has the rules.
- a movie `MOVIE\MOVIEnnn.MPG` is subtitled from `ENGLISH\MOVIE\MOVIEnnn.srt` (SubRip, UTF-8) if it is there:
  `port/movie.cpp` stretches the frame to its size on the screen on a surface of its own, has the text of the
  moment drawn on it (white, edged in black, centred at the bottom, wrapped to the movie's width), and puts that
  on the screen.

## Which files are replaced

Every way the game opens a file, and what goes through it:

| the game calls | for | replaced |
|---|---|---|
| `CreateFile` to read (`FileOpenPath`, mode 0, in `game/src/text_00414130.cpp`) | all the data: pictures (`.SPR`), scripts and message tables (`MACRO`), maps and battle data (`.DAT`), a sound's first 2,048 bytes (`StreamReadHeader`), a `.BMP`'s header; and the saves | yes: `Port_CreateFileA`; not the saves |
| `CreateFile` with no access (`FileExistsPath`) | whether a file is there (`FileFind`, `FileExists`), and a disc's `DiskN.id` | yes, so a file that is only in `ENGLISH` counts as there; not `DiskN.id` |
| `CreateFile` to write (`FileOpenPath`, mode 1), `CopyFile`, `DeleteFile` | the saves and the settings (`save\system.dat`, `key.dat`, `minigame.dat`, the `.sav` files) | never |
| `mmioOpen` (`StreamOpenFile`, `SeLoadWave` in `game/src/text_00411E80.cpp`) | a sound's data: the music (`sakura1\bgm`), the voices (`sakura1\voice\NNNN.wav`, `sakura2\voice`, `sakura3\voice`), the sound effects (`se`, `system\se`) | yes: `Port_mmioOpenA` |
| `LoadImage` from a file (`LoadBitmapFile` in `game/src/text_00405390.cpp`) | a `.BMP` picture (`LoadPicture` tries it when the file does not load as a `.SPR`) | yes: `Port_LoadImageA` |
| DirectShow's `RenderFile` (the movie player) | `MOVIE\MOVIEnnn.MPG` | yes: the port plays the movies itself (`port/movie.cpp`) and asks `PortEnglishPath` |
| `fopen` (`game/src/text_0040D410.cpp`) | `UnitBG.DEF`, `UnitAnm.DEF`: lists the debug menu reads, which the game does not come with | no |

The game uses no other way (no `OpenFile`, `_lopen`, `PlaySound`, or a DirectSound or ACM call that takes a file's
name; the registry is answered by the port).

The rules, in one place (`GamePath`, `Look` and `Find` in `port/english_assets.cpp`):

- only with English on (`-english`, or `language = english` in `SAVE\port.ini`). With Japanese, no path is looked
  at and nothing is looked for.
- only a file opened to read, or asked whether it is there. Nothing is ever written under `ENGLISH`.
- the stand-in must be there: `ENGLISH\<path>` for the game's `<path>`.
- the path is the file's place in the game's folder. The game names a file three ways: by that path as it is,
  after the install folder (`.\`, which is the game's folder in the port), and after a CD drive's root
  (`D:\`, for a file left on the disc). All three give the same stand-in, and so does a full path of a file
  under the game's folder. The case, `/` for `\`, `.\` and `..`, a short `NAME~1` form and spaces at the end
  make no difference. A file anywhere else is opened as it is.
- never the saves and the settings: nothing of `SAVE` is replaced, read or written.
- never a disc's `DiskN.id` (by it the game tells which disc is in a drive), and nothing of `ENGLISH` itself.
- an English message table (it starts with `SW1E`: `port/english.cpp`) has the path of the game's table it goes
  with and is not a stand-in: the game reads its own table, and the port the English one beside it.
- a sound the game could not play is not used: see below.
- a file is looked into once (for `SW1E`, and a sound's format); what was found counts until the game is closed.

`port.log` (`-log`) names each stand-in once, the first time it is read: `english: ENGLISH\sakura1\voice\0120.wav`.

## Sounds

A sound is replaced as any other file: `ENGLISH\sakura1\voice\0120.wav` for the voice `sakura1\voice\0120.wav`.
The game reads a sound in two steps, its first 2,048 bytes with `CreateFile` and its data with `mmioOpen`; both
now get the same file.

The game's own sounds are of two formats: MS ADPCM (format tag 2; 22,050 Hz, mono, and stereo for the music),
which Windows' ACM converts as it plays, and PCM (22,050 Hz, 16 bits, mono; one at 44,100 Hz). A stand-in may be
either, at its own rate and length. What it must keep, because of how the game reads it (`StreamReadHeader`,
`StreamOpenAcm`, `StreamCreateBuffer`):

- a RIFF WAVE file whose `fmt ` chunk comes first (`WAVEfmt ` at byte 8), and whose `data` chunk starts in the
  first 2,048 bytes. The game does not walk the chunks: it looks for the letters `data` from the format on, so
  no chunk before the data may have those four letters in it. Chunks between the two (`fact`, `LIST`) are fine
  otherwise;
- PCM: mono or stereo, 8 or 16 bits, 8,000 to 48,000 Hz, with the block size and the bytes a second that go
  with those. 16 bits is the one to use: the game fills what it has not written yet with zeros, which is silence
  only at 16 bits;
- another format: one Windows' ACM converts to PCM within the same limits (MS ADPCM as the game's own);
- some data, and no more of it than the file has;
- a path of at most 127 letters (`mmioOpen`'s limit).

A stand-in that fails one of these is not used. The game's own sound is played, and the log says which rule:
`english: ENGLISH\sakura1\voice\0121.wav is not used, the game's own sound is played: it is not of 8 or 16 bits`.
(The game itself checks none of this: with a format DirectSound refuses it would use a buffer it did not get.)
All 4,589 of the game's own sounds pass the check.

Not checked, to know when making a sound:

- the game reads a streamed sound (the music, the voices, most sound effects) to the end of the file, not to
  the end of the `data` chunk, and stops it when the data's length has played, to within a frame or so: a tag
  after the data may be heard as a click. Save without tags at the end.
- music that loops has the letters `loop` and a 32-bit number right after the `data` chunk's size, before the
  sound itself and not counted in that size. The number is where the loop goes back to: for PCM in bytes of the
  data, for ADPCM in bytes of the converted sound divided by (channels x rate / 22,050). Without `loop` the
  music plays once and stops. (Read from the code; no looping stand-in was tried.)
- the length is free where the game only waits for the voice to end, or does not wait at all: a message's
  voice plays until it ends or the next voice stops it, and the mouth moves by the voice's play position
  while it lasts. The ending is the exception: its pictures and lines are timed by the play position of what
  it plays as a voice (`sakura1\bgm\otome.wav`, `sakura1\voice\6003.wav`: `EndingStep`), so a sound of
  another length or tempo there puts them out of step.
- the sound effects the game keeps in memory (`SeLoadStatic`: the menus' `sakura1\system\se\TE00` to `TE16`,
  and the minigames' and the battles' lists) are read whole when they are loaded, chunk by chunk as a RIFF file
  is meant to be read; the same rules hold for them.

## The .SPR files (`tools/spr.py`)

2,059 files under `SAKURA1`, `SAKURA2`, `SAKURA3`. Big-endian.

| | |
|---|---|
| 0x000 | `SEGA SPRED 02.0M` (two files: `02.00`) |
| 0x010 | 15 chunks: offset, size, id, 0 (32 bits each). They follow one another without gaps. |
| chunk 1 | the palette: 16 bytes, then 2,048 colours of 16 bits. Only read for pictures of kind 0. |
| chunk 2 | the pictures: count, size mode (1: as they are; else doubled), kind, 10 bytes not read; a 16-byte record a picture (width, height, format, palette: 16 bits; offset from the end of the records, packed size: 32 bits); the pixels, each picture's from a multiple of 8. |
| chunks 3, 4, 5 | units (pictures put together from parts) and animations |
| chunks 6 to 9, 11 | a bust-up's poses, eyes and mouths |
| chunk 10 | the faces |
| chunk 12 | hit areas |
| chunk 13 | a battle map |

All but one file are kind 1: pixels of 16 bits, little-endian (bit 15 transparent, then red, green, blue of 5
bits), packed with LZSS (format 0x15): a 4,096-byte window that starts as zeros and is written from 0xFEE; flag
bytes, bits from the lowest, 1: a byte as it is, 0: two bytes, a position (12 bits) and a length - 3 (4 bits).
One file (`SAKURA2\UNIT\PL_SP\GKORAN\BE_JCZ2.SPR`) is kind 0, 8 bits a pixel through the palette, doubled.
In 41 files the first record is not a picture's (the game never asks for it), and one file
(`SAKURA2\EVENT\MAP19\EV19S03.SPR`) has no table at all; they are left as they are.

`spr.py decode` gives a PNG (RGBA; one picture, or a sheet of all of them with a `.guide.png` that shows their
frames and numbers) and a sidecar `.json`: the pictures' places on the sheet, the formats, and the whole original
file. `spr.py build WORK OUT` makes a `.SPR` for every sidecar whose PNG no longer matches, replacing only the
pictures that changed; everything else in the file is the original's, byte for byte. A picture it can't use (a
PNG of another size, of 16 bits a channel or interlaced, cut short, without its sidecar, or with a damaged one) is
named with what is wrong and what was expected; that file's `.SPR` is not written (one written by an earlier build
stays as it is), the others are built, and `build` ends with the count of those left out and an exit code of 1.

Round trip (`spr.py roundtrip`): every picture decoded, written to a PNG, read back and packed again. A file left
unedited comes out byte-identical always (unchanged pictures keep their bytes). Packed again by force, the files
made with the usual packer (Okumura's LZSS.C, with a last flag byte even when nothing follows it) come out
byte-identical too; the rest (the bust-ups of `NC`, and others packed with another program) come out with other
bytes that unpack to the same pixels. The run over all 2,059 files (2026-11-25): 1,992 files byte-identical
after every picture was packed again (66,558 pictures); 66 files (2,613 pictures: 61 of `SAKURA1\NC`, 3 of
`SAKURA1\SYSTEM`, one each of `BG` and `ICATCH`) with the same pixels from other bytes; 1 file not tried (the one
of kind 0). No file came out with a pixel changed.

## The set to redraw (`tools/english_set.py`)

    python tools/english_set.py GAME OUT --saturn-jp ORIGINAL_DISC1.iso --saturn-en TRANSLATED_DISC1.iso
                                [--saturn-jp2 ORIGINAL_DISC2.iso --saturn-en2 TRANSLATED_DISC2.iso]

writes `OUT\pc\<path>\NAME.png` and `.json` for the 143 files found to have text (1,404 pictures; found by looking
at every picture of the folders with screens and menus: the list, with what each is, is in the tool), the Saturn
game's pictures that go with them (`OUT\saturn_en`, `OUT\saturn_jp`: see below), `index.csv` and `index.html`,
which have for each PC file its Saturn pictures or the reason there is none. With both discs of the Saturn game,
86 of the 143 files have a reference (2026-11-26). Then:

1. edit the PNGs (any editor; keep the size; RGBA; see the rules at the top of `index.html`);
2. `python tools/spr.py build OUT\pc GAME\ENGLISH`;
3. start the port with `-english`.

The installer does step 2 for you: name `OUT\pc` as the pictures' folder on its English page (or
`tools/install.py --english-pictures OUT\pc`), with an install or when adding English to a game the port is in.
It also copies a folder of `.srt` subtitles to `GAME\ENGLISH\MOVIE` (`--english-subtitles DIR`). See README,
"Installing the English".

An edit must keep the PNG's size and each picture's place on a sheet. Colours are free (5 bits a channel are
kept); a pixel is transparent or not (alpha under 128: transparent); pure cyan is the game's colour key.
PNGs read: 8 bits a channel, grey, RGB, palette or with alpha, not interlaced.

## The Saturn discs (`tools/saturn_iso.py`, `tools/saturn_film.py`)

`saturn_iso.py diff` compares two discs' data tracks file by file. The English translation (v2.1) against the
original, 1,785 files a disc:

| | disc 1 | disc 2 |
|---|---|---|
| text tables (`nnnnTBL.BIN`, `MnnMES.BIN`) | 69 | 69 |
| fonts (`nnnnKNJ.BIN`, `MnnMES.FNT`) | 69 | 69 |
| programs, some with pictures inside (`SAKURA`, `LOGO.SH2`, `SLG.BIN`, `0SLG.BIN`, `WKLnn.BIN`, `HANAMAIN.BIN`, `MINI*.BIN`) | 25 | 26 |
| pictures (`TITLEn.BIN`, `LOAD.BIN`, `LOADBGR.DAT`, `ICATALL.DAT`, `OMALL.DAT`, `FUKAGAWA.BIN`, `TMAPSP.BIN`, `xx_CG.BIN`, `BG1211..1213.BIN`, `FACEnn.BIN`) | 36 | 33 |
| movies (`SAKURA4`) | 1 | 1 |
| not a change (`SAKURA5`) | 1 | 1 |
| | 201 | 199 |

`SAKURA5` is not the subtitles: on the original its entry points past the end of the data track (it stands for
the audio track), and the translation's image has that track's sound where the entry now points.

Pictures worked out: the full-screen ones (`TITLEn.BIN`, `LOAD.BIN`): 256 colours of 15 bits (blue highest), at
0x200 a map of 40x28 cells (32 bits: twice the cell's number), from 0x1380 the cells, 8x8, a byte a pixel.
The others are drawn by `tools/saturn_pic.py` (`set`, which `english_set.py` calls; `streams` and `probe` to look
into a file), in greys but for the ones that have their colours with them:

- The programs and the `.DAT` files pack their pictures with one routine (the one the minigames' fonts are packed
  with). `ICATALL.DAT` and `OMALL.DAT` are packed pieces, each from a multiple of 0x800; `LOADBGR.DAT` is one: the
  loading screen, 320x224 at 16 bits a pixel.
- `LOGO.SH2`: seven caution screens and two staff screens (a piece of 8x8 cells of 4 bits a pixel, then a piece of
  40x28 32-bit cell numbers), the title menu's words (16x16 glyphs of 4 bits), the playbill window (208 wide, 8
  bits). `SAKURA`: two window frames (224 and 112 wide, 4 bits) and the system menu's and options' words (glyphs).
  `ICATALL.DAT`: the trust display's plates (144 wide, 8 bits) and words, the eye-catch menu's words. Of
  `OMALL.DAT` the translation changed two fonts only.
- The battles (`WKLnn.BIN`, `FACEnn.BIN`): sheets with a table (a count; 16 bytes a picture: width, height, 4 for 8
  bits a pixel or 0 for 4, a colour number, place, size), most as they are, the units' and special attacks' names
  packed, a set a battle. The changed ones are drawn once each: `battle_panels`, `battle_names`.
- The minigames (`MINI*.BIN`, `HANAMAIN.BIN`): rows of 4 bits a pixel with no table found; each run of bytes the
  translation changed is drawn at the width that fits its rows best. The words can be read; parts come out cut,
  sheared or as noise.
- The endings' `xx_CG.BIN`: blocks of 256 colours, cell numbers and 8x8 cells of 8 bits; the translation changed
  one small block (`ending_text`).

Not worked out: `BG1211..1213.BIN` (8x8 cells of 8 bits from 0x40, the writing can be seen in them, but neither
their order on the screen nor their colours are in the file); the labels' part of `TMAPSP.BIN` and `FUKAGAWA.BIN`;
the packed strips of pictures of several widths that have no table (`SAKURA` at 0x5AE38 and 0x5E190, `LOGO.SH2` at
0x25410: the logo's pieces and the other frames are probably there).

### Movies

`SAKURA4` is Sega FILM files one after another, each starting on a sector: 31 on disc 1, 19 on disc 2, 288x144
Cinepak at 24 or 30 frames a second, 32 kHz sound. The translation has no subtitle text or timing table: it
encoded the movies again with the words drawn in the picture (each movie keeps its place and length; 19 of the 31
differ on disc 1, 13 of the 19 on disc 2: the ones `saturn_film.py subtitles` lists, each with at least one
subtitle found).

The PC's movies are the same ones, in the same order and at the same lengths within a few tenths of a second:
disc 1's Nth is `MOVIE0NN.MPG`, disc 2's `MOVIE1NN.MPG` (576x288 MPEG-1 at 23.976 or 30 frames a second; the PC
has no `MOVIE022`, and `MOVIE119`, `MOVIE120` and `REDLOGO` are its own). The 32 subtitled ones were compared
frame by frame with the PC's (the brightness of an 18x6 grid, the PC's decoded with pl_mpeg; first, middle and last
third of each): the PC's times are the Saturn's within 0.15 s, most within 0.03, with no drift. So the Saturn's
times are used as they are.

`saturn_film.py subtitles ORIGINAL.iso TRANSLATED.iso OUT [--first 100]` decodes each changed movie from both
discs (brightness only), finds the frames where the translated one has text the original hasn't, and writes for
each movie `MOVIEnnn.csv` (cue, start, end), `MOVIEnnn_NN.png` (each cue's part of the picture, numbered) and
`MOVIEnnn.txt` to type the text into. `saturn_film.py srt MOVIEnnn.csv MOVIEnnn.txt GAME\ENGLISH\MOVIE\MOVIEnnn.srt`
joins them. The finder also takes some changes of picture for text and cuts a subtitle in two where the scene
changes under it: a cue left empty in the `.txt` is dropped, and `N-M` joins cues. In the `.txt` a number is a
cue's only at the start or after an empty line, as in SubRip: type the text on the lines right under the number,
and a line of the text that is only a number (`1920`) stays text. `@48.0-51.3` as the number line is a subtitle
timed by hand, in seconds; the `.srt` is written in the order of the times.

After the comparison the finder goes through the translated movie again for each cue's whole time (the frames
whose pixels, at the places of the cue's text, are the cue's), up to the cues before and after it. It is still not
complete: it loses a text over a bright picture that moves fast (the two movies' frames are not the same ones one
for one there, and everything differs), and over a still picture it can take lines that follow each other for one
cue. Found so and timed by hand: the opening song's second half and five lines of `MOVIE109`.

State (2026-11-26): the cues of all 32 movies are typed (outside the repository) and 29 `.srt` files made (for
three movies no subtitle was found in the cues); two were checked on screen with the port, every sample showing
the subtitle expected at its time (samples 0.5 s and 1 s apart). No picture is redrawn yet.

Given something that is not what they read (a folder that is not the game's, a file that is not a disc image or
is cut short, a file that is not there), the four tools end with one line that names it and says what was
expected, and an exit code of 1.
