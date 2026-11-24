/* 33 functions from 0x004F5EF0 to 0x004F8C70: map 18's battle scene (SAKURA2/MAP/MAP18; its scenes EVS18nnn) (g_map18Events; StartMap18Events starts them), its script functions around it (Map18Unit50Proc, Map18Unit54Proc and Map18Unit51Proc, in g_map18UnitProcs, after it). One original object: its data is its C's. */
#include "common.h"
#include <string.h>
#include "scene.h"
#include "event.h"
#include "slg.h"

void Map18Event100(void);
void Map18Event105(void);
void Map18Event106(void);
void Map18Event120(int event);
void Map18Event500(int event);
void Map18Event501(int event);
void Map18Event502(int event);
void Map18Event503(int event);
void Map18Event504(int event);
void Map18Event505(int event);
void Map18Event610(int event);
void Map18Event611(int event);
void Map18Event612(int event);
void Map18Event613(int event);
void Map18Event614(int event);
void Map18Event615(int event);
void Map18Event616(int event);
void Map18Event520(int event);
void Map18Event521(int event);
void Map18Event522(int event);
void Map18Event523(int event);
void Map18Event524(int event);
void Map18Event525(int event);
void Map18Event530(int event);
void Map18Event531(int event);
void Map18Event532(int event);
void Map18Event533(int event);
void Map18Event534(int event);
void Map18Event535(int event);
void Map18Unit50Proc(SlgActor* actor, SlgPoint* pos);
void Map18Unit54Proc(SlgActor* actor, SlgPoint* pos);
void Map18Unit51Proc(SlgActor* actor, SlgPoint* pos);
void func_005193A0();
void func_00519500();
void func_00519590();
extern char D_0054B0E4[], D_0054B0F4[], D_0054B104[], D_0054B114[], D_0054B124[], D_0054B134[], D_0054B16C[], D_0054B178[], D_0054B184[], D_0054B190[], D_0054B19C[], D_0054B1A8[], D_0054B1B4[], D_0054B1C0[], D_0054B1CC[], D_0054B1D8[], D_0054B1E4[], D_0054B1F0[], D_0054B218[], D_0054B224[], D_0054B230[], D_0054B23C[], D_0054B248[], D_0054B254[], D_0054B260[], D_0054B27C[], D_0054CDE4[], D_0054CDF0[];   /* conditions of earlier scenes */

