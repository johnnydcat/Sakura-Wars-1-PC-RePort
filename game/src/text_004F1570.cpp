/* 57 functions from 0x004F1570 to 0x004F5EF0: map 19's battle scene (SAKURA2/MAP/MAP19; its scenes EVS19nnn) (g_map19Events; StartMap19Events starts them, Map19AddFixTasks and Map19DriftTask are its callbacks), its script functions first. One original object: its data is its C's. */
#include "common.h"
#include "scene.h"
#include "event.h"
#include "slg.h"

/* The event units' procs (g_map19UnitProcs, by unit type - 0x50). */
void Map19UnitAppearProc(SlgActor* actor, SlgPoint* pos);
void Map19LeapProc(SlgActor* actor, SlgPoint* pos);
void Map19TurnProc(SlgActor* actor, SlgPoint* pos);
void Map19PlayOnceProc(SlgActor* actor, SlgPoint* pos);
void Map19LoopProc(SlgActor* actor, SlgPoint* pos);
void Map19PlayOnceAboveProc(SlgActor* actor, SlgPoint* pos);
void Map19PlayOnceBelowProc(SlgActor* actor, SlgPoint* pos);
void Map19PlayOnceFrontProc(SlgActor* actor, SlgPoint* pos);
void Map19FlyLeftProc(SlgActor* actor, SlgPoint* pos);
void Map19BelowOgamiProc(SlgActor* actor, SlgPoint* pos);
void Map19LeapsProc(SlgActor* actor, SlgPoint* pos);
void Map19UnitEffectProc(SlgActor* actor, SlgPoint* pos);
/* The fix tasks' procs (g_map19FixTasks). */
void Map19FixAnimeTask(SlgTask* task);
void Map19FixAnimeTask2(SlgTask* task);
void Map19Event110(void);
void Map19Event115(void);
void Map19Event120(void);
void Map19Event121(void);
void Map19Event130(void);
void Map19Event140(void);
void Map19Event150();
void Map19Event160();
void Map19Event500(int arg);
void Map19Event501(int arg);
void Map19Event502(int arg);
void Map19Event503(int arg);
void Map19Event504(int arg);
void Map19Event505(int arg);
void Map19Event600(int arg);
void Map19Event601(int arg);
void Map19Event602(int arg);
void Map19Event603(int arg);
void Map19Event604(int arg);
void Map19Event605(int arg);
void Map19Event606(int arg);
void Map19Event520(int arg);
void Map19Event521(int arg);
void Map19Event522(int arg);
void Map19Event523(int arg);
void Map19Event524(int arg);
void Map19Event525(int arg);
void Map19Event530(int arg);
void Map19Event531(int arg);
void Map19Event532(int arg);
void Map19Event533(int arg);
void Map19Event534(int arg);
void Map19Event535(int arg);
extern char D_0054B0E4[], D_0054B0F4[], D_0054B104[], D_0054B114[], D_0054B124[], D_0054B134[], D_0054B16C[], D_0054B178[], D_0054B184[], D_0054B190[], D_0054B19C[], D_0054B1A8[], D_0054B1B4[], D_0054B1C0[], D_0054B1CC[], D_0054B1D8[], D_0054B1E4[], D_0054B1F0[], D_0054B218[], D_0054B224[], D_0054B230[], D_0054B23C[], D_0054B248[], D_0054B254[], D_0054B260[], D_0054B27C[], D_0054CDF0[], D_0054CE84[];   /* conditions of earlier scenes */

/* An entry of a list of fix tasks (AddFixTasks, text_004CE3E0: 5 ints each, a type of 32 last). */
struct FixTaskEntry {
    int type;               /* +0x00 */
    int sprites;            /* +0x04 the NPC type's sprite set */
    void (*proc)();         /* +0x08 the task's proc (a SlgTask*) */
    int x, y;               /* +0x0C on the map, in pixels */
};
LAYOUT_CHECK(FixTaskEntry, sizeof(FixTaskEntry) == 20);
/* The scene's fix tasks (Map19AddFixTasks adds them). */
FixTaskEntry g_map19FixTasks[6] = {
    {1, 112, (void (*)())Map19FixAnimeTask, 789, 358},
    {1, 112, (void (*)())Map19FixAnimeTask, 1400, 780},
    {1, 112, (void (*)())Map19FixAnimeTask, 1176, 474},
    {2, 113, (void (*)())Map19FixAnimeTask2, 1884, 588},
    {2, 112, (void (*)())Map19FixAnimeTask2, 1418, 650},
    {32, 0, 0, 0, 0},
};
/* The next steps by the player's choice (EventLips's answer in D_00AF2584): Map19Event110's three choices,
   Map19Event120's (g_map19Event120ChoiceSteps) and Map19Event140's (g_map19Event140ChoiceSteps). */
char g_map19Event110Choice1Steps[4] = {
    20, 16, 19, 81,
};
char g_map19Event110Choice2Steps[4] = {
    30, 28, 29, 81,
};
char g_map19Event110Choice3Steps[4] = {
    39, 37, 38, 81,
};
char g_map19Event120ChoiceSteps[4] = {
    21, 11, 72, 72,
};
char g_map19Event140ChoiceSteps[4] = {
    23, 22, 50, 50,
};
/* The event units' procs, by unit type - 0x50 (each proc says which types are its). */
void (*g_map19UnitProcs[32])() = {
    (void (*)())Map19LeapProc,
    (void (*)())Map19TurnProc,
    (void (*)())Map19PlayOnceProc,
    (void (*)())Map19LoopProc,
    (void (*)())Map19PlayOnceAboveProc,
    (void (*)())Map19PlayOnceBelowProc,
    (void (*)())Map19BelowOgamiProc,
    (void (*)())Map19LeapsProc,
    (void (*)())Map19TurnProc,
    (void (*)())Map19PlayOnceProc,
    (void (*)())Map19PlayOnceFrontProc,
    (void (*)())Map19FlyLeftProc,
    (void (*)())Map19UnitEffectProc,
    (void (*)())Map19UnitEffectProc,
    (void (*)())Map19UnitEffectProc,
    (void (*)())Map19UnitEffectProc,
    (void (*)())Map19UnitEffectProc,
    (void (*)())Map19UnitEffectProc,
    (void (*)())Map19UnitEffectProc,
    (void (*)())Map19UnitAppearProc,
    (void (*)())Map19UnitAppearProc,
    (void (*)())Map19UnitAppearProc,
    (void (*)())Map19UnitAppearProc,
    (void (*)())Map19UnitAppearProc,
    (void (*)())Map19UnitAppearProc,
    (void (*)())Map19UnitAppearProc,
    (void (*)())Map19LoopProc,
    (void (*)())Map19LoopProc,
    (void (*)())Map19LoopProc,
    (void (*)())Map19LoopProc,
    (void (*)())Map19LoopProc,
    (void (*)())Map19LoopProc,
};
/* (the conditions are char arrays: see text_004E1350) */
char D_0054D4D4[] = "HP(IOG,0)|HGU(GBO,UKT,0);";
char D_0054D4F0[] = "HP(IOG,0)|HGU(GBO,UKT,0)|NP(IMR());";
char D_0054D514[] = "FAD(73)=1;";
char D_0054D520[] = "0=FAD(73);";
char D_0054D52C[] = "HGU(GBO,UKT,0);";
char D_0054D53C[] = "F(121);";
char D_0054D544[] = "HGU(GBO,UAK,0);";
char D_0054D554[] = "HGU(GBO,UAK,50);";
char D_0054D568[] = "1=FAD(73);";
const unsigned short g_map19Characters[8] = {
    0x0, 0x1, 0x2, 0x3, 0x6, 0x4, 0x5, 0x0,
};
const EventLine D_00520880[2] = {
    {287, 10010}, {-1, 0},
};
const EventLine D_00520888[3] = {
    {14, 10030}, {289, 10040}, {-1, 0},
};
const EventLine D_00520894[3] = {
    {14, 10030}, {289, 10050}, {-1, 0},
};
const EventLine D_005208A0[4] = {
    {11, 10060}, {289, 10070}, {290, 10080}, {-1, 0},
};
const EventLine D_005208B0[3] = {
    {14, 10090}, {289, 10100}, {-1, 0},
};
const EventLine D_005208BC[2] = {
    {18, 10110}, {-1, 0},
};
const short D_005208C4[16] = {
    0, 10110, 29, 10120, 74, 10130, 110, 10140, 155, 10170, 209, 10160, 137, 10150, -1, 0,
};
const EventLine D_005208E4[3] = {
    {18, 10180}, {289, 10190}, {-1, 0},
};
const EventLine D_005208F0[3] = {
    {11, 10210}, {287, 10220}, {-1, 0},
};
const EventLine D_005208FC[6] = {
    {13, 10230}, {11, 10240}, {289, 10250}, {289, 10260}, {288, 10270}, {-1, 0},
};
const EventLine D_00520914[3] = {
    {14, 10280}, {287, 10290}, {-1, 0},
};
const EventLine D_00520920[2] = {
    {18, 10300}, {-1, 0},
};
const short D_00520928[16] = {
    0, 10300, 32, 10310, 77, 10320, 113, 10330, 158, 10360, 212, 10340, 140, 10350, -1, 0,
};
const EventLine D_00520948[3] = {
    {14, 10380}, {289, 10390}, {-1, 0},
};
const EventLine D_00520954[4] = {
    {14, 10400}, {287, 10410}, {287, 10420}, {-1, 0},
};
const EventLine D_00520964[3] = {
    {14, 10430}, {289, 10440}, {-1, 0},
};
const EventLine D_00520970[2] = {
    {18, 10450}, {-1, 0},
};
const EventLine D_00520978[4] = {
    {287, 1400}, {287, 1401}, {287, 1402}, {-1, 0},
};
const EventLine D_00520988[2] = {
    {287, 1403}, {-1, 0},
};
const short D_00520990[16] = {
    0, 10500, 36, 10500, 81, 10510, 117, 10520, 162, 10550, 216, 10530, 144, 10540, -1, 0,
};
const EventLine D_005209B0[3] = {
    {287, 1405}, {287, 1406}, {-1, 0},
};
const EventLine D_005209BC[3] = {
    {11, 10580}, {289, 3348}, {-1, 0},
};
const EventLine D_005209C8[2] = {
    {15, 10600}, {-1, 0},
};
const short D_005209D0[16] = {
    0, 3272, 36, 3272, 81, 3273, 117, 3274, 162, 3276, 216, 3275, 144, 3277, -1, 0,
};
const short D_005209F0[16] = {
    0, 10610, 14, 10610, 14, 10620, 14, 10630, 14, 10660, 14, 10640, 14, 10650, -1, 0,
};
const EventLine D_00520A10[3] = {
    {287, 10670}, {287, 10680}, {-1, 0},
};
const EventLine D_00520A1C[8] = {
    {287, 10690}, {14, 10700}, {14, 10710}, {14, 10720}, {11, 10730}, {11, 10740}, {13, 10750}, {-1, 0},
};
const short D_00520A3C[16] = {
    0, 10760, 13, 10760, 13, 10770, 13, 10780, 13, 10810, 13, 10790, 13, 10800, -1, 0,
};
const short D_00520A5C[16] = {
    0, 10820, 32, 10820, 77, 10830, 113, 10840, 158, 10870, 212, 10850, 140, 10860, -1, 0,
};
const EventLine D_00520A7C[3] = {
    {289, 1398}, {289, 1399}, {-1, 0},
};
const short D_00520A88[16] = {
    0, 12000, 29, 12000, 74, 12010, 110, 12020, 155, 12050, 209, 12040, 137, 12030, -1, 0,
};
const EventLine D_00520AA8[3] = {
    {291, 3349}, {18, 12070}, {-1, 0},
};
const short D_00520AB4[16] = {
    0, 12081, 32, 12081, 77, 12082, 113, 12083, 158, 12086, 212, 12084, 140, 12085, -1, 0,
};
const EventLine D_00520AD4[3] = {
    {14, 12100}, {262, 12110}, {-1, 0},
};
const EventLine D_00520AE0[4] = {
    {13, 12120}, {263, 12130}, {261, 12140}, {-1, 0},
};
const EventLine D_00520AF0[2] = {
    {14, 12150}, {-1, 0},
};
const short D_00520AF8[16] = {
    0, 12151, 29, 12151, 74, 12152, 110, 12153, 155, 12126, 209, 12154, 137, 12155, -1, 0,
};
const EventLine D_00520B18[5] = {
    {288, 12160}, {14, 12170}, {14, 12180}, {287, 12190}, {-1, 0},
};
const EventLine D_00520B2C[2] = {
    {261, 12200}, {-1, 0},
};
const EventLine D_00520B34[4] = {
    {13, 12210}, {287, 12220}, {261, 12230}, {-1, 0},
};
const EventLine D_00520B44[3] = {
    {15, 12250}, {289, 12260}, {-1, 0},
};
const EventLine D_00520B50[6] = {
    {15, 12270}, {262, 12280}, {13, 12290}, {263, 12300}, {261, 12310}, {-1, 0},
};
const EventLine D_00520B68[3] = {
    {31, 12320}, {13, 12330}, {-1, 0},
};
const EventLine D_00520B74[3] = {
    {76, 12340}, {13, 12350}, {-1, 0},
};
const EventLine D_00520B80[3] = {
    {112, 12360}, {13, 12370}, {-1, 0},
};
const EventLine D_00520B8C[3] = {
    {157, 12420}, {13, 12430}, {-1, 0},
};
const EventLine D_00520B98[3] = {
    {211, 12400}, {13, 12410}, {-1, 0},
};
const EventLine D_00520BA4[3] = {
    {139, 12380}, {13, 12390}, {-1, 0},
};
const EventLine D_00520BB0[3] = {
    {262, 12440}, {263, 12450}, {-1, 0},
};
const EventLine D_00520BBC[2] = {
    {261, 3311}, {-1, 0},
};
const EventLine D_00520BC4[2] = {
    {261, 3312}, {-1, 0},
};
const EventLine D_00520BCC[3] = {
    {264, 3278}, {264, 3279}, {-1, 0},
};
const EventLine D_00520BD8[7] = {
    {13, 13000}, {262, 3281}, {262, 3282}, {261, 3283}, {15, 13010}, {263, 3285}, {-1, 0},
};
const short g_map19EndPlaces[22] = {
    520, 1080, 0, 576, 1104, 0, 432, 1128, 0, 440, 984, 1, 576, 960, 1, 728,
    1128, 3, 672, 1008, 2, 0,
};
const EventLine D_00520C20[2] = {
    {15, 14000}, {-1, 0},
};
const EventLine D_00520C28[2] = {
    {111, 3292}, {-1, 0},
};
const EventLine D_00520C30[2] = {
    {138, 3293}, {-1, 0},
};
const EventLine D_00520C38[2] = {
    {75, 3294}, {-1, 0},
};
const EventLine D_00520C40[2] = {
    {210, 3295}, {-1, 0},
};
const EventLine D_00520C48[2] = {
    {156, 3296}, {-1, 0},
};
const EventLine D_00520C50[2] = {
    {30, 3302}, {-1, 0},
};
const EventLine D_00520C58[2] = {
    {12, 14010}, {-1, 0},
};
const short D_00520C60[16] = {
    0, 3300, 29, 3300, 74, 3303, 110, 3304, 155, 3307, 209, 3305, 137, 3306, -1, 0,
};
const EventLine D_00520C80[3] = {
    {11, 14020}, {13, 14030}, {-1, 0},
};
const EventLine D_00520C8C[2] = {
    {13, 14050}, {-1, 0},
};
const short D_00520C94[16] = {
    0, 3309, 29, 3309, 74, 3309, 110, 3309, 155, 3309, 209, 3309, 137, 3309, -1, 0,
};
const EventLine D_00520CB4[2] = {
    {209, 1467}, {-1, 0},
};
const EventLine D_00520CBC[2] = {
    {110, 1468}, {-1, 0},
};
const EventLine D_00520CC4[2] = {
    {137, 1469}, {-1, 0},
};
const EventLine D_00520CCC[2] = {
    {74, 1470}, {-1, 0},
};
const EventLine D_00520CD4[2] = {
    {29, 3316}, {-1, 0},
};
const EventLine D_00520CDC[2] = {
    {155, 1471}, {-1, 0},
};
const short D_00520CE4[16] = {
    0, 20000, 29, 20000, 74, 20001, 110, 20002, 155, 20004, 209, 20003, 137, 20005, -1, 0,
};
const short D_00520D04[16] = {
    0, 20010, 31, 20010, 76, 20011, 112, 20012, 157, 20014, 211, 20013, 139, 20015, -1, 0,
};
const short D_00520D24[6] = {
    36, 2029, 36, 2027, 31, 2028,
};
const short D_00520D30[6] = {
    81, 2051, 81, 2049, 76, 2050,
};
const short D_00520D3C[6] = {
    117, 2073, 117, 2071, 112, 2072,
};
const short D_00520D48[6] = {
    162, 2097, 162, 2095, 162, 2096,
};
const short D_00520D54[6] = {
    144, 2142, 144, 2140, 144, 2141,
};
const short D_00520D60[6] = {
    216, 2119, 216, 2117, 216, 2118,
};
const EventLine D_00520D6C[14] = {
    {0, 0}, {0, 0}, {30, 2025}, {30, 2026}, {75, 2047}, {75, 2048}, {111, 2069}, {111, 2070}, {156, 2093},
    {156, 2094}, {210, 2115}, {210, 2116}, {138, 2138}, {138, 2139},
};
const EventLine D_00520DA4[5] = {
    {36, 2023}, {30, 2022}, {29, 2019}, {29, 2020}, {29, 2021},
};
const EventLine D_00520DB8[5] = {
    {81, 2045}, {75, 2044}, {74, 2041}, {75, 2042}, {74, 2043},
};
const EventLine D_00520DCC[5] = {
    {117, 2067}, {111, 2066}, {110, 2063}, {110, 2064}, {110, 2065},
};
const EventLine D_00520DE0[5] = {
    {159, 2091}, {156, 2090}, {155, 2087}, {155, 2088}, {155, 2089},
};
const EventLine D_00520DF4[5] = {
    {144, 2136}, {138, 2135}, {137, 2132}, {137, 2133}, {137, 2134},
};
const EventLine D_00520E08[6] = {
    {216, 2113}, {210, 2112}, {209, 2109}, {209, 2110}, {209, 2111}, {0, 0},
};
const EventEntry g_map19Events[34] = {
    {19110, 0x8000, "", "", {110, 0}, D_0054D568, {110, 0}, {0, 0}, Map19Event110},
    {19115, 0x8000, "", D_0054D554, {115, 198}, D_0054D568, {115, 0}, {0, 0}, Map19Event115},
    {19120, 0x8000, "", D_0054D544, {120, 0}, D_0054D568, {120, 0}, {0, 0}, Map19Event120},
    {19121, 0x8000, D_0054CE84, "", {121, 0}, D_0054D568, {121, 0}, {0, 0}, Map19Event121},
    {19130, 0x8000, D_0054D53C, D_0054D52C, {130, 0}, D_0054D568, {130, 0}, {0, 0}, Map19Event130},
    {19140, 0x8000, "", "", {140, 0}, D_0054D520, {140, 0}, {0, 0}, Map19Event140},
    {19150, 0x2, "", D_0054B27C, {120, 0}, D_0054D514, {0, 0}, {0, 0}, Map19Event150},
    {19160, 0x2, D_0054CE84, D_0054B27C, {130, 0}, D_0054D514, {0, 0}, {0, 0}, Map19Event160},
    {500, 0x8000, D_0054CE84, D_0054B260, {500, 0}, D_0054B254, {500, 0}, {0, 0}, (void (*)())Map19Event500},
    {501, 0x8000, D_0054CE84, D_0054B248, {501, 0}, D_0054B254, {501, 0}, {0, 0}, (void (*)())Map19Event501},
    {502, 0x8000, D_0054CE84, D_0054B23C, {502, 0}, D_0054B254, {502, 0}, {0, 0}, (void (*)())Map19Event502},
    {503, 0x8000, D_0054CE84, D_0054B230, {503, 0}, D_0054B254, {503, 0}, {0, 0}, (void (*)())Map19Event503},
    {504, 0x8000, D_0054CE84, D_0054B224, {504, 0}, D_0054B254, {504, 0}, {0, 0}, (void (*)())Map19Event504},
    {505, 0x8000, D_0054CE84, D_0054B218, {505, 0}, D_0054B254, {505, 0}, {0, 0}, (void (*)())Map19Event505},
    {520, 0x4, D_0054CE84, D_0054B1F0, {0, 0}, D_0054D52C, {0, 0}, {0, 0}, (void (*)())Map19Event520},
    {521, 0x4, D_0054CE84, D_0054B1E4, {0, 0}, D_0054D52C, {0, 0}, {0, 0}, (void (*)())Map19Event521},
    {522, 0x4, D_0054CE84, D_0054B1D8, {0, 0}, D_0054D52C, {0, 0}, {0, 0}, (void (*)())Map19Event522},
    {523, 0x4, D_0054CE84, D_0054B1CC, {0, 0}, D_0054D52C, {0, 0}, {0, 0}, (void (*)())Map19Event523},
    {524, 0x4, D_0054CE84, D_0054B1C0, {0, 0}, D_0054D52C, {0, 0}, {0, 0}, (void (*)())Map19Event524},
    {525, 0x4, D_0054CE84, D_0054B1B4, {0, 0}, D_0054D52C, {0, 0}, {0, 0}, (void (*)())Map19Event525},
    {530, 0x10, D_0054CE84, D_0054B1A8, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map19Event530},
    {531, 0x10, D_0054CE84, D_0054B19C, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map19Event531},
    {532, 0x10, D_0054CE84, D_0054B190, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map19Event532},
    {533, 0x10, D_0054CE84, D_0054B184, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map19Event533},
    {534, 0x10, D_0054CE84, D_0054B178, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map19Event534},
    {535, 0x10, D_0054CE84, D_0054B16C, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map19Event535},
    {600, 0x8, D_0054CE84, D_0054CDF0, {0, 0}, D_0054D4F0, {0, 0}, {0, 0}, (void (*)())Map19Event600},
    {601, 0x8, D_0054CE84, D_0054B134, {0, 0}, D_0054D4D4, {0, 0}, {0, 0}, (void (*)())Map19Event601},
    {602, 0x8, D_0054CE84, D_0054B124, {0, 0}, D_0054D4D4, {0, 0}, {0, 0}, (void (*)())Map19Event602},
    {603, 0x8, D_0054CE84, D_0054B114, {0, 0}, D_0054D4D4, {0, 0}, {0, 0}, (void (*)())Map19Event603},
    {604, 0x8, D_0054CE84, D_0054B104, {0, 0}, D_0054D4D4, {0, 0}, {0, 0}, (void (*)())Map19Event604},
    {605, 0x8, D_0054CE84, D_0054B0E4, {0, 0}, D_0054D4D4, {0, 0}, {0, 0}, (void (*)())Map19Event605},
    {606, 0x8, D_0054CE84, D_0054B0F4, {0, 0}, D_0054D4D4, {0, 0}, {0, 0}, (void (*)())Map19Event606},
    {0, 0, 0, 0, {0, 0}, 0, {0, 0}, {0, 0}, 0},
};


