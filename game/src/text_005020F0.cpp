/* 15 functions from 0x005020F0 to 0x00503850: map 09's battle scene (SAKURA2/MAP/MAP09; its scenes EVS09nnn) (g_map09Events; StartMap09Events starts them, with its callback Map09AddFixTasks and the functions it names after it), its script functions first. One original object: its data is its C's. */
#include "common.h"
#include "scene.h"
#include "slg.h"

/* The commands of event.h's region (G) and the SLG's the events use, as they call them. */
extern int g_eventStep;
extern int D_00AF2584;   /* the answer to the last choice (EventLips) */
int EventLoadAll(const char* name);
int EventLoadBin(const char* name, int address);
int EventFadeInFromBlack();
int EventFadeOutToBlack();
int EventFadeOutToWhite();
int EventFadeInFromWhite();
int EventMessages(const EventLine* lines);
int EventMessage(unsigned short face, int message);
int EventWait(int frames);
int EventScrollTo(int x, int y, int speed);
int EventFocusUnit(int side, int unit);
int EventTurnUnitsTo(int x, int y);
void EventAddActors(int type);
void EventAddActorsOf(int type, int b);
void EventRemoveActors(int type);
void ClearEventActorFlags(int type, int bits);
void EventResumeActors(int type);
void func_004CE9E0(...);
void EventDeleteActorOf(int type, int b);
void SlgPlaySe(int se);
void SlgPlayBgm(int track);
void EventFadeOutMusic();
void EventStopMusic();
void EventPlaySound(int sound);
int EventLoadPcm(const char* name);
void EventLoadBg(int number);
void EventFreeBg();
int func_004CF320();
int EventLips(int message, int frames);
void EventAddTrust(int character, int trust);
int SlgMostTrustedInPlay();
void SlgStartGameWin();
void SlgEventDone();
int SlgIsFadeDone();
void SlgFadeFromWhite(int step);

int UpdateFixShown(SlgTask* task);
FixData* GetFixData(SlgTask* task);
void GetViewRect(int* rect, int* margin);
void GetFixScreenOffset(int* screen, FixData* fix);
int SlgRand();
void SlgPlayAnime(int resource, int bank, SlgAnime* anime, int mode);
void SlgMoveAnime(int handle, int* pos);
void StopAnime(int* handle);

void Map09ResetFlash(void);
int Map09Flash();
int Map09Fade(int divisor);
void Map09AddFixTasks();
void Map09WindTask(SlgTask* task);
void Map09DriftTask(SlgTask* task);
void Map09SlowDriftTask(SlgTask* task);
void Map09Unit50Proc(SlgActor* actor, int* pos);
void Map09Event120(void);
void Map09Event130(void);
void Map09Event140(void);
void Map09Event160(void);
void Map09Event170();
void Map09Event180(void);
void EventUnitPlayOnceOnCell();
void EventUnitPlaceAndPlayOnceDepthDown();
void func_00518FE0();
extern char D_0054CE44[], D_0054CE5C[], D_0054CE64[], D_0054CE6C[], D_0054CE84[];   /* conditions of earlier scenes */


