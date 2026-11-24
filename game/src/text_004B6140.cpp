/* 19 functions from 0x004B6140 to 0x004B7120: one of the game's original objects (the pair attacks' common part,
   "Gattai": the finishing moves' table, then its strings). A pair attack (ATTACK_GATTAI): the actor's two parts
   play their opening; then the partner's own task ("Gattai::EachCharacter", g_gattaiCharacters[actor->pair]) runs
   over a frozen copy of the screen (or, for Maria and Kanna, after a fade), with sparkles ("Gattai::KiraKira%d");
   when it sets g_gattaiDone, two rings ("Gattai::Donuts1", "Gattai::Donut2") and the flash ("Gattai::Akira").
   The pairs' files also use its letterbox ("...::Window": GattaiWindow) and the tile helpers (SlgTargetAt ...). */
#include "common.h"
#include <windows.h>
#include "slgact.h"

/* The object's data, in the order the game has it. */
void GattaiSakura(); void GattaiSumire(); void GattaiMaria(); void GattaiIris(); void GattaiKoran(); void GattaiKanna();
/* each partner's part of the pair attack, by actor->pair: (Ogami's own, as Sakura's), Sakura, Sumire, Maria, Iris,
   Kohran, Kanna */
void (*g_gattaiCharacters[7])() = {GattaiSakura, GattaiSakura, GattaiSumire, GattaiMaria, GattaiIris, GattaiKoran, GattaiKanna};
/* 1: the pair's part after a fade (GattaiRunFade), not over a frozen screen (GattaiRun) */
char g_gattaiFades[8] = {0, 0, 0, 1, 0, 0, 1, 0};
unsigned char g_gattaiWindowClose = 0;  /* the pairs set it to close the letterbox */
SlgActor* D_00AFE184 = 0;           /* (the actor; set, never read) */
char g_gattaiAkiraDone = 0;
int g_gattaiScreen = 0;                 /* a sprite of the frozen screen */
int g_gattaiRings2 = 0;                 /* the rings started (GattaiRunFade's) */
char g_gattaiRingsDone = 0;
SlgActor* g_gattaiActor = 0;
unsigned char g_gattaiEndParts = 0;     /* set by a partner: its tasks end */
int g_gattaiBandTop = 0;                /* the letterbox's drawn sprites */
int g_gattaiBandBottom = 0;
int g_gattaiScreenShown = 0;
int D_00AFE1AC = 0; /* (nothing refers to it by its address) */
int g_gattaiMiddleX = 0;                /* halfway between the actor's two parts: the effects' place */
int g_gattaiMiddleY = 0;
int g_gattaiRings = 0;                  /* the rings started (GattaiRun's) */
SlgAttackAnime* g_gattaiAnime = 0;
int D_00AFE1C0 = 0;                     /* D_00AE8EF4 before the attack */
SlgPoint* g_gattaiTarget = 0;
int g_gattaiBand = 0;                   /* the letterbox's band (640x64) */
int g_gattaiFadeStart = 0;
int g_gattaiClearBack = 0;              /* GetClearBack's before */
int g_gattaiStart = 0;
int g_gattaiSparkles = 0;               /* the 8-frame periods counted */
int g_gattaiPartDX = 0;                 /* the second part from the first (-64 pixels) */
unsigned char g_gattaiDone = 0;         /* the partner's task sets it when its part is over */
int D_00AFE1E4[2] = {0}; /* (nothing refers to it by its address) */




void GattaiKiraKira(SlgTask* task);

SlgTask* GattaiStartTask(SlgTask* owner, void (*run)(SlgTask*), SlgAnime* from, SlgPoint* at, const char* name);
void GattaiDonut(SlgTask*);
void GattaiAkira(SlgTask*);
int GeneralManeger(...);





extern SlgActor* g_slgAttacker;   /* the actor attacking */


extern signed char g_slgDamageCount, g_slgDamageMembers[];
extern char D_0053C950;
void SlgSnapToCellHeight(int *, int, int);
GattaiPart* GattaiWindowIn(SlgTask*);
GattaiPart* GattaiWindowOut(SlgTask*);
void GattaiWindowDraw(GattaiPart*);
void RemoveSprBufVar(void *);
void FreeSpriteVar(void *);
void SlgEndTask(SlgTask*);

