/* 45 functions from 0x004F8C70 to 0x004FAE60: map 17's battle scene (SAKURA2/MAP/MAP17; its scenes EVS17nnn) (g_map17Events; StartMap17Events starts them), its script functions first, then Map17WarpUnitProc (in g_map17UnitProcs) and the three functions it calls. One original object: its data is its C's. */
#include "common.h"
#include "scene.h"
#include "event.h"
#include "slg.h"

/* (region G's; they take an unused first parameter: the event's) */
extern "C" void PlayUnitOutRemark(int,int,const EventLine*);
extern "C" void PlayUnitRemark(int,int,const EventLine*);
extern "C" void PlayActorRemark(int,int,int);
extern "C" void PlayMostTrustedRemark(int,const EventLine*);
extern "C" void PlayMessageAddTrust(int,int,int);

void Map17Event120(void);
void Map17Event130(void);
void Map17GrowingUnitProc(SlgActor* actor, SlgPoint* pos);
void Map17Event140(void);
void Map17Event150(void);
void Map17Event155();
void Map17Event160(void);
void Map17Event170(void);
void Map17Event180(void);
void Map17Event190(void);
void Map17Event200(void);
void Map17Event410(void);
void Map17Event500(int event);
void Map17Event501(int event);
void Map17Event502(int event);
void Map17Event503(int event);
void Map17Event504(int event);
void Map17Event505(int event);
void Map17Event610(int event);
void Map17Event611(int event);
void Map17Event612(int event);
void Map17Event613(int event);
void Map17Event614(int event);
void Map17Event615(int event);
void Map17Event616(int event);
void Map17Event520(int event);
void Map17Event521(int event);
void Map17Event522(int event);
void Map17Event523(int event);
void Map17Event524(int event);
void Map17Event525(int event);
void Map17Event530(int event);
void Map17Event531(int event);
void Map17Event532(int event);
void Map17Event533(int event);
void Map17Event534(int event);
void Map17Event535(int event);
void Map17FrontUnitProc(SlgActor* actor, SlgPoint* pos);
void Map17WarpUnitProc(SlgActor* actor, SlgPoint* pos);
void func_00518BD0();
void EventUnitPlaceAndPlayOnceProc();
void EventUnitPlaceAndPlayOnceDepthDown();
void func_00519080();
void func_005191A0();
void func_00519210();
void func_00519280();
extern char D_0054B0E4[], D_0054B0F4[], D_0054B104[], D_0054B114[], D_0054B124[], D_0054B134[], D_0054B144[], D_0054B15C[], D_0054B16C[], D_0054B178[], D_0054B184[], D_0054B190[], D_0054B19C[], D_0054B1A8[], D_0054B1B4[], D_0054B1C0[], D_0054B1CC[], D_0054B1D8[], D_0054B1E4[], D_0054B1F0[], D_0054B218[], D_0054B224[], D_0054B230[], D_0054B23C[], D_0054B248[], D_0054B254[], D_0054B260[], D_0054B27C[], D_0054B310[], D_0054CE5C[], D_0054CE64[], D_0054CE6C[], D_0054CE84[];   /* conditions of earlier scenes */