short D_0054D5EC[490] = {   /* [7][7][10], read from its third short: the units' starts, as in maps 23-26 (text_004E27F0) */
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 572, 336, 192, 296, 192, 320, 192, 348,
    548, 144, 672, 316, 140, 348, 148, 348, 192, 320, 508, 148, 576, 312, 100, 344,
    0, 0, 0, 0, 0, 0, 624, 336, 240, 304, 240, 328, 240, 328, 0, 0,
    576, 284, 148, 324, 192, 348, 148, 348, 556, 168, 624, 288, 192, 324, 140, 372,
    0, 0, 0, 0, 724, 312, 0, 0, 0, 0, 0, 0, 0, 0, 572, 336,
    192, 296, 192, 320, 192, 348, 548, 144, 672, 316, 100, 344, 0, 0, 0, 0,
    0, 0, 576, 312, 140, 348, 148, 348, 192, 320, 508, 148, 624, 336, 240, 304,
    240, 328, 240, 328, 0, 0, 576, 284, 148, 324, 192, 348, 148, 348, 556, 168,
    624, 288, 192, 324, 140, 372, 0, 0, 0, 0, 724, 312, 0, 0, 0, 0,
    0, 0, 0, 0, 572, 336, 192, 296, 192, 320, 192, 348, 548, 144, 672, 316,
    140, 348, 148, 348, 240, 328, 0, 0, 576, 312, 100, 344, 0, 0, 0, 0,
    0, 0, 624, 336, 240, 304, 240, 328, 192, 320, 508, 148, 576, 284, 148, 324,
    192, 348, 148, 348, 556, 168, 624, 288, 192, 324, 140, 372, 0, 0, 0, 0,
    724, 312, 0, 0, 0, 0, 0, 0, 0, 0, 572, 336, 192, 296, 192, 320,
    192, 348, 548, 144, 672, 316, 140, 348, 148, 348, 192, 320, 556, 168, 576, 312,
    100, 344, 0, 0, 0, 0, 0, 0, 624, 336, 240, 304, 240, 328, 240, 328,
    0, 0, 576, 284, 148, 324, 192, 348, 148, 348, 508, 148, 624, 288, 192, 324,
    140, 372, 0, 0, 0, 0, 724, 312, 0, 0, 0, 0, 0, 0, 0, 0,
    572, 336, 192, 296, 192, 320, 192, 348, 548, 144, 672, 316, 140, 348, 140, 372,
    0, 0, 0, 0, 576, 312, 100, 344, 0, 0, 0, 0, 0, 0, 624, 336,
    240, 304, 240, 328, 240, 328, 0, 0, 576, 284, 148, 324, 192, 348, 148, 348,
    556, 168, 624, 288, 192, 324, 148, 348, 192, 320, 508, 148, 724, 312, 0, 0,
    0, 0, 0, 0, 0, 0, 572, 336, 192, 296, 192, 320, 192, 348, 548, 144,
    724, 312, 0, 0, 0, 0, 0, 0, 0, 0, 576, 312, 100, 344, 0, 0,
    0, 0, 0, 0, 624, 336, 240, 304, 240, 328, 240, 328, 0, 0, 576, 284,
    148, 324, 192, 348, 148, 348, 556, 168, 624, 288, 192, 324, 140, 372, 0, 0,
    0, 0, 672, 316, 140, 348, 148, 348, 192, 320,
};
short D_0054D9C0[50] = {   /* (nothing refers to it by its address) */
    508, 148, -21152, -4500, -17867, -10806, -30629, -30443, -20218, -28404, -32436, -26554, -32568, -30718, -32768, -28572,
    -32768, -32768, -23232, -17867, -32003, -28041, -20015, -20212, -30443, -30629, -26351, -28404, -28534, -26426, -32751, -26554,
    -30718, -32768, -32, -17733, -31937, -20015, -32293, -32203, -30443, -32491, -28404, -30575, -32751, -30644, -30718, -32768,
    -26554, -28572,
};
short D_0054DA24[16] = {
    11, 10000, 11, 10001, 137, 10002, 74, 10003, 209, 10004, 155, 10005, 29, 10006, 11, 10007,
};
short D_0054DA44[4] = {   /* (D_0054DA24's last line: its face set by Map18Event100) */
    0, 10008, -1, 0,
};
short D_0054DA4C[8] = {
    0, 29, 74, 110, 155, 209, 137, 0,
};
EventLine D_0054DA5C[3] = {
    {11, 10009}, {11, 10010}, {-1, 0},
};
EventLine D_0054DA68[3] = {
    {74, 10013}, {137, 10015}, {-1, 0},
};
EventLine D_0054DA74[2] = {
    {11, 10020}, {-1, 0},
};
EventLine D_0054DA7C[2] = {
    {292, 1377}, {-1, 0},
};
EventLine D_0054DA84[2] = {
    {297, 1378}, {-1, 0},
};
EventLine D_0054DA8C[2] = {
    {302, 1379}, {-1, 0},
};
EventLine D_0054DA94[2] = {
    {302, 1380}, {-1, 0},
};
EventLine D_0054DA9C[9] = {
    {114, 10045}, {78, 10050}, {294, 10055}, {299, 10060}, {304, 10065}, {213, 10070}, {31, 10075},
    {139, 10080}, {-1, 0},
};
EventLine D_0054DAC0[3] = {
    {137, 10085}, {15, 10090}, {-1, 0},
};
EventLine D_0054DACC[10] = {
    {139, 10095}, {139, 10100}, {139, 10105}, {11, 10110}, {110, 10115}, {15, 10120}, {112, 10125}, {11, 10130},
    {138, 10135}, {-1, 0},
};
EventLine D_0054DAF4[2] = {
    {140, 10140}, {-1, 0},
};
EventLine D_0054DAFC[5] = {
    {139, 10145}, {299, 10150}, {139, 10155}, {294, 10160}, {-1, 0},
};
EventLine D_0054DB10[2] = {
    {139, 10165}, {-1, 0},
};
EventLine D_0054DB18[2] = {
    {295, 10170}, {-1, 0},
};
EventLine D_0054DB20[2] = {
    {293, 10175}, {-1, 0},
};
EventLine D_0054DB28[5] = {
    {144, 10180}, {144, 3193}, {144, 3194}, {144, 5000}, {-1, 0},
};
EventLine D_0054DB3C[2] = {
    {293, 3195}, {-1, 0},
};
EventLine D_0054DB44[2] = {
    {139, 3196}, {-1, 0},
};
short D_0054DB4C[14] = {
    720, 260, 768, 268, 744, 228, 744, 280, 744, 200, 768, 216, 820, 360,
};
short D_0054DB68[8] = {
    1, 5, 4, 3, 2, 0, -1, 0,
};
short D_0054DB78[4] = {   /* SceneMovePoint's speed: two 16.16 ints (12, -6) */
    0, 12, 0, -6,
};
short D_0054DB80[4] = {
    4, -2, -4, 2,
};
EventLine D_0054DB88[3] = {
    {11, 10009}, {11, 10010}, {-1, 0},
};
EventLine D_0054DB94[3] = {
    {74, 10013}, {29, 20000}, {-1, 0},
};
EventLine D_0054DBA0[2] = {
    {11, 10020}, {-1, 0},
};
EventLine D_0054DBA8[2] = {
    {292, 1377}, {-1, 0},
};
EventLine D_0054DBB0[2] = {
    {297, 1378}, {-1, 0},
};
EventLine D_0054DBB8[2] = {
    {302, 1379}, {-1, 0},
};
EventLine D_0054DBC0[2] = {
    {302, 1380}, {-1, 0},
};
EventLine D_0054DBC8[9] = {
    {114, 10045}, {78, 10050}, {294, 10055}, {299, 10060}, {304, 10065}, {213, 10070}, {139, 20005},
    {31, 20010}, {-1, 0},
};
EventLine D_0054DBEC[3] = {
    {29, 20015}, {15, 10090}, {-1, 0},
};
EventLine D_0054DBF8[8] = {
    {29, 20020}, {11, 20025}, {110, 20030}, {15, 10120}, {112, 10125}, {11, 20035}, {30, 20040}, {-1, 0},
};
EventLine D_0054DC18[2] = {
    {32, 20045}, {-1, 0},
};
EventLine D_0054DC20[5] = {
    {31, 20050}, {294, 10150}, {29, 20055}, {294, 10160}, {-1, 0},
};
EventLine D_0054DC34[2] = {
    {31, 20060}, {-1, 0},
};
EventLine D_0054DC3C[2] = {
    {295, 10170}, {-1, 0},
};
EventLine D_0054DC44[2] = {
    {293, 10175}, {-1, 0},
};
EventLine D_0054DC4C[4] = {
    {36, 20065}, {36, 3197}, {31, 3198}, {-1, 0},
};
EventLine D_0054DC5C[2] = {
    {293, 3195}, {-1, 0},
};
EventLine D_0054DC64[2] = {
    {31, 3200}, {-1, 0},
};
short D_0054DC6C[14] = {
    720, 260, 820, 360, 744, 228, 744, 280, 744, 200, 768, 216, 768, 268,
};
short D_0054DC88[8] = {
    6, 5, 4, 3, 2, 0, -1, 0,
};
short D_0054DC98[4] = {   /* (the same: 6, -3) */
    0, 6, 0, -3,
};
short D_0054DCA0[4] = {
    4, -2, -4, 2,
};
short D_0054DCA8[4] = {
    233, 30000, -1, 0,
};
EventLine D_0054DCB0[3] = {
    {36, 2029}, {36, 2027}, {31, 2028},
};
EventLine D_0054DCBC[3] = {
    {81, 2051}, {81, 2049}, {76, 2050},
};
EventLine D_0054DCC8[3] = {
    {117, 2073}, {117, 2071}, {112, 2072},
};
EventLine D_0054DCD4[3] = {
    {162, 2097}, {162, 2095}, {162, 2096},
};
EventLine D_0054DCE0[3] = {
    {144, 2142}, {144, 2140}, {144, 2141},
};
EventLine D_0054DCEC[3] = {
    {216, 2119}, {216, 2117}, {216, 2118},
};
EventLine D_0054DCF8[14] = {
    {-1, 0}, {-1, 0}, {30, 2025}, {30, 2026}, {75, 2047}, {75, 2048}, {111, 2069}, {111, 2070}, {156, 2093},
    {156, 2094}, {210, 2115}, {210, 2116}, {138, 2138}, {138, 2139},
};
EventLine D_0054DD30[5] = {
    {36, 2023}, {30, 2022}, {29, 2019}, {29, 2020}, {29, 2021},
};
EventLine D_0054DD44[5] = {
    {81, 2045}, {75, 2044}, {74, 2041}, {75, 2042}, {74, 2043},
};
EventLine D_0054DD58[5] = {
    {117, 2067}, {111, 2066}, {110, 2063}, {110, 2064}, {110, 2065},
};
EventLine D_0054DD6C[5] = {
    {159, 2091}, {156, 2090}, {155, 2087}, {155, 2088}, {155, 2089},
};
EventLine D_0054DD80[5] = {
    {216, 2113}, {210, 2112}, {209, 2109}, {209, 2110}, {209, 2111},
};
EventLine D_0054DD94[5] = {
    {144, 2136}, {138, 2134}, {137, 2132}, {137, 2133}, {137, 2134},
};
void (*g_map18UnitProcs[12])() = {
    (void (*)())Map18Unit50Proc,
    (void (*)())Map18Unit51Proc,
    (void (*)())Map18Unit51Proc,
    (void (*)())Map18Unit51Proc,
    (void (*)())Map18Unit54Proc,
    (void (*)())func_005193A0,
    (void (*)())func_005193A0,
    (void (*)())func_005193A0,
    (void (*)())func_00519500,
    (void (*)())func_00519590,
    (void (*)())func_005193A0,
    (void (*)())func_00519590,
};
/* (the conditions are char arrays: see text_004E1350) */
char D_0054DDD8[] = "NG(GZA)&(FAD(83)=4);";
char D_0054DDF0[] = "NG(GZA)&(FAD(83)!=4);";
const EventEntry g_map18Events[30] = {
    {18100, 0x8000, "", "", {100, 0}, "", {100, 0}, {0, 0}, Map18Event100},
    {18105, 0x8000, "", D_0054DDF0, {105, 0}, "", {105, 0}, {0, 0}, Map18Event105},
    {18106, 0x8000, "", D_0054DDD8, {105, 0}, "", {105, 0}, {0, 0}, Map18Event106},
    {18120, 0x2, "", D_0054B27C, {120, 0}, "", {0, 0}, {0, 0}, (void (*)())Map18Event120},
    {500, 0x8000, "", D_0054B260, {500, 0}, D_0054B254, {500, 0}, {0, 0}, (void (*)())Map18Event500},
    {501, 0x8000, "", D_0054B248, {501, 0}, D_0054B254, {501, 0}, {0, 0}, (void (*)())Map18Event501},
    {502, 0x8000, "", D_0054B23C, {502, 0}, D_0054B254, {502, 0}, {0, 0}, (void (*)())Map18Event502},
    {503, 0x8000, "", D_0054B230, {503, 0}, D_0054B254, {503, 0}, {0, 0}, (void (*)())Map18Event503},
    {504, 0x8000, "", D_0054B224, {504, 0}, D_0054B254, {504, 0}, {0, 0}, (void (*)())Map18Event504},
    {505, 0x8000, "", D_0054B218, {505, 0}, D_0054B254, {505, 0}, {0, 0}, (void (*)())Map18Event505},
    {520, 0x4, "", D_0054B1F0, {520, 0}, "", {0, 0}, {0, 0}, (void (*)())Map18Event520},
    {521, 0x4, "", D_0054B1E4, {521, 0}, "", {0, 0}, {0, 0}, (void (*)())Map18Event521},
    {522, 0x4, "", D_0054B1D8, {522, 0}, "", {0, 0}, {0, 0}, (void (*)())Map18Event522},
    {523, 0x4, "", D_0054B1CC, {523, 0}, "", {0, 0}, {0, 0}, (void (*)())Map18Event523},
    {524, 0x4, "", D_0054B1C0, {524, 0}, "", {0, 0}, {0, 0}, (void (*)())Map18Event524},
    {525, 0x4, "", D_0054B1B4, {525, 0}, "", {0, 0}, {0, 0}, (void (*)())Map18Event525},
    {530, 0x10, "", D_0054B1A8, {530, 0}, "", {0, 0}, {0, 0}, (void (*)())Map18Event530},
    {531, 0x10, "", D_0054B19C, {531, 0}, "", {0, 0}, {0, 0}, (void (*)())Map18Event531},
    {532, 0x10, "", D_0054B190, {532, 0}, "", {0, 0}, {0, 0}, (void (*)())Map18Event532},
    {533, 0x10, "", D_0054B184, {533, 0}, "", {0, 0}, {0, 0}, (void (*)())Map18Event533},
    {534, 0x10, "", D_0054B178, {534, 0}, "", {0, 0}, {0, 0}, (void (*)())Map18Event534},
    {535, 0x10, "", D_0054B16C, {535, 0}, "", {0, 0}, {0, 0}, (void (*)())Map18Event535},
    {610, 0x8, "", D_0054CDF0, {0, 0}, D_0054CDE4, {0, 0}, {0, 0}, (void (*)())Map18Event610},
    {611, 0x8, "", D_0054B134, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map18Event611},
    {612, 0x8, "", D_0054B124, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map18Event612},
    {613, 0x8, "", D_0054B114, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map18Event613},
    {614, 0x8, "", D_0054B104, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map18Event614},
    {615, 0x8, "", D_0054B0F4, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map18Event615},
    {616, 0x8, "", D_0054B0E4, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map18Event616},
    {0, 0, 0, 0, {0, 0}, 0, {0, 0}, {0, 0}, 0},
};

