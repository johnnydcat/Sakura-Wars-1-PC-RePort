/* 63 functions from 0x004EB3E0 to 0x004EE7F0: map 22's battle scene (SAKURA2/MAP/MAP22; its scenes EVS22nnn) (g_map22Events; StartMap22Events starts them), its script functions first. One original object: its data is its C's. */
#include "common.h"
#include "scene.h"
#include "slg.h"
#include "event.h"

/* func_004ED44C was its predecessor's jump table, not a function; func_004EE354 was part of Map22Event410 (the
   analysis cut it off). */

/* A path through keys (SlgStartPath, SlgMovePath: text_004725C0's, as it defines it). */
struct SlgPath {
    short* key;                     /* +0x00 the key being moved to */
    int x, y;                       /* +0x04 now, 16.16 over the divisors */
    int dx, dy;                     /* +0x0C a frame's step */
    short divX, divY;               /* +0x14 */
    short keyX, keyY;               /* +0x18 the key's position */
    short frames;                   /* +0x1C left to the key (-1: done) */
    short index;                    /* +0x1E the key's number */
};
LAYOUT_CHECK(SlgPath, sizeof(SlgPath) == 0x20 && OFFSET_IS(SlgPath, frames, 0x1C));

/* The units' procs (g_map22UnitProcs) and the events, defined below. */
void RunMap22Unit51(SlgActor* actor, SlgPoint* pos);
void RunMap22Unit52(SlgActor* actor, SlgPoint* pos);
void RunMap22Unit53(SlgActor* actor, SlgPoint* pos);
void RunMap22Unit50(SlgActor* actor, SlgPoint* pos);
void RunMap22Koubu(SlgActor* actor, SlgPoint* pos);
void RunMap22StandingUnit(SlgActor* actor, SlgPoint* pos);
void RunMap22Unit68(SlgActor* actor, SlgPoint* pos);
void EventUnitPlaceAndPlayOnceDepthDown();
void Map22Event110();
void Map22Event120();
void Map22Event130(void);
void Map22Event140(void);
void Map22Event150(void);
void Map22Event160(void);
void Map22Event170(void);
void Map22Event180();
void Map22Event190(int a);
void Map22Event210(int a);
void Map22Event211(int a);
void Map22Event212(int a);
void Map22Event410();
void Map22Event500(int arg);
void Map22Event501(int a);
void Map22Event502(int a);
void Map22Event503(int a);
void Map22Event504(int a);
void Map22Event505(int a);
void Map22Event600(int a);
void Map22Event601(int arg);
void Map22Event602(int a);
void Map22Event603(int a);
void Map22Event604(int a);
void Map22Event605(int a);
void Map22Event606(int a);
void Map22Event520(int a);
void Map22Event521(int a);
void Map22Event522(int a);
void Map22Event523(int a);
void Map22Event524(int a);
void Map22Event525(int a);
void Map22Event530(int a);
void Map22Event531(int a);
void Map22Event532(int a);
void Map22Event533(int a);
void Map22Event534(int a);
void Map22Event535(int a);
extern char D_0054B0E4[], D_0054B0F4[], D_0054B104[], D_0054B114[], D_0054B124[], D_0054B134[], D_0054B16C[], D_0054B178[], D_0054B184[], D_0054B190[], D_0054B19C[], D_0054B1A8[], D_0054B1B4[], D_0054B1C0[], D_0054B1CC[], D_0054B1D8[], D_0054B1E4[], D_0054B1F0[], D_0054B218[], D_0054B224[], D_0054B230[], D_0054B23C[], D_0054B248[], D_0054B254[], D_0054B260[], D_0054B27C[], D_0054B310[];   /* conditions of earlier scenes */