EventLine D_0054DE18[3] = {
    {15, 10001}, {289, 3175}, {-1, 0},
};
EventLine D_0054DE24[3] = {
    {18, 10003}, {33, 3179}, {-1, 0},
};
short D_0054DE30[4] = {   /* Map17Event150's units for EventFadeInActors: pairs of bytes, type 0x11 and placements 0x0d-0x10 */
    3345, 3601, 3857, 4113,
};
EventLine D_0054DE38[3] = {
    {233, 10012}, {233, 10013}, {-1, 0},
};
EventLine D_0054DE44[3] = {
    {233, 10014}, {11, 10015}, {-1, 0},
};
EventLine D_0054DE50[3] = {
    {14, 10006}, {14, 10007}, {-1, 0},
};
void (*g_map17UnitProcs[30])() = {
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())func_00519280,
    (void (*)())func_00518BD0,
    (void (*)())Map17GrowingUnitProc,
    (void (*)())Map17WarpUnitProc,
    (void (*)())EventUnitPlaceAndPlayOnceProc,
    (void (*)())Map17FrontUnitProc,
    (void (*)())func_005191A0,
    (void (*)())func_00519210,
    (void (*)())func_00519080,
    (void (*)())func_00519080,
    (void (*)())func_00519080,
    (void (*)())EventUnitPlaceAndPlayOnceProc,
    (void (*)())EventUnitPlaceAndPlayOnceProc,
    (void (*)())EventUnitPlaceAndPlayOnceProc,
    (void (*)())EventUnitPlaceAndPlayOnceProc,
    (void (*)())EventUnitPlaceAndPlayOnceProc,
    (void (*)())EventUnitPlaceAndPlayOnceProc,
    (void (*)())EventUnitPlaceAndPlayOnceProc,
    (void (*)())EventUnitPlaceAndPlayOnceProc,
    (void (*)())EventUnitPlaceAndPlayOnceProc,
    (void (*)())EventUnitPlaceAndPlayOnceProc,
    (void (*)())EventUnitPlaceAndPlayOnceProc,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
};
int D_0054DED4[7] = {   /* (nothing refers to it by its address) */
    0, 1, 93, 95486839, 32, 0, 0,
};
/* (the conditions are char arrays: see text_004E1350) */
char D_0054DEF0[] = "F(905);";
char D_0054DEF8[] = "HGU(GBO,USF,0);";
char D_0054DF08[] = "NG(GZA)|F(199);";
const EventLine D_00521620[3] = {
    {11, 60020}, {303, 60030}, {-1, 0},
};
const EventLine D_0052162C[3] = {
    {36, 2029}, {36, 2027}, {31, 2028},
};
const EventLine D_00521638[3] = {
    {81, 2051}, {81, 2049}, {76, 2050},
};
const EventLine D_00521644[3] = {
    {117, 2073}, {117, 2071}, {112, 2072},
};
const EventLine D_00521650[3] = {
    {162, 2097}, {162, 2095}, {162, 2096},
};
const EventLine D_0052165C[3] = {
    {144, 2142}, {144, 2140}, {144, 2141},
};
const EventLine D_00521668[3] = {
    {216, 2119}, {216, 2117}, {216, 2118},
};
const EventLine D_00521674[14] = {
    {0, 0}, {0, 0}, {30, 2025}, {30, 2026}, {75, 2047}, {75, 2048}, {111, 2069}, {111, 2070}, {156, 2093},
    {156, 2094}, {210, 2115}, {210, 2116}, {138, 2138}, {138, 2139},
};
const EventLine D_005216AC[5] = {
    {36, 2023}, {30, 2022}, {29, 2019}, {29, 2020}, {29, 2021},
};
const EventLine D_005216C0[5] = {
    {81, 2045}, {75, 2044}, {74, 2041}, {75, 2042}, {74, 2043},
};
const EventLine D_005216D4[5] = {
    {117, 2067}, {111, 2066}, {110, 2063}, {110, 2064}, {110, 2065},
};
const EventLine D_005216E8[5] = {
    {159, 2091}, {156, 2090}, {155, 2087}, {155, 2088}, {155, 2089},
};
const EventLine D_005216FC[5] = {
    {216, 2113}, {210, 2112}, {209, 2109}, {209, 2110}, {209, 2111},
};
const EventLine D_00521710[6] = {
    {144, 2136}, {138, 2135}, {137, 2132}, {137, 2133}, {137, 2134}, {0, 0},
};
const EventEntry g_map17Events[37] = {
    {17120, 0x8000, "", "", {120, 0}, "", {120, 0}, {0, 0}, Map17Event120},
    {17130, 0x8000, "", D_0054CE84, {130, 0}, "", {130, 0}, {0, 0}, Map17Event130},
    {17140, 0x8000, "", D_0054CE6C, {140, 0}, "", {140, 0}, {0, 0}, Map17Event140},
    {17150, 0x8000, "", D_0054CE64, {150, 0}, "", {150, 0}, {0, 0}, Map17Event150},
    {17155, 0x8000, "", D_0054B310, {155, 0}, "", {155, 0}, {0, 0}, Map17Event155},
    {17160, 0x8000, "", D_0054DF08, {160, 0}, "", {160, 0}, {0, 0}, Map17Event160},
    {17170, 0x8000, "", D_0054DEF8, {170, 0}, "", {170, 0}, {0, 0}, Map17Event170},
    {17180, 0x2, "", D_0054B27C, {180, 160}, "", {180, 0}, {190, 0}, Map17Event180},
    {17190, 0x2, "", D_0054B27C, {190, 160}, "", {190, 0}, {180, 0}, Map17Event190},
    {17200, 0x2, D_0054CE5C, D_0054B27C, {0, 0}, "", {0, 0}, {0, 0}, Map17Event200},
    {17410, 0x4, "", D_0054DEF0, {410, 0}, "", {410, 0}, {0, 0}, Map17Event410},
    {17500, 0x8000, "", D_0054B260, {500, 0}, D_0054B254, {500, 0}, {0, 0}, (void (*)())Map17Event500},
    {17501, 0x8000, "", D_0054B248, {501, 0}, D_0054B254, {501, 0}, {0, 0}, (void (*)())Map17Event501},
    {17502, 0x8000, "", D_0054B23C, {502, 0}, D_0054B254, {502, 0}, {0, 0}, (void (*)())Map17Event502},
    {17503, 0x8000, "", D_0054B230, {503, 0}, D_0054B254, {503, 0}, {0, 0}, (void (*)())Map17Event503},
    {17504, 0x8000, "", D_0054B224, {504, 0}, D_0054B254, {504, 0}, {0, 0}, (void (*)())Map17Event504},
    {17505, 0x8000, "", D_0054B218, {505, 0}, D_0054B254, {505, 0}, {0, 0}, (void (*)())Map17Event505},
    {17520, 0x4, "", D_0054B1F0, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map17Event520},
    {17521, 0x4, "", D_0054B1E4, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map17Event521},
    {17522, 0x4, "", D_0054B1D8, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map17Event522},
    {17523, 0x4, "", D_0054B1CC, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map17Event523},
    {17524, 0x4, "", D_0054B1C0, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map17Event524},
    {17525, 0x4, "", D_0054B1B4, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map17Event525},
    {17530, 0x10, "", D_0054B1A8, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map17Event530},
    {17531, 0x10, "", D_0054B19C, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map17Event531},
    {17532, 0x10, "", D_0054B190, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map17Event532},
    {17533, 0x10, "", D_0054B184, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map17Event533},
    {17534, 0x10, "", D_0054B178, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map17Event534},
    {17535, 0x10, "", D_0054B16C, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map17Event535},
    {17610, 0x8, "", D_0054B15C, {0, 0}, D_0054B144, {0, 0}, {0, 0}, (void (*)())Map17Event610},
    {17611, 0x8, "", D_0054B134, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map17Event611},
    {17612, 0x8, "", D_0054B124, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map17Event612},
    {17613, 0x8, "", D_0054B114, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map17Event613},
    {17614, 0x8, "", D_0054B104, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map17Event614},
    {17615, 0x8, "", D_0054B0F4, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map17Event615},
    {17616, 0x8, "", D_0054B0E4, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map17Event616},
    {0, 0, 0, 0, {0, 0}, 0, {0, 0}, {0, 0}, 0},
};

int g_map17GrowStart = 0;   /* Map17Event130: when unit 0x59 started growing */
int D_00B0E2C4 = 0;   /* (nothing refers to it by its address) */
int g_map17WarpSpeed = 0;   /* the warp's speed at its step's start (the anime's wait) */
int D_00B0E2CC[4] = {0};   /* (nothing refers to it by its address) */
SlgActor* g_map17Flier = 0;   /* unit 0x59, flying */
int g_map17GrowScaleX = 0;   /* unit 0x59's scale: x, y (16.16) */
int g_map17GrowScaleY = 0;
int g_map17BuildingFrames = 0;   /* Map17Event120: frames counted while units 0x69- appear */
int D_00B0E2EC = 0;   /* (nothing refers to it by its address) */
unsigned char g_map17FadeFrames = 0;   /* the warp's fade: its frames */
char D_00B0E2F1 = 0;   /* (nothing refers to it by its address) */
short D_00B0E2F2 = 0;   /* (nothing refers to it by its address) */
int D_00B0E2F4 = 0;   /* (nothing refers to it by its address) */
int g_map17WarpScaleX = 0;   /* the warp's scale: x, y (16.16) */
int g_map17WarpScaleY = 0;
int D_00B0E300 = 0;   /* (nothing refers to it by its address) */
unsigned char g_map17WarpStep = 0;   /* the warp's step, Map17Event130's and Map17WarpUnitProc's turns (0-6) */
char D_00B0E305 = 0;   /* (nothing refers to it by its address) */
short D_00B0E306 = 0;   /* (nothing refers to it by its address) */
int D_00B0E308 = 0;   /* (nothing refers to it by its address) */
char D_00B0E30C = 0;   /* (nothing refers to it by its address) */
char D_00B0E30D = 0;   /* (zeroed by the warp's fade; nothing reads it here) */
short g_map17BuildingCount = 0;   /* Map17Event120: the units 0x69- shown */
int g_map17FlyToX = 0;   /* where unit 0x59 flies to: 16.16, then pixels */
int g_map17FlyToY = 0;
int g_map17FlyStepX = 0;   /* its step a frame: x, y (16.16) */
int g_map17FlyStepY = 0;
int g_map17WarpFromScaleX = 0;   /* the warp's scale at its step's start: x, y */
int g_map17WarpFromScaleY = 0;
int D_00B0E328[2] = {0};   /* (nothing refers to it by its address) */
int g_map17FlashStep = 0;   /* Map17FlashTwice's step */
int D_00B0E334[2] = {0};   /* (nothing refers to it by its address) */


