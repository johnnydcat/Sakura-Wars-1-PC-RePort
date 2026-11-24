/* 158 functions from 0x004CE3E0 to 0x004D1E20: the events (Eve::, Slg::: the scripts' commands, the background,
   music and movies of an event, the tasks they start). One original object: its data is its C's. */

/* ---- from text_004CE3E0 ---- */
/* The game's code was C, and it called some functions undeclared: their arguments passed as 32-bit ints whatever
   the definition's types (the searches take unsigned shorts). A body that declares such a function `T f(...)`, or
   with other parameters, calls it as the game's code did there; the header's declaration is the definition's. */
#include "common.h"
#include <windows.h>
#include "slg.h"
#include "event.h"
#include "macro.h"
extern int g_slgScrollStart,g_slgScrollFromX,g_slgScrollTargetX,g_slgScrollStepX,g_slgScrollBaseX,g_slgScrollFromY,g_slgScrollTargetY,g_slgScrollStepY,g_slgScrollBaseY;
#include "math.h"
#include <string.h>
#include <stdlib.h>

/* The events' .data: a message two functions print, a space, the sounds of the events 0x12E... (EventPlaySound
   plays the last three this way). They are globals: the object's .data is before its strings. (The message's array
   is 52 bytes: the next item is at 0x5492F8.) */
char D_005492C4[52] = "NPCID:%d is not described in EventAnm Table!\n";
char D_005492F8[] = " ";
int D_005492FC[4] = {0x162, 0x29, 0x2D, 0x36};

/* The events' data: .bss from 0xB008CC (the globals without an initialiser first, in the compiler's order,
   then those with one), all of it zero. */
EventActorProc* g_eventActorProcs = 0;
int D_00B008D0[2] = {0};   /* (nothing refers to it by its address) */
int D_00B008D8 = 0;
int D_00B008DC = 0;
signed char D_00B008E0 = 0;
int D_00B008E4 = 0;
char D_00B008E8 = 0;
signed char g_turnDelay = 0;
int D_00B008EC = 0;
int g_musicFadeTime = 0;
SlgActor* D_00B008F4 = 0;
int g_eventBgX = 0;
int g_eventBgY = 0;
int D_00B00900 = 0;
int D_00B00904 = 0;
char g_remarkPick = 0;
int g_eventNpcSprites[64] = {0};
signed char g_fadeActorsAlpha = 0;
SlgActor* D_00B00A10 = 0;
unsigned char D_00B00A14 = 0;
int D_00B00A18[31] = {0};
int g_eventBgSprite = 0;
EventLine g_messagePick = {0};   /* the line EventMessageByHanagumiOut or func_004CF220 picked */
int D_00B00A9C = 0;
int D_00B00AA0 = 0;
int g_fadeActorsTime = 0;
int g_eventBgAnime = 0;
signed char g_fadeActorsDelta = 0;
int D_00B00AB0 = 0;
char D_00B00AB4 = 0;
int D_00B00AB8 = 0;
int D_00B00ABC = 0;
char D_00B00AC0 = 0;
int D_00B00AC4 = 0;
int g_eventWaitStart = 0;
int D_00B00ACC[1] = {0};   /* (nothing refers to it by its address) */
int D_00B00AD0 = 0;
SlgActor* D_00B00AD4 = 0;
signed char D_00B00AD8 = 0;
int D_00B00ADC[1] = {0};   /* (nothing refers to it by its address) */
int g_turnTarget[2] = {0};   /* EventTurnUnitsTo's x, y (16.16) */
int D_00B00AE8 = 0;
int D_00B00AEC[2] = {0};   /* (nothing refers to it by its address) */
signed char g_scrollStep = 0;
signed char g_focusStep = 0;
signed char g_messageStep = 0;
signed char g_messagesStep = 0;
short g_messagesIndex = 0;
signed char D_00B00AFA = 0;
signed char D_00B00AFB = 0;
signed char D_00B00AFC = 0;
signed char D_00B00AFD = 0;
signed char D_00B00AFE = 0;
signed char D_00B00AFF = 0;
signed char D_00B00B00 = 0;
signed char g_eventWaitStep = 0;
int g_eventWaitFrames = 0;
signed char D_00B00B08 = 0;
signed char D_00B00B09 = 0;
signed char g_fadeActorsStep = 0;
signed char D_00B00B0B = 0;
signed char g_turnStep = 0;
signed char g_fadeStep = 0;
signed char g_blinkStep = 0;
signed char g_blinkCount = 0;
int g_scrollX = 0;
int g_scrollY = 0;
int g_scrollSpeed = 0;
int g_musicFading = 0;
int g_remarkStep = 0;
int D_00B00B24 = 0;
int D_00B00B28 = 0;
char D_00B00B2C = 0;
unsigned char D_00B00B2D = 0;
int D_00B00B30 = 0;
int g_slideStep = 0;
int g_bgFadeInStep = 0;
int g_bgFadeOutStep = 0;
int g_movieStep = 0;
int D_00B00B44 = 0;
int D_00B00B48 = 0;
int D_00B00B4C = 0;
void (*g_delayCallProc)() = 0;
int g_fixTaskCount = 0;
SlgTask* g_fixTasks[64] = {0};
int D_00B00C58[2] = {0};   /* (nothing refers to it by its address) */
int g_fixTaskSerial = 0;

int AiEndTurn(int);

/* A point in 16-bit parts (cells or pixels: what SlgSnapToCellHeight, SlgSnapToCell and SlgPixelToCell answer). */
struct MapPoint { short x, y; };

void EventAddActor(int placement);
void InitEventActor(SlgActor* actor, int placement);
void FreeEventActor(SlgActor* actor);
void StartScroll(int x, int y, int speed);
int StepScroll();
SlgActor* FindEventActorOf(unsigned short type, unsigned short b);
void EventLoadNpcImages(int type);
void StartEventMessage(int face, int message);
void DrawDebugNumber(short x, short y, int n);

/* Rounds the actor's position through SlgSnapToCellHeight (unclear: to its cell's?). */
void func_004CE3E0(SlgActor* actor)
{
  int SlgSnapToCellHeight(...);
  SlgActor* a = actor;
  MapPoint pt;
  SlgSnapToCellHeight(&pt, (short)(a->x >> 16), (short)(a->y >> 16));
  a->x = pt.x << 16;
  a->y = pt.y << 16;
}

/* The actor's position from the view's centre (g_slgState.scrollX, g_slgState.scrollY: the map's scroll), its height taken off. */
void GetActorScreenOffset(int* out, SlgActor* actor)
{
  out[0] = actor->x - (g_slgState.scrollX + 320) * 0x10000;
  out[1] = (actor->y - (g_slgState.scrollY + 216) * 0x10000) - actor->height;
}

/* The attributes of the map's cell the actor is on (its low 5 bits the cell's height). */
unsigned GetActorTile(SlgActor* actor)
{
  int SlgSnapToCell(...);
  int SlgPixelToCell(...);
  MapPoint pt;
  SlgSnapToCell(&pt, (short)(actor->x >> 16), (short)(actor->y >> 16));
  SlgPixelToCell(&pt, pt.x, pt.y);
  return ((unsigned*)g_slgState.mapCells)[pt.x + pt.y * 22];
}

void UpdateActorTile(SlgActor* actor)
{
  actor->cell = GetActorTile(actor);
}

/* 0x30 pixels a step of the cell's height, 16.16. */
int GetActorTileHeight(SlgActor* actor)
{
  return ((unsigned)actor->cell & 0x1f) * 0x300000;
}

void UpdateActorHeight(SlgActor* actor)
{
  actor->height = GetActorTileHeight(actor);
}

void UpdateActorDrawMode(SlgActor* actor)
{
  SlgAnime* sprite = actor->anime;
  if (sprite) {
    if (((unsigned)actor->cell & 0x30000) != 0) {
      sprite->field_1E = 0x4000;
      return;
    }
    sprite->field_1E = 0x2000;
  }
}

void UpdateActorSprite(SlgActor* actor)
{
  int SlgSetAnimeDepth(...);
  SlgSetAnimeDepth(actor->anime, &actor->x);
}

void EventPlaceActor(SlgActor* actor)
{
  UpdateActorSprite(actor);
  UpdateActorTile(actor);
  UpdateActorHeight(actor);
  UpdateActorDrawMode(actor);
}

/* Puts the map's units of this unit type on the map (as the event's actors). */
void EventAddActors(unsigned short type)
{
  int i = 0;
  if (g_slgState.mapData->numUnits > (unsigned short)i) {
    int n = 0;
    do {
      if (type == g_slgState.mapData->unitTable[g_slgState.mapData->units[n].unitEntry].unitType)
        EventAddActor(i);
      ++i;
      n = (short)i;
    } while (n < (int)g_slgState.mapData->numUnits);
  }
}

void EventAddActor(int placement)
{
  int SlgNewActor(...);
  int i = (short)placement;
  int n = SlgNewActor(&g_slgState.mapData->units[i], placement);
  SlgActor* actor = &g_slgState.actors[n];
  actor->field_08 = EVENT_ACTOR_ADDED;
  InitEventActor(actor, i);
}

/* EventAddActors, of the units whose unit is also b. */
void EventAddActorsOf(unsigned short type, unsigned short b)
{
  int i = 0;
  if (g_slgState.mapData->numUnits > (unsigned short)i) {
    int n = 0;
    do {
      if (type == g_slgState.mapData->unitTable[g_slgState.mapData->units[n].unitEntry].unitType &&
          b == (unsigned char)g_slgState.mapData->units[n].character)
        EventAddActor(i);
      ++i;
      n = (short)i;
    } while (n < (int)g_slgState.mapData->numUnits);
  }
}

/* Takes the event's actors of this type off the map (their procs end them: EVENT_ACTOR_REMOVED). */
void EventRemoveActors(unsigned short type)
{
  short i = 0;
  if ((unsigned short)SLG_ACTOR_COUNT32 > i) {
    int n = 0;
    unsigned count;
    do {
      SlgActor* actor = &g_slgState.actors[n];
      if (type == actor->unitType) {
        if (actor->field_08 == EVENT_ACTOR_RUNNING) actor->field_08 = EVENT_ACTOR_REMOVED;
        else if (actor->field_08 == EVENT_ACTOR_ADDED) actor->field_08 = EVENT_ACTOR_NONE;
      }
      count = *(volatile unsigned*)&g_slgState.actorCount;
      ++i;
      n = i;
    } while (n < (int)(count & 65535));
  }
}

void EventRemoveActorsOf(unsigned short type, unsigned short b)
{
  short i = 0;
  if ((unsigned short)SLG_ACTOR_COUNT32 > i) {
    int n = 0;
    unsigned count;
    do {
      SlgActor* actor = &g_slgState.actors[n];
      if (type == actor->unitType && b == (unsigned char)actor->character) {
        if (actor->field_08 == EVENT_ACTOR_RUNNING) actor->field_08 = EVENT_ACTOR_REMOVED;
        else if (actor->field_08 == EVENT_ACTOR_ADDED) actor->field_08 = EVENT_ACTOR_NONE;
      }
      count = *(volatile unsigned*)&g_slgState.actorCount;
      ++i;
      n = i;
    } while (n < (int)(count & 65535));
  }
}

