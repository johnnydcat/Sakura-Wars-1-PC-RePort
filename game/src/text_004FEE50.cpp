/* 38 functions from 0x004FEE50 to 0x004FFB60: map 12's battle scene (SAKURA2/MAP/MAP12; its scenes EVS12nnn) (g_map12Events; StartMap12Events starts them, Map12AddFixSprites is its callback), its script functions first. One original object: its data is its C's. */
#include "common.h"
#include "scene.h"
#include "slg.h"

extern int g_eventStep;

void Map12Event100();
void Map12Event199(void);
void Map12Event102(void);
void Map12Event103(void);
void Map12Event104();
void Map12Event106(int arg);
void Map12Event107(int arg);
void Map12Event200(int arg);
void Map12Event201(int arg);
void Map12Event202(int arg);
void Map12Event500(int arg);
void Map12Event501(int arg);
void Map12Event502(int arg);
void Map12Event503(int arg);
void Map12Event504(int arg);
void Map12Event505(int arg);
void Map12Event610(int arg);
void Map12Event611(int arg);
void Map12Event612(int arg);
void Map12Event613(int arg);
void Map12Event614(int arg);
void Map12Event615(int arg);
void Map12Event616(int arg);
void Map12Event520(int arg);
void Map12Event521(int arg);
void Map12Event522(int arg);
void Map12Event523(int arg);
void Map12Event524(int arg);
void Map12Event525(int arg);
void Map12Event530(int arg);
void Map12Event531(int arg);
void Map12Event532(int arg);
void Map12Event533(int arg);
void Map12Event534(int arg);
void Map12Event535(int arg);
void Map12Unit57Proc(SlgActor* actor, int* pos);
void func_00518FE0();
void func_00519080();
extern char D_0054B0E4[], D_0054B0F4[], D_0054B104[], D_0054B114[], D_0054B124[], D_0054B134[], D_0054B16C[], D_0054B178[], D_0054B184[], D_0054B190[], D_0054B19C[], D_0054B1A8[], D_0054B1B4[], D_0054B1C0[], D_0054B1CC[], D_0054B1D8[], D_0054B1E4[], D_0054B1F0[], D_0054B218[], D_0054B224[], D_0054B230[], D_0054B23C[], D_0054B248[], D_0054B254[], D_0054B260[], D_0054B27C[], D_0054CDE4[], D_0054CDF0[], D_0054E2A4[];   /* conditions of earlier scenes */