void GattaiStart(SlgActor*,SlgPoint*);
/* The pair attack (g_gattaiAttacks' entry). */
void GattaiAttack(SlgActor* actor,SlgPoint* target){SlgAttackAnime* SlgNewAttackFx(SlgActor*);int SlgHideAnime(...);int SlgFadeBgmToHalfSlow(...);void GattaiRun(SlgActor*,SlgPoint*);void SlgFreeAnimes(SlgAnime**,int);void SlgFreeAttackFx(SlgAttackAnime*);int func_0046BBA0(...);int SlgFadeBgmToFullSlow(...);void SlgSetActorState(SlgActor*,int);void GattaiRunFade(SlgActor*,SlgPoint*);extern int D_00AE8EF4;extern unsigned short g_slgFlags;switch(actor->step){case 0:g_gattaiAnime=SlgNewAttackFx(actor);if(g_gattaiAnime)++actor->step;return;case 1:SlgHideAnime(actor->anime->handle);actor->unit.pair=actor->character;g_gattaiActor=actor;GattaiStart(actor,target);g_gattaiScreen=0;g_gattaiScreenShown=0;g_slgFlags=(*(unsigned int*)&g_slgFlags&0xfffb)|128;SlgFadeBgmToHalfSlow();D_00AFE1C0=D_00AE8EF4;D_00AE8EF4=1;++actor->step;GattaiRun(actor,target);return;case 100:SlgFreeAnimes(g_gattaiAnime->parts,(int)g_gattaiAnime->partCount);SlgFreeAttackFx(g_gattaiAnime);g_slgFlags|=6;func_0046BBA0();g_slgFlags&=~160;D_00AE8EF4=D_00AFE1C0;SlgFadeBgmToFullSlow();SlgSetActorState(actor,7);return;default:if(!g_gattaiFades[actor->unit.pair])GattaiRun(actor,target);else GattaiRunFade(actor,target);}}

/* The opening: the actor's two parts, the second's animation 1. */
void GattaiStart(SlgActor* actor,SlgPoint* target)
{
  void SlgFindDamageMembers();
  void SlgNewAnimes(SlgAnime**,SlgAnime*,int);
  int SlgPlayAnime(int,int,SlgAnime*,int);

  g_slgAttacker = actor;
  SlgFindDamageMembers();
  D_00AFE184 = actor;
  g_gattaiTarget = target;
  g_gattaiDone = 0;
  g_gattaiAnime->partCount = 2;
  SlgNewAnimes(g_gattaiAnime->parts,actor->anime,2);
  g_gattaiAnime->parts[0]->flags = 1;
  g_gattaiAnime->parts[1]->flags = 1;
  g_gattaiAnime->parts[0]->depth =
       actor->anime->depth + -0x18;
  g_gattaiAnime->parts[1]->depth =
       actor->anime->depth + -0x19;
  g_gattaiAnime->parts[0]->timer = 0;
  g_gattaiAnime->parts[1]->timer = 0;
  SlgPlayAnime(g_gattaiAnime->images,1,g_gattaiAnime->parts[1],4);
  g_gattaiPartDX = 0xffc00000;
  g_gattaiAnime->wait = 0;
  g_gattaiAnime->field_96 = 0;
  return;
}

/* The attack over a frozen screen: when the opening is over, the screen copied into a sprite (planes 2 and 12),
   the targets hidden, the partner's task; sparkles every 8 frames until it is done; the rings, the flash. */