short D_0054F464[18] = {   /* (nothing refers to it by its address) */
    -1, 0, -1, 0, -1, 0, -1, 0, -1, 0, -1, 0, -1, 0, -1, 0,
    -1, 0,
};
EventLine D_0054F488[4] = {
    {11, 10000}, {74, 3068}, {137, 3069}, {-1, 0},
};
EventLine D_0054F498[8] = {
    {262, 3070}, {110, 3071}, {209, 3072}, {13, 10001}, {262, 3074}, {74, 3075}, {110, 3076}, {-1, 0},
};
EventLine D_0054F4B8[3] = {
    {260, 3077}, {239, 10003}, {-1, 0},
};
EventLine D_0054F4C4[2] = {
    {11, 10004}, {-1, 0},
};
EventLine D_0054F4CC[2] = {
    {262, 10005}, {-1, 0},
};
EventLine D_0054F4D4[5] = {
    {18, 10006}, {159, 10007}, {211, 10008}, {137, 10009}, {-1, 0},
};
EventLine D_0054F4E8[3] = {
    {18, 10010}, {137, 10011}, {-1, 0},
};
EventLine D_0054F4F4[7] = {
    {11, 10012}, {110, 10013}, {110, 10014}, {209, 10015}, {209, 10016}, {74, 10017}, {-1, 0},
};
EventLine D_0054F510[3] = {
    {11, 10018}, {11, 10019}, {-1, 0},
};
EventLine D_0054F51C[2] = {
    {74, 10020}, {-1, 0},
};
EventLine D_0054F524[2] = {
    {110, 10021}, {-1, 0},
};
EventLine D_0054F52C[2] = {
    {155, 10022}, {-1, 0},
};
EventLine D_0054F534[2] = {
    {209, 10023}, {-1, 0},
};
EventLine D_0054F53C[2] = {
    {137, 10024}, {-1, 0},
};
EventLine D_0054F544[3] = {
    {216, 10025}, {216, 10026}, {-1, 0},
};
EventLine D_0054F550[3] = {
    {81, 10027}, {81, 10028}, {-1, 0},
};
EventLine D_0054F55C[3] = {
    {216, 10029}, {81, 10030}, {-1, 0},
};
EventLine D_0054F568[2] = {
    {511, 3086}, {-1, 0},
};
EventLine D_0054F570[3] = {
    {78, 10031}, {15, 10032}, {-1, 0},
};
EventLine D_0054F57C[2] = {
    {15, 10033}, {-1, 0},
};
EventLine D_0054F584[14] = {
    {15, 10034}, {-1, 0}, {11, 10000}, {74, 3068}, {137, 3069}, {-1, 0}, {262, 3070}, {110, 3071}, {209, 3072}, {13, 10001}, {262, 3074}, {74, 3075}, {110, 3076}, {-1, 0},
};
EventLine D_0054F5BC[2] = {
    {29, 3081}, {-1, 0},
};
EventLine D_0054F5C4[5] = {
    {74, 3082}, {29, 3083}, {110, 3084}, {29, 3085}, {-1, 0},
};
EventLine D_0054F5D8[2] = {
    {11, 10035}, {-1, 0},
};
EventLine D_0054F5E0[2] = {
    {262, 3089}, {-1, 0},
};
void (*g_map09UnitProcs[4])() = {
    (void (*)())Map09Unit50Proc,
    (void (*)())EventUnitPlayOnceOnCell,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())func_00518FE0,
};
const int D_00523820[8] = {
    0, 29, 74, 110, 155, 209, 137, 0,
};
const EventEntry g_map09Events[7] = {
    {9120, 0x8000, "", "", {120, 0}, "", {120, 0}, {0, 0}, Map09Event120},
    {9130, 0x8000, D_0054CE84, "", {130, 0}, "", {130, 0}, {0, 0}, Map09Event130},
    {9140, 0x8000, D_0054CE6C, "", {140, 0}, "", {140, 0}, {0, 0}, Map09Event140},
    {9160, 0x8000, D_0054CE64, "", {160, 0}, "", {160, 0}, {0, 0}, Map09Event160},
    {9170, 0x8000, D_0054CE5C, "", {170, 0}, "", {170, 0}, {0, 0}, Map09Event170},
    {9180, 0x8000, D_0054CE44, "", {180, 0}, "", {180, 0}, {0, 0}, Map09Event180},
    {0, 0, 0, 0, {0, 0}, 0, {0, 0}, {0, 0}, 0},
};

