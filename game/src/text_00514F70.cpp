/* 47 functions from 0x00514F70 to 0x005178A0: map 01's battle scene (SAKURA2/MAP/MAP01; its scenes EVS01nnn) (g_map01Events; StartMap01Events starts them), its script functions first. One original object: its data is its C's. */
#include "common.h"
#include "scene.h"
#include "slg.h"

struct Value_005150A0 { int value; };
int GetGameTime(...);
#define ELAPSED_005150A0(s) (((GetGameTime() >= (s)) ? GetGameTime() - (s) : GetGameTime() - (s)) * 60 / 1000)

extern int g_eventStep,D_00AF2394,g_slgTaskOwner;

int EventAddActors(short),EventRemoveActors(short);
int ClearEventActorFlags(...),EventLoadBin(...),EventLoadNpcImagesRange(...),EventLoadPcm(...),NewEventWalk(...),func_004CE9F0(...),EventPlaySound(...),EventScrollTo(...),EventFadeInFromBlack(...),func_0047A310(...),func_0047A320(...),EventWalkActorOf(...),SlgSetActorState(...),EventWait(...),EventAddActorsOf(...),SlgPlaySe(...),EventRemoveActorsOf(...),DeleteEventWalk(...),EventLoadBg(...),EventMessages(...),EventFreeBg(...),func_004CE9E0(...),EventLoadAll(...),SlgPlayBgm(...),EventResumeActors(...),EventMessage(...),SetEventActorFlags(...),EventFocusUnit(...),SlgEventDone(...);
void GeneralManeger();
SlgActor* FindEventActorOf(...);
void Map01DemoCursorPoint(short*);

extern SlgMainState* g_slgMainState;

extern "C" void PlayUnitOutRemark(int, int, const void*);

extern "C" void PlayActorRemark(int,int,int);

extern "C" void PlayMessageAddTrust(int,int,int);

void Map01Unit65Proc(SlgActor* actor, int* pos);
void Map01Unit50Proc(SlgActor* actor, int* pos);
void Map01Unit69Proc(SlgActor* actor, int* pos);
void Map01Event101(void);
void Map01Event102(void);
void Map01Event117(void);
void Map01Event119(int a);
void Map01Event120(int a);
void Map01Event400(void);
void Map01Event600(int a);
void Map01Event601(int arg);
void Map01Event602(int a);
void Map01Event603(int a);
void Map01Event500(int arg);
void Map01Event501(int a);
void Map01Event502(int a);
void Map01Event520(int a);
void Map01Event521(int a);
void Map01Event522(int a);
void Map01Event525(int a);
void Map01Event530(int a);
void Map01Event531(int a);
void Map01Event532(int a0);
void Map01Event535(int a);
void Map01Event116();
void Map01Event118(void);
void Map01Unit72Proc(SlgActor* actor, int* pos);
void func_00518BD0();
void EventUnitPlaceAndPlayOnceDepthDown();
void EventUnitPlaceAndPlayLoopProc();
void func_00518EF0();
void func_00519080();
extern char D_0054B114[], D_0054B124[], D_0054B134[], D_0054B15C[], D_0054B16C[], D_0054B190[], D_0054B19C[], D_0054B1A8[], D_0054B1B4[], D_0054B1D8[], D_0054B1E4[], D_0054B1F0[], D_0054B23C[], D_0054B248[], D_0054B254[], D_0054B260[], D_0054B27C[], D_0054DF08[], D_0054E2AC[];   /* conditions of earlier scenes */

/* Map01Unit50Proc's units (0x50-0x5F): the velocity each walks with, 16.16 per frame, by its number (character):
 * g_map01WalkVelocity, the pairs after a leading 0 (the scene's .data starts with it; nothing reads it) */