signed char g_map22FlyingUnit = -1;   /* the unit type of the Koubu whose turn it is to fly (0x5A + character; Map22Event170) */
short g_map22WobbleKeys[12] = {   /* unit 0x5A's wobble: keys (x, y, frames) of a path, its x and y a scale over 0x80 */
    128, 21, 1, 21, 128, 6, 128, 21, 6, 0, 0, 0,
};
signed char g_map22CharacterBases[7] = {   /* by character (0 Ogami, 1-6): the base of its variables and flags (+7 a variable, +8 a flag) */
    0, 10, 20, 30, 50, 60, 40,
};
signed char g_map22Girls[6] = {   /* the girls (1-6) in the order Map22OrderGirls and Map22SortGirls give them */
    1, 2, 3, 6, 4, 5,
};
short g_map22GirlStarts[6] = {   /* where the first three girls start (x, y halved) */
    432, 268, 360, 256, 432, 292,
};
short D_0054CD38[2] = {   /* D_0054CD38 ... D_0054CD50: places (x, y halved) Map22Event140 and 160 move units to */
    408, 216,
};
short D_0054CD3C[2] = {
    456, 272,
};
short D_0054CD40[2] = {
    360, 248,
};
short D_0054CD44[2] = {
    456, 296,
};
short D_0054CD48[2] = {
    384, 284,
};
short D_0054CD4C[2] = {
    336, 264,
};
short D_0054CD50[2] = {
    384, 308,
};
short D_0054CD54[8] = {   /* type 0x23's units 0x11-0x18 (unit << 8 | type), for EventFadeInActors */
    4387, 4643, 4899, 5155, 5411, 5667, 5923, 6179,
};
short g_map22UnitPlaces[14] = {   /* by character (0-6): a place (x, y halved) */
    384, 240, 336, 216, 456, 228, 312, 252, 432, 264, 360, 276, 408, 204,
};
void (*g_map22UnitProcs[25])() = {
    (void (*)())RunMap22Unit50,
    (void (*)())RunMap22Unit51,
    (void (*)())RunMap22Unit52,
    (void (*)())RunMap22Unit53,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())RunMap22Koubu,
    (void (*)())RunMap22Koubu,
    (void (*)())RunMap22Koubu,
    (void (*)())RunMap22Koubu,
    (void (*)())RunMap22Koubu,
    (void (*)())RunMap22Koubu,
    (void (*)())RunMap22Koubu,
    (void (*)())RunMap22StandingUnit,
    (void (*)())RunMap22StandingUnit,
    (void (*)())RunMap22StandingUnit,
    (void (*)())RunMap22StandingUnit,
    (void (*)())RunMap22StandingUnit,
    (void (*)())RunMap22StandingUnit,
    (void (*)())RunMap22StandingUnit,
    (void (*)())RunMap22Unit68,
};
/* (the conditions are char arrays: see text_004E1350) */
char D_0054CDE4[] = "NP(IMR());";
char D_0054CDF0[] = "PP(IOG)&R(10);";
char D_0054CE00[] = "F(68);";
char D_0054CE08[] = "F(48);";
char D_0054CE10[] = "F(58);";
char D_0054CE18[] = "F(38);";
char D_0054CE20[] = "F(28);";
char D_0054CE28[] = "F(18);";
char D_0054CE30[] = "HGU(GBO,UAT,30);";
char D_0054CE44[] = "F(170);";
char D_0054CE4C[] = "HGU(GBO,UAT,0);";
char D_0054CE5C[] = "F(160);";
char D_0054CE64[] = "F(140);";
char D_0054CE6C[] = "F(130);";
char D_0054CE74[] = "HGU(GBO,UAM,0);";
char D_0054CE84[] = "F(120);";
char D_0054CE8C[] = "F(110);";
const EventLine D_0051F830[2] = {
    {256, 3101}, {-1, 0},
};
const EventLine D_0051F838[4] = {
    {11, 10000}, {11, 10001}, {11, 10002}, {-1, 0},
};
const EventLine D_0051F848[4] = {
    {256, 2147}, {256, 2143}, {256, 2144}, {-1, 0},
};
const EventLine D_0051F858[2] = {
    {255, 3027}, {-1, 0},
};
const short D_0051F860[28] = {
    30, 3338, -1, 0, 30, 3338, -1, 0, 75, 3339, -1, 0, 111, 3340, -1, 0,
    156, 3342, -1, 0, 210, 3341, -1, 0, 138, 2414, -1, 0,
};
const EventLine D_0051F898[2] = {
    {11, 10003}, {-1, 0},
};
const EventLine D_0051F8A0[2] = {
    {256, 3115}, {-1, 0},
};
const EventLine D_0051F8A8[2] = {
    {33, 3116}, {-1, 0},
};
const EventLine D_0051F8B0[2] = {
    {15, 10004}, {-1, 0},
};
const EventLine D_0051F8B8[3] = {
    {254, 3117}, {254, 3118}, {-1, 0},
};
const EventLine D_0051F8C4[2] = {
    {254, 3119}, {-1, 0},
};
const EventLine D_0051F8CC[2] = {
    {114, 3120}, {-1, 0},
};
const EventLine D_0051F8D4[2] = {
    {159, 3121}, {-1, 0},
};
const EventLine D_0051F8DC[2] = {
    {15, 10005}, {-1, 0},
};
const EventLine D_0051F8E4[2] = {
    {257, 3122}, {-1, 0},
};
const short D_0051F8EC[28] = {
    15, 10018, -1, 0, 29, 3105, -1, 0, 74, 3106, -1, 0, 110, 3107, -1, 0,
    155, 3108, -1, 0, 209, 3109, -1, 0, 137, 3110, -1, 0,
};
const EventLine D_0051F924[2] = {
    {255, 3123}, {-1, 0},
};
const short D_0051F92C[28] = {
    11, 10006, -1, 0, 29, 10007, -1, 0, 74, 10008, -1, 0, 110, 10009, -1, 0,
    155, 10010, -1, 0, 209, 10011, -1, 0, 137, 10012, -1, 0,
};
const EventLine D_0051F964[4] = {
    {257, 2147}, {257, 2246}, {257, 2144}, {-1, 0},
};
const EventLine D_0051F974[2] = {
    {258, 10100}, {-1, 0},
};
const EventLine D_0051F97C[2] = {
    {13, 10020}, {-1, 0},
};
const EventLine D_0051F984[4] = {
    {13, 10020}, {13, 10021}, {13, 10022}, {-1, 0},
};
const short D_0051F994[28] = {
    13, 10020, -1, 0, 29, 3139, -1, 0, 74, 3135, -1, 0, 110, 3131, -1, 0,
    156, 3129, -1, 0, 209, 3133, -1, 0, 137, 3137, -1, 0,
};
const short D_0051F9CC[28] = {
    13, 10020, -1, 0, 29, 3140, -1, 0, 74, 3136, -1, 0, 110, 3132, -1, 0,
    155, 3130, -1, 0, 209, 3134, -1, 0, 137, 3138, -1, 0,
};
const EventLine D_0051FA04[2] = {
    {13, 10023}, {-1, 0},
};
const EventLine D_0051FA0C[5] = {
    {258, 3143}, {258, 3144}, {258, 3145}, {258, 3141}, {-1, 0},
};
const short D_0051FA20[4] = {
    239, 10014, -1, 0,
};
const short D_0051FA28[4] = {
    239, 10015, -1, 0,
};
const short D_0051FA30[4] = {
    239, 10016, -1, 0,
};
const short D_0051FA38[4] = {
    239, 10017, -1, 0,
};
const EventLine D_0051FA40[3] = {
    {255, 3124}, {255, 3125}, {-1, 0},
};
const EventLine D_0051FA4C[3] = {
    {36, 2029}, {36, 2027}, {31, 2028},
};
const EventLine D_0051FA58[3] = {
    {81, 2051}, {81, 2049}, {76, 2050},
};
const EventLine D_0051FA64[3] = {
    {117, 2073}, {117, 2071}, {112, 2072},
};
const EventLine D_0051FA70[3] = {
    {162, 2097}, {162, 2095}, {162, 2096},
};
const EventLine D_0051FA7C[3] = {
    {144, 2142}, {144, 2140}, {144, 2141},
};
const EventLine D_0051FA88[3] = {
    {216, 2119}, {216, 2117}, {216, 2118},
};
const EventLine D_0051FA94[14] = {
    {0, 0}, {0, 0}, {30, 2025}, {30, 2026}, {75, 2047}, {75, 2048}, {111, 2069}, {111, 2070}, {156, 2093},
    {156, 2094}, {210, 2115}, {210, 2116}, {138, 2138}, {138, 2139},
};
const EventLine D_0051FACC[5] = {
    {36, 2023}, {30, 2022}, {29, 2019}, {29, 2020}, {29, 2021},
};
const EventLine D_0051FAE0[5] = {
    {81, 2045}, {75, 2044}, {74, 2041}, {75, 2042}, {74, 2043},
};
const EventLine D_0051FAF4[5] = {
    {117, 2067}, {111, 2066}, {110, 2063}, {110, 2064}, {110, 2065},
};
const EventLine D_0051FB08[5] = {
    {159, 2091}, {156, 2090}, {155, 2087}, {155, 2088}, {155, 2089},
};
const EventLine D_0051FB1C[5] = {
    {144, 2136}, {138, 2135}, {137, 2132}, {137, 2133}, {137, 2134},
};
const EventLine D_0051FB30[6] = {
    {216, 2113}, {210, 2112}, {209, 2109}, {209, 2110}, {209, 2111}, {0, 0},
};
const EventEntry g_map22Events[39] = {
    {22110, 0x8000, "", "", {110, 0}, "", {110, 0}, {0, 0}, Map22Event110},
    {22120, 0x8000, D_0054CE8C, "", {120, 0}, "", {120, 0}, {0, 0}, Map22Event120},
    {22130, 0x8000, D_0054CE84, D_0054CE74, {130, 0}, "", {130, 0}, {0, 0}, Map22Event130},
    {22140, 0x8000, D_0054CE6C, "", {140, 0}, "", {140, 0}, {0, 0}, Map22Event140},
    {22150, 0x8000, D_0054CE64, "", {150, 0}, "", {150, 0}, {0, 0}, Map22Event150},
    {22160, 0x8000, D_0054B310, "", {160, 0}, "", {160, 0}, {198, 0}, Map22Event160},
    {22170, 0x8000, D_0054CE5C, D_0054CE4C, {170, 0}, "", {170, 0}, {0, 0}, Map22Event170},
    {22180, 0x8000, D_0054CE44, "", {180, 0}, "", {180, 0}, {0, 0}, Map22Event180},
    {22190, 0x2, D_0054CE5C, D_0054B27C, {190, 0}, "", {190, 0}, {210, 0}, (void (*)())Map22Event190},
    {22210, 0x2, D_0054CE5C, D_0054B27C, {210, 0}, "", {210, 0}, {190, 0}, (void (*)())Map22Event210},
    {22211, 0x2, "", D_0054B27C, {211, 130}, "", {211, 0}, {212, 0}, (void (*)())Map22Event211},
    {22212, 0x2, "", D_0054B27C, {212, 130}, "", {212, 0}, {211, 0}, (void (*)())Map22Event212},
    {22410, 0x4, D_0054CE5C, D_0054CE30, {410, 170}, "", {410, 0}, {0, 0}, Map22Event410},
    {22500, 0x8000, D_0054CE28, D_0054B260, {500, 0}, D_0054B254, {500, 0}, {0, 0}, (void (*)())Map22Event500},
    {22501, 0x8000, D_0054CE20, D_0054B248, {501, 0}, D_0054B254, {501, 0}, {0, 0}, (void (*)())Map22Event501},
    {22502, 0x8000, D_0054CE18, D_0054B23C, {502, 0}, D_0054B254, {502, 0}, {0, 0}, (void (*)())Map22Event502},
    {22503, 0x8000, D_0054CE10, D_0054B230, {503, 0}, D_0054B254, {503, 0}, {0, 0}, (void (*)())Map22Event503},
    {22504, 0x8000, D_0054CE08, D_0054B224, {504, 0}, D_0054B254, {504, 0}, {0, 0}, (void (*)())Map22Event504},
    {22505, 0x8000, D_0054CE00, D_0054B218, {505, 0}, D_0054B254, {505, 0}, {0, 0}, (void (*)())Map22Event505},
    {22520, 0x4, D_0054CE28, D_0054B1F0, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map22Event520},
    {22521, 0x4, D_0054CE20, D_0054B1E4, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map22Event521},
    {22522, 0x4, D_0054CE18, D_0054B1D8, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map22Event522},
    {22523, 0x4, D_0054CE10, D_0054B1CC, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map22Event523},
    {22524, 0x4, D_0054CE08, D_0054B1C0, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map22Event524},
    {22525, 0x4, D_0054CE00, D_0054B1B4, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map22Event525},
    {22530, 0x10, D_0054CE28, D_0054B1A8, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map22Event530},
    {22531, 0x10, D_0054CE20, D_0054B19C, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map22Event531},
    {22532, 0x10, D_0054CE18, D_0054B190, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map22Event532},
    {22533, 0x10, D_0054CE10, D_0054B184, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map22Event533},
    {22534, 0x10, D_0054CE08, D_0054B178, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map22Event534},
    {22535, 0x10, D_0054CE00, D_0054B16C, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map22Event535},
    {22600, 0x8, "", D_0054CDF0, {0, 0}, D_0054CDE4, {0, 0}, {0, 0}, (void (*)())Map22Event600},
    {22601, 0x8, "", D_0054B134, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map22Event601},
    {22602, 0x8, "", D_0054B124, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map22Event602},
    {22603, 0x8, "", D_0054B114, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map22Event603},
    {22604, 0x8, "", D_0054B104, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map22Event604},
    {22605, 0x8, "", D_0054B0E4, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map22Event605},
    {22606, 0x8, "", D_0054B0F4, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map22Event606},
    {0, 0, 0, 0, {0, 0}, 0, {0, 0}, {0, 0}, 0},
};
/* (nothing refers to the tables from here to the end of .rdata; extern keeps them, as unreferenced consts are dropped) */
extern const short D_00520028[6] = {
    36, 2029, 36, 2027, 31, 2028,
};
extern const short D_00520034[6] = {
    81, 2051, 81, 2049, 76, 2050,
};
extern const short D_00520040[6] = {
    117, 2073, 117, 2071, 112, 2072,
};
extern const short D_0052004C[6] = {
    162, 2097, 162, 2095, 158, 2096,
};
extern const short D_00520058[6] = {
    144, 2142, 144, 2140, 144, 2141,
};
extern const short D_00520064[6] = {
    212, 2119, 216, 2117, 216, 2118,
};
extern const short D_00520070[28] = {
    0, 0, 0, 0, 1, 2025, 1, 2026, 2, 2047, 2, 2048, 3, 2069, 3, 2070,
    4, 2093, 4, 2094, 5, 2115, 5, 2116, 6, 2138, 6, 2139,
};
extern const short D_005200A8[10] = {
    1, 2023, 1, 2022, 1, 2019, 1, 2020, 1, 2021,
};
extern const short D_005200BC[10] = {
    2, 2045, 2, 2044, 2, 2041, 2, 2042, 2, 2043,
};
extern const short D_005200D0[10] = {
    3, 2067, 3, 2066, 3, 2063, 3, 2064, 3, 2065,
};
extern const short D_005200E4[10] = {
    4, 2067, 4, 2066, 4, 2063, 4, 2064, 4, 2065,
};
extern const short D_005200F8[10] = {
    5, 2113, 5, 2112, 5, 2109, 5, 2110, 5, 2111,
};
extern const short D_0052010C[10] = {
    6, 2113, 6, 2112, 6, 2109, 6, 2110, 6, 2111,
};

unsigned char g_map22Cue = 0;   /* the units 0x51-0x53 and the events wait on each other with it (1, 2, 4, 3) */
char D_00B0DC39 = 0;   /* (nothing refers to it by its address) */
short D_00B0DC3A = 0;   /* (nothing refers to it by its address) */
int D_00B0DC3C = 0;   /* (nothing refers to it by its address) */
SlgPoint g_map22ScaleFrom = {0};   /* Unit 0x5A: the scale its change started from */
SlgPoint g_map22FlyTarget = {0};   /* Unit 0x5A and the Koubu: where they fly to (16.16) */
short g_map22Speaker = 0;   /* Map22Event130: the girl who speaks (-1 none) */
char g_map22KoubuArrived = 0;   /* 1: a Koubu has arrived (unit 0x5A grows a little) */
char D_00B0DC53 = 0;   /* (nothing refers to it by its address) */
int D_00B0DC54 = 0;   /* (nothing refers to it by its address) */
SlgPoint g_map22BobPlace = {0};   /* Unit 0x50: the place it bobs about (16.16) */
short g_map22BobAngle = 0;   /* unit 0x50's bobbing angle (512 a turn) */
short g_map22GirlsInPlay[6] = {0};   /* Map22FirstGirlInPlay: the girls in play, ordered */
SlgPoint g_map22Scale = {0};   /* Unit 0x5A: its scale (16.16) */
int g_map22SpinFrom = 0;   /* unit 0x5A: its rotation when the phase started */
short D_00B0DC7C = 0;   /* (zeroed by unit 0x53, read nowhere) */
short D_00B0DC7E = 0;   /* (nothing refers to it by its address) */
int D_00B0DC80 = 0;   /* (nothing refers to it by its address) */
char g_map22Unit50Rising = 0;   /* 1: unit 0x50 rises (Map22Event120) */
short g_map22TurnCount = 0;   /* Map22Event160: the girls turned so far */
SlgPath g_map22Wobble = {0};   /* Unit 0x5A's wobble: a path through g_map22WobbleKeys's keys, its x and y a scale */
short g_map22FadeFrames = 0;   /* unit 0x53: its fades' length in frames */
char g_map22NextFlyer = 0;   /* Map22Event170: the next girl's Koubu to fly (index into g_map22Girls) */
short g_map22TurnWait = 0;   /* Map22Event160: frames between the turns */
short g_map22GirlsInPlayCount = 0;   /* Map22FirstGirlInPlay: how many of g_map22GirlsInPlay */
int D_00B0DCB0[2] = {0};   /* (nothing refers to it by its address) */
char g_map22KoubuCue = 0;   /* the Koubu and Map22Event170 wait on each other with it (2 shrink, 3 fly, 1 done) */
char D_00B0DCB9 = 0;   /* (nothing refers to it by its address) */
short D_00B0DCBA = 0;   /* (nothing refers to it by its address) */
short D_00B0DCBC[2] = {0};   /* (0, 0): the place Map22Event160 starts three girls at */




