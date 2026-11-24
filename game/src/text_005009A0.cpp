/* 14 functions from 0x005009A0 to 0x005020F0: map 10's battle scene (SAKURA2/MAP/MAP10; its scenes EVS10nnn) (g_map10Events; StartMap10Events starts them, Map10LipsExeflagCntrl and Map10AddFixSprites are its callbacks), its script functions first. One original object: its data is its C's. */
#include "common.h"
#include "scene.h"
#include "slg.h"
#include "string.h"

struct EventWalk;

/* The commands of event.h's region (G) and the SLG's the events use, as they call them. */
extern int g_eventStep;
extern int g_slgScrollHold;
extern int D_00AF2584;   /* the answer to the last choice (EventLips) */
int EventMessage(short face, short message);
int EventMessages(const EventLine* lines);
int EventScrollTo(int x, int y, int speed);
void SlgEventDone();
void func_004CE9F0(int);
int EventFadeInFromBlack();
int EventFadeOutToBlack();
int EventLoadBin(const char* name, int address);
void ClearEventActorFlags(short type, int bits);
void SetEventActorFlags(int type, int bits);
void EventAddActors(short type);
void EventRemoveActors(int type);
void EventResumeActors(short type);
int EventWait(int frames);
void SlgPlaySe(int se);
int SlgGetMacroVar(int var);
void SlgSetMacroVar(int var, int value);
int func_004CF320();
int EventLips(int message, int frames);
void EventAddTrust(int character, int trust);
void SlgSetEventFlag(int flag);
SlgActor* FindEventActor(short type);
SlgActor* FindUnitActor(int side, short unit);
void SlgRestartActorAnime(SlgActor* actor, int n);
EventWalk* NewEventWalk();
void DeleteEventWalk(EventWalk* walk);
int EventWalkUnit(EventWalk* walk, int side, short unit, short x, short y, int speed);
void SlgChangeStage(int stage);
void PlayUnitOutRemark(int arg, int unit, const EventLine* choice);
void PlayMostTrustedRemark(int arg, const EventLine* pairs);
void PlayUnitRemark(int arg, int unit, const EventLine* choice);
void PlayActorRemark(int arg, int face, int message);
void PlayMessageAddTrust(int arg, int face, int message);


void Map10Event110(void);
void Map10Event120(void);
void Map10Event130(void);
void Map10Event131(void);
void Map10Event132(void);
void Map10Event133(void);
void Map10Event134(void);
void Map10Event135(void);
void Map10Event136(void);
void Map10Event140(void);
void EventUnitPlaceAndPlayOnceDepthDown();
void func_00518FE0();
void func_005191A0();
extern char D_0054CE84[], D_0054CE8C[];   /* conditions of earlier scenes */