int D_00B0E7B8 = 0;
int D_00B0E7BC = 0;   /* (nothing refers to it by its address) */
int g_map09ScaleX = 0;   /* the unit 0x50's scale (x, y: Map09Unit50Proc) */
int g_map09ScaleY = 0;
int D_00B0E7C8 = 0;   /* (nothing refers to it by its address) */
int D_00B0E7CC = 0;
int g_map09WindStart = 0;
/* the wind each particle had at each of its frames (12 rows of 480; -1 not yet: Map09SlowDriftTask, Map09DriftTask) */
int D_00B0E7D4[5760] = {0};
int D_00B141D4[5762] = {0};
int D_00B19BDC[24] = {0};
int D_00B19C3C[23] = {0};
int g_map09Face = 0;     /* Map09Event170: the face of the character SlgMostTrustedInPlay gave */
int D_00B19C9C = 0;   /* (nothing refers to it by its address) */
int g_map09Wind = 0;     /* (Map09WindTask) */
int D_00B19CA4[3] = {0};   /* (nothing refers to it by its address) */
char g_map09FadeStep = 0;
char g_map09FlashStep = 0;
short D_00B19CB2 = 0;   /* (nothing refers to it by its address) */
int D_00B19CB4[10] = {0};   /* (nothing refers to it by its address) */


/* The unit 0x50's proc: it grows in from a point, rising as it does (its wait counts down as a speed), to its full
   size (state 2). */
void Map09Unit50Proc(SlgActor* actor, int* pos)
{
    void SlgSetAnimeBank(SlgAnime* anime, int bank);
    void SlgRestartActorAnime(SlgActor* actor, int n);
    void SlgMoveAnime(int handle, int* pos);
    int SlgFxMul(int a, int b);
    void SlgScaleAnime(int handle, int* scale);
    SlgAnime* anime = actor->anime;
    int i;
    switch (actor->state) {
    case 0:
        SlgSetAnimeBank(anime, 1);
        anime->flags = 0;
        SlgRestartActorAnime(actor, 4);
        anime->userFrames = 1;
        anime->userStartTime = anime->userNow;
        actor->state = 1;
    case 1:
        g_map09ScaleX = -2048;
        g_map09ScaleY = 0x94000;
        anime->wait = 0x1600;
        for (i = 0; i < anime->userFrames; ++i) {
            int velocity = anime->wait;
            g_map09ScaleX += velocity * 2;
            g_map09ScaleY -= velocity << 4;
            anime->wait -= 512;
            if (g_map09ScaleX >= 65536)
                break;
        }
        pos[1] += SlgFxMul(g_map09ScaleY, -0x80000);
        SlgMoveAnime(anime->handle, pos);
        SlgScaleAnime(anime->handle, &g_map09ScaleX);
        if (g_map09ScaleX >= 65536)
            actor->state = 2;
        break;
    case 2:
        anime->field_1E = 0;
        SlgMoveAnime(anime->handle, pos);
        break;
    }
}

void Map09Event120(void)
{
    switch (g_eventStep) {
    case 0:
        EventLoadAll("SEBE07.ALL");
        g_eventStep = 1;
        break;
    case 1:
        if (EventFadeInFromBlack() == 1) g_eventStep = 2;
        break;
    case 2:
        if (EventLoadAll("SEBE07.ALL") == 1) g_eventStep = 3;
        break;
    case 3:
        if (EventMessages(D_0054F488) == 1) g_eventStep = 4;
        break;
    case 4:
        if (EventWait(30) == 1) g_eventStep = 5;
        break;
    case 5:
        if (EventScrollTo(0xA00000, 0, 0x20000) == 1) g_eventStep = 6;
        break;
    case 6:
        if (EventWait(30) == 1) g_eventStep = 7;
        break;
    case 7:
        EventAddActors(0x50);
        SlgPlaySe(0x103);
        g_eventStep = 8;
        break;
    case 8:
        if (EventWait(60) == 1) g_eventStep = 9;
        break;
    case 9:
        if (EventMessages(D_0054F498) == 1) g_eventStep = 10;
        break;
    case 10:
        SlgEventDone();
        break;
    }
}