SlgActor* g_map18Event105Attacker = 0;   /* Map18Event105: the attacker and (g_map18Event105Target) its target */
int D_00B0E194 = 0;   /* Map18Event106: SlgIsSeStopped's result */
int g_map18Event106Walking[7] = {0};   /* Map18Event106: 1 while the unit walks (only the first two cleared: the game's memset) */
SlgActor* g_map18Event106Attacker = 0;   /* Map18Event106: the attacker and (g_map18Event106Target) its target */
short D_00B0E1B8 = 0;   /* Map18Event105: the shake's wait (D_00B0E292 its count); Map18Event106's: D_00B0E218, D_00B0E21A */
EventWalk* g_map18Event106Walks[7] = {0};   /* Map18Event106's walks, by unit */
short D_00B0E1D8 = 0;   /* Map18Event105: a wait (frames); Map18Event106's: D_00B0E23C */
EventWalk* g_map18Event106EnemyWalk = 0;   /* Map18Event106: the enemy (2, 0x11)'s walk */
SlgActor* g_map18Event106Units[7] = {0};   /* and their actors */
EventWalk* g_map18Event105Walks[7] = {0};   /* Map18Event105: the Flower Division's walks, by unit */
short D_00B0E218 = 0;
short D_00B0E21A = 0;
short D_00B0E21C = 0;   /* Map18Event105: the sound's wait (D_00B0E290 its repeats); Map18Event106's: D_00B0E2A8, D_00B0E24E */
SlgActor* g_map18Event105Units[7] = {0};   /* and their actors */
short D_00B0E23C = 0;
short D_00B0E23E = 0;   /* (nothing refers to it by its address) */
int D_00B0E240[3] = {0};   /* (nothing refers to it by its address) */
short g_map18Event105WalkWait = 0;   /* Map18Event105: the wait before the next unit walks; g_map18Event105Walkers the units started */
short D_00B0E24E = 0;
int D_00B0E250 = 0;   /* Map18Event105: SlgIsSeStopped's result */
short g_map18Event105Walkers = 0;
int g_map18Event105Walking[7] = {0};   /* Map18Event105: 1 while the unit walks */
int D_00B0E274 = 0;   /* Map18Event106: SlgPlaySe400's result (Map18Event105's: D_00B0E27C) */
SlgActor* g_map18Event106Target = 0;
int D_00B0E27C = 0;
short g_map18Event105UnitList[8] = {0};   /* Map18Event105: the units 0-6, -1 last (Map18Event106's: g_map18Event106UnitList) */
short D_00B0E290 = 0;
short D_00B0E292 = 0;
short g_map18Event106Walkers = 0;   /* Map18Event106: the units started, the wait (g_map18Event106WalkWait) */
short g_map18Event106WalkWait = 0;
short g_map18Event106UnitList[8] = {0};
short D_00B0E2A8 = 0;
SlgActor* g_map18Event105Target = 0;
EventWalk* g_map18Event105EnemyWalk = 0;   /* Map18Event105: the enemy (2, 0x11)'s walk */
int D_00B0E2B4[3] = {0};   /* (nothing refers to it by its address) */


/* The commands the events use that event.h doesn't declare (or declares otherwise), as the events call them. */
int func_004CE9F0(int);
int EventMessages(short* list);   /* (its lists are kept as shorts, face and message pairs: an overload of event.h's, one address) */
int EventFadeInFromBlack();
int EventFadeOutToBlack();
int SlgMostTrusted();
int SlgIsHanagumiOut(int unit);
int EventPlaceUnits(int);
int func_004CF4B0(SlgActor* actor);
int SlgSnapToCellHeight(short* xy, int x, int y);   /* a cell's position in pixels */
int SlgTurnActor(SlgActor* actor, int facing);
int SlgSetActorState(SlgActor* actor, int state);
int SlgPlayBgm(int);
int SlgPlaySe(int);
int SlgPlaySe400(int);
int SlgIsSeStopped();
int func_005196E0();
int EventFadeOutToWhite();
int EventFadeInFromWhite();
int SceneStartAttack(SlgActor* actor, SlgActor* other, int c);
int ScenePlayAttack(SlgActor* actor, SlgActor* other);
int SceneEndAttack(SlgActor* actor, SlgActor* other);
int func_005198D0(int* xy, int x, int y);
int SceneMovePoint(int* pos, int* end, int* speed, int* acc);
int SlgHideActors();
int SlgChangeStage(int);
void SlgEventDone();
short func_00519870();   /* (the character (1-6) of the stage's start: unclear) */
int PlayWaitMessages(int event, short* list);
extern "C" void PlayUnitOutRemark(int,int,const EventLine*);
extern "C" void PlayUnitRemark(int,int,const EventLine*);
extern "C" void PlayActorRemark(int,int,int);
extern "C" void PlayMostTrustedRemark(int,const EventLine*);
extern "C" void PlayMessageAddTrust(int,int,int);
/* The anime calls of the procs (region E's), as the procs call them. */
int SlgSetAnimeBank(SlgAnime* anime, int bank);
int SlgSetAnimePos(SlgAnime* anime, SlgPoint* pos);
int SlgRestartActorAnime(SlgActor* actor, int mode);
int SlgMoveAnime(int handle, SlgPoint* pos);
int SlgSetAnimeHandleDepth(int handle, int depth);
int SlgIsAnimeFinished(SlgAnime* anime);
int StopAnime(int* handle);



