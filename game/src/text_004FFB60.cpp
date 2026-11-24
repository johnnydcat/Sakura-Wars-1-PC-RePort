/* 39 functions from 0x004FFB60 to 0x005009A0: map 11's battle scene (SAKURA2/MAP/MAP11; its scenes EVS11nnn) (StartMap11Events starts them, Map11AddFixSprites is its callback), its script functions first. One original object: its data is its C's. */
#include "common.h"
#include "scene.h"
#include "slg.h"

/* The commands of event.h's region (G) and the SLG's the events use, as they call them. */
int EventMessages(const EventLine* lines);
int EventMessage(short face, short message);
SlgActor* FindEventActor(int type);
void SlgSetEventFlag(int flag);
void SlgClearEventFlag(int flag);
int SlgGetEventFlag(...);
void SlgPlaySe(int se);
void SlgEventDone();
extern int g_slgScrollHold;
extern short g_slgOrderCount;
int EventScrollTo(int x, int y, int speed);
void func_004CE9F0(int);
void EventAddActors(int type);
short SlgGetMacroVar(int var);
void SetEventActorStart(short type, short x, short y);
void EventPlaceUnits(short type);
SlgActor* FindUnitActor(int side, short unit);
void Map11BranchOnCharacterFlag(int character, unsigned ifSet, unsigned ifNot);
int EventFadeInFromBlack();
int EventFadeOutToBlack();
void EventFadeOutMusic();
int func_004CF310(...);
int func_004D0B00();
void ResetBlinkOutEnemies();
int EventBlinkOutEnemies();
int EventWait(int frames);
int EventFocusUnit(int side, int unit);
void SlgChangeStage(int stage);
void PlayUnitOutRemark(int arg, int unit, const EventLine* choice);
void PlayMostTrustedRemark(int arg, const EventLine* pairs);
void PlayUnitRemark(int arg, int unit, const EventLine* choice);
void PlayActorRemark(int arg, int face, int message);
void PlayMessageAddTrust(int arg, int face, int message);

extern int g_eventStep;

void Map11Event110(void);
void Map11Event130();
void Map11Event140(void);
void Map11Event150(void);
void Map11Event160(void);
void Map11Event170(void);
void Map11Event180(void);
void Map11Event190(void);
void Map11Event210(void);
void Map11Event211(void);
void Map11Event500(int arg);
void Map11Event501(int arg);
void Map11Event502(int arg);
void Map11Event503(int arg);
void Map11Event504(int arg);
void Map11Event505(int arg);
void Map11Event610(int arg);
void Map11Event611(int arg);
void Map11Event612(int arg);
void Map11Event613(int arg);
void Map11Event614(int arg);
void Map11Event615(int arg);
void Map11Event616(int arg);
void Map11Event520(int arg);
void Map11Event521(int arg);
void Map11Event522(int arg);
void Map11Event523(int arg);
void Map11Event524(int arg);
void Map11Event525(int arg);
void Map11Event530(int arg);
void Map11Event531(int arg);
void Map11Event532(int arg);
void Map11Event533(int arg);
void Map11Event534(int arg);
void Map11Event535(int arg);
void Map11Unit57Proc(char* p, int q);
void EventUnitPlaceAndPlayOnceDepthDown();
void func_00519080();
void func_005191A0();
extern char D_0054B144[], D_0054B15C[], D_0054B254[], D_0054B27C[], D_0054CE64[], D_0054CE6C[], D_0054DF6C[];   /* conditions of earlier scenes */

int D_0054ED4C[9] = {   /* read from its third int: the variables of the characters' values (Map11Event130) */
    0, 0, 10, 20, 30, 50, 60, 40,
    0,
};
/* The game's variables (one per character, 1 Sakura ... 6) that say who comes: Map11Event110 and Map11Event130
   read six of them, the sixth from D_0054ED84's first word (47). */
