# Still to test by hand

Parts of the game a change of the port touches directly and that no test has exercised yet. Take an entry out
once it has been played and looked right.

## Played and looked right

- 2026-11-24, by hand: the swim minigame, the battle's attack range and its graphics, and battle map 5 (stage 4):
  the three files whose globals were moved to their original places in commit 0fc91fd (`text_0045DED0.cpp`,
  `text_0047BB40.cpp`, `text_0050A980.cpp`).
- 2026-11-24, by ear: the title logo's sound and the battle's music start at their beginning (commit 750014d).

## Also changed and only partly exercised

- The eleven functions whose results are now zero-extended as in the original (`config/narrow.json`, commit
  59771f7): the enemy's AI (`AiFindCharacter`, `AiFindNearest`, `AiPickMoveCell`, `AiPickCellNearPlayers`), the
  battle's command menu (`SlgCommandMenuMode`, `SlgCommandAt`, `SlgMenuItemAtPointer`), `SlgFindNearestReachActor`,
  `SlgFindPlacementOfType`, `KoumaGenFindUnit`, and the map's stairs (`MapPushStairsTeito`). By hand on
  2026-11-26 and right: the enemies' moves on their turn, the battle menus under the mouse, and walking the
  theatre's stairs.
- Sound: listened to by hand on 2026-11-24 and right.
- The optimised build (`--opt o2`, the default since 2026-11-24). Played by hand that day and right: minigames,
  scenes, the choices with a timer, movies, battle 4's start, and the first battle from a save to the scene after it.
  Also battle 9 (won by destroying the spawners), two battles' boss phases, and the theatre on foot (scene 0101 and the Long Day). Battle 20 (`-stage 20`): its start reads the command menu
  before it is set up, now skipped (`SlgCommWinInput`).
- The settings (`SAVE\port.ini`, the option menu's page; 2026-11-25). Seen by a test's keys and pictures: the box
  and the page at the title, in a scene and in a battle, in both languages, by keys and by clicks; a change written and read back; the
  window's size, full screen and integer scaling, by the sizes the port logs (the stretched picture was
  taken out on 2026-11-26: the game is always shown 4:3). By hand on 2026-11-26 (Windows 11, the Visual Studio
  build): the volume by ear, the window coming back where it was dragged to, Alt+Enter remembered, and "in
  background" both ways (with "run" the sound stopped while the game went on: every sound buffer is now made to
  play in the background and the port silences them itself for "pause"; then right). Also by hand that day: the
  volume in a movie, the pad switched off and the dead zone with a real pad, and the display settings in the
  clang build with Wine on Linux.
- A battle started from the debug menu or `-stage` stops at its end with the game's FILE OPEN ERROR for
  `sakura1\icatch\ic0000.spr`: no story scene, so chapter 0's eyecatch (`LoadEyecatch`). Not a fault: it stays.

## Variables the compiler says may be used unset

Reviewed 2026-11-24: the 39 warnings (C4701, C4703) of the game's files built with `/O2`. The rule: the game stays
as the original has it unless it can go wrong.

- Can't happen (the compiler doesn't see that one condition implies the other, or that the first pass of a loop
  sets it): `text_00401000.cpp` `tick`, `radians`; `text_004102C0.cpp` `joy`; `text_00411450.cpp` `res`;
  `text_00414130.cpp` `flags`; `text_0041B880.cpp` `result`, `fmt`, `h`, `loaded`; `text_0042D8C0.cpp` `level`;
  `text_0043BA10.cpp` `ang`; `text_0043E090.cpp` `e`; `text_0044A260.cpp` `saved`; `text_004788F0.cpp` `x`, `y`,
  `a`, `b` (a facing other than the four loops forever before them); `text_0050DF80.cpp` `lim` (compared only).
