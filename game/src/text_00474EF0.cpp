/* 118 functions from 0x00474EF0 to 0x004788F0: one original object (its .data from 0x545010, its .bss from 0xAF23A0,
   its two doubles and two byte tables in .rdata from 0x51E888). */
#include "common.h"
#include <windows.h>

#include "slg.h"
#include "event.h"
#include "gamestate.h"
#include "macro.h"

/* The SLG's image sets (0x4C bytes each, "System.Tab"'s: [0] the cursor, [1] the mouse pointer (D_00AE8854),
   [5] and [6] the gauges, [20] ... [22] the status windows' unit pictures (D_00AE8DF8 ...)). */
struct SlgImageSet { int set; int field_04[18]; };
extern SlgImageSet g_slgSystemSprites[23];
extern unsigned int g_slgMapCells2[88][22];   /* a second set of the map's cells (0x800: the cursor can't stand there; the low 5 bits the height) */
extern int D_00AEAD38;
extern int D_00AEAF20;
extern unsigned char* D_00AEAF18;
/* Its data, in the order the game has it. */
extern const double D_0051E888 = 400.0;
extern const double D_0051E890 = 304.0;
extern const unsigned char D_0051E898[8] = {0, 10, 20, 30, 50, 60, 40, 0};
extern const unsigned char g_trustVars[8] = {0, 11, 21, 31, 51, 61, 41, 0};
unsigned char g_slgTrustBonus[36][6] = {
    {0, 0, 0, 0, 0, 0}, {1, 0, 0, 1, 1, 1}, {1, 0, 0, 1, 1, 1}, {2, 0, 0, 2, 1, 2}, {2, 1, 0, 2, 2, 2}, {3, 1, 0, 3, 2, 3},
    {3, 1, 0, 3, 2, 3}, {4, 1, 0, 4, 3, 4}, {4, 2, 0, 4, 3, 4}, {5, 2, 0, 5, 3, 5}, {5, 2, 0, 5, 4, 5}, {6, 2, 1, 6, 4, 6},
    {6, 2, 1, 6, 4, 6}, {6, 3, 1, 6, 4, 6}, {7, 3, 1, 7, 4, 7}, {7, 3, 1, 7, 5, 7}, {7, 3, 1, 7, 5, 7}, {8, 3, 1, 8, 5, 8},
    {8, 3, 1, 8, 5, 8}, {8, 4, 1, 8, 6, 8}, {8, 4, 1, 8, 6, 8}, {9, 4, 1, 9, 6, 9}, {9, 4, 1, 9, 6, 9}, {9, 4, 1, 9, 7, 9},
    {9, 4, 1, 9, 7, 9}, {10, 5, 2, 10, 7, 10}, {10, 5, 2, 10, 7, 10}, {10, 5, 2, 10, 7, 10}, {10, 5, 2, 10, 7, 10}, {10, 5, 2, 10, 7, 10},
    {10, 5, 2, 10, 7, 10}, {10, 5, 2, 10, 7, 10}, {10, 5, 2, 10, 7, 10}, {10, 5, 2, 10, 7, 10}, {10, 5, 2, 10, 7, 10}, {10, 5, 2, 10, 7, 10}};
int g_faceBlinkSprites[4] = {1, 2, 1, 0};
/* The status window's layouts (SlgDrawStatusWindow, SlgDrawSmallStatus): a count and up to 16 items, {x, y} in 2-pixel units
   from the window's corner, kind (< 0: a value of the actor's, STATUS_...; else the unit sprite kind's sprite id)
   (2-aligned: the items follow the count; pad: 6 bytes nothing refers to, the next table starts after them). */
struct StatusItem { short x, y, kind, id; };
struct Layout_00476000 { unsigned short n; StatusItem item[16]; short pad[3]; };
Layout_00476000 g_statusLayout = {11, {{8, 16, 4, 1}, {64, 52, -7, 0}, {64, 68, -8, 0}, {72, 50, -2, 0}, {72, 66, -3, 0}, {56, 104, -9, 0}, {56, 120, -10, 0}, {56, 136, -11, 0}, {56, 152, -12, 0}, {58, 24, -14, 3}, {56, 176, -15, 2}}};
Layout_00476000 g_smallStatusLayout = {7, {{0, 0, 4, 0}, {56, 42, -3, 0}, {56, 50, -4, 1}, {43, 57, -2, 3}, {48, 24, -5, 0}, {40, -16, -1, 0}, {8, 8, -6, 0}}};
int g_slgFacePos[2] = {32, 354};

short g_slgScrollActor = 0;
short D_00AF23A2 = 0;     /* (nothing refers to it by its address) */
int g_cursorMoveTime = 0;
int g_mapStatusSlideCursor = 0;
int g_faceBlinkWait = 0;
int g_slgScrollHold = 0;
int g_faceBlinkStart = 0;
int g_slgScrollFrames = 0;
int D_00AF23BC = 0;       /* (nothing refers to it by its address) */
int g_slgScrollTargetX = 0;
int g_slgScrollTargetY = 0;
char g_statusNumber[8] = {0};
int g_slgScrollStart = 0;
unsigned short g_mapStatusActor = 0;
short D_00AF23D6 = 0;     /* (nothing refers to it by its address) */
int g_mapStatusSlideFrom = 0;
int D_00AF23DC[12] = {0}; /* (nothing refers to it by its address) */
int D_00AF240C[8] = {0};
short g_statusActor = 0;
short D_00AF242E = 0;     /* (nothing refers to it by its address) */
int D_00AF2430 = 0;       /* (nothing refers to it by its address) */
/* The status window's zoom (SlgZoomStatusWindow; 48 bytes, allocated): the rectangle drawn, 16.16, and where it started. */
struct StatusZoom {
    int left, top, right, bottom;               /* +0x00 */
    int fromLeft, fromTop, fromRight, fromBottom; /* +0x10 */
    int frames;                                 /* +0x20 how long it takes */
    int pad_24[2];
    int start;                                  /* +0x2C when it started */
};
LAYOUT_CHECK(StatusZoom, sizeof(StatusZoom) == 48 && OFFSET_IS(StatusZoom, start, 0x2C));
StatusZoom* g_statusZoom = 0;
int g_slgScrollStepX = 0;
int g_slgScrollStepY = 0;
unsigned g_faceBlinkFrame = 0;
int g_mapStatusTime = 0;
int g_slgScrollBaseX = 0;
int g_slgScrollBaseY = 0;
short g_mapStatusStep = 0;
unsigned short g_slgFace = 0;  /* the status window's face (the message window's too: text_004CE3E0) */
short D_00AF2454 = 0;
short g_mapStatusHover = 0;
int g_slgScrollFromX = 0;
int g_slgScrollFromY = 0;
int D_00AF2460[2] = {0};  /* (nothing refers to it by its address) */
int D_00AF2468 = 0;
unsigned D_00AF246C = 0;
char g_faceMessageStep = 0;
char D_00AF2471 = 0;      /* (nothing refers to it by its address) */
char D_00AF2472 = 0;      /* (nothing refers to it by its address) */
char D_00AF2473 = 0;      /* (nothing refers to it by its address) */
unsigned int g_eventStep = 0;
SlgTask* g_eventCheckTask = 0;      /* the "Slg::EventCheck" task */
EventEntry* g_eventPlaying = 0;   /* the event playing */
EventEntry* g_slgEvents = 0;   /* the battle's events (0: none) */
unsigned char g_eventFlags[256] = {0};
int D_00AF2584 = 0;   /* (the scenes' code refers to it) */
int D_00AF2588[2] = {0};   /* (nothing refers to it by its address) */


/* Resets the scroll to where the screen is: no move under way. */
void SlgResetScroll(void)
{
  int GetGameTime(...);
  int v;
  v = g_slgState.scrollX << 0x10;
  g_slgScrollTargetX = v;
  g_slgScrollBaseX = v;
  g_slgScrollFromX = v;
  g_slgScrollStepY = 0;
  v = g_slgState.scrollY << 0x10;
  g_slgScrollTargetY = v;
  g_slgScrollBaseY = v;
  g_slgScrollFromY = v;
  g_slgScrollStepX = 0;
  g_slgScrollStart = GetGameTime();
  g_slgScrollFrames = 0x10;
  g_slgScrollHold = 0;
}

/* The face an event's face number shows (D_00AEAF18: by face number, 0 none, else the face + 1). */
int SlgGetInternalFace(unsigned face)
{
  int DebugTrace2(...);
  if (!D_00AEAF18) return 0;
  unsigned char internal = D_00AEAF18[face & 0xFFFF];
  if (internal) --internal;
  DebugTrace2("Event faceno %d , Internal Faceno:%d\n", face & 0xFFFF, internal);
  return internal;
}

/* Whether (x, y) is in the rectangle (its edges included). */
int SlgIsPointInRect(RECT* r, int x, int y)
{
  if (x < r->left || x > r->right || y < r->top || y > r->bottom) return 0;
  return 1;
}

/* Clears size bytes at p. */
void SlgZeroMemory(void* p, unsigned int size)
{
  char* b = (char*)p;
  while (size--) *b++ = 0;
}

/* The cell (cell[0] its column, cell[1] its row, g_slgState.mapCells' indices) a pixel of the map is in: the cells are
   diamonds 96 pixels wide and 48 high, a row every 24 pixels. */
void SlgPixelToCell(short* cell, int x, int y)
{
  int half = x / 2;
  y += 6;
  int right = ((half + y + 1032) / 48) * 48 - 1032;
  int left = ((y - half + 1032) / 48) * 48 - 1032;
  short column = (short)(right - left) / 96;
  cell[0] = column;
  short row = (short)((left + right) / 2) / 24 + 1;
  cell[1] = row;
  if (column > 21) cell[0] = 21;
  if (row > 87) cell[1] = 87;
}

/* The middle of the cell a pixel of the map is in (out[0] x, out[1] y, pixels). */
void SlgSnapToCell(short* out, int x, int y)
{
  y += 6;
  int half = x / 2;
  int right = ((half + y + 1032) / 48) * 48 - 1032;
  int left = ((y - half + 1032) / 48) * 48 - 1032;
  out[0] = (short)(right - left);
  out[1] = (short)((left + right) / 2);
}

int IsButtonHeld(...), GetGameTime(...);

/* Moves the scroll a frame on towards its target; once there, the cursor (mapX/Y and the cursor's offset) is put on
   the actor followed (g_slgScrollActor). 1: arrived. Its callers pass &g_slgState (the SLG's state as one object). */