/* Resumes the animations of the actors of this type: bit 2 (started paused) of their sprites cleared, PauseAnime(their
   anime, 0). */
void EventResumeActors(unsigned short type)
{
  int PauseAnime(...);
  short i = 0;
  if ((unsigned short)SLG_ACTOR_COUNT32 > i) {
    int n = 0;
    unsigned count;
    do {
      SlgAnime* sprite;
      if (type == g_slgState.actors[n].unitType && (sprite = g_slgState.actors[n].anime) != 0) {
        sprite->flags &= 253;
        PauseAnime(g_slgState.actors[n].anime->handle, 0);
      }
      count = SLG_ACTOR_COUNT32;
      ++i;
      n = i;
    } while (n < (int)count);
  }
}

/* EventResumeActors's flag, of the actors of this type and character (without the PauseAnime). */
void func_004CE7D0(unsigned short type, unsigned short b)
{
  short i = 0;
  if ((unsigned short)SLG_ACTOR_COUNT32 > i) {
    int n = 0;
    unsigned count;
    do {
      SlgActor* actor = &g_slgState.actors[n];
      if (type == actor->unitType && b == (unsigned char)actor->character) {
        SlgAnime* sprite = actor->anime;
        if (sprite) sprite->flags &= 253;
      }
      count = *(volatile unsigned*)&g_slgState.actorCount;
      ++i;
      n = i;
    } while (n < (int)(count & 65535));
  }
}

/* The first actor of this unit type (an event's NPC). */
#pragma optimize("t",on)
SlgActor* FindEventActor(unsigned short type)
{
  for (short i = 0; i < (int)SLG_ACTOR_COUNT32; ++i) {
    SlgActor* actor = &g_slgState.actors[i];
    if (type == actor->unitType) return actor;
  }
  return 0;
}
#pragma optimize("",on)

/* The first actor of this type whose placement's +0x0A has b's high byte. */
SlgActor* FindEventActorOf(unsigned short type, unsigned short b)
{
  short mask = b & 0xff00;
  short i = 0;
  if ((int)SLG_ACTOR_COUNT32 > 0) {
    int n = 0;
    do {
      SlgActor* actor = &g_slgState.actors[n];
      if (type == actor->unitType &&
          (int)mask == (SLG_PLACEMENT_0A(g_slgState.mapData->units[(unsigned char)actor->kind]) & 0xff00))
        return actor;
      ++i;
      n = i;
    } while (n < (int)SLG_ACTOR_COUNT32);
  }
  return 0;
}

/* The actor of a side's unit (side 0: the Flower Division, units 0 to 6). */
SlgActor* FindUnitActor(unsigned short side, unsigned short unit)
{
  short i = 0;
  int count = SLG_ACTOR_COUNT32;
  if (count > 0) {
    int n = 0;
    do {
      SlgActor* actor = &g_slgState.actors[n];
      if (side == (unsigned char)actor->side && unit == (unsigned char)actor->character)
        return actor;
      ++i;
      n = i;
    } while (n < count);
  }
  return 0;
}

int func_004CE960(signed char a)
{
  switch (a) {
  case 0: return 16;
  case 16: return 64;
  case 24: return 128;
  case 32: return 256;
  default: return 16;
  }
}

void func_004CE9E0(void) {
}

void func_004CE9F0(void) {
}

void EventLoadNpcImages(int type)
{
  int SlgLoadNpcActorImages(...);
  SlgLoadNpcActorImages(FindEventActor(type));
}

void func_004CEA20(void) {
}

/* Puts the actor at x, y (16.16) with a new sprite (SlgNewAnime). */
void func_004CEA30(SlgActor* actor, int x, int y, int c)
{
  int SlgNewAnime(...);
  actor->x = x;
  actor->y = y;
  actor->lift = 0;
  SlgAnime* sprite = (SlgAnime*)SlgNewAnime(0, 0, c);
  actor->anime = sprite;
  sprite->field_2E = 0;
  actor->anime->flags = 0;
  actor->state = 0;
}

/* An event's actor, once placed: its sprite set, then a sprite where its placement says. */
void InitEventActor(SlgActor* actor, int placement)
{
  int SlgLoadNpcActorImages(...);
  int DebugTrace1(...);
  SlgMapData* map = g_slgState.mapData;
  unsigned n = (unsigned char)actor->kind;
  SlgLoadNpcActorImages(actor);
  if (!actor->animes[0])   /* (+0x60: SlgLoadNpcActorImages's sprite set, 0 if the type has none) */
    DebugTrace1(D_005492C4, actor->unitType - 80);
  actor->anime = 0;
  actor->effect = 0;
  func_004CEA30(actor, map->units[n].x << 16, map->units[n].y << 16, 0);
  SlgAnime* sprite = actor->anime;
  if (sprite) sprite->flip = SLG_PLACEMENT_0A(map->units[n]);
}

void FreeEventActor(SlgActor* actor)
{
  int SlgFreeAnime(...);
  int SlgDeleteActor(...);
  if (actor->anime) {
    SlgFreeAnime(actor->anime);
    actor->anime = 0;
  }
  if (actor->effect) {
    SlgFreeAnime(actor->effect);
    actor->effect = 0;
  }
  actor->field_08 = EVENT_ACTOR_NONE;
  SlgDeleteActor((unsigned char)actor->index);
}

/* Runs an event's actor: its proc in the scene's table while it's on the map, frees it once removed. */
void RunEventActor(SlgActor* actor, int arg)
{
  int GetGameTime(...);
  switch ((unsigned char)actor->field_08) {
  case EVENT_ACTOR_ADDED:
    actor->field_08 = EVENT_ACTOR_RUNNING;
  case EVENT_ACTOR_RUNNING:
    if (g_eventActorProcs) {
      SlgAnime* sprite = actor->anime;
      if (sprite) {
        int t = GetGameTime();
        sprite->userNow = t;
        t -= sprite->userStartTime;
        *(volatile int*)&sprite->userFrames = t;   /* (the game's code stores the milliseconds first) */
        sprite->userFrames = t * 60 / 1000;
      }
      g_eventActorProcs[(unsigned char)actor->unitType - 80](actor, arg);
    }
    break;
  case EVENT_ACTOR_REMOVED:
    FreeEventActor(actor);
    break;
  }
}

void SetEventActorProcs(EventActorProc* procs)
{
  g_eventActorProcs = procs;
}

/* Every command's step back to 0; the event NPCs' sprite sets (types 80 to 143) loaded. */
void ResetEvents()
{
  int SlgLoadNpcImages(short);
  g_scrollStep = 0; g_focusStep = 0; g_messageStep = 0; g_messagesStep = 0; g_messagesIndex = 0; D_00B00AFA = 0; D_00B00AFB = 0;
  D_00B00AFC = 0; D_00B00AFD = 0; D_00B00AFE = 0; D_00B00AFF = 0; D_00B00B00 = 0; g_eventWaitStep = 0;
  g_eventWaitFrames = 0; D_00B00B08 = 0; D_00B00B09 = 0; g_fadeActorsStep = 0; D_00B00B0B = 0; g_turnStep = 0;
  g_fadeStep = 0; g_blinkStep = 0; g_blinkCount = 0;
  int i = 0;
  int* p = g_eventNpcSprites;
  do {
    *p = SlgLoadNpcImages(i + 80);
    ++p;
    ++i;
  } while ((int)p < (int)&g_eventNpcSprites[64]);
}

void FreeEventSprites()
{
  int SlgReleaseNpcImages(...);
  int* p = g_eventNpcSprites;
  do {
    SlgReleaseNpcImages(p);
    p += 1;
  } while ((int)p < (int)&g_eventNpcSprites[64]);
}

/* The message numbers on the screen, in the debug mode (D_00AEADE0). */
void DrawDebugNumber(short x, short y, int n)
{
  int SlgDrawNumber(...);
  MapPoint pos;
  char buf[32];
  pos.x = x;
  pos.y = y;
  wsprintfA(buf, "%d", n);
  SlgDrawNumber(buf, 7, &pos);
}

int EventWait(int frames)
{
  int GetGameTime(...);
  int result = 0;
  int now = GetGameTime();
  int elapsed = now >= g_eventWaitStart ? now - g_eventWaitStart : now - g_eventWaitStart;   /* (the game's) */
  switch (g_eventWaitStep) {
  case 0:
    if (frames < 0) result = 1;
    else {
      g_eventWaitFrames = frames;
      g_eventWaitStep = 1;
      g_eventWaitStart = now;
    }
    break;
  case 1:
    if (elapsed * 60 / 1000 >= g_eventWaitFrames) {
      g_eventWaitStep = 0;
      result = 1;
    }
    break;
  }
  return result;
}

/* The velocity of the given length towards x, y. */
#pragma intrinsic(atan2,cos,sin)
void GetVelocity(int* out, int x, int y, int length)
{
  double a = atan2((double)y, (double)x);
  out[0] = (int)(cos(a) * length);
  out[1] = (int)(sin(a) * length);
}

void StartEventScroll(int x, int y, int speed)
{
  StartScroll(x, y, speed);
}

/* Scrolls the map from where it is to x, y (16.16, kept inside the map), speed a frame. The scroll's state is the
   SLG core's globals (0xAF23C0 ...: the target, the velocity, the start and its time). */
void StartScroll(int x, int y, int speed)
{
  int GetGameTime(...);
  int v[2];
  int w = (g_slgState.mapData->width - 640) << 16;
  int h = (g_slgState.mapData->height - 480) << 16;
  g_slgScrollFromX = (g_slgState.scrollX << 16) + 32768;
  g_slgScrollFromY = (g_slgState.scrollY << 16) + 32768;
  g_slgScrollTargetX = x + 32768;
  g_slgScrollTargetY = y + 32768;
  if (g_slgScrollTargetX > w) g_slgScrollTargetX = w;
  else if (g_slgScrollTargetX < 0) g_slgScrollTargetX = 32768;
  if (g_slgScrollTargetY > h) g_slgScrollTargetY = h;
  else if (g_slgScrollTargetY < 0) g_slgScrollTargetY = 32768;
  GetVelocity(v, g_slgScrollTargetX - g_slgScrollFromX, g_slgScrollTargetY - g_slgScrollFromY, speed);
  g_slgScrollStepX = v[0];
  g_slgScrollStepY = v[1];
  g_slgScrollBaseX = g_slgScrollFromX;
  g_slgScrollBaseY = g_slgScrollFromY;
  g_slgScrollStart = GetGameTime();
}

