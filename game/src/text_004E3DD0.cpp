/* 5 functions from 0x004E3DD0 to 0x004E5F90: map 25's battle scene (SAKURA2/MAP/MAP25; its scenes EVS25nnn) (g_map25Events; StartMap25Events starts
   them). One original object: its data is its C's. */
#include "common.h"
#include "scene.h"
#include "event.h"
#include "slg.h"

void Map25Event105(void);
void Map25Event106(void);
void Map25Event110(void);
void Map25Event111(void);
void func_005193A0(SlgActor* actor, SlgPoint* pos);
void func_00519500(SlgActor* actor, SlgPoint* pos);
void func_00519590(SlgActor* actor, SlgPoint* pos);
/* (Map25Event110's and Map25Event111's case 1 loops get the game's registers only with the names numbered as they
   are: a name more or less in front of them, here or in a header, can change them; check after any header changes) */
extern char D_0054B8EC[], D_0054B904[], D_0054B910[];   /* the previous scene's conditions (text_004E27F0) */

/* Where the seven units start, by the character func_00519870 gives (the first index) and the unit (the second):
   five (x, y) pairs, one per battle; map 25 reads pair 3 (map 18's copy, D_0054D5EC, pair 1). The same table is in
   maps 24-26 (map 23's differs a little). */
short D_0054B948[7][7][10] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 596, 348, 192, 296, 192, 320, 192, 348, 548, 144,
    696, 328, 140, 348, 148, 348, 192, 320, 508, 148, 648, 300, 100, 344, 0, 0,
    0, 0, 0, 0, 678, 348, 240, 304, 240, 328, 240, 328, 0, 0, 600, 296,
    148, 324, 192, 348, 148, 348, 556, 168, 676, 288, 192, 324, 140, 372, 0, 0,
    0, 0, 724, 312, 0, 0, 0, 0, 0, 0, 0, 0, 596, 348, 192, 296,
    192, 320, 192, 348, 548, 144, 696, 328, 100, 344, 0, 0, 0, 0, 0, 0,
    648, 300, 140, 348, 148, 348, 192, 320, 508, 148, 678, 348, 240, 304, 240, 328,
    240, 328, 0, 0, 600, 296, 148, 324, 192, 348, 148, 348, 556, 168, 676, 288,
    192, 324, 140, 372, 0, 0, 0, 0, 724, 312, 0, 0, 0, 0, 0, 0,
    0, 0, 596, 348, 192, 296, 192, 320, 192, 348, 548, 144, 696, 328, 140, 348,
    148, 348, 240, 328, 0, 0, 648, 300, 100, 344, 0, 0, 0, 0, 0, 0,
    678, 348, 240, 304, 240, 328, 192, 320, 508, 148, 600, 296, 148, 324, 192, 348,
    148, 348, 556, 168, 676, 288, 192, 324, 140, 372, 0, 0, 0, 0, 724, 312,
    0, 0, 0, 0, 0, 0, 0, 0, 596, 348, 192, 296, 192, 320, 192, 348,
    548, 144, 696, 328, 140, 348, 148, 348, 192, 320, 556, 168, 648, 300, 100, 344,
    0, 0, 0, 0, 0, 0, 678, 348, 240, 304, 240, 328, 240, 328, 0, 0,
    600, 296, 148, 324, 192, 348, 148, 348, 508, 148, 676, 288, 192, 324, 140, 372,
    0, 0, 0, 0, 724, 312, 0, 0, 0, 0, 0, 0, 0, 0, 596, 348,
    192, 296, 192, 320, 192, 348, 548, 144, 696, 328, 140, 348, 140, 372, 0, 0,
    0, 0, 648, 300, 100, 344, 0, 0, 0, 0, 0, 0, 678, 348, 240, 304,
    240, 328, 240, 328, 0, 0, 600, 296, 148, 324, 192, 348, 148, 348, 556, 168,
    676, 288, 192, 324, 148, 348, 192, 320, 508, 148, 724, 312, 0, 0, 0, 0,
    0, 0, 0, 0, 596, 348, 192, 296, 192, 320, 192, 348, 548, 144, 724, 312,
    0, 0, 0, 0, 0, 0, 0, 0, 648, 300, 100, 344, 0, 0, 0, 0,
    0, 0, 678, 348, 240, 304, 240, 328, 240, 328, 0, 0, 600, 296, 148, 324,
    192, 348, 148, 348, 556, 168, 676, 288, 192, 324, 140, 372, 0, 0, 0, 0,
    696, 328, 140, 348, 148, 348, 192, 320, 508, 148,
};
short D_0054BD1C[70] = {
    -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 14, 10002, 113, 3239, 158, 3240,
    32, 3241, -1, 0, 14, 10002, 113, 3239, 158, 3240, 77, 3244, -1, 0, 14, 10002,
    113, 3239, 158, 3240, 32, 3241, -1, 0, 14, 10002, 113, 3239, 158, 3240, 32, 3241,
    -1, 0, 14, 10002, 113, 3239, 158, 3240, -1, 0, 0, 0, 14, 10002, 113, 3239,
    158, 3240, 140, 3243, -1, 0,
};
short D_0054BDA8[4] = {
    18, -25336, -1, 0,
};
short D_0054BDB0[10] = {
    14, 3208, 113, 3239, 158, 3209, 212, 3211, -1, 0,
};
short D_0054BDC4[4] = {
    18, -25336, -1, 0,
};
short D_0054BDCC[4] = {
    304, 10000, -1, 0,
};
short D_0054BDD4[28] = {
    18, -25516, -1, 0, 36, -25506, -1, 0, 81, -25496, -1, 0, 117, -25506, -1, 0,
    162, -25486, -1, 0, 216, -25476, -1, 0, 144, -25466, -1, 0,
};
short D_0054BE0C[4] = {
    18, -25456, -1, 0,
};
short D_0054BE14[12] = {
    112, 10010, 15, 10020, 112, 10030, 113, 10035, 11, -20536, -1, 0,
};
short D_0054BE2C[4] = {
    303, 10040, -1, 0,
};
short D_0054BE34[6] = {
    112, 10050, 112, 10060, -1, 0,
};
int g_map25Event110ShakeMoves[8][2] = {   /* Map25Event110's shake: unit 3's and 0x1E's moves (16.16), g_map25Event110ShakeWaits frames apart */
    0x20000, -0x10000, 0x20000, -0x10000, 0x20000, -0x10000, 0x20000, -0x10000, -0x20000, 0x10000, -0x20000, 0x10000, -0x20000, 0x10000, -0x20000, 0x10000,
};
int g_map25Event110ShakeWaits[8] = {
    16, 16, 16, 32, 16, 16, 16, 32,
};
short D_0054BEA0[4] = {
    304, 10000, -1, 0,
};
short D_0054BEA8[28] = {
    18, -25516, -1, 0, 36, -25506, -1, 0, 81, -25496, -1, 0, 117, -25506, -1, 0,
    162, -25486, -1, 0, 216, -25476, -1, 0, 144, -25466, -1, 0,
};
short D_0054BEE0[4] = {
    18, -25456, -1, 0,
};
short D_0054BEE8[16] = {
    31, 20000, 15, 20010, 32, 20020, 32, 10036, 11, -20516, -1, 0, 303, 10040, -1, 0,
};
short D_0054BF08[6] = {
    36, 3253, 31, 3254, -1, 0,
};
short D_0054BF14[6] = {
    31, 3200, -1, 0, 0, 0,
};
int g_map25Event111ShakeMoves[8][2] = {   /* Map25Event111's, for unit 1 */
    0x20000, -0x10000, 0x20000, -0x10000, 0x20000, -0x10000, 0x20000, -0x10000, -0x20000, 0x10000, -0x20000, 0x10000, -0x20000, 0x10000, -0x20000, 0x10000,
};
int g_map25Event111ShakeWaits[8] = {
    16, 16, 16, 32, 16, 16, 16, 32,
};
void (*g_map25UnitProcs[4])() = {
    (void (*)())func_00519500,
    (void (*)())func_00519500,
    (void (*)())func_00519590,
    (void (*)())func_005193A0,
};
/* (the conditions are char arrays: see text_004E1350) */
char D_0054BF90[] = "FAD(83)=6;";
char D_0054BF9C[] = "FAD(83)!=6;";
const EventEntry g_map25Events[5] = {
    {25105, 0x8000, "", D_0054BF9C, {105, 0}, "", {105, 0}, {0, 0}, Map25Event105},
    {25106, 0x8000, "", D_0054BF90, {106, 0}, "", {106, 0}, {0, 0}, Map25Event106},
    {25110, 0x8000, "", D_0054B910, {110, 0}, "", {110, 0}, {0, 0}, Map25Event110},
    {25111, 0x8000, "", D_0054B904, {111, 0}, "", {111, 0}, {0, 0}, Map25Event111},
    {0, 0, 0, 0, {0, 0}, 0, {0, 0}, {0, 0}, 0},
};

