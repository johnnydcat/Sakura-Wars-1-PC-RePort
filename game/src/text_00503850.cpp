/* 57 functions from 0x00503850 to 0x00505860: map 08's battle scene (SAKURA2/MAP/MAP08; its scenes EVS08nnn) (g_map08Events; StartMap08Events starts them), its script functions first. One original object: its data is its C's. */
#include "common.h"
#include "scene.h"
#include "slg.h"


/* (func_00504A68 was its predecessor's jump table, not a function) */

/* The commands of event.h's region (G) the events use, as they call them. */
int EventDeleteUnit(int,short);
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

void Map08Unit55Proc(SlgActor* actor, int* pos);
void Map08Unit56Proc(SlgActor* actor, int* pos);
void Map08Unit52Proc(SlgActor* actor, int* pos);
void Map08Unit50Proc(SlgActor* actor, int* pos);
void Map08Unit51Proc(SlgActor* actor, int* pos);
void Map08Unit53Proc(SlgActor* actor, int* pos);
void Map08Unit54Proc(SlgActor* actor, int* pos);
void Map08Unit57Proc(void);
void Map08Event101(void);
void Map08Event102(void);
void Map08Event103(void);
void Map08Event104(void);
void Map08Event105(void);
void Map08Event106(void);
void Map08Event107();
void Map08Event108(void);
void Map08Event109(int a);
void Map08Event110(int a);
void Map08Event111(int a);
void Map08Event112(int a);
void Map08Event113(int a);
void Map08Event114();
void Map08Event115(void);
void Map08Event116(int a);
void Map08Event117(int a);
void Map08Event400();
void Map08Event420(void);
void Map08Event500(int a);
void Map08Event501(int a);
void Map08Event502(int a);
void Map08Event503(int a);
void Map08Event504(int a);
void Map08Event505(int a);
void Map08Event600(int a);
void Map08Event601(int a);
void Map08Event602(int a);
void Map08Event603(int a);
void Map08Event604(int a);
void Map08Event605(int a);
void Map08Event606(int a);
void Map08Event520(int a);
void Map08Event521(int a);
void Map08Event522(int a);
void Map08Event523(int a);
void Map08Event524(int a);
void Map08Event525(int a);
void Map08Event530(int a);
void Map08Event531(int a);
void Map08Event532(int a);
void Map08Event533(int a);
void Map08Event534(int a);
void Map08Event535(int a);
extern char D_0054B0E4[], D_0054B0F4[], D_0054B104[], D_0054B114[], D_0054B124[], D_0054B134[], D_0054B16C[], D_0054B178[], D_0054B184[], D_0054B190[], D_0054B19C[], D_0054B1A8[], D_0054B1B4[], D_0054B1C0[], D_0054B1CC[], D_0054B1D8[], D_0054B1E4[], D_0054B1F0[], D_0054B218[], D_0054B224[], D_0054B230[], D_0054B23C[], D_0054B248[], D_0054B254[], D_0054B260[], D_0054B27C[], D_0054CDF0[], D_0054E2A4[], D_0054E2AC[], D_0054E52C[], D_0054ECB0[];   /* conditions of earlier scenes */