/* 1 once the scroll is there. */
int StepScroll()
{
  int GetGameTime(...);
  int n = GetGameTime();
  int t = n >= g_slgScrollStart ? GetGameTime() - g_slgScrollStart : GetGameTime() - g_slgScrollStart;
  t = t * 60 / 1000;
  if (g_slgScrollFromX != g_slgScrollTargetX) {
    g_slgScrollFromX = g_slgScrollStepX * t + g_slgScrollBaseX;
    if (g_slgScrollStepX < 0) {
      if (g_slgScrollFromX <= g_slgScrollTargetX) g_slgScrollFromX = g_slgScrollTargetX;
    } else if (g_slgScrollFromX >= g_slgScrollTargetX) g_slgScrollFromX = g_slgScrollTargetX;
  }
  if (g_slgScrollFromY != g_slgScrollTargetY) {
    g_slgScrollFromY = g_slgScrollStepY * t + g_slgScrollBaseY;
    if (g_slgScrollStepY < 0) {
      if (g_slgScrollFromY <= g_slgScrollTargetY) g_slgScrollFromY = g_slgScrollTargetY;
    } else if (g_slgScrollFromY >= g_slgScrollTargetY) g_slgScrollFromY = g_slgScrollTargetY;
  }
  g_slgState.scrollX = (short)(g_slgScrollFromX >> 16);
  g_slgState.scrollY = (short)(g_slgScrollFromY >> 16);
  if (g_slgScrollFromX == g_slgScrollTargetX && g_slgScrollFromY == g_slgScrollTargetY) return 1;
  return 0;
}

/* Scrolls the map to x, y (16.16) at speed; 1 once there. A call with other arguments starts again. */
int EventScrollTo(int x, int y, int speed)
{
  int result = 0;
  if (g_scrollX != x || g_scrollY != y || g_scrollSpeed != speed) {
    g_scrollStep = 0;
    g_scrollX = x;
    g_scrollY = y;
    g_scrollSpeed = speed;
  }
  switch (g_scrollStep) {
  case 0:
    StartEventScroll(x, y, speed);
    g_scrollStep = 1;
    break;
  case 1:
    result = StepScroll();
    if (result) g_scrollStep = 0;
    break;
  }
  return result;
}

/* Scrolls the view to a unit's actor (SlgScrollToActor, then SlgScrollStep until it's there); 1 then, or at once if
   there's no such actor. */
int EventFocusUnit(int side, int unit)
{
  int SlgScrollToActor(...);
  int SlgScrollStep(...);
  int result = 0;
  switch (g_focusStep) {
  case 0:
    result = (int)FindUnitActor(side, unit);
    if (!result) return 1;
    SlgScrollToActor((unsigned char)((SlgActor*)result)->index);
    g_focusStep = 1;
  case 1:
    result = SlgScrollStep(&g_slgState);
    if (result) g_focusStep = 0;
  }
  return result;
}

/* The same, to the acting actor. */
int EventFocusCurrentActor()
{
  int SlgScrollToActor(...);
  int SlgScrollStep(...);
  int result = 0;
  switch (g_focusStep) {
  case 0:
    SlgScrollToActor(g_slgActorIndex);
    g_focusStep = 1;
  case 1:
    result = SlgScrollStep(&g_slgState);
    if (result) g_focusStep = 0;
  }
  return result;
}

/* Opens the message window: the face (g_slgFace; SlgGetInternalFace maps the event's face number to the window's) and
   the message (StartSlgMessage, a task of the SLG's). */
void StartEventMessage(int face, int message)
{
  extern short g_slgFace;
  int SlgGetInternalFace(...);
  int SlgEndMapStatus(...);
  int SlgOpenMessageWindow(...);
  void SlgInitFace(unsigned short);
  int StartSlgMessage(...);
  int GeneralManeger(...);
  g_slgFace = (short)face;
  unsigned char n = SlgGetInternalFace(face);
  SlgEndMapStatus();
  SlgOpenMessageWindow();
  SlgInitFace(n);
  StartSlgMessage(GeneralManeger, -192, 96, message);
}

void func_004CE9D0(void) {}

/* ---- from text_004CF120 ---- */

int SlgTurnActor(...);
int SlgSetActorState(...);

extern int D_00AEADE0;   /* 1: the debug mode (the message numbers shown) */

int SlgFadeToBlack(...);
int SlgIsFadeDone(...);

/* Shows a message (StartEventMessage) and waits until it's read; 1 then. */
int EventMessage(short face, unsigned short message)
{
  int SlgFreeFace(...);
  int SlgCloseMessageWindow(...);
  int SlgDrawFace(...);
  int func_004776B0(...);
  int WaitSlgMessage(...);
  void StartEventMessage(short, unsigned short);   /* (called as the game's code did, see the file's start) */
  int result = 0;
  switch (g_messageStep) {
  case 0:
    StartEventMessage(face, message);
    g_messageStep = 1;
  case 1:
    if (D_00AEADE0 == 1) DrawDebugNumber(32, 64, (unsigned int)message);
    SlgDrawFace(D_005492F8, 8);
    func_004776B0();
    if (WaitSlgMessage()) g_messageStep = 2;
    break;
  case 2:
    SlgFreeFace();
    SlgCloseMessageWindow();
    g_messageStep = 0;
    result = 1;
    break;
  default:
    for (;;) {}
  }
  return result;
}

int EventMessageNoWait(int face, int message)
{
  extern int D_00AF8964;
  D_00AF8964 = 1;
  return EventMessage(face, message);
}

/* EventMessage of one of the pairs: pairs[SlgIsHanagumiOut(a)] (unclear). */
int EventMessageByHanagumiOut(int a, const EventLine* pairs)
{
  int SlgIsHanagumiOut(...);
  int result = 0;
  switch (g_messageStep) {
  case 0:
    g_messagePick = pairs[SlgIsHanagumiOut(a)];
  case 1:
  case 2:
    result = EventMessage(g_messagePick.face, g_messagePick.message);
    break;
  }
  return result;
}

/* The same, of pairs[0] or [1] (SlgIsHanagumiOut(a) 0: by the unit's +0x50) or [2]. */
int func_004CF220(int a, const EventLine* pairs)
{
  int SlgIsHanagumiOut(...);
  int result = 0;
  switch (g_messageStep) {
  case 0: {
    int index;
    if (SlgIsHanagumiOut(a) == 0)
      index = (unsigned char)FindUnitActor(0, a)->unit.covers > 0 ? 0 : 1;
    else
      index = 2;
    g_messagePick = pairs[index];
  }
  case 1:
  case 2:
    result = EventMessage(g_messagePick.face, g_messagePick.message);
    break;
  }
  return result;
}

int EventMessages(const EventLine* list)
{
  int result = 0;
  switch (g_messagesStep) {
  case 0:
    g_messagesIndex = 0;
    g_messagesStep = 1;
  case 1:
  case 2:
    if (EventMessage(list[g_messagesIndex].face, list[g_messagesIndex].message) == 1) {
      g_messagesIndex++;
      if (list[g_messagesIndex].face == -1) {
        g_messagesIndex = 0;
        g_messagesStep = 0;
        result = 1;
      }
    }
    break;
  }
  return result;
}

int func_004CF310(void) {
    return 1;
}

int func_004CF320(void) {
    return 1;
}

/* A LIPS choice (lips.h): the lines of the message (MacroGetMessage) chosen within timeLimit frames (StartLips;
   0: none); 1 once chosen, the answer (GetLipsResult: the line from 1, 0 none) in D_00AF2584. */
int EventLips(unsigned short message, unsigned short timeLimit)
{
  extern int D_00AF2584;
  int SlgSaveAndShowPlane(...), StartLips(...), SlgCursorToMouse(...), SlgDrawMousePointer(...),
      IsLipsDone(...), GetLipsResult(...), SlgRestorePlanes(...);
  int r = 0;
  MacroMessage text;
  switch (D_00B00AFA) {
  case 0:
    SlgSaveAndShowPlane(8, 3);
    MacroGetMessage(&text, message);
    StartLips(text.text, timeLimit);
    D_00B00AFA = 1;
  case 1:
    SlgCursorToMouse();
    SlgDrawMousePointer(2);
    if (D_00AEADE0 == 1) DrawDebugNumber(0x20, 0x40, message);
    if (IsLipsDone()) {
      D_00AF2584 = GetLipsResult();
      D_00B00AFA = 0;
      r = 1;
      SlgRestorePlanes();
    }
  }
  return r;
}

/* The same without a time limit. */
void EventLipsUntimed(int message)
{
  int EventLips(...);
  EventLips(message, 0);
}

int func_004CF400(void) {
    return 0;
}

int EventLoadAll(const char* name) {
    return 1;
}

int EventLoadBin(const char* name, int address) {
    return 1;
}

int EventLoadNpcImagesRange(int from, int to)
{
  for (; from <= to; from = from + 1)
    EventLoadNpcImages(from);
  return 1;
}

int EventLoadPcm(void) {
    return 1;
}

int SlgPlaySe(...);
/* Plays a sound effect (SlgPlaySe) of 0x12F to 0x137: the first three through D_005492FC. */
void EventPlaySound(int a)
{
  if (a >= 0x12f && a <= 0x137) {
    if (a <= 0x131) {
      SlgPlaySe(D_005492FC[a - 0x12E]);
      return;
    }
    SlgPlaySe(a);
  }
}

/* Loads the actor's image sets 5 and 6 (SlgLoadActorAnime; unclear which they are). */
int func_004CF4B0(SlgActor* actor)
{
  int SlgLoadActorAnime(...);
  SlgLoadActorAnime(actor, 5);
  SlgLoadActorAnime(actor, 6);
  return 1;
}

#pragma optimize("", off)   /* PORT: its callers use what it leaves in eax (tools/void_check.py) */
void func_004CF4D0(int type, int b)
{
  func_004CF4B0(FindEventActorOf(type, b));
}
#pragma optimize("", on)

#pragma optimize("", off)   /* PORT: its callers use what it leaves in eax (tools/void_check.py) */
void func_004CF4F0(int side, int unit)
{
  func_004CF4B0(FindUnitActor(side, unit));
}
#pragma optimize("", on)

/* The actor's flags (0x80: shown blinking? SlgShowActor then; unclear). */
void SetActorFlags(SlgActor* actor, unsigned bits)
{
  int SlgShowActor(...);
  if (actor != 0 && (actor->flags = actor->flags | bits, bits == 0x80))
    SlgShowActor(actor);
}

void SetEventActorFlags(int type, unsigned bits)
{
  SlgActor* FindEventActor(...);
  int SetActorFlags(...);
  SlgActor* actor = FindEventActor(type);
  SetActorFlags(actor, bits);
}

void SetEventActorFlagsOf(unsigned int type, unsigned int b, unsigned int bits)
{
  SlgActor* FindEventActorOf(...);
  int SetActorFlags(...);
  SlgActor* actor = FindEventActorOf(type, b);
  SetActorFlags(actor, bits);
}