int D_0054F1C4[8] = {   /* read from its third int: the variables of the characters' values (Map10Event130) */
    0, 0, 10, 20, 30, 50, 60, 40,
};
/* the game's variables that say who goes (map 11 reads them), by character */
int D_0054F1E4[7] = {
    0, 17, 27, 37, 57, 67, 47,
};
/* the characters in the order they are asked (Map10Event130 sorts it by their values) */
int g_map10Order[7] = {
    0, 1, 2, 3, 4, 5, 6,
};
EventLine D_0054F21C[3] = {
    {30, 10003}, {30, 10004}, {-1, 0},
};
EventLine D_0054F228[3] = {
    {32, 10007}, {30, 10008}, {-1, 0},
};
EventLine D_0054F234[3] = {
    {29, 10009}, {29, 10010}, {-1, 0},
};
EventLine D_0054F240[2] = {
    {75, 10015}, {-1, 0},
};
EventLine D_0054F248[2] = {
    {74, 10017}, {-1, 0},
};
EventLine D_0054F250[3] = {
    {76, 10018}, {76, 10019}, {-1, 0},
};
EventLine D_0054F25C[3] = {
    {74, 10020}, {74, 10021}, {-1, 0},
};
EventLine D_0054F268[2] = {
    {110, 10036}, {-1, 0},
};
EventLine D_0054F270[3] = {
    {110, 10039}, {110, 10040}, {-1, 0},
};
EventLine D_0054F27C[3] = {
    {110, 10041}, {110, 10042}, {-1, 0},
};
EventLine D_0054F288[3] = {
    {110, 10043}, {110, 10044}, {-1, 0},
};
EventLine D_0054F294[2] = {
    {156, 10047}, {-1, 0},
};
EventLine D_0054F29C[4] = {
    {155, 10050}, {155, 10052}, {155, 10053}, {-1, 0},
};
EventLine D_0054F2AC[3] = {
    {155, 10055}, {155, 10056}, {-1, 0},
};
EventLine D_0054F2B8[3] = {
    {155, 10057}, {155, 10058}, {-1, 0},
};
EventLine D_0054F2C4[3] = {
    {210, 10024}, {210, 10025}, {-1, 0},
};
EventLine D_0054F2D0[3] = {
    {209, 10028}, {209, 10029}, {-1, 0},
};
EventLine D_0054F2DC[3] = {
    {209, 10030}, {209, 10031}, {-1, 0},
};
EventLine D_0054F2E8[3] = {
    {212, 10032}, {212, 10033}, {-1, 0},
};
EventLine D_0054F2F4[2] = {
    {137, 10061}, {-1, 0},
};
EventLine D_0054F2FC[3] = {
    {11, 10062}, {11, 10063}, {-1, 0},
};
EventLine D_0054F308[3] = {
    {137, 10064}, {137, 10065}, {-1, 0},
};
EventLine D_0054F314[2] = {
    {138, 10066}, {-1, 0},
};
EventLine D_0054F31C[3] = {
    {137, 10067}, {137, 10068}, {-1, 0},
};
EventLine D_0054F328[7] = {
    {0, 0}, {29, 0}, {74, 0}, {110, 0}, {155, 0}, {209, 0}, {137, 0},
};
EventLine D_0054F344[3] = {
    {11, 10069}, {11, 10070}, {-1, 0},
};
EventLine D_0054F350[7] = {
    {11, 3095}, {29, 3095}, {74, 3096}, {110, 3100}, {155, 3099}, {209, 3098}, {137, 3097},
};
void (*g_map10UnitProcs[15])() = {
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
    (void (*)())func_005191A0,
};
/* The fix sprites Map10AddFixSprites puts up: FixSpriteEntry's (type, sprite set, x | y << 16); an int array, as the game
   has it 4-aligned (an array of the struct would be 8-aligned) */
int D_0054F3A8[9] = {
    1, 94, 0x2a0ff50,     1, 94, 0x330fcb0,     /* (x -176 and -848: negative, flipped) */
    32, 0, 0,
};
/* (the conditions are char arrays: see text_004E1350) */
char D_0054F3CC[] = "F(420)";
char D_0054F3D4[] = "F(130)&F(416);";
char D_0054F3E4[] = "F(130)&F(415);";
char D_0054F3F4[] = "F(130)&F(414);";
char D_0054F404[] = "F(130)&F(413);";
char D_0054F414[] = "F(130)&F(412);";
char D_0054F424[] = "F(130)&F(411);";
const EventEntry g_map10Events[11] = {
    {10110, 0x8000, "", "", {110, 0}, "", {110, 0}, {0, 0}, Map10Event110},
    {10120, 0x8000, "", D_0054CE8C, {120, 0}, "", {120, 0}, {0, 0}, Map10Event120},
    {10130, 0x8000, "", D_0054CE84, {130, 0}, "", {130, 0}, {0, 0}, Map10Event130},
    {10131, 0x8000, "", D_0054F424, {421, 420}, "", {421, 0}, {0, 0}, Map10Event131},
    {10132, 0x8000, "", D_0054F414, {422, 420}, "", {422, 0}, {0, 0}, Map10Event132},
    {10133, 0x8000, "", D_0054F404, {423, 420}, "", {423, 0}, {0, 0}, Map10Event133},
    {10134, 0x8000, "", D_0054F3F4, {424, 420}, "", {424, 0}, {0, 0}, Map10Event134},
    {10135, 0x8000, "", D_0054F3E4, {425, 420}, "", {425, 0}, {0, 0}, Map10Event135},
    {10136, 0x8000, "", D_0054F3D4, {426, 420}, "", {426, 0}, {0, 0}, Map10Event136},
    {10140, 0x8000, "", D_0054F3CC, {140, 0}, "", {140, 0}, {0, 0}, Map10Event140},
    {0, 0, 0, 0, {0, 0}, 0, {0, 0}, {0, 0}, 0},
};

