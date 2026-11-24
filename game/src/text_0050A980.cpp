/* 34 functions from 0x0050A980 to 0x0050B390: map 05's battle scene (SAKURA2/MAP/MAP05; its scenes EVS05nnn) (StartMap05Events starts them, Map05AddFixSprites is its callback), its script functions first. One original object: its data is its C's. */
#include "common.h"
#include "scene.h"
#include "slg.h"




int EventMessage(int, int);
void SlgEventDone(void);
extern "C" void PlayUnitOutRemark(int,int,const EventLine*);
extern "C" void PlayActorRemark(int,int,int);
extern "C" void PlayMessageAddTrust(int,int,int);
extern "C" void PlayMostTrustedRemark(int,const EventLine*);

void Map05AddFixSprites(void);

int AddFixSprites(void (*callback)(void));

void Map05Event100(void);
void Map05Event101(int a);
void Map05Event110(void);
void Map05Event111(void);
void Map05Event112(void);
void Map05Event113(void);
void Map05Event114(void);
void Map05Event410(void);
void Map05Event102(void);
void Map05Event103(void);
void Map05Event104(void);
void Map05Event500(int a);
void Map05Event501(int a);
void Map05Event502(int a);
void Map05Event504(int a);
void Map05Event505(int a);
void Map05Event600(int a);
void Map05Event601(int a);
void Map05Event602(int a);
void Map05Event603(int a);
void Map05Event605(int a);
void Map05Event606(int a);
void Map05Event520(int a);
void Map05Event521(int a);
void Map05Event522(int a);
void Map05Event524(int a);
void Map05Event525(int a);
void Map05Event530(int a);
void Map05Event531(int a);
void Map05Event532(int a);
void Map05Event534(int a);
void Map05Event535(int a);
void EventUnitPlaceAndPlayOnceDepthDown();
void func_00518FE0();
void func_005191A0();
extern char D_0054B0E4[], D_0054B0F4[], D_0054B114[], D_0054B124[], D_0054B134[], D_0054B16C[], D_0054B178[], D_0054B190[], D_0054B19C[], D_0054B1A8[], D_0054B1B4[], D_0054B1C0[], D_0054B1D8[], D_0054B1E4[], D_0054B1F0[], D_0054B218[], D_0054B224[], D_0054B23C[], D_0054B248[], D_0054B254[], D_0054B260[], D_0054B27C[], D_0054CDF0[], D_0054CE8C[], D_0054E2AC[], D_0054FBD4[];   /* conditions of earlier scenes */

extern int g_eventStep;
/* D_0055036C is a variable the game has in .data though it starts at 0 (a zero initialiser goes to .bss without the
   pragma, which puts the globals of the object in a .data section of their own: all of them, so they stay in order). */
/* PORT: the `#pragma data_seg(".data")` here (to its `#pragma data_seg()`) is left out: with a current compiler it
   puts all the globals between in one section, in the compiler's order. tools/canon.py puts each where the original
   has it instead, the zero ones too. */