/* The functions of the other regions this file calls, as it calls them (event.h declares the event commands; these
   it doesn't, or declares otherwise: EventLoadBin and EventLoadAll with their arguments, the lists as EventLine). */
void SlgSetAnimeHandleDepth(int handle, int depth);          /* the animation's drawing order */
void SlgSetAnimeAlpha(SlgAnime* anime, int alpha);     /* its transparency (0x100 opaque) */
void SlgMoveAnime(int handle, SlgPoint* at);       /* draws it at */
void SlgScaleAnime(int handle, SlgPoint* scale);    /* its scale (16.16) */
void SlgRotateAnime(int handle, int angle);          /* its rotation (512 a turn) */
void PauseAnime(int id, int paused);
int HideAnime(int id);
int StopAnime(int* handle);
void SlgSetAnimeBank(SlgAnime* anime, unsigned short bank);
void SlgSetAnimePos(SlgAnime* anime, SlgPoint* at);
void SlgSetAnimeFlags(SlgAnime* anime, int bank);
int SlgIsAnimeFinished(SlgAnime* anime);
void SlgRestartActorAnime(SlgActor* actor, int mode);
void func_004CE3E0(SlgActor* actor);
void GetActorScreenOffset(SlgPoint* out, SlgActor* actor);
int SlgSin(int angle);
int SlgFxMul(int a, int b);
void SlgStartPath(SlgPath* path, short* keys, short divX, short divY);
int SlgMovePath(SlgPath* path);
void SlgPlaySe(int se);
int SlgIsHanagumiOut(int character);
int SlgGetTrust(int character);
void Map22ScalePoint(SlgPoint* point, SlgPoint* scale);
void Map22StartBob(int* xy);
void Map22Bob(SlgActor* actor);

/* This file's own, defined below. */
short Map22FirstGirlInPlay();
void Map22ClearRemarkFlags(void);
void Map22OrderGirls(short* starts, int count);
void Map22PlaceGirl(short* place, short character, int flag);
void Map22MoveUnit(int side, int unit, short x, short y, short facing);
void Map22RestoreUnit(short character);
void Map22EndTurnOrder(void);
void Map22TurnUnit(int character, short facing);
void Map22ReturnUnits(short* places);
void Map22SortGirls();
int Map22ScrollToOgami(int speed);
int func_004EDEE0(int speed);
void Map22DeleteSide(unsigned short side);
void Map22SetUnitValues(void);

/* The SLG core's and the events' (regions E and G) that event.h doesn't declare. */
extern short g_slgOrderCount;
int SlgIsCharacterOut(int side, int unit);
int SlgFindSideUnitType(int side, int unit);
void SlgSnapToCellHeight(short* out, int x, int y);
short SlgGetMacroVar(int var);
int SlgGetEventFlag(int flag);
void SlgSetEventFlag(int flag);
void SlgClearEventFlag(int flag);
void SlgStartEvents(const EventEntry* events);
void SlgStartGameWin(void);
void SlgEventDone(void);
void SlgUpdateTrustBonus(SlgActor* actor);
void SlgTakeActorOffCell(SlgActor* actor);
void SlgPutActorOnCell(SlgActor* actor);
void SlgSetActorState(SlgActor* actor, int state);
void SlgRaiseByCellHeight(int* out, int* xy);
int SlgIsSeStopped(void);
void SlgFadeFromBlack(int a);
void SlgFadeToWhite(int a);
void SlgFadeFromWhite(int a);
int SlgIsFadeDone(void);
void SlgFadeBgmToHalfSlow(void);
void SetClearBack(int on);
void SlgPlayBgm(int track);
int SlgPlaySe400(short n);
void SetEventActorStart(unsigned short type, short x, short y);
void EventResumeActors(unsigned short type);
void func_004CE9F0(int a);
void EventPlaceUnits(int character);
void EventPlaceUnitOf(unsigned short type, int b);
int EventFadeOutToBlack();
int EventFadeInFromBlack();
void func_004D0B40(int type, int b);
int EventFadeInActors(short* list, int count);
int EventPlayMovieInWindow(int a, int b);
int EventFadeInBg(int number, int frames, int percent);
int EventFadeOutBg(int frames, int percent);
int EventFocusCurrentActor();
void PlayWaitMessages(int unused, const short* list);
void PlayUnitRemark(int unused, int unit, const EventLine* lines);
void PlayMostTrustedRemark(int unused, const EventLine* lines);
void PlayUnitOutRemark(int unused, int unit, const EventLine* lines);
void PlayActorRemark(int unused, int face, int message);
void PlayMessageAddTrust(int unused, int face, int message);
void SetEventActorProcs(void (**procs)());   /* (event.h's takes EventActorProc*: the table is of void (*)()) */

/* The n-th of a table of two-line lists (a line and the end), as the events index them. */
#define MAP22_LINES(table, n) ((const EventLine*)(table) + (n) * 2)

/* Unit 0x51's proc: its animation's bank 0 three times, then bank 1; g_map22Cue is 1 once that is over
   (Map22Event120 waits for it). */
void RunMap22Unit51(SlgActor* actor, SlgPoint* pos)
{
    SlgAnime* anime = actor->anime;
    short depth = -1 - ((pos->y / 2) >> 16);
    anime->depth = depth;
    SlgSetAnimeHandleDepth(anime->handle, (int)depth);
    switch (actor->step) {
    case 0:
        SlgSetAnimeFlags(anime, 0);
        anime->flip = 16;
        anime->wait = 3;
        g_map22Cue = 0;
        func_004CE3E0(actor);
        EventPlaceActor(actor);
        SlgSetAnimeFlags(anime, 1);
        SlgRestartActorAnime(actor, 4);
        SlgSetAnimeAlpha(anime, 0x10100);
        ++actor->step;
    case 1:
        SlgSetAnimePos(anime, pos);
        SlgMoveAnime(anime->handle, pos);
        if (SlgIsAnimeFinished(anime)) {
            --anime->wait;
            if (anime->wait == 0) {
                anime->timer = 0;
                SlgSetAnimeBank(anime, 1);
                SlgRestartActorAnime(actor, 4);
                SlgSetAnimeAlpha(anime, 0x100);
                ++actor->step;
                return;
            }
            anime->timer = 0;
            SlgRestartActorAnime(actor, 4);
        }
        break;
    case 2:
        SlgSetAnimePos(anime, pos);
        SlgMoveAnime(anime->handle, pos);
        if (SlgIsAnimeFinished(anime))
            g_map22Cue = 1;
        break;
    }
}

/* Unit 0x52's proc: waits for g_map22Cue to be 1, plays its animation once and sets it to 2 (Map22Event150 waits
   for that). */
void RunMap22Unit52(SlgActor* actor, SlgPoint* pos)
{
    SlgAnime* anime = actor->anime;
    short depth = -1 - ((pos->y / 2) >> 16);
    anime->depth = depth;
    SlgSetAnimeHandleDepth(anime->handle, (int)depth);
    switch (actor->step) {
    case 0:
        SlgSetAnimeFlags(anime, 1);
        anime->flip = 16;
        g_map22Cue = 0;
        func_004CE3E0(actor);
        EventPlaceActor(actor);
        ++actor->step;
        break;
    case 1:
        if (g_map22Cue != 1)
            break;
        actor->step = 2;
        SlgRestartActorAnime(actor, 4);
    case 2:
        SlgSetAnimePos(anime, pos);
        SlgMoveAnime(anime->handle, pos);
        if (SlgIsAnimeFinished(anime)) {
            g_map22Cue = 2;
            ++actor->step;
        }
        break;
    default:
        SlgSetAnimePos(anime, pos);
        SlgMoveAnime(anime->handle, pos);
        break;
    }
}

/* Unit 0x53's proc: fades in over g_map22FadeFrames (62) frames and sets g_map22Cue to 1; once Map22Event150 sets it to
   4, fades out over as many and sets it to 3. */
void RunMap22Unit53(SlgActor* actor, SlgPoint* pos)
{
    SlgAnime* anime = actor->anime;
    short depth = -((pos->y / 2) >> 16);
    anime->depth = depth;
    int* handle = &anime->handle;
    SlgSetAnimeHandleDepth(anime->handle, (int)depth);
    int frames;
    switch (actor->step) {
    case 0:
        SlgSetAnimeFlags(anime, 0);
        anime->flip = 16;
        D_00B0DC7C = 0;
        g_map22FadeFrames = 62;
        func_004CE3E0(actor);
        EventPlaceActor(actor);
        SlgRestartActorAnime(actor, 4);
        SlgSetAnimeAlpha(anime, 0);
        anime->userStartTime = anime->userNow;
        ++actor->step;
        goto draw;
    case 1:
        frames = anime->userFrames;
        if (g_map22FadeFrames <= frames) {
            SlgSetAnimeAlpha(anime, 256);
            g_map22Cue = 1;
            ++actor->step;
            goto draw;
        }
        break;
    case 2:
        if (g_map22Cue == 4) {
            anime->userStartTime = anime->userNow;
            ++actor->step;
        }
        goto draw;
    case 3:
        if (g_map22FadeFrames <= anime->userFrames) {
            StopAnime(handle);
            ++actor->step;
            return;
        }
        frames = g_map22FadeFrames - anime->userFrames;
        break;
    case 4:
        g_map22Cue = 3;
        ++actor->step;
    default:
        return;
    }
    SlgSetAnimeAlpha(anime, (frames << 8) / g_map22FadeFrames);
draw:
    SlgSetAnimePos(anime, pos);
    SlgMoveAnime(*handle, pos);
}

/* Unit 0x50's proc: bobs up and down on its place (Map22Bob); once g_map22Unit50Rising is 1 (Map22Event120), rises,
   0x2621 a frame. */
void RunMap22Unit50(SlgActor* actor, SlgPoint* pos)
{
    SlgAnime* anime = actor->anime;
    anime->depth = 1 - (pos->y >> 16);
    switch (actor->state) {
    case 0:
        func_004CE3E0(actor);
        EventPlaceActor(actor);
        SlgSetAnimeFlags(anime, 0);
        anime->flip = 16;
        Map22StartBob(&actor->x);
        actor->state = 1;
        actor->height = 0;
        anime->field_1E = 0;
        g_map22Unit50Rising = 0;
        SlgRestartActorAnime(actor, 4);
        break;
    case 1:
        if (!g_map22Unit50Rising) {
            anime->userFrames = 0;
            anime->userStartTime = anime->userNow;
        }
        pos->y -= actor->height;
        SlgSetAnimePos(anime, pos);
        SlgMoveAnime(anime->handle, pos);
        if (g_map22Unit50Rising == 1)
            actor->height = anime->userFrames * 2621;
        Map22Bob(actor);
        break;
    default:
        StopAnime(&anime->handle);
        break;
    }
}