extern int g_slgScrollHold;   /* (text_00474EF0's; unclear) */
extern unsigned int g_eventStep;
short D_0054F618[18] = {   /* (nothing refers to it by its address) */
    -1, 0, -1, 0, -1, 0, -1, 0, -1, 0, -1, 0, -1, 0, -1, 0,
    -1, 0,
};
int D_0054F63C[15] = {   /* read from its second int */
    0, 552, 296, 596, 324, 628, 248, 576,
    268, 528, 264, 552, 228, 624, 292,
};
/* (the conditions are char arrays: see text_004E1350) */
char D_0054F678[4] = {
    12, 4, 8, 15,
};
void (*g_map08UnitProcs[8])() = {
    (void (*)())Map08Unit50Proc,
    (void (*)())Map08Unit51Proc,
    (void (*)())Map08Unit52Proc,
    (void (*)())Map08Unit53Proc,
    (void (*)())Map08Unit54Proc,
    (void (*)())Map08Unit55Proc,
    (void (*)())Map08Unit56Proc,
    (void (*)())Map08Unit57Proc,
};
char D_0054F69C[] = "HP(IOG,0)|HGU(GBO,UKJ,0);";
char D_0054F6B8[] = "HP(IOG,0)|HGU(GBO,UKJ,0)|NP(IMR());";
char D_0054F6DC[] = "NP(IIR)|NP(IKO);";
char D_0054F6F0[] = "T()>=5&PP(IIR);";
char D_0054F700[] = "F(108)&F(109)&F(110)&F(111)&F(112)&F(113);";
char D_0054F72C[] = "UAJ(GPL,USA,GPL,UKA)!=4;";
char D_0054F748[] = "UAJ(GPL,USA,GPL,USU)!=4;";
char D_0054F764[] = "UAJ(GPL,USA,GPL,UMA)!=4;";
char D_0054F780[] = "UAJ(GPL,USA,GPL,UKO)!=4;";
char D_0054F79C[] = "UAJ(GPL,USA,GPL,UIR)!=4;";
char D_0054F7B8[] = "UAJ(GPL,USA,GPL,UOG)!=4;";
char D_0054F7D4[] = "F(106);";
char D_0054F7DC[] = "HGU(GBO,UKJ,0);";
char D_0054F7EC[] = "HGU(GBO,UKJ,30);";
char D_0054F800[] = "F(104)|F(199);";
char D_0054F810[] = "XGU(GPL,IKA)=XF(632,656)&YGU(GPL,IKA)=YF(632,656);";
char D_0054F844[] = "XGU(GPL,IKO)=XF(632,656)&YGU(GPL,IKO)=YF(632,656);";
char D_0054F878[] = "XGU(GPL,IIR)=XF(632,656)&YGU(GPL,IIR)=YF(632,656);";
char D_0054F8AC[] = "XGU(GPL,IMA)=XF(632,656)&YGU(GPL,IMA)=YF(632,656);";
char D_0054F8E0[] = "XGU(GPL,ISU)=XF(632,656)&YGU(GPL,ISU)=YF(632,656);";
char D_0054F914[] = "XGU(GPL,ISA)=XF(632,656)&YGU(GPL,ISA)=YF(632,656);";
char D_0054F948[] = "XGU(GPL,IOG)=XF(632,656)&YGU(GPL,IOG)=YF(632,656);";
char D_0054F97C[] = "XGU(GPL,IIR)=XF(1680,888)&YGU(GPL,IIR)=YF(1680,888);";
char D_0054F9B4[] = "XGU(GPL,ISA)=XF(1680,888)&YGU(GPL,ISA)=YF(1680,888);";
char D_0054F9EC[] = "XGU(GPL,IOG)=XF(1680,888)&YGU(GPL,IOG)=YF(1680,888);";
/* How the units start the battle (Map08ApplyUnitStart). */
struct Map08UnitStart {
    int hpRate;                 /* +0x00 the hp, as a part of the maximum (16.16) */
    short kiai;                 /* +0x04 */
    short pad_06;
    unsigned char field_08;     /* +0x08 the unit's covers */
    char pad_09[3];
    unsigned char field_0C;     /* +0x0C the unit's heals */
    char pad_0D[3];
};
LAYOUT_CHECK(Map08UnitStart, sizeof(Map08UnitStart) == 16 && OFFSET_IS(Map08UnitStart, field_0C, 0x0C));
const Map08UnitStart D_00523920 = {22282, 0, 0, 0, {0}, 1};   /* about a third */
const Map08UnitStart D_00523930 = {0x8000, 0, 0, 0, {0}, 1};  /* half */
const EventLine D_00523940[2] = {
    {216, 3047}, {-1, 0},
};
const EventLine D_00523948[2] = {
    {110, 3048}, {-1, 0},
};
const EventLine D_00523950[3] = {
    {271, 3049}, {274, 2151}, {-1, 0},
};
const EventLine D_0052395C[3] = {
    {29, 3000}, {271, 3050}, {-1, 0},
};
const EventLine D_00523968[6] = {
    {110, 3051}, {156, 3052}, {138, 3053}, {210, 3054}, {74, 3055}, {-1, 0},
};
const EventLine D_00523980[3] = {
    {11, 10027}, {29, 3057}, {-1, 0},
};
const EventLine D_0052398C[3] = {
    {274, 2151}, {271, 3058}, {-1, 0},
};
const EventLine D_00523998[8] = {   /* Map08Event103: a line by the unit that reached the point */
    {11, 10001}, {29, 10000}, {0, 0}, {0, 0}, {155, 10002}, {0, 0}, {0, 0}, {-1, 0},
};
const EventLine D_005239B8[8] = {   /* Map08Event104: the same */
    {11, 10004}, {29, 10003}, {74, 10007}, {110, 10005}, {155, 10009}, {209, 10006}, {137, 10008}, {-1, 0},
};
const EventLine D_005239D8[3] = {
    {273, 2150}, {273, 3059}, {-1, 0},
};
const EventLine D_005239E4[2] = {
    {273, 10026}, {-1, 0},
};
const EventLine D_005239EC[2] = {
    {30, 10010}, {-1, 0},
};
const EventLine D_005239F4[2] = {
    {30, 186}, {-1, 0},
};
const EventLine D_005239FC[2] = {
    {30, 672}, {-1, 0},
};
const EventLine D_00523A04[2] = {
    {274, 3061}, {-1, 0},
};
const EventLine D_00523A0C[6] = {
    {33, 3062}, {209, 3063}, {274, 3064}, {15, 10028}, {110, 3066}, {-1, 0},
};
const EventLine D_00523A24[3] = {
    {29, 10031}, {29, 10032}, {-1, 0},
};
const EventLine D_00523A30[3] = {
    {12, 10033}, {30, 10034}, {-1, 0},
};
const EventLine D_00523A3C[5] = {
    {30, 10035}, {30, 10036}, {11, 10037}, {29, 10038}, {-1, 0},
};
const EventLine D_00523A50[3] = {
    {12, 10039}, {30, 10040}, {-1, 0},
};
const EventLine D_00523A5C[5] = {
    {30, 10035}, {30, 10036}, {11, 10037}, {29, 10038}, {-1, 0},
};
const EventLine D_00523A70[4] = {
    {12, 10041}, {31, 10042}, {15, 10043}, {-1, 0},
};
const short D_00523A80[6] = {
    156, 10013, 30, 10014, -1, 0,
};
const short D_00523A8C[6] = {
    210, 10015, 30, 10016, -1, 0,
};
const short D_00523A98[6] = {
    111, 10017, 30, 10018, -1, 0,
};
const short D_00523AA4[6] = {
    75, 10019, 30, 10020, -1, 0,
};
const short D_00523AB0[6] = {
    138, 10021, 30, 10022, -1, 0,
};
const EventLine D_00523ABC[3] = {
    {29, 10023}, {31, 10024}, {-1, 0},
};
const EventLine D_00523AC8[2] = {
    {117, 10025}, {-1, 0},
};
const EventLine D_00523AD0[4] = {
    {30, 15000}, {30, 15001}, {30, 15002}, {-1, 0},
};
const short D_00523AE0[4] = {
    155, 10029, -1, 0,
};
const short D_00523AE8[4] = {
    209, 10200, -1, 0,
};
const EventLine D_00523AF0[2] = {
    {159, 60000}, {-1, 0},
};
const EventLine D_00523AF8[3] = {
    {210, 60010}, {209, 60020}, {-1, 0},
};
const EventLine D_00523B04[2] = {
    {272, 60030}, {-1, 0},
};
const EventLine D_00523B0C[3] = {
    {36, 2029}, {36, 2027}, {31, 2028},
};
const EventLine D_00523B18[3] = {
    {81, 2051}, {81, 2049}, {76, 2050},
};
const EventLine D_00523B24[3] = {
    {117, 2073}, {117, 2071}, {112, 2072},
};
const EventLine D_00523B30[3] = {
    {162, 2097}, {162, 2095}, {162, 2096},
};
const EventLine D_00523B3C[3] = {
    {144, 2142}, {144, 2140}, {144, 2141},
};
const EventLine D_00523B48[3] = {
    {216, 2119}, {216, 2117}, {216, 2118},
};
const EventLine D_00523B54[14] = {
    {0, 0}, {0, 0}, {30, 2025}, {30, 2026}, {75, 2047}, {75, 2048}, {111, 2069}, {111, 2070}, {156, 2093},
    {156, 2094}, {210, 2115}, {210, 2116}, {138, 2138}, {138, 2139},
};
const EventLine D_00523B8C[5] = {
    {36, 2023}, {30, 2022}, {29, 2019}, {29, 2020}, {29, 2021},
};
const EventLine D_00523BA0[5] = {
    {81, 2045}, {75, 2044}, {74, 2041}, {75, 2042}, {74, 2043},
};
const EventLine D_00523BB4[5] = {
    {117, 2067}, {111, 2066}, {110, 2063}, {110, 2064}, {110, 2065},
};
const EventLine D_00523BC8[5] = {
    {159, 2091}, {156, 2090}, {155, 2087}, {155, 2088}, {155, 2089},
};
const EventLine D_00523BDC[5] = {
    {144, 2136}, {138, 2135}, {137, 2132}, {137, 2133}, {137, 2134},
};
const EventLine D_00523BF0[6] = {
    {216, 2113}, {210, 2112}, {209, 2109}, {209, 2110}, {209, 2111}, {0, 0},
};
const EventEntry g_map08Events[53] = {
    {8101, 0x8000, "", "", {101, 0}, "", {101, 0}, {0, 0}, Map08Event101},
    {8102, 0x8000, D_0054E2AC, "", {102, 0}, "", {102, 0}, {0, 0}, Map08Event102},
    {8103, 0x4, "", D_0054F9EC, {103, 0}, "", {103, 0}, {0, 0}, Map08Event103},
    {8103, 0x4, "", D_0054F9B4, {103, 0}, "", {103, 0}, {0, 0}, Map08Event103},
    {8103, 0x4, "", D_0054F97C, {103, 0}, "", {103, 0}, {0, 0}, Map08Event103},
    {8104, 0x4, "", D_0054F948, {104, 0}, "", {104, 0}, {0, 0}, Map08Event104},
    {8104, 0x4, "", D_0054F914, {104, 0}, "", {104, 0}, {0, 0}, Map08Event104},
    {8104, 0x4, "", D_0054F8E0, {104, 0}, "", {104, 0}, {0, 0}, Map08Event104},
    {8104, 0x4, "", D_0054F8AC, {104, 0}, "", {104, 0}, {0, 0}, Map08Event104},
    {8104, 0x4, "", D_0054F878, {104, 0}, "", {104, 0}, {0, 0}, Map08Event104},
    {8104, 0x4, "", D_0054F844, {104, 0}, "", {104, 0}, {0, 0}, Map08Event104},
    {8104, 0x4, "", D_0054F810, {104, 0}, "", {104, 0}, {0, 0}, Map08Event104},
    {8105, 0x8000, D_0054E2A4, D_0054F800, {105, 0}, "", {105, 0}, {0, 0}, Map08Event105},
    {8420, 0x8000, D_0054E2A4, D_0054F7EC, {420, 198}, D_0054F7DC, {420, 0}, {0, 0}, Map08Event420},
    {8106, 0x8000, "", D_0054F7DC, {106, 0}, "", {106, 0}, {0, 0}, Map08Event106},
    {8107, 0x8000, D_0054F7D4, "", {107, 0}, "", {107, 0}, {0, 0}, Map08Event107},
    {8108, 0x4, D_0054E2A4, D_0054F7B8, {108, 105}, "", {108, 0}, {0, 0}, Map08Event108},
    {8109, 0x4, D_0054E2A4, D_0054F79C, {109, 105}, "", {109, 0}, {0, 0}, (void (*)())Map08Event109},
    {8110, 0x4, D_0054E2A4, D_0054F780, {110, 105}, "", {110, 0}, {0, 0}, (void (*)())Map08Event110},
    {8111, 0x4, D_0054E2A4, D_0054F764, {111, 105}, "", {111, 0}, {0, 0}, (void (*)())Map08Event111},
    {8112, 0x4, D_0054E2A4, D_0054F748, {112, 105}, "", {112, 0}, {0, 0}, (void (*)())Map08Event112},
    {8113, 0x4, D_0054E2A4, D_0054F72C, {113, 105}, "", {113, 0}, {0, 0}, (void (*)())Map08Event113},
    {8114, 0x8000, D_0054F700, "", {114, 104}, "", {114, 0}, {0, 0}, Map08Event114},
    {8115, 0x2, "", D_0054B27C, {103, 105}, "", {0, 0}, {0, 0}, Map08Event115},
    {8116, 0x2, D_0054ECB0, D_0054B27C, {105, 0}, "", {0, 0}, {0, 0}, (void (*)())Map08Event116},
    {8117, 0x2, D_0054E52C, D_0054B27C, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map08Event117},
    {8400, 0x8, "", D_0054F6F0, {400, 104}, D_0054F6DC, {400, 0}, {0, 0}, Map08Event400},
    {500, 0x8000, "", D_0054B260, {500, 0}, D_0054B254, {500, 0}, {0, 0}, (void (*)())Map08Event500},
    {501, 0x8000, "", D_0054B248, {501, 0}, D_0054B254, {501, 0}, {0, 0}, (void (*)())Map08Event501},
    {502, 0x8000, "", D_0054B23C, {502, 0}, D_0054B254, {502, 0}, {0, 0}, (void (*)())Map08Event502},
    {503, 0x8000, "", D_0054B230, {503, 0}, D_0054B254, {503, 0}, {0, 0}, (void (*)())Map08Event503},
    {504, 0x8000, "", D_0054B224, {504, 0}, D_0054B254, {504, 0}, {0, 0}, (void (*)())Map08Event504},
    {505, 0x8000, "", D_0054B218, {505, 0}, D_0054B254, {505, 0}, {0, 0}, (void (*)())Map08Event505},
    {520, 0x4, "", D_0054B1F0, {0, 0}, D_0054F7DC, {0, 0}, {0, 0}, (void (*)())Map08Event520},
    {521, 0x4, "", D_0054B1E4, {0, 0}, D_0054F7DC, {0, 0}, {0, 0}, (void (*)())Map08Event521},
    {522, 0x4, "", D_0054B1D8, {0, 0}, D_0054F7DC, {0, 0}, {0, 0}, (void (*)())Map08Event522},
    {523, 0x4, "", D_0054B1CC, {0, 0}, D_0054F7DC, {0, 0}, {0, 0}, (void (*)())Map08Event523},
    {524, 0x4, "", D_0054B1C0, {0, 0}, D_0054F7DC, {0, 0}, {0, 0}, (void (*)())Map08Event524},
    {525, 0x4, "", D_0054B1B4, {0, 0}, D_0054F7DC, {0, 0}, {0, 0}, (void (*)())Map08Event525},
    {530, 0x10, "", D_0054B1A8, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map08Event530},
    {531, 0x10, "", D_0054B19C, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map08Event531},
    {532, 0x10, "", D_0054B190, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map08Event532},
    {533, 0x10, "", D_0054B184, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map08Event533},
    {534, 0x10, "", D_0054B178, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map08Event534},
    {535, 0x10, "", D_0054B16C, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map08Event535},
    {600, 0x8, "", D_0054CDF0, {0, 0}, D_0054F6B8, {0, 0}, {0, 0}, (void (*)())Map08Event600},
    {601, 0x8, "", D_0054B134, {0, 0}, D_0054F69C, {0, 0}, {0, 0}, (void (*)())Map08Event601},
    {602, 0x8, "", D_0054B124, {0, 0}, D_0054F69C, {0, 0}, {0, 0}, (void (*)())Map08Event602},
    {603, 0x8, "", D_0054B114, {0, 0}, D_0054F69C, {0, 0}, {0, 0}, (void (*)())Map08Event603},
    {604, 0x8, "", D_0054B104, {0, 0}, D_0054F69C, {0, 0}, {0, 0}, (void (*)())Map08Event604},
    {605, 0x8, "", D_0054B0E4, {0, 0}, D_0054F69C, {0, 0}, {0, 0}, (void (*)())Map08Event605},
    {606, 0x8, "", D_0054B0F4, {0, 0}, D_0054F69C, {0, 0}, {0, 0}, (void (*)())Map08Event606},
    {0, 0, 0, 0, {0, 0}, 0, {0, 0}, {0, 0}, 0},
};

