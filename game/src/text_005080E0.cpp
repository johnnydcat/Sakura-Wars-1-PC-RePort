/* 39 functions from 0x005080E0 to 0x0050A980: map 06's battle scene (SAKURA2/MAP/MAP06; its scenes EVS06nnn) (g_map06Events; StartMap06Events starts them), its script functions first. One original object: its data is its C's. */
#include "common.h"
#include "scene.h"
#include "slg.h"

extern "C" void PlayWaitMessages(int,char*);
extern "C" void PlayUnitOutRemark(int,int,const EventLine*);
extern "C" void PlayMostTrustedRemark(int,const EventLine*);
extern "C" void PlayUnitRemark(int,int,const EventLine*);
extern "C" void PlayActorRemark(int,int,int);
extern "C" void PlayMessageAddTrust(int,int,int);
void Map06ShowActorAnime(SlgActor*,int*,unsigned short);
int SlgSetAnimeBank(...);
int SlgRestartActorAnime(...);
int SlgSetAnimeDepth(...);
int SlgSetAnimeHandleDepth(...);
extern int g_eventStep,D_00AF2390,D_00AF2584;
int SetEventActorFlags(short,int);
SlgActor *FindUnitActor(int,short),*FindEventActor(...),*FindEventActorOf(...);
int func_004CE9F0(...),ClearEventActorFlags(...),func_004CF4B0(...),EventLoadBin(...),EventAddActors(...),AddFixSprite(...),EventLoadPcm(...),NewEventWalk(...),EventFadeInFromBlack(...),Map06AddUnits(...),EventPlaySound(...),EventLoadAll(...),EventWait(...),EventScrollTo(...),Map06RemoveUnits(...),EventLoadBg(...),EventMessage(...),EventFreeBg(...),func_004CE9E0(...),SlgPlaySe(...),EventRemoveActors(...),SlgSeCommand(...),EventWalkUnit(...),SlgClearEventFlag(...),EventTurnUnit(...),EventFocusUnit(...),SlgSetActorState(...),EventMessages(...),DeleteEventWalk(...),func_004D0930(...),func_004CF320(...),EventLips(...),SlgSetEventFlag(...),SlgSetMacroVar(...),EventAddTrust(...),EventFadeOutToBlack(...),EventFadeOutMusic(...),EventDeleteUnit(...),SlgChangeStage(...),SlgPlayBgm(...);
#pragma warning(disable:4700)
/* func_0050A20C was its predecessor's jump table, not a function */
int EventMessage(int, int);
void SlgEventDone(void);

void Map06Unit50Proc(SlgActor* p,int* a);
void Map06Unit65Proc(SlgActor* p,int* a);
void Map06Unit67Proc(SlgActor* p,int* a);
void Map06Unit68Proc(SlgActor* a0, int* a1);
void Map06Event105(void);
void Map06Event156(void);
void Map06Event157();
void Map06Event160(void);
void Map06Event165();
void Map06Event190(void);
void Map06Event195(void);
void Map06Event196(void);
void Map06Event151(void);
void Map06Event153();
void Map06Event3393(int a);
void Map06Event3394(int a);
void Map06Event3396(int a);
void Map06Event3397(int a);
void Map06Event3464(int a);
void Map06Event3466(int a);
void Map06Event3467(int a);
void Map06Event3469(int a);
void Map06Event3470(int a);
void Map06Event3409(int a);
void Map06Event3410(int a);
void Map06Event3412(int a);
void Map06Event3413(int a);
void Map06Event3417(int a);
void Map06Event3418(int a);
void Map06Event3420(int a);
void Map06Event3421(int a);
void Map06Unit6FProc(SlgActor* actor, int* pos);
void EventUnitPlayOnceOnCell();
void EventUnitPlaceAndPlayOnceDepthDown();
void func_00519130();
void func_005191A0();
extern char D_0054B0E4[], D_0054B0F4[], D_0054B114[], D_0054B124[], D_0054B144[], D_0054B15C[], D_0054B16C[], D_0054B178[], D_0054B190[], D_0054B19C[], D_0054B1B4[], D_0054B1C0[], D_0054B1D8[], D_0054B1E4[], D_0054B218[], D_0054B224[], D_0054B23C[], D_0054B248[], D_0054B254[], D_0054B26C[], D_0054B27C[], D_0054B2CC[], D_0054B308[], D_0054B358[], D_0054E52C[];   /* conditions of earlier scenes */