/* The opening: units 0x50 and 0x54 on the map, the view over it, then the lines of D_0054DA24, whose last (in
   D_0054DA44: the list goes on into it) is said by the character SlgMostTrusted gives (its face from D_0054DA4C). */
void Map18Event100(void)
{
  switch (g_eventStep) {
  case 0:
    func_004CE9F0(0x4f100);
    EventAddActors(0x50);
    EventAddActors(0x54);
    g_eventStep = 1;
    break;
  case 1:
    if (EventFadeInFromBlack() == 1) g_eventStep = 2;
    break;
  case 2:
    if (EventWait(0x5a) == 1) g_eventStep = 3;
    break;
  case 3:
    if (EventScrollTo(0xf00000, 0x2d00000, 0x40000) == 1) g_eventStep = 4;
    break;
  case 4:
    if (EventWait(0x5a) == 1) {
      int r = SlgMostTrusted();
      g_eventStep = 5;
      D_0054DA44[0] = D_0054DA4C[r];
    }
    break;
  case 5:
    if (EventMessages(D_0054DA24) == 1) g_eventStep = 6;
    break;
  case 6:
    SlgEventDone();
    break;
  }
}

/* (SEBE10.ALL, EVS18105.BIN) The scene with unit 6 (Map18Event106 is the same with unit 1): the Flower Division
   placed at their starts (D_0054D5EC by func_00519870), unit 6 walks up; unit 0x50 steps on (its proc,
   Map18Unit50Proc); the map's cells keep only their heights; the others walk one after the other (D_0054DB68's
   order, 32 frames apart) to D_0054DB4C's cells; units 0x51-0x57 appear, the pictures (0xd0-0xd2, 0xd6) and lines;
   unit 6 and the unit of type 0x1c attack each other (SceneStartAttack ...); unit 6 is thrown back (SceneMovePoint)
   and the view shakes (D_0054DB80); units 0x58 and 0x5a, the enemy (2, 0x11) walks, a background (0xf2) for 300
   frames; the stage changes to 22. */