int D_0054ED70[5] = {
    17, 27, 37, 57, 67,
};
EventLine D_0054ED84[8] = {
    {47, 0}, {29, 10007}, {74, 10008}, {110, 10009}, {155, 10010}, {209, 10011}, {137, 10012}, {-1, 0},
};
/* (no end of its own: EventMessages goes on into D_0054EDAC, whose first line ends it) */
EventLine D_0054EDA4[2] = {
    {11, 10013}, {11, 10014},
};
EventLine D_0054EDAC[7] = {
    {-1, 0}, {29, 20000}, {74, 10015}, {110, 10016}, {155, 10017}, {209, 10018}, {137, 10019},
};
EventLine D_0054EDC8[7] = {
    {-1, 0}, {29, 10020}, {74, 10021}, {110, 10022}, {155, 10023}, {209, 10024}, {137, 10025},
};
EventLine D_0054EDE4[7] = {
    {-1, 0}, {29, 10026}, {74, 10027}, {110, 10028}, {155, 10029}, {209, 10030}, {137, 10031},
};
EventLine D_0054EE00[7] = {
    {-1, 0}, {29, 10032}, {74, 10033}, {110, 10034}, {155, 10035}, {209, 10036}, {137, 10037},
};
/* the faces of g_map11Character (Map11Event150; read as ints) */
int D_0054EE1C[7] = {
    0xffff, 29, 74, 110, 155, 209, 137,
};
EventLine D_0054EE38[9] = {
    {11, 10046}, {29, 10040}, {74, 10041}, {110, 10042}, {155, 10043}, {209, 10044}, {137, 10045}, {11, 10046}, {-1, 0},
};
EventLine D_0054EE5C[9] = {
    {11, 10053}, {29, 10047}, {74, 10048}, {110, 10049}, {155, 10050}, {209, 10051}, {137, 10052}, {11, 10053}, {-1, 0},
};
/* (its last 14 lines are 14 words read nowhere by their address: 14, 14, 14, 15 ... 35: unclear) */
EventLine D_0054EE80[23] = {
    {11, 10060}, {29, 10054}, {74, 10055}, {110, 10056}, {155, 10057}, {209, 10058}, {137, 10059}, {11, 10060}, {-1, 0}, {14, 0}, {14, 0}, {14, 0}, {15, 0}, {15, 0}, {15, 0}, {15, 0}, {16, 0}, {16, 0}, {35, 0}, {35, 0}, {35, 0}, {35, 0}, {35, 0},
};
void (*g_map11UnitProcs[15])() = {
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())Map11Unit57Proc,
    (void (*)())func_00519080,
    (void (*)())func_00519080,
    (void (*)())func_00519080,
    (void (*)())func_00519080,
    (void (*)())func_005191A0,
    (void (*)())func_005191A0,
    (void (*)())func_005191A0,
};
/* The fix sprites Map11AddFixSprites puts up: FixSpriteEntry's (type, sprite set, x | y << 16); an int array, as the game
   has it 4-aligned (an array of the struct would be 8-aligned) */