EventLine D_0054E7C0[2] = {
    {2, 3146}, {-1, 0},
};
EventLine D_0054E7C8[3] = {
    {294, 10040}, {292, 10041}, {-1, 0},
};
EventLine D_0054E7D4[2] = {
    {299, 10042}, {-1, 0},
};
EventLine D_0054E7DC[3] = {
    {304, 10043}, {304, 10044}, {-1, 0},
};
EventLine D_0054E7E8[3] = {
    {262, 10045}, {262, 10046}, {-1, 0},
};
EventLine D_0054E7F4[3] = {
    {239, 3147}, {2, 10001}, {-1, 0},
};
short D_0054E800[8] = {
    2, 56, 65, 101, 146, 200, 128, 0,
};
EventLine D_0054E810[9][3] = {
    {{-1, 0}, {0, 0}, {0, 0}}, {{60, 10002}, {6, 10008}, {-1, 0}}, {{69, 10003}, {6, 10008}, {-1, 0}}, {{105, 10004}, {6, 10008}, {-1, 0}}, {{150, 10006}, {6, 10008}, {-1, 0}}, {{204, 10007}, {6, 10008}, {-1, 0}}, {{132, 10005}, {6, 10008}, {-1, 0}}, {{-1, 0}, {0, 0}, {0, 0}}, {{0, 0}, {0, 0}, {0, 0}},
};
EventLine D_0054E87C[6][6] = {
    {{6, 10009}, {60, 10010}, {239, 10016}, {235, 10017}, {2, 10018}, {-1, 0}}, {{6, 10009}, {69, 10011}, {239, 10016}, {235, 10017}, {2, 10018}, {-1, 0}}, {{6, 10009}, {105, 10012}, {239, 10016}, {235, 10017}, {2, 10018}, {-1, 0}}, {{6, 10009}, {150, 10014}, {239, 10016}, {235, 10017}, {2, 10018}, {-1, 0}}, {{6, 10009}, {204, 10015}, {239, 10016}, {235, 10017}, {2, 10018}, {-1, 0}}, {{6, 10009}, {132, 10013}, {239, 10016}, {235, 10017}, {2, 10018}, {-1, 0}},
};
EventLine D_0054E90C[2] = {
    {2, 10019}, {-1, 0},
};
EventLine D_0054E914[3] = {
    {239, 10020}, {239, 10021}, {-1, 0},
};
/* the game's variables the units' hp and kiai are kept in (0 Ogami ... 6: Map12Event104) */
int D_0054E920[7] = {
    75, 15, 25, 35, 55, 65, 45,
};
int D_0054E93C[7] = {
    76, 16, 26, 36, 56, 66, 46,
};
EventLine D_0054E958[2] = {
    {239, 10031}, {-1, 0},
};
EventLine D_0054E960[2] = {
    {239, 10032}, {-1, 0},
};
EventLine D_0054E968[7][2] = {
    {{-1, 0}, {0, 0}}, {{239, 15000}, {-1, 0}}, {{239, 15001}, {-1, 0}}, {{239, 15002}, {-1, 0}}, {{239, 15003}, {-1, 0}}, {{239, 15005}, {-1, 0}}, {{239, 15004}, {-1, 0}},
};
EventLine D_0054E9A0[7][2] = {
    {{-1, 0}, {0, 0}}, {{239, 15000}, {-1, 0}}, {{239, 15001}, {-1, 0}}, {{239, 15002}, {-1, 0}}, {{239, 15003}, {-1, 0}}, {{239, 15005}, {-1, 0}}, {{239, 15004}, {-1, 0}},
};
EventLine D_0054E9D8[7][2] = {
    {{-1, 0}, {0, 0}}, {{239, 15000}, {-1, 0}}, {{239, 15001}, {-1, 0}}, {{239, 15002}, {-1, 0}}, {{239, 15003}, {-1, 0}}, {{239, 15005}, {-1, 0}}, {{239, 15004}, {-1, 0}},
};
EventLine D_0054EA10[3] = {
    {63, 2029}, {63, 2027}, {58, 2028},
};
EventLine D_0054EA1C[3] = {
    {72, 2051}, {72, 2049}, {67, 2050},
};
EventLine D_0054EA28[3] = {
    {108, 2073}, {108, 2071}, {103, 2072},
};
EventLine D_0054EA34[3] = {
    {153, 2097}, {153, 2095}, {153, 2096},
};
EventLine D_0054EA40[3] = {
    {135, 2142}, {135, 2140}, {135, 2141},
};
EventLine D_0054EA4C[3] = {
    {207, 2119}, {207, 2117}, {207, 2118},
};
EventLine D_0054EA58[14] = {
    {-1, 0}, {-1, 0}, {57, 2025}, {57, 2026}, {66, 2047}, {66, 2048}, {102, 2069}, {102, 2070}, {147, 2093},
    {147, 2094}, {201, 2115}, {201, 2116}, {129, 2138}, {129, 2139},
};
EventLine D_0054EA90[5] = {
    {63, 2023}, {57, 2022}, {56, 2019}, {56, 2020}, {56, 2021},
};
EventLine D_0054EAA4[5] = {
    {72, 2045}, {66, 2044}, {65, 2041}, {66, 2042}, {65, 2043},
};
EventLine D_0054EAB8[5] = {
    {108, 2067}, {102, 2066}, {101, 2063}, {101, 2064}, {101, 2065},
};
EventLine D_0054EACC[5] = {
    {150, 2091}, {147, 2090}, {146, 2087}, {146, 2088}, {146, 2089},
};
EventLine D_0054EAE0[5] = {
    {207, 2113}, {201, 2112}, {200, 2109}, {200, 2110}, {200, 2111},
};
EventLine D_0054EAF4[5] = {
    {135, 2136}, {129, 2134}, {128, 2132}, {128, 2133}, {128, 2134},
};
/* the bank of the units 87-90's animation by their character */
short D_0054EB08[4] = {
    1, 0, 0, 0,
};
void (*g_map12UnitProcs[16])() = {
    (void (*)())func_00518FE0,
    (void (*)())func_00518FE0,
    (void (*)())func_00518FE0,
    (void (*)())func_00518FE0,
    (void (*)())func_00518FE0,
    (void (*)())func_00518FE0,
    (void (*)())func_00518FE0,
    (void (*)())Map12Unit57Proc,
    (void (*)())Map12Unit57Proc,
    (void (*)())Map12Unit57Proc,
    (void (*)())Map12Unit57Proc,
    (void (*)())func_00519080,
    (void (*)())func_00519080,
    (void (*)())func_00519080,
    (void (*)())func_00519080,
    0,
};
FixSpriteEntry D_0054EB50[9] = {
    {1, 91, 720, 504},
    {1, 91, 1248, 768},
    {2, 92, 1054, 524},
    {2, 92, 1200, 600},
    {3, 93, 1056, 480},
    {3, 93, 1298, 598},
    {4, 94, 766, 532},
    {4, 94, 1200, 746},
    {32, 0, 0, 0},
};
/* (the conditions are char arrays: see text_004E1350) */
char D_0054EBBC[] = "F(104);";
char D_0054EBC4[] = "F(103)|F(201);";
char D_0054EBD4[] = "F(200);";
char D_0054EBDC[] = "(LP(IOG,1,1200,480)>0)&(LP(ISA,1,1200,480)>0|NP(ISA))&(LP(ISU,1,1200,480)>0|NP(ISU))&(LP(IMA,1,1200,480)>0|NP(IMA))&(LP(IIR,1,1200,480)>0|NP(IIR))&(LP(IKO,1,1200,480)>0|NP(IKO))&(LP(IKA,1,1200,480)>0|NP(IKA));";
char D_0054ECB0[] = "F(103);";
char D_0054ECB8[] = "T()>1;";
char D_0054ECC0[] = "F(99);";
char D_0054ECC8[] = "(PP(IOG)&M(MA))|(PP(ISA)&M(MA))|(PP(ISU)&M(MA))|(PP(IMA)&M(MA))|(PP(IIR)&M(MA))|(PP(IKO)&M(MA))|(PP(IKA)&M(MA));";
const EventEntry g_map12Events[36] = {
    {12100, 0x8000, "", "", {100, 0}, "", {100, 0}, {0, 0}, Map12Event100},
    {12199, 0x2, "", D_0054ECC8, {99, 0}, "", {99, 0}, {0, 0}, Map12Event199},
    {12102, 0x4, D_0054ECC0, "", {102, 0}, "", {102, 0}, {0, 0}, Map12Event102},
    {12103, 0x1, D_0054E2A4, D_0054ECB8, {103, 0}, "", {103, 0}, {0, 0}, Map12Event103},
    {12104, 0x4, D_0054ECB0, D_0054EBDC, {104, 0}, "", {104, 0}, {0, 0}, Map12Event104},
    {12106, 0x2, D_0054EBD4, D_0054B27C, {103, 0}, "", {0, 0}, {0, 0}, (void (*)())Map12Event106},
    {12107, 0x2, D_0054EBC4, D_0054B27C, {104, 0}, "", {0, 0}, {0, 0}, (void (*)())Map12Event107},
    {12200, 0x2, "", D_0054B27C, {200, 0}, "", {200, 0}, {0, 0}, (void (*)())Map12Event200},
    {12201, 0x2, D_0054ECB0, D_0054B27C, {201, 0}, "", {201, 0}, {0, 0}, (void (*)())Map12Event201},
    {12202, 0x2, D_0054EBBC, D_0054B27C, {202, 0}, "", {202, 0}, {0, 0}, (void (*)())Map12Event202},
    {500, 0x8000, "", D_0054B260, {500, 0}, D_0054B254, {500, 0}, {0, 0}, (void (*)())Map12Event500},
    {501, 0x8000, "", D_0054B248, {501, 0}, D_0054B254, {501, 0}, {0, 0}, (void (*)())Map12Event501},
    {502, 0x8000, "", D_0054B23C, {502, 0}, D_0054B254, {502, 0}, {0, 0}, (void (*)())Map12Event502},
    {503, 0x8000, "", D_0054B230, {503, 0}, D_0054B254, {503, 0}, {0, 0}, (void (*)())Map12Event503},
    {504, 0x8000, "", D_0054B224, {504, 0}, D_0054B254, {504, 0}, {0, 0}, (void (*)())Map12Event504},
    {505, 0x8000, "", D_0054B218, {505, 0}, D_0054B254, {505, 0}, {0, 0}, (void (*)())Map12Event505},
    {520, 0x4, "", D_0054B1F0, {520, 0}, "", {0, 0}, {0, 0}, (void (*)())Map12Event520},
    {521, 0x4, "", D_0054B1E4, {521, 0}, "", {0, 0}, {0, 0}, (void (*)())Map12Event521},
    {522, 0x4, "", D_0054B1D8, {522, 0}, "", {0, 0}, {0, 0}, (void (*)())Map12Event522},
    {523, 0x4, "", D_0054B1CC, {523, 0}, "", {0, 0}, {0, 0}, (void (*)())Map12Event523},
    {524, 0x4, "", D_0054B1C0, {524, 0}, "", {0, 0}, {0, 0}, (void (*)())Map12Event524},
    {525, 0x4, "", D_0054B1B4, {525, 0}, "", {0, 0}, {0, 0}, (void (*)())Map12Event525},
    {530, 0x10, "", D_0054B1A8, {530, 0}, "", {0, 0}, {0, 0}, (void (*)())Map12Event530},
    {531, 0x10, "", D_0054B19C, {531, 0}, "", {0, 0}, {0, 0}, (void (*)())Map12Event531},
    {532, 0x10, "", D_0054B190, {532, 0}, "", {0, 0}, {0, 0}, (void (*)())Map12Event532},
    {533, 0x10, "", D_0054B184, {533, 0}, "", {0, 0}, {0, 0}, (void (*)())Map12Event533},
    {534, 0x10, "", D_0054B178, {534, 0}, "", {0, 0}, {0, 0}, (void (*)())Map12Event534},
    {535, 0x10, "", D_0054B16C, {535, 0}, "", {0, 0}, {0, 0}, (void (*)())Map12Event535},
    {610, 0x8, "", D_0054CDF0, {0, 0}, D_0054CDE4, {0, 0}, {0, 0}, (void (*)())Map12Event610},
    {611, 0x8, "", D_0054B134, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map12Event611},
    {612, 0x8, "", D_0054B124, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map12Event612},
    {613, 0x8, "", D_0054B114, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map12Event613},
    {614, 0x8, "", D_0054B104, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map12Event614},
    {615, 0x8, "", D_0054B0F4, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map12Event615},
    {616, 0x8, "", D_0054B0E4, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map12Event616},
    {0, 0, 0, 0, {0, 0}, 0, {0, 0}, {0, 0}, 0},
};

