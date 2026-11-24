/* 71 functions from 0x00505860 to 0x005080E0: map 07's battle scene (SAKURA2/MAP/MAP07; its scenes EVS07nnn) (g_map07Events; StartMap07Events starts them), its script functions first. One original object: its data is its C's. */
#include "common.h"
#include <windows.h>
#include "scene.h"
#include "slg.h"

int EventDeleteUnit(int,short);

extern unsigned int g_eventStep;
extern int D_00AF2584;

int func_004CF320();
int EventMessages(const EventLine*);
int EventLips(int, int);
int EventAddTrust(int, int);
int SlgPlaySe(int);
void SlgEventDone();

extern "C" void PlayMostTrustedRemark(int,const EventLine*);

extern "C" void PlayActorRemark(int,int,int);

extern "C" void PlayMessageAddTrust(int,int,int);

int NewEventWalk(); int SlgSnapToCellHeight(void*,int,int); int SlgFindSideUnitType(int,int);
int EventWalkActor(int,void*,int,int,char); int EventWalkActorOf(int,short,int,int,int,char);
int DeleteEventWalk(int);
struct Map07Point { short x,y; };
struct Map07Vec { int x,y; };
struct Map07Poly { Map07Vec pos; short type, depth; Map07Vec pt[4]; };   /* a polygon SlgPutPolygon draws (unclear beyond these) */
/* The strike's task's data (Map07HitSakuraAttack, 0x60 bytes). */
struct Map07Strike {
    SlgActor* actor;            /* +0x00 the unit 0x5C's actor (its state is stepped on) */
    SlgActor* from;             /* +0x04 the actor of type 0x19: where the line starts */
    SlgActor* target;           /* +0x08 the actor of type 1: what it points at */
    Map07Vec pos;          /* +0x0C the line's start on the screen */
    short depth;                /* +0x14 */
    short angle;                /* +0x16 */
    short x1, y1;               /* +0x18 the line's two ends, along it */
    short x2, y2;               /* +0x1C */
    Map07Poly poly;         /* +0x20 the polygon drawn */
    char pad_4C[8];
    int se;                     /* +0x54 its sound */
    char pad_58[8];
};
LAYOUT_CHECK(Map07Strike, sizeof(Map07Strike) == 0x60 && OFFSET_IS(Map07Strike, poly, 0x20) && OFFSET_IS(Map07Strike, se, 0x54));
/* A path of the camera (Map07StartCameraPath starts it, Map07FollowCameraPath follows it). */
struct CameraPath {
    Map07Point* points;         /* +0x00 where to scroll to, in pixels */
    int* speeds;                /* +0x04 the speed to each (16.16) */
    short count;                /* +0x08 */
};
LAYOUT_CHECK(CameraPath, OFFSET_IS(CameraPath, count, 8));

int SlgScaleAnime(...);
extern int g_slgTaskOwner;

int SlgMoveAnime(...); int SlgSetAnimeBank(...); int SlgRestartActorAnime(...);
int SlgSetAnimeDepth(...); int SlgSetAnimeHandleDepth(...); int SlgStartTask(...);
int SlgIsTaskAlive(...); void Map07LongMoveCtrlAct(SlgTask* task); int GetGameTime(...);

void Map07ShowActorAnime(SlgActor* actor, int* pos, short b);

SlgActor* FindEventActor(int);
SlgAnime* SlgNewAnime(int,int,int*);
SlgTask* SlgStartDataTask(void (*proc)(SlgTask*),int size,const char* name);
int SlgRestartActorAnime(SlgActor*,int);
int SlgPlayAnime(int,int,SlgAnime*,int);
int SetAnimeLoop(int,int);
int SlgSetAnimeHandleDepth(int,int);
int SlgMapPointToScreen(int*,int*);
int SlgMoveAnime(int,int*);
int StopAnime(int*);
void Map07HitSakuraAttack(SlgTask* task);

void Map07SetLongMoveCtrlAct(struct LongMove* move,short delay,char fast);
int Map07FollowCameraPath();
void Map07StartCameraPath(struct CameraPath* path,short wait);


struct S6_00507060 { short a, b, c; };

void Map07TurnUnit(int unit, short facing);


int EventDeleteActor(void*);



extern "C" void PlayWaitMessages(int,const short*);

















extern "C" void PlayUnitOutRemark(int,int,const EventLine*);










extern "C" void PlayUnitRemark(int,int,const EventLine*);








void Map07Unit50Proc(SlgActor* actor, int* pos);
void Map07Unit52Proc(SlgActor* actor, int* pos);
void Map07Unit53Proc(int a0, int a1);
void Map07Unit5CProc(SlgActor* actor);
void Map07Event97();
void Map07Event98(void);
void Map07Event99(void);
void Map07Event100(void);
void Map07Event101(void);
void Map07Event102(int a);
void Map07Event103(int a);
void Map07Event104(void);
void Map07Event105(void);
void Map07Event106(int a);
void Map07Event107(int a);
void Map07Event108(void);
void Map07Event109(void);
void Map07Event110(void);
void Map07Event111(int a);
void Map07Event112(int a);
void Map07Event113(int a);
void Map07Event114(int a);
void Map07Event115(int a);
void Map07Event116(int a);
void Map07Event117(int a);
void Map07Event80(int a);
void Map07Event85(int a);
void Map07Event120(int a);
void Map07Event400(int a);
void Map07Event500(int a);
void Map07Event501(int a);
void Map07Event502(int a);
void Map07Event503(int a);
void Map07Event504(int a);
void Map07Event505(int a);
void Map07Event600(int a);
void Map07Event601(int a);
void Map07Event602(int a);
void Map07Event603(int a);
void Map07Event604(int a);
void Map07Event605(int a);
void Map07Event606(int a);
void Map07Event520(int a);
void Map07Event521(int a);
void Map07Event522(int a);
void Map07Event523(int a);
void Map07Event524(int a);
void Map07Event525(int a);
void Map07Event530(int a);
void Map07Event531(int a);
void Map07Event532(int a);
void Map07Event533(int a);
void Map07Event534(int a);
void Map07Event535(int a);
void EventUnitPlaceAndPlayOnceDepthDown();
void func_00518FE0();
extern char D_0054B0E4[], D_0054B0F4[], D_0054B104[], D_0054B114[], D_0054B124[], D_0054B134[], D_0054B16C[], D_0054B178[], D_0054B184[], D_0054B190[], D_0054B19C[], D_0054B1A8[], D_0054B1B4[], D_0054B1C0[], D_0054B1CC[], D_0054B1D8[], D_0054B1E4[], D_0054B1F0[], D_0054B218[], D_0054B224[], D_0054B230[], D_0054B23C[], D_0054B248[], D_0054B254[], D_0054B260[], D_0054B27C[], D_0054CDE4[], D_0054CDF0[], D_0054CE84[], D_0054D150[], D_0054E2A4[], D_0054EBBC[], D_0054EBD4[], D_0054ECB0[], D_0054ECC0[];   /* conditions of earlier scenes */

/* A long move (Map07SetLongMoveCtrlAct, run by Map07LongMoveCtrlAct): who walks, and along which points. */
struct LongMove {
    char kind;                  /* +0x00 0: the Flower Division's unit; else an event actor (EventWalkActorOf) */
    char unit;                  /* +0x01 the unit number (or the actor's type) */
    char sub;                   /* +0x02 (an event actor's: its placement's +0x0A high byte) */
    char count;                 /* +0x03 how many points */
    short* points;              /* +0x04 x, y pairs (in pixels) */
    int walk;                   /* +0x08 its EventWalk while it walks */
};
LAYOUT_CHECK(LongMove, sizeof(LongMove) == 12 && OFFSET_IS(LongMove, walk, 8));

