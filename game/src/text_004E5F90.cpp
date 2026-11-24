/* 9 functions from 0x004E5F90 to 0x004E86B0: map 24's battle scene (SAKURA2/MAP/MAP24; its scenes EVS24nnn) (g_map24Events; StartMap24Events starts them,
   Map24AddFixSprites is its callback), its script functions first. One original object: its data is its C's. */
#include "common.h"
#include "scene.h"
#include "event.h"
#include "slg.h"

void func_005193A0();
void func_00519480();
void func_00519500();
void func_00519590();
void RunMap24Unit50(SlgActor* actor, SlgPoint* pos);
void RunMap24Unit51(SlgActor* actor, SlgPoint* pos);
void RunMap24Unit52(SlgActor* actor, SlgPoint* pos);
void Map24Event105(void);
void Map24Event106(void);
void Map24Event110(void);
void Map24Event111(void);
extern char D_0054BF90[], D_0054BF9C[];   /* the conditions of text_004E3DD0 */

/* A fix sprite of the map's (AddFixSprites' list, a type of 32 last): its type, its sprite set, where (pixels). */
struct Map24FixSprite { int type; int sprites; short x; short y; };
/* Where the seven units start, by the character func_00519870 gives (the first index) and the unit (the second):
   five (x, y) pairs, one per battle; map 24 reads pair 2 (map 18's copy, D_0054D5EC, pair 1). The same table is in
   maps 24-26 (map 23's differs a little). */
short D_0054BFB8[7][7][10] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 596, 348, 192, 296, 192, 320, 192, 348, 548, 144,
    696, 328, 140, 348, 148, 348, 192, 320, 508, 148, 648, 300, 100, 344, 0, 0,
    0, 0, 0, 0, 678, 348, 240, 304, 240, 328, 240, 328, 0, 0, 600, 296,
    148, 324, 192, 348, 148, 348, 556, 168, 676, 288, 192, 324, 140, 372, 0, 0,
    0, 0, 724, 312, 0, 0, 0, 0, 0, 0, 0, 0, 596, 348, 192, 296,
    192, 320, 192, 348, 548, 144, 696, 328, 100, 344, 0, 0, 0, 0, 0, 0,
    648, 300, 140, 348, 148, 348, 192, 320, 508, 148, 678, 348, 240, 304, 240, 328,
    240, 328, 0, 0, 600, 296, 148, 324, 192, 348, 148, 348, 556, 168, 676, 288,
    192, 324, 140, 372, 0, 0, 0, 0, 724, 312, 0, 0, 0, 0, 0, 0,
    0, 0, 596, 348, 192, 296, 192, 320, 192, 348, 548, 144, 696, 328, 140, 348,
    148, 348, 240, 328, 0, 0, 648, 300, 100, 344, 0, 0, 0, 0, 0, 0,
    678, 348, 240, 304, 240, 328, 192, 320, 508, 148, 600, 296, 148, 324, 192, 348,
    148, 348, 556, 168, 676, 288, 192, 324, 140, 372, 0, 0, 0, 0, 724, 312,
    0, 0, 0, 0, 0, 0, 0, 0, 596, 348, 192, 296, 192, 320, 192, 348,
    548, 144, 696, 328, 140, 348, 148, 348, 192, 320, 556, 168, 648, 300, 100, 344,
    0, 0, 0, 0, 0, 0, 678, 348, 240, 304, 240, 328, 240, 328, 0, 0,
    600, 296, 148, 324, 192, 348, 148, 348, 508, 148, 676, 288, 192, 324, 140, 372,
    0, 0, 0, 0, 724, 312, 0, 0, 0, 0, 0, 0, 0, 0, 596, 348,
    192, 296, 192, 320, 192, 348, 548, 144, 696, 328, 140, 348, 140, 372, 0, 0,
    0, 0, 648, 300, 100, 344, 0, 0, 0, 0, 0, 0, 678, 348, 240, 304,
    240, 328, 240, 328, 0, 0, 600, 296, 148, 324, 192, 348, 148, 348, 556, 168,
    676, 288, 192, 324, 148, 348, 192, 320, 508, 148, 724, 312, 0, 0, 0, 0,
    0, 0, 0, 0, 596, 348, 192, 296, 192, 320, 192, 348, 548, 144, 724, 312,
    0, 0, 0, 0, 0, 0, 0, 0, 648, 300, 100, 344, 0, 0, 0, 0,
    0, 0, 678, 348, 240, 304, 240, 328, 240, 328, 0, 0, 600, 296, 148, 324,
    192, 348, 148, 348, 556, 168, 676, 288, 192, 324, 140, 372, 0, 0, 0, 0,
    696, 328, 140, 348, 148, 348, 192, 320, 508, 148,
};
EventLine D_0054C38C[2] = {
    {15, 10000}, {-1, 0},
};
short D_0054C394[84] = {
    -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 14, 3224, 212, 3225,
    158, 3226, 113, 3227, 32, 3228, -1, 0, 14, 3224, 212, 3225, 158, 3226, 113, 3227,
    -1, 0, 0, 0, 14, 3224, 212, 3225, 158, 3226, 113, 3227, 32, 3228, -1, 0,
    14, 3224, 212, 3225, 158, 3226, 113, 3227, 32, 3228, -1, 0, 14, 3224, 212, 3225,
    158, 3226, 113, 3227, 32, 3228, -1, 0, 14, 3224, 212, 3225, 158, 3226, 113, 3227,
    140, 3230, -1, 0,
};
EventLine D_0054C43C[3] = {
    {113, 40100}, {14, 40200}, {-1, 0},
};
EventLine D_0054C448[2] = {
    {15, 10001}, {-1, 0},
};
EventLine D_0054C450[6] = {
    {14, 3208}, {158, 3209}, {113, 3210}, {212, 3211}, {77, 3229}, {-1, 0},
};
EventLine D_0054C468[3] = {
    {113, 40100}, {11, 40200}, {-1, 0},
};
EventLine D_0054C474[9] = {
    {11, 10005}, {209, 10010}, {210, 10020}, {210, 10030}, {11, 10040}, {210, 10050}, {11, 10060}, {210, 10070},
    {-1, 0},
};
EventLine D_0054C498[2] = {
    {209, 10080}, {-1, 0},
};
short D_0054C4A0[70] = {
    -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 213, -25536, 213, 10090, 212, 10100,
    211, 10130, -1, 0, 213, -25536, 213, 10090, 212, 10120, 211, 10130, -1, 0, 213, -25536,
    213, 10090, 212, 10100, 211, 10130, -1, 0, 213, -25536, 213, 10090, 212, 10100, 211, 10130,
    -1, 0, 213, -25536, 213, 10090, 212, 10100, 211, 10130, -1, 0, 213, -25536, 213, 10090,
    212, 10110, 211, 10130, -1, 0,
};
EventLine D_0054C52C[2] = {
    {213, 10140}, {-1, 0},
};
EventLine D_0054C534[2] = {
    {213, 10150}, {-1, 0},
};
EventLine D_0054C53C[2] = {
    {212, 10160}, {-1, 0},
};
EventLine D_0054C544[2] = {
    {216, 3231}, {-1, 0},
};
EventLine D_0054C54C[6] = {
    {216, 3232}, {216, 3233}, {216, 3000}, {211, 3234}, {211, 3235}, {-1, 0},
};
short g_map24Event110Steps[7][2] = {   /* Map24Event110's: how many cells (48, -24 pixels each) each unit walks up and right from its start (and 0) */
    12, 0, 12, 0, 12, 0, 11, 0, 15, 0, 8, 0, 12, 0,
};
EventLine D_0054C580[6] = {
    {11, 20000}, {29, 20010}, {30, 20020}, {11, 20030}, {30, 20040}, {-1, 0},
};
EventLine D_0054C598[2] = {
    {29, 20050}, {-1, 0},
};
EventLine D_0054C5A0[5] = {
    {33, 40001}, {33, 20060}, {32, 20070}, {31, 20080}, {-1, 0},
};
EventLine D_0054C5B4[2] = {
    {33, 20090}, {-1, 0},
};
EventLine D_0054C5BC[2] = {
    {33, 20100}, {-1, 0},
};
EventLine D_0054C5C4[2] = {
    {32, 3197}, {-1, 0},
};
EventLine D_0054C5CC[2] = {
    {36, 3236}, {-1, 0},
};
EventLine D_0054C5D4[3] = {
    {36, 3237}, {36, 3005}, {-1, 0},
};
EventLine D_0054C5E0[2] = {
    {31, 3200}, {-1, 0},
};
short g_map24Event111Steps[7][2] = {   /* Map24Event111's */
    12, 0, 8, 0, 12, 0, 11, 0, 15, 0, 12, 0, 12, 0,
};
void (*g_map24UnitProcs[9])() = {
    (void (*)())RunMap24Unit50,
    (void (*)())RunMap24Unit51,
    (void (*)())RunMap24Unit52,
    (void (*)())func_00519500,
    (void (*)())func_00519480,
    (void (*)())func_005193A0,
    (void (*)())func_00519500,
    (void (*)())func_00519590,
    (void (*)())func_005193A0,
};
Map24FixSprite g_map24FixSprites[23] = {
    {3, 89, 22, 650},
    {3, 89, 118, 656},
    {3, 89, 132, 978},
    {3, 89, 190, 406},
    {3, 89, 304, 502},
    {3, 89, 382, 438},
    {3, 89, 482, 264},
    {3, 89, 594, 360},
    {3, 89, 532, 890},
    {3, 89, 734, 700},
    {3, 89, 972, 752},
    {3, 89, 1232, 626},
    {3, 89, 772, 122},
    {3, 89, 886, 214},
    {3, 89, 978, 234},
    {3, 89, 1170, 72},
    {3, 89, 1276, 92},
    {3, 89, 960, 508},
    {3, 89, 1042, 494},
    {3, 89, 1092, 464},
    {3, 89, 1148, 428},
    {3, 89, 1246, 356},
    {32, 0, 0, 0},
};
/* (the conditions are char arrays: see text_004E1350) */
char D_0054C73C[] = "FAD(83)=2;";
char D_0054C748[] = "FAD(83)!=2;";
const EventEntry g_map24Events[5] = {
    {24105, 0x8000, "", D_0054C748, {105, 0}, "", {105, 0}, {0, 0}, Map24Event105},
    {24106, 0x8000, "", D_0054C73C, {106, 0}, "", {106, 0}, {0, 0}, Map24Event106},
    {24110, 0x8000, "", D_0054BF9C, {110, 0}, "", {110, 0}, {0, 0}, Map24Event110},
    {24111, 0x8000, "", D_0054BF90, {111, 0}, "", {111, 0}, {0, 0}, Map24Event111},
    {0, 0, 0, 0, {0, 0}, 0, {0, 0}, {0, 0}, 0},
};