int g_map01WalkTable[53] = {
    0,
    2 << 16, -1 << 16, 4 << 16, -2 << 16, 2 << 16, -1 << 16, 4 << 16, -2 << 16,
    2 << 16, -1 << 16, 4 << 16, -2 << 16, 2 << 16, -1 << 16, 4 << 16, -2 << 16,
    -2 << 16, 1 << 16, -4 << 16, 2 << 16, -2 << 16, 1 << 16, -4 << 16, 2 << 16,
    -2 << 16, 1 << 16, -4 << 16, 2 << 16, -2 << 16, 1 << 16, -4 << 16, 2 << 16,
    -2 << 16, 1 << 16, -4 << 16, 2 << 16, 2 << 16, 1 << 16, 4 << 16, 2 << 16,
    2 << 16, 1 << 16, 4 << 16, 2 << 16, 2 << 16, 1 << 16, 4 << 16, 2 << 16,
    2 << 16, 1 << 16, 4 << 16, 2 << 16,
};
#define g_map01WalkVelocity ((int (*)[2])&g_map01WalkTable[1])
short g_map01Walkers[16] = {
    80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95,
};
short D_00550F68[10] = {
    274, 182, 278, 183, 284, 184, 262, 185, -1, 0,
};
short D_00550F7C[4] = {
    29, 3000, -1, 0,
};
short D_00550F84[10] = {
    271, 3001, 281, 3002, 260, 3003, 29, 3004, -1, 0,
};
short D_00550F98[8] = {
    273, 3005, 262, 3006, 278, 3007, -1, 0,
};
/* Map01SetTurnOrder's moves in the turn order: the actor (side, character, its placement's +0x0A high byte) and its place */
struct OrderMove {
    short side;          /* +0x00 */
    short character;     /* +0x02 (-1 ends the table) */
    short placement0A;   /* +0x04 */
    short target;        /* +0x06 its index in g_slgOrder */
};
LAYOUT_CHECK(OrderMove, sizeof(OrderMove) == 8 && OFFSET_IS(OrderMove, target, 6));
short D_00550FA8[24] = {   /* (a short array: a struct array would be 8-aligned, and the scene's .data isn't) */
    0, 1, 0, 0,  0, 3, 0, 1,  1, 12, 512, 2,  0, 2, 0, 3,
    0, 0, 0, 4,  -1, -1, -1, 0,
};
#define g_map01OrderMoves ((OrderMove*)D_00550FA8)
short D_00550FD8[4] = {
    16, 16, 16, -16,
};
short D_00550FE0[6] = {
    48, 16, 48, -16, 48, -48,
};
short D_00550FEC[8] = {
    80, 16, 80, -16, 80, -48, 80, -80,
};
short* D_00550FFC[3] = {
    D_00550FD8, D_00550FE0, D_00550FEC,
};
EventLine D_00551008[5] = {
    {29, 10007}, {74, 10008}, {110, 20000}, {110, 10009}, {-1, 0},
};
EventLine D_0055101C[2] = {
    {111, 20010}, {-1, 0},
};
EventLine D_00551024[3] = {
    {112, 20015}, {112, 20016}, {-1, 0},
};
short D_00551030[12] = {
    110, 10010, -1, 0, 29, 10011, 110, 10012, 110, 10013, -1, 0,
};
EventLine D_00551048[4] = {
    {110, 10014}, {110, 10015}, {29, 10016}, {-1, 0},
};
EventLine D_00551058[4] = {
    {110, 10018}, {110, 20017}, {110, 20020}, {-1, 0},
};
EventLine D_00551068[4] = {
    {110, 20025}, {110, 20035}, {110, 20030}, {-1, 0},
};
EventLine D_00551078[6] = {
    {74, 10021}, {74, 10022}, {110, 20040}, {74, 20045}, {31, 20050}, {-1, 0},
};
EventLine D_00551090[12] = {
    {110, 10039}, {110, 10040}, {110, 20055}, {110, 20060}, {110, 20065}, {110, 20070}, {110, 20075},
    {110, 20080}, {110, 20085}, {110, 10060}, {110, 10100}, {-1, 0},
};
void (*g_map01UnitProcs[35])() = {
    (void (*)())Map01Unit50Proc,
    (void (*)())Map01Unit50Proc,
    (void (*)())Map01Unit50Proc,
    (void (*)())Map01Unit50Proc,
    (void (*)())Map01Unit50Proc,
    (void (*)())Map01Unit50Proc,
    (void (*)())Map01Unit50Proc,
    (void (*)())Map01Unit50Proc,
    (void (*)())Map01Unit50Proc,
    (void (*)())Map01Unit50Proc,
    (void (*)())Map01Unit50Proc,
    (void (*)())Map01Unit50Proc,
    (void (*)())Map01Unit50Proc,
    (void (*)())Map01Unit50Proc,
    (void (*)())Map01Unit50Proc,
    (void (*)())Map01Unit50Proc,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())func_00518BD0,
    (void (*)())Map01Unit65Proc,
    (void (*)())Map01Unit65Proc,
    (void (*)())Map01Unit65Proc,
    (void (*)())Map01Unit65Proc,
    (void (*)())Map01Unit69Proc,
    (void (*)())Map01Unit69Proc,
    (void (*)())Map01Unit69Proc,
    (void (*)())Map01Unit69Proc,
    (void (*)())Map01Unit69Proc,
    (void (*)())EventUnitPlaceAndPlayLoopProc,
    (void (*)())func_00518EF0,
    (void (*)())func_00519080,
    (void (*)())func_00519080,
    (void (*)())Map01Unit72Proc,
};
/* (the conditions are char arrays: see text_004E1350) */
char D_0055114C[] = "HGU(GBO,UKM,0)|HP(IOG,0);";
char D_00551168[] = "NP(IMR())|HGU(GBO,UKM,0)|HP(IOG,0);";
char D_0055118C[] = "PP(ISA)&(T()>=5);";
char D_005511A0[] = "F(117);";
char D_005511A8[] = "HGU(GBO,UKM,0);";
char D_005511B8[] = "F(116);";
/* Map01Unit69Proc's units' jump heights (16.16 factors), by their number */
const int D_00526BA0[5] = {
    0, -8 << 16, -8 << 16, -8 << 16, -8 << 16,
};
const EventLine D_00526BB4[4] = {
    {12, 30000}, {30, 30001}, {15, 30002}, {-1, 0},
};
const short D_00526BC4[4] = {
    110, 10100, -1, 0,
};
const short D_00526BCC[4] = {
    110, 10200, -1, 0,
};
const EventLine D_00526BD4[4] = {
    {30, 60000}, {15, 60010}, {30, 60020}, {-1, 0},
};
const EventLine D_00526BE4[2] = {
    {11, 60040}, {-1, 0},
};
const EventLine D_00526BEC[2] = {
    {29, 60050}, {-1, 0},
};
const EventLine D_00526BF4[2] = {
    {12, 60060}, {-1, 0},
};
const EventLine D_00526BFC[2] = {
    {30, 60070}, {-1, 0},
};
const EventLine D_00526C04[2] = {
    {12, 60080}, {-1, 0},
};
const EventLine D_00526C0C[2] = {
    {31, 60090}, {-1, 0},
};
const EventLine D_00526C14[2] = {
    {11, 60100}, {-1, 0},
};
const EventLine D_00526C1C[2] = {
    {29, 60110}, {-1, 0},
};
const EventLine D_00526C24[14] = {
    {0, 0}, {0, 0}, {30, 2025}, {30, 2026}, {75, 2047}, {75, 2048}, {111, 2069}, {111, 2070}, {156, 2093},
    {156, 2094}, {210, 2115}, {210, 2116}, {138, 2138}, {138, 2139},
};
const EventLine D_00526C5C[5] = {
    {36, 2023}, {30, 2022}, {29, 2019}, {29, 2020}, {29, 2021},
};
const EventLine D_00526C70[5] = {
    {81, 2045}, {75, 2044}, {74, 2041}, {75, 2042}, {74, 2043},
};
const EventLine D_00526C84[5] = {
    {117, 2067}, {111, 2066}, {110, 2063}, {110, 2064}, {110, 2065},
};
const EventLine D_00526C98[3] = {
    {36, 2029}, {36, 2027}, {31, 2028},
};
const EventLine D_00526CA4[3] = {
    {81, 2051}, {81, 2049}, {81, 2050},
};
const EventLine D_00526CB0[4] = {
    {117, 2073}, {117, 2071}, {112, 2072}, {0, 0},
};
const EventEntry g_map01Events[24] = {
    {101, 0x8000, "", "", {101, 0}, "", {101, 0}, {0, 0}, Map01Event101},
    {102, 0x8000, D_0054E2AC, "", {102, 0}, "", {102, 0}, {0, 0}, Map01Event102},
    {116, 0x8000, D_0054E2AC, D_0054DF08, {116, 0}, "", {116, 0}, {0, 0}, Map01Event116},
    {117, 0x8000, D_005511B8, D_005511A8, {117, 0}, "", {117, 0}, {0, 0}, Map01Event117},
    {118, 0x8000, D_005511A0, "", {118, 0}, "", {118, 0}, {0, 0}, Map01Event118},
    {119, 0x2, "", D_0054B27C, {116, 0}, "", {0, 0}, {0, 0}, (void (*)())Map01Event119},
    {120, 0x2, D_005511B8, D_0054B27C, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map01Event120},
    {1400, 0x8, "", D_0055118C, {400, 0}, "", {400, 0}, {0, 0}, Map01Event400},
    {1500, 0x8000, "", D_0054B260, {500, 0}, D_0054B254, {500, 0}, {0, 0}, (void (*)())Map01Event500},
    {1501, 0x8000, "", D_0054B248, {501, 0}, D_0054B254, {501, 0}, {0, 0}, (void (*)())Map01Event501},
    {1502, 0x8000, "", D_0054B23C, {502, 0}, D_0054B254, {502, 0}, {0, 0}, (void (*)())Map01Event502},
    {1520, 0x4, "", D_0054B1F0, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map01Event520},
    {1521, 0x4, "", D_0054B1E4, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map01Event521},
    {1522, 0x4, "", D_0054B1D8, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map01Event522},
    {1525, 0x4, "", D_0054B1B4, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map01Event525},
    {1530, 0x10, "", D_0054B1A8, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map01Event530},
    {1531, 0x10, "", D_0054B19C, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map01Event531},
    {1532, 0x10, "", D_0054B190, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map01Event532},
    {1535, 0x10, "", D_0054B16C, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map01Event535},
    {1600, 0x8, "", D_0054B15C, {0, 0}, D_00551168, {0, 0}, {0, 0}, (void (*)())Map01Event600},
    {1601, 0x8, "", D_0054B134, {0, 0}, D_0055114C, {0, 0}, {0, 0}, (void (*)())Map01Event601},
    {1602, 0x8, "", D_0054B124, {0, 0}, D_0055114C, {0, 0}, {0, 0}, (void (*)())Map01Event602},
    {1603, 0x8, "", D_0054B114, {0, 0}, D_0055114C, {0, 0}, {0, 0}, (void (*)())Map01Event603},
    {0, 0, 0, 0, {0, 0}, 0, {0, 0}, {0, 0}, 0},
};