/* Map10Event140's walks to the right (Ogami and team A) and their targets (separate shorts: unclear which was
   which variable in the game) */
short D_00B0E738 = 0;   /* team A's third: x */
short D_00B0E73A = 0;   /* team A's first: x */
EventWalk* g_map10WalkOgami = 0;
short D_00B0E740 = 0;   /* team A's second: x */
int g_map10TeamBCount = 0;
short D_00B0E748 = 0;   /* team A's second: y */
short D_00B0E74A = 0;   /* team A's first: y */
EventWalk* g_map10WalkA1 = 0;
int g_map10Asked[7] = {0};      /* by character (1 Sakura ... 6): asked (the events 131-136) */
short D_00B0E76C = 0;   /* Ogami's: y */
short g_map10TeamA[3] = {0};    /* the characters who go (their variables set to 1) */
EventWalk* g_map10WalkA2 = 0;
EventWalk* g_map10WalkA0 = 0;
short g_map10TeamB[3] = {0};    /* the characters who stay (set to 0) */
short D_00B0E786 = 0;   /* Ogami's: x */
short D_00B0E788 = 0;   /* team A's third: y */
int g_map10TeamACount = 0;
SlgActor* g_map10Actor = 0;
int g_map10Rank[9] = {0};       /* by character: its place in g_map10Order (1 first; two words spare) */


void Map10Event110(void)
{
    switch (g_eventStep) {
    case 0:
        func_004CE9F0(0x4f100);
        g_eventStep = 1;
        break;
    case 1:
        if (EventFadeInFromBlack() == 1)
            g_eventStep = 2;
        break;
    case 2:
        g_slgScrollHold = 1;
        SlgEventDone();
        break;
    }
}

/* EVS10120.BIN: the event units 0x50-0x56 come, then 0x57-0x5D (the characters' own), and go. */
void Map10Event120(void)
{
    int i;
    switch (g_eventStep) {
    case 0:
        func_004CE9F0(0x4f100);
        g_slgScrollHold = 0;
        g_eventStep = 1;
    case 1:
        if (EventLoadBin("EVS10120.BIN", 0x60c0000) == 1) {
            for (i = 0; i <= 6; i++) ClearEventActorFlags(i, 0x80);
            g_eventStep = 2;
            return;
        }
        break;
    case 2: if (EventScrollTo(0x2e80000, 0xA00000, 0x80000) == 1) { g_eventStep = 3; return; } break;
    case 3:
        SlgPlaySe(0x86);
        for (i = 6; i >= 0; i--) EventAddActors(i + 0x50);
        g_eventStep = 4;
    case 4:
        if (EventWait(15) == 1) {
            for (i = 6; i >= 0; i--) EventAddActors(i + 0x57);
            g_eventStep = 5;
            return;
        }
        break;
    case 5:
        if (EventWait(75) == 1) {
            for (i = 6; i >= 0; i--) EventRemoveActors(i + 0x50);
            g_eventStep = 6;
            return;
        }
        break;
    case 6: if (EventMessage(11, 3000) == 1) { g_eventStep = 7; return; } break;
    case 7:
        if (EventWait(60) == 1) {
            for (i = 6; i >= 0; i--) EventResumeActors(i + 0x57);
            SlgPlaySe(0x82);
            g_eventStep = 8;
            return;
        }
        break;
    case 8:
        if (EventWait(120) == 1) {
            for (i = 6; i >= 0; i--) SetEventActorFlags(i, 0x80);
            for (i = 6; i >= 0; i--) EventRemoveActors(i + 0x57);
            g_eventStep = 11;
            return;
        }
        break;
    case 11: if (EventWait(60) == 1) { g_eventStep = 12; return; } break;
    case 12: if (EventMessage(110, 3090) == 1) { g_eventStep = 15; return; } break;
    case 15: if (EventWait(60) == 1) { g_eventStep = 16; return; } break;
    case 16: if (EventMessage(11, 10000) == 1) { g_eventStep = 17; return; } break;
    case 17: SlgEventDone(); break;
    }
}