/* Unit 0x50's bobbing: its place (a pixel right of and below where it stands) and the angle. */
void Map22StartBob(int* xy)
{
    g_map22BobPlace.x = ((short)(xy[0] >> 16) + 1) << 16;
    g_map22BobPlace.y = ((short)(xy[1] >> 16) + 1) << 16;
    g_map22BobAngle = 0;
}

/* A frame of it: the angle 4 on (of 512), the actor 8 sines above or below its place. */
void Map22Bob(SlgActor* actor)
{
    short angle = (short)((g_map22BobAngle - 4) & 0x1ff);
    g_map22BobAngle = angle;
    actor->y = g_map22BobPlace.y + SlgSin(angle) * 8;
}
/* The Koubu's proc (units 0x5A-0x60: 0x5A Ogami's, then 0x5A + each girl's character). 0x5A (steps 0-6) starts
   at Ogami's unit's place at a tenth of its size and grows to half, spinning, its scale wobbling along
   g_map22WobbleKeys's path (1-2); on g_map22KoubuCue = 2 (Map22Event170) it grows to five times (3) and is back at its own
   place at full size (4), a little bigger each time a Koubu arrives (g_map22KoubuArrived); on 3 it flies to unit (2, 7)'s
   place in 60 frames (5), sets g_map22KoubuCue to 1 and grows to five times again and stops (6). The others (7-10):
   after 20 frames a sound and HideAnime; when g_map22FlyingUnit names them (g_map22KoubuCue = 3) they rise to 0xA0 height,
   fly to g_map22FlyTarget (0x5A's place) in 20 frames, stop, and set g_map22KoubuCue to 1 and g_map22KoubuArrived. */
void RunMap22Koubu(SlgActor* actor, SlgPoint* pos)
{
    SlgAnime* anime;
    SlgActor* other;
    int i;
    int moved;
    SlgPoint point;

    anime = actor->anime;
    anime->depth -= 0x40;
    switch (actor->step) {
    case 0:
        g_map22KoubuCue = 0;
        g_map22FlyingUnit = actor->unitType;
        anime->flags = 0;
        if (actor->unitType == 'Z') {
            g_map22FlyTarget.x = actor->x;
            g_map22FlyTarget.y = actor->y;
            other = FindUnitActor(0, 0);
            if (other != 0) {
                actor->x = other->x;
                actor->y = other->y;
            }
            g_map22Scale.y = 0x1999;
            g_map22Scale.x = 0x1999;
            g_map22KoubuArrived = 0;
            SlgStartPath(&g_map22Wobble, g_map22WobbleKeys, 0x80, 0x80);
            func_004CE3E0(actor);
            EventPlaceActor(actor);
            actor->height = 0x300000;
            ++actor->step;
            g_map22ScaleFrom.x = g_map22Scale.x;
            g_map22ScaleFrom.y = g_map22Scale.y;
            g_map22SpinFrom = (int)anime->wait;
            anime->userStartTime = anime->userNow;
            SlgRestartActorAnime(actor, 4);
            SlgMoveAnime(anime->handle, pos);
            SlgScaleAnime(anime->handle, &g_map22Scale);
            SlgSetAnimeHandleDepth(anime->handle, (int)anime->depth);
            return;
        } else {
            func_004CE3E0(actor);
            EventPlaceActor(actor);
            actor->height = 0x600000;
            anime->wait = 0x14;
            actor->step = 7;
            return;
        }
    case 1:
        anime->depth = -1099;
        g_map22Scale.x = g_map22ScaleFrom.x + anime->userFrames * 0x1b4;
        g_map22Scale.y = g_map22Scale.x;
        if (0x8000 <= g_map22Scale.y) {
            g_map22Scale.y = 0x8000;
            g_map22Scale.x = 0x8000;
            ++actor->step;
        }
    case 2:
        if (g_map22KoubuCue == 2) {
            g_map22KoubuCue = 0;
            g_map22ScaleFrom.x = g_map22Scale.x;
            g_map22ScaleFrom.y = g_map22Scale.y;
            g_map22SpinFrom = (int)anime->wait;
            anime->userStartTime = anime->userNow;
            actor->step = 3;
        }
        anime->wait = anime->userFrames * 4 + (short)g_map22SpinFrom;
        point.x = g_map22Wobble.x;
        point.y = g_map22Wobble.y;
        Map22ScalePoint(&point, &g_map22Scale);
        SlgMoveAnime(anime->handle, pos);
        SlgScaleAnime(anime->handle, &point);
        SlgRotateAnime(anime->handle, (int)anime->wait);
        SlgSetAnimeHandleDepth(anime->handle, (int)anime->depth);
        SlgStartPath(&g_map22Wobble, g_map22WobbleKeys, 0x80, 0x80);
        i = 0;
        if (0 < anime->userFrames) {
            do {
                moved = SlgMovePath(&g_map22Wobble);
                if (moved == 0) {
                    SlgStartPath(&g_map22Wobble, g_map22WobbleKeys, 0x80, 0x80);
                }
                ++i;
            } while (i < anime->userFrames);
            return;
        }
        break;
    case 3:
        anime->depth = -1099;
        g_map22Scale.x = g_map22ScaleFrom.x + anime->userFrames * 0x1333;
        g_map22Scale.y = g_map22Scale.x;
        anime->wait = anime->userFrames * 4 + (short)g_map22SpinFrom;
        point.x = g_map22Wobble.x;
        point.y = g_map22Wobble.y;
        Map22ScalePoint(&point, &g_map22Scale);
        SlgMoveAnime(anime->handle, pos);
        SlgScaleAnime(anime->handle, &point);
        SlgRotateAnime(anime->handle, (int)anime->wait);
        SlgSetAnimeHandleDepth(anime->handle, (int)anime->depth);
        if (0x50000 <= g_map22Scale.x) {
            actor->x = g_map22FlyTarget.x;
            actor->y = g_map22FlyTarget.y;
            func_004CE3E0(actor);
            EventPlaceActor(actor);
            g_map22FlyTarget.x = actor->x;
            g_map22FlyTarget.y = actor->y;
            g_map22Scale.y = 0x10000;
            g_map22Scale.x = 0x10000;
            actor->height = 0x600000;
            ++actor->step;
            return;
        }
        SlgStartPath(&g_map22Wobble, g_map22WobbleKeys, 0x80, 0x80);
        i = 0;
        if (0 < anime->userFrames) {
            do {
                moved = SlgMovePath(&g_map22Wobble);
                if (moved == 0) {
                    SlgStartPath(&g_map22Wobble, g_map22WobbleKeys, 0x80, 0x80);
                }
                ++i;
            } while (i < anime->userFrames);
            return;
        }
        break;
    case 4:
        if (g_map22KoubuArrived != 0) {
            g_map22KoubuArrived = 0;
            g_map22Scale.y += 0x4000;
            g_map22Scale.x = g_map22Scale.y;
        }
        if ((g_map22KoubuCue == 3) && (g_map22FlyingUnit == 'Z')) {
            other = FindUnitActor(2, 7);
            if (other != 0) {
                g_map22FlyTarget.x = other->x;
                g_map22FlyTarget.y = other->y;
            }
            anime->wait = 0x3c;
            anime->userStartTime = anime->userNow;
            actor->moveFrom[0] = actor->x;
            actor->moveFrom[1] = actor->y;
            actor->moveFrom[2] = actor->height;
            g_map22KoubuCue = 0;
            ++actor->step;
        }
        SlgMoveAnime(anime->handle, pos);
        SlgScaleAnime(anime->handle, &g_map22Scale);
        SlgSetAnimeHandleDepth(anime->handle, (int)anime->depth);
        return;

    case 5:
        if ((int)anime->wait <= anime->userFrames) {
            g_map22KoubuCue = 1;
            g_map22ScaleFrom.x = g_map22Scale.x;
            g_map22ScaleFrom.y = g_map22Scale.y;
            anime->userStartTime = anime->userNow;
            ++actor->step;
        } else {
            actor->x = actor->moveFrom[0];
            actor->y = actor->moveFrom[1];
            actor->height = actor->moveFrom[2];
            i = 0;
            if (0 < anime->userFrames) {
                do {
                    actor->x = (g_map22FlyTarget.x - actor->x) / (int)anime->wait + actor->x;
                    actor->y = (g_map22FlyTarget.y - actor->y) / (int)anime->wait + actor->y;
                    actor->height = (0x300000 - actor->height) / (int)anime->wait + actor->height;
                    ++i;
                } while (i < anime->userFrames);
            }
        }
        SlgMoveAnime(anime->handle, pos);
        SlgScaleAnime(anime->handle, &g_map22Scale);
        SlgSetAnimeHandleDepth(anime->handle, (int)anime->depth);
        return;

    case 6:
        anime->depth = -1099;
        g_map22Scale.x = g_map22ScaleFrom.x + anime->userFrames * 0x1333;
        g_map22Scale.y = g_map22Scale.x;
        if (0x50000 <= g_map22Scale.y) {
            StopAnime(&anime->handle);
            actor->step = 0xb;
        }
        SlgMoveAnime(anime->handle, pos);
        SlgScaleAnime(anime->handle, &g_map22Scale);
        SlgSetAnimeHandleDepth(anime->handle, (int)anime->depth);
        return;
    case 7:
        if ((int)anime->wait <= anime->userFrames) {
            SlgPlaySe(0x1f);
            ++actor->step;
            anime->userStartTime = anime->userNow;
            SlgRestartActorAnime(actor, 4);
            HideAnime(anime->handle);
            SlgMoveAnime(anime->handle, pos);
            SlgSetAnimeHandleDepth(anime->handle, (int)anime->depth);
            return;
        }
        break;
    case 8:
        if ((g_map22KoubuCue == 3) && ((unsigned)actor->unitType == (int)g_map22FlyingUnit)) {
            g_map22KoubuCue = 0;
            ++actor->step;
            actor->moveFrom[2] = actor->height;
            anime->userStartTime = anime->userNow;
        }
        SlgMoveAnime(anime->handle, pos);
        SlgSetAnimeHandleDepth(anime->handle, (int)anime->depth);
        return;
    case 9:
        actor->height = actor->moveFrom[2] + (anime->userFrames << 18);
        if (0xA00000 <= actor->height) {
            actor->height = 0xA00000;
            anime->wait = 0x14;
            anime->userStartTime = anime->userNow;
            actor->moveFrom[0] = actor->x;
            actor->moveFrom[1] = actor->y;
            actor->moveFrom[2] = actor->height;
            ++actor->step;
        }
        SlgMoveAnime(anime->handle, pos);
        SlgSetAnimeHandleDepth(anime->handle, (int)anime->depth);
        return;
    case 10:
        if ((int)anime->wait <= anime->userFrames) {
            g_map22KoubuCue = 1;
            g_map22KoubuArrived = 1;
            StopAnime(&anime->handle);
            ++actor->step;
        } else {
            actor->x = actor->moveFrom[0];
            actor->y = actor->moveFrom[1];
            actor->height = actor->moveFrom[2];
            i = 0;
            if (0 < anime->userFrames) {
                do {
                    actor->x = (g_map22FlyTarget.x - actor->x) / (int)anime->wait + actor->x;
                    actor->y = (g_map22FlyTarget.y - actor->y) / (int)anime->wait + actor->y;
                    actor->height = (0x600000 - actor->height) / (int)anime->wait + actor->height;
                    ++i;
                } while (i < anime->userFrames);
            }
        }
        SlgMoveAnime(anime->handle, pos);
        SlgSetAnimeHandleDepth(anime->handle, (int)anime->depth);
    }
    return;
}