void Map18Event105(void)
{




/* (EventWalkUnit as the game's code calls it here: short parameters, which make it pass the values converted;
   event.h's ints change the code) */
int EventWalkUnit(EventWalk* walk, int side, short unit, short x, short y, int speed);
EventWalk** walk;SlgActor** unit;int* cell;int k;short i,v;int cnt;short pt[2];int buf[2];
switch(g_eventStep){
case 0:
func_004CE9F0(0x4f100);
walk=g_map18Event105Walks;for(k=7;k!=0;k--)*walk++=NewEventWalk();
g_map18Event105EnemyWalk=NewEventWalk();
g_eventStep=1;return;
case 1:
if(EventMessages(D_0054DA5C)==1){g_eventStep=2;return;}
break;
case 2:
if(EventFadeOutToBlack()==1){short n;
n=func_00519870();
for(k=0;(short)k<=6;k++){
int m;
m=n*7;
if(SlgIsHanagumiOut((short)k)==1)EventPlaceUnits(k+7);
SlgSnapToCellHeight(pt,(D_0054D5EC+2)[(m+(short)k)*10]*2,(D_0054D5EC+3)[(m+(short)k)*10]*2);
g_map18Event105Units[(short)k]=FindUnitActor(0,k);
g_map18Event105Units[(short)k]->x=pt[0]<<16;
g_map18Event105Units[(short)k]->y=pt[1]<<16;
SlgTurnActor(g_map18Event105Units[(short)k],0);
SlgSetActorState(g_map18Event105Units[(short)k],0);
g_map18Event105UnitList[(short)k]=k;
}
g_map18Event105UnitList[(short)k]=-1;
func_004CF4B0(g_map18Event105Units[6]);
g_slgState.scrollX=0x450;g_slgState.scrollY=0x158;
g_eventStep=3;return;}
break;
case 3:
if(EventLoadAll("SEBE10.ALL")==1){g_eventStep=4;return;}
break;
case 4:
if(EventFadeInFromBlack()==1){g_eventStep=5;return;}
break;
case 5:
if(EventMessages(D_0054DA68)==1){g_eventStep=6;return;}
break;
case 6:
SlgSnapToCellHeight(pt,0x668,0x2d0);
if(EventWalkUnit(g_map18Event105Walks[6],0,6,pt[0],pt[1],0)==1){SlgTurnActor(g_map18Event105Units[6],0);SlgSetActorState(g_map18Event105Units[6],0);g_eventStep=7;return;}
break;
case 7:
if(EventWait(0x3c)==1){SlgPlaySe(0x121);g_eventStep=8;return;}
break;
case 8:
if(EventWait(0x3c)==1){FindEventActor(0x50)->state++;SlgPlaySe(0x12d);g_eventStep=9;return;}
break;
case 9:
if(EventWait(0x78)==1){int x,y;
cell=&g_slgState.mapCells[0][0];
for(y=0x58;y!=0;y--)for(x=0x16;x!=0;x--){*cell++&=0x1f;}
g_map18Event105WalkWait=0x10;
for(k=0;k<7;k++)g_map18Event105Walking[k]=0;
g_map18Event105Walkers=0;
g_eventStep=10;return;}
break;
case 10:
if(EventWait(g_map18Event105WalkWait)&&(v=D_0054DB68[g_map18Event105Walkers])!=-1){
g_map18Event105Walkers++;g_map18Event105WalkWait=0x20;g_map18Event105Walking[v]=1;
}
cnt=0;
for(i=0;i<g_map18Event105Walkers;i++){
v=D_0054DB68[i];
if(g_map18Event105Walking[v]==1){
SlgSnapToCellHeight(pt,D_0054DB4C[v*2]*2,(D_0054DB4C+1)[v*2]*2);
if(EventWalkUnit(g_map18Event105Walks[v],0,v,pt[0],pt[1],0)==1)g_map18Event105Walking[v]=0;
}else cnt++;
}
if(D_0054DB68[g_map18Event105Walkers]==-1&&(short)cnt==g_map18Event105Walkers){g_eventStep=11;return;}
break;
case 11:
if(EventLoadBin("EVS18105.BIN",0x60c0000)==1){EventAddActors(0x55);EventAddActors(0x56);EventAddActors(0x57);SlgPlaySe(0x123);g_eventStep=12;return;}
break;
case 12:
if(EventWait(0x3c)==1){
EventAddActors(0x51);EventAddActors(0x52);EventAddActors(0x53);
unit=g_map18Event105Units;for(k=7;k!=0;k--){SlgTurnActor(*unit,2);SlgSetActorState(*unit,0);unit++;}
g_eventStep=13;return;}
break;
case 13:
if(EventWait(0x78)==1){EventRemoveActors(0x55);EventRemoveActors(0x56);EventRemoveActors(0x57);SlgPlayBgm(0x1d);g_eventStep=14;return;}
break;
case 14:
if(EventWait(0x78)==1){g_eventStep=15;return;}
break;
case 15:
if(EventMessages(D_0054DA74)==1){EventLoadBg(0xd0);g_eventStep=16;return;}
break;
case 16:
if(EventMessages(D_0054DA7C)==1){EventLoadBg(0xd1);g_eventStep=17;return;}
break;
case 17:
if(EventMessages(D_0054DA84)==1){EventLoadBg(0xd2);g_eventStep=18;return;}
break;
case 18:
if(EventMessages(D_0054DA8C)==1){EventLoadBg(0xd6);g_eventStep=19;return;}
break;
case 19:
if(EventMessages(D_0054DA94)==1){EventFreeBg();g_eventStep=20;return;}
break;
case 20:
if(EventMessages(D_0054DA9C)==1){func_005196E0();g_eventStep=21;return;}
break;
case 21:
if(EventFocusUnit(0,6)==1){SlgTurnActor(g_map18Event105Units[6],0);SlgSetActorState(g_map18Event105Units[6],0);g_map18Event105Units[6]->unit.attackKind=0;g_eventStep=22;return;}
break;
case 22:
if(func_004CF4B0(g_map18Event105Units[6])==1){SlgSetActorState(g_map18Event105Units[6],5);g_eventStep=23;return;}
break;
case 23:
if(g_map18Event105Units[6]->state==0){SlgPlaySe(0x87);g_eventStep=24;return;}
break;
case 24:
if(EventLoadAll("SEBE10.ALL")==1){FindEventActor(0x50)->state++;SlgPlaySe(0x12b);g_eventStep=25;return;}
break;
case 25:
if(EventWait(0x78)==1){
for(i=0;i<=6;i++)if(i!=6)EventDeleteActor(g_map18Event105Units[i]);
FindEventActor(0x50)->state++;
g_eventStep=26;return;}
break;
case 26:
SlgSnapToCellHeight(pt,0x5a8,0x270);
EventScrollTo(0x4680000,0x1800000,0x100000);
if(EventWalkUnit(g_map18Event105Walks[6],0,6,pt[0],pt[1],1)==1){SlgTurnActor(g_map18Event105Units[6],2);SlgSetActorState(g_map18Event105Units[6],0);g_eventStep=27;return;}
break;
case 27:
if(EventMessages(D_0054DAC0)==1){D_00B0E290=3;D_00B0E21C=1;g_eventStep=28;return;}
break;
case 28:
if(EventWait(D_00B0E21C)){
if(D_00B0E290)SlgPlaySe(0x122);else g_eventStep=29;
D_00B0E290--;D_00B0E21C=0x30;return;}
break;
case 29:
if(EventMessages(D_0054DACC)==1){g_eventStep=30;return;}
break;
case 30:
if(EventWait(0xf0)==1){g_eventStep=31;return;}
break;
case 31:
if(EventMessages(D_0054DAF4)==1){SlgPlayBgm(0x11);g_eventStep=32;return;}
break;
case 32:
if(EventMessages(D_0054DAFC)==1){g_eventStep=33;return;}
break;
case 33:
if(EventFadeOutToWhite()==1){EventRemoveActors(0x51);EventRemoveActors(0x52);EventRemoveActors(0x53);SlgPlaySe(0x129);g_eventStep=34;return;}
break;
case 34:
if(EventLoadBin("EVS18105.BIN",0x60c0000)==1){EventPlaceUnits(0x1c);func_004CF4B0(FindEventActor(0x1c));g_eventStep=35;return;}
break;
case 35:
if(EventFadeInFromWhite()==1){g_eventStep=36;return;}
break;
case 36:
if(EventWait(0x3c)==1){g_eventStep=37;return;}
break;
case 37:
if(EventMessages(D_0054DB10)==1){g_eventStep=38;return;}
break;
case 38:
SlgSnapToCellHeight(pt,0x540,0x298);
EventScrollTo(0x4000000,0x1a80000,0x100000);
if(EventWalkUnit(g_map18Event105Walks[6],0,6,pt[0],pt[1],1)==1){
g_map18Event105Attacker=g_map18Event105Units[6];
g_map18Event105Target=FindEventActor(0x1c);
SceneStartAttack(g_map18Event105Attacker,g_map18Event105Target,2);
g_eventStep=39;return;}
break;
case 39:
if(func_004CF4B0(g_map18Event105Attacker)==1){ScenePlayAttack(g_map18Event105Attacker,g_map18Event105Target);g_eventStep=40;return;}
break;
case 40:
if(g_map18Event105Attacker->state==0){SceneEndAttack(g_map18Event105Attacker,g_map18Event105Target);g_eventStep=41;return;}
break;
case 41:
if(EventWait(0x3c)==1){g_eventStep=42;return;}
break;
case 42:
if(EventMessages(D_0054DB18)==1){
g_map18Event105Attacker=FindEventActor(0x1c);
g_map18Event105Target=g_map18Event105Units[6];
g_map18Event105Attacker->unit.attackKind=0;
g_eventStep=43;return;}
break;
case 43:
if(func_004CF4B0(g_map18Event105Attacker)==1){g_eventStep=44;return;}
break;
case 44:
if(EventFocusUnit(2,0x11)==1){SlgSetActorState(g_map18Event105Attacker,5);D_00B0E1D8=0x40;g_eventStep=45;return;}
break;
case 45:
if(EventWait(D_00B0E1D8-1)){SlgPlaySe(0x86);g_eventStep=46;D_00B0E1D8=0;return;}
break;
case 46:
func_005198D0(buf,0x5a80000,0x2700000);
if(SceneMovePoint(&g_map18Event105Units[6]->x,buf,(int*)D_0054DB78,0)==1){SlgPlaySe(0x87);D_00B0E1B8=1;D_00B0E292=0;g_eventStep=47;return;}
break;
case 47:
if(g_map18Event105Attacker->state==0){
g_slgState.scrollX=(FindEventActor(0x1c)->x>>16)-0x140;
g_slgState.scrollY=(FindEventActor(0x1c)->y>>16)-0xf0;
g_eventStep=48;
}
if(EventWait(D_00B0E1B8)&&++D_00B0E292<0x10){
g_slgState.scrollX=(FindEventActor(0x1c)->x>>16)+(D_0054DB80[(D_00B0E292&1)*2]-0xa0)*2;
g_slgState.scrollY=(FindEventActor(0x1c)->y>>16)+((D_0054DB80+1)[(D_00B0E292&1)*2]-0x78)*2;
D_00B0E1B8=4;return;}
break;
case 48:
if(EventLoadAll("SEBE10.ALL")==1){EventAddActorsOf(0x58,1);EventAddActorsOf(0x58,2);g_eventStep=49;return;}
break;
case 49:
if(EventFocusUnit(0,6)==1){SlgPlaySe(0x12c);EventFadeOutMusic();g_eventStep=50;return;}
break;
case 50:
if(EventMessages(D_0054DB20)==1){EventAddActorsOf(0x58,0);SlgPlaySe(0x124);g_eventStep=51;return;}
break;
case 51:
if(EventWait(0x3c)==1){g_eventStep=52;return;}
break;
case 52:
if(EventMessages(D_0054DB28)==1){g_eventStep=53;return;}
break;
case 53:
SlgSnapToCellHeight(pt,0x540,0x298);
if(EventWalkUnit(g_map18Event105EnemyWalk,2,0x11,pt[0],pt[1],0)==1){g_eventStep=54;return;}
break;
case 54:
if(EventMessages(D_0054DB3C)==1){EventAddActors(0x59);D_00B0E27C=SlgPlaySe400(4);g_eventStep=55;return;}
break;
case 55:
if((D_00B0E250=SlgIsSeStopped())==1){g_eventStep=56;return;}
break;
case 56:
if(EventMessages(D_0054DB44)==1){
EventRemoveActorsOf(0x58,0);EventRemoveActorsOf(0x58,1);EventRemoveActorsOf(0x58,2);
EventRemoveActors(0x59);
EventAddActorsOf(0x5a,0);EventAddActorsOf(0x5a,1);EventAddActorsOf(0x5a,2);
D_00B0E27C=SlgPlaySe400(1);
g_eventStep=57;return;}
break;
case 57:
if(EventWait(0x3c)==1){g_eventStep=58;return;}
break;
case 58:
if(EventFadeOutToWhite()==1){
EventRemoveActorsOf(0x5a,0);EventRemoveActorsOf(0x5a,1);EventRemoveActorsOf(0x5a,2);
EventLoadBgAt(0xf2,0x140,0xf0);
g_slgFlags=(*(unsigned*)&g_slgFlags&0xfffd)|0xa0;   /* (read as 32 bits: the game's) */
SlgHideActors();
EventRemoveActors(0x54);EventRemoveActors(0x50);
g_eventStep=59;return;}
break;
case 59:
if((D_00B0E250=SlgIsSeStopped())==1&&EventWait(10)==1){g_eventStep=60;return;}
break;
case 60:
if(EventFadeInFromWhite()==1){g_eventStep=61;return;}
break;
case 61:
if(EventWait(0x12c)==1){g_eventStep=62;return;}
break;
case 62:
if(EventFadeOutToWhite()==1){EventFreeBg();g_eventStep=63;return;}
break;
case 63:
if(EventFadeInFromWhite()==1){g_eventStep=64;return;}
break;
case 64:
walk=g_map18Event105Walks;for(k=7;k!=0;k--){DeleteEventWalk(*walk);walk++;}
DeleteEventWalk(g_map18Event105EnemyWalk);
SlgChangeStage(0x16);
SlgEventDone();
break;
}
}