signed char D_0054FA40[8] = {
    15, 14, 13, 12, 11, 10, 9, 8,
};
short D_0054FA48[36] = {
    360, 228, 436, 216, 480, 216, 528, 216, 408, 256, 456, 252, 456, 184, 334, 598,
    190, 960, 142, 986, 382, 1106, 380, 622, 236, 986, 384, 1056, 288, 574, 142, 938,
    46, 986, 286, 1104,
};
LongMove D_0054FA90 = {0, 0, 0, 4, D_0054FA48 + 14, 0};
LongMove D_0054FAA0 = {0, 2, 0, 3, D_0054FA48 + 22, 0};
LongMove D_0054FAB0 = {0, 6, 0, 4, D_0054FA48 + 28, 0};
short D_0054FABC[6] = {
    290, 576, 288, 672, 382, 624,
};
LongMove D_0054FAC8 = {1, 14, 1, 1, D_0054FABC, 0};
LongMove D_0054FAD8 = {1, 14, 2, 1, D_0054FABC + 2, 0};
LongMove D_0054FAE8 = {1, 14, 3, 1, D_0054FABC + 4, 0};
Map07Point D_0054FAF4[3] = {
    {320, 598}, {320, 1106}, {812, 408},
};
int D_0054FB00[3] = {
    0x20000, 0x20000, 0x40000,
};
CameraPath D_0054FB10 = {D_0054FAF4, D_0054FB00, 3};
EventLine D_0054FB1C[3] = {
    {273, 10000}, {271, 10051}, {-1, 0},
};
Map07Point D_0054FB28[2] = {
    {320, 1106}, {238, 1464},
};
int D_0054FB30[2] = {
    0x40000, 0x40000,
};
CameraPath D_0054FB38 = {D_0054FB28, D_0054FB30, 2};
short D_0054FB44[2] = {
    4386, 4642,
};
EventLine D_0054FB48[5] = {
    {132, 10001}, {67, 10002}, {33, 10003}, {2, 10004}, {-1, 0},
};
short D_0054FB5C[6] = {
    5410, 5666, 5922, 6178, 6434, 6690,
};
short D_0054FB68[2] = {
    4898, 5154,
};
void (*g_map07UnitProcs[13])() = {
    (void (*)())Map07Unit50Proc,
    (void (*)())Map07Unit50Proc,
    (void (*)())Map07Unit52Proc,
    (void (*)())Map07Unit53Proc,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())func_00518FE0,
    (void (*)())func_00518FE0,
    (void (*)())func_00518FE0,
    (void (*)())func_00518FE0,
    (void (*)())Map07Unit5CProc,
};
/* (the conditions are char arrays: see text_004E1350) */
char D_0054FBA0[] = "(5<=T())&PGU(GBO,UKJ);";
char D_0054FBB8[] = "PP(IKO);";
char D_0054FBC4[] = "F(98);";
char D_0054FBCC[] = "F(115);";
char D_0054FBD4[] = "F(113);";
char D_0054FBDC[] = "F(108);";
char D_0054FBE4[] = "((!NP(IOG))&((0>=LP(IOG,-1,910,1176))&(0<=LP(IOG,1,910,1176))))|((!NP(ISA))&((0>=LP(ISA,-1,910,1176))&(0<=LP(ISA,1,910,1176))))|((!NP(ISU))&((0>=LP(ISU,-1,910,1176))&(0<=LP(ISU,1,910,1176))))|((!NP(IMA))&((0>=LP(IMA,-1,910,1176))&(0<=LP(IMA,1,910,1176))))|((!NP(IIR))&((0>=LP(IIR,-1,910,1176))&(0<=LP(IIR,1,910,1176))))|((!NP(IKO))&((0>=LP(IKO,-1,910,1176))&(0<=LP(IKO,1,910,1176))))|((!NP(IKA))&((0>=LP(IKA,-1,910,1176))&(0<=LP(IKA,1,910,1176))));";
char D_0054FDA8[] = "NU(UBE);";
char D_0054FDB4[] = "((!NP(IOG))&((0>=LP(IOG,-1,624,744))&(0<=LP(IOG,1,624,744))))|((!NP(ISA))&((0>=LP(ISA,-1,624,744))&(0<=LP(ISA,1,624,744))))|((!NP(ISU))&((0>=LP(ISU,-1,624,744))&(0<=LP(ISU,1,624,744))))|((!NP(IMA))&((0>=LP(IMA,-1,624,744))&(0<=LP(IMA,1,624,744))))|((!NP(IIR))&((0>=LP(IIR,-1,624,744))&(0<=LP(IIR,1,624,744))))|((!NP(IKO))&((0>=LP(IKO,-1,624,744))&(0<=LP(IKO,1,624,744))))|((!NP(IKA))&((0>=LP(IKA,-1,624,744))&(0<=LP(IKA,1,624,744))));";
char D_0054FF68[] = "F(115)|F(109)|F(200);";
char D_0054FF80[] = "(4!=UAJ(GPL,UKA,GPL,USU))&(PFP(IKA));";
char D_0054FFA8[] = "F(115)|F(110)|F(200);";
char D_0054FFC0[] = "(4!=UAJ(GPL,USU,GPL,UKA))&(PFP(ISU));";
char D_0054FFE8[] = "F(100);";
char D_0054FFF0[] = "1=FAD(85);";
const short D_005242A8[6] = {
    130, 10005, 67, 10006, -1, 0,
};
const short D_005242B4[6] = {
    67, 10007, 130, 10008, -1, 0,
};
const EventLine D_005242C0[3] = {
    {273, 3042}, {273, 10009}, {-1, 0},
};
const EventLine D_005242CC[3] = {
    {239, 10105}, {239, 10106}, {-1, 0},
};
const EventLine D_005242D8[3] = {
    {13, 3043}, {273, 3044}, {-1, 0},
};
const EventLine D_005242E4[6] = {
    {273, 3046}, {11, 10011}, {128, 10012}, {129, 670}, {66, 671}, {-1, 0},
};
const short D_005242FC[4] = {
    239, 10013, -1, 0,
};
const short D_00524304[4] = {
    239, 10014, -1, 0,
};
const EventLine D_0052430C[3] = {
    {68, 10019}, {67, 10020}, {-1, 0},
};
const EventLine D_00524318[3] = {
    {132, 10021}, {130, 10022}, {-1, 0},
};
const EventLine D_00524324[6] = {
    {128, 10024}, {67, 10025}, {130, 10026}, {4, 10027}, {4, 10028}, {-1, 0},
};
const EventLine D_0052433C[4] = {
    {65, 10030}, {65, 10031}, {129, 10032}, {-1, 0},
};
const EventLine D_0052434C[3] = {
    {68, 10019}, {67, 10020}, {-1, 0},
};
const EventLine D_00524358[3] = {
    {132, 10021}, {130, 10022}, {-1, 0},
};
const EventLine D_00524364[6] = {
    {65, 10034}, {130, 10035}, {67, 10036}, {4, 10027}, {4, 10028}, {-1, 0},
};
const EventLine D_0052437C[4] = {
    {128, 10038}, {128, 10039}, {66, 10040}, {-1, 0},
};
const short D_0052438C[4] = {
    239, 10041, -1, 0,
};
const short D_00524394[4] = {
    239, 10042, -1, 0,
};
const short D_0052439C[4] = {
    128, 10043, -1, 0,
};
const short D_005243A4[4] = {
    128, 10044, -1, 0,
};
const short D_005243AC[4] = {
    65, 10045, -1, 0,
};
const short D_005243B4[4] = {
    65, 10046, -1, 0,
};
const short D_005243BC[4] = {
    210, 10100, -1, 0,
};
const short D_005243C4[10] = {
    129, -30536, 129, -30535, 129, -30534, 129, -30533, -1, 0,
};
const short D_005243D8[8] = {
    65, -30531, 66, -30530, 65, -30529, -1, 0,
};
const short D_005243E8[4] = {
    239, 10110, -1, 0,
};
const short D_005243F0[6] = {
    273, -5536, 273, -5526, -1, 0,
};
const EventLine D_005243FC[3] = {
    {36, 2029}, {36, 2027}, {31, 2028},
};
const EventLine D_00524408[3] = {
    {68, 2051}, {72, 2049}, {67, 2050},
};
const EventLine D_00524414[3] = {
    {117, 2073}, {117, 2071}, {112, 2072},
};
const EventLine D_00524420[3] = {
    {162, 2097}, {162, 2095}, {162, 2096},
};
const EventLine D_0052442C[3] = {
    {135, 2142}, {135, 2140}, {135, 2141},
};
const EventLine D_00524438[3] = {
    {216, 2119}, {216, 2117}, {216, 2118},
};
const EventLine D_00524444[14] = {
    {0, 0}, {0, 0}, {30, 2025}, {30, 2026}, {66, 2047}, {66, 2048}, {111, 2069}, {111, 2070}, {156, 2093},
    {156, 2094}, {210, 2115}, {210, 2116}, {129, 2138}, {129, 2139},
};
const EventLine D_0052447C[5] = {
    {36, 2023}, {30, 2022}, {29, 2019}, {29, 2020}, {29, 2021},
};
const EventLine D_00524490[5] = {
    {72, 2045}, {66, 2044}, {65, 2041}, {66, 2042}, {65, 2043},
};
const EventLine D_005244A4[5] = {
    {117, 2067}, {111, 2066}, {110, 2063}, {110, 2064}, {110, 2065},
};
const EventLine D_005244B8[5] = {
    {159, 2091}, {156, 2090}, {155, 2087}, {155, 2088}, {155, 2089},
};
const EventLine D_005244CC[5] = {
    {135, 2136}, {129, 2135}, {128, 2132}, {128, 2133}, {128, 2134},
};
const EventLine D_005244E0[6] = {
    {216, 2113}, {210, 2112}, {209, 2109}, {209, 2110}, {209, 2111}, {0, 0},
};
const EventEntry g_map07Events[51] = {
    {7080, 0x2, D_0054D150, D_0054B27C, {120, 108}, "", {120, 0}, {0, 0}, (void (*)())Map07Event80},
    {7085, 0x2, D_0054CE84, D_0054B27C, {125, 108}, "", {125, 0}, {0, 0}, (void (*)())Map07Event85},
    {7097, 0x8000, "", "", {97, 0}, "", {97, 0}, {0, 0}, Map07Event97},
    {7098, 0x8000, "", D_0054FFF0, {98, 0}, "", {98, 0}, {0, 0}, Map07Event98},
    {7099, 0x8000, "", "", {99, 0}, "", {99, 0}, {0, 0}, Map07Event99},
    {7100, 0x8000, D_0054ECC0, "", {100, 0}, "", {100, 0}, {0, 0}, Map07Event100},
    {7101, 0x8000, D_0054FFE8, "", {101, 0}, "", {101, 0}, {0, 0}, Map07Event101},
    {7102, 0x4, "", D_0054FFC0, {102, 113}, D_0054FFA8, {102, 0}, {0, 0}, (void (*)())Map07Event102},
    {7103, 0x4, "", D_0054FF80, {103, 113}, D_0054FF68, {103, 0}, {0, 0}, (void (*)())Map07Event103},
    {7104, 0x4, "", D_0054FDB4, {104, 0}, "", {104, 0}, {0, 0}, Map07Event104},
    {7105, 0x8000, D_0054EBBC, D_0054FDA8, {105, 0}, "", {105, 0}, {0, 0}, Map07Event105},
    {7106, 0x2, "", D_0054B27C, {106, 108}, D_0054EBBC, {106, 0}, {107, 0}, (void (*)())Map07Event106},
    {7107, 0x2, "", D_0054B27C, {107, 108}, D_0054EBBC, {107, 0}, {106, 0}, (void (*)())Map07Event107},
    {7108, 0x4, "", D_0054FBE4, {108, 104}, "", {108, 0}, {0, 0}, Map07Event108},
    {7109, 0x8000, D_0054E2A4, "", {109, 110}, "", {109, 0}, {0, 0}, Map07Event109},
    {7110, 0x8000, D_0054ECB0, "", {110, 109}, "", {110, 0}, {0, 0}, Map07Event110},
    {7111, 0x2, D_0054FBDC, D_0054B27C, {111, 104}, "", {111, 0}, {112, 0}, (void (*)())Map07Event111},
    {7112, 0x2, D_0054FBDC, D_0054B27C, {112, 104}, "", {112, 0}, {111, 0}, (void (*)())Map07Event112},
    {7113, 0x4, D_0054EBD4, D_0054B1E4, {113, 0}, D_0054B224, {113, 0}, {0, 0}, (void (*)())Map07Event113},
    {7114, 0x4, D_0054FBD4, D_0054B1E4, {114, 0}, D_0054B224, {114, 0}, {0, 0}, (void (*)())Map07Event114},
    {7115, 0x4, D_0054EBD4, D_0054B1C0, {115, 0}, D_0054B248, {115, 0}, {0, 0}, (void (*)())Map07Event115},
    {7116, 0x4, D_0054FBCC, D_0054B1C0, {116, 0}, D_0054B248, {116, 0}, {0, 0}, (void (*)())Map07Event116},
    {7117, 0x8, D_0054FBC4, D_0054FBB8, {117, 0}, "", {117, 0}, {0, 0}, (void (*)())Map07Event117},
    {7120, 0x2, D_0054EBBC, D_0054B27C, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map07Event120},
    {7400, 0x8, "", D_0054FBA0, {400, 0}, "", {400, 0}, {0, 0}, (void (*)())Map07Event400},
    {7500, 0x8000, "", D_0054B260, {500, 0}, D_0054B254, {500, 0}, {0, 0}, (void (*)())Map07Event500},
    {7501, 0x8000, "", D_0054B248, {501, 0}, D_0054B254, {501, 0}, {0, 0}, (void (*)())Map07Event501},
    {7502, 0x8000, "", D_0054B23C, {502, 0}, D_0054B254, {502, 0}, {0, 0}, (void (*)())Map07Event502},
    {7503, 0x8000, "", D_0054B230, {503, 0}, D_0054B254, {503, 0}, {0, 0}, (void (*)())Map07Event503},
    {7504, 0x8000, "", D_0054B224, {504, 0}, D_0054B254, {504, 0}, {0, 0}, (void (*)())Map07Event504},
    {7505, 0x8000, "", D_0054B218, {505, 0}, D_0054B254, {505, 0}, {0, 0}, (void (*)())Map07Event505},
    {7520, 0x4, "", D_0054B1F0, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map07Event520},
    {7521, 0x4, "", D_0054B1E4, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map07Event521},
    {7522, 0x4, "", D_0054B1D8, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map07Event522},
    {7523, 0x4, "", D_0054B1CC, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map07Event523},
    {7524, 0x4, "", D_0054B1C0, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map07Event524},
    {7525, 0x4, "", D_0054B1B4, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map07Event525},
    {7530, 0x10, "", D_0054B1A8, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map07Event530},
    {7531, 0x10, "", D_0054B19C, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map07Event531},
    {7532, 0x10, "", D_0054B190, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map07Event532},
    {7533, 0x10, "", D_0054B184, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map07Event533},
    {7534, 0x10, "", D_0054B178, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map07Event534},
    {7535, 0x10, "", D_0054B16C, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map07Event535},
    {7600, 0x8, "", D_0054CDF0, {0, 0}, D_0054CDE4, {0, 0}, {0, 0}, (void (*)())Map07Event600},
    {7601, 0x8, "", D_0054B134, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map07Event601},
    {7602, 0x8, "", D_0054B124, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map07Event602},
    {7603, 0x8, "", D_0054B114, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map07Event603},
    {7604, 0x8, "", D_0054B104, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map07Event604},
    {7605, 0x8, "", D_0054B0E4, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map07Event605},
    {7606, 0x8, "", D_0054B0F4, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map07Event606},
    {0, 0, 0, 0, {0, 0}, 0, {0, 0}, {0, 0}, 0},
};