short D_00B2FDA8 = 0;
short D_00B2FDAA = 0;   /* (nothing refers to it by its address) */
int D_00B2FDAC = 0;   /* (nothing refers to it by its address) */
short D_00B2FDB0 = 0;
short D_00B2FDB2 = 0;   /* (nothing refers to it by its address) */
int D_00B2FDB4 = 0;   /* (nothing refers to it by its address) */
int D_00B2FDB8 = 0;
int D_00B2FDBC[3] = {0};   /* (nothing refers to it by its address) */
char D_00B2FDC8 = 0;
short D_00B2FDCA = 0;
int D_00B2FDCC = 0;   /* (nothing refers to it by its address) */
SlgPoint D_00B2FDD0[5] = {0};   /* Map01Unit69Proc's units' scales (16.16), by their number */
SlgPoint D_00B2FDF8[5] = {0};   /* the same at the start of their move */
int D_00B2FE20 = 0;   /* (nothing refers to it by its address) */
short D_00B2FE24 = 0;
short D_00B2FE26 = 0;
int g_map01DemoCursorVelX = 0;   /* Map01DemoStartCursorMove's velocity (16.16): x, then y */
int g_map01DemoCursorVelY = 0;
char D_00B2FE30 = 0;
char D_00B2FE31 = 0;   /* (nothing refers to it by its address) */
short D_00B2FE32 = 0;   /* (nothing refers to it by its address) */
int D_00B2FE34 = 0;   /* (nothing refers to it by its address) */
int g_map01DemoCursorFromX = 0;
int g_map01DemoCursorFromY = 0;
int g_map01DemoCursorStart = 0;
int D_00B2FE44 = 0;
int D_00B2FE48[3] = {0};   /* (nothing refers to it by its address) */
char g_map01DemoMoveStep = 0;
char g_map01DemoPickStep = 0;
char g_map01DemoClickStep = 0;
char D_00B2FE57 = 0;   /* (nothing refers to it by its address) */

/* The units 0x65-0x68's proc: EventUnitPlaceAndPlayLoopPausedProc, from its first frame on its place on the screen, and func_00478F90. */
void Map01Unit65Proc(SlgActor* actor, int* pos)
{
  int EventUnitPlaceAndPlayLoopPausedProc(...);
  int func_00478F90(...);
  int GetActorScreenOffset(...);
  if (actor->state != 0) {
    EventUnitPlaceAndPlayLoopPausedProc(actor,pos);
    func_00478F90(pos);
    return;
  }
  EventUnitPlaceAndPlayLoopPausedProc(actor,pos);
  GetActorScreenOffset(pos,actor);
  func_00478F90(pos);
}

/* The units 0x50-0x5F's proc: they walk off with their velocity (g_map01WalkVelocity). */
void Map01Unit50Proc(SlgActor* actor, int* pos) {
int SlgRestartActorAnime(...),PauseAnime(...),EventPlaceActor(...),SlgSetAnimePos(...),SlgMoveAnime(...),GetGameTime(...);

SlgAnime* anime=actor->anime;
switch(actor->state) {
case 0:
SlgRestartActorAnime(actor,4);
anime->flags&=0xfd;
PauseAnime(anime->handle,0);
EventPlaceActor(actor);
actor->moveFrom[0]=actor->x;
actor->state=1;
actor->moveFrom[1]=actor->y;
actor->moveStart=GetGameTime();
break;
case 1:
SlgSetAnimePos(anime,pos); SlgMoveAnime(anime->handle,pos);
int t=GetGameTime()>=(unsigned)actor->moveStart ? GetGameTime()-actor->moveStart : GetGameTime()-actor->moveStart;
t=t*60/1000;
actor->x=g_map01WalkVelocity[actor->character][0]*t+actor->moveFrom[0];
actor->y=g_map01WalkVelocity[actor->character][1]*t+actor->moveFrom[1];
EventPlaceActor(actor);
break;
}
}

/* The units 0x69-0x6D (unclear what they show; by their number): each jumps when D_00B2FE24 calls its number, the first
 * then flies in and fades out (Map01StartFadeOut ...); their effects' image set is the actor's animes[4]. */
void Map01Unit69Proc(SlgActor* actor, int* pos)
{
    int SlgSetAnimeBank(...), SlgRestartActorAnime(...), SlgSetAnimeHandleDepth(...), SlgLoadNpcImages(...), SlgMoveAnime(...);
    int GetUnitSprId(...), SlgPutSprite(...), SetSprBufAlpha(...), SlgFxMul(...);
    int SlgScaleAnime(...), Map01StartFadeOut(...), Map01FadeOut(...), Map01EndFadeOut(...), SlgReleaseNpcImages(...);
    SlgAnime* o = actor->anime;
    int i, n, s;
    switch (actor->state) {
    case 0:
        SlgSetAnimeBank(o, 0);
        SlgRestartActorAnime(actor, 4);
        for (i = 0; i < 5; i++) {
            D_00B2FDD0[i].x = 0x10000;
            D_00B2FDD0[i].y = 0x10000;
            D_00B2FDF8[i] = D_00B2FDD0[i];
        }
        o->wait = 0;
        o->depth = -0x44c;
        SlgSetAnimeHandleDepth(o->handle, -0x44c);
        actor->animes[4] = SlgLoadNpcImages(0x6d);
        actor->state = 1;
        SlgMoveAnime(o->handle, pos);
        return;
    case 1: {
        o->field_1E = 0;
        o->depth = -0x44c;
        SlgSetAnimeHandleDepth(o->handle, -0x44c);
        SlgMoveAnime(o->handle, pos);
        int x = (short)(pos[0] >> 16) + 0x130;
        int y = (short)(pos[1] >> 16) + 0xf0;
        int g = GetUnitSprId(actor->animes[4], 0);
        int h = SlgPutSprite(0, g, x, y, 4, 1, o->depth + 1, 0);
        SetSprBufAlpha(h, 0x80000);
        if (D_00B2FE24 == (short)actor->character) {
            actor->state = 2;
            o->userStartTime = GetGameTime();
        }
        return;
    }
    case 2: {
        o->field_1E = 0;
        short idx = actor->character;
        n = ELAPSED_005150A0(o->userStartTime);
        D_00B2FDD0[idx].x = D_00B2FDF8[idx].x;
        D_00B2FDD0[idx].y = D_00B2FDF8[idx].y;
        o->wait = 0;
        for (; n > 0; n--) {
            o->wait += 0x200;
            s = o->wait;
            D_00B2FDD0[idx].x -= s << 1;
            D_00B2FDD0[idx].y += s << 4;
        }
        pos[1] += SlgFxMul(D_00B2FDD0[idx].y, D_00526BA0[idx]);
        SlgMoveAnime(o->handle, pos);
        SlgScaleAnime(o->handle, &D_00B2FDD0[idx]);
        if (D_00B2FDD0[idx].x <= 0x2000)
            actor->state = 3;
        return;
    }
    case 3:
        SlgMoveAnime(o->handle, pos);
        actor->state = (actor->character == 1) ? 5 : 12;
        return;
    case 5:
        D_00B2FDA8 = 0x1e;
        o->userStartTime = GetGameTime();
        actor->state = 6;
        return;
    case 6:
        if (ELAPSED_005150A0(o->userStartTime) >= D_00B2FDA8)
            actor->state = 4;
        return;
    case 4:
        SlgSetAnimeBank(o, 1);
        o->flags = 0;
        actor->x = 0xe40000;
        actor->y = 0x2c0000;
        actor->state = 7;
        SlgRestartActorAnime(actor, 4);
        o->userStartTime = GetGameTime();
        D_00B2FDB8 = o->wait;
        D_00B2FDF8[1].x = D_00B2FDD0[1].x;
        D_00B2FDF8[1].y = D_00B2FDD0[1].y;
    case 7:
        n = ELAPSED_005150A0(o->userStartTime);
        o->wait = D_00B2FDB8;
        D_00B2FDD0[1].x = D_00B2FDF8[1].x;
        D_00B2FDD0[1].y = D_00B2FDF8[1].y;
        for (i = 0; i < n; i++) {
            s = o->wait;
            D_00B2FDD0[1].x += s * 2;
            D_00B2FDD0[1].y -= s << 4;
            o->wait -= 0x200;
            if (o->wait <= 0)
                break;
        }
        SlgMoveAnime(o->handle, pos);
        SlgScaleAnime(o->handle, &D_00B2FDD0[1]);
        if (o->wait <= 0) {
            D_00B2FDD0[1].x = 0x10000;
            D_00B2FDD0[1].y = 0x10000;
            SlgScaleAnime(o->handle, &D_00B2FDD0[1]);
            actor->state = 8;
        }
        return;
    case 8:
        SlgMoveAnime(o->handle, pos);
        if (D_00B2FE24 == 5)
            actor->state = 9;
        return;
    case 9:
        Map01StartFadeOut(actor);
        SlgMoveAnime(o->handle, pos);
        actor->state = 10;
        return;
    case 10:
        if (!Map01FadeOut(actor)) {
            SlgMoveAnime(o->handle, pos);
            return;
        }
        actor->state = 11;
        return;
    case 11:
        Map01EndFadeOut(actor);
        D_00B2FE24 = 0;
        actor->state = 12;
        return;
    case 12:
        SlgReleaseNpcImages(&actor->animes[4]);
        return;
    }
}

