/* 57 functions from 0x005115F0 to 0x00514F70: map 02's battle scene (SAKURA2/MAP/MAP02; its scenes EVS02nnn) (g_map02Events; StartMap02Events starts them, Map02AddFixSprites is its callback), its script functions first. One original object: its data is its C's. */
#include "common.h"
#include "scene.h"
#include "slg.h"

int EventDeleteActor(void*);

int EventDeleteUnit(...);

extern "C" void PlayActorRemark(int,int,int);

extern "C" void PlayMessageAddTrust(int,int,int);

void Map02StartBob(int*);
void Map02Bob(SlgActor*);

int SlgSin(int);
struct Point_00512230 { int x, y; };

void Map02ShowActorAnime(SlgActor* actor, int* pos, short field1E);

int SlgSetAnimeBank(...);
int SlgRestartActorAnime(...);
int SlgSetAnimeDepth(...);
int SlgSetAnimeHandleDepth(...);

void Map02ShowActorAnime2(SlgActor* actor, int* pos, short field1E);

void Map02Event97(void);

extern "C" void PlayUnitOutRemark(int, int, const void*);

int AddFixSprites(void (*callback)(void));

void Map02Unit5CProc(SlgActor* actor, int* pos);
void Map02Unit50Proc(SlgActor* actor, int* pos);
void Map02Unit57Proc(SlgActor* actor, int* pos);
void Map02Unit58Proc(SlgActor* actor, int* pos);
void Map02Unit5AProc(SlgActor* actor, int* pos);
void Map02Unit5BProc(SlgActor* actor, int* pos);
void func_00512230(SlgActor* actor, int* pos);
void func_00512420(SlgActor* actor, int* pos);
void Map02Unit67Proc(SlgActor* actor, unsigned int pos);
void Map02Unit66Proc(SlgActor* actor, int* pos);
void Map02Event97(void);
void Map02Event98(int a);
void Map02Event99();
void Map02Event100(void);
void Map02Event101(void);
void Map02Event102();
void Map02Event103(void);
void Map02Event104(void);
void Map02Event105(void);
void Map02Event107(void);
void Map02Event108(void);
void Map02Event109(void);
void Map02Event110(void);
void Map02Event111(void);
void Map02Event112(void);
void Map02Event113(void);
void Map02Event114(void);
void Map02Event115(int a);
void Map02Event116(int a);
void Map02Event117(int a);
void Map02Event118(int unit);
void Map02Event120(void);
void Map02Event500(int arg);
void Map02Event501(int a);
void Map02Event502(int a);
void Map02Event505(int a);
void Map02Event600(int a);
void Map02Event601(int arg);
void Map02Event602(int a);
void Map02Event603(int a);
void Map02Event606(int a);
void Map02Event520(int a);
void Map02Event521(int a);
void Map02Event522(int a);
void Map02Event525(int a);
void Map02Event530(int a);
void Map02Event531(int a);
void Map02Event532(int a0);
void Map02Event535(int a);
void EventUnitPlayOnceOnCell();
void func_00518FE0();
void func_005191A0();
extern char D_0054B0F4[], D_0054B114[], D_0054B124[], D_0054B134[], D_0054B15C[], D_0054B16C[], D_0054B190[], D_0054B19C[], D_0054B1A8[], D_0054B1B4[], D_0054B1D8[], D_0054B1E4[], D_0054B1F0[], D_0054B218[], D_0054B23C[], D_0054B248[], D_0054B254[], D_0054B260[], D_0054B27C[], D_0054CE8C[], D_0054E2A4[], D_0054E2AC[], D_0054E52C[], D_0054E5B4[], D_0054E604[], D_0054ECB0[], D_0054FBB8[], D_0054FBD4[], D_0054FFE8[], D_00550470[], D_00550478[];   /* conditions of earlier scenes */