int D_00B0E6B8[1] = {0};
int D_00B0E6BC[10] = {0};

/* The commands of event.h's region (G) and the SLG's the events use, as they call them. */
void func_004CE9F0(...);
SlgActor* FindUnitActor(unsigned short side, unsigned short unit);
SlgActor* FindEventActorOf(unsigned short type, unsigned short b);
void SlgUpdateTrustBonus(SlgActor* actor);
int EventLoadAll(const char* name);
int EventLoadBin(const char* name, int address);
void ClearEventActorFlags(int type, int bits);
void SetEventActorFlags(int type, int bits);
void EventAddActors(int type);
void EventRemoveActors(int type);
int EventFadeInFromBlack();
int EventFadeOutToBlack();
int SlgMostTrusted();
int SlgIsHanagumiOut(int character);
int EventMessages(const EventLine* lines);
void EventResumeActors(unsigned short type);
void SlgPlaySe(int se);
int EventWait(int frames);
int EventScrollTo(int x, int y, int speed);
SlgActor* SceneFindCharacterActor(unsigned short unitType, unsigned short character);
void SlgEventDone();
void EventFadeOutMusic();
int EventPlayMovieInWindow(int, int);
void SlgChangeStage(int stage);
void SlgSetMacroVar(int var, short value);
void PlayMessages(int arg, const EventLine* lines);
short func_00519870();
void PlayUnitOutRemark(int arg, int unit, const EventLine* choice);
void PlayMostTrustedRemark(int arg, const EventLine* pairs);
void PlayUnitRemark(int arg, int unit, const EventLine* choice);
void PlayActorRemark(int arg, int face, int message);
void PlayMessageAddTrust(int arg, int face, int message);

