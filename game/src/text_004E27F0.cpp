/* 8 functions from 0x004E27F0 to 0x004E3DD0: map 26's battle scene (SAKURA2/MAP/MAP26; its scenes EVS26nnn) (g_map26Events; StartMap26Events starts
   them). One original object: its data is its C's. */
#include "common.h"
#include "scene.h"
#include "event.h"
#include "slg.h"

void Map26Unit52Proc(SlgActor* actor, SlgPoint* pos);
void Map26Unit50Proc(SlgActor* actor);
void Map26Event105(void);
void Map26Event106(void);
void Map26Event110(void);
void Map26Event111(void);

/* Where the seven units start, by the character func_00519870 gives (the first index) and the unit (the second):
   five (x, y) pairs, one per battle; map 26 reads pair 4 (map 18's copy, D_0054D5EC, pair 1). The same table is in
   maps 24-26 (map 23's differs a little). */
short D_0054B3D8[7][7][10] = {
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
short D_0054B7AC[56] = {
    -1, 0, 0, 0, 0, 0, 0, 0, 14, 30000, 32, 30010, 158, 3226, -1, 0,
    14, 30000, 74, 30030, 158, 3226, -1, 0, 14, 30000, 158, 3226, -1, 0, 0, 0,
    14, 30000, 32, 30010, 158, 3226, -1, 0, 14, 30000, 212, 30040, 158, 3226, -1, 0,
    14, 30000, 140, 30020, 158, 3226, -1, 0,
};
short D_0054B81C[10] = {
    14, 30050, 113, 30060, 158, 3209, 158, 3240, -1, 0,
};
EventLine D_0054B830[2] = {
    {11, 10000}, {-1, 0},
};
EventLine D_0054B838[4] = {
    {306, 10010}, {306, 10020}, {306, 10030}, {-1, 0},
};
EventLine D_0054B848[2] = {
    {303, 10040}, {-1, 0},
};
EventLine D_0054B850[2] = {
    {15, 10050}, {-1, 0},
};
EventLine D_0054B858[5] = {
    {15, 45110}, {305, 10060}, {162, 10070}, {13, 45120}, {-1, 0},
};
EventLine D_0054B86C[4] = {
    {162, 3245}, {162, 3246}, {306, 3247}, {-1, 0},
};
EventLine D_0054B87C[2] = {
    {156, 10080}, {-1, 0},
};
EventLine D_0054B884[2] = {
    {11, 10000}, {-1, 0},
};
EventLine D_0054B88C[4] = {
    {306, 10010}, {306, 10020}, {306, 10030}, {-1, 0},
};
EventLine D_0054B89C[2] = {
    {303, 10040}, {-1, 0},
};
EventLine D_0054B8A4[2] = {
    {15, 10050}, {-1, 0},
};
EventLine D_0054B8AC[5] = {
    {15, 45140}, {305, 10060}, {36, 20000}, {13, 45150}, {-1, 0},
};
EventLine D_0054B8C0[4] = {
    {36, 3253}, {31, 3254}, {306, 3247}, {-1, 0},
};
EventLine D_0054B8D0[2] = {
    {32, 3223}, {-1, 0},
};
void (*g_map26UnitProcs[5])() = {
    (void (*)())Map26Unit50Proc,
    (void (*)())Map26Unit50Proc,
    (void (*)())Map26Unit52Proc,
    (void (*)())Map26Unit52Proc,
    (void (*)())Map26Unit52Proc,
};
/* (the conditions are char arrays: see text_004E1350) */
char D_0054B8EC[] = "FAD(83)=5;";
char D_0054B8F8[] = "FAD(83)!=5;";
char D_0054B904[] = "FAD(83)=3;";
char D_0054B910[] = "FAD(83)!=3;";
const EventEntry g_map26Events[5] = {
    {26105, 0x8000, "", D_0054B910, {105, 0}, "", {105, 0}, {0, 0}, Map26Event105},
    {26106, 0x8000, "", D_0054B904, {106, 0}, "", {106, 0}, {0, 0}, Map26Event106},
    {26110, 0x8000, "", D_0054B8F8, {110, 0}, "", {110, 0}, {0, 0}, Map26Event110},
    {26111, 0x8000, "", D_0054B8EC, {111, 0}, "", {111, 0}, {0, 0}, Map26Event111},
    {0, 0, 0, 0, {0, 0}, 0, {0, 0}, {0, 0}, 0},
};

int D_00B021A8 = 0;
int D_00B021AC = 0;
SlgActor* g_map26Event110Units[4] = {0};   /* Map26Event110's units 0-6 (with D_00B021C0, unit 4, and D_00B021C4: one array of 7 in the game's code) */
SlgActor* D_00B021C0 = 0;
SlgActor* D_00B021C4[3] = {0};   /* (nothing refers to it by its address) */
int D_00B021D0 = 0;
int D_00B021D4 = 0;
short D_00B021D8[10] = {0};
int D_00B021EC = 0;
EventWalk* g_map26Event111Walks[1] = {0};   /* Map26Event111's walks (with D_00B021F4, unit 1's, and D_00B021F8) */
EventWalk* D_00B021F4 = 0;
EventWalk* D_00B021F8[5] = {0};   /* (nothing refers to it by its address) */
int D_00B0220C = 0;
short D_00B02210[8] = {0};
short D_00B02220[8] = {0};
short D_00B02230[8] = {0};
SlgActor* g_map26Event111Units[1] = {0};   /* Map26Event111's units 0-6 (with D_00B02244, unit 1, and D_00B02248) */
SlgActor* D_00B02244 = 0;
SlgActor* D_00B02248[5] = {0};   /* (nothing refers to it by its address) */
SlgActor* D_00B0225C[7] = {0};
int D_00B02278 = 0;
int D_00B0227C = 0;
EventWalk* D_00B02280 = 0;
int D_00B02284 = 0;
int D_00B02288 = 0;   /* (nothing refers to it by its address) */
EventWalk* g_map26Event110Walks[4] = {0};   /* Map26Event110's walks, by unit (with D_00B0229C, unit 4's, and D_00B022A0) */
EventWalk* D_00B0229C = 0;
EventWalk* D_00B022A0[2] = {0};   /* (nothing refers to it by its address) */
int D_00B022A8 = 0;
EventWalk* D_00B022AC = 0;
short D_00B022B0 = 0;
short D_00B022B2 = 0;
int D_00B022B4 = 0;
int D_00B022B8 = 0;
int D_00B022BC = 0;
int D_00B022C0 = 0;
SlgActor* D_00B022C4[7] = {0};
int D_00B022E0 = 0;
int D_00B022E4 = 0;   /* (nothing refers to it by its address) */
int D_00B022E8 = 0;
int D_00B022EC = 0;
int D_00B022F0[2] = {0};   /* (nothing refers to it by its address) */
/* The functions the scene calls that event.h and slg.h don't declare (or declare otherwise), as it calls them. */
int EventMessages(short* list);   /* (its lists are kept as shorts, face and message pairs: an overload of event.h's, one address) */
short func_00519870();
void func_005198D0(int* xy, int x, int y);
void SlgMapPointToScreen(int* out, int* xy);
void SlgSetAnimeBank(SlgAnime* anime, short bank);
void SlgSetAnimePos(SlgAnime* anime, SlgPoint* pos);
void SlgRestartActorAnime(SlgActor* actor, int mode);
void SlgMoveAnime(int handle, void* at);
void SlgSetAnimeHandleDepth(int handle, int depth);
int SlgIsAnimeFinished(SlgAnime* anime);
int StopAnime(int* handle);
int func_004CE9F0(int);
int EventPlaceUnits(int);
void SlgSnapToCellHeight(short* out, int x, int y);
void SlgTurnActor(SlgActor* actor, int facing);
void SlgSetActorState(SlgActor* actor, int state);
int SlgPlaySe(int);
int SlgPlaySe400(short n);
int SlgIsSeStopped();        /* (void in its file: the scenes read the result, 1 once the sound is over) */
int EventFadeInFromBlack();
int EventFadeOutToWhite();
int EventFadeInFromWhite();
int SlgPlayBgm(int);
void SlgHideActors();
void SlgFadeToWhite(int frames);
void SlgFadeFromWhite(int frames);
void SlgStartGameWin();
void SlgEventDone();

/* Units 82-84's proc: its first animation once (placed by func_005198D0), then its second. */
void Map26Unit52Proc(SlgActor* actor, SlgPoint* pos)
{
  switch (actor->state) {
  case 0:
    func_005198D0(&pos->x, pos->x, pos->y);
    SlgSetAnimeBank(actor->anime, 0);
    actor->anime->flags = 1;
    actor->state = 1;
    SlgRestartActorAnime(actor, 4);
  case 1:
    SlgMoveAnime(actor->anime->handle, pos);
    if (SlgIsAnimeFinished(actor->anime)) {
      SlgSetAnimeBank(actor->anime, 1);
      actor->anime->flags = 0;
      actor->state = 2;
      SlgRestartActorAnime(actor, 4);
      return;
    }
    break;
  case 2:
    SlgSetAnimePos(actor->anime, pos);
    SlgMoveAnime(actor->anime->handle, pos);
    return;
  case 3:
    StopAnime(&actor->anime->handle);
    break;
  }
}

/* Units 80 and 81's proc: hidden, its animation that of its character, drawn just in front of (8 before) the event
   unit 0x1E's, where that one is. */
void Map26Unit50Proc(SlgActor* actor){
int local[2];
SlgActor* o;
switch(actor->state){
case 0:
SlgSetAnimeBank(actor->anime,actor->character);
actor->anime->flags=0;
actor->state=1;
SlgRestartActorAnime(actor,4);
case 1:
o=FindEventActor(0x1e);
SlgMapPointToScreen(local,&o->x);
actor->anime->depth=o->anime->depth-8;
SlgMoveAnime(actor->anime->handle,local);
SlgSetAnimeHandleDepth(actor->anime->handle,(int)actor->anime->depth);
}
}

/* FAD(83)!=3: the Flower Division placed at their starts (pair 4 of D_0054B3D8, by the character func_00519870
   gives), a background, sound 2, then the lines of the character (D_0054B7AC, 8 shorts each). */
void Map26Event105(void){
SlgActor* FindUnitActor(int side, short unit);   /* (the game's: a short unit) */

short point[2];
switch(g_eventStep){
case 0:{
func_004CE9F0(0x4f100);
short s=func_00519870();
short n=0;
short i=0;
SlgActor** q=D_00B0225C;
for(;i<=6;++i,q++){
short* p=&D_0054B3D8[s][i][8];
SlgSnapToCellHeight(point,(int)p[0]<<1,(int)p[1]<<1);
*q=FindUnitActor(0,i);
(*q)->x=point[0]<<16;
(*q)->y=point[1]<<16;
if((*q)->x==0){
EventDeleteActor(FindUnitActor(0,i));
*q=0;
}else{
SlgTurnActor(*q,0);
SlgSetActorState(*q,0);
D_00B02220[n++]=i;
}
}
D_00B02220[n]=-1;
g_eventStep=1;
return;
}
case 1:if(EventLoadAll("SEBE10.ALL")==1){EventLoadBgAt(0x12c,0x140,0xf0);EventSetBgAlpha(0x10100);g_eventStep=2;return;}break;
case 2:if(EventFadeInFromBlack()==1){SlgPlaySe(0x123);D_00B022C0=SlgPlaySe400(2);g_eventStep=3;return;}break;
case 3:if(EventFadeOutToWhite()==1){g_eventStep=4;return;}break;
case 4:{
D_00B022B8=SlgIsSeStopped();
if(D_00B022B8==1){
EventFreeBg();
for(short k=0;D_00B02220[k]!=-1;++k){
int v=D_00B02220[k];
SlgTurnActor(D_00B0225C[v],2);
SlgSetActorState(D_00B0225C[v],0);
}
g_eventStep=5;
return;
}break;
}
case 5:if(EventFadeInFromWhite()==1){g_eventStep=6;return;}break;
case 6:if(EventWait(0x78)==1){g_eventStep=7;return;}break;
case 7:
if(EventMessages(D_0054B7AC+func_00519870()*8)==1){EventFadeOutMusic();g_eventStep=8;return;}break;
case 8:SlgEventDone();return;
}}

/* FAD(83)=3: the same, then D_0054B81C's lines. */
void Map26Event106(void)
{
    SlgActor* FindUnitActor(int side, short unit);   /* (the game's: a short unit)*/
    short pt[2];
    short k;
    switch (g_eventStep) {
    case 0: {
        func_004CE9F0(0x4f100);
        short s = func_00519870();
        short n = 0;
        short i = 0;
        SlgActor** q = D_00B022C4;
        for (; i <= 6; ++i, q++) {
            short* p = &D_0054B3D8[s][i][8];
            SlgSnapToCellHeight(pt, p[0] << 1, p[1] << 1);
            *q = FindUnitActor(0, i);
            (*q)->x = pt[0] << 16;
            (*q)->y = pt[1] << 16;
            if ((*q)->x == 0) {
                EventDeleteActor(FindUnitActor(0, i));
                *q = 0;
            } else {
                SlgTurnActor(*q, 0);
                SlgSetActorState(*q, 0);
                D_00B021D8[n++] = i;
            }
        }
        D_00B021D8[n] = -1;
        g_eventStep = 1;
        return;
    }
    case 1:
        if (EventLoadAll("SEBE10.ALL") == 1) {
            EventLoadBgAt(0x12c, 0x140, 0xf0);
            EventSetBgAlpha(0x10100);
            g_eventStep = 3;
            return;
        }
        break;
    case 3:
        if (EventFadeInFromBlack() == 1) {
            SlgPlaySe(0x123);
            D_00B0227C = SlgPlaySe400(2);
            g_eventStep = 4;
            return;
        }
        break;
    case 4:
        if (EventFadeOutToWhite() == 1) {
            g_eventStep = 5;
            return;
        }
        break;
    case 5: {
        D_00B02284 = SlgIsSeStopped();
        if (D_00B02284 == 1) {
            EventFreeBg();
            k = 0;
            if ((short)*(int*)D_00B021D8 != -1) {   /* (read as 32 bits: the game's) */
                do {
                    int j = D_00B021D8[k];
                    SlgTurnActor(D_00B022C4[j], 2);
                    SlgSetActorState(D_00B022C4[j], 0);
                    k++;
                } while (D_00B021D8[k] != -1);
            }
            g_eventStep = 6;
            return;
        }
        break;
    }
    case 6:
        if (EventFadeInFromWhite() == 1) {
            g_eventStep = 7;
            return;
        }
        break;
    case 7:
        if (EventWait(0x78) == 1) {
            g_eventStep = 8;
            return;
        }
        break;
    case 8:
        if (EventMessages(D_0054B81C) == 1) {
            EventFadeOutMusic();
            g_eventStep = 9;
            return;
        }
        break;
    case 9:
        SlgEventDone();
        break;
    }
}

/* EVS26110.BIN (FAD(83)!=5): the event unit 0x1E walks in, unit 80 appears, unit 4 walks up and is pushed back (8 steps
   of 16 frames, with 0x1E), unit 0x1E leaves, then a picture (243) and the battle is won (SlgStartGameWin). */
void Map26Event110(void){
int EventWalkUnit(EventWalk* walk, int side, int unit, short x, short y, int speed);   /* (the game's: short x, y) */
SlgActor* FindUnitActor(int side, short unit);   /* (the game's: a short unit) */

short pt[2];
short i;
EventWalk** q;
int k;
switch(g_eventStep){
case 0:{
 short n,sc;
 func_004CE9F0(0x4f100);
 sc=func_00519870();
 n=0;
 for(i=0;i<=6;i++){
  if(D_0054B3D8[sc][i][8]==0) g_map26Event110Units[i]=0;
  else {g_map26Event110Units[i]=FindUnitActor(0,i);D_00B02230[n++]=i;}
 }
 D_00B02230[n]=-1;
 q=g_map26Event110Walks;k=7;
 do{*q++=NewEventWalk();}while(--k);
 D_00B022AC=NewEventWalk();
 g_eventStep=1;
 return;}
case 1:if(EventLoadBin("EVS26110.BIN",0x60c0000)==1)g_eventStep=2;return;
case 2:
 if(EventWait(0xf0)==1){
  for(i=0;D_00B02230[i]!=-1;i++){
   k=D_00B02230[i];
   SlgTurnActor(g_map26Event110Units[k],0);
   SlgSetActorState(g_map26Event110Units[k],0);
  }
  g_eventStep=3;
 }
 return;
case 3:if(EventMessages(D_0054B830)==1)g_eventStep=4;return;
case 4:
 if(EventScrollTo(0x3000000,0x800000,0x40000)==1){
  for(i=0;D_00B02230[i]!=-1;i++){
   k=D_00B02230[i];
   SlgTurnActor(g_map26Event110Units[k],2);
   SlgSetActorState(g_map26Event110Units[k],0);
  }
  EventPlaceUnits(0x1e);
  D_00B021D4=1;
  D_00B022A8=1;
  SlgPlayBgm(0x13);
  g_eventStep=5;
 }
 return;
case 5:
 SlgSnapToCellHeight(pt,0x358,0x198);
 if(D_00B021D4==1&&EventWalkUnit(D_00B022AC,2,0x30,pt[0],pt[1],0)==1)D_00B021D4=0;
 if(D_00B022A8==1&&EventMessages(D_0054B838)==1)D_00B022A8=0;
 if(!D_00B021D4&&!D_00B022A8){SlgPlayBgm(0x11);g_eventStep=6;}
 return;
case 6:if(EventMessages(D_0054B848)==1){EventAddActors(0x50);g_eventStep=7;}return;
case 7:if(EventWait(0x78)==1)g_eventStep=8;return;
case 8:if(EventMessages(D_0054B850)==1)g_eventStep=9;return;
case 9:
 SlgSnapToCellHeight(pt,0x388,0x180);
 if(EventWalkUnit(D_00B0229C,0,4,pt[0],pt[1],0)==1){
  SlgTurnActor(D_00B021C0,2);
  SlgSetActorState(D_00B021C0,0);
  g_eventStep=10;
 }
 return;
case 10:if(EventMessages(D_0054B858)==1){D_00B022B2=0x10;D_00B022B0=8;g_eventStep=11;}return;
case 11:
 if(EventWait((int)D_00B022B2)){
  D_00B021C0->x+=-0x20000;
  D_00B021C0->y+=0x10000;
  FindEventActor(0x1e)->x+=-0x20000;
  FindEventActor(0x1e)->y+=0x10000;
  D_00B022B2=12;
  if(--D_00B022B0==0)g_eventStep=12;
 }
 return;
case 12:if(EventMessages(D_0054B86C)==1){D_00B022E0=1;g_eventStep=13;}return;
case 13:
 if(D_00B022E0==1&&EventWait(0x18)==1){ClearEventActorFlags(0x1e,0x80);EventRemoveActors(0x50);D_00B022E0=0;}
 SlgSnapToCellHeight(pt,0x270,0x210);
 if(EventWalkUnit(D_00B0229C,0,4,pt[0],pt[1],0)==1)g_eventStep=14;
 return;
case 14:if(EventMessages(D_0054B87C)==1){EventFadeOutMusic();D_00B0220C=SlgPlaySe400(2);g_eventStep=15;}return;
case 15:
 if(EventFadeOutToWhite()==1){
  EventLoadBgAt(0xf3,0x140,0xf0);
  g_slgFlags=*(unsigned*)&g_slgFlags&0xfffd|0x20;   /* (read as 32 bits: the game's) */
  SlgHideActors();
  g_eventStep=16;
 }
 return;
case 16:
 D_00B021D0=SlgIsSeStopped();
 if(D_00B021D0==1&&EventWait(0xb4)==1)g_eventStep=17;
 return;
case 17:if(EventFadeInFromWhite()==1)g_eventStep=18;return;
case 18:if(EventWait(300)==1)g_eventStep=19;return;
case 19:if(EventFadeOutToWhite()==1){EventFreeBg();g_eventStep=20;}return;
case 20:if(EventFadeInFromWhite()==1)g_eventStep=21;return;
case 21:
 q=g_map26Event110Walks;k=7;
 do{DeleteEventWalk(*q);q++;}while(--k);
 DeleteEventWalk(D_00B022AC);
 SlgStartGameWin();
 SlgEventDone();
 return;
}
}

/* EVS26111.BIN (FAD(83)=5): the same with unit 1 and unit 81; unit 1 and 0x1E go, the units 0x52-0x54 appear and fly
   off (D_00B022E8: their speed, growing each frame), then a picture (238) and the battle is won. */
void Map26Event111(void){
int EventWalkUnit(EventWalk* walk, int side, int unit, short x, short y, int speed);   /* (the game's: short x, y) */
SlgActor* FindUnitActor(int side, short unit);   /* (the game's: a short unit) */

short pt[2];
short i;
EventWalk** q;
int k;
SlgActor* p;int dx,dy;
switch(g_eventStep){
case 0:{
 short n,sc;
 func_004CE9F0(0x4f100);
 sc=func_00519870();
 n=0;
 for(i=0;i<=6;i++){
  if(D_0054B3D8[sc][i][8]==0) g_map26Event111Units[i]=0;
  else {g_map26Event111Units[i]=FindUnitActor(0,i);D_00B02210[n++]=i;}
 }
 D_00B02210[n]=-1;
 q=g_map26Event111Walks;k=7;
 do{*q++=NewEventWalk();}while(--k);
 D_00B02280=NewEventWalk();
 g_eventStep=1;
 return;}
case 1:if(EventLoadBin("EVS26111.BIN",0x60c0000)==1)g_eventStep=2;return;
case 2:
 if(EventWait(0xf0)==1){
  for(i=0;D_00B02210[i]!=-1;i++){
   k=D_00B02210[i];
   SlgTurnActor(g_map26Event111Units[k],0);
   SlgSetActorState(g_map26Event111Units[k],0);
  }
  g_eventStep=3;
 }
 return;
case 3:if(EventMessages(D_0054B884)==1)g_eventStep=4;return;
case 4:
 if(EventScrollTo(0x3000000,0x800000,0x40000)==1){
  for(i=0;D_00B02210[i]!=-1;i++){
   k=D_00B02210[i];
   SlgTurnActor(g_map26Event111Units[k],2);
   SlgSetActorState(g_map26Event111Units[k],0);
  }
  EventPlaceUnits(0x1e);
  D_00B02278=1;
  D_00B021EC=1;
  SlgPlayBgm(0x13);
  g_eventStep=5;
 }
 return;
case 5:
 SlgSnapToCellHeight(pt,0x358,0x198);
 if(D_00B02278==1&&EventWalkUnit(D_00B02280,2,0x30,pt[0],pt[1],0)==1)D_00B02278=0;
 if(D_00B021EC==1&&EventMessages(D_0054B88C)==1)D_00B021EC=0;
 if(!D_00B02278&&!D_00B021EC){SlgPlayBgm(0x11);g_eventStep=6;}
 return;
case 6:if(EventMessages(D_0054B89C)==1){EventAddActors(0x51);g_eventStep=7;}return;
case 7:if(EventWait(0x78)==1)g_eventStep=8;return;
case 8:if(EventMessages(D_0054B8A4)==1)g_eventStep=9;return;
case 9:
 SlgSnapToCellHeight(pt,0x388,0x180);
 if(EventWalkUnit(D_00B021F4,0,1,pt[0],pt[1],1)==1){
  SlgTurnActor(D_00B02244,2);
  SlgSetActorState(D_00B02244,0);
  g_eventStep=10;
 }
 return;
case 10:
 if(EventMessages(D_0054B8AC)==1){
  EventDeleteActor(D_00B02244);
  EventDeleteActor(FindEventActor(0x1e));
  EventRemoveActors(0x51);
  EventAddActors(0x52);
  EventAddActors(0x53);
  EventAddActors(0x54);
  SlgFadeToWhite(0);
  g_eventStep=11;
 }
 return;
case 11:
 EventScrollTo(0x2400000,0xe00000,0x1000000);
 if(EventWait(10)==1){SlgFadeFromWhite(0);g_eventStep=12;}
 return;
case 12:if(EventWait(0xb4)==1)g_eventStep=13;return;
case 13:
 if(EventMessages(D_0054B8C0)==1){
  SlgPoint v;
  v.x=0x10000;
  v.y=0x8000;
  *(SlgPoint*)&D_00B022E8=v;
  g_eventStep=14;
  *(SlgPoint*)&D_00B021A8=v;
  p=FindEventActor(0x52);
  *(SlgPoint*)p->moveFrom=*(SlgPoint*)&p->x;
  p->anime->userStartTime=p->anime->userNow;
  p=FindEventActor(0x53);
  *(SlgPoint*)p->moveFrom=*(SlgPoint*)&p->x;
  p=FindEventActor(0x54);
  *(SlgPoint*)p->moveFrom=*(SlgPoint*)&p->x;
 }
 return;
case 14:
 p=FindEventActor(0x52);
 *(SlgPoint*)&D_00B022E8=*(SlgPoint*)&D_00B021A8;
 *(SlgPoint*)&p->x=*(SlgPoint*)p->moveFrom;
 for(i=0;i<p->anime->userFrames;i++){
  p->x-=D_00B022E8;
  p->y+=D_00B022EC;
  D_00B022E8+=0x10000;
  D_00B022EC+=0x8000;
 }
 dx=p->x-p->moveFrom[0];
 dy=p->y-p->moveFrom[1];
 p=FindEventActor(0x53);
 p->x=p->moveFrom[0]+dx;
 p->y=p->moveFrom[1]+dy;
 p=FindEventActor(0x54);
 p->x=p->moveFrom[0]+dx;
 p->y=p->moveFrom[1]+dy;
 if(EventWait(0x3c)==1){
  EventRemoveActors(0x52);
  EventRemoveActors(0x53);
  EventRemoveActors(0x54);
  g_eventStep=15;
 }
 return;
case 15:if(EventMessages(D_0054B8D0)==1){EventFadeOutMusic();D_00B022BC=SlgPlaySe400(2);g_eventStep=16;}return;
case 16:
 if(EventFadeOutToWhite()==1){
  EventLoadBgAt(0xee,0x140,0xf0);
  g_slgFlags=*(unsigned*)&g_slgFlags&0xfffd|0x20;   /* (read as 32 bits: the game's) */
  SlgHideActors();
  g_eventStep=17;
 }
 return;
case 17:
 D_00B022B4=SlgIsSeStopped();
 if(D_00B022B4==1&&EventWait(0xb4)==1)g_eventStep=18;
 return;
case 18:if(EventFadeInFromWhite()==1)g_eventStep=19;return;
case 19:if(EventWait(300)==1)g_eventStep=20;return;
case 20:if(EventFadeOutToWhite()==1){EventFreeBg();g_eventStep=21;}return;
case 21:if(EventFadeInFromWhite()==1)g_eventStep=22;return;
case 22:
 q=g_map26Event111Walks;k=7;
 do{DeleteEventWalk(*q);q++;}while(--k);
 DeleteEventWalk(D_00B02280);
 SlgStartGameWin();
 SlgEventDone();
 return;
}
}

/* Map 26's scene: hands its events to the SLG's event check (SlgStartEvents) and its units' procs to SetEventActorProcs;
   EventPlayMusic first (with an id of the map's: unclear). */
void StartMap26Events(void)
{
    void SlgStartEvents(const EventEntry* events);
    EventPlayMusic(0x1a);
    SlgStartEvents(g_map26Events);
    SetEventActorProcs((EventActorProc*)g_map26UnitProcs);
}
