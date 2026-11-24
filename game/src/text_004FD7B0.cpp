/* 42 functions from 0x004FD7B0 to 0x004FE790: map 14's battle scene (SAKURA2/MAP/MAP14; its scenes EVS14nnn) (g_map14Events; StartMap14Events starts them), its script functions first. One original object: its data is its C's. */
#include "common.h"
#include "scene.h"
#include "slg.h"

extern int g_eventStep;
extern int D_00AF2584;   /* the answer to the last choice (EventLips) */

void Map14Event100(void);
void Map14Event105(void);
void Map14Event110(void);
void Map14Event115(int arg);
void Map14Event116(int arg);
void Map14Event117(int arg);
void Map14Event118(int arg);
void Map14Event119(int arg);
void Map14Event120(int arg);
void Map14Event121(int arg);
void Map14Event125(int arg);
void Map14Event128(int arg);
void Map14Event130(int arg);
void Map14Event135(int arg);
void Map14Event400();
void Map14Event500(int arg);
void Map14Event501(int arg);
void Map14Event502(int arg);
void Map14Event503(int arg);
void Map14Event504(int arg);
void Map14Event505(int arg);
void Map14Event610(int arg);
void Map14Event611(int arg);
void Map14Event612(int arg);
void Map14Event613(int arg);
void Map14Event614(int arg);
void Map14Event615(int arg);
void Map14Event616(int arg);
void Map14Event520(int arg);
void Map14Event521(int arg);
void Map14Event522(int arg);
void Map14Event523(int arg);
void Map14Event524(int arg);
void Map14Event525(int arg);
void Map14Event530(int arg);
void Map14Event531(int arg);
void Map14Event532(int arg);
void Map14Event533(int arg);
void Map14Event534(int arg);
void Map14Event535(int arg);
void Map14WarpUnit(SlgActor* actor, int* pos);
void EventUnitPlaceAndPlayOnceDepthDown();
void func_00518FE0();
extern char D_0054B0E4[], D_0054B0F4[], D_0054B104[], D_0054B114[], D_0054B124[], D_0054B134[], D_0054B16C[], D_0054B178[], D_0054B184[], D_0054B190[], D_0054B19C[], D_0054B1A8[], D_0054B1B4[], D_0054B1C0[], D_0054B1CC[], D_0054B1D8[], D_0054B1E4[], D_0054B1F0[], D_0054B218[], D_0054B224[], D_0054B230[], D_0054B23C[], D_0054B248[], D_0054B254[], D_0054B260[], D_0054B27C[], D_0054CDE4[], D_0054CDF0[];   /* conditions of earlier scenes */

