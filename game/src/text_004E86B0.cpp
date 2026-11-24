/* 11 functions from 0x004E86B0 to 0x004EB3E0: map 23's battle scene (SAKURA2/MAP/MAP23; its scenes EVS23nnn) (g_map23Events; StartMap23Events starts them,
   Map23StartDrift is its callback, with Map23DriftSpeedTask and Map23DriftTask), its script functions first. One original
   object: its data is its C's. */
#include "common.h"
#include "scene.h"
#include "event.h"
#include "slg.h"


void func_00519400();
void func_00519500();
void Map23Unit52Proc(SlgActor* actor, SlgPoint* pos);
void Map23Unit53Proc(SlgActor* actor, SlgPoint* pos);
void Map23Event105(void);
void Map23Event106(void);
void Map23Event110(void);
void Map23Event111(void);
extern char D_0054C73C[], D_0054C748[];   /* the conditions of text_004E5F90 */

/* Where the seven units start, by the character func_00519870 gives (the first index) and the unit (the second):
   five (x, y) pairs, one per battle; map 23 reads pair 1 ([2], [3]: Map23Event105/106; map 18's copy, D_0054D5EC, pair 1 too). The same table is in
   maps 24-26 (map 23's differs a little). */
short D_0054C774[7][7][10] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 596, 348, 192, 296, 192, 320, 192, 348, 548, 144,
    696, 328, 140, 348, 148, 348, 192, 320, 508, 148, 648, 300, 100, 320, 0, 0,
    0, 0, 0, 0, 678, 348, 240, 304, 240, 328, 240, 328, 0, 0, 600, 296,
    148, 324, 192, 348, 148, 348, 556, 168, 676, 288, 192, 324, 140, 372, 0, 0,
    0, 0, 724, 312, 0, 0, 0, 0, 0, 0, 0, 0, 596, 348, 192, 296,
    192, 320, 192, 348, 548, 144, 696, 328, 100, 320, 0, 0, 0, 0, 0, 0,
    648, 300, 140, 348, 148, 348, 192, 320, 508, 148, 678, 348, 240, 304, 240, 328,
    240, 328, 0, 0, 600, 296, 148, 324, 192, 348, 148, 348, 556, 168, 676, 288,
    192, 324, 140, 372, 0, 0, 0, 0, 724, 312, 0, 0, 0, 0, 0, 0,
    0, 0, 596, 348, 192, 296, 192, 320, 192, 348, 548, 144, 696, 328, 140, 348,
    148, 348, 240, 328, 0, 0, 648, 300, 100, 320, 0, 0, 0, 0, 0, 0,
    678, 348, 240, 304, 240, 328, 192, 320, 508, 148, 600, 296, 148, 324, 192, 348,
    148, 348, 556, 168, 676, 288, 192, 324, 140, 372, 0, 0, 0, 0, 724, 312,
    0, 0, 0, 0, 0, 0, 0, 0, 596, 348, 192, 296, 192, 320, 192, 348,
    548, 144, 696, 328, 140, 348, 148, 348, 192, 320, 556, 168, 648, 300, 100, 320,
    0, 0, 0, 0, 0, 0, 678, 348, 240, 304, 240, 328, 240, 328, 0, 0,
    600, 296, 148, 324, 192, 348, 148, 348, 508, 148, 676, 288, 192, 324, 140, 372,
    0, 0, 0, 0, 724, 312, 0, 0, 0, 0, 0, 0, 0, 0, 596, 348,
    192, 296, 192, 320, 192, 348, 548, 144, 696, 328, 140, 348, 140, 372, 0, 0,
    0, 0, 648, 300, 100, 320, 0, 0, 0, 0, 0, 0, 678, 348, 240, 304,
    240, 328, 240, 328, 0, 0, 600, 296, 148, 324, 192, 348, 148, 348, 556, 168,
    676, 288, 192, 324, 148, 348, 192, 320, 508, 148, 724, 312, 0, 0, 0, 0,
    0, 0, 0, 0, 596, 348, 192, 296, 192, 320, 192, 348, 548, 144, 724, 312,
    0, 0, 0, 0, 0, 0, 0, 0, 648, 300, 100, 320, 0, 0, 0, 0,
    0, 0, 678, 348, 240, 304, 240, 328, 240, 328, 0, 0, 600, 296, 148, 324,
    192, 348, 148, 348, 556, 168, 676, 288, 192, 324, 140, 372, 0, 0, 0, 0,
    696, 328, 140, 348, 148, 348, 192, 320, 508, 148,
};
short D_0054CB48[2] = {
    4, -4,
};
int D_0054CB4C = 113511;
EventLine D_0054CB50[7] = {
    {14, 3201}, {158, 3202}, {32, 3203}, {113, 3204}, {212, 3205}, {77, 3206}, {-1, 0},
};
EventLine D_0054CB6C[3] = {
    {113, 40100}, {11, 40200}, {-1, 0},
};
short D_0054CB78[14] = {
    336, 224, 380, 228, 438, 180, 408, 220, 340, 228, 384, 228, 380, 228,
};
short D_0054CB94[8] = {
    0, 3, 5, 4, 1, 2, -1, 0,
};
EventLine D_0054CBA4[7] = {
    {140, 3207}, {14, 3208}, {158, 3209}, {113, 3210}, {213, 3211}, {77, 3212}, {-1, 0},
};
EventLine D_0054CBC0[3] = {
    {113, 40100}, {11, 40200}, {-1, 0},
};
short D_0054CBCC[16] = {
    336, 224, 438, 180, 380, 228, 408, 220, 340, 228, 384, 228, 380, 228, 380, 228,
};
short D_0054CBEC[8] = {
    0, 3, 5, 4, 6, 2, -1, 0,
};
EventLine D_0054CBFC[2] = {
    {74, 10000}, {-1, 0},
};
EventLine D_0054CC04[3] = {
    {299, 10010}, {76, 10020}, {-1, 0},
};
EventLine D_0054CC10[2] = {
    {299, 10030}, {-1, 0},
};
EventLine D_0054CC18[2] = {
    {81, 10040}, {-1, 0},
};
EventLine D_0054CC20[2] = {
    {300, 10050}, {-1, 0},
};
EventLine D_0054CC28[3] = {
    {301, 3214}, {76, 3213}, {-1, 0},
};
EventLine D_0054CC34[3] = {
    {301, 3215}, {81, 3216}, {-1, 0},
};
EventLine D_0054CC40[3] = {
    {77, 3217}, {77, 3218}, {-1, 0},
};
EventLine D_0054CC4C[2] = {
    {31, 20000}, {-1, 0},
};
EventLine D_0054CC54[3] = {
    {299, 10010}, {31, 20010}, {-1, 0},
};
EventLine D_0054CC60[2] = {
    {299, 10030}, {-1, 0},
};
EventLine D_0054CC68[2] = {
    {36, 20020}, {-1, 0},
};
EventLine D_0054CC70[2] = {
    {300, 10050}, {-1, 0},
};
EventLine D_0054CC78[3] = {
    {301, 3214}, {31, 3219}, {-1, 0},
};
EventLine D_0054CC84[3] = {
    {301, 3215}, {31, 3222}, {-1, 0},
};
EventLine D_0054CC90[2] = {
    {32, 3223}, {-1, 0},
};
void (*g_map23UnitProcs[12])() = {
    (void (*)())func_00519500,
    (void (*)())func_00519400,
    (void (*)())Map23Unit52Proc,
    (void (*)())Map23Unit53Proc,
    (void (*)())Map23Unit53Proc,
    (void (*)())Map23Unit53Proc,
    (void (*)())func_00519500,
    (void (*)())func_00519400,
    (void (*)())Map23Unit52Proc,
    (void (*)())Map23Unit53Proc,
    (void (*)())Map23Unit53Proc,
    (void (*)())Map23Unit53Proc,
};
/* (the conditions are char arrays: see text_004E1350) */
char D_0054CCC8[] = "FAD(83)=4;";
char D_0054CCD4[] = "FAD(83)!=4;";
const EventEntry g_map23Events[5] = {
    {23105, 0x8000, "", D_0054CCD4, {105, 0}, "", {105, 0}, {0, 0}, Map23Event105},
    {23106, 0x8000, "", D_0054CCC8, {106, 0}, "", {106, 0}, {0, 0}, Map23Event106},
    {23110, 0x8000, "", D_0054C748, {110, 0}, "", {110, 0}, {0, 0}, Map23Event110},
    {23111, 0x8000, "", D_0054C73C, {111, 0}, "", {111, 0}, {0, 0}, Map23Event111},
    {0, 0, 0, 0, {0, 0}, 0, {0, 0}, {0, 0}, 0},
};