int SlgScrollStep(SlgState* slg)
{
  short cell[2];
  int n = (GetGameTime() >= g_slgScrollStart ? GetGameTime() - g_slgScrollStart : GetGameTime() - g_slgScrollStart) * 60 / 1000;
  if (g_slgScrollHold != 0) return 0;
  int fromY = g_slgScrollFromY;
  int targetX = (short)(g_slgScrollTargetX >> 16) / 16;
  if ((short)(g_slgScrollFromX >> 16) / 16 == targetX && (short)(fromY >> 16) / 16 == (short)(g_slgScrollTargetY >> 16) / 16) {
    /* (the actor's index read as 32 bits, masked, as the game's) */
    slg->mapX = slg->actors[*(int*)&g_slgScrollActor & 0xffff].x >> 16;
    slg->mapY = slg->actors[*(int*)&g_slgScrollActor & 0xffff].y >> 16;
    SlgPixelToCell(cell, slg->mapX, slg->mapY);
    int height = *(unsigned char*)&g_slgState.mapCells[cell[1]][cell[0]] & 0x1f;   /* (its low byte read, as the game's) */
    slg->cursorMapX = slg->mapX;
    slg->cursorMapY = slg->mapY - (short)height * 0x30;
    slg->cursorX = ((short)(slg->actors[*(int*)&g_slgScrollActor & 0xffff].x >> 16) - slg->scrollX - 0x140) << 16;
    slg->cursorY = ((short)(slg->actors[*(int*)&g_slgScrollActor & 0xffff].y >> 16) - ((unsigned short)height + 5) * 0x30 - slg->scrollY) << 16;
    return 1;
  }
  if (g_slgScrollStepX != 0) g_slgScrollFromX = (n + 1) * g_slgScrollStepX + g_slgScrollBaseX;
  if (g_slgScrollStepY != 0) g_slgScrollFromY = fromY = (n + 1) * g_slgScrollStepY + g_slgScrollBaseY;
  if (n > g_slgScrollFrames || ((short)(g_slgScrollFromX >> 16) / 16 == targetX && (short)(fromY >> 16) / 16 == (short)(g_slgScrollTargetY >> 16) / 16)) {
    g_slgScrollStepY = 0;
    g_slgScrollStepX = 0;
    g_slgScrollFromX = g_slgScrollTargetX;
    g_slgScrollFromY = fromY = g_slgScrollTargetY;
  }
  if (g_slgScrollFromX < 0) {
    g_slgScrollFromX = 0;
    g_slgScrollTargetX = 0;
    g_slgScrollStepX = 0;
  } else if (g_slgScrollFromX > (g_slgState.mapData->width - 0x280) << 16) {
    g_slgScrollFromX = (g_slgState.mapData->width - 0x280) << 16;
    g_slgScrollTargetX = (g_slgState.mapData->width - 0x280) << 16;
    g_slgScrollStepX = 0;
  }
  if (fromY < 0) {
    g_slgScrollFromY = 0;
    g_slgScrollTargetY = 0;
    g_slgScrollStepY = 0;
  } else if (fromY > (g_slgState.mapData->height - 0x1e0) << 16) {
    g_slgScrollFromY = (g_slgState.mapData->height - 0x1e0) << 16;
    g_slgScrollTargetY = (g_slgState.mapData->height - 0x1e0) << 16;
    g_slgScrollStepY = 0;
  }
  slg->scrollX = g_slgScrollFromX >> 16;
  slg->scrollY = g_slgScrollFromY >> 16;
  return 0;
}

int SlgRunScroll(SlgState* slg) { return SlgScrollStep(slg); }

/* Starts the scroll to an actor (its index in g_slgState.actors), which it then follows (g_slgScrollActor): the screen centred
   on it in 16 frames (4 while button 2 is held, outside the events); nothing when it is near the middle already. */
void SlgScrollToActor(int index)
{
  int SlgMapPointToScreen(...);
  int screen[2];
  if (index < 0) return;
  g_slgScrollActor = (short)index;
  int* pos = &g_slgState.actors[index].x;
  SlgMapPointToScreen(screen, pos);
  if (screen[0] > -0xc80000 && screen[0] < 0xc80000 && screen[1] > -0x320000 && screen[1] < 0x640000) {
    g_slgScrollTargetX = 0;
    g_slgScrollFromX = 0;
    g_slgScrollTargetY = 0;
    g_slgScrollFromY = 0;
    return;
  }
  int fxY = g_slgState.actors[index].y;
  short y16 = fxY >> 16;
  int fxX = *pos;
  short x16 = fxX >> 16;
  int cellHeight = (unsigned)g_slgState.actors[index].cell & 31;
  int x = x16;
  int y = y16;
  int height = cellHeight * 48;
  if (x - 320 > g_slgState.mapData->width - 640) g_slgScrollTargetX = (g_slgState.mapData->width - 640) * 65536;
  else if (x - 320 < 0) g_slgScrollTargetX = 0;
  else g_slgScrollTargetX = fxX - 0x1400000;
  g_slgScrollFrames = 16;
  if (IsButtonHeld(2) && !D_00AEAD38 && !D_00AEAF20) g_slgScrollFrames /= 4;
  int frames = g_slgScrollFrames;
  int fromX = g_slgState.scrollX * 65536;
  g_slgScrollFromX = fromX;
  g_slgScrollStepX = (g_slgScrollTargetX - fromX) / frames;
  int top = y - height;
  int targetY;
  if (top - 264 > g_slgState.mapData->height - 480) targetY = (g_slgState.mapData->height - 480) * 65536;
  else if (top - 264 < 0) targetY = 0;
  else targetY = g_slgState.actors[index].y - (height + 216) * 65536;
  int fromY = g_slgState.scrollY * 65536;
  g_slgScrollTargetY = targetY;
  g_slgScrollFromY = fromY;
  g_slgScrollStepY = (targetY - fromY) / frames;
  g_slgScrollBaseX = fromX;
  g_slgScrollBaseY = fromY;
  g_slgScrollStart = GetGameTime();
}

/* Starts the scroll to a point of the map (16.16), as SlgScrollToActor to an actor, in 16 frames. */
void SlgScrollToPoint(int* point)
{
  int SlgMapPointToScreen(int*, int*), SlgPixelToCell(...), SlgSnapToCell(...);
  int* original = point;
  int screen[2];
  SlgMapPointToScreen(screen, original);
  if (screen[0] > -0xc80000 && screen[0] < 0xc80000 && screen[1] > -0x320000 && screen[1] < 0x640000) {
    g_slgScrollTargetX = 0;
    g_slgScrollFromX = 0;
    g_slgScrollTargetY = 0;
    g_slgScrollFromY = 0;
    return;
  }
  short x = original[0] >> 16, y = original[1] >> 16;
  SlgCell& cell = *(SlgCell*)&point;   /* (the parameter's slot reused for the cell, as the game's) */
  SlgSnapToCell(&cell, x, y);
  SlgPixelToCell(&cell, cell.x, cell.y);
  int height = (g_slgState.mapCells[cell.y][cell.x] & 31) * 48;
  int targetX;
  if (x - 320 > g_slgState.mapData->width - 640) targetX = (g_slgState.mapData->width - 640) * 65536;
  else if (x - 320 < 0) targetX = 0;
  else targetX = original[0] - 0x1400000;
  int fromX = g_slgState.scrollX << 16;
  g_slgScrollTargetX = targetX;
  g_slgScrollFromX = fromX;
  g_slgScrollStepX = (targetX - fromX) / 16;
  int targetY;
  if (y - (short)height - 240 > g_slgState.mapData->height - 480) targetY = (g_slgState.mapData->height - 480) * 65536;
  else if (y - (short)height - 240 < 0) targetY = 0;
  else targetY = original[1] - (((short)height + 240) * 65536);
  int fromY = g_slgState.scrollY << 16;
  g_slgScrollTargetY = targetY;
  g_slgScrollFromY = fromY;
  g_slgScrollStepY = (targetY - fromY) / 16;
  g_slgScrollBaseX = fromX;
  g_slgScrollBaseY = fromY;
  g_slgScrollStart = GetGameTime();
  g_slgScrollFrames = 16;
}
int GetAnimeFrameCount(...), GetAnimeFrameUnit(...), SlgDrawUnit(...);

/* Draws the cursor on its cell (the image set g_slgSystemSprites[0]'s first animation, a frame every 8). */
void SlgDrawCursor(void)
{
  short pos[2];
  int screen[2];
  SlgSnapToCell(pos, g_slgState.cursorMapX, g_slgState.cursorMapY);
  unsigned elapsed = GetGameTime() >= D_00AF2468 ? GetGameTime() - D_00AF2468 : GetGameTime() - D_00AF2468;
  screen[0] = (pos[0] - g_slgState.scrollX - 0x140) << 16;
  screen[1] = (pos[1] - g_slgState.scrollY - 0xd8) << 16;
  unsigned count = GetAnimeFrameCount(g_slgSystemSprites[0].set, 0);
  if (count > 0) {
    unsigned frame = elapsed * 60 / 1000 / 8;
    int unit = GetAnimeFrameUnit(g_slgSystemSprites[0].set, 0, frame % count);
    SlgDrawUnit(g_slgSystemSprites[0].set, unit, 0, screen, 4, 1);
  }
}

/* Puts the cursor where the mouse is (SlgGetCursorPos: the mouse from the screen's middle). */
void SlgCursorToMouse(void)
{
  int SlgGetCursorPos(...);
  int mouse[2];
  SlgGetCursorPos(mouse);
  g_slgState.cursorX = mouse[0] << 16;
  g_slgState.cursorY = mouse[1] << 16;
}

/* Draws the mouse pointer (the image set D_00AE8854's first animation) at the mouse; moves the mouse to the cursor
   first while the mouse isn't used (SlgCursorMoved) or g_slgFlags' bit 1 is clear. */
void SlgDrawMousePointer(int plane)
{
  extern int D_00AE8854;
  int SlgCursorMoved(...), SlgMoveCursor(...), SlgGetCursorPos(...);
  int mouse[2];
  if (SlgCursorMoved() || !(g_slgFlags & 1))
    SlgMoveCursor((short)(g_slgState.cursorX >> 16), (short)(g_slgState.cursorY >> 16));
  SlgGetCursorPos(mouse);
  mouse[0] *= 0x10000;
  mouse[1] *= 0x10000;
  unsigned elapsed = GetGameTime() >= D_00AF2468 ? GetGameTime() - D_00AF2468 : GetGameTime() - D_00AF2468;
  unsigned count = GetAnimeFrameCount(D_00AE8854, 0);
  if (count > 0) {
    unsigned frame = elapsed * 60 / 1000 / 8;
    int unit = GetAnimeFrameUnit(D_00AE8854, 0, frame % count);
    SlgDrawUnit(D_00AE8854, unit, -1107, mouse, plane, 1);
  }
}

