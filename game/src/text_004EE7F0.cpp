/* 13 functions from 0x004EE7F0 to 0x004EF500: map 21's battle scene (SAKURA2/MAP/MAP21; its scenes EVS21nnn) (g_map21Events; StartMap21Events starts
   them), its script functions first. One original object: its data is its C's. */
#include "common.h"
#include "scene.h"
#include "event.h"
#include "slg.h"

void EventUnitPlaceAndPlayOnceProc();
void func_00519130();
void func_005191A0();
void func_00519210();
void Map21Event105(void);
void Map21Event106(void);
void Map21Event107(void);
void Map21Event110();
void Map21Event115();
void Map21Event125();
void Map21Event127();
void Map21Event128(void);
void Map21Event130(void);
void Map21Event135();
void Map21Event136();
extern char D_0054B27C[];   /* a condition of text_004E1350 */

EventLine D_0054CEE0[3] = {
    {11, 10005}, {148, 10010}, {-1, 0},
};
EventLine D_0054CEEC[3] = {
    {11, 10015}, {29, 10020}, {-1, 0},
};
EventLine D_0054CEF8[3] = {
    {11, 10005}, {148, 10010}, {-1, 0},
};
EventLine D_0054CF04[3] = {
    {11, 10015}, {29, 10020}, {-1, 0},
};
EventLine D_0054CF10[3] = {
    {29, 10030}, {148, 10035}, {-1, 0},
};
EventLine D_0054CF1C[3] = {
    {11, 10040}, {148, 10045}, {-1, 0},
};
EventLine D_0054CF28[10] = {
    {239, 10050}, {15, 10055}, {239, 10060}, {239, 10065}, {239, 10070}, {239, 10075}, {14, 10080},
    {239, 10095}, {240, 10100}, {-1, 0},
};
EventLine D_0054CF50[3] = {
    {11, 10105}, {29, 10110}, {-1, 0},
};
EventLine D_0054CF5C[4] = {
    {29, 10120}, {29, 10125}, {153, 10130}, {-1, 0},
};
short D_0054CF6C[14] = {
    11, 10150, 11, 10155, 149, 10160, -1, 0, 12, 10185, 147, 10190, -1, 0,
};
EventLine D_0054CF88[6] = {
    {13, 10200}, {150, 10205}, {11, 10210}, {149, 10215}, {149, 10220}, {-1, 0},
};
EventLine D_0054CFA0[3] = {
    {12, 10235}, {150, 10240}, {-1, 0},
};
EventLine D_0054CFAC[6] = {
    {12, 10255}, {30, 10260}, {30, 10265}, {149, 10270}, {11, 10275}, {-1, 0},
};
void (*g_map21UnitProcs[17])() = {
    (void (*)())EventUnitPlaceAndPlayOnceProc,
    (void (*)())EventUnitPlaceAndPlayOnceProc,
    (void (*)())EventUnitPlaceAndPlayOnceProc,
    (void (*)())EventUnitPlaceAndPlayOnceProc,
    (void (*)())EventUnitPlaceAndPlayOnceProc,
    (void (*)())EventUnitPlaceAndPlayOnceProc,
    (void (*)())EventUnitPlaceAndPlayOnceProc,
    (void (*)())EventUnitPlaceAndPlayOnceProc,
    (void (*)())EventUnitPlaceAndPlayOnceProc,
    (void (*)())EventUnitPlaceAndPlayOnceProc,
    (void (*)())func_00519210,
    (void (*)())func_00519210,
    (void (*)())func_00519130,
    (void (*)())func_005191A0,
    (void (*)())func_005191A0,
    (void (*)())func_005191A0,
    (void (*)())func_005191A0,
};
/* (the conditions are char arrays: see text_004E1350) */
char D_0054D008[] = "PP(IIR);";
char D_0054D014[] = "(F(106)|F(105))&R(25);";
char D_0054D02C[] = "(\t\t\t\t   ((UAJ(GPL,UOG,GPL,UIR)=0)&(UAJ(GPL,USA,GPL,UIR)=2))|\t\t\t\t   ((UAJ(GPL,UOG,GPL,UIR)=1)&(UAJ(GPL,USA,GPL,UIR)=3))|\t\t\t\t   ((UAJ(GPL,UOG,GPL,UIR)=2)&(UAJ(GPL,USA,GPL,UIR)=0))|\t\t\t\t   ((UAJ(GPL,UOG,GPL,UIR)=3)&(UAJ(GPL,USA,GPL,UIR)=1))\t\t\t\t\t\t\t  );";
char D_0054D124[] = "F(127);";
char D_0054D12C[] = "PP(IOG)&(UAJ(GPL,USA,GPL,UIR)=4);";
char D_0054D150[] = "F(125);";
char D_0054D158[] = "F(110)&F(115);";
char D_0054D168[] = "PP(IOG)&(UAJ(GPL,UOG,GPL,UIR) != 4);";
char D_0054D190[] = "PP(ISA)&(UAJ(GPL,USA,GPL,UIR) != 4);";
char D_0054D1B8[] = "FAD(80) = 0;";
char D_0054D1C8[] = "FAD(80) != 0;";
const EventEntry g_map21Events[12] = {
    {21105, 0x8000, "", D_0054D1C8, {105, 0}, "", {105, 0}, {0, 0}, Map21Event105},
    {21106, 0x8000, "", D_0054D1B8, {106, 0}, "", {106, 0}, {0, 0}, Map21Event106},
    {21110, 0x4, "", D_0054D190, {125, 0}, "", {110, 0}, {0, 0}, Map21Event110},
    {21115, 0x4, "", D_0054D168, {125, 0}, "", {115, 0}, {0, 0}, Map21Event115},
    {21125, 0x8000, D_0054D158, "", {0, 0}, D_0054D150, {125, 0}, {0, 0}, Map21Event125},
    {21127, 0x4, D_0054D150, D_0054D12C, {127, 0}, "", {127, 0}, {0, 0}, Map21Event127},
    {21128, 0x4, D_0054D124, D_0054D190, {0, 0}, "", {0, 0}, {0, 0}, Map21Event128},
    {21130, 0x4, D_0054D150, D_0054D02C, {0, 0}, "", {0, 0}, {0, 0}, Map21Event130},
    {21135, 0x2, "", D_0054B27C, {125, 0}, "", {0, 0}, {0, 0}, Map21Event135},
    {21136, 0x2, D_0054D150, D_0054B27C, {0, 0}, "", {0, 0}, {0, 0}, Map21Event136},
    {21107, 0x8, D_0054D014, D_0054D008, {0, 0}, "", {107, 0}, {0, 0}, Map21Event107},
    {0, 0, 0, 0, {0, 0}, 0, {0, 0}, {0, 0}, 0},
};