int D_00B02688 = 0;
SlgActor* D_00B0268C = 0;
int D_00B02690 = 0;   /* (nothing refers to it by its address) */
int D_00B02694 = 0;
int D_00B02698 = 0;
SlgActor* D_00B0269C = 0;
int D_00B026A0[7] = {0};
EventWalk* g_map23Event105Walks[7] = {0};
EventWalk* D_00B026D8 = 0;
short g_map23Event106Placed[8] = {0};   /* Map23Event106's units placed: their indices, -1 last */
EventWalk* g_map23Event106Walks[7] = {0};
SlgActor* D_00B02708 = 0;
int D_00B0270C = 0;   /* (nothing refers to it by its address) */
EventWalk* D_00B02710 = 0;
short D_00B02714 = 0;
short D_00B02716 = 0;   /* (nothing refers to it by its address) */
int g_map23DriftSteps[5760][2] = {0};   /* two ints for each of 12 units and 480 steps */
int D_00B0DB18 = 0;
short g_map23Event105Placed[8] = {0};   /* Map23Event105's units placed: their indices, -1 last */
short D_00B0DB2C = 0;
SlgActor* D_00B0DB30 = 0;
int D_00B0DB34 = 0;
SlgActor* D_00B0DB38 = 0;
volatile int g_map23DriftSpeedFrom = 0;
int D_00B0DB40 = 0;   /* (nothing refers to it by its address) */
EventWalk* D_00B0DB44 = 0;
SlgActor* g_map23Event105Units[7] = {0};
SlgActor* D_00B0DB64 = 0;
int D_00B0DB68[7] = {0};
short D_00B0DB84 = 0;
EventWalk* D_00B0DB88 = 0;
short D_00B0DB8C = 0;
short D_00B0DB8E = 0;   /* (nothing refers to it by its address) */
int D_00B0DB90[26] = {0};   /* (nothing refers to it by its address) */
volatile int g_map23DriftSpeed = 0;
volatile int g_map23DriftX = 0;
volatile int g_map23DriftY = 0;
EventWalk* D_00B0DC04 = 0;
EventWalk* D_00B0DC08 = 0;
SlgActor* g_map23Event106Units[8] = {0};
int D_00B0DC2C = 0;
int D_00B0DC30[2] = {0};   /* (nothing refers to it by its address) */

/* The functions the scene calls that event.h and slg.h don't declare (or declare otherwise), as it calls them. */
short func_00519870();
void func_005193A0(SlgActor* actor, SlgPoint* pos);
void func_005198D0(int* xy, int x, int y);
void SlgMapPointToScreen(SlgPoint* pos, int* xy);
void SlgSetAnimeBank(SlgAnime* anime, int bank);
void SlgSetAnimePos(SlgAnime* anime, SlgPoint* pos);
void SlgRestartActorAnime(SlgActor* actor, int mode);
void SlgMoveAnime(int handle, SlgPoint* at);
void SlgSetAnimeHandleDepth(int handle, int depth);
int SlgIsAnimeFinished(SlgAnime* anime);
int StopAnime(int* handle);
int EventPlaceUnits(int);
int func_004CF4B0(SlgActor* actor);
int func_004CE9F0(int);
void SlgSnapToCellHeight(short* out, int x, int y);
void SlgTurnActor(SlgActor* actor, int facing);
void SlgSetActorState(SlgActor* actor, int state);
int SlgPlaySe(int);
int SlgPlaySe400(short n);
int SlgIsSeStopped();        /* (void in its file: the scenes read the result, 1 once the sound is over) */
int EventFadeInFromBlack();
int EventFadeOutToWhite();
int EventFadeInFromWhite();
void SlgEventDone();
void func_00519700();
void SceneStartAttack(SlgActor* actor, SlgActor* other, int facing);
void ScenePlayAttack(SlgActor* actor, SlgActor* other);
void SceneEndAttack(SlgActor* actor, SlgActor* other);
int SlgPlayBgm(int);
int SlgSeCommand(int, int);
void SlgHideAnime(int handle);
void SlgFadeToWhite(int frames);
void SlgFadeFromWhite(int frames);
void SlgHideActors();
int SlgChangeStage(int);
void EventDelayCall(void (*proc)());
int UpdateFixShown(SlgTask* task);
FixData* GetFixData(SlgTask* task);
void GetViewRect(int* out, int* margin);
void GetFixScreenOffset(int* out, FixData* fix);
int SlgRand();
int SlgFxMul(int a, int b);
int SlgPlayAnime(int images, int bank, SlgAnime* anime, int mode);
void Map23StartDrift();
void Map23DriftSpeedTask(SlgTask* task);
void Map23DriftTask(SlgTask* task);

/* Units 82 and 88's proc: drawn in front of (or behind) unit 2's or unit 1's actor (D_0054CB48 by its character). */
void Map23Unit52Proc(SlgActor* actor, SlgPoint* pos){
actor->anime->depth=FindUnitActor(0,func_00519870()!=2?2:1)->anime->depth+D_0054CB48[actor->character];
func_005193A0(actor,pos);}

