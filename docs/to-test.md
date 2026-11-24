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
  `SlgFindPlacementOfType`, `KoumaGenFindUnit`, and the map's stairs (`MapPushStairsTeito`). Watch the enemies'
  moves on their turn, the battle menus under the mouse, and walking the theatre's stairs.
- Sound: only the title and one battle's music were listened to. Still: voices against the lips, effects, the
  movies' sound in step with the picture.
- The optimised build (`--opt o2`, the default since 2026-11-24). Played by hand that day and right: minigames,
  scenes, the choices with a timer, movies, battle 4's start, and the first battle from a save to the scene after it.
  Also battle 9 (won by destroying the spawners), two battles' boss phases, and the theatre on foot (scene 0101 and the Long Day). Battle 20 (`-stage 20`): its start reads the command menu
  before it is set up, now skipped (`SlgCommWinInput`).
- A battle started from the debug menu or `-stage` stops at its end with the game's FILE OPEN ERROR for
  `sakura1\icatch\ic0000.spr`: no story scene, so chapter 0's eyecatch (`LoadEyecatch`). Left as it is.