int D_00B19D48 = 0;   /* the unit 0x52's scale x at its step's start (Map07Unit52Proc) */
int D_00B19D4C = 0;   /* the scale y then */
int D_00B19D50 = 0;   /* Map07Event104: what func_00519750("EVE205.BIN") gave */
short D_00B19D54 = 0;   /* the camera's path: its wait (frames), then the point it scrolls to */
CameraPath* D_00B19D58 = 0;   /* the camera's path (Map07FollowCameraPath) */
int D_00B19D5C = 0;   /* the unit 0x52's scale step at its step's start */
short D_00B19D60 = 0;   /* the unit 0x52's depth */
short D_00B19D62 = 0;   /* (nothing refers to it by its address) */
int D_00B19D64 = 0;   /* (nothing refers to it by its address) */
int D_00B19D68 = 0;   /* the unit 0x52's scale (16.16: x, then y) */
int D_00B19D6C = 0;
int D_00B19D70 = 0;   /* (nothing refers to it by its address) */
unsigned char D_00B19D74 = 0;   /* 1: the units 0x50 and 0x51 fall (Map07Event100; they set it back to 0) */
char D_00B19D75 = 0;   /* the camera path's step */
int D_00B19D78 = 0;   /* the units 0x50 and 0x51's speed at the fall's start */
char D_00B19D7C = 0;   /* the unit 0x52: 1 grow (Map07Event100), 2 grown, 3 shrink (Map07Event100), 4 gone */
short D_00B19D7E = 0;   /* the units 0x50 and 0x51's depth */
int D_00B19D80 = 0;   /* when the camera's path started */
int D_00B19D84 = 0;   /* the units 0x50 and 0x51's speed (16.16 a frame) */
int D_00B19D88 = 0;   /* the unit 0x52's scale step */
int D_00B19D8C[2] = {0};   /* (nothing refers to it by its address) */
char D_00B19D94 = 0;   /* the long moves still walking */
int D_00B19D98 = 0;   /* the long moves started (their tasks' names) */
int D_00B19D9C = 0;   /* (nothing refers to it by its address) */


/* The units 0x50 and 0x51's proc (Map07Event100): stand until D_00B19D74 is 1, then fall, faster and faster (the
   speed D_00B19D84 grows by 128 a frame up to 0x8000), until they are below the map's y 0x2A0. */