/* Closes the map's status window (no actor's, its step 0). */
void SlgCloseMapStatus(void)
{
  g_statusActor = -1;
  g_mapStatusStep = 0;
}

/* Draws a number string with the digits of the image set kind (image 0 '0' ... 9 '9', 11 '/'; spaces skipped),
   16 pixels a character, from pos. */
void SlgDrawNumber(char* text, short kind, short* pos)
{
  int SlgDrawWindowSprite(...);
  int x = pos[0];
  int c;
  for (; (c = *text) != 0; x += 16, text++) {
    if (c != ' ') {
      if (c == '/') c = 11;
      else c -= '0';
      SlgDrawWindowSprite(kind, c, x, pos[1]);
    }
  }
}

/* The same with the other digits (image 13 '0' ...). */
void SlgDrawNumber2(char* text, short kind, short* pos)
{
  int SlgDrawWindowSprite(...);
  int x = pos[0];
  int c;
  for (; (c = *text) != 0; x += 16, text++) {
    if (c != ' ') {
      if (c == '/') c = 11;
      else c -= '#';
      SlgDrawWindowSprite(kind, c, x, pos[1]);
    }
  }
}

void func_00475AE0(void)
{
}

/* Loads the status window's face (g_slgFace; 0x1FE when none is set) and starts its blinking ("InitFace"). */
int SlgInitFace(short internal)
{
  int DebugTrace2(...), LoadFaceOn(...), SlgRand(...);
  void SlgFreeFace(void);
  if (!g_slgFace) g_slgFace = 0x1fe;
  DebugTrace2("InitFace: No%d, InternalNo%d \n", g_slgFace, (int)internal);
  SlgFreeFace();
  LoadFaceOn(g_slgFace, 12, 0, 1);
  g_faceBlinkStart = GetGameTime();
  g_faceBlinkWait = (SlgRand() >> 3) & 248;
  g_faceBlinkFrame = 0;
  return 1;
}

/* Draws the face at pos (pixels) on plane: its picture (sprite 3), and every so often (a random wait,
   g_faceBlinkWait frames) a blink, its eyes' sprites 1, 2, 1 (g_faceBlinkSprites). */
void SlgDrawFace(int* pos, int plane)
{
  int GetFaceSprites(...), SlgPutSprite(...), SlgRand(...);
  int now = GetGameTime();
  int start = g_faceBlinkStart;
  int elapsed = now >= start ? now - start : now - start;
  int* sprites = (int*)GetFaceSprites();
  int x = pos[0] - 32, y = pos[1] - 354;
  SlgPutSprite(0, sprites[3], x, y, plane, 1, -1100, 0);
  if (g_faceBlinkWait <= elapsed * 60 / 1000) {
    SlgPutSprite(0, sprites[g_faceBlinkSprites[g_faceBlinkFrame]], x, y, plane, 1, -1100, 0);
    if (++g_faceBlinkFrame >= 3) {
      g_faceBlinkStart = now;
      g_faceBlinkWait = (SlgRand() >> 3) & 248;
      g_faceBlinkFrame = 0;
    }
  }
}

/* Frees the face. */
void SlgFreeFace(void)
{
  int FreeFace(...);
  FreeFace();
}

/* The status window's opening and closing, a step a call (returned): 0 starts the zoom in (a rectangle from the
   window's corner grows to 304 x 400 pixels in 16 frames), 1 zooms, 2 draws the window (SlgDrawStatusWindow), 3
   starts the zoom out, 4 zooms out, 5 closed. */
short SlgZoomStatusWindow(SlgActor* actor, short* pos, short state)
{
  int SlgAlloc(...), DebugTrace2(...), SlgDrawSystemSpriteInRect(...), SlgDrawStatusWindow(...), SlgFree(...);
  extern double D_0051B3B0;
  int now = GetGameTime(), delta;
  switch (state) {
  case 0:
    g_statusZoom = (StatusZoom*)SlgAlloc(48);
    memset(g_statusZoom, 0, 48);
    g_statusZoom->left = (pos[0] + g_statusLayout.item[0].x * 2) << 16;
    g_statusZoom->right = (pos[0] + g_statusLayout.item[0].x * 2) << 16;
    g_statusZoom->top = (pos[1] + g_statusLayout.item[0].y * 2) << 16;
    g_statusZoom->bottom = (pos[1] + g_statusLayout.item[0].y * 2) << 16;
    memcpy(&g_statusZoom->fromLeft, g_statusZoom, 16);
    g_statusZoom->frames = 16;
    g_statusZoom->start = now;
    state = 1;
    break;
  case 1:
    DebugTrace2("Zooming In left:%d top:%d\n", g_statusZoom->left, g_statusZoom->top);
    if (now >= g_statusZoom->start) now -= g_statusZoom->start;
    else now -= g_statusZoom->start;
    now = now * 60 / 1000;
    delta = (now * 0x1300000) / 2 / 16;
    g_statusZoom->left = g_statusZoom->fromLeft - delta;
    g_statusZoom->right = g_statusZoom->fromRight + delta;
    delta = (now * 0x1900000) / 2 / 16;
    g_statusZoom->top = g_statusZoom->fromTop - delta;
    g_statusZoom->bottom = g_statusZoom->fromBottom + delta;
    SlgDrawSystemSpriteInRect(4, 1, g_statusZoom);
    if (g_statusZoom->frames <= now) state = 2;
    break;
  case 2:
    SlgDrawStatusWindow(actor, pos);
    break;
  case 3:
    SlgDrawSystemSpriteInRect(4, 1, g_statusZoom);
    g_statusZoom->frames = 16;
    g_statusZoom->left = (pos[0] + g_statusLayout.item[0].x * 2) << 16;
    g_statusZoom->right = (int)((pos[0] + g_statusLayout.item[0].x * 2 + D_0051E890) * D_0051B3B0);
    g_statusZoom->top = (pos[1] + g_statusLayout.item[0].y * 2) << 16;
    g_statusZoom->bottom = (int)((pos[1] + g_statusLayout.item[0].y * 2 + D_0051E888) * D_0051B3B0);
    memcpy(&g_statusZoom->fromLeft, g_statusZoom, 16);
    g_statusZoom->start = now;
    state = 4;
    break;
  case 4:
    DebugTrace2("Zooming Out left:%d top:%d\n", g_statusZoom->left, g_statusZoom->top);
    if (now >= g_statusZoom->start) now -= g_statusZoom->start;
    else now -= g_statusZoom->start;
    now = now * 60 / 1000;
    delta = (now * 0x1300000) / 2 / 16;
    g_statusZoom->left = g_statusZoom->fromLeft + delta;
    g_statusZoom->right = g_statusZoom->fromRight - delta;
    delta = (now * 0x1900000) / 2 / 16;
    g_statusZoom->top = g_statusZoom->fromTop + delta;
    g_statusZoom->bottom = g_statusZoom->fromBottom - delta;
    SlgDrawSystemSpriteInRect(4, 1, g_statusZoom);
    if (g_statusZoom->frames <= now) {
      SlgFree(g_statusZoom);
      state = 5;
    }
    break;
  }
  return state;
}

extern int D_00AE8DF8, D_00AE8E90;
int SlgDrawNumber(...), SlgDrawNumber2(...), SlgDrawWindowSprite(...);
struct ScreenPoint { short x, y; };
int SlgActorOrder(...), func_00475AE0(...), SlgGetTrustLevel(...);
void SlgSetFaceForInternal(unsigned short);
void SlgDrawGauge(short*, int, int, int, int);

/* Draws the status window of an actor at base: its number among the units, hp/maxHp and kiai/maxKiai (numbers and
   gauges), its three sets of values (the unit's field_08, field_0C, field_14: unclear which), what its trust level
   adds (g_slgTrustBonus), its face ... (g_statusLayout's items). */
void SlgDrawStatusWindow(SlgActor* actor, short* pos)
{
    short* base;
    ScreenPoint at;
    int n = 0;
    int a[2], b[2], c[2];
    char buf[16];
#define ITEM g_statusLayout.item[i]
    if (g_statusLayout.n > 0) {
        base = pos;
        do {
            int i = (short)n;
            switch (ITEM.kind) {
            case -1:   /* its number among the units */
                wsprintfA(buf, "%2d/%2d", SlgActorOrder(actor), SLG_ACTOR_COUNT32);
                at.x = ITEM.x * 2 + base[0]; at.y = ITEM.y * 2 + base[1];
                SlgDrawNumber(buf, 7, &at);
                break;
            case -2:   /* hp */
                wsprintfA(buf, "%4d/%4d", (int)actor->unit.hp, (int)actor->unit.maxHp);
                at.x = ITEM.x * 2 + base[0]; at.y = ITEM.y * 2 + base[1];
                SlgDrawNumber(buf, 7, &at);
                break;
            case -3:   /* kiai */
                wsprintfA(buf, "%4d/%4d", (int)actor->unit.kiai, (int)actor->unit.maxKiai);
                at.x = ITEM.x * 2 + base[0]; at.y = ITEM.y * 2 + base[1];
                SlgDrawNumber(buf, 7, &at);
                break;
            case -7:   /* the hp gauge */
                at.x = ITEM.x * 2 + base[0]; at.y = ITEM.y * 2 + base[1];
                SlgDrawGauge((short*)&at, 5, actor->unit.hp, actor->unit.maxHp, 128);
                break;
            case -8:   /* the kiai gauge */
                at.x = ITEM.x * 2 + base[0]; at.y = ITEM.y * 2 + base[1];
                SlgDrawGauge((short*)&at, 6, actor->unit.kiai, actor->unit.maxKiai, 128);
                break;
            case -9:
                at.x = ITEM.x * 2 + base[0]; at.y = ITEM.y * 2 + base[1];
                wsprintfA(buf, "%2d", actor->unit.field_08[0]); SlgDrawNumber2(buf, 7, &at);
                at.x += 64;
                wsprintfA(buf, "%2d", actor->unit.field_08[1]); SlgDrawNumber2(buf, 7, &at);
                at.x += 64;
                wsprintfA(buf, "%2d", actor->unit.field_08[2]); SlgDrawNumber2(buf, 7, &at);
                break;
            case -10:
                at.x = ITEM.x * 2 + base[0]; at.y = ITEM.y * 2 + base[1];
                wsprintfA(buf, "%2d", actor->unit.field_0C[0]); SlgDrawNumber2(buf, 7, &at);
                at.x += 64;
                wsprintfA(buf, "%2d", actor->unit.field_0C[1]); SlgDrawNumber2(buf, 7, &at);
                at.x += 64;
                wsprintfA(buf, "%2d", actor->unit.field_0C[2]); SlgDrawNumber2(buf, 7, &at);
                break;
            case -11:   /* what the trust level adds */
                at.x = ITEM.x * 2 + base[0]; at.y = ITEM.y * 2 + base[1];
                wsprintfA(buf, "%2d", g_slgTrustBonus[SlgGetTrustLevel(actor)][0]); SlgDrawNumber2(buf, 7, &at);
                at.x += 64;
                wsprintfA(buf, "%2d", g_slgTrustBonus[SlgGetTrustLevel(actor)][1]); SlgDrawNumber2(buf, 7, &at);
                at.x += 64;
                wsprintfA(buf, "%2d", g_slgTrustBonus[SlgGetTrustLevel(actor)][2]); SlgDrawNumber2(buf, 7, &at);
                break;
            case -12:
                at.x = ITEM.x * 2 + base[0]; at.y = ITEM.y * 2 + base[1];
                wsprintfA(buf, "%2d", actor->unit.attack); SlgDrawNumber(buf, 7, &at);
                at.x += 64;
                wsprintfA(buf, "%2d", actor->unit.defence); SlgDrawNumber(buf, 7, &at);
                at.x += 64;
                wsprintfA(buf, "%2d", actor->unit.move); SlgDrawNumber(buf, 7, &at);
                break;
            case -13:   /* the face */
                a[0] = (base[0] + ITEM.x * 2) << 16; a[1] = (base[1] + ITEM.y * 2) << 16;
                SlgDrawFace(a, 4);
                break;
            case -14:   /* the unit's pictures (two image sets: unclear which) */
                at.x = ITEM.x * 2 + base[0]; at.y = ITEM.y * 2 + base[1];
                b[0] = (base[0] + g_statusLayout.item[0].x * 2 - 320) << 16; b[1] = (base[1] + g_statusLayout.item[0].y * 2 - 240) << 16;
                SlgDrawUnit(D_00AE8DF8, actor->unitType, -1100, b, 4, 1);
                break;
            case -15:
                at.x = ITEM.x * 2 + base[0]; at.y = ITEM.y * 2 + base[1];
                c[0] = (base[0] + g_statusLayout.item[0].x * 2 - 320) << 16; c[1] = (base[1] + g_statusLayout.item[0].y * 2 - 240) << 16;
                SlgDrawUnit(D_00AE8E90, actor->unitType, -1100, c, 4, 1);
                break;
            default:
                SlgDrawWindowSprite(ITEM.kind, ITEM.id, base[0] + ITEM.x * 2, base[1] + ITEM.y * 2);
                break;
            }
            ++n;
        } while ((int)(short)n < (int)(*(unsigned*)&g_statusLayout & 65535));   /* (the count read as 32 bits, masked) */
    }
#undef ITEM
}