void Map09Event130(void)
{
    switch (g_eventStep) {
    case 0: EventFadeOutMusic(); g_eventStep = 1; break;
    case 1: if (EventWait(30) == 1) g_eventStep = 2; break;
    case 2: if (EventMessages(D_0054F4B8) == 1) g_eventStep = 3; break;
    case 3: if (EventWait(30) == 1) g_eventStep = 4; break;
    case 4: if (EventFocusUnit(0, 0) == 1) g_eventStep = 5; break;
    case 5: if (EventWait(30) == 1) g_eventStep = 6; break;
    case 6: if (EventMessages(D_0054F4C4) == 1) g_eventStep = 7; break;
    case 7: if (EventWait(30) == 1) g_eventStep = 8; break;
    case 8: if (EventScrollTo(0xA00000, 0, 0x20000) == 1) g_eventStep = 9; break;
    case 9: if (EventWait(30) == 1) g_eventStep = 10; break;
    case 10: if (EventMessages(D_0054F4CC) == 1) { SlgPlayBgm(0x1b); g_eventStep = 11; } break;
    case 11: if (EventWait(30) == 1) g_eventStep = 12; break;
    case 12: if (EventScrollTo(0x5200000, 0x2a80000, 0x80000) == 1) g_eventStep = 13; break;
    case 13: if (EventWait(30) == 1) g_eventStep = 14; break;
    case 14: if (EventMessages(D_0054F4D4) == 1) g_eventStep = 15; break;
    case 15: SlgEventDone(); break;
    }
}

/* A choice (message 10110); its second answer asks who (SlgMostTrustedInPlay: the character), whose trust goes up by 5. */
void Map09Event140(void)
{
    switch (g_eventStep) {
    case 0: g_eventStep = 1; return;
    case 1: func_004CF320(); g_eventStep = 2; return;
    case 2: if (EventTurnUnitsTo(1000, 1000) == 1) g_eventStep = 3; return;
    case 3: if (EventWait(30) == 1) g_eventStep = 4; return;
    case 4: if (func_004CF320() == 1) g_eventStep = 5; return;
    case 5: if (EventFocusUnit(0, 0) == 1) g_eventStep = 6; return;
    case 6: if (EventWait(30) == 1) g_eventStep = 7; return;
    case 7: if (EventMessages(D_0054F4E8) == 1) g_eventStep = 8; return;
    case 8: if (EventLips(10110, 120) == 1) g_eventStep = 9; return;
    case 9:
        switch (D_00AF2584) {
        case 0: g_eventStep = 19; return;
        case 1: g_eventStep = 10; return;
        case 2: g_eventStep = 11; return;
        default: g_eventStep = 19; return;
        }
    case 10: if (EventMessages(D_0054F4F4) == 1) g_eventStep = 20; return;
    case 11:
        if (EventMessages(D_0054F510) == 1) {
            switch (SlgMostTrustedInPlay()) {
            case 2: g_eventStep = 12; return;
            case 3: g_eventStep = 13; return;
            case 4: g_eventStep = 14; return;
            case 5: g_eventStep = 15; return;
            case 6: g_eventStep = 16; return;
            default: g_eventStep = 12; return;
            }
        }
        return;
    case 12: if (EventMessages(D_0054F51C) == 1) { EventAddTrust(2, 5); SlgPlaySe(0x14); g_eventStep = 17; } return;
    case 13: if (EventMessages(D_0054F524) == 1) { EventAddTrust(3, 5); SlgPlaySe(0x14); g_eventStep = 17; } return;
    case 14: if (EventMessages(D_0054F52C) == 1) { EventAddTrust(4, 5); SlgPlaySe(0x14); g_eventStep = 17; } return;
    case 15: if (EventMessages(D_0054F534) == 1) { EventAddTrust(5, 5); SlgPlaySe(0x14); g_eventStep = 18; } return;
    case 16: if (EventMessages(D_0054F53C) == 1) { EventAddTrust(6, 5); SlgPlaySe(0x14); g_eventStep = 17; } return;
    case 17: if (EventMessages(D_0054F544) == 1) g_eventStep = 20; return;
    case 18: if (EventMessages(D_0054F550) == 1) g_eventStep = 20; return;
    case 19: if (EventMessages(D_0054F55C) == 1) g_eventStep = 20; return;
    case 20: SlgEventDone(); return;
    }
}