/* The fade out's start (Map01Unit69Proc's state 9). */
void Map01StartFadeOut(SlgActor* actor)
{
  int GetGameTime(...);
  actor->anime->field_1E = 0x6000;
  actor->anime->userStartTime = GetGameTime();
  D_00B2FE30 = 0;
  D_00B2FDC8 = 0;
}

/* A step of the fade out (31 frames): 1 once it is over. */
int Map01FadeOut(SlgActor* actor) {
int GetGameTime(...);
int SlgSetAnimeAlpha(...);

int t;
if((unsigned)GetGameTime()<(unsigned)actor->anime->userStartTime)
t=GetGameTime()-actor->anime->userStartTime;
else t=GetGameTime()-actor->anime->userStartTime;
D_00B2FDC8=t*60/1000;
if((unsigned char)D_00B2FDC8>=31) { SlgSetAnimeAlpha(actor->anime,0); return 1; }
D_00B2FE30=0;
actor->anime->field_1E=0x6000;
SlgSetAnimeAlpha(actor->anime,(31-(*(int*)&D_00B2FDC8&255))*256/31);   /* (D_00B2FDC8 read as 32 bits, as the game's) */
return 0;
}

void Map01EndFadeOut(SlgActor* actor)
{
  actor->anime->field_1E = 0;
}
void Map01Event101(void)
{
  short *p;
  switch(g_eventStep) {
  case 0:
    ClearEventActorFlags(0,0x80);
    ClearEventActorFlags(1,0x80);
    ClearEventActorFlags(2,0x80);
    ClearEventActorFlags(3,0x80);
    ClearEventActorFlags(0x14,0x80);
    D_00AF2394 = 1;
    g_eventStep = 1;
    return;
  case 1:
    g_eventStep = 2;
    return;
  case 2:
    if (EventLoadBin("EVS01.BIN",0x60c0000) == 1) {
      EventLoadNpcImagesRange(0x50,0x5f);
      EventLoadNpcImagesRange(0x60,0x68);
      g_eventStep = 3;
      return;
    }
    break;
  case 3:
    if (EventLoadPcm("PEOPLE1.PCM") == 1) { g_eventStep = 4; return; }
    break;
  case 4:
    D_00B2FE44 = NewEventWalk();
    if (D_00B2FE44 != 0) { g_eventStep = 5; return; }
    break;
  case 5:
    func_004CE9F0(0x4f100);
    EventAddActors(0x70);
    EventAddActors(0x71);
    for (p = g_map01Walkers; (int)p < (int)D_00550F68; ++p) EventAddActors(*p);
    D_00B2FE24 = 0;
    EventPlaySound(0x135);
    g_eventStep = 6;
    return;
  case 6:
    if (EventScrollTo(0x1680000,0x1560000,0x100000) == 1) { g_eventStep = 7; return; }
    break;
  case 7:
    if (EventFadeInFromBlack() == 1) { g_eventStep = 8; return; }
    break;
  case 8:
    func_0047A310();
    g_eventStep = 9;
  case 9:
    {
      SlgActor* h = FindEventActorOf(0xe,0x300);
      h->unit.attackKind = 0;
      if (h != 0 && func_0047A320(&GeneralManeger,h) == 1) { g_eventStep = 10; return; }
    }
    break;
  case 10:
    if (D_00B2FE44 == 0 || EventWalkActorOf(D_00B2FE44,0xe,0x300,0x2d0,500,0) == 1) { g_eventStep = 0xb; return; }
    break;
  case 0xb:
    if (EventScrollTo(0x1900000,0x1040000,0x40000) == 1) { g_eventStep = 0xc; return; }
    break;
  case 0xc:
    { SlgActor* h = FindEventActorOf(0xe,0x300); if (h != 0) SlgSetActorState(h,5); }
    g_eventStep = 0xd;
    return;
  case 0xd:
    if (EventWait(0x2d) == 1) { g_eventStep = 0xe; return; }
    break;
  case 0xe:
    EventAddActorsOf(100,0);
    SlgPlaySe(0x87);
    g_eventStep = 0xf;
    return;
  case 0xf:
    if (EventWait(0x1e) == 1) { EventRemoveActors(0x70); g_eventStep = 0x10; return; }
    break;
  case 0x10:
    if (EventWait(0x3c) == 1) {
      EventRemoveActorsOf(100,0);
      for (p = g_map01Walkers; (int)p < (int)D_00550F68; ++p) EventRemoveActors(*p);
      g_eventStep = 0x11;
      return;
    }
    break;
  case 0x11:
    func_0047A310();
    g_eventStep = 0x12;
  case 0x12:
    {
      SlgActor* h = FindEventActorOf(0xe,0x500);
      h->unit.attackKind = 0;
      if (h != 0 && func_0047A320(g_slgTaskOwner,h) == 1) { g_eventStep = 0x13; return; }
    }
    break;
  case 0x13:
    if (D_00B2FE44 == 0 || EventWalkActorOf(D_00B2FE44,0xe,0x500,0x270,600,0) == 1) {
      DeleteEventWalk(D_00B2FE44);
      g_eventStep = 0x14;
      return;
    }
    break;
  case 0x14:
    if (EventScrollTo(0x1300000,0x1680000,0x40000) == 1) { g_eventStep = 0x15; return; }
    break;
  case 0x15:
    { SlgActor* h = FindEventActorOf(0xe,0x500); if (h != 0) SlgSetActorState(h,5); }
    g_eventStep = 0x16;
    return;
  case 0x16:
    if (EventWait(0x2d) == 1) { g_eventStep = 0x17; return; }
    break;
  case 0x17:
    EventAddActorsOf(100,1);
    SlgPlaySe(0x87);
    g_eventStep = 0x18;
    return;
  case 0x18:
    if (EventWait(0x1e) == 1) { EventRemoveActors(0x71); g_eventStep = 0x19; return; }
    break;
  case 0x19:
    if (EventWait(0x3c) == 1) { EventRemoveActorsOf(100,1); g_eventStep = 0x1a; return; }
    break;
  case 0x1a:
    if (EventLoadBin("EVS01001.BIN",0x60c0000) == 1) { EventLoadNpcImagesRange(0x60,0x6d); g_eventStep = 0x1b; return; }
    break;
  case 0x1b:
    if (EventLoadBin("EVS01002.BIN",0x60c0a9c) == 1) { g_eventStep = 0x1c; return; }
    break;
  case 0x1c:
    EventAddActors(0x69);
    EventAddActors(0x6a);
    EventAddActors(0x6b);
    EventAddActors(0x6c);
    g_eventStep = 0x1d;
    return;
  case 0x1d:
    if (EventScrollTo(0x1680000,0x200000,0x40000) == 1) { g_eventStep = 0x1e; return; }
    break;
  case 0x1e:
    EventLoadBg(1);
    g_eventStep = 0x1f;
    return;
  case 0x1f:
    if (EventMessages((unsigned char*)D_00550F68) == 1) { g_eventStep = 0x20; return; }
    break;
  case 0x20:
    EventFreeBg();
    func_004CE9E0(0x69);
    func_004CE9E0(0x6a);
    func_004CE9E0(0x6b);
    func_004CE9E0(0x6c);
    g_eventStep = 0x21;
  case 0x21:
    if (EventMessages((unsigned char*)D_00550F7C) == 1) { g_eventStep = 0x22; return; }
    break;
  case 0x22:
    g_eventStep = 0x23;
    return;
  case 0x23:
    if (EventScrollTo(0x2a00000,0x200000,0x80000) == 1) { g_eventStep = 0x24; return; }
    break;
  case 0x24:
    if (EventWait(0xf) != 0) { g_eventStep = 0x25; return; }
    break;
  case 0x25:
    SlgPlaySe(0x86);
    EventAddActors(0x60);
    EventAddActors(0x61);
    EventAddActors(0x62);
    EventAddActors(0x63);
    g_eventStep = 0x26;
    return;
  case 0x26:
    if (EventWait(0xf) == 1) { g_eventStep = 0x27; return; }
    break;
  case 0x27:
    EventAddActors(0x65);
    EventAddActors(0x66);
    EventAddActors(0x67);
    EventAddActors(0x68);
    g_eventStep = 0x28;
    return;
  case 0x28:
    if (EventWait(0x4b) == 1) {
      EventRemoveActors(0x60);
      EventRemoveActors(0x61);
      EventRemoveActors(0x62);
      EventRemoveActors(0x63);
      g_eventStep = 0x29;
      return;
    }
    break;
  case 0x29:
    if (EventLoadAll("SEBE01.ALL") != 0) { g_eventStep = 0x2a; return; }
    break;
  case 0x2a:
    if (EventMessages((unsigned char*)D_00550F84) == 1) { g_eventStep = 0x2b; return; }
    break;
  case 0x2b:
    SlgPlayBgm(1);
    SlgPlaySe(0x82);
    EventResumeActors(0x65);
    EventResumeActors(0x66);
    EventResumeActors(0x67);
    EventResumeActors(0x68);
    g_eventStep = 0x2c;
    return;
  case 0x2c:
    if (EventWait(0x5a) == 1) { g_eventStep = 0x2d; return; }
    break;
  case 0x2d:
    if (EventMessages((unsigned char*)D_00550F98) == 1) { g_eventStep = 0x2e; return; }
    break;
  case 0x2e:
    if (EventScrollTo(0x1680000,0x200000,0x40000) == 1) { g_eventStep = 0x2f; return; }
    break;
  case 0x2f:
    D_00B2FE24 = 4;
    SlgPlaySe(0xd3);
    g_eventStep = 0x30;
    return;
  case 0x30:
    if (EventWait(0xf) != 0) { g_eventStep = 0x31; return; }
    break;
  case 0x31:
    D_00B2FE24 = 2;
    SlgPlaySe(0xd3);
    g_eventStep = 0x32;
    return;
  case 0x32:
    if (EventWait(6) == 1) { g_eventStep = 0x33; return; }
    break;
  case 0x33:
    D_00B2FE24 = 3;
    SlgPlaySe(0xd3);
    g_eventStep = 0x34;
    return;
  case 0x34:
    if (EventWait(0x3c) == 1) { g_eventStep = 0x35; return; }
    break;
  case 0x35:
    if (EventScrollTo(0,0,0x40000) == 1) {
      EventRemoveActors(0x65);
      EventRemoveActors(0x66);
      EventRemoveActors(0x67);
      EventRemoveActors(0x68);
      g_eventStep = 0x36;
      return;
    }
    break;
  case 0x36:
    if (EventLoadBin("EVS01003.BIN",0x60c0a9c) == 1) { g_eventStep = 0x37; return; }
    break;
  case 0x37:
    func_004CE9F0(0x4f640);
    EventAddActors(0x6f);
    g_eventStep = 0x38;
    return;
  case 0x38:
    if (EventWait(0xb4) == 1) { g_eventStep = 0x39; return; }
    break;
  case 0x39:
    D_00B2FE24 = 1;
    SlgPlaySe(0xd3);
    g_eventStep = 0x3a;
    return;
  case 0x3a:
    if (EventWait(0x3c) == 1) { g_eventStep = 0x3b; return; }
    break;
  case 0x3b:
    if (EventMessage(0x105,0xbc0) == 1) { g_eventStep = 0x3c; return; }
    break;
  case 0x3c:
    D_00B2FE24 = 5;
    g_eventStep = 0x3d;
    return;
  case 0x3d:
    if (D_00B2FE24 == 0) { g_eventStep = 0x3e; return; }
    break;
  case 0x3e:
    SlgPlayBgm(0xd);
    SlgPlaySe(0xd5);
    EventAddActors(0x6e);
    g_eventStep = 0x3f;
    return;
  case 0x3f:
    if (EventWait(0x5a) == 1) { g_eventStep = 0x40; return; }
    break;
  case 0x40:
    SetEventActorFlags(0,0x80);
    SetEventActorFlags(1,0x80);
    SetEventActorFlags(2,0x80);
    SetEventActorFlags(3,0x80);
    g_eventStep = 0x41;
    return;
  case 0x41:
    if (EventFocusUnit(0,1) == 1) { g_eventStep = 0x42; return; }
    break;
  case 0x42:
    D_00AF2394 = 0;
    EventRemoveActors(0x6f);
    EventRemoveActors(0x6e);
    EventRemoveActors(0x69);
    EventRemoveActors(0x6a);
    EventRemoveActors(0x6b);
    EventRemoveActors(0x6c);
    SetEventActorFlags(0x14,0x80);
    SlgEventDone();
    return;
  }
  return;
}