void GattaiRun(SlgActor* actor,SlgPoint* pos){
int GetGameTime(...),IsAnimeFinished(int);SlgTask* SlgStartTask(...);int SlgToneDown(...),SlgFadeFromBlack(...);void SlgMoveAnime(int,SlgPoint*);
int ComposePlanes(...),GetSurface(...),NewSpriteFromSurface(...),SlgPutSprite(...),GetClearBack(...),SetClearBack(...);
int SlgHideDamageMembers(short),SlgShowDamageMembers(short);
extern unsigned short g_slgFlags;
SlgPoint xy;RECT rect;char text[256];
int now=GetGameTime();
int elapsed=now>=g_gattaiStart?now-g_gattaiStart:now-g_gattaiStart;
int frames=elapsed*60/1000;
switch(actor->step){
case 2:if(IsAnimeFinished(g_gattaiAnime->parts[0]->handle)&&IsAnimeFinished(g_gattaiAnime->parts[1]->handle)){
((int (__stdcall*)(void*,int,int,int,int))SetRect)(&rect,0,0,640,480);
ComposePlanes(2,12);
g_gattaiScreen=NewSpriteFromSurface(0,0,GetSurface(2),&rect,0);
g_gattaiScreenShown=SlgPutSprite(&D_0053C950,g_gattaiScreen,0,0,4,1,511,0);
g_gattaiClearBack=GetClearBack();SetClearBack(0);
SlgHideDamageMembers((short)g_slgDamageCount);g_slgFlags=(*(unsigned*)&g_slgFlags&0xfff9)|96;
g_gattaiAnime->wait=0;
SlgStartTask(GeneralManeger,g_gattaiCharacters[actor->unit.pair],"Gattai::EachCharacter");
g_gattaiSparkles=0;g_gattaiStart=now;actor->step=5;
}break;
case 5:
frames/=8;if(frames>g_gattaiSparkles){g_gattaiSparkles=frames;wsprintfA(text,"Gattai::KiraKira%d",frames);GattaiStartTask((SlgTask*)GeneralManeger,GattaiKiraKira,actor->anime,(SlgPoint*)&g_gattaiMiddleX,text);}
if(g_gattaiDone==1){g_gattaiAnime->wait=0;g_gattaiRings=0;g_gattaiRingsDone=0;g_gattaiStart=now;SlgToneDown(1);SlgFadeFromBlack(0);actor->step=8;}break;
case 8:
if(!g_gattaiRings){GattaiStartTask((SlgTask*)GeneralManeger,GattaiDonut,actor->anime,(SlgPoint*)&g_gattaiMiddleX,"Gattai::Donuts1");++g_gattaiRings;}
else if(frames>=15&&g_gattaiRings==1){SlgTask* obj=GattaiStartTask((SlgTask*)GeneralManeger,GattaiDonut,actor->anime,(SlgPoint*)&g_gattaiMiddleX,"Gattai::Donut2");if(obj)obj->arg=1;++g_gattaiRings;}
else if(g_gattaiRingsDone>=2){g_gattaiAkiraDone=0;if(!GattaiStartTask((SlgTask*)GeneralManeger,GattaiAkira,actor->anime,(SlgPoint*)&g_gattaiMiddleX,"Gattai::Akira"))g_gattaiAkiraDone=1;actor->step=9;}goto tick;
case 9:if(g_gattaiAkiraDone==1){g_slgFlags&=~64;RemoveSprBufVar(&g_gattaiScreenShown);FreeSpriteVar(&g_gattaiScreen);SlgShowDamageMembers((short)g_slgDamageCount);SetClearBack(g_gattaiClearBack);actor->step=100;}
tick:++g_gattaiAnime->wait;   /* (here the frames counted) */
}
/* the parts follow the target, the second 64 pixels to the left; the middle between them */
xy.x=pos->x;xy.y=pos->y;xy.x+=g_gattaiPartDX;
SlgMoveAnime(g_gattaiAnime->parts[0]->handle,pos);
SlgMoveAnime(g_gattaiAnime->parts[1]->handle,&xy);
int x=xy.x,y=xy.y;g_gattaiMiddleX=(pos->x+x)>>1;g_gattaiMiddleY=(pos->y+y)>>1;
}