extern int g_eventStep;
/* Map02Unit66Proc's procs, by the unit's number + 1 (unclear why the first is none) */
void (*D_00550C14[3])(SlgActor*, int*) = {
    0,
    func_00512230,
    func_00512420,
};
short D_00550C20[18] = {
    -1, 0, -1, 0, -1, 0, -1, 0, -1, 0, -1, 0, -1, 0, -1, 0,
    -1, 0,
};
EventLine D_00550C44[2] = {
    {209, 20100}, {-1, 0},
};
EventLine D_00550C4C[3] = {
    {211, 20102}, {211, 20103}, {-1, 0},
};
EventLine D_00550C58[3] = {
    {210, 20105}, {210, 20106}, {-1, 0},
};
EventLine D_00550C64[5] = {
    {213, 20107}, {211, 20108}, {211, 20109}, {211, 20110}, {-1, 0},
};
EventLine D_00550C78[4] = {
    {212, 20111}, {212, 20112}, {209, 20113}, {-1, 0},
};
short g_map02Walkers[7] = {
    80, 81, 82, 83, 84, 85, 86,
};
EventLine D_00550C98[2] = {
    {254, 3013}, {-1, 0},
};
EventLine D_00550CA0[2] = {
    {256, 3014}, {-1, 0},
};
EventLine D_00550CA8[2] = {
    {209, 3015}, {-1, 0},
};
EventLine D_00550CB0[2] = {
    {29, 3016}, {-1, 0},
};
EventLine D_00550CB8[2] = {
    {255, 3017}, {-1, 0},
};
EventLine D_00550CC0[2] = {
    {255, 20042}, {-1, 0},
};
EventLine D_00550CC8[3] = {   /* Map02Event107 sets its first line (from D_00526514) */
    {0, 0}, {361, 20012}, {-1, 0},
};
void (*g_map02UnitProcs[27])() = {
    (void (*)())Map02Unit50Proc,
    (void (*)())Map02Unit50Proc,
    (void (*)())Map02Unit50Proc,
    (void (*)())Map02Unit50Proc,
    (void (*)())Map02Unit50Proc,
    (void (*)())Map02Unit50Proc,
    (void (*)())Map02Unit50Proc,
    (void (*)())Map02Unit57Proc,
    (void (*)())Map02Unit58Proc,
    (void (*)())Map02Unit58Proc,
    (void (*)())Map02Unit5AProc,
    (void (*)())Map02Unit5BProc,
    (void (*)())Map02Unit5CProc,
    (void (*)())Map02Unit5CProc,
    (void (*)())Map02Unit5CProc,
    (void (*)())Map02Unit5CProc,
    (void (*)())Map02Unit5CProc,
    (void (*)())func_00518FE0,
    (void (*)())func_00518FE0,
    (void (*)())func_00518FE0,
    (void (*)())func_00518FE0,
    (void (*)())func_00518FE0,
    (void (*)())Map02Unit66Proc,
    (void (*)())Map02Unit67Proc,
    (void (*)())EventUnitPlayOnceOnCell,
    (void (*)())func_005191A0,
    0,
};
int D_00550D40[6] = {
    4, 105, 20447728, 32, 0, 0,
};
/* (the conditions are char arrays: see text_004E1350) */
char D_00550D58[] = "!NU(UHW)&HGU(GBO,UHW,0)|HP(IOG,0);";
char D_00550D7C[] = "NP(IMR())|(!NU(UHW)&HGU(GBO,UHW,0))|HP(IOG,0);";
char D_00550DAC[] = "FAD(17)=1;";
char D_00550DB8[] = "FGU(GBO,UHW);";
char D_00550DC8[] = "F(198);";
char D_00550DD0[] = "HGU(GBO,UHW,0);";
char D_00550DE0[] = "F(107);";
char D_00550DE8[] = "NU(UJD);";
char D_00550DF4[] = "F(103)&F(197);";
char D_00550E04[] = "M(MAD)&(RI(IKO)>=25);";
char D_00550E1C[] = "RI(IKO)<25;";
/* Map02Unit50Proc's units (0x50-0x56): the velocity each walks off with, 16.16 per frame, by its number (character) */
const int g_map02WalkVelocity[7][2] = {
    {-2 << 16, -1 << 16}, {-2 << 16, 1 << 16}, {-2 << 16, 1 << 16}, {-2 << 16, -1 << 16},
    {2 << 16, -1 << 16}, {2 << 16, 1 << 16}, {2 << 16, 1 << 16},
};
/* Map02Unit67Proc's units: where each starts, 16.16 from the point D_00B2FD94/96, by its number */
const int D_00526440[5][2] = {
    {0, 0}, {-312 << 16, -208 << 16}, {312 << 16, 208 << 16}, {312 << 16, -208 << 16}, {-312 << 16, 208 << 16},
};
const short D_00526468[8] = {
    361, 15000, 209, 15001, 361, 15002, -1, 0,
};
const EventLine D_00526478[5] = {
    {110, 20000}, {213, 20041}, {11, 20001}, {110, 20115}, {-1, 0},
};
const EventLine D_0052648C[2] = {
    {110, 20116}, {-1, 0},
};
const EventLine D_00526494[2] = {
    {110, 20117}, {-1, 0},
};
const EventLine D_0052649C[2] = {
    {11, 20118}, {-1, 0},
};
const EventLine D_005264A4[3] = {
    {12, 3018}, {114, 3019}, {-1, 0},
};
const EventLine D_005264B0[2] = {
    {78, 3020}, {-1, 0},
};
const EventLine D_005264B8[2] = {
    {256, 3021}, {-1, 0},
};
const EventLine D_005264C0[6] = {
    {13, 3022}, {254, 3023}, {13, 3024}, {254, 3025}, {254, 3026}, {-1, 0},
};
const EventLine D_005264D8[2] = {
    {254, 3027}, {-1, 0},
};
const EventLine D_005264E0[2] = {
    {15, 20002}, {-1, 0},
};
const EventLine D_005264E8[3] = {
    {110, 20003}, {361, 20040}, {-1, 0},
};
const EventLine D_005264F4[2] = {
    {209, 20130}, {-1, 0},
};
const EventLine D_005264FC[2] = {
    {15, 20131}, {-1, 0},
};
const EventLine D_00526504[2] = {
    {209, 20132}, {-1, 0},
};
const EventLine D_0052650C[2] = {
    {210, 20006}, {-1, 0},
};
const short D_00526514[10] = {
    13, 20007, 31, 20008, 2, 20009, 3, 20010, 5, 20011,
};
const EventLine D_00526528[3] = {
    {361, 20013}, {15, 20014}, {-1, 0},
};
const EventLine D_00526534[5] = {
    {12, 20015}, {75, 20016}, {361, 20017}, {11, 20018}, {-1, 0},
};
const EventLine D_00526548[4] = {
    {18, 20019}, {216, 20020}, {361, 20021}, {-1, 0},
};
const short D_00526558[4] = {
    209, 20022, 11, 20023,
};
const EventLine D_00526560[4] = {
    {11, 20024}, {361, 20025}, {15, 20026}, {-1, 0},
};
const short D_00526570[4] = {
    213, 20027, 15, 20028,
};
const short D_00526578[4] = {
    74, 20029, 13, 20030,
};
const short D_00526580[4] = {
    110, 20032, 11, 20033,
};
const short D_00526588[4] = {
    110, 20035, -1, 0,
};
const short D_00526590[4] = {
    110, 20036, -1, 0,
};
const short D_00526598[4] = {
    110, 20037, -1, 0,
};
const short D_005265A0[6] = {
    210, 20038, 12, 20039, -1, 0,
};
const EventLine D_005265AC[3] = {
    {29, 20120}, {29, 20121}, {-1, 0},
};
const EventLine D_005265B8[2] = {
    {31, 20123}, {-1, 0},
};
const EventLine D_005265C0[3] = {
    {29, 20124}, {30, 20125}, {-1, 0},
};
const EventLine D_005265CC[3] = {
    {31, 20126}, {32, 20127}, {-1, 0},
};
const EventLine D_005265D8[4] = {
    {29, 20124}, {30, 20128}, {29, 20129}, {-1, 0},
};
const EventLine D_005265E8[3] = {
    {36, 2029}, {36, 2027}, {31, 2028},
};
const EventLine D_005265F4[3] = {
    {81, 2051}, {81, 2049}, {76, 2050},
};
const EventLine D_00526600[3] = {
    {117, 2073}, {117, 2071}, {112, 2072},
};
const EventLine D_0052660C[3] = {
    {216, 2119}, {216, 2117}, {216, 2118},
};
const EventLine D_00526618[14] = {
    {0, 0}, {0, 0}, {30, 2025}, {30, 2026}, {75, 2047}, {75, 2048}, {111, 2069}, {111, 2070}, {156, 2093},
    {156, 2094}, {210, 2115}, {210, 2116}, {138, 2138}, {138, 2139},
};
const EventLine D_00526650[5] = {
    {36, 2023}, {30, 2022}, {29, 2019}, {29, 2020}, {29, 2021},
};
const EventLine D_00526664[5] = {
    {81, 2045}, {75, 2044}, {74, 2041}, {75, 2042}, {74, 2043},
};
const EventLine D_00526678[5] = {
    {117, 2067}, {111, 2066}, {110, 2063}, {110, 2064}, {110, 2065},
};
const EventLine D_0052668C[5] = {
    {216, 2113}, {210, 2112}, {209, 2109}, {209, 2110}, {209, 2111},
};
const EventEntry g_map02Events[40] = {
    {2097, 0x8000, "", D_00550E1C, {97, 98}, "", {97, 98}, {0, 0}, Map02Event97},
    {2098, 0x2, "", D_00550E04, {103, 98}, "", {98, 0}, {0, 0}, (void (*)())Map02Event98},
    {2099, 0x8, D_0054E52C, D_0054FBB8, {99, 0}, "", {99, 0}, {0, 0}, Map02Event99},
    {2100, 0x8000, "", "", {100, 0}, "", {100, 0}, {0, 0}, Map02Event100},
    {2101, 0x8000, D_0054FFE8, "", {101, 0}, "", {101, 0}, {0, 0}, Map02Event101},
    {2102, 0x8000, D_0054E2AC, "", {102, 0}, "", {102, 0}, {0, 0}, Map02Event102},
    {2103, 0x8000, "", D_0054E604, {103, 0}, "", {103, 0}, {0, 0}, Map02Event103},
    {2104, 0x4, D_00550DF4, "", {104, 0}, "", {104, 0}, {0, 0}, Map02Event104},
    {2105, 0x8, "", D_0054FBB8, {105, 0}, D_00550DE8, {105, 0}, {0, 0}, Map02Event105},
    {2107, 0x4, D_0054E5B4, "", {107, 0}, "", {107, 0}, {0, 0}, Map02Event107},
    {2108, 0x8000, D_00550DE0, D_00550DD0, {108, 0}, "", {108, 0}, {0, 0}, Map02Event108},
    {2109, 0x8000, D_00550DC8, "", {109, 0}, "", {109, 0}, {0, 0}, Map02Event109},
    {2110, 0x4, D_00550DE0, D_00550DB8, {110, 0}, "", {110, 0}, {0, 0}, Map02Event110},
    {2111, 0x4, D_0054CE8C, D_00550DB8, {111, 0}, "", {111, 0}, {0, 0}, Map02Event111},
    {2112, 0x4, D_00550478, D_00550DB8, {112, 0}, "", {112, 0}, {0, 0}, Map02Event112},
    {2113, 0x4, D_00550470, D_00550DB8, {113, 0}, "", {113, 0}, {0, 0}, Map02Event113},
    {2114, 0x4, D_0054FBD4, D_00550DB8, {114, 0}, "", {114, 0}, {0, 0}, Map02Event114},
    {2115, 0x2, "", D_0054B27C, {103, 0}, "", {0, 0}, {0, 0}, (void (*)())Map02Event115},
    {2116, 0x2, D_0054ECB0, D_0054B27C, {107, 0}, "", {0, 0}, {0, 0}, (void (*)())Map02Event116},
    {2117, 0x2, D_00550DE0, D_0054B27C, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map02Event117},
    {2118, 0x4, "", D_0054B1B4, {118, 0}, "", {118, 0}, {0, 0}, (void (*)())Map02Event118},
    {2120, 0x8, D_0054E2A4, D_00550DAC, {120, 0}, "", {120, 0}, {0, 0}, Map02Event120},
    {2500, 0x8000, "", D_0054B260, {500, 0}, D_0054B254, {500, 0}, {0, 0}, (void (*)())Map02Event500},
    {2501, 0x8000, "", D_0054B248, {501, 0}, D_0054B254, {501, 0}, {0, 0}, (void (*)())Map02Event501},
    {2502, 0x8000, "", D_0054B23C, {502, 0}, D_0054B254, {502, 0}, {0, 0}, (void (*)())Map02Event502},
    {2505, 0x8000, "", D_0054B218, {505, 0}, D_0054B254, {505, 0}, {0, 0}, (void (*)())Map02Event505},
    {2520, 0x4, "", D_0054B1F0, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map02Event520},
    {2521, 0x4, "", D_0054B1E4, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map02Event521},
    {2522, 0x4, "", D_0054B1D8, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map02Event522},
    {2525, 0x4, "", D_0054B1B4, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map02Event525},
    {2530, 0x10, "", D_0054B1A8, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map02Event530},
    {2531, 0x10, "", D_0054B19C, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map02Event531},
    {2532, 0x10, "", D_0054B190, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map02Event532},
    {2535, 0x10, "", D_0054B16C, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map02Event535},
    {2600, 0x8, "", D_0054B15C, {0, 0}, D_00550D7C, {0, 0}, {0, 0}, (void (*)())Map02Event600},
    {2601, 0x8, "", D_0054B134, {0, 0}, D_00550D58, {0, 0}, {0, 0}, (void (*)())Map02Event601},
    {2602, 0x8, "", D_0054B124, {0, 0}, D_00550D58, {0, 0}, {0, 0}, (void (*)())Map02Event602},
    {2603, 0x8, "", D_0054B114, {0, 0}, D_00550D58, {0, 0}, {0, 0}, (void (*)())Map02Event603},
    {2606, 0x8, "", D_0054B0F4, {0, 0}, D_00550D58, {0, 0}, {0, 0}, (void (*)())Map02Event606},
    {0, 0, 0, 0, {0, 0}, 0, {0, 0}, {0, 0}, 0},
};

int D_00B2FC98 = 0;
int D_00B2FC9C = 0;
int D_00B2FCA0[8] = {0};   /* (nothing refers to it by its address) */
int D_00B2FCC0 = 0;
int D_00B2FCC4 = 0;
int D_00B2FCC8[2] = {0};   /* (nothing refers to it by its address) */
int D_00B2FCD0 = 0;
int D_00B2FCD4 = 0;
int D_00B2FCD8 = 0;
int D_00B2FCDC = 0;
int D_00B2FCE0 = 0;
int D_00B2FCE4 = 0;   /* (nothing refers to it by its address) */
int D_00B2FCE8 = 0;
int D_00B2FCEC = 0;
int D_00B2FCF0 = 0;
short D_00B2FCF4 = 0;
int D_00B2FCF8 = 0;
int D_00B2FCFC = 0;
int D_00B2FD00 = 0;
int D_00B2FD04 = 0;
int g_map02BobX = 0;
int g_map02BobY = 0;
short g_map02BobPhase = 0;
unsigned char D_00B2FD12 = 0;
short D_00B2FD14 = 0;
int D_00B2FD18 = 0;
int D_00B2FD1C = 0;
int D_00B2FD20 = 0;
char D_00B2FD24 = 0;
int D_00B2FD28 = 0;
int D_00B2FD2C = 0;
char D_00B2FD30 = 0;
char D_00B2FD31 = 0;   /* (nothing refers to it by its address) */
short D_00B2FD32 = 0;   /* (nothing refers to it by its address) */
int D_00B2FD34 = 0;   /* (nothing refers to it by its address) */
int D_00B2FD38 = 0;
int D_00B2FD3C = 0;
unsigned char D_00B2FD40 = 0;
int D_00B2FD44 = 0;
int D_00B2FD48 = 0;   /* (nothing refers to it by its address) */
int D_00B2FD4C = 0;
unsigned char D_00B2FD50 = 0;
short D_00B2FD52 = 0;
int D_00B2FD54[5] = {0};   /* (nothing refers to it by its address) */
int D_00B2FD68 = 0;
int D_00B2FD6C = 0;
short D_00B2FD70[2] = {0};
char D_00B2FD74 = 0;
int D_00B2FD78 = 0;
int D_00B2FD7C = 0;
int D_00B2FD80 = 0;   /* (nothing refers to it by its address) */
int D_00B2FD84 = 0;
int D_00B2FD88 = 0;
int D_00B2FD8C = 0;
int D_00B2FD90 = 0;   /* (nothing refers to it by its address) */
short D_00B2FD94 = 0;
short D_00B2FD96 = 0;
int D_00B2FD98 = 0;   /* (nothing refers to it by its address) */
int D_00B2FD9C = 0;
int D_00B2FDA0[2] = {0};   /* (nothing refers to it by its address) */

