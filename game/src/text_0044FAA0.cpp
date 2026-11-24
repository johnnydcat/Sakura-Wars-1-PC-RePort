/* 12 functions from 0x0044FAA0 to 0x00450F80: mg_shot, the shooting gallery (its procedure at 0x450600). */
#include "common.h"
#include "minigame.h"
#include <stdlib.h>

#include "layout.h"

/* A target's place: x, y (in 2-pixel units), its size (0-3: 3 the biggest), its kind, its flags (1: facing left,
   2: comes from below), whether it moves. */
struct ShotPlace { int x, y, size, kind, flags, moves; };

/* One of the 50 targets on the screen (g_shotTargets). */
struct ShotTarget {
    int step;        /* +0x00 0 free, 1 appearing, then its motion's steps; -1000 hit, -999 falling */
    int x;           /* +0x04 */
    int y;           /* +0x08 */
    int z;           /* +0x0C its object's layer: 0x1ff, 0x1fd, 0x1fb the small, middle and big ones, 0x100 the nearest */
    int dx;          /* +0x10 */
    int dy;          /* +0x14 (the wave's height: motion 1) */
    int phase;       /* +0x18 the wave's angle */
    int phaseSpeed;  /* +0x1C */
    int pad_20;
    int baseY;       /* +0x24 */
    int timer;       /* +0x28 */
    int motion;      /* +0x2C 0 across, 1 across in waves, 2 up and down, 3 out and back, 4 hit, 5 hit and falling */
    int place;       /* +0x30 its place in the round's list */
    int object;      /* +0x34 its object (100 on; 150 on its hit mark) */
    int anime;       /* +0x38 */
    int left;        /* +0x3C its hit box, from x, y */
    int top;         /* +0x40 */
    int right;       /* +0x44 */
    int bottom;      /* +0x48 */
};
LAYOUT_CHECK(ShotTarget, sizeof(ShotTarget) == 0x4C && OFFSET_IS(ShotTarget, motion, 0x2C) && OFFSET_IS(ShotTarget, bottom, 0x48));

/* mg_shot's data, in the order the game has it (.data from 0x53DD70, 8-aligned by its targets: the 4 bytes from
   0x53DD6C are its padding; then the targets of each of the three rounds and the lists of them by number, the
   sound effects' names, then its strings; .bss from 0x675338). */
int g_shotRoundTargets[4] = {20,30,50,10000};
int g_shotSpawnChance[4] = {60,50,40,15};
/* The four colours of a target: added to its size's first animation. */
int g_shotColourAnimes[4] = {40,80,120,160};
int D_0053DDA0[6] = {160,29,29,29,31,23};   /* (nothing refers to it by its address) */
/* The places of the first round's targets (most of them in every round's list); g_shotRound2Places and
   g_shotRound3Places those the later rounds add. */