void ClearActorFlags(SlgActor* actor, unsigned bits)
{
  int SlgHideActor(...);
  if (actor != 0) {
    actor->flags = actor->flags & ~bits;
    if (bits == 0x80)
      SlgHideActor(actor);
  }
}

void ClearEventActorFlags(int type, unsigned bits)
{
  SlgActor* FindEventActor(...);
  int ClearActorFlags(...);
  SlgActor* actor = FindEventActor(type);
  ClearActorFlags(actor, bits);
}

void ClearEventActorFlagsOf(unsigned int type, unsigned int b, unsigned int bits)
{
  SlgActor* FindEventActorOf(...);
  int ClearActorFlags(...);
  SlgActor* actor = FindEventActorOf(type, b);
  ClearActorFlags(actor, bits);
}

EventWalk* NewEventWalk(void)
{
  int SlgAlloc(...);
  EventWalk* walk = (EventWalk*)SlgAlloc(sizeof(EventWalk));
  if (walk != 0)
    walk->step = 0;
  return walk;
}

int DeleteEventWalk(EventWalk* walk)
{
  int SlgFree(...);
  SlgFree(walk);
  return 0;
}

/* Finds the actor's path to x, y (the distances from its cell, then the path: text_004D2520); 1 if there is one
   (the actor's motion 3 then: walking). */
int StartWalk(EventWalk* walk, SlgActor* actor, int x, int y)
{
  int FindPath(...);   /* (x, y passed as ints) */
  MapPoint pt;
  if (!actor) return 0;
  pt.x = (short)(actor->x >> 16);
  pt.y = (short)(actor->y >> 16);
  FindDistances(&pt, 0xf);
  if (FindPath(walk, actor, x, y) == 1) {
    SlgSetActorState(actor, 3);
    return 1;
  }
  return 0;
}

/* Moves the actor along the path (StepPath); 1 once there (motion 4), or with no actor. */
int StepWalk(EventWalk* walk, SlgActor* actor, int speed)
{
  int StepPath(...);   /* (the speed passed as an int) */
  if (actor == 0) return 1;
  if (StepPath(walk, actor, speed) == 1) {
    SlgSetActorState(actor, 4);
    return 1;
  }
  return 0;
}

/* Walks the actor to x, y; 1 once there, or at once if there's no path. */
int EventWalkActor(EventWalk* walk, SlgActor* actor, int x, int y, int speed)
{
  int result = 0;
  switch (walk->step) {
  case 0:
    if (StartWalk(walk, actor, x, y) == 1) walk->step = 1;
    else result = 1;
    break;
  case 1:
    result = StepWalk(walk, actor, speed);
    if (result == 1) walk->step = 0;
    break;
  }
  return result;
}

int StartWalkOf(EventWalk* walk, int type, int b, int x, int y)
{
  SlgActor* actor = FindEventActorOf(type, b);
  return StartWalk(walk, actor, x, y);
}

int StepWalkOf(EventWalk* walk, int type, int b, int speed)
{
  SlgActor* actor = FindEventActorOf(type, b);
  return StepWalk(walk, actor, speed);
}

/* EventWalkActor of FindEventActorOf(type, b)'s actor. */
int EventWalkActorOf(EventWalk* walk, int type, int b, int x, int y, int speed)
{
  int result = 0;
  switch (walk->step) {
  case 0:
    if (StartWalkOf(walk, type, b, x, y) == 1) walk->step = 1;
    else result = 1;
    break;
  case 1:
    result = StepWalkOf(walk, type, b, speed);
    if (result == 1) walk->step = 0;
    break;
  }
  return result;
}

/* Iris's walk (unit 4 of the Flower Division teleports, as in the battles: unclear): if the cell of x, y is free
   (no 0x400 bit, no actor in g_slgCellActors), it's the walk's target and the actor's motion 3. */
int StartTeleport(EventWalk* walk, SlgActor* actor, int x, int y)
{
  int SlgSnapToCell(...), SlgPixelToCell(...);
  extern unsigned short g_slgCellActors[];
  int r = 0;
  MapPoint cell, pt;
  SlgSnapToCell(&cell, (short)x, (short)y);
  SlgPixelToCell(&pt, cell.x, cell.y);
  int i = pt.x + pt.y * 22;
  unsigned int flags = ((unsigned*)g_slgState.mapCells)[i];
  if (!(flags & 0x400) && g_slgCellActors[i] == 0xffff) {
    walk->targetX = cell.x;
    walk->targetY = cell.y;
    SlgSetActorState(actor, 3);
    r = 1;
  }
  return r;
}

int StartUnitWalk(EventWalk* walk, int side, int unit, int x, int y)
{
  SlgActor* actor = FindUnitActor(side, unit);
  int res = 0;
  if (actor != 0) {
    int (*f)(...) = (int (*)(...))StartWalk;   /* (through a pointer, as the game's code calls it) */
    if ((short)side == 0 && (short)unit == 4)
      res = StartTeleport(walk, actor, x, y);
    else
      res = f(walk, actor, x, y);
  }
  return res;
}

int StepUnitWalk(EventWalk* walk, int side, int unit, int speed)
{
  SlgActor* actor = FindUnitActor(side, unit);
  return StepWalk(walk, actor, speed);
}

/* Walks a unit (side, unit: FindUnitActor's) to x, y at speed; 1 once there. */
int EventWalkUnit(EventWalk* walk, int side, int unit, int x, int y, int speed)
{
  int result = 0;
  if (walk) {
    switch (walk->step) {
    case 0:
      if (StartUnitWalk(walk, side, unit, x, y) == 1) walk->step = 1;
      else result = 1;
      break;
    case 1:
      result = StepUnitWalk(walk, side, unit, speed);
      if (result == 1) walk->step = 0;
      break;
    }
  }
  return result;
}

/* Gives the actor a motion (SlgSetActorState), if it's alive. */
void SetEventActorStateOf(int type, int b, int motion)
{
  SlgActor* actor = FindEventActorOf(type, b);
  if (actor && actor->step != 0xff) SlgSetActorState(actor, motion);
}

void func_004CF9F0(void) {
}

void func_004CFA00(void) {
}

/* The alpha of the blended actors' sprites: v from 0 (opaque) to 31 (gone). */
void SetBlendedActorsAlpha(char v)
{
  int SlgSetAnimeAlpha(...);
  int i = 0;
  if ((unsigned short)SLG_ACTOR_COUNT32 > 0) {
    SlgAnime** p = &g_slgState.actors[0].anime;
    do {
      SlgAnime* sprite = *p;
      if (sprite && ((unsigned short)sprite->field_1E & 0x6000) == 0x6000)
        SlgSetAnimeAlpha(sprite, ((31 - v) * 256) / 31);
      ++i;
      p += sizeof(SlgActor) / sizeof(SlgAnime*);
    } while (i < (int)SLG_ACTOR_COUNT32);
  }
}

/* Fades the blended actors from alpha start to end (0 to 31), a step every delay frames; 1 once there. */
int EventFadeBlendedActors(char start, char end, char delay)
{
  int GetGameTime();
  int result = 0;
  switch (g_fadeActorsStep) {
  case 0:
    g_fadeActorsAlpha = start;
    SetBlendedActorsAlpha(start);
    D_00B00AD8 = 0;
    g_fadeActorsStep = 1;
    g_fadeActorsDelta = start < end ? 1 : -1;
    g_fadeActorsTime = GetGameTime();
    break;
  case 1: {
    int now = GetGameTime();
    int elapsed = now >= g_fadeActorsTime ? GetGameTime() - g_fadeActorsTime : GetGameTime() - g_fadeActorsTime;
    if (elapsed * 60 / 1000 > delay) {
      g_fadeActorsAlpha += g_fadeActorsDelta;
      if (g_fadeActorsDelta >= 0) {
        if (end <= g_fadeActorsAlpha) {
          g_fadeActorsAlpha = end;
          g_fadeActorsStep = 0;
          result = 1;
        }
      } else {
        if (end > g_fadeActorsAlpha) g_fadeActorsAlpha = end;
        else if (end != g_fadeActorsAlpha) goto next;
        g_fadeActorsStep = 0;
        result = 1;
      }
    next:
      g_fadeActorsTime = GetGameTime();
    }
    SetBlendedActorsAlpha(g_fadeActorsAlpha);
    break;
  }
  }
  return result;
}

int func_004CFB90(void) {
    return 0;
}

/* The direction from the actor to the point (16.16): 0 to 7, eighths of a turn (the facings are its halves). */
unsigned char GetDirectionTo(SlgActor* actor, int* point)
{
  int SlgFxMul(...);
  int x = point[0] - actor->x, y = point[1] - actor->y;
  int a;
  if (!y) a = SlgFxMul(x, 0xaaaa);
  else {
    SlgFxMul(y, 0x18000);
    a = y;
  }
  a *= a > 0 ? 1 : -1;
  if (x > 0) {
    if (y >= 0) { unsigned char r = y > a; r += 2; return r; }
    { unsigned char r = -y < a; r += 0; return r; }
  }
  if (y >= 0) { unsigned char r = y < a; r += 4; return r; }
  { unsigned char r = -y > a; r += 6; return r; }
}

/* Turns the Flower Division's units (side 0, 0 to 6) to face x, y (pixels), a quarter turn every 15 frames; 1 once
   they all do. */
int EventTurnUnitsTo(short x, short y)
{
  int result = 1;
  SlgActor* actor;
  switch (g_turnStep) {
  case 0:
    g_turnTarget[0] = (int)x << 16;
    g_turnTarget[1] = (int)y << 16;
    {
    for (signed char i = 0; i <= 6; ++i) {
      actor = FindUnitActor(0, (short)i);
      if (actor) {
        int dir = (signed char)GetDirectionTo(actor, g_turnTarget);
        if ((unsigned char)actor->facing != dir / 2) {
          g_turnDelay = 15;
          g_turnStep = 1;
          result &= 0;
        } else result &= 1;
      } else result &= 1;
    }
    }
    break;
  case 1:
    if (--g_turnDelay <= 0) {
      for (signed char i = 0; i <= 6; ++i) {
        actor = FindUnitActor(0, (short)i);
        if (actor) {
          int dir = (signed char)GetDirectionTo(actor, g_turnTarget);
          int facing = (unsigned char)actor->facing;
          signed char next;
          if (0 != ((dir - facing * 2) & 4)) next = (signed char)((actor->facing - 1) & 3);
          else next = (signed char)((actor->facing + 1) & 3);
          if ((unsigned char)actor->facing != dir / 2) {
            SlgTurnActor(actor, (int)next);
            SlgSetActorState(actor, 0);
            result &= 0;
          } else result &= 1;
        }
      }
      if (result != 1) g_turnDelay = 15;
      else g_turnStep = 0;
    } else return 0;
    break;
  }
  return result;
}

void func_004CFD70(void) {
}

int func_004CFD80(void) {
    return 0;
}