SlgActor* g_map24Event110Attacker = 0;   /* Map24Event110's attacker (and g_map24Event110Target its target) */
int D_00B024C4 = 0;
int g_map24Unit51ScaleFromX = 0;   /* RunMap24Unit51's scale (x, y, 16.16) when it started */
int g_map24Unit51ScaleFromY = 0;
SlgActor* g_map24Event111Attacker = 0;   /* Map24Event111's attacker (and g_map24Event111Target its target) */
EventWalk* g_map24Event110Walks[5] = {0};   /* Map24Event110's walks, by unit (with D_00B024E8, unit 5's, and D_00B024EC) */
EventWalk* D_00B024E8 = 0;
EventWalk* D_00B024EC = 0;   /* (nothing refers to it by its address) */
int D_00B024F0 = 0;
int D_00B024F4 = 0;
int g_map24Unit51ScaleX = 0;   /* RunMap24Unit51's scale (x, y, 16.16: SlgScaleAnime reads both) */
int g_map24Unit51ScaleY = 0;
SlgActor* g_map24Event106Units[7] = {0};   /* Map24Event106's units 0-6 */
short g_map24Event110Dests[7][2] = {0};   /* Map24Event110's targets (x, y in pixels), by unit */
int g_map24Unit50ScaleFromX = 0;   /* RunMap24Unit50's scale (x, y) when it started */
int g_map24Unit50ScaleFromY = 0;
EventWalk* D_00B02540 = 0;
EventWalk* g_map24Event111Walks[1] = {0};   /* Map24Event111's walks, by unit (with D_00B02548, unit 1's, and D_00B0254C) */
EventWalk* D_00B02548 = 0;
EventWalk* D_00B0254C[5] = {0};   /* (nothing refers to it by its address) */
short g_map24Event110InPlay[8] = {0};   /* Map24Event110's units in play, -1 last */
SlgActor* g_map24Event111Units[1] = {0};   /* Map24Event111's units 0-6 (with D_00B02574, unit 1, and D_00B02578) */
SlgActor* D_00B02574 = 0;
SlgActor* D_00B02578[5] = {0};   /* (nothing refers to it by its address) */
SlgActor* g_map24Event105Units[7] = {0};   /* Map24Event105's units 0-6 */
SlgActor* g_map24Event110Units[5] = {0};   /* Map24Event110's units 0-6 (with D_00B025BC, unit 5, and D_00B025C0) */
SlgActor* D_00B025BC = 0;
SlgActor* D_00B025C0 = 0;   /* (nothing refers to it by its address) */
short g_map24Event111Delay = 0;   /* Map24Event111's: the frames unit 1 waits */
EventWalk* D_00B025C8 = 0;
int D_00B025CC = 0;   /* (nothing refers to it by its address) */
int g_map24Unit50ScaleX = 0;   /* RunMap24Unit50's scale (x, y, 16.16: SlgScaleAnime reads both) */
int g_map24Unit50ScaleY = 0;
int D_00B025D8 = 0;
int D_00B025DC = 0;
int g_map24Event111Walking[7] = {0};   /* Map24Event111's: 1 while the unit walks */
short g_map24Event110Delay = 0;   /* Map24Event110's: the frames unit 5 waits before it walks */
int g_map24Event110Walking[7] = {0};   /* Map24Event110's: 1 while the unit walks */
int D_00B0261C = 0;
SlgActor* g_map24Event111Target = 0;
short g_map24Event111Dests[7][2] = {0};   /* Map24Event111's targets, by unit */
int D_00B02640 = 0;
int D_00B02644 = 0;
short g_map24Event111InPlay[8] = {0};   /* Map24Event111's units in play, -1 last */
short g_map24Event105InPlay[8] = {0};   /* Map24Event105's units in play, -1 last */
short g_map24Event106InPlay[8] = {0};   /* Map24Event106's units in play, -1 last */
SlgActor* g_map24Event110Target = 0;
int D_00B0267C[3] = {0};   /* (nothing refers to it by its address) */