/* The attack after a fade (Maria's and Kanna's pairs): as GattaiRun, without the frozen screen or the sparkles. */
void GattaiRunFade(SlgActor* actor,SlgPoint* pos){
int GetGameTime(...),IsAnimeFinished(int),SlgFadeToBlack(...),SlgIsFadeDone(...);SlgTask* SlgStartTask(...);int func_0046BBA0(...),SlgToneDown(...),SlgFadeFromBlack(...);void SlgMoveAnime(int,SlgPoint*);
int SlgHideDamageMembers(short),SlgShowDamageMembers(short);
extern unsigned short g_slgFlags;
SlgPoint xy;
int now=GetGameTime();
int elapsed=now>=g_gattaiFadeStart?now-g_gattaiFadeStart:now-g_gattaiFadeStart;
int frames=elapsed*60/1000;
switch(actor->step){
case 2:if(IsAnimeFinished(g_gattaiAnime->parts[0]->handle)&&IsAnimeFinished(g_gattaiAnime->parts[1]->handle)){g_gattaiAnime->wait=0;SlgFadeToBlack(48);actor->step=3;}break;
case 3:if(SlgIsFadeDone()){SlgHideDamageMembers((short)g_slgDamageCount);g_slgFlags=(*(unsigned*)&g_slgFlags&0xfff9)|32;SlgStartTask(GeneralManeger,g_gattaiCharacters[actor->unit.pair],"Gattai::EachCharacter");g_gattaiFadeStart=now;actor->step=5;}break;
case 5:if(g_gattaiDone==1){g_gattaiAnime->wait=0;g_gattaiFadeStart=now;g_gattaiRingsDone=0;g_gattaiRings2=0;actor->step=7;}break;
case 7:if(frames>=5){g_gattaiAnime->wait=0;g_gattaiFadeStart=now;func_0046BBA0();SlgShowDamageMembers((short)g_slgDamageCount);g_slgFlags|=6;SlgToneDown(1);SlgFadeFromBlack(0);actor->step=8;}break;
case 8:
if(!g_gattaiRings2){GattaiStartTask((SlgTask*)GeneralManeger,GattaiDonut,actor->anime,(SlgPoint*)&g_gattaiMiddleX,"Gattai::Donuts1");++g_gattaiRings2;}
else if(frames>=15&&g_gattaiRings2==1){SlgTask* obj=GattaiStartTask((SlgTask*)GeneralManeger,GattaiDonut,actor->anime,(SlgPoint*)&g_gattaiMiddleX,"Gattai::Donut2");if(obj)obj->arg=1;++g_gattaiRings2;}
else if(g_gattaiRingsDone>=2){g_gattaiAkiraDone=0;if(!GattaiStartTask((SlgTask*)GeneralManeger,GattaiAkira,actor->anime,(SlgPoint*)&g_gattaiMiddleX,"Gattai::Akira"))g_gattaiAkiraDone=1;actor->step=9;}goto tick;
case 9:if(g_gattaiAkiraDone==1)actor->step=100;
tick:++g_gattaiAnime->wait;
}
if(actor->step!=5){
xy.x=pos->x;xy.y=pos->y;xy.x+=g_gattaiPartDX;
SlgMoveAnime(g_gattaiAnime->parts[0]->handle,pos);
SlgMoveAnime(g_gattaiAnime->parts[1]->handle,&xy);
int x=xy.x,y=xy.y;g_gattaiMiddleX=(pos->x+x)>>1;g_gattaiMiddleY=(pos->y+y)>>1;
}
}

/* Starts one of the attack's tasks at a point, drawn at another sprite's z. */
SlgTask* GattaiStartTask(SlgTask* owner, void (*run)(SlgTask*), SlgAnime* from, SlgPoint* at, const char* name) {
SlgTask* SlgStartTask(...);
SlgTask* task=SlgStartTask(owner,run,name); if(!task) return 0;
SlgAnime* s=(SlgAnime*)::operator new(72); task->sprite=s;
if(!s) { SlgEndTask(task); return 0; }
unsigned int* q=(unsigned int*)s; for(int i=18;i;i--) *q++=0;   /* (cleared a word at a time, as the game's) */
s->x=at->x; s->y=at->y; short z=from->depth; s->flags=0; s->depth=z; s->timer=0; s->userState=0; return task;
}