/* Units 83-85 and 89-91's proc: its first animation once (placed by func_005198D0), then its second, drawn by its
   depth less its type. */
void Map23Unit53Proc(SlgActor* actor, SlgPoint* pos){
switch(actor->state){
case 0:
func_005198D0(&actor->x,actor->x,actor->y);
SlgMapPointToScreen(pos,&actor->x);
SlgSetAnimeBank(actor->anime,0);
actor->anime->flags=1;
actor->state=1;
SlgRestartActorAnime(actor,4);
case 1:
SlgMoveAnime(actor->anime->handle,pos);
SlgSetAnimeHandleDepth(actor->anime->handle,actor->anime->depth-actor->unitType+0x50);
if(SlgIsAnimeFinished(actor->anime)){
SlgSetAnimeBank(actor->anime,1);
actor->anime->flags=0;
actor->state=2;
SlgRestartActorAnime(actor,4);
}
break;
case 2:
SlgSetAnimePos(actor->anime,pos);
SlgMoveAnime(actor->anime->handle,pos);
SlgSetAnimeHandleDepth(actor->anime->handle,actor->anime->depth-actor->unitType+0x50);
break;
case 3:
StopAnime(&actor->anime->handle);
break;
}}

/* The Flower Division placed at their starts (D_0054C774 by the character func_00519870 gives), a background over
   them, sound 2, then EVS23110.BIN's lines, and the units of D_0054CB94 walk off one by one (to D_0054CB78) and go,
   but for one (unit 2, or 1). */
void Map23Event105(void)
{
/* (the game's C declared these with short parameters: they decide the pushes) */
SlgActor* FindUnitActor(int side, short unit);
int EventWalkUnit(EventWalk* walk, int side, short unit, short x, short y, int speed);
short cnt;short pt[2];
short i,v;
int k;EventWalk** o;
switch(g_eventStep){
case 0:{
short n,s;
EventPlaceUnits(0x1d);
ClearEventActorFlags(0x1d,0x80);
func_004CF4B0(FindEventActor(0x1d));
if(func_00519870()==2)func_004CF4B0(FindUnitActor(0,1));
else func_004CF4B0(FindUnitActor(0,2));
EventPlayMusic(0x1a);
func_004CE9F0(0x4f100);
s=func_00519870();
n=0;
for(i=0;i<=6;i++){
SlgSnapToCellHeight(pt,D_0054C774[s][i][2]*2,D_0054C774[s][i][3]*2);
g_map23Event105Units[i]=FindUnitActor(0,i);
g_map23Event105Units[i]->x=pt[0]<<16;
g_map23Event105Units[i]->y=pt[1]<<16;
if(g_map23Event105Units[i]->x==0){EventDeleteActor(FindUnitActor(0,i));g_map23Event105Units[i]=0;}
else{SlgTurnActor(g_map23Event105Units[i],2);SlgSetActorState(g_map23Event105Units[i],0);g_map23Event105Placed[n++]=i;}
}
g_map23Event105Placed[n]=-1;
o=g_map23Event105Walks;for(k=7;k!=0;k--)*o++=NewEventWalk();
D_00B0DC08=NewEventWalk();
EventLoadBgAt(300,0x140,0xf0);
EventSetBgAlpha(0x10100);
g_eventStep=1;
return;}
case 1:
if(EventLoadAll("SEBE10.ALL")==1){SlgPlaySe(0x123);D_00B02694=SlgPlaySe400(2);g_eventStep=2;return;}
break;
case 2:
if(EventFadeInFromBlack()==1){g_eventStep=3;return;}
break;
case 3:
if(EventFadeOutToWhite()==1){g_eventStep=4;return;}
break;
case 4:
D_00B0DC2C=SlgIsSeStopped();
if(D_00B0DC2C==1){
EventFreeBg();
for(i=0;g_map23Event105Placed[i]!=-1;i++){k=g_map23Event105Placed[i];SlgTurnActor(g_map23Event105Units[k],2);SlgSetActorState(g_map23Event105Units[k],0);}
g_eventStep=5;return;
}
break;
case 5:
if(EventFadeInFromWhite()==1){g_eventStep=6;return;}
break;
case 6:
if(EventLoadBin("EVS23110.BIN",0x60c0000)==1){g_eventStep=7;return;}
break;
case 7:
if(EventWait(0x3c)==1){g_eventStep=8;return;}
break;
case 8:
if(EventMessages(D_0054CB50)==1){g_eventStep=9;return;}
break;
case 9:
if(EventWait(0xf0)==1){g_eventStep=10;return;}
break;
case 10:
if(EventMessages(D_0054CB6C)==1){
D_00B0DB8C=0x10;
for(k=0;k<7;k++)D_00B026A0[k]=0;
D_00B0DB84=0;
g_eventStep=11;return;
}
break;
case 11:
if(EventWait(D_00B0DB8C)&&(v=D_0054CB94[D_00B0DB84])!=-1){
if(v!=(func_00519870()!=2)+1){D_00B026A0[v]=1;D_00B0DB8C=0x18;}
else D_00B0DB8C=1;
D_00B0DB84++;
}
cnt=0;
for(i=0;i<D_00B0DB84;i++){
v=D_0054CB94[i];
if(D_00B026A0[v]==1){
SlgSnapToCellHeight(pt,D_0054CB78[v*2]*2,(D_0054CB78+1)[v*2]*2);
if(EventWalkUnit(g_map23Event105Walks[v],0,v,pt[0],pt[1],0)==1){EventDeleteActor(g_map23Event105Units[v]);D_00B026A0[v]=0;}
}else cnt++;
}
if(D_0054CB94[D_00B0DB84]==-1&&cnt==D_00B0DB84){EventFadeOutMusic();g_eventStep=12;return;}
break;
case 12:
o=g_map23Event105Walks;for(k=7;k!=0;k--){DeleteEventWalk(*o);o++;}
DeleteEventWalk(D_00B0DC08);
SlgEventDone();
break;
}
}