extern unsigned short g_slgOrderCount;
/* Map06Unit50Proc's moves, by the actor's character field: 16.16 pixels a frame (down left; the odd ones twice as fast). */
SlgPoint g_map06Moves[15] = {
    {-0x20000, 0x10000}, {-0x40000, 0x20000}, {-0x20000, 0x10000}, {-0x40000, 0x20000}, {-0x20000, 0x10000}, {-0x40000, 0x20000}, {-0x20000, 0x10000}, {-0x40000, 0x20000}, {-0x20000, 0x10000}, {-0x40000, 0x20000}, {-0x20000, 0x10000}, {-0x40000, 0x20000}, {-0x20000, 0x10000}, {-0x40000, 0x20000}, {-0x20000, 0x10000},
};
short g_map06Units[16] = {
    80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 0,
};
EventLine D_00550108[4] = {
    {210, 10015}, {75, 10020}, {138, 10025}, {-1, 0},
};
EventLine D_00550118[5] = {
    {74, 10030}, {209, 10035}, {138, 10040}, {153, 10045}, {-1, 0},
};
EventLine D_0055012C[7] = {
    {11, 10070}, {213, 10075}, {114, 10080}, {11, 10085}, {11, 10090}, {149, 10095}, {-1, 0},
};
EventLine D_00550148[5] = {
    {11, 10105}, {213, 10110}, {114, 10115}, {29, 10120}, {-1, 0},
};
EventLine D_0055015C[4] = {
    {11, 10132}, {114, 10115}, {29, 10120}, {-1, 0},
};
short D_0055016C[6] = {
    0, 1, 2, 3, 5, 6,
};
short D_00550178[6] = {
    0, 1, 2, 3, 5, 6,
};
EventLine D_00550184[3] = {
    {239, 10205}, {239, 10210}, {-1, 0},
};
EventLine D_00550190[8] = {
    {15, 10220}, {33, 10225}, {78, 10230}, {114, 10235}, {150, 10250}, {213, 10245}, {141, 10240}, {-1, 0},
};
EventLine D_005501B0[5] = {
    {284, 10255}, {282, 10260}, {239, 10266}, {11, 10270}, {-1, 0},
};
EventLine D_005501C4[3] = {
    {29, 10185}, {148, 10190}, {-1, 0},
};
EventLine D_005501D0[5] = {
    {11, 10305}, {11, 10310}, {11, 10315}, {11, 10320}, {-1, 0},
};
EventLine D_005501E4[6] = {
    {282, 60090}, {282, 60100}, {282, 60110}, {282, 60120}, {282, 60125}, {-1, 0},
};
EventLine D_005501FC[3] = {
    {13, 60210}, {283, 60244}, {-1, 0},
};
EventLine D_00550208[3] = {
    {75, 60221}, {283, 60222}, {-1, 0},
};
EventLine D_00550214[3] = {
    {111, 60231}, {283, 60232}, {-1, 0},
};
EventLine D_00550220[3] = {
    {13, 60243}, {283, 60244}, {-1, 0},
};
EventLine D_0055022C[3] = {
    {210, 60251}, {283, 60252}, {-1, 0},
};
EventLine D_00550238[3] = {
    {138, 60261}, {283, 60262}, {-1, 0},
};
EventLine D_00550244[3] = {
    {13, 60270}, {284, 60271}, {-1, 0},
};
EventLine D_00550250[7] = {
    {110, 60000}, {209, 60010}, {11, 60020}, {209, 60030}, {209, 60040}, {11, 60081}, {-1, 0},
};
void (*g_map06UnitProcs[35])() = {
    (void (*)())Map06Unit50Proc,
    (void (*)())Map06Unit50Proc,
    (void (*)())Map06Unit50Proc,
    (void (*)())Map06Unit50Proc,
    (void (*)())Map06Unit50Proc,
    (void (*)())Map06Unit50Proc,
    (void (*)())Map06Unit50Proc,
    (void (*)())Map06Unit50Proc,
    (void (*)())Map06Unit50Proc,
    (void (*)())Map06Unit50Proc,
    (void (*)())Map06Unit50Proc,
    (void (*)())Map06Unit50Proc,
    (void (*)())Map06Unit50Proc,
    (void (*)())Map06Unit50Proc,
    (void (*)())Map06Unit50Proc,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())EventUnitPlaceAndPlayOnceDepthDown,
    (void (*)())Map06Unit65Proc,
    (void (*)())Map06Unit65Proc,
    (void (*)())Map06Unit67Proc,
    (void (*)())Map06Unit68Proc,
    (void (*)())func_00519130,
    (void (*)())func_00519130,
    (void (*)())func_00519130,
    (void (*)())func_00519130,
    (void (*)())func_00519130,
    (void (*)())func_00519130,
    (void (*)())Map06Unit6FProc,
    (void (*)())EventUnitPlayOnceOnCell,
    (void (*)())func_005191A0,
    (void (*)())func_005191A0,
};
/* (the conditions are char arrays: see text_004E1350) */
char D_005502F8[] = "HGU(GBO,UGK,0);";
char D_00550308[] = "F(400)|F(402)|F(403)|F(405)|F(406);";
char D_0055032C[] = "(T()>15)|NG(GZA);";
const short D_00524B58[14] = {
    960, 624, 1008, 608, 1008, 648, 1064, 624, 36, 2029, 36, 2027, 31, 2028,
};
const EventLine D_00524B74[3] = {
    {81, 2051}, {81, 2049}, {76, 2050},
};
const EventLine D_00524B80[6] = {
    {117, 2073}, {117, 2071}, {112, 2072}, {153, 2097}, {153, 2095}, {153, 2096},
};
const EventLine D_00524B98[3] = {
    {144, 2142}, {144, 2140}, {144, 2141},
};
const EventLine D_00524BA4[3] = {
    {216, 2119}, {216, 2117}, {216, 2118},
};
const EventLine D_00524BB0[19] = {
    {0, 0}, {0, 0}, {30, 2025}, {30, 2026}, {75, 2047}, {75, 2048}, {111, 2069}, {111, 2070}, {147, 2093},
    {147, 2094}, {210, 2115}, {210, 2116}, {138, 2138}, {138, 2139}, {36, 2023}, {30, 2022}, {29, 2019},
    {29, 2020}, {29, 2021},
};
const EventLine D_00524BFC[5] = {
    {81, 2045}, {75, 2044}, {74, 2041}, {75, 2042}, {74, 2043},
};
const EventLine D_00524C10[10] = {
    {117, 2067}, {111, 2066}, {110, 2063}, {110, 2064}, {110, 2065}, {150, 2091}, {147, 2090}, {146, 2087},
    {146, 2088}, {146, 2089},
};
const EventLine D_00524C38[5] = {
    {216, 2113}, {210, 2112}, {209, 2109}, {209, 2110}, {209, 2111},
};
const EventLine D_00524C4C[5] = {
    {144, 2136}, {138, 2135}, {137, 2132}, {137, 2133}, {137, 2134},
};
const EventEntry g_map06Events[28] = {
    {6105, 0x8000, "", "", {105, 0}, "", {105, 0}, {0, 0}, Map06Event105},
    {6151, 0x8, "", D_0054B358, {151, 0}, "", {151, 0}, {0, 0}, Map06Event151},
    {6153, 0x8000, D_0054E52C, "", {153, 0}, "", {153, 0}, {0, 0}, Map06Event153},
    {6156, 0x8000, "", D_0055032C, {159, 0}, "", {159, 0}, {0, 0}, Map06Event156},
    {6157, 0x8000, "", D_0054B308, {157, 0}, "", {157, 0}, {0, 0}, Map06Event157},
    {6160, 0x8000, "", D_00550308, {0, 0}, "", {160, 0}, {0, 0}, Map06Event160},
    {6165, 0x8000, "", D_0054B2CC, {165, 159}, "", {165, 0}, {0, 0}, Map06Event165},
    {6190, 0x8000, "", D_005502F8, {0, 0}, "", {190, 0}, {0, 0}, Map06Event190},
    {6195, 0x2, "", D_0054B27C, {157, 0}, "", {0, 0}, {0, 0}, Map06Event195},
    {6196, 0x2, "", D_0054B26C, {0, 0}, "", {0, 0}, {0, 0}, Map06Event196},
    {3393, 0x8000, "", D_0054B248, {501, 0}, D_0054B254, {501, 0}, {0, 0}, (void (*)())Map06Event3393},
    {3394, 0x8000, "", D_0054B23C, {502, 0}, D_0054B254, {502, 0}, {0, 0}, (void (*)())Map06Event3394},
    {3396, 0x8000, "", D_0054B224, {504, 0}, D_0054B254, {504, 0}, {0, 0}, (void (*)())Map06Event3396},
    {3397, 0x8000, "", D_0054B218, {505, 0}, D_0054B254, {505, 0}, {0, 0}, (void (*)())Map06Event3397},
    {3409, 0x4, "", D_0054B1E4, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map06Event3409},
    {3410, 0x4, "", D_0054B1D8, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map06Event3410},
    {3412, 0x4, "", D_0054B1C0, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map06Event3412},
    {3413, 0x4, "", D_0054B1B4, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map06Event3413},
    {3417, 0x10, "", D_0054B19C, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map06Event3417},
    {3418, 0x10, "", D_0054B190, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map06Event3418},
    {3420, 0x10, "", D_0054B178, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map06Event3420},
    {3421, 0x10, "", D_0054B16C, {0, 0}, "", {0, 0}, {0, 0}, (void (*)())Map06Event3421},
    {3464, 0x8, "", D_0054B15C, {0, 0}, D_0054B144, {0, 0}, {0, 0}, (void (*)())Map06Event3464},
    {3466, 0x8, "", D_0054B124, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map06Event3466},
    {3467, 0x8, "", D_0054B114, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map06Event3467},
    {3469, 0x8, "", D_0054B0F4, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map06Event3469},
    {3470, 0x8, "", D_0054B0E4, {0, 0}, D_0054B254, {0, 0}, {0, 0}, (void (*)())Map06Event3470},
    {0, 0, 0, 0, {0, 0}, 0, {0, 0}, {0, 0}, 0},
};

