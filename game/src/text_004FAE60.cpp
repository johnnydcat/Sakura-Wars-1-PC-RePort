/* 63 functions from 0x004FAE60 to 0x004FD130: map 16's battle scene (SAKURA2/MAP/MAP16; its scenes EVS16nnn) (g_map16Events; StartMap16Events starts them, with its callbacks Map16CheckKouma and Map16DelayedStart after it and the functions they call). One original object: its data is its C's. */
#include "common.h"
#include "scene.h"
#include "event.h"
#include "slg.h"

void Map16Event110();
void Map16Event120(void);
void Map16Event140();
void Map16Event150();
void Map16Event160();
void Map16Event170();
void Map16Event180(void);
void Map16Event200(void);
void Map16Event201(void);
void Map16Event210();
void Map16Event211();
void Map16Event225(void);
void Map16Event230(void);
void Map16Event240();
void Map16Event241();
void Map16Event242();
void Map16Event410();
void Map16Event500(int event);
void Map16Event501(int event);
void Map16Event502(int event);
void Map16Event503(int event);
void Map16Event504(int event);
void Map16Event505(int event);
void Map16Event600(int event);
void Map16Event601(int event);
void Map16Event602(int event);
void Map16Event603(int event);
void Map16Event604(int event);
void Map16Event605(int event);
void Map16Event606(int event);
void Map16Event520(int event);
void Map16Event521(int event);
void Map16Event522(int event);
void Map16Event523(int event);
void Map16Event524(int event);
void Map16Event525(int event);
void Map16Event530(int event);
void Map16Event531(int event);
void Map16Event532(int event);
void Map16Event533(int event);
void Map16Event534(int event);
void Map16Event535(int event);
extern char D_0054B0E4[], D_0054B0F4[], D_0054B104[], D_0054B114[], D_0054B124[], D_0054B134[], D_0054B16C[], D_0054B178[], D_0054B184[], D_0054B190[], D_0054B19C[], D_0054B1A8[], D_0054B1B4[], D_0054B1C0[], D_0054B1CC[], D_0054B1D8[], D_0054B1E4[], D_0054B1F0[], D_0054B218[], D_0054B224[], D_0054B230[], D_0054B23C[], D_0054B248[], D_0054B254[], D_0054B260[], D_0054B27C[], D_0054CDE4[], D_0054CDF0[], D_0054CE44[], D_0054CE8C[];   /* conditions of earlier scenes */