/* (func_00502D10 of the analysis was its predecessor's jump table, not a function.)
   EVS09160.BIN: the bombardment ("HOUGEKI.PCM"): two flashes (Map09Flash), each bringing five of the unit 0x51 in,
   which EventDeleteActorOf (type 14) follows; then a background. */
void Map09Event160(void)
{
    switch (g_eventStep) {
    case 0: EventLoadAll("SEBE07.ALL"); Map09ResetFlash(); g_eventStep = 1; return;
    case 1: if (EventWait(30) == 1) g_eventStep = 2; return;
    case 2: if (EventLoadAll("SEBE07.ALL") == 1) { SlgPlaySe(0x105); g_eventStep = 3; } return;
    case 3: EventLoadBin("EVS09160.BIN", 0x60c0000); g_eventStep = 4; return;
    case 4: if (EventScrollTo(0x5200000, 0x2a80000, 0x40000) == 1) g_eventStep = 5; return;
    case 5: if (EventLoadBin("EVS09160.BIN", 0x60c0000) == 1) g_eventStep = 7; return;
    case 6: EventLoadPcm("HOUGEKI.PCM"); g_eventStep = 7; return;
    case 7: if (EventWait(60) == 1) { EventStopMusic(); g_eventStep = 8; } return;
    case 8: if (EventLoadPcm("HOUGEKI.PCM") == 1) g_eventStep = 9; return;
    case 9: EventPlaySound(0x134); g_eventStep = 10; return;
    case 10: if (Map09Flash() == 1) g_eventStep = 11; return;
    case 11:
        EventAddActorsOf(0x51, 1); EventAddActorsOf(0x51, 2); EventAddActorsOf(0x51, 3); EventAddActorsOf(0x51, 4);
        EventAddActorsOf(0x51, 5);
        SlgPlaySe(0x87);
        g_eventStep = 12;
        return;
    case 12: if (EventWait(15) == 1) g_eventStep = 13; return;
    case 13:
        EventDeleteActorOf(14, 0x100); EventDeleteActorOf(14, 0x200); EventDeleteActorOf(14, 0x300); EventDeleteActorOf(14, 0x400);
        EventDeleteActorOf(14, 0x500);
        g_eventStep = 14;
        return;
    case 14: if (EventWait(30) == 1) g_eventStep = 15; return;
    case 15: if (EventMessages(D_0054F570) == 1) g_eventStep = 16; return;
    case 16: if (EventMessages(D_0054F568) == 1) g_eventStep = 17; return;
    case 17: if (Map09Flash() == 1) g_eventStep = 18; return;
    case 18:
        EventAddActorsOf(0x51, 6); EventAddActorsOf(0x51, 7); EventAddActorsOf(0x51, 8); EventAddActorsOf(0x51, 9);
        EventAddActorsOf(0x51, 10);
        SlgPlaySe(0x87);
        g_eventStep = 19;
        return;
    case 19: if (EventWait(15) == 1) g_eventStep = 20; return;
    case 20:
        EventDeleteActorOf(14, 0x600); EventDeleteActorOf(14, 0x700); EventDeleteActorOf(14, 0x800); EventDeleteActorOf(14, 0x900);
        EventDeleteActorOf(14, 0xa00);
        g_eventStep = 21;
        return;
    case 21: if (EventFadeOutToWhite() == 1) g_eventStep = 22; return;
    case 22:
        EventRemoveActors(0x51);
        for (D_00B0E7B8 = 0xb00; D_00B0E7B8 <= 0x1c00; D_00B0E7B8 += 0x100) EventDeleteActorOf(14, D_00B0E7B8);
        g_eventStep = 23;
        return;
    case 23: EventLoadBg(8); g_eventStep = 24; return;
    case 24: SlgPlayBgm(0x10); g_eventStep = 25; return;
    case 25: if (EventFadeInFromWhite() == 1) g_eventStep = 26; return;
    case 26: if (EventWait(30) == 1) g_eventStep = 27; return;
    case 27: if (EventMessages(D_0054F57C) == 1) g_eventStep = 28; return;
    case 28: EventFreeBg(); g_eventStep = 29;
    case 29: if (EventMessages(D_0054F584) == 1) g_eventStep = 30; return;
    case 30: func_004CE9E0(0x50); SlgEventDone(); return;
    }
}