EventLine D_0054E2C4[2] = {
    {295, 3151}, {-1, 0},
};
EventLine D_0054E2CC[2] = {
    {11, 10000}, {-1, 0},
};
EventLine D_0054E2D4[2] = {
    {11, 3155}, {-1, 0},
};
EventLine D_0054E2DC[2] = {
    {293, 3156}, {-1, 0},
};
EventLine D_0054E2E4[2] = {
    {294, 3158}, {-1, 0},
};
EventLine D_0054E2EC[2] = {
    {210, 1169}, {-1, 0},
};
EventLine D_0054E2F4[2] = {
    {210, 1170}, {-1, 0},
};
EventLine D_0054E2FC[2] = {
    {12, 10001}, {-1, 0},
};
EventLine D_0054E304[2] = {
    {30, 10002}, {-1, 0},
};
EventLine D_0054E30C[2] = {
    {75, 10003}, {-1, 0},
};
EventLine D_0054E314[2] = {
    {111, 10004}, {-1, 0},
};
EventLine D_0054E31C[2] = {
    {156, 10005}, {-1, 0},
};
EventLine D_0054E324[2] = {
    {138, 10006}, {-1, 0},
};
EventLine D_0054E32C[2] = {
    {210, 10007}, {-1, 0},
};
EventLine D_0054E334[7][2] = {
    {{-1, 0}, {0, 0}}, {{33, 10020}, {-1, 0}}, {{78, 10021}, {-1, 0}}, {{114, 10022}, {-1, 0}}, {{157, 10023}, {-1, 0}}, {{213, 10025}, {-1, 0}}, {{141, 10024}, {-1, 0}},
};
EventLine D_0054E36C[7][2] = {
    {{-1, 0}, {0, 0}}, {{239, 15000}, {-1, 0}}, {{239, 15001}, {-1, 0}}, {{239, 15002}, {-1, 0}}, {{239, 15003}, {-1, 0}}, {{239, 15005}, {-1, 0}}, {{239, 15004}, {-1, 0}},
};
EventLine D_0054E3A4[2] = {
    {239, 10010}, {-1, 0},
};
EventLine D_0054E3AC[2] = {
    {239, 10011}, {-1, 0},
};
EventLine D_0054E3B4[2] = {
    {295, 60000}, {-1, 0},
};
EventLine D_0054E3BC[3][4] = {
    {{295, 60080}, {239, 60090}, {-1, 0}, {0, 0}}, {{18, 60020}, {295, 60030}, {239, 60040}, {-1, 0}}, {{12, 60050}, {293, 60060}, {239, 60070}, {-1, 0}},
};
EventLine D_0054E3EC[3] = {
    {36, 2029}, {36, 2027}, {31, 2028},
};
EventLine D_0054E3F8[3] = {
    {81, 2051}, {81, 2049}, {76, 2050},
};
EventLine D_0054E404[3] = {
    {117, 2073}, {117, 2071}, {112, 2072},
};
EventLine D_0054E410[3] = {
    {162, 2097}, {162, 2095}, {162, 2096},
};
EventLine D_0054E41C[3] = {
    {144, 2142}, {144, 2140}, {144, 2141},
};
EventLine D_0054E428[3] = {
    {216, 2119}, {216, 2117}, {216, 2118},
};
EventLine D_0054E434[14] = {
    {-1, 0}, {-1, 0}, {30, 2025}, {30, 2026}, {75, 2047}, {75, 2048}, {111, 2069}, {111, 2070}, {156, 2093},
    {156, 2094}, {210, 2115}, {210, 2116}, {138, 2138}, {138, 2139},
};
EventLine D_0054E46C[5] = {
    {36, 2023}, {30, 2022}, {29, 2019}, {29, 2020}, {29, 2021},
};
EventLine D_0054E480[5] = {
    {81, 2045}, {75, 2044}, {74, 2041}, {75, 2042}, {74, 2043},
};
EventLine D_0054E494[5] = {
    {117, 2067}, {111, 2066}, {110, 2063}, {110, 2064}, {110, 2065},
};
EventLine D_0054E4A8[5] = {
    {159, 2091}, {156, 2090}, {155, 2087}, {155, 2088}, {155, 2089},
};
EventLine D_0054E4BC[5] = {
    {216, 2113}, {210, 2112}, {209, 2109}, {209, 2110}, {209, 2111},
};
EventLine D_0054E4D0[5] = {
    {144, 2136}, {138, 2134}, {137, 2132}, {137, 2133}, {137, 2134},
};
void (*g_map14UnitProcs[16])() = {
    (void (*)())Map14WarpUnit,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())func_00518FE0,
    (void (*)())func_00518FE0,
    (void (*)())func_00518FE0,
    (void (*)())func_00518FE0,
    (void (*)())func_00518FE0,
    (void (*)())func_00518FE0,
    (void (*)())func_00518FE0,
    (void (*)())Map14WarpUnit,
};
/* (the conditions are char arrays: see text_004E1350) */
char D_0054E524[] = "F(910);";
char D_0054E52C[] = "F(105);";
char D_0054E534[] = "F(128);";
char D_0054E53C[] = "F(901);";
char D_0054E544[] = "F(956);";
char D_0054E54C[] = "F(957);";
char D_0054E554[] = "F(955);";
char D_0054E55C[] = "F(954);";
char D_0054E564[] = "F(953);";
char D_0054E56C[] = "F(952);";
char D_0054E574[] = "F(951);";
char D_0054E57C[] = "HGU(GBO,UKF,0);";
char D_0054E58C[] = "NG(GZA)&PGU(GBO,UKF);";
char D_0054E5A4[] = "PGU(GBO,UKF);";
char D_0054E5B4[] = "F(199);";
const EventEntry g_map14Events[42] = {
    {14100, 0x8000, "", "", {100, 0}, "", {100, 101}, {0, 0}, Map14Event100},
    {14105, 0x8, D_0054E5B4, D_0054E5A4, {105, 0}, "", {105, 0}, {0, 0}, Map14Event105},
    {14105, 0x8, "", D_0054E58C, {105, 0}, "", {105, 0}, {0, 0}, Map14Event105},
    {14110, 0x8000, "", D_0054E57C, {110, 0}, "", {110, 0}, {0, 0}, Map14Event110},
    {14115, 0x4, D_0054E574, "", {115, 105}, "", {115, 0}, {0, 0}, (void (*)())Map14Event115},
    {14116, 0x4, D_0054E56C, "", {116, 105}, "", {116, 0}, {0, 0}, (void (*)())Map14Event116},
    {14117, 0x4, D_0054E564, "", {117, 105}, "", {117, 0}, {0, 0}, (void (*)())Map14Event117},
    {14118, 0x4, D_0054E55C, "", {118, 105}, "", {118, 0}, {0, 0}, (void (*)())Map14Event118},
    {14119, 0x4, D_0054E554, "", {119, 105}, "", {119, 0}, {0, 0}, (void (*)())Map14Event119},
    {14120, 0x4, D_0054E54C, "", {120, 105}, "", {120, 0}, {0, 0}, (void (*)())Map14Event120},
    {14121, 0x4, D_0054E544, "", {121, 105}, "", {121, 0}, {0, 0}, (void (*)())Map14Event121},
    {14125, 0x4, D_0054E53C, "", {125, 0}, "", {125, 0}, {0, 0}, (void (*)())Map14Event125},
    {14128, 0x2, "", D_0054B27C, {128, 0}, "", {128, 0}, {0, 0}, (void (*)())Map14Event128},
    {14130, 0x2, D_0054E534, D_0054B27C, {105, 0}, "", {0, 0}, {0, 0}, (void (*)())Map14Event130},
    {14135, 0x2, D_0054E52C, D_0054B27C, {0, 0}, "", {130, 0}, {0, 0}, (void (*)())Map14Event135},
    {14400, 0x8000, D_0054E524, "", {400, 0}, "", {400, 0}, {0, 0}, Map14Event400},
    {500, 0x8000, "", D_0054B260, {500, 0}, D_0054B254, {500, 0}, {0, 0}, (void (*)())Map14Event500},
    {501, 0x8000, "", D_0054B248, {501, 0}, D_0054B254, {501, 0}, {0, 0}, (void (*)())Map14Event501},
    {502, 0x8000, "", D_0054B23C, {502, 0}, D_0054B254, {502, 0}, {0, 0}, (void (*)())Map14Event502},
    {503, 0x8000, "", D_0054B230, {503, 0}, D_0054B254, {503, 0}, {0, 0}, (void (*)())Map14Event503},
    {504, 0x8000, "", D_0054B224, {504, 0}, D_0054B254, {504, 0}, {0, 0}, (void (*)())Map14Event504},
    {505, 0x8000, "", D_0054B218, {505, 0}, D_0054B254, {505, 0}, {0, 0}, (void (*)())Map14Event505},
    {520, 0x4, "", D_0054B1F0, {520, 0}, "", {0, 0}, {0, 0}, (void (*)())Map14Event520},
    {521, 0x4, "", D_0054B1E4, {521, 0}, "", {0, 0}, {0, 0}, (void (*)())Map14Event521},
    {522, 0x4, "", D_0054B1D8, {522, 0}, "", {0, 0}, {0, 0}, (void (*)())Map14Event522},
    {523, 0x4, "", D_0054B1CC, {523, 0}, "", {0, 0}, {0, 0}, (void (*)())Map14Event523},
    {524, 0x4, "", D_0054B1C0, {524, 0}, "", {0, 0}, {0, 0}, (void (*)())Map14Event524},
    {525, 0x4, "", D_0054B1B4, {525, 0}, "", {0, 0}, {0, 0}, (void (*)())Map14Event525},
    {530, 0x10, "", D_0054B1A8, {530, 0}, "", {0, 0}, {0, 0}, (void (*)())Map14Event530},
    {531, 0x10, "", D_0054B19C, {531, 0}, "", {0, 0}, {0, 0}, (void (*)())Map14Event531},
    {532, 0x10, "", D_0054B190, {532, 0}, "", {0, 0}, {0, 0}, (void (*)())Map14Event532},
    {533, 0x10, "", D_0054B184, {533, 0}, "", {0, 0}, {0, 0}, (void (*)())Map14Event533},
    {534, 0x10, "", D_0054B178, {534, 0}, "", {0, 0}, {0, 0}, (void (*)())Map14Event534},
    {535, 0x10, "", D_0054B16C, {535, 0}, "", {0, 0}, {0, 0}, (void (*)())Map14Event535},
    {610, 0x8, "", D_0054CDF0, {0, 0}, D_0054CDE4, {0, 0}, {0, 0}, (void (*)())Map14Event610},
    {611, 0x8, "", D_0054B134, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map14Event611},
    {612, 0x8, "", D_0054B124, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map14Event612},
    {613, 0x8, "", D_0054B114, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map14Event613},
    {614, 0x8, "", D_0054B104, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map14Event614},
    {615, 0x8, "", D_0054B0F4, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map14Event615},
    {616, 0x8, "", D_0054B0E4, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map14Event616},
    {0, 0, 0, 0, {0, 0}, 0, {0, 0}, {0, 0}, 0},
};