int D_0054EF18[57] = {
    1, 88, 0x33006c0,     2, 89, 0x2e80750,
    2, 89, 0x16805d0,     3, 90, 0x1e00480,
    4, 91, 0x1c802d0,     4, 91, 0x3f00420,
    5, 92, 0x6300720,     5, 92, 0x3500750,
    5, 92, 0x3c00720,     5, 92, 0x6a006f0,
    5, 92, 0x32007c0,     5, 92, 0x3b00690,
    5, 92, 0x6900660,     6, 93, 0x4800650,
    6, 93, 0x7600620,     7, 94, 0x77000e0,
    7, 94, 0x7d001a0,     7, 94, 0x7b00130,
    32, 0, 0x0,
};
/* (the conditions are char arrays: see text_004E1350) */
char D_0054EFFC[] = "F(446)&PP(IKA)&R(20);";
char D_0054F014[] = "F(445)&PP(IKO)&R(20);";
char D_0054F02C[] = "F(444)&PP(IIR)&R(20);";
char D_0054F044[] = "F(443)&PP(IMA)&R(20);";
char D_0054F05C[] = "F(442)&PP(ISU)&R(20);";
char D_0054F074[] = "F(441)&PP(ISA)&R(20);";
char D_0054F08C[] = "F(445)&CP(IKO);";
char D_0054F09C[] = "F(446)&CP(IKA);";
char D_0054F0AC[] = "F(444)&CP(IIR);";
char D_0054F0BC[] = "F(443)&CP(IMA);";
char D_0054F0CC[] = "F(442)&CP(ISU);";
char D_0054F0DC[] = "F(441)&CP(ISA);";
char D_0054F0EC[] = "F(427)|F(428)|F(429);";
char D_0054F104[] = "F(445)&KP(IKO);";
char D_0054F114[] = "F(446)&KP(IKA);";
char D_0054F124[] = "F(444)&KP(IIR);";
char D_0054F134[] = "F(443)&KP(IMA);";
char D_0054F144[] = "F(442)&KP(ISU);";
char D_0054F154[] = "F(441)&KP(ISA);";
char D_0054F164[] = "F(445)&NP(IKO);";
char D_0054F174[] = "F(446)&NP(IKA);";
char D_0054F184[] = "F(444)&NP(IIR);";
char D_0054F194[] = "F(443)&NP(IMA);";
char D_0054F1A4[] = "F(442)&NP(ISU);";
char D_0054F1B4[] = "F(441)&NP(ISA);";
const EventLine D_00523050[3] = {
    {36, 2029}, {36, 2027}, {31, 2028},
};
const EventLine D_0052305C[3] = {
    {81, 2051}, {81, 2049}, {76, 2050},
};
const EventLine D_00523068[3] = {
    {117, 2073}, {117, 2071}, {112, 2072},
};
const EventLine D_00523074[3] = {
    {162, 2097}, {162, 2095}, {162, 2096},
};
const EventLine D_00523080[3] = {
    {144, 2142}, {144, 2140}, {144, 2141},
};
const EventLine D_0052308C[3] = {
    {216, 2119}, {216, 2117}, {216, 2118},
};
const EventLine D_00523098[14] = {
    {0, 0}, {0, 0}, {30, 2025}, {30, 2026}, {75, 2047}, {75, 2048}, {111, 2069}, {111, 2070}, {156, 2093},
    {156, 2094}, {210, 2115}, {210, 2116}, {138, 2138}, {138, 2139},
};
const EventLine D_005230D0[5] = {
    {36, 2023}, {30, 2022}, {29, 2019}, {29, 2020}, {29, 2021},
};
const EventLine D_005230E4[5] = {
    {81, 2045}, {75, 2044}, {74, 2041}, {75, 2042}, {74, 2043},
};
const EventLine D_005230F8[5] = {
    {117, 2067}, {111, 2066}, {110, 2063}, {110, 2064}, {110, 2065},
};
const EventLine D_0052310C[5] = {
    {159, 2091}, {156, 2090}, {155, 2087}, {155, 2088}, {155, 2089},
};
const EventLine D_00523120[5] = {
    {216, 2113}, {210, 2112}, {209, 2109}, {209, 2110}, {209, 2111},
};
const EventLine D_00523134[5] = {
    {144, 2136}, {138, 2135}, {137, 2132}, {137, 2133}, {137, 2134},
};
const EventEntry g_map11Events[36] = {
    {11110, 0x8000, "", "", {110, 0}, "", {110, 0}, {0, 0}, Map11Event110},
    {11130, 0x8000, "", "", {130, 0}, "", {130, 0}, {0, 0}, Map11Event130},
    {11140, 0x8000, "", D_0054CE6C, {140, 0}, "", {140, 0}, {0, 0}, Map11Event140},
    {11150, 0x8000, "", D_0054CE64, {150, 0}, "", {150, 0}, {0, 0}, Map11Event150},
    {11190, 0x8000, D_0054DF6C, "", {190, 0}, "", {190, 0}, {0, 0}, Map11Event190},
    {11210, 0x2, "", D_0054B27C, {210, 0}, "", {210, 0}, {211, 0}, Map11Event210},
    {11211, 0x2, "", D_0054B27C, {211, 0}, "", {211, 0}, {210, 0}, Map11Event211},
    {11500, 0x8000, "", D_0054F1B4, {500, 0}, D_0054B254, {500, 0}, {0, 0}, (void (*)())Map11Event500},
    {11501, 0x8000, "", D_0054F1A4, {501, 0}, D_0054B254, {501, 0}, {0, 0}, (void (*)())Map11Event501},
    {11502, 0x8000, "", D_0054F194, {502, 0}, D_0054B254, {502, 0}, {0, 0}, (void (*)())Map11Event502},
    {11503, 0x8000, "", D_0054F184, {503, 0}, D_0054B254, {503, 0}, {0, 0}, (void (*)())Map11Event503},
    {11504, 0x8000, "", D_0054F174, {504, 0}, D_0054B254, {504, 0}, {0, 0}, (void (*)())Map11Event504},
    {11505, 0x8000, "", D_0054F164, {505, 0}, D_0054B254, {505, 0}, {0, 0}, (void (*)())Map11Event505},
    {11520, 0x4, "", D_0054F154, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map11Event520},
    {11521, 0x4, "", D_0054F144, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map11Event521},
    {11522, 0x4, "", D_0054F134, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map11Event522},
    {11523, 0x4, "", D_0054F124, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map11Event523},
    {11524, 0x4, "", D_0054F114, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map11Event524},
    {11525, 0x4, "", D_0054F104, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map11Event525},
    {11160, 0x8000, "", D_0054F0EC, {160, 0}, "", {160, 0}, {0, 0}, Map11Event160},
    {11170, 0x8000, "", D_0054F0EC, {170, 0}, "", {170, 0}, {0, 0}, Map11Event170},
    {11180, 0x8000, "", D_0054F0EC, {180, 0}, "", {180, 0}, {0, 0}, Map11Event180},
    {11530, 0x10, "", D_0054F0DC, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map11Event530},
    {11531, 0x10, "", D_0054F0CC, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map11Event531},
    {11532, 0x10, "", D_0054F0BC, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map11Event532},
    {11533, 0x10, "", D_0054F0AC, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map11Event533},
    {11534, 0x10, "", D_0054F09C, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map11Event534},
    {11535, 0x10, "", D_0054F08C, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map11Event535},
    {11610, 0x8, "", D_0054B15C, {0, 0}, D_0054B144, {0, 0}, {0, 0}, (void (*)())Map11Event610},
    {11611, 0x8, "", D_0054F074, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map11Event611},
    {11612, 0x8, "", D_0054F05C, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map11Event612},
    {11613, 0x8, "", D_0054F044, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map11Event613},
    {11614, 0x8, "", D_0054F02C, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map11Event614},
    {11615, 0x8, "", D_0054F014, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map11Event615},
    {11616, 0x8, "", D_0054EFFC, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map11Event616},
    {0, 0, 0, 0, {0, 0}, 0, {0, 0}, {0, 0}, 0},
};
extern const short D_005235C8[124] = {   /* (nothing refers to it by its address) */
    36, 2029, 36, 2027, 31, 2028, 81, 2051, 81, 2049, 76, 2050, 117, 2073, 117, 2071,
    112, 2072, 162, 2097, 162, 2095, 158, 2096, 144, 2142, 144, 2140, 144, 2141, 212, 2119,
    216, 2117, 216, 2118, 0, 0, 0, 0, 1, 2025, 1, 2026, 2, 2047, 2, 2048,
    3, 2069, 3, 2070, 4, 2093, 4, 2094, 5, 2115, 5, 2116, 6, 2138, 6, 2139,
    1, 2023, 1, 2022, 1, 2019, 1, 2020, 1, 2021, 2, 2045, 2, 2044, 2, 2041,
    2, 2042, 2, 2043, 3, 2067, 3, 2066, 3, 2063, 3, 2064, 3, 2065, 4, 2067,
    4, 2066, 4, 2063, 4, 2064, 4, 2065, 5, 2113, 5, 2112, 5, 2109, 5, 2110,
    5, 2111, 6, 2113, 6, 2112, 6, 2109, 6, 2110, 6, 2111,
};