void Map07Unit50Proc(SlgActor* actor, int* pos){
int SlgSetAnimeFlags(...),SlgRestartActorAnime(...),SlgSetAnimeHandleDepth(...),SlgMoveAnime(...),GetGameTime(...),StopAnime(...);

SlgAnime* anime=actor->anime;int t,i;
switch(actor->state){
case 0:SlgSetAnimeFlags(anime,0);SlgRestartActorAnime(actor,4);D_00B19D7E=-((actor->y/2)>>16);actor->state=1;
case 1:anime->field_1E=1;anime->depth=D_00B19D7E;SlgSetAnimeHandleDepth(anime->handle,(int)D_00B19D7E);SlgMoveAnime(anime->handle,pos);
if(D_00B19D74==1){D_00B19D84=0x4000;actor->state=2;D_00B19D78=D_00B19D84;actor->moveFrom[0]=actor->x;actor->moveFrom[1]=actor->y;actor->moveStart=GetGameTime();}break;
case 2:
t=GetGameTime()>=actor->moveStart?GetGameTime()-actor->moveStart:GetGameTime()-actor->moveStart;t=t*60/1000;
actor->x=actor->moveFrom[0];actor->y=actor->moveFrom[1];D_00B19D84=D_00B19D78;
for(i=0;i<t;++i){
D_00B19D84+=128;
if(D_00B19D84>=32768){D_00B19D84=32768;actor->moveFrom[0]=actor->x;actor->state=3;actor->moveFrom[1]=actor->y;actor->moveStart=GetGameTime();}
actor->y+=D_00B19D84;
}
case 3:
if(actor->state==3){
t=GetGameTime()>=actor->moveStart?GetGameTime()-actor->moveStart:GetGameTime()-actor->moveStart;
actor->y=t*60/1000*D_00B19D84+actor->moveFrom[1];
}
anime->depth=D_00B19D7E;SlgSetAnimeHandleDepth(anime->handle,(int)D_00B19D7E);SlgMoveAnime(anime->handle,pos);
if(actor->y>0x2a00000){StopAnime(&anime->handle);D_00B19D74=0;actor->state=4;}
}
}
/* The unit 0x52's proc (Map07Event100): when D_00B19D7C is 1 it grows from nothing to its size (the scale
   D_00B19D68/6C, 16.16, by a step that shrinks by 256 a frame), sets D_00B19D7C to 2, stands, and when it is 3
   shrinks away again (D_00B19D7C 4). */
void Map07Unit52Proc(SlgActor* actor, int* pos) {
 SlgAnime* anime=actor->anime; int ticks,i;
 switch(actor->state) {
 case 0: SlgSetAnimeBank(anime,1); D_00B19D60=1-(short)((actor->y/2)>>16); actor->state=1;
 case 1: if(D_00B19D7C==1) {SlgRestartActorAnime(actor,4); D_00B19D88=8192; D_00B19D68=256; D_00B19D6C=256; actor->state=2; D_00B19D48=D_00B19D68; D_00B19D4C=D_00B19D6C; D_00B19D5C=D_00B19D88; actor->moveStart=GetGameTime(); SlgScaleAnime(anime->handle,&D_00B19D68);} break;
 case 2: anime->field_1E=1; anime->depth=D_00B19D60; SlgSetAnimeHandleDepth(anime->handle,(int)D_00B19D60); SlgMoveAnime(anime->handle,pos); SlgScaleAnime(anime->handle,&D_00B19D68);
 ticks=GetGameTime()>=actor->moveStart?GetGameTime()-actor->moveStart:GetGameTime()-actor->moveStart;
 ticks=ticks*60/1000; D_00B19D6C=D_00B19D4C; D_00B19D68=D_00B19D48; D_00B19D88=D_00B19D5C;
 for(i=0;i<ticks;++i) {D_00B19D68+=D_00B19D88;D_00B19D6C+=D_00B19D88; if(D_00B19D68>=65536) {D_00B19D68-=D_00B19D88;D_00B19D6C-=D_00B19D88;SlgScaleAnime(anime->handle,&D_00B19D68);actor->state=3;D_00B19D7C=2;return;}D_00B19D88-=256;} break;
 case 3: anime->depth=D_00B19D60;SlgSetAnimeHandleDepth(anime->handle,(int)D_00B19D60);Map07ShowActorAnime(actor,pos,1);if(D_00B19D7C==3){actor->state=4;D_00B19D48=D_00B19D68;D_00B19D4C=D_00B19D6C;D_00B19D5C=D_00B19D88;actor->moveStart=GetGameTime();}break;
 case 4: anime->field_1E=1;anime->depth=D_00B19D60;SlgMoveAnime(anime->handle,pos);SlgScaleAnime(anime->handle,&D_00B19D68);
 ticks=GetGameTime()>=actor->moveStart?GetGameTime()-actor->moveStart:GetGameTime()-actor->moveStart;
 ticks=ticks*60/1000;D_00B19D6C=D_00B19D4C;D_00B19D88=D_00B19D5C;D_00B19D68=D_00B19D48;
 for(i=0;i<ticks;++i){D_00B19D68-=D_00B19D88;D_00B19D6C-=D_00B19D88;D_00B19D88+=256;if(D_00B19D88<=0)D_00B19D88=256;if(D_00B19D68<=256){actor->state=5;D_00B19D7C=4;break;}}break;
 }
}

/* Shows an actor's animation at pos, with its field_1E. */
void Map07ShowActorAnime(SlgActor* actor, int* pos, short b) { SlgAnime* anime=actor->anime; anime->field_1E=b; SlgMoveAnime(anime->handle,pos); }

void Map07Unit53Proc(int a0, int a1) {
    int Map07PlayActorAnime(...);
    Map07PlayActorAnime(a0, a1, 2, 3);
}

/* An actor plays its animation (bank) at its place, one step behind what is there, with field_1E c. */
void Map07PlayActorAnime(SlgActor* actor, int* pos, int bank, int c) {
SlgAnime* anime=actor->anime;
switch(actor->state) { case 0: SlgSetAnimeBank(anime,bank); SlgRestartActorAnime(actor,4); actor->state=1; case 1: SlgSetAnimeDepth(anime,&actor->x); --anime->depth; SlgSetAnimeHandleDepth(anime->handle,(int)anime->depth); Map07ShowActorAnime(actor,pos,c); }
}
/* The unit 0x5C's proc (Map07Event105, "Hit Sakura::attack"): its effect (a second animation) is made, then a task
   draws the strike (Map07HitSakuraAttack) and steps the actor's state on; meanwhile it stays drawn over the actor of type 1. */
void Map07Unit5CProc(SlgActor* actor) {
 SlgActor* target=FindEventActor(1);
 int a[3],b[2];
 switch(actor->state) {
 case 0:
 actor->effect=(SlgAnime*)SlgNewAnime(1,0,a);
 actor->effect->field_20=actor->anime->field_20;
 actor->anime->flags=1;
 actor->effect->flags=0;
 ++actor->state;
 case 1: {
 SlgTask* h=SlgStartDataTask(Map07HitSakuraAttack,0x60,"Hit Sakura::attack");
 if(h) {
 ((Map07Strike*)h->data[0])->actor=actor;
 ((Map07Strike*)h->data[0])->from=FindEventActor(0x19);
 ((Map07Strike*)h->data[0])->target=target;
 ++actor->state;
 return;
 }
 break;
 }
 case 3:
 if(actor->anime->handle==0) {
 SlgRestartActorAnime(actor,4);
 SlgPlayAnime(actor->animes[0],actor->effect->bank,actor->effect,4);
 SetAnimeLoop(actor->effect->handle,1);
 }
 actor->anime->depth=target->anime->depth+1;
 actor->effect->depth=target->anime->depth-1;
 actor->effect->field_1E=target->anime->field_1E;
 actor->anime->field_1E=actor->effect->field_1E;
 SlgSetAnimeHandleDepth(actor->anime->handle,(int)actor->anime->depth);
 SlgSetAnimeHandleDepth(actor->effect->handle,(int)actor->effect->depth);
 SlgMapPointToScreen(b,&target->x);
 SlgMoveAnime(actor->anime->handle,b);
 SlgMoveAnime(actor->effect->handle,b);
 break;
 case 4:
 StopAnime(&actor->anime->handle);
 StopAnime(&actor->effect->handle);
 ++actor->state;
 break;
 }
}

/* The strike's task: a line from the actor of type 0x19 towards the target that grows 12 pixels a frame to 144
   (then the actor's state steps on), stays 60 frames, then its other end follows to 144 too and it ends. */