short D_00B0E458 = 0;
short D_00B0E45A = 0;   /* (nothing refers to it by its address) */
int D_00B0E45C = 0;   /* (nothing refers to it by its address) */
int g_map14WarpScaleX = 0;
int g_map14WarpScaleY = 0;
int g_map14WarpStartX = 0;
int g_map14WarpStartY = 0;
int D_00B0E470[9] = {0};   /* (nothing refers to it by its address) */
int g_map14WarpWait = 0;
int D_00B0E498[128] = {0};   /* (nothing refers to it by its address) */
short D_00B0E698 = 0;
short D_00B0E69A = 0;   /* (nothing refers to it by its address) */
int D_00B0E69C[2] = {0};   /* (nothing refers to it by its address) */


/* The commands of event.h's region (G) the events use, as they call them. */
void func_004CE9F0(...);
void func_004CE9E0(...);
void EventResumeActors(unsigned short type);
int EventLoadBin(const char* name, int address);
int EventLoadAll(const char* name);
void ClearEventActorFlags(int type, int bits);
void SetEventActorFlags(int type, int bits);
int func_004CF4D0(int type, int b);
void SetEventActorStateOf(int type, int b, int motion);
int EventFadeInFromBlack();
int EventWait(int frames);
void EventAddActors(int type);
void EventRemoveActors(int type);
int EventScrollTo(int x, int y, int speed);
void EventFadeOutMusic();
void EventLoadBg(int number);
void EventFreeBg();
int EventMessages(const EventLine* lines);
void SlgPlaySe(int se);
void SlgPlayBgm(int track);
SlgActor* SceneFindCharacterActor(unsigned short unitType, unsigned short character);
void SlgEventDone();
int SlgGetEventFlag(int flag);
void SlgSetEventFlag(int flag);
void ResetBlinkOutEnemies();
int EventBlinkOutEnemies();
int func_00519750(...);
void func_004CFD70(...);
void func_005196F0();
int EventSlideInBg(int number);
void SlgStartGameWin();
int func_004CF320();
int EventLips(int message, int frames);
SlgActor* FindEventActor(int type);
void SlgSumUnitValues(SlgUnitData* unit);
void PlayWaitMessages(int arg, const EventLine* lines);
int SlgMostTrusted();
short func_00519870();
void PlayUnitOutRemark(int arg, int unit, const EventLine* choice);
void PlayMostTrustedRemark(int arg, const EventLine* pairs);
void PlayUnitRemark(int arg, int unit, const EventLine* choice);
void PlayActorRemark(int arg, int face, int message);
void PlayMessageAddTrust(int arg, int face, int message);