SlgActor* D_00B19CDC = 0;   /* the units 0x50 and 0x51 stand on: Sakura's */
int D_00B19CE0[4] = {0};   /* (nothing refers to it by its address) */
SlgActor* D_00B19CF0 = 0;   /* Map08Event102: the unit attacked (Kohran's) */
int D_00B19CF4[5] = {0};   /* (nothing refers to it by its address) */
int D_00B19D08 = 0;   /* Map08Event104: the unit (0-6) standing on the point (0x278, 0x290) */
int D_00B19D0C = 0;   /* (nothing refers to it by its address) */
SlgActor* D_00B19D10 = 0;   /* the unit 0x52 stands on: Kohran's */
int D_00B19D14 = 0;   /* Map08Event103: the unit (0-6) standing on the point (0x690, 0x378) */
SlgActor* D_00B19D18 = 0;   /* the unit 0x51 stands on: Sakura's */
int D_00B19D1C[3] = {0};   /* (nothing refers to it by its address) */
SlgActor* D_00B19D28 = 0;   /* Map08Event114: Sakura's unit */
SlgActor* D_00B19D2C = 0;   /* Map08Event102: the enemy (type 0x22) that attacks it */
int D_00B19D30[2] = {0};   /* (nothing refers to it by its address) */
int D_00B19D38 = 0;   /* 1: the unit 0x55 plays its animation (Map08Event103) */
int D_00B19D3C = 0;   /* 1: the unit 0x56 plays its (Map08Event104) */
int D_00B19D40 = 0;   /* 1: the unit 0x53 stops blinking (Map08Event103) */
int D_00B19D44 = 0;   /* 1: the unit 0x54 stops blinking (Map08Event104) */


/* The unit 0x51's proc: stands on Sakura's unit (FindUnitActor(0, 1)), just in front of it, plays its animation
   once, then takes itself off the map. */