/* The functions the scene calls that event.h and slg.h don't declare (or declare otherwise), as it calls them. */
int EventMessages(short* list);   /* (its lists are kept as shorts, face and message pairs: an overload of event.h's, one address) */
int SlgSetAnimeBank(SlgAnime* anime, int bank);
int SlgSetAnimePos(SlgAnime* anime, SlgPoint* pos);
int SlgMoveAnime(int handle, SlgPoint* pos);
int SlgScaleAnime(int handle, int* scale);
int SlgRestartActorAnime(SlgActor* actor, int);
int StopAnime(int* handle);
short func_00519870();
int func_004CF4B0(SlgActor* actor);
int func_004CE9F0(int);
int EventPlaceUnits(int);
void SlgSnapToCellHeight(short* out, int x, int y);
void SlgTurnActor(SlgActor* actor, int facing);
void SlgSetActorState(SlgActor* actor, int state);
int SlgPlaySe(int);
int SlgPlaySe400(short n);
int SlgPlayBgm(int);
int SlgIsSeStopped();        /* (void in its file: the scenes read the result, 1 once the sound is over) */
int EventFadeOutToBlack();
int EventFadeInFromBlack();
int EventFadeOutToWhite();
int EventFadeInFromWhite();
void SlgEventDone();
void SceneStartAttack(SlgActor* actor, SlgActor* target, int kind);
void ScenePlayAttack(SlgActor* actor, SlgActor* target);
void SceneEndAttack(SlgActor* actor, SlgActor* target);
void SlgFadeToWhite(int frames);
void SlgFadeFromWhite(int frames);
void SlgHideActors();
int SlgChangeStage(int);
void EventDelayCall(void (*proc)());
int AddFixSprites(void* spots);
void Map24AddFixSprites(void);

/* Unit 0x50's proc: its animation (its depth 4 more), growing from 1/64 of its size to its whole size (1/64 more a frame). */
void RunMap24Unit50(SlgActor* actor, SlgPoint* pos)
{

switch(actor->state){
case 0:
SlgSetAnimeBank(actor->anime,0);
actor->anime->flags=0;
actor->anime->depth+=4;
g_map24Unit50ScaleX=1024;g_map24Unit50ScaleY=1024;
actor->state=1;SlgRestartActorAnime(actor,4);
SlgScaleAnime(actor->anime->handle,&g_map24Unit50ScaleX);
g_map24Unit50ScaleFromX=g_map24Unit50ScaleX;g_map24Unit50ScaleFromY=g_map24Unit50ScaleY;
actor->anime->userStartTime=actor->anime->userNow;
actor->anime->userFrames=0;
case 1:
SlgMoveAnime(actor->anime->handle,pos);
SlgScaleAnime(actor->anime->handle,&g_map24Unit50ScaleX);
if(g_map24Unit50ScaleX<65536){
g_map24Unit50ScaleX=(actor->anime->userFrames*65536)/64+g_map24Unit50ScaleFromX;
g_map24Unit50ScaleY=(actor->anime->userFrames*65536)/64+g_map24Unit50ScaleFromY;
}break;
case 2:StopAnime(&actor->anime->handle);break;
}
}

/* Unit 0x51's proc: its animation growing from 1/64 of its size, its height first, then its width. */
void RunMap24Unit51(SlgActor* actor, SlgPoint* pos)
{

switch(actor->state){
case 0:
SlgSetAnimeBank(actor->anime,0);
actor->anime->flags=0;
g_map24Unit51ScaleX=1024;g_map24Unit51ScaleY=1024;
actor->state=1;SlgRestartActorAnime(actor,4);
SlgScaleAnime(actor->anime->handle,&g_map24Unit51ScaleX);
g_map24Unit51ScaleFromX=g_map24Unit51ScaleX;g_map24Unit51ScaleFromY=g_map24Unit51ScaleY;
actor->anime->userStartTime=actor->anime->userNow;
actor->anime->userFrames=0;
case 1:
SlgMoveAnime(actor->anime->handle,pos);
SlgScaleAnime(actor->anime->handle,&g_map24Unit51ScaleX);
if(g_map24Unit51ScaleY<65536){
g_map24Unit51ScaleY+=(actor->anime->userFrames*65536)/64+g_map24Unit51ScaleFromY;
if(g_map24Unit51ScaleY>=65536) actor->anime->userStartTime=actor->anime->userNow;
}else{
g_map24Unit51ScaleY=65536;
if(g_map24Unit51ScaleX<65536) g_map24Unit51ScaleX=(actor->anime->userFrames*65536)/64+g_map24Unit51ScaleFromX;
else g_map24Unit51ScaleX=65536;
}break;
case 2:StopAnime(&actor->anime->handle);break;
}
}

/* Unit 0x52's proc: its animations 0 to 4 in turn, its depth 4 less each time, as the event
   moves its state on (0, 2, 4, 6; from 3 to 4 by itself once its timer is 128: unclear); 9 stops it. */
void RunMap24Unit52(SlgActor* actor, SlgPoint* pos)
{
switch(actor->state) {
case 0: SlgSetAnimeBank(actor->anime,0); actor->anime->flags=0; actor->anime->depth-=4; actor->state=1; SlgRestartActorAnime(actor,4);
case 1:  SlgSetAnimePos(actor->anime,pos); SlgMoveAnime(actor->anime->handle,pos);
return;
case 2: SlgSetAnimeBank(actor->anime,1); actor->anime->flags=0; actor->anime->depth-=4; actor->state=3; SlgRestartActorAnime(actor,4);
case 3:  SlgSetAnimePos(actor->anime,pos); SlgMoveAnime(actor->anime->handle,pos);
return;
case 4: SlgSetAnimeBank(actor->anime,2); actor->anime->flags=0; actor->anime->depth-=4; actor->state=5; SlgRestartActorAnime(actor,4);
case 5: case 8: SlgSetAnimePos(actor->anime,pos); SlgMoveAnime(actor->anime->handle,pos);
return;
case 6: SlgSetAnimeBank(actor->anime,3); actor->anime->flags=1; actor->anime->depth-=4; actor->state=7; SlgRestartActorAnime(actor,4);
case 7:  SlgSetAnimePos(actor->anime,pos); SlgMoveAnime(actor->anime->handle,pos);
if(actor->anime->timer==128) {SlgSetAnimeBank(actor->anime,4); actor->anime->flags=0; actor->anime->depth-=4;actor->state=8;SlgRestartActorAnime(actor,4);}
return;
case 9:StopAnime(&actor->anime->handle);
}}