/* EVS14100.BIN and EVS14101.BIN. */
void Map14Event100(void)
{
    switch (g_eventStep) {
    case 0: func_004CE9F0(0x4f100); g_eventStep = 1; return;
    case 1:
        if (EventLoadBin("EVS14100.BIN", 0x60c0000) == 1) {
            ClearEventActorFlags(7, 0x80); ClearEventActorFlags(8, 0x80); ClearEventActorFlags(9, 0x80); ClearEventActorFlags(10, 0x80);
            ClearEventActorFlags(11, 0x80); ClearEventActorFlags(12, 0x80); ClearEventActorFlags(13, 0x80);
            func_004CF4D0(0x11, 0x200);
            g_eventStep = 2;
        }
        return;
    case 2: if (EventFadeInFromBlack() == 1) g_eventStep = 3; return;
    case 3: if (func_004CF4D0(0x11, 0x200) == 1) { SetEventActorStateOf(0x11, 0x200, 5); g_eventStep = 4; } return;
    case 4: if (EventWait(240) == 1) { EventAddActors(0x50); g_eventStep = 5; } return;
    case 5: if (EventScrollTo(0x4300000, 0xf00000, 0x200000) == 1) { EventFadeOutMusic(); g_eventStep = 6; } return;
    case 6: if (EventWait(48) == 1) { EventLoadBg(0xd0); g_eventStep = 7; } return;
    case 7: if (EventMessages(D_0054E2C4) == 1) { EventFreeBg(); func_004CE9E0(0x50); g_eventStep = 8; } return;
    case 8: if (EventMessages(D_0054E2CC) == 1) g_eventStep = 9; return;
    case 9: if (EventScrollTo(0x3ce0000, 0x5840000, 0x400000) == 1) { EventRemoveActors(0x50); g_eventStep = 10; } return;
    case 10: if (EventLoadAll("SEBE08.ALL") == 1) g_eventStep = 11; return;
    case 11:
        if (EventLoadBin("EVS14101.BIN", 0x60c0000) == 1) {
            EventAddActors(0x51); EventAddActors(0x52); EventAddActors(0x53); EventAddActors(0x54);
            EventAddActors(0x55); EventAddActors(0x56); EventAddActors(0x57); EventAddActors(0x5f);
            SlgPlaySe(0x86);
            g_eventStep = 12;
        }
        return;
    case 12:
        if (EventWait(15) == 1) {
            EventAddActors(0x58); EventAddActors(0x59); EventAddActors(0x5a); EventAddActors(0x5b);
            EventAddActors(0x5c); EventAddActors(0x5d); EventAddActors(0x5e);
            g_eventStep = 13;
        }
        return;
    case 13:
        if (EventMessages(D_0054E2D4) == 1) {
            SlgPlayBgm(14);
            EventResumeActors(0x58); EventResumeActors(0x59); EventResumeActors(0x5a); EventResumeActors(0x5b);
            EventResumeActors(0x5c); EventResumeActors(0x5d); EventResumeActors(0x5e);
            SlgPlaySe(0x83);
            g_eventStep = 14;
        }
        return;
    case 14:
        if (EventWait(120) == 1) {
            EventRemoveActors(0x51); EventRemoveActors(0x52); EventRemoveActors(0x53); EventRemoveActors(0x54);
            EventRemoveActors(0x55); EventRemoveActors(0x56); EventRemoveActors(0x57);
            g_eventStep = 15;
        }
        return;
    case 15: if (EventScrollTo(0x4300000, 0xf00000, 0x200000) == 1) g_eventStep = 16; return;
    /* the unit 0x5F (character 1) moves on: its proc (Map14WarpUnit) goes from state 1 to 2, then from 5 to 6 */
    case 16: if (EventMessages(D_0054E2DC) == 1) { ++SceneFindCharacterActor(0x5f, 1)->state; g_eventStep = 17; } return;
    case 17: if (EventWait(120) == 1) { ++SceneFindCharacterActor(0x5f, 1)->state; g_eventStep = 18; } return;
    case 18: if (EventWait(120) == 1) g_eventStep = 19; return;
    case 19:
        if (EventScrollTo(0x3ce0000, 0x5840000, 0x400000) == 1) {
            EventRemoveActors(0x58); EventRemoveActors(0x59); EventRemoveActors(0x5a); EventRemoveActors(0x5b);
            EventRemoveActors(0x5c); EventRemoveActors(0x5d); EventRemoveActors(0x5e); EventRemoveActors(0x5f);
            SetEventActorFlags(7, 0x80); SetEventActorFlags(8, 0x80); SetEventActorFlags(9, 0x80); SetEventActorFlags(10, 0x80);
            SetEventActorFlags(11, 0x80); SetEventActorFlags(12, 0x80); SetEventActorFlags(13, 0x80);
            g_eventStep = 20;
        }
        return;
    case 20: SlgEventDone(); return;
    }
}