/* A point times a scale (16.16, each axis). */
void Map22ScalePoint(SlgPoint* point, SlgPoint* scale)
{
    int v;
    v = SlgFxMul(point->x, scale->x);
    point->x = v;
    v = SlgFxMul(point->y, scale->y);
    point->y = v;
}

/* The standing units' proc (0x61-0x67: one per character, the character in its facing, 0 Ogami): drawn paused
   (flags 3; field_1E 0x6000 if the character's unit is out of play, unclear), until g_map22FlyingUnit names its Koubu
   (0x5A + character): then played. Ogami's plays from the start. */
void RunMap22StandingUnit(SlgActor* actor, SlgPoint* pos)
{
    SlgAnime* anime = actor->anime;
    switch (actor->step) {
    case 0:
        func_004CE3E0(actor);
        EventPlaceActor(actor);
        GetActorScreenOffset(pos, actor);
        anime->field_20 = (unsigned short)actor->facing << 6;
        if (actor->facing == 0) {
            anime->flags = 1;
            SlgRestartActorAnime(actor, 4);
            anime->flags = 0;
            actor->step = 2;
        } else {
            if (SlgIsHanagumiOut(actor->facing) == 1)
                anime->field_1E = 0x6000;
            anime->flags = 3;
            SlgRestartActorAnime(actor, 4);
            PauseAnime(anime->handle, 1);
            ++actor->step;
        }
    case 1:
        if (g_map22FlyingUnit - 90 == (unsigned)actor->facing) {
            anime->flags = 0;
            PauseAnime(anime->handle, 0);
            ++actor->step;
        }
    }
    --anime->depth;
    SlgMoveAnime(anime->handle, pos);
    SlgSetAnimeHandleDepth(anime->handle, anime->depth);
}

/* The first of the girls in g_map22Girls whose units are in play (SlgIsHanagumiOut 0), by SlgGetTrust's value, highest
   first (g_map22GirlsInPlay keeps them, g_map22GirlsInPlayCount their count); -1 if none is. */
short Map22FirstGirlInPlay()
{
    g_map22GirlsInPlayCount = 0;
    for (int i = 0; i < 6; ++i)
        if (!SlgIsHanagumiOut(g_map22Girls[i]))
            g_map22GirlsInPlay[g_map22GirlsInPlayCount++] = g_map22Girls[i];
    for (i = 0; i < g_map22GirlsInPlayCount - 1; ++i) {
        int best = SlgGetTrust(g_map22GirlsInPlay[i]);
        int index = i;
        for (int j = i + 1; j < g_map22GirlsInPlayCount; ++j) {
            int v = SlgGetTrust(g_map22GirlsInPlay[j]);
            if (v > best) {
                best = v;
                index = j;
            }
        }
        int t = g_map22GirlsInPlay[index];
        g_map22GirlsInPlay[index] = g_map22GirlsInPlay[i];
        g_map22GirlsInPlay[i] = t;
    }
    if (!g_map22GirlsInPlayCount)
        return -1;
    return g_map22GirlsInPlay[0];
}

/* EVS22110.BIN: the battle's start. Orders the girls (Map22OrderGirls: the first three start at g_map22GirlStarts's places),
   unit 0x50 on the map, the sounds loaded; Ogami's and the first three girls' units get their types' values back. */
void Map22Event110()
{
    switch (g_eventStep) {
    case 0:
        g_slgFlags &= 0xfff7;
        Map22ClearRemarkFlags();
        Map22OrderGirls(g_map22GirlStarts, 3);
        ClearEventActorFlags(26, 128);
        g_eventStep = 1;
    case 1:
        if (!EventLoadBin("EVS22110.BIN", 0x6080000))
            break;
        EventAddActors(80);
        EventLoadAll("SEBE07.ALL");
        g_eventStep = 2;
    case 2:
        if (EventFadeInFromBlack() == 1) {
            Map22RestoreUnit(0);
            Map22RestoreUnit(g_map22Girls[0]);
            Map22RestoreUnit(g_map22Girls[1]);
            Map22RestoreUnit(g_map22Girls[2]);
            g_eventStep = 3;
        }
        break;
    case 3:
        if (EventLoadAll("SEBE07.ALL") == 1)
            g_eventStep = 4;
        break;
    case 4:
        SlgEventDone();
        break;
    }
}

/* Clears the flags 18, 28, 38, 58, 68 and 48 (the conditions "F(18);" ... of the events 500-505). */
void Map22ClearRemarkFlags(void)
{
    SlgClearEventFlag(0x12);
    SlgClearEventFlag(0x1c);
    SlgClearEventFlag(0x26);
    SlgClearEventFlag(0x3a);
    SlgClearEventFlag(0x44);
    SlgClearEventFlag(0x30);
}

/* Orders the girls (1-6) in g_map22Girls: those whose variable g_map22CharacterBases[c] + 7 is set first, then the others, each
   part by SlgGetTrust's value, highest first; the first `count` start at the places `starts` gives (x, y in
   pairs; Map22PlaceGirl). */
void Map22OrderGirls(short* starts, int count)
{
    int n = 0;
    int id = 1;
    signed char* tail = &g_map22Girls[5];
    for (; id < 7; ++id) {
        if (SlgGetMacroVar(g_map22CharacterBases[id] + 7))
            g_map22Girls[n++] = id;
        else
            *tail-- = id;
    }
    int i = 0;
    while (i < n - 1) {
        int item = g_map22Girls[i];
        int best = SlgGetTrust(item), index = i;
        for (int j = i + 1; j < n; ++j) {
            int v = SlgGetTrust(g_map22Girls[j]);
            if (v > best) {
                best = v;
                index = j;
            }
        }
        int t = g_map22Girls[index];
        g_map22Girls[index] = g_map22Girls[i];
        ++i;
        g_map22Girls[i - 1] = t;
    }
    for (i = n; i < 5; ++i) {
        int best = SlgGetTrust(g_map22Girls[i]), index = i;
        for (int j = i + 1; j < 6; ++j) {
            int v = SlgGetTrust(g_map22Girls[j]);
            if (v > best) {
                best = v;
                index = j;
            }
        }
        int t = g_map22Girls[index];
        g_map22Girls[index] = g_map22Girls[i];
        g_map22Girls[i] = t;
    }
    for (i = 0; i < count; ++i)
        Map22PlaceGirl(starts + i * 2, (short)g_map22Girls[i], 1);
}

/* A character's unit at a place (x, y halved): with flag 0, moved there if it is in play (Map22MoveUnit, facing
   up right); else its start there (SetEventActorStart), EventPlaceUnits, and the flag g_map22CharacterBases[c] + 8 set. */
void Map22PlaceGirl(short* place, short character, int flag)
{
    if ((short)flag == 0) {
        if (SlgIsHanagumiOut(character) == 0)
            Map22MoveUnit(0, *(int*)&character, place[0], place[1], 0);   /* (the short read as 32 bits, as the game's) */
    } else {
        SetEventActorStart(character, place[0] << 1, place[1] << 1);
        EventPlaceUnits(*(int*)&character);
        SlgSetEventFlag(g_map22CharacterBases[character] + 8);
    }
}

/* Moves a unit (side, unit) that is in play to a place (x, y halved) and turns it (2 and 3 drawn mirrored). */
void Map22MoveUnit(int side, int unit, short x, short y, short facing)
{
    SlgActor* actor;
    short p[2];
    if (SlgIsCharacterOut((short)side, (short)unit) == 0) {
        actor = FindUnitActor(side, unit);
        if (actor) {
            SlgTakeActorOffCell(actor);
            actor->facing = (unsigned char)facing;
            if (facing == 3 || facing == 2)
                actor->anime->flip = 0x10;
            else
                actor->anime->flip = 0;
            SlgSetActorState(actor, 0);
            SlgSnapToCellHeight(p, x << 1, y << 1);
            actor->x = p[0] << 16;
            actor->y = p[1] << 16;
            EventPlaceActor(actor);
            SlgPutActorOnCell(actor);
        }
    }
}

/* A Flower Division unit in play gets its type's values back (hp, kiai ...: g_slgUnitTypes[character]). */
void Map22RestoreUnit(short character)
{
    if (SlgIsHanagumiOut(character) == 0) {
        SlgActor* actor = FindUnitActor(0, character);
        if (actor) {
            actor->unit = g_slgUnitTypes[character];
            SlgUpdateTrustBonus(actor);
        }
    }
}

/* EVS22120: the opening. The view moves, lines; a background picture (0xCF) fades in for three lines and out;
   unit 0x51 is added and 0x50 starts rising (g_map22Unit50Rising), 0x50 goes after 306 frames and 0x51 once its
   animation is over (g_map22Cue); music 16, a line, then the view to the current unit. */
void Map22Event120()
{
    switch (g_eventStep) {
    case 0: if (EventScrollTo(0x3000000, 0x880000, 0x40000) == 1) g_eventStep = 1; break;
    case 1: if (EventWait(60) == 1) g_eventStep = 2; break;
    case 2: if (EventMessages(D_0051F830) == 1) g_eventStep = 3; break;
    case 3: if (EventWait(60) == 1) g_eventStep = 4; break;
    case 4: if (EventMessages(D_0051F838) == 1) g_eventStep = 5; break;
    case 5: if (EventFadeInBg(0xcf, 31, 100)) g_eventStep = 6; break;
    case 6: if (EventMessages(D_0051F848) == 1) g_eventStep = 7; break;
    case 7: if (EventFadeOutBg(31, 100)) g_eventStep = 8; break;
    case 8: if (EventWait(30) == 1) { EventAddActors(81); g_map22Unit50Rising = 1; g_eventStep = 9; } break;
    case 9: if (EventWait(306) == 1) { EventRemoveActors(80); g_eventStep = 10; } break;
    case 10: if (g_map22Cue == 1) { EventRemoveActors(81); SetEventActorFlags(26, 128); EventPlayMusic(16); g_eventStep = 11; } break;
    case 11: if (EventWait(60) == 1) g_eventStep = 12; break;
    case 12: if (EventMessages(D_0051F858) == 1) { Map22EndTurnOrder(); g_eventStep = 13; } break;
    case 13: if (EventWait(60) == 1) g_eventStep = 14; break;
    case 14: if (EventFocusCurrentActor() == 1) g_eventStep = 15; break;
    case 15: *(unsigned char*)&g_slgFlags |= 8; SlgEventDone(); break;   /* (a byte's store, as the game's) */
    }
}

/* g_slgState.orderPlace = g_slgOrderCount. */
void Map22EndTurnOrder(void)
{
    g_slgState.orderPlace = g_slgOrderCount;
}

/* EVS22130: once flag 198 is set, the first girl in play (Map22FirstGirlInPlay) says her line of D_0051F860 (none if
   none is). */