- Only with data the game doesn't have, the original's too, left: a lips text with a letter outside its alphabet
  (`text_00401000.cpp` `v`); a cross-fade mode other than 0 or 1 (`buffer`); a script's assignment without an
  operand or operator (`DecodeShiki`'s `dest`, `value`, `rhs`, `op`); a minigame object file naming a picture that
  isn't a `.spr` (`MgLoadObjectFile`'s `ok`: none of the sixteen `.od` files does); a minigame object that takes
  its depth from a parent it doesn't have (`v`); the trust panels in a chapter 10 scene other than 1001 to 1003
  (`LoadTrustRows`' `set`: the original reads a stray pointer there too); `MapDrawHighlight`'s `lastUnit` (an
  extra redraw at most).
- Fixed: `DecodeBgFadetone` with backgrounds 3 picks no plane and still reads one's place and size. The original's
  register held the task there; the port's held anything. It now reads the task as the original does.
- To watch: Kohran's special attack with a target. Her first robot, once it has turned to the target
  (`KoranRobo`, `frame`), is placed by a number nothing sets, in the original as well (a stack slot). It can't
  stop the game (the robot's end goes by the clock); the robot may show in a different place for a moment than
  the original's does. Played by hand on 2026-11-26, both of her mechs: nothing odd seen.

## Still to try by hand

- The other members' specials with their second mechs (unit types 8 to 14, from battle 12 on; Kohran's was played
  by hand on 2026-11-26 and right).
  The debug menu's special attack test (page 5, third row) plays one by its unit type, but only in a battle,
  and there it puts its own map in place of the battle's (`StartBattleAction`, the first time): in battle 20,
  types 1, 2, 5, 8, 12 and 13 then stopped the game, at a different place each run for type 5, reading the
  battle's state that was taken away; the others played. That is the game's own test, not the play.
- The installer's windows, clicked through by hand on 2026-11-26 (the Windows package, started by a double click,
  Windows 11): the Licenses window, Browse, Back and forth, Cancel and its question, Microsoft's files from a
  folder, the install with its build (no console window showed), the last page whole, Open the folder and Play.
  Not seen: the Requirements step with something missing (its links), and an installed game with the
  copy-protected program set up in place.
- The cursor (`MouseCursorSeq`, 2026-11-24): it is now drawn again whenever it has moved. Measured with a test's
  cursor moved in circles: the title's menu and a waiting message went from about 10 pictures a second to 60.
  Looked at by hand on 2026-11-26 and right: the title's menu, a waiting message, the theatre on foot, a battle
  and a minigame (nothing flickers or slows where the cursor moves).
- Linux with Wine. By hand on 2026-11-26 on a Linux of its own: the AppImage installs, the sound plays,
  Alt+Enter and the other display settings work; a chapter played through. With no Japanese font installed the
  title's menu stood left of its middle: a stand-in font's characters are narrower than MS Gothic's, and the
  game places text by MS Gothic's widths. A stand-in's text is now drawn a character at a time in MS Gothic's
  places (`port/win.cpp`); under Wine in WSL with only Droid Sans Fallback, the menu is in its middle again, and
  on the Linux of its own too (2026-11-26). Not seen: a real pad there, and the installer from a DVD mounted there.
- Text with another font than MS Gothic (`Port_CreateFontIndirectA`, `StandIn` in `port/win.cpp`): since
  2026-11-26 each character is drawn in MS Gothic's place for it (see Linux with Wine above). To look at with
  such a font through a chapter on Linux on 2026-11-26 and right: messages, the save menu, the battle's windows.
  Not seen with it: a minigame's text (its font is another size) and the trust panels.
- A game pad in the hand (`port/dinput.cpp`). By hand on 2026-11-26 with an Xbox pad: buttons, the
  directional pad and the stick, the settings' pad switch and dead zone, the options' pad configuration. Unplugged
  and plugged in again, it did nothing until the game was started again: once it was gone, the port took the
  joystick Windows lists with nothing behind it ("Microsoft PC-joystick driver") and looked no more for an XInput
  pad. It now looks for one every 3 seconds while on a joystick, and takes it: tried with the pad, right. A pad
  that isn't XInput works through Steam Input (which shows it as one); not tried without it. In battles the stick moves the cursor twice as fast across as up
  and down: the game's own (`SlgMoveMapCursor` moves it by twice the step across), so it stays.