/* (the conditions are char arrays: see text_004E1350) */
char D_0054DF48[] = "HGU(GBO,UHF,0);";
char D_0054DF58[] = "HGU(GBO,UHF,30);";
char D_0054DF6C[] = "F(180);";
char D_0054DF74[] = "F(193)";
char D_0054DF7C[] = "F(192)&F(210)&F(211);";
char D_0054DF94[] = "F(192)&F(210);";
char D_0054DFA4[] = "F(192);";
char D_0054DFAC[] = "F(191)&F(200);";
char D_0054DFBC[] = "F(191);";
char D_0054DFC4[] = "F(400);";
char D_0054DFCC[] = "F(134);";
char D_0054DFD4[] = "F(133);";
char D_0054DFDC[] = "F(132);";
char D_0054DFE4[] = "F(131);";
char D_0054DFEC[] = "F(903);";
short D_0054DFF4[18] = {   /* (nothing refers to it by its address) */
    -1, 0, -1, 0, -1, 0, -1, 0, -1, 0, -1, 0, -1, 0, -1, 0,
    -1, 0,
};
EventLine D_0054E018[5] = {
    {141, 10000}, {213, 10001}, {78, 10002}, {13, 10003}, {-1, 0},
};
EventLine D_0054E02C[2] = {
    {300, 20000}, {-1, 0},
};
EventLine D_0054E034[3] = {
    {11, 10004}, {11, 10005}, {-1, 0},
};
EventLine D_0054E040[2] = {
    {297, 10006}, {-1, 0},
};
short D_0054E048[4] = {
    298, 3171, -1, 0,
};
short D_0054E050[10] = {
    339, 10035, 237, 10036, 114, 10037, 11, 10038, -1, 0,
};
short D_0054E064[10] = {
    506, 10035, 237, 10036, 114, 10037, 11, 10038, -1, 0,
};
short D_0054E078[10] = {
    507, 10035, 237, 10036, 114, 10037, 11, 10038, -1, 0,
};
short D_0054E08C[4] = {
    339, 10039, -1, 0,
};
short D_0054E094[4] = {
    506, 10039, -1, 0,
};
short D_0054E09C[4] = {
    507, 10039, -1, 0,
};
EventLine D_0054E0A4[11] = {
    {235, 10042}, {110, 10043}, {14, 10044}, {233, 10045}, {233, 10046}, {137, 10047}, {14, 10048}, {74, 20010},
    {157, 20015}, {209, 10049}, {-1, 0},
};
short D_0054E0D0[10] = {
    0x153, 0x2742, 0xed, 0x2743, 0xed, 0x2744, 0x12, 0x2745, -1, 0x0,
};
short D_0054E0E4[10] = {
    0x153, 0x2746, 0xed, 0x2747, 0x72, 0x2748, 0xb, 0x2749, -1, 0x0,
};
short D_0054E0F8[4] = {
    0x153, 0x274a, -1, 0x0,
};
EventLine D_0054E100[8] = {
    {11, 10059}, {110, 10060}, {74, 10061}, {11, 10062}, {11, 10063}, {209, 10064}, {233, 10065}, {-1, 0},
};
short D_0054E120[6] = {
    0x153, 0x2752, 0xed, 0x2753, -1, 0x0,
};
short D_0054E12C[4] = {
    0x153, 0x2754, -1, 0x0,
};
EventLine D_0054E134[4] = {
    {11, 10069}, {209, 10070}, {233, 10071}, {-1, 0},
};
short D_0054E144[4] = {
    298, 20020, -1, 0,
};
EventLine D_0054E14C[4] = {
    {11, 10080}, {12, 10081}, {30, 186}, {-1, 0},
};
EventLine D_0054E15C[2] = {
    {361, 672}, {-1, 0},
};
short D_0054E164[4] = {
    233, 10082, -1, 0,
};
short D_0054E16C[4] = {
    233, 10083, -1, 0,
};
short D_0054E174[4] = {
    233, 10084, -1, 0,
};
EventLine D_0054E17C[2] = {
    {300, 60000}, {-1, 0},
};
EventLine D_0054E184[3] = {
    {18, 60020}, {300, 60030}, {-1, 0},
};
EventLine D_0054E190[2] = {
    {237, 60040}, {-1, 0},
};
EventLine D_0054E198[3] = {
    {12, 60050}, {298, 60060}, {-1, 0},
};
EventLine D_0054E1A4[2] = {
    {233, 60070}, {-1, 0},
};
EventLine D_0054E1AC[2] = {
    {300, 60080}, {-1, 0},
};
EventLine D_0054E1B4[2] = {
    {237, 60090}, {-1, 0},
};
const EventLine D_00521BC8[3] = {
    {36, 2029}, {36, 2027}, {31, 2028},
};
const EventLine D_00521BD4[3] = {
    {81, 2051}, {81, 2049}, {76, 2050},
};
const EventLine D_00521BE0[3] = {
    {117, 2073}, {117, 2071}, {112, 2072},
};
const EventLine D_00521BEC[3] = {
    {162, 2097}, {162, 2095}, {162, 2096},
};
const EventLine D_00521BF8[3] = {
    {144, 2142}, {144, 2140}, {144, 2141},
};
const EventLine D_00521C04[3] = {
    {216, 2119}, {216, 2117}, {216, 2118},
};
const EventLine D_00521C10[14] = {
    {0, 0}, {0, 0}, {30, 2025}, {30, 2026}, {75, 2047}, {75, 2048}, {111, 2069}, {111, 2070}, {156, 2093},
    {156, 2094}, {210, 2115}, {210, 2116}, {138, 2138}, {138, 2139},
};
const EventLine D_00521C48[5] = {
    {36, 2023}, {30, 2022}, {29, 2019}, {29, 2020}, {29, 2021},
};
const EventLine D_00521C5C[5] = {
    {81, 2045}, {75, 2044}, {74, 2041}, {75, 2042}, {74, 2043},
};
const EventLine D_00521C70[5] = {
    {117, 2067}, {111, 2066}, {110, 2063}, {110, 2064}, {110, 2065},
};
const EventLine D_00521C84[5] = {
    {159, 2091}, {156, 2090}, {155, 2087}, {155, 2088}, {155, 2089},
};
const EventLine D_00521C98[5] = {
    {144, 2136}, {138, 2135}, {137, 2132}, {137, 2133}, {137, 2134},
};
const EventLine D_00521CAC[5] = {
    {216, 2113}, {210, 2112}, {209, 2109}, {209, 2110}, {209, 2111},
};
const EventEntry g_map16Events[45] = {
    {16110, 0x8000, "", "", {110, 0}, "", {110, 0}, {0, 0}, Map16Event110},
    {16120, 0x8000, D_0054CE8C, "", {120, 0}, "", {120, 0}, {0, 0}, Map16Event120},
    {16410, 0x8000, D_0054DFEC, "", {410, 0}, "", {410, 0}, {0, 0}, Map16Event410},
    {16140, 0x8000, D_0054DFE4, "", {132, 0}, "", {132, 0}, {131, 0}, Map16Event140},
    {16150, 0x8000, D_0054DFE4, D_0054DFDC, {133, 0}, "", {133, 0}, {131, 0}, Map16Event150},
    {16160, 0x8000, D_0054DFE4, D_0054DFD4, {134, 0}, "", {134, 0}, {131, 0}, Map16Event160},
    {16170, 0x8000, D_0054DFE4, D_0054DFCC, {170, 0}, "", {170, 0}, {131, 0}, Map16Event170},
    {16180, 0x8000, D_0054CE44, "", {180, 0}, "", {180, 0}, {0, 0}, Map16Event180},
    {16200, 0x4, D_0054DFC4, D_0054DFBC, {200, 0}, "", {200, 0}, {400, 0}, Map16Event200},
    {16201, 0x4, D_0054DFC4, D_0054DFAC, {0, 0}, "", {0, 0}, {0, 0}, Map16Event201},
    {16210, 0x4, D_0054DFC4, D_0054DFA4, {210, 0}, "", {210, 0}, {400, 0}, Map16Event210},
    {16211, 0x4, D_0054DFC4, D_0054DF94, {211, 0}, "", {211, 0}, {400, 0}, Map16Event211},
    {16212, 0x4, D_0054DFC4, D_0054DF7C, {0, 0}, "", {0, 0}, {400, 0}, Map16Event201},
    {16220, 0x4, D_0054DFC4, D_0054DF74, {0, 0}, "", {0, 0}, {0, 0}, Map16Event201},
    {16225, 0x8000, D_0054DF6C, D_0054DF58, {225, 0}, "", {225, 0}, {0, 0}, Map16Event225},
    {16230, 0x8000, D_0054DF48, "", {0, 0}, "", {0, 0}, {0, 0}, Map16Event230},
    {16240, 0x2, D_0054B27C, "", {240, 180}, "", {240, 0}, {241, 0}, Map16Event240},
    {16241, 0x2, D_0054B27C, "", {241, 180}, "", {241, 0}, {240, 0}, Map16Event241},
    {16242, 0x2, D_0054B27C, D_0054DF6C, {0, 0}, "", {0, 0}, {0, 0}, Map16Event242},
    {520, 0x4, "", D_0054B1F0, {131, 0}, "", {0, 0}, {0, 0}, (void (*)())Map16Event520},
    {521, 0x4, "", D_0054B1E4, {131, 0}, "", {0, 0}, {0, 0}, (void (*)())Map16Event521},
    {522, 0x4, "", D_0054B1D8, {131, 0}, "", {0, 0}, {0, 0}, (void (*)())Map16Event522},
    {523, 0x4, "", D_0054B1CC, {131, 0}, "", {0, 0}, {0, 0}, (void (*)())Map16Event523},
    {524, 0x4, "", D_0054B1C0, {131, 0}, "", {0, 0}, {0, 0}, (void (*)())Map16Event524},
    {525, 0x4, "", D_0054B1B4, {131, 0}, "", {0, 0}, {0, 0}, (void (*)())Map16Event525},
    {500, 0x8000, "", D_0054B260, {500, 0}, D_0054B254, {500, 0}, {0, 0}, (void (*)())Map16Event500},
    {501, 0x8000, "", D_0054B248, {501, 0}, D_0054B254, {501, 0}, {0, 0}, (void (*)())Map16Event501},
    {502, 0x8000, "", D_0054B23C, {502, 0}, D_0054B254, {502, 0}, {0, 0}, (void (*)())Map16Event502},
    {503, 0x8000, "", D_0054B230, {503, 0}, D_0054B254, {503, 0}, {0, 0}, (void (*)())Map16Event503},
    {504, 0x8000, "", D_0054B224, {504, 0}, D_0054B254, {504, 0}, {0, 0}, (void (*)())Map16Event504},
    {505, 0x8000, "", D_0054B218, {505, 0}, D_0054B254, {505, 0}, {0, 0}, (void (*)())Map16Event505},
    {530, 0x10, "", D_0054B1A8, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map16Event530},
    {531, 0x10, "", D_0054B19C, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map16Event531},
    {532, 0x10, "", D_0054B190, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map16Event532},
    {533, 0x10, "", D_0054B184, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map16Event533},
    {534, 0x10, "", D_0054B178, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map16Event534},
    {535, 0x10, "", D_0054B16C, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map16Event535},
    {600, 0x8, "", D_0054CDF0, {0, 0}, D_0054CDE4, {0, 0}, {0, 0}, (void (*)())Map16Event600},
    {601, 0x8, "", D_0054B134, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map16Event601},
    {602, 0x8, "", D_0054B124, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map16Event602},
    {603, 0x8, "", D_0054B114, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map16Event603},
    {604, 0x8, "", D_0054B104, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map16Event604},
    {605, 0x8, "", D_0054B0E4, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map16Event605},
    {606, 0x8, "", D_0054B0F4, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map16Event606},
    {0, 0, 0, 0, {0, 0}, 0, {0, 0}, {0, 0}, 0},
};