/* One drifting sprite's motion (the 24 fix tasks of Map19DriftTask, by their task's arg). */
struct Map19Drift {
    int speed;                  /* +0x00 leftwards, 16.16 a frame */
    int pad_04[2];
    unsigned short angle;       /* +0x0C its sway's phase (0-511, SlgSin's) */
    short pad_0E;
    int sway;                   /* +0x10 how far it sways up and down, 16.16 */
    unsigned short startAngle;  /* +0x14 the phase at the start */
    short pad_16;
};
LAYOUT_CHECK(Map19Drift, sizeof(Map19Drift) == 24 && OFFSET_IS(Map19Drift, angle, 0x0C) && OFFSET_IS(Map19Drift, startAngle, 0x14));

short g_map19PauseFrames = 0;   /* Map19LeapProc, Map19LeapsProc: the frames they pause (30) */
int g_map19LeapSpeedFrom = 0;     /* Map19LeapProc: its speed (the anime's wait) when the current move started */
int g_map19LeapsSpeedFrom = 0;     /* Map19LeapsProc: the same */
int D_00B0DDB4 = 0;   /* (nothing refers to it by its address) */
int g_map19LeapsScaleFromX = 0;     /* Map19LeapsProc: its scale (x, y) when the current move started */
int g_map19LeapsScaleFromY = 0;
SlgActor* g_map19Event110Ogami = 0;   /* Map19Event110: Ogami's unit */
int D_00B0DDC4 = 0;   /* (nothing refers to it by its address) */
int D_00B0DDC8 = 0;     /* Map19Event110: SlgPlaySe400's result */
SlgActor* g_map19Attacker = 0;   /* Map19EnemyAttacksOgami: the attacker (side 2, unit 16) */
int D_00B0DDD0 = 0;   /* (nothing refers to it by its address) */
int g_map19Appeared[1] = {0};   /* [character] 1 once Map19UnitAppearProc's effect is over; g_map19Appeared..DDEC are one array of 7 */
int D_00B0DDD8 = 0;
int D_00B0DDDC = 0;
int D_00B0DDE0 = 0;
int D_00B0DDE4 = 0;
int D_00B0DDE8 = 0;
int D_00B0DDEC = 0;
int D_00B0DDF0 = 0;
int g_map19AppearSound[7] = {0};   /* [character] Map19UnitAppearProc: its second sound played */
SlgActor* g_map19Event121Ogami = 0;   /* Map19Event121: Ogami's unit */
SlgActor* g_map19Event110Partner = 0;   /* Map19Event110: the chosen character's unit */
SlgPoint g_map19DriftJitter[24] = {0};   /* [task->arg] Map19DriftTask: the drifting sprites' jitter (every other frame) */
int D_00B0DED8 = 0;   /* (only passed to SlgFree by Map19Event130) */
int D_00B0DEDC = 0;
SlgActor* g_map19Event120Attacker = 0;   /* Map19Event120: Ogami's unit (the attacker) */
SlgActor* g_map19Event120Partner = 0;   /* Map19Event120: the chosen character's unit */
int D_00B0DEE8 = 0;     /* Map19Event110: SlgIsSeStopped's result */
int D_00B0DEEC = 0;   /* (nothing refers to it by its address) */
SlgActor* g_map19Event120Ogami = 0;   /* Map19Event120: Ogami's unit */
SlgActor* g_map19Event120Target = 0;   /* Map19Event120: the enemy attacked (side 2, unit 16) */
unsigned short g_map19LoopDepth = 0;   /* Map19LoopProc's depth, for Map19PlayOnceAboveProc (above it) and Map19PlayOnceBelowProc (below) */
short D_00B0DEFA = 0;   /* (nothing refers to it by its address) */
int D_00B0DEFC = 0;   /* (nothing refers to it by its address) */
int g_map19LeapsScaleX = 0;     /* Map19LeapsProc: its scale, x and y (16.16) */
int g_map19LeapsScaleY = 0;
int g_map19LeapScaleFromX = 0;     /* Map19LeapProc: its scale when the current move started */
int g_map19LeapScaleFromY = 0;
Map19Drift g_map19Drifts[24] = {0};   /* [task->arg] Map19DriftTask's drifting sprites */
SlgActor* g_map19AttackTarget = 0;   /* Map19EnemyAttacksOgami: the unit attacked (Ogami's) */
EventWalk* g_map19Event110Walk = 0;   /* Map19Event110: Ogami's walk */
SlgActor* g_map19Event121Partner = 0;   /* Map19Event121: the chosen character's unit */
int D_00B0E15C = 0;   /* (nothing refers to it by its address) */
int g_map19LeapScaleX = 0;     /* Map19LeapProc: its scale, x and y (16.16) */
int g_map19LeapScaleY = 0;
EventWalk* g_map19Event120Walk = 0;   /* Map19Event120: Ogami's walk */
int g_map19Character = 0;     /* the character chosen (Map19GetCharacter; stored and read as 16 bits, or as 32 masked) */
int D_00B0E170[2] = {0};   /* (nothing refers to it by its address) */
int g_map19LeapGo = 0;     /* 1: Map19LeapProc leaps (Map19Event110 cues it) */
int g_map19LeapDone = 0;     /* 1: Map19LeapProc has landed and faded out */
int g_map19TurnCue = 0;     /* 1: Map19TurnProc turns (to draw mode 0x2000) */
int g_map19PlayOnceDone = 0;     /* 1: Map19PlayOnceProc's animation is over */
int g_map19LeapsCue = 0;     /* the cues between Map19LeapsProc's moves and Map19Event121, Map19Event130 (1-8) */
char g_map19AttackStep = 0;    /* Map19EnemyAttacksOgami's step */
char D_00B0E18D = 0;   /* (nothing refers to it by its address) */
short D_00B0E18E = 0;   /* (nothing refers to it by its address) */