/* A ring: grows (its scale in field_10: 1, then (frames + 2) / 2) up to 4; ends when both have. */
void GattaiDonut(SlgTask* task)
{
  int SlgPlayAnime(int,int,SlgAnime*,int);
  void SlgScaleAnime(int,int*);
  void StopAnime(int*);
  int v;
  int xy[2];
  SlgAnime* obj = task->sprite;

  switch (task->state) {
  case 0:
    if (task->arg == 0) obj->depth += 2;
    else obj->depth += 1;
    obj->flags = 0;
    SlgPlayAnime(g_gattaiAnime->images2,1,obj,4);
    task->field_10 = 0x10000;
    task->state += 1;
    task->startTime = task->now;
    return;
  case 1:
    v = (task->frames + 2) << 15;
    task->field_10 = v;
    xy[0] = xy[1] = v;
    SlgScaleAnime(obj->handle,xy);
    if (task->field_10 >= 0x40000) task->state += 1;
    return;
  case 2:
    g_gattaiRingsDone += 1;
    task->state += 1;
  case 3:
    xy[0] = xy[1] = task->field_10;
    if (g_gattaiRingsDone >= 2) {
      StopAnime(&obj->handle);
      SlgEndTask(task);
    }
  }
}

/* The flash ("Akira"): drawn over everything, growing from 1/2 to 6. */
void GattaiAkira(SlgTask* task){int SlgPlayAnime(int,int,SlgAnime*,int);void SlgSetAnimeAlpha(SlgAnime*,int);void SlgScaleAnime(int,int*);void StopAnime(int*);int xy[2];SlgAnime* obj=task->sprite;switch(task->state){case 0:obj->depth=64000;obj->flags=0;SlgPlayAnime(g_gattaiAnime->images2,0,obj,4);SlgSetAnimeAlpha(obj,0x90000);task->startTime=task->now;task->field_10=0x8000;++task->state;break;case 1:task->field_10=task->frames*0xccc+0x8000;xy[0]=xy[1]=task->field_10;SlgScaleAnime(obj->handle,xy);if(task->field_10>=0x60000)++task->state;break;case 2:g_gattaiAkiraDone=1;StopAnime(&obj->handle);SlgEndTask(task);}}

/* A sparkle: somewhere up to 64 pixels either side of the middle and 63 above. */
void GattaiKiraKira(SlgTask* task)
{
    
    int SlgRand(...); void SlgPlayAnimeOnce(int*); int SlgPlayAnime(int,int,SlgAnime*,int);
    SlgAnime* o = task->sprite;
    switch (task->state) {
    case 0:
        o->depth--;
        o->flags = 1;
        o->x += ((SlgRand() & 0x7f00) - 0x4000) << 8;
        o->y -= (SlgRand() & 0x3f00) << 8;
        SlgPlayAnime(g_gattaiAnime->images2, 2, o, 4);
        SlgPlayAnimeOnce(&o->handle);
        task->state++;
    case 1:
        if (o->handle == 0)
            task->state++;
        break;
    case 2:
        SlgEndTask(task);
        break;
    }
}

/* The letterbox (the pairs' "...::Window" tasks; its GattaiPart: state 0 opening, 1 open, 2 closing, 3 closed, y
   the bands' offset, -240 out of the screen, -176 64 pixels in): two black bands slide in from the top and the bottom, stay until
   g_gattaiWindowClose, then slide out. */
void GattaiWindow(SlgTask* task) {
void GattaiWindowOpen(SlgTask*),GattaiWindowRun(SlgTask*);
switch(task->state) {
case 0:
 GattaiWindowOpen(task);
 ++task->state;
 break;
case 1:
 GattaiWindowRun(task);
 break;
default:
 SlgEndTask(task);
 break;
}
}

void GattaiWindowOpen(SlgTask* task) {int ClearSurface(...);int GetSurface(int);int NewSpriteFromSurface(...);RECT r;GattaiPart *q=(GattaiPart*)::operator new(0xb8);task->data[0]=q;int *w=(int*)q;for(int i=0;i<0x2e;i++)w[i]=0;q->field_03=0;q->anime=0;q->field_00[1]=0;q->field_00[0]=0;q->phase=0;q->lastState=0;q->state=0;q->y=0xff100000;q->startY=0xff100000;task->startTime=task->now;((int (__stdcall *)(void*,int,int,int,int))SetRect)(&r,0,0,0x280,0x40);ClearSurface(0xc,0);g_gattaiBand=NewSpriteFromSurface(0,0,GetSurface(0xc),&r,0);g_gattaiBandTop=0;g_gattaiBandBottom=0;g_gattaiWindowClose=0;task->startTime=task->now;}