ShotPlace g_shotCommonPlaces[17] = {
  {-48,188,2,0,1,0},
  {-48,188,2,1,1,0},
  {352,164,1,0,0,0},
  {352,164,1,1,0,0},
  {-32,148,0,0,1,0},
  {-32,148,0,1,1,0},
  {368,96,2,0,0,1},
  {368,96,2,1,0,1},
  {-48,80,1,0,1,1},
  {-48,80,1,1,1,1},
  {352,56,0,0,0,1},
  {352,56,0,1,0,1},
  {160,352,3,0,0,0},
  {88,152,1,2,0,0},
  {240,136,0,2,0,0},
  {104,128,1,2,1,0},
  {268,136,0,2,1,0}
};
ShotPlace *g_shotRound1List[17] = {&g_shotCommonPlaces[0], &g_shotCommonPlaces[1], &g_shotCommonPlaces[2], &g_shotCommonPlaces[3], &g_shotCommonPlaces[4], &g_shotCommonPlaces[5], &g_shotCommonPlaces[6], &g_shotCommonPlaces[7], &g_shotCommonPlaces[8], &g_shotCommonPlaces[9], &g_shotCommonPlaces[10], &g_shotCommonPlaces[11], &g_shotCommonPlaces[12], &g_shotCommonPlaces[13], &g_shotCommonPlaces[14], &g_shotCommonPlaces[15], &g_shotCommonPlaces[16]};
ShotPlace g_shotRound2Places[2] = {
  {140,128,0,2,0,0},
  {180,144,0,2,1,0}
};
ShotPlace *g_shotRound2List[15] = {&g_shotCommonPlaces[0], &g_shotCommonPlaces[1], &g_shotCommonPlaces[2], &g_shotCommonPlaces[3], &g_shotCommonPlaces[4], &g_shotCommonPlaces[5], &g_shotCommonPlaces[6], &g_shotCommonPlaces[7], &g_shotCommonPlaces[8], &g_shotCommonPlaces[9], &g_shotCommonPlaces[10], &g_shotCommonPlaces[11], &g_shotCommonPlaces[12], &g_shotRound2Places[0], &g_shotRound2Places[1]};
ShotPlace g_shotRound3Places[3] = {
  {152,152,1,2,1,0},
  {52,160,1,2,0,0},
  {148,120,1,2,1,0}
};
ShotPlace *g_shotRound3List[16] = {&g_shotCommonPlaces[0], &g_shotCommonPlaces[1], &g_shotCommonPlaces[2], &g_shotCommonPlaces[3], &g_shotCommonPlaces[4], &g_shotCommonPlaces[5], &g_shotCommonPlaces[6], &g_shotCommonPlaces[7], &g_shotCommonPlaces[8], &g_shotCommonPlaces[9], &g_shotCommonPlaces[10], &g_shotCommonPlaces[11], &g_shotCommonPlaces[12], &g_shotRound3Places[0], &g_shotRound3Places[1], &g_shotRound3Places[2]};
ShotPlace **g_shotPlaces[4] = {g_shotRound1List, g_shotRound2List, g_shotRound3List, g_shotRound1List};
/* The places' numbers in each round's list (the first 4), then the covers' lists (g_shotCovers). */
int g_shotPlaceCounts[21] = {17,15,16,15,1,16,2,17,0,1,13,1,14,2,15,0,1,18,2,19,0};
int *g_shotCovers[3] = {&g_shotPlaceCounts[4], &g_shotPlaceCounts[9], &g_shotPlaceCounts[16]};
char *g_shotSounds[7] = {"sakura3\\se\\system00.wav", "sakura3\\se\\system01.wav", "sakura3\\se\\system02.wav", "sakura3\\se\\system03.wav", "sakura3\\se\\shot08.wav", "sakura3\\se\\shot07.wav", 0};
int g_shotStep = 0;
int g_shotScrollX = 0;      /* the background's scroll between the rounds */
int D_00675340[2] = {0}; /* (nothing refers to it by its address) */
ShotTarget g_shotTargets[50] = {0};
int D_00676220[4] = {0}; /* (the slots' end: nothing else refers to it) */
int g_shotRound = 0;
int g_shotCounter = 0;      /* the scroll's steps */
int D_00676238[2] = {0}; /* (nothing refers to it by its address) */
int g_shotTimer = 0;        /* a step's wait, in frames */
int g_shotYield = 0;
int D_00676248 = 0;         /* (cleared at the start, never read: unclear) */
int g_shotHits = 0;
int g_shotSpawned = 0;
int g_shotPauseCursor = 0;     /* the pause's cursor (object 199) is shown */

void ShotFreeTargets(void);
int ShotIsRoundOver(void);
void ShotSpawnTarget();
void ShotMoveTargets(void);



/* Frees every target. */
void ShotFreeTargets(void){  ShotTarget *p=g_shotTargets; do { p->step=0; p++; } while((int)p<(int)&g_shotTargets[50]); g_shotSpawned=0; }

