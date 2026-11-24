/* 8 functions from 0x004FD130 to 0x004FD7B0: map 15's battle scene (SAKURA2/MAP/MAP15; its scenes EVS15nnn) (g_map15Events; StartMap15Events starts them), its script functions first. One original object: its data is its C's. */
#include "common.h"
#include "scene.h"

void Map15Event101(void);
void Map15Event102(void);
void Map15Event103(void);
void func_00518EF0();

short D_0054E228[18] = {   /* (nothing refers to it by its address) */
    -1, 0, -1, 0, -1, 0, -1, 0, -1, 0, -1, 0, -1, 0, -1, 0,
    -1, 0,
};
EventLine D_0054E24C[3] = {
    {297, 3160}, {297, 3161}, {-1, 0},
};
EventLine D_0054E258[2] = {
    {29, 3162}, {-1, 0},
};
EventLine D_0054E260[2] = {
    {29, 3163}, {-1, 0},
};
EventLine D_0054E268[3] = {
    {299, 3164}, {233, 3165}, {-1, 0},
};
EventLine D_0054E274[3] = {
    {299, 10000}, {299, 10001}, {-1, 0},
};
EventLine D_0054E280[2] = {
    {300, 10002}, {-1, 0},
};
void (*g_map15UnitProcs[7])() = {
    (void (*)())func_00518EF0,
    (void (*)())func_00518EF0,
    (void (*)())func_00518EF0,
    (void (*)())func_00518EF0,
    (void (*)())func_00518EF0,
    (void (*)())func_00518EF0,
    (void (*)())func_00518EF0,
};
/* (the conditions are char arrays: see text_004E1350) */
char D_0054E2A4[] = "F(102);";
char D_0054E2AC[] = "F(101);";
const unsigned short D_00522260[8] = {
    0x0, 0x1, 0x2, 0x3, 0x6, 0x4, 0x5, 0x0,
};
const EventEntry g_map15Events[4] = {
    {15101, 0x8000, "", "", {101, 0}, "", {101, 0}, {0, 0}, Map15Event101},
    {15102, 0x8000, D_0054E2AC, "", {102, 0}, "", {102, 0}, {0, 0}, Map15Event102},
    {15103, 0x8000, D_0054E2A4, "", {103, 0}, "", {103, 0}, {0, 0}, Map15Event103},
    {0, 0, 0, 0, {0, 0}, 0, {0, 0}, {0, 0}, 0},
};

int g_map15TimerStart = 0;
int D_00B0E430[2] = {0};   /* (nothing refers to it by its address) */
short D_00B0E438 = 0;   /* Map15Event102: the character Map15GetCharacter gave (its lines are left out) */
int g_map15TimerFrames = 0;
int D_00B0E440[6] = {0};   /* (nothing refers to it by its address) */


/* The commands of event.h's region (G) the events use, as they call them. */
extern unsigned int g_eventStep;
int EventFocusUnit(int, int);
int func_004CE9F0(int);
int func_004D1550(int);
int EventFadeInFromBlack();
int EventFadeOutToBlack();
int EventWait(int);
int EventLoadBg(int);
int EventMessages(const EventLine* lines);
int EventFreeBg();
int EventLoadBin(const char* name, int address);
int EventLoadAll(const char* name);
int EventScrollTo(int x, int y, int speed);
int ClearEventActorFlags(int, int);
int SetEventActorFlags(int, int);
int EventAddActors(int);
int EventRemoveActors(int);
int EventMessage(short face, unsigned short message);
int func_004D16D0(int);
int SlgPlayBgm(int);
int SlgPlaySe(int);
int SlgChangeStage(int);
int SlgGetMacroVar(int);
int GetGameTime();
void SlgEventDone();
unsigned short Map15GetCharacter();
void Map15StartTimer(int frames);
int Map15TimerDone(void);

void Map15Event101(void)
{
    switch (g_eventStep) {
    case 0:
        g_eventStep = 1;
        return;
    case 1:
        if (EventFocusUnit(2, 0x12) == 1)
            g_eventStep = 2;
        return;
    case 2:
        g_eventStep = 3;
        return;
    case 3:
        SlgEventDone();
        return;
    }
}