int D_0055036C = 0;   /* (nothing refers to it by its address) */
void (*g_map05UnitProcs[18])() = {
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
    (void (*)())func_005191A0,
    (void (*)())func_005191A0,
    (void (*)())func_005191A0,
    (void (*)())func_005191A0,
    (void (*)())func_005191A0,
    0,
};
int g_map05FixSprites[15] = {   /* its callback's units: kind, id, x and y (shorts) */
    3, 92, 20775537, 5, 94, 42862489, 5, 95,
    7079514, 6, 95, 16582522, 32, 0, 0,
};
/* (the conditions are char arrays: see text_004E1350) */
char D_005503F4[] = "HP(IOG,0)|HGU(GBO,USK,0);";
char D_00550410[] = "HP(IOG,0)|HGU(GBO,USK,0)|NP(IMR());";
char D_00550434[] = "HGU(GBO,USK,0)&KP(IMA);";
char D_0055044C[] = "HGU(GBO,USK,0);";
char D_0055045C[] = "HGU(GBO,USK,30);";
char D_00550470[] = "F(112);";
char D_00550478[] = "F(111);";
char D_00550480[] = "PP(IMA);";
/* PORT: (`#pragma data_seg()` left out, as above) */
const EventLine D_00524FE0[2] = {
    {239, 50000}, {-1, 0},
};
const short D_00524FE8[4] = {
    103, -15535, -1, 0,
};
const EventLine D_00524FF0[2] = {
    {101, 50010}, {-1, 0},
};
const EventLine D_00524FF8[2] = {
    {15, 50011}, {-1, 0},
};
const EventLine D_00525000[2] = {
    {101, 50012}, {-1, 0},
};
const EventLine D_00525008[2] = {
    {101, 50013}, {-1, 0},
};
const EventLine D_00525010[2] = {
    {101, 50014}, {-1, 0},
};
const EventLine D_00525018[2] = {
    {101, 50015}, {-1, 0},
};
const EventLine D_00525020[2] = {
    {277, 60020}, {-1, 0},
};
const EventLine D_00525028[2] = {
    {239, 50002}, {-1, 0},
};
const EventLine D_00525030[4] = {
    {239, 35000}, {105, 35001}, {239, 35002}, {-1, 0},
};
const EventLine D_00525040[2] = {
    {103, 50003}, {-1, 0},
};
const EventLine D_00525048[2] = {
    {102, 439}, {-1, 0},
};
const EventLine D_00525050[2] = {
    {102, 440}, {-1, 0},
};
const EventLine D_00525058[3] = {
    {36, 2029}, {36, 2027}, {31, 2028},
};
const EventLine D_00525064[3] = {
    {81, 2051}, {81, 2049}, {76, 2050},
};
const EventLine D_00525070[3] = {
    {108, 2073}, {108, 2071}, {103, 2072},
};
const EventLine D_0052507C[3] = {
    {144, 2142}, {144, 2140}, {144, 2141},
};
const EventLine D_00525088[3] = {
    {216, 2119}, {216, 2117}, {216, 2118},
};
const EventLine D_00525094[14] = {
    {0, 0}, {0, 0}, {30, 2025}, {30, 2026}, {75, 2047}, {75, 2048}, {102, 2069}, {102, 2070}, {4, 2093},
    {4, 2094}, {210, 2115}, {210, 2116}, {138, 2138}, {138, 2139},
};
const EventLine D_005250CC[5] = {
    {36, 2023}, {30, 2022}, {29, 2019}, {29, 2020}, {29, 2021},
};
const EventLine D_005250E0[5] = {
    {81, 2045}, {75, 2044}, {74, 2041}, {75, 2042}, {74, 2043},
};
const EventLine D_005250F4[5] = {
    {108, 2067}, {102, 2066}, {101, 2063}, {101, 2064}, {101, 2065},
};
const EventLine D_00525108[5] = {
    {144, 2136}, {138, 2135}, {137, 2132}, {137, 2133}, {137, 2134},
};
const EventLine D_0052511C[5] = {
    {216, 2113}, {210, 2112}, {209, 2109}, {209, 2110}, {209, 2111},
};
const EventEntry g_map05Events[33] = {
    {5100, 0x8000, "", "", {100, 0}, "", {100, 0}, {0, 0}, Map05Event100},
    {5101, 0x8, "", D_00550480, {101, 0}, "", {101, 0}, {0, 0}, (void (*)())Map05Event101},
    {5110, 0x8, D_0054E2AC, D_00550480, {110, 0}, "", {110, 0}, {0, 0}, Map05Event110},
    {5111, 0x8, D_0054CE8C, D_00550480, {111, 0}, "", {111, 0}, {0, 0}, Map05Event111},
    {5112, 0x8, D_00550478, D_00550480, {112, 0}, "", {112, 0}, {0, 0}, Map05Event112},
    {5113, 0x8, D_00550470, D_00550480, {113, 0}, "", {113, 0}, {0, 0}, Map05Event113},
    {5114, 0x8, D_0054FBD4, D_00550480, {114, 0}, "", {114, 0}, {0, 0}, Map05Event114},
    {5410, 0x8000, "", D_0055045C, {410, 0}, D_0055044C, {410, 0}, {0, 0}, Map05Event410},
    {5102, 0x2, "", D_0054B27C, {0, 0}, "", {0, 0}, {0, 0}, Map05Event102},
    {5103, 0x8000, "", D_00550434, {103, 0}, "", {103, 0}, {0, 0}, Map05Event103},
    {5104, 0x8000, "", D_0055044C, {104, 0}, "", {104, 0}, {0, 0}, Map05Event104},
    {500, 0x8000, "", D_0054B260, {500, 198}, D_0054B254, {500, 0}, {0, 0}, (void (*)())Map05Event500},
    {501, 0x8000, "", D_0054B248, {501, 198}, D_0054B254, {501, 0}, {0, 0}, (void (*)())Map05Event501},
    {502, 0x8000, "", D_0054B23C, {502, 198}, D_0054B254, {502, 0}, {0, 0}, (void (*)())Map05Event502},
    {504, 0x8000, "", D_0054B224, {504, 198}, D_0054B254, {504, 0}, {0, 0}, (void (*)())Map05Event504},
    {505, 0x8000, "", D_0054B218, {505, 198}, D_0054B254, {505, 0}, {0, 0}, (void (*)())Map05Event505},
    {520, 0x4, "", D_0054B1F0, {198, 0}, D_0055044C, {0, 0}, {0, 0}, (void (*)())Map05Event520},
    {521, 0x4, "", D_0054B1E4, {198, 0}, D_0055044C, {0, 0}, {0, 0}, (void (*)())Map05Event521},
    {522, 0x4, "", D_0054B1D8, {198, 0}, D_0055044C, {0, 0}, {0, 0}, (void (*)())Map05Event522},
    {524, 0x4, "", D_0054B1C0, {198, 0}, D_0055044C, {0, 0}, {0, 0}, (void (*)())Map05Event524},
    {525, 0x4, "", D_0054B1B4, {198, 0}, D_0055044C, {0, 0}, {0, 0}, (void (*)())Map05Event525},
    {530, 0x10, "", D_0054B1A8, {198, 0}, "", {0, 0}, {0, 0}, (void (*)())Map05Event530},
    {531, 0x10, "", D_0054B19C, {198, 0}, "", {0, 0}, {0, 0}, (void (*)())Map05Event531},
    {532, 0x10, "", D_0054B190, {198, 0}, "", {0, 0}, {0, 0}, (void (*)())Map05Event532},
    {534, 0x10, "", D_0054B178, {198, 0}, "", {0, 0}, {0, 0}, (void (*)())Map05Event534},
    {535, 0x10, "", D_0054B16C, {198, 0}, "", {0, 0}, {0, 0}, (void (*)())Map05Event535},
    {600, 0x8, "", D_0054CDF0, {198, 0}, D_00550410, {0, 0}, {0, 0}, (void (*)())Map05Event600},
    {601, 0x8, "", D_0054B134, {198, 0}, D_005503F4, {0, 0}, {0, 0}, (void (*)())Map05Event601},
    {602, 0x8, "", D_0054B124, {198, 0}, D_005503F4, {0, 0}, {0, 0}, (void (*)())Map05Event602},
    {603, 0x8, "", D_0054B114, {198, 0}, D_005503F4, {0, 0}, {0, 0}, (void (*)())Map05Event603},
    {605, 0x8, "", D_0054B0E4, {198, 0}, D_005503F4, {0, 0}, {0, 0}, (void (*)())Map05Event605},
    {606, 0x8, "", D_0054B0F4, {198, 0}, D_005503F4, {0, 0}, {0, 0}, (void (*)())Map05Event606},
    {0, 0, 0, 0, {0, 0}, 0, {0, 0}, {0, 0}, 0},
};