/* Puts the units of this type back where the map places them (SlgPlaceActor). */
void EventPlaceUnits(unsigned short type)
{
  extern short g_slgOrderCount;
  int SlgNewActor(...);
  int SlgPlaceActor(...);
  int i = 0;
  SlgMapData* map = g_slgState.mapData;
  if (map->numUnits > 0) {
    do {
      if (type == map->unitTable[map->units[i].unitEntry].unitType) {
        int n = SlgNewActor(&map->units[i], i);
        SlgPlaceActor(&g_slgState.actors[n], &g_slgState.mapData->units[i]);
        g_slgState.orderPlace = g_slgOrderCount;
        map = g_slgState.mapData;
      }
      ++i;
    } while (i < map->numUnits);
  }
}

/* The same, of the first placement of the type whose field_0A has b's high byte. */
void EventPlaceUnitOf(unsigned short type, int b)
{
  extern short g_slgOrderCount;
  int SlgNewActor(...);
  int SlgPlaceActor(...);
  int key = b & ~255;
  int count = g_slgState.mapData->numUnits;
  int i;
  for (i = 0; i < count; i++) {
    if (type == g_slgState.mapData->unitTable[g_slgState.mapData->units[i].unitEntry].unitType &&
        (short)key == (SLG_PLACEMENT_0A(g_slgState.mapData->units[i]) & 0xff00)) {
      int n = SlgNewActor(&g_slgState.mapData->units[i], i);
      SlgPlaceActor(&g_slgState.actors[n], &g_slgState.mapData->units[i]);
      g_slgState.orderPlace = g_slgOrderCount;
      return;
    }
  }
}

void EventPlayMusic(int track)
{
  int SlgPlayBgm(...);
  SlgPlayBgm(track);
}

void EventStopMusic(void)
{
  int SlgStopBgm(...);
  SlgStopBgm();
}

void FadeOutMusicTask(SlgTask* task);
void EventFadeOutMusic(void)
{
  int SlgStartTask(...);
  extern int g_slgMainState;
  if (g_musicFading == 0) {
    SlgStartTask(g_slgMainState, &FadeOutMusicTask, "Eve::fadeOutMusic");
    g_musicFading = 1;
  }
}

/* "Eve::fadeOutMusic": the music's volume to 0 over 256 (BgmSetVolume), and once it's done and a second has
   passed, the task ends. */
void FadeOutMusicTask(SlgTask* task)
{
  int GetGameTime();
  int BgmFadeDone();
  int BgmSetVolume(int, int);
  int DebugTrace0(void*);
  switch (task->state) {
  case 0:
    BgmSetVolume(0, 256);
    DebugTrace0("evefadeout:bgm volume 0\n");
    g_musicFadeTime = GetGameTime();
    ++task->state;
    break;
  case 1: {
    int now = GetGameTime();
    int elapsed = now >= g_musicFadeTime ? GetGameTime() - g_musicFadeTime : GetGameTime() - g_musicFadeTime;
    if (BgmFadeDone() && elapsed * 60 / 1000 >= 60) {
      DebugTrace0("evefadeout: bgm volume MAX\n");
      SlgEndTask(task);
      g_musicFading = 0;
    }
    break;
  }
  }
}

/* The screen fades (SlgStartFade's four, over 64 frames: a level of 0 is the picture, 256 all black (mode 0) or all
   white (mode 1)), until SlgIsFadeDone says done. */
int EventFadeOutToBlack()   /* (SlgFadeToBlack: 0 to 256, kind 0) */
{
  int result = 0;
  switch (g_fadeStep) {
  case 0: SlgFadeToBlack(64); g_fadeStep = 1; break;
  case 1: if (SlgIsFadeDone()) { g_fadeStep = 0; result = 1; } break;
  }
  return result;
}

int SlgFadeFromBlack(...);
int EventFadeInFromBlack()   /* (SlgFadeFromBlack: 256 to 0, kind 0) */
{
  int result = 0;
  switch (g_fadeStep) {
  case 0: SlgFadeFromBlack(64); g_fadeStep = 1; break;
  case 1: if (SlgIsFadeDone()) { g_fadeStep = 0; result = 1; } break;
  }
  return result;
}

int SlgFadeToWhite(...);
int EventFadeOutToWhite()   /* (SlgFadeToWhite: 0 to 256, kind 1) */
{
  int result = 0;
  switch (g_fadeStep) {
  case 0: SlgFadeToWhite(64); g_fadeStep = 1; break;
  case 1: if (SlgIsFadeDone()) { g_fadeStep = 0; result = 1; } break;
  }
  return result;
}

int SlgFadeFromWhite(...);
int EventFadeInFromWhite()   /* (SlgFadeFromWhite: 256 to 0, kind 1) */
{
  int result = 0;
  switch (g_fadeStep) {
  case 0: SlgFadeFromWhite(64); g_fadeStep = 1; break;
  case 1: if (SlgIsFadeDone()) { g_fadeStep = 0; result = 1; } break;
  }
  return result;
}

/* Takes the actor off the map for good (its sprites freed, step 255). */
void EventDeleteActor(SlgActor* actor)
{
  int SlgTakeActorOffCell(...);
  int SlgFreeAnime(...);
  if (actor != 0) {
    SlgTakeActorOffCell(actor);
    if (actor->anime != 0) {
      SlgFreeAnime(actor->anime);
      actor->anime = 0;
    }
    if (actor->effect != 0) {
      SlgFreeAnime(actor->effect);
      actor->effect = 0;
    }
    actor->step = 0xff;
  }
}

void EventDeleteUnit(int side, int unit)
{
  EventDeleteActor(FindUnitActor(side, unit));
}


/* ---- from text_004D0120 ---- */

int AddClamped(int value, char delta);
void EventDeleteActorOf(int type, int b)
{
  EventDeleteActor(FindEventActorOf(type, b));
}

/* Where the map's first placement of this type starts (x, y in pixels). */
void SetEventActorStart(unsigned short type, short x, short y)
{
  SlgMapData* map = g_slgState.mapData;
  int n = map->numUnits;
  int i;
  for (i = 0; i < n; i++) {
    if (type == map->unitTable[map->units[i].unitEntry].unitType)
      break;
  }
  if (i != n) {
    map->units[i].x = x;
    map->units[i].y = y;
  }
}

/* Adds delta to a Flower Division character's trust (1 to 6: SlgGetTrust, SlgSetTrust) and to its other value
   (func_00477960's, set by func_00477990; unclear what it is), each kept a short. */
void EventAddTrust(short unit, char delta)
{
  int SlgGetTrust(...);
  int SlgSetTrust(...);
  int func_00477960(...);
  int func_00477990(...);
  if (0 < unit && unit < 7) {
    int i = unit;
    SlgSetTrust(i, AddClamped(SlgGetTrust(i), delta));
    func_00477990(i, AddClamped(func_00477960(i), delta));
  }
}

int AddClamped(int value, char delta)
{
  value = value + delta;
  if (value < -0x8000)
    return -0x8000;
  if (0x7fff < value)
    value = 0x7fff;
  return value;
}

void ResetBlinkOutEnemies(void) {
    g_blinkStep = 0;
}

/* Makes the enemies (side 1, alive) blink for 30 frames (flag 0x80 on and off), then takes them off the map. */
int EventBlinkOutEnemies()
{
  int SlgShowActor(...), SlgHideActor(...);
  int i = 0;
  int result[1] = {0};
  SlgActor* actor;
  switch (g_blinkStep) {
  case 0:
    g_blinkCount = 30;
    g_blinkStep = 2;
    break;
  case 1:
    if ((unsigned short)SLG_ACTOR_COUNT32 > i) do {
      actor = &g_slgState.actors[i];
      if (actor->side == 1 && actor->step != 255) {
        actor->flags |= 128;
        SlgShowActor(actor);
      }
      ++i;
    } while (i < (int)SLG_ACTOR_COUNT32);
    g_blinkStep = 2;
    break;
  case 2:
    if ((unsigned short)SLG_ACTOR_COUNT32 > i) do {
      actor = &g_slgState.actors[i];
      if (actor->side == 1 && actor->step != 255) {
        actor->flags &= ~128;
        SlgHideActor(actor);
      }
      ++i;
    } while (i < (int)SLG_ACTOR_COUNT32);
    --g_blinkCount;
    g_blinkStep = g_blinkCount > 0 ? 1U : 3U;
    break;
  case 3:
    if ((unsigned short)SLG_ACTOR_COUNT32 > i) do {
      actor = &g_slgState.actors[i];
      if (actor->side == 1 && actor->step != 255)
        EventDeleteActor(actor);
      ++i;
    } while (i < (int)SLG_ACTOR_COUNT32);
    g_blinkStep = 0;
    *(volatile int*)result = 1;   /* (steering: the game's code stores the result and reads it back) */
    break;
  }
  return result[0];
}

/* The events' play functions that the scenes' tables share (SlgEventDone ends the event). This one: the messages,
   then the end. */
void PlayMessages(int unused, const EventLine* list)
{
  void SlgEventDone();
  switch (g_eventStep) {
  case 0: g_eventStep = 1; break;
  case 1: if (EventMessages(list) == 1) g_eventStep = 2; break;
  case 2: SlgEventDone(); break;
  }
}

/* Half a second, the messages, the end. */
void PlayWaitMessages(int unused, const EventLine* list)
{
  void SlgEventDone();
  switch (g_eventStep) {
  case 0: g_eventStep = 1; break;
  case 1: if (EventWait(30) == 1) g_eventStep = 2; break;
  case 2: if (EventMessages(list) == 1) g_eventStep = 3; break;
  case 3: SlgEventDone(); break;
  }
}

/* A Flower Division unit's remark, one of five pairs by its state: 0 if its hp is down to a fifth, 1 if its
   SlgGetTrust value is 25 or more, 2 if 5 or less, else 3 or 4 at random. The view goes to the unit first. */
int EventUnitRemark(int unit, short* pairs)
{
  int SlgGetTrust(...), SlgRand(...);
  int EventMessageNoWait(short, short);   /* (as the game's code called it here) */
  int ret = 0;
  SlgActor* actor;
  int n;
  switch (g_remarkStep) {
  case 0:
    actor = FindUnitActor(0, unit);
    if (actor == 0) goto done;
    n = SlgGetTrust((short)unit);
    if (actor->unit.hp * 5 <= actor->unit.maxHp) g_remarkPick = 0;
    else if (n >= 25) g_remarkPick = 1;
    else if (n <= 5) g_remarkPick = 2;
    else g_remarkPick = (SlgRand() & 0x10000) ? 4 : 3;
    g_remarkStep = 1;
    break;
  case 1:
    if (EventFocusUnit(0, unit) == 1) g_remarkStep = 2;
    break;
  case 2:
    if (EventWait(30) == 1) g_remarkStep = 3;
    break;
  case 3:
    if (EventMessageNoWait(pairs[g_remarkPick * 2], pairs[g_remarkPick * 2 + 1]) != 1) break;
    g_remarkStep = 0;
  done:
    ret = 1;
    break;
  }
  return ret;
}