void Map07HitSakuraAttack(SlgTask* task) {
int SlgAtan2(...); int SlgPlaySe(...); int SlgSeCommand(...); int SlgEndTask(...); int SlgMapPointToScreen(...); int SlgPutPolygon(...); int SlgTurnPolygonCorner(...);
Map07Strike* w=(Map07Strike*)task->data[0];SlgActor* actor=w->actor;SlgActor* from=w->from;
switch(task->state){
case 0:
w->angle=SlgAtan2(w->target->y-from->y+0x200000,w->target->x-from->x);
w->x1=0;w->y1=0;*(int*)&w->x2=*(int*)&w->x1;w->se=245;SlgPlaySe(245);
++task->state;task->startTime=task->now;task->frames=0;
case 1: {
short s=task->frames*12+w->x1;w->x2=s;
if(s>=144) {w->x2=144;task->field_10s=60;++actor->state;++task->state;task->startTime=task->now;}break;}
case 2:if(task->field_10s<=task->frames){++task->state;task->startTime=task->now;}break;
default:{
short s=task->frames*12;w->x1=s;
if(s>=144) {w->x1=144;SlgSeCommand(w->se,2);++actor->state;SlgEndTask(task);return;}
}}
SlgMapPointToScreen(&w->pos,&from->x);
w->pos.y-=0x500000;
w->depth=from->anime->depth-1;
w->poly.type=31;
w->poly.depth=w->depth;
w->poly.pos=w->pos;
w->poly.pt[0].x=w->x1;
w->poly.pt[0].y=w->y1;
w->poly.pt[1].x=w->x2;
w->poly.pt[1].y=w->y2;
/* The game reads x2 and x1 again for pt[2]/pt[3]: it took them as the low words of the corners' 32-bit (x,y) pairs
   (case 0 copies x1,y1 to x2,y2 as one int). VC6 narrows `(short)(int & 0xffff)` to a word load only after CSE, so
   these stay separate loads; same values as w->x2/w->x1. */
w->poly.pt[2].x=(short)(*(int*)&w->x2&0xffff);
w->poly.pt[2].y=w->y2+2;
w->poly.pt[3].x=(short)(*(int*)&w->x1&0xffff);
w->poly.pt[3].y=w->y1+2;
SlgPutPolygon(0,&w->poly,4);SlgTurnPolygonCorner(&w->poly,2,(unsigned short)w->angle);
}
void Map07Event97(){
int SlgGetTrust(...),SlgSetEventFlag(...),SlgEventDone(...);
int a=SlgGetTrust(2),b=SlgGetTrust(6);
if(a>=25){if(b>=25){if(a<b)goto second;SlgSetEventFlag(120);SlgEventDone();return;}SlgSetEventFlag(120);}
if(b>=25){second:SlgSetEventFlag(125);}
SlgEventDone();
}

void Map07Event98(void){int func_00506270(...),SlgEventDone(...);func_00506270(0x4d,0);func_00506270(0x11,1);func_00506270(0x1b,2);func_00506270(0x25,3);func_00506270(0x39,4);func_00506270(0x43,5);func_00506270(0x2f,6);SlgEventDone();}

/* Map07Event98: a unit's trust (unit.field_0C[0]) and field_0C[1] changed by the answer the game's variable a keeps
   (1: +3, -3; 2: -3, +4; unclear which values these are), then the status updated (SlgUpdateTrustBonus). */
void func_00506270(int a,int b){
int SlgFindSideUnitType(...),SlgGetMacroVar(...),SlgUpdateTrustBonus(...);
SlgActor*p=&g_slgState.actors[SlgFindSideUnitType(0,b)];
int r=SlgGetMacroVar(a)&0xffff;
if(r==1){p->unit.field_0C[0]+=3;p->unit.field_0C[1]+=-3;SlgUpdateTrustBonus(p);}
else if(r==2){p->unit.field_0C[0]+=-3;p->unit.field_0C[1]+=4;SlgUpdateTrustBonus(p);}
}

void Map07Event99(void){int func_00506310(...),SlgEventDone(...);func_00506310(0x1d,2);func_00506310(0x31,6);SlgEventDone();}

/* Map07Event99: the unit b's maximum hp cut to two thirds, its hp to D_0054FA40[the game's variable a]/16 of that. */
void func_00506310(int a,int b){
int SlgFindSideUnitType(...),SlgGetMacroVar(...);

SlgActor*p=&g_slgState.actors[SlgFindSideUnitType(0,b)];
short raw=p->unit.maxHp;
short v=(short)(raw*2)/3;
p->unit.maxHp=v;
int r=SlgGetMacroVar(a)&0xffff;
if(r>=8)r=7;
p->unit.hp=D_0054FA40[r]*v/16;
p->unit.maxHp=v;
}
void Map07Event100(void){

int ClearEventActorFlags(...),EventPlaceUnits(...),EventLoadBin(...),EventAddActors(...),func_004CE9E0(...),EventLoadAll(...),EventFadeInFromBlack(...),EventMessage(...),EventWait(...),EventRemoveActors(...),EventMessages(...),SlgPlaySe(...),SlgEventDone(...);
switch(g_eventStep){
case 0:
D_00B19D74=0;D_00B19D7C=0;D_00B19D94=0;
ClearEventActorFlags(1,0x80);ClearEventActorFlags(3,0x80);ClearEventActorFlags(4,0x80);ClearEventActorFlags(5,0x80);
EventPlaceUnits(0x19);
g_eventStep=1;
case 1:
if(EventLoadBin("EVS07100.BIN",0x60c0000)==1){EventAddActors(0x50);EventAddActors(0x51);EventAddActors(0x52);EventAddActors(0x53);g_eventStep=2;}
return;
case 2:
func_004CE9E0(0x50);func_004CE9E0(0x51);func_004CE9E0(0x52);func_004CE9E0(0x53);
Map07SetLongMoveCtrlAct(&D_0054FA90,0x14,1);
Map07SetLongMoveCtrlAct(&D_0054FAA0,0x18,1);
Map07SetLongMoveCtrlAct(&D_0054FAB0,0x16,1);
Map07SetLongMoveCtrlAct(&D_0054FAC8,0x26,1);
Map07SetLongMoveCtrlAct(&D_0054FAD8,0x26,1);
Map07SetLongMoveCtrlAct(&D_0054FAE8,0x26,1);
Map07StartCameraPath(&D_0054FB10,0x78);
EventLoadAll("SEBE05.ALL");
g_eventStep=3;
return;
case 3:
if(EventFadeInFromBlack()==1)g_eventStep=4;
Map07FollowCameraPath();return;
case 4:
if(!D_00B19D94)g_eventStep=5;
Map07FollowCameraPath();return;
case 5:
if(EventMessage(0x111,0x2742)==1)g_eventStep=6;
Map07FollowCameraPath();return;
case 6:
if(!EventLoadAll("SEBE05.ALL"))return;
g_eventStep=7;
case 7:
if(Map07FollowCameraPath()){D_00B19D7C=1;SlgPlaySe(0xf2);g_eventStep=8;}
return;
case 8:
if(D_00B19D7C==2)g_eventStep=9;
return;
case 9:
if(EventWait(0x1e)){D_00B19D74=1;SlgPlaySe(0xf3);g_eventStep=10;}
return;
case 10:
if(EventMessage(0x10f,0xd13)==1)g_eventStep=11;
return;
case 11:
if(!D_00B19D74){D_00B19D7C=3;SlgPlaySe(0xf2);g_eventStep=12;}
return;
case 12:
if(D_00B19D7C==4){EventRemoveActors(0x50);EventRemoveActors(0x51);EventRemoveActors(0x52);EventRemoveActors(0x53);g_eventStep=13;}
return;
case 13:
if(EventWait(0x1e))g_eventStep=14;
return;
case 14:
if(EventMessages(D_0054FB1C)==1)g_eventStep=15;
return;
case 15:
SlgEventDone();
return;
}
}
/* Starts a long move ("setLongMoveCtrlAct: %d"): a task that walks a unit along a list of points (Map07LongMoveCtrlAct),
   after a delay of delay frames; D_00B19D94 counts those still walking. */
void Map07SetLongMoveCtrlAct(LongMove* move,short delay,char fast) { char name[256]; wsprintfA(name,"setLongMoveCtrlAct: %d",D_00B19D98++); SlgTask* task=(SlgTask*)SlgStartTask(g_slgTaskOwner,Map07LongMoveCtrlAct,name); if(SlgIsTaskAlive(task)) { task->field_10s=delay; task->field_12=fast; task->data[0]=move; ++D_00B19D94; } }

/* A long move's task: waits its delay, makes a walk, then walks from point to point (a unit of the Flower Division,
   or an event actor of the move's type), and ends after the last. */
void Map07LongMoveCtrlAct(SlgTask* task) {
LongMove* q=(LongMove*)task->data[0]; short xy[4]; int result,index;
if(!task->state) { if(task->field_10s>task->frames)return;
result=NewEventWalk(); q->walk=result;if(!result)return;
task->field_10s=0;++task->state;
}
index=task->field_10s;
if(!q->kind) {
SlgSnapToCellHeight(xy,q->points[index*2],q->points[index*2+1]);
result=SlgFindSideUnitType(0,q->unit);
/* (the walks take short x and y: the game pushes each word with the next one above it) */
result=EventWalkActor(q->walk,&g_slgState.actors[result],*(int*)&xy[0],*(int*)&xy[1],(char)task->field_12);
} else {
SlgSnapToCellHeight(xy,q->points[index*2],q->points[index*2+1]);
result=EventWalkActorOf(q->walk,(short)q->unit,(unsigned char)q->sub<<8,*(int*)&xy[0],*(int*)&xy[1],(char)task->field_12);
}
if(result) { index=task->field_10s+1;if(index<q->count){task->field_10s=index;return;}--D_00B19D94;DeleteEventWalk(q->walk);task->data[0]=0;SlgEndTask(task);}
}