- The option menu's items' box where it is greyed (the title's; 2026-11-25). The mouse over it no longer lights
  the settings' box: it is left to the game, which, as the original's code does, turns the greyed label red and,
  on a click, opens the items' menu (empty there). Seen by a test's cursor and pictures at the title, with the
  keys before and after. By hand on 2026-11-26 and right: the same row by mouse and keys in a scene and in a
  battle, where the items are not greyed.
- The packages' build after its review (2026-11-25): the CI pipeline has still never run, and
  `packaging/ci_python.ps1` (Python 3.12.10 for the Windows job) was not run, only read by PowerShell's parser.
  The Windows package was built and used on Windows 11 with Python 3.10 and without Windows' C runtime in it;
  it has not been started on a newly installed Windows 10 or 11, nor built with Python 3.12.

## English (`-english`, the `english-patch` branch): not checked yet

`docs/english.md` says what was counted and seen. Not done:

- Changing the language by hand in the middle of a scene (the settings' page): the next message should come in
  the other language, and the scene go on.
- The drafted messages (`--extra`: the lines the translation lacks) on screen. Only their widths and line counts
  were checked by the tool; none was looked at in its scene.
- The 57 messages with one word replaced, which now get the Saturn's English (`word`): counted, not looked at in
  their scenes (the trial's choices in 0109, the shop in 0400, chapters 8 and 9's 60000 block).
- The card game's tutorial (`-minigame 4,3`) beyond its first minute: the rest of its lines were checked by
  their length only.
- A full sweep with English on (`tools/sweep.py`) is to be run again after any change to the game's `PORT:` lines
  for English. The last one, 2026-11-26, after `-minigame N,MODE` and the trust panel's change: all 86 parts
  start, only 0107 ends in the game's FILE OPEN ERROR box (as without English), and no log has "MessageData not
  Found". It says that the parts start and run 40 seconds with clicks, not that their text was read.
- The minigames' talk from the translation (`tools/english_minigames.py`): its places in the Saturn programs are
  those of the Japanese game and of translation v2.1. Another release of either should be passed over with a
  line saying so; none was at hand to try.
- The trust panel in English. Seen: both sides through the debug menu's eye-catch (`-debug`, page 4, twelfth
  row: chapter 5 with four members' values set, others by `-var`), with short pieces and with long ones drawn
  narrower, a change of ten (the format with two digits), a fallen trust's words, and the Japanese unchanged.
  Not seen: the panel from a story's eye-catch; a language whose letters are not ASCII in a built line; the
  narrower letters with a font standing in for MS Gothic (Wine).
- English stand-ins for sounds and for files named by a full path (`port/english_assets.cpp`, 2026-11-26). Seen
  by the log and by a test program of the file functions alone: a voice's stand-in (a copy of another voice, and
  a PCM tone) is the file opened by both `CreateFile` and `mmioOpen` and plays without an error; one of a wrong
  format is left out and the game's own plays; with Japanese nothing is replaced; full paths, `D:\` paths and
  short names give the same stand-in; nothing of `SAVE` is replaced. Not done: hearing a replaced voice, sound
  effect and music in the game (that it is the new sound, from its start, at the right speed, without a click
  at its end); music with a `loop` mark of one's own; an 8-bit stand-in (expected: a click, see
  `docs/english-assets.md`); a replaced ending song against the ending's pictures; a replaced `.BMP` and a
  replaced movie on the screen; a file that is really only on the disc, with its stand-in on the hard disk.