/* The commands the events use that event.h doesn't declare (or declares otherwise), as the events call them. */
extern short g_slgOrderCount;
extern int D_00AF2584;   /* the choice EventLips gave: 1, 2 or another */
int func_004CE9F0(int);
int func_004CE9E0(int type);
int EventFadeInFromBlack();
int EventLoadPcm(const char* name);
int EventPlaySound(int);
int EventPlaceUnitOf(unsigned short type, int b);
int func_004D0B40(int type, int b);
int EventFadeInActors(char* list, int count);
int EventFadeOutActor(SlgActor* actor);
int ResetBlinkOutEnemies();
int EventBlinkOutEnemies();
int func_004CF320();
int EventLips(int message, int frames);
int SlgGetEventFlag(int flag);
void SlgSetEventFlag(int flag);
void SlgStartGameWin();
void SlgEventDone();
int SlgPlayBgm(int);
void SlgPlaySe(int);
void SlgSetActorState(SlgActor* actor, int state);
int GetGameTime();
void SlgFadeToWhite(int);   /* a fade to white (SlgStartFade 0 to 256) */
void SlgFadeFromWhite(int);   /* and back */
/* The anime calls of the procs (region E's), as the procs call them. */
void SlgSetAnimeBank(SlgAnime* anime, int bank);
void SlgSetAnimePos(SlgAnime* anime, SlgPoint* pos);
void SlgSetAnimeFlags(SlgAnime* anime, int bits);   /* sets bits of its flags */
void SlgRestartActorAnime(SlgActor* actor, int mode);
void SlgMoveAnime(int handle, SlgPoint* pos);   /* moves an animation to pos */
void SlgScaleAnime(int handle, int* scale);      /* its scale: x, y (16.16) */
void SlgSetAnimeHandleDepth(int handle, int depth);       /* its drawing order */
void SlgSetAnimeAlpha(SlgAnime* anime, int alpha);  /* its alpha */
int SlgFxMul(int a, int b);
void EventUnitPlaceAndPlayOnce(SlgActor* actor, SlgPoint* pos, short depth);
int Map17FlashTwice();
void func_004F9D80(int, int, int);
void Map17StartWarpFade(SlgActor* actor);
int Map17WarpFade(SlgActor* actor);
void Map17EndWarpFade(SlgActor* actor);

/* EVS17120.BIN (SEBE09.ALL): the opening. Units 0x5d-0x61 on the map; a picture (0xd2) and a line; then, at
   three places the view goes to (each after a double flash, Map17FlashTwice), units 0x62-0x67 appear one after the
   other and take others away; then (BUILDING.PCM) the units 0x69-0x6c appear 8 frames apart; the view goes to the
   Flower Division, whose seven units (0x50-0x56) arrive and are put in play. */
void Map17Event120(void)
{
  /* (the types shorts here: the loops pass i and i + 7 converted, as the game's; event.h's int makes them count
     in a register of their own) */
  void ClearEventActorFlags(short type, int bits);
  void SetEventActorFlags(short type, int bits);
  short i;
  SlgActor* actor;

  switch (g_eventStep) {
  case 0:
    func_004CE9F0(0x4f100);
    for (i = 0; i <= 0xd; i++)
      ClearEventActorFlags(i, 0x80);
    EventAddActors(0x5d);
    EventAddActors(0x5e);
    EventAddActors(0x5f);
    EventAddActors(0x60);
    EventAddActors(0x61);
    g_eventStep = 1;
    break;
  case 1:
    EventLoadAll("SEBE09.ALL");
    g_eventStep = 2;
    break;
  case 2:
    if (EventLoadAll("SEBE09.ALL") == 1) g_eventStep = 3;
    break;
  case 3:
    g_eventStep = 4;
    break;
  case 4:
    if (EventLoadBin("EVS17120.BIN", 0x60c0000) == 1) g_eventStep = 5;
    break;
  case 5:
    if (EventFadeInFromBlack() == 1) g_eventStep = 6;
    break;
  case 6:
    if (EventWait(0x3c) == 1) {
      EventLoadBg(0xd2);
      g_eventStep = 7;
    }
    break;
  case 7:
    if (EventMessage(0x131, 0xc65) == 1) {
      EventFreeBg();
      g_eventStep = 8;
    }
    break;
  case 8:
    if (EventWait(0x1e) == 1) g_eventStep = 9;
    break;
  case 9:
    if (Map17FlashTwice() == 1) g_eventStep = 10;
    break;
  case 10:
    if (EventScrollTo(0x4d80000, 0x2ec0000, 0x100000) == 1) {
      EventAddActors(0x62);
      g_eventStep = 0xb;
    }
    break;
  case 0xb:
    if (EventWait(0x1e) == 1) {
      EventAddActors(99);
      SlgPlaySe(0x87);
      g_eventStep = 0xc;
    }
    break;
  case 0xc:
    if (EventWait(10) == 1) {
      EventRemoveActors(0x62);
      EventRemoveActors(0x60);
      g_eventStep = 0xd;
    }
    break;
  case 0xd:
    if (EventWait(0x3c) == 1) {
      EventRemoveActors(99);
      g_eventStep = 0xe;
    }
    break;
  case 0xe:
    if (Map17FlashTwice() == 1) {
      EventAddActors(100);
      g_eventStep = 0xf;
    }
    break;
  case 0xf:
    if (EventWait(0x1e) == 1) {
      EventAddActors(0x65);
      SlgPlaySe(0x87);
      g_eventStep = 0x10;
    }
    break;
  case 0x10:
    if (EventWait(10) == 1) {
      EventRemoveActors(100);
      EventRemoveActors(0x61);
      g_eventStep = 0x11;
    }
    break;
  case 0x11:
    if (EventWait(0x3c) == 1) g_eventStep = 0x12;
    break;
  case 0x12:
    if (Map17FlashTwice() == 1) g_eventStep = 0x13;
    break;
  case 0x13:
    if (EventScrollTo(0x5780000, 0x2d00000, 0x100000) == 1) {
      EventAddActors(0x66);
      EventRemoveActors(0x65);
      g_eventStep = 0x14;
    }
    break;
  case 0x14:
    if (EventWait(0x1e) == 1) {
      EventAddActors(0x67);
      SlgPlaySe(0x87);
      g_eventStep = 0x15;
    }
    break;
  case 0x15:
    if (EventWait(10) == 1) {
      EventRemoveActors(0x66);
      EventRemoveActors(0x5f);
      g_eventStep = 0x16;
    }
    break;
  case 0x16:
    if (EventWait(0x3c) == 1) g_eventStep = 0x17;
    break;
  case 0x17:
    if (Map17FlashTwice() == 1) {
      EventLoadPcm("BUILDING.PCM");
      g_eventStep = 0x18;
    }
    break;
  case 0x18:
    if (EventScrollTo(0x5440000, 0x2600000, 0x100000) == 1) {
      EventAddActors(0x68);
      EventRemoveActors(0x67);
      g_eventStep = 0x19;
    }
    break;
  case 0x19:
    if (EventWait(0x1e) == 1) {
      g_map17BuildingCount = 0;
      g_map17BuildingFrames = 0;
      g_eventStep = 0x1a;
    }
    break;
  case 0x1a:
    if (EventLoadPcm("BUILDING.PCM") == 1) g_eventStep = 0x1b;
    break;
  case 0x1b:
    if ((g_map17BuildingFrames++ & 7) == 0) {
      SlgPlaySe(0x87);
      EventAddActors(g_map17BuildingCount + 0x69);
      if (++g_map17BuildingCount >= 4) g_eventStep = 0x1c;
    }
    break;
  case 0x1c:
    if (EventWait(10) == 1) {
      EventPlaySound(0x133);
      EventRemoveActors(0x68);
      EventRemoveActors(0x5e);
      g_eventStep = 0x1d;
    }
    break;
  case 0x1d:
    if (EventWait(0x3c) == 1) g_eventStep = 0x1e;
    break;
  case 0x1e:
    if (EventScrollTo(0x5800000, 0x1900000, 0x80000) == 1) {
      EventRemoveActors(0x67);
      g_eventStep = 0x1f;
    }
    break;
  case 0x1f:
    if (EventWait(0x3c) == 1) {
      SlgPlaySe(0x86);
      for (i = 0; i < 7; i++)
        EventAddActors(i + 0x50);
      g_eventStep = 0x20;
    }
    break;
  case 0x20:
    if (EventWait(0xf) == 1) {
      for (i = 0; i < 7; i++) {
        SetEventActorFlags(i + 7, 0x80);
        actor = FindUnitActor(0, i);
        SlgSetActorState(actor, 0);
      }
      g_eventStep = 0x21;
    }
    break;
  case 0x21:
    if (EventMessage(0xb, 0xc5b) == 1) {
      for (i = 0; i < 7; i++)
        EventRemoveActors(i + 0x50);
      g_eventStep = 0x22;
    }
    break;
  case 0x22:
    if (EventMessage(0xf, 10000) == 1)
      SlgEventDone();
    break;
  }
}