void Map02Unit5CProc(SlgActor* actor, int* pos)
{
    int func_004CE3E0(...), EventPlaceActor(...), GetActorScreenOffset(...), SlgSetAnimeHandleDepth(...), EventUnitPlayOnce(...);
    if (!actor->state) {
        func_004CE3E0(actor);
        EventPlaceActor(actor);
        GetActorScreenOffset(pos, actor);
    }
    actor->anime->depth = (short)(-1 - ((actor->y / 2) >> 16));
    SlgSetAnimeHandleDepth(actor->anime->handle, (int)actor->anime->depth);
    EventUnitPlayOnce(actor, pos);
}

void Map02Unit50Proc(SlgActor* actor, int* pos)
{
    int SlgMoveAnime(...);
    int GetGameTime(...);
    int EventPlaceActor(...);
    int StopAnime(...);
    int PauseAnime(...);
    int SlgRestartActorAnime(...);
    int SlgSnapToCell(...);
    int SlgSnapToCellHeight(...);
    SlgAnime* anime = actor->anime;
    int elapsed;
    short x, y;
    short t1[2], t2[2];
    switch (actor->state) {
    case 0:
        SlgRestartActorAnime(actor, 4);
        anime->wait = 0x1e;
        anime->flags &= 0xfd;
        PauseAnime(anime->handle, 1);
        x = (short)(actor->x >> 16);
        y = (short)(actor->y >> 16);
        SlgSnapToCell(t1, x, y);
        SlgSnapToCellHeight(t2, x, y);
        actor->y += ((int)t2[1] - (int)t1[1]) << 16;
        EventPlaceActor(actor);
        actor->state = 1;
        actor->moveStart = GetGameTime();
        break;
    case 1:
        SlgMoveAnime(anime->handle, pos);
        EventPlaceActor(actor);
        elapsed = (GetGameTime() < actor->moveStart ? GetGameTime() : GetGameTime()) - actor->moveStart;
        if ((int)anime->wait > elapsed * 60 / 1000) break;
        PauseAnime(anime->handle, 0);
        actor->moveFrom[0] = actor->x;
        actor->state = 2;
        actor->moveFrom[1] = actor->y;
        actor->moveStart = GetGameTime();
        break;
    case 2:
        SlgMoveAnime(anime->handle, pos);
        elapsed = (GetGameTime() < actor->moveStart ? GetGameTime() - actor->moveStart : GetGameTime() - actor->moveStart) * 60 / 1000;
        actor->x = g_map02WalkVelocity[actor->character][0] * elapsed + actor->moveFrom[0];
        actor->y = g_map02WalkVelocity[actor->character][1] * elapsed + actor->moveFrom[1];
        EventPlaceActor(actor);
        if (actor->height == 0) {
            StopAnime(&actor->anime->handle);
            actor->state = 3;
        }
        break;
    }
}
void Map02Unit57Proc(SlgActor* actor, int* pos)
{
 int SlgSetAnimeFlags(...),SlgRestartActorAnime(...),SlgGetEventFlag(...),SlgMoveAnime(...),SlgScaleAnime(...),SlgFxMul(...),GetGameTime(...);
 SlgAnime* anime=actor->anime;
 int elapsed,steps,i;
 switch(actor->state){
 case 0:SlgSetAnimeFlags(anime,0);SlgRestartActorAnime(actor,4);D_00B2FD1C=65536;D_00B2FD18=65536;
 if(!SlgGetEventFlag(102))actor->state=1;
 else {actor->x=0x1ec0000;actor->y=0xA00000;actor->state=6;}Map02StartBob(&actor->x);return;
 case 1:anime->field_1E=0;SlgMoveAnime(anime->handle,pos);Map02Bob(actor);if(D_00B2FD40==1){actor->state=2;actor->anime->userStartTime=GetGameTime();D_00B2FD68=D_00B2FD18;D_00B2FD6C=D_00B2FD1C;D_00B2FCEC=anime->wait;}return;
 case 2:
 if((unsigned)GetGameTime()<(unsigned)actor->anime->userStartTime)elapsed=GetGameTime()-(unsigned)actor->anime->userStartTime;else elapsed=GetGameTime()-(unsigned)actor->anime->userStartTime;
 steps=elapsed*60/1000;anime->wait=D_00B2FCEC;D_00B2FD18=D_00B2FD68;D_00B2FD1C=D_00B2FD6C;
 for(i=0;i<steps;++i){anime->wait+=512;{int speed=anime->wait;int x=D_00B2FD18-(speed<<1);int y=D_00B2FD1C+(speed<<4);D_00B2FD18=x;D_00B2FD1C=y;}anime->field_1E=0;if(D_00B2FD18<=8192)break;}
 pos[1]+=SlgFxMul(D_00B2FD1C,-524288);SlgMoveAnime(anime->handle,pos);SlgScaleAnime(anime->handle,&D_00B2FD18);
 if(D_00B2FD18<=8192){D_00B2FD40=2;actor->state=3;}return;
 case 3:if(D_00B2FD40==3)actor->state=4;return;
 case 4:actor->y=0xA00000;actor->x=0x1ec0000;Map02StartBob(&actor->x);actor->state=5;D_00B2FD68=D_00B2FD18;D_00B2FD6C=D_00B2FD1C;D_00B2FCEC=anime->wait;actor->anime->userStartTime=GetGameTime();return;
 case 5:
 if((unsigned)GetGameTime()<(unsigned)actor->anime->userStartTime)elapsed=GetGameTime()-(unsigned)actor->anime->userStartTime;else elapsed=GetGameTime()-(unsigned)actor->anime->userStartTime;
 steps=elapsed*60/1000;anime->wait=D_00B2FCEC;D_00B2FD18=D_00B2FD68;D_00B2FD1C=D_00B2FD6C;
 for(i=0;i<steps;++i){{int speed=anime->wait;D_00B2FD18+=speed*2;D_00B2FD1C-=(speed<<4);}anime->wait+=-512;anime->field_1E=0;if(D_00B2FD18>=65536)break;}
 pos[1]+=SlgFxMul(D_00B2FD1C,-524288);SlgMoveAnime(anime->handle,pos);SlgScaleAnime(anime->handle,&D_00B2FD18);
 if(D_00B2FD18>=65536){D_00B2FD40=4;actor->state=6;}return;
 case 6:anime->field_1E=D_00B2FD40!=5?0:0x6000;SlgMoveAnime(anime->handle,pos);Map02Bob(actor);return;
 }
}

/* Map02Unit57Proc's actor bobs up and down about a point: this sets the point (from its position) and the phase. */
void Map02StartBob(int* xy) {
    g_map02BobX = ((short)(xy[0] >> 16) + 1) << 16;
    g_map02BobY = ((short)(xy[1] >> 16) + 1) << 16;
    g_map02BobPhase = 0;
}
/* A step of the bob: the phase on (512 a turn), the actor's y about the point. */
void Map02Bob(SlgActor* actor)
{
short phase;
phase=(short)((*(int *)&g_map02BobPhase-4)&0x1ff);   /* (g_map02BobPhase read as 32 bits, as the game's) */
g_map02BobPhase=phase;
actor->y=g_map02BobY+SlgSin(phase)*8;
}