/* The order the characters are asked in: g_map10Order[1..6] sorted by their values (the game's variables of
   D_0054F1C4[2..7]), the highest first; g_map10Rank[c] is character c's place in it. The teams are emptied. */
void Map10Event130(void)
{
    unsigned short val[7];
    unsigned short* v = &val[1];
    unsigned short t;
    int i, j, off, d;
    switch (g_eventStep) {
    case 0:
        for (i = 0; i < 6; i++) v[i] = SlgGetMacroVar(D_0054F1C4[i + 2]);
        for (i = 1; i < 6; i++) {
            for (j = i + 1; j < 7; j++) {
                if (v[i - 1] < v[j - 1]) {
                    t = v[i - 1];
                    v[i - 1] = v[j - 1];
                    d = g_map10Order[j];
                    v[j - 1] = t;
                    t = g_map10Order[i];
                    g_map10Order[i] = d;
                    g_map10Order[j] = t;
                }
            }
        }
        i = 1;
        memset(&g_map10Asked[1], 0, 24);
        for (off = 0; off < 0x18; off += 4, i++)
            for (j = 1; j < 7; j++)
                if (i == g_map10Order[j]) *(int*)((char*)&g_map10Rank[1] + off) = j;   /* (off: i's byte offset, as the game counts) */
        g_eventStep = 1;
    case 1:
        if (func_004CF320() == 1) {
            memset(g_map10TeamA, 0, 6);
            memset(g_map10TeamB, 0, 6);
            g_map10TeamBCount = 0;
            g_map10TeamACount = 0;
            SlgEventDone();
        }
    }
}

void Map10Event131(void)
{
  switch(g_eventStep) {
  case 0:
    g_map10Asked[1] = 1;
    SlgSetEventFlag(0x1a5);
    g_eventStep = 1;
    return;
  case 1:
    if (EventMessage(0x1d,0x2711) == 1) g_eventStep = 2;
    return;
  case 2:
    if (EventLips(0x4e20,0x78) == 1) {
      if (D_00AF2584 == 1) g_eventStep = 3;
      else g_eventStep = D_00AF2584 != 2 ? 9 : 6;
    }
    return;
  case 3:
    if (EventMessage(0xb,0x2712) == 1) {
      SlgPlaySe(0x14);
      EventAddTrust(1,2);
      g_eventStep = 4;
    }
    return;
  case 4:
    if (EventMessages(D_0054F21C) == 1) g_eventStep = 5;
    return;
  case 5:
    g_map10TeamA[g_map10TeamACount++] = 1;
    SlgEventDone();
    return;
  case 6:
    if (EventMessage(0xb,0x2715) == 1) {
      SlgPlaySe(0x14);
      EventAddTrust(1,1);
      g_eventStep = 7;
    }
    return;
  case 7:
    if (EventMessages(D_0054F228) == 1) g_eventStep = 8;
    return;
  case 8:
    g_map10TeamB[g_map10TeamBCount++] = 1;
    SlgEventDone();
    return;
  case 9:
    if (EventMessages(D_0054F234) == 1) {
      g_map10TeamA[g_map10TeamACount++] = 1;
      SlgEventDone();
    }
    return;
  }
}

void Map10Event132(void)
{
  switch(g_eventStep) {
  case 0:
    g_map10Asked[2] = 1;
    SlgSetEventFlag(0x1a6);
    g_eventStep = 1;
    return;
  case 1:
    if (EventMessage(0x4a,0x271d) == 1) g_eventStep = 2;
    return;
  case 2:
    if (EventLips(0x4e21,0x78) == 1) {
      if (D_00AF2584 == 1) g_eventStep = 3;
      else g_eventStep = D_00AF2584 != 2 ? 9 : 6;
    }
    return;
  case 3:
    if (EventMessage(0xc,0x271e) == 1) {
      SlgPlaySe(0x14);
      EventAddTrust(2,2);
      g_eventStep = 4;
    }
    return;
  case 4:
    if (EventMessages(D_0054F240) == 1) g_eventStep = 5;
    return;
  case 5:
    g_map10TeamA[g_map10TeamACount++] = 2;
    SlgEventDone();
    return;
  case 6:
    if (EventMessage(0xb,0x2720) == 1) {
      SlgPlaySe(0x14);
      EventAddTrust(2,1);
      g_eventStep = 7;
    }
    return;
  case 7:
    if (EventMessages(D_0054F248) == 1) g_eventStep = 8;
    return;
  case 8:
    g_map10TeamB[g_map10TeamBCount++] = 2;
    SlgEventDone();
    return;
  case 9:
    if (EventMessages(D_0054F250) == 1) {
      g_map10TeamA[g_map10TeamACount++] = 2;
      SlgEventDone();
    }
    return;
  case 10:
    return;
  case 11:
    if (EventMessages(D_0054F25C) == 1) SlgEventDone();
    return;
  }
}