int g_map05Walk = 0;
int D_00B19E94[9] = {0};   /* (nothing refers to it by its address) */


void Map05Event100(void)
{
  extern short g_slgOrderCount; 
  int SlgFadeFromBlack(int), SlgGetTrust(int), NewEventWalk(), SlgIsFadeDone(), EventWalkUnit(int,int,int,int,int,int);
  int EventFocusUnit(int,int), EventScrollTo(int,int,int), EventWait(int), EventMessages(...), DeleteEventWalk(int), SlgSetEventFlag(...);
  void SlgSnapToCellHeight(short*,int,int);
  short pt[4];
  switch (g_eventStep) {
  case 0:
    SlgFadeFromBlack(0x40);
    if (SlgGetTrust(3) < 0x19) SlgSetEventFlag(200);
    g_map05Walk = NewEventWalk();
    g_eventStep = 1;
    break;
  case 1:
    if (SlgIsFadeDone()) g_eventStep = 2;
    break;
  case 2: {
    SlgSnapToCellHeight(pt, 0x2ec, 0x328);
    /* (x and y passed as 32-bit reads at pt[0] and pt[1]: the callee uses their low 16 bits) */
    int n = EventWalkUnit(g_map05Walk, 2, 9, *(int*)&pt[0], *(int*)&pt[1], 1);
    if (EventFocusUnit(2, 9) + n >= 2) g_eventStep = 3;
    break;
  }
  case 3:
    if (EventScrollTo(0x20e0000, 0x11a0000, 0x80000) == 1) g_eventStep = 4;
    break;
  case 4:
    if (EventWait(0x1e) == 1) g_eventStep = 5;
    break;
  case 5:
    if (EventMessages(D_00524FE0) == 1) g_eventStep = 6;
    break;
  case 6:
    DeleteEventWalk(g_map05Walk);
    g_slgState.orderPlace = g_slgOrderCount;
    SlgEventDone();
    break;
  }
}