void Map01Event102(void)
{
  
  extern int D_00AF2584,D_00AE8EE8,g_slgEventCursor;
  int GetSystemData(...),ClearFakeButtons(...),Map01StartDemoTurn(...),Map01ResetDemoClick(...),Map01ResetDemoPick(...),func_004CF320(...),EventLips(...),EventAddTrust(...),BeginFakeButtons(...),PressFakeButton(...),Map01DemoWait(...),FindEventActor(...),Map01DemoPickCommand(...),Map01DemoClick(...),func_00517080(...),EndFakeButtons(...),func_005170B0(...),func_005170E0(...),func_00516C00(...);
  int r;

  GetSystemData();
  ClearFakeButtons();
  switch(g_eventStep) {
  case 0:
    Map01StartDemoTurn();
    func_0047A310();
    Map01ResetDemoClick();
    Map01ResetDemoPick();
    func_004CF320();
    g_eventStep = 1;
    return;
  case 1:
    if (EventMessages(D_00551008) == 1) g_eventStep = 2;
    return;
  case 2:
    if (func_004CF320() == 1) g_eventStep = 3;
    return;
  case 3:
    if (EventLips(0x4e25,600) == 1) g_eventStep = 4;
    return;
  case 4:
    switch (D_00AF2584) {
    case 1: g_eventStep = 7; return;
    case 2: g_eventStep = 5; return;
    }
    SlgPlaySe(0x15);
    g_eventStep = 6;
    return;
  case 5:
    if (EventMessages(D_0055101C) == 1) g_eventStep = 0x34;
    return;
  case 6:
    if (EventMessages(D_00551024) == 1) {
      EventAddTrust(3,-5);
      g_eventStep = 7;
    }
    return;
  case 7:
    if (EventMessages((char*)D_00551030) == 1) g_eventStep = 8;
    return;
  case 8:
    if (EventFocusUnit(0,1) == 1) g_eventStep = 9;
    return;
  case 9:
    D_00AE8EE8 = 0;
    g_slgEventCursor = 1;
    BeginFakeButtons();
    PressFakeButton(0);
    g_eventStep = 10;
    return;
  case 10:
    if (Map01DemoWait(0x1e) == 1) g_eventStep = 0xb;
    return;
  case 0xb:
    if (Map01DemoPickCommand(FindEventActor(1),0,1)) g_eventStep = 0xc;
    return;
  case 0xc:
    if (Map01DemoClick(0x1c8,0x98,1) == 1) g_eventStep = 0xd;
    return;
  case 0xd:
    if (func_00517080(0,1) == 1) g_eventStep = 0xe;
    return;
  case 0xe:
    if (Map01DemoClick(0x1c8,0x98,1) == 1) g_eventStep = 0xf;
    return;
  case 0xf:
    D_00AE8EE8 = 1;
    EndFakeButtons();
    if (EventMessages(D_00551048) == 1) g_eventStep = 0x10;
    return;
  case 0x10:
    D_00AE8EE8 = 0;
    BeginFakeButtons();
    if (func_005170B0(0,1)) g_eventStep = 0x11;
    return;
  case 0x11:
    D_00AE8EE8 = 0;
    if (Map01DemoWait(0x1e) == 1) g_eventStep = 0x12;
    return;
  case 0x12:
    if (Map01DemoPickCommand(FindEventActor(1),1,1)) g_eventStep = 0x13;
    return;
  case 0x13:
    if (Map01DemoClick(0x1b0,0xa4,1) == 1) g_eventStep = 0x14;
    return;
  case 0x14:
    if (Map01DemoWait(0x1e) == 1) g_eventStep = 0x15;
    return;
  case 0x15:
    if (Map01DemoClick(0x1b0,0xa4,1) == 1) g_eventStep = 0x16;
    return;
  case 0x16:
    if ((r = func_005170E0(0,1)) == 1) {
      D_00AE8EE8 = r;
      EndFakeButtons();
      g_eventStep = 0x17;
    }
    return;
  case 0x17:
    D_00AE8EE8 = 1;
    if (EventMessages(D_00551058) == 1) g_eventStep = 0x18;
    return;
  case 0x18:
    D_00AE8EE8 = 0;
    BeginFakeButtons();
    if (func_005170B0(0,3)) g_eventStep = 0x19;
    return;
  case 0x19:
    if (Map01DemoWait(0x1e) == 1) g_eventStep = 0x1a;
    return;
  case 0x1a:
    if (Map01DemoPickCommand(FindEventActor(3),1,2)) g_eventStep = 0x1b;
    return;
  case 0x1b:
    if (Map01DemoClick(0x1e7,0xbc,1) == 1) g_eventStep = 0x1c;
    return;
  case 0x1c:
    if (Map01DemoClick(0x1e7,0xbc,1) == 1) g_eventStep = 0x1d;
    return;
  case 0x1d:
    if (func_005170B0(0,3) == 1) g_eventStep = 0x1e;
    return;
  case 0x1e:
    if (Map01DemoWait(0x1e) == 1) g_eventStep = 0x1f;
    return;
  case 0x1f:
    if (Map01DemoPickCommand(FindEventActor(3),2,1)) g_eventStep = 0x20;
    return;
  case 0x20:
    if ((r = func_005170E0(0,3)) == 1) {
      D_00AE8EE8 = r;
      EndFakeButtons();
      g_eventStep = 0x21;
    }
    return;
  case 0x21:
    D_00AE8EE8 = 1;
    if (Map01DemoWait(0x3c) == 1) g_eventStep = 0x22;
    return;
  case 0x22:
    D_00AE8EE8 = 1;
    if (EventMessages(D_00551068) == 1) g_eventStep = 0x23;
    return;
  case 0x23:
    D_00AE8EE8 = 0;
    BeginFakeButtons();
    func_00516C00();
    g_eventStep = 0x24;
    return;
  case 0x24:
    if (func_005170E0(1,0xe) == 1) g_eventStep = 0x25;
    return;
  case 0x25:
    func_00516C00();
    if (EventFocusUnit(0,2) == 1) g_eventStep = 0x26;
    return;
  case 0x26:
    if (Map01DemoWait(0x1e) == 1) g_eventStep = 0x27;
    return;
  case 0x27:
    D_00AE8EE8 = 1;
    EndFakeButtons();
    if (EventMessages(D_00551078) == 1) g_eventStep = 0x28;
    return;
  case 0x28:
    D_00AE8EE8 = 0;
    BeginFakeButtons();
    if (func_005170B0(0,2) == 1) g_eventStep = 0x29;
    return;
  case 0x29:
    if (Map01DemoWait(0x1e) == 1) g_eventStep = 0x2a;
    return;
  case 0x2a:
    if (Map01DemoPickCommand(FindEventActor(2),0,1)) g_eventStep = 0x2b;
    return;
  case 0x2b:
    if (Map01DemoClick(0x1dc,0xa0,1) == 1) g_eventStep = 0x2c;
    return;
  case 0x2c:
    if (func_00517080(0,2) == 1) g_eventStep = 0x2d;
    return;
  case 0x2d:
    if (Map01DemoClick(0x1dc,0xa0,1) == 1) g_eventStep = 0x2e;
    return;
  case 0x2e:
    if (func_005170B0(0,2) == 1) g_eventStep = 0x2f;
    return;
  case 0x2f:
    if (Map01DemoWait(0x1e) == 1) g_eventStep = 0x30;
    return;
  case 0x30:
    if (Map01DemoPickCommand(FindEventActor(2),2,3)) g_eventStep = 0x31;
    return;
  case 0x31:
    if (Map01DemoClick(0x1c8,0x98,1) == 1) g_eventStep = 0x32;
    return;
  case 0x32:
    if ((r = func_005170E0(0,2)) == 1) {
      D_00AE8EE8 = r;
      EndFakeButtons();
      g_eventStep = 0x33;
    }
    return;
  case 0x33:
    D_00AE8EE8 = 1;
    if (EventMessages(D_00551090) == 1) g_eventStep = 0x34;
    return;
  case 0x34:
    D_00AE8EE8 = 1;
    g_slgEventCursor = 0;
    EndFakeButtons();
    SlgEventDone();
    return;
  }
}
int Map01DemoStepCursor(short x,short y){
int GetGameTime(...);
int result=1;short xy[2];
int t=GetGameTime()>=g_map01DemoCursorStart ? GetGameTime()-g_map01DemoCursorStart : GetGameTime()-g_map01DemoCursorStart;
t=t*60/1000;
g_slgState.cursorX=g_map01DemoCursorFromX+g_map01DemoCursorVelX*t;
g_slgState.cursorY=g_map01DemoCursorFromY+g_map01DemoCursorVelY*t;
Map01DemoCursorPoint(xy);
if((g_map01DemoCursorVelX>=0&&xy[0]>=x)||(g_map01DemoCursorVelX<0&&xy[0]<=x))g_slgState.cursorX=(x-g_slgState.scrollX-320)<<16;else result=0;
if((g_map01DemoCursorVelY>=0&&xy[1]>=y)||(g_map01DemoCursorVelY<0&&xy[1]<=y))g_slgState.cursorY=(y-g_slgState.scrollY-240)<<16;else result=0;
return result;}