int g_map11Character = 0;   /* the character Map11Event130 picked (1 Sakura ... 6) */
int D_00B0E6E8 = 0;   /* (nothing refers to it by its address) */
int D_00B0E6EC = 0;
int D_00B0E6F0[17] = {0};   /* (nothing refers to it by its address) */
int D_00B0E734 = 0;


/* Map 11's start: the unit 0x57 is added, and the flags 441-446 say which of the six characters (1 Sakura ... 6)
   come (the game's variables D_0054ED70[0..5]: set when non-zero); those who come start at the points of pt. */
void Map11Event110(void)
{
    extern short g_slgOrderCount;
    int pt[6];
    pt[0] = 0x5d8; pt[1] = 0x138; pt[2] = 0x5d0; pt[3] = 0x108; pt[4] = 0x668; pt[5] = 0x150;
    func_004CE9F0(0x4f100);
    switch (g_eventStep) {
    case 0: {
        func_004CE9F0(0x4f100);
        EventAddActors(0x57);
        FindEventActor(0x57);
        int flag = 441;
        const int* var = D_0054ED70;
        int i;
        for (i = 6; i != 0; i--, var++, flag++) {
            if ((short)SlgGetMacroVar(*var)) SlgSetEventFlag(flag);
            else SlgClearEventFlag(flag);
        }
        int* p = pt;
        short unit;
        for (unit = 1, flag = 441; unit <= 6; unit++, flag++) {
            if (SlgGetEventFlag(flag) == 1) {
                short x = *p++;
                short y = *p++;
                SetEventActorStart(unit, x, y);
                EventPlaceUnits(unit);
                FindUnitActor(0, unit)->facing = 2;
            }
        }
        g_slgState.orderPlace = g_slgOrderCount;
        g_eventStep = 1;
        break;
    }
    case 1:
        if (EventFadeInFromBlack() == 1) SlgEventDone();
        break;
    }
}