int D_00B19DA0 = 0;
int D_00B19DA4 = 0;
SlgActor* D_00B19DA8[3] = {0};   /* Map06Event105's actors 2, 5 and 6 (for func_004D0930) */
int D_00B19DB4 = 0;
int g_map06WalkUnit6 = 0;
int g_map06WalkUnit5 = 0;
int D_00B19DC0 = 0;
int g_map06WalkUnit2 = 0;
int D_00B19DC8 = 0;
int D_00B19DCC = 0;
int D_00B19DD0 = 0;
int D_00B19DD4 = 0;
short D_00B19DD8 = 0;
int D_00B19DDC = 0;
int D_00B19DE0 = 0;   /* (nothing refers to it by its address) */
int g_map06Event190WalkUnit1 = 0;
int D_00B19DE8 = 0;
int D_00B19DEC = 0;
int D_00B19DF0 = 0;
unsigned char D_00B19DF4 = 0;
char D_00B19DF5 = 0;   /* (nothing refers to it by its address) */
short D_00B19DF6 = 0;   /* (nothing refers to it by its address) */
int D_00B19DF8 = 0;   /* (nothing refers to it by its address) */
int g_map06WalkUnit1 = 0;
int D_00B19E00 = 0;
int D_00B19E04 = 0;   /* (nothing refers to it by its address) */
int D_00B19E08 = 0;
int D_00B19E0C = 0;
unsigned char D_00B19E10 = 0;
int D_00B19E14 = 0;
int D_00B19E18 = 0;
int D_00B19E1C = 0;
SlgActor* D_00B19E20 = 0;
int D_00B19E24 = 0;
int g_map06WalkUnit4 = 0;
short D_00B19E2C = 0;
int g_map06Event190WalkUnit4 = 0;
int D_00B19E34 = 0;
SlgActor* D_00B19E38[3] = {0};   /* Map06Event105's actor 0x18 and the two of 0xE (for func_004D0930) */
int D_00B19E44 = 0;   /* (nothing refers to it by its address) */
int D_00B19E48 = 0;
int D_00B19E4C = 0;
int g_map06WalkUnit0 = 0;
int D_00B19E54 = 0;
SlgActor* D_00B19E58 = 0;
SlgActor* D_00B19E5C = 0;
int D_00B19E60 = 0;
int D_00B19E64 = 0;
int D_00B19E68 = 0;
int D_00B19E6C[3] = {0};   /* (nothing refers to it by its address) */
int D_00B19E78 = 0;
int D_00B19E7C = 0;   /* (nothing refers to it by its address) */
int D_00B19E80 = 0;
int D_00B19E84[3] = {0};   /* (nothing refers to it by its address) */

void Map06Unit50Proc(SlgActor* p,int* a) {
int EventPlaceActor(...),SlgRestartActorAnime(...),SlgMoveAnime(...);

SlgAnime* obj=p->anime;
switch(p->state) {
case 0:
obj->flags&=0xfd;
EventPlaceActor(p);
p->state=1;
SlgRestartActorAnime(p,4);
SlgMoveAnime(obj->handle,a);
obj->userStartTime=obj->userNow;
p->moveFrom[0]=p->x;
p->moveFrom[1]=p->y;
break;
case 1:
SlgMoveAnime(obj->handle,a);
p->x=g_map06Moves[p->character].x* obj->userFrames+p->moveFrom[0];
p->y=g_map06Moves[p->character].y* obj->userFrames+p->moveFrom[1];
EventPlaceActor(p);
break;
}
}

void Map06Unit65Proc(SlgActor* p,int* a){
int SlgSetAnimeFlags(...),SlgRestartActorAnime(...),SlgSetAnimeHandleDepth(...),SlgMoveAnime(...),GetGameTime(...),StopAnime(...);

SlgAnime* obj=p->anime;int t,i;
switch(p->state){
case 0:SlgSetAnimeFlags(obj,0);SlgRestartActorAnime(p,4);D_00B19E2C=-((p->y/2)>>16);p->state=1;
case 1:obj->field_1E=1;obj->depth=D_00B19E2C;SlgSetAnimeHandleDepth(obj->handle,(int)D_00B19E2C);SlgMoveAnime(obj->handle,a);
if(D_00B19DF4==1){D_00B19E60=0x4000;p->state=2;D_00B19E08=D_00B19E60;p->moveFrom[0]=p->x;p->moveFrom[1]=p->y;p->moveStart=GetGameTime();}break;
case 2:
t=GetGameTime()>=p->moveStart?GetGameTime()-p->moveStart:GetGameTime()-p->moveStart;t=t*60/1000;
p->x=p->moveFrom[0];p->y=p->moveFrom[1];D_00B19E60=D_00B19E08;
for(i=0;i<t;++i){
D_00B19E60+=128;
if(D_00B19E60>=32768){D_00B19E60=32768;p->moveFrom[0]=p->x;p->state=3;p->moveFrom[1]=p->y;p->moveStart=GetGameTime();}
p->y+=D_00B19E60;
}
case 3:
if(p->state==3){
t=GetGameTime()>=p->moveStart?GetGameTime()-p->moveStart:GetGameTime()-p->moveStart;
p->y=t*60/1000*D_00B19E60+p->moveFrom[1];
}
obj->depth=D_00B19E2C;SlgSetAnimeHandleDepth(obj->handle,(int)D_00B19E2C);SlgMoveAnime(obj->handle,a);
if(p->y>0x2980000){StopAnime(&obj->handle);D_00B19DF4=0;p->state=4;}
}
}
void Map06Unit67Proc(SlgActor* p,int* a) {
    int SlgSetAnimeBank(...); int SlgRestartActorAnime(...); int SlgSetAnimeHandleDepth(...); int SlgMoveAnime(...); int SlgScaleAnime(...); int GetGameTime(...); SlgAnime* obj=p->anime; int ticks,i;
 switch(p->state) {
 case 0: SlgSetAnimeBank(obj,1); D_00B19DD8=1-(short)((p->y/2)>>16); p->state=1;
 case 1: if(D_00B19E10==1) {SlgRestartActorAnime(p,4); D_00B19E64=8192; D_00B19DE8=256; D_00B19DEC=256; p->state=2; D_00B19DA0=D_00B19DE8; D_00B19DA4=D_00B19DEC; D_00B19DD0=D_00B19E64; p->moveStart=GetGameTime(); SlgScaleAnime(obj->handle,&D_00B19DE8);} break;
 case 2: obj->field_1E=1; obj->depth=D_00B19DD8; SlgSetAnimeHandleDepth(obj->handle,(int)D_00B19DD8); SlgMoveAnime(obj->handle,a); SlgScaleAnime(obj->handle,&D_00B19DE8);
 ticks=GetGameTime()>=p->moveStart?GetGameTime()-p->moveStart:GetGameTime()-p->moveStart;
 ticks=ticks*60/1000; D_00B19DEC=D_00B19DA4; D_00B19DE8=D_00B19DA0; D_00B19E64=D_00B19DD0;
 for(i=0;i<ticks;++i) {D_00B19DE8+=D_00B19E64;D_00B19DEC+=D_00B19E64; if(D_00B19DE8>=65536) {D_00B19DE8-=D_00B19E64;D_00B19DEC-=D_00B19E64;SlgScaleAnime(obj->handle,&D_00B19DE8);p->state=3;D_00B19E10=2;return;}D_00B19E64-=256;} break;
 case 3: obj->depth=D_00B19DD8;SlgSetAnimeHandleDepth(obj->handle,(int)D_00B19DD8);Map06ShowActorAnime(p,a,1);if(D_00B19E10==3){p->state=4;D_00B19DA0=D_00B19DE8;D_00B19DA4=D_00B19DEC;D_00B19DD0=D_00B19E64;p->moveStart=GetGameTime();}break;
 case 4: obj->field_1E=1;obj->depth=D_00B19DD8;SlgMoveAnime(obj->handle,a);SlgScaleAnime(obj->handle,&D_00B19DE8);
 ticks=GetGameTime()>=p->moveStart?GetGameTime()-p->moveStart:GetGameTime()-p->moveStart;
 ticks=ticks*60/1000;D_00B19DEC=D_00B19DA4;D_00B19E64=D_00B19DD0;D_00B19DE8=D_00B19DA0;
 for(i=0;i<ticks;++i){D_00B19DE8-=D_00B19E64;D_00B19DEC-=D_00B19E64;D_00B19E64+=256;if(D_00B19E64<=0)D_00B19E64=256;if(D_00B19DE8<=256){p->state=5;D_00B19E10=4;break;}}break;
 }
}