/* EVS15102.BIN. The lines of the character Map15GetCharacter gives are left out (cases 15, 16, 18, 19). */
void Map15Event102(void)
{
    switch (g_eventStep) {
    case 0: func_004CE9F0(0x4f100); func_004D1550(1); Map15StartTimer(60); g_eventStep = 1; break;
    case 1: if (func_004D1550(1)) g_eventStep = 2; break;
    case 2: if (EventFadeInFromBlack() == 1) g_eventStep = 3; break;
    case 3: if (EventWait(40) == 1) { EventLoadBg(0xd1); g_eventStep = 4; } break;
    case 4: if (EventMessages(D_0054E24C) == 1) { SlgPlayBgm(14); EventFreeBg(); g_eventStep = 5; } break;
    case 5: g_eventStep = 6; break;
    case 6: if (EventWait(90) == 1) g_eventStep = 7; break;
    case 7: if (EventLoadBin("EVS15102.BIN", 0x60c0000) == 1) { Map15StartTimer(60); g_eventStep = 8; } break;
    case 8: if (Map15TimerDone() && EventMessages(D_0054E258) == 1) g_eventStep = 9; break;
    case 9: if (EventScrollTo(0x4080000, 0x2a80000, 0x80000) == 1) g_eventStep = 10; break;
    case 10: if (EventMessages(D_0054E260) == 1) g_eventStep = 11; break;
    case 11:
        ClearEventActorFlags(7, 0x80); ClearEventActorFlags(8, 0x80); ClearEventActorFlags(9, 0x80); ClearEventActorFlags(10, 0x80);
        ClearEventActorFlags(11, 0x80); ClearEventActorFlags(12, 0x80); ClearEventActorFlags(13, 0x80);
        EventAddActors(0x50); EventAddActors(0x51); EventAddActors(0x52); EventAddActors(0x53);
        EventAddActors(0x54); EventAddActors(0x55); EventAddActors(0x56);
        SlgPlaySe(0x83);
        g_eventStep = 12;
        break;
    case 12: if (EventWait(120) == 1) g_eventStep = 13; break;
    case 13:
        EventRemoveActors(0x50); EventRemoveActors(0x51); EventRemoveActors(0x52); EventRemoveActors(0x53);
        EventRemoveActors(0x54); EventRemoveActors(0x55); EventRemoveActors(0x56);
        SetEventActorFlags(7, 0x80); SetEventActorFlags(8, 0x80); SetEventActorFlags(9, 0x80); SetEventActorFlags(10, 0x80);
        SetEventActorFlags(11, 0x80); SetEventActorFlags(12, 0x80); SetEventActorFlags(13, 0x80);
        g_eventStep = 14;
        break;
    case 14: if (EventMessages(D_0054E268) == 1) { D_00B0E438 = Map15GetCharacter(); g_eventStep = 15; } break;
    case 15: if (D_00B0E438 == 3 || EventMessage(0x72, 3166) == 1) g_eventStep = 16; break;
    case 16: if (D_00B0E438 == 2 || EventMessage(0x4a, 3167) == 1) g_eventStep = 17; break;
    case 17: if (EventMessage(0xe9, 3168) == 1) g_eventStep = 18; break;
    case 18: if (D_00B0E438 == 6 || EventMessage(0x89, 3169) == 1) g_eventStep = 19; break;
    case 19: if (D_00B0E438 == 6 || EventMessage(0xd1, 3170) == 1) g_eventStep = 20; break;
    case 20: SlgEventDone(); break;
    }
}

/* A wait of a number of frames that the events start and poll themselves (EventWait's own is busy then). */
void Map15StartTimer(int frames)
{
    g_map15TimerFrames = frames;
    g_map15TimerStart = GetGameTime();
}

int Map15TimerDone(void)
{
    /* (both arms alike: the game's, a wrap of the millisecond clock not handled) */
    int elapsed = GetGameTime() >= g_map15TimerStart ? GetGameTime() - g_map15TimerStart : GetGameTime() - g_map15TimerStart;
    return g_map15TimerFrames <= elapsed * 60 / 1000;
}

/* The game's variable 0x53 (1-6) through D_00522260 (as func_00519870 does with D_00551248), 1 if out of range:
   which character it is isn't sure (unclear). */
unsigned short Map15GetCharacter()
{
    unsigned short v = SlgGetMacroVar(0x53);
    unsigned short r;
    if (v >= 1 && v <= 6)
        r = D_00522260[v];
    else
        r = 1;
    return r;
}

void func_004FD670(void) {}

void Map15Event103(void)
{
    switch (g_eventStep) {
    case 0:
        EventLoadAll("SEBE09.ALL");
        g_eventStep = 1;
        break;
    case 1:
        if (EventScrollTo(0x5500000, 0x700000, 0x80000) == 1) {
            g_eventStep = 2;
            return;
        }
        break;
    case 2:
        if (EventMessages(D_0054E274) == 1) {
            SlgPlaySe(0x11e);
            g_eventStep = 3;
            return;
        }
        break;
    case 3:
        if (func_004D16D0(120) != 0) {
            g_eventStep = 4;
            return;
        }
        break;
    case 4:
        SlgPlaySe(0x11b);
        g_eventStep = 6;
        return;
    case 6:
        if (EventMessages(D_0054E280) == 1) {
            g_eventStep = 7;
            return;
        }
        break;
    case 7:
        if (EventFadeOutToBlack() == 1) {
            SlgChangeStage(15);
            SlgEventDone();
            return;
        }
    }
}

/* Map 15's scene: hands its events to the SLG's event check (SlgStartEvents) and its units' procs to SetEventActorProcs;
   EventPlayMusic first (with an id of the map's: unclear). */
void StartMap15Events(void)
{
    void EventPlayMusic(int);
    void SlgStartEvents(const EventEntry* events);
    void SetEventActorProcs(void (**procs)());
    EventPlayMusic(0x1d);
    SlgStartEvents(g_map15Events);
    SetEventActorProcs(g_map15UnitProcs);
}