/* FAD(83)!=2: the Flower Division placed at their starts (pair 2 of D_0054BFB8, by the character func_00519870
   gives; unit 1 or 5 gets its attack animations), D_0054C38C's line, a background (300) and sound 2 over them, then
   the lines of the character (D_0054C394, 12 shorts each) and D_0054C43C's. */
void Map24Event105(void)
{
  short point[2];
  short i, n;
  switch (g_eventStep) {
  case 0:
  {
    short k;
    SlgActor** q;
    k = func_00519870();
    if (k == 5) func_004CF4B0(FindUnitActor(0, 1));
    else func_004CF4B0(FindUnitActor(0, 5));
    EventPlayMusic(0x1a);
    func_004CE9F0(0x4f100);
    short s = func_00519870();
    q = g_map24Event105Units;
    n = 0;
    for (i = 0; i <= 6; ++i, q++) {
      short *p = &D_0054BFB8[s][i][4];
      SlgSnapToCellHeight(point, p[0] << 1, p[1] << 1);
      *q = FindUnitActor(0, i);
      (*q)->x = point[0] << 16;
      (*q)->y = point[1] << 16;
      if ((*q)->x == 0) {
        EventDeleteActor(FindUnitActor(0, i));
        *q = 0;
      } else {
        SlgTurnActor(*q, 0);
        SlgSetActorState(*q, 0);
        g_map24Event105InPlay[n++] = i;
      }
    }
    g_map24Event105InPlay[n] = -1;
    g_eventStep = 1;
    return;
  }
  case 1:
    if (EventLoadAll("SEBE10.ALL") == 1) { g_eventStep = 2; return; }
    break;
  case 2:
    if (EventFadeInFromBlack() == 1) { g_eventStep = 3; return; }
    break;
  case 3:
    if (EventMessages(D_0054C38C) == 1) { g_eventStep = 4; return; }
    break;
  case 4:
    if (EventFadeOutToBlack() == 1) {
      EventLoadBgAt(0x12c, 0x140, 0xf0);
      EventSetBgAlpha(0x10100);
      g_eventStep = 5;
      return;
    }
    break;
  case 5:
    if (EventFadeInFromBlack() == 1) {
      SlgPlaySe(0x123);
      D_00B02644 = SlgPlaySe400(2);
      g_eventStep = 6;
      return;
    }
    break;
  case 6:
    if (EventFadeOutToWhite() == 1) { g_eventStep = 7; return; }
    break;
  case 7:
    D_00B025DC = SlgIsSeStopped();
    if (D_00B025DC == 1) {
      EventFreeBg();
      n = 0;
      if (g_map24Event105InPlay[0] != -1) {
        do {
          i = g_map24Event105InPlay[n];
          SlgTurnActor(g_map24Event105Units[i], 2);
          SlgSetActorState(g_map24Event105Units[i], 0);
          ++n;
        } while (g_map24Event105InPlay[n] != -1);
      }
      g_eventStep = 8;
      return;
    }
    break;
  case 8:
    if (EventFadeInFromWhite() == 1) { g_eventStep = 9; return; }
    break;
  case 9:
    if (EventWait(0x3c) == 1) { g_eventStep = 0xa; return; }
    break;
  case 10:
    if (EventMessages(&D_0054C394[func_00519870()*12]) == 1) { g_eventStep = 0xb; return; }
    break;
  case 11:
    if (EventWait(0xf0) == 1) { g_eventStep = 0xc; return; }
    break;
  case 12:
    if (EventMessages(D_0054C43C) == 1) {
      EventFadeOutMusic();
      g_eventStep = 0xd;
      return;
    }
    break;
  case 13:
    SlgEventDone();
    break;
  }
}

/* FAD(83)=2: the same with unit 5's attack animations, D_0054C448's line, then D_0054C450's and D_0054C468's. */
void Map24Event106(void)
{
  short pt[2];
  short n, i;
  switch (g_eventStep) {
  case 0:
  {
    SlgActor** q;
    func_004CF4B0(FindUnitActor(0, 5));
    EventPlayMusic(0x1a);
    func_004CE9F0(0x4f100);
    short s = func_00519870();
    q = g_map24Event106Units;
    n = 0;
    for (i = 0; i <= 6; ++i, q++) {
      short *p = &D_0054BFB8[s][i][4];
      SlgSnapToCellHeight(pt, p[0] * 2, p[1] * 2);
      *q = FindUnitActor(0, i);
      (*q)->x = pt[0] << 16;
      (*q)->y = pt[1] << 16;
      if ((*q)->x == 0) {
        EventDeleteActor(FindUnitActor(0, i));
        *q = 0;
      } else {
        SlgTurnActor(*q, 0);
        SlgSetActorState(*q, 0);
        g_map24Event106InPlay[n++] = i;
      }
    }
    g_map24Event106InPlay[n] = -1;
    g_eventStep = 1;
    return;
  }
  case 1:
    if (EventLoadAll("SEBE10.ALL") == 1) { g_eventStep = 2; return; }
    break;
  case 2:
    if (EventFadeInFromBlack() == 1) { g_eventStep = 3; return; }
    break;
  case 3:
    if (EventMessages(D_0054C448) == 1) { g_eventStep = 4; return; }
    break;
  case 4:
    if (EventFadeOutToBlack() == 1) {
      EventLoadBgAt(0x12c, 0x140, 0xf0);
      EventSetBgAlpha(0x10100);
      g_eventStep = 5;
      return;
    }
    break;
  case 5:
    if (EventFadeInFromBlack() == 1) {
      SlgPlaySe(0x123);
      D_00B0261C = SlgPlaySe400(2);
      g_eventStep = 6;
      return;
    }
    break;
  case 6:
    if (EventFadeOutToWhite() == 1) { g_eventStep = 7; return; }
    break;
  case 7:
    D_00B024C4 = SlgIsSeStopped();
    if (D_00B024C4 == 1) {
      EventFreeBg();
      i = 0;
      if (g_map24Event106InPlay[0] != -1) {
        int index;
        do {
          index = g_map24Event106InPlay[i]
;
          SlgTurnActor(g_map24Event106Units[index], 2);
          SlgSetActorState(g_map24Event106Units[index], 0);
          i++;
        } while (g_map24Event106InPlay[i]
 != -1);
      }
      g_eventStep = 8;
      return;
    }
    break;
  case 8:
    if (EventFadeInFromWhite() == 1) { g_eventStep = 9; return; }
    break;
  case 9:
    if (EventWait(0x3c) == 1) { g_eventStep = 0xa; return; }
    break;
  case 10:
    if (EventMessages(D_0054C450) == 1) { g_eventStep = 0xb; return; }
    break;
  case 11:
    if (EventWait(0xf0) == 1) { g_eventStep = 0xc; return; }
    break;
  case 12:
    if (EventMessages(D_0054C468) == 1) {
      EventFadeOutMusic();
      g_eventStep = 0xd;
      return;
    }
    break;
  case 13:
    SlgEventDone();
    break;
  }
}