/* Each of the six who came says a line (Map11BranchOnCharacterFlag skips those who didn't); then the one of them whose value
   (the game's variables D_0054ED4C[2..7]) is highest is g_map11Character, and speaks. */
void Map11Event130()
{
    switch ((unsigned)g_eventStep) {
    case 0:
        g_eventStep = 1;
    case 1:
        if (EventMessage(11, 10000) == 1) g_eventStep = 2;
        return;
    case 2: Map11BranchOnCharacterFlag(1, 3, 4); return;
    case 3: if (EventMessage(29, 10001) == 1) g_eventStep = 4; return;
    case 4: Map11BranchOnCharacterFlag(2, 5, 6); return;
    case 5: if (EventMessage(74, 10002) == 1) g_eventStep = 6; return;
    case 6: Map11BranchOnCharacterFlag(3, 7, 8); return;
    case 7: if (EventMessage(110, 10003) == 1) g_eventStep = 8; return;
    case 8: Map11BranchOnCharacterFlag(4, 9, 10); return;
    case 9: if (EventMessage(155, 10004) == 1) g_eventStep = 10; return;
    case 10: Map11BranchOnCharacterFlag(5, 11, 12); return;
    case 11: if (EventMessage(209, 10005) == 1) g_eventStep = 12; return;
    case 12: Map11BranchOnCharacterFlag(6, 13, 14); return;
    case 13: if (EventMessage(137, 10006) == 1) g_eventStep = 14; return;
    case 14: {
        int best = 0;
        g_map11Character = 1;
        int character = 1;
        int off = 0;
        do {
            /* (byte offsets into the two tables, as the game's) */
            if (SlgGetMacroVar(*(const int*)((const char*)D_0054ED70 + off)) == 1) {
                if (best < (unsigned short)SlgGetMacroVar(*(const int*)((const char*)&D_0054ED4C[2] + off))) {
                    best = (unsigned short)SlgGetMacroVar(*(const int*)((const char*)&D_0054ED4C[2] + off));
                    g_map11Character = character;
                }
            }
            off += 4;
            ++character;
        } while (off <= 20);
        g_eventStep = 15;
    }
    case 15:
        if (EventMessage(D_0054ED84[g_map11Character].face, D_0054ED84[g_map11Character].message) == 1) g_eventStep = 16;
        return;
    case 16:
        if (EventScrollTo(0x780000, 0x4f80000, 0x80000) == 1) g_eventStep = 17;
        return;
    case 17: {
        int r = EventMessages(D_0054EDA4);
        if (r == 1) {
            g_slgScrollHold = r;
            SlgEventDone();
        }
        return;
    }
    }
}