#pragma optimize("l", off)
void ShotFireAt(int x,int y) {




int flags=0;
if(g_shotRound>=0) {
int* t=g_shotCovers[g_shotRound];
int n;
for(n=*t++;n;n=*t++) {
if(MgObjectHitsPixel(*t,x,y)==1 && MgObjectHitsPixel(*t,x+0x18,y)==1 && MgObjectHitsPixel(*t,x,y+0x18)==1 && MgObjectHitsPixel(*t,x-0x18,y)==1 && MgObjectHitsPixel(*t,x,y-0x18)==1) flags|=n;
t++;
}
}
int bi=-1;
int i=0;
int best=bi;
ShotTarget* e=g_shotTargets;
for(;i<0x32;i++,++e) {
if(e->step<=0) continue;
if((flags&1)&&e->z>0x1fb) continue;
if((flags&2)&&e->z>0x1fd) continue;
if(e->left+e->x-0x18>=x) continue;
if(e->x+e->right+0x18<=x) continue;
if(e->y+e->top-0x18>=y) continue;
if(e->bottom+e->y+0x18<=y) continue;
int s=e->z==0x100?3:e->z==0x1fb?2:(e->z==0x1fd);
if(s>best){bi=i;best=s;}
}
if(bi>=0) {
ShotTarget* hit=&g_shotTargets[bi];
hit->step=-1000;
g_shotHits++;
MgPlaySound("sakura3\\se\\shot08.wav");
MgSetObjectWithZ(hit->object+0x32,hit->x,hit->y,MgGetObjectZ(hit->object)-1,best+0xf0,MGO_FREE_AT_END);
}
}
#pragma optimize("", on)
int ShotIsRoundOver(void)
{
  
  
  
  
  
  ShotTarget *p;
  if (g_shotSpawned < g_shotRoundTargets[g_shotRound]) return 0;
  for (p = g_shotTargets; (int)p < (int)&g_shotTargets[50]; p++) {
    if (p->step != 0) return 0;
  }
  g_shotSpawned = 0;
  return 1;
}

#pragma optimize("t",on)
void ShotSpawnTarget(){


if(g_shotRound>=0 && g_shotSpawned<g_shotRoundTargets[g_shotRound] && ((rand()&4095)*g_shotSpawnChance[g_shotRound])/4095==0){
int n=0;ShotTarget *slot=g_shotTargets;
while((int)slot<(int)&g_shotTargets[50]){if(!slot->step)break;slot++;++n;}
if(n!=50){
int group=g_shotRound;
int index=(rand()>>8)%g_shotPlaceCounts[group];
g_shotTargets[n].step=1;g_shotTargets[n].object=n+100;g_shotTargets[n].place=index;
ShotPlace *entry=g_shotPlaces[group][index];
g_shotTargets[n].x=entry->x*2;g_shotTargets[n].y=entry->y*2+16;
int r=rand()&3;
if(entry->size==0){g_shotTargets[n].z=511;g_shotTargets[n].anime=0;}
else if(entry->size==1){g_shotTargets[n].z=509;g_shotTargets[n].anime=10;}
else if(entry->size==2){g_shotTargets[n].z=507;g_shotTargets[n].anime=20;}
else {g_shotTargets[n].z=256;g_shotTargets[n].anime=30;r=3;}
g_shotTargets[n].anime+=g_shotColourAnimes[r];
switch(entry->size){
case 0:g_shotTargets[n].right=24;g_shotTargets[n].left=-40;g_shotTargets[n].bottom=0;g_shotTargets[n].top=-48;break;
case 1:g_shotTargets[n].right=40;g_shotTargets[n].left=-56;g_shotTargets[n].bottom=0;g_shotTargets[n].top=-80;break;
case 2:g_shotTargets[n].right=64;g_shotTargets[n].left=-64;g_shotTargets[n].bottom=0;g_shotTargets[n].top=-128;break;
case 3:g_shotTargets[n].right=96;g_shotTargets[n].left=-96;g_shotTargets[n].bottom=0;g_shotTargets[n].top=-224;break;
}
++g_shotSpawned;
entry=g_shotPlaces[g_shotRound][g_shotTargets[n].place];
if(entry->size==3){g_shotTargets[n].motion=2;return;}
if(entry->kind==2){g_shotTargets[n].motion=3;return;}
if(!entry->moves){g_shotTargets[n].motion=0;return;}
g_shotTargets[n].motion=1;
}}
}
#pragma optimize("",on)
void ShotMoveAcross(ShotTarget* p)
{
  switch(p->step){
  case -1000:
    p->motion=4;
    break;
  case 1:
    if(p->z==0x1ff){rand();p->dx=-2;}
    else {int v=rand();p->dx=(-1-v%3)*2;}
    if(g_shotPlaces[g_shotRound][p->place]->flags&1)p->dx=-p->dx;
    p->step++;
    MgSetObjectWithZ(p->object,p->x,p->y,p->z,p->anime,0);
    break;
  case 2:
    p->x+=p->dx;
    MgSetObjectX(p->object,p->x);
    if((p->dx<0&&p->x<-0x40)||(p->dx>0&&p->x>0x2c0)){p->step=0;MgSetObjectAnime(p->object,0);}
    break;
  }
}