/* EVS24110.BIN (FAD(83)!=6, map 25's condition string): the units walk in from below the map (g_map24Event110Steps: the cells
   each comes up), all but unit 5 turn, D_0054C474's lines, they walk on (192, -120 pixels), unit 5 last to
   (596, 540). The event units 0x50-0x52 appear (music 0x11), unit 5 attacks (kind 2, the view moved there), then
   the enemy units 0-2 attack unit 5 one by one (SceneStartAttack .. SceneEndAttack), and twice more 0 alone; units
   0x53-0x55 appear, a picture (241), and the stage changes (24). */
void Map24Event110(void)
{
  /* (the game's C declared it with short parameters: they decide the pushes) */
  int EventWalkUnit(EventWalk* walk, int side, short unit, short x, short y, int speed);
  short pt[2];
  short n, j;
  int k;
  EventWalk** r;
  switch (g_eventStep) {
  case 0:
  {
    SlgActor** q;
    func_004CE9F0(0x4f100);
    short s = func_00519870();
    q = g_map24Event110Units;
    n = 0;
    for (j = 0; j <= 6; ++j, q++) {
      if (D_0054BFB8[s][j][4] == 0) {
        *q = 0;
      } else {
        *q = FindUnitActor(0, j);
        g_map24Event110InPlay[n++] = j;
      }
    }
    g_map24Event110InPlay[n]
 = -1;
    r = g_map24Event110Walks;
    k = 7;
    do {
      *r = NewEventWalk();
      r++;
    } while (--k);
    D_00B02540 = NewEventWalk();
    g_eventStep = 1;
    return;
  }
  case 1:
    if (EventLoadBin("EVS24110.BIN", 0x60c0000) == 1) {
      short s = func_00519870();
      short i = 0;
      short v = g_map24Event110InPlay[0];
      short x, y;
      while (v != -1) {
        x = (D_0054BFB8[s][v][4] + g_map24Event110Steps[v][0] * 24) * 2;
        y = (D_0054BFB8[s][v][5] - g_map24Event110Steps[v][0] * 12) * 2;
        g_map24Event110Dests[v][0] = x;
        g_map24Event110Dests[v][1] = y;
        g_map24Event110Walking[v] = 1;
        i++;
        v = g_map24Event110InPlay[i];
      }
      g_map24Event110Delay = 0x80;
      g_eventStep = 2;
      return;
    }
    break;
  case 2:
  {
    short i, v, cnt;
    if (D_00B025BC->x >= 0x1a00000) EventScrollTo(0x1880000, 0x1200000, 0x40000);
    if (EventWait(g_map24Event110Delay)) g_map24Event110Delay = 0;
    v = g_map24Event110InPlay[0];
    cnt = 0;
    i = 0;
    if (v == -1) break;
    do {
      if (g_map24Event110Walking[v] == 1) {
        if (v != 5 || g_map24Event110Delay == 0) {
          SlgSnapToCellHeight(pt, g_map24Event110Dests[v][0], g_map24Event110Dests[v][1]);
          if (EventWalkUnit(g_map24Event110Walks[v], 0, v, pt[0], pt[1]
, 0) == 1) g_map24Event110Walking[v] = 0;
        }
      } else {
        cnt++;
      }
      i++;
      v = g_map24Event110InPlay[i];
    } while (v != -1);
    if (cnt == 5) {
      i = 0;
      v = g_map24Event110InPlay[0];
      while (v != -1) {
        if (v != 5) {
          SlgTurnActor(g_map24Event110Units[v], 2);
          SlgSetActorState(g_map24Event110Units[v], 0);
        }
        i++;
        v = g_map24Event110InPlay[i];
      }
      g_eventStep = 3;
      return;
    }
    break;
  }
  case 3:
    if (EventMessages(D_0054C474) == 1) {
      short i = 0;
      short v = g_map24Event110InPlay[0];
      while (v != -1) {
        if (v != 5) {
          SlgActor* p = g_map24Event110Units[v];
          g_map24Event110Dests[v][0] = (short)(p->x >> 16) + 0xc0;
          g_map24Event110Dests[v][1] = (short)(p->y >> 16) - 0x78;
          g_map24Event110Walking[v] = 1;
        }
        i++;
        v = g_map24Event110InPlay[i];
      }
      g_eventStep = 4;
      return;
    }
    break;
  case 4:
  {
    short i, v, cnt;
    v = g_map24Event110InPlay[0];
    i = 0;
    cnt = 0;
    if (v == -1) break;
    do {
      if (v != 5) {
        if (g_map24Event110Walking[v] == 1) {
          SlgSnapToCellHeight(pt, g_map24Event110Dests[v][0], g_map24Event110Dests[v][1]);
          if (EventWalkUnit(g_map24Event110Walks[v], 0, v, pt[0], pt[1]
, 0) == 1) g_map24Event110Walking[v] = 0;
        } else {
          cnt++;
        }
      }
      i++;
      v = g_map24Event110InPlay[i];
    } while (v != -1);
    if (cnt == 4) {
      g_eventStep = 5;
      return;
    }
    break;
  }
  case 5:
    SlgSnapToCellHeight(pt, 0x254, 0x21c);
    if (EventWalkUnit(D_00B024E8, 0, 5, pt[0], pt[1]
, 0) == 1) {
      SlgTurnActor(D_00B025BC, 0);
      SlgSetActorState(D_00B025BC, 0);
      g_eventStep = 6;
      return;
    }
    break;
  case 6:
    if (EventMessages(D_0054C498) == 1) {
      EventAddActors(0x50);
      SlgPlayBgm(0x11);
      SlgPlaySe(0x129);
      g_eventStep = 7;
      return;
    }
    break;
  case 7:
    if (EventWait(0x50) == 1) { EventAddActors(0x51); g_eventStep = 8; return; }
    break;
  case 8:
    if (EventWait(0xa0) == 1) { EventAddActors(0x52); g_eventStep = 9; return; }
    break;
  case 9:
    if (EventWait(0x50) == 1) { FindEventActor(0x52)->state++; g_eventStep = 10; return; }
    break;
  case 10:
    if (EventMessages(&D_0054C4A0[func_00519870() * 10]) == 1) {
      FindEventActor(0x52)->state++;
      g_map24Event110Attacker = D_00B025BC;
      g_map24Event110Target = FindEventActor(0x52);
      g_map24Event110Attacker->unit.attackKind = ATTACK_CRITICAL;
      g_slgState.mapX = 0x2e4;
      g_slgState.mapY = 0x1d4;
      g_eventStep = 0xb;
      return;
    }
    break;
  case 11:
    if (func_004CF4B0(g_map24Event110Attacker) == 1) { g_eventStep = 0xc; return; }
    break;
  case 12:
    if (EventScrollTo(0x1140000, 0x12c0000, 0x100000) == 1) {
      SlgSetActorState(g_map24Event110Attacker, 5);
      g_eventStep = 0xd;
      return;
    }
    break;
  case 13:
    if (g_map24Event110Attacker->state == 0) { FindEventActor(0x52)->state++; g_eventStep = 0xe; return; }
    break;
  case 14:
    if (EventMessages(D_0054C52C) == 1) { g_eventStep = 0xf; return; }
    break;
  case 15:
    if (EventWait(0x1e) == 1) { SlgFadeToWhite(0); g_eventStep = 0x10; return; }
    break;
  case 16:
    if (EventWait(10) == 1) { EventPlaceUnits(0x11); func_004CF4B0(FindUnitActor(1, 0)); SlgPlaySe(0x123); SlgFadeFromWhite(0); g_eventStep = 0x11; return; }
    break;
  case 17:
    if (EventWait(0x32) == 1) { SlgFadeToWhite(0); g_eventStep = 0x12; return; }
    break;
  case 18:
    if (EventWait(10) == 1) { EventPlaceUnits(0x13); SlgFadeFromWhite(0); SlgPlaySe(0x123); g_eventStep = 0x13; return; }
    break;
  case 19:
    if (EventWait(0x32) == 1) { SlgFadeToWhite(0); g_eventStep = 0x14; return; }
    break;
  case 20:
    if (EventWait(10) == 1) { EventPlaceUnits(0x12); SlgFadeFromWhite(0); SlgPlaySe(0x123); g_eventStep = 0x15; return; }
    break;
  case 21:
    if (EventWait(0x32) == 1) { g_eventStep = 0x16; return; }
    break;
  case 22:
    if (EventMessages(D_0054C534) == 1) {
      g_map24Event110Attacker = FindUnitActor(1, 0);
      g_map24Event110Target = D_00B025BC;
      SceneStartAttack(g_map24Event110Attacker, D_00B025BC, ATTACK_NORMAL);
      g_eventStep = 0x17;
      return;
    }
    break;
  case 23:
    if (func_004CF4B0(g_map24Event110Attacker) == 1) { ScenePlayAttack(g_map24Event110Attacker, g_map24Event110Target); g_eventStep = 0x18; return; }
    break;
  case 24:
    if (g_map24Event110Attacker->state == 0) {
      SceneEndAttack(g_map24Event110Attacker, g_map24Event110Target);
      g_map24Event110Attacker = FindUnitActor(1, 1);
      g_map24Event110Target = D_00B025BC;
      SceneStartAttack(g_map24Event110Attacker, D_00B025BC, ATTACK_NORMAL);
      g_eventStep = 0x19;
      return;
    }
    break;
  case 25:
    if (func_004CF4B0(g_map24Event110Attacker) == 1) { ScenePlayAttack(g_map24Event110Attacker, g_map24Event110Target); g_eventStep = 0x1a; return; }
    break;
  case 26:
    if (g_map24Event110Attacker->state == 0) {
      SceneEndAttack(g_map24Event110Attacker, g_map24Event110Target);
      g_map24Event110Attacker = FindUnitActor(1, 2);
      g_map24Event110Target = D_00B025BC;
      SceneStartAttack(g_map24Event110Attacker, D_00B025BC, ATTACK_NORMAL);
      g_eventStep = 0x1b;
      return;
    }
    break;
  case 27:
    if (func_004CF4B0(g_map24Event110Attacker) == 1) { ScenePlayAttack(g_map24Event110Attacker, g_map24Event110Target); g_eventStep = 0x1c; return; }
    break;
  case 28:
    if (g_map24Event110Attacker->state == 0) { SceneEndAttack(g_map24Event110Attacker, g_map24Event110Target); g_eventStep = 0x1d; return; }
    break;
  case 29:
    if (EventMessages(D_0054C53C) == 1) {
      g_map24Event110Attacker = FindUnitActor(1, 0);
      g_map24Event110Target = D_00B025BC;
      SceneStartAttack(g_map24Event110Attacker, D_00B025BC, ATTACK_CRITICAL);
      g_eventStep = 0x1e;
      return;
    }
    break;
  case 30:
    if (func_004CF4B0(g_map24Event110Attacker) == 1) { ScenePlayAttack(g_map24Event110Attacker, g_map24Event110Target); g_eventStep = 0x1f; return; }
    break;
  case 31:
    if (g_map24Event110Attacker->state == 0) { SceneEndAttack(g_map24Event110Attacker, g_map24Event110Target); g_eventStep = 0x20; return; }
    break;
  case 32:
    if (EventLoadAll("SEBE10.ALL") == 1) { g_eventStep = 0x21; return; }
    break;
  case 33:
    if (EventMessages(D_0054C544) == 1) { EventAddActors(0x53); SlgPlaySe(0x12e); g_eventStep = 0x22; return; }
    break;
  case 34:
    if (EventWait(0x40) == 1) { EventFadeOutMusic(); SlgPlaySe(0x124); g_eventStep = 0x23; return; }
    break;
  case 35:
    if (EventMessages(D_0054C54C) == 1) {
      EventRemoveActors(0x53);
      SlgTurnActor(D_00B025BC, 2);
      SlgSetActorState(D_00B025BC, 0);
      EventAddActors(0x54);
      g_eventStep = 0x24;
      return;
    }
    break;
  case 36:
    if (EventWait(0x5a) == 1) {
      EventAddActors(0x55);
      D_00B024F0 = SlgPlaySe400(1);
      g_eventStep = 0x25;
      return;
    }
    break;
  case 37:
    if (EventWait(0x1e) == 1) { g_eventStep = 0x26; return; }
    break;
  case 38:
    if (EventFadeOutToWhite() == 1) {
      EventRemoveActors(0x54);
      EventRemoveActors(0x55);
      EventLoadBgAt(0xf1, 0x140, 0xf0);
      g_slgFlags = *(int*)&g_slgFlags & 0xfffd | 0x20;   /* (read as 32 bits: the game's) */
      SlgHideActors();
      g_eventStep = 0x27;
      return;
    }
    break;
  case 39:
    D_00B024F4 = SlgIsSeStopped();
    if (D_00B024F4 == 1 && EventWait(10) == 1) { g_eventStep = 0x28; return; }
    break;
  case 40:
    if (EventFadeInFromWhite() == 1) { g_eventStep = 0x29; return; }
    break;
  case 41:
    if (EventWait(300) == 1) { g_eventStep = 0x2a; return; }
    break;
  case 42:
    if (EventFadeOutToWhite() == 1) { EventFreeBg(); g_eventStep = 0x2b; return; }
    break;
  case 43:
    if (EventFadeInFromWhite() == 1) { g_eventStep = 0x2c; return; }
    break;
  case 44:
    r = g_map24Event110Walks;
    k = 7;
    do {
      DeleteEventWalk(*r);
      r++;
    } while (--k);
    DeleteEventWalk(D_00B02540);
    SlgChangeStage(0x18);
    SlgEventDone();
    break;
  }
}