/* Sets the actor's anime's field_1E (unclear) and moves its handle to pos. */
void Map06ShowActorAnime(SlgActor* actor, int* pos, unsigned short field1E)
{
  int SlgMoveAnime(...);
  SlgAnime* anime = actor->anime;
  anime->field_1E = field1E;
  SlgMoveAnime(anime->handle,pos);
}

void Map06Unit68Proc(SlgActor* a0, int* a1) {
    int Map06PlayActorAnime(...);
    Map06PlayActorAnime(a0, a1, 2, 3);
}
void Map06PlayActorAnime(SlgActor* p,int* a,int b,int c) {
SlgAnime* obj=p->anime;
switch(p->state) { case 0: SlgSetAnimeBank(obj,b); SlgRestartActorAnime(p,4); p->state=1; case 1: SlgSetAnimeDepth(obj,&p->x); --obj->depth; SlgSetAnimeHandleDepth(obj->handle,(int)obj->depth); Map06ShowActorAnime(p,a,c); }
}
void Map06Event105(void)
{
  switch(g_eventStep) {
  case 0:
    func_004CE9F0(0x4f100);
    D_00B19E24 = 0;
    do {
      ClearEventActorFlags(D_00B19E24,0x80);
    } while (++D_00B19E24 <= 6);
    g_eventStep = 1;
    break;
  case 1:
    if (func_004CF4B0(FindEventActor(4)) == 1) { g_eventStep = 2; return; }
    break;
  case 2:
    if (EventLoadBin("EVS06105.BIN",0x60cd000) == 1) {
      D_00B19DF4 = 0;
      D_00B19E10 = 0;
      EventAddActors(0x65);
      EventAddActors(0x66);
      EventAddActors(0x67);
      EventAddActors(0x68);
      g_map06WalkUnit1 = 0;
      g_map06WalkUnit0 = 0;
      g_map06WalkUnit2 = 0;
      g_map06WalkUnit6 = 0;
      g_map06WalkUnit5 = 0;
      g_map06WalkUnit4 = 0;
      D_00B19E0C = AddFixSprite(0,0x72,0xfc800000,0x2000000);
      EventLoadPcm("PEOPLE2.PCM");
      g_eventStep = 3;
      return;
    }
    break;
  case 3:
    D_00B19E24 = 0;
    if (g_map06WalkUnit4 == 0) { D_00B19E24 = 1; g_map06WalkUnit4 = NewEventWalk(); }
    if (g_map06WalkUnit5 == 0) { D_00B19E24 = D_00B19E24 + 1; g_map06WalkUnit5 = NewEventWalk(); }
    if (g_map06WalkUnit6 == 0) { D_00B19E24 = D_00B19E24 + 1; g_map06WalkUnit6 = NewEventWalk(); }
    if (g_map06WalkUnit2 == 0) { D_00B19E24 = D_00B19E24 + 1; g_map06WalkUnit2 = NewEventWalk(); }
    if (g_map06WalkUnit0 == 0) { D_00B19E24 = D_00B19E24 + 1; g_map06WalkUnit0 = NewEventWalk(); }
    if (g_map06WalkUnit1 == 0) { D_00B19E24 = D_00B19E24 + 1; g_map06WalkUnit1 = NewEventWalk(); }
    if (D_00B19E24 == 0) { g_eventStep = 4; return; }
    break;
  case 4:
    if (EventLoadPcm("PEOPLE2.PCM") == 1) {
      EventFadeInFromBlack();
      Map06AddUnits();
      EventPlaySound(0x136);
      EventLoadAll("SEBE04.ALL");
      g_eventStep = 5;
      return;
    }
    break;
  case 5:
    if (EventWait(0x78) == 1) { g_eventStep = 6; return; }
    break;
  case 6:
    if (EventFadeInFromBlack() == 1) { g_eventStep = 7; return; }
    break;
  case 7:
    if (EventLoadAll("SEBE04.ALL") == 1) { g_eventStep = 8; return; }
    break;
  case 8:
    if (EventScrollTo(0x5080000,0x580000,0x80000) == 1) {
      Map06RemoveUnits();
      EventLoadBg(0xcc);
      g_eventStep = 9;
      return;
    }
    break;
  case 9:
    if (EventMessage(0x11c,0xbdd) == 1) { g_eventStep = 10; return; }
    break;
  case 10:
    if (EventMessage(0x119,0xd12) == 1) { EventFreeBg(); func_004CE9E0(0x67); g_eventStep = 0xb; return; }
    break;
  case 0xb:
    if (EventWait(0x1e) != 0) { g_eventStep = 0xc; return; }
    break;
  case 0xc:
    D_00B19E10 = 1;
    SlgPlaySe(0xea);
    g_eventStep = 0xd;
    return;
  case 0xd:
    if (D_00B19E10 == 2) { SlgPlaySe(0xeb); g_eventStep = 0xe; return; }
    break;
  case 0xe:
    D_00B19DF4 = 1;
    g_eventStep = 0xf;
    return;
  case 0xf:
    if (D_00B19DF4 == 0) { g_eventStep = 0x10; return; }
    break;
  case 0x10:
    D_00B19E10 = 3;
    g_eventStep = 0x11;
    return;
  case 0x11:
    if (D_00B19E10 == 4) {
      SlgSeCommand(0xeb,2);
      EventRemoveActors(0x65);
      EventRemoveActors(0x66);
      EventRemoveActors(0x67);
      EventRemoveActors(0x68);
      g_eventStep = 0x12;
      return;
    }
    break;
  case 0x12:
    if (EventWait(0x3c) == 1) { SetEventActorFlags(4,0x80); g_eventStep = 0x13; return; }
    break;
  case 0x13:
    if (EventWalkUnit(g_map06WalkUnit4,0,4,0x5a8,0x1a8,0) == 1) { g_eventStep = 0x14; return; }
    break;
  case 0x14:
    if (EventWait(0x3c) == 1) { g_eventStep = 0x15; return; }
    break;
  case 0x15:
    if (EventMessage(0x94,0x2715) == 1) {
      D_00B19E38[0] = FindEventActor(0x18);
      D_00B19E38[1] = FindEventActorOf(0xe,0x100);
      D_00B19E38[2] = FindEventActorOf(0xe,0x200);
      D_00AF2390 = 1;
      g_eventStep = 0x16;
      return;
    }
    break;
  case 0x16:
    D_00B19E20 = FindEventActor(4);
    if (func_004D0930(D_00B19E20,D_00B19E38,1) == 1) { g_eventStep = 0x17; return; }
    break;
  case 0x17:
    if (EventWait(0x78) == 1) { SlgClearEventFlag(199); g_eventStep = 0x18; return; }
    break;
  case 0x18:
    if (EventMessage(0x119,0x271a) == 1) { EventTurnUnit(4,2); g_eventStep = 0x19; return; }
    break;
  case 0x19:
    EventFocusUnit(0,4);
    if (EventWalkUnit(g_map06WalkUnit4,0,4,0x4b8,0x220,0) == 1) { g_eventStep = 0x1a; return; }
    break;
  case 0x1a:
    EventFocusUnit(0,4);
    if (EventWalkUnit(g_map06WalkUnit4,0,4,0x368,0x2c8,0) == 1) {
      D_00B19E24 = 0;
      do {
        if (D_00B19E24 != 4) ClearEventActorFlags(D_00B19E24,0x80);
      } while (++D_00B19E24 <= 6);
      g_eventStep = 0x1b;
      return;
    }
    break;
  case 0x1b:
    EventFocusUnit(0,4);
    if (EventWalkUnit(g_map06WalkUnit4,0,4,0x248,0x358,0) == 1) { D_00B19E1C = 0; g_eventStep = 0x1c; return; }
    break;
  case 0x1c:
    if (EventScrollTo(0,0x3000000,0x80000) == 1) { g_eventStep = 0x1d; return; }
    break;
  case 0x1d:
    SlgPlaySe(0x86);
    EventAddActors(0x5f);
    EventAddActors(0x60);
    EventAddActors(0x61);
    EventAddActors(0x62);
    EventAddActors(0x63);
    EventAddActors(0x64);
    SlgPlayBgm(5);
    g_eventStep = 0x1e;
    return;
  case 0x1e:
    if (EventWait(0xf) == 1) { g_eventStep = 0x1f; return; }
    break;
  case 0x1f:
    D_00B19E24 = 0;
    do {
      SetEventActorFlags(D_0055016C[D_00B19E24],0x80);
      D_00B19E20 = FindUnitActor(0,D_00550178[D_00B19E24]);
      SlgSetActorState(D_00B19E20,0);
    } while (++D_00B19E24 < 6);
    g_eventStep = 0x20;
    return;
  case 0x20:
    if (EventWait(0x4b) == 1) {
      EventRemoveActors(0x5f);
      EventRemoveActors(0x60);
      EventRemoveActors(0x61);
      EventRemoveActors(0x62);
      EventRemoveActors(0x63);
      EventRemoveActors(0x64);
      g_eventStep = 0x21;
      return;
    }
    break;
  case 0x21:
    if (EventMessages(D_00550108) == 1) { EventLoadPcm("AURA.PCM"); g_eventStep = 0x22; return; }
    break;
  case 0x22:
    if (EventWalkUnit(g_map06WalkUnit4,0,4,0xfa,0x400,0) == 1) { g_eventStep = 0x23; return; }
    break;
  case 0x23:
    if (EventWait(0x1e) == 1) { g_eventStep = 0x24; return; }
    break;
  case 0x24:
    D_00B19E24 = 3;
    if (EventWalkUnit(g_map06WalkUnit5,0,5,200,0x420,1) == 1) D_00B19E24--;
    if (EventWalkUnit(g_map06WalkUnit6,0,6,0xc0,0x3f0,1) == 1) D_00B19E24--;
    if (EventWalkUnit(g_map06WalkUnit2,0,2,0x120,0x418,1) == 1) D_00B19E24--;
    if (D_00B19E24 == 0) { g_eventStep = 0x25; return; }
    break;
  case 0x25:
    EventTurnUnit(6,1);
    EventTurnUnit(2,3);
    g_eventStep = 0x29;
    return;
  case 0x29:
    if (EventMessages(D_00550118) == 1) { g_eventStep = 0x26; return; }
    break;
  case 0x26:
    if (EventLoadPcm("AURA.PCM") == 1) {
      EventPlaySound(0x132);
      EventAddActors(0x6e);
      D_00B19E78 = 0x96;
      g_eventStep = 0x27;
      return;
    }
    break;
  case 0x27:
    D_00B19DA8[0] = FindEventActor(2);
    D_00B19DA8[1] = FindEventActor(5);
    D_00B19DA8[2] = FindEventActor(6);
    g_eventStep = 0x28;
  case 0x28:
    if (EventWait(D_00B19E78) == 1) EventRemoveActors(0x6e);
    D_00B19E20 = FindEventActor(4);
    if (func_004D0930(D_00B19E20,D_00B19DA8,3) == 1) { EventRemoveActors(0x6e); g_eventStep = 0x2a; return; }
    break;
  case 0x2a:
    if (EventMessage(0x4e,0x2742) == 1) { D_00AF2390 = 0; g_eventStep = 0x2c; return; }
    break;
  case 0x2c:
    EventScrollTo(0,0x2a80000,0x80000);
    if (EventWalkUnit(g_map06WalkUnit4,0,4,0x180,0x300,0) == 1) { EventTurnUnit(4,1); g_eventStep = 0x2d; return; }
    break;
  case 0x2d:
    if (EventScrollTo(0,0x2a80000,0x80000) != 0) { g_eventStep = 0x2e; return; }
    break;
  case 0x2e:
    if (EventMessage(0x72,0x2747) == 1) { g_eventStep = 0x2f; return; }
    break;
  case 0x2f:
    if (func_004CF320() == 1) { g_eventStep = 0x30; return; }
    break;
  case 0x30:
    if (EventLips(0x274c,0x78) == 1) {
      SlgSetEventFlag(0x197);
      SlgSetMacroVar(0x47,1);
      if (D_00AF2584 == 1) { SlgClearEventFlag(0x197); SlgSetMacroVar(0x47,0); g_eventStep = 0x31; return; }
      g_eventStep = (D_00AF2584 == 2) ? 0x39 : 0x40;
      return;
    }
    break;
  case 0x31:
    if (EventMessages(D_0055012C) == 1) { SlgPlaySe(0x14); EventAddTrust(4,5); g_eventStep = 0x32; return; }
    break;
  case 0x32:
    if (EventWalkUnit(g_map06WalkUnit4,0,4,0x60,0x270,0) == 1) { g_eventStep = 0x33; return; }
    break;
  case 0x33:
    if (EventWalkUnit(g_map06WalkUnit0,0,0,0x180,0x300,1) == 1) { g_eventStep = 0x34; return; }
    break;
  case 0x34:
    if (EventWalkUnit(g_map06WalkUnit0,0,0,0x90,0x288,1) == 1) { g_eventStep = 0x36; return; }
    break;
  case 0x36:
    if (EventMessage(0x1d,0x2774) == 1) { g_eventStep = 0x37; return; }
    break;
  case 0x37:
    if (EventWalkUnit(g_map06WalkUnit1,0,1,0x180,0x300,1) == 1) { g_eventStep = 0x38; return; }
    break;
  case 0x38:
    if (EventWalkUnit(g_map06WalkUnit1,0,1,0xc0,0x2a0,1) == 1) { EventFadeOutMusic(); g_eventStep = 0x35; return; }
    break;
  case 0x35:
    if (EventFadeOutToBlack() == 1) { g_eventStep = 0x41; SlgChangeStage(0x14); return; }
    break;
  case 0x39:
    if (EventMessages(D_00550148) == 1) { g_eventStep = 0x3a; return; }
    break;
  case 0x3a:
    EventAddTrust(4,0xfffffffb);
    SlgPlaySe(0x15);
    g_eventStep = 0x3b;
  case 0x3b:
    if (EventMessage(0x95,0x278d) == 1) { g_eventStep = 0x3c; return; }
    break;
  case 0x3c:
    if (EventWalkUnit(g_map06WalkUnit4,0,4,0x60,0x270,0) == 1) { g_eventStep = 0x3d; return; }
    break;
  case 0x3d:
    if (EventMessage(0x1d,0x2792) == 1) { g_eventStep = 0x3e; return; }
    break;
  case 0x3e:
    if (EventWalkUnit(g_map06WalkUnit1,0,1,0x180,0x300,1) == 1) { g_eventStep = 0x3f; return; }
    break;
  case 0x3f:
    if (EventWalkUnit(g_map06WalkUnit1,0,1,0xc0,0x2a0,1) == 1) {
      D_00B19E20 = FindUnitActor(0,4);
      D_00B19E20->flags = D_00B19E20->flags & 0xfffffe7f;
      D_00B19E20->unit.hp = 0;
      EventDeleteUnit(0,4);
      g_slgState.orderPlace = g_slgOrderCount;
      D_00B19E20->side = 3;
      D_00B19E20 = FindUnitActor(0,1);
      D_00B19E20->flags = D_00B19E20->flags & 0xfffffe7f;
      D_00B19E20->unit.hp = 0;
      EventDeleteUnit(0,1);
      g_slgState.orderPlace = g_slgOrderCount;
      D_00B19E20->side = 3;
      g_eventStep = 0x41;
      return;
    }
    break;
  case 0x40:
    if (EventMessages(D_0055015C) == 1) { g_eventStep = 0x3a; return; }
    break;
  case 0x41:
    DeleteEventWalk(g_map06WalkUnit4);
    DeleteEventWalk(g_map06WalkUnit5);
    DeleteEventWalk(g_map06WalkUnit6);
    DeleteEventWalk(g_map06WalkUnit2);
    DeleteEventWalk(g_map06WalkUnit0);
    DeleteEventWalk(g_map06WalkUnit1);
    SlgEventDone();
    return;
  }
  return;
}