void Map22Event130(void)
{
    int r;
    switch (g_eventStep) {
    case 0:
        g_slgFlags &= 0xfff7;
        EventFadeOutMusic();
        g_eventStep = 1;
        break;
    case 1:
        r = SlgGetEventFlag(0xc6);
        if (r == 1) {
            EventLoadAll("SEBE07.ALL");
            g_eventStep = 2;
            return;
        }
        break;
    case 2:
        r = EventWait(0x3c);
        if (r == 1) {
            g_map22Speaker = Map22FirstGirlInPlay();
            g_eventStep = (g_map22Speaker < 0) + 3;
            return;
        }
        break;
    case 3:
        r = EventMessages(MAP22_LINES(D_0051F860, g_map22Speaker));
        if (r == 1) {
            g_eventStep = 4;
            return;
        }
        break;
    case 4:
        SlgEventDone();
        return;
    }
}

/* EVS22140 (it loads EVS22150.BIN): Ogami and the first three girls move to D_0054CD38 ... D_0054CD44, the view
   moves. */
void Map22Event140(void)
{
    switch (g_eventStep) {
    case 0:
        func_004CE9F0(0x4f100);
        EventLoadBin("EVS22150.BIN", 0x60c0000);
        g_eventStep = 1;
    case 1:
        if (EventFadeOutToBlack() == 1) {
            Map22PlaceGirl(D_0054CD38, 0, 0);
            Map22PlaceGirl(D_0054CD3C, g_map22Girls[0], 0);
            Map22PlaceGirl(D_0054CD40, g_map22Girls[1], 0);
            Map22PlaceGirl(D_0054CD44, g_map22Girls[2], 0);
            g_eventStep = 2;
        }
        break;
    case 2:
        if (EventScrollTo(0x2100000, 0x1180000, 0x140000) == 1) g_eventStep = 3;
        break;
    case 3:
        if (EventFadeInFromBlack() == 1) g_eventStep = 4;
        break;
    case 4:
        SlgEventDone();
        break;
    }
}

/* EVS22150: lines (Sumire's and Iris's only if their units are in play); units 0x52 and 0x53 come (g_map22Cue:
   0x52's animation over, then 0x53 fades away), music 0x1B, and type 0x23's eight units appear (EventPlaceUnitOf,
   func_004D0B40, EventFadeInActors on D_0054CD54). */
void Map22Event150(void)
{
    int r;
    switch (g_eventStep) {
    case 0: r = EventWait(0x3c); if (r == 1) g_eventStep = r; break;
    case 1: if (EventMessages(D_0051F898) == 1) g_eventStep = 2; break;
    case 2: if (EventWait(0xb4) == 1) g_eventStep = 3; break;
    case 3: if (EventMessages(D_0051F8A0) == 1) g_eventStep = 4; break;
    case 4: if (EventWait(0x1e) == 1) g_eventStep = SlgIsHanagumiOut(1) == 1 ? 7 : 5; break;
    case 5: if (EventMessages(D_0051F8A8) == 1) g_eventStep = 6; break;
    case 6: if (EventWait(0x3c) == 1) g_eventStep = 7; break;
    case 7: if (EventMessages(D_0051F8B0) == 1) g_eventStep = 8; break;
    case 8: if (EventWait(0x3c) == 1) g_eventStep = 9; break;
    case 9: if (EventMessages(D_0051F8B8) == 1) g_eventStep = 10; break;
    case 10:
        if (EventScrollTo(0x2800000, 0xd00000, 0x80000) == 1) {
            EventAddActors(0x52);
            EventAddActors(0x53);
            g_eventStep = 0xb;
        }
        break;
    case 0xb:
        if (g_map22Cue == 2) g_eventStep = 0xc;
        break;
    case 0xc:
        if (EventMessages(D_0051F8C4) == 1) {
            g_map22Cue = 4;
            EventRemoveActors(0x52);
            EventPlaceUnits(0x1b);
            SlgPlayBgm(0x1b);
            g_eventStep = 0xd;
        }
        break;
    case 0xd:
        if (g_map22Cue == 3) {
            EventRemoveActors(0x53);
            EventPlaceUnitOf(0x23, 0x1100);
            EventPlaceUnitOf(0x23, 0x1200);
            EventPlaceUnitOf(0x23, 0x1300);
            EventPlaceUnitOf(0x23, 0x1400);
            EventPlaceUnitOf(0x23, 0x1500);
            EventPlaceUnitOf(0x23, 0x1600);
            EventPlaceUnitOf(0x23, 0x1700);
            EventPlaceUnitOf(0x23, 0x1800);
            func_004D0B40(0x23, 0x1100);
            func_004D0B40(0x23, 0x1200);
            func_004D0B40(0x23, 0x1300);
            func_004D0B40(0x23, 0x1400);
            func_004D0B40(0x23, 0x1500);
            func_004D0B40(0x23, 0x1600);
            func_004D0B40(0x23, 0x1700);
            func_004D0B40(0x23, 0x1800);
            g_eventStep = SlgIsHanagumiOut(3) == 1 ? 0xf : 0xe;
        }
        break;
    case 0xe: if (EventMessages(D_0051F8CC) == 1) g_eventStep = 0xf; break;
    case 0xf: if (EventWait(0x1e) == 1) g_eventStep = SlgIsHanagumiOut(4) == 1 ? 0x11 : 0x10; break;
    case 0x10: if (EventMessages(D_0051F8D4) == 1) g_eventStep = 0x11; break;
    case 0x11: if (EventMessages(D_0051F8DC) == 1) g_eventStep = 0x12; break;
    case 0x12: if (EventFadeInActors(D_0054CD54, 8) == 1) g_eventStep = 0x13; break;
    case 0x13: if (EventScrollTo(0x2800000, 0xd00000, 0x80000) == 1) g_eventStep = 0x14; break;
    case 0x14: SlgEventDone(); break;
    }
}

/* EVS22160.BIN: the last three girls arrive. Lines (D_0051F8EC's first, then the fourth girl's); Ogami and the
   first three turn (facing 2) one every 5 frames while the view moves; the units 0x53 + c of the last three
   appear at D_0054CD48 ... D_0054CD50 with a sound, their own units are moved there, the stand-ins removed; lines,
   music 0xD, a flash (SlgFadeToWhite), everyone turned back (facing 0) and given their types' values again. */
void Map22Event160(void)
{
    void Map22TurnUnit(short character, short facing);   /* (as the game's code calls it here: a short) */
    short id;
    switch (g_eventStep) {
    case 0:
        Map22PlaceGirl(D_00B0DCBC, g_map22Girls[3], 1);
        Map22PlaceGirl(D_00B0DCBC, g_map22Girls[4], 1);
        Map22PlaceGirl(D_00B0DCBC, g_map22Girls[5], 1);
        func_004CE9F0(0x4f100);
        EventLoadBin("EVS22160.BIN", 0x60c0000);
        g_eventStep = 1;
        break;
    case 1:
        if (EventWait(0x3c) == 1) g_eventStep = 2;
        break;
    case 2:
        if (EventLoadBin("EVS22160.BIN", 0x60c0000) == 1) g_eventStep = 3;
        break;
    case 3:
        if (EventMessages(D_0051F8E4) == 1) g_eventStep = 4;
        break;
    case 4:
        if (EventWait(0x3c) == 1) g_eventStep = 5;
        break;
    case 5:
        if (EventMessages(MAP22_LINES(D_0051F8EC, 0)) == 1) g_eventStep = 6;
        break;
    case 6:
        if (EventWait(0x3c) == 1) g_eventStep = 7;
        break;
    case 7:
        if (EventMessages(D_0051F924) == 1) g_eventStep = 8;
        break;
    case 8:
        if (EventWait(0x3c) == 1) g_eventStep = 9;
        break;
    case 9:
        if (EventMessages(MAP22_LINES(D_0051F8EC, g_map22Girls[3])) == 1) {
            g_map22TurnCount = 0;
            g_map22TurnWait = 5;
            Map22TurnUnit(0, 2);
            EventFadeOutMusic();
            g_eventStep = 0xa;
        }
        break;
    case 0xa:
        if (EventWait(g_map22TurnWait) != 0 && g_map22TurnCount < 3) {
            g_map22TurnWait = 5;
            Map22TurnUnit(g_map22Girls[g_map22TurnCount], 2);
            g_map22TurnCount++;
        }
        if (EventScrollTo(0x1d00000, 0x1600000, 0x80000) == 1) g_eventStep = 0xb;
        break;
    case 0xb:
        if (EventWait(0x3c) == 1) {
            id = g_map22Girls[3] + 0x53;
            SetEventActorStart(id, D_0054CD48[0] * 2, D_0054CD48[1] * 2);
            EventAddActors(id);
            id = g_map22Girls[4] + 0x53;
            SetEventActorStart(id, D_0054CD4C[0] * 2, D_0054CD4C[1] * 2);
            EventAddActors(id);
            id = g_map22Girls[5] + 0x53;
            SetEventActorStart(id, D_0054CD50[0] * 2, D_0054CD50[1] * 2);
            EventAddActors(id);
            SlgPlaySe(0x86);
            g_eventStep = 0xc;
        }
        break;
    case 0xc:
        if (EventWait(0xf) == 1) {
            Map22PlaceGirl(D_0054CD48, g_map22Girls[3], 0);
            Map22PlaceGirl(D_0054CD4C, g_map22Girls[4], 0);
            Map22PlaceGirl(D_0054CD50, g_map22Girls[5], 0);
            g_eventStep = 0xd;
        }
        break;
    case 0xd:
        if (EventWait(0x4b) == 1) {
            EventRemoveActors(g_map22Girls[3] + 0x53);
            EventRemoveActors(g_map22Girls[4] + 0x53);
            EventRemoveActors(g_map22Girls[5] + 0x53);
            g_eventStep = 0xe;
        }
        break;
    case 0xe:
        if (EventWait(0x3c) == 1) g_eventStep = 0xf;
        break;
    case 0xf:
        if (EventMessages(MAP22_LINES(D_0051F92C, 0)) == 1) {
            SlgPlayBgm(0xd);
            g_eventStep = 0x10;
        }
        break;
    case 0x10:
        if (EventMessages(MAP22_LINES(D_0051F92C, g_map22Girls[3])) == 1) {
            SlgFadeToWhite(0x40);
            g_slgFlags |= 0x40;
            g_eventStep = 0x11;
        }
        break;
    case 0x11:
        if (EventWait(0x5a) == 1) {
            Map22TurnUnit(0, 0);
            Map22TurnUnit(g_map22Girls[0], 0);
            Map22TurnUnit(g_map22Girls[1], 0);
            Map22TurnUnit(g_map22Girls[2], 0);
            Map22RestoreUnit(0);
            Map22RestoreUnit(g_map22Girls[0]);
            Map22RestoreUnit(g_map22Girls[1]);
            Map22RestoreUnit(g_map22Girls[2]);
            Map22RestoreUnit(g_map22Girls[3]);
            Map22RestoreUnit(g_map22Girls[4]);
            Map22RestoreUnit(g_map22Girls[5]);
            SlgFadeFromWhite(0x10);
            g_slgFlags &= 0xffbf;
            g_eventStep = 0x12;
        }
        break;
    case 0x12:
        if (EventScrollTo(0x2800000, 0xd00000, 0x80000) == 1) g_eventStep = 0x13;
        break;
    case 0x13:
        if (EventWait(0x3c) == 1) g_eventStep = 0x14;
        break;
    case 0x14:
        if (EventMessages(D_0051F964) == 1) g_eventStep = 0x15;
        break;
    case 0x15:
        if (EventWait(0x3c) == 1) g_eventStep = 0x16;
        break;
    case 0x16:
        g_slgFlags |= 8;
        Map22EndTurnOrder();
        SlgEventDone();
        break;
    }
}