/* The screen position (from the screen's middle, 16.16) of a point of the map (16.16), its cell's height counted. */
void SlgMapPointToScreen(int* out, int* in)
{
  short pos[2];
  SlgSnapToCell(pos, (short)(in[0] >> 16), (short)(in[1] >> 16));
  SlgPixelToCell(pos, pos[0], pos[1]);
  unsigned cell = g_slgState.mapCells[pos[1]][pos[0]];
  out[0] = in[0] - (g_slgState.scrollX + 0x140) * 0x10000;
  out[1] = in[1] - ((cell & 0x1f) * 0x30 + g_slgState.scrollY + 0xd8) * 0x10000;
}

/* Opens the status window on an actor: its number, the face its character shows (g_slgState.faces: by character, 0
   normal, 1 trusting (level 11 on), 2 hurt (hp at 20% or less; 30% for side 2)). */
void SlgOpenStatusWindow(SlgActor* actor)
{
    int id = SlgActorOrder(actor);
    func_00475AE0(actor);
    int mode = 0;
    switch ((unsigned char)actor->side) {
    case 0:
        if (actor->unit.hp * 100 / actor->unit.maxHp <= 20) mode = 2;
        else if (SlgGetTrustLevel(actor) >= 11) mode = 1;
        break;
    case 2:
        if (actor->unit.hp * 100 / actor->unit.maxHp <= 30) mode = 2;
        break;
    }
    SlgSetFaceForInternal(g_slgState.faces[(unsigned char)actor->character * 6 + mode]);
    SlgInitFace(g_slgState.faces[(unsigned char)actor->character * 6 + mode]);
    if (id == -1) g_statusNumber[0] = 0;
    else wsprintfA(g_statusNumber, "%2d", id + 1);
    g_statusActor = actor->index;
    g_mapStatusHover = 0;
}

/* Sets the status window's face (g_slgFace) to the face number that shows the internal face (SlgGetInternalFace's
   inverse; 0 when none does). */
void SlgSetFaceForInternal(int internal)
{
  unsigned char* faces = D_00AEAF18;
  short i;
  if (!faces) return;
  internal++;
  for (i = 0; i < 0x1fe; i++) {
    if ((unsigned short)faces[i] == (unsigned short)internal) {
      g_slgFace = i;
      return;
    }
  }
  g_slgFace = 0;
}

/* Draws a gauge at pos (pixels): value of max as a bar of width pixels (16-pixel pieces of the image set kind's,
   5 the hp's, 6 the kiai's, stretched; animated, a frame every 8). */
void SlgDrawGauge(short* pos, int kind, int value, int max, int width)
{
  int GetAnimeUnitSet(...), SlgDrawUnitScaled(...);
  RECT GetUnitRect(int, int, int, int);
  int scale[2], point[2];
  RECT rect;
  unsigned now = GetGameTime();
  unsigned elapsed = now >= D_00AF246C ? GetGameTime() - D_00AF246C : GetGameTime() - D_00AF246C;
  elapsed = elapsed * 60 / 1000;
  if (value) {
    if (value < max) width = value * width / max;
    else width = *(volatile int*)&width;   /* (steering: the game's code re-reads it) */
    unsigned frame = (elapsed >> 3) % 13;
    int pieces = width / 16;
    if (pieces) {
      point[0] = (pos[0] - 320) << 16;
      point[1] = (pos[1] - 240) << 16;
      int unit = GetAnimeFrameUnit(g_slgSystemSprites[kind].set, pieces - 1, frame);
      rect = GetUnitRect(GetAnimeUnitSet(g_slgSystemSprites[kind].set), unit, 0, 0);
      scale[0] = (pieces << 20) / (rect.right - rect.left);
      scale[1] = 0x80000 / (rect.bottom - rect.top);
      SlgDrawUnitScaled(g_slgSystemSprites[kind].set, unit, -1100, point, 4, 1, scale);
    }
    width %= 16;
    if (width) {
      point[0] = ((pieces - 20) * 16 + pos[0]) << 16;
      point[1] = (pos[1] - 240) << 16;
      int unit = GetAnimeFrameUnit(g_slgSystemSprites[kind].set, 0, frame);
      rect = GetUnitRect(GetAnimeUnitSet(g_slgSystemSprites[kind].set), unit, 0, 0);
      scale[0] = (width << 16) / (rect.right - rect.left);
      scale[1] = 0x80000 / (rect.bottom - rect.top);
      SlgDrawUnitScaled(g_slgSystemSprites[kind].set, unit, -1100, point, 4, 1, scale);
    }
  }
}

/* Draws the small status window (g_smallStatusLayout's items) of an actor at pos: its number (g_statusNumber), its hp and kiai
   gauges, its unit's picture, its face. */
void SlgDrawSmallStatus(short* pos, SlgActor* actor, int unused)
{
  extern int D_00AE8E44;
  int fixed[2], face[2];
  ScreenPoint at;
  int i = 0;
  if (g_smallStatusLayout.n > 0) {
    SlgActor* a = actor;
    short* y = &g_smallStatusLayout.item[0].y;   /* (the game's pointer: at each item's y) */
    /* (steering: x read through an unsigned address, or the pointer moves to the item's x) */
#define ITEM_X (*(short*)((unsigned)y - 2u))
    do {
      short* kind = y + 1;
      switch (*kind) {
      case -1:   /* its number */
        at.x = pos[0] + 108;
        at.y = pos[1] + 18;
        SlgDrawNumber(g_statusNumber, 7, &at);
        at.x = pos[0] + 144;
        at.y = pos[1] + 18;
        SlgDrawWindowSprite(4, 4, (int)at.x, (int)at.y);
        break;
      case -3:   /* the hp gauge */
        at.x = ITEM_X * 2 + pos[0];
        at.y = *y * 2 + pos[1];
        SlgDrawGauge((short*)&at, 5, (int)a->unit.hp, (int)a->unit.maxHp, 64);
        break;
      case -4:   /* the kiai gauge */
        at.x = ITEM_X * 2 + pos[0];
        at.y = *y * 2 + pos[1];
        SlgDrawGauge((short*)&at, 6, (int)a->unit.kiai, (int)a->unit.maxKiai, 64);
        break;
      case -5:   /* the unit's picture */
        at.x = ITEM_X * 2 + pos[0];
        at.y = *y * 2 + pos[1];
        fixed[0] = (pos[0] - 320) * 65536;
        fixed[1] = (pos[1] - 240) * 65536;
        SlgDrawUnit(D_00AE8E44, (unsigned)a->unitType, -1100, fixed, 4, 1);
        break;
      case -6:   /* the face */
        face[0] = pos[0] + 16;
        face[1] = pos[1] + 16;
        SlgDrawFace(face, 4);
        break;
      case -2:
        break;
      default:
        SlgDrawWindowSprite(4, 0, pos[0] + ITEM_X * 2, pos[1] + *y * 2);
      }
      ++i;
      y += 4;
    } while (i < (int)(*(unsigned*)&g_smallStatusLayout & 65535));   /* (the count read as 32 bits, masked) */
#undef ITEM_X
  }
}

void SlgMoveMapCursorScrolling(int, int);
void SlgMoveMapCursorOnScreen(int, int);
void SlgSetMacroVar(int, int);
SlgActor* SlgGetSideCharacterActor(int, int);
void SlgUpdateTrustBonus(void*);
int SlgIsActorSideUnitType(unsigned, unsigned, short);
unsigned short SlgGetCellActor(void*);

/* The map's status window, a step a frame (g_mapStatusStep): 0 waits for the cursor to rest 12 frames on an actor
   (flags 0x1000) and opens the window on it (g_mapStatusActor), 1 draws it beside the actor (closing it when the cursor
   leaves) and, in mode 6, slides the screen 0x60 pixels away when the cursor is under the window's place (2 to the
   right, 3 to the left: 8 pixels a frame), -1 resets. */