/* Two flashes to white and back (SlgStartFade), with sounds 284 and 288, 30 frames apart; 1 (and ready again)
   30 frames after the second. */
int Map17FlashTwice()
{
  int result = 0;
  switch (g_map17FlashStep) {
  case 0: SlgFadeToWhite(0); SlgPlaySe(284); goto next;
  case 3: if (EventWait(30) == 1) ++g_map17FlashStep; break;
  case 4: SlgFadeToWhite(0); SlgPlaySe(288); next: ++g_map17FlashStep; break;
  case 1: case 5: if (EventWait(4) == 1) ++g_map17FlashStep; break;
  case 2: case 6: SlgFadeFromWhite(0); ++g_map17FlashStep; break;
  case 7: if (EventWait(30) == 1) { result = 1; g_map17FlashStep = 0; } break;
  }
  return result;
}

/* EVS17130.BIN (AURA.PCM, SEBE09.ALL): unit 0x57 is lifted (192 pixels); a picture (0xd3) and lines; then the warp
   of unit 0x5a, which its proc (Map17WarpUnitProc) plays in steps with this event through g_map17WarpStep (1: it
   squeezes away, 3: it comes back, 5: it fades out); then twice unit 0x59 grows (its proc Map17GrowingUnitProc, 64 frames) and
   flies, 1/32 of the way a frame, to 40 pixels above Ogami's unit (0, 0), where 0x5b appears. */