/* The next step: ifSet if the character came (its flag 440 + character), else ifNot. */
void Map11BranchOnCharacterFlag(int character, unsigned ifSet, unsigned ifNot)
{
    if (SlgGetEventFlag(character + 440) == 1) {
        g_eventStep = ifSet;
        return;
    }
    g_eventStep = ifNot;
}

/* g_map11Character's lines, between scrolls. */
void Map11Event140(void)
{
    switch (g_eventStep) {
    case 0:
        if (EventMessage(D_0054EDAC[g_map11Character].face, D_0054EDAC[g_map11Character].message) == 1)
            g_eventStep = 1;
        break;
    case 1:
        if (EventScrollTo(0x2500000, 0x5a00000, 0x80000) == 1)
            g_eventStep = 2;
        break;
    case 2:
        if (EventMessage(D_0054EDC8[g_map11Character].face, D_0054EDC8[g_map11Character].message) == 1)
            g_eventStep = 3;
        break;
    case 3:
        if (EventScrollTo(0x4380000, 0x4700000, 0x80000) == 1)
            g_eventStep = 4;
        break;
    case 4:
        if (EventMessage(D_0054EDE4[g_map11Character].face, D_0054EDE4[g_map11Character].message) == 1)
            g_eventStep = 5;
        break;
    case 5:
        if (EventScrollTo(0x1000000, 0x1700000, 0x80000) == 1)
            g_eventStep = 6;
        break;
    case 6:
        if (EventMessage(D_0054EE00[g_map11Character].face, D_0054EE00[g_map11Character].message) == 1) {
            g_slgScrollHold = 0;
            SlgEventDone();
        }
        break;
    }
}

void Map11Event150(void)
{
    switch (g_eventStep) {
    case 0:
        if (EventScrollTo(0x5100000, 0x380000, 0x80000) == 1)
            g_eventStep = 1;
        break;
    case 1:
        if (EventMessage(11, 10038) == 1)
            g_eventStep = 2;
        break;
    case 2: {
        int face = D_0054EE1C[g_map11Character];
        if (EventMessage(face, 3094) == 1)
            SlgEventDone();
        break; }
    }
}

/* 160, 170, 180: a line of eight by D_00AF9004 (its low 3 bits: unclear what it counts); the flags 427-429 are
   cleared. */
void Map11Event160(void)
{
    extern unsigned char D_00AF9004;
    const EventLine* line = &D_0054EE38[D_00AF9004 & 7];
    if (EventMessage(line->face, line->message) == 1) {
        SlgClearEventFlag(427);
        SlgClearEventFlag(428);
        SlgClearEventFlag(429);
        SlgEventDone();
    }
}

void Map11Event170(void)
{
    extern unsigned char D_00AF9004;
    const EventLine* line = &D_0054EE5C[D_00AF9004 & 7];
    if (EventMessage(line->face, line->message) == 1) {
        SlgClearEventFlag(427);
        SlgClearEventFlag(428);
        SlgClearEventFlag(429);
        SlgEventDone();
    }
}

void Map11Event180(void)
{
    extern unsigned char D_00AF9004;
    const EventLine* line = &D_0054EE80[D_00AF9004 & 7];
    if (EventMessage(line->face, line->message) == 1) {
        SlgClearEventFlag(427);
        SlgClearEventFlag(428);
        SlgClearEventFlag(429);
        SlgEventDone();
    }
}