void Map08Unit51Proc(SlgActor* actor, int* pos)
{
  int FindUnitActor(...),func_004CE3E0(...),EventPlaceActor(...),GetActorScreenOffset(...);
  int SlgSetAnimeBank(...),SlgSetAnimeFlags(...),SlgRestartActorAnime(...);
  int SlgSetAnimePos(...),SlgMoveAnime(...),SlgSetAnimeHandleDepth(...);
  int SlgIsAnimeFinished(...),EventRemoveActors(...);
  SlgAnime* anime;

  anime = actor->anime;
  switch (actor->state) {
  case 0:
    D_00B19D18 = (SlgActor*)FindUnitActor(0,1);
    actor->x = D_00B19D18->x;
    actor->y = D_00B19D18->y;
    func_004CE3E0(actor);
    EventPlaceActor(actor);
    GetActorScreenOffset(pos,actor);
    SlgSetAnimeBank(anime,0);
    SlgSetAnimeFlags(anime,1);
    SlgRestartActorAnime(actor,4);
    actor->state = 1;
  case 1:
    actor->anime->depth = D_00B19D18->anime->depth + 1;
    SlgSetAnimePos(anime,pos);
    SlgMoveAnime(anime->handle,pos);
    SlgSetAnimeHandleDepth(anime->handle,(int)anime->depth);
    if (SlgIsAnimeFinished(anime) == 1) {
      EventRemoveActors(0x51);
      actor->state = 2;
    }
    break;
  }
}

/* The unit 0x55's proc: shown paused (flags 2) until Map08Event103 sets D_00B19D38, then plays its animation once. */
void Map08Unit55Proc(SlgActor* actor, int* pos) {
int EventPlaceActor(...),GetActorScreenOffset(...),SlgSetAnimeBank(...),SlgRestartActorAnime(...),PauseAnime(...),SlgSetAnimePos(...),SlgMoveAnime(...),SlgIsAnimeFinished(...),StopAnime(...);

SlgAnime* anime=actor->anime;
switch(actor->state){
case 0:
EventPlaceActor(actor);GetActorScreenOffset(pos,actor);SlgSetAnimeBank(anime,1);
anime->flags=2;SlgRestartActorAnime(actor,4);PauseAnime(anime->handle,1);
anime->field_1E=0;D_00B19D38=0;actor->state=1;
case 1:
SlgSetAnimePos(anime,pos);SlgMoveAnime(anime->handle,pos);
if(D_00B19D38==1){anime->flags=1;PauseAnime(anime->handle,0);actor->state=2;}break;
case 2:
SlgSetAnimePos(anime,pos);SlgMoveAnime(anime->handle,pos);
if(SlgIsAnimeFinished(anime)==1){StopAnime(&anime->handle);actor->state=3;}break;
}
}

/* The unit 0x56's proc: the same, started by Map08Event104 (D_00B19D3C). */
void Map08Unit56Proc(SlgActor* actor, int* pos) {
int EventPlaceActor(...),GetActorScreenOffset(...),SlgSetAnimeBank(...),SlgRestartActorAnime(...),PauseAnime(...),SlgSetAnimePos(...),SlgMoveAnime(...),SlgIsAnimeFinished(...),StopAnime(...);

SlgAnime* anime=actor->anime;
switch(actor->state){
case 0:
EventPlaceActor(actor);GetActorScreenOffset(pos,actor);SlgSetAnimeBank(anime,0);
anime->flags=2;SlgRestartActorAnime(actor,4);PauseAnime(anime->handle,1);
anime->field_1E=0;D_00B19D3C=0;actor->state=1;break;
case 1:
SlgSetAnimePos(anime,pos);SlgMoveAnime(anime->handle,pos);
PauseAnime(anime->handle,1);
if(D_00B19D3C==1){anime->flags=1;PauseAnime(anime->handle,0);actor->state=2;}break;
case 2:
SlgSetAnimePos(anime,pos);SlgMoveAnime(anime->handle,pos);
if(SlgIsAnimeFinished(anime)==1){StopAnime(&anime->handle);actor->state=3;}break;
}
}

/* The unit 0x52's proc: like 0x51's, on Kohran's unit (FindUnitActor(0, 5)), just behind it. */
void Map08Unit52Proc(SlgActor* actor, int* pos) {

int FindUnitActor(...),func_004CE3E0(...),EventPlaceActor(...),GetActorScreenOffset(...),SlgSetAnimeBank(...),SlgSetAnimeFlags(...),SlgRestartActorAnime(...),SlgSetAnimePos(...),SlgMoveAnime(...),SlgSetAnimeHandleDepth(...),SlgIsAnimeFinished(...),EventRemoveActors(...);
int func_004CE9E0(unsigned short);
SlgAnime* anime=actor->anime;
switch(actor->state) {
case 0:
func_004CE9E0(actor->unitType);
D_00B19D10=(SlgActor*)FindUnitActor(0,5);
actor->x=D_00B19D10->x;
actor->y=D_00B19D10->y;
EventPlaceActor(actor);func_004CE3E0(actor);GetActorScreenOffset(pos,actor);
SlgSetAnimeBank(anime,0);SlgSetAnimeFlags(anime,1);SlgRestartActorAnime(actor,4);
actor->state=1;
case 1:
actor->anime->depth=D_00B19D10->anime->depth-1;
SlgSetAnimePos(anime,pos);SlgMoveAnime(anime->handle,pos);
SlgSetAnimeHandleDepth(anime->handle,(int)anime->depth);
if(SlgIsAnimeFinished(anime)==1){EventRemoveActors(82);actor->state=2;}
}
}

/* The unit 0x50's proc: like 0x51's, just behind Sakura's unit. */
void Map08Unit50Proc(SlgActor* actor, int* pos) {

int FindUnitActor(...),func_004CE3E0(...),EventPlaceActor(...),GetActorScreenOffset(...),SlgSetAnimeBank(...),SlgSetAnimeFlags(...),SlgRestartActorAnime(...),SlgSetAnimePos(...),SlgMoveAnime(...),SlgSetAnimeHandleDepth(...),SlgIsAnimeFinished(...),EventRemoveActors(...);
SlgAnime* anime=actor->anime;
switch(actor->state) {
case 0:
D_00B19CDC=(SlgActor*)FindUnitActor(0,1);
actor->x=D_00B19CDC->x;
actor->y=D_00B19CDC->y;
func_004CE3E0(actor);EventPlaceActor(actor);GetActorScreenOffset(pos,actor);
SlgSetAnimeBank(anime,1);SlgSetAnimeFlags(anime,1);SlgRestartActorAnime(actor,4);
actor->state=1;
case 1:
actor->anime->depth=D_00B19CDC->anime->depth-1;
SlgSetAnimePos(anime,pos);SlgMoveAnime(anime->handle,pos);
SlgSetAnimeHandleDepth(anime->handle,(int)anime->depth);
if(SlgIsAnimeFinished(anime)==1){EventRemoveActors(80);actor->state=2;}
}
}

/* The unit 0x53's proc: blinks (fades out over 64 frames, in again, ...) while the SLG isn't changing its stage,
   until Map08Event103 sets D_00B19D40; its wait counts the steps. */
void Map08Unit53Proc(SlgActor* actor, int* pos){
int StopAnime(...),func_00519080(...),SlgSetAnimeAlpha(...);
SlgAnime* anime=actor->anime;
if(D_00B19D40 == 0){
func_00519080(actor,pos);
switch(anime->wait){
case 0:anime->userStartTime=anime->userNow;++anime->wait;break;
case 1:if(!(g_slgFlags&32)){if(anime->userFrames<64)SlgSetAnimeAlpha(anime,(64-anime->userFrames)*256/64);else{SlgSetAnimeAlpha(anime,0);++anime->wait;anime->userStartTime=anime->userNow;}}break;
case 2:if(!(g_slgFlags&32)){if(anime->userFrames<64)SlgSetAnimeAlpha(anime,anime->userFrames*256/64);else{SlgSetAnimeAlpha(anime,256);anime->userStartTime=anime->userNow;anime->wait=1;}}break;
}
}else StopAnime(&anime->handle);
}