void Map09ResetFlash(void)
{
    g_map09FadeStep = 0;
    g_map09FlashStep = 0;
}

/* A flash: a fade of 32 steps, then one of 8; 1 once it's over. */
int Map09Flash()
{
    int result = 0;
    switch (g_map09FlashStep) {
    case 0: if (Map09Fade(32) == 1) g_map09FlashStep = 1; break;
    case 1:
        if (Map09Fade(8) == 1) {
            g_map09FlashStep = 0;
            result = 1;
        }
        break;
    }
    return result;
}

/* A fade of 256 / divisor a frame (SlgFadeFromWhite); 1 once SlgIsFadeDone says it's over. */
int Map09Fade(int divisor)
{
    int result = 0;
    switch (g_map09FadeStep) {
    case 0: SlgFadeFromWhite(256 / divisor); g_map09FadeStep = 1; break;
    case 1:
        if (SlgIsFadeDone()) {
            g_map09FadeStep = 0;
            result = 1;
        }
        break;
    }
    return result;
}

/* The wind (a fix task of no sprite of its own): g_map09Wind rises to 3 over a while, stays 300 frames, falls to 0,
   stays 300 frames, again. */
void Map09WindTask(SlgTask* task)
{
    if (UpdateFixShown(task)) switch (task->state) {
    case 0:
        g_map09Wind = 0;
        task->state = 3;
        task->startTime = task->now;
        g_map09WindStart = g_map09Wind;
        return;
    case 1:
        g_map09Wind = g_map09WindStart + task->frames * 0x1999;
        if (g_map09Wind >= 0x30000) {
            D_00B0E7CC = 0;
            g_map09Wind = 0x30000;
            task->state = 2;
            task->startTime = task->now;
            return;
        }
        break;
    case 2:
        if (task->frames >= 300) {
            task->state = 3;
            return;
        }
        break;
    case 3:
        g_map09Wind = g_map09WindStart + task->frames * -0x1999;
        if (g_map09Wind <= 0) {
            D_00B0E7CC = 0;
            g_map09Wind = 0;
            task->state = 4;
            task->startTime = task->now;
            return;
        }
        break;
    case 4:
        if (task->frames >= 300)
            task->state = 1;
    }
}

/* The 12 + 12 particles (fix tasks, task->arg their number; what they show is unclear): each starts at a random
   point of the screen and rises, the wind of each of its frames (kept in its row of D_00B141D4, -1 not yet) blowing
   it left; it starts again once it leaves the screen or after 480 frames. The second kind (Map09SlowDriftTask, its rows
   in D_00B0E7D4) drifts less. */