int g_map25Event110HeightFrom = 0;   /* Map25Event110's: the event unit 0x1E's height when it starts coming down */
int g_map25Event110Walking[7] = {0};   /* Map25Event110's: 1 while the unit walks */
short g_map25Event106InPlay[8] = {0};   /* Map25Event106's units in play, -1 last */
int g_map25Event111ShakeWait = 0;   /* Map25Event111's */
SlgActor* g_map25Event111Target = 0;
short g_map25Event111Hit = 0;   /* Map25Event111's, in g_map25Event111InPlay */
EventWalk* g_map25Event110Walks[3] = {0};   /* Map25Event110's walks, by unit (with D_00B02340, unit 3's, D_00B02344, 4's, and D_00B02348) */
EventWalk* D_00B02340 = 0;
EventWalk* D_00B02344 = 0;
EventWalk* D_00B02348[2] = {0};   /* (nothing refers to it by its address) */
EventWalk* D_00B02350 = 0;
short g_map25Event110Hit = 0;   /* Map25Event110's: the unit being attacked (cases 7-11), in g_map25Event110InPlay */
int g_map25Event111HeightFrom = 0;   /* Map25Event111's */
SlgActor* g_map25Event111Units[1] = {0};   /* Map25Event111's units 0-6 (with D_00B02360 ... D_00B0236C, units 1-4, and D_00B02370) */
SlgActor* D_00B02360 = 0;
SlgActor* D_00B02364 = 0;   /* (nothing refers to it by its address) */
SlgActor* D_00B02368 = 0;
SlgActor* D_00B0236C = 0;
SlgActor* D_00B02370[2] = {0};   /* (nothing refers to it by its address) */
SlgActor* g_map25Event105Units[7] = {0};   /* Map25Event105's units 0-6 */
int g_map25Event111Walking[7] = {0};   /* Map25Event111's: 1 while the unit walks */
int g_map25Event110ShakeWait = 0;   /* Map25Event110's: the frames to the shake's next step (g_map25Event110ShakeWaits) */
short g_map25Event110InPlay[2] = {0};   /* Map25Event110's units in play, -1 last (with D_00B023B8: 8 shorts) */
int D_00B023B8[3] = {0};   /* (nothing refers to it by its address) */
SlgActor* g_map25Event110Target = 0;   /* Map25Event110's target (g_map25Event110Attacker the attacker, the event unit 0x1E) */
short g_map25Event111Dests[4][2] = {0};   /* Map25Event111's targets (x, y pixels) by unit (with D_00B023D8, unit 4's, and D_00B023DC) */
short D_00B023D8 = 0;
short D_00B023DA = 0;
int D_00B023DC[2] = {0};   /* (nothing refers to it by its address) */
SlgActor* g_map25Event110Units[3] = {0};   /* Map25Event110's units 0-6 (with D_00B023F0, unit 3, D_00B023F4, 4, and D_00B023F8) */
SlgActor* D_00B023F0 = 0;
SlgActor* D_00B023F4 = 0;
SlgActor* D_00B023F8[2] = {0};   /* (nothing refers to it by its address) */
int D_00B02400 = 0;
EventWalk* g_map25Event111Walks[1] = {0};   /* Map25Event111's walks, by unit (with D_00B02408, unit 1's, D_00B02414, 4's) */
EventWalk* D_00B02408 = 0;
EventWalk* D_00B0240C[2] = {0};   /* (nothing refers to it by its address) */
EventWalk* D_00B02414 = 0;
EventWalk* D_00B02418[2] = {0};   /* (nothing refers to it by its address) */
short g_map25Event111Started = 0;   /* Map25Event111's */
int D_00B02424 = 0;
int D_00B02428 = 0;
short g_map25Event110Delay = 0;   /* Map25Event110's: the frames to the next unit's start (case 16) */
short g_map25Event111Delay = 0;   /* Map25Event111's */
short g_map25Event110Dests[4][2] = {0};   /* Map25Event110's targets by unit (with D_00B02440, unit 4's, and D_00B02444) */
short D_00B02440 = 0;
short D_00B02442 = 0;
int D_00B02444[2] = {0};   /* (nothing refers to it by its address) */
int D_00B0244C = 0;
SlgActor* g_map25Event111Attacker = 0;   /* Map25Event111's attacker (the event unit 0x1E; g_map25Event111Target its target) */
short g_map25Event110Started = 0;   /* Map25Event110's: the units started (case 16) */
int g_map25Event111ShakeStep = 0;   /* Map25Event111's */
int D_00B0245C = 0;
SlgActor* g_map25Event110Attacker = 0;
int D_00B02464 = 0;
int D_00B02468 = 0;
int D_00B0246C = 0;
EventWalk* D_00B02470 = 0;
SlgActor* g_map25Event106Units[7] = {0};   /* Map25Event106's units 0-6 */
short g_map25Event111InPlay[2] = {0};   /* Map25Event111's units in play, -1 last (with D_00B02494: 8 shorts) */
int D_00B02494[3] = {0};   /* (nothing refers to it by its address) */
short g_map25Event105InPlay[8] = {0};   /* Map25Event105's units in play, -1 last */
int g_map25Event110ShakeStep = 0;   /* Map25Event110's: the shake's step (0-7) */
int D_00B024B4[3] = {0};   /* (nothing refers to it by its address) */