void func_004F7150(void){
}

/* Map18Event105 with unit 1 (its lists D_0054DB88 ..., D_0054DC6C's cells, D_0054DC88's order, background 0xee). */
void Map18Event106(void)
{


/* (EventWalkUnit as in Map18Event105) */
int EventWalkUnit(EventWalk* walk, int side, short unit, short x, short y, int speed);
int cnt;short pt[2];int buf[2];
short i,v;
int k;EventWalk** walk;SlgActor** unit;
switch(g_eventStep){
case 0:
func_004CE9F0(0x4f100);
walk=g_map18Event106Walks;for(k=7;k!=0;k--)*walk++=NewEventWalk();
g_map18Event106EnemyWalk=NewEventWalk();
g_eventStep=1;
return;
case 1:
if(EventMessages(D_0054DB88)==1){g_eventStep=2;return;}
break;
case 2:
if(EventFadeOutToBlack()==1){
int s=func_00519870();
int s7;
for(k=0;(short)k<=6;k++){
int x=(short)k;
if(SlgIsHanagumiOut(x)==1)EventPlaceUnits(k+7);
s7=s*7;
SlgSnapToCellHeight(pt,(D_0054D5EC+2)[((short)k+s7)*10]*2,(D_0054D5EC+3)[((short)k+s7)*10]*2);
g_map18Event106Units[x]=FindUnitActor(0,k);
g_map18Event106Units[x]->x=pt[0]<<16;
g_map18Event106Units[x]->y=pt[1]<<16;
SlgTurnActor(g_map18Event106Units[x],0);
SlgSetActorState(g_map18Event106Units[x],0);
g_map18Event106UnitList[x]=k;
}
g_map18Event106UnitList[(short)k]=-1;
func_004CF4B0(g_map18Event106Units[1]);
g_slgState.scrollX=0x450;
g_slgState.scrollY=0x158;
g_eventStep=3;
return;
}
break;
case 3:
if(EventLoadAll("SEBE10.ALL")==1){g_eventStep=4;return;}
break;
case 4:
if(EventFadeInFromBlack()==1){g_eventStep=5;return;}
break;
case 5:
if(EventMessages(D_0054DB94)==1){g_eventStep=6;return;}
break;
case 6:
SlgSnapToCellHeight(pt,0x668,0x2d0);
if(EventWalkUnit(g_map18Event106Walks[1],0,1,pt[0],pt[1],0)==1){
SlgTurnActor(g_map18Event106Units[1],0);
SlgSetActorState(g_map18Event106Units[1],0);
g_eventStep=7;return;
}
break;
case 7:
if(EventWait(0x3c)==1){SlgPlaySe(0x121);g_eventStep=9;return;}
break;
case 9:
if(EventWait(0x3c)==1){
++FindEventActor(0x50)->state;
SlgPlaySe(0x12d);
g_eventStep=8;return;
}
break;
case 8:
if(EventWait(0x78)==1){
int a,b;unsigned* q=(unsigned*)g_slgState.mapCells;
for(a=88;a!=0;a--)for(b=22;b!=0;b--)*q++&=0x1f;
memset(g_map18Event106Walking,0,8);
g_map18Event106WalkWait=0x10;
g_map18Event106Walkers=0;
g_eventStep=10;return;
}
break;
case 10:
if(EventWait(g_map18Event106WalkWait)&&(v=D_0054DC88[g_map18Event106Walkers])!=-1){
g_map18Event106Walkers++;
g_map18Event106WalkWait=0x20;
g_map18Event106Walking[v]=1;
}
cnt=0;
for(i=0;i<g_map18Event106Walkers;i++){
v=D_0054DC88[i];
if(g_map18Event106Walking[v]==1){
SlgSnapToCellHeight(pt,D_0054DC6C[v*2]*2,(D_0054DC6C+1)[v*2]*2);
if(EventWalkUnit(g_map18Event106Walks[v],0,v,pt[0],pt[1],0)==1)g_map18Event106Walking[v]=0;
}else cnt++;
}
if(D_0054DC88[g_map18Event106Walkers]==-1&&(short)cnt==g_map18Event106Walkers){g_eventStep=11;return;}
break;
case 11:
if(EventLoadBin("EVS18105.BIN",0x60c0000)==1){
EventAddActors(0x55);EventAddActors(0x56);EventAddActors(0x57);
SlgPlaySe(0x123);
g_eventStep=12;return;
}
break;
case 12:
if(EventWait(0x3c)==1){
EventAddActors(0x51);EventAddActors(0x52);EventAddActors(0x53);
unit=g_map18Event106Units;for(k=7;k!=0;k--){SlgTurnActor(*unit,2);SlgSetActorState(*unit,0);unit++;}
g_eventStep=13;return;
}
break;
case 13:
if(EventWait(0xb4)==1){
EventRemoveActors(0x55);EventRemoveActors(0x56);EventRemoveActors(0x57);
SlgPlayBgm(0x1d);
g_eventStep=14;return;
}
break;
case 14:
if(EventWait(0x78)==1){g_eventStep=15;return;}
break;
case 15:
if(EventMessages(D_0054DBA0)==1){EventLoadBg(0xd0);g_eventStep=16;return;}
break;
case 16:
if(EventMessages(D_0054DBA8)==1){EventLoadBg(0xd1);g_eventStep=17;return;}
break;
case 17:
if(EventMessages(D_0054DBB0)==1){EventLoadBg(0xd2);g_eventStep=18;return;}
break;
case 18:
if(EventMessages(D_0054DBB8)==1){EventLoadBg(0xd6);g_eventStep=19;return;}
break;
case 19:
if(EventMessages(D_0054DBC0)==1){EventFreeBg();g_eventStep=20;return;}
break;
case 20:
if(EventMessages(D_0054DBC8)==1){func_005196E0();g_eventStep=21;return;}
break;
case 21:
if(EventFocusUnit(0,1)==1){
SlgTurnActor(g_map18Event106Units[1],0);
SlgSetActorState(g_map18Event106Units[1],0);
g_map18Event106Units[1]->unit.attackKind=0;
g_eventStep=22;return;
}
break;
case 22:
if(func_004CF4B0(g_map18Event106Units[1])==1){SlgSetActorState(g_map18Event106Units[1],5);g_eventStep=23;return;}
break;
case 23:
if(g_map18Event106Units[1]->state==0){SlgPlaySe(0x87);g_eventStep=24;return;}
break;
case 24:
if(EventLoadAll("SEBE10.ALL")==1){
++FindEventActor(0x50)->state;
SlgPlaySe(299);
g_eventStep=25;return;
}
break;
case 25:
if(EventWait(0x78)==1){
for(i=0,unit=g_map18Event106Units;i<=6;i++,unit++)if(i!=1)EventDeleteActor(*unit);
++FindEventActor(0x50)->state;
g_eventStep=26;return;
}
break;
case 26:
SlgSnapToCellHeight(pt,0x5a8,0x270);
EventScrollTo(0x4680000,0x1800000,0x100000);
if(EventWalkUnit(g_map18Event106Walks[1],0,1,pt[0],pt[1],1)==1){
SlgTurnActor(g_map18Event106Units[1],2);
SlgSetActorState(g_map18Event106Units[1],0);
g_eventStep=27;return;
}
break;
case 27:
if(EventMessages(D_0054DBEC)==1){D_00B0E24E=3;D_00B0E2A8=1;g_eventStep=28;return;}
break;
case 28:
if(EventWait(D_00B0E2A8)){
if(D_00B0E24E!=0)SlgPlaySe(0x122);
else g_eventStep=29;
D_00B0E24E--;
D_00B0E2A8=0x30;
return;
}
break;
case 29:
if(EventMessages(D_0054DBF8)==1){g_eventStep=30;return;}
break;
case 30:
if(EventWait(0xf0)==1){g_eventStep=31;return;}
break;
case 31:
if(EventMessages(D_0054DC18)==1){SlgPlayBgm(0x11);g_eventStep=32;return;}
break;
case 32:
if(EventMessages(D_0054DC20)==1){g_eventStep=33;return;}
break;
case 33:
if(EventFadeOutToWhite()==1){
EventRemoveActors(0x51);EventRemoveActors(0x52);EventRemoveActors(0x53);
SlgPlaySe(0x129);
g_eventStep=34;return;
}
break;
case 34:
if(EventLoadBin("EVS18105.BIN",0x60c0000)==1){
EventPlaceUnits(0x1c);
func_004CF4B0(FindEventActor(0x1c));
g_eventStep=35;return;
}
break;
case 35:
if(EventFadeInFromWhite()==1){g_eventStep=36;return;}
break;
case 36:
if(EventWait(0x3c)==1){g_eventStep=37;return;}
break;
case 37:
if(EventMessages(D_0054DC34)==1){g_eventStep=38;return;}
break;
case 38:
SlgSnapToCellHeight(pt,0x540,0x298);
EventScrollTo(0x4000000,0x1a80000,0x100000);
if(EventWalkUnit(g_map18Event106Walks[1],0,1,pt[0],pt[1],1)==1){
g_map18Event106Attacker=g_map18Event106Units[1];
g_map18Event106Target=FindEventActor(0x1c);
SceneStartAttack(g_map18Event106Attacker,g_map18Event106Target,2);
g_eventStep=39;return;
}
break;
case 39:
if(func_004CF4B0(g_map18Event106Attacker)==1){ScenePlayAttack(g_map18Event106Attacker,g_map18Event106Target);g_eventStep=40;return;}
break;
case 40:
if(g_map18Event106Attacker->state==0){SceneEndAttack(g_map18Event106Attacker,g_map18Event106Target);g_eventStep=41;return;}
break;
case 41:
if(EventWait(0x3c)==1){g_eventStep=42;return;}
break;
case 42:
if(EventMessages(D_0054DC3C)==1){
g_map18Event106Attacker=FindEventActor(0x1c);
g_map18Event106Target=g_map18Event106Units[1];
g_map18Event106Attacker->unit.attackKind=0;
g_eventStep=43;return;
}
break;
case 43:
if(func_004CF4B0(g_map18Event106Attacker)==1){g_eventStep=44;return;}
break;
case 44:
if(EventFocusUnit(2,0x11)==1){SlgSetActorState(g_map18Event106Attacker,5);D_00B0E23C=0x40;g_eventStep=45;return;}
break;
case 45:
if(EventWait(D_00B0E23C-1)){SlgPlaySe(0x86);g_eventStep=46;D_00B0E23C=0;return;}
break;
case 46:
func_005198D0(buf,0x5a80000,0x2700000);
if(SceneMovePoint(&g_map18Event106Units[1]->x,buf,(int*)D_0054DC98,0)==1){
SlgPlaySe(0x87);
D_00B0E218=1;
D_00B0E21A=0;
g_eventStep=47;return;
}
break;
case 47:
if(g_map18Event106Attacker->state==0){
g_slgState.scrollX=(short)(FindEventActor(0x1c)->x>>16)-0x140;
g_slgState.scrollY=(short)(FindEventActor(0x1c)->y>>16)-0xf0;
g_eventStep=48;
}
if(EventWait(D_00B0E218)&&++D_00B0E21A<0x10){
g_slgState.scrollX=(short)(FindEventActor(0x1c)->x>>16)+(D_0054DCA0[(D_00B0E21A&1)*2]-0x78)*2;
g_slgState.scrollY=(short)(FindEventActor(0x1c)->y>>16)+((D_0054DCA0+1)[(D_00B0E21A&1)*2]-0xa0)*2;
D_00B0E218=4;
return;
}
break;
case 48:
if(EventLoadAll("SEBE10.ALL")==1){EventAddActorsOf(0x58,1);EventAddActorsOf(0x58,2);g_eventStep=49;return;}
break;
case 49:
if(EventFocusUnit(0,1)==1){SlgPlaySe(300);EventFadeOutMusic();g_eventStep=50;return;}
break;
case 50:
if(EventMessages(D_0054DC44)==1){EventAddActorsOf(0x58,0);SlgPlaySe(0x124);g_eventStep=51;return;}
break;
case 51:
if(EventWait(0x3c)==1){g_eventStep=52;return;}
break;
case 52:
if(EventMessages(D_0054DC4C)==1){g_eventStep=53;return;}
break;
case 53:
SlgSnapToCellHeight(pt,0x540,0x298);
if(EventWalkUnit(g_map18Event106EnemyWalk,2,0x11,pt[0],pt[1],0)==1){g_eventStep=54;return;}
break;
case 54:
if(EventMessages(D_0054DC5C)==1){EventAddActors(0x5b);D_00B0E274=SlgPlaySe400(4);g_eventStep=55;return;}
break;
case 55:
D_00B0E194=SlgIsSeStopped();
if(D_00B0E194==1){g_eventStep=56;return;}
break;
case 56:
if(EventMessages(D_0054DC64)==1){
EventRemoveActorsOf(0x58,0);EventRemoveActorsOf(0x58,1);EventRemoveActorsOf(0x58,2);
EventRemoveActors(0x5b);
EventAddActorsOf(0x5a,0);EventAddActorsOf(0x5a,1);EventAddActorsOf(0x5a,2);
D_00B0E274=SlgPlaySe400(1);
g_eventStep=57;return;
}
break;
case 57:
if(EventWait(0x3c)==1){g_eventStep=58;return;}
break;
case 58:
if(EventFadeOutToWhite()==1){
EventRemoveActorsOf(0x5a,0);EventRemoveActorsOf(0x5a,1);EventRemoveActorsOf(0x5a,2);
EventLoadBgAt(0xee,0x140,0xf0);
g_slgFlags=(*(unsigned*)&g_slgFlags&0xfffd)|0xa0;   /* (read as 32 bits: the game's) */
SlgHideActors();
EventRemoveActors(0x54);
EventRemoveActors(0x50);
g_eventStep=59;return;
}
break;
case 59:
D_00B0E194=SlgIsSeStopped();
if(D_00B0E194==1&&EventWait(10)==1){g_eventStep=60;return;}
break;
case 60:
if(EventFadeInFromWhite()==1){g_eventStep=61;return;}
break;
case 61:
if(EventWait(300)==1){g_eventStep=62;return;}
break;
case 62:
if(EventFadeOutToWhite()==1){EventFreeBg();g_eventStep=63;return;}
break;
case 63:
if(EventFadeInFromWhite()==1){g_eventStep=64;return;}
break;
case 64:
walk=g_map18Event106Walks;for(k=7;k!=0;k--){DeleteEventWalk(*walk);walk++;}
DeleteEventWalk(g_map18Event106EnemyWalk);
SlgChangeStage(0x16);
SlgEventDone();
break;
}
}