void Map10Event133(void)
{
  switch(g_eventStep) {
  case 0:
    g_map10Asked[3] = 1;
    SlgSetEventFlag(0x1a7);
    g_eventStep = 1;
    return;
  case 1:
    if (EventMessage(0x6e,0x2732) == 1) g_eventStep = 2;
    return;
  case 2:
    if (EventLips(0x4e23,0x78) == 1) {
      if (D_00AF2584 == 1) g_eventStep = 3;
      else g_eventStep = D_00AF2584 != 2 ? 9 : 6;
    }
    return;
  case 3:
    if (EventMessage(0xb,0x2733) == 1) {
      SlgPlaySe(0x14);
      EventAddTrust(3,2);
      g_eventStep = 4;
    }
    return;
  case 4:
    if (EventMessages(D_0054F268) == 1) g_eventStep = 5;
    return;
  case 5:
    g_map10TeamA[g_map10TeamACount++] = 3;
    SlgEventDone();
    return;
  case 6:
    if (EventMessage(0xb,0x2736) == 1) {
      SlgPlaySe(0x14);
      EventAddTrust(3,1);
      g_eventStep = 7;
    }
    return;
  case 7:
    if (EventMessages(D_0054F270) == 1) g_eventStep = 8;
    return;
  case 8:
    g_map10TeamB[g_map10TeamBCount++] = 3;
    SlgEventDone();
    return;
  case 9:
    if (EventMessages(D_0054F27C) == 1) {
      g_map10TeamA[g_map10TeamACount++] = 3;
      SlgEventDone();
    }
    return;
  case 10:
    return;
  case 11:
    if (EventMessages(D_0054F288) == 1) SlgEventDone();
    return;
  }
}

void Map10Event134(void)
{
  switch(g_eventStep) {
  case 0:
    g_map10Asked[4] = 1;
    SlgSetEventFlag(0x1a8);
    g_eventStep = 1;
    return;
  case 1:
    if (EventMessage(0x9b,0x273d) == 1) g_eventStep = 2;
    return;
  case 2:
    if (EventLips(0x4e24,0x78) == 1) {
      if (D_00AF2584 == 1) g_eventStep = 3;
      else g_eventStep = D_00AF2584 != 2 ? 9 : 6;
    }
    return;
  case 3:
    if (EventMessage(0xc,0x273e) == 1) {
      SlgPlaySe(0x14);
      EventAddTrust(4,2);
      g_eventStep = 4;
    }
    return;
  case 4:
    if (EventMessages(D_0054F294) == 1) g_eventStep = 5;
    return;
  case 5:
    g_map10TeamA[g_map10TeamACount++] = 4;
    SlgEventDone();
    return;
  case 6:
    if (EventMessage(0xb,0x2741) == 1) {
      SlgPlaySe(0x14);
      EventAddTrust(4,1);
      g_eventStep = 7;
    }
    return;
  case 7:
    if (EventMessages(D_0054F29C) == 1) g_eventStep = 8;
    return;
  case 8:
    g_map10TeamB[g_map10TeamBCount++] = 4;
    SlgEventDone();
    return;
  case 9:
    if (EventMessages(D_0054F2AC) == 1) {
      g_map10TeamA[g_map10TeamACount++] = 4;
      SlgEventDone();
    }
    return;
  case 10:
    return;
  case 11:
    if (EventMessages(D_0054F2B8) == 1) SlgEventDone();
    return;
  }
}