const char* g_map16Event210Bin = 0;   /* Map16Event210: its picture's file, and (g_map16Event210Bg) its background */
int D_00B0E340 = 0;   /* (nothing refers to it by its address) */
int g_map16Event211Bg = 0;
const char* g_map16Event211Bin = 0;   /* Map16Event211's (and g_map16Event211Bg) */
int D_00B0E34C[2] = {0};   /* (nothing refers to it by its address) */
short g_map16FreeCellX = 0;   /* Map16Event180: the free cell found, x, y (pixels) */
short g_map16FreeCellY = 0;
SlgActor* g_map16BeatenKouma = 0;   /* the Kouma found on its spot (Map16KoumaOnSpot) */
int g_map16SpritesOff = 0;   /* 1: Map16AddSprites's sprites go */
int D_00B0E360[2] = {0};   /* (nothing refers to it by its address) */
/* A burst of sprites (Map16StartBurst starts one, its fix task Map16BurstTask keeps it going). */
struct Map16Burst {
    int frames;     /* +0x00 how long it goes on */
    int size;       /* +0x04 the square they appear in, pixels */
    int count;      /* +0x08 the sprites at a time */
    int x, y;       /* +0x0C its centre, 16.16 */
    int shown;      /* +0x14 its sprites still shown (-1 before the first) */
};
LAYOUT_CHECK(Map16Burst, sizeof(Map16Burst) == 24 && OFFSET_IS(Map16Burst, shown, 0x14));
/* (an int array, not a Map16Burst[5]: a struct array makes the unit's .bss 8-aligned, while the unit's .bss
   starts 4-aligned, at 0xB0E33C; MAP16_BURSTS is the view) */
int g_map16BurstData[30] = {0};   /* five Map16Burst (g_map16BurstCount of them in use) */
#define MAP16_BURSTS ((Map16Burst*)g_map16BurstData)
int D_00B0E3E0 = 0;   /* (nothing refers to it by its address) */
const char* g_map16Event200Bin = 0;   /* Map16Event200: its picture's file, its lists, its background (g_map16Event200Bg) */
short* g_map16Event200Lines = 0;
int g_map16BurstCount = 0;   /* the bursts started */
int D_00B0E3F0 = 0;   /* (nothing refers to it by its address) */
SlgActor* g_map16MovedUnit = 0;   /* Map16Event180: the unit moved */
int D_00B0E3F8 = 0;   /* (nothing refers to it by its address) */
short* g_map16Event200Lines2 = 0;
int g_map16Event200Bg = 0;
SlgActor* g_map16Ogami = 0;   /* Map16Event230: Ogami's unit */
int D_00B0E408 = 0;   /* (nothing refers to it by its address) */
unsigned short g_map16LineFace = 0;   /* 140-170: the line picked, face and message */
unsigned short g_map16LineMessage = 0;
int D_00B0E410 = 0;   /* (nothing refers to it by its address) */
int g_map16Event210Bg = 0;
int D_00B0E418[2] = {0};   /* (nothing refers to it by its address) */
int g_map16Bursting = 0;   /* 1 while a burst goes on */
int g_map16LastSpeaker = 0;   /* the character of the last remark (520-525, SlgGetKillerCharacter) */
int D_00B0E428 = 0;   /* (nothing refers to it by its address) */


/* The commands the events use that event.h doesn't declare (or declares otherwise), as the events call them. */
extern short g_slgOrderCount;
extern int D_00AF2584;   /* the choice EventLips gave: 0, 1, 2 or another */
extern unsigned short g_slgFlags;
extern SlgTask* g_slgTaskOwner;   /* (the SLG's task the scene's own run under) */
extern int D_00AE8EF4;
extern int D_00AEAF00;
int EventMessages(short* list);   /* (its lists are kept as shorts, face and message pairs: an overload of event.h's, one address) */
int EventFadeInFromBlack();
int SlgGetMacroVar(int);
int SlgGetEventFlag(int flag);
void SlgSetEventFlag(int flag);
void SlgClearEventFlag(int flag);   /* clears one */
int SlgGetKillerCharacter();
void SlgStartGameWin();
void SlgEventDone();
int SlgHasEvents();   /* (bool there: the scene tests eax) */
int SlgStartEvents(const EventEntry* events);
int EventFocusCurrentActor();
int EventSlideInBg(int number);
int EventFadeBlendedActors(int from, int to, int speed);
int func_004CF9F0(int);
void func_004CFA00();
int func_004CF320();
int EventLips(int message, int frames);
int EventFadeOutToWhite();
int EventFadeInFromWhite();
int func_004D1550(int);
void EventDelayCall(void (*proc)());
int SlgPlayBgm(int);
void SlgPlaySe(int);
int SlgDeleteDeadActors();
int SlgTakeActorOffCell(SlgActor* actor);
int SlgTurnActor(SlgActor* actor, int facing);
int SlgSetActorState(SlgActor* actor, int state);
int SlgPutActorOnCell(SlgActor* actor);
int SlgSnapToCellHeight(short* xy, int x, int y);   /* a cell's position in pixels */
int SlgSumUnitValues(SlgUnitData* unit);
int FindFreeCell(short* xy, int x, int y);
int SlgPixelToCell(int* xy, int x, int y);
int SlgSnapToCell(int* xy, int x, int y);
int SlgHideAnime(int handle);
int SlgIsAnimeFinished(SlgAnime* anime);
int SlgFreeAnime(SlgAnime* anime);   /* frees a map sprite */
int SlgSetAnimePos(SlgAnime* anime, int* pos);
int SlgMoveAnime(int handle, int* pos);
int SlgPlayAnime(int images, int bank, SlgAnime* anime, int mode);
int SlgRand();
SlgTask* SlgStartTask(SlgTask* owner, void (*proc)(SlgTask*), const char* name);
int RemoveFixTask(SlgTask* task);
int UpdateFixShown(SlgTask* task);
FixData* GetFixData(SlgTask* task);
int UpdateFixSprite(FixData* fix);
int GetFixScreenOffset(int* xy, FixData* fix);
extern "C" void PlayUnitOutRemark(int,int,const EventLine*);
extern "C" void PlayUnitRemark(int,int,const EventLine*);
extern "C" void PlayActorRemark(int,int,int);
extern "C" void PlayMostTrustedRemark(int,const EventLine*);
extern "C" void PlayMessageAddTrust(int,int,int);
int Map16GetLastSpeaker();
void func_004FB250();
void Map16DeleteEnemies();
SlgActor* Map16BlendUnitsOfType(unsigned short type);
void Map16TakeOutUnitsOfType(unsigned short type);
void Map16MoveUnit(SlgActor* actor, short x, short y, short facing);
void Map16ShowAllActors();
void Map16SetUnitValues(unsigned char a, unsigned char b, unsigned char c);
void Map16CheckKouma(SlgTask* task);
void Map16CheckKoumaSpot(int x, int y, SlgTask* unused);
void Map16KoumaOnSpot(SlgActor* actor, short flag);
void Map16DelayedStart();
void Map16StartBurst(int frames, int size, int count, int x, int y);
void Map16BurstTask(SlgTask* task);
void func_004FCF00();
void Map16BurstSpriteTask(SlgTask* task);
int Map16BurstsDone();
void Map16AddSprites();
void Map16SpriteTask(SlgTask* task);
void Map16RemoveSprites();