void SlgRunMapStatus(int mode)
{
  int now = GetGameTime();
  int elapsed = (now >= g_mapStatusTime ? now - g_mapStatusTime : now - g_mapStatusTime) * 60 / 1000;
  switch (g_mapStatusStep) {
  case 0: {
    unsigned short id;
    int frames, start;
    id = SlgGetCellActor(&g_slgState.cursorCell);
    if (id != 0xffff) {
      if (!(g_slgState.actors[id].flags & 0x1000)) break;
      ++g_mapStatusHover;
      if (g_mapStatusHover == 0) g_mapStatusTime = now;
      start = g_mapStatusTime;
      now = (now >= start ? now - start : now - start);
      frames = now * 60 / 1000;
      if (frames < 12) break;
      g_mapStatusActor = id;
      SlgOpenStatusWindow(&g_slgState.actors[id]);
      g_mapStatusStep = 1;
      return;
    }
    g_mapStatusTime = now;
    g_mapStatusHover = 0;
    return;
  }
  case 1: {
    unsigned short id;
    ScreenPoint pos, mark;
    int x, y;
    int zero;
    id = SlgGetCellActor(&g_slgState.cursorCell);
    if (id == 0xffff || id != g_mapStatusActor) {
      SlgFreeFace();
      g_mapStatusStep = -1;
      return;
    }
    pos.x = g_slgState.cursorPoint - g_slgState.scrollX - 0x140;
    pos.y = g_slgState.field_536C - (g_slgState.actors[id].height >> 16) - *(int*)&g_slgState.scrollY - 0xf0;   /* (the scroll read as 32 bits, as the game's) */
    mark = pos;
    pos.x -= 0x63;
    pos.y -= 0xb0;
    zero = 0;
    if (mode == 6) {
      if (pos.x >= -0xc0 && pos.x <= -0x60) {
        g_mapStatusStep = 2 + ((int)g_slgState.scrollX + 0x280 > (int)g_slgState.mapData->width - 0x60);
        g_mapStatusTime = now;
        D_00AF2454 = zero;
        g_mapStatusSlideFrom = (int)g_slgState.scrollX;
        g_mapStatusSlideCursor = g_slgState.cursorX;
        return;
      }
      if (pos.x >= -0x60 && pos.x <= zero) {
        g_mapStatusStep = 2 + (g_slgState.scrollX > 0x60);
        g_mapStatusTime = now;
        D_00AF2454 = zero;
        g_mapStatusSlideFrom = (int)g_slgState.scrollX;
        g_mapStatusSlideCursor = g_slgState.cursorX;
        return;
      }
    }
    if (pos.x < -0x140) pos.x = -0x140;
    else if (pos.x + 0xc6 > 0x140) pos.x = 0x7a;
    if (pos.y < -0xf0) pos.y = -0xf0;
    else if (pos.y + 0x80 > 0xf0) pos.y = 0x70;
    pos.x += 0x140;
    pos.y += 0xf0;
    SlgDrawSmallStatus((short*)&pos, &g_slgState.actors[id], zero);
    mark.x += 0x140;
    mark.y += 0xf0;
    /* the mark over the actor, bobbing */
    SlgDrawWindowSprite(4, 2, mark.x - 0xc, mark.y - 0x36 + ((elapsed >> 3) & 3) * 2);
    return;
  }
  case 2:
    g_slgState.scrollX = g_mapStatusSlideFrom + elapsed * 8;
    g_slgState.cursorX = g_mapStatusSlideCursor - elapsed * 0x80000;
    if (elapsed * 8 >= 0x60) {
      g_mapStatusStep = 1;
      g_slgState.scrollX = g_mapStatusSlideFrom + 0x60;
      g_slgState.cursorX = g_mapStatusSlideCursor - 0x600000;
    }
    ++D_00AF2454;
    return;
  case 3:
    g_slgState.scrollX = g_mapStatusSlideFrom - elapsed * 8;
    g_slgState.cursorX = g_mapStatusSlideCursor + elapsed * 0x80000;
    if (elapsed * 8 >= 0x60) {
      g_mapStatusStep = 1;
      g_slgState.scrollX = g_mapStatusSlideFrom - 0x60;
      g_slgState.cursorX = g_mapStatusSlideCursor - (int)0xffa00000;
    }
    ++D_00AF2454;
    return;
  case -1:
    g_mapStatusTime = now;
    g_mapStatusHover = 0;
    g_mapStatusStep = 0;
    g_mapStatusActor = 0xffff;
    break;
  }
}

/* Closes the map's status window and stops D_00AF240C's anime. */
void SlgEndMapStatus(void)
{
  int StopAnime(...);
  if (g_mapStatusStep == 1) SlgFreeFace();
  g_mapStatusStep = 0;
  g_mapStatusActor = 0xffff;
  g_mapStatusHover = 0;
  if (D_00AF240C[0] != 0) StopAnime(D_00AF240C);
}

/* The unit's three totals (field_14) of its three sets of values. */
void SlgSumUnitValues(SlgUnitData* unit)
{
  unit->attack = unit->field_10[0] + unit->field_0C[0] + unit->field_08[0];
  unit->defence = unit->field_10[1] + unit->field_0C[1] + unit->field_08[1];
  unit->move = unit->field_10[2] + unit->field_0C[2] + unit->field_08[2];
}

/* Sets an actor's field_10 values to what its trust level adds (g_slgTrustBonus). */
void SlgApplyTrustBonus(SlgActor* actor)
{
  int level = SlgGetTrustLevel(actor);
  actor->unit.field_10[0] = g_slgTrustBonus[level][0];
  actor->unit.field_10[1] = g_slgTrustBonus[level][1];
  actor->unit.field_10[2] = g_slgTrustBonus[level][2];
}

void func_00477150(void)
{
}

void func_00477160(void)
{
  func_00477150();
}

/* Moves the cursor a frame: to the mouse while it is used, else by the arrow buttons (5 up, 6 down, 7 left,
   8 right; button 1 for 8 times as fast), at the options' speed (SystemData::speed). */
void SlgMoveMapCursor(int fixed)
{
  int SlgCursorMoved(...), SlgGetCursorPos(...), SlgMoveMapCursorBy(...);
  int mouse[2];
  int now = GetGameTime();
  int x, y;
  if (SlgCursorMoved()) {
    SlgGetCursorPos(mouse);
    x = (mouse[0] - (short)(g_slgState.cursorX >> 16)) << 16;
    y = (mouse[1] - (short)(g_slgState.cursorY >> 16)) << 16;
  } else {
    int speed = 1 << (unsigned char)GetSystemData()->speed;
    if (IsButtonHeld(1)) speed <<= 3;
    int moved = (unsigned int)((now - g_cursorMoveTime) * speed * 0x3c0000) / 1000;
    speed <<= 16;
    int step = speed < moved ? moved : speed;
    x = 0;
    y = 0;
    if (IsButtonHeld(5)) y = -step;
    if (IsButtonHeld(6)) y += step;
    if (IsButtonHeld(7)) x = -step * 2;
    if (IsButtonHeld(8)) x += step * 2;
  }
  SlgMoveMapCursorBy(x, y, fixed);
  g_cursorMoveTime = now;
}

/* Moves the cursor by (dx, dy) (16.16), scrolling the screen at its edges unless fixed; then puts the cursor on
   the cell's middle (not onto cells flagged 0x800, unless fixed) and g_slgState.mapX/Y on the map there. */
void SlgMoveMapCursorBy(int dx, int dy, short fixed)
{
  unsigned short noScroll = (unsigned short)fixed;
  ScreenPoint point, cell;
  if (!noScroll) SlgMoveMapCursorScrolling(dx, dy);
  else SlgMoveMapCursorOnScreen(dx, dy);
  SlgSnapToCell((short*)&point, (short)(g_slgState.cursorX >> 16) + 320 + g_slgState.scrollX, (short)(g_slgState.cursorY >> 16) + 240 + g_slgState.scrollY);
  SlgPixelToCell((short*)&cell, point.x, point.y);
  if (!(g_slgMapCells2[cell.y][cell.x] & 0x800) && !noScroll) {
    g_slgState.cursorMapY = (g_slgState.cursorMapX = point.x, point.y);
  }
  g_slgState.mapY = g_slgState.cursorMapY;
  g_slgState.mapX = g_slgState.cursorMapX;
  SlgPixelToCell((short*)&cell, g_slgState.mapX, g_slgState.mapY);
  int height = g_slgMapCells2[cell.y][cell.x] & 31;
  g_slgState.mapY = (short)(g_slgState.mapY + height * 48);
  if (g_slgState.mapY >= 2048) g_slgState.mapY = 2078;
}

/* Moves the cursor by (x, y) (16.16) within the screen, scrolling the screen instead while the cursor is near its
   edges (200 pixels from the middle across, 50 up, 100 down) and the map goes on. */
void SlgMoveMapCursorScrolling(int x, int y)
{
  if (g_slgState.cursorX + x <= -0xc80000) {
    if ((short)(x >> 16) + g_slgState.scrollX <= 0) {
      g_slgState.scrollX = 0;
      g_slgState.scrollFxX = 0;
      g_slgState.cursorX += x;
      if (g_slgState.cursorX <= -0x1400000) g_slgState.cursorX = -0x1400000;
    } else if (g_slgState.scrollX > 0) {
      g_slgState.cursorX = -0xc80000;
      g_slgState.scrollFxX += x;
      g_slgState.scrollX += (short)(x >> 16);
    } else g_slgState.cursorX += x;
  } else if (g_slgState.cursorX + x > 0xc80000) {
    if ((short)(x >> 16) + g_slgState.scrollX >= g_slgState.mapData->width - 640) {
      g_slgState.scrollX = g_slgState.mapData->width - 640;
      g_slgState.scrollFxX = (g_slgState.mapData->width - 640) << 16;
      g_slgState.cursorX += x;
      if (g_slgState.cursorX >= 0x1400000) g_slgState.cursorX = 0x1400000;
    } else if (g_slgState.scrollX < g_slgState.mapData->width - 640) {
      g_slgState.scrollX += (short)(x >> 16);
      g_slgState.scrollFxX += x;
      g_slgState.cursorX = 0xc80000;
    } else g_slgState.cursorX += x;
  } else g_slgState.cursorX += x;
  int newY = g_slgState.cursorY + y;
  if (newY < -0x320000) {
    if ((short)(y >> 16) + g_slgState.scrollY <= 0) {
      g_slgState.scrollY = 0;
      g_slgState.scrollFxY = 0;
      g_slgState.cursorY = newY;
      if (newY <= -0xf00000) g_slgState.cursorY = -0xf00000;
    } else if (g_slgState.scrollY > 0) {
      g_slgState.scrollY += (short)(y >> 16);
      g_slgState.scrollFxY += y;
      g_slgState.cursorY = -0x320000;
    } else goto storeY;
  } else if (newY > 0x640000) {
    if ((short)(y >> 16) + g_slgState.scrollY >= g_slgState.mapData->height - 480) {
      g_slgState.scrollY = g_slgState.mapData->height - 480;
      g_slgState.scrollFxY = g_slgState.scrollY << 16;
      g_slgState.cursorY = newY;
      if (newY >= 0xf00000) g_slgState.cursorY = 0xf00000;
    } else if (g_slgState.scrollY < g_slgState.mapData->height - 480) {
      g_slgState.scrollY += (short)(y >> 16);
      g_slgState.scrollFxY += y;
      g_slgState.cursorY = 0x640000;
    } else goto storeY;
  } else {
storeY:
    g_slgState.cursorY = newY;
  }
}