void Map10Event135(void)
{
  switch(g_eventStep) {
  case 0:
    g_map10Asked[5] = 1;
    SlgSetEventFlag(0x1a9);
    g_eventStep = 1;
    return;
  case 1:
    if (EventMessage(0xd1,0x2726) == 1) g_eventStep = 2;
    return;
  case 2:
    if (EventLips(0x4e22,0x78) == 1) {
      if (D_00AF2584 == 1) g_eventStep = 3;
      else g_eventStep = D_00AF2584 != 2 ? 9 : 6;
    }
    return;
  case 3:
    if (EventMessage(0xc,0x2727) == 1) {
      SlgPlaySe(0x14);
      EventAddTrust(5,2);
      g_eventStep = 4;
    }
    return;
  case 4:
    if (EventMessages(D_0054F2C4) == 1) g_eventStep = 5;
    return;
  case 5:
    g_map10TeamA[g_map10TeamACount++] = 5;
    SlgEventDone();
    return;
  case 6:
    if (EventMessage(0xb,0x272a) == 1) {
      SlgPlaySe(0x14);
      EventAddTrust(5,1);
      g_eventStep = 7;
    }
    return;
  case 7:
    if (EventMessages(D_0054F2D0) == 1) g_eventStep = 8;
    return;
  case 8:
    g_map10TeamB[g_map10TeamBCount++] = 5;
    SlgEventDone();
    return;
  case 9:
    if (EventMessages(D_0054F2DC) == 1) {
      g_map10TeamA[g_map10TeamACount++] = 5;
      SlgEventDone();
    }
    return;
  case 10:
    return;
  case 11:
    if (EventMessages(D_0054F2E8) == 1) SlgEventDone();
    return;
  }
}

void Map10Event136(void)
{
  switch(g_eventStep) {
  case 0:
    g_map10Asked[6] = 1;
    SlgSetEventFlag(0x1aa);
    g_eventStep = 1;
    return;
  case 1:
    if (EventMessage(0x89,0x274b) == 1) g_eventStep = 2;
    return;
  case 2:
    if (EventLips(0x4e25,0x78) == 1) {
      if (D_00AF2584 == 1) g_eventStep = 3;
      else g_eventStep = D_00AF2584 != 2 ? 9 : 6;
    }
    return;
  case 3:
    if (EventMessage(0xc,0x274c) == 1) {
      SlgPlaySe(0x14);
      EventAddTrust(6,2);
      g_eventStep = 4;
    }
    return;
  case 4:
    if (EventMessages(D_0054F2F4) == 1) g_eventStep = 5;
    return;
  case 5:
    g_map10TeamA[g_map10TeamACount++] = 6;
    SlgEventDone();
    return;
  case 6:
    if (EventMessages(D_0054F2FC) == 1) {
      SlgPlaySe(0x14);
      EventAddTrust(6,1);
      g_eventStep = 7;
    }
    return;
  case 7:
    if (EventMessages(D_0054F308) == 1) g_eventStep = 8;
    return;
  case 8:
    g_map10TeamB[g_map10TeamBCount++] = 6;
    SlgEventDone();
    return;
  case 9:
    if (EventMessages(D_0054F314) == 1) {
      g_map10TeamA[g_map10TeamACount++] = 6;
      SlgEventDone();
    }
    return;
  case 10:
    return;
  case 11:
    if (EventMessages(D_0054F31C) == 1) SlgEventDone();
    return;
  }
}

/* The end of the asking: those not asked join the team that isn't full; team B's three show as the event units
   0x57 + character and each says a line; then Ogami and team A walk off (two cells right and up), the game's
   variables of the characters (D_0054F1E4: those map 11 reads) say who went (1: team A, 0: team B), and the stage
   changes to 10. */