void Map17Event130(void)
{
  int* position;
  int t;

  switch (g_eventStep) {
  case 0:
    func_004CE9F0(0x4f100);
    EventLoadBin("EVS17130.BIN", 0x60c0000);
    g_map17WarpStep = 0;
    g_eventStep = 1;
    return;
  case 1:
    g_eventStep = 2;
    return;
  case 2:
    t = EventLoadBin("EVS17130.BIN", 0x60c0000);
    if (t == 1) {
      EventAddActors(0x5a);
      EventAddActors(0x57);
      EventLoadAll("SEBE09.ALL");
      g_eventStep = 3;
      return;
    }
    break;
  case 3: {
    SlgActor* actor = FindEventActor(0x57);
    if (actor->height == 0) {
      actor->height = 0xc00000;
      actor->y = actor->y + 0xc00000;
    }
    t = EventScrollTo(0x2b00000, 0x1800000, 0x100000);
    if (t == 1) {
      g_eventStep = 4;
      return;
    }
    break;
  }
  case 4:
    t = EventWait(0x1e);
    if (t == 1) {
      EventLoadBg(0xd3);
      g_eventStep = 5;
      return;
    }
    break;
  case 5:
    t = EventMessages(D_0054DE18);
    if (t == 1) {
      EventFreeBg();
      func_004CE9E0(0x5a);
      func_004CE9E0(0x57);
      g_eventStep = 6;
      return;
    }
    break;
  case 6:
    t = EventScrollTo(0x5800000, 0x1900000, 0x100000);
    if (t == 1) {
      g_eventStep = 7;
      return;
    }
    break;
  case 7:
    t = EventMessage(0xf, 0x2712);
    if (t == 1) {
      EventLoadPcm("AURA.PCM");
      g_eventStep = 8;
      return;
    }
    break;
  case 8:
    t = EventScrollTo(0x2b00000, 0x1800000, 0x100000);
    if (t == 1) {
      g_eventStep = 9;
      return;
    }
    break;
  case 9:
    t = EventMessage(0x121, 0xc69);
    if (t == 1) {
      g_eventStep = 10;
      return;
    }
    break;
  case 10:
    t = EventLoadPcm("AURA.PCM");
    if (t == 1) {
      g_eventStep = 0xb;
      return;
    }
    break;
  case 0xb:
    g_map17WarpStep = 1;
    SlgPlaySe(0x117);
    g_eventStep = 0xc;
    return;
  case 0xc:
    if (g_map17WarpStep == 2) {
      g_eventStep = 0xd;
      return;
    }
    break;
  case 0xd:
    t = EventWait(0x1e);
    if (t != 0) {
      g_map17WarpStep = 3;
      SlgPlaySe(0x118);
      g_eventStep = 0xe;
    }
    /* (on into case 0xe: the game's) */
  case 0xe:
    if (g_map17WarpStep == 4) {
      g_map17WarpStep = 5;
      g_eventStep = 0xf;
      return;
    }
    break;
  case 0xf:
    if (g_map17WarpStep == 6) {
      g_eventStep = 0x10;
      return;
    }
    break;
  case 0x10:
    t = EventLoadAll("SEBE09.ALL");
    if (t == 1) {
      SlgPlaySe(0x119);
      EventAddActors(0x58);
      g_eventStep = 0x11;
      return;
    }
    break;
  case 0x11:
    t = EventWait(0x5a);
    if (t == 1) {
      SlgActor* actor = FindEventActor(0x57);
      SlgSetAnimeBank(actor->anime, 1);
      SlgRestartActorAnime(actor, 4);
      FindEventActor(0x58);
      EventRemoveActors(0x5a);
      EventRemoveActors(0x58);
      g_eventStep = 0x12;
      return;
    }
    break;
  case 0x12:
    EventAddActors(0x59);
    func_004F9D80(0x700, 0x700, 0x10);
    EventPlaySound(0x132);
    g_map17GrowScaleY = 0;
    g_map17GrowScaleX = 0;
    g_map17GrowStart = GetGameTime();
    g_eventStep = 0x13;
    return;
  case 0x13:
    /* (both arms alike: the game's) */
    t = GetGameTime() >= g_map17GrowStart ? GetGameTime() : GetGameTime();
    g_map17GrowScaleX = (((t - g_map17GrowStart) * 0x3c) / 1000) * 0x400;
    g_map17GrowScaleY = g_map17GrowScaleX;
    if (g_map17GrowScaleY >= 0x10000) {
      g_map17GrowScaleX = 0x10000;
      g_map17GrowScaleY = 0x10000;
      g_eventStep = 0x14;
      return;
    }
    break;
  case 0x14:
    t = EventWait(0x3c);
    if (t == 1) {
      SlgActor* actor = FindUnitActor(0, 0);
      g_map17FlyToX = actor->x;
      g_map17FlyToY = actor->y + -0x280000;
      actor = FindEventActor(0x59);
      g_map17Flier = actor;
      position = &g_map17Flier->x;   /* (x, then y: read through a pointer, as the game's) */
      g_map17FlyStepX = (g_map17FlyToX - position[0]) >> 5;
      g_map17FlyStepY = (g_map17FlyToY - g_map17Flier->y) >> 5;
      g_map17Flier->moveFrom[0] = position[0];
      g_map17Flier->moveFrom[1] = position[1];
      g_map17Flier->moveStart = GetGameTime();
      g_eventStep = 0x15;
      g_map17FlyToX = g_map17FlyToX >> 0x10;
      g_map17FlyToY = g_map17FlyToY >> 0x10;
      return;
    }
    break;
  case 0x15:
    EventScrollTo(g_map17FlyToX << 0x10, (g_map17FlyToY + -0xf0) * 0x10000, 0x200000);
    t = GetGameTime() >= g_map17Flier->moveStart ? GetGameTime() : GetGameTime();
    t = ((t - g_map17Flier->moveStart) * 0x3c) / 1000;
    g_map17Flier->x = g_map17FlyStepX * t + g_map17Flier->moveFrom[0];
    g_map17Flier->y = g_map17FlyStepY * t + g_map17Flier->moveFrom[1];
    if ((short)(g_map17Flier->x >> 0x10) >= g_map17FlyToX) {
      EventAddActors(0x5b);
      SlgPlaySe(0x87);
      g_eventStep = 0x17;
      return;
    }
    break;
  case 0x17:
    t = EventWait(5);
    if (t == 1) {
      EventRemoveActors(0x59);
      g_eventStep = 0x16;
      return;
    }
    break;
  case 0x16:
    t = EventScrollTo(g_map17FlyToX << 0x10, (g_map17FlyToY + -0xf0) * 0x10000, 0x100000);
    if (t == 1) {
      g_eventStep = 0x18;
      return;
    }
    break;
  case 0x18:
    t = EventWait(0x3c);
    if (t == 1) {
      EventRemoveActors(0x5b);
      g_eventStep = 0x19;
      return;
    }
    break;
  case 0x19:
    t = EventMessages(D_0054DE24);
    if (t == 1) {
      g_eventStep = 0x1a;
      return;
    }
    break;
  case 0x1a:
    t = EventScrollTo(0x2b00000, 0x1800000, 0x100000);
    if (t == 1) {
      g_eventStep = 0x1b;
      return;
    }
    break;
  case 0x1b:
    t = EventMessage(0x121, 0xc6c);
    if (t == 1) {
      g_eventStep = 0x1c;
      return;
    }
    break;
  case 0x1c:
    g_map17Flier->x = 0x3f00000;
    g_map17Flier->y = 0x2600000;
    g_map17GrowScaleY = 0;
    g_map17GrowScaleX = 0;
    g_map17GrowStart = GetGameTime();
    EventAddActors(0x59);
    func_004F9D80(0x700, 0x700, 0x10);
    EventPlaySound(0x132);
    g_eventStep = 0x1d;
    /* (on into case 0x1d) */
  case 0x1d:
    t = GetGameTime() >= g_map17GrowStart ? GetGameTime() : GetGameTime();
    g_map17GrowScaleX = (((t - g_map17GrowStart) * 0x3c) / 1000) * 0x400;
    g_map17GrowScaleY = g_map17GrowScaleX;
    if (g_map17GrowScaleY >= 0x10000) {
      g_map17GrowScaleY = 0x10000;
      g_map17GrowScaleX = 0x10000;
      g_eventStep = 0x1e;
      return;
    }
    break;
  case 0x1e: {
    int r = EventWait(0x3c);
    if (r == 1) {
      *(SlgPoint*)g_map17Flier->moveFrom = *(SlgPoint*)&g_map17Flier->x;
      g_map17Flier->moveStart = GetGameTime();
      g_eventStep = 0x1f;
      return;
    }
    break;
  }
  case 0x1f:
    EventScrollTo(g_map17FlyToX << 0x10, (g_map17FlyToY + -0xf0) * 0x10000, 0x200000);
    t = GetGameTime() >= g_map17Flier->moveStart ? GetGameTime() : GetGameTime();
    t = ((t - g_map17Flier->moveStart) * 0x3c) / 1000;
    g_map17Flier->x = g_map17FlyStepX * t + g_map17Flier->moveFrom[0];
    g_map17Flier->y = g_map17FlyStepY * t + g_map17Flier->moveFrom[1];
    if ((short)(g_map17Flier->x >> 0x10) >= g_map17FlyToX) {
      EventAddActors(0x5b);
      SlgPlaySe(0x87);
      g_eventStep = 0x20;
      return;
    }
    break;
  case 0x20:
    t = EventWait(5);
    if (t == 1) {
      EventRemoveActors(0x59);
      g_eventStep = 0x21;
      return;
    }
    break;
  case 0x21:
    t = EventScrollTo(g_map17FlyToX << 0x10, (g_map17FlyToY + -0xf0) * 0x10000, 0x100000);
    if (t == 1) {
      g_eventStep = 0x22;
      return;
    }
    break;
  case 0x22:
    t = EventWait(0x3c);
    if (t == 1) {
      EventRemoveActors(0x5b);
      g_eventStep = 0x23;
      return;
    }
    break;
  case 0x23:
    t = EventMessage(0x12, 0x2714);
    if (t == 1) {
      SlgEventDone();
    }
  }
}