/* Moves the cursor by (dx, dy) (16.16) within the screen, without scrolling. */
void SlgMoveMapCursorOnScreen(int dx, int dy)
{
  int x = dx + g_slgState.cursorX;
  if (x <= -0x1400000) {
    g_slgState.cursorX = -0x1400000;
  } else {
    g_slgState.cursorX = 0x1400000;
    if (x < 0x1400000) g_slgState.cursorX = x;
  }
  {
    int y = dy + g_slgState.cursorY;
    if (y <= -0xf00000) {
      g_slgState.cursorY = -0xf00000;
      return;
    }
    g_slgState.cursorY = 0xf00000;
    if (y < 0xf00000) g_slgState.cursorY = y;
  }
}

/* Opens the message window for the SLG's messages. */
void SlgOpenMessageWindow(void)
{
  int CreateMessageWindow(...);
  int SlgSaveAndShowPlane(...);
  CreateMessageWindow(0);
  SlgSaveAndShowPlane(8, 3);
}

void func_004776B0(void)
{
}

void DestroyMessageWindow();
void SlgRestorePlanes();

/* Closes it. */
void SlgCloseMessageWindow()
{
  DestroyMessageWindow();
  SlgRestorePlanes();
}

/* Starts a message with a face: closes the map's status window, opens the message window and its face. */
void SlgStartFaceMessage(short face, int message)
{
  extern int g_slgMainState;
  int StartSlgMessage(...);
  int n;
  g_slgFace = face;
  n = face;
  SlgEndMapStatus();
  SlgOpenMessageWindow();
  SlgSetFaceForInternal(n);
  SlgInitFace(n);
  StartSlgMessage(g_slgMainState, -192, 96, message);
}

/* Shows a message with a face, a step a call (g_faceMessageStep): 1 once it is over and the window closed. */
int SlgFaceMessage(int face, int message)
{
  int WaitSlgMessage(...);
  int done = 0;
  switch (g_faceMessageStep) {
  case 0:
    SlgStartFaceMessage(face, message);
    g_faceMessageStep = 1;
  case 1:
    SlgDrawFace(g_slgFacePos, 8);
    func_004776B0();
    if (WaitSlgMessage()) g_faceMessageStep = 2;
    break;
  case 2:
    SlgFreeFace();
    SlgCloseMessageWindow();
    g_faceMessageStep = 0;
    done = 1;
    break;
  default:
    for (;;) {}
  }
  return done;
}

int func_00477790(void)
{
  return 1;
}

int func_004777A0(void)
{
  return 1;
}

/* 1 when no actor of the side is in play (step 255: not in play). */
int SlgIsSideOut(int side)
{
  int none = 1;
  int i;
  int count = SLG_ACTOR_COUNT32;
  for (i = 0; i < count; i++) {
    if (side == (unsigned char)g_slgState.actors[i].side && g_slgState.actors[i].step != 255) {
      none = 0;
      break;
    }
  }
  return none;
}

/* 1 when no actor of the unit type is in play. */
int SlgIsUnitTypeOut(int unitType)
{
  int none = 1;
  int i;
  int count = SLG_ACTOR_COUNT32;
  for (i = 0; i < count; i++) {
    if (unitType == g_slgState.actors[i].unitType && g_slgState.actors[i].step != 255) {
      none = 0;
      break;
    }
  }
  return none;
}

/* 1 when no actor of the side and character is in play. */
int SlgIsCharacterOut(int side, int character)
{
  int none = 1;
  int i;
  int count = SLG_ACTOR_COUNT32;
  for (i = 0; i < count; i++) {
    if (side == (unsigned char)g_slgState.actors[i].side && character == g_slgState.actors[i].character && g_slgState.actors[i].step != 255) {
      none = 0;
      break;
    }
  }
  return none;
}

/* 1 when the Flower Division's character (1 Sakura ... 6 Kanna) is not in play. */
int SlgIsHanagumiOut(int character)
{
  return SlgIsCharacterOut(0, character);
}

/* 1 with a chance of percent in 100. */
int SlgChance(int percent)
{
  int SlgRand(...);
  return (int)((SlgRand() & 65535) * 100) < percent * 65536;
}

/* A character's trust (1 Sakura ... 6 Kanna; others count as 1): its macro variable (g_trustVars), less 0x8000. */
int SlgGetTrust(int character)
{
  int SlgGetMacroVar(...);
  if (character < 1 || character > 6) character = 1;
  unsigned value = SlgGetMacroVar((int)(char)g_trustVars[character]);
  return (value & 0xffff) - 0x8000;
}

/* Sets it, and updates the character's actor. */
void SlgSetTrust(int character, int trust)
{
  SlgActor* actor;
  if (character < 1 || character > 6) return;
  SlgSetMacroVar((int)(signed char)g_trustVars[character], trust + 0x8000);
  actor = SlgGetSideCharacterActor(0, character);
  if (actor != 0) SlgUpdateTrustBonus(actor);
}

/* A character's other value, D_0051E898's macro variables (10, 20 ...; unclear), less 0x8000. */
int func_00477960(int character)
{
  int SlgGetMacroVar(...);
  if (character < 1 || character > 6) character = 1;
  unsigned value = SlgGetMacroVar((int)(char)D_0051E898[character]);
  return (value & 0xffff) - 0x8000;
}

/* Sets it, and updates the character's actor. */
void func_00477990(int character, int value)
{
  SlgActor* actor;
  if (character < 1 || character > 6) return;
  SlgSetMacroVar((int)(signed char)D_0051E898[character], value + 0x8000);
  actor = SlgGetSideCharacterActor(0, character);
  if (actor != 0) SlgUpdateTrustBonus(actor);
}

/* The character with the most trust (the first of equals). */
int SlgMostTrusted()
{
  int SlgGetTrust(int);
  int best = 1;
  int max = (-2147483647 - 1);
  int i = 1;
  do {
    int n = SlgGetTrust(i);
    if (max < n) {
      max = n;
      best = i;
    }
    ++i;
  } while (i < 7);
  return best;
}

/* The same among those in play. */
int SlgMostTrustedInPlay(void)
{
  int best = 1;
  int max = (-2147483647 - 1);
  int i = 1;
  do {
    if (SlgIsHanagumiOut(i) == 0) {
      int n = SlgGetTrust(i);
      if (max < n) {
        max = n;
        best = i;
      }
    }
    i = i + 1;
  } while (i < 7);
  return best;
}

/* The character with the most of the other value. */
int func_00477A40()
{
    int best = 1;
  int max = (-2147483647 - 1);
  int i = 1;
  do {
    int n = func_00477960(i);
    if (max < n) {
      max = n;
      best = i;
    }
    ++i;
  } while (i < 7);
  return best;
}

int func_00477960(int);

/* The same among those in play. */
int func_00477A70()
{
  int best = 1;
  int max = (-2147483647 - 1);
  int i = 1;
  do {
    if (!SlgIsHanagumiOut(i)) {
      int n = func_00477960(i);
      if (max < n) {
        max = n;
        best = i;
      }
    }
    ++i;
  } while (i < 7);
  return best;
}

/* The events' tests of the actors of the battle's last action (g_slgState.field_53DA: the actor that acted, g_slgState.field_53DE:
   the other one, g_slgState.field_53D4's bit 8 picks it; g_slgState.field_53DC, g_slgState.felledBy, g_slgState.covered: others the SLG sets: unclear
   which). A character is one of the Flower Division's (1 Sakura ... 6 Kanna), side 0. */

/* "PP" (the conditions' keyword): whether g_slgState.field_53DA's actor (the one whose turn started) is the character. */
int SlgIsTurnActorCharacter(int character)
{
  int SlgIsActorCharacter(unsigned character, short index);
  short index = g_slgState.field_53DA;
  if (index == -1) return 0;
  return SlgIsActorCharacter(character, index);
}

/* Whether the actor (its index) is the Flower Division's character. */
int SlgIsActorCharacter(unsigned character, short index)
{
  if (g_slgState.actors[index].side == 0 && character == g_slgState.actors[index].character) return 1;
  return 0;
}

/* Whether g_slgState.field_53DA's actor (g_slgState.field_53DE's with g_slgState.field_53D4's bit 8) is the character. */
int func_00477B20(int character)
{
  int SlgIsActorCharacter(unsigned character, short index);
  short acted = g_slgState.field_53DA;
  unsigned short other = g_slgState.field_53DE;
  if (acted != -1 && other != 0xffff) {
    if ((g_slgState.field_53D4 & 8) == 0) return SlgIsActorCharacter(character, acted);
    return SlgIsActorCharacter(character, other);
  }
  return 0;
}

/* "PGU": whether g_slgState.field_53DA's actor (the one whose turn started) is of the side and unit type. */
int SlgIsTurnActorSideUnitType(int side, int unitType)
{
  short index = g_slgState.field_53DA;
  if (index == -1) return 0;
  return SlgIsActorSideUnitType(side, unitType, index);
}

/* Whether the actor (its index) is of the side and unit type. */
int SlgIsActorSideUnitType(unsigned side, unsigned unitType, short index)
{
  if (side == (unsigned char)g_slgState.actors[index].side && unitType == g_slgState.actors[index].unitType) return 1;
  return 0;
}

/* Whether g_slgState.field_53DA's actor (g_slgState.field_53DE's with g_slgState.field_53D4's bit 8) is of the side and unit type. */
int func_00477C00(int side, int unitType)
{
  /* (steering: the indices kept in the low halves of ints, and the parameters re-read, as the game's code does) */
  int acted, other;
  *(short*)&acted = g_slgState.field_53DA;
  *(short*)&other = g_slgState.field_53DE;
  if (*(short*)&acted == -1) return 0;
  int index = acted;
  if (g_slgState.field_53D4 & 8) index = other;
  int t = *(volatile int*)&unitType, s = *(volatile int*)&side;
  return SlgIsActorSideUnitType(s, t, index);
}

