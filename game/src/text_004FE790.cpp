/* 29 functions from 0x004FE790 to 0x004FEE50: map 13's battle scene (SAKURA2/MAP/MAP13; its scenes EVS13nnn) (StartMap13Events starts them), its conditions first in its .data. One original object: its data is its C's. */
#include "common.h"
#include "scene.h"
#include "slg.h"

extern int g_eventStep;

void Map13Event104(void);
void Map13Event105(void);
void Map13Event108(int arg);
void Map13Event500(int arg);
void Map13Event501(int arg);
void Map13Event502(int arg);
void Map13Event503(int arg);
void Map13Event504(int arg);
void Map13Event505(int arg);
void Map13Event610(int arg);
void Map13Event611(int arg);
void Map13Event612(int arg);
void Map13Event613(int arg);
void Map13Event614(int arg);
void Map13Event615(int arg);
void Map13Event616(int arg);
void Map13Event520(int arg);
void Map13Event521(int arg);
void Map13Event522(int arg);
void Map13Event523(int arg);
void Map13Event524(int arg);
void Map13Event525(int arg);
void Map13Event530(int arg);
void Map13Event531(int arg);
void Map13Event532(int arg);
void Map13Event533(int arg);
void Map13Event534(int arg);
void Map13Event535(int arg);
extern char D_0054B0E4[], D_0054B0F4[], D_0054B104[], D_0054B114[], D_0054B124[], D_0054B134[], D_0054B16C[], D_0054B178[], D_0054B184[], D_0054B190[], D_0054B19C[], D_0054B1A8[], D_0054B1B4[], D_0054B1C0[], D_0054B1CC[], D_0054B1D8[], D_0054B1E4[], D_0054B1F0[], D_0054B218[], D_0054B224[], D_0054B230[], D_0054B23C[], D_0054B248[], D_0054B254[], D_0054B260[], D_0054B27C[], D_0054CDE4[], D_0054CDF0[];   /* conditions of earlier scenes */

/* (the conditions are char arrays: see text_004E1350) */
char D_0054E5F4[] = "F(104)|F(202);";
char D_0054E604[] = "NG(GZA);";
EventLine D_0054E610[3] = {
    {239, 10022}, {239, 10023}, {-1, 0},
};
/* the Flower Division's units (0 Ogami ... 6): the game's variables of their hp, their kiai, and the flags set
   when one is out (Map13Event104) */