void Map10Event140(void)
{
    short n;
    int k;
    short* q;
    switch (g_eventStep) {
    case 0:
        func_004CE9F0(0x4f100);
        if (g_map10TeamACount == 3) {
            for (n = 1; n <= 6; n++)
                if (g_map10Asked[n] == 0) g_map10TeamB[g_map10TeamBCount++] = n;
        } else {
            for (n = 1; n <= 6; n++)
                if (g_map10Asked[n] == 0) g_map10TeamA[g_map10TeamACount++] = n;
        }
        g_eventStep = 1;
    case 1:
        if (EventLoadBin("EVS10120.BIN", 0x60c0000) == 1) g_eventStep = 2;
        return;
    case 2:
        if (EventMessages(D_0054F344) == 1) g_eventStep = 3;
        return;
    case 3: {
        short face = D_0054F328[g_map10Order[1]].face;
        if (EventMessage(face, 3088) == 1) g_eventStep = 4;
        return; }
    case 4:
        q = g_map10TeamB;
        for (k = 3; k != 0; k--) {
            ClearEventActorFlags(*q, 0x80);
            EventAddActors(*q + 0x57);
            g_map10Actor = FindEventActor(*q + 0x57);
            int index = g_map10Actor->index;
            g_slgState.actors[index].anime->flip = 16;
            SlgRestartActorAnime(&g_slgState.actors[index], 4);
            q++;
        }
        g_eventStep = 5;
    case 5:
        if (EventWait(30) == 1) {
            SlgPlaySe(0x82);
            EventResumeActors(g_map10TeamB[0] + 0x57);
            g_eventStep = 6;
        }
        return;
    case 6:
        if (EventWait(30) == 1) g_eventStep = 7;
        return;
    case 7: {
        int i = g_map10TeamB[0];
        const EventLine* line = &D_0054F350[i];
        if (EventMessage(line->face, line->message) == 1) g_eventStep = 8;
        return; }
    case 8:
        if (EventWait(30) == 1) {
            SlgPlaySe(0x82);
            EventResumeActors(g_map10TeamB[1] + 0x57);
            g_eventStep = 9;
        }
        return;
    case 9:
        if (EventWait(30) == 1) g_eventStep = 10;
        return;
    case 10: {
        int i = g_map10TeamB[1];
        const EventLine* line = &D_0054F350[i];
        if (EventMessage(line->face, line->message) == 1) g_eventStep = 11;
        return; }
    case 11:
        if (EventWait(30) == 1) {
            SlgPlaySe(0x82);
            EventResumeActors(g_map10TeamB[2] + 0x57);
            g_eventStep = 12;
        }
        return;
    case 12:
        if (EventWait(30) == 1) g_eventStep = 13;
        return;
    case 13: {
        int i = g_map10TeamB[2];
        const EventLine* line = &D_0054F350[i];
        if (EventMessage(line->face, line->message) == 1) {
            g_map10WalkA2 = 0;
            g_map10WalkA1 = 0;
            g_map10WalkA0 = 0;
            g_map10WalkOgami = 0;
            g_eventStep = 14;
        }
        return; }
    case 14:
        n = 0;
        if (g_map10WalkOgami == 0) { n++; g_map10WalkOgami = NewEventWalk(); }
        if (g_map10WalkA0 == 0) { n++; g_map10WalkA0 = NewEventWalk(); }
        if (g_map10WalkA1 == 0) { n++; g_map10WalkA1 = NewEventWalk(); }
        if (g_map10WalkA2 == 0) { n++; g_map10WalkA2 = NewEventWalk(); }
        if (n == 0) {
            g_map10Actor = FindUnitActor(0, 0);
            D_00B0E786 = (short)(g_map10Actor->x >> 16);
            D_00B0E76C = (short)(g_map10Actor->y >> 16);
            g_map10Actor = FindUnitActor(0, g_map10TeamA[0]);
            D_00B0E73A = (short)(g_map10Actor->x >> 16);
            D_00B0E74A = (short)(g_map10Actor->y >> 16);
            g_map10Actor = FindUnitActor(0, g_map10TeamA[1]);
            D_00B0E740 = (short)(g_map10Actor->x >> 16);
            D_00B0E748 = (short)(g_map10Actor->y >> 16);
            g_map10Actor = FindUnitActor(0, g_map10TeamA[2]);
            D_00B0E738 = (short)(g_map10Actor->x >> 16);
            D_00B0E788 = (short)(g_map10Actor->y >> 16);
            D_00B0E786 += 0xc0;
            D_00B0E76C += -0x60;
            D_00B0E73A += 0xc0;
            D_00B0E74A += -0x60;
            D_00B0E740 += 0xc0;
            D_00B0E748 += -0x60;
            D_00B0E738 += 0xc0;
            D_00B0E788 += -0x60;
            g_eventStep = 15;
        }
        return;
    case 15:
        EventWalkUnit(g_map10WalkOgami, 0, 0, D_00B0E786, D_00B0E76C, 1);
        EventWalkUnit(g_map10WalkA0, 0, g_map10TeamA[0], D_00B0E73A, D_00B0E74A, 1);
        EventWalkUnit(g_map10WalkA1, 0, g_map10TeamA[1], D_00B0E740, D_00B0E748, 1);
        EventWalkUnit(g_map10WalkA2, 0, g_map10TeamA[2], D_00B0E738, D_00B0E788, 1);
        if (EventFadeOutToBlack() == 1) g_eventStep = 16;
        return;
    case 16:
        DeleteEventWalk(g_map10WalkOgami);
        DeleteEventWalk(g_map10WalkA0);
        DeleteEventWalk(g_map10WalkA1);
        DeleteEventWalk(g_map10WalkA2);
        q = g_map10TeamA;
        for (k = 3; k != 0; k--) { SlgSetMacroVar(D_0054F1E4[*q], 1); q++; }
        q = g_map10TeamB;
        for (k = 3; k != 0; k--) { SlgSetMacroVar(D_0054F1E4[*q], 0); q++; }
        SlgChangeStage(10);
        SlgEventDone();
        return;
    }
}