/* Who answers: by the game's variable 82, flag 191, 192 or 193 (the three Kouma's lines). */
void Map16Event110(){
switch(g_eventStep){
case 0:g_eventStep=1;break;
case 1:if(EventWait(10)==1)g_eventStep=2;break;
case 2:if(EventFadeInFromBlack()==1)g_eventStep=3;break;
case 3:short value=SlgGetMacroVar(82);if(value==1)SlgSetEventFlag(191);else if(value==2)SlgSetEventFlag(192);else SlgSetEventFlag(193);SlgEventDone();break;
}}

/* The opening: lines, the view over the map, two bursts of 60 frames at (0x198, 0x1b8) and (0x230, 0x1b8) (sound
   0x87), the two fix sprites taken off, lines; the view back to the acting unit. */
void Map16Event120(void)
{
  int r;

  switch(g_eventStep) {
  case 0:
    g_eventStep = 1;
    break;
  case 1:
    r = EventMessages(D_0054E018);
    if (r == 1) {
      g_eventStep = 2;
      return;
    }
    break;
  case 2:
    r = EventScrollTo(0x5580000,0x600000,0x80000);
    if (r == 1) {
      g_eventStep = 3;
      return;
    }
    break;
  case 3:
    r = EventMessages(D_0054E02C);
    if (r == 1) {
      g_eventStep = 4;
      return;
    }
    break;
  case 4:
    r = EventScrollTo(0x2880000,0x2880000,0x80000);
    if (r == 1) {
      g_eventStep = 5;
      return;
    }
    break;
  case 5:
    Map16StartBurst(0x3c,1,1,0x198,0x1b8);
    Map16StartBurst(0x3c,1,1,0x230,0x1b8);
    SlgPlaySe(0x87);
    g_eventStep = 6;
  case 6:
    r = EventWait(0x1e);
    if (r == 1) {
      Map16RemoveSprites();
      g_eventStep = 7;
      return;
    }
    break;
  case 7:
    r = Map16BurstsDone();
    if (r == 1) {
      g_eventStep = 8;
      return;
    }
    break;
  case 8:
    r = EventMessages(D_0054E034);
    if (r == 1) {
      g_eventStep = 9;
      return;
    }
    break;
  case 9:
    r = EventScrollTo(0x5580000,0x600000,0x80000);
    if (r == 1) {
      g_eventStep = 10;
      return;
    }
    break;
  case 10:
    r = EventMessages(D_0054E040);
    if (r == 1) {
      g_eventStep = 0xb;
      return;
    }
    break;
  case 0xb:
    r = EventFocusCurrentActor();
    if (r == 1) {
      g_eventStep = 0xc;
      return;
    }
    break;
  case 0xc:
    SlgEventDone();
    return;
  }
  return;
}

/* 140-170: a line of the character who spoke last (Map16GetLastSpeaker: 1 Sakura ... 6 Kohran, else Ogami's); 170 also
   fades out the units of types 0x11-0x13 (the three Kouma) and takes them off the map. */
void Map16Event140() {
 switch(g_eventStep) {
 case 2: SlgEventDone(); return;
 case 1: if(EventMessage(g_map16LineFace,g_map16LineMessage)==1) g_eventStep=2; return;
 case 0: { int n=Map16GetLastSpeaker();
if(n != 0){
if(n==1) {g_map16LineFace=29; g_map16LineMessage=10007; goto done;}
if(n==2) {g_map16LineFace=74; g_map16LineMessage=10008; goto done;}
if(n==3) {g_map16LineFace=110; g_map16LineMessage=10009; goto done;}
if(n==4) {g_map16LineFace=155; g_map16LineMessage=10010; goto done;}
if(n==5) {g_map16LineFace=209; g_map16LineMessage=10011; goto done;}
if(n==6) {g_map16LineFace=137; g_map16LineMessage=10012; goto done;}
}
g_map16LineFace=11; g_map16LineMessage=10013; goto done; } }
return;
done:func_004FB250(); g_eventStep=1; }

/* The character whose remark played last (520-525 keep it). */
int Map16GetLastSpeaker(void) {
    return g_map16LastSpeaker;
}

void func_004FB250(void) {
}

void Map16Event150(){int n;switch(g_eventStep){case 0:n=Map16GetLastSpeaker();if(n==0)goto def;else if(n==1){g_map16LineFace=29;g_map16LineMessage=10014;}else if(n==2){g_map16LineFace=74;g_map16LineMessage=10015;}else if(n==3){g_map16LineFace=110;g_map16LineMessage=10016;}else if(n==4){g_map16LineFace=155;g_map16LineMessage=10017;}else if(n==5){g_map16LineFace=209;g_map16LineMessage=10018;}else if(n==6){g_map16LineFace=137;g_map16LineMessage=10019;}else{def:g_map16LineFace=11;g_map16LineMessage=10020;}func_004FB250();g_eventStep=1;return;case 1:if(EventMessage(g_map16LineFace,g_map16LineMessage)!=1)return;g_eventStep=2;return;case 2:SlgEventDone();return;}}

void Map16Event160(){int n;switch(g_eventStep){case 0:n=Map16GetLastSpeaker();if(n==0)goto def;else if(n==1){g_map16LineFace=29;g_map16LineMessage=10021;}else if(n==2){g_map16LineFace=74;g_map16LineMessage=10022;}else if(n==3){g_map16LineFace=110;g_map16LineMessage=10023;}else if(n==4){g_map16LineFace=155;g_map16LineMessage=10024;}else if(n==5){g_map16LineFace=209;g_map16LineMessage=10025;}else if(n==6){g_map16LineFace=137;g_map16LineMessage=10026;}else{def:g_map16LineFace=11;g_map16LineMessage=10027;}func_004FB250();g_eventStep=1;return;case 1:if(EventMessage(g_map16LineFace,g_map16LineMessage)!=1)return;g_eventStep=2;return;case 2:SlgEventDone();return;}}
void Map16Event170(){int n;switch(g_eventStep){case 0:n=Map16GetLastSpeaker();if(n==0)goto def;else if(n==1){g_map16LineFace=29;g_map16LineMessage=10028;}else if(n==2){g_map16LineFace=74;g_map16LineMessage=10029;}else if(n==3){g_map16LineFace=110;g_map16LineMessage=10030;}else if(n==4){g_map16LineFace=155;g_map16LineMessage=10031;}else if(n==5){g_map16LineFace=209;g_map16LineMessage=10032;}else if(n==6){g_map16LineFace=137;g_map16LineMessage=10033;}else{def:g_map16LineFace=11;g_map16LineMessage=10034;}func_004FB250();g_eventStep=3;return;
case 3:func_004CF9F0(5);Map16BlendUnitsOfType(0x11);Map16BlendUnitsOfType(0x12);Map16BlendUnitsOfType(0x13);g_eventStep=4;return;
case 4:if(EventFadeBlendedActors(0,0x1f,2)!=1)return;g_eventStep=5;return;
case 5:SlgPlaySe(0x84);Map16TakeOutUnitsOfType(0x11);Map16TakeOutUnitsOfType(0x12);Map16TakeOutUnitsOfType(0x13);Map16DeleteEnemies();g_eventStep=6;g_slgState.orderPlace=g_slgOrderCount;return;
case 6:func_004CFA00();g_eventStep=1;return;
case 1:if(EventMessage(g_map16LineFace,g_map16LineMessage)!=1)return;g_eventStep=2;return;case 2:SlgEventDone();return;}}