/* The unit 0x54's proc: the same (until Map08Event104 sets D_00B19D44), drawn as if 0x3C pixels further down. */
void Map08Unit54Proc(SlgActor* actor, int* pos){
int StopAnime(...),func_00519080(...),SlgSetAnimeAlpha(...),SlgSetAnimeDepth(...);
SlgAnime* anime=actor->anime;
if(D_00B19D44 == 0){
func_00519080(actor,pos);
struct Pt{int x,y;};
struct Pt pt=*(struct Pt*)&actor->x;
pt.y+=0x3c0000;
SlgSetAnimeDepth(actor->anime,(int*)&pt);
switch(anime->wait){
case 0:anime->userStartTime=anime->userNow;++anime->wait;break;
case 1:if(!(g_slgFlags&32)){if(anime->userFrames<64)SlgSetAnimeAlpha(anime,(64-anime->userFrames)*256/64);else{SlgSetAnimeAlpha(anime,0);++anime->wait;anime->userStartTime=anime->userNow;}}break;
case 2:if(!(g_slgFlags&32)){if(anime->userFrames<64)SlgSetAnimeAlpha(anime,anime->userFrames*256/64);else{SlgSetAnimeAlpha(anime,256);anime->userStartTime=anime->userNow;anime->wait=1;}}break;
}
}else StopAnime(&anime->handle);
}

void Map08Unit57Proc(void) {
}

void Map08Event101(void)
{
  int func_004CF4D0(...);
  int func_004CF4F0(...);
  int SlgFadeFromBlack(...);
  int SlgGetTrust(...);
  int SlgSetEventFlag(...);
  int EventAddActors(...);
  int SlgGetMacroVar(...);
  int SlgIsFadeDone(...);
  int SlgEventDone(...);
  void Map08ApplyUnitStart(short);
  int r;

  switch(g_eventStep) {
  case 0:
    func_004CF4D0(0x22,0x100);
    func_004CF4F0(0,3);
    g_eventStep = 1;
    break;
  case 1:
    SlgFadeFromBlack(0x40);
    r = SlgGetTrust(1);
    if (r < 0x19) {
      SlgSetEventFlag(0x82);
    }
    D_00B19D40 = 0;
    D_00B19D44 = 0;
    EventAddActors(0x53);
    EventAddActors(0x54);
    EventAddActors(0x55);
    EventAddActors(0x56);
    EventAddActors(0x57);
    r = SlgGetMacroVar(0x51);
    Map08ApplyUnitStart(r);
    g_eventStep = 2;
    return;
  case 2:
    r = SlgIsFadeDone();
    if (r != 0) {
      g_eventStep = 3;
      return;
    }
    break;
  case 3:
    g_slgScrollHold = 1;
    SlgEventDone();
    return;
  }
}

/* The Flower Division's units 2-6 start the battle weakened: D_00523930 (hp at half its maximum), or D_00523920
   if the game's variable 0x51 is set. */
void Map08ApplyUnitStart(short alternative)
{
  int FindUnitActor(...);
  int SlgSetEventFlag(...);

  const Map08UnitStart *start = &D_00523930;
  if (alternative) start = &D_00523920;
  for (int i = 2; i <= 6; ++i) {
    SlgActor *actor = (SlgActor*)FindUnitActor(0, i);
    actor->unit.hp = (short)((actor->unit.maxHp * start->hpRate) >> 16);
    actor->unit.kiai = start->kiai;
    actor->unit.covers = start->field_08;
    actor->unit.heals = start->field_0C;
  }
  SlgSetEventFlag(0x191);
}

void Map08Event102(void)
{
  extern int D_00AF2390;
  int func_0047A310(...);
  int func_004CF4D0(...);
  int FindEventActorOf(...);
  int FindUnitActor(...);
  int SlgSetActorsFlag8(...);
  int SlgSetActorState(...);
  int func_0047AC10(...);
  int EventAddActors(...);
  int SlgPlaySe(...);
  int EventWait(...);
  int EventMessages(...);
  int func_004CF4F0(...);
  int SetEventActorStateOf(...);
  int EventScrollTo(...);
  int EventLoadBg(...);
  int EventFreeBg(...);
  int EventStopMusic(...);
  int SlgPlayBgm(...);
  extern short g_slgOrderCount;
  int SlgEventDone(...);
  int r;
  SlgActor* actor;
  switch(g_eventStep) {
  case 0:
    D_00AF2390 = 1;
    func_0047A310();
    g_eventStep = 1;
    break;
  case 1:
    r = func_004CF4D0(0x22,0x100);
    if (r == 1) {
      D_00B19D2C = (SlgActor*)FindEventActorOf(0x22,0x100);
      D_00B19CF0 = (SlgActor*)FindUnitActor(0,5);
      D_00B19D2C->unit.attackKind = ATTACK_NORMAL;
      D_00B19D2C->unit.targetIndex = D_00B19CF0->index;
      D_00B19D2C->unit.field_25 = 0;
      D_00B19CF0->flags = D_00B19CF0->flags | 1;
      SlgSetActorsFlag8();
      SlgSetActorState(D_00B19D2C,5);
      SlgSetActorState(D_00B19CF0,9);
      g_eventStep = 2;
      return;
    }
    break;
  case 2:
    if (D_00B19D2C->state == 0 || D_00B19D2C->state == 8) {
      func_0047AC10();
      D_00B19CF0->flags = D_00B19CF0->flags & ~1u;
      g_eventStep = 3;
      return;
    }
    break;
  case 3:
    EventAddActors(0x52);
    SlgPlaySe(0x87);
    g_eventStep = 4;
    return;
  case 4:
    r = EventWait(0x3c);
    if (r == 1) {
      g_eventStep = 5;
      return;
    }
    break;
  case 5:
    r = EventMessages(D_00523940);
    if (r == 1) {
      func_0047A310();
      g_eventStep = 6;
      return;
    }
    break;
  case 6:
    r = func_004CF4F0(0,3);
    if (r == 1) {
      actor = (SlgActor*)FindUnitActor(0,3);
      if (actor != 0) {
        SlgSetActorState(actor,5);
      }
      g_eventStep = 7;
      return;
    }
    break;
  case 7:
    r = EventWait(0x3c);
    if (r == 1) {
      g_eventStep = 8;
      return;
    }
    break;
  case 8:
    SetEventActorStateOf(0x22,0x100,0xf);
    g_eventStep = 9;
    return;
  case 9:
    r = EventWait(0x3c);
    if (r == 1) {
      g_eventStep = 10;
      return;
    }
    break;
  case 10:
    r = EventMessages(D_00523948);
    if (r == 1) {
      g_eventStep = 0xb;
      return;
    }
    break;
  case 0xb:
    r = EventScrollTo(0x3700000,0xc80000,0x80000);
    if (r == 1) {
      g_eventStep = 0xc;
      return;
    }
    break;
  case 0xc:
    g_eventStep = 0xd;
    return;
  case 0xd:
    EventLoadBg(0xcd);
    g_eventStep = 0xe;
    return;
  case 0xe:
    r = EventMessages(D_00523950);
    if (r == 1) {
      g_eventStep = 0xf;
      return;
    }
    break;
  case 0xf:
    EventFreeBg();
    SlgPlaySe(0x86);
    g_eventStep = 0x10;
    return;
  case 0x10:
    r = EventWait(0x3c);
    if (r == 1) {
      EventStopMusic();
      g_eventStep = 0x11;
      return;
    }
    break;
  case 0x11:
    r = EventMessages(D_0052395C);
    if (r == 1) {
      g_eventStep = 0x12;
      return;
    }
    break;
  case 0x12:
    SlgPlayBgm(0xd);
    g_eventStep = 0x13;
    return;
  case 0x13:
    r = EventScrollTo(0x1f00000,0x4700000,0x100000);
    if (r == 1) {
      g_eventStep = 0x14;
      return;
    }
    break;
  case 0x14:
    r = EventWait(0x1e);
    if (r == 1) {
      g_eventStep = 0x15;
      return;
    }
    break;
  case 0x15:
    r = EventScrollTo(0x1d80000,0x2800000,0x100000);
    if (r == 1) {
      g_eventStep = 0x16;
      return;
    }
    break;
  case 0x16:
    r = EventMessages(D_00523968);
    if (r == 1) {
      g_eventStep = 0x17;
      return;
    }
    break;
  case 0x17:
    r = EventScrollTo(0x1f00000,0x4700000,0x100000);
    if (r == 1) {
      g_eventStep = 0x18;
      return;
    }
    break;
  case 0x18:
    r = EventMessages(D_00523980);
    if (r == 1) {
      g_eventStep = 0x19;
      return;
    }
    break;
  case 0x19:
    r = EventScrollTo(0x3700000,0xc80000,0x80000);
    if (r == 1) {
      g_eventStep = 0x1a;
      return;
    }
    break;
  case 0x1a:
    r = EventMessages(D_0052398C);
    if (r == 1) {
      g_eventStep = 0x1b;
      return;
    }
    break;
  case 0x1b:
    g_slgScrollHold = 0;
    D_00AF2390 = 0;
    g_slgState.orderPlace = g_slgOrderCount;
    SlgEventDone();
    return;
  }
  return;
}