/* The same for EVS23111.BIN (FAD(83)=4): D_0054CBEC's units to D_0054CBCC, unit 6 (or 2) staying. */
void Map23Event106(void)
{
/* (the game's C declared these with short parameters: they decide the pushes) */
SlgActor* FindUnitActor(int side, short unit);
int EventWalkUnit(EventWalk* walk, int side, short unit, short x, short y, int speed);
short cnt;short pt[2];
short i,v;
int k;EventWalk** o;
switch(g_eventStep){
case 0:{
short n,s;
EventPlaceUnits(0x1d);
ClearEventActorFlags(0x1d,0x80);
func_004CF4B0(FindEventActor(0x1d));
func_004CF4B0(FindUnitActor(0,2));
EventPlayMusic(0x1a);
func_004CE9F0(0x4f100);
s=func_00519870();
n=0;
for(i=0;i<=6;i++){
SlgSnapToCellHeight(pt,D_0054C774[s][i][2]*2,D_0054C774[s][i][3]*2);
g_map23Event106Units[i]=FindUnitActor(0,i);
g_map23Event106Units[i]->x=pt[0]<<16;
g_map23Event106Units[i]->y=pt[1]<<16;
if(g_map23Event106Units[i]->x==0){EventDeleteActor(FindUnitActor(0,i));g_map23Event106Units[i]=0;}
else{SlgTurnActor(g_map23Event106Units[i],2);SlgSetActorState(g_map23Event106Units[i],0);g_map23Event106Placed[n++]=i;}
}
g_map23Event106Placed[n]=-1;
o=g_map23Event106Walks;for(k=7;k!=0;k--)*o++=NewEventWalk();
D_00B026D8=NewEventWalk();
EventLoadBgAt(300,0x140,0xf0);
EventSetBgAlpha(0x10100);
g_eventStep=1;
return;}
case 1:
if(EventLoadAll("SEBE10.ALL")==1){SlgPlaySe(0x123);D_00B02688=SlgPlaySe400(2);g_eventStep=2;return;}
break;
case 2:
if(EventFadeInFromBlack()==1){g_eventStep=3;return;}
break;
case 3:
if(EventFadeOutToWhite()==1){g_eventStep=4;return;}
break;
case 4:
D_00B0DB18=SlgIsSeStopped();
if(D_00B0DB18==1){
func_00519700();
EventFreeBg();
for(i=0;g_map23Event106Placed[i]!=-1;i++){k=g_map23Event106Placed[i];SlgTurnActor(g_map23Event106Units[k],2);SlgSetActorState(g_map23Event106Units[k],0);}
g_eventStep=5;return;
}
break;
case 5:
if(EventFadeInFromWhite()==1){g_eventStep=6;return;}
break;
case 6:
if(EventLoadBin("EVS23111.BIN",0x60c0000)==1){g_eventStep=7;return;}
break;
case 7:
if(EventWait(0x3c)==1){g_eventStep=8;return;}
break;
case 8:
if(EventMessages(D_0054CBA4)==1){g_eventStep=9;return;}
break;
case 9:
if(EventWait(0xf0)==1){g_eventStep=10;return;}
break;
case 10:
if(EventMessages(D_0054CBC0)==1){
D_00B0DB2C=0x10;
for(k=0;k<7;k++)D_00B0DB68[k]=0;
D_00B02714=0;
g_eventStep=11;return;
}
break;
case 11:
if(EventWait(D_00B0DB2C)&&(v=D_0054CBEC[D_00B02714])!=-1){
if(v!=(func_00519870()!=6?6:2)){D_00B0DB68[v]=1;D_00B0DB2C=0x18;}
else D_00B0DB2C=1;
D_00B02714++;
}
cnt=0;
for(i=0;i<D_00B02714;i++){
v=D_0054CBEC[i];
if(D_00B0DB68[v]==1){
SlgSnapToCellHeight(pt,D_0054CBCC[v*2]*2,(D_0054CBCC+1)[v*2]*2);
if(EventWalkUnit(g_map23Event106Walks[v],0,v,pt[0],pt[1],0)==1){EventDeleteActor(g_map23Event106Units[v]);D_00B0DB68[v]=0;}
}else cnt++;
}
if(D_0054CBEC[D_00B02714]==-1&&cnt==D_00B02714){EventFadeOutMusic();g_eventStep=12;return;}
break;
case 12:
o=g_map23Event106Walks;for(k=7;k!=0;k--){DeleteEventWalk(*o);o++;}
DeleteEventWalk(D_00B026D8);
SlgEventDone();
break;
}
}

/* EVS23110.BIN: unit 2 walks in, the event unit 0x1D (type 29) meets it, units 0x50-0x55 appear and three of them
   (0x53-0x55) are thrown off the map in three steps of 32 frames, then a picture (239) and the stage changes (23). */