int g_map21Facing = 0;
int D_00B0DCC4 = 0;   /* (nothing refers to it by its address) */
int g_map21BuildingCount = 0;
int D_00B0DCCC = 0;   /* (nothing refers to it by its address) */
int g_map21Foreground = 0;
int g_map21AuraFrames = 0;
int g_map21BuildingStart = 0;
int D_00B0DCDC = 0;   /* (nothing refers to it by its address) */
int g_map21TrustGiven = 0;
int g_map21AuraStart = 0;
int g_map21BuildingFrames = 0;
int g_map21AuraCount = 0;
int g_map21Background = 0;
int D_00B0DCF4[3] = {0};   /* (nothing refers to it by its address) */


/* The commands the events use that event.h doesn't declare (or declares otherwise: the events use the results of
   AddFixSprite, and pass func_004CE9F0 and EventLoadPcm arguments), as the events call them. */
extern short g_slgOrderCount;
extern int D_00AF2584;   /* the choice EventLips gave: 1, 2 or another */
int func_004CE9F0(int);
int AddFixSprite(int type, int sprites, int x, int y);
int RemoveFixTask(int task);
int EventPlaceUnits(int);
int EventLoadPcm(const char* name);
int EventFadeInFromBlack();
int EventFadeOutToBlack();
int func_004CF320();
int EventLips(int message, int frames);
int EventPlaySound(int);
int SetEventActorStart(int type, int x, int y);
int SlgFacingBetween(int side, int unit, int side2, int unit2);   /* "UAJ": the facing from one unit to the other (4: not side by side) */
int SlgGetMacroVar(int);
void EventTurnUnit(char unit, char facing);   /* turns a Flower Division unit */
void EventAddTrust(short unit, char delta);
int EventPlayMovieInWindow(int, int);
int GetGameTime();
int SlgPlaySe(int);
int SlgSeCommand(int, int);
int SlgChangeStage(int);
void SlgEventDone();
int EventMessages(short* list);   /* (its lists are kept as shorts, face and message pairs: an overload of event.h's, one address) */
int Map21TurnToward(int facing, int toward);