void Map08Event103(void)
{
  
  
  
  int SlgFindSideUnitTypeCellX(...),SlgSnapToCellHeightX(...),SlgFindSideUnitTypeCellY(...),SlgSnapToCellHeightY(...);
  int EventLoadAll(...),SlgPlaySe(...),EventScrollTo(...),SlgSnapToCellHeight(...),SlgPixelToCell(...),EventWait(...),SlgEventDone(...);
  int EventMessage(short, short);
  short a[2], b[2];
  int i;
  switch (g_eventStep) {
  case 0:
    D_00B19D14 = 0;
    for (i = 0; i <= 6; i++) {
      if (SlgFindSideUnitTypeCellX(0, i) == SlgSnapToCellHeightX(0x690, 0x378) &&
          SlgFindSideUnitTypeCellY(0, i) == SlgSnapToCellHeightY(0x690, 0x378)) {
        D_00B19D14 = i;
        break;
      }
    }
    g_eventStep = 1;
    break;
  case 1:
    if ((i = EventLoadAll("SEBE06.ALL")) == 1) {
      D_00B19D40 = i;
      SlgPlaySe(0xf8);
      g_eventStep = 2;
    }
    break;
  case 2:
    if (EventScrollTo(0x2d00000, 0x3780000, 0x100000) == 1) g_eventStep = 3;
    break;
  case 3:
    SlgPlaySe(0x100);
    D_00B19D38 = 1;
    SlgSnapToCellHeight(a, 0x3f0, 0x470);
    SlgPixelToCell(b, a[0], a[1]);
    g_slgState.mapCells[b[1]][b[0]] &= ~0x400;
    SlgSnapToCellHeight(a, 0x420, 0x450);
    SlgPixelToCell(b, a[0], a[1]);
    g_eventStep = 4;
    g_slgState.mapCells[b[1]][b[0]] &= ~0x400;
    break;
  case 4:
    if (EventWait(0x3c) == 1) g_eventStep = 5;
    break;
  case 5:
    if (EventMessage(D_00523998[D_00B19D14].face, D_00523998[D_00B19D14].message) == 1) g_eventStep = 6;
    break;
  case 6:
    SlgEventDone();
    break;
  }
}

void Map08Event104(void)
{
  
  
  
  int SlgFindSideUnitTypeCellX(...),SlgSnapToCellHeightX(...),SlgFindSideUnitTypeCellY(...),SlgSnapToCellHeightY(...);
  int EventLoadAll(...),SlgPlaySe(...),EventScrollTo(...),SlgSnapToCellHeight(...),SlgPixelToCell(...),EventWait(...),SlgEventDone(...);
  int EventMessage(short, short);
  short a[2], b[2];
  int i;
  switch (g_eventStep) {
  case 0:
    D_00B19D08 = 0;
    for (i = 0; i <= 6; i++) {
      if (SlgFindSideUnitTypeCellX(0, i) == SlgSnapToCellHeightX(0x278, 0x290) &&
          SlgFindSideUnitTypeCellY(0, i) == SlgSnapToCellHeightY(0x278, 0x290)) {
        D_00B19D08 = i;
        break;
      }
    }
    g_eventStep = 1;
    break;
  case 1:
    if ((i = EventLoadAll("SEBE06.ALL")) == 1) {
      D_00B19D44 = i;
      SlgPlaySe(0xf8);
      g_eventStep = 2;
    }
    break;
  case 2:
    if (EventScrollTo(0x4780000, 0x2a00000, 0x100000) == 1) g_eventStep = 3;
    break;
  case 3:
    SlgPlaySe(0x100);
    D_00B19D3C = 1;
    SlgSnapToCellHeight(a, 0x5a0, 0x390);
    SlgPixelToCell(b, a[0], a[1]);
    g_slgState.mapCells[b[1]][b[0]] &= ~0x400;
    SlgSnapToCellHeight(a, 0x5d0, 0x380);
    SlgPixelToCell(b, a[0], a[1]);
    g_eventStep = 4;
    g_slgState.mapCells[b[1]][b[0]] &= ~0x400;
    break;
  case 4:
    if (EventWait(0x3c) == 1) g_eventStep = 5;
    break;
  case 5:
    if (EventMessage(D_005239B8[D_00B19D08].face, D_005239B8[D_00B19D08].message) == 1) g_eventStep = 6;
    break;
  case 6:
    SlgEventDone();
    break;
  }
}

void Map08Event105(void)
{
  SlgActor *FindEventActor(int); int EventScrollTo(int,int,int);
  int EventMessages(const EventLine*); void EventFadeOutMusic(void); void SlgPlayBgm(int);
  void SlgEventDone(void);
  SlgActor *e;
  switch(g_eventStep) {
  case 0:
    EventFadeOutMusic();
    g_eventStep=1;
    return;
  case 1:
    e=FindEventActor(0x19);
    if(EventScrollTo(e->x-0x1400000,e->y-0xf00000,0x100000)==1) { g_eventStep=2; return; }
    break;
  case 2:
    if(EventMessages(D_005239D8)==1) { g_eventStep=3; return; }
    break;
  case 3:
    SlgPlayBgm(0x10);
    g_eventStep=4;
    return;
  case 4:
    if(EventMessages(D_005239E4)==1) { g_eventStep=5; return; }
    break;
  case 5:
    g_eventStep=6;
    return;
  case 6:
    SlgEventDone();
    return;
  }
}

void Map08Event106(void) {
  
  int Map08DestroyActorsOfType(...),SlgIsUnitTypeOut(...),EventWait(...);
  void SlgEventDone();
  switch(g_eventStep) {
  case 0:
    Map08DestroyActorsOfType(0x22);
    g_eventStep=1;
    return;
  case 1:
    g_eventStep=2;
    return;
  case 2:
    if(SlgIsUnitTypeOut(0x19)==1) g_eventStep=3;
    return;
  case 3:
    if(EventWait(0x12c)==1) g_eventStep=4;
    return;
  case 4:
    (*(int*)&g_slgScrollHold)=1;
    SlgEventDone();
  }
}