void Map05Event101(int a){
int PlayWaitMessages(...);

PlayWaitMessages(a,D_00524FE8);
}

void Map05Event110(void)
{
    
  int EventMessages(const EventLine*); void SlgEventDone(void); void EventAddTrust(int,int); void SlgPlaySe(int);
  switch (g_eventStep) {
  case 0:
    g_eventStep = 1;
    return;
  case 1:
    if (EventMessages(D_00524FF0) == 1) { g_eventStep = 2; return; }
    break;
  case 2:
    EventAddTrust(3, 1);
    SlgPlaySe(0x14);
    g_eventStep = 3;
    return;
  case 3:
    if (EventMessages(D_00524FF8) == 1) { g_eventStep = 4; return; }
    break;
  case 4:
    SlgEventDone();
    return;
  }
}

void Map05Event111(void)
{
  int EventMessages(...);
  int EventAddTrust(...);
  int SlgPlaySe(...);
  switch (g_eventStep) {
  case 0:
    g_eventStep = 1;
    break;
  case 1:
    if (EventMessages(D_00525000) == 1) {
      g_eventStep = 2;
      return;
    }
    break;
  case 2:
    EventAddTrust(3,1);
    SlgPlaySe(0x14);
    g_eventStep = 3;
    return;
  case 3:
    SlgEventDone();
    return;
  }
}

void Map05Event112(void)
{
  int EventMessages(...);
  int EventAddTrust(...);
  int SlgPlaySe(...);
  switch (g_eventStep) {
  case 0:
    g_eventStep = 1;
    break;
  case 1:
    if (EventMessages(D_00525008) == 1) {
      g_eventStep = 2;
      return;
    }
    break;
  case 2:
    EventAddTrust(3,1);
    SlgPlaySe(0x14);
    g_eventStep = 3;
    return;
  case 3:
    SlgEventDone();
    return;
  }
}