/* The end of the battle: the enemies blink out, the unit 0x57 (Map11Unit57Proc) goes from state 2 to 4, then the
   stage changes to 21. */
void Map11Event190(void)
{
    switch (g_eventStep) {
    case 0:
        EventFadeOutMusic();
        g_eventStep = 1;
        break;
    case 1:
        if (func_004CF310(D_00B0E734) == 1) { SlgPlaySe(0x10d); g_eventStep = 2; }
        break;
    case 2:
        if (func_004D0B00() == 1) { SlgPlaySe(0x10d); g_eventStep = 3; }
        break;
    case 3:
        if (func_004D0B00() == 1) g_eventStep = 4;
        break;
    case 4:
        if (EventMessage(15, 10061) == 1) { SlgPlaySe(0x10d); g_eventStep = 5; }
        break;
    case 5:
        if (func_004D0B00() == 1) { SlgPlaySe(0x10d); g_eventStep = 6; }
        break;
    case 6:
        if (func_004D0B00() == 1) g_eventStep = 7;
        break;
    case 7:
        ResetBlinkOutEnemies();
        g_eventStep = 8;
        break;
    case 8:
        if (EventBlinkOutEnemies() == 1) g_eventStep = 9;
        break;
    case 9:
        g_eventStep = 10;
    case 10:
        if (EventScrollTo((int)0x780000, 0x4f80000, 0x80000) == 1) g_eventStep = 11;
        break;
    case 11:
        FindEventActor(0x57)->state = 2;
        g_eventStep = 12;
    case 12:
        if (FindEventActor(0x57)->state == 4) g_eventStep = 13;
        break;
    case 13:
        if (EventWait(120) == 1) g_eventStep = 14;
        break;
    case 14:
        if (EventFocusUnit(0, 0) == 1) g_eventStep = 15;
        break;
    case 15:
        if (EventMessage(11, 10062) == 1) g_eventStep = 16;
        break;
    case 16:
        if (EventFadeOutToBlack() == 1) { SlgChangeStage(21); SlgEventDone(); }
        break;
    }
}

void Map11Event210(void)
{
    if (EventMessage(239, 10063) == 1) {
        SlgEventDone();
        return;
    }
}

void Map11Event211(void)
{
    if (EventMessage(239, 10064) == 1) {
        SlgEventDone();
        return;
    }
}

/* 500-505: one of three lines by the character's value (PlayUnitOutRemark); 610-616 the same for Ogami's turn;
   520-525 and 530-535 one line each. */
void Map11Event500(int arg) { PlayUnitOutRemark(arg, 1, D_00523050); }
void Map11Event501(int arg) { PlayUnitOutRemark(arg, 2, D_0052305C); }
void Map11Event502(int arg) { PlayUnitOutRemark(arg, 3, D_00523068); }
void Map11Event503(int arg) { PlayUnitOutRemark(arg, 4, D_00523074); }
void Map11Event504(int arg) { PlayUnitOutRemark(arg, 6, D_00523080); }
void Map11Event505(int arg) { PlayUnitOutRemark(arg, 5, D_0052308C); }
void Map11Event610(int arg) { PlayMostTrustedRemark(arg, D_00523098); }
void Map11Event611(int arg) { PlayUnitRemark(arg, 1, D_005230D0); }
void Map11Event612(int arg) { PlayUnitRemark(arg, 2, D_005230E4); }
void Map11Event613(int arg) { PlayUnitRemark(arg, 3, D_005230F8); }
void Map11Event614(int arg) { PlayUnitRemark(arg, 4, D_0052310C); }
void Map11Event615(int arg) { PlayUnitRemark(arg, 5, D_00523120); }
void Map11Event616(int arg) { PlayUnitRemark(arg, 6, D_00523134); }
void Map11Event520(int arg) { PlayActorRemark(arg, 30, 3338); }
void Map11Event521(int arg) { PlayActorRemark(arg, 75, 3339); }
void Map11Event522(int arg) { PlayActorRemark(arg, 111, 3340); }
void Map11Event523(int arg) { PlayActorRemark(arg, 156, 3342); }
void Map11Event524(int arg) { PlayActorRemark(arg, 138, 2414); }
void Map11Event525(int arg) { PlayActorRemark(arg, 210, 3341); }
void Map11Event530(int arg) { PlayMessageAddTrust(arg, 30, 2024); }
void Map11Event531(int arg) { PlayMessageAddTrust(arg, 75, 2046); }
void Map11Event532(int arg) { PlayMessageAddTrust(arg, 111, 2068); }
void Map11Event533(int arg) { PlayMessageAddTrust(arg, 156, 2092); }
void Map11Event534(int arg) { PlayMessageAddTrust(arg, 138, 2137); }
void Map11Event535(int arg) { PlayMessageAddTrust(arg, 210, 2114); }