/* A line (face 233), waited for (PlayWaitMessages). */
void Map18Event120(int event){PlayWaitMessages(event,D_0054DCA8);}

/* The characters' remarks (500-505: Sakura, Sumire, Maria, Iris, Kanna, Kohran; 610-616 Ogami's, then each
   girl's; 520-525 and 530-535: a face and a message each), region G's commands. */
void Map18Event500(int event){PlayUnitOutRemark(event,1,D_0054DCB0);}
void Map18Event501(int event){PlayUnitOutRemark(event,2,D_0054DCBC);}
void Map18Event502(int event){PlayUnitOutRemark(event,3,D_0054DCC8);}
void Map18Event503(int event){PlayUnitOutRemark(event,4,D_0054DCD4);}
void Map18Event504(int event){PlayUnitOutRemark(event,6,D_0054DCE0);}
void Map18Event505(int event){PlayUnitOutRemark(event,5,D_0054DCEC);}
void Map18Event610(int event){PlayMostTrustedRemark(event,D_0054DCF8);}
void Map18Event611(int event){PlayUnitRemark(event,1,D_0054DD30);}
void Map18Event612(int event){PlayUnitRemark(event,2,D_0054DD44);}
void Map18Event613(int event){PlayUnitRemark(event,3,D_0054DD58);}
void Map18Event614(int event){PlayUnitRemark(event,4,D_0054DD6C);}
void Map18Event615(int event){PlayUnitRemark(event,5,D_0054DD80);}
void Map18Event616(int event){PlayUnitRemark(event,6,D_0054DD94);}
void Map18Event520(int event){PlayActorRemark(event,0x1e,0xd0a);}
void Map18Event521(int event){PlayActorRemark(event,0x4b,0xd0b);}
void Map18Event522(int event){PlayActorRemark(event,0x6f,0xd0c);}
void Map18Event523(int event){PlayActorRemark(event,0x9c,0xd0e);}
void Map18Event524(int event){PlayActorRemark(event,0x8a,0x96e);}
void Map18Event525(int event){PlayActorRemark(event,0xd2,0xd0d);}
void Map18Event530(int event){PlayMessageAddTrust(event,0x1e,0x7e8);}
void Map18Event531(int event){PlayMessageAddTrust(event,0x4b,0x7fe);}
void Map18Event532(int event){PlayMessageAddTrust(event,0x6f,0x814);}
void Map18Event533(int event){PlayMessageAddTrust(event,0x9c,0x82c);}
void Map18Event534(int event){PlayMessageAddTrust(event,0x8a,0x859);}
void Map18Event535(int event){PlayMessageAddTrust(event,0xd2,0x842);}