/* (called with three values it doesn't read) */
void func_004F9D80(void) {
}

/* The proc of unit 0x59: drawn blended at the front (depth -1099), at the scale Map17Event130 grows. */
void Map17GrowingUnitProc(SlgActor* actor, SlgPoint* pos)
{
  SlgAnime* anime = actor->anime;
  anime->flags = 0;
  anime->depth = -1099;
  if (!anime->handle) SlgRestartActorAnime(actor, 4);
  SlgMoveAnime(anime->handle, pos);
  SlgScaleAnime(anime->handle, &g_map17GrowScaleX);
  SlgSetAnimeHandleDepth(anime->handle, anime->depth);
  SlgSetAnimeAlpha(anime, 0x10100);
}

/* The view to the north-west (0x198, 0x58) for a line of face 0x130, back (0x2b0, 0x180) for one of 0x121. */
void Map17Event140(void)
{
  switch (g_eventStep) {
  case 0:
    if (EventScrollTo(0x1980000, 0x580000, 0x100000) == 1) g_eventStep = 1;
    break;
  case 1:
    if (EventMessage(0x130, 0xc6e) == 1) g_eventStep = 2;
    break;
  case 2:
    if (EventScrollTo(0x2b00000, 0x1800000, 0x100000) == 1) g_eventStep = 3;
    break;
  case 3:
    if (EventMessage(0x121, 0xc6f) == 1) SlgEventDone();
    break;
  }
}

/* (SEBE09.ALL) After a line, four units of type 0x11 (the placements 0xd00-0x1000) come onto the map, one by one
   (EventFadeInActors with D_0054DE30); the lines; then unit 0x57 fades out (EventFadeOutActor) and goes. */
void Map17Event150(void)
{
  switch (g_eventStep) {
  case 0:
    EventLoadAll("SEBE09.ALL");
    g_eventStep = 1;
    break;
  case 1:
    if (EventScrollTo(0x1980000, 0x580000, 0x100000) == 1) g_eventStep = 2;
    break;
  case 2:
    if (EventMessage(0x12f, 0xc70) == 1) {
      EventPlaceUnitOf(0x11, 0xd00);
      EventPlaceUnitOf(0x11, 0xe00);
      EventPlaceUnitOf(0x11, 0xf00);
      EventPlaceUnitOf(0x11, 0x1000);
      func_004D0B40(0x11, 0xd00);
      func_004D0B40(0x11, 0xe00);
      func_004D0B40(0x11, 0xf00);
      func_004D0B40(0x11, 0x1000);
      g_eventStep = 3;
    }
    break;
  case 3:
    if (EventLoadAll("SEBE09.ALL") == 1) g_eventStep = 4;
    break;
  case 4:
    if (EventFadeInActors((char*)D_0054DE30, 4)) g_eventStep = 5;
    break;
  case 5:
    if (EventScrollTo(0x1980000, 0x580000, 0x100000) == 1) {
      g_eventStep = 6;
      g_slgState.orderPlace = g_slgOrderCount;
    }
    break;
  case 6:
    if (EventMessage(0x12e, 0xc71) == 1) g_eventStep = 7;
    break;
  case 7:
    if (EventScrollTo(0x2b00000, 0x1800000, 0x100000) == 1) g_eventStep = 8;
    break;
  case 8:
    if (EventMessage(0x121, 0xc72) == 1) g_eventStep = 9;
    break;
  case 9:
    if (EventFadeOutActor(FindEventActor(0x57))) {
      EventRemoveActors(0x57);
      SlgEventDone();
    }
    break;
  }
}

/* The view over the map (three places, 60 frames each) and back to Ogami's unit, with lines; then the unit of type
   7 has its hp cut to a third. */
void Map17Event155()
{
  SlgActor* actor;
  switch (g_eventStep) {
  case 0: SlgPlayBgm(0xe); g_eventStep = 1;
  case 1: if (EventFocusUnit(0, 0) == 1) g_eventStep = 2; break;
  case 2: if (EventMessages(D_0054DE38) == 1) g_eventStep = 3; break;
  case 3: if (EventScrollTo(0x4a00000, 0x1700000, 0x100000) == 1) g_eventStep = 4; break;
  case 4: if (EventWait(0x3c) == 1) g_eventStep = 5; break;
  case 5: if (EventScrollTo(0x2040000, 0x39c0000, 0x100000) == 1) g_eventStep = 6; break;
  case 6: if (EventWait(0x3c) == 1) g_eventStep = 7; break;
  case 7: if (EventScrollTo(0x3ac0000, 0x53c0000, 0x100000) == 1) g_eventStep = 8; break;
  case 8: if (EventWait(0x3c) == 1) g_eventStep = 9; break;
  case 9: if (EventFocusUnit(0, 0) == 1) g_eventStep = 10; break;
  case 10:
    if (EventMessages(D_0054DE44) == 1) {
      actor = FindEventActor(7);
      actor->unit.hp /= 3;
      SlgEventDone();
    }
    break;
  }
}

/* EVS17160.BIN: the music fades; a line (face 0x12f), music 0x10; after 120 frames (sound 0x1e) units 0x5c and
   0x6d appear for 180 frames (0x6d with its animation 1). */