void Map02Unit58Proc(SlgActor* actor, int* pos){
int SlgSetAnimeFlags(...),SlgRestartActorAnime(...),SlgSetAnimeHandleDepth(...),SlgMoveAnime(...),GetGameTime(...),StopAnime(...);

SlgAnime* anime=actor->anime;int t,i;
switch(actor->state){
case 0:SlgSetAnimeFlags(anime,0);SlgRestartActorAnime(actor,4);D_00B2FD52=-((actor->y/2)>>16);actor->state=1;
case 1:anime->field_1E=1;anime->depth=D_00B2FD52;SlgSetAnimeHandleDepth(anime->handle,(int)D_00B2FD52);SlgMoveAnime(anime->handle,pos);
if(D_00B2FD12==1){D_00B2FD84=0x4000;actor->state=2;D_00B2FD2C=D_00B2FD84;actor->moveFrom[0]=actor->x;actor->moveFrom[1]=actor->y;actor->moveStart=GetGameTime();}break;
case 2:
t=GetGameTime()>=actor->moveStart?GetGameTime()-actor->moveStart:GetGameTime()-actor->moveStart;t=t*60/1000;
actor->x=actor->moveFrom[0];actor->y=actor->moveFrom[1];D_00B2FD84=D_00B2FD2C;
for(i=0;i<t;++i){
D_00B2FD84+=128;
if(D_00B2FD84>=32768){D_00B2FD84=32768;actor->moveFrom[0]=actor->x;actor->state=3;actor->moveFrom[1]=actor->y;actor->moveStart=GetGameTime();}
actor->y+=D_00B2FD84;
}
case 3:
if(actor->state==3){
t=GetGameTime()>=actor->moveStart?GetGameTime()-actor->moveStart:GetGameTime()-actor->moveStart;
actor->y=t*60/1000*D_00B2FD84+actor->moveFrom[1];
}
anime->depth=D_00B2FD52;SlgSetAnimeHandleDepth(anime->handle,(int)D_00B2FD52);SlgMoveAnime(anime->handle,pos);
if(actor->y>0x44e0000){StopAnime(&anime->handle);D_00B2FD12=0;actor->state=4;}
}
}
void Map02Unit5AProc(SlgActor* actor, int* pos) {
    int SlgSetAnimeBank(...); int SlgRestartActorAnime(...); int SlgSetAnimeHandleDepth(...); int SlgMoveAnime(...); int SlgScaleAnime(...); int GetGameTime(...); SlgAnime* anime=actor->anime; int ticks,i;
 switch(actor->state) {
 case 0: SlgSetAnimeBank(anime,1); D_00B2FCF4=1-(short)((actor->y/2)>>16); actor->state=1;
 case 1: if(D_00B2FD30==1) {SlgRestartActorAnime(actor,4); D_00B2FD88=8192; D_00B2FCF8=256; D_00B2FCFC=256; actor->state=2; D_00B2FCC0=D_00B2FCF8; D_00B2FCC4=D_00B2FCFC; D_00B2FCF0=D_00B2FD88; actor->moveStart=GetGameTime(); SlgScaleAnime(anime->handle,&D_00B2FCF8);} break;
 case 2: anime->field_1E=1; anime->depth=D_00B2FCF4; SlgSetAnimeHandleDepth(anime->handle,(int)D_00B2FCF4); SlgMoveAnime(anime->handle,pos); SlgScaleAnime(anime->handle,&D_00B2FCF8);
 ticks=GetGameTime()>=actor->moveStart?GetGameTime()-actor->moveStart:GetGameTime()-actor->moveStart;
 ticks=ticks*60/1000; D_00B2FCFC=D_00B2FCC4; D_00B2FCF8=D_00B2FCC0; D_00B2FD88=D_00B2FCF0;
 for(i=0;i<ticks;++i) {D_00B2FCF8+=D_00B2FD88;D_00B2FCFC+=D_00B2FD88; if(D_00B2FCF8>=65536) {D_00B2FCF8-=D_00B2FD88;D_00B2FCFC-=D_00B2FD88;SlgScaleAnime(anime->handle,&D_00B2FCF8);actor->state=3;D_00B2FD30=2;return;}D_00B2FD88-=256;} break;
 case 3: anime->depth=D_00B2FCF4;SlgSetAnimeHandleDepth(anime->handle,(int)D_00B2FCF4);Map02ShowActorAnime(actor,pos,1);if(D_00B2FD30==3){actor->state=4;D_00B2FCC0=D_00B2FCF8;D_00B2FCC4=D_00B2FCFC;D_00B2FCF0=D_00B2FD88;actor->moveStart=GetGameTime();}break;
 case 4: anime->field_1E=1;anime->depth=D_00B2FCF4;SlgMoveAnime(anime->handle,pos);SlgScaleAnime(anime->handle,&D_00B2FCF8);
 ticks=GetGameTime()>=actor->moveStart?GetGameTime()-actor->moveStart:GetGameTime()-actor->moveStart;
 ticks=ticks*60/1000;D_00B2FCFC=D_00B2FCC4;D_00B2FD88=D_00B2FCF0;D_00B2FCF8=D_00B2FCC0;
 for(i=0;i<ticks;++i){D_00B2FCF8-=D_00B2FD88;D_00B2FCFC-=D_00B2FD88;D_00B2FD88+=256;if(D_00B2FD88<=0)D_00B2FD88=256;if(D_00B2FCF8<=256){actor->state=5;D_00B2FD30=4;break;}}break;
 }
}

/* The anime's field_1E set, then shown at pos. */
void Map02ShowActorAnime(SlgActor* actor, int* pos, short field1E)
{
  int SlgMoveAnime(...);
  SlgAnime* anime = actor->anime;
  anime->field_1E = field1E;
  SlgMoveAnime(anime->handle, pos);
}

void Map02Unit5BProc(SlgActor* actor, int* pos) {
    int Map02PlayActorAnime(...);
    Map02PlayActorAnime(actor, pos, 2, 3);
}
/* Plays the anime's bank `bank` (from state 0), its depth one less than its place's, field_1E set to `field1E`. */
void Map02PlayActorAnime(SlgActor* actor, int* pos, int bank, int field1E) {
SlgAnime* anime=actor->anime;
switch(actor->state) { case 0: SlgSetAnimeBank(anime,bank); SlgRestartActorAnime(actor,4); actor->state=1; case 1: SlgSetAnimeDepth(anime,&actor->x); --anime->depth; SlgSetAnimeHandleDepth(anime->handle,(int)anime->depth); Map02ShowActorAnime(actor,pos,field1E); }
}
void func_00512230(SlgActor* actor, int* pos) {

int func_004CE3E0(...); int EventPlaceActor(...); int GetGameTime(...); int SlgMoveAnime(...); int SlgScaleAnime(...);
SlgAnime* anime=actor->anime; int ticks,i;
switch(actor->state) {
case 0: actor->x=(int)D_00B2FD94<<16; actor->y=(int)D_00B2FD96<<16;func_004CE3E0(actor);EventPlaceActor(actor);anime->flags=0;actor->state=1;
case 1: if(D_00B2FD74==1){Point_00512230 v;v.x=256;v.y=256;*(Point_00512230*)&D_00B2FCD8=v;D_00B2FD28=8192;*(Point_00512230*)&D_00B2FCD0=*(Point_00512230*)&D_00B2FCD8;D_00B2FD4C=D_00B2FD28;actor->moveStart=GetGameTime();actor->state=2;anime->field_1E=0x6000;SlgRestartActorAnime(actor,4);SlgScaleAnime(anime->handle,&D_00B2FCD8);}break;
case 2: anime->field_1E=0x6000;SlgMoveAnime(anime->handle,pos);SlgScaleAnime(anime->handle,&D_00B2FCD8);
ticks=GetGameTime()>=actor->moveStart?GetGameTime()-actor->moveStart:GetGameTime()-actor->moveStart;
ticks=ticks*60/1000;D_00B2FCDC=D_00B2FCD4;D_00B2FCD8=D_00B2FCD0;D_00B2FD28=D_00B2FD4C;
for(i=0;i<ticks;++i){D_00B2FCD8+=D_00B2FD28;D_00B2FCDC+=D_00B2FD28;if(D_00B2FCD8>=65536){D_00B2FCD8-=D_00B2FD28;D_00B2FCDC-=D_00B2FD28;actor->state=3;D_00B2FD74=2;return;}D_00B2FD28-=256;}break;
case 3:Map02ShowActorAnime2(actor,pos,0x6000);
}}

/* (the same as Map02ShowActorAnime) */
void Map02ShowActorAnime2(SlgActor* actor, int* pos, short field1E)
{
  int SlgMoveAnime(...);
  SlgAnime* anime = actor->anime;
  anime->field_1E = field1E;
  SlgMoveAnime(anime->handle, pos);
}

void func_00512420(SlgActor* actor, int* pos) {
 int func_004CE3E0(...),EventPlaceActor(...),StopAnime(...);   int SlgSetAnimeBank(...); int SlgRestartActorAnime(...); int SlgSetAnimeHandleDepth(...); int SlgMoveAnime(...); int SlgScaleAnime(...); int GetGameTime(...); SlgAnime* anime=actor->anime; int ticks,i;
 switch(actor->state) {
 case 0: actor->x=D_00B2FD94<<16;actor->y=D_00B2FD96<<16;func_004CE3E0(actor);EventPlaceActor(actor);SlgSetAnimeBank(anime,1);anime->flags=0; actor->state=1;
 case 1: if(D_00B2FD24==1) {anime->field_1E=0x6000;SlgRestartActorAnime(actor,4); D_00B2FD20=16384; D_00B2FD38=256; D_00B2FD3C=256; actor->state=2; D_00B2FD78=D_00B2FD38; D_00B2FD7C=D_00B2FD3C; D_00B2FD44=D_00B2FD20; actor->moveStart=GetGameTime(); SlgScaleAnime(anime->handle,&D_00B2FD38);} break;
 case 2: anime->field_1E=0x6000;   SlgMoveAnime(anime->handle,pos); SlgScaleAnime(anime->handle,&D_00B2FD38);
 ticks=GetGameTime()>=actor->moveStart?GetGameTime()-actor->moveStart:GetGameTime()-actor->moveStart;
 ticks=ticks*60/1000; D_00B2FD3C=D_00B2FD7C; D_00B2FD38=D_00B2FD78; D_00B2FD20=D_00B2FD44;
 for(i=0;i<ticks;++i) {D_00B2FD38+=D_00B2FD20;D_00B2FD3C+=D_00B2FD20; if(D_00B2FD38>=65536) {D_00B2FD38-=D_00B2FD20;D_00B2FD3C-=D_00B2FD20;actor->state=3;D_00B2FD24=2;return;}D_00B2FD20-=1024;} break;
 case 3: Map02ShowActorAnime2(actor,pos,0x6000);if(D_00B2FD24==3){actor->state=4;D_00B2FD78=D_00B2FD38;D_00B2FD7C=D_00B2FD3C;D_00B2FD44=D_00B2FD20;actor->moveStart=GetGameTime();}break;
 case 4: anime->field_1E=0x6000;SlgMoveAnime(anime->handle,pos);SlgScaleAnime(anime->handle,&D_00B2FD38);
 ticks=GetGameTime()>=actor->moveStart?GetGameTime()-actor->moveStart:GetGameTime()-actor->moveStart;
 ticks=ticks*60/1000;D_00B2FD3C=D_00B2FD7C;D_00B2FD20=D_00B2FD44;D_00B2FD38=D_00B2FD78;
 for(i=0;i<ticks;++i){D_00B2FD38-=D_00B2FD20;D_00B2FD3C-=D_00B2FD20;D_00B2FD20+=256;if(D_00B2FD20<=0)D_00B2FD20=256;if(D_00B2FD38<=256){actor->state=5;D_00B2FD24=4;StopAnime(&anime->handle);break;}}break;
 }
}