- The installer's packages (2026-11-26). Done by tests, with no hand on them, on Windows 11 and on Ubuntu 26.04
  under WSL: each package built from a clean checkout and its files listed (every licence text it shows is in
  it); its window driven from inside through a whole install from the installed game, with Microsoft's files
  from a folder (the AppImage's under xvfb and once more on WSLg's display); the Licenses window and
  `--licenses`; the game the Windows package installed started to its title menu; without Microsoft's licence
  accepted both stop before anything is fetched; the xwin they carry runs. Still for a person:
  - **The download of Microsoft's headers and libraries.** By hand on 2026-11-26 (Windows package, licence
    ticked, empty work folder): about 30 minutes; the connection broken for a few seconds stopped it with an
    error once it came back; Back and Install again downloaded what was missing and the install finished. Since
    then the installer starts xwin again by itself, up to four times, 20, 40 and 60 seconds apart, and only then
    says it failed (tried with a stand-in for xwin that fails, no download; Cancel ends the wait at once). Not
    seen: the new retries with a connection really broken, and how much of a second attempt is fetched again
    (xwin keeps the packages that arrived whole; one cut off midway is fetched from its start).
  - **A build of the Windows package without a console.** The package's program has no console, and every
    compiler it started got a console of its own: on Windows 11 with Windows Terminal as the default terminal,
    some 550 consoles in two and a half minutes, until the computer came near the end of its memory. The compiler
    is now started without a window (`tools/clangcc.py`); on Windows 11 a build started by a double click was
    watched on 2026-11-26 and no console showed. On a newly installed Windows 10 the package installed and built
    the game; whether a console showed there was not noted.
  - **The window with long folder names.** The Build page's last line and the last page's "Delete them" button
    were cut off with the test's long folders; since 2026-11-26 the window grows to the height its page needs
    (seen with the same folders, Windows package). Not seen: the same on Linux, and the window made small by hand.
  - **A Linux desktop of its own.** On 2026-11-26 the AppImage installed and built the game on a Linux desktop,
    and the game played. Its window is drawn with the X server's own plain fonts (its Python's Tk has no Xft).
    Not noted: its icon in a file manager, and a display scaled to 150% or 200%.
  - **The pipeline on GitLab.** Run by hand on 2026-11-26: "Run pipeline" built both packages, and both installed
    the game (Windows, Linux). A first test tag started nothing: the pattern of a release's tag took one `-` and
    no more; it now takes more (`v1.0-beta-2`, still not `v1`, `0.1` or `version-9.1`). With that, a test tag
    built both packages, uploaded them and made the release with its links (2026-11-26).
  - **`packaging/ci_python.ps1` on the Windows runner.** It ran in the pipelines of 2026-11-26, and the Windows
    package built there (with Python 3.12.10) installed the game. (Python 3.12.10's licence has the part about
    Microsoft's library that the installer quotes: `packaging/build_windows.py` stops if it has not.)
  - **A Windows newly installed.** On 2026-11-26 the Windows package installed the game and the game ran in Windows
    Sandbox (a clean Windows 11, without the Visual C++ runtime that other programs bring), and on a newly
    installed Windows 10 (a virtual machine).
- The installer's English step (2026-11-27; README, "Installing the English"). Done by tests that drove the
  window from inside (its boxes filled by the test, not typed) and by `tools/install.py`, on Windows 11: a whole
  install from the installed game with English (the port built with Microsoft's files from a folder; the Saturn
  discs, translation and string files, subtitles and one redrawn picture); English added to a game installed by
  `main`'s installer, whose program can't read English (the port was built and replaced it; the saves stayed;
  `SAVE\port.ini`'s language line was changed and its other lines kept); added again to the same folder (no
  build, the program unchanged, a file put in `ENGLISH` by hand still there); added to a folder whose English
  pictures can't all be built (said on the last page, the rest done); the English page's checks (the two disc
  sets the wrong way round, a folder with no disc image, a missing file, no `.srt`, no sidecars); English not
  chosen (no `ENGLISH` folder, no `port.ini` written); the Windows package built from the branch, through "add
  English" and `--help`. The game installed each way was started to its title and a new game's first messages,
  in English, the redrawn picture in its place. Not done:
  - **The Browse, Folder..., Image... and Add... buttons** (the file dialogs): the tests filled the boxes. Nor
    several files added one after another with Add....
  - **The AppImage.** Not built for this: its build needs a Linux file system, and the test's folder was on the
    Windows disk. Its window, the English page with the X server's plain fonts, and `english.py` run by the
    AppImage's Python, are not seen.
  - **Other sources and discs**: from the DVD with English; discs given as one image each (Image...), raw
    `.bin` images, a set with one disc only.
  - **Microsoft's files downloaded** when adding English to a folder that needs a build (the tests named a
    folder that has them).
  - **Cancel while `english.py` or `spr.py build` runs**, and a game folder on a read-only disk.
  - **A program that reads English but is older** than the installer's source: it is kept as it is (the test
    is a text only such a build has, not its version), so a change of the English formats would need it built
    again by hand.