/* Puts the units of g_map06Units (0x50-0x5E) on the map. */
void Map06AddUnits(void)
{
  int EventAddActors(short);
  int SlgPlaySe(...);
  short *p = g_map06Units;
  do {
    EventAddActors(*p);
    p++;
  } while ((int)p < (int)&g_map06Units[15]);   /* (a signed comparison of the addresses, as the game's) */
  SlgPlaySe(0x16);
}

/* Takes them off again. */
void Map06RemoveUnits(void)
{
  int EventRemoveActors(short);
  short *p = g_map06Units;
  do {
    EventRemoveActors(*p);
    p++;
  } while ((int)p < (int)&g_map06Units[15]);
}

void Map06Event156(void){
int func_004CE9F0(...),EventLoadBin(...),EventLoadBg(...),EventLoadPcm(...),EventWait(...),EventMessages(...),EventFreeBg(...),EventScrollTo(...),EventAddActors(...),EventPlaySound(...),SlgIsAnimeFinished(...),EventRemoveActors(...),SlgPlaySe(...),EventFadeOutToWhite(...),RemoveFixTask(...),AddFixSprite(...),Map06ClearCellBits(...),EventFadeInFromWhite(...),EventMessage(...),SlgEventDone(...);
extern int g_eventStep;
extern unsigned short g_slgFlags;

int i;
switch(g_eventStep){
case 0:
func_004CE9F0(0x4f100);
g_eventStep=1;
case 1:
if(EventLoadBin("EVS27155.BIN",0x60d0000)!=1)return;
g_eventStep=2;
return;
case 2:
EventLoadBg(2);
D_00B19E18=0;
D_00B19E1C=0;
EventLoadPcm("HOUGEKI.PCM");
g_eventStep=3;
return;
case 3:
if(EventWait(1)!=1)return;
g_eventStep=4;
return;
case 4:
if(EventMessages(D_00550184)!=1)return;
EventFreeBg();
g_eventStep=5;
return;
case 5:
if(EventScrollTo(0x4bc0000,0x22a0000,0x80000)!=1)return;
g_eventStep=6;
return;
case 6:
if(EventLoadPcm("HOUGEKI.PCM")!=1)return;
EventAddActors(0x6f);
EventPlaySound(0x134);
EventLoadBin("MPK06_01.BIN",0x60c0000);
g_eventStep=7;
return;
case 7:
if(EventWait(0x3c)!=1)return;
g_eventStep=8;
EventAddActors(0x70);
return;
case 8:
EventScrollTo(0x2940000,0x1800000,0x60000);
g_slgFlags&=0xffdf;
if(SlgIsAnimeFinished(FindEventActor(0x70)->anime)==0)return;
EventRemoveActors(0x70);
D_00B19DC0=0;
D_00B19E4C=0;
g_eventStep=9;
return;
case 9:
EventScrollTo(0x2940000,0x1800000,0x80000);
if(EventWait(8)!=1)return;
SlgPlaySe(0x87);
EventAddActors(D_00B19DC0+0x69);
D_00B19DC0=D_00B19DC0+1;
if(D_00B19DC0<5)return;
g_eventStep=0xa;
return;
case 0xa:
if(EventFadeOutToWhite()!=1)return;
g_eventStep=0xb;
return;
case 0xb:
if(EventScrollTo(0x2940000,0x1800000,0x80000)!=1)return;
g_eventStep=0xc;
return;
case 0xc:
if(EventLoadBin("MPK06_01.BIN",0x60c0000)!=1)return;
RemoveFixTask(D_00B19E0C);
D_00B19E0C=AddFixSprite(0,0x71,0xfc800000,0x2000000);
g_eventStep=0xd;
return;
case 0xd:
i=0;
do{
EventRemoveActors(i+0x69);
++i;
}while(i<5);
Map06ClearCellBits();
g_eventStep=0xe;
return;
case 0xe:
if(EventFadeInFromWhite()!=1)return;
g_eventStep=0xf;
return;
case 0xf:
if(EventMessage(0xb,0x27c4)!=1)return;
g_eventStep=0x10;
return;
case 0x10:
SlgEventDone();
return;
}
}