void Map05Event113(void)
{
  int EventMessages(...);
  int EventAddTrust(...);
  int SlgPlaySe(...);
  switch (g_eventStep) {
  case 0:
    g_eventStep = 1;
    break;
  case 1:
    if (EventMessages(D_00525010) == 1) {
      g_eventStep = 2;
      return;
    }
    break;
  case 2:
    EventAddTrust(3,1);
    SlgPlaySe(0x14);
    g_eventStep = 3;
    return;
  case 3:
    SlgEventDone();
    return;
  }
}

void Map05Event114(void)
{
  int EventMessages(...);
  int EventAddTrust(...);
  int SlgPlaySe(...);
  switch (g_eventStep) {
  case 0:
    g_eventStep = 1;
    break;
  case 1:
    if (EventMessages(D_00525018) == 1) {
      g_eventStep = 2;
      return;
    }
    break;
  case 2:
    EventAddTrust(3,1);
    SlgPlaySe(0x14);
    g_eventStep = 3;
    return;
  case 3:
    SlgEventDone();
    return;
  }
}

void Map05Event410(void)
{
   
  SlgActor *FindEventActor(int); int EventScrollTo(int,int,int); int EventWait(int); int EventMessages(const EventLine*); void SlgEventDone(void);
  void SlgUpdateTrustBonus(SlgActor*); void SlgPlaySe(int);
  SlgActor *e;
  switch (g_eventStep) {
  case 0:
    g_eventStep = 1;
    return;
  case 1:
    e = FindEventActor(0x17);
    if (EventScrollTo(e->x - 0x1400000, e->y - 0xf00000, 0x100000) == 1) { g_eventStep = 2; return; }
    break;
  case 2:
    if (EventMessages(D_00525020) == 1) { g_eventStep = 3; return; }
    break;
  case 3:
    e = FindEventActor(0x17);
    if (e) {
      e->unit.field_08[0] = 5;
      e->unit.field_08[1] = 4;
      e->unit.field_08[2] = 5;
      SlgUpdateTrustBonus(e);
    }
    SlgPlaySe(0x1e);
    g_eventStep = 4;
    return;
  case 4:
    if (EventWait(0x78) == 1) { g_eventStep = 5; return; }
    break;
  case 5:
    SlgEventDone();
    return;
  }
}

void Map05Event102(void)
{

int SlgGetEventFlag(...),EventMessages(...),SlgSetEventFlag(...);
void SlgEventDone();

switch(g_eventStep){
case 0:g_eventStep=(SlgGetEventFlag(0xc8)!=1)+1;return;
case 1:if(EventMessages(D_00525028)==1)g_eventStep=3;return;
case 2:if(EventMessages(D_00525030)==1){SlgSetEventFlag(0xc8);g_eventStep=3;}return;
case 3:SlgEventDone();return;
}
}

void Map05Event103(void)
{
  int SlgIsUnitTypeOut(...), EventMessages(...), EventAddTrust(...), SlgEventDone(...);
  extern int g_slgScrollHold;
  
  switch (g_eventStep) {
  case 0:
    g_eventStep = 1;
    return;
  case 1:
    if (SlgIsUnitTypeOut(0x17) == 1) { g_eventStep = 2; return; }
    break;
  case 2:
    if (EventMessages(D_00525040) == 1) { g_eventStep = 3; return; }
    break;
  case 3:
    EventAddTrust(3, 5);
    g_slgScrollHold = 1;
    SlgEventDone();
    return;
  }
}

