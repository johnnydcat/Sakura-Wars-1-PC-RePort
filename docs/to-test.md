# Still to test by hand

Parts of the game a change of the port touches directly and that no test has exercised yet. Take an entry out
once it has been played and looked right.

## Played and looked right

- 2026-11-24, by hand: the swim minigame, the battle's attack range and its graphics, and battle map 5 (stage 4):
  the three files whose globals were moved to their original places in commit db172fe (`text_0045DED0.cpp`,
  `text_0047BB40.cpp`, `text_0050A980.cpp`).
- 2026-11-24, by ear: the title logo's sound and the battle's music start at their beginning (commit ab2f51b).

## Also changed and only partly exercised

- The eleven functions whose results are now zero-extended as in the original (`config/narrow.json`, commit
  ebd45f2): the enemy's AI (`AiFindCharacter`, `AiFindNearest`, `AiPickMoveCell`, `AiPickCellNearPlayers`), the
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
  play in the background and the port silences them itself for "pause"; then right). Not tried: the volume in a
  movie; the pad switched off and the dead zone with a real pad; all of it in the clang build and under Wine.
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
  the original's does.

## Still to try by hand

- Kohran's special attack with a target in reach (see "To watch" above): played by hand on 2026-11-26, nothing
  odd seen. The specials of the second mechs (unit types 8 to 14, from battle 12 on) were not played by hand.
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
- Linux with Wine (2026-11-24, Wine 10, Ubuntu 26.04 under WSL): started, played into a new game and into battle
  0's opening with a test's input, text right with IPA Gothic. Not done: listening to the sound, a real pad, a
  long session, full screen (Alt+Enter), the installer from a DVD mounted there, and what the text looks like
  with no Japanese font installed.
- Text with another font than MS Gothic (`Port_CreateFontIndirectA`, `StandIn` in `port/win.cpp`). On a Linux
  of its own the text was a third smaller and the title's menu off centre (Wine's stand-in there). Reproduced
  under WSL with only Noto Sans CJK installed, and mended: the title's menu and a three-line message then look
  as with MS Gothic. To look at on that Linux: the same two screens, the save menu, the battle's windows, a
  minigame's text (its font is another size), and the trust panels.
- A game pad in the hand (`port/dinput.cpp`). Only a test's pretended presses were tried (`gamerun.py --pad`: A
  starts a game and goes through messages, down and the triggers register). To try: an XInput pad's buttons and
  both its directional pad and left stick; plugging it in and out while the game runs; the options' pad
  configuration; a pad that isn't XInput (its buttons come in its own order). On the machine this was written
  on Windows lists a joystick 1 ("Microsoft PC-joystick driver") with no pad known to be plugged in: if the
  cursor ever drifts by itself, that device is why, and `-nopad` turns the pad off.
- The option menu's items' box where it is greyed (the title's; 2026-11-25). The mouse over it no longer lights
  the settings' box: it is left to the game, which, as the original's code does, turns the greyed label red and,
  on a click, opens the items' menu (empty there). Seen by a test's cursor and pictures at the title, with the
  keys before and after. By hand on 2026-11-26 and right: the same row by mouse and keys in a scene and in a
  battle, where the items are not greyed.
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
  - **A build of the Windows package on Windows 10.** The package's program has no console, and every compiler
    it started got a console of its own: on Windows 11 with Windows Terminal as the default terminal, some 550
    consoles in two and a half minutes, until the computer came near the end of its memory. The compiler is now
    started without a window (`tools/clangcc.py`); on Windows 11 a build started by a double click was watched on
    2026-11-26 and no console showed. Not seen: the same on Windows 10.
  - **The window with long folder names.** The Build page's last line and the last page's "Delete them" button
    were cut off with the test's long folders; since 2026-11-26 the window grows to the height its page needs
    (seen with the same folders, Windows package). Not seen: the same on Linux, and the window made small by hand.
  - **A Linux desktop of its own.** On WSLg the window is drawn with the X server's own plain fonts, as under
    xvfb: every text is there and can be read, none is cut off, but it is not what a desktop with its fonts
    shows. Not seen: the AppImage started from a file manager, its icon, a display scaled to 150% or 200%, and
    the Open the folder and Play buttons there.
  - **The pipeline on GitLab.** It has never run. First protect the `v*` tags (README, Packaging), then start
    it by hand ("Run pipeline": it only builds), then push a tag. What could be checked without GitLab was: the
    file parses, every job has a script and a stage and its `needs` are jobs, the tag's expression takes
    `v0.1`, `v1.2.3` and `v1.0-rc1` and leaves `v1`, `0.1` and `version-9.1`, both images are in their
    registries under the digests named, and the `release` job and the Windows runner's tag are as GitLab's
    documentation has them. Not checked by anything: the jobs on the runners themselves (GitLab calls its
    Windows ones a beta), the upload to the package registry and the links of the release.
  - **`packaging/ci_python.ps1` on the Windows runner.** Here only its download and check ran (`-VerifyOnly`:
    the installer arrived, 27 MB, with the SHA-256 written in the script, and a wrong file was refused); the
    installing was not run, so as not to install a Python on this computer. With it goes the Windows package
    built with Python 3.12.10: the ones tested were built with 3.10.6. (Python 3.12.10's licence has the part
    about Microsoft's library that the installer quotes: `packaging/build_windows.py` stops if it has not.)
  - **A Windows 10 and a Windows 11 newly installed**, without the Visual C++ runtime that other programs bring:
    does the Windows package start there, and build?