/* func_005169E8 was its predecessor's jump table, not a function */

void Map01StartDemoTurn(void)
{
  int Map01SetTurnOrder(...);
  int SlgStartTurn(...);
  Map01SetTurnOrder();
  SlgStartTurn(&g_slgFlags,0);
  g_slgMainState->mode = 0;   /* (the SLG's main task's mode) */
}

/* Reorders the SLG's turn order (g_slgOrder: pairs of shorts, the actor's index first): the actor each entry of
 * D_00550FA8 names (by side, character and its placement's +0x0A high byte, in play and flags 0x100 without 0x20)
 * goes to the entry's place in the order. */
void Map01SetTurnOrder(){extern short g_slgOrderCount;extern unsigned short g_slgOrder[];
short k=0;unsigned short key=g_map01OrderMoves[0].character;
if(g_map01OrderMoves[0].character>=0){SlgMapData* base=g_slgState.mapData;int off=0;
do{for(short i=0;i<g_slgOrderCount;++i){unsigned index=g_slgOrder[i*2];SlgActor* p=&g_slgState.actors[index];
if(key==(unsigned short)p->character&&(unsigned short)(unsigned char)p->side==(unsigned short)((OrderMove*)((char*)D_00550FA8+off))->side
&&(SLG_PLACEMENT_0A(base->units[p->kind])&0xff00)==(int)((OrderMove*)((char*)D_00550FA8+off))->placement0A
&&(p->flags&0x120)==0x100&&p->step!=255){
int target=((OrderMove*)((char*)D_00550FA8+off))->target;unsigned short* dest=&g_slgOrder[target*2];unsigned short temp=g_slgOrder[i*2];g_slgOrder[i*2]=*dest;*dest=temp;base=g_slgState.mapData;break;}}
++k;off=k*8;key=((OrderMove*)((char*)D_00550FA8+off))->character;}while((short)key>=0);}}   /* (the entry by its byte offset, as the game's) */