/* The SLG functions and the commands of region G the scene calls that the headers don't declare (or declare
   otherwise), as the scene calls them. */
extern short g_slgOrderCount;
extern int D_00AF2390, D_00AF2394, g_slgScrollHold;
extern int D_00AF2584;   /* the choice EventLips gave: the index into the scene's tables of next steps */
int UpdateFixShown(SlgTask* task);   /* (common.h's takes an int: an overload) */

/* A point in 16-bit parts (what SlgSnapToCellHeight answers: a map position rounded, unclear to what). */
struct MapPoint { short x, y; };

FixData* GetFixData(SlgTask* task);

void func_004CE3E0(SlgActor* actor);
void GetActorScreenOffset(SlgPoint* out, SlgActor* actor);
void SlgSetAnimeBank(SlgAnime* anime, unsigned char bank);
void SlgSetAnimeFlags(SlgAnime* anime, unsigned char flags);
void SlgSetAnimePos(SlgAnime* anime, SlgPoint* pos);
void SlgRestartActorAnime(SlgActor* actor, int mode);
int SlgIsAnimeFinished(SlgAnime* anime);
int StopAnime(int* handle);
void SlgPlayAnime(int resource, int bank, SlgAnime* anime, int mode);
void SlgMoveAnime(int handle, SlgPoint* pos);   /* moves the anime to pos (from the screen's centre) */
void SlgSetAnimeHandleDepth(int handle, int depth);
void SlgSetAnimeAlpha(SlgAnime* anime, int alpha);
void SlgScaleAnime(int handle, int* scale);   /* its scale, x and y (16.16) */
int SlgFxMul(int a, int b);
int SlgFxDiv(int a, int b);
int SlgSin(unsigned angle);
int SlgRand(void);   /* (unsigned in its file; the drifting sprites take it signed) */
unsigned GetGameTime();
int SlgPlaySe(int);
int SlgPlayBgm(int);
int EventFadeBlendedActors(char start, char end, char delay);
int func_004CFA00();
void UpdateFixSprite(FixData* fix);
void GetFixScreenOffset(SlgPoint* out, FixData* fix);
void GetViewRect(int* out, SlgPoint* margin);

/* ---- The event units' procs: each is called every frame with its actor and its position from the screen's centre.
   Most put the actor on the map at its start (case 0: its cell, sprite, bank, flags), then follow it every frame. */

/* (types 0x63-0x69: character 0-6) A Flower Division unit's appearance: on the character's unit, just below it,
   with a sound (0x8A) and a second one at frame 40; after 64 frames the unit itself is shown (its type,
   character + 7, loses the hidden flag 0x80); once its animation is over g_map19Appeared[character] is 1 and it goes. */
void Map19UnitAppearProc(SlgActor* actor, SlgPoint* pos)
{
  void ClearEventActorFlags(short type, unsigned bits);   /* (a short here: the game's code passes it as 16 bits) */
  SlgAnime* anime;
  SlgActor* unit;

  anime = actor->anime;
  switch (actor->state) {
  case 0:
    EventPlaceActor(actor);
    SlgSetAnimeBank(anime, 0);
    SlgSetAnimeFlags(anime, 1);
    unit = FindUnitActor(0, actor->character);
    actor->x = unit->x;
    actor->y = unit->y;
    anime->depth = unit->anime->depth - 1;
    func_004CE3E0(actor);
    GetActorScreenOffset(pos, actor);
    g_map19Appeared[actor->character] = 0;
    g_map19AppearSound[actor->character] = 0;
    SlgPlaySe(0x8a);
    SlgRestartActorAnime(actor, 4);
    anime->userFrames = 0;
    anime->userStartTime = anime->userNow;
    actor->state = 1;
  case 1:
    SlgSetAnimePos(anime, pos);
    SlgMoveAnime(anime->handle, pos);
    SlgSetAnimeHandleDepth(anime->handle, anime->depth);
    if (anime->userFrames >= 40 && g_map19AppearSound[actor->character] == 0) {
      g_map19AppearSound[actor->character] = 1;
      SlgPlaySe(0x84);
    }
    if (anime->userFrames > 0x40) {
      ClearEventActorFlags(actor->character + 7, 0x80);
      actor->state = 2;
    }
    break;
  case 2:
    SlgSetAnimePos(anime, pos);
    SlgMoveAnime(anime->handle, pos);
    SlgSetAnimeHandleDepth(anime->handle, anime->depth);
    if (SlgIsAnimeFinished(anime) == 1) {
      g_map19Appeared[actor->character] = 1;
      EventRemoveActors(actor->unitType);
      actor->state = 3;
    }
    break;
  }
}

/* (type 0x50, Map19Event110) A leap: when g_map19LeapGo is 1 it flies up, shrinking to 1/8 (its speed, the anime's
   wait, growing by 512 a frame), pauses 30 frames, comes down at (576, 944) growing back to full size, drawn
   mirrored (0x6000), fades out (EventFadeBlendedActors) and sets g_map19LeapDone. */
void Map19LeapProc(SlgActor* actor, SlgPoint* pos)
{
  SlgAnime* anime = actor->anime;
  int i;
  switch (actor->state) {
  case 0:
    g_map19LeapScaleX = 65536;
    g_map19LeapScaleY = 65536;
    anime->wait = 0;
    SlgSetAnimeBank(anime, 0);
    anime->field_1E = 0x2000;
    g_map19LeapGo = 0;
    g_map19LeapDone = 0;
    SlgRestartActorAnime(actor, 4);
    actor->state = 1;
  case 1:
    SlgMoveAnime(anime->handle, pos);
    if (g_map19LeapGo == 1) {
      actor->state = 2;
      anime->userStartTime = anime->userNow;
      g_map19LeapSpeedFrom = anime->wait;
      g_map19LeapScaleFromX = g_map19LeapScaleX;
      g_map19LeapScaleFromY = g_map19LeapScaleY;
    }
    return;
  case 2:
    /* (every frame from the move's start again: the frames since then, one step each) */
    anime->wait = g_map19LeapSpeedFrom;
    g_map19LeapScaleX = g_map19LeapScaleFromX;
    g_map19LeapScaleY = g_map19LeapScaleFromY;
    for (i = 0; i < anime->userFrames; ++i) {
      anime->wait += 512;
      {
        int speed = anime->wait;
        int x = g_map19LeapScaleX - (speed << 1);
        int y = g_map19LeapScaleY + (speed << 4);
        g_map19LeapScaleX = x;
        g_map19LeapScaleY = y;
      }
      if (g_map19LeapScaleX <= 8192) break;
    }
    pos->y += SlgFxMul(g_map19LeapScaleY, -524288);
    SlgMoveAnime(anime->handle, pos);
    SlgScaleAnime(anime->handle, &g_map19LeapScaleX);
    if (g_map19LeapScaleX <= 8192) actor->state = 3;
    return;
  case 3:
    actor->state = 5;
    return;
  case 5:
    g_map19PauseFrames = 30;
    actor->state = 6;
    anime->userStartTime = anime->userNow;
    return;
  case 6:
    if (anime->userFrames >= g_map19PauseFrames) actor->state = 4;
    return;
  case 4:
    actor->x = 0x2400000;
    actor->y = 0x3b00000;
    anime->depth = -1;
    actor->state = 7;
    anime->userStartTime = anime->userNow;
    g_map19LeapSpeedFrom = anime->wait;
    g_map19LeapScaleFromX = g_map19LeapScaleX;
    g_map19LeapScaleFromY = g_map19LeapScaleY;
    return;
  case 7:
    anime->wait = g_map19LeapSpeedFrom;
    g_map19LeapScaleX = g_map19LeapScaleFromX;
    g_map19LeapScaleY = g_map19LeapScaleFromY;
    for (i = 0; i < anime->userFrames; ++i) {
      {
        int speed = anime->wait;
        g_map19LeapScaleX += speed * 2;
        g_map19LeapScaleY -= speed << 4;
      }
      anime->wait += -512;
      if (g_map19LeapScaleX >= 65536) break;
    }
    SlgMoveAnime(anime->handle, pos);
    SlgScaleAnime(anime->handle, &g_map19LeapScaleX);
    SlgSetAnimeHandleDepth(anime->handle, anime->depth);
    if (g_map19LeapScaleX >= 65536) actor->state = 8;
    return;
  case 8:
    anime->field_1E = 0x6000;
    SlgSetAnimeHandleDepth(anime->handle, anime->depth);
    SlgMoveAnime(anime->handle, pos);
    actor->state = 9;
    return;
  case 9:
    SlgSetAnimeHandleDepth(anime->handle, anime->depth);
    SlgMoveAnime(anime->handle, pos);
    actor->state = 10;
    return;
  case 10:
    if (!EventFadeBlendedActors(0, 0x1f, 1)) {
      SlgSetAnimeHandleDepth(anime->handle, anime->depth);
      SlgMoveAnime(anime->handle, pos);
      return;
    }
    actor->state = 11;
    return;
  case 11:
    func_004CFA00();
    g_map19LeapDone = 1;
    actor->state = 12;
    return;
  }
}

/* (types 0x51, 0x58) Stands drawn mirrored (0x6000) at depth 0, transparent at first, until g_map19TurnCue is 1:
   then drawn as it is (0x2000). */
void Map19TurnProc(SlgActor* actor, SlgPoint* pos)
{
  SlgAnime* anime;

  anime = actor->anime;
  switch (actor->state) {
  case 0:
    func_004CE3E0(actor);
    EventPlaceActor(actor);
    GetActorScreenOffset(pos, actor);
    SlgSetAnimeBank(anime, 0);
    SlgSetAnimeFlags(anime, 0);
    anime->field_1E = 0x6000;
    anime->depth = 0;
    g_map19TurnCue = 0;
    SlgRestartActorAnime(actor, 4);
    SlgSetAnimeAlpha(anime, 0);
    actor->state = 1;
  case 1:
    anime->depth = 0;
    SlgMoveAnime(anime->handle, pos);
    SlgSetAnimeHandleDepth(anime->handle, anime->depth);
    if (g_map19TurnCue == 1) {
      anime->field_1E = 0x2000;
      actor->state = 2;
    }
    break;
  case 2:
    anime->depth = 0;
    SlgMoveAnime(anime->handle, pos);
    SlgSetAnimeHandleDepth(anime->handle, anime->depth);
    break;
  }
  return;
}

/* (types 0x52, 0x59) Plays its animation (bank 1) once, at the back (depth -1); then g_map19PlayOnceDone is 1. */
void Map19PlayOnceProc(SlgActor* actor, SlgPoint* pos)
{
  SlgAnime* anime;
  int finished;
  anime = actor->anime;
  switch (actor->state) {
  case 0:
    func_004CE3E0(actor);
    EventPlaceActor(actor);
    GetActorScreenOffset(pos, actor);
    SlgSetAnimeBank(anime, 1);
    SlgSetAnimeFlags(anime, 1);
    anime->field_1E = 0x2000;
    anime->depth = -1;
    g_map19PlayOnceDone = 0;
    SlgRestartActorAnime(actor, 4);
    actor->state = 1;
  case 1:
    anime->depth = -1;
    SlgMoveAnime(anime->handle, pos);
    SlgSetAnimeHandleDepth(anime->handle, anime->depth);
    finished = SlgIsAnimeFinished(anime);
    if (finished == 1) {
      g_map19PlayOnceDone = finished;
      StopAnime(&anime->handle);
      actor->state = 2;
    }
    break;
  }
}
/* (types 0x53, 0x6A-0x6F) Plays its animation where it stands; its depth is kept in g_map19LoopDepth. */
void Map19LoopProc(SlgActor* actor, SlgPoint* pos)
{
  SlgAnime* anime;
  anime = actor->anime;
  switch (actor->state) {
  case 0:
    func_004CE3E0(actor);
    EventPlaceActor(actor);
    GetActorScreenOffset(pos, actor);
    SlgSetAnimeBank(anime, 0);
    SlgSetAnimeFlags(anime, 1);
    g_map19LoopDepth = anime->depth;
    SlgRestartActorAnime(actor, 4);
    actor->state = 1;
  case 1:
    SlgSetAnimePos(anime, pos);
    SlgMoveAnime(anime->handle, pos);
    SlgSetAnimeHandleDepth(anime->handle, anime->depth);
    break;
  }
}

/* (type 0x54) Plays its animation once just above Map19LoopProc's (g_map19LoopDepth + 1), then removes its type. */
void Map19PlayOnceAboveProc(SlgActor* actor, SlgPoint* pos)
{
  SlgAnime* anime = actor->anime;
  switch (actor->state) {
  case 0:
    func_004CE3E0(actor);
    EventPlaceActor(actor);
    GetActorScreenOffset(pos, actor);
    SlgSetAnimeBank(anime, 0);
    SlgSetAnimeFlags(anime, 1);
    anime->depth = *(int*)&g_map19LoopDepth + 1;   /* (read as 32 bits, as the game's code does) */
    SlgRestartActorAnime(actor, 4);
    actor->state = 1;
    break;
  case 1:
    SlgSetAnimePos(anime, pos);
    SlgMoveAnime(anime->handle, pos);
    SlgSetAnimeHandleDepth(anime->handle, anime->depth);
    if (SlgIsAnimeFinished(anime) == 1) actor->state = 2;
    break;
  case 2:
    EventRemoveActors(0x54);
    break;
  }
}

