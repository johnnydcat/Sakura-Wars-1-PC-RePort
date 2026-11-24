# Still to test by hand

Parts of the game a change of the port touches directly and that no test has exercised yet. Take an entry out
once it has been played and looked right.

## The three files whose globals were moved (commit db172fe, 2026-11-24)

These files had their globals in `#pragma data_seg(".data")`; the port leaves the pragma out and `tools/canon.py`
places each global at its original offset instead. `tools/layout.py` says the layout is the original's, but
nothing has run this code since.

| Area | Source | What to do | What to look for |
|---|---|---|---|
| The swim minigame | `game/src/text_0045DED0.cpp` (`g_swimWave`, `g_swimPoolTiles`, `g_swimVoices`, `g_swimCourse`, `g_swimSounds` ...) | Play it: in the post-game mode ("Teigeki no nagai ichinichi" on the title menu, after `-unlock`), or the debug menu's minigame item (page GAME, row 14) | the pool's tiles and the water's wave drawn right; the swimmer's voices play in turn; the course's obstacles where they should be; the sound effects |
| Battle: the attack range and line of fire | `game/src/text_0047BB40.cpp` (`g_slgRangeMode`, `g_slgRangeMarkerAnimes`, `g_slgLineDrops`, `g_slgAllyLineDrops`, `g_slgMariaLineDrops`) | In any battle, on the player's turn, choose Attack with several characters (Maria too: she has her own table) and move the cursor over cells at different heights | the range markers' animation; which cells can be attacked across height differences (a unit on a rooftop, behind a wall) |
| Battle map 5's events | `game/src/text_0050A980.cpp` (`g_map05UnitProcs`, `g_map05FixSprites`, the events' condition strings) | Play the battle of stage 4 (`-stage 4`, or the story's scene 3-4) to its end | its opening event, the units that appear during it, the events when a unit is hit or defeated, the ending event |

The same commit moved `g_handles` (the table every fade, text and animation task goes through) into its original
place; that one is exercised by everything and has run in every test since.

## Also changed and only partly exercised

- The eleven functions whose results are now zero-extended as in the original (`config/narrow.json`, commit
  ebd45f2): the enemy's AI (`AiFindCharacter`, `AiFindNearest`, `AiPickMoveCell`, `AiPickCellNearPlayers`), the
  battle's command menu (`SlgCommandMenuMode`, `SlgCommandAt`, `SlgMenuItemAtPointer`), `SlgFindNearestReachActor`,
  `SlgFindPlacementOfType`, `KoumaGenFindUnit`, and the map's stairs (`MapPushStairsTeito`). Watch the enemies'
  moves on their turn, the battle menus under the mouse, and walking the theatre's stairs.
- Sound: never checked by ear (music, voices, effects, the movies' sound in step with the picture).