/* The unit 0x57's proc: placed on its cell, it stands (bank 0); from state 2 (Map11Event190) it plays bank 1 once
   (state 4 when it's over). Its alpha pulses with its frames, unless the stage is being changed. */
void Map11Unit57Proc(SlgActor* actor, int* pos)
{
    void SlgAddCellHeight(short* cell, int x, int y);
    void EventPlaceActor(SlgActor* actor);
    void SlgSetAnimeBank(SlgAnime* anime, int bank);
    void SlgRestartActorAnime(SlgActor* actor, int n);
    void SlgMoveAnime(int handle, int* pos);
    void SlgSetAnimeFlags(SlgAnime* anime, int n);
    int SlgIsAnimeFinished(SlgAnime* anime);
    void StopAnime(int* handle);
    void SlgSetAnimeAlpha(SlgAnime* anime, int alpha);
    SlgAnime* anime = actor->anime;
    short xy[2];
    switch (actor->state) {
    case 0:
        SlgAddCellHeight(xy, (int)(short)(actor->x >> 16), (int)(short)(actor->y >> 16));
        EventPlaceActor(actor);
        SlgSetAnimeBank(anime, 0);
        SlgRestartActorAnime(actor, 4);
        D_00B0E6EC = 0;
        actor->state = 1;
    case 1:
        anime->field_1E = 0;
        SlgMoveAnime(anime->handle, pos);
        break;
    case 2:
        SlgSetAnimeBank(anime, 1);
        SlgSetAnimeFlags(anime, 1);
        SlgRestartActorAnime(actor, 4);
        actor->state = 3;
    case 3:
        anime->field_1E = 0;
        SlgMoveAnime(anime->handle, pos);
        if (SlgIsAnimeFinished(anime)) {
            StopAnime(&anime->handle);
            actor->state = 4;
        }
    }
    if (!(g_slgFlags & 0x20)) {
        int frames = actor->anime->userFrames;
        int r = frames % 32;
        if ((frames / 32) & 1) r = 32 - r;
        SlgSetAnimeAlpha(anime, (r / 2 + 16) * 256 / 32 + 0x20000);
    }
}

/* Map 11's scene: hands its events to the SLG's event check (SlgStartEvents) and its units' procs to SetEventActorProcs;
   EventPlayMusic first (with an id of the map's: unclear). */
void StartMap11Events(void)
{
    void EventPlayMusic(int);
    void SlgStartEvents(const EventEntry* events);
    void SetEventActorProcs(void (**procs)());
    void EventDelayCall(void (*proc)());
    void Map11AddFixSprites();
    EventPlayMusic(0x1e);
    SlgStartEvents(g_map11Events);
    SetEventActorProcs(g_map11UnitProcs);
    EventDelayCall(Map11AddFixSprites);
}
/* (EventDelayCall's: the fix sprites of D_0054EF18 put up) */
void Map11AddFixSprites(void)
{
    void AddFixSprites(const FixSpriteEntry* list);
    AddFixSprites((FixSpriteEntry*)D_0054EF18);
}