/* (type 0x55) The same in bank 1, just below Map19LoopProc's (g_map19LoopDepth - 1). */
void Map19PlayOnceBelowProc(SlgActor* actor, SlgPoint* pos)
{
  SlgAnime* anime = actor->anime;
  switch (actor->state) {
  case 0:
    func_004CE3E0(actor);
    EventPlaceActor(actor);
    GetActorScreenOffset(pos, actor);
    SlgSetAnimeBank(anime, 1);
    SlgSetAnimeFlags(anime, 1);
    anime->depth = *(int*)&g_map19LoopDepth - 1;   /* (read as 32 bits, as the game's code does) */
    SlgRestartActorAnime(actor, 4);
    actor->state = 1;
    break;
  case 1:
    SlgSetAnimePos(anime, pos);
    SlgMoveAnime(anime->handle, pos);
    SlgSetAnimeHandleDepth(anime->handle, anime->depth);
    if (SlgIsAnimeFinished(anime) == 1) actor->state = 2;
    break;
  case 2:
    EventRemoveActors(0x55);
    break;
  }
}

/* (type 0x5A, Map19Event120) Plays its animation once in front of everything (depth -1098), then removes its type. */
void Map19PlayOnceFrontProc(SlgActor* actor, SlgPoint* pos)
{
  SlgAnime* anime;

  anime = actor->anime;
  switch (actor->state) {
  case 0:
    func_004CE3E0(actor);
    EventPlaceActor(actor);
    GetActorScreenOffset(pos, actor);
    SlgSetAnimeBank(anime, 0);
    SlgSetAnimeFlags(anime, 1);
    anime->field_1E = 0x2000;
    anime->depth = -1098;
    SlgRestartActorAnime(actor, 4);
    actor->state = 1;
  case 1:
    SlgSetAnimePos(anime, pos);
    SlgMoveAnime(anime->handle, pos);
    SlgSetAnimeHandleDepth(anime->handle, anime->depth);
    if (SlgIsAnimeFinished(anime) == 1) {
      EventRemoveActors(0x5a);
      actor->state = 2;
    }
    break;
  }
  return;
}

/* (type 0x5B, Map19Event120) Flies from where it is placed down to the left, 8 pixels left and 4 down a frame, in
   front of everything (depth -1098). */
void Map19FlyLeftProc(SlgActor* actor, SlgPoint* pos)
{
  SlgAnime* anime;

  anime = actor->anime;
  switch (actor->state) {
  case 0:
    func_004CE3E0(actor);
    EventPlaceActor(actor);
    GetActorScreenOffset(pos, actor);
    SlgSetAnimeBank(anime, 1);
    SlgSetAnimeFlags(anime, 0);
    anime->field_1E = 0x2000;
    anime->depth = -1098;
    SlgRestartActorAnime(actor, 4);
    actor->moveFrom[0] = actor->x;
    actor->moveFrom[1] = actor->y;
    anime->userFrames = 0;
    anime->userStartTime = anime->userNow;
    actor->state = 1;
  case 1:
    actor->x = actor->moveFrom[0] + anime->userFrames * -0x80000;
    actor->y = anime->userFrames * 0x40000 + actor->moveFrom[1];
    anime->depth = -1098;
    SlgSetAnimePos(anime, pos);
    SlgMoveAnime(anime->handle, pos);
    SlgSetAnimeHandleDepth(anime->handle, anime->depth);
    break;
  case 2:
    StopAnime(&anime->handle);
    break;
  }
  return;
}

/* (type 0x56) Plays its animation where it stands, just below Ogami's unit. */
void Map19BelowOgamiProc(SlgActor* actor, SlgPoint* pos)
{
  SlgAnime* anime;
  SlgActor* ogami;
  short depth;

  anime = actor->anime;
  switch (actor->state) {
  case 0:
    func_004CE3E0(actor);
    EventPlaceActor(actor);
    GetActorScreenOffset(pos, actor);
    SlgSetAnimeBank(anime, 0);
    SlgSetAnimeFlags(anime, 0);
    ogami = FindUnitActor(0, 0);
    depth = ogami->anime->depth - 1;
    anime->depth = depth;
    SlgRestartActorAnime(actor, 4);
    actor->state = 1;
  case 1:
    SlgSetAnimePos(anime, pos);
    SlgMoveAnime(anime->handle, pos);
    ogami = FindUnitActor(0, 0);
    depth = ogami->anime->depth - 1;
    anime->depth = depth;
    SlgSetAnimeHandleDepth(anime->handle, depth);
    break;
  }
  return;
}

/* (type 0x57, Map19Event121 and Map19Event130) Map19LeapProc's leap three times over, on the cues of g_map19LeapsCue
   (1: flies up and shrinks; 3: comes down at (576, 1048); 5: up again, pauses 30 frames, down at (632, 912),
   mirrored, fades out; 6: up again (7 awaited), and down at (1248, 728), opaque): it answers 2, 4, 6 and 8. */
void Map19LeapsProc(SlgActor* actor, SlgPoint* pos)
{
  SlgAnime* anime;
  int i;
  int speed;

  anime = actor->anime;
  switch (actor->state) {
  case 0:
    g_map19LeapsScaleX = 0x10000;
    g_map19LeapsScaleY = 0x10000;
    anime->wait = 0;
    SlgSetAnimeBank(anime, 0);
    anime->field_1E = 0x2000;
    anime->depth = -1;
    g_map19LeapsCue = 0;
    SlgRestartActorAnime(actor, 4);
    actor->state = 1;
  case 1:
    SlgMoveAnime(anime->handle, pos);
    SlgSetAnimeHandleDepth(anime->handle, anime->depth);
    if (g_map19LeapsCue == 1) {
      actor->state = 2;
      anime->userStartTime = anime->userNow;
      g_map19LeapsSpeedFrom = anime->wait;
      g_map19LeapsScaleFromX = g_map19LeapsScaleX;
      g_map19LeapsScaleFromY = g_map19LeapsScaleY;
    }
    return;
  case 2:
    i = 0;
    anime->wait = g_map19LeapsSpeedFrom;
    g_map19LeapsScaleX = g_map19LeapsScaleFromX;
    g_map19LeapsScaleY = g_map19LeapsScaleFromY;
    for (; i < anime->userFrames; i++) {
      anime->wait += 0x200;
      speed = anime->wait;
      g_map19LeapsScaleX -= speed << 1;
      g_map19LeapsScaleY += speed << 4;
      if (g_map19LeapsScaleX <= 0x2000) break;
    }
    pos->y += SlgFxMul(g_map19LeapsScaleY, -0x80000);
    SlgMoveAnime(anime->handle, pos);
    SlgScaleAnime(anime->handle, &g_map19LeapsScaleX);
    if (g_map19LeapsScaleX <= 0x2000) actor->state = 3;
    return;
  case 3:
    g_map19LeapsCue = 2;
    actor->state = 4;
    return;
  case 4:
    if (g_map19LeapsCue == 3) actor->state = 5;
    return;
  case 5:
    actor->x = 0x2400000;
    actor->y = 0x4180000;
    anime->depth = -1;
    actor->state = 6;
    anime->userStartTime = anime->userNow;
    g_map19LeapsSpeedFrom = anime->wait;
    g_map19LeapsScaleFromX = g_map19LeapsScaleX;
    g_map19LeapsScaleFromY = g_map19LeapsScaleY;
    return;
  case 6:
    i = 0;
    anime->wait = g_map19LeapsSpeedFrom;
    g_map19LeapsScaleX = g_map19LeapsScaleFromX;
    g_map19LeapsScaleY = g_map19LeapsScaleFromY;
    for (; i < anime->userFrames; i++) {
      speed = anime->wait;
      g_map19LeapsScaleX += speed * 2;
      g_map19LeapsScaleY -= speed << 4;
      anime->wait -= 0x200;
      if (g_map19LeapsScaleX >= 0x10000) break;
    }
    SlgMoveAnime(anime->handle, pos);
    SlgScaleAnime(anime->handle, &g_map19LeapsScaleX);
    SlgSetAnimeHandleDepth(anime->handle, anime->depth);
    if (g_map19LeapsScaleX >= 0x10000) {
      g_map19LeapsCue = 4;
      actor->state = 7;
    }
    return;
  case 7:
    SlgSetAnimeHandleDepth(anime->handle, anime->depth);
    SlgMoveAnime(anime->handle, pos);
    if (g_map19LeapsCue == 5) {
      actor->state = 8;
      anime->userStartTime = anime->userNow;
      g_map19LeapsSpeedFrom = anime->wait;
      g_map19LeapsScaleFromX = g_map19LeapsScaleX;
      g_map19LeapsScaleFromY = g_map19LeapsScaleY;
      return;
    }
    return;
  case 8:
    i = 0;
    anime->wait = g_map19LeapsSpeedFrom;
    g_map19LeapsScaleX = g_map19LeapsScaleFromX;
    g_map19LeapsScaleY = g_map19LeapsScaleFromY;
    for (; i < anime->userFrames; i++) {
      anime->wait += 0x200;
      speed = anime->wait;
      g_map19LeapsScaleX -= speed << 1;
      g_map19LeapsScaleY += speed << 4;
      if (g_map19LeapsScaleX <= 0x2000) break;
    }
    pos->y += SlgFxMul(g_map19LeapsScaleY, -0x80000);
    SlgMoveAnime(anime->handle, pos);
    SlgScaleAnime(anime->handle, &g_map19LeapsScaleX);
    SlgSetAnimeHandleDepth(anime->handle, anime->depth);
    if (g_map19LeapsScaleX <= 0x2000) actor->state = 9;
    return;
  case 9:
    actor->state = 10;
    return;
  case 10:
    g_map19PauseFrames = 0x1e;
    actor->state = 0xb;
    anime->userStartTime = anime->userNow;
    return;
  case 0xb:
    if (anime->userFrames >= g_map19PauseFrames) actor->state = 0xc;
    return;
  case 0xc:
    actor->x = 0x2780000;
    actor->y = 0x3900000;
    anime->depth = -1;
    actor->state = 0xd;
    anime->userStartTime = anime->userNow;
    g_map19LeapsSpeedFrom = anime->wait;
    g_map19LeapsScaleFromX = g_map19LeapsScaleX;
    g_map19LeapsScaleFromY = g_map19LeapsScaleY;
    return;
  case 0xd:
    i = 0;
    anime->wait = g_map19LeapsSpeedFrom;
    g_map19LeapsScaleX = g_map19LeapsScaleFromX;
    g_map19LeapsScaleY = g_map19LeapsScaleFromY;
    for (; i < anime->userFrames; i++) {
      speed = anime->wait;
      g_map19LeapsScaleX += speed * 2;
      g_map19LeapsScaleY -= speed << 4;
      anime->wait -= 0x200;
      if (g_map19LeapsScaleX >= 0x10000) break;
    }
    SlgMoveAnime(anime->handle, pos);
    SlgScaleAnime(anime->handle, &g_map19LeapsScaleX);
    SlgSetAnimeHandleDepth(anime->handle, anime->depth);
    if (g_map19LeapsScaleX >= 0x10000) actor->state = 0xe;
    return;
  case 0xe:
    anime->field_1E = 0x6000;
    SlgSetAnimeHandleDepth(anime->handle, anime->depth);
    SlgMoveAnime(anime->handle, pos);
    actor->state = 0xf;
    return;
  case 0xf:
    SlgSetAnimeHandleDepth(anime->handle, anime->depth);
    SlgMoveAnime(anime->handle, pos);
    actor->state = 0x10;
    return;
  case 0x10:
    if (EventFadeBlendedActors(0, 0x1f, 1) == 0) {
      SlgSetAnimeHandleDepth(anime->handle, anime->depth);
      SlgMoveAnime(anime->handle, pos);
      return;
    }
    actor->state = 0x11;
    return;
  case 0x11:
    g_map19LeapsCue = 6;
    func_004CFA00();
    anime->wait = 0;
    actor->state = 0x12;
    anime->userStartTime = anime->userNow;
    g_map19LeapsSpeedFrom = anime->wait;
    g_map19LeapsScaleFromX = g_map19LeapsScaleX;
    g_map19LeapsScaleFromY = g_map19LeapsScaleY;
    return;
  case 0x12:
    i = 0;
    anime->wait = g_map19LeapsSpeedFrom;
    g_map19LeapsScaleX = g_map19LeapsScaleFromX;
    g_map19LeapsScaleY = g_map19LeapsScaleFromY;
    for (; i < anime->userFrames; i++) {
      anime->wait += 0x200;
      speed = anime->wait;
      g_map19LeapsScaleX -= speed << 1;
      g_map19LeapsScaleY += speed << 4;
      if (g_map19LeapsScaleX <= 0x2000) break;
    }
    pos->y += SlgFxMul(g_map19LeapsScaleY, -0x80000);
    if (g_map19LeapsScaleX <= 0x2000) actor->state = 0x13;
    return;
  case 0x13:
    if (g_map19LeapsCue == 7) actor->state = 0x14;
    return;
  case 0x14:
    actor->x = 0x4e00000;
    actor->y = 0x2d80000;
    anime->field_1E = 0x2000;
    anime->depth = -1;
    SlgSetAnimeAlpha(anime, 0x100);
    actor->state = 0x15;
    anime->userStartTime = anime->userNow;
    g_map19LeapsSpeedFrom = anime->wait;
    g_map19LeapsScaleFromX = g_map19LeapsScaleX;
    g_map19LeapsScaleFromY = g_map19LeapsScaleY;
    return;
  case 0x15:
    i = 0;
    anime->wait = g_map19LeapsSpeedFrom;
    g_map19LeapsScaleX = g_map19LeapsScaleFromX;
    g_map19LeapsScaleY = g_map19LeapsScaleFromY;
    for (; i < anime->userFrames; i++) {
      speed = anime->wait;
      g_map19LeapsScaleX += speed * 2;
      g_map19LeapsScaleY -= speed << 4;
      anime->wait -= 0x200;
      if (g_map19LeapsScaleX >= 0x10000) break;
    }
    SlgMoveAnime(anime->handle, pos);
    SlgScaleAnime(anime->handle, &g_map19LeapsScaleX);
    SlgSetAnimeHandleDepth(anime->handle, anime->depth);
    if (g_map19LeapsScaleX >= 0x10000) {
      g_map19LeapsScaleX = 0x10000;
      g_map19LeapsScaleY = 0x10000;
      g_map19LeapsCue = 8;
      actor->state = 0x16;
    }
    return;
  case 0x16:
    SlgMoveAnime(anime->handle, pos);
    SlgSetAnimeHandleDepth(anime->handle, anime->depth);
    return;
  }
}