void func_00516C00(void) {
}

void Map01ResetDemoClick(void) {
    
    g_map01DemoClickStep = 0;
}

int Map01DemoClick(int a,int b,int c) {
int GetSystemData(...);
int Map01DemoMoveCursor(...);
int PressFakeButton(...);
int EventWait(...);

int result=0;
GetSystemData();
func_00516C00();
switch(g_map01DemoClickStep){
case 0:if(Map01DemoMoveCursor(a*2,b*2,c*2)==1){
PressFakeButton(0);
g_map01DemoClickStep=1;

}
break;
case 1:if(EventWait(60)==1){
g_map01DemoClickStep=0;
result=1;

}
break;

}
return result;

}

int Map01DemoMoveCursor(int a,int b,int c) {

int Map01DemoStartCursorMove(...);

int Map01DemoStepCursor(...);

int GetGameTime(...);
int result=0;
switch(g_map01DemoMoveStep){
case 0:Map01DemoStartCursorMove(a,b,c);
g_map01DemoMoveStep=1;
g_map01DemoCursorFromX=g_slgState.cursorX;
g_map01DemoCursorFromY=g_slgState.cursorY;
g_map01DemoCursorStart=GetGameTime();
break;
case 1:if(Map01DemoStepCursor(a,b)==1){
g_map01DemoMoveStep=0;
result=1;
}
break;
}
return result;
}

void Map01DemoStartCursorMove(int a,int b,short c) {int Map01DemoCursorPoint(...);int GetVelocity(...);short xy[4];Map01DemoCursorPoint(xy);GetVelocity(&g_map01DemoCursorVelX,(int)(short)(a-xy[0])<<16,(int)(short)(b-xy[1])<<16,(int)c<<16);}

void Map01DemoCursorPoint(short *p) {*p=(short)(g_slgState.cursorX>>16)+g_slgState.scrollX+320;p[1]=(g_slgState.cursorY>>16)+*(int*)&g_slgState.scrollY+240;}   /* (the scroll y read as 32 bits, as the game's) */

void Map01ResetDemoPick(void) {
    
    g_map01DemoPickStep = 0;
}

int Map01DemoPickCommand(int p,int a,int b){
int GetSystemData(...),Map01DemoCommandPoint(...),EventWait(...),PressFakeButton(...);

int result=0;int xy[2];
GetSystemData();func_00516C00();
switch(g_map01DemoPickStep){
case 0:Map01DemoCommandPoint(xy,p,a,0);if(Map01DemoMoveCursor(xy[0]>>16,xy[1]>>16,1)==1)g_map01DemoPickStep=1;break;
case 1:Map01DemoCommandPoint(xy,p,a,b);if(Map01DemoMoveCursor(xy[0]>>16,xy[1]>>16,1)==1)g_map01DemoPickStep=2;break;
case 2:if(EventWait(30))g_map01DemoPickStep=3;break;
case 3:PressFakeButton(0);result=1;g_map01DemoPickStep=0;break;
}return result;
}

void Map01DemoCommandPoint(int *out,SlgActor *actor,signed char a,signed char b) {
int tx=g_slgState.scrollX+432;
int ty=g_slgState.scrollY+352;
int x=actor->x-tx*65536;
int y=actor->y-ty*65536-actor->height;
if(x<-0x1400000)x=-0x1400000;
else if(x>0x600000)x=0x600000;
if(y-0x600000<-0xf00000)y=-0x900000;
else if(y>0xB00000)y=0xB00000;
short *q=D_00550FFC[a]+b*2;
int yy=q[1];
int xx=q[0];
y+=(yy+g_slgState.scrollY+248)<<16;
x+=(xx+g_slgState.scrollX+344)<<16;
out[0]=x;
out[1]=y;
}
int Map01DemoWait(int a) {int EventWait(...);func_00516C00();return EventWait(a);}

int func_00517080(int a,int b) {int FindEventActor(...);int result=0;func_00516C00();SlgActor *p=(SlgActor*)FindEventActor(b);if(p && (p->state==0 || p->state==8)) result=1;return result;}

int func_005170B0(int a,int b) {int result=0;if(func_00517080(a,b) && g_slgMainState->mode==17)result=1;return result;}

int func_005170E0(int a,int b){int SlgIsTurnActorSideUnitType(...);int result=0;if(func_00517080(a,b)&&!SlgIsTurnActorSideUnitType((int)(short)a,(int)(short)b)&&g_slgMainState->mode!=16)result=1;return result;}