void Map06ClearCellBits(void)
{
  
  void SlgSnapToCellHeight(...); void SlgPixelToCell(...);
  short a[2], b[2];
  const short *p = D_00524B58;
  short x, y;
  int n = 4;
  do {
    x = *p++;
    y = *p++;
    SlgSnapToCellHeight(a, x, y);
    SlgPixelToCell(b, a[0], a[1]);
    g_slgState.mapCells[b[1]][b[0]] &= 0xffffe3ff;
    n--;
  } while (n);
}

void Map06Event157() {
extern int g_eventStep;
int EventMessage(int,int); int EventWait(int); int SlgPlayBgm(int); void SlgEventDone();
switch(g_eventStep) {
case 0: g_eventStep=1;break;
case 1: if(EventMessage(0x11a,0xbde)==1) g_eventStep=2;break;
case 2: if(EventWait(30)==1) {SlgPlayBgm(16);g_eventStep=3;}break;
case 3:SlgEventDone();break;
}
}

void Map06Event160(void) {
extern int g_eventStep;

int EventMessage(short,unsigned short); int SlgEventDone(...); int SlgGetEventFlag(...); int SlgClearEventFlag(...);
switch(g_eventStep) {
case 0:
 for(D_00B19E54=6; D_00B19E54>=0; --D_00B19E54) {
  if(SlgGetEventFlag(D_00B19E54+400)==1) {
   SlgClearEventFlag(D_00B19E54+400);
   g_eventStep=1;
   return;
  }
 }
 return;
case 1:
 if(EventMessage(D_00550190[D_00B19E54].face,D_00550190[D_00B19E54].message)==1) SlgEventDone();
 return;
} }