/* EVS12100.BIN: the units 87-90 (characters 0-3: Map12Unit57Proc) step on one after another. */
void Map12Event100()
{
    SlgActor* actor;
    int i;
    switch (g_eventStep) {
    case 0:
        func_004CE9F0(0x4f100);
        i = 0;
        do {
            actor = FindUnitActor(0, i);
            actor->unit.field_0C[0] = 2;
            actor->unit.field_0C[1] = 2;
            SlgUpdateTrustBonus(actor);
            ++i;
        } while ((short)i <= 6);
        /* the four of unit type 17 (placements 0, 0x100, 0x200, 0x300): 500 hp */
        for (i = 0; (short)i <= 0x300; i += 0x100) {
            actor = FindEventActorOf(17, i);
            actor->unit.hp = 500;
            actor->unit.maxHp = 500;
            actor->unit.field_08[0] = 13;
            actor->unit.field_08[1] = 25;
            SlgUpdateTrustBonus(actor);
        }
        g_eventStep = 1;
        return;
    case 1: if (EventLoadAll("SEBE08.ALL") == 1) g_eventStep = 2; return;
    case 2:
        if (EventLoadBin("EVS12100.BIN", 0x60c0000) == 1) {
            ClearEventActorFlags(0, 128); ClearEventActorFlags(1, 128); ClearEventActorFlags(2, 128); ClearEventActorFlags(3, 128);
            ClearEventActorFlags(4, 128); ClearEventActorFlags(5, 128); ClearEventActorFlags(6, 128);
            EventAddActors(80); EventAddActors(81); EventAddActors(82); EventAddActors(83); EventAddActors(84);
            EventAddActors(86); EventAddActors(85); EventAddActors(87); EventAddActors(88); EventAddActors(89);
            EventAddActors(90);
            g_eventStep = 3;
        }
        return;
    /* the first line is said by the character SlgMostTrusted picks */
    case 3: if (EventFadeInFromBlack() == 1) { short face = D_0054E800[SlgMostTrusted()]; g_eventStep = 4; D_0054E7C0[0].face = face; } return;
    case 4:
        if (EventMessages(D_0054E7C0) == 1) {
            EventResumeActors(80); EventResumeActors(81); EventResumeActors(82); EventResumeActors(83); EventResumeActors(84);
            EventResumeActors(86); EventResumeActors(85);
            SlgPlaySe(131);
            g_eventStep = 5;
        }
        return;
    case 5: if (EventWait(90) == 1) g_eventStep = 6; return;
    case 6: if (EventScrollTo(0x36e0000, 0x480000, 0x80000) == 1) g_eventStep = 7; return;
    case 7: if (EventMessages(D_0054E7C8) == 1) { ++SceneFindCharacterActor(88, 1)->state; SlgPlaySe(270); g_eventStep = 8; } return;
    case 8: if (EventWait(32) == 1) g_eventStep = 9; return;
    case 9: if (EventScrollTo(0x39e0000, 0x600000, 0x80000) == 1) g_eventStep = 10; return;
    case 10: if (EventMessages(D_0054E7D4) == 1) { ++SceneFindCharacterActor(89, 2)->state; SlgPlaySe(270); g_eventStep = 11; } return;
    case 11: if (EventWait(32) == 1) g_eventStep = 12; return;
    case 12: if (EventScrollTo(0x3ca0000, 0x760000, 0x80000) == 1) g_eventStep = 13; return;
    case 13: if (EventMessages(D_0054E7DC) == 1) { ++SceneFindCharacterActor(90, 3)->state; SlgPlaySe(270); g_eventStep = 14; } return;
    case 14: if (EventWait(32) == 1) g_eventStep = 15; return;
    case 15: if (EventScrollTo(0x33e0000, 0x300000, 0x80000) == 1) g_eventStep = 16; return;
    case 16: if (EventMessages(D_0054E7E8) == 1) { ++SceneFindCharacterActor(87, 0)->state; SlgPlaySe(270); g_eventStep = 17; } return;
    case 17: if (EventWait(32) == 1) g_eventStep = 18; return;
    case 18: if (EventScrollTo(0x24e0000, 0x1980000, 0x100000) == 1) g_eventStep = 19; return;
    case 19:
        if (EventMessages(D_0054E7F4) == 1) {
            SetEventActorFlags(0, 128); SetEventActorFlags(1, 128); SetEventActorFlags(2, 128); SetEventActorFlags(3, 128);
            SetEventActorFlags(4, 128); SetEventActorFlags(5, 128); SetEventActorFlags(6, 128);
            EventRemoveActors(80); EventRemoveActors(81); EventRemoveActors(82); EventRemoveActors(83); EventRemoveActors(84);
            EventRemoveActors(86); EventRemoveActors(85); EventRemoveActors(87); EventRemoveActors(88); EventRemoveActors(89);
            EventRemoveActors(90);
            g_eventStep = 20;
        }
        return;
    case 20: SlgEventDone(); return;
    }
}