void Map01Event117(void)
{
  extern int g_eventStep; extern int g_slgScrollHold;
  int SlgIsSideOut(int); int SlgSetActorState(void*,int); int EventWait(int); int EventMessage(int,int); int EventMessages(const EventLine*); void SlgEventDone(void);
  int i;
  int n;
  switch(g_eventStep) {
  case 0:
    if (SlgIsSideOut(2) == 1) g_eventStep = 1;
    break;
  case 1:
    n = 0;
    for (i = 0; i < (unsigned short)*(int*)&g_slgState.actorCount; i++) {   /* (the count read as 32 bits, as the game's) */
      if (g_slgState.actors[i].side == 1 && g_slgState.actors[i].step != 0xff) {
        SlgSetActorState(&g_slgState.actors[i], 0xf);
        n++;
      }
    }
    g_eventStep = n ? 2 : 3;
    return;
  case 2:
    if (EventWait(0xb4) == 1) { g_eventStep = 3; return; }
    break;
  case 3:
    if (EventMessage(0x106, 0xbc4) == 1) { g_eventStep = 4; return; }
    break;
  case 4:
    if (EventWait(0x78) == 1) { g_eventStep = 5; return; }
    break;
  case 5:
    if (EventMessages(D_00526BB4) == 1) { g_eventStep = 6; return; }
    break;
  case 6:
    g_slgScrollHold = 1;
    SlgEventDone();
    return;
  }
}

void Map01Event119(int a){
int PlayMessages(...);

PlayMessages(a,D_00526BC4);
}

void Map01Event120(int a){
int PlayMessages(...);

PlayMessages(a,D_00526BCC);
}

void Map01Event400(void)
{
  extern int g_eventStep, D_00AF2584;
  
  int func_004CF320(...),EventFocusUnit(...),EventWait(...),EventMessages(...),EventLips(...),EventAddTrust(...),SlgPlaySe(...),SlgEventDone(...);
  int r;
  switch (g_eventStep) {
  case 0: func_004CF320(); g_eventStep = 1; return;
  case 1: if (EventFocusUnit(0,1) == 1) g_eventStep = 2; return;
  case 2: if (EventWait(0x1e) == 1) g_eventStep = 3; return;
  case 3: if (func_004CF320() == 1) g_eventStep = 4; return;
  case 4: if (EventMessages(D_00526BD4) == 1) g_eventStep = 5; return;
  case 5: if (EventLips(0xea7e,0xf0) == 1) g_eventStep = 6; return;
  case 6:
    switch (D_00AF2584) {
    case 1: g_eventStep = 7; return;
    case 2: g_eventStep = 9; return;
    case 3: g_eventStep = 11; return;
    default: g_eventStep = 13; return;
    }
  case 7:
    r = EventMessages(D_00526BE4);
    if (r == 1) { EventAddTrust(r,-2); SlgPlaySe(0x15); g_eventStep = 8; }
    return;
  case 8: if (EventMessages(D_00526BEC) == 1) g_eventStep = 15; return;
  case 9:
    r = EventMessages(D_00526BF4);
    if (r == 1) { EventAddTrust(r,5); SlgPlaySe(0x14); g_eventStep = 10; }
    return;
  case 10: if (EventMessages(D_00526BFC) == 1) g_eventStep = 15; return;
  case 11: if (EventMessages(D_00526C04) == 1) g_eventStep = 12; return;
  case 12: if (EventMessages(D_00526C0C) == 1) g_eventStep = 15; return;
  case 13:
    r = EventMessages(D_00526C14);
    if (r == 1) { EventAddTrust(r,-2); SlgPlaySe(0x15); g_eventStep = 14; }
    return;
  case 14: if (EventMessages(D_00526C1C) == 1) g_eventStep = 15; return;
  case 15: SlgEventDone(); return;
  }
}

void Map01Event600(int a){
int PlayMostTrustedRemark(...);

PlayMostTrustedRemark(a,D_00526C24);
}
void Map01Event601(int arg){ void PlayUnitRemark(int,int,const void*); PlayUnitRemark(arg,1,D_00526C5C); }
void Map01Event602(int a){ int PlayUnitRemark(...);PlayUnitRemark(a,2,D_00526C70);}
void Map01Event603(int a){ int PlayUnitRemark(...);PlayUnitRemark(a,3,D_00526C84);}
void Map01Event500(int arg){ PlayUnitOutRemark(arg,1,D_00526C98); }
void Map01Event501(int a){PlayUnitOutRemark(a,2,D_00526CA4);}
void Map01Event502(int a){PlayUnitOutRemark(a,3,D_00526CB0);}
void Map01Event520(int a){PlayActorRemark(a,0x1e,0xd0a);}

void Map01Event521(int a){PlayActorRemark(a,0x4b,0xd0b);}

void Map01Event522(int a){PlayActorRemark(a,0x6f,0xd0c);}

void Map01Event525(int a){PlayActorRemark(a,0xd2,0xd0d);}
void Map01Event530(int a){PlayMessageAddTrust(a,0x1e,0x7e8);}

void Map01Event531(int a){PlayMessageAddTrust(a,0x4b,0x7fe);}

void Map01Event532(int a0) {
    int PlayMessageAddTrust(...);
    PlayMessageAddTrust(a0, 110, 2068);
}

void Map01Event535(int a){void PlayMessageAddTrust(int,int,int);PlayMessageAddTrust(a,0xd2,0x842);}

void Map01Event116() {
 extern int g_eventStep;
 int EventWait(int); int EventMessage(int,int); void SlgEventDone(void);
 void SlgPlayBgm(int); void EventLoadBg(int); void EventFreeBg();
 switch(g_eventStep) {
 case 0: SlgPlayBgm(0x10); g_eventStep++; return;
 case 1: g_eventStep += EventWait(0xf0); return;
 case 2: g_eventStep += EventMessage(0x106, 0xbc1); return;
 case 3: EventLoadBg(0xc9); g_eventStep++;
 case 4: g_eventStep += EventMessage(0x104, 0xbc2); return;
 case 5: EventFreeBg(); g_eventStep++; return;
 case 6: SlgEventDone(); return;
 }
}

void Map01Event118(void)
{
  extern int g_eventStep;
  extern int g_slgScrollHold;
  
  int EventWait(...),EventMessage(...),EventSlideInBg(...);
  int SlgPlayBgm(...),SlgStartGameWin(),SlgEventDone();
  switch (g_eventStep) {
  case 0:
    g_slgScrollHold = 0;
    D_00B2FDCA = (short)0xfec0;
    D_00B2FDB0 = 2;
    D_00B2FE26 = 0;
    SlgPlayBgm(0x12);
    g_eventStep++;
    return;
  case 1:
    g_eventStep += EventWait(0xf0);
    return;
  case 2:
    if (EventMessage(0x1e,0xba) == 1) { g_eventStep++; return; }
    break;
  case 3:
    if (EventSlideInBg(0x65) == 1) { g_eventStep++; return; }
    break;
  case 4:
    g_eventStep += EventMessage(0x1e,0xbb);
    return;
  case 5:
    SlgStartGameWin();
    SlgEventDone();
    return;
  }
}

/* The unit 0x72's proc: its anime shown at pos. */
void Map01Unit72Proc(SlgActor* actor, int* pos){int SlgMoveAnime(...);SlgMoveAnime(actor->anime->handle,pos);}
/* Map 01's scene: hands its events to the SLG's event check (SlgStartEvents) and its units' procs to SetEventActorProcs;
   EventPlayMusic first (with an id of the map's: unclear). */
void StartMap01Events(void)
{
    void EventPlayMusic(int);
    void SlgStartEvents(const EventEntry* events);
    void SetEventActorProcs(void (**procs)());
    EventPlayMusic(6);
    SlgStartEvents(g_map01Events);
    SetEventActorProcs(g_map01UnitProcs);
}