/* EVS21105.BIN: (AURA.PCM) five units 0x50-0x54 appear one by one, 8 frames apart, then the background changes. */
void Map21Event105(void)
{
  int t, i;
  switch (g_eventStep) {
  case 0:
    func_004CE9F0(0x4f100);
    g_eventStep = 1;
    break;
  case 1:
    if (EventLoadBin("EVS21105.BIN", 0x60d0000) == 1) {
      g_map21Background = AddFixSprite(0, 0x5d, 0xff000000, 0);
      g_map21Foreground = AddFixSprite(0, 0x60, 0xff100000, 0x1e00000);
      EventAddActors(0x5a);
      EventPlaceUnits(0);
      EventPlaceUnits(1);
      EventPlaceUnits(4);
      g_slgState.orderPlace = g_slgOrderCount;
      EventLoadPcm("AURA.PCM");
      g_eventStep = 2;
    }
    break;
  case 2:
    if (EventFadeInFromBlack() == 1) g_eventStep = 3;
    break;
  case 3:
    if (EventMessages(D_0054CEE0) == 1) {
      g_map21AuraCount = 0;
      g_map21AuraFrames = 0;
      g_eventStep = 4;
    }
    break;
  case 4:
    if (EventLoadPcm("AURA.PCM") == 1) {
      EventPlaySound(0x132);
      EventAddActors(0x5c);
      g_eventStep = 5;
    }
    break;
  case 5:
    if (EventWait(0xb4) == 1) {
      EventRemoveActors(0x5c);
      g_eventStep = 6;
      g_map21AuraStart = GetGameTime();
    }
    break;
  case 6:
    /* the frames since case 5 (both branches the same: the game's code) */
    t = (GetGameTime() >= g_map21AuraStart ? GetGameTime() - g_map21AuraStart : GetGameTime() - g_map21AuraStart) * 60 / 1000;
    if (g_map21AuraFrames < t / 8) {
      g_map21AuraFrames = t / 8;
      SlgPlaySe(0x87);
      EventAddActors(g_map21AuraCount + 0x50);
      if (++g_map21AuraCount >= 5) g_eventStep = 7;
    }
    break;
  case 7:
    RemoveFixTask(g_map21Foreground);
    g_map21Foreground = AddFixSprite(0, 0x5e, 0xff100000, 0x1e00000);
    EventRemoveActors(0x5a);
    EventAddActors(0x5b);
    g_eventStep = 8;
    break;
  case 8:
    if (EventMessages(D_0054CEEC) == 1) g_eventStep = 9;
    break;
  case 9:
    for (i = 5; i > 0; i--) EventRemoveActors(i + 0x4f);
    SlgEventDone();
    break;
  }
}

/* func_004EEA60 was a jump table of the function before it, not a function */

/* The same scene the other way (EVS21105.BIN again): units 0, 1 and 4 placed and turned, then (AURA.PCM,
   BUILDING.PCM) the units 0x55-0x59 appear and the background changes back. */