/* The unit 0x67's proc (unclear what it shows; several actors, by their number): from their start (D_00526440, about the point D_00B2FD94/96) each moves
 * in 15 frames to the point's screen place; D_00B2FD50 gets the bit of each that has arrived. `pos` is also the
 * game's scratch for the point's cell (SlgSnapToCell writes two shorts there). */
void Map02Unit67Proc(SlgActor* actor, unsigned int pos){

int SlgSnapToCell(...);int SlgDepthOfY(...);int GetGameTime(...);int Map02StepPoint(...);int StopAnime(...);
SlgAnime* anime=actor->anime; int ticks,i;
SlgCell& cell=*(SlgCell*)&pos;
switch(actor->state){
case 0:
actor->x=D_00526440[actor->character][0]+((int)D_00B2FD94<<16);
actor->y=D_00526440[actor->character][1]+((int)D_00B2FD96<<16);
SlgSnapToCell(&cell,(int)D_00B2FD94,(int)D_00B2FD96);
D_00B2FD00=(int)cell.x<<16;D_00B2FD04=(int)cell.y<<16;
SlgSetAnimeBank(anime,0);anime->flags=0;SlgRestartActorAnime(actor,4);anime->field_1E=0x6000;
anime->depth=SlgDepthOfY((int)(short)(actor->x>>16),(int)(short)(actor->y>>16));
(&D_00B2FC98)[actor->character*2]=(D_00B2FD00-actor->x)/15;
(&D_00B2FC9C)[actor->character*2]=(D_00B2FD04-actor->y)/15;
actor->moveFrom[0]=actor->x;actor->state=1;actor->moveFrom[1]=actor->y;actor->moveStart=GetGameTime();break;
case 1:
Map02ShowActorAnime2(actor,(int*)pos,0x6000);
ticks=GetGameTime()>=actor->moveStart?GetGameTime()-actor->moveStart:GetGameTime()-actor->moveStart;
ticks=ticks*60/1000;
*(SlgPoint*)&actor->x=*(SlgPoint*)actor->moveFrom;
for(i=0;i<ticks;++i){if(Map02StepPoint(&actor->x,&D_00B2FD00,&D_00B2FC98+actor->character*2)==1){D_00B2FD50|=(unsigned char)(1<<actor->character);actor->state=2;StopAnime(&anime->handle);break;}}
short z=-(short)((actor->y/2)>>16);anime->depth=z;SlgSetAnimeHandleDepth(anime->handle,(int)z);break;
}}
/* Moves the point p by d (16.16), not past t: 1 once it is at t. */
int Map02StepPoint(int *p, int *t, int *d)
{
    p[0] += d[0];
    p[1] += d[1];
    if (d[0] < 0) {
        if (p[0] <= t[0]) p[0] = t[0];
    } else {
        if (p[0] >= t[0]) p[0] = t[0];
    }
    if (d[1] < 0) {
        if (p[1] <= t[1]) p[1] = t[1];
    } else {
        if (p[1] >= t[1]) p[1] = t[1];
    }
    if (p[1] == t[1] && p[0] == t[0]) return 1;
    return 0;
}

/* The unit 0x66's proc: its number's from D_00550C14. */
void Map02Unit66Proc(SlgActor* actor, int* pos)
{
  D_00550C14[actor->character + 1](actor, pos);
}
void Map02Event97(void) {
    int SlgEventDone(...);
    SlgEventDone();
}

void Map02Event98(int a){
int PlayMessages(...);

PlayMessages(a,D_00526468);
}

void Map02Event99(){
extern int D_00AF2584;

int func_004CF320(...),EventFocusUnit(...),EventWait(...),EventMessages(...),EventLips(...),SlgPlaySe(...),EventAddTrust(...),SlgEventDone(...);
switch(g_eventStep){
case 0:func_004CF320();g_eventStep=1;break;
case 1:if(EventFocusUnit(0,5)==1)g_eventStep=2;break;
case 2:if(EventWait(0x1e)==1)g_eventStep=3;break;
case 3:if(EventMessages(D_00550C44)==1)g_eventStep=4;break;
case 4:if(func_004CF320()==1)g_eventStep=5;break;
case 5:if(EventLips(0x4e85,600)==1)g_eventStep=6;break;
case 6:
switch(D_00AF2584){
case 0:g_eventStep=13;break;
case 1:g_eventStep=7;break;
case 2:g_eventStep=9;break;
case 3:g_eventStep=11;break;
default:g_eventStep=13;break;
}
break;
case 7:SlgPlaySe(0x15);EventAddTrust(5,-2);g_eventStep=8;break;
case 8:if(EventMessages(D_00550C4C)==1)g_eventStep=14;break;
case 9:SlgPlaySe(0x14);EventAddTrust(5,5);g_eventStep=10;break;
case 10:if(EventMessages(D_00550C58)==1)g_eventStep=14;break;
case 11:SlgPlaySe(0x15);EventAddTrust(5,-2);g_eventStep=12;break;
case 12:if(EventMessages(D_00550C64)==1)g_eventStep=14;break;
case 13:if(EventMessages(D_00550C78)==1)g_eventStep=14;break;
case 14:SlgEventDone();break;
}}

void Map02Event100(void){

int ClearEventActorFlags(...),EventLoadBin(...),EventScrollTo(...),EventLoadPcm(...),EventLoadAll(...),NewEventWalk(...),func_004CE9F0(...),EventPlaySound(...),EventFadeInFromBlack(...),SlgSnapToCellHeight(...),EventWalkActorOf(...),EventWait(...),EventLoadBg(...),EventMessages(...),SlgFree(...),EventFreeBg(...),SlgPlaySe(...),SlgSeCommand(...),EventStopMusic(...),DeleteEventWalk(...),SlgEventDone(...);
int func_004CE9E0(...);
int EventAddActors(unsigned short),EventRemoveActors(unsigned short);
int r;
short cell[4];
short *type;
switch(g_eventStep){
case 0:
D_00B2FD12=0;D_00B2FD30=0;D_00B2FD40=0;
ClearEventActorFlags(0,0x80);
ClearEventActorFlags(1,0x80);
ClearEventActorFlags(2,0x80);
ClearEventActorFlags(3,0x80);
ClearEventActorFlags(5,0x80);
ClearEventActorFlags(0x14,0x80);
g_eventStep=1;
case 1:EventLoadBin("EVS02100.BIN",0x60c0000);g_eventStep=2;return;
case 2:if(EventScrollTo(0x38e0000,0x2100000,0x100000)==1){g_eventStep=3;return;}break;
case 3:if(EventLoadBin("EVS02100.BIN",0x60c0000)==1){g_eventStep=4;return;}break;
case 4:if(EventLoadPcm("PEOPLE2.PCM")==1){g_eventStep=5;return;}break;
case 5:if(EventLoadAll("SEBE02.ALL")==1){g_eventStep=6;return;}break;
case 6:D_00B2FD9C=NewEventWalk();if(D_00B2FD9C!=0){g_eventStep=7;return;}break;
case 7:func_004CE9F0(0x4f100);
type=g_map02Walkers;
do{EventAddActors(*type);type=type+1;}while((int)type<(int)&g_map02Walkers[7]);   /* (a signed comparison of the addresses, as the game's) */
EventAddActors(0x57);EventAddActors(0x58);EventAddActors(0x59);EventAddActors(0x5a);EventAddActors(0x5b);
EventPlaySound(0x136);g_eventStep=8;return;
case 8:if(EventFadeInFromBlack()==1){g_eventStep=9;return;}break;
case 9:SlgSnapToCellHeight(cell,0x540,0x304);
r=EventWalkActorOf(D_00B2FD9C,0xe,0x100,*(int*)&cell[0],*(int*)&cell[1],0);   /* (the cell's two shorts pushed as 32-bit words, as the game's) */
if(r!=0){g_eventStep=0xa;return;}break;
case 10:if(EventScrollTo(0x1900000,0x2580000,0x40000)==1){g_eventStep=0xb;return;}break;
case 0xb:if(EventWait(0x3c)==1){
type=g_map02Walkers;
do{EventRemoveActors(*type);type=type+1;}while((int)type<(int)&g_map02Walkers[7]);
g_eventStep=0xc;return;}break;
case 0xc:EventLoadBg(0xca);D_00B2FCE0=0;g_eventStep=0xd;return;
case 0xd:if(EventWait(0x1e)==1){g_eventStep=0xe;return;}break;
case 0xe:if(EventMessages(D_00550C98)==1){g_eventStep=0xf;return;}break;
case 0xf:SlgFree(D_00B2FCE0);EventFreeBg();
func_004CE9E0(0x57);func_004CE9E0(0x58);func_004CE9E0(0x59);func_004CE9E0(0x5a);func_004CE9E0(0x5b);
g_eventStep=0x10;return;
case 0x10:if(EventWait(0x3c)!=0){g_eventStep=0x11;return;}break;
case 0x11:D_00B2FD30=1;SlgPlaySe(0xd9);g_eventStep=0x12;return;
case 0x12:if(D_00B2FD30==2){g_eventStep=0x14;return;}break;
case 0x13:if(EventWait(0x1e)!=0){g_eventStep=0x14;return;}break;
case 0x14:D_00B2FD12=1;SlgPlaySe(0xdd);g_eventStep=0x15;return;
case 0x15:if(D_00B2FD12==0){g_eventStep=0x16;return;}break;
case 0x16:D_00B2FD30=3;g_eventStep=0x17;return;
case 0x17:if(D_00B2FD30==4){SlgSeCommand(0xdd,2);
EventRemoveActors(0x58);EventRemoveActors(0x59);EventRemoveActors(0x5a);EventRemoveActors(0x5b);
g_eventStep=0x18;return;}break;
case 0x18:if(EventWait(0x1e)!=0){g_eventStep=0x19;return;}break;
case 0x19:if(EventMessages(D_00550CA0)==1){g_eventStep=0x1a;return;}break;
case 0x1a:EventLoadBg(2);EventStopMusic();g_eventStep=0x1b;
case 0x1b:if(EventMessages(D_00550CA8)==1){g_eventStep=0x1c;return;}break;
case 0x1c:EventFreeBg();func_004CE9E0(0x57);g_eventStep=0x1d;return;
case 0x1d:DeleteEventWalk(D_00B2FD9C);SlgEventDone();
}}