void Map12Event199(void)
{
    SlgEventDone();
}

/* The lines of the character SlgMostTrusted picks. */
void Map12Event102(void)
{
    switch (g_eventStep) {
    case 0: g_eventStep = 1; break;
    case 1: if (EventMessages(D_0054E810[SlgMostTrusted()]) == 1) g_eventStep = 2; break;
    case 2: SlgEventDone(); break;
    }
}

/* (the game's: only the first of the six lists, Sakura's, is shown) */
void Map12Event103(void)
{
    switch (g_eventStep) {
    case 0: g_eventStep = 1; break;
    case 1: if (EventMessages(D_0054E87C[0]) == 1) g_eventStep = 2; break;
    case 2: SlgEventDone(); break;
    }
}

/* The end of the battle: the units' hp and kiai are kept in the game's variables (0 for those who are out), then
   the stage changes to 12. */
void Map12Event104()
{
    int out, j;
    SlgActor* actor;
    short i;
    switch (g_eventStep) {
    case 0:
        EventFadeOutMusic();
        for (i = 0, j = 0; i <= 6; i++, j++) {
            out = SlgIsHanagumiOut(j);
            if (out == 0) {
                actor = FindUnitActor(out, i);
                SlgSetMacroVar(D_0054E920[j], actor->unit.hp);
                actor = FindUnitActor(0, i);
                SlgSetMacroVar(D_0054E93C[j], actor->unit.kiai);
            } else {
                SlgSetMacroVar(D_0054E920[j], 0);
                SlgSetMacroVar(D_0054E93C[j], 0);
            }
        }
        g_eventStep = 1;
        break;
    case 1: if (EventMessages(D_0054E90C) == 1) { g_eventStep = 2; return; } break;
    case 2: if (EventMessages(D_0054E914) == 1) { g_eventStep = 3; return; } break;
    case 3: if (EventFadeOutToBlack() == 1) { g_eventStep = 4; return; } break;
    case 4: if (EventPlayMovieInWindow(1, 0x12) == 1) { g_eventStep = 5; return; } break;
    case 5: SlgChangeStage(12); SlgEventDone(); return;
    }
}