/* The functions the scene calls that event.h and slg.h don't declare (or declare otherwise), as it calls them. */
int EventMessages(short* list);   /* (its lists are kept as shorts, face and message pairs: an overload of event.h's, one address) */
int func_004CE9F0(int);
short func_00519870();
void SlgSnapToCellHeight(short* out, int x, int y);
void SlgTurnActor(SlgActor* actor, int facing);
void SlgSetActorState(SlgActor* actor, int state);
int EventFadeInFromBlack();
int SlgPlaySe(int);
int SlgPlaySe400(short n);
int EventFadeOutToWhite();
int SlgIsSeStopped();        /* (void in its file: the scenes read the result, 1 once the sound is over) */
int EventFadeInFromWhite();
void SlgEventDone();
int EventPlaceUnits(int);
int func_004CF4B0(SlgActor* actor);
int SlgPlayBgm(int);
int GetGameTime();        /* the clock (ms) */
void SceneStartAttack(SlgActor* actor, SlgActor* target, int kind);
void ScenePlayAttack(SlgActor* actor, SlgActor* target);
void SceneEndAttack(SlgActor* actor, SlgActor* target);
void SlgHideActors();
int SlgChangeStage(int);

/* FAD(83)!=6: the event unit 0x1E gets its attack animations, the Flower Division placed at their starts (pair 3
   of D_0054B948, by the character func_00519870 gives), a background (300) and sound 2 over them, then the lines of
   the character (D_0054BD1C, 10 shorts each) and D_0054BDA8's. */
void Map25Event105(void){
short point[2];
short i,n;
switch(g_eventStep){
case 0:{
EventPlayMusic(0x1a);
EventPlaceUnits(0x1e);
func_004CF4B0(FindEventActor(0x1e));
ClearEventActorFlags(0x1e,0x80);
func_004CE9F0(0x4f100);
short s=func_00519870();
SlgActor** q=g_map25Event105Units;
n=0;
for(i=0;i<=6;++i,q++){
short* p=&D_0054B948[s][i][6];
SlgSnapToCellHeight(point,p[0]<<1,p[1]<<1);
*q=FindUnitActor(0,i);
(*q)->x=point[0]<<16;
(*q)->y=point[1]<<16;
if((*q)->x==0){
EventDeleteActor(FindUnitActor(0,i));
*q=0;
}else{
SlgTurnActor(*q,0);
SlgSetActorState(*q,0);
g_map25Event105InPlay[n++]=i;
}
}
g_map25Event105InPlay[n]=-1;
g_eventStep=1;
return;
}
case 1:if(EventLoadAll("SEBE10.ALL")==1){EventLoadBgAt(0x12c,0x140,0xf0);EventSetBgAlpha(0x10100);g_eventStep=2;return;}break;
case 2:if(EventFadeInFromBlack()==1){SlgPlaySe(0x123);D_00B0246C=SlgPlaySe400(2);g_eventStep=3;return;}break;
case 3:if(EventFadeOutToWhite()==1){g_eventStep=4;return;}break;
case 4:{
D_00B02428=SlgIsSeStopped();
if(D_00B02428==1){
EventFreeBg();
n=0;
if(g_map25Event105InPlay[0]!=-1){
do{
i=g_map25Event105InPlay[n];
SlgTurnActor(g_map25Event105Units[i],2);
SlgSetActorState(g_map25Event105Units[i],0);
++n;
}while(g_map25Event105InPlay[n]!=-1);
}
g_eventStep=5;
return;
}break;
}
case 5:if(EventFadeInFromWhite()==1){g_eventStep=6;return;}break;
case 6:if(EventWait(0x3c)==1){g_eventStep=7;return;}break;
case 7:if(EventMessages(&D_0054BD1C[func_00519870()*10])==1){g_eventStep=8;return;}break;
case 8:if(EventWait(0xf0)==1){g_eventStep=9;return;}break;
case 9:if(EventMessages(D_0054BDA8)==1){EventFadeOutMusic();g_eventStep=10;return;}break;
case 10:SlgEventDone();return;
}}