void Map02Event101(void){

int func_004CE9F0(...),EventLoadBin(...),EventLoadAll(...),EventScrollTo(...),EventWait(...),SlgPlaySe(...),EventAddActors(...),EventRemoveActors(...),EventMessages(...),SlgPlayBgm(...),EventResumeActors(...),EventFocusUnit(...),EventWalkUnit(...),DeleteEventWalk(...),EventDeleteActorOf(...),SetEventActorFlags(...);void SlgEventDone();
int r;
switch(g_eventStep){
case 0: func_004CE9F0(0x4f100); g_eventStep=1;
case 1: r=EventLoadBin("EVS02101.BIN",0x60c0000); if(r==1){g_eventStep=2;return;} break;
case 2: EventLoadAll("SEBE02.ALL"); g_eventStep=3; return;
case 3: r=EventScrollTo(0x4f00000,0x52a0000,0x100000); if(r==1){g_eventStep=4;return;} break;
case 4: r=EventWait(0xf); if(r!=0){g_eventStep=5;return;} break;
case 5: r=EventLoadAll("SEBE02.ALL"); if(r==1){SlgPlaySe(0x86);EventAddActors(0x5c);EventAddActors(0x5d);EventAddActors(0x5e);EventAddActors(0x5f);EventAddActors(0x60);g_eventStep=6;return;} break;
case 6: r=EventWait(0xf); if(r==1){g_eventStep=7;return;} break;
case 7: EventAddActors(0x61);EventAddActors(0x62);EventAddActors(0x63);EventAddActors(0x64);EventAddActors(0x65);g_eventStep=8;return;
case 8: r=EventWait(0x4b); if(r==1){EventRemoveActors(0x5c);EventRemoveActors(0x5d);EventRemoveActors(0x5e);EventRemoveActors(0x5f);EventRemoveActors(0x60);g_eventStep=9;return;} break;
case 9: r=EventMessages(D_00550CB0); if(r==1){g_eventStep=0xa;return;} break;
case 10: SlgPlayBgm(0xd); g_eventStep=0xb;
case 0xb: SlgPlaySe(0x83);EventResumeActors(0x61);EventResumeActors(0x62);EventResumeActors(0x63);EventResumeActors(0x64);EventResumeActors(0x65);g_eventStep=0xc;return;
case 0xc: r=EventWait(0x5a); if(r==1){g_eventStep=0xd;return;} break;
case 0xd: r=EventMessages(D_00550CB8); if(r==1){g_eventStep=0xe;return;} break;
case 0xe: r=EventScrollTo(0x1c00000,0x26e0000,0x80000); if(r!=0){g_eventStep=0xf;return;} break;
case 0xf: r=EventWait(0x1e); if(r!=0){g_eventStep=0x10;return;} break;
case 0x10: D_00B2FD40=1; SlgPlaySe(0xd7); g_eventStep=0x11; return;
case 0x11: if(D_00B2FD40==2){g_eventStep=0x12;return;} break;
case 0x12: r=EventWait(0x1e); if(r!=0){g_eventStep=0x13;return;} break;
case 0x13: r=EventScrollTo(0xAC0000,0xffb00000,0x80000); if(r!=0){g_eventStep=0x14;return;} break;
case 0x14: r=EventWait(0x1e); if(r!=0){g_eventStep=0x15;return;} break;
case 0x15: D_00B2FD40=3; g_eventStep=0x16; return;
case 0x16: if(D_00B2FD40==4){g_eventStep=0x17;return;} break;
case 0x17: r=EventWait(0x1e); if(r==1){g_eventStep=0x18;return;} break;
case 0x18: r=EventMessages(D_00550CC0); if(r==1){g_eventStep=0x19;return;} break;
case 0x19: r=EventWait(0x1e); if(r==1){g_eventStep=0x1a;return;} break;
case 0x1a: r=EventFocusUnit(0,3); if(r==1){g_eventStep=0x1c;return;} break;
case 0x1b: r=EventWalkUnit(D_00B2FD8C,0,4,0x348,0x316,0); if(r==1){DeleteEventWalk(D_00B2FD8C);g_eventStep=0x1c;return;} break;
case 0x1c:
 EventRemoveActors(0x61);EventRemoveActors(0x62);EventRemoveActors(0x63);EventRemoveActors(0x64);EventRemoveActors(0x65);
 EventDeleteActorOf(0xe,0x100);EventDeleteActorOf(0xe,0x300);
 SetEventActorFlags(0,0x80);SetEventActorFlags(1,0x80);SetEventActorFlags(2,0x80);SetEventActorFlags(3,0x80);
 SetEventActorFlags(5,0x80);SetEventActorFlags(0x14,0x80);
 SlgEventDone(); return;
} }

void Map02Event102(){

int EventFocusUnit(...),EventScrollTo(...),EventMessages(...),EventWait(...),SlgEventDone(...);
switch(g_eventStep){
case 0:g_eventStep=1;break;
case 1:if(EventMessages(D_00526478)==1)g_eventStep=2;break;
case 2:if(EventWait(0x1e)==1)g_eventStep=3;break;
case 3:if(EventScrollTo(0x4000000,0x2b20000,0x80000)==1)g_eventStep=4;break;
case 4:if(EventWait(0x1e)==1)g_eventStep=5;break;
case 5:if(EventMessages(D_0052648C)==1)g_eventStep=6;break;
case 6:if(EventWait(0x1e)==1)g_eventStep=7;break;
case 7:if(EventScrollTo(0x4600000,0x2520000,0x80000)==1)g_eventStep=8;break;
case 8:if(EventWait(0x1e)==1)g_eventStep=9;break;
case 9:if(EventMessages(D_00526494)==1)g_eventStep=10;break;
case 10:if(EventWait(0x1e)==1)g_eventStep=11;break;
case 11:if(EventFocusUnit(0,0)==1)g_eventStep=12;break;
case 12:if(EventWait(0x1e)==1)g_eventStep=13;break;
case 13:if(EventMessages(D_0052649C)==1)g_eventStep=14;break;
case 14:SlgEventDone();break;
}}

void func_00513850(void) {}