int D_0054E61C[7] = {
    75, 15, 25, 35, 55, 65, 45,
};
int D_0054E638[7] = {
    76, 16, 26, 36, 56, 66, 46,
};
int D_0054E654[7] = {
    999, 500, 501, 502, 503, 505, 504,
};
EventLine D_0054E670[2] = {
    {4, 10024}, {-1, 0},
};
EventLine D_0054E678[7][2] = {
    {{-1, 0}, {0, 0}}, {{60, 10025}, {-1, 0}}, {{69, 10026}, {-1, 0}}, {{105, 10027}, {-1, 0}}, {{150, 10029}, {-1, 0}}, {{204, 10030}, {-1, 0}}, {{132, 10028}, {-1, 0}},
};
EventLine D_0054E6B0[3] = {
    {6, 3148}, {203, 3149}, {-1, 0},
};
EventLine D_0054E6BC[2] = {
    {239, 10033}, {-1, 0},
};
EventLine D_0054E6C4[3] = {
    {63, 2029}, {63, 2027}, {58, 2028},
};
EventLine D_0054E6D0[3] = {
    {72, 2051}, {72, 2049}, {67, 2050},
};
EventLine D_0054E6DC[3] = {
    {108, 2073}, {108, 2071}, {103, 2072},
};
EventLine D_0054E6E8[3] = {
    {153, 2097}, {153, 2095}, {153, 2096},
};
EventLine D_0054E6F4[3] = {
    {135, 2142}, {135, 2140}, {135, 2141},
};
EventLine D_0054E700[3] = {
    {207, 2119}, {207, 2117}, {207, 2118},
};
EventLine D_0054E70C[14] = {
    {-1, 0}, {-1, 0}, {57, 2025}, {57, 2026}, {66, 2047}, {66, 2048}, {102, 2069}, {102, 2070}, {147, 2093},
    {147, 2094}, {201, 2115}, {201, 2116}, {129, 2138}, {129, 2139},
};
EventLine D_0054E744[5] = {
    {63, 2023}, {57, 2022}, {56, 2019}, {56, 2020}, {56, 2021},
};
EventLine D_0054E758[5] = {
    {72, 2045}, {66, 2044}, {65, 2041}, {66, 2042}, {65, 2043},
};
EventLine D_0054E76C[5] = {
    {108, 2067}, {102, 2066}, {101, 2063}, {101, 2064}, {101, 2065},
};
EventLine D_0054E780[5] = {
    {150, 2091}, {147, 2090}, {146, 2087}, {146, 2088}, {146, 2089},
};
EventLine D_0054E794[5] = {
    {207, 2113}, {201, 2112}, {200, 2109}, {200, 2110}, {200, 2111},
};
EventLine D_0054E7A8[6] = {
    {135, 2136}, {129, 2134}, {128, 2132}, {128, 2133}, {128, 2134}, {0, 0},
};
const EventEntry g_map13Events[29] = {
    {13104, 0x1, "", "", {104, 0}, "", {104, 0}, {0, 0}, Map13Event104},
    {13105, 0x8000, "", D_0054E604, {105, 0}, "", {105, 0}, {0, 0}, Map13Event105},
    {13108, 0x2, D_0054E5F4, D_0054B27C, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map13Event108},
    {500, 0x8000, "", D_0054B260, {500, 0}, D_0054B254, {500, 0}, {0, 0}, (void (*)())Map13Event500},
    {501, 0x8000, "", D_0054B248, {501, 0}, D_0054B254, {501, 0}, {0, 0}, (void (*)())Map13Event501},
    {502, 0x8000, "", D_0054B23C, {502, 0}, D_0054B254, {502, 0}, {0, 0}, (void (*)())Map13Event502},
    {503, 0x8000, "", D_0054B230, {503, 0}, D_0054B254, {503, 0}, {0, 0}, (void (*)())Map13Event503},
    {504, 0x8000, "", D_0054B224, {504, 0}, D_0054B254, {504, 0}, {0, 0}, (void (*)())Map13Event504},
    {505, 0x8000, "", D_0054B218, {505, 0}, D_0054B254, {505, 0}, {0, 0}, (void (*)())Map13Event505},
    {520, 0x4, "", D_0054B1F0, {520, 0}, "", {0, 0}, {0, 0}, (void (*)())Map13Event520},
    {521, 0x4, "", D_0054B1E4, {521, 0}, "", {0, 0}, {0, 0}, (void (*)())Map13Event521},
    {522, 0x4, "", D_0054B1D8, {522, 0}, "", {0, 0}, {0, 0}, (void (*)())Map13Event522},
    {523, 0x4, "", D_0054B1CC, {523, 0}, "", {0, 0}, {0, 0}, (void (*)())Map13Event523},
    {524, 0x4, "", D_0054B1C0, {524, 0}, "", {0, 0}, {0, 0}, (void (*)())Map13Event524},
    {525, 0x4, "", D_0054B1B4, {525, 0}, "", {0, 0}, {0, 0}, (void (*)())Map13Event525},
    {530, 0x10, "", D_0054B1A8, {530, 0}, "", {0, 0}, {0, 0}, (void (*)())Map13Event530},
    {531, 0x10, "", D_0054B19C, {531, 0}, "", {0, 0}, {0, 0}, (void (*)())Map13Event531},
    {532, 0x10, "", D_0054B190, {532, 0}, "", {0, 0}, {0, 0}, (void (*)())Map13Event532},
    {533, 0x10, "", D_0054B184, {533, 0}, "", {0, 0}, {0, 0}, (void (*)())Map13Event533},
    {534, 0x10, "", D_0054B178, {534, 0}, "", {0, 0}, {0, 0}, (void (*)())Map13Event534},
    {535, 0x10, "", D_0054B16C, {535, 0}, "", {0, 0}, {0, 0}, (void (*)())Map13Event535},
    {610, 0x8, "", D_0054CDF0, {0, 0}, D_0054CDE4, {0, 0}, {0, 0}, (void (*)())Map13Event610},
    {611, 0x8, "", D_0054B134, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map13Event611},
    {612, 0x8, "", D_0054B124, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map13Event612},
    {613, 0x8, "", D_0054B114, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map13Event613},
    {614, 0x8, "", D_0054B104, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map13Event614},
    {615, 0x8, "", D_0054B0F4, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map13Event615},
    {616, 0x8, "", D_0054B0E4, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map13Event616},
    {0, 0, 0, 0, {0, 0}, 0, {0, 0}, {0, 0}, 0},
};