/* Sets every actor of a unit type that is in play to state 15 (Map08Event106: the type 0x22). */
void Map08DestroyActorsOfType(unsigned short type){int SlgSetActorState(...);short i=0;if((unsigned short)g_slgState.actorCount>i)do{SlgActor* actor=&g_slgState.actors[i];if(actor->step!=255&&type==(unsigned short)actor->unitType)SlgSetActorState(actor,15);++i;}while((int)i<(int)SLG_ACTOR_COUNT32);}

void Map08Event107(){
int EventFadeOutMusic(...),SlgIsCharacterOut(...),FindUnitActor(...),EventScrollTo(...),EventMessages(...),SlgPlayBgm(...),EventWait(...),EventSlideInBg(...),SlgFadeToBlack(...),SlgIsFadeDone(...),EventFreeBg(...),Map08ReplaceUnit(...),Map08ResetUnitPositions(...),EventStopMusic(...),SlgFadeFromBlack(...);
void SlgEventDone();void SlgStartGameWin();
SlgActor* p;
switch(g_eventStep){
case 0:EventFadeOutMusic();g_eventStep=SlgIsCharacterOut(0,1)==1?2:1;break;
case 1:p=(SlgActor*)FindUnitActor(0,1);if(EventScrollTo(p->x-0x1400000,p->y-0xf00000,0x80000)==1)g_eventStep=3;break;
case 2:p=(SlgActor*)FindUnitActor(0,0);
if(EventScrollTo(p->x-0x1400000,p->y-0xf00000,0x80000)==1)g_eventStep=3;break;
case 3:if(EventMessages(D_005239EC)==1){SlgPlayBgm(18);g_eventStep=4;}break;
case 4:if(EventWait(90)==1)g_eventStep=5;break;
case 5:if(EventMessages(D_005239F4)==1)g_eventStep=6;break;
case 6:g_eventStep=7;break;
case 7:if(EventSlideInBg(106))g_eventStep=8;break;
case 8:if(EventMessages(D_005239FC)==1)g_eventStep=9;break;
case 9:SlgFadeToBlack(64);g_eventStep=10;break;
case 10:if(SlgIsFadeDone())g_eventStep=11;break;
case 11:EventFreeBg();Map08ReplaceUnit(1,0);Map08ReplaceUnit(2,0);Map08ReplaceUnit(3,0);Map08ReplaceUnit(4,0);Map08ReplaceUnit(5,0);Map08ReplaceUnit(6,0);g_eventStep=12;break;
case 12:if(EventScrollTo(0x3500000,0x1300000,0x140000)==1){Map08ResetUnitPositions();g_eventStep=13;}break;
case 13:EventStopMusic();SlgFadeFromBlack(64);g_eventStep=14;break;
case 14:if(EventWait(60)==1)g_eventStep=15;break;
case 15:if(EventMessages(D_00523A04)==1)g_eventStep=16;break;
case 16:if(SlgIsFadeDone())g_eventStep=17;break;
case 17:if(EventMessages(D_00523A0C)==1)g_eventStep=18;break;
case 18:(*(int*)&g_slgScrollHold)=0;SlgEventDone();SlgStartGameWin();break;
}}
/* Puts a unit back on the map from the map's placements: unit a (if it is in play) is deleted, and the placements
   of the unit entry a + b made anew (Map08Event107: b 0, the units 1-6). */
void Map08ReplaceUnit(short a,short b){
int SlgIsCharacterOut(...),SlgNewActor(...),SlgPlaceActor(...);
if(SlgIsCharacterOut(0,a)==1){
EventDeleteUnit(0,a);
short s= a-(-b);
int i=0;SlgMapData* map=g_slgState.mapData;if(map->numUnits>(unsigned short)i){do{if(s==map->unitTable[map->units[i].unitEntry].unitType){int n=SlgNewActor(&map->units[i],i);SlgPlaceActor(&g_slgState.actors[n],&g_slgState.mapData->units[i]);map=g_slgState.mapData;}++i;}while(i<map->numUnits);}}}

/* Map08Event107: the Flower Division's units 0-6 put back where the battle's second half starts (the cells of
   D_0054F63C's pairs), facing down left. */
void Map08ResetUnitPositions(void) {
SlgActor *FindUnitActor(int,int);
void SlgTakeActorOffCell(SlgActor*),SlgTurnActor(SlgActor*,int),SlgSetActorState(SlgActor*,int),SlgSnapToCellHeight(short*,int,int);
void EventPlaceActor(SlgActor*),SlgPutActorOnCell(SlgActor*);
int i=0; int *t=(int*)(D_0054F63C+1); short p[2];
do { SlgActor *o=FindUnitActor(0,i); if(o) {
SlgTakeActorOffCell(o); SlgTurnActor(o,FACING_DOWN_LEFT); SlgSetActorState(o,0);SlgSnapToCellHeight(p,t[0]<<1,t[1]<<1);
int v[2]; v[0]=p[0]<<16;v[1]=p[1]<<16;o->x=v[0];o->y=v[1];
EventPlaceActor(o);SlgPutActorOnCell(o);
} i++;t+=2;}while((short)i<=6);
}
void Map08Event108(void)
{
    switch (g_eventStep) {
    case 0:
        func_004CF320();
        g_eventStep = 1;
        return;
    case 1:
        if (EventMessages(D_00523A24) == 1) g_eventStep = 2;
        return;
    case 2:
        if (func_004CF320() == 1) g_eventStep = 3;
        return;
    case 3:
        if (EventLips(0x277e, 300) == 1) g_eventStep = D_0054F678[D_00AF2584];
        return;
    case 4:
        g_eventStep = 5;
        return;
    case 5:
        if (EventMessages(D_00523A30) == 1) g_eventStep = 6;
        return;
    case 6:
        EventAddTrust(1, 2);
        SlgPlaySe(0x14);
        g_eventStep = 7;
        return;
    case 7:
        if (EventMessages(D_00523A3C) == 1) g_eventStep = 14;
        return;
    case 8:
        g_eventStep = 9;
        return;
    case 9:
        if (EventMessages(D_00523A50) == 1) g_eventStep = 10;
        return;
    case 10:
        EventAddTrust(1, -5);
        SlgPlaySe(0x15);
        g_eventStep = 11;
        return;
    case 11:
        if (EventMessages(D_00523A5C) == 1) g_eventStep = 14;
        return;
    case 12:
        g_eventStep = 13;
        return;
    case 13:
        if (EventMessages(D_00523A70) == 1) g_eventStep = 14;
        return;
    case 14:
        SlgEventDone();
        return;
    }
}

void Map08Event109(int a){
int PlayWaitMessages(...);

PlayWaitMessages(a,D_00523A80);
}

void Map08Event110(int a){
int PlayWaitMessages(...);

PlayWaitMessages(a,D_00523A8C);
}

void Map08Event111(int a){
int PlayWaitMessages(...);

PlayWaitMessages(a,D_00523A98);
}

void Map08Event112(int a){
int PlayWaitMessages(...);

PlayWaitMessages(a,D_00523AA4);
}

void Map08Event113(int a){
int PlayWaitMessages(...);

PlayWaitMessages(a,D_00523AB0);
}