void Map02Event103(void)
{
    int EventFadeOutMusic(...),func_004CE9F0(...),SlgAddCellHeight(...),SlgSubCellHeight(...),EventFocusCurrentActor(...),func_004CE9E0(...),EventLoadBin(...),EventMessages(...),EventWait(...),EventTurnUnitsTo(...),EventLoadAll(...),EventScrollTo(...),SlgPlayBgm(...),EventLoadBg(...),SlgFree(...),EventFreeBg(...),EventAddActors(...),func_004CF9F0(...),SetBlendedActorsAlpha(...),SlgPlaySe(...),EventFadeBlendedActors(...),EventRemoveActors(...),EventAddActorsOf(...),SlgFadeFromWhite(...),SlgIsFadeDone(...),EventRemoveActorsOf(...),EventPlaceUnits(...),func_004CFA00(...),EventMessageByHanagumiOut(...),SlgEventDone(...);
    int FindFreeCell(short*,short,short);
    void SetEventActorStart(int,short,short);
    
    
    
    
    switch (g_eventStep) {
    case 0:
        EventFadeOutMusic();
        func_004CE9F0(0x4f100);
        D_00B2FD74 = 0;
        D_00B2FD24 = 0;
        D_00B2FD50 = 0;
        SlgAddCellHeight(&D_00B2FD94, 0x300, 0x35e);
        FindFreeCell(&D_00B2FD94, D_00B2FD94, D_00B2FD96);
        SlgSubCellHeight(&D_00B2FD94, (int)D_00B2FD94, (int)D_00B2FD96);
        SetEventActorStart(0x15, D_00B2FD94, D_00B2FD96);
        g_eventStep = 1;
    case 1:
        if (EventFocusCurrentActor() == 1) g_eventStep = 2;
        return;
    case 2:
    case 3:
        g_eventStep = 4;
        return;
    case 4:
        func_004CE9E0(0x57);
        g_eventStep = 5;
        return;
    case 5:
        if (EventLoadBin("EVS02103.BIN", 0x60c0000) == 1) g_eventStep = 6;
        return;
    case 6:
        if (EventMessages(D_005264A4) == 1) g_eventStep = 7;
        return;
    case 7:
        if (EventWait(0x1e) == 1) g_eventStep = 8;
        return;
    case 8:
        if (EventTurnUnitsTo(0xf6, 0x50) == 1) g_eventStep = 9;
        return;
    case 9:
        if (EventWait(0x1e) == 1) g_eventStep = 10;
        return;
    case 10:
        if (EventMessages(D_005264B0) == 1) g_eventStep = 12;
        return;
    case 12:
        EventLoadAll("SEBE02.ALL");
        g_eventStep = 11;
        return;
    case 11:
        if (EventScrollTo(0xAC0000, -0x500000, 0x40000) == 1) g_eventStep = 13;
        return;
    case 13:
        SlgPlayBgm(0x1e);
        g_eventStep = 14;
    case 14:
        if (EventWait(0x1e) == 1) g_eventStep = 15;
        return;
    case 15:
        if (EventLoadAll("SEBE02.ALL") == 1) g_eventStep = 16;
        return;
    case 16:
        D_00B2FCE8 = 0;
        EventLoadBg(0xca);
        g_eventStep = 17;
    case 17:
        if (EventMessages(D_005264B8) == 1) g_eventStep = 18;
        return;
    case 18:
        SlgFree(D_00B2FCE8);
        EventFreeBg();
        func_004CE9E0(0x57);
        g_eventStep = 19;
        return;
    case 19:
        if (EventMessages(D_005264C0) == 1) g_eventStep = 20;
        return;
    case 20:
        g_eventStep = 21;
        return;
    case 21:
        if (EventScrollTo(0x1c00000, 0x26e0000, 0x40000) == 1) g_eventStep = 22;
        return;
    case 22:
        if (EventWait(0x1e) == 1) g_eventStep = 23;
        return;
    case 23:
        EventAddActors(0x66);
        D_00B2FD24 = 1;
        func_004CF9F0(5);
        SetBlendedActorsAlpha(0x18);
        SlgPlaySe(0xde);
        g_eventStep = 24;
        return;
    case 24:
        SetBlendedActorsAlpha(0x18);
        if (D_00B2FD24 == 2) g_eventStep = 25;
        return;
    case 25:
        SetBlendedActorsAlpha(0x18);
        D_00B2FD74 = 1;
        g_eventStep = 26;
        return;
    case 26:
        SetBlendedActorsAlpha(0x18);
        if (D_00B2FD74 == 2) g_eventStep = 27;
        return;
    case 27:
        D_00B2FD24 = 3;
        g_eventStep = 28;
        return;
    case 28:
        if (D_00B2FD24 == 4) g_eventStep = 29;
        return;
    case 29:
        if (EventWait(0x1e) == 1) g_eventStep = 30;
        return;
    case 30:
        if (EventScrollTo(0xAC0000, -0x500000, 0x40000) == 1) g_eventStep = 31;
        return;
    case 31:
        if (EventWait(0x1e) == 1) g_eventStep = 32;
        return;
    case 32:
        if (EventMessages(D_005264D8) == 1) g_eventStep = 33;
        return;
    case 33:
        D_00B2FD40 = 5;
        SetBlendedActorsAlpha(0);
        g_eventStep = 34;
        return;
    case 34:
        if (EventFadeBlendedActors(0, 0x1f, 1) == 1) {
            EventRemoveActors(0x57);
            g_eventStep = 35;
        }
        return;
    case 35:
        SetBlendedActorsAlpha(0x18);
        g_eventStep = 36;
        return;
    case 36:
        if (EventWait(0x1e) == 1) g_eventStep = 37;
        return;
    case 37:
        if (EventScrollTo((D_00B2FD94 - 0x140) << 16, (D_00B2FD96 - 0xf0) << 16, 0x40000) == 1) g_eventStep = 38;
        return;
    case 38:
        EventAddActorsOf(0x67, 1);
        EventAddActorsOf(0x67, 2);
        SlgPlaySe(0xda);
        g_eventStep = 39;
        return;
    case 39:
        if ((D_00B2FD50 & 6) == 6) {
            SetBlendedActorsAlpha(0xc);
            g_eventStep = 40;
        }
        return;
    case 40:
        SlgFadeFromWhite(0x20);
        g_eventStep = 41;
        return;
    case 41:
        if (SlgIsFadeDone()) g_eventStep = 42;
        return;
    case 42:
        EventAddActorsOf(0x67, 3);
        EventAddActorsOf(0x67, 4);
        g_eventStep = 43;
        return;
    case 43:
        if ((D_00B2FD50 & 0x18) == 0x18) {
            SetBlendedActorsAlpha(0xc);
            EventRemoveActors(0x66);
            EventRemoveActorsOf(0x67, 1);
            EventRemoveActorsOf(0x67, 2);
            EventRemoveActorsOf(0x67, 3);
            EventRemoveActorsOf(0x67, 4);
            EventPlaceUnits(0x15);
            SlgPlaySe(0xde);
            g_eventStep = 44;
        }
        return;
    case 44:
        SlgFadeFromWhite(0x20);
        g_eventStep = 45;
        return;
    case 45:
        if (SlgIsFadeDone()) g_eventStep = 46;
        return;
    case 46:
        SlgPlayBgm(0x10);
        func_004CFA00();
        g_eventStep = 47;
        return;
    case 47:
        if (EventWait(0x1e) == 1) g_eventStep = 48;
        return;
    case 48:
        if (EventMessages(D_005264E0) == 1) g_eventStep = 49;
        return;
    case 49:
        if (EventMessageByHanagumiOut(3, D_005264E8) == 1) g_eventStep = 50;
        return;
    case 50:
        SlgEventDone();
        return;
    }
}

void Map02Event108(void){
int EventStopMusic(...),SlgIsUnitTypeOut(...),EventFocusUnit(...),EventWait(...),SlgSetEventFlag(...),SlgSetActorState(...),SlgPlayBgm(...),EventMessages(...),EventMessageNoWait(...),EventSlideInBg(...),EventMessage(...),SlgStartGameWin(...),SlgEventDone(...);
SlgActor* FindEventActor(...);

SlgActor* o;
switch(g_eventStep){
case 0: EventStopMusic(); g_eventStep=1; break;
case 1: if(SlgIsUnitTypeOut(0x16)==1) g_eventStep=2; break;
case 2: if(EventFocusUnit(2,0x18)==1) g_eventStep=3; break;
case 3: if(EventWait(0x1e)==1) g_eventStep=4; break;
case 4: SlgSetEventFlag(0xc4); o=FindEventActor(0x15); if(o && o->step!=0xff) SlgSetActorState(o,0xf); g_eventStep=5; break;
case 5: if(EventWait(0xb4)==1) g_eventStep=6; break;
case 6: if(EventFocusUnit(0,0)==1) g_eventStep=7; break;
case 7: D_00B2FD14=2; SlgPlayBgm(0x12); g_eventStep=8; break;
case 8: if(EventWait(0x3c)==1) g_eventStep=9; break;
case 9: if(EventMessages(D_00526534)==1) g_eventStep=10; break;
case 10: if(EventFocusUnit(0,5)==1) g_eventStep=11; break;
case 11: if(EventWait(0x3c)==1) g_eventStep=12; break;
case 12: if(EventMessageNoWait(0xd2,0x12d)==1) g_eventStep=13; break;
case 13: if(EventSlideInBg(0x66)==1) g_eventStep++; break;
case 14: if(EventMessage(0xd2,0x12e)==1) g_eventStep=15; break;
case 15: SlgStartGameWin(); SlgEventDone(); break;
}}

void Map02Event109(void){
int EventStopMusic(...),EventWait(...),EventMessages(...),EventFadeOutToWhite(...),EventFadeInFromWhite(...),func_004787B0(...),SlgEventDone(...);

switch(g_eventStep){
case 0: EventStopMusic(); g_eventStep=1; break;
case 1: if(EventWait(0x1e)==1) g_eventStep=2; break;
case 2: if(EventMessages(D_00526548)==1) g_eventStep=3; break;
case 3: if(EventFadeOutToWhite()==1) g_eventStep=4; break;
case 4: if(EventWait(0x1e)==1) g_eventStep=5; break;
case 5: if(EventFadeInFromWhite()==1) g_eventStep=6; break;
case 6: func_004787B0(); SlgEventDone(); break;
}
}

void Map02Event110(void)
{
  
  int EventMessageByHanagumiOut(...);
  
  int SlgEventDone(...);
  int r;
  
  switch(g_eventStep) {
  case 0:
    g_eventStep = 1;
    break;
  case 1:
    g_eventStep = 2;
    return;
  case 2:
    r = EventMessageByHanagumiOut(5,D_00526558);
    if (r == 1) {
      g_eventStep = 3;
      return;
    }
    break;
  case 3:
    SlgEventDone();
    return;
  }
  return;
}

void Map02Event111(void)
{
  
  int EventMessages(...);
  
  int SlgEventDone(...);
  int r;
  
  switch(g_eventStep) {
  case 0:
    g_eventStep = 1;
    break;
  case 1:
    g_eventStep = 2;
    return;
  case 2:
    r = EventMessages(D_00526560);
    if (r == 1) {
      g_eventStep = 3;
      return;
    }
    break;
  case 3:
    SlgEventDone();
    return;
  }
  return;
}

void Map02Event112(void)
{
  
  int EventMessageByHanagumiOut(...);
  
  int SlgEventDone(...);
  int r;
  
  switch(g_eventStep) {
  case 0:
    g_eventStep = 1;
    break;
  case 1:
    g_eventStep = 2;
    return;
  case 2:
    r = EventMessageByHanagumiOut(5,D_00526570);
    if (r == 1) {
      g_eventStep = 3;
      return;
    }
    break;
  case 3:
    SlgEventDone();
    return;
  }
  return;
}

void Map02Event113(void)
{
  
  int EventMessageByHanagumiOut(...);
  
  int SlgEventDone(...);
  int r;
  
  switch(g_eventStep) {
  case 0:
    g_eventStep = 1;
    break;
  case 1:
    g_eventStep = 2;
    return;
  case 2:
    r = EventMessageByHanagumiOut(2,D_00526578);
    if (r == 1) {
      g_eventStep = 3;
      return;
    }
    break;
  case 3:
    SlgEventDone();
    return;
  }
  return;
}

void Map02Event114(void)
{
  
  int EventMessageByHanagumiOut(...);
  
  int SlgEventDone(...);
  int r;
  
  switch(g_eventStep) {
  case 0:
    g_eventStep = 1;
    break;
  case 1:
    g_eventStep = 2;
    return;
  case 2:
    r = EventMessageByHanagumiOut(3,D_00526580);
    if (r == 1) {
      g_eventStep = 3;
      return;
    }
    break;
  case 3:
    SlgEventDone();
    return;
  }
  return;
}

void Map02Event115(int a){
int PlayMessages(...);

PlayMessages(a,D_00526588);
}

void Map02Event116(int a){
int PlayMessages(...);

PlayMessages(a,D_00526590);
}