void Map23Event110(void){
/* (the game's C declared these with short parameters: they decide the pushes) */
SlgActor* FindUnitActor(int side, short unit);
int EventWalkUnit(EventWalk* walk, int side, short unit, short x, short y, int speed);

SlgActor* p;SlgAnime* q;short i;
switch(g_eventStep){
case 0:
func_004CE9F0(0x4f100);
D_00B0DB38=FindUnitActor(0,2);
D_00B0DB44=NewEventWalk();
D_00B0DB88=NewEventWalk();
g_eventStep=1;return;
case 1:
if(EventLoadBin("EVS23110.BIN",0x60c0000)==1){g_eventStep=2;return;}
break;
case 2:{short pt[2];
EventScrollTo(0x1e00000,0xc00000,0x60000);
SlgSnapToCellHeight(pt,0x308,0x180);
if(EventWalkUnit(D_00B0DB44,0,2,pt[0],pt[1],0)==1){SetEventActorFlags(0x1d,0x80);SlgPlayBgm(0x11);g_eventStep=3;return;}
break;}
case 3:{short pt[2];
SlgSnapToCellHeight(pt,0x2a8,0x1b0);
if(EventWalkUnit(D_00B0DB88,2,0x30,pt[0],pt[1],0)==1){g_eventStep=4;return;}
break;}
case 4:
if(EventMessages(D_0054CBFC)==1){SlgTurnActor(D_00B0DB38,2);SlgSetActorState(D_00B0DB38,0);g_eventStep=5;return;}
break;
case 5:
if(EventWait(0x3c)==1){g_eventStep=6;return;}
break;
case 6:
if(EventMessages(D_0054CC04)==1){D_00B0DB64=D_00B0DB38;D_00B02708=FindEventActor(0x1d);SceneStartAttack(D_00B0DB64,D_00B02708,2);g_eventStep=7;return;}
break;
case 7:
if(func_004CF4B0(D_00B0DB64)==1){ScenePlayAttack(D_00B0DB64,D_00B02708);g_eventStep=8;return;}
break;
case 8:
if(D_00B0DB64->state==0){SceneEndAttack(D_00B0DB64,D_00B02708);g_eventStep=9;return;}
break;
case 9:
if(EventMessages(D_0054CC10)==1){D_00B0DB64=FindEventActor(0x1d);D_00B02708=D_00B0DB38;SceneStartAttack(D_00B0DB64,D_00B0DB38,0);g_eventStep=0xa;return;}
break;
case 10:
if(func_004CF4B0(D_00B0DB64)==1){g_eventStep=0xb;return;}
break;
case 11:
if(EventScrollTo(0x1680000,0xc00000,0x200000)==1){ScenePlayAttack(D_00B0DB64,D_00B02708);g_eventStep=0xc;return;}
break;
case 12:
if(D_00B0DB64->state==0){SceneEndAttack(D_00B0DB64,D_00B02708);g_eventStep=0xe;return;}
break;
case 14:
if(EventLoadAll("SEBE10.ALL")==1){EventAddActorsOf(0x50,0);EventAddActorsOf(0x50,1);EventAddActorsOf(0x50,2);SlgPlaySe(0x124);g_eventStep=0xd;return;}
break;
case 13:
if(EventWait(0x3c)==1){g_eventStep=0xf;return;}
break;
case 15:
if(EventMessages(D_0054CC18)==1){EventRemoveActorsOf(0x50,0);EventRemoveActorsOf(0x50,1);EventRemoveActorsOf(0x50,2);EventAddActors(0x51);EventAddActorsOf(0x52,0);EventAddActorsOf(0x52,1);EventFadeOutMusic();SlgPlaySe(0x131);g_eventStep=0x10;return;}
break;
case 16:
if(EventWait(3)==1){
D_00B0DB38->flags&=~0x80;
if(D_00B0DB38->anime)SlgHideAnime(D_00B0DB38->anime->handle);
g_eventStep=0x11;return;}
break;
case 17:
if(EventWait(0x3c)==1){g_eventStep=0x12;return;}
break;
case 18:
if(EventMessages(D_0054CC20)==1){g_eventStep=0x13;return;}
break;
case 19:{short pt[2];
EventScrollTo(0x1c80000,0x900000,0x80000);
SlgSnapToCellHeight(pt,0x368,0x1b0);
if(EventWalkUnit(D_00B0DB88,2,0x30,pt[0],pt[1],0)==1){
FindEventActor(0x1d)->flags&=~0x80;
if(FindEventActor(0x1d)->anime)SlgHideAnime(FindEventActor(0x1d)->anime->handle);
EventRemoveActors(0x51);EventRemoveActorsOf(0x52,0);EventRemoveActorsOf(0x52,1);
EventAddActors(0x53);EventAddActors(0x54);EventAddActors(0x55);
SlgFadeToWhite(0);SlgPlaySe(0x82);g_eventStep=0x14;return;}
break;}
case 20:
if(EventWait(10)==1){SlgFadeFromWhite(0);SlgPlaySe(0x122);g_eventStep=0x15;return;}
break;
case 21:
if(EventWait(0x78)==1){g_eventStep=0x16;return;}
break;
case 22:
if(EventMessages(D_0054CC28)==1){
SlgPlaySe(0x126);g_eventStep=0x17;
p=FindEventActor(0x53);p->moveFrom[0]=p->x;p->moveFrom[1]=p->y;q=p->anime;q->userStartTime=q->userNow;
p=FindEventActor(0x54);p->moveFrom[0]=p->x;p->moveFrom[1]=p->y;q=p->anime;q->userStartTime=q->userNow;
p=FindEventActor(0x55);p->moveFrom[0]=p->x;p->moveFrom[1]=p->y;q=p->anime;q->userStartTime=q->userNow;
return;}
break;
case 23:
EventScrollTo(0x1f80000,0xc00000,0x20000);
p=FindEventActor(0x53);q=p->anime;
p->x=q->userFrames*0x300000/0x20+p->moveFrom[0];
p->y=q->userFrames*0x180000/0x20+p->moveFrom[1];
p=FindEventActor(0x54);q=p->anime;
p->x=q->userFrames*0x300000/0x20+p->moveFrom[0];
p->y=q->userFrames*0x180000/0x20+p->moveFrom[1];
p=FindEventActor(0x55);q=p->anime;
p->x=q->userFrames*0x300000/0x20+p->moveFrom[0];
p->y=q->userFrames*0x180000/0x20+p->moveFrom[1];
if(EventWait(0x20)==1){
p=FindEventActor(0x53);p->x=p->moveFrom[0]+0x300000;p->y=p->moveFrom[1]+0x180000;
p=FindEventActor(0x54);p->x=p->moveFrom[0]+0x300000;p->y=p->moveFrom[1]+0x180000;
p=FindEventActor(0x55);p->x=p->moveFrom[0]+0x300000;p->y=p->moveFrom[1]+0x180000;
SlgSeCommand(0x126,2);g_eventStep=0x18;return;}
break;
case 24:
if(EventMessages(D_0054CC34)==1){
SlgPlaySe(0x126);g_eventStep=0x19;
p=FindEventActor(0x53);p->moveFrom[0]=p->x;p->moveFrom[1]=p->y;q=p->anime;q->userStartTime=q->userNow;
p=FindEventActor(0x54);p->moveFrom[0]=p->x;p->moveFrom[1]=p->y;q=p->anime;q->userStartTime=q->userNow;
p=FindEventActor(0x55);p->moveFrom[0]=p->x;p->moveFrom[1]=p->y;q=p->anime;q->userStartTime=q->userNow;
return;}
break;
case 25:
EventScrollTo(0x2280000,0xd80000,0x20000);
p=FindEventActor(0x53);q=p->anime;
p->x=q->userFrames*0x300000/0x20+p->moveFrom[0];
p->y=q->userFrames*0x180000/0x20+p->moveFrom[1];
p=FindEventActor(0x54);q=p->anime;
p->x=q->userFrames*0x300000/0x20+p->moveFrom[0];
p->y=q->userFrames*0x180000/0x20+p->moveFrom[1];
p=FindEventActor(0x55);q=p->anime;
p->x=q->userFrames*0x300000/0x20+p->moveFrom[0];
p->y=q->userFrames*0x180000/0x20+p->moveFrom[1];
if(EventWait(0x20)==1){
p=FindEventActor(0x53);p->moveFrom[0]=p->x;p->moveFrom[1]=p->y;q=p->anime;q->userStartTime=q->userNow;
p=FindEventActor(0x54);p->moveFrom[0]=p->x;p->moveFrom[1]=p->y;q=p->anime;q->userStartTime=q->userNow;
p=FindEventActor(0x55);p->moveFrom[0]=p->x;p->moveFrom[1]=p->y;q=p->anime;q->userStartTime=q->userNow;
SlgSeCommand(0x126,2);g_eventStep=0x1a;return;}
break;
case 26:
if(EventMessages(D_0054CC40)==1){
p=FindEventActor(0x53);p->moveFrom[0]=p->x;p->moveFrom[1]=p->y;q=p->anime;q->userStartTime=q->userNow;
p=FindEventActor(0x54);p->moveFrom[0]=p->x;p->moveFrom[1]=p->y;q=p->anime;q->userStartTime=q->userNow;
p=FindEventActor(0x55);p->moveFrom[0]=p->x;p->moveFrom[1]=p->y;q=p->anime;q->userStartTime=q->userNow;
SlgPlaySe(0x126);g_eventStep=0x1b;return;}
break;
case 27:
EventScrollTo(0x2580000,0xf00000,0x20000);
p=FindEventActor(0x53);q=p->anime;
p->x=q->userFrames*0x300000/0x20+p->moveFrom[0];
p->y=q->userFrames*0x180000/0x20+p->moveFrom[1];
p=FindEventActor(0x54);q=p->anime;
p->x=q->userFrames*0x300000/0x20+p->moveFrom[0];
p->y=q->userFrames*0x180000/0x20+p->moveFrom[1];
p=FindEventActor(0x55);q=p->anime;
p->x=q->userFrames*0x300000/0x20+p->moveFrom[0];
p->y=q->userFrames*0x180000/0x20+p->moveFrom[1];
if(EventWait(0x20)==1){
p=FindEventActor(0x53);p->moveFrom[0]=p->x;p->moveFrom[1]=p->y;q=p->anime;q->userStartTime=q->userNow;
p=FindEventActor(0x54);p->moveFrom[0]=p->x;p->moveFrom[1]=p->y;q=p->anime;q->userStartTime=q->userNow;
p=FindEventActor(0x55);p->moveFrom[0]=p->x;p->moveFrom[1]=p->y;q=p->anime;q->userStartTime=q->userNow;
SlgSeCommand(0x126,2);D_00B0DB34=0x20000;g_eventStep=0x1c;return;}
break;
case 28:
EventScrollTo(0x2580000,0x2f00000,D_00B0DB34*2);
p=FindEventActor(0x53);*(SlgPoint*)&p->x=*(SlgPoint*)p->moveFrom;
p=FindEventActor(0x54);*(SlgPoint*)&p->x=*(SlgPoint*)p->moveFrom;
p=FindEventActor(0x55);*(SlgPoint*)&p->x=*(SlgPoint*)p->moveFrom;
D_00B0DB34=0x20000;
for(i=0;i<FindEventActor(0x53)->anime->userFrames;i++){
FindEventActor(0x53)->y+=D_00B0DB34;
FindEventActor(0x54)->y+=D_00B0DB34;
FindEventActor(0x55)->y+=D_00B0DB34;
if(D_00B0DB34<0x100000)D_00B0DB34+=D_00B0DB34/4;
else D_00B0DB34=0x100000;
}
if(D_00B0DB34>=0x100000&&EventFadeOutToWhite()==1){
EventRemoveActors(0x53);EventRemoveActors(0x54);EventRemoveActors(0x55);
EventLoadBgAt(0xef,0x140,0xf0);
g_slgFlags=*(unsigned*)&g_slgFlags&0xfffd|0x20;   /* (read as 32 bits: the game's) */
SlgHideActors();
g_eventStep=0x1d;return;}
break;
case 29:
if(EventFadeInFromWhite()==1){g_eventStep=0x1e;return;}
break;
case 30:
if(EventWait(0x12c)==1){g_eventStep=0x1f;return;}
break;
case 31:
if(EventFadeOutToWhite()==1){EventFreeBg();g_eventStep=0x20;return;}
break;
case 32:
if(EventFadeInFromWhite()==1){g_eventStep=0x21;return;}
break;
case 33:
DeleteEventWalk(D_00B0DB44);
DeleteEventWalk(D_00B0DB88);
SlgChangeStage(0x17);
SlgEventDone();
break;
}}