/* Deletes the actors out of play (SlgDeleteDeadActors), again until none of side 1 is left (at most 100 times). */
void Map16DeleteEnemies(void)
{
    for (int i = 0; i < 100; i++) {
        SlgDeleteDeadActors();
        int n = SLG_ACTOR_COUNT32;
        int found = 0;
        if (n <= 0) return;
        SlgActor* actor = g_slgState.actors;
        do {
            if (actor->side == 1) found++;
            actor++;
        } while (--n);
        if (!found) return;
    }
}

/* Draws the actors of the type blended (field_1E 0x6000); the last of them. */
SlgActor* Map16BlendUnitsOfType(unsigned short type)
{
  SlgActor* found = 0;
  int n = SLG_ACTOR_COUNT32;
  for (short i = 0; i < n; ++i) {
    SlgActor* actor = &g_slgState.actors[i];
    if (type == actor->unitType) {
      found = actor;
      if (actor->anime)
        actor->anime->field_1E = 0x6000;
    }
  }
  return found;
}

/* Takes the actors of the type out of play (step 255). */
void Map16TakeOutUnitsOfType(unsigned short type) {int n=SLG_ACTOR_COUNT32;for(short i=0;i<n;++i){SlgActor* actor=&g_slgState.actors[i];if(type==actor->unitType)actor->step=0xff;}}

/* Music 0x11, a line; the unit of type 0x1d fades out (blended) and back in on a free cell near (0x3c0, 0x438),
   facing down left. */
void Map16Event180(void)
{
  int r;

  switch(g_eventStep) {
  case 0:
    SlgPlayBgm(0x11);
    g_eventStep = 1;
    break;
  case 1:
    r = EventScrollTo(0x5580000,0x600000,0x80000);
    if (r == 1) {
      g_eventStep = 2;
      return;
    }
    break;
  case 2:
    r = EventWait(0x3c);
    if (r == 1) {
      g_eventStep = 3;
      return;
    }
    break;
  case 3:
    r = EventMessages(D_0054E048);
    if (r == 1) {
      g_eventStep = 4;
      return;
    }
    break;
  case 4:
    func_004CF9F0(5);
    g_map16MovedUnit = Map16BlendUnitsOfType(0x1d);
    g_eventStep = 5;
    return;
  case 5:
    r = EventFadeBlendedActors(0,0x1f,2);
    if (r == 1) {
      g_slgFlags = g_slgFlags | 0x40;
      g_eventStep = 6;
      return;
    }
    break;
  case 6:
    FindFreeCell(&g_map16FreeCellX,0x3c0,0x438);
    g_eventStep = 7;
    return;
  case 7:
    r = EventScrollTo((g_map16FreeCellX + -0x140) * 0x10000,(g_map16FreeCellY + -0xf0) * 0x10000,
                           0x80000);
    if (r == 1) {
      g_eventStep = 8;
      return;
    }
    break;
  case 8:
    Map16MoveUnit(g_map16MovedUnit,g_map16FreeCellX,
                   g_map16FreeCellY,2);
    g_map16MovedUnit->anime->field_1E = 0x6000;
    g_slgFlags = g_slgFlags & 0xffbf;
    g_eventStep = 9;
    return;
  case 9:
    r = EventFadeBlendedActors(0x1f,0,2);
    if (r == 1) {
      g_map16MovedUnit->anime->field_1E = 0x2000;
      g_eventStep = 10;
      return;
    }
    break;
  case 10:
    SlgEventDone();
    return;
  }
  return;
}

/* Moves the actor to (x, y) (pixels: SlgSnapToCellHeight gives the cell's), facing as given, and puts it in play there. */
void Map16MoveUnit(SlgActor* actor, short x, short y, short facing)
{
  SlgTakeActorOffCell(actor);
  SlgTurnActor(actor, (int)facing);
  SlgSetActorState(actor, 0);
  short t[2];
  SlgSnapToCellHeight(t, (int)x, (int)y);
  actor->x = t[0] << 16;
  actor->y = t[1] << 16;
  EventPlaceActor(actor);
  SlgPutActorOnCell(actor);
}

/* (SEBE09.ALL) A Kouma was beaten on its spot (flag 401, 402 or 403 by its type, Map16CheckKouma): its picture
   (BBG244-246.BIN, background 0xf4-0xf6) and lines, then the others' lines; the three flags cleared. */
void Map16Event200(void)
{
switch(g_eventStep){
case 0:
EventDeleteActor(g_map16BeatenKouma);
if(SlgGetEventFlag(401)){g_map16Event200Bin="BBG244.BIN";g_map16Event200Bg=0xf4;g_map16Event200Lines=D_0054E050;g_map16Event200Lines2=D_0054E08C;}
else if(SlgGetEventFlag(402)){g_map16Event200Bin="BBG245.BIN";g_map16Event200Bg=0xf5;g_map16Event200Lines=D_0054E064;g_map16Event200Lines2=D_0054E094;}
else{g_map16Event200Bin="BBG246.BIN";g_map16Event200Bg=0xf6;g_map16Event200Lines=D_0054E078;g_map16Event200Lines2=D_0054E09C;}
EventLoadAll("SEBE09.ALL");
EventLoadBin(g_map16Event200Bin,0x60c0000);
g_eventStep=1;
break;
case 1:
if(EventLoadBin(g_map16Event200Bin,0x60c0000)==1){g_eventStep=2;return;}
break;
case 2:
if(EventLoadAll("SEBE09.ALL")==1){SlgPlaySe(0x11e);g_eventStep=3;return;}
break;
case 3:
if(EventMessages(g_map16Event200Lines)==1){EventLoadBg(g_map16Event200Bg);SlgPlaySe(0x116);g_eventStep=4;return;}
break;
case 4:
if(EventMessages(g_map16Event200Lines2)==1){EventFreeBg();g_eventStep=5;return;}
break;
case 5:
if(EventWait(0x3c)==1){g_eventStep=6;return;}
break;
case 6:
if(EventMessages(D_0054E0A4)==1){g_eventStep=7;return;}
break;
case 7:
SlgClearEventFlag(0x191);
SlgClearEventFlag(0x192);
SlgClearEventFlag(0x193);
SlgEventDone();
return;
}
}

/* func_004FBE88 was its predecessor's jump table, not a function */

/* (SEBE09.ALL) The last Kouma beaten (201, 212, 220): its line (its face by its flag), a burst of 300 frames at
   (0x200, 0x100), then (EventFadeOutToWhite, EventFadeInFromWhite) the enemies of types 0x11-0x13 are taken off and every actor
   shown again; the stage's flags; the three flags cleared. */