void PlayUnitRemark(int unused, int unit, short* pairs)
{
  void SlgEventDone();
  switch (g_eventStep) {
  case 0:
    g_remarkStep = 0;
    g_eventStep = 1;
  case 1:
    if (EventUnitRemark(unit, pairs) == 1) g_eventStep = 2;
    break;
  case 2:
    SlgEventDone();
    break;
  }
}

/* The remark of the unit with the highest SlgGetTrust value (SlgMostTrusted), one of its two pairs at random. */
void PlayMostTrustedRemark(int unused, short* pairs)
{
  int SlgMostTrusted(); int SlgIsHanagumiOut(int); int SlgRand();
  int EventMessageNoWait(short, short);   /* (as the game's code called it here) */
  void SlgEventDone();
  int r;
  switch (g_eventStep) {
  case 0:
    r = SlgMostTrusted();
    if (SlgIsHanagumiOut(r) == 0 && r != 0) {
      D_00B008E8 = ((SlgRand() >> 16) & 1) + r * 2;
      g_eventStep = 1;
      return;
    }
    g_eventStep = 4;
    break;
  case 1:
    if (EventFocusUnit(0, 0) == 1) g_eventStep = 2;
    break;
  case 2:
    if (EventWait(0x1e) == 1) g_eventStep = 3;
    break;
  case 3:
    if (EventMessageNoWait(pairs[D_00B008E8 * 2], pairs[D_00B008E8 * 2 + 1]) == 1) g_eventStep = 4;
    break;
  case 4:
    SlgEventDone();
    break;
  }
}

/* If unit's actor is gone (SlgIsCharacterOut), a message by its value (10 or more: 0; over 5: 1; else 2), then its
   values -10 and sound 21. */
void PlayUnitOutRemark(int unused, int unit, short* pairs)
{
  int SlgIsCharacterOut(...), SlgGetTrust(...);
  int EventMessage(short, short);   /* (this caller's declaration: the message passed sign-extended) */
  void SlgEventDone();
  int v;
  switch (g_eventStep) {
  case 0:
    if (SlgIsCharacterOut(0, unit) == 1) {
      v = SlgGetTrust(unit);
      if (v >= 10) { D_00B008E0 = 0; g_eventStep = 1; return; }
      g_eventStep = 1;
      D_00B008E0 = v > 5 ? 1 : 2;
      return;
    }
    g_eventStep = 2;
    break;
  case 1:
    if (EventMessage(pairs[D_00B008E0 * 2], pairs[D_00B008E0 * 2 + 1]) == 1) g_eventStep = 2;
    break;
  case 2:
    EventAddTrust(unit, -10);
    SlgPlaySe(21);
    SlgEventDone();
    break;
  }
}

/* The message (face, message), half a second after g_slgState.felledBy's actor acted, if it's a unit at rest (state 0
   or 8) and the map's +1 isn't 16 (unclear). */
void PlayActorRemark(int unused, int face, int message)
{
  extern int D_00AE8EE8;
  extern SlgMainState* g_slgMainState;
  void SlgEventDone();
  int idx;
  switch (g_eventStep) {
  case 0:
    idx = g_slgState.felledBy32 & 0xffff;
    if (idx >= 0x40) { g_eventStep = 3; return; }
    {
      SlgActor* actor = &g_slgState.actors[idx];
      D_00AE8EE8 = 0;
      if (actor->state == 0 || actor->state == 8) {
        if (g_slgMainState->mode != 0x10) {
          D_00AE8EE8 = 1;
          g_eventStep = 1;
        }
      }
    }
    return;
  case 1:
    if (EventWait(0x1e) == 1) g_eventStep = 2;
    return;
  case 2:
    if (EventMessageNoWait(face, message) == 1) g_eventStep = 3;
    return;
  case 3:
    g_slgState.felledBy = 0xffff;
    SlgEventDone();
    return;
  }
}

/* Half a second, the message, then +1 to the values of the unit the face is (faces up to 0x3F: unit 1; 0x5A: 2;
   0x75: 3; 0x90: 6; 0xA2: 4; 0xD8: 5) and sound 20. */
void PlayMessageAddTrust(int unused, int face, int message)
{
  int SlgEventDone(...);
  switch (g_eventStep) {
  case 0: g_eventStep = 1; break;
  case 1: if (EventWait(0x1e) == 1) g_eventStep = 2; break;
  case 2: if (EventMessageNoWait(face, message) == 1) g_eventStep = 3; break;
  case 3: {
    int n;
    if ((short)face <= 0x3f) n = 1;
    else if ((short)face <= 0x5a) n = 2;
    else if ((short)face <= 0x75) n = 3;
    else if ((short)face <= 0x90) n = 6;
    else if ((short)face <= 0xa2) n = 4;
    else if ((short)face <= 0xd8) n = 5;
    else goto done;
    EventAddTrust(n, 1);
    SlgPlaySe(0x14);
  done:
    g_slgState.covered = 65535;
    SlgEventDone();
  } break;
  }
}

/* The attack of a scene (unclear): the actor's +0x53..+0x55 (0, 0, 5) and motion 5, the n actors of the list
   flagged 1 and motion 9, SlgSetActorsFlag8; done once the actor is at rest again (state 0 or 8). */
int func_004D0930(SlgActor* actor, SlgActor** list, int n)
{
  int r = 0;
  int func_0047AC10(...), SlgEndAttackFlags(...), SlgSetActorsFlag8(...);
  switch (D_00B00B24) {
  case 0:
    D_00B00A10 = actor;
    if (actor) D_00B00B24 = 1;
    break;
  case 1: {
    D_00B00A10->unit.attackKind = 0;
    D_00B00A10->unit.targetIndex = 0;
    D_00B00A10->unit.field_25 = 5;
    SlgSetActorState(D_00B00A10, 5);
    for (int i = n; i > 0; --i) {
      D_00B008F4 = *list;
      ++list;
      if (D_00B008F4) {
        D_00B008F4->flags |= 1;
        SlgSetActorState(D_00B008F4, 9);
      }
    }
    SlgSetActorsFlag8();
    D_00B00B24 = 2;
    break;
  }
  case 2:
    if (D_00B00A10->state == 0 || D_00B00A10->state == 8) {
      func_0047AC10();
      SlgEndAttackFlags();
      D_00B00B24 = 0;
      r = 1;
    }
    break;
  }
  return r;
}

/* Moves the actor to the middle of the cell at (px, py) (SlgSnapToCell), with its cell, height and sprite offset,
   facing given. */
void EventPutActorAt(SlgActor* actor, short px, int py, char facing)
{
  int SlgSnapToCell(...), SlgTakeActorOffCell(...), SlgPixelToCell(...), SlgPutActorOnCell(...);
  unsigned int v;
  int x, y;
  SlgCell& at = *(SlgCell*)&py;   /* (the point, then its cell, in py's slot, as the game's) */
  SlgSnapToCell(&at, (int)px, (int)(short)py);
  SlgTakeActorOffCell(actor);
  x = at.x << 16;
  y = at.y << 16;
  actor->y = y;
  actor->x = x;
  SlgPixelToCell(&at, (int)(short)(x >> 16), (int)(short)(y >> 16));
  v = g_slgState.mapCells[at.y][at.x];
  actor->cell = v;
  actor->height = (v & 0x1f) * 0x300000;
  actor->anime->depth = -(short)((actor->y / 2) >> 16);
  actor->facing = facing;
  SlgPutActorOnCell(actor);
}

/* Turns a Flower Division unit to a facing (SlgTurnActor) and gives it motion 0. */
void EventTurnUnit(char unit, char facing)
{
  SlgActor* actor = FindUnitActor(0, (short)unit);
  SlgTurnActor(actor, (int)facing);
  SlgSetActorState(actor, 0);
}

void func_004D0AE0(void) {
}

void func_004D0AF0(void) {
}

int func_004D0B00()   /* (EventFadeInFromWhite's fade, its own step) */
{
  int SlgFadeFromWhite(...);
  int SlgIsFadeDone(...);
  int result = 0;
  switch (D_00B00B28) {
  case 0: SlgFadeFromWhite(64); D_00B00B28 = 1; break;
  case 1: if (SlgIsFadeDone()) { D_00B00B28 = 0; result = 1; } break;
  }
  return result;
}

void func_004D0B40(int type, int b)
{
  SlgActor* actor = FindEventActorOf(type, b);
  actor->flags = actor->flags | 0x40000;
}

/* Brings the listed actors (type, b's high byte pairs) in one by one: the view goes to each, then it fades in
   (blended, alpha 31 to 0 in 31 frames) with sound 244; 1 after the last. */
int EventFadeInActors(char* list, int count)
{
  int GetGameTime();
  int SlgScrollToActor(...), SlgScrollStep(...), SlgHideActor(...);
  switch (D_00B00B2C) {
  case 0:
    D_00B00AB4 = 0;
    ++D_00B00B2C;
  case 1: {
    char* p = list + D_00B00AB4 * 2;
    D_00B00AD4 = FindEventActorOf((short)p[0], (unsigned char)p[1] << 8);
    D_00B00AC0 = 31;
    D_00B00AD4->anime->field_1E = 0x6000;
    SetBlendedActorsAlpha(D_00B00AC0);
    SlgScrollToActor((unsigned char)D_00B00AD4->index);
    ++D_00B00B2C;
  }
  case 2:
    if (SlgScrollStep(&g_slgState)) {
      D_00B00AD4->flags |= 128;
      SlgHideActor(D_00B00AD4);
      D_00B00AD4->anime->userStartTime = GetGameTime();
      SlgPlaySe(244);
      ++D_00B00B2C;
    }
    break;
  default: {
    int elapsed = GetGameTime() >= (unsigned)D_00B00AD4->anime->userStartTime
                      ? GetGameTime() - D_00B00AD4->anime->userStartTime
                      : GetGameTime() - D_00B00AD4->anime->userStartTime;
    elapsed = elapsed * 60 / 1000;
    if (D_00B00AC0 <= elapsed) {
      SetBlendedActorsAlpha(0);
      D_00B00AD4->anime->field_1E = 0;
      ++D_00B00AB4;
      if (D_00B00AB4 < count) { D_00B00B2C = 1; return 0; }
      D_00B00B2C = 0;
      return 1;
    }
    D_00B00AD4->anime->field_1E = 0x6000;
    SetBlendedActorsAlpha(D_00B00AC0 - (char)elapsed);
    return 0;
  }
  }
  return 0;
}