/* The camera's path (Map07StartCameraPath starts it): after a wait, scrolls to each point in turn at its speed; 1 once at
   the last. */
int Map07FollowCameraPath() {
int SlgScrollToward(...);int SlgScrollStep(...);
int xy[2],ticks,index; CameraPath* path;
switch(D_00B19D75) {
case 0:
ticks=GetGameTime()>=D_00B19D80?GetGameTime()-D_00B19D80:GetGameTime()-D_00B19D80;
if(D_00B19D54>ticks*60/1000)return 0;
D_00B19D54=0;++D_00B19D75;
case 1:
index=D_00B19D54; path=D_00B19D58;
xy[0]=(int)path->points[index].x<<16;
xy[1]=(int)path->points[index].y<<16;
SlgScrollToward(xy,path->speeds[index]);++D_00B19D75;
case 2:
if(SlgScrollStep(&g_slgState)) {++D_00B19D54;if(D_00B19D54<D_00B19D58->count){D_00B19D75=1;return 0;}++D_00B19D75;}return 0;
default:return 1;
}
}

void Map07StartCameraPath(CameraPath* path,short wait) { D_00B19D54=wait; D_00B19D58=path; D_00B19D75=0; D_00B19D80=GetGameTime(); }
static __inline short mask_5070C0(unsigned short x){ return (short)(x & 0xff00); }
void Map07Event101(void)
{
  
  int func_004CE9F0(...), Map07StartCameraPath(...), EventLoadBin(...), Map07FollowCameraPath(...), EventWait(...);
  int SlgPlaySe(...), EventAddActors(...), func_004CE9E0(...), EventRemoveActors(...), EventMessage(...);
  int EventResumeActors(...), SlgPlayBgm(...), EventFadeInActors(...), SetEventActorFlags(...), EventFocusUnit(...);
  int EventMessages(...), EventFocusCurrentActor(...), SlgEventDone(...);
  switch (g_eventStep) {
  case 0:
    func_004CE9F0(0x4f100);
    Map07StartCameraPath(&D_0054FB38, 0);
    g_eventStep = 1;
  case 1:
    if (EventLoadBin("EVS07101.BIN", 0x60c0000) == 1)
      g_eventStep = 2;
    Map07FollowCameraPath();
    break;
  case 2:
    if (Map07FollowCameraPath())
      g_eventStep = 3;
    break;
  case 3:
    if (EventWait(0xf)) {
      SlgPlaySe(0x86);
      EventAddActors(0x54);
      EventAddActors(0x55);
      EventAddActors(0x56);
      EventAddActors(0x57);
      func_004CE9E0(0x54);
      func_004CE9E0(0x55);
      func_004CE9E0(0x56);
      func_004CE9E0(0x57);
      g_eventStep = 4;
    }
    break;
  case 4:
    if (EventWait(0xf) == 1)
      g_eventStep = 5;
    break;
  case 5:
    EventAddActors(0x58);
    EventAddActors(0x59);
    EventAddActors(0x5a);
    EventAddActors(0x5b);
    g_eventStep = 6;
    break;
  case 6:
    if (EventWait(0x4b) == 1) {
      EventRemoveActors(0x54);
      EventRemoveActors(0x55);
      EventRemoveActors(0x56);
      EventRemoveActors(0x57);
      g_eventStep = 7;
    }
    break;
  case 7:
    if (EventMessage(0x1d, 0xbe0) == 1) {
      SlgPlaySe(0x83);
      EventResumeActors(0x58);
      EventResumeActors(0x59);
      EventResumeActors(0x5a);
      EventResumeActors(0x5b);
      SlgPlayBgm(0xd);
      g_eventStep = 8;
    }
    break;
  case 8:
    if (EventWait(0x5a) == 1)
      g_eventStep = 9;
    break;
  case 9:
    if (EventMessage(0x111, 0xbe1) == 1)
      g_eventStep = 10;
    break;
  case 10:
    if (EventFadeInActors(D_0054FB44, 2)) {
      EventRemoveActors(0x58);
      EventRemoveActors(0x59);
      EventRemoveActors(0x5a);
      EventRemoveActors(0x5b);
      SetEventActorFlags(1, 0x80);
      SetEventActorFlags(3, 0x80);
      SetEventActorFlags(4, 0x80);
      SetEventActorFlags(5, 0x80);
      g_eventStep = 11;
    }
    break;
  case 11:
    if (EventFocusUnit(0, 5))
      g_eventStep = 12;
    break;
  case 12:
    if (EventMessages(D_0054FB48) == 1) {
      Map07TurnUnit(1, 1);
      Map07TurnUnit(3, 1);
      Map07TurnUnit(4, 1);
      Map07TurnUnit(5, 1);
      g_eventStep = 13;
    }
    break;
  case 13:
    if (EventFocusCurrentActor() == 1)
      g_eventStep = 14;
    break;
  case 14:
    SlgEventDone();
    break;
  }
}

/* Map07Event101: turns the unit to a facing (and restarts its animation). */
void Map07TurnUnit(int unit, short facing)
{
  int FindUnitActor(...);
  int SlgSetActorState(...);
  SlgActor *actor;
  actor = (SlgActor*)FindUnitActor(0,unit);
  actor->facing = (unsigned char)facing;
  if ((facing != FACING_UP_LEFT) && (facing != FACING_DOWN_LEFT)) {
    actor->anime->flip = 0;
    SlgSetActorState(actor,0);
    return;
  }
  actor->anime->flip = 16;
  SlgSetActorState(actor,0);
}
void Map07Event102(int a)
{
  
  PlayWaitMessages(a,D_005242A8);
}
void Map07Event103(int a){

PlayWaitMessages(a,D_005242B4);
}

void Map07Event104(void)
{
  
  int EventFadeOutMusic(...), func_00519750(...), func_004CFD70(...), EventFocusUnit(...), func_005196F0(...);
  int EventLoadBg(...), EventMessages(...), func_00519700(...), EventFreeBg(...);
  int EventPlaceUnitOf(...), func_004D0B40(...), EventLoadAll(...), SlgPlayBgm(...), EventFadeInActors(...);
  int EventMessage(...), FindEventActor(...), EventFadeOutActor(...), EventDeleteUnit(...), EventWait(...), SlgEventDone(...);
  void Map07EndTurnOrder(void);
  void Map07MovePlacementNear(int, short, short);
  switch (g_eventStep) {
  case 0:
    EventFadeOutMusic();
    D_00B19D50 = func_00519750("EVE205.BIN");
    func_004CFD70(D_00B19D50);
    g_eventStep = 1;
  case 1:
    if (EventFocusUnit(2, 8)) {
      func_005196F0();
      EventLoadBg(0xcd);
      g_eventStep = 2;
    }
    break;
  case 2:
    if (EventMessages(D_005242C0)) {
      func_00519700();
      EventFreeBg();
      Map07MovePlacementNear(0x1500, 0x300, 0x218);
      Map07MovePlacementNear(0x1600, 0x238, 0x240);
      Map07MovePlacementNear(0x1700, 0x390, 0x1c8);
      Map07MovePlacementNear(0x1800, 0x240, 0x1e0);
      Map07MovePlacementNear(0x1900, 0x3c0, 0x178);
      Map07MovePlacementNear(0x1a00, 0x330, 0x168);
      EventPlaceUnitOf(0x22, 0x1500);
      EventPlaceUnitOf(0x22, 0x1600);
      EventPlaceUnitOf(0x22, 0x1700);
      EventPlaceUnitOf(0x22, 0x1800);
      EventPlaceUnitOf(0x22, 0x1900);
      EventPlaceUnitOf(0x22, 0x1a00);
      func_004D0B40(0x22, 0x1500);
      func_004D0B40(0x22, 0x1600);
      func_004D0B40(0x22, 0x1700);
      func_004D0B40(0x22, 0x1800);
      func_004D0B40(0x22, 0x1900);
      func_004D0B40(0x22, 0x1a00);
      g_eventStep = 3;
    }
    break;
  case 3:
    if (EventLoadAll("SEBE05.ALL")) {
      SlgPlayBgm(0x10);
      g_eventStep = 4;
    }
    break;
  case 4:
    if (EventFadeInActors(D_0054FB5C, 6)) g_eventStep = 5;
    break;
  case 5:
    if (EventMessage(0x111, 0x271a)) g_eventStep = 6;
    break;
  case 6:
    if (EventFadeOutActor(FindEventActor(0x19))) {
      EventDeleteUnit(2, 8);
      g_eventStep = 7;
    }
    break;
  case 7:
    if (EventWait(0x3c) == 1) g_eventStep = 8;
    break;
  case 8:
    if (EventMessages(D_005242CC) == 1) g_eventStep = 9;
    break;
  case 9:
    if (EventWait(0x1e)) g_eventStep = 10;
    break;
  case 10:
    Map07EndTurnOrder();
    SlgEventDone();
    break;
  }
}
void Map07EndTurnOrder(void) {
    extern short g_slgOrderCount;
    g_slgState.orderPlace = g_slgOrderCount;
}