void Map16Event201(void)
{
  switch (g_eventStep) {
  case 0:
    EventDeleteActor(g_map16BeatenKouma);
    EventLoadAll("SEBE09.ALL");
    if (SlgGetEventFlag(0x191)) {
      D_0054E0D0[0] = 0x153;
    } else {
      D_0054E0D0[0] = SlgGetEventFlag(0x192) ? 0x1fa : 0x1fb;
    }
    g_eventStep = 1;
    break;
  case 1:
    if (EventLoadAll("SEBE09.ALL") == 1) {
      SlgPlaySe(0x11e);
      g_eventStep = 2;
    }
    break;
  case 2:
    if (EventMessages(D_0054E0D0) == 1) g_eventStep = 3;
    break;
  case 3:
    Map16StartBurst(300, 0x1a0, 0x10, 0x200, 0x100);
    SlgPlaySe(0x87);
    g_eventStep = 4;
    break;
  case 4:
    if (EventWait(0xb4) == 1) {
      g_eventStep = 5;
      g_slgFlags |= 0x40;
    }
    break;
  case 5:
    if (EventFadeOutToWhite() == 1) g_eventStep = 6;
    break;
  case 6:
    if (g_map16Bursting == 0) {
      Map16ShowAllActors();
      g_slgFlags = ((*(unsigned int*)&g_slgFlags) & 0xfffd) | 0x20;   /* (read as 32 bits: the game's) */
      Map16TakeOutUnitsOfType(0x11);
      Map16TakeOutUnitsOfType(0x12);
      Map16TakeOutUnitsOfType(0x13);
      Map16DeleteEnemies();
      g_eventStep = 7;
    }
    break;
  case 7:
    g_eventStep = 8;
    g_slgFlags = ((*(unsigned int*)&g_slgFlags) & 0xfff7) | 0xa0;
    break;
  case 8:
    if (EventFadeInFromWhite() == 1) g_eventStep = 9;
    break;
  case 9:
    SlgClearEventFlag(0x191);
    SlgClearEventFlag(0x192);
    SlgClearEventFlag(0x193);
    SlgEventDone();
    D_00AE8EF4 = 1;
    D_00AEAF00 = 1;
    break;
  }
}

/* Every actor shown again (flag 0x80 off, its animation shown). */
void Map16ShowAllActors(void)
{
  short i;
  int n = SLG_ACTOR_COUNT32;
  for (i = 0; i < n; i++) {
    SlgActor* actor = &g_slgState.actors[i];
    if (actor) {
      actor->flags &= ~0x80;
      if (actor->anime)
        SlgHideAnime(actor->anime->handle);
    }
  }
}

/* 210, 211: as 200, with BBG247-249.BIN (background 247-249) and the Kouma's face (339, 506, 507) put into the lists. */
void Map16Event210(){
switch(g_eventStep){
case 0:{unsigned short id;EventDeleteActor(g_map16BeatenKouma);
if(SlgGetEventFlag(401)){g_map16Event210Bin="BBG247.BIN";g_map16Event210Bg=247;id=339;}
else if(SlgGetEventFlag(402)){g_map16Event210Bin="BBG248.BIN";g_map16Event210Bg=248;id=506;}
else{g_map16Event210Bin="BBG249.BIN";g_map16Event210Bg=249;id=507;}
D_0054E0E4[0]=id;D_0054E0F8[0]=id;EventLoadAll("SEBE09.ALL");EventLoadBin(g_map16Event210Bin,0x60c0000);g_eventStep=2;break;}
case 2:if(EventLoadAll("SEBE09.ALL")==1)g_eventStep=1;break;
case 1:if(EventLoadBin(g_map16Event210Bin,0x60c0000)==1){SlgPlaySe(286);g_eventStep=3;}break;
case 3:if(EventMessages(D_0054E0E4)==1){EventLoadBg(g_map16Event210Bg);SlgPlaySe(33);g_eventStep=4;}break;
case 4:if(EventMessages(D_0054E0F8)==1){EventFreeBg();g_eventStep=5;}break;
case 5:if(EventWait(60)==1)g_eventStep=6;break;
case 6:if(EventMessages(D_0054E100)==1)g_eventStep=7;break;
case 7:SlgClearEventFlag(401);SlgClearEventFlag(402);SlgClearEventFlag(403);SlgEventDone();break;
}}

void Map16Event211(){
switch(g_eventStep){
case 0:{unsigned short id;EventDeleteActor(g_map16BeatenKouma);
if(SlgGetEventFlag(401)){g_map16Event211Bin="BBG247.BIN";g_map16Event211Bg=247;id=339;}
else if(SlgGetEventFlag(402)){g_map16Event211Bin="BBG248.BIN";g_map16Event211Bg=248;id=506;}
else{g_map16Event211Bin="BBG249.BIN";g_map16Event211Bg=249;id=507;}
D_0054E120[0]=id;D_0054E12C[0]=id;EventLoadAll("SEBE09.ALL");EventLoadBin(g_map16Event211Bin,0x60c0000);g_eventStep=2;break;}
case 2:if(EventLoadAll("SEBE09.ALL")==1)g_eventStep=1;break;
case 1:if(EventLoadBin(g_map16Event211Bin,0x60c0000)==1){SlgPlaySe(286);g_eventStep=3;}break;
case 3:if(EventMessages(D_0054E120)==1){EventLoadBg(g_map16Event211Bg);SlgPlaySe(33);g_eventStep=4;}break;
case 4:if(EventMessages(D_0054E12C)==1){EventFreeBg();g_eventStep=5;}break;
case 5:if(EventWait(60)==1)g_eventStep=6;break;
case 6:if(EventMessages(D_0054E134)==1)g_eventStep=7;break;
case 7:SlgClearEventFlag(401);SlgClearEventFlag(402);SlgClearEventFlag(403);SlgEventDone();break;
}}

/* A line, then unit (2, 0x12)'s values 16, 13, 5 (Map16SetUnitValues). */
void Map16Event225(void)
{
  switch (g_eventStep) {
  case 0: g_eventStep = 1; break;
  case 1: if (EventMessages(D_0054E144) == 1) g_eventStep = 2; break;
  case 2: Map16SetUnitValues(16, 13, 5); g_eventStep = 3; break;
  case 3: SlgEventDone(); break;
  }
}

/* (SEBE09.ALL, BBG108.BIN) Once flag 198 is set: music 0x12, the view to Ogami's unit, lines, a picture slides in
   (0x6c), a line; SlgStartGameWin (unclear). */