/* Whether g_slgState.field_53DC's actor is the character. */
int func_00477C50(unsigned int character)
{
  int i;
  if ((unsigned short)(*(unsigned int*)&g_slgState.field_53DC) != 0xffff) {
    i = (*(unsigned int*)&g_slgState.field_53DC) & 0xffff;
    if (g_slgState.actors[i].side == 0 && character == g_slgState.actors[i].character) return 1;
  }
  return 0;
}

/* Whether g_slgState.field_53DC's actor is of the side and unit type. */
int func_00477CA0(unsigned int side, unsigned int unitType)
{
  int i;
  if ((unsigned short)(*(unsigned int*)&g_slgState.field_53DC) != 0xffff) {
    i = (*(unsigned int*)&g_slgState.field_53DC) & 0xffff;
    if (side == (unsigned char)g_slgState.actors[i].side && unitType == g_slgState.actors[i].unitType) return 1;
  }
  return 0;
}

/* The index of the first actor of the unit type (g_slgState.actorCount when none). */
int SlgFindUnitType(unsigned int unitType)
{
  int i = 0;
  int count = SLG_ACTOR_COUNT32;
  while (i < count) {
    if (unitType == g_slgState.actors[i].unitType) return i;
    ++i;
  }
  return i;
}

/* The index of the first actor of the side and unit type (g_slgState.actorCount when none). */
int SlgFindSideUnitType(unsigned int side, unsigned int unitType)
{
  int i = 0;
  int count = SLG_ACTOR_COUNT32;
  SlgActor* actor;
  if (count > 0) {
    actor = g_slgState.actors;
    do {
      if (side == (unsigned char)actor->side && unitType == actor->unitType) return i;
      ++i;
      actor++;
    } while (i < count);
  }
  return i;
}

/* The index of the first actor of the side and character (g_slgState.actorCount when none). */
int SlgFindSideCharacter(unsigned int side, unsigned int character)
{
  int i = 0;
  int count = SLG_ACTOR_COUNT32;
  SlgActor* actor;
  if (count > 0) {
    actor = g_slgState.actors;
    do {
      if (side == (unsigned char)actor->side && character == actor->character) return i;
      ++i;
      actor++;
    } while (i < count);
  }
  return i;
}

/* The first actor of the side and character (0 when none). */
SlgActor* SlgGetSideCharacterActor(int side, int character)
{
  unsigned i = SlgFindSideCharacter(side, character);
  if (i == SLG_ACTOR_COUNT32) return 0;
  return &g_slgState.actors[i];
}

/* The middle of the cell a point is in, its height added to the y (g_slgMapCells2's height). */
void SlgSnapToCellHeight(short* out, int x, int y)
{
  int SlgPixelToCell(...);
  int height;
  SlgCell& cell = *(SlgCell*)&y;   /* (the parameter's slot reused for the cell, as the game's) */
  SlgSnapToCell(out, x, y);
  SlgPixelToCell(&cell, (int)out[0], (int)out[1]);
  height = g_slgMapCells2[cell.y][cell.x] & 31;
  out[1] += height * 48;
}

/* Its x. */
int SlgSnapToCellHeightX(int x, int y)
{
  int SlgSnapToCellHeight(...);
  SlgCell& point = *(SlgCell*)&y;   /* (the parameter's slot) */
  SlgSnapToCellHeight(&point, x, y);
  return point.x;
}

/* Its y. */
int SlgSnapToCellHeightY(unsigned int x, unsigned int y)
{
  int SlgSnapToCellHeight(...);
  SlgCell& point = *(SlgCell*)&y;   /* (the parameter's slot) */
  SlgSnapToCellHeight(&point, x, y);
  return point.y;
}

/* The point (x, y) raised by its cell's height (g_slgMapCells2's): the height in pixels. */
int SlgAddCellHeight(short* out, int x, int y)
{
  short cell[2];
  int y0 = y;
  unsigned height;
  SlgSnapToCell(out, x, y);
  SlgPixelToCell(cell, (int)out[0], (int)out[1]);
  height = (unsigned char)g_slgMapCells2[cell[1]][cell[0]] & 31;
  out[0] = (short)x;
  height *= 48;
  out[1] = (short)(height + y0);
  return height;
}

/* The point (x, y) lowered by its cell's height (g_slgState.mapCells'): the height in pixels. */
int SlgSubCellHeight(short* out, int x, int y)
{
  int SlgPixelToCell(...);
  int y0 = y;
  unsigned height;
  SlgCell& cell = *(SlgCell*)&y;   /* (the parameter's slot reused for the cell, as the game's) */
  SlgSnapToCell(out, x, y);
  SlgPixelToCell(&cell, (int)out[0], (int)out[1]);
  height = (unsigned char)g_slgState.mapCells[cell.y][cell.x] & 31;
  out[0] = (short)x;
  height *= 48;
  out[1] = (short)(y0 - height);
  return height;
}

/* The middle of the cell of the first actor of the side and unit type (-1, -1 when none). */
void SlgFindSideUnitTypeCell(short* out, int side, int unitType)
{
  int i = SlgFindSideUnitType(side, unitType);
  if (i == SLG_ACTOR_COUNT32) {
    out[1] = -1;
    out[0] = -1;
    return;
  }
  SlgActor* actor = &g_slgState.actors[i];
  SlgSnapToCell(out, (int)(short)(actor->x >> 16), (int)(short)(actor->y >> 16));
}

/* Its x. */
int SlgFindSideUnitTypeCellX(int side, int unitType)
{
  int SlgFindSideUnitTypeCell(...);
  SlgCell& cell = *(SlgCell*)&unitType;   /* (the parameter's slot) */
  SlgFindSideUnitTypeCell(&cell, side, unitType);
  return cell.x;
}

/* Its y. */
int SlgFindSideUnitTypeCellY(unsigned int side, unsigned int unitType)
{
  int SlgFindSideUnitTypeCell(...);
  SlgCell& cell = *(SlgCell*)&unitType;   /* (the parameter's slot) */
  SlgFindSideUnitTypeCell(&cell, side, unitType);
  return cell.y;
}

/* Whether the number is g_slgState.field_53D8's. */
int func_00478000(unsigned int n)
{
  return n == ((*(unsigned int*)&g_slgState.field_53D8) & 65535);
}

/* "T": the round (g_slgState.eventRound, g_slgState.round's copy made when a round starts). */
int SlgGetEventRound(void)
{
  return g_slgState.eventRound;
}

/* The facing (FACING_...) the first actor (of side1 and unitType1) needs to look at the second, when their cells
   are next to each other (48 pixels across, 24 down); 4 when not. */
int SlgFacingBetween(int side1, int unitType1, int side2, int unitType2)
{
  int facings[4] = {3, 0, 2, 1};
  /* (the parameters' slots reused for the cells, as the game's) */
  SlgCell& cell2 = *(SlgCell*)&unitType1;   /* (in this order: the other loads the two x the other way round) */
  SlgCell& cell1 = *(SlgCell*)&side1;
  SlgFindSideUnitTypeCell((short*)&cell1, side1, unitType1);
  SlgFindSideUnitTypeCell((short*)&cell2, side2, unitType2);
  int flags = 0;
  int d = cell1.x - cell2.x;
  if (d < 0) {
    flags = 1;
    d = -d;
  }
  if (d != 48) return 4;
  d = cell1.y - cell2.y;
  if (d < 0) {
    flags |= 2;
    d = -d;
  }
  if (d != 24) return 4;
  return facings[flags];
}

/* The macro variable's value. */
int SlgGetMacroVar(int var)
{
  /* (through an int-returning type, as the game's code calls it: the 16-bit value isn't widened) */
  return ((int (*)(int))MacroGetVarP)(var);
}

/* Sets the macro variable. */
void SlgSetMacroVar(int var, int value)
{
  MacroSetVarP(var, value);
}

/* Of the first actor of the unit type: its x less twice slope times its height above the point (x, y) (the point
   raised by its cell's), less the point's x: which side of a slanting line through the point the actor is
   (unclear); 0x80000000 when there is none. */
int func_00478100(int unitType, int slope, int x, int y)
{
  SlgActor* SlgGetUnitTypeActor(int);
  int SlgSnapToCellHeight(...);
  SlgActor* actor = SlgGetUnitTypeActor(unitType);
  if (!actor) return 0x80000000;
  SlgCell& point = *(SlgCell*)&unitType;   /* (the parameter's slot reused for the point, as the game's) */
  SlgSnapToCellHeight(&point, x, y);
  return (int)(short)(actor->x >> 16) - (((int)(short)(actor->y >> 16) - point.y) * slope << 1) - point.x;
}

/* The first actor of the unit type (0 when none). */
SlgActor* SlgGetUnitTypeActor(int unitType)
{
  unsigned i = SlgFindUnitType(unitType);
  if (i == SLG_ACTOR_COUNT32) return 0;
  return &g_slgState.actors[i];
}

/* func_00478100 for the Flower Division's character's actor. */
int func_004781A0(int character, int slope, int x, int y)
{
  int SlgSnapToCellHeight(...);
  SlgActor* actor = SlgGetSideCharacterActor(0, character);
  if (!actor) return 0x80000000;
  SlgCell& point = *(SlgCell*)&character;   /* (the parameter's slot reused for the point, as the game's) */
  SlgSnapToCellHeight(&point, x, y);
  return (int)(short)(actor->x >> 16) - (((int)(short)(actor->y >> 16) - point.y) * slope << 1) - point.x;
}

/* The character of g_slgState.felledBy's actor (the one whose attack made the last one fall; -1 when none). */
unsigned int SlgGetKillerCharacter()
{
  unsigned int character = -1;
  if ((unsigned short)g_slgState.felledBy32 < 64) character = g_slgState.actors[g_slgState.felledBy32 & 65535].character;
  return character;
}

/* "KP": whether g_slgState.felledBy's actor (whose attack made the last one fall) is the character. */
int SlgIsKillerCharacter(int character)
{
  int result = 0;
  if ((unsigned short)g_slgState.felledBy32 < 64) {
    SlgActor* actor = &g_slgState.actors[g_slgState.felledBy32 & 65535];
    if (character != actor->character) goto done;
    if (actor->side) goto done;
    result = 1;
  }
done:
  return result;
}

/* "KGU": whether g_slgState.felledBy's actor (whose attack made the last one fall) is of the side and unit type. */
int SlgIsKillerSideUnitType(int side, int unitType)
{
  int result = 0;
  if ((unsigned short)g_slgState.felledBy32 < 64) {
    SlgActor* actor = &g_slgState.actors[g_slgState.felledBy32 & 65535];
    if (unitType != actor->unitType) goto done;
    if (side != (unsigned char)actor->side) goto done;
    result = 1;
  }
done:
  return result;
}