/* FAD(83)=6: the same, then D_0054BDB0's and D_0054BDC4's lines. */
void Map25Event106(void){
short point[2];
short i,n;
switch(g_eventStep){
case 0:{
EventPlayMusic(0x1a);
EventPlaceUnits(0x1e);
func_004CF4B0(FindEventActor(0x1e));
ClearEventActorFlags(0x1e,0x80);
func_004CE9F0(0x4f100);
short s=func_00519870();
SlgActor** q=g_map25Event106Units;
n=0;
for(i=0;i<=6;++i,q++){
short* p=&D_0054B948[s][i][6];
SlgSnapToCellHeight(point,p[0]<<1,p[1]<<1);
*q=FindUnitActor(0,i);
(*q)->x=point[0]<<16;
(*q)->y=point[1]<<16;
if((*q)->x==0){
EventDeleteActor(FindUnitActor(0,i));
*q=0;
}else{
SlgTurnActor(*q,0);
SlgSetActorState(*q,0);
g_map25Event106InPlay[n++]=i;
}
}
g_map25Event106InPlay[n]=-1;
g_eventStep=1;
return;
}
case 1:if(EventLoadAll("SEBE10.ALL")==1){EventLoadBgAt(0x12c,0x140,0xf0);EventSetBgAlpha(0x10100);g_eventStep=2;return;}break;
case 2:if(EventFadeInFromBlack()==1){SlgPlaySe(0x123);D_00B0245C=SlgPlaySe400(2);g_eventStep=3;return;}break;
case 3:if(EventFadeOutToWhite()==1){g_eventStep=4;return;}break;
case 4:{
D_00B02400=SlgIsSeStopped();
if(D_00B02400==1){
EventFreeBg();
n=0;
if(g_map25Event106InPlay[0]!=-1){
do{
int j=g_map25Event106InPlay[n];
SlgTurnActor(g_map25Event106Units[j],2);
SlgSetActorState(g_map25Event106Units[j],0);
++n;
}while(g_map25Event106InPlay[n]!=-1);
}
g_eventStep=5;
return;
}break;
}
case 5:if(EventFadeInFromWhite()==1){g_eventStep=6;return;}break;
case 6:if(EventWait(0x3c)==1){g_eventStep=7;return;}break;
case 7:if(EventMessages(D_0054BDB0)==1){g_eventStep=8;return;}break;
case 8:if(EventWait(0xf0)==1){g_eventStep=9;return;}break;
case 9:if(EventMessages(D_0054BDC4)==1){EventFadeOutMusic();g_eventStep=10;return;}break;
case 10:SlgEventDone();return;
}}
/* EVS25111.BIN too (the table's third event: map 26's FAD(83)!=3): the same with unit 3 for unit 1 (D_0054BDD4's
   lines for the hits, g_map25Event110ShakeMoves's steps, g_map25Event110ShakeWaits's waits), and at the end units 0x51 and 0x53 and a picture
   (240). */