void Map08Event114(){
extern short D_00AF5FB4,D_00AF5FAC;
int func_004CE9F0(...),FindUnitActor(...),EventLoadBin(...),EventLoadPcm(...),EventScrollTo(...),EventMessages(...),EventPlaySound(...),EventAddActors(...),EventWait(...),SlgEventDone(...);
SlgActor* p;
switch(g_eventStep){
case 0:func_004CE9F0(0x4f100);D_00B19D28=(SlgActor*)FindUnitActor(0,1);g_eventStep=1;break;
case 1:if(EventLoadBin("EVS08114.BIN",0x60c0000)==1){EventLoadPcm("AURA.PCM");g_eventStep=2;}break;
case 2:if(EventScrollTo(D_00B19D28->x-0x1400000,D_00B19D28->y-0xf00000,0x80000)==1)g_eventStep=3;break;
case 3:if(EventMessages(D_00523ABC)==1)g_eventStep=4;break;
case 4:if(EventLoadPcm("AURA.PCM")==1){EventPlaySound(0x132);EventAddActors(0x51);EventAddActors(0x50);g_eventStep=5;}break;
case 5:if(EventWait(0xb4)==1)g_eventStep=6;break;
case 6:p=(SlgActor*)FindUnitActor(0,1);
p->unit.hp=p->unit.maxHp;
p->unit.kiai=p->unit.maxKiai;
p->unit.heals=2;
if(g_slgState.actors[g_slgActorIndex].unit.kiai==g_slgState.actors[g_slgActorIndex].unit.maxKiai){D_00AF5FB4=0x13;D_00AF5FAC=-1;}
g_eventStep=7;break;
case 7:SlgEventDone();break;
}}

void Map08Event115(void)
{

int SlgGetEventFlag(...),EventMessages(...),SlgSetEventFlag(...);
void SlgEventDone();

switch(g_eventStep){
case 0:g_eventStep=(SlgGetEventFlag(0x82)!=1)+1;return;
case 1:if(EventMessages(D_00523AC8)==1)g_eventStep=3;return;
case 2:if(EventMessages(D_00523AD0)==1){SlgSetEventFlag(0x82);g_eventStep=3;}return;
case 3:SlgEventDone();return;
}
}

void Map08Event116(int a){
int PlayWaitMessages(...);

PlayWaitMessages(a,D_00523AE0);
}

void Map08Event117(int a){
int PlayWaitMessages(...);

PlayWaitMessages(a,D_00523AE8);
}

void Map08Event400(){
int FindUnitActor(...),EventScrollTo(...),EventMessages(...),SlgEventDone(...);
SlgActor* p;
switch(g_eventStep){
case 0:g_eventStep=1;break;
case 1:p=(SlgActor*)FindUnitActor(0,4);if(EventScrollTo(p->x-0x1400000,p->y-0xf00000,0x100000)==1)g_eventStep=2;break;
case 2:if(EventMessages(D_00523AF0)==1)g_eventStep=3;break;
case 3:p=(SlgActor*)FindUnitActor(0,5);if(EventScrollTo(p->x-0x1400000,p->y-0xf00000,0x100000)==1)g_eventStep=4;break;
case 4:if(EventMessages(D_00523AF8)==1)g_eventStep=5;break;
case 5:SlgEventDone();break;
}}

void Map08Event420(void)
{
  SlgActor *FindEventActor(int); int EventScrollTo(int,int,int); int EventMessages(const EventLine*); void SlgEventDone(void);
  void SlgUpdateTrustBonus(SlgActor*); int SlgPlaySe(int);
  SlgActor *e;
  switch (g_eventStep) {
  case 0:
    g_eventStep = 1;
    return;
  case 1:
    e = FindEventActor(0x19);
    if (EventScrollTo(e->x - 0x1400000, e->y - 0xf00000, 0x100000) == 1) { g_eventStep = 2; return; }
    break;
  case 2:
    if (EventMessages(D_00523B04) == 1) { g_eventStep = 3; return; }
    break;
  case 3:
    e = FindEventActor(0x19);
    if (e) {
      e->unit.field_08[0] = 8;
      e->unit.field_08[1] = 10;
      e->unit.field_08[2] = 3;
      SlgUpdateTrustBonus(e);
    }
    SlgPlaySe(0x1e);
    g_eventStep = 4;
    return;
  case 4:
    SlgEventDone();
    return;
  }
}

void Map08Event500(int a) {  int PlayUnitOutRemark(...); PlayUnitOutRemark(a,1,D_00523B0C); }

void Map08Event501(int a){void PlayUnitOutRemark(int,int,const EventLine*);PlayUnitOutRemark(a,2,D_00523B18);}

void Map08Event502(int a){void PlayUnitOutRemark(int,int,const EventLine*);PlayUnitOutRemark(a,3,D_00523B24);}

void Map08Event503(int a){void PlayUnitOutRemark(int,int,const EventLine*);PlayUnitOutRemark(a,4,D_00523B30);}

void Map08Event504(int a){void PlayUnitOutRemark(int,int,const EventLine*);PlayUnitOutRemark(a,6,D_00523B3C);}

void Map08Event505(int a){void PlayUnitOutRemark(int,int,const EventLine*);PlayUnitOutRemark(a,5,D_00523B48);}
void Map08Event600(int a){void PlayMostTrustedRemark(int,const EventLine*);PlayMostTrustedRemark(a,D_00523B54);}

void Map08Event601(int a) {  int PlayUnitRemark(...); PlayUnitRemark(a,1,D_00523B8C); }

void Map08Event602(int a){int PlayUnitRemark(...);PlayUnitRemark(a,2,D_00523BA0);}

void Map08Event603(int a){void PlayUnitRemark(int,int,const EventLine*);PlayUnitRemark(a,3,D_00523BB4);}

void Map08Event604(int a){void PlayUnitRemark(int,int,const EventLine*);PlayUnitRemark(a,4,D_00523BC8);}

void Map08Event605(int a){void PlayUnitRemark(int,int,const EventLine*);PlayUnitRemark(a,6,D_00523BDC);}

void Map08Event606(int a){int PlayUnitRemark(...);PlayUnitRemark(a,5,D_00523BF0);}
void Map08Event520(int a){PlayActorRemark(a,0x1e,0xd0a);}

void Map08Event521(int a){PlayActorRemark(a,0x4b,0xd0b);}

void Map08Event522(int a){PlayActorRemark(a,0x6f,0xd0c);}

void Map08Event523(int a){PlayActorRemark(a,0x9c,0xd0e);}

void Map08Event524(int a){PlayActorRemark(a,0x8a,0x96e);}

void Map08Event525(int a){PlayActorRemark(a,0xd2,0xd0d);}
void Map08Event530(int a){PlayMessageAddTrust(a,0x1e,0x7e8);}

void Map08Event531(int a){PlayMessageAddTrust(a,0x4b,0x7fe);}

void Map08Event532(int a){void PlayMessageAddTrust(int,int,int);PlayMessageAddTrust(a,0x6f,0x814);}

void Map08Event533(int a){void PlayMessageAddTrust(int,int,int);PlayMessageAddTrust(a,0x9c,0x82c);}

void Map08Event534(int a){void PlayMessageAddTrust(int,int,int);PlayMessageAddTrust(a,0x8a,0x859);}

void Map08Event535(int a){void PlayMessageAddTrust(int,int,int);PlayMessageAddTrust(a,0xd2,0x842);}

/* Map 08's scene: hands its events to the SLG's event check (SlgStartEvents) and its units' procs to SetEventActorProcs;
   EventPlayMusic first (with an id of the map's: unclear). */
void StartMap08Events(void)
{
    void EventPlayMusic(int);
    void SlgStartEvents(const EventEntry* events);
    void SetEventActorProcs(void (**procs)());
    EventPlayMusic(0x10);
    SlgStartEvents(g_map08Events);
    SetEventActorProcs(g_map08UnitProcs);
}

/* Map08Event500 again, word for word; no table names it (unclear what it was). */
void func_00505500(int a){
int PlayUnitOutRemark(...);

PlayUnitOutRemark(a,1,D_00523B0C);
}