void Map05Event104(void){
int EventFadeOutMusic(...),SlgIsUnitTypeOut(...),SlgPlayBgm(...),EventWait(...),EventMessages(...),EventSlideInBg(...),SlgFadeToWhite(...),SlgIsFadeDone(...),SlgEventDone(...),SlgStartGameWin(...);
extern int g_slgScrollHold;
switch(g_eventStep){
case 0: EventFadeOutMusic(); g_eventStep=1; break;
case 1: g_eventStep=2; break;
case 2: if(SlgIsUnitTypeOut(0x17)==1){ SlgPlayBgm(0x12); g_eventStep=3; } break;
case 3: if(EventWait(0x78)==1) g_eventStep=4; break;
case 4: if(EventMessages(D_00525048)==1) g_eventStep=5; break;
case 5: g_eventStep=6; break;
case 6: if(EventSlideInBg(0x67)==1) g_eventStep=7; break;
case 7: if(EventMessages(D_00525050)==1) g_eventStep=0xb; break;
case 10: g_eventStep=0xb; break;
case 8: SlgFadeToWhite(0x80); g_eventStep=9; break;
case 9: if(SlgIsFadeDone()) g_eventStep=10; break;
case 11: g_slgScrollHold=0; SlgEventDone(); SlgStartGameWin(); break;
}
}

void Map05Event500(int a) {  int PlayUnitOutRemark(...); PlayUnitOutRemark(a,1,D_00525058); }
void Map05Event501(int a){PlayUnitOutRemark(a,2,D_00525064);}

void Map05Event502(int a) {  int PlayUnitOutRemark(...); PlayUnitOutRemark(a,3,D_00525070); }

void Map05Event504(int a) {  int PlayUnitOutRemark(...); PlayUnitOutRemark(a,6,D_0052507C); }

void Map05Event505(int a) {  int PlayUnitOutRemark(...); PlayUnitOutRemark(a,5,D_00525088); }
void Map05Event600(int a){void PlayMostTrustedRemark(int,const EventLine*);PlayMostTrustedRemark(a,D_00525094);}

void Map05Event601(int a) {  int PlayUnitRemark(...); PlayUnitRemark(a,1,D_005250CC); }

void Map05Event602(int a){void PlayUnitRemark(int,int,const EventLine*);PlayUnitRemark(a,2,D_005250E0);}

void Map05Event603(int a){void PlayUnitRemark(int,int,const EventLine*);PlayUnitRemark(a,3,D_005250F4);}

void Map05Event605(int a) {  int PlayUnitRemark(...); PlayUnitRemark(a,6,D_00525108); }

void Map05Event606(int a){void PlayUnitRemark(int,int,const EventLine*);PlayUnitRemark(a,5,D_0052511C);}
void Map05Event520(int a){PlayActorRemark(a,0x1e,0xd0a);}

void Map05Event521(int a){PlayActorRemark(a,0x4b,0xd0b);}

void Map05Event522(int a){void PlayActorRemark(int,int,int);PlayActorRemark(a,0x66,0xd0c);}

void Map05Event524(int a){PlayActorRemark(a,0x8a,0x96e);}

void Map05Event525(int a){PlayActorRemark(a,0xd2,0xd0d);}
void Map05Event530(int a){PlayMessageAddTrust(a,0x1e,0x7e8);}

void Map05Event531(int a){PlayMessageAddTrust(a,0x4b,0x7fe);}

void Map05Event532(int a){void PlayMessageAddTrust(int,int,int);PlayMessageAddTrust(a,0x66,0x814);}

void Map05Event534(int a){void PlayMessageAddTrust(int,int,int);PlayMessageAddTrust(a,0x8a,0x859);}

void Map05Event535(int a){void PlayMessageAddTrust(int,int,int);PlayMessageAddTrust(a,0xd2,0x842);}
/* Map 05's scene: hands its events to the SLG's event check (SlgStartEvents) and its units' procs to SetEventActorProcs;
   EventPlayMusic first (with an id of the map's: unclear). */
void StartMap05Events(void)
{
    void EventPlayMusic(int);
    void SlgStartEvents(const EventEntry* events);
    void SetEventActorProcs(void (**procs)());
    void EventDelayCall(void (*proc)());
    EventPlayMusic(0x10);
    SlgStartEvents(g_map05Events);
    SetEventActorProcs(g_map05UnitProcs);
    EventDelayCall(Map05AddFixSprites);
}
void Map05AddFixSprites(void) { AddFixSprites((void (*)(void))(void*)g_map05FixSprites); }