void Map25Event110(void){
int kk;
/* (the game's C declared these with short parameters: they decide the pushes) */
int EventWalkUnit(EventWalk* walk, int side, short unit, short x, short y, int speed);
SlgActor* FindUnitActor(int side, short unit);

short cnt;
short pt[2];
short i;
EventWalk** q;
int k;
int v;
switch(g_eventStep){
case 0:{
 short n,sc;
 func_004CE9F0(0x4f100);
 sc=func_00519870();
 n=0;
 for(i=0;i<=6;i++){
  if(D_0054B948[sc][i][6]==0) g_map25Event110Units[i]=0;
  else {g_map25Event110Units[i]=FindUnitActor(0,i);g_map25Event110InPlay[n++]=i;}
 }
 g_map25Event110InPlay[n]=-1;
 q=g_map25Event110Walks;k=7;
 do{*q++=NewEventWalk();}while(--k);
 D_00B02350=NewEventWalk();
 g_eventStep=1;
 return;}
case 1:
 if(EventLoadBin("EVS25111.BIN",0x60c0000)==1){
  short sc=func_00519870();
  short v=g_map25Event110InPlay[0];
  i=0;
  if(v!=-1){
   int s7=sc*7;
   do{
    kk=v;
    g_map25Event110Walking[kk]=1;
    g_map25Event110Dests[kk][0]=(D_0054B948[0][kk+s7][6]+0xf0)*2;
    g_map25Event110Dests[kk][1]=(D_0054B948[0][kk+s7][7]-0x78)*2;
    SlgTurnActor(g_map25Event110Units[kk],0);
    SlgSetActorState(g_map25Event110Units[kk],0);
    v=g_map25Event110InPlay[++i];
   }while(v!=-1);
  }
  SetEventActorFlags(0x1e,0x80);
  FindEventActor(0x1e)->height=0x1000000;
  g_eventStep=2;
 }
 return;
case 2:{
 short s;
 if(D_00B023F0->x>=0x1a00000) EventScrollTo(0x2a80000,0x800000,0x20000);
 cnt=0;
 for(i=0;(s=g_map25Event110InPlay[i])!=-1;i++){
  if(g_map25Event110Walking[s]==1&&s!=4){
   SlgSnapToCellHeight(pt,g_map25Event110Dests[s][0],g_map25Event110Dests[s][1]);
   if(EventWalkUnit(g_map25Event110Walks[s],0,s,pt[0],pt[1],0)==1){
    SlgTurnActor(g_map25Event110Units[s],0);
    SlgSetActorState(g_map25Event110Units[s],0);
    g_map25Event110Walking[s]=0;
   }
  } else cnt++;
 }
 if(cnt==4)g_eventStep=3;
 return;}
case 3:
 EventScrollTo(0x2a80000,0x800000,0x40000);
 SlgSnapToCellHeight(pt,D_00B02440,D_00B02442);
 if(EventWalkUnit(D_00B02344,0,4,pt[0],pt[1],0)==1){
  SlgTurnActor(D_00B023F4,0);
  SlgSetActorState(D_00B023F4,0);
  SlgPlayBgm(0x11);
  g_eventStep=4;
  g_map25Event110HeightFrom=FindEventActor(0x1e)->height;
  FindEventActor(0x1e)->moveStart=GetGameTime();
 }
 return;
case 4:
 v=g_map25Event110HeightFrom-((GetGameTime()>=FindEventActor(0x1e)->moveStart?GetGameTime()-FindEventActor(0x1e)->moveStart:GetGameTime()-FindEventActor(0x1e)->moveStart)*60/1000*0x1000000/64);
 FindEventActor(0x1e)->height=v;
 if(v<=0){
  FindEventActor(0x1e)->height=0;
  SlgSetActorState(FindEventActor(0x1e),0);
  SlgPlaySe(0x28);
  g_eventStep=5;
 }
 return;
case 5:if(EventWait(0x3c)==1)g_eventStep=6;return;
case 6:if(EventMessages(D_0054BDCC)==1){g_map25Event110Hit=0;g_eventStep=7;}return;
case 7:{
 short s=g_map25Event110InPlay[g_map25Event110Hit];
 if(s!=-1){
  g_map25Event110Attacker=FindEventActor(0x1e);
  g_map25Event110Target=g_map25Event110Units[s];
  SceneStartAttack(g_map25Event110Attacker,g_map25Event110Target,ATTACK_NORMAL);
  g_eventStep=8;
  return;
 }
 g_eventStep=12;
 return;}
case 8:if(func_004CF4B0(g_map25Event110Attacker)==1){ScenePlayAttack(g_map25Event110Attacker,g_map25Event110Target);g_eventStep=9;}return;
case 9:if(g_map25Event110Target->flags&4)g_eventStep=10;return;
case 10:if(EventMessages(D_0054BDD4+g_map25Event110InPlay[g_map25Event110Hit]*4)==1){g_map25Event110Hit++;g_eventStep=11;}return;
case 11:if(g_map25Event110Attacker->state==0){SceneEndAttack(g_map25Event110Attacker,g_map25Event110Target);g_eventStep=7;}return;
case 12:if(EventMessages(D_0054BE0C)==1)g_eventStep=13;return;
case 13:
 EventScrollTo(0x2a80000,0x800000,0x40000);
 SlgSnapToCellHeight(pt,0x450,0x120);
 if(EventWalkUnit(D_00B02340,0,3,pt[0],pt[1],1)==1){
  SlgTurnActor(D_00B023F0,0);
  SlgSetActorState(D_00B023F0,0);
  g_map25Event110ShakeWait=1;
  g_map25Event110ShakeStep=0;
  g_eventStep=14;
 }
 return;
case 14:
 if(EventWait(g_map25Event110ShakeWait)){
  D_00B023F0->x+=g_map25Event110ShakeMoves[g_map25Event110ShakeStep][0];
  D_00B023F0->y+=g_map25Event110ShakeMoves[g_map25Event110ShakeStep][1];
  FindEventActor(0x1e)->x+=g_map25Event110ShakeMoves[g_map25Event110ShakeStep][0];
  FindEventActor(0x1e)->y+=g_map25Event110ShakeMoves[g_map25Event110ShakeStep][1];
  g_map25Event110ShakeWait=g_map25Event110ShakeWaits[g_map25Event110ShakeStep];
  g_map25Event110ShakeStep=(g_map25Event110ShakeStep+1)&7;
 }
 if(EventMessages(D_0054BE14)==1)g_eventStep=15;
 return;
case 15:
 if(EventWait(g_map25Event110ShakeWait)){
  D_00B023F0->x+=g_map25Event110ShakeMoves[g_map25Event110ShakeStep][0];
  D_00B023F0->y+=g_map25Event110ShakeMoves[g_map25Event110ShakeStep][1];
  FindEventActor(0x1e)->x+=g_map25Event110ShakeMoves[g_map25Event110ShakeStep][0];
  FindEventActor(0x1e)->y+=g_map25Event110ShakeMoves[g_map25Event110ShakeStep][1];
  g_map25Event110ShakeWait=g_map25Event110ShakeWaits[g_map25Event110ShakeStep];
  g_map25Event110ShakeStep=(g_map25Event110ShakeStep+1)&7;
 }
 SlgSnapToCellHeight(pt,0x570,0xc0);
 if(EventWalkUnit(D_00B02344,0,4,pt[0],pt[1],0)==1){
  for(i=0;g_map25Event110InPlay[i]!=-1;i++) g_map25Event110Walking[g_map25Event110InPlay[i]]=1;
  g_map25Event110Delay=1;
  g_map25Event110Started=0;
  g_eventStep=16;
  D_00B023F0->moveStart=GetGameTime();
 }
 return;
case 16:
 if(g_map25Event110ShakeWait<=(GetGameTime()>=D_00B023F0->moveStart?GetGameTime()-D_00B023F0->moveStart:GetGameTime()-D_00B023F0->moveStart)*60/1000){
  D_00B023F0->x+=g_map25Event110ShakeMoves[g_map25Event110ShakeStep][0];
  D_00B023F0->y+=g_map25Event110ShakeMoves[g_map25Event110ShakeStep][1];
  FindEventActor(0x1e)->x+=g_map25Event110ShakeMoves[g_map25Event110ShakeStep][0];
  FindEventActor(0x1e)->y+=g_map25Event110ShakeMoves[g_map25Event110ShakeStep][1];
  g_map25Event110ShakeWait=g_map25Event110ShakeWaits[g_map25Event110ShakeStep];
  g_map25Event110ShakeStep=(g_map25Event110ShakeStep+1)&7;
  D_00B023F0->moveStart=GetGameTime();
 }
 if(EventWait(g_map25Event110Delay)&&g_map25Event110InPlay[g_map25Event110Started]!=-1){g_map25Event110Started++;g_map25Event110Delay=0x20;}
 cnt=0;
 for(i=0;i<g_map25Event110Started;i++){
  short s=g_map25Event110InPlay[i];
  if(g_map25Event110Walking[s]==1&&s!=3&&s!=4){
   SlgSnapToCellHeight(pt,0x570,0xc0);
   if(EventWalkUnit(g_map25Event110Walks[s],0,s,pt[0],pt[1],1)==1) g_map25Event110Walking[s]=0;
  } else cnt++;
 }
 if(cnt==4&&g_map25Event110ShakeStep==0)g_eventStep=17;
 return;
case 17:
 if(EventMessages(D_0054BE2C)==1){
  g_map25Event110Attacker=FindEventActor(0x1e);
  g_map25Event110Target=D_00B023F0;
  SceneStartAttack(g_map25Event110Attacker,D_00B023F0,ATTACK_NORMAL);
  g_eventStep=18;
 }
 return;
case 18:if(func_004CF4B0(g_map25Event110Attacker)==1){ScenePlayAttack(g_map25Event110Attacker,g_map25Event110Target);g_eventStep=19;}return;
case 19:if(g_map25Event110Attacker->state==0){SceneEndAttack(g_map25Event110Attacker,g_map25Event110Target);g_eventStep=20;}return;
case 20:if(EventLoadAll("SEBE10.ALL")==1){EventAddActors(0x51);SlgPlaySe(0x12e);g_eventStep=21;}return;
case 21:if(EventWait(0x5a)==1){EventFadeOutMusic();SlgPlaySe(0x124);g_eventStep=22;}return;
case 22:if(EventMessages(D_0054BE34)==1){EventRemoveActors(0x51);EventAddActors(0x53);D_00B02464=SlgPlaySe400(1);g_eventStep=23;}return;
case 23:if(EventWait(0x5a)==1)g_eventStep=24;return;
case 24:
 if(EventFadeOutToWhite()==1){
  EventRemoveActors(0x53);
  EventLoadBgAt(0xf0,0x140,0xf0);
  g_slgFlags=*(unsigned*)&g_slgFlags&0xfffd|0x20;   /* (read as 32 bits: the game's) */
  SlgHideActors();
  g_eventStep=25;
 }
 return;
case 25:
 D_00B0244C=SlgIsSeStopped();
 if(D_00B0244C==1&&EventWait(10)==1){SceneEndAttack(g_map25Event110Attacker,g_map25Event110Target);g_eventStep=26;}
 return;
case 26:if(EventFadeInFromWhite()==1)g_eventStep=27;return;
case 27:if(EventWait(300)==1)g_eventStep=28;return;
case 28:if(EventFadeOutToWhite()==1){EventFreeBg();g_eventStep=29;}return;
case 29:if(EventFadeInFromWhite()==1)g_eventStep=30;return;
case 30:
 q=g_map25Event110Walks;k=7;
 do{DeleteEventWalk(*q);q++;}while(--k);
 DeleteEventWalk(D_00B02350);
 SlgChangeStage(0x19);
 SlgEventDone();
 return;
}
}