void Map02Event117(int a){
int PlayMessages(...);

PlayMessages(a,D_00526598);
}

void Map02Event118(int unit)
{
  extern int D_00AE8EE8;
  extern SlgMainState* g_slgMainState;
  int PlayWaitMessages(...);
  
  D_00AE8EE8 = 0;
  if (g_slgMainState->mode != 0x10) {   /* (the SLG's main task's mode) */
    D_00AE8EE8 = 1;
    PlayWaitMessages(unit,D_005265A0);
    g_slgState.felledBy = 0xffff;
  }
  return;
}

void Map02Event120(void)
{
  extern int D_00AF2584;
  
  int func_004CF320(...),EventWait(...),EventMessages(...),EventLips(...),EventAddTrust(...),SlgPlaySe(...),SlgEventDone(...);
  switch (g_eventStep) {
  case 0: func_004CF320(); g_eventStep = 1; return;
  case 1: if (EventMessages(D_005265AC) == 1) g_eventStep = 2; return;
  case 2: if (func_004CF320() == 1) g_eventStep = 3; return;
  case 3: if (EventLips(0x4e9a,600) == 1) g_eventStep = 4; return;
  case 4:
    switch (D_00AF2584) {
    case 0: g_eventStep = 12; return;
    case 1: g_eventStep = 5; return;
    case 2: g_eventStep = 8; return;
    case 3: g_eventStep = 9; return;
    default: g_eventStep = 12; return;
    }
  case 5: if (EventMessages(D_005265B8) == 1) g_eventStep = 6; return;
  case 6: EventAddTrust(1,-3); SlgPlaySe(0x15); g_eventStep = 7; return;
  case 7: if (EventWait(0x3c) == 1) g_eventStep = 15; return;
  case 8: if (EventMessages(D_005265C0) == 1) g_eventStep = 15; return;
  case 9: if (EventMessages(D_005265CC) == 1) g_eventStep = 10; return;
  case 10: EventAddTrust(1,-2); SlgPlaySe(0x15); g_eventStep = 11; return;
  case 11: if (EventWait(0x3c) == 1) g_eventStep = 15; return;
  case 12: if (EventMessages(D_005265D8) == 1) g_eventStep = 13; return;
  case 13: EventAddTrust(1,1); SlgPlaySe(0x14); g_eventStep = 14; return;
  case 14: if (EventWait(0x3c) == 1) g_eventStep = 15; return;
  case 15: SlgEventDone(); return;
  }
}
void Map02Event500(int arg){ PlayUnitOutRemark(arg,1,D_005265E8); }
void Map02Event501(int a){PlayUnitOutRemark(a,2,D_005265F4);}
void Map02Event502(int a){PlayUnitOutRemark(a,3,D_00526600);}
void Map02Event505(int a){PlayUnitOutRemark(a,5,D_0052660C);}

void Map02Event600(int a){
int PlayMostTrustedRemark(...);

PlayMostTrustedRemark(a,D_00526618);
}
void Map02Event601(int arg){ void PlayUnitRemark(int,int,const void*); PlayUnitRemark(arg,1,D_00526650); }
void Map02Event602(int a){ int PlayUnitRemark(...);PlayUnitRemark(a,2,D_00526664);}
void Map02Event603(int a){ int PlayUnitRemark(...);PlayUnitRemark(a,3,D_00526678);}
void Map02Event606(int a){ int PlayUnitRemark(...);PlayUnitRemark(a,5,D_0052668C);}
void Map02Event520(int a){PlayActorRemark(a,0x1e,0xd0a);}

void Map02Event521(int a){PlayActorRemark(a,0x4b,0xd0b);}

void Map02Event522(int a){PlayActorRemark(a,0x6f,0xd0c);}

void Map02Event525(int a){PlayActorRemark(a,0xd2,0xd0d);}
void Map02Event530(int a){PlayMessageAddTrust(a,0x1e,0x7e8);}

void Map02Event531(int a){PlayMessageAddTrust(a,0x4b,0x7fe);}

void Map02Event532(int a0) {
    int PlayMessageAddTrust(...);
    PlayMessageAddTrust(a0, 110, 2068);
}

void Map02Event535(int a){void PlayMessageAddTrust(int,int,int);PlayMessageAddTrust(a,0xd2,0x842);}

/* Map 02's scene: hands its events to the SLG's event check (SlgStartEvents) and its units' procs to SetEventActorProcs;
   EventPlayMusic first (with an id of the map's: unclear). */
void StartMap02Events(void)
{
    void EventPlayMusic(int);
    void SlgStartEvents(const EventEntry* events);
    void SetEventActorProcs(void (**procs)());
    void EventDelayCall(void (*proc)());
    void Map02AddFixSprites();
    EventPlayMusic(6);
    SlgStartEvents(g_map02Events);
    SetEventActorProcs(g_map02UnitProcs);
    EventDelayCall(Map02AddFixSprites);
}
/* The scene's fix sprites (D_00550D40: its table, region G's AddFixSprites takes it as a callback) */
void Map02AddFixSprites(void) { AddFixSprites((void (*)(void))(void*)D_00550D40); }

void Map02Event104(void){
  
  int EventWait(int); int EventMessage(int,int); int SlgIsHanagumiOut(int); void SlgEventDone(void);
  switch(g_eventStep){
  case 0: g_eventStep=1; return;
  case 1: if(EventWait(0x1e)==1) g_eventStep=2; return;
  case 2: { int r=EventMessage(0x169,0x4e24); if(r==1) g_eventStep=SlgIsHanagumiOut(r)?4:3; return; }
  case 3: if(EventMessage(0x21,0x4e25)==1) g_eventStep=4; return;
  case 4: SlgEventDone(); return;
  }
}

void Map02Event105(void){
   
  int EventMessages(const EventLine*); int EventWait(int); int EventScrollTo(int,int,int); int EventFocusUnit(int,int); void SlgEventDone(void);
  switch(g_eventStep){
  case 0: g_eventStep=1; return;
  case 1: if(EventMessages(D_005264F4)==1) g_eventStep=2; return;
  case 2: if(EventWait(0x1e)==1) g_eventStep=3; return;
  case 3: if(EventScrollTo(0x4000000,0x2b20000,0x80000)==1) g_eventStep=4; return;
  case 4: if(EventWait(0x1e)==1) g_eventStep=5; return;
  case 5: if(EventFocusUnit(0,0)==1) g_eventStep=6; return;
  case 6: if(EventWait(0x1e)==1) g_eventStep=7; return;
  case 7: if(EventMessages(D_005264FC)==1) g_eventStep=8; return;
  case 8: if(EventWait(0x1e)==1) g_eventStep=9; return;
  case 9: if(EventFocusUnit(0,5)==1) g_eventStep=10; return;
  case 10: if(EventWait(0x1e)==1) g_eventStep=11; return;
  case 11: if(EventMessages(D_00526504)==1) g_eventStep=12; return;
  case 12: if(EventWait(0x3c)==1) g_eventStep=13; return;
  case 13: if(EventMessages(D_0052650C)==1) g_eventStep=14; return;
  case 14: SlgEventDone(); return;
  }
}

void Map02Event107(void){
  
  void func_004CE9F0(int); void SlgAddCellHeight(short*,int,int); void FindFreeCell(short*,short,short);
  void SlgSubCellHeight(short*,int,int); void SetEventActorStart(int,short,short); int EventLoadBin(char*,int);
  void EventPlaceUnits(int); int FindEventActor(int); void SlgLoadActorAnimes(int); void ClearEventActorFlags(int,int);
  int EventWait(int); int EventMessages(const EventLine*); int EventScrollTo(int,int,int); void EventAddActors(int);
  void SlgPlaySe(int); void SetEventActorFlags(int,int); void EventRemoveActors(int); int EventFocusCurrentActor(void); void SlgEventDone(void);
  switch(g_eventStep){
  case 0:
    func_004CE9F0(0x4f100);
    D_00550CC8[0].face=D_00526514[0]; D_00550CC8[0].message=D_00526514[1];
    SlgAddCellHeight(D_00B2FD70,0x6ba,0x604);
    FindFreeCell(D_00B2FD70,D_00B2FD70[0],D_00B2FD70[1]);
    SlgSubCellHeight(D_00B2FD70,D_00B2FD70[0],D_00B2FD70[1]);
    SetEventActorStart(0x16,D_00B2FD70[0],D_00B2FD70[1]);
    SetEventActorStart(0x68,D_00B2FD70[0],D_00B2FD70[1]+1);
    EventLoadBin("EVS02107.BIN",0x60c0000);
    EventPlaceUnits(0x16);
    SlgLoadActorAnimes(FindEventActor(0x16));
    ClearEventActorFlags(0x16,0x80);
    g_eventStep=1; return;
  case 1: if(EventWait(0x1e)==1) g_eventStep=2; return;
  case 2: if(EventMessages(D_00550CC8)==1) g_eventStep=3; return;
  case 3: if(EventLoadBin("EVS02107.BIN",0x60c0000)==1) g_eventStep=4; return;
  case 4: g_eventStep=5; return;
  case 5: g_eventStep=6; return;
  case 6: if(EventScrollTo((D_00B2FD70[0]-0x140)<<16,(D_00B2FD70[1]-0xf0)<<16,0x80000)==1) g_eventStep=7; return;
  case 7: EventAddActors(0x68); SlgPlaySe(0x87); g_eventStep=8; return;
  case 8: if(EventWait(0xf)==1) g_eventStep=9; return;
  case 9: SetEventActorFlags(0x16,0x80); g_eventStep=10; return;
  case 10: if(EventWait(0x3c)==1){ EventRemoveActors(0x68); g_eventStep=11; } return;
  case 11: if(EventMessages(D_00526528)==1) g_eventStep=12; return;
  case 12: if(EventWait(0x1e)==1) g_eventStep=13; return;
  case 13: if(EventFocusCurrentActor()==1) g_eventStep=14; return;
  case 14: g_slgState.field_53DA=-1; SlgEventDone(); return;
  }
}