void Map09DriftTask(SlgTask* task)
{
    int a[2], b[4];
    if (!UpdateFixShown(task)) return;
    FixData* fix = GetFixData(task);
    switch (task->state) {
    case 0: break;
    case 1: {
        for (int i = 0; i < 480; ++i) D_00B141D4[task->arg * 480 + i] = -1;
        fix->sprite->depth = (short)0xfbbe;
        a[0] = 0x400000; a[1] = 0x400000;
        GetViewRect(b, a);
        fix->x = ((SlgRand() >> 1) % 804 << 16) + b[0];
        fix->y = ((SlgRand() >> 1) % 544 << 16) + b[1];
        D_00B19C3C[task->arg * 2] = -0x40000 - (SlgRand() & 0x3ffff);
        task->state = 2;
        SlgPlayAnime(fix->sprites, (int)fix->sprite->bank, fix->sprite, 4);
        fix->startX = fix->x;
        fix->startY = fix->y;
        task->startTime = task->now;
        task->frames = 0;
    }
    case 2:
        a[0] = 0x400000; a[1] = 0x400000;
        GetViewRect(b, a);
        if (b[0] <= fix->x && b[2] > fix->x && b[1] <= fix->y && b[3] > fix->y && task->frames < 480) {
            GetFixScreenOffset(a, fix);
            SlgMoveAnime(fix->sprite->handle, a);
            fix->x = fix->startX;
            fix->y = fix->startY;
            for (int i = 0; i < task->frames; ++i) {
                if (D_00B141D4[task->arg * 480 + i] < 0) D_00B141D4[task->arg * 480 + i] = g_map09Wind;
                fix->x += -0x20000 - D_00B141D4[task->arg * 480 + i];
                fix->y += D_00B19C3C[task->arg * 2];
            }
            return;
        }
        StopAnime(&fix->sprite->handle);
        break;
    default: return;
    }
    task->state = 1;
}

void Map09SlowDriftTask(SlgTask* task)
{
    int a[2], b[4];
    if (!UpdateFixShown(task)) return;
    FixData* fix = GetFixData(task);
    switch (task->state) {
    case 0: break;
    case 1: {
        for (int i = 0; i < 480; ++i) D_00B0E7D4[task->arg * 480 + i] = -1;
        fix->sprite->depth = (short)0xfbbf;
        a[0] = 0x400000; a[1] = 0x400000;
        GetViewRect(b, a);
        fix->x = ((SlgRand() >> 1) % 804 << 16) + b[0];
        fix->y = ((SlgRand() >> 1) % 544 << 16) + b[1];
        D_00B19BDC[task->arg * 2] = -0x40000 - (SlgRand() & 0x3ffff);
        task->state = 2;
        SlgPlayAnime(fix->sprites, (int)fix->sprite->bank, fix->sprite, 4);
        fix->startX = fix->x;
        fix->startY = fix->y;
        task->startTime = task->now;
        task->frames = 0;
    }
    case 2:
        a[0] = 0x400000; a[1] = 0x400000;
        GetViewRect(b, a);
        if (b[0] <= fix->x && b[2] > fix->x && b[1] <= fix->y && b[3] > fix->y && task->frames < 480) {
            GetFixScreenOffset(a, fix);
            SlgMoveAnime(fix->sprite->handle, a);
            fix->x = fix->startX;
            fix->y = fix->startY;
            for (int i = 0; i < task->frames; ++i) {
                if (D_00B0E7D4[task->arg * 480 + i] < 0) D_00B0E7D4[task->arg * 480 + i] = g_map09Wind;
                fix->x -= D_00B0E7D4[task->arg * 480 + i];
                fix->y += D_00B19BDC[task->arg * 2];
            }
            return;
        }
        break;
    default: return;
    }
    task->state = 1;
}