void ShotMoveWave(ShotTarget* p)
{
  switch(p->step){
  case -1000:
    p->motion=5;
    break;
  case 1:
    p->baseY=p->y;
    {int v=rand();p->dx=(-1-v%3)*2;}
    if(g_shotPlaces[g_shotRound][p->place]->flags&1)p->dx=-p->dx;
    {int v=rand();p->dy=(v&0xf)*2+0x20;}
    {int v=rand();p->phaseSpeed=((v&0xf)+2)/2;}
    p->step++;
    p->phase=0;
    MgSetObjectWithZ(p->object,p->x,p->y,p->z,p->anime,0);
    MgSetObjectWithZ(p->object+0x32,0,0,0,9,0);
    MgSetObjectParent(p->object+0x32,p->object);
    break;
  case 2:
    p->x+=p->dx;
    p->y=(MgSin(p->phase)*p->dy>>0x10)+p->baseY;
    p->phase+=p->phaseSpeed;
    MgSetObjectX(p->object,p->x);
    MgSetObjectY(p->object,p->y);
    if((p->dx<0&&p->x<-0x40)||(p->dx>0&&p->x>0x2c0)){p->step=0;MgSetObjectAnime(p->object,0);MgSetObjectAnime(p->object+0x32,0);}
    break;
  }
}

void ShotMoveUpDown(ShotTarget* p)
{
  switch(p->step){
  case -1000:
    p->motion=4;
    break;
  case 1:
    p->timer=0;
    {int v=rand();p->x=(v%200)*2+0x78;}
    p->dy=(g_shotPlaces[g_shotRound][p->place]->flags&2)?8:-8;
    p->step++;
    MgSetObjectWithZ(p->object,p->x,p->y,p->z,p->anime,0);
    break;
  case 2:
    p->y+=p->dy;
    if(p->timer++>=0x20){p->timer=0;p->step=3;}
    MgSetObjectY(p->object,p->y);
    break;
  case 3:
    if(p->timer++>=0x1e){p->timer=0;p->step=4;}
    break;
  case 4:
    p->y-=p->dy;
    if(p->timer++>=0x20){p->timer=0;p->step=0;MgSetObjectAnime(p->object,0);}
    MgSetObjectY(p->object,p->y);
    break;
  }
}

