# Sakura Wars (PC) port

A port of the Windows release of *Sakura Wars* (`ADVcore.exe`, the 2006 re-release) to current systems, built from
its decompilation, [sakura-wars-1-pc-decomp](https://gitlab.com/johnny-d-cat-group/sakura-wars-1-pc-decomp). The original needs a locale emulator
(its text is Shift-JIS) and a DirectDraw wrapper such as DxWnd (it asks for an exclusive 640x480 16-bit screen).
This build needs neither.

**Status: playable, not yet played through.** Every script and every battle starts and runs; scenes, battles,
minigames, movies, saving and the theatre have been played in part, in a resizable window, on a system that isn't
Japanese, with a game pad, and on Linux with Wine; the installer's packages have installed and built it on
Windows 10, Windows 11 and Linux. See [What isn't done](#what-isnt-done).

## No proprietary files

This repository holds no file of SEGA's: not the game's program, data, artwork or icon. `game/` is the
decompilation's source (C++ written for that project). You need your own copy of the game to build (the icon is
taken from your `ADVcore.exe`) and to play (its data folders).

The same holds for the [packages](#the-packages) of the installer. The port's `ADVcore.exe` is compiled from the
game's decompiled code and carries the game's icon, so it is not handed out either: a package brings this
repository's source and a compiler, and builds the program on your computer from your own `ADVcore.exe`.

## What the port changes

The game's source in `game/` is the decompilation's, compiled as it is. Everything else is around it:

| | Original | Port |
|---|---|---|
| Compiler | Visual C++ 6.0 | Visual Studio 2017 or newer (x86), static runtime: no redistributable needed |
| Display | DirectDraw, exclusive full screen, 640x480, 16 bits | `port/ddraw.cpp`: the DirectDraw the game uses, in software, shown in an ordinary window of any size; Alt+Enter for a borderless full screen |
| Text | Shift-JIS strings through the system's code page | `port/win.cpp`: converted from code page 932 explicitly, so it reads right on any system |
| Input | DirectInput 7, reading keys even when another program has the focus; the first joystick found at the start | `port/dinput.cpp`: from the game window's own messages; a game pad through XInput (or Windows' joystick interface), plugged in at any time |
| Movies | DirectShow (MPEG-1), with a renderer built on the DirectShow base classes | `port/movie.cpp`: [pl_mpeg](https://github.com/phoboslab/pl_mpeg) (MIT, in `third_party/`) |
| Install | A registry key under `HKEY_LOCAL_MACHINE`, or it won't start | None: it runs from the folder the game's data is in |
| Timing | `GetTickCount` (15.6 ms steps), a loop that spins while it waits | A millisecond clock; the loop sleeps |
| Debug menu and trace | Compiled out of the release | Back, with `-debug` |
| Settings | The cursor's speed, the voices, the keys and the pad's buttons, in the option menu | Those, and the port's own (the window, the scaling, the volume, the pad) on a page of the same menu, kept in `SAVE\port.ini` |
| Cursor | Moved every frame but drawn again only when something else on the screen changed: about 10 times a second on a still screen (the title's menu, a message waiting) | Drawn again whenever it has moved: 60 times a second |

Sound still goes through DirectSound and the Windows audio codecs, as in the original. The port keeps a silent
buffer playing so that the sound device stays started: starting it takes Windows about half a second, in which the
game stood still and a sound's beginning was lost.

The few changes made inside `game/` are marked `PORT:`: what a current compiler needs (an inline `operator delete`,
the functions an optimiser must leave as written), the debug menu's hooks and output, the options that start in a
scene or battle, the option menu's box for the port's settings, and a handful of fixes (the cursor's redraw, two
reads the original got away with).

## Building

You need Windows, Visual Studio 2017 or newer with the C++ x86 tools and a Windows SDK, Python 3.10+, and
[ninja](https://ninja-build.org/) (`pip install ninja`).

```
python tools/configure.py --orig PATH\TO\ADVcore.exe
ninja
```

`--orig` is your copy of the original program: the unprotected `ADVcore.exe`, 1,388,544 bytes, SHA-256
`2a5c088e...dddd1d9` (the same file the decompilation builds against). The result is `build/bin/ADVcore.exe`.

### On Linux, with clang

The same Windows program can be built without Windows or Visual Studio, by LLVM's `clang-cl`, `lld-link` and
`llvm-rc` (Debian and Ubuntu: `sudo apt install clang lld llvm ninja-build python3`):

```
python3 tools/configure.py --orig PATH/TO/ADVcore.exe \
    --winsdk-include CRT/include --winsdk-include SDK/include/ucrt --winsdk-include SDK/include/shared --winsdk-include SDK/include/um \
    --winsdk-lib CRT/lib/x86 --winsdk-lib SDK/lib/ucrt/x86 --winsdk-lib SDK/lib/um/x86
ninja
```

What it can't do without is the headers and libraries of Visual C++'s runtime and of the Windows SDK (x86), which
are Microsoft's: `--winsdk-include` and `--winsdk-lib` name their folders. They can be the folders of a Windows
installation with Visual Studio (tried: Visual Studio 2019's and the SDK 10.0.16299's, read from WSL), or what
[xwin](https://github.com/Jake-Shadle/xwin) downloads from Microsoft under its licence (tried: xwin 0.10,
`xwin --accept-license --arch x86 splat --output DIR`, which gives `DIR/crt/include`, `DIR/crt/lib/x86`,
`DIR/sdk/include/{ucrt,shared,um}` and `DIR/sdk/lib/{ucrt,um}/x86`).

The game's source is Visual C++ 6's C++, and clang-cl refuses some of it. `tools/clangcc.py` compiles each of
the game's files, and where clang objects, a copy with those places rewritten (`build/clang/`; `game/` is not
touched): loop variables used after their loop, functions declared again with another result, strings given
to `void*`, some inline assembly, and the 30 functions of `config/void_results.json` (clang drops the call whose
result they leave in eax; their copy moves it there outright). The top of that file has the details.

It also keeps clang's optimiser from the one thing in the game's source that it can't be trusted with. The
decompilation defines a global with whatever type suited it (`short D_00AF5DA0[1]`) and its code reaches past
it on purpose, into what the original program had next (that one is 48 bytes of menus). To clang a global is an
object of the size its type says, and apart from every other global: of the six stores that set those menus up
it kept the last, which "overwrites the whole object", and 13 of the 27 battles crashed at their start. No
compiler flag turns that reasoning off. So `clangcc.py` compiles an optimised file in two steps, through LLVM's
assembly, and in between rewrites every use of a game global in the code as a distance from the start of the
original program's data (`port_gdata_z + 0x5A3DA0`). The three starts (constants, initialised data, zero data)
are symbols without a size that `tools/canon.py` puts in front of the game's data, so the optimiser sees what
the original program had: three blocks of memory and addresses in them, and nothing to reason from but those
addresses, which are true (the data is laid out as the original's; `canon.py` checks every address used this
way, `tools/layout.py` the result). The definitions, and the addresses in the data itself, stay as they are.

The result is another program than Visual Studio's build of the same source: see [What isn't
done](#what-isnt-done) for how far it was tried.

On Windows the same build works with LLVM for Windows and the same folders, with `--toolchain clang` (there the
default is Visual Studio); the installer's Windows package builds the port that way.

## Installing

The installer sets a game folder up from your own copy, without the DVD's installer (which wants an old
Windows) and without the registry, and builds the port's program if it isn't built.

### The packages

The [releases](https://gitlab.com/johnny-d-cat-group/sakura-wars-1-pc-port/-/releases) have the installer as one
program for Windows (`sw1port-setup-VERSION-windows-x64.exe`) and as an AppImage for Linux
(`sw1port-setup-VERSION-x86_64.AppImage`: make it executable and run it), each between 60 and 70 MB. Neither needs Python, Visual Studio or
anything else installed, and neither holds a file of the game's, the port's program included: the installer
builds that on your computer, from the source it brings and your own `ADVcore.exe`. What that takes:

- **A compiler**, which the package brings: LLVM 21.1.8's clang-cl, lld-link and llvm-rc, ninja, and
  [xwin](https://github.com/Jake-Shadle/xwin).
- **Microsoft's headers and libraries** (Visual C++'s runtime and the Windows SDK, for x86), which are Microsoft's
  and which no package brings. The installer's Build step names Microsoft's licence for them, with its link, and
  downloads them from Microsoft's servers (with xwin: about 350 MB, 800 MB on the disk) only after you have
  ticked that you accept it; nothing accepts it for you. If you have them already (a folder laid out as xwin
  lays it out), name the folder instead: then nothing is downloaded and the installer needs no network.
- **A few minutes, and about 1 GB** in a work folder: `%LOCALAPPDATA%\SW1Port` on Windows, `~/.cache/sw1port` on
  Linux (the variable `SW1PORT_WORK` names another place: its `sw1port` folder). What is downloaded and built is kept there, so installing
  again is quick and needs no download. A download that stops (the connection lost) is started again by itself,
  up to four times; what had arrived whole is kept, for those tries and for the next install. `build.log` there
  has all of the build. The last page offers to delete the folder: it isn't needed to
  play.

The program built is the clang build of [What isn't done](#what-isnt-done), optimised as Visual Studio's (`--opt o2`).
On Linux it is the same Windows program, played with Wine (see [Linux](#linux)). The AppImage wants a Linux with
glibc 2.34 and GCC 12's libstdc++ or newer (Ubuntu 22.04, Debian 12: what the compiler in it needs; its Python
needs glibc 2.17 only, and brings its own Tcl/Tk) and
FUSE to start; without FUSE,
`./sw1port-setup-*.AppImage --appimage-extract-and-run`. The Windows program is not signed, so Windows may ask
before it runs it. Both take `tools/install.py`'s command line as well
(`sw1port-setup-... SOURCE FOLDER --build --accept-ms-license`).

The window's Licenses button shows what the package carries of others (Python, the compiler and the rest) with
every licence's text, read from the package itself; `sw1port-setup-... --licenses` prints the same. The Windows
package holds one library of Microsoft's, which comes with its Python: the first page and the Licenses window say
what it is and on what terms it is passed on, and that by using the package you agree to those terms (see
[Packaging](#packaging)).

### From a checkout

Run `install.ps1` (right-click, Run with PowerShell; or `python tools/install_gui.py`; on Linux `./install.sh`)
for the installer with windows. With a port built in `build/bin` it installs that one. Without, it builds the
port itself as a package does if clang-cl, lld-link, llvm-rc and ninja are installed (and xwin, to download
Microsoft's files), and otherwise sets the game's files up and leaves the building to you.

### The steps

1. **Checks**: Python, the patch reader, the game's file list, and how the port's program is come by.
2. **Source**: the game's DVD, or a folder the game is installed in; or a game the port is installed in already,
   to add English to (see [Installing the English](#installing-the-english)).
3. **Files**: where the source is and where the game goes (an installed game can get the port in place, or be
   copied), then every one of the game's 7,083 files is confirmed against `config/files.txt` (an installation's by
   their contents; the DVD's as they are read out).
4. **Program**: if the `ADVcore.exe` found is the copy-protected one, it asks for the xdelta3 patch, naming the one
   it is known to work with (`sak.xdelta`, its size, MD5 and SHA-256), and checks what the patch makes.
5. **Build**: says that the port's program is built here and with what; shows Microsoft's licence for the headers
   and libraries the build downloads, and goes on only once you tick that you accept it (or name a folder that
   has them; or they are there from an earlier run).
6. **English**: whether to install the English resources too, and from what (see
   [Installing the English](#installing-the-english)). Left off, the install is as without this page.
7. **Requirements**: whether Windows lacks anything the port loads, with links if so (normally nothing: the port
   has its runtime built in).
8. **Install**: downloads Microsoft's files if needed, builds the port's program (with the build's output in the
   window), then writes the game's folder, and last makes the English if it was chosen.

`tools/install.py` does the same from the command line:

```
python tools/install.py D:\ C:\Games\Sakura1 --xdelta PATH\TO\patch.xdelta
python tools/install.py "C:\Program Files (x86)\SEGA\Sakura" C:\Games\Sakura1
python tools/install.py D:\ C:\Games\Sakura1 --xdelta PATH\TO\patch.xdelta --build --accept-ms-license
```

`--build` builds the port first, as the windows do (`tools/portbuild.py`). `--accept-ms-license` says that you
accept [Microsoft's licence](https://go.microsoft.com/fwlink/?LinkId=2086102) for the headers and libraries it
then downloads; without it, and without `--sdk DIR` (a folder that has them), it stops before downloading.
`python tools/install.py --licenses` prints what an installer's package carries of others, with the licences'
texts, and stops; from a checkout it says that nothing is bundled.

The source is the DVD (its drive, or a copy of its files) or a folder the game is already installed in; the script
tells which. From the DVD it reads the data out of the InstallShield cabinets (`tools/iscab.py`; every file's
checksum is checked); from an installation it copies the data and your saves. Files already there are left alone, so
it can be run again.

The DVD's `ADVcore.exe` (2,772,488 bytes) is copy-protected and is not the program this port is built from. Given
that one, the script needs an xdelta3 patch of yours that turns it into the unprotected program (`--xdelta`;
`tools/vcdiff.py` applies it, no xdelta3 needed), and checks that the result is the right one. An installation
that already has the unprotected program needs no patch. Either way the folder gets `ADVcore.original.exe`, which
is what `tools/configure.py --orig` wants, and, once the port is built, the port as `ADVcore.exe`: so install,
build, and run the script once more (or copy `build/bin/ADVcore.exe` there yourself).

### Installing the English

The installer can put the English resources ([English](#english)) into the game's folder as well, in two ways:

- **With the port**, in the same install: tick "Install the English resources" on the English page. The English
  is made after the game's files and the program.
- **Into a game the port is installed in**: the Source page's "Add English to a game the port is installed in",
  and that folder. The game's files, the saves and the settings are not touched. If the folder's `ADVcore.exe`
  was built without English, the port is built again from the installer's source (the Program and Build pages
  as for an install, with the same choices for Microsoft's files) and replaces it; `ADVcore.original.exe` stays.
  If it reads English already, those pages are skipped. Run again on a folder that has English, it makes the
  text again; what you put in its `ENGLISH` folder yourself (pictures, sounds) stays, unless a file of the same
  name is made.

The English is made on your computer from your own files; the installer brings none of it. The English page
asks for:

- **the Saturn discs**, both sets: the Japanese ones and the fan translation's (a folder that has their images,
  or one image each). They are needed for the text (`tools/english.py`).
- if you have them: **translations** of your own (files in the format `tools/english.py --extra` takes) and
  **string lists** (`STRINGS.TXT` files, `--strings`), several of each, separated by `;`; a folder of
  **subtitles** (`.srt` files named as the movies, `MOVIE000.srt`), copied to `ENGLISH\MOVIE`; and a folder of
  **pictures** you redrew (one that `tools/spr.py decode` wrote, with your PNGs), of which those you changed
  are built into `ENGLISH` (`tools/spr.py build`).
- **Start the game in English** (on by default): writes `language = english` into `SAVE\port.ini`, keeping its
  other lines. Without it, start the game with `-english` or choose English in its settings.

Next checks what can be checked at once: that each disc folder has the discs asked for (the Japanese ones'
message tables differ from the translation's, so the two the wrong way round are found), that the files are
there and are text, that the subtitles' folder has `.srt` files and the pictures' folder sidecars. The Install
page shows `english.py`'s output and how far it is. If a part of the English can't be made, the page says which
and why; the rest of the install is done, and Back and Install try again.

Which programs read English: a port built with the English code has the text `ENGLISH\STRINGS.TXT` in it (the
file `port/english.cpp` reads); one built without it (from `main`), and the game's own program, have not. The
installer looks for it in the folder's `ADVcore.exe` (`tools/install_english.py`).

`tools/install.py` does the same:

```
python tools/install.py "C:\Program Files (x86)\SEGA\Sakura" C:\Games\Sakura1 --english-jp D:\Saturn\Original --english-en D:\Saturn\Translated --english-start
python tools/install.py --add-english C:\Games\Sakura1 --english-jp D:\Saturn\Original --english-en D:\Saturn\Translated --build --accept-ms-license
```

with `--english-extra FILE` and `--english-strings FILE` (each as often as you like), `--english-subtitles DIR`
and `--english-pictures DIR`. `--add-english FOLDER` builds the port only with `--build` (or takes `--port EXE` if
that one reads English), and stops if the program there can't read English and neither is given. If the English
can't all be made, the rest stays done and the exit code is 2.

## Running

Copy `build/bin/ADVcore.exe` into your game folder (the one with `SAKURA1`, `SAKURA2`, `SAKURA3`, `MACRO`, `MOVIE`
and `SAVE`; `tools/install.py` does it), or point it at that folder:

```
ADVcore.exe [-dir FOLDER] [-scale N] [-fullscreen] [-window] [-smooth] [-english] [-japanese] [-debug] [-unlock] [-scene CCPP] [-stage N] [-var N=V] [-mute] [-nopad] [-background] [-log]
```

What the window, the sound and the pad are like is set in the game ([Settings](#settings)) and remembered. An
option here counts for the one run, over the settings, and is not written to them.

| Option | |
|---|---|
| `-dir FOLDER` | the game's folder; by default the folder the program is in |
| `-scale N` | the window is N times 640x480, in the middle of the desktop (not where it was left) |
| `-fullscreen` | start full screen (Alt+Enter switches at any time) |
| `-window` | start in a window, though the settings say full screen |
| `-smooth` | smooth scaling rather than sharp pixels |
| `-english`, `-japanese` | the port's own texts in that language |
| `-debug` | the game's debug menu (Tab, or the number pad's `/`, opens and closes it) and its trace |
| `-unlock` | unlocks what the game opens up as it is played (the title menu's post-game mode with its minigames, the extras' galleries and movies) and saves that to `SAVE\system.dat`, so once is enough |
| `-scene CCPP` | starts in a script: chapter CC, part PP, as the files of `MACRO` are named (`-scene 0102`) |
| `-stage N` | starts in battle N (0 to 26) |
| `-minigame N` or `N,MODE` | starts in minigame N (0 to 15, the game's own order: 3 the cooking, 4 the cards, 6 the lost children), in the mode given (the card game's 3 is its guided first game), for tests |
| `-var N=V` | with `-scene` or `-stage`: sets the story's variable N to V first; repeat it for several. Battle 12 needs its units' health from the battle before: `-stage 12 -var 15=100 -var 25=100 -var 35=100 -var 45=100 -var 55=100 -var 65=100 -var 75=100` |
| `-mute` | no sound |
| `-nopad` | no game pad is read (if Windows takes some other device for one and it pushes the cursor) |
| `-background` | for tests: the game keeps running while another window is active, and its window opens behind the others without becoming the active one (full screen only if `-fullscreen` says so). To play with the game going on in the background, use the setting |
| `-log` | writes the trace to `port.log` in the game's folder |
| `-english` | English, whatever the language setting says (`-japanese`: Japanese): the text, the pictures and the movies' subtitles from the `ENGLISH` folder in the game's folder: see [English](#english) |

### English

`-english` shows the story's text in English. The English is not part of this repository: `tools/english.py`
makes it from your own copy of the Saturn version's fan translation (the Japanese and the translated discs)
and your PC game, into an `ENGLISH` folder in the game's folder:

```
python tools/english.py --pc C:\Games\Sakura1 --saturn-jp PATH\TO\JAPANESE\DISCS --saturn-en PATH\TO\TRANSLATED\DISCS
```

`docs/english.md` has what is covered (98% of the story's and the battles' messages; the menus' strings are a
list for you to fill in) and the formats. The installer can do this for you, with the game or into a game the
port is installed in already: see [Installing the English](#installing-the-english).

The `ENGLISH` folder also holds the pictures and the movies' subtitles: a file there stands in for the game's
own of the same path, and a movie is subtitled from `ENGLISH\MOVIE\<name>.srt`.
[docs/english-assets.md](docs/english-assets.md) has the tools (`tools/spr.py`, the game's `.SPR` pictures to
PNG and back; `tools/english_set.py`, the 143 files to redraw, with an index; `tools/saturn_iso.py` and
`tools/saturn_film.py`, what the Saturn translation changed and where its movies have subtitles), the formats
and the steps. No picture is redrawn yet and no subtitle typed.

### Settings

The game's option menu (the title menu's fourth entry; in a scene, the menu button, Shift or the pad's Start,
or a click on the speaker's face, while a message waits; in a battle, the menu button on your turn and then
操作) has a box
the original hasn't, beside the items': 環境設定, "Settings". It opens a page of the port's settings, drawn
and worked as the game's own pages are (keys, pad or mouse): up and down choose a row, left and right change its
value, OK changes it to the next; the last row, or cancel, goes back. A change shows at once and is written to
`SAVE\port.ini`:

| On the page | In `port.ini` | |
|---|---|---|
| 画面モード / Display | `fullscreen = 0` | a window, or the borderless full screen (Alt+Enter does the same, and is remembered too) |
| ウィンドウサイズ / Window size | `scale = auto` | `auto` (the largest whole number of times 640x480 that fits the desktop), or 1 to 8; the page offers what fits |
| スムージング / Smooth scaling | `smooth = 0` | smooth scaling rather than sharp pixels (a size that isn't a whole multiple is always smoothed) |
| 整数倍表示 / Integer scaling | `integer = 0` | the picture only a whole number of times 640x480 (1920x1080: 1280x960 in the middle) |
| ウィンドウ位置記憶 / Remember window | `remember_window = 1` | the window comes back where, and as large as, it was left (`window = LEFT TOP WIDTH HEIGHT`, written by the port) |
| 非アクティブ時 / In background | `run_in_background = 0` | whether the game goes on or stops, as the original, while another program is the active one |
| 音量 / Volume | `volume = 100` | 0 to 100, over all the game's sound and the movies' |
| ゲームパッド / Game pad | `pad = 1` | off: no game pad is read |
| デッドゾーン / Pad dead zone | `pad_dead_zone = 50` | 10 to 90: how far, in percent, the stick must be pushed to count as a direction (the game's own: 50) |
| 言語/Language | `language = japanese` | `japanese` or `english`: the port's own texts (this page), and the game's if its `ENGLISH` folder is there ([English](#english)); best changed at the title, for a scene's texts are read when it starts |

The file is plain text and can be edited by hand; a line that is missing or can't be read leaves that setting at
its default. The port's texts are one table in two languages, `port/text.cpp`.

### Game pads

A pad can be plugged in at any time, and plugged in again after it was pulled out. An XInput pad (Xbox and the
like) is used if one is connected, else the first joystick Windows lists, its buttons in their own order (other
pads work as XInput ones through Steam Input). The directional pad and the left stick move the cursor, as the
arrow keys do; on a battle's map it moves twice as fast across as up and down, as the original's does (the map's
cells are twice as wide as they are high). An XInput pad's buttons, with the game's own default configuration:

| Button | |
|---|---|
| A, X | OK |
| B | cancel (held: the cursor moves faster) |
| LT, RT | skip |
| Start | the menu |
| Y, LB, RB, Back | nothing until given a command in the options' pad configuration (kept in `SAVE\key.dat`) |

### Keys the port adds

| Key | |
|---|---|
| Alt+Enter | full screen and back (remembered, as the setting) |
| F12 | saves a picture of the game's screen (640x480, exact) to `shots\shotNNNN.bmp` in the game's folder |
| F11 | records the next 10 seconds (every other frame, 300 pictures, about 270 MB) to `shots\recNN_NNNN.bmp`; F11 again stops |

### The debug menu

The game's own, from its development: six pages (Shift + Left/Right changes the page, Up/Down the row, Left/Right
the value, Enter runs the item). Among them: start any script or battle by number, the minigames, the endings, the
options, map and attack tests, "defeat all enemies", movie and sound tests, and the lists of sprites and tasks.

## Linux

The port is a Windows program and runs with [Wine](https://www.winehq.org/); the original needed a locale and a
DirectDraw workaround there too, the port doesn't. Played on a Linux desktop as the AppImage installs it: a
chapter through, with its sound, full screen (Alt+Enter) and the other display settings, and with no Japanese
font installed. Tried with Wine 10 on Ubuntu 26.04 (under WSL) by tests: the opening, the title, a new game, a
battle's opening, text, the game pad's and the mouse's input, an install on a case-sensitive disk.

- Needs: Wine with its 32-bit part, and a Japanese font for the game's text (Wine draws it with the system's).
  The game asks for MS Gothic. Where that isn't, the port looks for a fixed-width Japanese font itself (IPA
  Gothic, Takao Gothic, VL Gothic, Noto Sans Mono CJK JP and others) and sizes its text as MS Gothic's, each
  character in the place MS Gothic gives it: without that, a stand-in such as Noto Sans CJK drew the text a third
  smaller and the menus off their middle. With no Japanese font at all Wine takes another for the characters,
  and the text is placed the same way.
  `port.log` (`-log`) names the font taken.
  On Debian and Ubuntu: `sudo dpkg --add-architecture i386 && sudo apt update && sudo apt install wine
  wine32:i386 fonts-ipafont-gothic`. For the installer's windows also `python3-tk`.
- Install as on Windows: the AppImage (see [The packages](#the-packages)), or from a checkout `./install.sh` (the
  windows) or `python3 tools/install.py SOURCE FOLDER`. The Requirements step checks for Wine and the font.
  Besides the programs it writes `sakura1.sh` into the game's folder: `./sakura1.sh [options]` starts the game
  (`wine ADVcore.exe`, from that folder).
- The port's program itself is built on Windows, or on Linux with clang (see [Building](#building)); the
  installer does that by itself where it has a compiler (the AppImage brings one).
- `tools/portsend.cpp` is a small Windows program that sends a running port the test input `gamerun.py` sends
  (keys, pad buttons, clicks, a picture of the screen), for tests under Wine, where `gamerun.py` (a Windows
  debugger) doesn't run.

## Testing

`tools/gamerun.py` runs the build under a debugger. On a crash it prints the exception and the call stack with
names from the linker's map. It can take exact pictures of the game's screen and press keys or click, through
messages only the game sees (nothing is typed into other programs, and the game needn't be in front; `--pad` presses
a game pad's buttons the same way):

```
python tools/gamerun.py --seconds 40 --key 6:tab --shot 8:out/menu.png -- -debug
```

`tools/sweep.py` starts every script and every battle in turn (`-scene`, `-stage`), muted, clicking through their
messages, and lists the ones that crash, put a message box up, end, or leave the screen black, with a picture of
each (`build/sweep`). The run of 2026-11-24: all 27 battles and 58 of the 59 scripts start and run; script 0107
puts up the game's own missing-file box. That script is not part of the released game: it is a slide show of a
trade-show mode (`cesaMode`, which only the debug menu sets), and it asks for pictures and a tune the game was
never shipped with (`item100.spr` and fifteen more, `sm01m.wav`; the numbers are in the script). No script or
table leads to it. A press before its first picture skips the whole show, as the game's own rule for this
script has it, so it only shows the box when left alone, as the sweep leaves it for its first eight seconds.
`docs/to-test.md` lists what still needs playing by hand.

By default it runs the game in `build/run`: make that a folder with the game's data in it (links to your game's
`SAKURA1`, `SAKURA2`, `SAKURA3`, `MACRO` and `MOVIE` folders, and a `SAVE` folder of its own, so tests don't touch
your saves).

## Packaging

`packaging/` makes the installer's two packages. Each is one command in a git checkout, and needs Python 3.10 or
newer, git and the network, nothing else:

```
python packaging/build_windows.py       on Windows: build/package/out/sw1port-setup-VERSION-windows-x64.exe
python3 packaging/build_appimage.py     on Linux:   build/package/out/sw1port-setup-VERSION-x86_64.AppImage
```

VERSION is the tag being built, or what `git describe` says. They download what a package is made of from the
projects' release pages, each checked against a SHA-256 written in the scripts, into `build/package/dl` (kept, so
a second run downloads nothing):

| | Windows | Linux | Licence |
|---|---|---|---|
| clang-cl, lld-link, llvm-rc and clang's headers | LLVM 21.1.8's release (a 0.9 GB archive, of which these are taken) | [llvm-mingw](https://github.com/mstorsjo/llvm-mingw) 20251216's build of LLVM 21.1.8 (LLVM's own Linux programs want a `libxml2.so.2`, which current distributions lack) | Apache 2.0 with LLVM exceptions |
| ninja 1.13.2 | its release | its release | Apache 2.0 |
| xwin 0.10.0 | its release | its release | MIT or Apache 2.0 |
| Python and tkinter | the Python the script runs with (python.org's), packed by PyInstaller 6.22.3. PyInstaller and what it needs are installed into `build/package/venv-windows` at the versions, and with the SHA-256, written in `packaging/requirements-windows.txt` | [python-build-standalone](https://github.com/astral-sh/python-build-standalone)'s release 20261110: Python 3.12.16 with Tcl/Tk 9.0.4 and the other libraries it uses linked into it (`install_only_stripped`, for glibc 2.17 or newer) | PSF; for the AppImage's Python also Tcl/Tk's, OpenSSL's and the other linked libraries' own; PyInstaller's bootloader GPL with an exception for what it packs. With the Windows Python comes Microsoft's Visual C++ runtime library: see below |
| the frame | PyInstaller's one-file program | [appimagetool](https://github.com/AppImage/appimagetool) 1.9.1 and the AppImage runtime of 20251108 | MIT |

Their licences go into the package: the compiler's in `toolchain/licenses`; in `licenses`, Python's as
`Python-LICENSE.txt`, in the Windows package PyInstaller's as `PyInstaller-bootloader-COPYING.txt`, and in the
AppImage those of what is linked into its Python (python-build-standalone's `LICENSE.*.txt` files of that
release, and Tk's) and the AppImage runtime's, which names what is linked into the runtime.
The installer shows them: `tools/licences.py` lists the licence files the running package holds, whatever they
are, for the window's Licenses button and for `--licenses`, so what is shown is what is carried.
Every one of these is a release its project keeps, named by its version or date. The variable `SW1PORT_MIRROR`
may name a place, a URL, where copies of the downloads are looked for first (`build/package/dl` has them after a
build): for building where the projects' pages can't be reached.

Of this repository a package takes the files git has
under `game`, `port`, `compat`, `config`, `tools` and `third_party`, with `LICENSE` and this file, and
`packaging/common.py` stops the build unless they are all source and text: no program, no picture, no icon,
nothing with the size or the hash of the game's `ADVcore.exe`, nothing named as one of the game's files. Nothing
of Microsoft's headers and libraries is fetched or packed: xwin downloads those on the player's computer, after
the player has accepted Microsoft's licence (see [The packages](#the-packages)).

One thing of Microsoft's is in the Windows package all the same, because Python is: `vcruntime140.dll` (and
`vcruntime140_1.dll`, where that Python's files load it), the Visual C++ runtime library that python.org's Python is
built with and brings. Python's own files load it, Windows 10 and 11 do not have it of themselves, and without
it the installer would not start on a computer where no other program has installed it; so it is not left out.
It is Microsoft's "Distributable Code". Python's licence, which the package carries, says on what terms it is
passed on with Python (its "Additional Conditions for this Windows binary build": not to alter its notices, not
to use Microsoft's marks, not to run it on other systems than Microsoft's, and the like, and that who gets it
must agree to terms that protect it as Microsoft's own do), and says too that Python's own `.exe`, `.dll` and `.pyd` files have Microsoft's code linked
into them. Microsoft lists the file under "Visual C++ Runtime Files" in its
[Distributable Code for Visual Studio 2022](https://learn.microsoft.com/visualstudio/releases/2022/redistribution).
The installer tells whoever gets it: its first page names the file and says that using the installer is agreeing
to Microsoft's terms for it, and the Licenses window (and `--licenses`) says what the file is and quotes that part
of Python's licence from the package's own copy. That is a notice, not a box to tick: Python's licence asks that
those who get the file agree to such terms, and does not say in what form.
Windows' own C runtime (`ucrtbase.dll` and the `api-ms-win-*.dll` names for it) is not in the package:
PyInstaller packs a copy when it finds one beside some program on the `PATH` of the computer that builds, so
`packaging/build_windows.py` leaves it out, and stops if another library of Microsoft's would get in. It is a
part of Windows 10 and 11, which
[use their own](https://learn.microsoft.com/cpp/windows/universal-crt-deployment) whatever a program brings; a
Windows older than 10 needs it installed (Windows Update brings it). The AppImage holds nothing of Microsoft's.

In the package, `tools/package_main.py` is what starts: the installer's windows, `tools/install.py`'s command
line when there are arguments, and, in the Windows package, also the Python the build's steps run with (the
package's one program, called as `PROGRAM SCRIPT.py ...`). `tools/portbuild.py` unpacks the compiler into the
work folder, has xwin fetch Microsoft's files, copies
the source there and runs `tools/configure.py --toolchain clang` and ninja.

`.gitlab-ci.yml` runs both scripts and, for a release's tag, uploads the two packages to the project's package
registry and makes a release that links to them. A pipeline started by hand ("Run pipeline") only builds them, as
artifacts. The Windows job asks for a Windows runner (GitLab.com's hosted one, by its tag).

A release's tag is one that looks like a version (`v0.1`, `v1.2.3`, `v1.0-rc1`, `v1.0-beta-2`) **and is a protected tag**.
A protected tag is a setting of the project on GitLab, not something in the repository: it names a pattern and
says who may create tags that match it. It matters because a release's tag publishes: without the setting,
everyone who can push to the repository could push a tag and so put out a release under the project's name; with
it, only those you name can. To set it (you need the Maintainer or Owner role in the project):

1. On the project's page, in the left sidebar, open **Settings > Repository** and expand **Protected tags**.
2. Select **Add new**.
3. Select **Tag**, type `v*` and select **Create wildcard**.
4. In **Allowed to create**, select **Maintainers**.
5. Select **Protect**.

Until that is done, pushing a tag such as `v0.1` builds nothing and releases nothing: the pipeline has no job for
a tag that is not protected. Once it is done, a maintainer who pushes such a tag (`git tag v0.1`, then
`git push origin v0.1`) starts the pipeline that builds both packages and publishes the release. A tag that was
pushed before the setting was made stays without a release: delete it and push it again. A tag that does not
look like a version never makes a release, protected or not.

What the pipeline runs with is named by version and checked: the two images (Docker's `python` for the AppImage
and the upload, GitLab's `glab` for the release) by their digest; the Windows job's Python (3.12.10, python.org's
installer) by the SHA-256 in `packaging/ci_python.ps1`; PyInstaller by `packaging/requirements-windows.txt`; what
a package is made of by the SHA-256 in the scripts. The pipeline was run on 2026-11-26: by hand (both packages
built, and each installed the game, on Windows and on Linux) and by a test tag (both built, uploaded, and the
release made with its links). `packaging/ci_python.ps1 -VerifyOnly` runs only its download and check, installing
nothing.

## How it links

The decompilation names every function and global by its address in the original program (`func_0041B470`,
`D_0066DDA4`, or a real name mapped to one in `config/symbols.json`), and its files declare each other's functions
with whatever types suit them, so one function has several C++ names. `tools/canon.py` rewrites the compiled
objects before the link:

- every symbol that stands for a game address gets one name per address, so the objects link;
- an address in the middle of another file's global becomes a symbol at that global plus the distance;
- each global goes into a section named after its original address, and the gaps between them are filled with
  padding, so the linker lays the game's data out exactly as the original program had it. Code that runs past
  the end of one array into the next (a decompiled game has such code) finds what it found in the original.
  `python tools/layout.py` checks this from the linker's map.
- the start of each of the original's three blocks of data (constants, initialised data, zero data) gets a symbol
  (`port_gdata_r`, `_d`, `_z`), which the clang build's code names the game's data from (see [On Linux, with
  clang](#on-linux-with-clang)); each address named that way is checked to be where a global is laid out, and one
  that isn't (a constant the port defines itself) gets its own symbol back.
- a function that returns a `bool`, a `char` or a `short` gets a stub that widens its result to 32 bits. The
  game's callers read the whole register (`IsCrossFadeDone() == 1`), which Visual C++ 6 happened to fill and a
  current compiler doesn't: without the stubs fades ended at once and battles' opening events never ran
  (`port/narrow.cpp`). `tools/narrow_check.py` compares each stub with what the function's code in the original
  program leaves in the register; the eleven the original widens without the sign are in `config/narrow.json`.

## Keeping up with the decompilation

`python tools/sync_decomp.py PATH\TO\sakura-wars-1-pc-decomp` copies the decompilation's current source into
`game/` and merges it with the port's `PORT:` changes (a three-way merge against the revision in
`game/DECOMP_REVISION`), and rewrites `config/symbols.json`.

## What isn't done

- **Not played through.** Played in part, by hand: the opening, the title and its menu, scenes and their timed
  choices, movies, saving and loading, the theatre on foot, the post-game mode, minigames, battles (the first
  from a save through to the next scene, battle 9, two boss phases, Kohran's specials), and a chapter on Linux
  with Wine. Sound was listened to and is right.
  `docs/to-test.md` lists what is still to try.
- **Built optimised (`--opt o2`, the default), played in part**: minigames, scenes, movies, the theatre, and battles (the first
  from a save through to the next scene, battle 9, two boss phases). `--opt od` builds without optimisation. The decompiled code leans on things an optimiser doesn't keep: 30 functions are written `void` though
  their callers read what they leave in eax (one such call dropped, and an animation loop never ended).
  Two of them are battle conditions called through a table (boss health): unmarked, a battle's win event
  started at once and the battle hung. `tools/void_check.py` finds them from the original program (`config/void_results.json`); each is marked
  `#pragma optimize("", off)` in the game's source. With that, `tools/sweep.py` gives the same result for both
  builds: every script and battle starts and runs, but `0107` (the game's own missing-file message, in a script
  the released game never runs: see [Testing](#testing)). The 39 places the compiler says a variable may be used unset (C4701 and C4703)
  are reviewed: most can't happen, the rest are the original's own and are left as they are, but one that
  could follow a stray pointer (`DecodeBgFadetone`, now reading what the original read). `docs/to-test.md` has the list.
- **Game pads**: an Xbox pad by hand (its buttons, directional pad and stick, pulled out and plugged in again,
  the settings' pad switch and dead zone, the options' pad configuration); other pads through Steam Input. A pad
  that isn't XInput was not tried without Steam.
- **Linux**: played with Wine (see [Linux](#linux)), not a program of Linux's own. It can be built there, with
  clang, as a Windows program. A native one would mean replacing the window, GDI text, DirectSound and the
  Windows audio codecs, and a 32-bit Linux build of the game's source.
- **The clang build**: built optimised like Visual Studio's (`--opt o2`, the default), swept (`tools/sweep.py
  --exe ... --map ...`) with the same result as Visual Studio's, every script and battle starting but `0107`,
  and its data laid out as the original's (`tools/layout.py`); battle 4 run through its opening and its first
  commands beside Visual Studio's build, with the same trace. It is what the installer's packages build: played
  by hand so, on Windows 10 and 11 and through a chapter on Linux with Wine. Before its code named the game's data by
  address (see [On Linux, with clang](#on-linux-with-clang)), 13 of the 27 battles crashed at their start,
  and 39 functions in all had lost stores (a minigame, bosses' moves, battles' events: nothing a sweep
  reaches). That takes away what clang could make of the game's globals. It doesn't make the rest of the
  decompiled code safe from an optimiser: a local array read past its end would not be caught, and the four
  variables clang itself says are read unset (`g` in text_00421090.cpp, `lastUnit` in text_0042D8C0.cpp, `angle`
  in text_0046D500.cpp, `y` in text_004788F0.cpp) get whatever the optimiser leaves there, as with Visual
  Studio's. `--opt od` still builds it without optimisation.
- **English**: the text as far as `docs/english.md` says; for the pictures with text in them and the movies'
  subtitles the tools and the loading are there (`docs/english-assets.md`), but no picture is redrawn yet and
  no subtitle typed.

## Layout

- `game/`: the decompilation's source (`src/`, `include/`, `res/`) and the revision it is from.
- `port/`: the port's own code (`settings.cpp`, `menu.cpp` and `text.cpp`: the settings, their page in the game's
  option menu, and its texts in Japanese and English).
- `compat/`: headers that stand in for ones a current compiler lacks (the old iostream, the DirectShow base
  classes), and the ones that put the port's functions in place of Windows'.
- `config/symbols.json`: the decompilation's name for each address.
- `tools/`: the build (`configure.py`, `vsrun.py`, `canon.py`, `icon.py`), the checks (`layout.py`,
  `gamerun.py`), the build with clang (`clangcc.py`, `rcutf8.py`), `sync_decomp.py`, and the installer (`install.py` and `install_gui.py`, with `iscab.py` and `vcdiff.py`; `config/files.txt` is
  the list of the game's files they check against; `portbuild.py` builds the port for it, `package_main.py` is
  what a package starts, `licences.py` lists what a package carries of others).
- `packaging/`: makes the installer's packages (`build_windows.py`, `build_appimage.py`, with `fetch_tools.py`
  and `common.py`); `.gitlab-ci.yml` runs them.
- `third_party/pl_mpeg/`: the MPEG-1 decoder (MIT).

## License

The port's own work is under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) (`LICENSE`). `game/` is
the decompilation's, also CC BY 4.0 (`game/LICENSE`). pl_mpeg is MIT. The game itself is SEGA's and is not part of this
repository, nor of the installer's packages; what those bring of others' is listed under
[Packaging](#packaging) (the Windows package's Python brings one library of Microsoft's, said there), and
Microsoft's headers and libraries, which a build on your computer downloads, stay Microsoft's, under the licence
you accept for them. A package's installer shows the licences of all it carries (its Licenses button, or
`--licenses`).