/* Map 10's scene: hands its events to the SLG's event check (SlgStartEvents) and its units' procs to SetEventActorProcs;
   EventPlayMusic first (with an id of the map's: unclear); then its fix sprites, and the task that starts the asking. */
void StartMap10Events(void)
{
    void EventPlayMusic(int);
    void SlgStartEvents(const EventEntry* events);
    void SetEventActorProcs(void (**procs)());
    void EventDelayCall(void (*proc)());
    void Map10AddFixSprites();
    int SlgStartTask(...);
    extern int g_slgTaskOwner;
    void Map10LipsExeflagCntrl(SlgTask* task);
    EventPlayMusic(6);
    SlgStartEvents(g_map10Events);
    SetEventActorProcs(g_map10UnitProcs);
    EventDelayCall(&Map10AddFixSprites);
    SlgStartTask(g_slgTaskOwner, &Map10LipsExeflagCntrl, "Slg::Map10::lips_exeflag_cntrl");
}

/* "Slg::Map10::lips_exeflag_cntrl": while flag 130 is set (and D_00AEAD38 isn't 1: unclear), sets the flag
   (410 + character) of the first character who may be asked next (Map10CanAsk), which plays its event; it ends
   once flag 420 (a team is full) is set. */
void Map10LipsExeflagCntrl(SlgTask* task)
{
    extern int D_00AEAD38;
    int SlgGetEventFlag(int flag);
    int Map10CanAsk(int character);
    void SlgEndTask(SlgTask* task);
    int i;
    int r;
    if (D_00AEAD38 != 1 && (r = SlgGetEventFlag(130)) == 1) {
        for (i = r; i <= 6; i++) {
            if (Map10CanAsk(i) == 1) {
                SlgSetEventFlag(i + 410);
                return;
            }
        }
    }
    if (SlgGetEventFlag(420) != 0) {
        SlgEndTask(task);
    }
}

/* 1 if the character may be asked now: not asked yet, and all those before it in g_map10Order asked. A full team
   sets flag 420 instead. */
int Map10CanAsk(int character)
{
    int i;
    if (g_map10TeamACount == 3) {
        SlgSetEventFlag(420);
        return 0;
    }
    if (g_map10TeamBCount == 3) {
        SlgSetEventFlag(420);
        return 0;
    }
    if (g_map10Asked[character] != 0)
        return 0;
    i = g_map10Rank[character];
    if (i != 1) {
        for (i--; i >= 1; i--) {
            if (g_map10Asked[g_map10Order[i]] == 0)
                return 0;
        }
    }
    return 1;
}

/* (EventDelayCall's: the fix sprites of D_0054F3A8 put up) */
void Map10AddFixSprites(void)
{
    void AddFixSprites(const FixSpriteEntry* list);
    AddFixSprites((FixSpriteEntry*)D_0054F3A8);
}