void Map14Event105(void)
{
    switch (g_eventStep) {
    case 0: SlgPlayBgm(17); g_eventStep = 1; return;
    case 1: if (EventWait(120) == 1) g_eventStep = 2; return;
    case 2: if (EventMessages(D_0054E2E4) == 1) g_eventStep = 3; return;
    case 3: SlgEventDone(); return;
    }
}

/* Once flag 198 is set: the enemies blink out, then a background slides in ("BBG107.BIN"). */
void Map14Event110(void)
{
    switch (g_eventStep) {
    case 0: if (SlgGetEventFlag(198) == 1) { ResetBlinkOutEnemies(); g_eventStep = 1; } break;
    case 1: if (EventBlinkOutEnemies() == 1) { func_004CFD70(func_00519750("BBG107.BIN")); EventFadeOutMusic(); g_eventStep = 2; return; } break;
    case 2: if (EventMessages(D_0054E2EC) == 1) { SlgPlayBgm(18); g_eventStep = 3; return; } break;
    case 3: if (EventWait(60) == 1) { func_005196F0(); D_00B0E698 = 0xfec0; D_00B0E458 = 2; g_eventStep = 4; return; } break;
    case 4:
        if (EventSlideInBg(0x6b) != 0) { D_00B0E698 = 0; g_eventStep = 5; }
        D_00B0E458 += D_00B0E458 / 2;
        return;
    case 5: if (EventMessages(D_0054E2F4) == 1) g_eventStep = 6; break;
    case 6: SlgStartGameWin(); SlgEventDone(); return;
    }
}