/* (types 0x5C-0x62: character 0-6, Map19Event140) An effect on the character's unit: placed just above it, then
   kept just below it while its animation plays once; then it removes its type. */
void Map19UnitEffectProc(SlgActor* actor, SlgPoint* pos)
{
  SlgAnime* anime = actor->anime;
  SlgActor* unit;
  switch (actor->state) {
  case 0:
    EventPlaceActor(actor);
    SlgSetAnimeBank(anime, 0);
    SlgSetAnimeFlags(anime, 1);
    unit = FindUnitActor(0, actor->character);
    actor->x = unit->x;
    actor->y = unit->y;
    unit = FindUnitActor(0, actor->character);
    anime->depth = unit->anime->depth + 1;
    func_004CE3E0(actor);
    GetActorScreenOffset(pos, actor);
    SlgRestartActorAnime(actor, 4);
    actor->state = 1;
  case 1:
    SlgMoveAnime(anime->handle, pos);
    unit = FindUnitActor(0, actor->character);
    short depth = unit->anime->depth - 1;
    anime->depth = depth;
    SlgSetAnimeHandleDepth(anime->handle, depth);
    if (SlgIsAnimeFinished(anime) == 1) {
      EventRemoveActors(actor->unitType);
      actor->state = 2;
    }
    break;
  }
}

/* ---- The fix tasks of g_map19FixTasks (two procs alike): their animation played once, then a pause as long as it
   played, again and again. */
void Map19FixAnimeTask(SlgTask* task)
{
  FixData* fix;
  SlgPoint pos;
  if (UpdateFixShown(task) == 0) return;
  fix = GetFixData(task);
  switch (task->state) {
  case 1:
    UpdateFixSprite(fix);
    GetFixScreenOffset(&pos, fix);
    if (SlgIsAnimeFinished(fix->sprite) == 1) {
      task->state = 2;
      StopAnime(&fix->sprite->handle);
      task->field_10 = task->frames;   /* (the pause: as long as it played) */
      task->startTime = task->now;
      return;
    }
    SlgSetAnimePos(fix->sprite, &pos);
    SlgMoveAnime(fix->sprite->handle, &pos);
    return;
  case 0:
    fix->sprite->timer &= 0x7f;
    task->field_10 = 0;
    fix->sprite->flags = 1;
    SlgPlayAnime(fix->sprites, fix->sprite->bank, fix->sprite, 4);
    task->state = 1;
    task->startTime = task->now;
    return;
  case 2:
    if (task->field_10 > task->frames) return;
    task->state = 0;
    return;
  }
}

void Map19FixAnimeTask2(SlgTask* task)
{
  FixData* fix;
  SlgPoint pos;
  if (UpdateFixShown(task) == 0) return;
  fix = GetFixData(task);
  switch (task->state) {
  case 1:
    UpdateFixSprite(fix);
    GetFixScreenOffset(&pos, fix);
    if (SlgIsAnimeFinished(fix->sprite) == 1) {
      task->state = 2;
      StopAnime(&fix->sprite->handle);
      task->field_10 = task->frames;
      task->startTime = task->now;
      return;
    }
    SlgSetAnimePos(fix->sprite, &pos);
    SlgMoveAnime(fix->sprite->handle, &pos);
    return;
  case 0:
    fix->sprite->timer &= 0x7f;
    task->field_10 = 0;
    fix->sprite->flags = 1;
    SlgPlayAnime(fix->sprites, fix->sprite->bank, fix->sprite, 4);
    task->state = 1;
    task->startTime = task->now;
    return;
  case 2:
    if (task->field_10 > task->frames) return;
    task->state = 0;
    return;
  }
}

/* ---- The events ---- */
unsigned short Map19GetCharacter();
void Map19PlaceUnit(int side, short unit, short x, short y, int facing);
void func_004F38F0(int unused);
int Map19EnemyAttacksOgami(int scale);
void Map19ReplaceUnit(int character, short offset);
void Map19DestroyActorsOfType(unsigned short type);
void func_004F56F0(void);
short SlgGetMacroVar(int var);   /* the game's variables ("FAD(73)": SlgGetMacroVar(0x49)) */
int SlgSetMacroVar(int var, int value);
int SlgSetEventFlag(int flag);
int SlgClearEventFlag(int flag);
int SlgIsUnitTypeOut(int type);   /* 1 once no actor of the type is left in play */
int SlgIsCharacterOut(int side, int unit);
void SlgSnapToCellHeight(MapPoint* out, int x, int y);
int func_004CE9E0(int type);
int func_004CE9F0(int);
int func_004CF320();
int EventLips(int message, int frames);   /* a choice of the player's (its answer in D_00AF2584) */
int func_004CF4B0(SlgActor* actor);
int func_004CF4F0(int side, int unit);
int func_004CF9F0(int);
int EventPlaceUnits(int type);
int EventAddTrust(short unit, char delta);
int EventPlayMovieFullScreen(int a, int b);
int EventFadeInBg(int number, int frames, int percent);
int EventFadeOutBg(int frames, int percent);
int SlgFadeToBlack(int);
int SlgFadeFromBlack(int);
int SlgFadeToWhite(int);
int SlgFadeFromWhite(int);
int SlgIsFadeDone();   /* 1 once the fade (SlgFadeToBlack, SlgFadeFromBlack ...) is over */
int SlgFree(int);
int SlgStopSounds();
int SlgIsSeStopped();
int SlgPlaySe400(int n);
int func_0047A310();
int func_0047AC10();
void SlgEventDone();
void SlgStartGameWin();
int SlgChangeStage(int stage);
int SlgDeleteDeadActors();
int SlgSetActorsFlag8();
int SlgHideActors();
int SlgTurnActor(SlgActor* actor, int facing);
int SlgSetActorState(SlgActor* actor, int state);
int SlgTakeActorOffCell(SlgActor* actor);
int SlgPutActorOnCell(SlgActor* actor);
int EventDeleteUnit(int side, int unit);
int SlgNewActor(SlgPlacement* placement, unsigned char index);
int SlgPlaceActor(SlgActor* actor, SlgPlacement* placement);

/* EVS19110.BIN: the battle's start. Only the character chosen (Map19GetCharacter) stays with Ogami; a leap (types
   0x50-0x52, SEBE09.ALL's sounds) brings the enemy (event actor 0x1F); Ogami walks forward and three choices follow,
   each with an enemy attack (Map19EnemyAttacksOgami: Ogami's hp down to 0.8, 0.6, 0.4 then 0.1 of its maximum); then the
   picture 0xDA, EVS19112.BIN: the music stops, the chosen character's unit is swapped for its type + 0x69, and the
   last lines. */
void Map19Event110(void) {
  int EventMessage(short, short);   /* (the lists' messages read as signed: event.h's unsigned short changes the loads) */
  int EventWalkUnit(EventWalk* walk, int side, int unit, short x, short y, int speed);   /* (x, y passed as 16 bits) */
  MapPoint pt;
  short n;
  switch(g_eventStep) {
  case 0:
    EventPlaceUnits(0x1f);
    func_004CF4B0(FindEventActor(0x1f));
    ClearEventActorFlags(0x1f,0x80);
    g_eventStep=1;
    return;
  case 1:
    SlgFadeFromBlack(0x40);
    func_004CE9F0(0x4f100);
    *(short*)&g_map19Character=Map19GetCharacter();
    for(n=1;n<=6;n++) {
      if((g_map19Character&0xffff)!=n) {
        EventDeleteActor(FindUnitActor(0,n));
        SlgSetEventFlag(n+0x1f3);
      }
    }
    SlgDeleteDeadActors();
    g_map19Event110Ogami=FindUnitActor(0,0);
    g_map19Event110Partner=FindUnitActor(0,*(unsigned short*)&g_map19Character);
    g_map19Event110Walk=NewEventWalk();
    EventAddActors(0x50);
    D_00AF2390=1;
    EventLoadAll("SEBE09.ALL");
    g_eventStep=2;
    return;
  case 2:
    if(EventLoadBin("EVS19110.BIN",0x60c0000)==1) { g_eventStep=3; return; }
    break;
  case 3:
    if(SlgIsFadeDone()!=0) { g_eventStep=4; return; }
    break;
  case 4:
    func_004CF9F0(5);
    EventAddActors(0x51);
    g_eventStep=5;
  case 5:
    func_004F38F0(5);
    if(EventFadeBlendedActors(0x1f,0,3)==1) { g_map19TurnCue=1; g_eventStep=6; return; }
    break;
  case 6:
    if(EventLoadAll("SEBE09.ALL")==1) { SlgPlaySe(0x117); g_map19LeapGo=1; g_eventStep=7; return; }
    break;
  case 7:
    if(g_map19LeapDone==1) { SlgPlaySe(0x118); g_eventStep=8; return; }
    break;
  case 8:
    EventAddActors(0x52);
    func_004CE9E0(0x52);
    SlgPlaySe(0x119);
    g_eventStep=9;
    return;
  case 9:
    if(g_map19PlayOnceDone==1) {
      EventRemoveActors(0x50);
      EventRemoveActors(0x52);
      EventRemoveActors(0x51);
      SetEventActorFlags(0x1f,0x80);
      g_eventStep=0xa;
      return;
    }
    break;
  case 10:
    g_eventStep=0xb;
    return;
  case 11:
    if(EventWait(0xf)==1) { g_eventStep=0xc; return; }
    break;
  case 12:
    if(EventMessages(D_00520880)==1) { g_eventStep=0xd; return; }
    break;
  case 13:
    SlgSnapToCellHeight(&pt,0x210,0x440);
    if(EventWalkUnit(g_map19Event110Walk,0,0,pt.x,pt.y,1)==1) { g_eventStep=0xe; return; }
    break;
  case 14:
    if(func_004CF320()==1) { g_eventStep=0xf; return; }
    break;
  case 15:
    if(EventLips(0x2724,0x12c)==1) { g_eventStep=g_map19Event110Choice1Steps[D_00AF2584]; return; }
    break;
  case 16:
    g_eventStep=(SlgGetMacroVar(0x54)!=0)+0x11;
    return;
  case 17:
    if(EventMessages(D_00520888)==1) { g_eventStep=0x15; return; }
    break;
  case 18:
    if(EventMessages(D_00520894)==1) { g_eventStep=0x15; return; }
    break;
  case 19:
    if(EventMessages(D_005208A0)==1) { g_eventStep=0x15; return; }
    break;
  case 20:
    if(EventMessages(D_005208B0)==1) { g_eventStep=0x15; return; }
    break;
  case 21:
    if(Map19EnemyAttacksOgami(0xcccc)==1) { g_eventStep=0x16; return; }
    break;
  case 22:
    g_eventStep=0x17;
    return;
  case 23:
    if(EventMessages(D_005208BC)==1) { g_eventStep=0x18; return; }
    break;
  case 24:
    if(EventMessage(D_005208C4[(g_map19Character&0xffff)*2],D_005208C4[(g_map19Character&0xffff)*2+1])==1) { g_eventStep=0x19; return; }
    break;
  case 25:
    if(EventMessages(D_005208E4)==1) { g_eventStep=0x1a; return; }
    break;
  case 26:
    if(func_004CF320()==1) { g_eventStep=0x1b; return; }
    break;
  case 27:
    if(EventLips(0x27d8,0x12c)==1) { g_eventStep=g_map19Event110Choice2Steps[D_00AF2584]; return; }
    break;
  case 28:
    if(EventMessages(D_005208F0)==1) { g_eventStep=0x1f; return; }
    break;
  case 29:
    if(EventMessages(D_005208FC)==1) { g_eventStep=0x1f; return; }
    break;
  case 30:
    if(EventMessages(D_00520914)==1) { g_eventStep=0x1f; return; }
    break;
  case 31:
    if(Map19EnemyAttacksOgami(0x9999)==1) { g_eventStep=0x20; return; }
    break;
  case 32:
    g_eventStep=0x21;
    return;
  case 33:
    if(EventMessages(D_00520920)==1) { g_eventStep=0x22; return; }
    break;
  case 34:
    if(EventMessage(D_00520928[(g_map19Character&0xffff)*2],D_00520928[(g_map19Character&0xffff)*2+1])==1) { g_eventStep=0x23; return; }
    break;
  case 35:
    if(func_004CF320()==1) { g_eventStep=0x24; return; }
    break;
  case 36:
    if(EventLips(0x2882,0x12c)==1) { g_eventStep=g_map19Event110Choice3Steps[D_00AF2584]; return; }
    break;
  case 37:
    if(EventMessages(D_00520948)==1) { g_eventStep=0x28; return; }
    break;
  case 38:
    if(EventMessages(D_00520954)==1) { g_eventStep=0x28; return; }
    break;
  case 39:
    if(EventMessages(D_00520964)==1) { g_eventStep=0x28; return; }
    break;
  case 40:
    if(Map19EnemyAttacksOgami(0x6666)==1) { g_eventStep=0x29; return; }
    break;
  case 41:
    g_eventStep=0x2a;
    return;
  case 42:
    if(EventMessages(D_00520970)==1) { g_eventStep=0x2b; return; }
    break;
  case 43:
    if(EventMessages(D_00520978)==1) { g_eventStep=0x2c; return; }
    break;
  case 44:
    if(Map19EnemyAttacksOgami(0x1999)==1) { g_eventStep=0x2d; return; }
    break;
  case 45:
    g_eventStep=0x2e;
    return;
  case 46:
    if(EventWait(0x3c)==1) { g_eventStep=0x2f; return; }
    break;
  case 47:
    if(EventMessage(D_00520990[(g_map19Character&0xffff)*2],D_00520990[(g_map19Character&0xffff)*2+1])==1) { g_eventStep=0x30; return; }
    break;
  case 48:
    if(EventMessages(D_00520988)==1) { g_eventStep=0x31; return; }
    break;
  case 49:
    if(EventScrollTo(0x5700000,0xc00000,0x100000)==1) { g_eventStep=0x32; return; }
    break;
  case 50:
    g_eventStep=0x33;
  case 51:
    if(EventFadeInBg(0xda,0x1f,100)!=0) { g_eventStep=0x34; return; }
    break;
  case 52:
    if(EventMessages(D_005209B0)==1) { D_00B0DEDC=0; g_eventStep=0x35; return; }
    break;
  case 53:
    if(EventFadeOutBg(0x1f,100)!=0) { g_eventStep=0x36; return; }
    break;
  case 54:
    g_eventStep=0x37;
    return;
  case 55:
    if(EventScrollTo(0xc00000,0x3180000,0x100000)==1) { g_eventStep=0x38; return; }
    break;
  case 56:
    if(EventMessages(D_005209BC)==1) { g_eventStep=0x39; return; }
    break;
  case 57:
    SlgFadeToWhite(0x80);
    g_slgFlags|=0x40;
    D_00AF2394=1;
    EventStopMusic();
    func_0047A310();
    g_eventStep=0x3a;
    return;
  case 58:
    func_004CF4F0(2,0x10);
    g_eventStep=0x3b;
    return;
  case 59:
    g_eventStep=0x3c;
    return;
  case 60:
    if(Map19EnemyAttacksOgami(0x10000)==1) { func_004CE9F0(0x4f100); g_eventStep=0x3d; return; }
    break;
  case 61:
    if(EventLoadBin("EVS19112.BIN",0x60c0000)==1) { g_eventStep=0x3e; return; }
    break;
  case 62:
    Map19PlaceUnit(0,0,0x1e0,0x458,0);
    g_map19Event110Ogami->unit.hp=g_map19Event110Ogami->unit.maxHp;
    Map19PlaceUnit(0,*(unsigned short*)&g_map19Character,0,0,0);
    ClearEventActorFlags(g_map19Character+7,0x1180);
    EventDeleteActor(FindUnitActor(0,*(unsigned short*)&g_map19Character));
    SlgSetEventFlag((g_map19Character&0xffff)+0x1f3);
    EventAddActors(g_map19Character+0x69);
    g_eventStep=0x3f;
    return;
  case 63:
    SlgFadeFromWhite(0x80);
    g_slgFlags&=0xffbf;
    SlgPlaySe(0x36);
    SlgPlayBgm(0x1a);
    g_eventStep=0x40;
    return;
  case 64:
    if(SlgIsFadeDone()!=0) { g_eventStep=0x41; return; }
    break;
  case 65:
    if(EventMessages(D_005209C8)==1) { g_eventStep=0x42; return; }
    break;
  case 66:
    if(EventMessage(D_005209D0[(g_map19Character&0xffff)*2],D_005209D0[(g_map19Character&0xffff)*2+1])==1) { g_eventStep=0x43; return; }
    break;
  case 67:
    if(EventMessage(D_005209F0[(g_map19Character&0xffff)*2],D_005209F0[(g_map19Character&0xffff)*2+1])==1) { g_eventStep=0x44; return; }
    break;
  case 68:
    if(EventMessages(D_00520A10)==1) { g_eventStep=0x45; return; }
    break;
  case 69:
    if(EventWait(0x78)==1) { g_eventStep=0x46; return; }
    break;
  case 70:
    EventAddActors(0x56);
    D_00B0DDC8=SlgPlaySe400(4);
    g_eventStep=0x47;
    return;
  case 71:
    D_00B0DEE8=SlgIsSeStopped();
    if(D_00B0DDC8==0||D_00B0DEE8==1) { g_eventStep=0x48; return; }
    break;
  case 72:
    if(EventMessages(D_00520A1C)==1) { g_eventStep=0x49; return; }
    break;
  case 73:
    if(EventMessage(D_00520A3C[(g_map19Character&0xffff)*2],D_00520A3C[(g_map19Character&0xffff)*2+1])==1) { g_eventStep=0x4a; return; }
    break;
  case 74:
    if(EventMessage(D_00520A5C[(g_map19Character&0xffff)*2],D_00520A5C[(g_map19Character&0xffff)*2+1])==1) { g_eventStep=0x4b; return; }
    break;
  case 75:
    SlgFadeToBlack(0x40);
    g_eventStep=0x4c;
    return;
  case 76:
    if(SlgIsFadeDone()!=0) { g_eventStep=0x4d; return; }
    break;
  case 77:
    EventRemoveActors(g_map19Character+0x69);
    EventRemoveActors(0x56);
    g_eventStep=0x4e;
    return;
  case 78:
    SlgFadeFromBlack(0x40);
    SlgPlayBgm(0x11);
    g_eventStep=0x4f;
    return;
  case 79:
    if(SlgIsFadeDone()!=0) { g_eventStep=0x50; return; }
    break;
  case 80:
    DeleteEventWalk(g_map19Event110Walk);
    D_00AF2394=0;
    D_00AF2390=0;
    SlgFree(D_00B0DDF0);
    g_slgState.orderPlace=g_slgOrderCount;
    SlgEventDone();
    break;
  }
}