void Map16Event230(void)
{
  switch(g_eventStep) {
  case 0:
    if (SlgGetEventFlag(0xc6)) g_eventStep = 1;
    return;
  case 1:
    EventLoadAll("SEBE09.ALL");
    g_map16Ogami = FindUnitActor(0,0);
    g_eventStep = 2;
    return;
  case 2:
    if (EventLoadBin("BBG108.BIN",0x60c0000) == 1) g_eventStep = 3;
  case 3:
    if (EventWait(0x78) == 1) g_eventStep = 4;
    return;
  case 4:
    if (func_004D1550(0x78)) { SlgPlayBgm(0x12); g_eventStep = 5; }
    return;
  case 5:
    if (EventScrollTo(g_map16Ogami->x - 0x1400000, g_map16Ogami->y - 0x1400000, 0x80000) == 1) g_eventStep = 6;
    return;
  case 6:
    if (EventWait(1) == 1) g_eventStep = 7;
    return;
  case 7:
    if (EventMessages(D_0054E14C) == 1) g_eventStep = 8;
    return;
  case 8:
    if (EventSlideInBg(0x6c)) g_eventStep = 9;
    return;
  case 9:
    if (EventMessages(D_0054E15C) == 1) g_eventStep = 10;
    return;
  case 10:
    SlgStartGameWin();
    SlgEventDone();
    return;
  }
}

/* One line each (face 233). */
void Map16Event240(){
if(EventMessages(D_0054E164)!=1)return;SlgEventDone();
}

void Map16Event241(){
if(EventMessages(D_0054E16C)!=1)return;SlgEventDone();
}

void Map16Event242(){
if(EventMessages(D_0054E174)!=1)return;SlgEventDone();
}

/* Sets unit (2, 0x12)'s three values (its unit's field_08: the status window shows them) and SlgSumUnitValues. */
void Map16SetUnitValues(unsigned char a, unsigned char b, unsigned char c)
{
  SlgActor* actor = FindUnitActor(2,0x12);
  if (actor != 0) {
    actor->unit.field_08[0] = a;
    actor->unit.field_08[1] = b;
    actor->unit.field_08[2] = c;
    SlgSumUnitValues(&actor->unit);
  }
  return;
}

/* A line and a choice (EventLips); each answer: lines and unit (2, 0x12)'s values (16, 13, 5 with sound 30,
   or 11, 9, 4 and flag 904). */
void Map16Event410(){
switch(g_eventStep){
case 0:func_004CF320();g_eventStep=1;break;
case 1:if(EventMessages(D_0054E17C)==1)g_eventStep=2;break;
case 2:if(func_004CF320()==1)g_eventStep=3;break;
case 3:if(EventLips(0xea6a,120)==1)g_eventStep=4;break;
case 4:switch(D_00AF2584){case 0:g_eventStep=11;return;case 1:g_eventStep=5;return;case 2:g_eventStep=8;return;default:g_eventStep=11;return;}
case 5:if(EventMessages(D_0054E184)==1)g_eventStep=6;break;
case 6:SlgPlaySe(30);Map16SetUnitValues(16,13,5);g_eventStep=7;break;
case 7:if(EventMessages(D_0054E190)==1)g_eventStep=14;break;
case 8:if(EventMessages(D_0054E198)==1)g_eventStep=9;break;
case 9:Map16SetUnitValues(11,9,4);SlgSetEventFlag(904);g_eventStep=10;break;
case 10:if(EventMessages(D_0054E1A4)==1)g_eventStep=14;break;
case 11:if(EventMessages(D_0054E1AC)==1)g_eventStep=12;break;
case 12:SlgPlaySe(30);Map16SetUnitValues(16,13,5);g_eventStep=13;break;
case 13:if(EventMessages(D_0054E1B4)==1)g_eventStep=14;break;
case 14:SlgEventDone();return;
}
}

/* The characters' remarks (500-505: Sakura, Sumire, Maria, Iris, Kanna, Kohran; 600-606 Ogami's, then each
   girl's; 520-525 keep who spoke for 140-170; 530-535), region G's commands. */
void Map16Event500(int event){PlayUnitOutRemark(event,1,D_00521BC8);}
void Map16Event501(int event){PlayUnitOutRemark(event,2,D_00521BD4);}
void Map16Event502(int event){PlayUnitOutRemark(event,3,D_00521BE0);}
void Map16Event503(int event){PlayUnitOutRemark(event,4,D_00521BEC);}
void Map16Event504(int event){PlayUnitOutRemark(event,6,D_00521BF8);}
void Map16Event505(int event){PlayUnitOutRemark(event,5,D_00521C04);}
void Map16Event600(int event){PlayMostTrustedRemark(event,D_00521C10);}
void Map16Event601(int event){PlayUnitRemark(event,1,D_00521C48);}
void Map16Event602(int event){PlayUnitRemark(event,2,D_00521C5C);}
void Map16Event603(int event){PlayUnitRemark(event,3,D_00521C70);}
void Map16Event604(int event){PlayUnitRemark(event,4,D_00521C84);}
void Map16Event605(int event){PlayUnitRemark(event,6,D_00521C98);}
void Map16Event606(int event){PlayUnitRemark(event,5,D_00521CAC);}
void Map16Event520(int event){g_map16LastSpeaker = SlgGetKillerCharacter();PlayActorRemark(event,0x1e,0xd0a);}
void Map16Event521(int event){g_map16LastSpeaker = SlgGetKillerCharacter();PlayActorRemark(event,0x4b,0xd0b);}
void Map16Event522(int event){g_map16LastSpeaker = SlgGetKillerCharacter();PlayActorRemark(event,0x6f,0xd0c);}
void Map16Event523(int event){g_map16LastSpeaker = SlgGetKillerCharacter();PlayActorRemark(event,0x9c,0xd0e);}
void Map16Event524(int event){g_map16LastSpeaker = SlgGetKillerCharacter();PlayActorRemark(event,0x8a,0x96e);}
void Map16Event525(int event){g_map16LastSpeaker = SlgGetKillerCharacter();PlayActorRemark(event,0xd2,0xd0d);}
void Map16Event530(int event){PlayMessageAddTrust(event,0x1e,0x7e8);}
void Map16Event531(int event){PlayMessageAddTrust(event,0x4b,0x7fe);}
void Map16Event532(int event){PlayMessageAddTrust(event,0x6f,0x814);}
void Map16Event533(int event){PlayMessageAddTrust(event,0x9c,0x82c);}
void Map16Event534(int event){PlayMessageAddTrust(event,0x8a,0x859);}
void Map16Event535(int event){PlayMessageAddTrust(event,0xd2,0x842);}

/* Map 16's scene: EventPlayMusic, its events to the SLG's event check (SlgStartEvents), its task watching the Kouma
   ("Slg::Map16:CheckKouma") and, a frame later (EventDelayCall), Map16DelayedStart. */
void StartMap16Events(void)
{
  EventPlayMusic(0xe);
  SlgStartEvents(g_map16Events);
  SlgStartTask(g_slgTaskOwner,&Map16CheckKouma,"Slg::Map16:CheckKouma");
  EventDelayCall(&Map16DelayedStart);
}

/* Every frame while SlgHasEvents holds: a Kouma (types 0x11-0x13) on one of four spots sets its flag (Map16CheckKoumaSpot). */
void Map16CheckKouma(SlgTask* task)
{
  if (SlgHasEvents() == 0) {
    SlgEndTask(task);
    return;
  }
  Map16CheckKoumaSpot(0x420,0x378,task);
  Map16CheckKoumaSpot(0x450,0x360,task);
  Map16CheckKoumaSpot(0x330,0x360,task);
  Map16CheckKoumaSpot(0x360,0x378,task);
}