void Map06Event165(){
 int EventMessages(...); void SlgEventDone();
if(EventMessages(D_005501B0)!=1)return;SlgEventDone();
}
void Map06Event190(void){
int SlgGetEventFlag(...),SlgMapPointToScreen(...),SlgIsOnScreen(...),SlgSetActorState(...),EventDeleteActor(...),SlgDeleteDeadActors(...),SlgIsSideOut(...),EventWait(...),func_004CE9F0(...),EventStopMusic(...),EventLoadBin(...),EventMessage(...),EventScrollTo(...),EventMessages(...),EventDeleteUnit(...),EventDeleteActorOf(...),EventPlaceUnits(...),EventPutActorAt(...),NewEventWalk(...),EventWalkUnit(...),Map06ScrollWithActor(...),SlgPlaySe(...),EventAddActors(...),EventFadeOutToWhite(...),EventRemoveActors(...),EventLoadBg(...),EventFadeInFromWhite(...),EventPlayMusic(...),EventFadeOutToBlack(...),DeleteEventWalk(...),SlgStartGameWin(...),SlgEventDone(...);
extern int g_eventStep;
int i;
int pt[2];
switch(g_eventStep){
case 0:
 if(SlgGetEventFlag(0xc6)==1){
  for(i=0;i<(unsigned short)*(int*)&g_slgState.actorCount;i++){   /* (the count read as 32 bits, as the game does) */
   SlgActor *e=&g_slgState.actors[i];
   if(e->side==1){
    SlgMapPointToScreen(pt,&e->x);
    if(SlgIsOnScreen(pt[0]>>16,pt[1]>>16)==1){
     if(e->step!=0xff) SlgSetActorState(e,0xf);
    } else EventDeleteActor(e);
   }
  }
  SlgDeleteDeadActors();
  D_00B19E14=300;
  g_eventStep=1;
 }
 return;
case 1:
 if(SlgIsSideOut(1)==1||EventWait(D_00B19E14)==1){
  func_004CE9F0(0x4f100);
  D_00B19E1C=0;
  EventStopMusic();
  g_eventStep=2;
 }
 return;
case 2:if(EventLoadBin("EVS06154.BIN",0x60d0000)==1)g_eventStep=3;return;
case 3:if(EventMessage(0xb,0x283c)==1)g_eventStep=4;return;
case 4:if(EventScrollTo(0xc80000,0x2580000,0x100000)==1)g_eventStep=5;return;
case 5:
 if(EventMessages(D_005501C4)==1){
  EventDeleteUnit(0,0);EventDeleteUnit(0,2);EventDeleteUnit(0,3);EventDeleteUnit(0,5);EventDeleteUnit(0,6);
  for(i=3;i<10;i++)EventDeleteActorOf(0xe,(unsigned char)i<<8);
  for(i=10;i<14;i++)EventDeleteActorOf(0x10,(unsigned char)i<<8);
  EventDeleteActorOf(0xf,0xe);
  EventPlaceUnits(4);
  D_00B19E5C=FindUnitActor(0,4);
  EventPutActorAt(D_00B19E5C,0x90,0x408,0);
  D_00B19E5C->flags&=0xffffff5f;
  EventPlaceUnits(1);
  D_00B19E58=FindUnitActor(0,1);
  EventPutActorAt(D_00B19E58,0x38,0x430,0);
  D_00B19E58->flags&=0xffffff5f;
  g_slgState.orderPlace=(*(short*)&g_slgOrderCount);
  SlgSetActorState(D_00B19E5C,0);
  SlgSetActorState(D_00B19E58,0);
  g_map06Event190WalkUnit1=0;
  g_map06Event190WalkUnit4=0;
  D_00B19E5C->flags|=0x80;
  D_00B19E58->flags|=0x80;
  g_eventStep=6;
 }
 return;
case 6:{
 int n=0;
 if(!g_map06Event190WalkUnit4){n=1;g_map06Event190WalkUnit4=NewEventWalk();}
 if(!g_map06Event190WalkUnit1){n++;g_map06Event190WalkUnit1=NewEventWalk();}
 if(n)return;
 ((EventWalk*)g_map06Event190WalkUnit1)->step=0;
 ((EventWalk*)g_map06Event190WalkUnit4)->step=0;
 g_eventStep=7;
 return;}
case 7:if(EventWalkUnit(g_map06Event190WalkUnit4,0,4,0x1b0,0x378,1)==1)g_eventStep=8;return;
case 8:
 Map06ScrollWithActor(D_00B19E58);
 if(EventWalkUnit(g_map06Event190WalkUnit4,0,4,0x270,0x318,1)==1){g_eventStep=9;return;}
 EventWalkUnit(g_map06Event190WalkUnit1,0,1,0x308,0x2c8,1);
 return;
case 9:
 Map06ScrollWithActor(D_00B19E58);
 if(EventWalkUnit(g_map06Event190WalkUnit4,0,4,0x390,0x288,1)==1){D_00B19DB4=0;D_00B19DCC=0;g_eventStep=10;return;}
 EventWalkUnit(g_map06Event190WalkUnit1,0,1,0x308,0x2c8,1);
 return;
case 10:
 Map06ScrollWithActor(D_00B19E58);
 EventWalkUnit(g_map06Event190WalkUnit1,0,1,0x308,0x2c8,1);
 if(EventWait(8)==1){
  SlgPlaySe(0x87);
  EventAddActors(D_00B19DB4+0x69);
  if(++D_00B19DB4>=5)g_eventStep=11;
 }
 return;
case 11:
 Map06ScrollWithActor(D_00B19E58);
 EventWalkUnit(g_map06Event190WalkUnit1,0,1,0x308,0x2c8,1);
 if(EventFadeOutToWhite()==1){
  EventDeleteActor(D_00B19E5C);
  EventDeleteActor(D_00B19E58);
  for(i=0;i<5;i++)EventRemoveActors(i+0x69);
  g_eventStep=12;
 }
 return;
case 12:
 EventLoadBg(0xeb);
 EventFadeInFromWhite();
 EventPlayMusic(0x12);
 g_eventStep=13;
case 13:if(EventWait(0xb4)==1)g_eventStep=14;return;
case 14:if(EventMessages(D_005501D0)==1)g_eventStep=15;return;
case 15:
 if(EventFadeOutToBlack()==1){
  DeleteEventWalk(g_map06Event190WalkUnit4);
  DeleteEventWalk(g_map06Event190WalkUnit1);
  SlgStartGameWin();
  SlgEventDone();
 }
 return;
}
}