int g_map13SoundWait = 0;    /* Map13Event105: frames to the next sound */
int g_map13SoundStart = 0;   /* when it was set (ms) */
int D_00B0E6AC[3] = {0};   /* (nothing refers to it by its address) */


/* The commands of event.h's region (G) and the SLG's the events use, as they call them. */
void EventGetPlanePos(int* x, int* y);
void EventSetPlanePos(int x, int y);
SlgActor* FindUnitActor(unsigned short side, unsigned short unit);
int SlgGetMacroVar(int var);
void EventDeleteActor(SlgActor* actor);
int SlgDeleteDeadActors();
int SlgIsHanagumiOut(int character);
void SlgSetEventFlag(int flag);
void SlgUpdateTrustBonus(SlgActor* actor);
int SlgEndRound();
int EventFadeInFromBlack();
int EventFadeOutToWhite();
int EventFadeInFromWhite();
int func_004D1550(int frames);
int EventMessages(const EventLine* lines);
void SlgEventDone();
void EventFadeOutMusic();
int EventLoadAll(const char* name);
int SlgMostTrusted();
int EventFocusUnit(int side, int unit);
void SlgSetActorState(SlgActor* actor, int state);
int SlgRand();
int GetGameTime();
void SlgPlaySe(int se);
void SlgStartGameWin();
void PlayMessages(int arg, const EventLine* lines);
void PlayUnitOutRemark(int arg, int unit, const EventLine* choice);
void PlayMostTrustedRemark(int arg, const EventLine* pairs);
void PlayUnitRemark(int arg, int unit, const EventLine* choice);
void PlayActorRemark(int arg, int face, int message);
void PlayMessageAddTrust(int arg, int face, int message);

/* The battle's start: the seven units of the Flower Division get their hp and kiai from the game's variables
   (D_0054E61C, D_0054E638); a unit whose hp is 0 is taken off the map and its flag (D_0054E654) set. */
void Map13Event104(void)
{
    int y, x;
    switch (g_eventStep) {
    case 0: {
        short unit = 0;
        int i = 0;
        do {
            EventGetPlanePos(&x, &y);
            EventSetPlanePos(1024, y);
            SlgActor* actor = FindUnitActor(0, unit);
            actor->unit.hp = SlgGetMacroVar(D_0054E61C[i]);
            actor->unit.kiai = SlgGetMacroVar(D_0054E638[i]);
            actor->unit.field_0C[0] = 2;
            actor->unit.field_0C[1] = 2;
            if ((short)SlgGetMacroVar(D_0054E61C[i]) == 0) {
                EventDeleteActor(actor);
                short k;
                for (k = 0; k < 100; ++k) {
                    SlgDeleteDeadActors();
                    if (SlgIsHanagumiOut(i))
                        break;
                }
                SlgSetEventFlag(D_0054E654[i]);
            }
            SlgUpdateTrustBonus(actor);
            SlgEndRound();
            ++unit;
            ++i;
        } while (unit <= 6);
        g_eventStep = 1;
        return;
    }
    case 1: if (EventFadeInFromBlack() == 1) g_eventStep = 2; break;
    case 2: if (EventFadeOutToWhite() == 1) g_eventStep = 3; break;
    case 3: if (EventFadeInFromWhite() == 1) { SlgSetEventFlag(900); g_eventStep = 4; } break;
    case 4: if (func_004D1550(120) == 1) g_eventStep = 5; break;
    case 5: if (EventMessages(D_0054E610) == 1) g_eventStep = 6; break;
    case 6: SlgEventDone();
    }
}

/* Ogami's unit is left with 1 hp; a sound (0x115) plays at random times (64 to 127 frames apart) while the lines
   show. */