/* EVS23111.BIN: the same with unit 1 and the units 0x56-0x5B (picture 238). */
void Map23Event111(void)
{
/* (the game's C declared these with short parameters: they decide the pushes) */
SlgActor* FindUnitActor(int side, short unit);
int EventWalkUnit(EventWalk* walk, int side, short unit, short x, short y, int speed);

SlgActor* p;SlgAnime* q;short i;
switch(g_eventStep){
case 0:
func_004CE9F0(0x4f100);
D_00B0269C=FindUnitActor(0,1);
D_00B02710=NewEventWalk();
D_00B0DC04=NewEventWalk();
g_eventStep=1;return;
case 1:
if(EventLoadBin("EVS23111.BIN",0x60c0000)==1){g_eventStep=2;return;}
break;
case 2:{short pt[2];
EventScrollTo(0x1e00000,0xc00000,0x60000);
SlgSnapToCellHeight(pt,0x308,0x180);
if(EventWalkUnit(D_00B02710,0,1,pt[0],pt[1],0)==1){SetEventActorFlags(0x1d,0x80);SlgPlayBgm(0x11);g_eventStep=3;return;}
break;}
case 3:{short pt[2];
SlgSnapToCellHeight(pt,0x2a8,0x1b0);
if(EventWalkUnit(D_00B0DC04,2,0x30,pt[0],pt[1],0)==1){g_eventStep=4;return;}
break;}
case 4:
if(EventMessages(D_0054CC4C)==1){SlgTurnActor(D_00B0269C,2);SlgSetActorState(D_00B0269C,0);g_eventStep=5;return;}
break;
case 5:
if(EventWait(0x3c)==1){g_eventStep=6;return;}
break;
case 6:
if(EventMessages(D_0054CC54)==1){D_00B0DB30=D_00B0269C;D_00B0268C=FindEventActor(0x1d);SceneStartAttack(D_00B0DB30,D_00B0268C,2);g_eventStep=7;return;}
break;
case 7:
if(func_004CF4B0(D_00B0DB30)==1){ScenePlayAttack(D_00B0DB30,D_00B0268C);g_eventStep=8;return;}
break;
case 8:
if(D_00B0DB30->state==0){SceneEndAttack(D_00B0DB30,D_00B0268C);g_eventStep=9;return;}
break;
case 9:
if(EventMessages(D_0054CC60)==1){D_00B0DB30=FindEventActor(0x1d);D_00B0268C=D_00B0269C;SceneStartAttack(D_00B0DB30,D_00B0268C,0);g_eventStep=10;return;}
break;
case 10:
if(func_004CF4B0(D_00B0DB30)==1){g_eventStep=11;return;}
break;
case 11:
if(EventScrollTo(0x1680000,0xc00000,0x200000)==1){ScenePlayAttack(D_00B0DB30,D_00B0268C);g_eventStep=12;return;}
break;
case 12:
if(D_00B0DB30->state==0){SceneEndAttack(D_00B0DB30,D_00B0268C);
EventAddActorsOf(0x56,0);EventAddActorsOf(0x56,1);EventAddActorsOf(0x56,2);SlgPlaySe(0x124);g_eventStep=13;return;}
break;
case 13:
if(EventWait(0x3c)==1){g_eventStep=14;return;}
break;
case 14:
if(EventMessages(D_0054CC68)==1){
EventRemoveActorsOf(0x56,0);EventRemoveActorsOf(0x56,1);EventRemoveActorsOf(0x56,2);EventAddActors(0x57);
EventAddActorsOf(0x58,0);EventAddActorsOf(0x58,1);EventFadeOutMusic();SlgPlaySe(0x131);g_eventStep=15;return;}
break;
case 15:
if(EventWait(3)==1){
D_00B0269C->flags&=~0x80;
if(D_00B0269C->anime)SlgHideAnime(D_00B0269C->anime->handle);
g_eventStep=16;return;}
break;
case 16:
if(EventWait(0x3c)==1){g_eventStep=17;return;}
break;
case 17:
if(EventMessages(D_0054CC70)==1){g_eventStep=18;return;}
break;
case 18:{short pt[2];
EventScrollTo(0x1c80000,0x900000,0x80000);
SlgSnapToCellHeight(pt,0x368,0x1b0);
if(EventWalkUnit(D_00B0DC04,2,0x30,pt[0],pt[1],0)==1){
FindEventActor(0x1d)->flags&=~0x80;
if(FindEventActor(0x1d)->anime)SlgHideAnime(FindEventActor(0x1d)->anime->handle);
EventRemoveActors(0x57);EventRemoveActorsOf(0x58,0);EventRemoveActorsOf(0x58,1);
EventAddActors(0x59);EventAddActors(0x5a);EventAddActors(0x5b);
SlgFadeToWhite(0);SlgPlaySe(0x82);g_eventStep=19;return;}
break;}
case 19:
if(EventWait(10)==1){SlgFadeFromWhite(0);SlgPlaySe(0x122);g_eventStep=20;return;}
break;
case 20:
EventScrollTo(0x1c40000,0xA80000,0x100000);
if(EventWait(0x78)==1){g_eventStep=21;return;}
break;
case 21:
if(EventMessages(D_0054CC78)==1){
SlgPlaySe(0x126);g_eventStep=22;
p=FindEventActor(0x59);p->moveFrom[0]=p->x;p->moveFrom[1]=p->y;q=p->anime;q->userStartTime=q->userNow;
p=FindEventActor(0x5a);p->moveFrom[0]=p->x;p->moveFrom[1]=p->y;q=p->anime;q->userStartTime=q->userNow;
p=FindEventActor(0x5b);p->moveFrom[0]=p->x;p->moveFrom[1]=p->y;q=p->anime;q->userStartTime=q->userNow;
return;}
break;
case 22:
EventScrollTo(0x1f80000,0xc00000,0x20000);
p=FindEventActor(0x59);q=p->anime;
p->x=q->userFrames*0x300000/0x20+p->moveFrom[0];
p->y=q->userFrames*0x180000/0x20+p->moveFrom[1];
p=FindEventActor(0x5a);q=p->anime;
p->x=q->userFrames*0x300000/0x20+p->moveFrom[0];
p->y=q->userFrames*0x180000/0x20+p->moveFrom[1];
p=FindEventActor(0x5b);q=p->anime;
p->x=q->userFrames*0x300000/0x20+p->moveFrom[0];
p->y=q->userFrames*0x180000/0x20+p->moveFrom[1];
if(EventWait(0x20)==1){
p=FindEventActor(0x59);p->x=p->moveFrom[0]+0x300000;p->y=p->moveFrom[1]+0x180000;
p=FindEventActor(0x5a);p->x=p->moveFrom[0]+0x300000;p->y=p->moveFrom[1]+0x180000;
p=FindEventActor(0x5b);p->x=p->moveFrom[0]+0x300000;p->y=p->moveFrom[1]+0x180000;
SlgSeCommand(0x126,2);g_eventStep=23;return;}
break;
case 23:
if(EventMessages(D_0054CC84)==1){
SlgPlaySe(0x126);g_eventStep=24;
p=FindEventActor(0x59);p->moveFrom[0]=p->x;p->moveFrom[1]=p->y;q=p->anime;q->userStartTime=q->userNow;
p=FindEventActor(0x5a);p->moveFrom[0]=p->x;p->moveFrom[1]=p->y;q=p->anime;q->userStartTime=q->userNow;
p=FindEventActor(0x5b);p->moveFrom[0]=p->x;p->moveFrom[1]=p->y;q=p->anime;q->userStartTime=q->userNow;
return;}
break;
case 24:
EventScrollTo(0x2280000,0xd80000,0x20000);
p=FindEventActor(0x59);q=p->anime;
p->x=q->userFrames*0x300000/0x20+p->moveFrom[0];
p->y=q->userFrames*0x180000/0x20+p->moveFrom[1];
p=FindEventActor(0x5a);q=p->anime;
p->x=q->userFrames*0x300000/0x20+p->moveFrom[0];
p->y=q->userFrames*0x180000/0x20+p->moveFrom[1];
p=FindEventActor(0x5b);q=p->anime;
p->x=q->userFrames*0x300000/0x20+p->moveFrom[0];
p->y=q->userFrames*0x180000/0x20+p->moveFrom[1];
if(EventWait(0x20)==1){SlgSeCommand(0x126,2);g_eventStep=25;return;}
break;
case 25:
if(EventMessages(D_0054CC90)==1){
p=FindEventActor(0x59);p->moveFrom[0]=p->x;p->moveFrom[1]=p->y;q=p->anime;q->userStartTime=q->userNow;
p=FindEventActor(0x5a);p->moveFrom[0]=p->x;p->moveFrom[1]=p->y;q=p->anime;q->userStartTime=q->userNow;
p=FindEventActor(0x5b);p->moveFrom[0]=p->x;p->moveFrom[1]=p->y;q=p->anime;q->userStartTime=q->userNow;
SlgPlaySe(0x126);g_eventStep=26;return;}
break;
case 26:
EventScrollTo(0x2580000,0xf00000,0x20000);
p=FindEventActor(0x59);q=p->anime;
p->x=q->userFrames*0x300000/0x20+p->moveFrom[0];
p->y=q->userFrames*0x180000/0x20+p->moveFrom[1];
p=FindEventActor(0x5a);q=p->anime;
p->x=q->userFrames*0x300000/0x20+p->moveFrom[0];
p->y=q->userFrames*0x180000/0x20+p->moveFrom[1];
p=FindEventActor(0x5b);q=p->anime;
p->x=q->userFrames*0x300000/0x20+p->moveFrom[0];
p->y=q->userFrames*0x180000/0x20+p->moveFrom[1];
if(EventWait(0x20)==1){
p=FindEventActor(0x59);p->moveFrom[0]=p->x;p->moveFrom[1]=p->y;q=p->anime;q->userStartTime=q->userNow;
p=FindEventActor(0x5a);p->moveFrom[0]=p->x;p->moveFrom[1]=p->y;q=p->anime;q->userStartTime=q->userNow;
p=FindEventActor(0x5b);p->moveFrom[0]=p->x;p->moveFrom[1]=p->y;q=p->anime;q->userStartTime=q->userNow;
SlgSeCommand(0x126,2);D_00B02698=0x20000;g_eventStep=27;return;}
break;
case 27:
EventScrollTo(0x2580000,0x2f00000,D_00B02698*2);
p=FindEventActor(0x59);*(SlgPoint*)&p->x=*(SlgPoint*)p->moveFrom;
p=FindEventActor(0x5a);*(SlgPoint*)&p->x=*(SlgPoint*)p->moveFrom;
p=FindEventActor(0x5b);*(SlgPoint*)&p->x=*(SlgPoint*)p->moveFrom;
D_00B02698=0x20000;
for(i=0;i<FindEventActor(0x59)->anime->userFrames;i++){
FindEventActor(0x59)->y+=D_00B02698;
FindEventActor(0x5a)->y+=D_00B02698;
FindEventActor(0x5b)->y+=D_00B02698;
if(D_00B02698<0x100000)D_00B02698+=D_00B02698/4;
else D_00B02698=0x100000;
}
if(D_00B02698>=0x100000&&EventFadeOutToWhite()==1){
EventRemoveActors(0x59);EventRemoveActors(0x5a);EventRemoveActors(0x5b);
EventLoadBgAt(0xee,0x140,0xf0);
g_slgFlags=*(unsigned*)&g_slgFlags&0xfffd|0x20;   /* (read as 32 bits: the game's) */
SlgHideActors();
g_eventStep=28;return;}
break;
case 28:
if(EventFadeInFromWhite()==1){g_eventStep=29;return;}
break;
case 29:
if(EventWait(0x12c)==1){g_eventStep=30;return;}
break;
case 30:
if(EventFadeOutToWhite()==1){EventFreeBg();g_eventStep=31;return;}
break;
case 31:
if(EventFadeInFromWhite()==1){g_eventStep=32;return;}
break;
case 32:
DeleteEventWalk(D_00B02710);
DeleteEventWalk(D_00B0DC04);
SlgChangeStage(0x17);
SlgEventDone();
break;
}
}