void Map21Event106(void)
{
  int t, i;
  switch (g_eventStep) {
  case 0:
    func_004CE9F0(0x4f100);
    g_eventStep = 1;
    break;
  case 1:
    if (EventLoadBin("EVS21105.BIN", 0x60d0000) == 1) {
      g_map21Background = AddFixSprite(0, 0x5f, 0xff000000, 0);
      g_map21Foreground = AddFixSprite(0, 0x5e, 0xff100000, 0x1e00000);
      EventAddActors(0x5b);
      SetEventActorStart(0, 0x208, 0x198);
      EventPlaceUnits(0);
      FindUnitActor(0, 0)->facing = FACING_UP_LEFT;
      SetEventActorStart(1, 0x250, 0x1a8);
      EventPlaceUnits(1);
      FindUnitActor(0, 1)->facing = FACING_UP_LEFT;
      SetEventActorStart(4, 0x1b0, 0x130);
      EventPlaceUnits(4);
      FindUnitActor(0, 4)->facing = FACING_DOWN_RIGHT;
      SetEventActorStart(0x5c, 0x1b0, 0x130);
      g_slgState.orderPlace = g_slgOrderCount;
      g_slgState.scrollX = 0x14;
      g_slgState.scrollY = 0x62;
      EventLoadPcm("AURA.PCM");
      g_eventStep = 2;
    }
    break;
  case 2:
    if (EventFadeInFromBlack() == 1) g_eventStep = 3;
    break;
  case 3:
    if (EventMessages(D_0054CEF8) == 1) {
      g_map21BuildingCount = 0;
      g_map21BuildingFrames = 0;
      g_eventStep = 4;
    }
    break;
  case 4:
    if (EventLoadPcm("AURA.PCM") == 1) {
      EventPlaySound(0x132);
      EventAddActors(0x5c);
      g_eventStep = 5;
    }
    break;
  case 5:
    if (EventWait(0xb4) == 1) {
      EventRemoveActors(0x5c);
      EventLoadPcm("BUILDING.PCM");
      g_eventStep = 6;
      g_map21BuildingStart = GetGameTime();
    }
    break;
  case 6:
    t = (GetGameTime() >= g_map21BuildingStart ? GetGameTime() - g_map21BuildingStart : GetGameTime() - g_map21BuildingStart) * 60 / 1000;
    if (g_map21BuildingFrames < t / 8) {
      g_map21BuildingFrames = t / 8;
      SlgPlaySe(0x87);
      EventAddActors(g_map21BuildingCount + 0x55);
      if (++g_map21BuildingCount >= 5) g_eventStep = 7;
    }
    break;
  case 7:
    if (EventLoadPcm("BUILDING.PCM") == 1) {
      EventPlaySound(0x133);
      RemoveFixTask(g_map21Background);
      g_map21Background = AddFixSprite(0, 0x5d, 0xff000000, 0);
      g_eventStep = 8;
    }
    break;
  case 8:
    if (EventMessages(D_0054CF04) == 1) g_eventStep = 9;
    break;
  case 9:
    for (i = 5; i > 0; i--) EventRemoveActors(i + 0x54);
    SlgEventDone();
    break;
  }
}

void Map21Event107(void)
{
    if (EventMessage(0x94, 0x2729) == 1) SlgEventDone();
}

void Map21Event110()
{
    if (EventMessages(D_0054CF10) != 1) return;
    SlgEventDone();
}

void Map21Event115()
{
    if (EventMessages(D_0054CF1C) != 1) return;
    SlgEventDone();
}

void Map21Event125()
{
    if (EventMessages(D_0054CF28) != 1) return;
    SlgEventDone();
}

void Map21Event127()
{
    if (EventMessages(D_0054CF50) != 1) return;
    SlgEventDone();
}

void Map21Event128(void)
{
    if (EventMessage(0x1d, 0x2783) == 1) SlgEventDone();
}

/* func_004EF3B0 was a jump table of the function before it, not a function */

/* Units 1, 4 and 0 turn, one step every 4 frames, to face unit 4, 0 and 4 (Map21TurnToward), then the lines, a choice
   (EventLips: D_00AF2584 1, 2 or else) and its lines; one way changes the stage to 26. */