/* The game's variable 0x53 (1-6) through g_map19Characters, 1 if out of range: the character chosen (as Map15GetCharacter). */
unsigned short Map19GetCharacter() {
 unsigned short v=SlgGetMacroVar(0x53);
 unsigned short r;
 if(v>=1 && v<=6) r = g_map19Characters[v];
 else r = 1;
 return r;
}

/* Moves a unit (side, unit) to x, y (pixels, rounded by SlgSnapToCellHeight), turned to facing, at rest (state 0). */
void Map19PlaceUnit(int side, short unit, short x, short y, int facing)
{
  SlgActor* actor = FindUnitActor(side, unit);
  if (actor) {
    SlgTakeActorOffCell(actor);
    SlgTurnActor(actor, facing);
    SlgSetActorState(actor, 0);
    MapPoint pt;
    SlgSnapToCellHeight(&pt, x, y);
    actor->x = pt.x << 16;
    actor->y = pt.y << 16;
    EventPlaceActor(actor);
    SlgPutActorOnCell(actor);
  }
}

void func_004F38F0(int unused) {
}

/* A scripted attack: the enemy (side 2, unit 16) attacks Ogami's unit (its state 5, Ogami's 9; the music stopped
   first unless scale is 1.0); then Ogami's hp is its maximum times scale (16.16). 1 once done. */
int Map19EnemyAttacksOgami(int scale)
{
  switch (g_map19AttackStep) {
  case 0:
    if (scale != 65536) func_0047A310();
    g_map19AttackStep = 1;
    break;
  case 1:
    if (func_004CF4F0(2, 16) == 1) {
      g_map19Attacker = FindUnitActor(2, 16);
      g_map19AttackTarget = FindUnitActor(0, 0);
      g_map19Attacker->unit.attackKind = ATTACK_NORMAL;
      g_map19Attacker->unit.targetIndex = g_map19AttackTarget->index;
      g_map19Attacker->unit.field_25 = 0;
      g_map19AttackTarget->flags |= 1;
      SlgSetActorsFlag8();
      SlgSetActorState(g_map19Attacker, 5);
      SlgSetActorState(g_map19AttackTarget, 9);
      g_map19AttackStep = 2;
      return 0;
    }
    break;
  case 2:
    if (g_map19Attacker->state == 0 || g_map19Attacker->state == 8) {
      func_0047AC10();
      g_map19AttackTarget->flags &= ~1;
      g_map19AttackTarget->unit.hp = (g_map19AttackTarget->unit.maxHp * scale) >> 16;
      g_map19AttackStep = 3;
      return 0;
    }
    break;
  case 3:
    g_map19AttackStep = 0;
    return 1;
  }
  return 0;
}

/* EVS19115: the view on the enemy (event actor 0x1F), and two lines. */
void Map19Event115(void)
{
  SlgActor* e;
  switch (g_eventStep) {
  case 0:
    g_eventStep = 1;
    return;
  case 1:
    e = FindEventActor(0x1f);
    if (EventScrollTo(e->x - 0x1400000, e->y - 0xf00000, 0x100000) == 1) { g_eventStep = 2; return; }
    break;
  case 2:
    if (EventWait(0x1e) == 1) { g_eventStep = 3; return; }
    break;
  case 3:
    if (EventMessages(D_00520A7C) == 1) { g_eventStep = 4; return; }
    break;
  case 4:
    SlgEventDone();
    return;
  }
}

/* EVS19120.BIN: the chosen character's unit is swapped for its type + 7 (Map19ReplaceUnit), the enemy (side 2, unit
   16) and the two units placed; Ogami walks up and attacks the enemy, which is destroyed (flag 0xC5); by the choice
   (g_map19Event120ChoiceSteps) the lines with KAMUI.SE's attack (types 0x5A, 0x5B: the enemy hit again and destroyed) or not; then
   each character's lines (0x2C + the character). */
void Map19Event120(void){
  int EventMessage(short,short);   /* (the lists' messages read as signed: event.h's unsigned short changes the loads) */
  void Map19ReplaceUnit(short character, short offset);   /* (the character passed as 16 bits, as the game's code does) */
  int EventWalkUnit(EventWalk* walk, int side, int unit, short x, short y, int speed);   /* (x, y passed as 16 bits) */
  MapPoint pt;
  SlgActor* t;
  switch(g_eventStep){
  case 0:
    EventPlaceUnits(0x20);
    ClearEventActorFlags(0x20,0x80);
    g_eventStep=1;
    return;
  case 1:
    *(short*)&g_map19Character=Map19GetCharacter();
    D_00AF2390=1;
    g_map19Event120Walk=NewEventWalk();
    SlgFadeToBlack(0x40);
    EventFadeOutMusic();
    g_eventStep=2;
    return;
  case 2:
    if(SlgIsFadeDone()==0)break;
    if(func_004CF4F0(0,0)==0)break;
    Map19ReplaceUnit(*(short*)&g_map19Character,7);
    switch(g_map19Character&0xffff){
    case 1:SlgClearEventFlag(0x1f4);break;
    case 2:SlgClearEventFlag(0x1f5);break;
    case 3:SlgClearEventFlag(0x1f6);break;
    case 4:SlgClearEventFlag(0x1f7);break;
    case 5:SlgClearEventFlag(0x1f9);break;
    case 6:SlgClearEventFlag(0x1f8);break;
    }
g_eventStep=3;
return;
case 3:
if(EventScrollTo(0xc00000,0x3180000,0x200000)==1){g_eventStep=4;return;}
break;
case 4:
g_map19Event120Ogami=FindUnitActor(0,0);
g_map19Event120Partner=FindUnitActor(0,*(short*)&g_map19Character);
Map19PlaceUnit(2,0x10,0x1b8,0x410,1);
Map19PlaceUnit(0,0,0x1b8,0x470,0);
Map19PlaceUnit(0,*(short*)&g_map19Character,0x188,0x458,0);
SetEventActorFlags(g_map19Character+7,0x3580);
EventAddActors(0x57);
SlgFadeFromBlack(0x40);
g_eventStep=5;
return;
case 5:
if(SlgIsFadeDone()!=0){g_eventStep=6;return;}
break;
case 6:
if(EventMessage(D_00520A88[(g_map19Character&0xffff)*2],D_00520A88[(g_map19Character&0xffff)*2+1])==1){g_eventStep=7;return;}
break;
case 7:
if(EventMessages(D_00520AA8)==1){g_eventStep=8;return;}
break;
case 8:
if(EventMessage(D_00520AB4[(g_map19Character&0xffff)*2],D_00520AB4[(g_map19Character&0xffff)*2+1])==1){g_eventStep=9;return;}
break;
case 9:
if(func_004CF320()==1){g_eventStep=0xa;return;}
break;
case 10:
if(EventLips(0x2f3a,600)==1){
g_eventStep=g_map19Event120ChoiceSteps[D_00AF2584];
return;}
break;
case 0xb:
g_eventStep=0xc;
return;
case 0xc:
SlgSnapToCellHeight(&pt,0x1e8,0x428);
if(EventWalkUnit(g_map19Event120Walk,0,0,pt.x,pt.y,0)==1){g_eventStep=0xd;return;}
break;
case 0xd:
if(func_004CF4F0(0,0)==1){
g_map19Event120Attacker=FindUnitActor(0,0);
g_map19Event120Target=FindUnitActor(2,0x10);
g_map19Event120Attacker->unit.attackKind=ATTACK_NORMAL;
g_map19Event120Attacker->unit.targetIndex=g_map19Event120Target->index;
g_map19Event120Attacker->unit.field_25=0;
g_map19Event120Target->flags|=1;
SlgSetActorsFlag8();
SlgSetActorState(g_map19Event120Attacker,5);
SlgSetActorState(g_map19Event120Target,9);
g_eventStep=0xe;
return;}
break;
case 0xe:
if(g_map19Event120Attacker->state==0||g_map19Event120Attacker->state==8){
func_0047AC10();
g_map19Event120Target->flags&=~1;
g_eventStep=0xf;
return;}
break;
case 0xf:
if(g_map19Event120Target->step!=0xff)SlgSetActorState(g_map19Event120Target,0xf);
SlgSetEventFlag(0xc5);
g_eventStep=0x10;
return;
case 0x10:
if(SlgIsUnitTypeOut(0x1f)==1){
t=FindUnitActor(2,0x10);
if(t){EventDeleteActor(t);SlgDeleteDeadActors();}
g_eventStep=0x11;
return;}
break;
case 0x11:
if(EventMessages(D_00520AD4)==1){SlgPlayBgm(0x11);g_eventStep=0x12;return;}
break;
case 0x12:
if(EventScrollTo(0x32c0000,0x1e00000,0x100000)==1){
SlgTurnActor(g_map19Event120Ogami,0);
SlgSetActorState(g_map19Event120Ogami,0);
g_eventStep=0x13;
return;}
break;
case 0x13:
if(EventMessages(D_00520AE0)==1){g_eventStep=0x14;return;}
break;
case 0x14:
if(EventScrollTo(0xc00000,0x3180000,0x100000)==1){g_eventStep=0x2c;return;}
break;
case 0x15:
SlgPlayBgm(0x1a);
g_eventStep=0x16;
return;
case 0x16:
if(EventMessages(D_00520AF0)==1){g_eventStep=0x17;return;}
break;
case 0x17:
if(EventMessage(D_00520AF8[(g_map19Character&0xffff)*2],D_00520AF8[(g_map19Character&0xffff)*2+1])==1){g_eventStep=0x18;return;}
break;
case 0x18:
EventAddTrust(*(short*)&g_map19Character,5);
g_eventStep=0x19;
return;
case 0x19:
if(EventMessages(D_00520B18)==1){func_004CE9F0(0x4f100);g_eventStep=0x1a;return;}
break;
case 0x1a:
if(EventLoadBin("EVS19120.BIN",0x60c0000)==1){SlgPlayBgm(0x11);g_eventStep=0x1b;return;}
break;
case 0x1b:
if(EventMessages(D_00520B2C)==1){g_eventStep=0x1c;return;}
break;
case 0x1c:
if(EventScrollTo(0x32c0000,0x1e00000,0x100000)==1){g_eventStep=0x1d;return;}
break;
case 0x1d:
if(EventMessages(D_00520B34)==1){g_eventStep=0x1e;return;}
break;
case 0x1e:
if(EventLoadAll("KAMUI.SE")==1){EventAddActors(0x5a);SlgPlaySe(0x90);g_eventStep=0x1f;return;}
break;
case 0x1f:
if(EventWait(10)==1){EventAddActors(0x5b);g_eventStep=0x20;return;}
break;
case 0x20:
EventScrollTo(0xc00000,0x3180000,0x80000);
if(EventWait(0x14)==1){g_eventStep=0x21;return;}
break;
case 0x21:
EventScrollTo(0xc00000,0x3180000,0x80000);
SlgFadeToWhite(0x40);
g_slgFlags|=0x40;
g_eventStep=0x22;
return;
case 0x22:
EventScrollTo(0xc00000,0x3180000,0x80000);
if(EventMessageNoWait(0xf,0x2fd0)){g_eventStep=0x23;return;}
break;
case 0x23:
EventScrollTo(0xc00000,0x3180000,0x80000);
if(SlgIsFadeDone()!=0){EventStopMusic();g_eventStep=0x24;return;}
break;
case 0x24:
SlgPlaySe(0x92);
Map19PlaceUnit(2,0x10,0x218,0x440,0);
g_eventStep=0x25;
return;
case 0x25:
if(EventScrollTo(0xc00000,0x3180000,0x100000)==1){
t=FindUnitActor(2,0x10);
SlgSetActorState(t,0xf);
EventRemoveActors(0x5b);
SlgFadeFromWhite(0x80);
g_slgFlags&=0xffbf;
g_eventStep=0x26;
return;}
break;
case 0x26:
if(SlgIsFadeDone()!=0){SlgPlayBgm(0x13);g_eventStep=0x27;return;}
break;
case 0x27:
if(EventWait(0x78)==1){g_eventStep=0x28;return;}
break;
case 0x28:
if(EventMessages(D_00520B44)==1){g_eventStep=0x29;return;}
break;
case 0x29:
if(EventWait(0x78)==1){SlgSetEventFlag(0xc5);g_eventStep=0x2a;return;}
break;
case 0x2a:
if(SlgIsUnitTypeOut(0x1f)==1){
t=FindUnitActor(2,0x10);
if(t){EventDeleteActor(t);SlgDeleteDeadActors();}
g_eventStep=0x2b;
return;}
break;
case 0x2b:
if(EventMessages(D_00520B50)==1){SlgPlayBgm(0x11);g_eventStep=0x2c;return;}
break;
case 0x2c:
if(EventWait(0x3c)==1){g_eventStep+=(g_map19Character&0xffff);return;}
break;
case 0x2d:
if(EventMessages(D_00520B68)==1){g_eventStep=0x33;return;}
break;
case 0x2e:
if(EventMessages(D_00520B74)==1){g_eventStep=0x33;return;}
break;
case 0x2f:
if(EventMessages(D_00520B80)==1){g_eventStep=0x33;return;}
break;
case 0x30:
if(EventMessages(D_00520B8C)==1){g_eventStep=0x33;return;}
break;
case 0x31:
if(EventMessages(D_00520B98)==1){g_eventStep=0x33;return;}
break;
case 0x32:
if(EventMessages(D_00520BA4)==1){g_eventStep=0x33;return;}
break;
case 0x33:
if(EventScrollTo(0x32c0000,0x1e00000,0x100000)==1){g_eventStep=0x34;return;}
break;
case 0x34:
if(EventMessages(D_00520BB0)==1){g_eventStep=0x47;return;}
break;
case 0x47:
SlgPlayBgm(0x11);
DeleteEventWalk(g_map19Event120Walk);
D_00AF2390=0;
g_slgScrollHold=1;
g_slgState.orderPlace=g_slgOrderCount;
SlgEventDone();
}
}