/* Map07Event104: the map's placement of character 0x16 with this key (its +0x0A) moved to the free cell nearest
   (x, y) (pixels: SlgAddCellHeight and SlgSubCellHeight convert there and back, unclear exactly how). */
void Map07MovePlacementNear(int key, short x, short y)
{
  void SlgAddCellHeight(S6_00507060*, int, int);
  void FindFreeCell(S6_00507060*, short, short);
  void SlgSubCellHeight(S6_00507060*, int, int);
  void Map07MovePlacement(int, int, short, short);
  S6_00507060 p;
  SlgAddCellHeight(&p, x, y);
  FindFreeCell(&p, p.a, p.b);
  SlgSubCellHeight(&p, p.a, p.b);
  Map07MovePlacement(0x16, key, p.a, p.b);
}
/* Moves the map's placement of character a whose +0x0A's high byte is b (SLG_PLACEMENT_0A) to (c, d). */
void Map07MovePlacement(volatile unsigned short a, volatile short b, short c, short d)
{
 SlgMapData *map=g_slgState.mapData;
 int n=map->numUnits,i;
 unsigned short *fl;
 i=0;
 if(i<n){
  fl=&SLG_PLACEMENT_0A(map->units[0]);
  do {
   if(a==map->units[i].character) {
    if(b==mask_5070C0(*fl)) break;
   }
   i++;
   fl+=8;
  } while(i<n);
 }
 if(i!=n){SlgPlacement *e=&map->units[i]; e->x=c; e->y=d;}
}
void Map07Event105(void)
{
  
  int func_004CE9F0(...), SlgFadeToWhite(...), EventLoadAll(...), EventWait(...);
  int Map07DeleteSide(...), Map07ReplaceUnit(...), EventPlaceUnits(...), EventFadeOutMusic(...);
  int EventLoadBin(...), EventFocusUnit(...), Map07ResetUnitPositions(...), SlgFadeFromWhite(...);
  int EventMessages(...), EventAddActors(...), func_004CE9E0(...), EventRemoveActors(...);
  int EventMessage(...), FindEventActor(...), EventFadeOutActor(...), EventDeleteUnit(...);
  int SlgPlayBgm(...), EventLoadBg(...), SlgStartGameWin(...), SlgEventDone(...);
  switch (g_eventStep) {
  case 0:
    func_004CE9F0(0x4f100);
    SlgFadeToWhite(0x20);
    EventLoadAll("SEBE05.ALL");
    g_slgFlags = g_slgFlags | 0x40;
    g_eventStep = 1;
    break;
  case 1:
    if (EventWait(0x1f)) {
      Map07DeleteSide(1);
      Map07ReplaceUnit(1, 1);
      Map07ReplaceUnit(2, 2);
      Map07ReplaceUnit(3, 3);
      Map07ReplaceUnit(4, 4);
      Map07ReplaceUnit(6, 6);
      Map07ReplaceUnit(5, 5);
      EventPlaceUnits(0x19);
      EventFadeOutMusic();
      g_eventStep = 2;
    }
    break;
  case 2:
    if (EventLoadAll("SEBE05.ALL") == 0)
      return;
    g_eventStep = 3;
  case 3:
    if (EventLoadBin("EVS07105.BIN", 0x60c0000) == 1) {
      g_eventStep = 4;
      return;
    }
    break;
  case 4:
    if (EventFocusUnit(2, 8)) {
      Map07ResetUnitPositions();
      SlgFadeFromWhite(0x20);
      g_eventStep = 5;
    }
    break;
  case 5:
    if (EventWait(0x1f)) {
      g_slgFlags = g_slgFlags & 0xffbf;
      g_eventStep = 6;
    }
    break;
  case 6:
    if (EventMessages(D_005242D8)) {
      EventAddActors(0x5c);
      func_004CE9E0(0x5c);
      g_eventStep = 7;
    }
    break;
  case 7:
    if (EventWait(0xa0)) {
      EventRemoveActors(0x5c);
      g_eventStep = 8;
    }
    break;
  case 8:
    if (EventMessage(0x1d, 0xbe5)) {
      g_eventStep = 9;
    }
    break;
  case 9:
    if (EventFadeOutActor(FindEventActor(0x19))) {
      EventDeleteUnit(2, 8);
      SlgPlayBgm(0x12);
      g_eventStep = 0xa;
    }
    break;
  case 10:
    if (EventMessages(D_005242E4)) {
      EventLoadBg(0x69);
      g_eventStep = 0xb;
    }
    break;
  case 11:
    if (EventMessage(0xc, 0x2a0)) {
      g_eventStep = 0xc;
    }
    break;
  case 12:
    SlgStartGameWin();
    SlgEventDone();
    break;
  }
}

/* The map's placements of unit entry v made anew (after deleting the unit b, if it is in play). */
void Map07ReplaceUnit(unsigned short v, int b){int SlgIsCharacterOut(...);int EventDeleteUnit(...);int SlgNewActor(...);int SlgPlaceActor(...);
if(SlgIsCharacterOut(0,(short)b)==1){
EventDeleteUnit(0,b);
int i=0;SlgMapData* map=g_slgState.mapData;if(map->numUnits>0){do{if(v==map->unitTable[map->units[i].unitEntry].unitType){int n=SlgNewActor(&map->units[i],i);SlgPlaceActor(&g_slgState.actors[n],&g_slgState.mapData->units[i]);map=g_slgState.mapData;}++i;}while(i<map->numUnits);}}}

/* Map07Event105: the Flower Division's units 0-6 put back on the cells of D_0054FA48's pairs, facing up left. */
void Map07ResetUnitPositions(void)
{
  SlgActor *FindUnitActor(int, int);
  void SlgTakeActorOffCell(SlgActor*), SlgSetActorState(SlgActor*, int), SlgSnapToCellHeight(short*, int, int);
  void EventPlaceActor(SlgActor*), SlgPutActorOnCell(SlgActor*);
  int i = 0;
  short *t = D_0054FA48;
  short p[2];
  do {
    SlgActor *o = FindUnitActor(0, i);
    if (o) {
      SlgTakeActorOffCell(o);
      o->facing = FACING_UP_LEFT;
      o->anime->flip = 16;
      SlgSetActorState(o, 0);
      SlgSnapToCellHeight(p, t[0] << 1, t[1] << 1);
      o->x = p[0] << 16;
      o->y = p[1] << 16;
      EventPlaceActor(o);
      SlgPutActorOnCell(o);
    }
    i++;
    t += 2;
  } while ((short)i <= 6);
}
/* Deletes every actor of a side. */
void Map07DeleteSide(unsigned short side) {
 short i=0; if((unsigned short)g_slgState.actorCount>i) do {
 SlgActor* p=&g_slgState.actors[i];
 if(side==(unsigned short)(unsigned char)p->side)EventDeleteActor(p);
 ++i; }while((int)i<(int)SLG_ACTOR_COUNT32);
}
void Map07Event106(int a)
{
  PlayWaitMessages(a,D_005242FC);
}
void Map07Event107(int a){

PlayWaitMessages(a,D_00524304);
}

void Map07Event108(void){

int EventLoadAll(...),Map07MovePlacementNear(...),EventPlaceUnitOf(...),func_004D0B40(...),EventMessage(...),EventWait(...),EventFadeInActors(...),Map07EndTurnOrder(...),SlgEventDone(...);
switch(g_eventStep){
case 0:EventLoadAll("SEBE05.ALL");g_eventStep=1;break;
case 1:Map07MovePlacementNear(0x1300,0x690,0x570);EventPlaceUnitOf(0x22,0x1300);func_004D0B40(0x22,0x1300);g_eventStep=2;return;
case 2:Map07MovePlacementNear(0x1400,0x6be,0x55a);EventPlaceUnitOf(0x22,0x1400);func_004D0B40(0x22,0x1400);g_eventStep=3;
case 3:if(EventLoadAll("SEBE05.ALL")==0)break;g_eventStep=4;
case 4:if(EventMessage(0x111,0x271f)==0)break;g_eventStep=5;return;
case 5:if(EventWait(0x1e)==0)break;g_eventStep=6;return;
case 6:if(EventFadeInActors(D_0054FB68,2)==0)break;g_eventStep=7;return;
case 7:if(EventMessage(0x111,0x2720)==0)break;g_eventStep=8;return;
case 8:if(EventWait(0x1e)==0)break;g_eventStep=9;return;
case 9:Map07EndTurnOrder();SlgEventDone();return;
}}