/* Turns a Flower Division unit in play (2 and 3 drawn mirrored). */
void Map22TurnUnit(int character, short facing)
{
    if (SlgIsHanagumiOut((short)character) == 0) {
        SlgActor* actor = FindUnitActor(0, character);
        if (actor) {
            actor->facing = (char)facing;
            if (facing != 3 && facing != 2) {
                actor->anime->flip = 0;
                SlgSetActorState(actor, 0);
                return;
            }
            actor->anime->flip = 16;
            SlgSetActorState(actor, 0);
        }
    }
}

/* EVS22170.BIN: the girls ordered (Map22SortGirls); lines, the view to Ogami, unit 0x5A (Ogami's Koubu) added;
   music 1; the standing units 0x61-0x67 added, side 1's actors deleted, the Flower Division's units shown, unit
   (2, 7) moved; each girl in turn speaks (D_0051F994) at her place in g_map22UnitPlaces and her Koubu (0x5A + c) is
   added; then the Koubu fly one after the other (g_map22KoubuCue, g_map22FlyingUnit), Ogami's last; the units back at their
   places (Map22ReturnUnits) and the stand-ins removed. */
void Map22Event170(void)
{
    int r;
    switch (g_eventStep) {
    case 0:
        SlgFadeFromBlack(0);
        SlgFadeBgmToHalfSlow();
        g_slgFlags &= 0xfff7;
        func_004CE9F0(0x4f100);
        EventLoadBin("EVS22170.BIN", 0x60c0000);
        Map22SortGirls();
        g_eventStep = 1;
        break;
    case 1:
        r = EventLoadAll("SEBE07.ALL");
        if (r == 1) {
            g_eventStep = 2;
            return;
        }
        break;
    case 2:
        r = EventMessages(D_0051F974);
        if (r == 1) {
            g_eventStep = 3;
            return;
        }
        break;
    case 3:
        r = EventWait(0x1e);
        if (r == 1) {
            g_eventStep = 4;
            return;
        }
        break;
    case 4:
        r = Map22ScrollToOgami(0x20000);
        if (r == 1) {
            g_eventStep = 5;
            return;
        }
        break;
    case 5:
        r = EventMessages(D_0051F97C);
        if (r == 1) {
            EventAddActors(0x5a);
            g_eventStep = 6;
            return;
        }
        break;
    case 6: g_eventStep = 7; return;
    case 7:
        r = EventMessages(D_0051F984);
        if (r == 1) {
            SlgFadeToWhite(0x40);
            g_slgFlags |= 0x40;
            g_map22KoubuCue = 2;
            SlgPlayBgm(1);
            g_eventStep = 8;
            return;
        }
        break;
    case 8:
        r = EventWait(0x5a);
        if (r == 1) {
            SlgFadeFromWhite(0x10);
            g_slgFlags &= 0xffbf;
            EventAddActors(0x61);
            EventAddActors(0x62);
            EventAddActors(0x63);
            EventAddActors(0x64);
            EventAddActors(0x65);
            EventAddActors(0x66);
            EventAddActors(0x67);
            Map22DeleteSide(1);
            ClearEventActorFlags(0, 0x80);
            ClearEventActorFlags(1, 0x80);
            ClearEventActorFlags(2, 0x80);
            ClearEventActorFlags(3, 0x80);
            ClearEventActorFlags(4, 0x80);
            ClearEventActorFlags(5, 0x80);
            ClearEventActorFlags(6, 0x80);
            Map22MoveUnit(2, 7, 0x1f8, 0xb4, 2);
            g_eventStep = 9;
            return;
        }
        break;
    case 9:
        r = func_004EDEE0(0x20000);
        if (r == 1) {
            g_eventStep = 0xa;
            return;
        }
        break;
    case 0xa:
        r = EventMessages(MAP22_LINES(D_0051F994, g_map22Girls[1]));
        if (r == 1) {
            g_eventStep = 0xb;
            return;
        }
        break;
    case 0xb:
        r = EventScrollTo((g_map22UnitPlaces[g_map22Girls[1] * 2] - 0xa0) * 0x20000,
            (g_map22UnitPlaces[g_map22Girls[1] * 2 + 1] - 0x78) * 0x20000, 0x80000);
        if (r == 1) {
            EventAddActors(g_map22Girls[1] + 0x5a);
            g_eventStep = 0xc;
            return;
        }
        break;
    case 0xc:
        r = EventWait(0x3c);
        if (r == 1) {
            g_eventStep = 0xd;
            return;
        }
        break;
    case 0xd:
        r = EventMessages(MAP22_LINES(D_0051F994, g_map22Girls[2]));
        if (r == 1) {
            g_eventStep = 0xe;
            return;
        }
        break;
    case 0xe:
        r = EventScrollTo((g_map22UnitPlaces[g_map22Girls[2] * 2] - 0xa0) * 0x20000,
            (g_map22UnitPlaces[g_map22Girls[2] * 2 + 1] - 0x78) * 0x20000, 0x80000);
        if (r == 1) {
            EventAddActors(g_map22Girls[2] + 0x5a);
            g_eventStep = 0xf;
            return;
        }
        break;
    case 0xf:
        r = EventWait(0x3c);
        if (r == 1) {
            g_eventStep = 0x10;
            return;
        }
        break;
    case 0x10:
        r = EventMessages(MAP22_LINES(D_0051F994, g_map22Girls[3]));
        if (r == 1) {
            g_eventStep = 0x11;
            return;
        }
        break;
    case 0x11:
        r = EventScrollTo((g_map22UnitPlaces[g_map22Girls[3] * 2] - 0xa0) * 0x20000,
            (g_map22UnitPlaces[g_map22Girls[3] * 2 + 1] - 0x78) * 0x20000, 0x80000);
        if (r == 1) {
            EventAddActors(g_map22Girls[3] + 0x5a);
            g_eventStep = 0x12;
            return;
        }
        break;
    case 0x12:
        r = EventWait(0x3c);
        if (r == 1) {
            g_eventStep = 0x13;
            return;
        }
        break;
    case 0x13:
        r = EventMessages(MAP22_LINES(D_0051F994, g_map22Girls[4]));
        if (r == 1) {
            g_eventStep = 0x14;
            return;
        }
        break;
    case 0x14:
        r = EventScrollTo((g_map22UnitPlaces[g_map22Girls[4] * 2] - 0xa0) * 0x20000,
            (g_map22UnitPlaces[g_map22Girls[4] * 2 + 1] - 0x78) * 0x20000, 0x80000);
        if (r == 1) {
            EventAddActors(g_map22Girls[4] + 0x5a);
            g_eventStep = 0x15;
            return;
        }
        break;
    case 0x15:
        r = EventWait(0x3c);
        if (r == 1) {
            g_eventStep = 0x16;
            return;
        }
        break;
    case 0x16:
        r = EventMessages(MAP22_LINES(D_0051F994, g_map22Girls[5]));
        if (r == 1) {
            g_eventStep = 0x17;
            return;
        }
        break;
    case 0x17:
        r = EventScrollTo((g_map22UnitPlaces[g_map22Girls[5] * 2] - 0xa0) * 0x20000,
            (g_map22UnitPlaces[g_map22Girls[5] * 2 + 1] - 0x78) * 0x20000, 0x80000);
        if (r == 1) {
            EventAddActors(g_map22Girls[5] + 0x5a);
            g_eventStep = 0x18;
            return;
        }
        break;
    case 0x18:
        r = EventWait(0x3c);
        if (r == 1) {
            g_eventStep = 0x19;
            return;
        }
        break;
    case 0x19:
        r = EventMessages(MAP22_LINES(D_0051F9CC, g_map22Girls[0]));
        if (r == 1) {
            EventAddActors(g_map22Girls[0] + 0x5a);
            g_eventStep = 0x1a;
            return;
        }
        break;
    case 0x1a:
        r = EventScrollTo(0x2400000, 0x700000, 0x80000);
        if (r == 1) {
            g_eventStep = 0x1b;
            return;
        }
        break;
    case 0x1b:
        r = EventWait(0x3c);
        if (r == 1) {
            g_map22NextFlyer = 1;
            g_map22FlyingUnit = g_map22Girls[0] + 0x5a;
            g_slgFlags |= 0x40;
            g_map22KoubuCue = 3;
            g_eventStep = 0x1c;
            return;
        }
        break;
    case 0x1c:
        if (g_map22KoubuCue == 1) {
            SlgPlaySe(0x106);
            SlgFadeFromWhite(8);
            if (g_map22NextFlyer == 6) {
                g_slgFlags &= 0xffbf;
                g_eventStep = 0x1d;
                return;
            }
            g_map22KoubuCue = 3;
            g_map22FlyingUnit = g_map22Girls[g_map22NextFlyer] + 0x5a;
            g_map22NextFlyer = g_map22NextFlyer + 1;
            return;
        }
        break;
    case 0x1d:
        r = EventWait(0x1e);
        if (r == 1) {
            g_eventStep = 0x1e;
            return;
        }
        break;
    case 0x1e:
        r = EventMessages(D_0051FA04);
        if (r == 1) {
            g_map22FlyingUnit = 0x5a;
            g_map22KoubuCue = 3;
            g_eventStep = 0x1f;
            return;
        }
        break;
    case 0x1f:
        if (g_map22KoubuCue == 1) {
            g_slgFlags |= 0x40;
            SlgFadeToWhite(0x40);
            SlgPlaySe400(1);
            g_eventStep = 0x20;
            return;
        }
        break;
    case 0x20:
        SlgIsSeStopped();
        r = EventWait(0x5a);
        if (r == 1) {
            g_eventStep = 0x21;
            return;
        }
        break;
    case 0x21:
        r = SlgIsSeStopped();
        if (r == 1) {
            Map22ReturnUnits(g_map22UnitPlaces);
            EventRemoveActors(0x61);
            EventRemoveActors(0x62);
            EventRemoveActors(0x63);
            EventRemoveActors(0x64);
            EventRemoveActors(0x65);
            EventRemoveActors(0x66);
            EventRemoveActors(0x67);
            SetEventActorFlags(0, 0x80);
            SetEventActorFlags(1, 0x80);
            SetEventActorFlags(2, 0x80);
            SetEventActorFlags(3, 0x80);
            SetEventActorFlags(4, 0x80);
            SetEventActorFlags(5, 0x80);
            SetEventActorFlags(6, 0x80);
            SlgFadeFromBlack(0x10);
            g_slgFlags &= 0xffbf;
            g_eventStep = 0x22;
            return;
        }
        break;
    case 0x22:
        r = EventWait(0x1e);
        if (r == 1) {
            EventRemoveActors(0x5a);
            EventRemoveActors(0x5b);
            EventRemoveActors(0x5c);
            EventRemoveActors(0x5d);
            EventRemoveActors(0x5e);
            EventRemoveActors(0x5f);
            EventRemoveActors(0x60);
            g_eventStep = 0x23;
            return;
        }
        break;
    case 0x23: SlgEventDone(); break;
    }
}
/* Ogami and the girls (0-6) back to their places (x, y pairs), facing up right. */
void Map22ReturnUnits(short* places)
{
    int Map22MoveUnit(int, short, short, short, int);   /* (as the game's code calls it: the unit and the facing pushed as they are) */
    short i = 0;
    do {
        Map22MoveUnit(0, i, places[0], places[1], 0);
        ++i;
        places += 2;
    } while (i < 7);
}