/* Tests the character's actor's hp (SlgIsHpAtPercent; the result is dropped, as the game's). */
#pragma optimize("", off)   /* PORT: yyparse calls it through g_conditionKeywords and uses what it leaves in eax (tools/void_check.py) */
void SlgIsCharacterHpAtPercent(int character, int percent)
{
  int SlgIsHpAtPercent(SlgActor*, int);
  SlgActor* actor = SlgGetSideCharacterActor(0, character);
  SlgIsHpAtPercent(actor, percent);
}
#pragma optimize("", on)

/* Whether the actor's hp is at percent of its maximum or less (1 when there is no actor). */
int SlgIsHpAtPercent(SlgActor* actor, int percent)
{
  int result = 1;
  if (actor) result = actor->unit.maxHp * percent >= actor->unit.hp * 100;
  return result;
}

/* The same for the actor of the side and unit type (the result is dropped, as the game's). */
#pragma optimize("", off)   /* PORT: yyparse calls it through g_conditionKeywords and uses what it leaves in eax (tools/void_check.py) */
void SlgIsSideUnitTypeHpAtPercent(unsigned int side, unsigned int unitType, unsigned int percent)
{
  SlgActor* SlgGetSideUnitTypeActor(int, int);
  int SlgIsHpAtPercent(SlgActor*, int);
  SlgActor* actor = SlgGetSideUnitTypeActor(side, unitType);
  SlgIsHpAtPercent(actor, percent);
}
#pragma optimize("", on)

/* The first actor of the side and unit type (0 when none). */
SlgActor* SlgGetSideUnitTypeActor(int side, int unitType)
{
  unsigned i = SlgFindSideUnitType(side, unitType);
  if (i == SLG_ACTOR_COUNT32) return 0;
  return &g_slgState.actors[i];
}

/* "CP": whether g_slgState.covered's actor (the one Ogami covered) is the character. */
int SlgIsCoveredCharacter(int character)
{
  int result = 0;
  short i = g_slgState.covered;
  if ((unsigned short)i < 64) {
    SlgActor* actor = &g_slgState.actors[i & 65535];
    if (character != actor->character) goto done;
    if (actor->side) goto done;
    result = 1;
  }
done:
  return result;
}

/* The events' flags (g_eventFlags: 2048 bits, the first the highest of its byte): whether flag n is set (1 past the
   last). */
unsigned int SlgGetEventFlag(unsigned int n)
{
  if (n > 2047) return 1;
  unsigned char shift = 7 - (unsigned char)(n & 7);
  return ((unsigned int)g_eventFlags[n >> 3] >> shift) & 1;
}

/* Sets flag n. */
void SlgSetEventFlag(unsigned int n)
{
  if (n <= 2047) g_eventFlags[n >> 3] |= (unsigned char)1 << (7 - (n & 7));
}

/* Clears flag n. */
void SlgClearEventFlag(unsigned int n)
{
  if (n <= 2047) g_eventFlags[n >> 3] &= ~((unsigned char)1 << (7 - (n & 7)));
}

/* The event's conditions (SlgFindEvent tests them in this order): */

/* - it may play in the battle's phase (its id's high 16 bits against g_slgState.field_53D4); */
bool SlgEventPhaseMatches(EventEntry* event)
{
  return (event->phases & (unsigned short)*(unsigned*)&g_slgState.field_53D4) != 0;   /* (the phase read as 32 bits, as the game's) */
}

/* (whether any of the n flags of the list is set; 0 entries count as none) */
int SlgAnyEventFlag(short* flags, int n)
{
  while (n-- > 0) {
    if (flags[n] && SlgGetEventFlag((int)flags[n]) == 1) return 1;
  }
  return 0;
}

/* (evaluates a condition string: the parser's result) */
#pragma optimize("", off)   /* PORT: its callers use what it leaves in eax (tools/void_check.py) */
void SlgEvalCondition(char* condition)
{
  g_conditionInput = condition;
  yyparse();
}
#pragma optimize("", on)

/* - neither of its notIf flags is set; */
bool SlgEventNotDone(EventEntry* event)
{
  int set = SlgAnyEventFlag(event->doneFlags, 2);
  return set == 0;
}

/* (SlgEvalCondition called as returning its result, as the game's code calls it) */
#define EVALUATE(s) ((int (*)(int))SlgEvalCondition)((int)(s))

/* - its unless doesn't hold; */
int SlgEventUnlessFails(EventEntry* event)
{
  const char* s = event->unless;
  if (*s && EVALUATE(s)) return 0;
  return 1;
}

/* - its when holds; */
int SlgEventCondHolds(EventEntry* event)
{
  const char* s = event->cond;
  if (*s && !EVALUATE(s)) return 0;
  return 1;
}

/* - its cond holds. */
int SlgEventCond2Holds(EventEntry* event)
{
  const char* s = event->cond2;
  if (*s && !EVALUATE(s)) return 0;
  return 1;
}

/* The first event of the table whose conditions hold (the table's end, a 0 play, when none). */
EventEntry* SlgFindEvent(EventEntry* event)
{
  while (event->play) {
    if (((int (*)(EventEntry*))SlgEventPhaseMatches)(event) == 1 && ((int (*)(EventEntry*))SlgEventNotDone)(event) == 1 &&
        SlgEventUnlessFails(event) == 1 && SlgEventCondHolds(event) == 1 && SlgEventCond2Holds(event) == 1)
      break;
    event++;
  }
  return event;
}

/* Sets the event's two sets flags. */
void SlgSetEventFlags(EventEntry* event)
{
  short* flag;
  int n;
  n = 2;
  flag = event->setFlags;
  do {
    if (*flag != 0) SlgSetEventFlag((int)*flag);
    flag = flag + 1;
    n = n + -1;
  } while (n != 0);
}

/* Clears its two field_18 flags. */
void SlgClearEventFlags(EventEntry* event)
{
  short* flag;
  int n;
  n = 2;
  flag = event->clearFlags;
  do {
    if (*flag != 0) SlgClearEventFlag((int)*flag);
    flag = flag + 1;
    n = n + -1;
  } while (n != 0);
}

/* An event is over: its flags set and cleared, no event running. */
void SlgEndEvent(EventEntry* event)
{
  extern unsigned int D_00AE8EE8;
  SlgSetEventFlags(event);
  SlgClearEventFlags(event);
  D_00AEAD38 = 0;
  D_00AE8EE8 = 0;
  g_slgState.felledBy = 65535;
  g_slgState.covered = 65535;
}

void SlgEventCheckTask(SlgTask* task);

/* Starts the battle's events: the scene's table (EventEntry[]), the flags cleared, the "Slg::EventCheck" task. */
void SlgStartEvents(EventEntry* events)
{
  extern unsigned int D_00AE8EF4, D_00AE8EE8;
  int GeneralManeger(...), ResetEvents(...);
  g_slgEvents = events;
  D_00AE8EF4 = 0;
  D_00AEAD38 = 0;
  D_00AE8EE8 = 0;
  memset(&g_eventFlags, 0, 256);
  g_eventCheckTask = SlgStartTask((int)GeneralManeger, SlgEventCheckTask, "Slg::EventCheck");
  ResetFixTasks();
  ResetEvents();
}

/* Ends them. */
void SlgEndEvents()
{
  int FreeEventSprites(...);
  FreeEventSprites();
  RemoveAllFixTasks();
  SlgEndTask(g_eventCheckTask);
  EventFreeBg();
  g_slgEvents = 0;
}

/* When no event is running (nor held off, D_00AE8EF4): picks the event to play (g_eventPlaying) and has the
   EventCheck task play it (its step 3); 1 when there is one. */
int SlgCheckEvents()
{
  extern unsigned int D_00AE8EF4, D_00AE8EE8;
  int found = 0;
  if (!D_00AE8EF4 && !D_00AEAD38 && g_slgEvents) {
    g_eventPlaying = SlgFindEvent(g_slgEvents);
    found = g_eventPlaying->play != 0;
    if (found == 1) {
      D_00AEAD38 = 1;
      D_00AE8EE8 = 1;
      g_eventStep = 0;
      g_eventCheckTask->state = 3;
    } else {
      D_00AEAD38 = 0;
      D_00AE8EE8 = 0;
      g_eventCheckTask->state = 5;
    }
  }
  return found;
}

/* Starts the battle's won task ("Slg::GameWin"). */
void SlgStartGameWin(void)
{
  void SlgGameWinTask(SlgTask*);
  int GeneralManeger(...);
  extern int D_00AE340C;
  SlgStartTask((int)GeneralManeger, SlgGameWinTask, "Slg::GameWin");
  D_00AE340C = 1;
}

void func_004787B0(void)
{
  extern int D_00AEAF00;
  D_00AEAF00 = 1;
}

/* Ends the event playing (the EventCheck task's step 4). */
void SlgEventDone(void)
{
  g_eventCheckTask->state = 4;
}

/* Draws the number at (64, 192) (D_0051DE08's format). */
void func_004787D0(short* n)
{
  extern char D_0051DE08;
  short pos[2];
  char text[32];
  pos[0] = 64;
  pos[1] = 192;
  wsprintfA(text, &D_0051DE08, (int)*n);
  SlgDrawNumber(text, 7, pos);
}

/* The "Slg::EventCheck" task: 0 starts (no event), 3 plays the event (its play, given the entry), 4 ends it (and
   scrolls back to the acting actor), 5 waits. */
void SlgEventCheckTask(SlgTask* task)
{
  extern unsigned int D_00AE8EE8;
  extern int D_00AE340C;
  switch (task->state) {
  case 0:
    D_00AEAD38 = 0;
    D_00AE8EE8 = 0;
    D_00AE340C = 0;
    g_eventStep = 0;
    task->state = 5;
    break;
  case 3:
    ((void (*)(EventEntry*))g_eventPlaying->play)(g_eventPlaying);
    break;
  case 4:
    SlgEndEvent(g_eventPlaying);
    SlgScrollToActor((int)g_slgActorIndex);
    task->state = 5;
    break;
  }
}

/* Whether the battle's events are set. */
bool SlgHasEvents(void)
{
  return g_slgEvents != 0;
}

/* Sets an actor's state (its type's handlers' index): its step and its animation's user step back to 0. */
void SlgSetActorState(SlgActor* actor, unsigned char state)
{
  actor->state = state;
  actor->step = 0;
  if (actor->anime != 0) actor->anime->userState = 0;
}

/* Whether an actor is in the state. */
int SlgIsAnyActorInState(unsigned int state)
{
  int i = 0;
  int count = SLG_ACTOR_COUNT32;
  while (i < count) {
    if (g_slgState.actors[i].state == state) return 1;
    ++i;
  }
  return 0;
}