/* func_004EAF10 was a jump table of the function before it, not a function */

/* Map 23's scene: hands its events to the SLG's event check (SlgStartEvents) and its units' procs to SetEventActorProcs,
   then (on the frame after the next) Map23StartDrift starts the drifting sprites. */
void StartMap23Events(void)
{
    void SlgStartEvents(const EventEntry* events);
    SlgStartEvents(g_map23Events);
    SetEventActorProcs((EventActorProc*)g_map23UnitProcs);
    EventDelayCall(Map23StartDrift);
}

/* Twelve fix tasks of sprite set 0x5C drifting over the map (Map23DriftTask, each its number in arg), and the one
   that sets their speed (Map23DriftSpeedTask). */
void Map23StartDrift(void)
{
  SlgTask* task;
  int i;
  i = 0;
  do {
    task = AddFixTask(1,0x5c,Map23DriftTask,0,0);
    task->arg = (char)i;
    i = i + 1;
  } while (i < 0xc);
  AddFixTask(1,0x5c,Map23DriftSpeedTask,0,0);
}

/* alignment filler the analysis took for a function: eight nop */
__declspec(naked) void func_004E8818(void)
{
__asm {
  /* nop */
  _emit 0x90
  /* nop */
  _emit 0x90
  /* nop */
  _emit 0x90
  /* nop */
  _emit 0x90
  /* nop */
  _emit 0x90
  /* nop */
  _emit 0x90
  /* nop */
  _emit 0x90
  /* nop */
  _emit 0x90
}
}