void Map14Event115(int arg) { PlayWaitMessages(arg, D_0054E2FC); }
void Map14Event116(int arg) { PlayWaitMessages(arg, D_0054E304); }
void Map14Event117(int arg) { PlayWaitMessages(arg, D_0054E30C); }
void Map14Event118(int arg) { PlayWaitMessages(arg, D_0054E314); }
void Map14Event119(int arg) { PlayWaitMessages(arg, D_0054E31C); }
void Map14Event120(int arg) { PlayWaitMessages(arg, D_0054E324); }
void Map14Event121(int arg) { PlayWaitMessages(arg, D_0054E32C); }
/* The lines of the character SlgMostTrusted picks (the one of the highest SlgGetTrust value). */
void Map14Event125(int arg) { PlayWaitMessages(arg, D_0054E334[SlgMostTrusted()]); }
/* The lines of the character func_00519870 gives (from the game's variable 0x53). */
void Map14Event128(int arg) { PlayWaitMessages(arg, D_0054E36C[func_00519870()]); }
void Map14Event130(int arg) { PlayWaitMessages(arg, D_0054E3A4); }
void Map14Event135(int arg) { PlayWaitMessages(arg, D_0054E3AC); }

/* A choice (EventLips: message 60010, 120 frames), then the lines of the answer; each answer changes the unit
   type 28's unit (its field_08: unclear) and the third sets flag 902. */