/* The character's unit (side 0) swapped for the map's placements of the unit type character + offset, if the
   character's unit is still in play (SlgIsCharacterOut answers 1 then: unclear). */
void Map19ReplaceUnit(int character, short offset)
{
  if (SlgIsCharacterOut(0, (short)character) == 1) {
    EventDeleteUnit(0, character);
    unsigned short type = (short)character + offset;
    unsigned char i = 0;
    SlgMapData* map = g_slgState.mapData;
    if (map->numUnits > 0) {
      do {
        if (type == map->unitTable[map->units[i].unitEntry].unitType) {
          int n = SlgNewActor(&map->units[i], i);
          SlgPlaceActor(&g_slgState.actors[n], &g_slgState.mapData->units[i]);
          map = g_slgState.mapData;
        }
        ++i;
      } while (i < map->numUnits);
    }
  }
}

/* EVS19121.BIN: the enemy's arrival: Map19LeapsProc's leaps (type 0x57) cued step by step, a fade (types 0x58,
   0x59), then Ogami's and the chosen character's units full of hp and kiai (and their +0x4D set to 2). */
void Map19Event121(void)
{
  int r;
  switch(g_eventStep) {
  case 0: EventLoadAll("SEBE09.ALL"); g_eventStep = 1; break;
  case 1: r = EventLoadAll("SEBE09.ALL"); if (r == 1) { SlgPlaySe(0x117); g_map19LeapsCue = 1; g_eventStep = 2; return; } break;
  case 2: if (g_map19LeapsCue == 2) { g_eventStep = 3; return; } break;
  case 3: r = EventScrollTo(0xc00000,0x3180000,0x100000); if (r == 1) { g_eventStep = 4; return; } break;
  case 4: g_map19LeapsCue = 3; g_eventStep = 5; return;
  case 5: if (g_map19LeapsCue == 4) { SlgPlaySe(0x118); func_004CE9F0(0x4f100); g_eventStep = 6; return; } break;
  case 6: r = EventLoadBin("EVS19121.BIN",0x60c0000); if (r == 1) { g_eventStep = 7; return; } break;
  case 7: func_004CF9F0(5); EventAddActors(0x58); g_eventStep = 8;
  case 8: func_004F38F0(5); r = EventFadeBlendedActors(0x1f,0,1); if (r == 1) { g_map19TurnCue = r; g_eventStep = 9; return; } break;
  case 9: r = EventMessages(D_00520BBC); if (r == 1) { g_eventStep = 10; return; } break;
  case 10: SlgPlaySe(0x117); g_map19LeapsCue = 5; g_eventStep = 0xb; return;
  case 0xb: if (g_map19LeapsCue == 6) { SlgPlaySe(0x118); g_eventStep = 0xc; return; } break;
  case 0xc: EventAddActors(0x59); func_004CE9E0(0x59); SlgPlaySe(0x119); g_map19PlayOnceDone = 0; g_eventStep = 0xd; return;
  case 0xd: if (g_map19PlayOnceDone == 1) { EventRemoveActors(0x58); EventRemoveActors(0x59); SetEventActorFlags(0x20,0x80); g_eventStep = 0xe; return; } break;
  case 0xe: SlgFadeToWhite(0x20); g_eventStep = 0xf; return;
  case 0xf: r = SlgIsFadeDone(); if (r != 0) { g_eventStep = 0x10; return; } break;
  case 0x10:
    EventPlaceUnits(0x30); EventPlaceUnits(0x31); EventPlaceUnits(0x32);
    g_map19Event121Ogami = FindUnitActor(0,0);
    g_map19Event121Partner = FindUnitActor(0,g_map19Character);
    g_map19Event121Ogami->unit.hp = g_map19Event121Ogami->unit.maxHp;
    g_map19Event121Ogami->unit.kiai = g_map19Event121Ogami->unit.maxKiai;
    g_map19Event121Ogami->unit.heals = 2;
    g_map19Event121Partner->unit.hp = g_map19Event121Partner->unit.maxHp;
    g_map19Event121Partner->unit.kiai = g_map19Event121Partner->unit.maxKiai;
    g_map19Event121Partner->unit.heals = 2;
    SlgFadeFromWhite(0x20); g_eventStep = 0x11; return;
  case 0x11: r = SlgIsFadeDone(); if (r != 0) { g_eventStep = 0x12; return; } break;
  case 0x12: r = EventWait(0x1e); if (r == 1) { g_eventStep = 0x13; return; } break;
  case 0x13: r = EventMessages(D_00520BC4); if (r == 1) { g_eventStep = 0x14; return; } break;
  case 0x14: g_slgScrollHold = 0; g_slgState.orderPlace = g_slgOrderCount; SlgEventDone(); return;
  }
  return;
}

/* func_004F4CF4 was its predecessor's jump table, not a function */

/* EVS19130: the enemy (side 2, unit 11) destroyed, then the actors of types 0x30-0x32; Map19LeapsProc's last leap
   (SEBE10.ALL), the picture 0xEC and the lines; the game's variable 0x49 set to 1. */
void Map19Event130(void){
  switch(g_eventStep){
  case 0: { SlgActor* o=FindUnitActor(2,0xb); SlgSetActorState(o,0xf); } *(short*)&g_map19Character=Map19GetCharacter(); EventStopMusic(); g_eventStep=1; return;
  case 1: { SlgActor* o=FindEventActor(0x20);
    if(EventScrollTo(o->x-0x1400000,o->y-0xf00000,0x100000)==1) g_eventStep=2; return; }
  case 2: Map19DestroyActorsOfType(0x30); Map19DestroyActorsOfType(0x31); Map19DestroyActorsOfType(0x32); g_eventStep=3; return;
  case 3: SlgSetEventFlag(0xc3); g_eventStep=4; return;
  case 4: if(SlgIsUnitTypeOut(0x20)==1) g_eventStep=5; return;
  case 5: if(EventWait(0x3c)==1) g_eventStep=6; return;
  case 6: if(EventScrollTo(0x3a00000,0x1c00000,0x100000)==1) g_eventStep=7; return;
  case 7: if(EventLoadAll("SEBE10.ALL")==1){ SlgPlaySe(0x125); g_map19LeapsCue=7; g_eventStep=8; } return;
  case 8: if(g_map19LeapsCue==8) g_eventStep=9; return;
  case 9: if(EventMessages(D_00520BCC)==1) g_eventStep=10; return;
  case 10: EventLoadBg(0xec); g_eventStep=11; return;
  case 11: if(EventMessages(D_00520BD8)==1) g_eventStep=15; return;
  case 12: SlgFadeToBlack(0x80); g_eventStep=13; return;
  case 13: if(SlgIsFadeDone()) g_eventStep=14; return;
  case 14: EventFreeBg(); g_eventStep=15; return;
  case 15: EventRemoveActors(0x57); SlgFree(D_00B0DED8); SlgSetMacroVar(0x49,1); SlgEventDone(); SlgStartGameWin(); return;
  }
}

/* Destroys (state 15) every actor in play of the unit type. */
void Map19DestroyActorsOfType(unsigned short type)
{
  short i = 0;
  if ((unsigned short)SLG_ACTOR_COUNT32 > i)
    do {
      SlgActor* actor = &g_slgState.actors[i];
      if (actor->step != 255 && type == actor->unitType) SlgSetActorState(actor, 15);
      ++i;
    } while ((int)i < (int)SLG_ACTOR_COUNT32);
}

/* EVS19140.BIN, EVS19141.BIN: the battle won. The units placed at their ends of g_map19EndPlaces (x, y, facing for each
   character; the chosen one at the second's), the others' effects (types 0x5D-0x62); each character's lines but the
   chosen one's; a choice (g_map19Event140ChoiceSteps); then SEBE10.ALL and every unit's appearance in turn (types 0x63-0x69, each
   awaited through g_map19Appeared), the stage's end and stage 19's change (EventPlayMovieFullScreen(1, 0x13)). */