void Map17Event160(void)
{
  switch (g_eventStep) {
  case 0:
    EventFadeOutMusic(); g_eventStep = 1;
  case 1:
    if (EventScrollTo(0x1980000, 0x580000, 0x100000) == 1) { EventLoadBin("EVS17160.BIN", 0x60c0000); g_eventStep = 2; return; }
    break;
  case 2:
    if (EventMessage(0x12f, 0xc73) == 1) { SlgPlayBgm(0x10); g_eventStep = 3; return; }
    break;
  case 3:
    if (EventWait(0x78) == 1) { g_eventStep = 4; return; }
    break;
  case 4:
    if (EventLoadBin("EVS17160.BIN", 0x60c0000) == 1) {
      SlgPlaySe(0x1e); EventAddActors(0x5c); EventAddActors(0x6d);
      SlgActor* actor = FindEventActor(0x6d);
      SlgSetAnimeBank(actor->anime, 1); SlgRestartActorAnime(actor, 4);
      g_eventStep = 5; return;
    }
    break;
  case 5:
    if (EventWait(0xb4) == 1) { EventRemoveActors(0x5c); EventRemoveActors(0x6d); SlgEventDone(); return; }
    break;
  }
}

/* Once flag 198 is set: the enemies blink out (EventBlinkOutEnemies), the view goes to Ogami's unit, the music
   fades, the lines, and SlgStartGameWin (unclear). */
void Map17Event170(void)
{
  switch (g_eventStep) {
  case 0:
    if (SlgGetEventFlag(0xc6) == 1) { ResetBlinkOutEnemies(); g_eventStep = 1; }
    break;
  case 1:
    if (EventBlinkOutEnemies() == 1) g_eventStep = 2;
    break;
  case 2:
    if (EventFocusUnit(0, 0) == 1) { EventFadeOutMusic(); g_eventStep = 3; }
    break;
  case 3:
    if (EventWait(0x3c) == 1) g_eventStep = 4;
    break;
  case 4:
    if (EventMessages(D_0054DE50) == 1) { SlgStartGameWin(); SlgEventDone(); }
    break;
  }
}

/* One line each (face 0xe9). */
void Map17Event180(void)
{
  int r = EventMessage(0xe9, 0x2719);
  if (r == 1) {
    SlgEventDone();
    return;
  }
  return;
}

void Map17Event190(void)
{
  if (EventMessage(0xe9, 0x271a) == 1) SlgEventDone();
}

void Map17Event200(void)
{
  if (EventMessage(0xe9, 0x271b) == 1) SlgEventDone();
}

/* A line and a choice (EventLips); the first answer: lines, then the unit of type 0x1e gets its kiai back
   (attack 0x11, sound 0x1e, flag 906) and a line; the other: a line. */
void Map17Event410(void)
{
  switch (g_eventStep) {
  case 0:
    g_eventStep = 1;
    break;
  case 1:
    if (EventMessage(0x131, 60000) == 1) g_eventStep = 2;
    break;
  case 2:
    if (func_004CF320() == 1) g_eventStep = 3;
    break;
  case 3:
    if (EventLips(0xea6a, 0x78) == 1) g_eventStep = D_00AF2584 == 1 ? 4 : 7;
    break;
  case 4:
    if (EventMessages(D_00521620) == 1) g_eventStep = 5;
    break;
  case 5: {
    SlgActor* actor = FindEventActor(0x1e);
    actor->unit.kiai = actor->unit.maxKiai;
    actor->unit.attack = 0x11;
    SlgPlaySe(0x1e);
    SlgSetEventFlag(0x38a);
    g_eventStep = 6;
  }
  case 6:
    if (EventMessage(0x12f, 0xea88) == 1) SlgEventDone();
    break;
  case 7:
    if (EventMessage(0x130, 0xea92) == 1) SlgEventDone();
    break;
  }
}

/* The characters' remarks (500-505: Sakura, Sumire, Maria, Iris, Kanna, Kohran; 610-616 Ogami's, then each
   girl's; 520-525 and 530-535: a face and a message each), region G's commands. */
void Map17Event500(int event){PlayUnitOutRemark(event,1,D_0052162C);}
void Map17Event501(int event){PlayUnitOutRemark(event,2,D_00521638);}
void Map17Event502(int event){PlayUnitOutRemark(event,3,D_00521644);}
void Map17Event503(int event){PlayUnitOutRemark(event,4,D_00521650);}
void Map17Event504(int event){PlayUnitOutRemark(event,6,D_0052165C);}
void Map17Event505(int event){PlayUnitOutRemark(event,5,D_00521668);}
void Map17Event610(int event){PlayMostTrustedRemark(event,D_00521674);}
void Map17Event611(int event){PlayUnitRemark(event,1,D_005216AC);}
void Map17Event612(int event){PlayUnitRemark(event,2,D_005216C0);}
void Map17Event613(int event){PlayUnitRemark(event,3,D_005216D4);}
void Map17Event614(int event){PlayUnitRemark(event,4,D_005216E8);}
void Map17Event615(int event){PlayUnitRemark(event,5,D_005216FC);}
void Map17Event616(int event){PlayUnitRemark(event,6,D_00521710);}
void Map17Event520(int event){PlayActorRemark(event,0x1e,0xd0a);}
void Map17Event521(int event){PlayActorRemark(event,0x4b,0xd0b);}
void Map17Event522(int event){PlayActorRemark(event,0x6f,0xd0c);}
void Map17Event523(int event){PlayActorRemark(event,0x9c,0xd0e);}
void Map17Event524(int event){PlayActorRemark(event,0x8a,0x96e);}
void Map17Event525(int event){PlayActorRemark(event,0xd2,0xd0d);}
void Map17Event530(int event){PlayMessageAddTrust(event,0x1e,0x7e8);}
void Map17Event531(int event){PlayMessageAddTrust(event,0x4b,0x7fe);}
void Map17Event532(int event){PlayMessageAddTrust(event,0x6f,0x814);}
void Map17Event533(int event){PlayMessageAddTrust(event,0x9c,0x82c);}
void Map17Event534(int event){PlayMessageAddTrust(event,0x8a,0x859);}
void Map17Event535(int event){PlayMessageAddTrust(event,0xd2,0x842);}

/* The proc of unit 0x5c: EventUnitPlaceAndPlayOnce's, 0x70 in front. */
void Map17FrontUnitProc(SlgActor* actor, SlgPoint* pos){EventUnitPlaceAndPlayOnce(actor,pos,0x70);}

/* Map 17's scene: hands its events to the SLG's event check (SlgStartEvents) and its units' procs to SetEventActorProcs;
   EventPlayMusic first (with an id of the map's: unclear). */