void Map14Event400()
{
    switch ((unsigned)g_eventStep) {
    case 0: g_eventStep = 1; break;
    case 1: if (EventMessages(D_0054E3B4) == 1) g_eventStep = 2; break;
    case 2: if (func_004CF320() == 1) g_eventStep = 3; break;
    case 3: if (EventLips(60010, 120) == 1) g_eventStep = 4; break;
    case 4:
        if (EventMessages(D_0054E3BC[D_00AF2584]) == 1) {
            switch (D_00AF2584) {
            case 0: FindEventActor(28)->unit.field_08[1] = 2; SlgSumUnitValues(&FindEventActor(28)->unit); break;
            case 1: FindEventActor(28)->unit.field_08[1] = 2; SlgSumUnitValues(&FindEventActor(28)->unit); break;
            case 2: FindEventActor(28)->unit.field_08[0] = 17; SlgSumUnitValues(&FindEventActor(28)->unit); SlgSetEventFlag(902); SlgPlaySe(30); break;
            }
            g_eventStep = 5;
        }
        break;
    case 5: SlgEventDone(); return;
    }
}

/* 500-505: one of three lines by the character's value (PlayUnitOutRemark); 610-616 the same for Ogami's turn;
   520-525 and 530-535 one line each. */
void Map14Event500(int arg) { PlayUnitOutRemark(arg, 1, D_0054E3EC); }
void Map14Event501(int arg) { PlayUnitOutRemark(arg, 2, D_0054E3F8); }
void Map14Event502(int arg) { PlayUnitOutRemark(arg, 3, D_0054E404); }
void Map14Event503(int arg) { PlayUnitOutRemark(arg, 4, D_0054E410); }
void Map14Event504(int arg) { PlayUnitOutRemark(arg, 6, D_0054E41C); }
void Map14Event505(int arg) { PlayUnitOutRemark(arg, 5, D_0054E428); }
void Map14Event610(int arg) { PlayMostTrustedRemark(arg, D_0054E434); }
void Map14Event611(int arg) { PlayUnitRemark(arg, 1, D_0054E46C); }
void Map14Event612(int arg) { PlayUnitRemark(arg, 2, D_0054E480); }
void Map14Event613(int arg) { PlayUnitRemark(arg, 3, D_0054E494); }
void Map14Event614(int arg) { PlayUnitRemark(arg, 4, D_0054E4A8); }
void Map14Event615(int arg) { PlayUnitRemark(arg, 5, D_0054E4BC); }
void Map14Event616(int arg) { PlayUnitRemark(arg, 6, D_0054E4D0); }
void Map14Event520(int arg) { PlayActorRemark(arg, 30, 3338); }
void Map14Event521(int arg) { PlayActorRemark(arg, 75, 3339); }
void Map14Event522(int arg) { PlayActorRemark(arg, 111, 3340); }
void Map14Event523(int arg) { PlayActorRemark(arg, 156, 3342); }
void Map14Event524(int arg) { PlayActorRemark(arg, 138, 2414); }
void Map14Event525(int arg) { PlayActorRemark(arg, 210, 3341); }
void Map14Event530(int arg) { PlayMessageAddTrust(arg, 30, 2024); }
void Map14Event531(int arg) { PlayMessageAddTrust(arg, 75, 2046); }
void Map14Event532(int arg) { PlayMessageAddTrust(arg, 111, 2068); }
void Map14Event533(int arg) { PlayMessageAddTrust(arg, 156, 2092); }
void Map14Event534(int arg) { PlayMessageAddTrust(arg, 138, 2137); }
void Map14Event535(int arg) { PlayMessageAddTrust(arg, 210, 2114); }

/* The units 0x50's and 0x5F's proc (pos: where it shows on the screen). 0x5F (Map14Event100 moves it on) warps:
   it shrinks across while it stretches up (state 3), reappears at (0x580, 0x178) and grows back (4); 6 and 7 fade
   the blended actors out, 8 waits. */