void Map07Event109(void){


int func_004CF320(...),EventMessage(...),EventWait(...),EventLips(...),SlgPlaySe(...),EventAddTrust(...),EventMessages(...),SlgSetEventFlag(...),SlgEventDone(...);
switch(g_eventStep){
case 0:if(func_004CF320()==0)break;g_eventStep=1;
case 1:if(EventMessage(0x82,0x2721)==0)break;g_eventStep=2;return;
case 2:if(EventWait(0x1e)==0)break;g_eventStep=3;return;
case 3:if(EventLips(0x273f,0x78)==0)break;g_eventStep=4;return;
case 4:if(EventWait(0x1e)==0)break;
 if(D_00AF2584==1){SlgPlaySe(0x14);g_eventStep=5;return;}
 if(D_00AF2584==2){SlgPlaySe(0x15);g_eventStep=7;return;}
 g_eventStep=9;return;
case 5:if(EventMessage(0x81,0x2722)==0)break;EventAddTrust(6,5);SlgPlaySe(0x15);g_eventStep=6;return;
case 6:if(EventMessages(D_0052430C)==0)break;EventAddTrust(2,-5);g_eventStep=0xc;return;
case 7:if(EventMessages(D_00524318)==0)break;EventAddTrust(6,-5);SlgPlaySe(0x14);g_eventStep=8;return;
case 8:if(EventMessage(0x42,0x2727)==0)break;EventAddTrust(2,5);g_eventStep=0xc;return;
case 9:if(EventMessages(D_00524324)==0)break;EventAddTrust(2,3);EventAddTrust(6,3);SlgSetEventFlag(200);SlgPlaySe(0x14);g_eventStep=10;return;
case 10:if(EventMessage(0x84,0x272d)==0)break;SlgPlaySe(0x14);g_eventStep=0xb;return;
case 11:if(EventMessages(D_0052433C)==0)break;g_eventStep=0xc;return;
case 12:if(EventWait(0x1e)==0)break;g_eventStep=0xd;return;
case 13:SlgEventDone();return;
}}

void Map07Event110(void){


int func_004CF320(...),EventMessage(...),EventWait(...),EventLips(...),SlgPlaySe(...),EventAddTrust(...),EventMessages(...),SlgSetEventFlag(...),SlgEventDone(...);
switch(g_eventStep){
case 0:if(func_004CF320()==0)break;g_eventStep=1;
case 1:if(EventMessage(0x43,0x2731)==0)break;g_eventStep=2;return;
case 2:if(EventWait(0x1e)==0)break;g_eventStep=3;return;
case 3:if(EventLips(0x273f,0x78)==0)break;g_eventStep=4;return;
case 4:if(EventWait(0x1e)==0)break;if(D_00AF2584==1){SlgPlaySe(0x14);g_eventStep=5;return;}if(D_00AF2584==2){SlgPlaySe(0x15);g_eventStep=7;return;}g_eventStep=9;return;
case 5:if(EventMessage(0x81,0x2722)==0)break;EventAddTrust(6,5);SlgPlaySe(0x15);g_eventStep=6;return;
case 6:if(EventMessages(D_0052434C)==0)break;EventAddTrust(2,-5);g_eventStep=0xc;return;
case 7:if(EventMessages(D_00524358)==0)break;EventAddTrust(6,-5);SlgPlaySe(0x14);g_eventStep=8;return;
case 8:if(EventMessage(0x42,0x2727)==0)break;EventAddTrust(2,5);g_eventStep=0xc;return;
case 9:if(EventMessages(D_00524364)==0)break;EventAddTrust(2,3);EventAddTrust(6,3);SlgPlaySe(0x14);SlgSetEventFlag(0xc8);g_eventStep=0xa;return;
case 10:if(EventMessage(0x45,0x2735)==0)break;SlgPlaySe(0x14);g_eventStep=0xb;return;
case 11:if(EventMessages(D_0052437C)==0)break;g_eventStep=0xc;return;
case 12:if(EventWait(0x1e)==0)break;g_eventStep=0xd;return;
case 13:SlgEventDone();return;
}}
void Map07Event111(int a){PlayWaitMessages(a,D_0052438C);}
void Map07Event112(int a){PlayWaitMessages(a,D_00524394);}
void Map07Event113(int a){if(!g_eventStep)g_slgState.felledBy=0x40;PlayWaitMessages(a,D_0052439C);}
void Map07Event114(int a){if(!g_eventStep)g_slgState.felledBy=0x40;PlayWaitMessages(a,D_005243A4);}
void Map07Event115(int a){if(!g_eventStep)g_slgState.felledBy=0x40;PlayWaitMessages(a,D_005243AC);}
void Map07Event116(int a){if(!g_eventStep)g_slgState.felledBy=0x40;PlayWaitMessages(a,D_005243B4);}
void Map07Event117(int a){PlayWaitMessages(a,D_005243BC);}
void Map07Event80(int a){PlayWaitMessages(a,D_005243C4);}
void Map07Event85(int a){PlayWaitMessages(a,D_005243D8);}
void Map07Event120(int a){PlayWaitMessages(a,D_005243E8);}
void Map07Event400(int a){PlayWaitMessages(a,D_005243F0);}

void Map07Event500(int a) {  int PlayUnitOutRemark(...); PlayUnitOutRemark(a,1,D_005243FC); }

void Map07Event501(int a) {  int PlayUnitOutRemark(...); PlayUnitOutRemark(a,2,D_00524408); }
void Map07Event502(int a){PlayUnitOutRemark(a,3,D_00524414);}
void Map07Event503(int a){PlayUnitOutRemark(a,4,D_00524420);}
void Map07Event504(int a){PlayUnitOutRemark(a,6,D_0052442C);}
void Map07Event505(int a){PlayUnitOutRemark(a,5,D_00524438);}
void Map07Event600(int a){void PlayMostTrustedRemark(int,const EventLine*);PlayMostTrustedRemark(a,D_00524444);}

void Map07Event601(int a) {  int PlayUnitRemark(...); PlayUnitRemark(a,1,D_0052447C); }

void Map07Event602(int a) {  int PlayUnitRemark(...); PlayUnitRemark(a,2,D_00524490); }
void Map07Event603(int a){PlayUnitRemark(a,3,D_005244A4);}
void Map07Event604(int a){PlayUnitRemark(a,4,D_005244B8);}
void Map07Event605(int a){PlayUnitRemark(a,6,D_005244CC);}
void Map07Event606(int a){PlayUnitRemark(a,5,D_005244E0);}
void Map07Event520(int a){PlayActorRemark(a,0x1e,0xd0a);}

void Map07Event521(int a){void PlayActorRemark(int,int,int);PlayActorRemark(a,0x42,0xd0b);}

void Map07Event522(int a){PlayActorRemark(a,0x6f,0xd0c);}

void Map07Event523(int a){PlayActorRemark(a,0x9c,0xd0e);}

void Map07Event524(int a){void PlayActorRemark(int,int,int);PlayActorRemark(a,0x81,0x96e);}

void Map07Event525(int a){PlayActorRemark(a,0xd2,0xd0d);}
void Map07Event530(int a){PlayMessageAddTrust(a,0x1e,0x7e8);}

void Map07Event531(int a){void PlayMessageAddTrust(int,int,int);PlayMessageAddTrust(a,0x42,0x7fe);}

void Map07Event532(int a){void PlayMessageAddTrust(int,int,int);PlayMessageAddTrust(a,0x6f,0x814);}

void Map07Event533(int a){void PlayMessageAddTrust(int,int,int);PlayMessageAddTrust(a,0x9c,0x82c);}

void Map07Event534(int a){PlayMessageAddTrust(a,0x81,0x859);}

void Map07Event535(int a){void PlayMessageAddTrust(int,int,int);PlayMessageAddTrust(a,0xd2,0x842);}
/* Map 07's scene: hands its events to the SLG's event check (SlgStartEvents) and its units' procs to SetEventActorProcs;
   EventPlayMusic first (with an id of the map's: unclear). */
/* Map 07's scene: hands its events to the SLG's event check (SlgStartEvents) and its units' procs to SetEventActorProcs;
   EventPlayMusic first (with an id of the map's: unclear). */
void StartMap07Events(void)
{
    void EventPlayMusic(int);
    void SlgStartEvents(const EventEntry* events);
    void SetEventActorProcs(void (**procs)());
    EventPlayMusic(6);
    SlgStartEvents(g_map07Events);
    SetEventActorProcs(g_map07UnitProcs);
}