void StartMap17Events(void)
{
    void SlgStartEvents(const EventEntry* events);
    void SetEventActorProcs(void (**procs)());
    EventPlayMusic(0x16);
    SlgStartEvents(g_map17Events);
    SetEventActorProcs(g_map17UnitProcs);
}

/* The proc of unit 0x5a, the warp, in steps with Map17Event130 (g_map17WarpStep): put 288 pixels
   lower and higher (0); until the event's 1 (1); squeezed away, ever narrower and taller, until its width is 1/8
   (2), then the event's 2; until its 3 (3); at x 960 and 504 pixels lower than its height (4); back to its size
   (5), then 4; blended once the event's 5 (6); fades out (7-8), then 6. Its anime's wait is the squeeze's speed
   here. */
void Map17WarpUnitProc(SlgActor* actor, SlgPoint* pos)
{
  SlgAnime* anime = actor->anime;
  int elapsed, steps, i;
  switch (actor->state) {
  case 0:
    SlgSetAnimeFlags(anime, 0);
    actor->y += 0x1200000;
    actor->height += 0x1200000;
    SlgRestartActorAnime(actor, 4);
    g_map17WarpScaleY = 65536;
    g_map17WarpScaleX = 65536;
    actor->state = 1;
    return;
  case 1:
    anime->field_1E = 0;
    SlgSetAnimePos(anime, pos);
    SlgMoveAnime(anime->handle, pos);
    if (g_map17WarpStep == 1) {
      actor->state = 2;
      anime->userStartTime = GetGameTime();
      g_map17WarpFromScaleX = g_map17WarpScaleX;
      g_map17WarpFromScaleY = g_map17WarpScaleY;
      g_map17WarpSpeed = anime->wait;
    }
    return;
  case 2:
    /* (both arms alike: the game's) */
    if (GetGameTime() < (unsigned)actor->anime->userStartTime) elapsed = GetGameTime() - (unsigned)actor->anime->userStartTime;
    else elapsed = GetGameTime() - (unsigned)actor->anime->userStartTime;
    steps = elapsed * 60 / 1000;
    anime->wait = g_map17WarpSpeed;
    g_map17WarpScaleX = g_map17WarpFromScaleX;
    g_map17WarpScaleY = g_map17WarpFromScaleY;
    for (i = 0; i < steps; ++i) {
      anime->wait += 512;
      {
        int speed = anime->wait;
        int x = g_map17WarpScaleX - (speed << 1);
        int y = g_map17WarpScaleY + (speed << 4);
        g_map17WarpScaleX = x;
        g_map17WarpScaleY = y;
      }
      anime->field_1E = 0;
      if (g_map17WarpScaleX <= 8192) break;
    }
    pos->y += SlgFxMul(g_map17WarpScaleY, -524288);
    SlgMoveAnime(anime->handle, pos);
    SlgScaleAnime(anime->handle, &g_map17WarpScaleX);
    if (g_map17WarpScaleX <= 8192) {
      g_map17WarpStep = 2;
      actor->state = 3;
    }
    return;
  case 3:
    if (g_map17WarpStep == 3) actor->state = 4;
    return;
  case 4:
    actor->x = 0x3c00000;
    actor->state = 5;
    actor->y = actor->height + 0x1f80000;
    g_map17WarpFromScaleX = g_map17WarpScaleX;
    g_map17WarpFromScaleY = g_map17WarpScaleY;
    g_map17WarpSpeed = anime->wait;
    actor->anime->userStartTime = GetGameTime();
    return;
  case 5:
    if (GetGameTime() < (unsigned)actor->anime->userStartTime) elapsed = GetGameTime() - (unsigned)actor->anime->userStartTime;
    else elapsed = GetGameTime() - (unsigned)actor->anime->userStartTime;
    steps = elapsed * 60 / 1000;
    anime->wait = g_map17WarpSpeed;
    g_map17WarpScaleX = g_map17WarpFromScaleX;
    g_map17WarpScaleY = g_map17WarpFromScaleY;
    for (i = 0; i < steps; ++i) {
      {
        int speed = anime->wait;
        g_map17WarpScaleX += speed * 2;
        g_map17WarpScaleY -= (speed << 4);
      }
      anime->wait += -512;
      if (g_map17WarpScaleX >= 65536) break;
    }
    anime->field_1E = 0;
    pos->y += SlgFxMul(g_map17WarpScaleY, -524288);
    SlgMoveAnime(anime->handle, pos);
    SlgScaleAnime(anime->handle, &g_map17WarpScaleX);
    if (g_map17WarpScaleX >= 65536) {
      g_map17WarpStep = 4;
      actor->state = 6;
    }
    return;
  case 6:
    anime->field_1E = g_map17WarpStep != 5 ? 0 : 0x6000;
    SlgMoveAnime(anime->handle, pos);
    if (g_map17WarpStep == 5) actor->state = 7;
    return;
  case 7:
    Map17StartWarpFade(actor);
    SlgMoveAnime(anime->handle, pos);
    actor->state = 8;
    return;
  case 8:
    if (!Map17WarpFade(actor)) {
      SlgMoveAnime(anime->handle, pos);
      return;
    }
    actor->state = 9;
    return;
  case 9:
    Map17EndWarpFade(actor);
    g_map17WarpStep = 6;
    actor->state = 10;
    return;
  }
}

/* The fade out's start: drawn blended (field_1E 0x6000), from now. */
void Map17StartWarpFade(SlgActor* actor)
{
  actor->anime->field_1E = 0x6000;
  actor->anime->userStartTime = GetGameTime();
  D_00B0E30D = 0;
  g_map17FadeFrames = 0;
}

/* The fade out: its alpha from 256 down to 0 in 31 frames; 1 when done. */
int Map17WarpFade(SlgActor* actor)
{
  int t;
  actor->anime->field_1E = 0x6000;
  if ((unsigned)GetGameTime() < (unsigned)actor->anime->userStartTime)
    t = GetGameTime() - actor->anime->userStartTime;
  else
    t = GetGameTime() - actor->anime->userStartTime;
  g_map17FadeFrames = t * 60 / 1000;
  if (g_map17FadeFrames >= 31) {
    SlgSetAnimeAlpha(actor->anime, 0);
    return 1;
  }
  D_00B0E30D = 0;
  actor->anime->field_1E = 0x6000;
  /* (the frames read as 32 bits and masked: the game's) */
  SlgSetAnimeAlpha(actor->anime, (31 - (*(int*)&g_map17FadeFrames & 255)) * 256 / 31);
  return 0;
}

/* The fade's end: no longer blended. */
void Map17EndWarpFade(SlgActor* actor)
{
  actor->anime->field_1E = 0;
}