/* Fades the actor out (blended, alpha 0 to 31 in 31 frames, sound 244), then stops its anime; 1 a frame later. */
int EventFadeOutActor(SlgActor* actor)
{
  int GetGameTime(...), StopAnime(...);
  if (!D_00B00B2D) {
    D_00B00A14 = 0;
    SlgPlaySe(244);
    ++D_00B00B2D;
    actor->anime->field_1E = 0x6000;
    SetBlendedActorsAlpha(D_00B00A14);
    actor->anime->userStartTime = GetGameTime();
    D_00B00B30 = 0;
  }
  int t = GetGameTime() >= (unsigned)actor->anime->userStartTime
              ? GetGameTime() - actor->anime->userStartTime
              : GetGameTime() - actor->anime->userStartTime;
  t = t * 60 / 1000;
  if (D_00B00B30 == 1) {
    D_00B00B30 = 0;
    D_00B00B2D = 0;
    return 1;
  }
  if (t >= 31) {
    SetBlendedActorsAlpha(31);
    actor->anime->field_1E = 0;
    StopAnime(&actor->anime->handle);
    actor->flags &= 0xffffff7f;
    ++D_00B00A14;
    D_00B00B30 = 1;
    return 0;
  }
  actor->anime->field_1E = 0x6000;
  SetBlendedActorsAlpha(t);
  return 0;
}

void EventLoadBg(int number)
{
  EventLoadBgAt(number, 320, 176);
}

/* Loads a background picture ("sakura2\BG\BBG%03d.SPR" to surface 12) as a sprite centred on x, y, and its
   anime "B" (g_eventBgAnime). */
void EventLoadBgAt(int number, int x, int y)
{
  int LoadBg(...); int DebugTrace1(...); int GetLastSpriteRect(...); int GetSurface(int);
  int NewSpriteFromSurface(...); int SlgPutSprite(...);
  int r[4];
  char s[256];
  wsprintfA(s, "%sBBG%03d.SPR", "sakura2\\BG\\", number);
  EventFreeBg();
  if (!LoadBg(s, 12, 0)) {
    DebugTrace1("LoadBG: File Not Found %s\n", s);
    return;
  }
  GetLastSpriteRect(r);
  int w = r[2] - r[0], h = r[3] - r[1];
  g_eventBgSprite = NewSpriteFromSurface(x - w / 2, y - h / 2, GetSurface(12), r, 0);
  g_eventBgX = 0;
  g_eventBgY = 0;
  g_eventBgAnime = SlgPutSprite("B", g_eventBgSprite, 0, 0, 4, 1, -1536, 0);
}

void EventFreeBg(void)
{
  int RemoveSprBufVar(...);
  int FreeSpriteVar(...);
  RemoveSprBufVar(&g_eventBgAnime);
  FreeSpriteVar(&g_eventBgSprite);
}

void EventSetBgAlpha(int alpha)
{
  int SetSprBufAlpha(...);
  SetSprBufAlpha(g_eventBgAnime, alpha);
}

/* Loads a background and slides it in from the right (x from 640, its speed -4, growing by half a frame); 1 once
   it's in place. */
int EventSlideInBg(int number)
{
  int GetGameTime(...), SetSprBufPos(...);
  int i = 0;
  int result[1] = {0};
  int now = GetGameTime();
  int t = now >= D_00B00AE8 ? now - D_00B00AE8 : now - D_00B00AE8;
  t = t * 60 / 1000;
  switch (g_slideStep) {
  case 0:
    EventLoadBg(number);
    g_eventBgX = 640;
    g_eventBgY = 0;
    D_00B00AA0 = -4;
    SetSprBufPos(g_eventBgAnime, 640, 0);
    ++g_slideStep;
    break;
  case 1:
    D_00B00AE8 = now;
    D_00B00AB8 = g_eventBgX;
    D_00B00ABC = g_eventBgY;
    D_00B00A9C = D_00B00AA0;
    g_slideStep = 2;
    break;
  case 2: {
    int a = D_00B00AB8, c = D_00B00A9C;
    g_eventBgX = a;
    g_eventBgY = D_00B00ABC;
    D_00B00AA0 = c;
    if (t > 0) {
      while (i < t) {
        c += c / 2;
        a += c;
        if (a <= 0) goto zero;
        ++i;
      }
      g_eventBgX = a;
      D_00B00AA0 = c;
      goto out;
    }
    if (0) {
    zero:
      a = 0;
      D_00B00AA0 = c;
      g_eventBgX = a;
      g_slideStep = 3;
    }
  out:
    SetSprBufPos(g_eventBgAnime, a, D_00B00ABC);
    break;
  }
  case 3:
    g_slideStep = 0;
    result[0] = 1;
    break;
  }
  return result[0];
}

/* ---- from text_004D10E0 ---- */
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

/* Loads a background and fades it in to percent (of 256) over frames; 1 once it's there. */
int EventFadeInBg(int number, int frames, int percent)
{
  int GetGameTime(...), SetSprBufAlpha(...);
  int result = 0;
  if (!frames) return 1;
  int now = GetGameTime();
  int elapsed = now >= D_00B008E4 ? now - D_00B008E4 : now - D_00B008E4;
  elapsed = elapsed * 60 / 1000;
  switch (g_bgFadeInStep) {
  case 0: EventLoadBg(number); SetSprBufAlpha(g_eventBgAnime, 0); ++g_bgFadeInStep; break;
  case 1: D_00B008E4 = now; g_bgFadeInStep = 2; break;
  case 2:
    if (frames <= elapsed) {
      SetSprBufAlpha(g_eventBgAnime, (percent << 8) / 100);
      ++g_bgFadeInStep;
      break;
    }
    SetSprBufAlpha(g_eventBgAnime, ((elapsed * percent << 8) / 100) / frames);
    break;
  case 3: g_bgFadeInStep = 0; result = 1; break;
  }
  return result;
}

/* Fades the background out from percent over frames, then frees it; 1 then. */
int EventFadeOutBg(int frames, int percent)
{
  int GetGameTime(...), SetSprBufAlpha(...);
  int result = 0;
  if (!frames) return 1;
  int now = GetGameTime();
  int elapsed = now >= D_00B00AC4 ? now - D_00B00AC4 : now - D_00B00AC4;
  elapsed = elapsed * 60 / 1000;
  switch (g_bgFadeOutStep) {
  case 0: SetSprBufAlpha(g_eventBgAnime, (percent << 8) / 100); ++g_bgFadeOutStep; D_00B00AC4 = now; break;
  case 1:
    if (frames <= elapsed) {
      EventFreeBg();
      ++g_bgFadeOutStep;
      break;
    }
    SetSprBufAlpha(g_eventBgAnime, (((frames - elapsed) * percent << 8) / 100) / frames);
    break;
  case 2: g_bgFadeOutStep = 0; result = 1; break;
  }
  return result;
}

#pragma optimize("", off)   /* PORT: its callers use what it leaves in eax (tools/void_check.py) */
void EventPlayMovieInWindow(int a, int b)
{
  EventPlayMovie(a, b, 0);
}
#pragma optimize("", on)

#pragma optimize("", off)   /* PORT: its callers use what it leaves in eax (tools/void_check.py) */
void EventPlayMovieFullScreen(int a, int b)
{
  EventPlayMovie(a, b, 1);
}
#pragma optimize("", on)

/* Plays "Movie\Movie%03d.mpg" (a * 100 + b; c: PlayMovieFullScreen instead of PlayMovieInWindow) on a cleared screen,
   skipped with button 1 or 3, then fades back in; 1 once over. */
int EventPlayMovie(int a, int b, int c)
{
  int SlgHideActors(...), SetRedraw(...), ClearSurface(...), SlgFadeFromBlack(...), PlayMovieFullScreen(...),
      PlayMovieInWindow(...), DebugTrace1(...), IsButtonPressed(...), StopMovie(...), MovieGetState(...),
      SlgSavePlaneFlags(...), BltScreen(...), SetPlaneShown(...), SlgFadeToBlack(...), SlgIsFadeDone(...),
      SlgRestorePlaneFlags(...);
  char buf[256];
  int result = 0;
  switch (g_movieStep) {
  case 0:
    g_slgFlags = (*(unsigned int*)&g_slgFlags & 0xfffd) | 32;
    SlgHideActors();
    SetRedraw(0, 1);
    ClearSurface(4, 0);
    ClearSurface(2, 0);
    ClearSurface(13, 1);
    SlgFadeFromBlack(0);
    ++g_movieStep;
    break;
  case 1: {
    wsprintfA(buf, "%s%s%03d%s", "Movie\\", "Movie", a * 100 + b, ".mpg");
    int r;
    if (c) r = PlayMovieFullScreen(buf);
    else r = PlayMovieInWindow(buf);
    if (!r) {
      DebugTrace1("Can't Play Movie %s.\n", buf);
      g_movieStep = 4;
      break;
    }
    DebugTrace1("MoviePlay: %s.\n", buf);
    ++g_movieStep;
    break;
  }
  case 2:
    if (IsButtonPressed(1) || IsButtonPressed(3)) StopMovie();
    if (!MovieGetState()) {
      SlgSavePlaneFlags(&D_00B00A18);
      BltScreen(13, 4, 1);
      SetPlaneShown(4, 1);
      SetRedraw(14, 1);
      SlgFadeToBlack(60);
      ++g_movieStep;
    }
    break;
  case 3:
    if (SlgIsFadeDone()) {
      SlgRestorePlaneFlags(&D_00B00A18);
      ClearSurface(4, 0);
      ++g_movieStep;
    }
    break;
  case 4:
    g_movieStep = 0;
    result = 1;
    break;
  }
  return result;
}

/* Takes SlgGetPlaneAlpha(1)'s low half down to 0 over frames (SlgSetPlaneAlpha(1, ...)); 1 then (unclear). */
int func_004D1550(int frames)
{
  int GetGameTime(...), SlgGetPlaneAlpha(...), SlgShowPlane(...), SlgSetPlaneAlpha(...);
  int result = 0;
  int now = GetGameTime();
  int elapsed = now >= D_00B00AD0 ? now - D_00B00AD0 : now - D_00B00AD0;
  switch (D_00B00B44) {
  case 0: {
    D_00B00AD0 = now;
    int v = SlgGetPlaneAlpha(1);
    D_00B008EC = v & 0xffff0000;
    D_00B008DC = v & 0xffff;
    ++D_00B00B44;
    break;
  }
  case 1: {
    int v = (frames - elapsed * 60 / 1000) * D_00B008DC / frames;
    if (v <= result) {
      v = 0;
      D_00B00B44 = 2;
    }
    SlgSetPlaneAlpha(1, D_00B008EC + v);
    break;
  }
  case 2:
    SlgShowPlane(1, result);
    D_00B00B44 = result;
    result = 1;
    break;
  }
  return result;
}

/* And back up over n frames. */
int func_004D1620(int n)
{
  int GetGameTime(...); int SlgSetPlaneAlpha(...); int SlgShowPlane(...);
  int result = 0;
  int now = GetGameTime();
  int t = now >= D_00B00900 ? now - D_00B00900 : now - D_00B00900;
  t = t * 60 / 1000;
  switch (D_00B00B48) {
  case 0: D_00B00900 = now; D_00B00B48 = 1; break;
  case 1: {
    int v = D_00B008DC * t / n;
    if (n <= t) { v = D_00B008DC; D_00B00B48 = 2; }
    SlgSetPlaneAlpha(1, D_00B008EC + v);
    SlgShowPlane(1, 1);
    break;
  }
  case 2: D_00B00B48 = result; result = 1; break;
  }
  return result;
}