void Map13Event105(void)
{
    switch (g_eventStep) {
    case 0:
        EventFadeOutMusic();
        g_eventStep = 1;
        return;
    case 1:
        if (EventLoadAll("SEBE08.ALL") == 1) g_eventStep = 2;
        return;
    case 2:
        if (EventMessages(D_0054E670) == 1) g_eventStep = 4;
        return;
    case 4:
        if (EventMessages(D_0054E678[SlgMostTrusted()]) == 1) g_eventStep = 5;
        return;
    case 5:
        if (EventFocusUnit(0, 0) == 1) {
            FindUnitActor(0, 0)->unit.hp = 1;
            SlgSetActorState(FindUnitActor(0, 0), 0);
            g_map13SoundWait = (SlgRand() >> 16) % 64 + 64;
            g_map13SoundStart = GetGameTime();
            g_eventStep = 6;
        }
        return;
    case 6:
        if (EventMessages(D_0054E6B0) == 1) g_eventStep = 7;
        {
            /* (both arms alike: the game's, a wrap of the millisecond clock not handled) */
            int t = GetGameTime() >= g_map13SoundStart ? GetGameTime() - g_map13SoundStart : GetGameTime() - g_map13SoundStart;
            if (g_map13SoundWait <= t * 60 / 1000) {
                SlgPlaySe(0x115);
                g_map13SoundWait = (SlgRand() >> 16) % 64 + 64;
                g_map13SoundStart = GetGameTime();
            }
        }
        return;
    case 7:
        SlgStartGameWin();
        SlgEventDone();
        return;
    }
}

void Map13Event108(int arg) { PlayMessages(arg, D_0054E6BC); }

/* 500-505: one of three lines by the character's value (PlayUnitOutRemark); 610-616 the same for Ogami's turn;
   520-525 and 530-535 one line each. */
void Map13Event500(int arg) { PlayUnitOutRemark(arg, 1, D_0054E6C4); }
void Map13Event501(int arg) { PlayUnitOutRemark(arg, 2, D_0054E6D0); }
void Map13Event502(int arg) { PlayUnitOutRemark(arg, 3, D_0054E6DC); }
void Map13Event503(int arg) { PlayUnitOutRemark(arg, 4, D_0054E6E8); }
void Map13Event504(int arg) { PlayUnitOutRemark(arg, 6, D_0054E6F4); }
void Map13Event505(int arg) { PlayUnitOutRemark(arg, 5, D_0054E700); }
void Map13Event610(int arg) { PlayMostTrustedRemark(arg, D_0054E70C); }
void Map13Event611(int arg) { PlayUnitRemark(arg, 1, D_0054E744); }
void Map13Event612(int arg) { PlayUnitRemark(arg, 2, D_0054E758); }
void Map13Event613(int arg) { PlayUnitRemark(arg, 3, D_0054E76C); }
void Map13Event614(int arg) { PlayUnitRemark(arg, 4, D_0054E780); }
void Map13Event615(int arg) { PlayUnitRemark(arg, 5, D_0054E794); }
void Map13Event616(int arg) { PlayUnitRemark(arg, 6, D_0054E7A8); }
void Map13Event520(int arg) { PlayActorRemark(arg, 57, 3338); }
void Map13Event521(int arg) { PlayActorRemark(arg, 66, 3339); }
void Map13Event522(int arg) { PlayActorRemark(arg, 102, 3340); }
void Map13Event523(int arg) { PlayActorRemark(arg, 147, 3342); }
void Map13Event524(int arg) { PlayActorRemark(arg, 129, 2414); }
void Map13Event525(int arg) { PlayActorRemark(arg, 201, 3341); }
void Map13Event530(int arg) { PlayMessageAddTrust(arg, 57, 2024); }
void Map13Event531(int arg) { PlayMessageAddTrust(arg, 66, 2046); }
void Map13Event532(int arg) { PlayMessageAddTrust(arg, 102, 2068); }
void Map13Event533(int arg) { PlayMessageAddTrust(arg, 147, 2092); }
void Map13Event534(int arg) { PlayMessageAddTrust(arg, 129, 2137); }
void Map13Event535(int arg) { PlayMessageAddTrust(arg, 201, 2114); }

/* Map 13's scene: hands its events to the SLG's event check (SlgStartEvents) and its units' procs to SetEventActorProcs;
   EventPlayMusic first (with an id of the map's: unclear). */
void StartMap13Events(void)
{
    void EventPlayMusic(int);
    void SlgStartEvents(const EventEntry* events);
    EventPlayMusic(0xe);
    SlgStartEvents(g_map13Events);
}