void Map12Event106(int arg) { PlayMessages(arg, D_0054E958); }
void Map12Event107(int arg) { PlayMessages(arg, D_0054E960); }
/* The lines of the character func_00519870 gives (from the game's variable 0x53). */
void Map12Event200(int arg) { PlayMessages(arg, D_0054E968[func_00519870()]); }
void Map12Event201(int arg) { PlayMessages(arg, D_0054E9A0[func_00519870()]); }
void Map12Event202(int arg) { PlayMessages(arg, D_0054E9D8[func_00519870()]); }

/* 500-505: one of three lines by the character's value (PlayUnitOutRemark); 610-616 the same for Ogami's turn;
   520-525 and 530-535 one line each. */
void Map12Event500(int arg) { PlayUnitOutRemark(arg, 1, D_0054EA10); }
void Map12Event501(int arg) { PlayUnitOutRemark(arg, 2, D_0054EA1C); }
void Map12Event502(int arg) { PlayUnitOutRemark(arg, 3, D_0054EA28); }
void Map12Event503(int arg) { PlayUnitOutRemark(arg, 4, D_0054EA34); }
void Map12Event504(int arg) { PlayUnitOutRemark(arg, 6, D_0054EA40); }
void Map12Event505(int arg) { PlayUnitOutRemark(arg, 5, D_0054EA4C); }
void Map12Event610(int arg) { PlayMostTrustedRemark(arg, D_0054EA58); }
void Map12Event611(int arg) { PlayUnitRemark(arg, 1, D_0054EA90); }
void Map12Event612(int arg) { PlayUnitRemark(arg, 2, D_0054EAA4); }
void Map12Event613(int arg) { PlayUnitRemark(arg, 3, D_0054EAB8); }
void Map12Event614(int arg) { PlayUnitRemark(arg, 4, D_0054EACC); }
void Map12Event615(int arg) { PlayUnitRemark(arg, 5, D_0054EAE0); }
void Map12Event616(int arg) { PlayUnitRemark(arg, 6, D_0054EAF4); }
void Map12Event520(int arg) { PlayActorRemark(arg, 57, 3338); }
void Map12Event521(int arg) { PlayActorRemark(arg, 66, 3339); }
void Map12Event522(int arg) { PlayActorRemark(arg, 102, 3340); }
void Map12Event523(int arg) { PlayActorRemark(arg, 147, 3342); }
void Map12Event524(int arg) { PlayActorRemark(arg, 129, 2414); }
void Map12Event525(int arg) { PlayActorRemark(arg, 201, 3341); }
void Map12Event530(int arg) { PlayMessageAddTrust(arg, 57, 2024); }
void Map12Event531(int arg) { PlayMessageAddTrust(arg, 66, 2046); }
void Map12Event532(int arg) { PlayMessageAddTrust(arg, 102, 2068); }
void Map12Event533(int arg) { PlayMessageAddTrust(arg, 147, 2092); }
void Map12Event534(int arg) { PlayMessageAddTrust(arg, 129, 2137); }
void Map12Event535(int arg) { PlayMessageAddTrust(arg, 201, 2114); }