void Map14WarpUnit(SlgActor* actor, int* pos)
{
    void SlgSetAnimeBank(SlgAnime* anime, int bank);
    void SlgRestartActorAnime(SlgActor* actor, int n);
    void SlgMoveAnime(int handle, int* pos);
    void SlgScaleAnime(int handle, int* scale);
    void SlgMapPointToScreen(int* screen, int* map);
    void func_00519830();
    int EventFadeBlendedActors(int, int, int);
    int xy[2];
    struct Scale { int x, y; };
    switch (actor->state) {
    case 0:
        SlgSetAnimeBank(actor->anime, 0);
        actor->anime->flags = 0;
        SlgRestartActorAnime(actor, 4);
        actor->state = 1;
    case 1:
        SlgMoveAnime(actor->anime->handle, pos);
        return;
    case 2: {
        Scale* scale = (Scale*)&g_map14WarpScaleX;
        Scale* start = (Scale*)&g_map14WarpStartX;
        scale->x = 0x10000; scale->y = 0x10000;
        *start = *scale;
        }
        actor->anime->userStartTime = actor->anime->userNow;
        actor->anime->userFrames = 0;
        SlgPlaySe(270);
        actor->state = 3;
    case 3:
        xy[0] = pos[0];
        xy[1] = pos[1] - g_map14WarpScaleY * 4;
        SlgMoveAnime(actor->anime->handle, xy);
        SlgScaleAnime(actor->anime->handle, &g_map14WarpScaleX);
        g_map14WarpScaleX = g_map14WarpStartX - (actor->anime->userFrames * 65536) / 16;
        g_map14WarpScaleY = g_map14WarpStartY + (actor->anime->userFrames * 262144) / 16;
        if (g_map14WarpScaleX <= 0) {
            g_map14WarpScaleX = 4096; g_map14WarpScaleY = 327680;
            actor->x = 0x5800000; actor->y = 0x1780000;
            SlgMapPointToScreen(pos, &actor->x);
            SlgPlaySe(271);
            actor->state = 4;
            g_map14WarpStartX = g_map14WarpScaleX; g_map14WarpStartY = g_map14WarpScaleY;
            actor->anime->userStartTime = actor->anime->userNow;
            return;
        }
        break;
    case 4:
        xy[0] = pos[0];
        xy[1] = pos[1] - g_map14WarpScaleY * 4;
        SlgMoveAnime(actor->anime->handle, xy);
        SlgScaleAnime(actor->anime->handle, &g_map14WarpScaleX);
        g_map14WarpScaleX = g_map14WarpStartX + (actor->anime->userFrames * 65536) / 16;
        g_map14WarpScaleY = g_map14WarpStartY - (actor->anime->userFrames * 262144) / 16;
        if (g_map14WarpScaleX >= 65536) {
            SlgSetAnimeBank(actor->anime, 0);
            SlgRestartActorAnime(actor, 4);
            actor->state = 5;
            return;
        }
        break;
    case 5:
        SlgMoveAnime(actor->anime->handle, pos);
        return;
    case 6:
        func_00519830();
        actor->anime->field_1E = 0x6000;
        actor->state = 7;
    case 7:
        SlgMoveAnime(actor->anime->handle, pos);
        if (EventFadeBlendedActors(0, 31, 2)) {
            g_map14WarpWait = 3;
            actor->state = 8;
            actor->anime->userStartTime = actor->anime->userNow;
            return;
        }
        break;
    case 8:
        if (g_map14WarpWait <= actor->anime->userFrames)
            actor->state = 9;
    }
}

/* Map 14's scene: hands its events to the SLG's event check (SlgStartEvents) and its units' procs to SetEventActorProcs;
   EventPlayMusic first (with an id of the map's: unclear). */
void StartMap14Events(void)
{
    void EventPlayMusic(int);
    void SlgStartEvents(const EventEntry* events);
    void SetEventActorProcs(void (**procs)());
    EventPlayMusic(0x1b);
    SlgStartEvents(g_map14Events);
    SetEventActorProcs(g_map14UnitProcs);
}