void Map09Event170()
{
    switch (g_eventStep) {
    case 0: EventLoadAll("SEBE07.ALL"); g_eventStep = 1; break;
    case 1: if (EventWait(30) == 1) g_eventStep = 2; break;
    case 2: if (EventLoadAll("SEBE07.ALL") == 1) g_eventStep = 3; break;
    case 3: EventLoadBin("EVS09170.BIN", 0x60c0000); g_eventStep = 4; break;
    case 4: if (EventScrollTo(0x3000000, 0x1900000, 0x40000) == 1) g_eventStep = 5; break;
    case 5: if (EventLoadBin("EVS09170.BIN", 0x60c0000) == 1) g_eventStep = 6; break;
    case 6: if (EventWait(30) == 1) g_eventStep = 7; break;
    case 7: EventAddActors(0x52); SlgPlaySe(0x86); g_eventStep = 8; break;
    case 8: if (EventWait(15) == 1) g_eventStep = 9; break;
    case 9: EventAddActors(0x53); g_eventStep = 10; break;
    case 10: if (EventWait(75) == 1) g_eventStep = 11; break;
    case 11: if (EventMessages(D_0054F5BC) == 1) g_eventStep = 12; break;
    case 12: if (EventWait(30) == 1) g_eventStep = 13; break;
    case 13: SlgPlaySe(0x83); EventResumeActors(0x53); g_eventStep = 14; break;
    case 14: if (EventWait(90) == 1) g_eventStep = 15; break;
    case 15: if (EventMessages(D_0054F5C4) == 1) g_eventStep = 16; break;
    case 16: if (EventWait(50) == 1) g_eventStep = 17; break;
    case 17: if (EventFocusUnit(0, 0) == 1) g_eventStep = 18; break;
    case 18: if (EventWait(50) == 1) g_eventStep = 19; break;
    /* the line of the character SlgMostTrustedInPlay gives */
    case 19: if (EventMessages(D_0054F5D8) == 1) { int index = SlgMostTrustedInPlay(); g_eventStep = 20; g_map09Face = D_00523820[index]; } break;
    case 20: if (EventMessage((unsigned short)g_map09Face, 3088) == 1) { EventFadeOutMusic(); g_eventStep = 21; } break;
    case 21: if (EventFadeOutToBlack() == 1) g_eventStep = 22; break;
    case 22:
        ClearEventActorFlags(0, 128); ClearEventActorFlags(1, 128); ClearEventActorFlags(2, 128); ClearEventActorFlags(3, 128);
        ClearEventActorFlags(4, 128); ClearEventActorFlags(5, 128); ClearEventActorFlags(6, 128);
        EventRemoveActors(0x53);
        EventRemoveActors(0x52);
        g_eventStep = 23;
        break;
    case 23: SlgEventDone(); break;
    }
}

void Map09Event180(void)
{
    switch (g_eventStep) {
    case 0: g_eventStep = 1; break;
    case 1: if (EventScrollTo(0xA00000, 0, 0x20000) == 1) g_eventStep = 2; break;
    case 2: if (EventFadeInFromBlack() == 1) g_eventStep = 3; break;
    case 3: if (EventMessages(D_0054F5E0) == 1) g_eventStep = 4; break;
    case 4: SlgStartGameWin(); SlgEventDone(); break;
    }
}

/* Map 09's scene: hands its events to the SLG's event check (SlgStartEvents) and its units' procs to SetEventActorProcs;
   EventPlayMusic first (with an id of the map's: unclear); then its fix tasks. */
void StartMap09Events(void)
{
    void EventPlayMusic(int);
    void SlgStartEvents(const EventEntry* events);
    void SetEventActorProcs(void (**procs)());
    void EventDelayCall(void (*proc)());
    EventPlayMusic(5);
    SlgStartEvents(g_map09Events);
    SetEventActorProcs(g_map09UnitProcs);
    EventDelayCall(Map09AddFixTasks);
}

/* (EventDelayCall's) the 12 + 12 particles (their number in each task's arg) and the wind. */
void Map09AddFixTasks(void)
{
    SlgTask* AddFixTask(int type, int sprites, void (*proc)(SlgTask*), int x, int y);
    int i;
    for (i = 0; i < 12; i++) AddFixTask(2, 0x54, Map09DriftTask, 0, 0)->arg = (char)i;
    for (i = 0; i < 12; i++) AddFixTask(3, 0x55, Map09SlowDriftTask, 0, 0)->arg = (char)i;
    AddFixTask(2, 0x54, Map09WindTask, 0, 0);
}