void ShotMoveOutAndBack(ShotTarget* p){
switch(p->step){
case -1000:p->motion=4;break;
case 1:{p->timer=0;ShotPlace* info=g_shotPlaces[g_shotRound][p->place];if(info->size==0){p->dx=-1;p->dy=-1;}else{p->dx=-2;p->dy=-2;}if(info->flags&1)p->dx=-p->dx;p->step=2;MgSetObjectWithZ(p->object,p->x,p->y,p->z,p->anime,0);break;}
case 2:p->x+=p->dx;p->y+=p->dy;if(p->timer++>=32){p->timer=0;p->step=3;}MgSetObjectX(p->object,p->x);MgSetObjectY(p->object,p->y);break;
case 3:if(p->timer++>=30){p->timer=0;p->step=4;}break;
case 4:p->x-=p->dx;p->y-=p->dy;if(p->timer++>=32){p->timer=0;p->step=0;MgSetObjectAnime(p->object,0);}MgSetObjectX(p->object,p->x);MgSetObjectY(p->object,p->y);break;
}}

void ShotMoveHit(ShotTarget* p)
{
  switch(p->step){
  case -1000:
    p->dx=0;
    p->step=-999;
    MgSetObjectFlag(p->object,0x10,1);
    MgSetObjectFlag(p->object,0x200,1);
    MgSetObjectPitch(p->object,0);
    break;
  case -999:
    p->dx+=3;
    if(p->dx>0x40){p->step=0;MgSetObjectAnime(p->object,0);}
    MgSetObjectPitch(p->object,p->dx);
    break;
  }
}

void ShotMoveFalling(ShotTarget* p)
{
  switch(p->step){
  case -1000:
    p->dy=-0xc;
    p->dx=0;
    p->step=-999;
    MgSetObjectFlag(p->object,0x10,1);
    MgSetObjectFlag(p->object,0x200,1);
    MgSetObjectPitch(p->object,0);
    break;
  case -999:
    p->dx+=2;
    p->dy+=1;
    p->y+=p->dy/2;
    if(p->y>0x260){p->step=0;MgSetObjectAnime(p->object,0);}
    MgSetObjectY(p->object,p->y);
    MgSetObjectPitch(p->object,p->dx);
    break;
  }
}

/* Moves every target by its motion. */
void ShotMoveTargets(void)
{
  ShotTarget *p;
  p = g_shotTargets;
  do {
    if (p->step != 0) {
      switch (p->motion) {
      case 0: ShotMoveAcross(p); break;
      case 1: ShotMoveWave(p); break;
      case 2: ShotMoveUpDown(p); break;
      case 3: ShotMoveOutAndBack(p); break;
      case 4: ShotMoveHit(p); break;
      case 5: ShotMoveFalling(p); break;
      }
    }
    p++;
  } while ((int)p < (int)&g_shotTargets[50]);
}