/* Orders the girls in g_map22Girls by SlgGetTrust's value, highest first. */
void Map22SortGirls()
{
    for (int i = 0; i < 5; ++i) {
        int best = SlgGetTrust(g_map22Girls[i]);
        int index = i;
        for (int j = i + 1; j < 6; ++j) {
            int value = SlgGetTrust(g_map22Girls[j]);
            if (value > best) {
                best = value;
                index = j;
            }
        }
        int temp = g_map22Girls[index];
        g_map22Girls[index] = g_map22Girls[i];
        g_map22Girls[i] = temp;
    }
}

/* Scrolls the view to Ogami's unit (SlgRaiseByCellHeight of its position, less 320 x 240 pixels); 1 once there. */
int Map22ScrollToOgami(int speed)
{
    int pos[2];
    SlgRaiseByCellHeight(pos, &FindUnitActor(0, 0)->x);
    pos[0] -= 0x1400000;
    pos[1] -= 0xf00000;
    return EventScrollTo(pos[0], pos[1], speed * 2);
}

/* Scrolls the view to (0x1C0, 0xF0); 1 once there. */
int func_004EDEE0(int speed)
{
    return EventScrollTo(0x1c00000, 0xf00000, speed * 2);
}

/* Deletes every actor of a side. */
void Map22DeleteSide(unsigned short side)
{
    short i = 0;
    if ((unsigned short)g_slgState.actorCount > i)
        do {
            SlgActor* actor = &g_slgState.actors[i];
            if (side == (unsigned short)(unsigned char)actor->side)
                EventDeleteActor(actor);
            ++i;
        } while ((int)i < (int)SLG_ACTOR_COUNT32);
}

/* EVS22180: the battle won. Unit 0x68 comes (EventResumeActors), six flashes (SlgFadeFromWhite), the Flower Division's
   units and unit 27 back on the map, the movie (EventPlayMovieInWindow(0, 21)), the stage's end (SlgStartGameWin). */
void Map22Event180()
{
    switch (g_eventStep) {
    case 0:
        EventFadeOutMusic();
        EventAddActors(104);
        g_eventStep = 1;
        break;
    case 1:
        if (EventWait(90) == 1) g_eventStep = 2;
        break;
    case 2:
        if (EventScrollTo(0x2b00000, 0x780000, 0x40000) == 1) g_eventStep = 3;
        break;
    case 3:
        if (EventMessages(D_0051FA0C) == 1) {
            EventResumeActors(104);
            g_eventStep = 4;
        }
        break;
    case 4:
        if (EventWait(59) == 1) {
            g_slgFlags |= 64;
            SlgFadeFromWhite(16);
            g_eventStep = 5;
        }
        break;
    case 5:
        if (EventWait(29) == 1) {
            SlgFadeFromWhite(16);
            g_eventStep = 6;
        }
        break;
    case 6:
        if (EventWait(59) == 1) {
            SlgFadeFromWhite(16);
            g_eventStep = 7;
        }
        break;
    case 7:
        if (EventWait(19) == 1) {
            SlgFadeFromWhite(16);
            g_eventStep = 8;
        }
        break;
    case 8:
        if (EventWait(29) == 1) {
            SlgFadeFromWhite(16);
            g_eventStep = 9;
        }
        break;
    case 9:
        if (EventWait(59) == 1) {
            SlgFadeFromWhite(16);
            g_eventStep = 10;
        }
        break;
    case 10:
        if (EventWait(69) == 1) {
            SlgFadeToWhite(64);
            g_eventStep = 11;
        }
        break;
    case 11:
        if (EventWait(90) == 1 && SlgIsFadeDone()) {
            EventRemoveActors(104);
            ClearEventActorFlags(27, 128);
            ClearEventActorFlags(0, 128);
            ClearEventActorFlags(1, 128);
            ClearEventActorFlags(2, 128);
            ClearEventActorFlags(3, 128);
            ClearEventActorFlags(4, 128);
            ClearEventActorFlags(5, 128);
            ClearEventActorFlags(6, 128);
            g_slgFlags = (*(unsigned*)&g_slgFlags & 0xfffd) | 32; /* (read as 32 bits, as the game's) */
            SetClearBack(1);
            SlgFadeFromWhite(16);
            g_eventStep = 12;
        }
        break;
    case 12:
        if (SlgIsFadeDone() && EventWait(30) == 1) {
            EventStopMusic();
            g_eventStep = 13;
        }
        break;
    case 13:
        if (EventPlayMovieInWindow(0, 21) == 1) g_eventStep = 14;
        break;
    case 14:
        SlgStartGameWin();
        SlgEventDone();
        break;
    }
}

/* EVS22190, EVS22210, EVS22211, EVS22212: a line each (PlayWaitMessages). */
void Map22Event190(int a)
{
    PlayWaitMessages(a, D_0051FA20);
}

void Map22Event210(int a)
{
    PlayWaitMessages(a, D_0051FA28);
}

void Map22Event211(int a)
{
    PlayWaitMessages(a, D_0051FA30);
}

void Map22Event212(int a)
{
    PlayWaitMessages(a, D_0051FA38);
}

/* EVS22410: two lines, then unit (2, 27) changes (Map22SetUnitValues) with a sound. */
void Map22Event410()
{
    switch (g_eventStep) {
    case 0: if (EventWait(30) == 1) g_eventStep = 1; break;
    case 1: if (EventMessages(D_0051FA40) == 1) { Map22SetUnitValues(); SlgPlaySe(30); g_eventStep = 2; } break;
    case 2: if (EventWait(30) == 1) g_eventStep = 3; break;
    case 3: SlgEventDone(); break;
    }
}

/* Unit (2, 27)'s unit.field_08 becomes 14, 12, 2 (the three values the status window shows), SlgUpdateTrustBonus. */
void Map22SetUnitValues(void)
{
    SlgActor* actor = &g_slgState.actors[SlgFindSideUnitType(2, 27)];
    actor->unit.field_08[0] = 14;
    actor->unit.field_08[1] = 12;
    actor->unit.field_08[2] = 2;
    SlgUpdateTrustBonus(actor);
}

/* The events 500-505, 600-606, 520-525 and 530-535: one per character (see scene.h), a remark each. */
void Map22Event500(int arg) { PlayUnitOutRemark(arg, 1, D_0051FA4C); }
void Map22Event501(int a) { PlayUnitOutRemark(a, 2, D_0051FA58); }
void Map22Event502(int a) { PlayUnitOutRemark(a, 3, D_0051FA64); }
void Map22Event503(int a) { PlayUnitOutRemark(a, 4, D_0051FA70); }
void Map22Event504(int a) { PlayUnitOutRemark(a, 6, D_0051FA7C); }
void Map22Event505(int a) { PlayUnitOutRemark(a, 5, D_0051FA88); }

void Map22Event600(int a)
{
    PlayMostTrustedRemark(a, D_0051FA94);
}
void Map22Event601(int arg) { PlayUnitRemark(arg, 1, D_0051FACC); }
void Map22Event602(int a) { PlayUnitRemark(a, 2, D_0051FAE0); }
void Map22Event603(int a) { PlayUnitRemark(a, 3, D_0051FAF4); }
void Map22Event604(int a) { PlayUnitRemark(a, 4, D_0051FB08); }
void Map22Event605(int a) { PlayUnitRemark(a, 6, D_0051FB1C); }
void Map22Event606(int a) { PlayUnitRemark(a, 5, D_0051FB30); }
void Map22Event520(int a) { PlayActorRemark(a, 0x1e, 0xd0a); }

void Map22Event521(int a) { PlayActorRemark(a, 0x4b, 0xd0b); }

void Map22Event522(int a) { PlayActorRemark(a, 0x6f, 0xd0c); }

void Map22Event523(int a) { PlayActorRemark(a, 0x9c, 0xd0e); }

void Map22Event524(int a) { PlayActorRemark(a, 0x8a, 0x96e); }

void Map22Event525(int a) { PlayActorRemark(a, 0xd2, 0xd0d); }
void Map22Event530(int a) { PlayMessageAddTrust(a, 0x1e, 0x7e8); }

void Map22Event531(int a) { PlayMessageAddTrust(a, 0x4b, 0x7fe); }

void Map22Event532(int a) { PlayMessageAddTrust(a, 0x6f, 0x814); }

void Map22Event533(int a) { PlayMessageAddTrust(a, 0x9c, 0x82c); }

void Map22Event534(int a) { PlayMessageAddTrust(a, 0x8a, 0x859); }

void Map22Event535(int a) { PlayMessageAddTrust(a, 0xd2, 0x842); }

/* Unit 0x68's proc (Map22Event180): with facing 0 drawn as it is; else its bank is its facing, drawn paused
   (flags 2) until that bit is cleared, then played once and stopped. */
void RunMap22Unit68(SlgActor* actor, SlgPoint* pos)
{
    SlgAnime* anime = actor->anime;
    --anime->depth;
    switch (actor->step) {
    case 0:
        func_004CE3E0(actor);
        EventPlaceActor(actor);
        GetActorScreenOffset(pos, actor);
        if (actor->facing == 0) {
            anime->flags = 0;
            ++actor->step;
        } else {
            SlgSetAnimeBank(anime, (unsigned char)actor->facing);
            anime->flags = 2;
            actor->step = 2;
        }
        SlgRestartActorAnime(actor, 4);
        break;
    case 1:
        SlgMoveAnime(anime->handle, pos);
        SlgSetAnimeHandleDepth(anime->handle, (int)anime->depth);
        break;
    case 2:
        if (anime->flags & 2) break;
        PauseAnime(anime->handle, 0);
        ++actor->step;
    case 3:
        SlgMoveAnime(anime->handle, pos);
        SlgSetAnimeHandleDepth(anime->handle, (int)anime->depth);
        if (SlgIsAnimeFinished(anime)) {
            StopAnime(&anime->handle);
            ++actor->step;
        }
        break;
    }
}

/* Map 22's scene: hands its events to the SLG's event check (SlgStartEvents) and its units' procs to
   SetEventActorProcs. */
void StartMap22Events(void)
{
    SlgStartEvents(g_map22Events);
    SetEventActorProcs(g_map22UnitProcs);
}