void Map21Event130(void)
{
  switch (g_eventStep) {
  case 0: g_eventStep = 1; return;
  case 1: {
    char toward = SlgFacingBetween(0, 1, 0, 4);
    SlgActor* actor = FindUnitActor(0, 1);
    g_map21Facing = Map21TurnToward(actor->facing, toward);
    g_eventStep = 2 + (g_map21Facing == actor->facing);   /* (3 once it faces there) */
    return;
  }
  case 2: if (EventWait(4) == 1) { EventTurnUnit(1, g_map21Facing); g_eventStep = 1; } return;
  case 3: if (EventWait(0x1e) == 1) g_eventStep = 4; return;
  case 4: {
    char toward = SlgFacingBetween(0, 4, 0, 0);
    SlgActor* actor = FindUnitActor(0, 4);
    g_map21Facing = Map21TurnToward(actor->facing, toward);
    g_eventStep = 5 + (g_map21Facing == actor->facing);
    return;
  }
  case 5: if (EventWait(4) == 1) { EventTurnUnit(4, g_map21Facing); g_eventStep = 4; } return;
  case 6: if (EventWait(0x1e) == 1) g_eventStep = 7; return;
  case 7: {
    char toward = SlgFacingBetween(0, 0, 0, 4);
    SlgActor* actor = FindUnitActor(0, 0);
    g_map21Facing = Map21TurnToward(actor->facing, toward);
    g_eventStep = 8 + (g_map21Facing == actor->facing);
    return;
  }
  case 8: if (EventWait(4) == 1) { EventTurnUnit(0, g_map21Facing); g_eventStep = 7; } return;
  case 9: if (EventMessages(D_0054CF5C) == 1) g_eventStep = 10; return;
  case 10: if (func_004CF320() == 1) g_eventStep = 11; return;
  case 11:
    if (EventLips(0x2797, 0xb4) == 1) {
      if (D_00AF2584 == 1) g_eventStep = 12;
      else g_eventStep = D_00AF2584 == 2 ? 22 : 30;
    }
    return;
  case 12:
    if (EventMessages(D_0054CF6C) == 1) {
      short v = SlgGetMacroVar(0x50);
      g_eventStep = v ? 13 : 14;
    }
    return;
  case 13: if (EventMessage(0xb, 0x27b5) == 1) g_eventStep = 15; return;
  case 14: if (EventMessage(0xb, 0x27ba) == 1) g_eventStep = 15; return;
  case 15: if (EventMessage(0x96, 0x27c4) == 1) { EventAddTrust(4, 6); SlgPlaySe(0x14); g_eventStep = 16; } return;
  case 16: if (EventMessage(0xc, 0x27c9) == 1) g_eventStep = 17; return;
  case 17: if (EventMessage(0x93, 0x27ce) == 1) { EventAddTrust(4, 0x22); SlgPlaySe(0x14); EventFadeOutMusic(); g_eventStep = 19; } return;
  case 18: return;
  case 19: if (EventMessage(0xc, 0x27d3) == 1) g_eventStep = 20; return;
  case 20: if (EventFadeOutToBlack() == 1) { SlgSeCommand(0xb, 2); g_eventStep = 21; } return;
  case 21: if (EventPlayMovieInWindow(0, 0xe) == 1) { SlgChangeStage(0x1a); SlgEventDone(); g_eventStep = 31; } return;
  case 22: if (EventMessages(D_0054CF88) == 1) g_eventStep = 23; return;
  case 23:
    if (EventLips(0x27f1, 0xb4) == 1) {
      if (D_00AF2584 == 1) g_eventStep = 24;
      else g_eventStep = D_00AF2584 == 2 ? 27 : 30;
    }
    return;
  case 24: if (EventMessages(D_0054CFA0) == 1) g_eventStep = 25; return;
  case 25:
    if (EventMessage(0x94, 0x2805) == 1) {
      if (g_map21TrustGiven == 0) { g_map21TrustGiven = 1; EventAddTrust(4, -5); SlgPlaySe(0x15); }
      g_eventStep = 26;
    }
    return;
  case 26: if (EventMessage(0xf, 0x280a) == 1) g_eventStep = 31; return;
  case 27: if (EventMessages(D_0054CFAC) == 1) g_eventStep = 28; return;
  case 28: if (EventMessage(0x93, 0x2828) == 1) { EventAddTrust(4, 0x28); SlgPlaySe(0x14); EventFadeOutMusic(); g_eventStep = 29; } return;
  case 29: if (EventMessage(0xc, 0x282d) == 1) g_eventStep = 20; return;
  case 30: if (EventMessage(0x94, 0x2832) == 1) g_eventStep = 31; return;
  case 31: SlgEventDone(); return;
  }
}

void func_004EF3B0(void) {}

/* The facing one step from `facing` toward `toward` (the facings: slg.h), as Map21Event130 turns its units. */
int Map21TurnToward(int facing, int toward)
{
    int next[16] = {0, 1, 1, 3, 0, 1, 2, 2, 1, 1, 2, 3, 0, 0, 2, 3};
    return next[facing * 4 + toward];
}

void Map21Event135()
{
    if (EventMessage(239, 0x2837) == 1) SlgEventDone();
}

void Map21Event136()
{
    if (EventMessage(239, 0x283c) == 1) SlgEventDone();
}

/* Map 21's scene: hands its events to the SLG's event check (SlgStartEvents) and its units' procs to SetEventActorProcs;
   EventPlayMusic first (with an id of the map's: unclear). */
void StartMap21Events(void)
{
    void SlgStartEvents(const EventEntry* events);
    void SetEventActorProcs(void (**procs)());
    EventPlayMusic(0xc);
    SlgStartEvents(g_map21Events);
    SetEventActorProcs(g_map21UnitProcs);
}