int MgShotProc(int mode)
{
  int RunMinigameFrontScreen(...);
  int EndMinigame(...);
  void MgEndSe();
  int MgSetSoundList(...);
  int MgEndBgm(...);
  int MinigameRecordScore(...);
  int ShotFireAt(...);
  int x;
  int v;
  int y;
  int key;
  

  switch (RunMinigameFrontScreen(mode)) {
  case 1: goto paused;
  case 2: mode=2; RunMinigameFrontScreen(2); break;
  case 3: EndMinigame(); return 1;
  }
  if(g_shotPauseCursor) {MgSetCursorObject(199,0); g_shotPauseCursor=0;}
  if(mode==2) g_shotStep=-1;
  g_shotYield=0;
  do {
    switch(g_shotStep) {
    case -1:
      D_00676248=0; MgClearAll(); g_shotPauseCursor=0;
      MgSetSoundList(((unsigned char*)&g_shotSounds)); MgSetLetterbox(1); g_shotStep=0;
    case 0:
        MgSetClipRect(0,0x10,0x280,0x1d0);
        g_shotHits = 0;
        MgSetObjectWithZ(2,0,0,0x80,5,0);
        MgSetObjectWithZ(0x14,0,0x10,0x80,0x14,0);
        MgSetObjectWithZ(0x15,0,0x30,0x80,0x15,0);
        MgSetObjectWithZ(0x16,0x260,0x30,0x80,0x16,0);
        MgSetObjectWithZ(0x17,0,0x1b0,0x80,0x17,0);
        MgSetObjectWithZ(0x18,0x40,0x130,0x200,0x18,0);
        MgSetObjectWithZ(0x19,0x20,0x130,0x200,0x19,0);
        MgSetObjectWithZ(0x1a,0x40,400,0x200,0x1a,0);
        MgSetObjectWithZ(0x1b,0x240,0x130,0x200,0x1b,0);
        MgSetObjectWithZ(4,0,0x10,0x80,0x1e,0);
        MgSetObjectWithZ(5,0x248,0x10,0x80,0x1f,0);
        MgSetObjectWithZ(6,0x38,0x10,0x80,0x20,0);
        g_shotScrollX = 0;
        MgSetObjectWithZ(10,0,0x10,0x200,10,0);
        MgSetObjectWithZ(0xb,0x400,0,0x200,0xb,0);
        MgSetObjectParent(0xb,10);
        MgSetObjectWithZ(0xc,0x800,0,0x200,0xc,0);
        MgSetObjectParent(0xc,10);
        MgSetObjectWithZ(0x10,0x20,0xa0,0x1fc,0x10,0);
        MgSetObjectWithZ(0x11,0x1a0,200,0x1fe,0x11,0);
        MgSetObjectWithZ(0xd,800,0x10,0x1fc,0xd,0);
        MgSetObjectWithZ(0xe,0x4a0,0x40,0x1fc,0xe,0);
        MgSetObjectWithZ(0xf,0x3e0,0xb8,0x1fe,0xf,0);
        MgSetObjectWithZ(0x12,0x640,0x10,0x1fc,0x12,0);
        MgSetObjectWithZ(0x13,0x640,0xd8,0x1fe,0x13,0);
        MgSetObjectWithZ(1,0x210,0x20,0x80,400,0x80);
        MgSetObjectNumber(1,g_shotHits,3);
        g_shotRound = 0xffffffff;
        ((int (*)(...))ShotFreeTargets)();
        MgPlayBgm("sakura1\\bgm\\minigame.wav");
        MgSetFade(0,0);
        g_shotStep = 10000;

      g_shotYield=1; break;
    case 10000:
      if(MgGetFade()<256) {MgSetFade(MgGetFade()+8,0); g_shotYield=1;break;}
      g_shotTimer=30; g_shotStep=10001;
    case 10001:
      if(g_shotTimer--){g_shotYield=1;break;}
      g_shotRound=0; g_shotStep=10002;
    case 10002:
      if(ShotIsRoundOver()==1){g_shotStep=10003;break;}
      g_shotTimer=1;g_shotStep=10004;
    case 10004:
      if(g_shotTimer--){g_shotYield=1;break;}
      g_shotStep=10002;break;
    case 10003:
      g_shotRound=-1;g_shotTimer=30;g_shotStep=10005;
    case 10005:
      if(g_shotTimer--){g_shotYield=1;break;}
      MgPlaySound("sakura3\\se\\shot10.wav");g_shotCounter=0;g_shotStep=10006;
    case 10006:
      if(g_shotCounter>=100){g_shotStep=10007;break;}
      MgSetObjectX(10,g_shotScrollX);
      MgSetObjectX(16,g_shotScrollX+32);
      MgSetObjectX(17,g_shotScrollX+416);
      MgSetObjectX(13,g_shotScrollX+800);
      MgSetObjectX(14,g_shotScrollX+1184);
      MgSetObjectX(15,g_shotScrollX+992);
      g_shotScrollX-=8;g_shotTimer=1;g_shotStep=10008;
    case 10008:
      if(g_shotTimer--){g_shotYield=1;break;}
      ++g_shotCounter;g_shotStep=10006;break;
    case 10007:
      MgEndSe();MgPlaySound("sakura3\\se\\shot11.wav");g_shotTimer=30;g_shotStep=10009;
    case 10009:
      if(g_shotTimer--){g_shotYield=1;break;}
      g_shotRound=1;g_shotStep=10010;
    case 10010:
      if(ShotIsRoundOver()==1){g_shotStep=10011;break;}
      g_shotTimer=1;g_shotStep=10012;
    case 10012:
      if(g_shotTimer--){g_shotYield=1;break;}
      g_shotStep=10010;break;
    case 10011:
      g_shotRound=-1;g_shotTimer=30;g_shotStep=10013;
    case 10013:
      if(g_shotTimer--){g_shotYield=1;break;}
      MgPlaySound("sakura3\\se\\shot10.wav");g_shotCounter=0;g_shotStep=10014;
    case 10014:
      if(g_shotCounter>=100){g_shotStep=10015;break;}
      MgSetObjectX(10,g_shotScrollX);
      MgSetObjectX(13,g_shotScrollX+800);
      MgSetObjectX(14,g_shotScrollX+1184);
      MgSetObjectX(15,g_shotScrollX+992);
      MgSetObjectX(18,g_shotScrollX+1600);
      MgSetObjectX(19,g_shotScrollX+1600);
      g_shotScrollX-=8;g_shotTimer=1;g_shotStep=10016;
    case 10016:
      if(g_shotTimer--){g_shotYield=1;break;}
      ++g_shotCounter;g_shotStep=10014;break;
    case 10015:
      MgEndSe();MgPlaySound("sakura3\\se\\shot11.wav");g_shotTimer=30;g_shotStep=10017;
    case 10017:
      if(g_shotTimer--){g_shotYield=1;break;}
      g_shotRound=2;g_shotStep=10018;
    case 10018:
      if(ShotIsRoundOver()==1){g_shotStep=10019;break;}
      g_shotTimer=1;g_shotStep=10020;
    case 10020:
      if(g_shotTimer--){g_shotYield=1;break;}
      g_shotStep=10018;break;
    case 10019:
      g_shotRound=-1;g_shotTimer=30;g_shotStep=10021;
    case 10021:
      if(g_shotTimer--){g_shotYield=1;break;}
    if (g_shotHits >= 80) SetMinigameRegister(2,2);
    else if (g_shotHits >= 60) SetMinigameRegister(2,1);
    else SetMinigameRegister(2,0);
    if (g_shotHits >= 95) {
      SetMinigameRegister(9,1);
    }
    MinigameRecordScore(g_shotHits);
    MgSetFade(0x100,0);
    g_shotStep = 0x2726;
      g_shotYield=1;break;
    case 10022:
      if(MgGetFade()>0) MgSetFade(MgGetFade()-8,0);
      else {MgEndBgm();EndMinigame();}
      g_shotYield=1;break;
    }
  }while(!g_shotYield);
  x = MgTakeKey(1);
  if (x == 1) {
    MgPlaySound("sakura3\\se\\shot07.wav");
    ShotFireAt(MgGetMouseX(),MgGetMouseY());
    MgSetObjectNumber(1,g_shotHits,3);
  }
  ((int (*)(...))ShotSpawnTarget)();
  ((int (*)(...))ShotMoveTargets)();
  x = MgGetMouseX();
  y = MgGetMouseY();
  key = MgTakeKey(0x800000);
  if (key == 1) {
    x = x - 0x10;
  }
  else {
    key = MgTakeKey(0x1000000);
    if (key == 1) {
      x = x + 0x10;
    }
  }
  key = MgTakeKey(0x200000);
  if (key == 1) {
    y = y - 0x10;
  }
  else {
    key = MgTakeKey(0x400000);
    if (key == 1) {
      y = y + 0x10;
    }
  }
  MgSetMouse(x,y);
  v = MgGetMouseX();
  MgSetObjectX(2,v);
  v = MgGetMouseY();
  MgSetObjectY(2,v);
  return 1;
paused:
  if(!g_shotPauseCursor){MgSetCursorObject(199,495);g_shotPauseCursor=1;}
  return 1;
}