void Map06ScrollWithActor(int* p) {
extern short D_00AE8786, D_00AE8788;   /* (g_slgState.scrollX, scrollY by their addresses: the game's code here reads
   them as two separate shorts, 16 bits each; through g_slgState the compiler reads scrollY 32 bits wide) */
short y=D_00AE8788,x=D_00AE8786;
switch(D_00B19E80) {
case 0: D_00B19E00=(int)x<<16;D_00B19DDC=(int)y<<16;D_00B19E80=1;
case 1: break;
default:return;
}
D_00B19DD4=p[5]>>16;
D_00B19E68=p[6]>>16;
int a=D_00B19DD4-160;
if(a>508) D_00B19E34=508<<16;
else if(a<200) D_00B19E34=200<<16;
else D_00B19E34=p[5]-0xA00000;
D_00B19E48=(D_00B19E34-((int)x<<16))>>4;
a=D_00B19E68-336;
if(a<420) D_00B19DF0=420<<16;
else if(a>600) D_00B19DF0=600<<16;
else D_00B19DF0=p[6]-(336<<16);
D_00B19DC8=(D_00B19DF0-((int)y<<16))>>4;
D_00B19E00+=D_00B19E48; D_00B19DDC+=D_00B19DC8;
D_00AE8786=D_00B19E00>>16;D_00AE8788=D_00B19DDC>>16;
}
void Map06Event195(void)
{
    if (EventMessage(0xef, 0x2855) == 1) {
        SlgEventDone();
        return;
    }
}

void Map06Event196(void)
{
    if (EventMessage(0xef, 0x285a) == 1) {
        SlgEventDone();
        return;
    }
}

void Map06Event151(void){
extern int g_eventStep,D_00AF2584;

int EventScrollTo(...),EventMessages(...),func_004CF320(...),EventLips(...),EventMessage(...),SlgSetEventFlag(...),EventAddTrust(...),SlgPlaySe(...),SlgEventDone(...);
int r;
switch(g_eventStep){
case 0: r=EventScrollTo(0x5080000,0x580000,0xc0000); if(r==1){g_eventStep=r;return;} break;
case 1: r=EventMessages(D_005501E4); if(r==1){g_eventStep=2;return;} break;
case 2: r=func_004CF320(); if(r==1){g_eventStep=3;return;} break;
case 3: r=EventLips(0xeae2,0xf0); if(r==1){if(D_00AF2584==1){g_eventStep=6;return;}if(D_00AF2584==2){g_eventStep=7;return;}g_eventStep=(D_00AF2584==3)?4:0x10;return;} break;
case 4: r=EventLips(0xeae3,0xf0); if(r==1){if(D_00AF2584==1){g_eventStep=9;return;}if(D_00AF2584==2){g_eventStep=0xb;return;}g_eventStep=(D_00AF2584==3)?5:0x10;return;} break;
case 5: r=EventLips(0xeae4,0xf0); if(r==1){if(D_00AF2584==1){g_eventStep=0xc;return;}g_eventStep=(D_00AF2584==2)?0xe:0x10;return;} break;
case 6: if(EventMessages(D_005501FC)==1){SlgSetEventFlag(0x1ae);g_eventStep=0x11;return;} break;
case 7: r=EventMessage(0xd,0xeb3c); if(r==1){SlgSetEventFlag(0x1b0);EventAddTrust(2,5);SlgPlaySe(0x14);g_eventStep=8;return;} break;
case 8: if(EventMessages(D_00550208)==1){g_eventStep=0x11;return;} break;
case 9: r=EventMessage(0xd,0xeb46); if(r==1){SlgSetEventFlag(0x1b1);EventAddTrust(3,5);SlgPlaySe(0x14);g_eventStep=0xa;return;} break;
case 10: if(EventMessages(D_00550214)==1){g_eventStep=0x11;return;} break;
case 0xb: if(EventMessages(D_00550220)==1){SlgSetEventFlag(0x1ae);g_eventStep=0x11;return;} break;
case 0xc: r=EventMessage(0xd,0xeb5a); if(r==1){SlgSetEventFlag(0x1b3);EventAddTrust(5,5);SlgPlaySe(0x14);g_eventStep=0xd;return;} break;
case 0xd: if(EventMessages(D_0055022C)==1){g_eventStep=0x11;return;} break;
case 0xe: r=EventMessage(0xd,0xeb64); if(r==1){SlgSetEventFlag(0x1b4);EventAddTrust(6,5);SlgPlaySe(0x14);g_eventStep=0xf;return;} break;
case 0xf: if(EventMessages(D_00550238)==1){g_eventStep=0x11;return;} break;
case 0x10: if(EventMessages(D_00550244)==1){SlgSetEventFlag(0x1ae);g_eventStep=0x11;return;} break;
case 0x11: SlgEventDone(); return;
} }

void Map06Event153(){
 int EventMessages(...); void SlgEventDone();
if(EventMessages(D_00550250)!=1)return;SlgEventDone();
}
void Map06Event3393(int a){PlayUnitOutRemark(a,2,D_00524B74);}
void Map06Event3394(int a){PlayUnitOutRemark(a,3,D_00524B80);}
void Map06Event3396(int a){PlayUnitOutRemark(a,6,D_00524B98);}
void Map06Event3397(int a){PlayUnitOutRemark(a,5,D_00524BA4);}

void Map06Event3464(int a){
int PlayMostTrustedRemark(...);

PlayMostTrustedRemark(a,D_00524BB0);
}
void Map06Event3466(int a){ int PlayUnitRemark(...);PlayUnitRemark(a,2,D_00524BFC);}
void Map06Event3467(int a){ int PlayUnitRemark(...);PlayUnitRemark(a,3,D_00524C10);}
void Map06Event3469(int a){ int PlayUnitRemark(...);PlayUnitRemark(a,5,D_00524C38);}
void Map06Event3470(int a){ int PlayUnitRemark(...);PlayUnitRemark(a,6,D_00524C4C);}
void Map06Event3409(int a){PlayActorRemark(a,0x4b,0xd0b);}

void Map06Event3410(int a){PlayActorRemark(a,0x6f,0xd0c);}

void Map06Event3412(int a){PlayActorRemark(a,0x8a,0x96e);}

void Map06Event3413(int a){PlayActorRemark(a,0xd2,0xd0d);}
void Map06Event3417(int a){PlayMessageAddTrust(a,0x4b,0x7fe);}

void Map06Event3418(int a){void PlayMessageAddTrust(int,int,int);PlayMessageAddTrust(a,0x6f,0x814);}

void Map06Event3420(int a){void PlayMessageAddTrust(int,int,int);PlayMessageAddTrust(a,0x8a,0x859);}

void Map06Event3421(int a){void PlayMessageAddTrust(int,int,int);PlayMessageAddTrust(a,0xd2,0x842);}

void Map06Unit6FProc(SlgActor* actor, int* pos)
{
  int EventUnitPlaceAndPlayOnce(...);
  actor->anime->field_1E = 0x6000;
  EventUnitPlaceAndPlayOnce(actor,pos,-0x44c);
}
/* Map 06's scene: hands its events to the SLG's event check (SlgStartEvents) and its units' procs to SetEventActorProcs;
   EventPlayMusic first (with an id of the map's: unclear). */
void StartMap06Events(void)
{
    void EventPlayMusic(int);
    void SlgStartEvents(const EventEntry* events);
    void SetEventActorProcs(void (**procs)());
    EventPlayMusic(6);
    SlgStartEvents(g_map06Events);
    SetEventActorProcs(g_map06UnitProcs);
}