void Map19Event140(void)
{
  int EventMessage(short,short);   /* (the lists' messages read as signed: event.h's unsigned short changes the loads) */
  void SetEventActorFlags(short type, unsigned bits);   /* (these two take shorts here: the game's code passes 16 bits) */
  void EventAddActors(short type);
  int j;
  short i;
  int k;
  switch (g_eventStep) {
  case 0:
    j = 0;
    do { SetEventActorFlags(j + 7, 0x80); j += 1; } while ((short)j <= 6);
    SlgFadeFromBlack(0x40);
    for (j = 0; j < 7; j++) g_map19Appeared[j] = 0;
    *(short*)&g_map19Character = Map19GetCharacter();
    j = 0;
    do {
      if ((short)j == 1 && *(short*)&g_map19Character != (short)j) {
        Map19PlaceUnit(0, 1, g_map19EndPlaces[(g_map19Character & 0xffff) * 3], g_map19EndPlaces[(g_map19Character & 0xffff) * 3 + 1], g_map19EndPlaces[(g_map19Character & 0xffff) * 3 + 2]);
        ClearEventActorFlags(8, 0x80);
      } else if ((short)j == (g_map19Character & 0xffff)) {
        Map19PlaceUnit(0, *(short*)&g_map19Character, g_map19EndPlaces[3], g_map19EndPlaces[4], g_map19EndPlaces[5]);
        SetEventActorFlags(j + 7, 0x80);
      } else {
        Map19PlaceUnit(0, j, g_map19EndPlaces[(short)j * 3], g_map19EndPlaces[(short)j * 3 + 1], g_map19EndPlaces[(short)j * 3 + 2]);
        ClearEventActorFlags(j + 7, 0x80);
      }
      j++;
    } while ((short)j <= 6);
    SetEventActorFlags(7, 0x80);
    func_004CE9F0(0x4f100);
    g_eventStep = 1;
    return;
  case 1: if (EventScrollTo(0xf00000, 0x3200000, 0x200000) == 1) { g_eventStep = 2; return; } break;
  case 2: if (EventLoadBin("EVS19140.BIN", 0x60c0000) == 1) { g_eventStep = 3; return; } break;
  case 3: if (SlgIsFadeDone()) { g_eventStep = 4; return; } break;
  case 4: if (EventWait(0x3c) == 1) { g_eventStep = 5; return; } break;
  case 5:
    i = 1; k = i;
    do { if (k != (g_map19Character & 0xffff)) EventAddActors(i + 0x5c); i++; k++; } while (i <= 6);
    SlgPlaySe(0x86);
    g_eventStep = 6;
    return;
  case 6: if (EventWait(0xf) == 1) { g_eventStep = 7; return; } break;
  case 7:
    i = 1; k = i;
    do { if (k != (g_map19Character & 0xffff)) SetEventActorFlags(i + 7, 0x80); i++; k++; } while (i <= 6);
    g_eventStep = 8;
    return;
  case 8: if (EventWait(0x4b) == 1) { g_eventStep = 9; return; } break;
  case 9: g_eventStep = 10; return;
  case 10: if (EventMessages(D_00520C20) == 1) { g_eventStep = 11; return; } break;
  case 11: if (*(short*)&g_map19Character == 3) { g_eventStep = 12; return; } if (EventMessages(D_00520C28) == 1) { g_eventStep = 12; return; } break;
  case 12: if (*(short*)&g_map19Character == 6) { g_eventStep = 13; return; } if (EventMessages(D_00520C30) == 1) { g_eventStep = 13; return; } break;
  case 13: if (*(short*)&g_map19Character == 2) { g_eventStep = 14; return; } if (EventMessages(D_00520C38) == 1) { g_eventStep = 14; return; } break;
  case 14: if (*(short*)&g_map19Character == 5) { g_eventStep = 15; return; } if (EventMessages(D_00520C40) == 1) { g_eventStep = 15; return; } break;
  case 15: if (*(short*)&g_map19Character == 4) { g_eventStep = 16; return; } if (EventMessages(D_00520C48) == 1) { g_eventStep = 16; return; } break;
  case 16: if (*(short*)&g_map19Character == 1) { g_eventStep = 17; return; } if (EventMessages(D_00520C50) == 1) { g_eventStep = 17; return; } break;
  case 17: if (EventMessages(D_00520C58) == 1) { g_eventStep = 18; return; } break;
  case 18: if (EventMessage(D_00520C60[(g_map19Character & 0xffff) * 2], D_00520C60[(g_map19Character & 0xffff) * 2 + 1]) == 1) { g_eventStep = 19; return; } break;
  case 19: if (EventMessages(D_00520C80) == 1) { g_eventStep = 20; return; } break;
  case 20: if (func_004CF320() == 1) { g_eventStep = 21; return; } break;
  case 21: if (EventLips(0x36d8, 300) == 1) { g_eventStep = g_map19Event140ChoiceSteps[D_00AF2584]; return; } break;
  case 22: case 23: g_eventStep = 24; return;
  case 24: if (EventMessages(D_00520C8C) == 1) { g_eventStep = 25; return; } break;
  case 25: if (EventMessage(D_00520C94[(g_map19Character & 0xffff) * 2], D_00520C94[(g_map19Character & 0xffff) * 2 + 1]) == 1) { func_004CE9F0(0x4f100); g_eventStep = 26; return; } break;
  case 26: if (EventLoadBin("EVS19141.BIN", 0x60c0000) == 1) { g_eventStep = 27; return; } break;
  case 27: if (EventLoadAll("SEBE10.ALL") == 1) { SlgPlayBgm(5); g_eventStep = 28; return; } break;
  case 28: if (EventWait(0xb4) == 1) { g_eventStep = 29; return; } break;
  case 29: if (EventMessages(D_00520CB4) == 1) { EventAddActors(0x68); g_eventStep = 30; return; } break;
  case 30: if (g_map19Appeared[5] == 1) { g_eventStep = 31; return; } break;
  case 31: if (EventMessages(D_00520CBC) == 1) { EventAddActors(0x66); g_eventStep = 32; return; } break;
  case 32: if (g_map19Appeared[3] == 1) { g_eventStep = 33; return; } break;
  case 33: if (EventMessages(D_00520CC4) == 1) { EventAddActors(0x69); g_eventStep = 34; return; } break;
  case 34: if (g_map19Appeared[6] == 1) { g_eventStep = 35; return; } break;
  case 35: if (EventMessages(D_00520CCC) == 1) { EventAddActors(0x65); g_eventStep = 36; return; } break;
  case 36: if (g_map19Appeared[2] == 1) { g_eventStep = 37; return; } break;
  case 37: if (EventMessages(D_00520CD4) == 1) { EventAddActors(100); g_eventStep = 38; return; } break;
  case 38: if (g_map19Appeared[1] == 1) { g_eventStep = 39; return; } break;
  case 39: if (EventMessages(D_00520CDC) == 1) { EventAddActors(0x67); g_eventStep = 40; return; } break;
  case 40: if (g_map19Appeared[4] == 1) { g_eventStep = 41; return; } break;
  case 41: EventAddActors(99); g_eventStep = 42; return;
  case 42: if (g_map19Appeared[0] == 1) { g_eventStep = 43; return; } break;
  case 43: SlgFadeToBlack(0x40); g_eventStep = 44; return;
  case 44: if (SlgIsFadeDone()) { g_eventStep = 45; return; } break;
  case 45:
    EventStopMusic();
    SlgStopSounds();
    g_slgFlags = (*(unsigned*)&g_slgFlags & 0xfffd) | 0x20;   /* (read as 32 bits, as the game's code does) */
    SlgHideActors();
    g_eventStep = 46;
    return;
  case 46: g_eventStep = 47; return;
  case 47: SlgFadeFromBlack(0x100); g_eventStep = 48; return;
  case 48: func_004F56F0(); if (EventPlayMovieFullScreen(1, 0x13) == 1) { g_eventStep = 49; return; } break;
  case 49: SlgEventDone(); SlgChangeStage(0x13);
  }
}
void func_004F56F0(void) {
}

/* EVS19150 (phase 2, after 120): the chosen character's line (D_00520CE4). */
void Map19Event150() {
 switch(g_eventStep){
 case 0:*(unsigned short*)&g_map19Character=Map19GetCharacter();g_eventStep=1;break;
 case 1:
  if(EventMessage(D_00520CE4[(g_map19Character&0xffff)*2],D_00520CE4[(g_map19Character&0xffff)*2+1])==1)g_eventStep=2;
  break;
 case 2:SlgEventDone();break;
 }
}

/* EVS19160 (phase 2, after 130): the same, D_00520D04. */
void Map19Event160() {
 switch(g_eventStep){
 case 0:*(unsigned short*)&g_map19Character=Map19GetCharacter();g_eventStep=1;break;
 case 1:
  if(EventMessage(D_00520D04[(g_map19Character&0xffff)*2],D_00520D04[(g_map19Character&0xffff)*2+1])==1)g_eventStep=2;
  break;
 case 2:SlgEventDone();break;
 }
}

/* The characters' events (see scene.h): 500-505 a remark picked by the character's value (PlayUnitOutRemark),
   600-606 Ogami's and the girls' (PlayMostTrustedRemark, PlayUnitRemark), 520-525 and 530-535 one line each. */
void PlayUnitOutRemark(int unused, int unit, const short* pairs);
void PlayMostTrustedRemark(int unused, const EventLine* lines);
void PlayUnitRemark(int unused, int unit, const EventLine* lines);
void PlayActorRemark(int unused, int face, int message);
void PlayMessageAddTrust(int unused, int face, int message);

void Map19Event500(int arg) {
    PlayUnitOutRemark(arg, 1, D_00520D24);
}

void Map19Event501(int arg) {
    PlayUnitOutRemark(arg, 2, D_00520D30);
}

void Map19Event502(int arg) {
    PlayUnitOutRemark(arg, 3, D_00520D3C);
}

void Map19Event503(int arg) {
    PlayUnitOutRemark(arg, 4, D_00520D48);
}

void Map19Event504(int arg) {
    PlayUnitOutRemark(arg, 6, D_00520D54);
}

void Map19Event505(int arg) {
    PlayUnitOutRemark(arg, 5, D_00520D60);
}

void Map19Event600(int arg){
PlayMostTrustedRemark(arg,D_00520D6C);
}
void Map19Event601(int arg){ PlayUnitRemark(arg,1,D_00520DA4); }
void Map19Event602(int arg){ PlayUnitRemark(arg,2,D_00520DB8);}
void Map19Event603(int arg){ PlayUnitRemark(arg,3,D_00520DCC);}
void Map19Event604(int arg){ PlayUnitRemark(arg,4,D_00520DE0);}
void Map19Event605(int arg){ PlayUnitRemark(arg,6,D_00520DF4);}
void Map19Event606(int arg){ PlayUnitRemark(arg,5,D_00520E08);}
void Map19Event520(int arg){PlayActorRemark(arg,0x1e,0xd0a);}

void Map19Event521(int arg){PlayActorRemark(arg,0x4b,0xd0b);}

void Map19Event522(int arg){PlayActorRemark(arg,0x6f,0xd0c);}

void Map19Event523(int arg){PlayActorRemark(arg,0x9c,0xd0e);}

void Map19Event524(int arg){PlayActorRemark(arg,0x8a,0x96e);}

void Map19Event525(int arg){PlayActorRemark(arg,0xd2,0xd0d);}
void Map19Event530(int arg){PlayMessageAddTrust(arg,0x1e,0x7e8);}

void Map19Event531(int arg){PlayMessageAddTrust(arg,0x4b,0x7fe);}

void Map19Event532(int arg){PlayMessageAddTrust(arg,0x6f,0x814);}

void Map19Event533(int arg){PlayMessageAddTrust(arg,0x9c,0x82c);}

void Map19Event534(int arg){PlayMessageAddTrust(arg,0x8a,0x859);}

void Map19Event535(int arg){PlayMessageAddTrust(arg,0xd2,0x842);}

/* Map 19's scene: its events to the SLG's event check (SlgStartEvents), music 0x1E (0x1C once the game's variable
   0x49 is 1: Map19Event130 sets it), its units' procs, and its fix tasks once the scene has started. */
void StartMap19Events(void)
{
  void SlgStartEvents(const EventEntry* events);
  void EventDelayCall(void (*proc)());
  void Map19AddFixTasks(void);
  SlgStartEvents(g_map19Events);
  if (SlgGetMacroVar(0x49) != 1) EventPlayMusic(0x1e);
  else EventPlayMusic(0x1c);
  SetEventActorProcs((EventActorProc*)g_map19UnitProcs);
  EventDelayCall(Map19AddFixTasks);
}

/* The scene's fix tasks: g_map19FixTasks's, and 24 drifting sprites (sprite set 0x72, Map19DriftTask, each its number in
   its arg). */
void Map19AddFixTasks(void)
{
  void AddFixTasks(const FixTaskEntry* list);
  SlgTask* AddFixTask(int type, int sprites, void (*proc)(SlgTask*), int x, int y);
  void Map19DriftTask(SlgTask* task);
  SlgTask* task;
  int i;

  AddFixTasks(g_map19FixTasks);
  i = 0;
  do {
    task = AddFixTask(3,0x72,Map19DriftTask,0,0);
    task->arg = (char)i;
    i = i + 1;
  } while (i < 0x18);
  return;
}

/* A drifting sprite (its number in task->arg): starts somewhere on the view (64 pixels out on the left and right),
   drifts left at a random speed, swaying up and down (SlgSin), jittering every other frame; starts again once it
   leaves the view or its 1200 frames are over. */
void Map19DriftTask(SlgTask* task){
SlgPoint a,b;int r[4];FixData* v;int t;
if(!UpdateFixShown(task))return;
v=GetFixData(task);
switch(task->state){
case 0:task->state=1;return;
case 1:
a.x=0x400000;a.y=0;GetViewRect(r,&a);
v->x=((SlgRand()>>1)%704<<16)+r[0];
v->y=((SlgRand()>>1)%480<<16)+r[1];
v->height=((SlgRand()>>1)%64+32)<<16;
g_map19Drifts[task->arg].speed=(SlgRand()&0xffff)+0x8000;
task->field_10=1200;
g_map19DriftJitter[task->arg].x=((SlgRand()>>1)%256)<<16;
g_map19DriftJitter[task->arg].y=((SlgRand()>>1)%256)<<16;
if(v->x>r[0]+0x1400000)g_map19DriftJitter[task->arg].x=-g_map19DriftJitter[task->arg].x;
if(v->y>r[1]+0xf00000)g_map19DriftJitter[task->arg].y=-g_map19DriftJitter[task->arg].y;
g_map19Drifts[task->arg].angle=(SlgRand()>>1)&0x1ff;
g_map19Drifts[task->arg].sway=((SlgRand()>>1)%64)<<16;
SlgPlayAnime(v->sprites,v->sprite->bank,v->sprite,4);
g_map19Drifts[task->arg].startAngle=g_map19Drifts[task->arg].angle;
v->startX=v->x;v->startY=v->y;
v->sprite->userStartTime=GetGameTime();
task->state=2;
case 2:
/* (both arms alike: the game's, a wrap of the millisecond clock not handled) */
if(GetGameTime()<(unsigned)v->sprite->userStartTime)t=GetGameTime()-v->sprite->userStartTime;
else t=GetGameTime()-v->sprite->userStartTime;
t=t*60/1000;
a.x=0x400000;a.y=0;
GetViewRect(r,&a);
if(r[0]<=v->x&&r[2]>v->x&&r[1]<=v->y&&r[3]>v->y){
v->x=v->startX-g_map19Drifts[task->arg].speed*t;
g_map19Drifts[task->arg].angle=(g_map19Drifts[task->arg].startAngle+t*4)&0x1ff;
a.x=v->x;
a.y=SlgFxDiv(0x16a09,v->height)+v->y;
if(t&1){a.x+=g_map19DriftJitter[task->arg].x;a.y+=g_map19DriftJitter[task->arg].y;}
a.y+=SlgFxMul(SlgSin(g_map19Drifts[task->arg].angle),g_map19Drifts[task->arg].sway);
if(task->field_10>t){
v->sprite->depth=-1090;
GetFixScreenOffset(&b,(FixData*)&a);   /* (a point: a FixData starts with its x, y) */
SlgMoveAnime(v->sprite->handle,&b);
return;
}
}
task->state=1;
return;
default:return;
}
}