/* EVS24111.BIN (FAD(83)=6): the same with unit 1 for unit 5 (g_map24Event111Steps's
   cells), D_0054C580 ... D_0054C5BC's lines; units 0x56-0x58 appear, a picture (238), the stage changes (24). */
void Map24Event111(void)
{
  /* (the game's C declared it with short parameters: they decide the pushes) */
  int EventWalkUnit(EventWalk* walk, int side, short unit, short x, short y, int speed);
  short pt[2];
  short n, j;
  int k;
  EventWalk** r;
  switch (g_eventStep) {
  case 0:
  {
    SlgActor** q;
    func_004CE9F0(0x4f100);
    short s = func_00519870();
    q = g_map24Event111Units;
    n = 0;
    for (j = 0; j <= 6; ++j, q++) {
      if (D_0054BFB8[s][j][4] == 0) {
        *q = 0;
      } else {
        *q = FindUnitActor(0, j);
        g_map24Event111InPlay[n++] = j;
      }
    }
    g_map24Event111InPlay[n]
 = -1;
    r = g_map24Event111Walks;
    k = 7;
    do {
      *r = NewEventWalk();
      r++;
    } while (--k);
    D_00B025C8 = NewEventWalk();
    g_eventStep = 1;
    return;
  }
  case 1:
    if (EventLoadBin("EVS24111.BIN", 0x60c0000) == 1) {
      short s = func_00519870();
      short i = 0;
      short v = g_map24Event111InPlay[0];
      while (v != -1) {
        short x = (D_0054BFB8[s][v][4] + g_map24Event111Steps[v][0] * 24) * 2;
        g_map24Event111Dests[v][0] = x;
        short y = (D_0054BFB8[s][v][5] - g_map24Event111Steps[v][0] * 12) * 2;
        g_map24Event111Dests[v][1] = y;
        g_map24Event111Walking[v] = 1;
        i++;
        v = g_map24Event111InPlay[i];
      }
      g_map24Event111Delay = 0x40;
      g_eventStep = 2;
      return;
    }
    break;
  case 2:
  {
    short i, v, cnt;
    if (D_00B02574->x >= 0x1a00000) EventScrollTo(0x1880000, 0x1200000, 0x40000);
    if (EventWait(g_map24Event111Delay)) g_map24Event111Delay = 0;
    v = g_map24Event111InPlay[0];
    cnt = 0;
    i = 0;
    if (v == -1) break;
    do {
      if (g_map24Event111Walking[v] == 1) {
        if (v != 1 || g_map24Event111Delay == 0) {
          SlgSnapToCellHeight(pt, g_map24Event111Dests[v][0], g_map24Event111Dests[v][1]);
          if (EventWalkUnit(g_map24Event111Walks[v], 0, v, pt[0], pt[1]
, 0) == 1) g_map24Event111Walking[v] = 0;
        }
      } else {
        cnt++;
      }
      i++;
      v = g_map24Event111InPlay[i];
    } while (v != -1);
    if (cnt == 5) {
      i = 0;
      v = g_map24Event111InPlay[0];
      while (v != -1) {
        if (v != 1) {
          SlgTurnActor(g_map24Event111Units[v], 2);
          SlgSetActorState(g_map24Event111Units[v], 0);
        }
        i++;
        v = g_map24Event111InPlay[i];
      }
      g_eventStep = 3;
      return;
    }
    break;
  }
  case 3:
    if (EventMessages(D_0054C580) == 1) {
      short i = 0;
      short v = g_map24Event111InPlay[0];
      while (v != -1) {
        if (v != 1) {
          SlgActor* p = g_map24Event111Units[v];
          g_map24Event111Dests[v][0] = (short)(p->x >> 16) + 0xc0;
          g_map24Event111Dests[v][1] = (short)(p->y >> 16) - 0x78;
          g_map24Event111Walking[v] = 1;
        }
        i++;
        v = g_map24Event111InPlay[i];
      }
      g_eventStep = 4;
      return;
    }
    break;
  case 4:
  {
    short i, v, cnt;
    v = g_map24Event111InPlay[0];
    i = 0;
    cnt = 0;
    if (v == -1) break;
    do {
      if (v != 1) {
        if (g_map24Event111Walking[v] == 1) {
          SlgSnapToCellHeight(pt, g_map24Event111Dests[v][0], g_map24Event111Dests[v][1]);
          if (EventWalkUnit(g_map24Event111Walks[v], 0, v, pt[0], pt[1]
, 0) == 1) g_map24Event111Walking[v] = 0;
        } else {
          cnt++;
        }
      }
      i++;
      v = g_map24Event111InPlay[i];
    } while (v != -1);
    if (cnt == 4) {
      g_eventStep = 5;
      return;
    }
    break;
  }
  case 5:
    SlgSnapToCellHeight(pt, 0x254, 0x21c);
    if (EventWalkUnit(D_00B02548, 0, 1, pt[0], pt[1]
, 0) == 1) {
      SlgTurnActor(D_00B02574, 0);
      SlgSetActorState(D_00B02574, 0);
      g_eventStep = 6;
      return;
    }
    break;
  case 6:
    if (EventMessages(D_0054C598) == 1) {
      EventAddActors(0x50);
      SlgPlayBgm(0x11);
      SlgPlaySe(0x129);
      g_eventStep = 7;
      return;
    }
    break;
  case 7:
    if (EventWait(0x50) == 1) { EventAddActors(0x51); g_eventStep = 8; return; }
    break;
  case 8:
    if (EventWait(0xa0) == 1) { EventAddActors(0x52); g_eventStep = 9; return; }
    break;
  case 9:
    if (EventWait(0x50) == 1) { FindEventActor(0x52)->state++; g_eventStep = 10; return; }
    break;
  case 10:
    if (EventMessages(D_0054C5A0) == 1) {
      FindEventActor(0x52)->state++;
      g_map24Event111Attacker = D_00B02574;
      g_map24Event111Target = FindEventActor(0x52);
      g_map24Event111Attacker->unit.attackKind = ATTACK_CRITICAL;
      g_eventStep = 0xb;
      return;
    }
    break;
  case 11:
    if (func_004CF4B0(g_map24Event111Attacker) == 1) { g_eventStep = 0xc; return; }
    break;
  case 12:
    if (EventScrollTo(0x1140000, 0x12c0000, 0x100000) == 1) {
      SlgSetActorState(g_map24Event111Attacker, 5);
      g_eventStep = 0xd;
      return;
    }
    break;
  case 13:
    if (g_map24Event111Attacker->state == 0) { FindEventActor(0x52)->state++; g_eventStep = 0xe; return; }
    break;
  case 14:
    if (EventMessages(D_0054C5B4) == 1) { g_eventStep = 0xf; return; }
    break;
  case 15:
    if (EventWait(0x1e) == 1) { SlgFadeToWhite(0); SlgPlaySe(0x123); g_eventStep = 0x10; return; }
    break;
  case 16:
    if (EventWait(10) == 1) { EventPlaceUnits(0x11); SlgFadeFromWhite(0); g_eventStep = 0x11; return; }
    break;
  case 17:
    if (EventWait(0x32) == 1) { SlgFadeToWhite(0); SlgPlaySe(0x123); g_eventStep = 0x12; return; }
    break;
  case 18:
    if (EventWait(10) == 1) { EventPlaceUnits(0x13); SlgFadeFromWhite(0); g_eventStep = 0x13; return; }
    break;
  case 19:
    if (EventWait(0x32) == 1) { SlgFadeToWhite(0); SlgPlaySe(0x123); g_eventStep = 0x14; return; }
    break;
  case 20:
    if (EventWait(10) == 1) { EventPlaceUnits(0x12); SlgFadeFromWhite(0); g_eventStep = 0x15; return; }
    break;
  case 21:
    if (EventWait(0x32) == 1) { g_eventStep = 0x16; return; }
    break;
  case 22:
    if (EventMessages(D_0054C5BC) == 1) {
      g_map24Event111Attacker = FindUnitActor(1, 0);
      g_map24Event111Target = D_00B02574;
      SceneStartAttack(g_map24Event111Attacker, D_00B02574, ATTACK_NORMAL);
      g_eventStep = 0x17;
      return;
    }
    break;
  case 23:
    if (func_004CF4B0(g_map24Event111Attacker) == 1) { ScenePlayAttack(g_map24Event111Attacker, g_map24Event111Target); g_eventStep = 0x18; return; }
    break;
  case 24:
    if (g_map24Event111Attacker->state == 0) {
      SceneEndAttack(g_map24Event111Attacker, g_map24Event111Target);
      g_map24Event111Attacker = FindUnitActor(1, 1);
      g_map24Event111Target = D_00B02574;
      SceneStartAttack(g_map24Event111Attacker, D_00B02574, ATTACK_NORMAL);
      g_eventStep = 0x19;
      return;
    }
    break;
  case 25:
    if (func_004CF4B0(g_map24Event111Attacker) == 1) { ScenePlayAttack(g_map24Event111Attacker, g_map24Event111Target); g_eventStep = 0x1a; return; }
    break;
  case 26:
    if (g_map24Event111Attacker->state == 0) {
      SceneEndAttack(g_map24Event111Attacker, g_map24Event111Target);
      g_map24Event111Attacker = FindUnitActor(1, 2);
      g_map24Event111Target = D_00B02574;
      SceneStartAttack(g_map24Event111Attacker, D_00B02574, ATTACK_NORMAL);
      g_eventStep = 0x1b;
      return;
    }
    break;
  case 27:
    if (func_004CF4B0(g_map24Event111Attacker) == 1) { ScenePlayAttack(g_map24Event111Attacker, g_map24Event111Target); g_eventStep = 0x1c; return; }
    break;
  case 28:
    if (g_map24Event111Attacker->state == 0) { SceneEndAttack(g_map24Event111Attacker, g_map24Event111Target); g_eventStep = 0x1d; return; }
    break;
  case 29:
    if (EventMessages(D_0054C5C4) == 1) {
      g_map24Event111Attacker = FindUnitActor(1, 0);
      g_map24Event111Target = D_00B02574;
      SceneStartAttack(g_map24Event111Attacker, D_00B02574, ATTACK_CRITICAL);
      g_eventStep = 0x1e;
      return;
    }
    break;
  case 30:
    if (func_004CF4B0(g_map24Event111Attacker) == 1) { ScenePlayAttack(g_map24Event111Attacker, g_map24Event111Target); g_eventStep = 0x1f; return; }
    break;
  case 31:
    if (g_map24Event111Attacker->state == 0) { SceneEndAttack(g_map24Event111Attacker, g_map24Event111Target); g_eventStep = 0x20; return; }
    break;
  case 32:
    if (EventLoadAll("SEBE10.ALL") == 1) { g_eventStep = 0x21; return; }
    break;
  case 33:
    if (EventMessages(D_0054C5CC) == 1) { EventAddActors(0x56); SlgPlaySe(0x12e); g_eventStep = 0x22; return; }
    break;
  case 34:
    if (EventWait(0x40) == 1) { EventFadeOutMusic(); SlgPlaySe(0x124); g_eventStep = 0x23; return; }
    break;
  case 35:
    if (EventMessages(D_0054C5D4) == 1) {
      EventRemoveActors(0x56);
      SlgTurnActor(D_00B02574, 2);
      SlgSetActorState(D_00B02574, 0);
      EventAddActors(0x57);
      D_00B02640 = SlgPlaySe400(4);
      g_eventStep = 0x24;
      return;
    }
    break;
  case 36:
    D_00B025D8 = SlgIsSeStopped();
    if (D_00B025D8 == 1) { g_eventStep = 0x25; return; }
    break;
  case 37:
    if (EventMessages(D_0054C5E0) == 1) {
      EventAddActors(0x58);
      D_00B02640 = SlgPlaySe400(1);
      g_eventStep = 0x26;
      return;
    }
    break;
  case 38:
    if (EventWait(0x1e) == 1) { g_eventStep = 0x27; return; }
    break;
  case 39:
    if (EventFadeOutToWhite() == 1) {
      EventRemoveActors(0x57);
      EventRemoveActors(0x58);
      EventLoadBgAt(0xee, 0x140, 0xf0);
      g_slgFlags = *(int*)&g_slgFlags & 0xfffd | 0x20;   /* (read as 32 bits: the game's) */
      SlgHideActors();
      g_eventStep = 0x28;
      return;
    }
    break;
  case 40:
    D_00B025D8 = SlgIsSeStopped();
    if (D_00B025D8 == 1 && EventWait(10) == 1) { g_eventStep = 0x29; return; }
    break;
  case 41:
    if (EventFadeInFromWhite() == 1) { g_eventStep = 0x2a; return; }
    break;
  case 42:
    if (EventWait(300) == 1) { g_eventStep = 0x2b; return; }
    break;
  case 43:
    if (EventFadeOutToWhite() == 1) { EventFreeBg(); g_eventStep = 0x2c; return; }
    break;
  case 44:
    if (EventFadeInFromWhite() == 1) { g_eventStep = 0x2d; return; }
    break;
  case 45:
    r = g_map24Event111Walks;
    k = 7;
    do {
      DeleteEventWalk(*r);
      r++;
    } while (--k);
    DeleteEventWalk(D_00B025C8);
    SlgChangeStage(0x18);
    SlgEventDone();
    break;
  }
}

/* Map 24's scene: hands its events to the SLG's event check (SlgStartEvents) and its units' procs to
   SetEventActorProcs, and has its fix sprites (g_map24FixSprites) put up later (EventDelayCall). */
void StartMap24Events(void)
{
    void SlgStartEvents(const EventEntry* events);
    SlgStartEvents(g_map24Events);
    SetEventActorProcs((EventActorProc*)g_map24UnitProcs);
    EventDelayCall(Map24AddFixSprites);
}

/* Puts up map 24's fix sprites (g_map24FixSprites). */
void Map24AddFixSprites(void) { AddFixSprites(g_map24FixSprites); }