/* The drift's speed (g_map23DriftSpeed, 16.16): it rises from 12 to 24 pixels a frame over the frames (0x3333 each), stays a
   random while (up to 127 frames), falls back, stays (up to 15), and so on. g_map23DriftY is half of it, g_map23DriftX
   that times D_0054CB4C (1.732: the root of 3), the two steps of a drift along the map's 30-degree diagonal. */
void Map23DriftSpeedTask(SlgTask* task){
if(UpdateFixShown(task)){
switch(task->state){
case 0:g_map23DriftSpeed=0xc0000;task->state=3;task->startTime=task->now;g_map23DriftSpeedFrom=g_map23DriftSpeed;break;
case 1:g_map23DriftSpeed=task->frames*0x3333+g_map23DriftSpeedFrom;
if(g_map23DriftSpeed>=0x180000){task->field_10=(SlgRand()>>1)&127;g_map23DriftSpeed=0x180000;task->state=2;task->startTime=task->now;}break;
case 2:if(task->field_10<=task->frames){task->state=3;g_map23DriftSpeedFrom=g_map23DriftSpeed;task->startTime=task->now;}break;
case 3:g_map23DriftSpeed=g_map23DriftSpeedFrom-task->frames*0x3333;
if(g_map23DriftSpeed<=0xc0000){task->field_10=(SlgRand()>>1)&15;g_map23DriftSpeed=0xc0000;task->state=4;task->startTime=task->now;}break;
case 4:if(task->field_10<=task->frames)task->state=1;break;
}
g_map23DriftY=g_map23DriftSpeed>>1;g_map23DriftX=SlgFxMul(g_map23DriftY,D_0054CB4C);g_map23DriftY=g_map23DriftSpeed>>1;
}
}

/* One drifting sprite: placed at random in the view (64 pixels round it), then each frame moved back from its start
   by every frame's step so far (g_map23DriftSteps: its 480 steps, each frame's drift kept the first time); placed anew when it
   leaves the view or after 480 frames. */
void Map23DriftTask(SlgTask* task){
int a[2],r[4];FixData* fix;int i,j;int *q;
if(!UpdateFixShown(task))return;
fix=GetFixData(task);
switch(task->state){
case 0:task->state=1;break;
case 1:
for(i=0;i<480;i++){g_map23DriftSteps[task->arg*480+i][1]=-1;g_map23DriftSteps[task->arg*480+i][0]=-1;}
fix->sprite->depth=(short)0xfbbe;
a[0]=0x400000;a[1]=0x400000;GetViewRect(r,a);
fix->x=((SlgRand()>>1)%904<<16)+r[0];
fix->y=((SlgRand()>>1)%744<<16)+r[1];
task->state=2;SlgPlayAnime(fix->sprites,fix->sprite->bank,fix->sprite,4);
fix->startX=fix->x;fix->startY=fix->y;task->startTime=task->now;task->frames=0;
case 2:
a[0]=0x400000;a[1]=0x400000;GetViewRect(r,a);
if(r[0]>fix->x||r[2]<=fix->x||r[1]>fix->y||r[3]<=fix->y||task->frames>=480){task->state=1;break;}
GetFixScreenOffset(a,fix);SlgMoveAnime(fix->sprite->handle,(SlgPoint*)a);
fix->x=fix->startX;fix->y=fix->startY;
for(i=0;i<task->frames;i++){
j=task->arg*480+i;
q=&g_map23DriftSteps[j][0];if(*q<0)*q=g_map23DriftX;
j=task->arg*480+i;
q=&g_map23DriftSteps[j][1];if(*q<0)*q=g_map23DriftY;
fix->x-=g_map23DriftSteps[task->arg*480+i][0];
fix->y-=g_map23DriftSteps[task->arg*480+i][1];
}
break;
}
}