void GattaiWindowRun(SlgTask* task)
{
  GattaiPart* o = (GattaiPart*)task->data[0];

  if (o->lastState != o->state) {
    o->phase = 0;
  }
  o->lastState = o->state;
  switch (o->state) {
  case 0:
    GattaiWindowIn(task);
    break;
  case 1:
    if (g_gattaiWindowClose == 1) {
      o->startY = o->y;
      task->startTime = task->now;
      o->state = 2;
    }
    break;
  case 2:
    GattaiWindowOut(task);
    break;
  default:
    RemoveSprBufVar(&g_gattaiBandBottom);
    RemoveSprBufVar(&g_gattaiBandTop);
    FreeSpriteVar(&g_gattaiBand);
    SlgEndTask(task);
    return;
  }
  GattaiWindowDraw(o);
}

/* The bands slide in, 2 pixels a frame, until 64 pixels show. */
GattaiPart* GattaiWindowIn(SlgTask* task)
{
  GattaiPart* o = (GattaiPart*)task->data[0];
  int v = task->frames * 0x20000;

  v += *(volatile int *)&o->startY;
  o->y = v;
  if (v >= (int)0xff500000) {
    o->y = 0xff500000;
    o->state = 1;
  }
  return o;
}

/* They slide out. */
GattaiPart* GattaiWindowOut(SlgTask* task)
{
  GattaiPart* o = (GattaiPart*)task->data[0];
  int delta = task->frames * 0x20000;
  int v = *(volatile int *)&o->startY - delta;

  o->y = v;
  if (v <= (int)0xff100000) {
    o->y = 0xff100000;
    g_gattaiWindowClose = 0;
    o->state = 3;
  }
  return o;
}

void GattaiWindowDraw(GattaiPart* o) {
int SlgPutSprite(...);
RemoveSprBufVar(&g_gattaiBandTop); RemoveSprBufVar(&g_gattaiBandBottom);
g_gattaiBandTop=SlgPutSprite(&D_0053C950,g_gattaiBand,0,(short)(o->y>>16)+176,4,0,-1100,0);
g_gattaiBandBottom=SlgPutSprite(&D_0053C950,g_gattaiBand,0,(short)(-o->y>>16)+240,4,0,-1100,0);
}

#pragma optimize("", on)
/* A sprite's animation's frame. */
int SlgAnimeFrame(SlgAnime* s){int GetAnimeCurrentFrame(int);return GetAnimeCurrentFrame(s->handle);}

int SlgSnapToCell(...);
/* Whether two map positions (16.16) are on one tile (SlgSnapToCell's). */
int SlgSameTile(int* a,int* b) { SlgCell v; SlgCell& tile=*(SlgCell*)&a;   /* (a's tile in the parameter's own slot, as the game's) */
SlgSnapToCell(&tile,(int)(short)(a[0]>>16),(int)(short)(a[1]>>16)); SlgSnapToCell(&v,(int)(short)(b[0]>>16),(int)(short)(b[1]>>16)); return tile.x==v.x && tile.y==v.y; }

/* unclear: SlgSnapToCellHeight of a position's pixels, back in 16.16 */
void SlgSnapToCellHeightFx(int *out, int x, int y)
{
  short *p;

  SlgSnapToCellHeight(&y, (short)(x >> 16), (short)(y >> 16));
  p = (short *)&y;
  out[0] = p[0] << 16;
  out[1] = p[1] << 16;
}

/* The target on a position's tile (its actor's index; the first target's if none). */
char SlgTargetAt(int* p) { signed char i=0; for(;i<g_slgDamageCount;++i) { if(SlgSameTile(p,&g_slgState.actors[g_slgDamageMembers[i]].x)==1) break; } signed char index; if(i<g_slgDamageCount) index=i; else index=0; return g_slgDamageMembers[index]; }

/* Whether a target is on a position's tile. */
int SlgIsTargetAt(int* p) { signed char i=0; for(;i<g_slgDamageCount;++i) { if(SlgSameTile(p,&g_slgState.actors[g_slgDamageMembers[i]].x)==1) break; } return i<g_slgDamageCount; }