/* EVS25111.BIN (the table's fourth event: map 26's FAD(83)=3): the units walk in (240, -120 pixels from their
   starts) but unit 4, the event unit 0x1E comes down from above (its height from 256 to 0 over 64 frames), unit 4
   walks up, then 0x1E attacks each unit in turn (D_0054BEA8's line for each, once its hit shows: flag 4), unit 1
   walks up and is shaken with 0x1E (g_map25Event111ShakeMoves's steps, g_map25Event111ShakeWaits's waits) through D_0054BEE8's lines, unit 4 and
   the others but 1 walk to (1392, 192), 0x1E attacks unit 1, units 0x51-0x53 appear, a picture (238) and the stage
   changes (25). */
void Map25Event111(void){
int kk;
/* (the game's C declared these with short parameters: they decide the pushes) */
int EventWalkUnit(EventWalk* walk, int side, short unit, short x, short y, int speed);
SlgActor* FindUnitActor(int side, short unit);

short cnt;
short pt[2];
short i;

EventWalk** q;
int k;
int v;
switch(g_eventStep){
case 0:{
 short n,sc;
 func_004CE9F0(0x4f100);
 sc=func_00519870();
 n=0;
 for(i=0;i<=6;i++){
  if(D_0054B948[sc][i][6]==0) g_map25Event111Units[i]=0;
  else {g_map25Event111Units[i]=FindUnitActor(0,i);g_map25Event111InPlay[n++]=i;}
 }
 g_map25Event111InPlay[n]=-1;
 q=g_map25Event111Walks;k=7;
 do{*q++=NewEventWalk();}while(--k);
 D_00B02470=NewEventWalk();
 g_eventStep=1;
 return;}
case 1:
 if(EventLoadBin("EVS25111.BIN",0x60c0000)==1){
  short sc=func_00519870();
  short v=g_map25Event111InPlay[0];
  i=0;
  if(v!=-1){
   int s7=sc*7;
   do{
    kk=v;
    g_map25Event111Walking[kk]=1;
    /* (unit kk of battle sc, as an index counted from the table's start: the game's) */
    g_map25Event111Dests[kk][0]=(D_0054B948[0][kk+s7][6]+0xf0)*2;
    g_map25Event111Dests[kk][1]=(D_0054B948[0][kk+s7][7]-0x78)*2;
    SlgTurnActor(g_map25Event111Units[kk],0);
    SlgSetActorState(g_map25Event111Units[kk],0);
    v=g_map25Event111InPlay[++i];
   }while(v!=-1);
  }
  SetEventActorFlags(0x1e,0x80);
  FindEventActor(0x1e)->height=0x1000000;
  g_eventStep=2;
 }
 return;
case 2:{
 short s;
 if(D_00B02368->x>=0x1a00000) EventScrollTo(0x2a80000,0x800000,0x20000);
 cnt=0;
 for(i=0;(s=g_map25Event111InPlay[i])!=-1;i++){
  if(g_map25Event111Walking[s]==1&&s!=4){
   SlgSnapToCellHeight(pt,g_map25Event111Dests[s][0],g_map25Event111Dests[s][1]);
   if(EventWalkUnit(g_map25Event111Walks[s],0,s,pt[0],pt[1],0)==1){
    SlgTurnActor(g_map25Event111Units[s],0);
    SlgSetActorState(g_map25Event111Units[s],0);
    g_map25Event111Walking[s]=0;
   }
  } else cnt++;
 }
 if(cnt==4)g_eventStep=3;
 return;}
case 3:
 EventScrollTo(0x2a80000,0x800000,0x40000);
 SlgSnapToCellHeight(pt,D_00B023D8,D_00B023DA);
 if(EventWalkUnit(D_00B02414,0,4,pt[0],pt[1],0)==1){
  SlgTurnActor(D_00B0236C,0);
  SlgSetActorState(D_00B0236C,0);
  SlgPlayBgm(0x11);
  g_eventStep=4;
  g_map25Event111HeightFrom=FindEventActor(0x1e)->height;
  FindEventActor(0x1e)->moveStart=GetGameTime();
 }
 return;
case 4:
 v=g_map25Event111HeightFrom-((GetGameTime()>=FindEventActor(0x1e)->moveStart?GetGameTime()-FindEventActor(0x1e)->moveStart:GetGameTime()-FindEventActor(0x1e)->moveStart)*60/1000*0x1000000/64);
 FindEventActor(0x1e)->height=v;
 if(v<=0){
  FindEventActor(0x1e)->height=0;
  SlgSetActorState(FindEventActor(0x1e),0);
  SlgPlaySe(0x28);
  g_eventStep=5;
 }
 return;
case 5:if(EventWait(0x3c)==1)g_eventStep=6;return;
case 6:if(EventMessages(D_0054BEA0)==1){g_map25Event111Hit=0;g_eventStep=7;}return;
case 7:{
 short s=g_map25Event111InPlay[g_map25Event111Hit];
 if(s!=-1){
  g_map25Event111Attacker=FindEventActor(0x1e);
  g_map25Event111Target=g_map25Event111Units[s];
  SceneStartAttack(g_map25Event111Attacker,g_map25Event111Target,ATTACK_NORMAL);
  g_eventStep=8;
  return;
 }
 g_eventStep=12;
 return;}
case 8:if(func_004CF4B0(g_map25Event111Attacker)==1){ScenePlayAttack(g_map25Event111Attacker,g_map25Event111Target);g_eventStep=9;}return;
case 9:if(g_map25Event111Target->flags&4)g_eventStep=10;return;
case 10:if(EventMessages(D_0054BEA8+g_map25Event111InPlay[g_map25Event111Hit]*4)==1){g_map25Event111Hit++;g_eventStep=11;}return;
case 11:if(g_map25Event111Attacker->state==0){SceneEndAttack(g_map25Event111Attacker,g_map25Event111Target);g_eventStep=7;}return;
case 12:if(EventMessages(D_0054BEE0)==1)g_eventStep=13;return;
case 13:
 EventScrollTo(0x2a80000,0x800000,0x40000);
 SlgSnapToCellHeight(pt,0x450,0x120);
 if(EventWalkUnit(D_00B02408,0,1,pt[0],pt[1],1)==1){
  SlgTurnActor(D_00B02360,0);
  SlgSetActorState(D_00B02360,0);
  g_map25Event111ShakeWait=1;
  g_map25Event111ShakeStep=0;
  g_eventStep=14;
 }
 return;
case 14:
 if(EventWait(g_map25Event111ShakeWait)){
  D_00B02360->x+=g_map25Event111ShakeMoves[g_map25Event111ShakeStep][0];
  D_00B02360->y+=g_map25Event111ShakeMoves[g_map25Event111ShakeStep][1];
  FindEventActor(0x1e)->x+=g_map25Event111ShakeMoves[g_map25Event111ShakeStep][0];
  FindEventActor(0x1e)->y+=g_map25Event111ShakeMoves[g_map25Event111ShakeStep][1];
  g_map25Event111ShakeWait=g_map25Event111ShakeWaits[g_map25Event111ShakeStep];
  g_map25Event111ShakeStep=(g_map25Event111ShakeStep+1)&7;
 }
 if(EventMessages(D_0054BEE8)==1)g_eventStep=15;
 return;
case 15:
 if(EventWait(g_map25Event111ShakeWait)){
  D_00B02360->x+=g_map25Event111ShakeMoves[g_map25Event111ShakeStep][0];
  D_00B02360->y+=g_map25Event111ShakeMoves[g_map25Event111ShakeStep][1];
  FindEventActor(0x1e)->x+=g_map25Event111ShakeMoves[g_map25Event111ShakeStep][0];
  FindEventActor(0x1e)->y+=g_map25Event111ShakeMoves[g_map25Event111ShakeStep][1];
  g_map25Event111ShakeWait=g_map25Event111ShakeWaits[g_map25Event111ShakeStep];
  g_map25Event111ShakeStep=(g_map25Event111ShakeStep+1)&7;
 }
 SlgSnapToCellHeight(pt,0x570,0xc0);
 if(EventWalkUnit(D_00B02414,0,4,pt[0],pt[1],0)==1){
  for(i=0;g_map25Event111InPlay[i]!=-1;i++) g_map25Event111Walking[g_map25Event111InPlay[i]]=1;
  g_map25Event111Delay=1;
  g_map25Event111Started=0;
  g_eventStep=16;
  D_00B02360->moveStart=GetGameTime();
 }
 return;
case 16:
 /* (unit 3's start time, though unit 1's is set: the game's) */
 if(g_map25Event111ShakeWait<=(int)((unsigned)GetGameTime()<(unsigned)D_00B02368->moveStart?GetGameTime()-D_00B02368->moveStart:GetGameTime()-D_00B02368->moveStart)*60/1000){
  D_00B02360->x+=g_map25Event111ShakeMoves[g_map25Event111ShakeStep][0];
  D_00B02360->y+=g_map25Event111ShakeMoves[g_map25Event111ShakeStep][1];
  FindEventActor(0x1e)->x+=g_map25Event111ShakeMoves[g_map25Event111ShakeStep][0];
  FindEventActor(0x1e)->y+=g_map25Event111ShakeMoves[g_map25Event111ShakeStep][1];
  g_map25Event111ShakeWait=g_map25Event111ShakeWaits[g_map25Event111ShakeStep];
  g_map25Event111ShakeStep=(g_map25Event111ShakeStep+1)&7;
  D_00B02360->moveStart=GetGameTime();
 }
 if(EventWait(g_map25Event111Delay)&&g_map25Event111InPlay[g_map25Event111Started]!=-1){g_map25Event111Started++;g_map25Event111Delay=0x20;}
 cnt=0;
 for(i=0;i<g_map25Event111Started;i++){
  short s=g_map25Event111InPlay[i];
  int o=s*4;   /* (steering: unit s's entries by their byte offset here; indexed, Map25Event110's case 1 changes registers) */
  if(*(int*)((char*)g_map25Event111Walking+o)==1&&s!=1&&s!=4){
   SlgSnapToCellHeight(pt,0x570,0xc0);
   if(EventWalkUnit(*(EventWalk**)((char*)g_map25Event111Walks+o),0,s,pt[0],pt[1],1)==1) *(int*)((char*)g_map25Event111Walking+o)=0;
  } else cnt++;
 }
 if(cnt==4&&g_map25Event111ShakeStep==0){
  g_map25Event111Attacker=FindEventActor(0x1e);
  g_map25Event111Target=D_00B02360;
  SceneStartAttack(g_map25Event111Attacker,D_00B02360,ATTACK_NORMAL);
  g_eventStep=18;
 }
 return;
case 18:if(func_004CF4B0(g_map25Event111Attacker)==1){ScenePlayAttack(g_map25Event111Attacker,g_map25Event111Target);g_eventStep=19;}return;
case 19:if(g_map25Event111Attacker->state==0){SceneEndAttack(g_map25Event111Attacker,g_map25Event111Target);g_eventStep=20;}return;
case 20:if(EventLoadAll("SEBE10.ALL")==1){EventAddActors(0x51);SlgPlaySe(0x12e);g_eventStep=21;}return;
case 21:if(EventWait(0x5a)==1){EventFadeOutMusic();SlgPlaySe(0x124);g_eventStep=22;}return;
case 22:if(EventMessages(D_0054BF08)==1){EventRemoveActors(0x51);EventAddActors(0x52);D_00B02468=SlgPlaySe400(4);g_eventStep=23;}return;
case 23:D_00B02424=SlgIsSeStopped();if(D_00B02424==1)g_eventStep=24;return;
case 24:if(EventMessages(D_0054BF14)==1){EventAddActors(0x53);D_00B02468=SlgPlaySe400(1);g_eventStep=25;}return;
case 25:if(EventWait(0x5a)==1)g_eventStep=26;return;
case 26:
 if(EventFadeOutToWhite()==1){
  EventRemoveActors(0x52);
  EventRemoveActors(0x53);
  EventLoadBgAt(0xee,0x140,0xf0);
  g_slgFlags=*(unsigned*)&g_slgFlags&0xfffd|0x20;   /* (read as 32 bits: the game's) */
  SlgHideActors();
  g_eventStep=27;
 }
 return;
case 27:
 D_00B02424=SlgIsSeStopped();
 if(D_00B02424==1&&EventWait(10)==1)g_eventStep=28;
 return;
case 28:if(EventFadeInFromWhite()==1)g_eventStep=29;return;
case 29:if(EventWait(300)==1)g_eventStep=30;return;
case 30:if(EventFadeOutToWhite()==1){g_eventStep=31;EventFreeBg();}return;
case 31:if(EventFadeInFromWhite()==1)g_eventStep=32;return;
case 32:
 q=g_map25Event111Walks;k=7;
 do{DeleteEventWalk(*q);q++;}while(--k);
 DeleteEventWalk(D_00B02470);
 SlgChangeStage(0x19);
 SlgEventDone();
 return;
}
}

/* Map 25's scene: hands its events to the SLG's event check (SlgStartEvents) and its units' procs to
   SetEventActorProcs. */
void StartMap25Events(void)
{
    void SlgStartEvents(const EventEntry* events);
    SlgStartEvents(g_map25Events);
    SetEventActorProcs((EventActorProc*)g_map25UnitProcs);
}