/* Map 18's scene: hands its events to the SLG's event check (SlgStartEvents) and its units' procs to SetEventActorProcs;
   EventPlayMusic first (with an id of the map's: unclear). */
void StartMap18Events(void)
{
    void SlgStartEvents(const EventEntry* events);
    void SetEventActorProcs(void (**procs)());
    EventPlayMusic(0xe);
    SlgStartEvents(g_map18Events);
    SetEventActorProcs(g_map18UnitProcs);
}

/* The proc of unit 0x50 (its states stepped by the events: ++state): its animation 2 at depth 256 (0-1); its
   animation 0 just in front of the unit (0, 6) (or (0, 1) when func_00519870 is 6), then 3 (2-4); 1, then 2 again
   (5-6); at depth 256 (7). Drawn as unit 7 is (its field_1E). */
void Map18Unit50Proc(SlgActor* actor, SlgPoint* pos)
{
  SlgActor* unit;

  unit = FindUnitActor(0,func_00519870() != 6 ? 6 : 1);
  switch(actor->state) {
  case 0:
    SlgSetAnimeBank(actor->anime,2);
    actor->anime->flags = 0;
    actor->anime->field_1E = FindEventActor(7)->anime->field_1E;
    SlgRestartActorAnime(actor,4);
    actor->state = 1;
  case 1:
    actor->anime->depth = 0x100;
    SlgSetAnimePos(actor->anime,pos);
    SlgMoveAnime(actor->anime->handle,pos);
    SlgSetAnimeHandleDepth(actor->anime->handle,(int)actor->anime->depth);
    break;
  case 2:
    SlgSetAnimeBank(actor->anime,0);
    actor->anime->flags = 1;
    SlgRestartActorAnime(actor,4);
    actor->state = 3;
  case 3:
    actor->anime->depth = unit->anime->depth + 2;
    SlgSetAnimePos(actor->anime,pos);
    SlgMoveAnime(actor->anime->handle,pos);
    SlgSetAnimeHandleDepth(actor->anime->handle,(int)actor->anime->depth);
    if (SlgIsAnimeFinished(actor->anime)) {
      SlgSetAnimeBank(actor->anime,3);
      actor->anime->flags = 1;
      actor->state = 4;
      SlgRestartActorAnime(actor,4);
    }
    break;
  case 4:
    actor->anime->depth = unit->anime->depth + 2;
    SlgSetAnimePos(actor->anime,pos);
    SlgMoveAnime(actor->anime->handle,pos);
    SlgSetAnimeHandleDepth(actor->anime->handle,(int)actor->anime->depth);
    break;
  case 5:
    SlgSetAnimeBank(actor->anime,1);
    actor->anime->flags = 1;
    SlgRestartActorAnime(actor,4);
    actor->state = 6;
  case 6:
    actor->anime->depth = unit->anime->depth + 2;
    SlgSetAnimePos(actor->anime,pos);
    SlgMoveAnime(actor->anime->handle,pos);
    SlgSetAnimeHandleDepth(actor->anime->handle,(int)actor->anime->depth);
    if (SlgIsAnimeFinished(actor->anime)) {
      SlgSetAnimeBank(actor->anime,2);
      actor->anime->flags = 0;
      SlgRestartActorAnime(actor,4);
    }
    break;
  case 7:
    actor->anime->depth = 0x100;
    SlgSetAnimePos(actor->anime,pos);
    SlgMoveAnime(actor->anime->handle,pos);
    SlgSetAnimeHandleDepth(actor->anime->handle,(int)actor->anime->depth);
    break;
  }
}

/* func_004F8A54 was its predecessor's jump table, not a function */

/* The proc of unit 0x54: just behind unit 0x50 until its state 4, at depth 255 until its 6, then behind it again. */
void Map18Unit54Proc(SlgActor* actor, SlgPoint* pos)
{
  switch (actor->state) {
  case 0:
    SlgSetAnimeBank(actor->anime, 0);
    actor->anime->flags = 0;
    actor->anime->field_1E = FindEventActor(7)->anime->field_1E;
    actor->state = 1;
    SlgRestartActorAnime(actor, 4);
  case 1:
    actor->anime->depth = FindEventActor(0x50)->anime->depth - 1;
    SlgSetAnimePos(actor->anime, pos);
    SlgMoveAnime(actor->anime->handle, pos);
    SlgSetAnimeHandleDepth(actor->anime->handle, actor->anime->depth);
    if (FindEventActor(0x50)->state == 4) {
      actor->state = 4;
      return;
    }
    break;
  case 4:
    actor->anime->depth = 0xff;
    SlgSetAnimePos(actor->anime, pos);
    SlgMoveAnime(actor->anime->handle, pos);
    SlgSetAnimeHandleDepth(actor->anime->handle, actor->anime->depth);
    if (FindEventActor(0x50)->state == 6) {
      actor->state = 7;
      return;
    }
    break;
  case 7:
    actor->anime->depth = FindEventActor(0x50)->anime->depth - 1;
    SlgSetAnimePos(actor->anime, pos);
    SlgMoveAnime(actor->anime->handle, pos);
    SlgSetAnimeHandleDepth(actor->anime->handle, actor->anime->depth);
    break;
  }
}

/* The proc of units 0x51-0x53: their animation 0, drawn as unit 7 is; stopped at state 2. */
void Map18Unit51Proc(SlgActor* actor, SlgPoint* pos) {
 switch (actor->state) {
 case 0: { SlgSetAnimeBank(actor->anime,0); SlgActor* unit7=FindEventActor(7); actor->anime->field_1E=unit7->anime->field_1E; actor->state=1; SlgRestartActorAnime(actor,4); }
 case 1: SlgSetAnimePos(actor->anime,pos); SlgMoveAnime(actor->anime->handle,pos); break;
 case 2: StopAnime(&actor->anime->handle); break;
 }
}