/* From 0 up to 256 over n frames. */
int func_004D16D0(int n)
{
  int GetGameTime(...); int SlgSetPlaneAlpha(...); int SlgShowPlane(...);
  int result = 0;
  int now = GetGameTime();
  int t = now >= D_00B00904 ? now - D_00B00904 : now - D_00B00904;
  t = t * 60 / 1000;
  switch (D_00B00B4C) {
  case 0: D_00B00904 = now; D_00B008D8 = 256; D_00B00AB0 = result; D_00B00B4C = 1; break;
  case 1: {
    int v = D_00B008D8 * t / n;
    if (n <= t) { v = 256; D_00B00AB0 = result; D_00B00B4C = 2; }
    SlgSetPlaneAlpha(1, D_00B00AB0 + v);
    SlgShowPlane(1, 1);
    break;
  }
  case 2: D_00B00B4C = result; result = 1; break;
  }
  return result;
}
#pragma optimize("s", off)
#pragma optimize("s", on)
#pragma optimize("s", off)
void EventSetPlanePos(int a, int b)
{
  int SlgSetPlanePos(...);
  SlgSetPlanePos(1, a, b);
}

void EventGetPlanePos(int a, int b)
{
  int SlgGetPlanePos(...);
  SlgGetPlanePos(1, a, b);
}

void DelayCallTask(SlgTask* task);
/* Calls proc on the frame after the next ("Slg::delaySprSetTask"). */
void EventDelayCall(void (*proc)())
{
  extern int g_slgTaskOwner;
  int SlgStartTask(...);
  g_delayCallProc = proc;
  SlgStartTask(g_slgTaskOwner, (int)DelayCallTask, (int)"Slg::delaySprSetTask");
}

void DelayCallTask(SlgTask* task)
{
  int SlgEndTask(...);
  switch (task->state) {
  case 0: task->state = 1; break;
  case 1: g_delayCallProc(); task->state = 2; break;
  case 2: SlgEndTask(task); break;
  }
}


SlgTask* StartFixTask(int owner, void (*proc)(SlgTask*))
{
  int SlgStartDataTask(...);
  char buf[256];
  wsprintfA(buf, "Slg::FixTask:Count%d", g_fixTaskSerial++);
  SlgTask* task = (SlgTask*)SlgStartDataTask(proc, sizeof(FixData), buf);
  g_fixTasks[g_fixTaskCount] = task;
  return task;
}

/* A list of fix sprites, a type of 32 last. */
void AddFixSprites(const FixSpriteEntry* p)
{
  void AddFixSprite(int, int, int, int);
  while ((short)p->type != 32) {
    AddFixSprite((int)(short)p->type, p->sprites, (int)p->x << 16, (int)p->y << 16);
    p++;
  }
}

#pragma optimize("", off)   /* PORT: its callers use what it leaves in eax (tools/void_check.py) */
void AddFixSprite(int type, int sprites, int x, int y)
{
  void FixSpriteTask(SlgTask* task);
  AddFixTask(type, sprites, FixSpriteTask, x, y);
}
#pragma optimize("", on)

FixData* GetFixData(SlgTask* task)
{
  return (FixData*)task->data[0];
}

/* The position; a negative x or y flips the sprite (draw modes 0x6000, 0x4000). */
void SetFixPosition(SlgTask* task, int x, int y)
{
  FixData* fix = GetFixData(task);
  if (x < 0) {
    fix->sprite->field_1E = 0x6000;
    x = -x;
  } else {
    fix->sprite->field_1E = 0x2000;
  }
  fix->x = x;
  if (y < 0) {
    y = -y;
    fix->sprite->field_1E = 0x4000;
  }
  fix->y = y;
}

/* Puts the sprite where its position is on the screen (SlgAddCellHeight, 24 pixels up), its offset by its flip. */
void UpdateFixSprite(FixData* fix)
{
  int SlgAddCellHeight(...), SlgSetAnimeDepth(...), SlgSetAnimeHandleDepth(...);
  MapPoint pos;
  int xy[2];
  SlgAddCellHeight(&pos, (int)(short)(fix->x >> 16), (int)(short)(fix->y >> 16));
  xy[0] = (int)pos.x << 16;
  xy[1] = ((int)pos.y - 24) << 16;
  SlgSetAnimeDepth(fix->sprite, xy);
  SlgAnime* sprite = fix->sprite;
  if (sprite->field_1E == 0x6000) sprite->depth = 0x10b;
  else if (sprite->field_1E == 0x4000) sprite->depth = (short)0xfbb5;
  SlgSetAnimeHandleDepth(fix->sprite->handle, (int)fix->sprite->depth);
}

/* A fix task (one of 64) of the type's sprite set at x, y (16.16; negative: flipped), run by proc. */
SlgTask* AddFixTask(int type, int sprites, void (*proc)(SlgTask*), int x, int y)
{
  int DebugTrace0(...);
  extern int g_slgMainState;
  SlgTask* InitFixTask(int type, int sprites, SlgTask* task);
  if (g_fixTaskCount == 64) {
    DebugTrace0("Fix Task too many!\\n");
    return 0;
  }
  SlgTask* task = StartFixTask(g_slgMainState, proc);
  InitFixTask(type, sprites, task);
  SetFixPosition(task, x, y);
  return task;
}

SlgTask* InitFixTask(int type, int sprites, SlgTask* task)
{
  int SlgNewAnime(...), SlgLoadNpcImages(...), DebugTrace1(...);
  char tmp[12];
  int n = 0;
  task->state = 0;
  if (type >= 16) n = type / 16;
  int sprite = SlgNewAnime(n, 0, tmp);
  FixData* fix = GetFixData(task);
  fix->sprite = (SlgAnime*)sprite;
  int v = SlgLoadNpcImages(sprites);
  fix->sprites = v;
  if (!v) DebugTrace1(D_005492C4, sprites - 80);
  ++g_fixTaskCount;
  return task;
}

void RemoveFixTask(SlgTask* task)
{
  int StopAnime(...), SlgReleaseNpcImages(...), SlgEndDataTask(...);
  int i;
  for (i = 0; i < g_fixTaskCount; i++) {
    SlgTask* t = g_fixTasks[i];
    if (task == t) {
      StopAnime(&((FixData*)t->data[0])->sprite->handle);
      SlgReleaseNpcImages(&((FixData*)t->data[0])->sprites);
      SlgEndDataTask(t);
      int n = g_fixTaskCount - 1;
      for (; i < n; ++i) g_fixTasks[i] = g_fixTasks[i + 1];
      g_fixTaskCount = n;
      g_fixTasks[n] = 0;
      return;
    }
  }
}

void GetFixScreenOffset(int* out, FixData* fix);
int UpdateFixShown(SlgTask* task);
/* A fix sprite's task: its anime started once (SlgPlayAnime), then put where it is every frame. */
void FixSpriteTask(SlgTask* task)
{
  int SlgPlayAnime(...), SlgMoveAnime(...);
  int tmp[2];
  if (UpdateFixShown(task)) {
    FixData* fix = GetFixData(task);
    switch (task->state) {
    case 0:
      task->state = 1;
      SlgPlayAnime(fix->sprites, fix->sprite->bank, fix->sprite, 4);
    case 1:
      UpdateFixSprite(fix);
      GetFixScreenOffset(tmp, fix);
      SlgMoveAnime(fix->sprite->handle, tmp);
    }
  }
}

void GetFixScreenOffset(int* out, FixData* fix)
{
  int GetScreenOffset(...);
  GetScreenOffset(out, fix);
  out[0] = out[0] + g_slgState.mapData->scrOffsetX * -0x10000;
  out[1] = out[1] + g_slgState.mapData->scrOffsetY * -0x10000;
}

/* The view's rectangle (16.16) grown by margin's x, y on each side. */
void GetViewRect(int* out, int* margin)
{
  out[0] = g_slgState.scrollX * 65536 - margin[0];
  out[1] = g_slgState.scrollY * 65536 - margin[1];
  out[2] = (g_slgState.scrollX + 640) * 65536 + margin[0];
  out[3] = (g_slgState.scrollY + 480) * 65536 + margin[1];
}

/* One of the fix tasks AddFixTasks starts (20 bytes; a type of 32 ends the list). */
struct FixTaskEntry {
    int type;                   /* +0x00 */
    int sprites;                /* +0x04 the sprite set */
    void (*proc)(SlgTask*);     /* +0x08 */
    int x, y;                   /* +0x0C in pixels */
};

/* A list of fix tasks, a type of 32 last. */
void AddFixTasks(const FixTaskEntry* p)
{
  while (p->type != 32) {
    AddFixTask(p->type, p->sprites, p->proc, p->x << 16, p->y << 16);
    p++;
  }
}

/* The fix sprites are hidden while the stage is being changed (g_slgFlags 0x20); 1 if shown. */
int UpdateFixShown(SlgTask* task)
{
  int SlgShowAnime(...);
  int GetSystemData(...);
  int SlgHideAnime(...);
  FixData* fix;
  if ((g_slgFlags & 0x20) == 0) {
    fix = (FixData*)task->data[0];
    if (fix->shown == 0) SlgShowAnime(fix->sprite->handle);
    ((FixData*)task->data[0])->shown = 1;
    GetSystemData();
    return 1;
  }
  fix = (FixData*)task->data[0];
  if (fix->shown == 1) SlgHideAnime(fix->sprite->handle);
  ((FixData*)task->data[0])->shown = 0;
  return 0;
}

/* The position from the view's centre (320, 240). */
void GetScreenOffset(int* out, int* pos)
{
  out[0] = pos[0] - (((int)g_slgState.scrollX + 0x140) * 0x10000);
  out[1] = pos[1] - (((int)g_slgState.scrollY + 0xf0) * 0x10000);
}

void SetFixTasksAlpha(int alpha)
{
  int SlgSetAnimeAlpha(...), SlgHideAnime(...), SlgShowAnime(...);
  for (int i = 0; i < g_fixTaskCount; i++) {
    SlgTask* task = g_fixTasks[i];
    if (task) {
      SlgSetAnimeAlpha(((FixData*)task->data[0])->sprite, alpha);
      if (!UpdateFixShown(task)) SlgHideAnime(((FixData*)task->data[0])->sprite->handle);
      else SlgShowAnime(((FixData*)task->data[0])->sprite->handle);
    }
  }
}

void ResetFixTasks(void)
{
  g_fixTaskCount = 0;
  memset(g_fixTasks, 0, 0x100);
}

void RemoveAllFixTasks(void)
{
  while (g_fixTasks[0] != 0)
    RemoveFixTask(g_fixTasks[0]);
  g_fixTaskCount = 0;
}