/* If an enemy (field_07 1, in play, its state 0 or 8) of types 0x11-0x13 stands on the cell of (x, y): flag 400,
   and its own (401-403, Map16KoumaOnSpot). The cells (shorts x, y) are kept in the parameters' own slots (the game's). */
void Map16CheckKoumaSpot(int x, int y, SlgTask* unused){
int py=(short)y,px=(short)x;
SlgPixelToCell(&y,px,py);SlgSnapToCell(&y,px,py);
SlgPixelToCell(&y,(int)*(short*)&y,(int)*((short*)&y+1));
for(short i=0;i<(unsigned short)(*(unsigned int*)&g_slgState.actorCount);i++){
SlgActor* actor=&g_slgState.actors[i];
if(actor->field_07==1 && actor->step!=255 && (actor->state==0||actor->state==8)){
SlgSnapToCell(&x,(int)(short)(actor->x>>16),(int)(short)(actor->y>>16));
SlgPixelToCell(&x,(int)*(short*)&x,(int)*((short*)&x+1));
if(*(short*)&y==*(short*)&x && *((short*)&y+1)==*((short*)&x+1)){
SlgSetEventFlag(400);
if(actor->unitType==17){Map16KoumaOnSpot(actor,401);return;}
if(actor->unitType==18){Map16KoumaOnSpot(actor,402);return;}
if(actor->unitType==19){Map16KoumaOnSpot(actor,403);return;}
}
}
}
}

/* Sets the Kouma's flag and keeps it (g_map16BeatenKouma: the events delete it). */
void Map16KoumaOnSpot(SlgActor* actor, short flag)
{
  SlgSetEventFlag((int)flag);
  g_map16BeatenKouma = actor;
  return;
}

/* The scene's start, a frame late: the two fix sprites (Map16AddSprites), no bursts. */
void Map16DelayedStart(void)
{
  int i;
  Map16AddSprites();
  g_map16BurstCount = 0;
  i = 5;
  while (1) {
    --i;
    /* (the first burst's, five times: the game's; volatile keeps the stores) */
    *(volatile int *)&MAP16_BURSTS[0].frames = 0; *(volatile int *)&MAP16_BURSTS[0].size = 0; *(volatile int *)&MAP16_BURSTS[0].count = 0;
    *(volatile int *)&MAP16_BURSTS[0].x = 0; *(volatile int *)&MAP16_BURSTS[0].y = 0; *(volatile int *)&MAP16_BURSTS[0].shown = 0;
    if (!i) break;
  }
}

/* A burst (one of g_map16BurstCount so far): for `frames` frames, `count` sprites at a time at random within `size` pixels
   of (x, y). */
void Map16StartBurst(int frames, int size, int count, int x, int y) {
int n=g_map16BurstCount;
MAP16_BURSTS[n].frames=frames;
if(size<=0)size=1;
MAP16_BURSTS[n].size=size;
MAP16_BURSTS[n].count=count;
MAP16_BURSTS[n].x=x<<16;
MAP16_BURSTS[n].y=y<<16;
MAP16_BURSTS[n].shown=-1;
SlgTask* task=AddFixTask(13,82,Map16BurstTask,0,0);
task->arg=(char)g_map16BurstCount; ++g_map16BurstCount;
}

/* A burst's fix task (its number in arg): keeps `count` sprites (Map16BurstSpriteTask) going until its frames are over. */
void Map16BurstTask(SlgTask* task) {
 switch(task->state) {
 case 0:
 g_map16Bursting=1;func_004FCF00();
 MAP16_BURSTS[task->arg].shown=-1;
 task->state=1;
 {int now,index;
 index=task->arg; now=task->now;
 task->field_10=MAP16_BURSTS[index].frames;task->startTime=now;}break;
 case 1:
 if(MAP16_BURSTS[task->arg].shown==-1) MAP16_BURSTS[task->arg].shown=0;
 if(task->field_10>task->frames){
 int index=task->arg;
 int count=MAP16_BURSTS[index].count-MAP16_BURSTS[index].shown;
 while(count--) {
 index=task->arg;int size=MAP16_BURSTS[index].size;
 int x=((SlgRand()>>1)%size)*65536; int center=MAP16_BURSTS[index].x-(size>>1)*65536; x+=center;
 index=task->arg;size=MAP16_BURSTS[index].size;
 int y=((SlgRand()>>1)%size)*65536; center=MAP16_BURSTS[index].y-(size>>1)*65536; y+=center;
 SlgTask* child=AddFixTask(13,82,Map16BurstSpriteTask,x*2,-y*2);
 child->arg=task->arg;
 ++MAP16_BURSTS[task->arg].shown;
 }
 }else{g_map16Bursting=0;RemoveFixTask(task);}break;
 }
}

void func_004FCF00(void) {
}

/* One sprite of a burst: its animation once, then gone. */
void Map16BurstSpriteTask(SlgTask* task){
int xy[2];
if(!UpdateFixShown(task))return;
FixData* fix=GetFixData(task);
switch(task->state){
case 0:
fix->sprite->field_20=0x300;
fix->sprite->flags|=1;
SlgPlayAnime(fix->sprites,fix->sprite->bank,fix->sprite,4);
task->state=1;
case 1:
UpdateFixSprite(fix);GetFixScreenOffset(xy,fix);
if(SlgIsAnimeFinished(fix->sprite)==1){task->state=3;return;}
SlgSetAnimePos(fix->sprite,xy);SlgMoveAnime(fix->sprite->handle,xy);break;
case 3:
--MAP16_BURSTS[task->arg].shown;
SlgFreeAnime(fix->sprite);RemoveFixTask(task);break;
}
}

/* 1 once every burst's sprites are gone. */
int Map16BurstsDone(void)
{
  int sum = 0;
  int n = g_map16BurstCount;
  if (n > 0) {
    Map16Burst* burst = MAP16_BURSTS;
    do {
      sum += burst->shown;
      burst++;
    } while (--n);
  }
  if (sum == 0) return 1;
  return 0;
}

/* The two fix sprites of types 9 and 10 (sets 0x50, 0x51), until Map16RemoveSprites. */
void Map16AddSprites(void)
{
  g_map16SpritesOff = 0;
  AddFixTask(9,0x50,Map16SpriteTask,0x36f0000,0x3430000);
  AddFixTask(10,0x51,Map16SpriteTask,0x48f0000,0x3430000);
}

void Map16SpriteTask(SlgTask* task)
{
  int xy[2];
  if (UpdateFixShown(task) == 0) return;
  FixData* fix = GetFixData(task);
  switch (task->state) {
  case 0:
    task->state = 1;
    SlgPlayAnime(fix->sprites, fix->sprite->bank, fix->sprite, 4);
    break;
  case 1:
    UpdateFixSprite(fix);
    GetFixScreenOffset(xy, fix);
    if (g_map16SpritesOff == 0) {
      SlgMoveAnime(fix->sprite->handle, xy);
      return;
    }
    SlgFreeAnime(fix->sprite);
    RemoveFixTask(task);
    break;
  }
}

/* Takes Map16AddSprites's sprites off. */
void Map16RemoveSprites(void) {
    g_map16SpritesOff = 1;
}