/* The units 87-90's proc (Map12Event100 moves each on to state 2): shown in the bank D_0054EB08[character]; then it
   shrinks across while it stretches up, until it is gone. The scale is the character's pair of
   D_00B0E6B8/D_00B0E6BC (x, y: two separate globals the game indexes as one array of pairs). */
void Map12Unit57Proc(SlgActor* actor, int* pos)
{
    void SlgMoveAnime(int handle, int* pos);
    void SlgScaleAnime(int handle, int* scale);
    void SlgSetAnimeHandleDepth(int handle, int depth);
    void StopAnime(int* handle);
    void SlgSetAnimeBank(SlgAnime* anime, short bank);
    void SlgRestartActorAnime(SlgActor* actor, int n);
    unsigned int GetGameTime();
    int xy[2];
    int t;
    switch (actor->state) {
    case 0:
        SlgSetAnimeBank(actor->anime, D_0054EB08[actor->character]);
        SlgRestartActorAnime(actor, 4);
        D_00B0E6B8[actor->character * 2] = 0x10000;
        D_00B0E6BC[actor->character * 2] = 0x10000;
        actor->state = 1;
    case 1:
        SlgMoveAnime(actor->anime->handle, pos);
        SlgSetAnimeHandleDepth(actor->anime->handle, -1099);
        actor->anime->userStartTime = GetGameTime();
        break;
    case 2:
        xy[0] = pos[0];
        xy[1] = pos[1] - D_00B0E6BC[actor->character * 2] * 8;
        SlgMoveAnime(actor->anime->handle, xy);
        SlgScaleAnime(actor->anime->handle, &D_00B0E6B8[actor->character * 2]);
        SlgSetAnimeHandleDepth(actor->anime->handle, -1099);
        /* (both arms alike: the game's) */
        t = GetGameTime() < (unsigned)actor->anime->userStartTime ? GetGameTime() - actor->anime->userStartTime : GetGameTime() - actor->anime->userStartTime;
        t = t * 60 / 1000;
        D_00B0E6B8[actor->character * 2] = 0x10000 - (t << 16) / 16;
        D_00B0E6BC[actor->character * 2] = (t << 18) / 16 + 0x10000;
        if (D_00B0E6B8[actor->character * 2] <= 0) {
            StopAnime(&actor->anime->handle);
            actor->state = 3;
        }
        break;
    }
}

/* Map 12's scene: hands its events to the SLG's event check (SlgStartEvents) and its units' procs to SetEventActorProcs;
   EventPlayMusic first (with an id of the map's: unclear). */
void StartMap12Events(void)
{
    void EventPlayMusic(int);
    void SlgStartEvents(const EventEntry* events);
    void SetEventActorProcs(void (**procs)());
    void EventDelayCall(void (*proc)());
    void Map12AddFixSprites();
    EventPlayMusic(0x1d);
    SlgStartEvents(g_map12Events);
    SetEventActorProcs(g_map12UnitProcs);
    EventDelayCall(Map12AddFixSprites);
}
/* (EventDelayCall's: the fix sprites of D_0054EB50 put up) */
void Map12AddFixSprites(void)
{
    void AddFixSprites(const FixSpriteEntry* list);
    AddFixSprites(D_0054EB50);
}
