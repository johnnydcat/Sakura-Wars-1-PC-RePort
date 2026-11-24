/* 61 functions from 0x005178A0 to 0x00519870: the scenes' shared code: effects (CtrlJumpEffect, CtrlStopEffect), the script functions and unit callbacks the scenes' tables name. One original object: its data is its C's. */
#include "common.h"
#include <windows.h>
#include <stdlib.h>
#include "slg.h"

short g_facingFlips[4] = {
    16, 0, 16, 0,
};
int D_00B2FE58 = 0;
int D_00B2FE5C = 0;
int D_00B2FE60[2] = {0};   /* (nothing refers to it by its address) */
struct BurstEffect* g_kiaiEffect = 0;   /* PlayKiaiEffect's */
struct SwirlEffect* g_healEffect = 0;   /* PlayHealEffect's */
SlgAnime* g_defendEffectAnime = 0;   /* PlayDefendEffect's animation */
/* PlayKiaiEffect's sprites (allocated): the first in the middle, then 34 that fly out along their angles, turn and
   fall back: the kiai command's effect (state 11, SlgKiaiCommand; the handler shows the kiai gauge after it). */
struct BurstEffect {
    SlgAnime* sprites[35];  /* +0x000 */
    int scale[34][2];       /* +0x08C (SlgScaleAnime's) */
    int velocity[34];       /* +0x19C */
    short angle[34];        /* +0x224 (512 a turn) */
    SlgPoint initial[34];   /* +0x268 where the step started (x the distance, y the height) */
    int start[34];          /* +0x378 when the fall started (frames) */
};
LAYOUT_CHECK(BurstEffect, sizeof(BurstEffect) == 1024 && OFFSET_IS(BurstEffect, initial, 0x268));

extern int D_00AE8B98;
int SlgNewAnime(...),SlgPlaySe(...),SlgPlayAnime(...),SlgPlayAnimeOnce(...),SlgSetAnimePos(...),SlgMoveAnime(...),SlgFreeAnime(...);

extern int D_00AE8C30;

int GetGameTime(),IsButtonHeld(int),SlgAlloc(int),SlgFree(void*),SlgRand27(),SlgVectorFromAngle(void*,int,short),SlgScaleAnime(...),SlgRotateAnime(...),StopAnime(...);
extern int D_00AE8BE4;
/* PlayHealEffect's sprites (allocated): two big ones (D_00AE8BE4's motions 1 and 2, played count times) and 20 that
   circle the actor (their angles and speeds random) as they move: the heal's effect (state 12; IrisSpecialAttack's
   on each member it heals). */
struct SwirlEffect {
    SlgAnime* obj[22];      /* +0x000 */
    short pos[20];          /* +0x058 the small ones' angles (512 a turn) */
    short vel[20];          /* +0x080 their turns a frame */
    short count;            /* +0x0A8 the big ones' cycles */
    short pad_AA;
    int vy[20];             /* +0x0AC their speeds */
    short pos0[20];         /* +0x0FC their first angles */
    int y0[20];             /* +0x124 their first heights */
};
LAYOUT_CHECK(SwirlEffect, sizeof(SwirlEffect) == 0x174 && OFFSET_IS(SwirlEffect, count, 0xA8));
int GetAnimeCycles(...);
int PlayKiaiEffect(SlgActor* actor,int *position){
char buffer[12];int pos[2];SlgAnime **base;SlgAnime **sprite;
int now=GetGameTime();
int elapsed=(now>=D_00B2FE58 ? now-D_00B2FE58 : now-D_00B2FE58)*60/1000;
if(!g_kiaiEffect){
if(IsButtonHeld(2))return 0;
if(!g_kiaiEffect){
g_kiaiEffect=(BurstEffect*)SlgAlloc(sizeof(BurstEffect));if(!g_kiaiEffect)return 0;
base=g_kiaiEffect->sprites;
*base=(SlgAnime*)SlgNewAnime(0,0,buffer);
if(!*base){SlgFree(g_kiaiEffect);g_kiaiEffect=0;return 0;}
(*base)->field_2E=0;(*base)->field_20=1504;(*base)->field_1E=0;(*base)->flags=1;
(*base)->depth=actor->anime->depth-2;
SlgPlayAnime(D_00AE8C30,(*base)->bank,*base,4);SlgPlayAnimeOnce(&(*base)->handle);
int delay=0,angle=0;
for(int k=1;k<35;k++){
sprite=&base[k];
int j=k-1;
*sprite=(SlgAnime*)SlgNewAnime(1,0,buffer);if(!*sprite)continue;
if(j%5==0) angle=SlgRand27()&511; else angle+=102;
(*sprite)->field_1E=0;(*sprite)->field_2E=0;(*sprite)->field_20=1504;
(*sprite)->x=(SlgRand27()%80+32)<<16;
(*sprite)->y+=(*sprite)->x+0x100000;
(*sprite)->wait=delay;(*sprite)->depth=actor->anime->depth-1;
g_kiaiEffect->velocity[j]=(-10-(SlgRand27()&21))<<16;
g_kiaiEffect->angle[j]=angle;
g_kiaiEffect->scale[j][1]=65536;
delay=((SlgRand27()&15)+delay+1)%41;
g_kiaiEffect->initial[j]=*(SlgPoint*)&(*sprite)->x;
}
SlgPlaySe(30);D_00B2FE58=now;elapsed=0;
}}
int count=35;base=g_kiaiEffect->sprites;sprite=base;
if(*sprite){SlgMoveAnime((*sprite)->handle,position);SlgSetAnimePos(*sprite,position);if((*sprite)->handle)goto alive;SlgFreeAnime(*sprite);*sprite=0;}
count=34;alive:;
for(int k=1;k<35;++k){
int j=k-1;
if(!base[k])goto missing;
if(base[k]->wait>=elapsed)continue;
if(!base[k]->handle)SlgPlayAnime(D_00AE8C30,base[k]->bank,base[k],4);
if(!base[k]->userState){
SlgVectorFromAngle(pos,base[k]->x,g_kiaiEffect->angle[j]);
pos[0]+=position[0];pos[1]+=position[1]-0x200000;
g_kiaiEffect->scale[j][0]=(base[k]->y-base[k]->x)/16;
SlgMoveAnime(base[k]->handle,pos);SlgScaleAnime(base[k]->handle,g_kiaiEffect->scale[j]);SlgRotateAnime(base[k]->handle,g_kiaiEffect->angle[j]+256);
base[k]->x=(elapsed-base[k]->wait)*g_kiaiEffect->velocity[j]+g_kiaiEffect->initial[j].x;
if(base[k]->x<=0){
base[k]->x=0;g_kiaiEffect->angle[j]+=256;
g_kiaiEffect->initial[j]=*(SlgPoint*)&base[k]->x;
g_kiaiEffect->start[j]=elapsed;++base[k]->userState;
}continue;
}
{
*(SlgPoint*)pos=*(SlgPoint*)position;pos[1]-=0x200000;
g_kiaiEffect->scale[j][0]=(base[k]->y-base[k]->x)/16;
SlgMoveAnime(base[k]->handle,pos);SlgScaleAnime(base[k]->handle,g_kiaiEffect->scale[j]);SlgRotateAnime(base[k]->handle,g_kiaiEffect->angle[j]);
base[k]->y=(elapsed-g_kiaiEffect->start[j])*g_kiaiEffect->velocity[j]+g_kiaiEffect->initial[j].y;
if(base[k]->y>0x100000)continue;
StopAnime(&base[k]->handle);SlgFreeAnime(base[k]);base[k]=0;
}
missing:--count;
}
if(!count){SlgFree(g_kiaiEffect);g_kiaiEffect=0;return 0;}return 1;
}

int PlayHealEffect(SlgActor* actor,int* dt){
int GetGameTime(...),IsButtonHeld(...),SlgAlloc(...),SlgFree(...),SlgRand27(...),SlgPlayAnime(...),SlgSetAnimeHandleDepth(...),SlgMoveAnime(...),SlgSetAnimePos(...),SlgNewAnime(...),SlgFreeAnime(...),SlgPlaySe(...),StopAnime(...),SlgVectorFromAngle(void*,int,unsigned short),SlgIsOnScreen(...);


int state=GetGameTime();
int elapsed=state>=D_00B2FE5C ? state-D_00B2FE5C : state-D_00B2FE5C;
elapsed=elapsed*60/1000;
int i;
int xy[2];
char buf[12];int n;
SwirlEffect* b;
if(!g_healEffect){
if(IsButtonHeld(2))return 0;
if(g_healEffect){state=0x16;b=g_healEffect;goto run;}
if(!(g_healEffect=(SwirlEffect*)SlgAlloc(sizeof(SwirlEffect))))return 0;
g_healEffect->count=4;
b=g_healEffect;
b->obj[0]=(SlgAnime*)SlgNewAnime(1,0,buf);
if(!b->obj[0]){SlgFree(g_healEffect);g_healEffect=0;return 0;}
b->obj[1]=(SlgAnime*)SlgNewAnime(2,0,buf);
if(!b->obj[1]){SlgFreeAnime(b->obj[0]);SlgFree(g_healEffect);g_healEffect=0;return 0;}
b->obj[1]->field_2E=0;
b->obj[0]->field_2E=0;
b->obj[1]->field_20=0x5e0;
b->obj[0]->field_20=0x5e0;
b->obj[1]->field_1E=0;
b->obj[0]->field_1E=0;
b->obj[0]->depth=actor->anime->depth+1;
b->obj[1]->depth=actor->anime->depth-1;
SlgPlayAnime(D_00AE8BE4,b->obj[0]->bank,b->obj[0],4);
SlgPlayAnime(D_00AE8BE4,b->obj[1]->bank,b->obj[1],4);
n=0;
for(int k=2;k<22;k++){
SlgAnime** sprite=&b->obj[k];
int j=k-2;
*sprite=(SlgAnime*)SlgNewAnime(0,0,buf);if(!*sprite)continue;
(*sprite)->field_1E=0;
(*sprite)->field_2E=0;
(*sprite)->field_20=0x5e0;
g_healEffect->pos[j]=SlgRand27()&0x1ff;
g_healEffect->vel[j]=(SlgRand27()&0xf)+8;
if(SlgRand27()&1)g_healEffect->vel[j]=-g_healEffect->vel[j];
(*sprite)->y=0;
(*sprite)->x=(-6-(SlgRand27()&7))<<16;
(*sprite)->wait=n;
n=((SlgRand27()&7)+1+n)%0x29;
g_healEffect->pos0[j]=g_healEffect->pos[j];
g_healEffect->y0[j]=(*sprite)->y;
g_healEffect->vy[j]=(*sprite)->x;
}
D_00B2FE5C=state;
elapsed=0;
SlgPlaySe(0x20);
}
state=0x16;
b=g_healEffect;
run:
if(g_healEffect->obj[0]){SlgMoveAnime(g_healEffect->obj[0]->handle,dt);SlgSetAnimePos(b->obj[0],dt);if(!D_00AE8BE4||(unsigned)GetAnimeCycles(b->obj[0]->handle)>=(unsigned)g_healEffect->count){StopAnime(&b->obj[0]->handle);SlgFreeAnime(b->obj[0]);b->obj[0]=0;state--;}}else state--;
if(b->obj[1]){SlgMoveAnime(b->obj[1]->handle,dt);SlgSetAnimePos(b->obj[1],dt);if(!D_00AE8BE4||(unsigned)GetAnimeCycles(b->obj[1]->handle)>=(unsigned)g_healEffect->count){StopAnime(&b->obj[1]->handle);SlgFreeAnime(b->obj[1]);b->obj[1]=0;state--;}}else state--;
for(i=2;i<22;i++){
if(b->obj[i]){
if(b->obj[i]->wait<elapsed){
if(!b->obj[i]->handle)SlgPlayAnime(D_00AE8BE4,b->obj[i]->bank,b->obj[i],4);
g_healEffect->pos[i-2]=(short)((elapsed-b->obj[i]->wait)*g_healEffect->vel[i-2]+g_healEffect->pos0[i-2]);
b->obj[i]->y=(elapsed-b->obj[i]->wait)*g_healEffect->vy[i-2]+g_healEffect->y0[i-2];
SlgVectorFromAngle(xy,0x400000,g_healEffect->pos[i-2]);
xy[1]>>=1;
b->obj[i]->depth=actor->anime->depth-(short)(xy[1]/2>>16);
xy[0]+=dt[0];
xy[1]+=dt[1];
xy[1]+=b->obj[i]->y;
if(!SlgIsOnScreen((short)(xy[0]>>16),(short)(xy[1]>>16))){
StopAnime(&b->obj[i]->handle);
SlgFreeAnime(b->obj[i]);
b->obj[i]=0;
state--;
break;
}
SlgSetAnimeHandleDepth(b->obj[i]->handle,b->obj[i]->depth);
SlgMoveAnime(b->obj[i]->handle,xy);
SlgSetAnimePos(b->obj[i],xy);
}
}else state--;
}
if(!state){SlgFree(g_healEffect);g_healEffect=0;return 0;}
if(state>0)return 1; /* redundant; with it VC6 sends the cleanup above back into the creation-failure block, as the game does */
return 1;
}
/* The defence's effect (state 13: SlgDefendCommand, AiDefend): an animation (D_00AE8B98's motion 0) played once in
   front of the actor, with a sound (31); 1 while it plays. */
int PlayDefendEffect(SlgActor* actor,int* pos){
char buffer[12];
if(!g_defendEffectAnime){
g_defendEffectAnime=(SlgAnime*)SlgNewAnime(0,0,buffer);
if(!g_defendEffectAnime)return 0;
g_defendEffectAnime->field_2E=0;
g_defendEffectAnime->field_20=1504;
g_defendEffectAnime->field_1E=0;
g_defendEffectAnime->depth=actor->anime->depth-1;
g_defendEffectAnime->flags=1;
SlgPlaySe(31);
SlgPlayAnime(D_00AE8B98,0,g_defendEffectAnime,4);
SlgPlayAnimeOnce(&g_defendEffectAnime->handle);
}
SlgSetAnimePos(g_defendEffectAnime,pos);
SlgMoveAnime(g_defendEffectAnime->handle,pos);
if(!g_defendEffectAnime->handle){SlgFreeAnime(g_defendEffectAnime);g_defendEffectAnime=0;return 0;}
return 1;
}

/* "CtrlJumpEffect%d": an actor's jump (up with a speed, down with a gravity, onto a height), then two animations
   where it lands (its effects' image set, motions 9 and 8; unclear what they show). Its task's data: */
struct JumpEffectData {
    SlgAnime* landing[2];   /* +0x00 the landing's two animations (motions 9 and 8) */
    SlgActor* actor;        /* +0x08 */
    int landHeight;         /* +0x0C the height it lands at (16.16) */
    int fromX;              /* +0x10 its x when it started: it moves no more than 48 pixels from it */
    int speed;              /* +0x14 its upward speed (16.16 a frame) */
    int gravity;            /* +0x18 taken from the speed every frame */
    int fromHeight;         /* +0x1C its height when the step started */
    SlgPoint from;          /* +0x20 its position when it started */
    int stepSpeed;          /* +0x28 the speed when the step started */
};
LAYOUT_CHECK(JumpEffectData, sizeof(JumpEffectData) == 0x2C && OFFSET_IS(JumpEffectData, from, 0x20));

int StartCtrlJumpEffect(SlgActor* actor, int landHeight, int speed, int gravity)
{
  SlgTask* SlgStartDataTask(...);
  int GetGameTime(...);
  void CtrlJumpEffect(SlgTask* task);
  char buf[256];
  SlgTask* task;
  wsprintfA(buf, "CtrlJumpEffect%d", actor->kind);
  task = SlgStartDataTask(CtrlJumpEffect, sizeof(JumpEffectData), buf);
  if (task != 0) {
    ((JumpEffectData*)task->data[0])->actor = actor;
    ((JumpEffectData*)task->data[0])->fromX = actor->x;
    ((JumpEffectData*)task->data[0])->landHeight = landHeight;
    ((JumpEffectData*)task->data[0])->speed = speed;
    ((JumpEffectData*)task->data[0])->gravity = gravity;
    ((JumpEffectData*)task->data[0])->from = *(SlgPoint*)&actor->x;
    ((JumpEffectData*)task->data[0])->fromHeight = actor->height;
    ((JumpEffectData*)task->data[0])->stepSpeed = speed;
    task->startTime = GetGameTime();
    return 1;
  }
  return 0;
}

int func_004814D0(unsigned char);
int SlgSetAnimeHandleDepth(...),SlgMapToScreen(...),func_00481360(...),SlgEndTask(...);
void CtrlJumpEffect(SlgTask* task){
 JumpEffectData *d=(JumpEffectData*)task->data[0]; SlgActor *actor=d->actor; int xy[2];
 if(task->state<2){
 xy[0]=d->fromX-actor->x;
 if(abs(xy[0])>=0x300000){
 actor->flags|=0x200;
 int x;
 if(xy[0]>0) x=((JumpEffectData*)task->data[0])->fromX-0x300000;
 else x=((JumpEffectData*)task->data[0])->fromX+0x300000;
 actor->x=x;
 }}
 switch(task->state){
 case 0:{   /* up: until the speed is gone */
 d->speed=d->stepSpeed; actor->height=d->fromHeight;
 for(int i=0;i<task->frames;i++){
 d->speed-=d->gravity; actor->height+=d->speed;
 if(d->speed<=0){++task->state;((JumpEffectData*)task->data[0])->fromHeight=actor->height;((JumpEffectData*)task->data[0])->stepSpeed=d->speed;task->startTime=task->now;break;}
 }break;}
 case 1:{   /* down: until it lands */
 d->speed=d->stepSpeed; actor->height=d->fromHeight;
 for(int j=0;j<task->frames;j++){
 d->speed-=d->gravity; actor->height+=d->speed;
 if(actor->height<=d->landHeight){
 actor->height=d->landHeight;++actor->anime->userState;
 int h=func_004814D0(actor->unitType); SlgAnime* a=(SlgAnime*)SlgNewAnime(9,0,h); d->landing[0]=a;
 SlgAnime* b=(SlgAnime*)SlgNewAnime(8,0,h); d->landing[1]=b;
 if(a){if(b){
 if(actor->facing==FACING_UP_RIGHT||actor->facing==FACING_DOWN_LEFT) a->flip=b->flip=16;
 else a->flip=b->flip=0;
 a->field_1E=b->field_1E=actor->anime->field_1E;
 a->field_2E=b->field_2E=0;
 a->field_20=b->field_20=0;
 a->flags=b->flags=1;
 b->x=actor->x;b->y=actor->y;
 a->x=actor->x;a->y=actor->y;
 SlgPlayAnime(actor->animes[4],a->bank,a,4);
 SlgPlayAnime(actor->animes[4],b->bank,b,4);
 SlgPlayAnimeOnce(&a->handle);SlgPlayAnimeOnce(&b->handle);
 ++task->state;actor->height=d->landHeight;return;
 }SlgFreeAnime(a);return;}
 if(b)SlgFreeAnime(b);return;
 }}break;}
 default:   /* landed: the two animations, one in front of the actor, one behind, until they end */
 SlgAnime *a=((JumpEffectData*)task->data[0])->landing[0],*b=((JumpEffectData*)task->data[0])->landing[1];
 a->depth=actor->anime->depth+1;
 b->depth=actor->anime->depth-1;
 SlgSetAnimeHandleDepth(a->handle,(int)a->depth);
 SlgSetAnimeHandleDepth(b->handle,(int)b->depth);
 SlgMapToScreen(xy,&a->x);xy[1]-=actor->height;
 SlgMoveAnime(a->handle,xy);func_00481360(a,xy);
 SlgMoveAnime(b->handle,xy);func_00481360(b,xy);
 if(!a->handle||!b->handle){SlgFreeAnime(a);SlgFreeAnime(b);SlgEndTask(task);}
 }
}

/* "CtrlStopEffect%d": two animations on an actor that stops (its effects' image set, motions 4 and 5, one in
   front of it and one behind), while it is in its event state 2. Its task's data: */
struct StopEffectData {
    SlgAnime* parts[2];     /* +0x00 */
    SlgActor* actor;        /* +0x08 */
};
LAYOUT_CHECK(StopEffectData, sizeof(StopEffectData) == 0xC);

int StartCtrlStopEffect(SlgActor* actor)
{
  SlgTask* SlgStartDataTask(...);
  int CtrlStopEffect(...);
  char buf[256];
  SlgTask* task;
  wsprintfA(buf,"CtrlStopEffect%d",actor->kind);
  task = SlgStartDataTask(CtrlStopEffect,sizeof(StopEffectData),buf);
  if (task != 0) {
    ((StopEffectData*)task->data[0])->actor = actor;
    ((StopEffectData*)task->data[0])->parts[1] = 0;
    ((StopEffectData*)task->data[0])->parts[0] = 0;
    return 1;
  }
  return 0;
}

void CtrlStopEffect(SlgTask* task) {
 int SlgFreeAnime(...),SlgEndTask(...),SlgMapPointToScreen(...),func_004814D0(unsigned char),SlgNewAnime(...),SlgPlayAnime(...),SlgPlayAnimeOnce(...),SlgMoveAnime(...);

 int pos[2];
 StopEffectData* data=(StopEffectData*)task->data[0];
 SlgAnime *a=data->parts[0],*b=data->parts[1]; SlgActor* actor=data->actor;
 if(actor->state!=2){if(a)SlgFreeAnime(a);if(b)SlgFreeAnime(b);SlgEndTask(task);return;}
 SlgMapPointToScreen(pos,&actor->x);
 switch(task->state) {
 default:
 if(actor->anime)++actor->anime->userState;
 if(a)SlgFreeAnime(a);if(b)SlgFreeAnime(b);SlgEndTask(task);return;
 case 1:
 if(!a || !b){task->state=3;return;}
 ++task->state;
 case 2:
 SlgMoveAnime(a->handle,pos);SlgMoveAnime(b->handle,pos);
 if(!a->handle&&!b->handle)++task->state;
 return;
 case 0:
 int owner=func_004814D0(actor->unitType);
 a=(SlgAnime*)SlgNewAnime(4,0,owner);b=(SlgAnime*)SlgNewAnime(5,0,owner);
 if(a){data->parts[0]=a;a->flip=g_facingFlips[actor->facing&3];a->field_1E=actor->anime->field_1E;a->depth=actor->anime->depth-1;a->field_2E=0;a->flags=0;a->field_20=0;}
 SlgPlayAnime(actor->animes[4],a->bank,a,4);
 SlgPlayAnimeOnce(&a->handle);
 if(b){data->parts[1]=b;b->flip=g_facingFlips[actor->facing&3];b->field_1E=actor->anime->field_1E;b->depth=actor->anime->depth+1;b->field_2E=0;b->flags=0;b->field_20=0;}
 SlgPlayAnime(actor->animes[4],b->bank,b,4);
 SlgPlayAnimeOnce(&b->handle);
 SlgMoveAnime(a->handle,pos);SlgMoveAnime(b->handle,pos);
 ++task->state;
 }
}

/* The events' units' procs (the scenes' g_mapNNUnitProcs name them; RunEventActor calls them every frame with the
   actor and its point on the screen). Their state is the actor's step (0 the first frame). */

/* Plays the unit's animation (bank 1) once, then stops it. */
void EventUnitPlayOnce(SlgActor* actor, int* pos)
{
  int SlgSetAnimeFlags(...),SlgRestartActorAnime(...),SetAnimeLoop(...),SlgSetAnimeHandleDepth(...);
  int func_00481370(...),SlgMoveAnime(...),IsAnimeFinished(...),StopAnime(...);
  SlgAnime* anime;
  anime = actor->anime;
  switch (actor->state) {
  case 0:
    SlgSetAnimeFlags(anime,1);
    SlgRestartActorAnime(actor,4);
    SetAnimeLoop(anime->handle,0);
    SlgSetAnimeHandleDepth(anime->handle,(int)anime->depth);
    actor->state = 1;
  case 1:
    func_00481370(anime,pos);
    SlgMoveAnime(anime->handle,pos);
    SlgSetAnimeHandleDepth(anime->handle,(int)anime->depth);
    if (IsAnimeFinished(anime->handle)) {
      StopAnime(&anime->handle);
      actor->state = 2;
    }
    break;
  }
}

/* The same, the actor first put on its cell's centre (SlgAddCellHeight) and placed. */
void EventUnitPlayOnceOnCell(SlgActor* actor,int* pos){int SlgAddCellHeight(...),EventPlaceActor(...),EventUnitPlayOnce(...);SlgAnime* anime=actor->anime;if(actor->state==0){short cell[2];SlgAddCellHeight(cell,(int)(short)(actor->x>>16),(int)(short)(actor->y>>16));actor->x=(int)cell[0]<<16;actor->y=(int)cell[1]<<16;EventPlaceActor(actor);}anime->field_1E=0;EventUnitPlayOnce(actor,pos);}

/* (both arms alike: the game's) */
void func_00518BD0(SlgActor* actor,int* pos){
int EventUnitPlayOnce(...);
SlgAnime* anime=actor->anime;
if(actor->state){anime->depth=-1100;anime->field_1E=0;EventUnitPlayOnce(actor,pos);}else{anime->depth=-1100;anime->field_1E=0;EventUnitPlayOnce(actor,pos);}
}

/* EventUnitPlayOnceOnCell, paused at its first frame (flags 2) the first time. */
void EventUnitPlayOnceOnCellPaused(SlgActor* actor,int* pos){
int EventUnitPlayOnceOnCell(...);
int PauseAnime(...),SlgSetAnimeHandleDepth(...);
if(actor->state){EventUnitPlayOnceOnCell(actor,pos);return;}
EventUnitPlayOnceOnCell(actor,pos);
actor->anime->flags|=2;
SlgSetAnimeHandleDepth(actor->anime->handle,(int)actor->anime->depth);
PauseAnime(actor->anime->handle,1);
}

/* EventUnitPlayOnce with the actor set up (func_004CE3E0) and placed first, its depth moved by depthDelta every frame. */
void EventUnitPlaceAndPlayOnce(SlgActor* actor,int* pos,short depthDelta){int func_004CE3E0(...),EventPlaceActor(...),GetActorScreenOffset(...),EventUnitPlayOnce(...);if(!actor->state){func_004CE3E0(actor);EventPlaceActor(actor);GetActorScreenOffset(pos,actor);}actor->anime->depth+=depthDelta;EventUnitPlayOnce(actor,pos);}

void EventUnitPlaceAndPlayOnceProc(SlgActor* actor,int* pos){ void EventUnitPlaceAndPlayOnce(SlgActor*,int*,int); (void)EventUnitPlaceAndPlayOnce(actor,pos,0); }

void EventUnitPlaceAndPlayOnceDepthDown(SlgActor* actor,int* pos) {
int EventUnitPlaceAndPlayOnce(...);
(void)EventUnitPlaceAndPlayOnce(actor,pos,-1);
}

void EventUnitPlaceAndPlayOnceDepthUp(SlgActor* actor,int* pos) {
    int EventUnitPlaceAndPlayOnce(...);
    EventUnitPlaceAndPlayOnce(actor, pos, 1);
}

void EventUnitPlaceAndPlayOncePausedProc(SlgActor* actor,int* pos){
int EventUnitPlaceAndPlayOnceProc(...);
int PauseAnime(...);
if(actor->state){EventUnitPlaceAndPlayOnceProc(actor,pos);return;}
EventUnitPlaceAndPlayOnceProc(actor,pos);
actor->anime->flags|=2;
PauseAnime(actor->anime->handle,1);
}

/* Plays the unit's animation (bank 1) in a loop (SlgSetAnimePos moves it with the screen). */
void EventUnitPlayLoop(SlgActor* actor, int* pos)
{
  int SlgSetAnimeFlags(...),SlgRestartActorAnime(...),SlgSetAnimeHandleDepth(...),SetAnimeLoop(...),SlgSetAnimePos(...),SlgMoveAnime(...);
  SlgAnime* anime;
  anime = actor->anime;
  switch (actor->state) {
  case 0:
    SlgSetAnimeFlags(anime,1);
    SlgRestartActorAnime(actor,4);
    SlgSetAnimeHandleDepth(anime->handle,(int)anime->depth);
    SetAnimeLoop(actor->anime->handle,0);
    actor->state = 1;
  case 1:
    SlgSetAnimePos(anime,pos);
    SlgMoveAnime(anime->handle,pos);
    SlgSetAnimeHandleDepth(anime->handle,(int)anime->depth);
    break;
  }
}

void func_00518DE0(SlgActor* actor, int* pos)
{
  int EventUnitPlayLoop(...);
  actor->anime->field_1E=0;
  EventUnitPlayLoop(actor,pos);
}

void func_00518E00(SlgActor* actor,int* pos){
int func_00518DE0(...);
int PauseAnime(...);
if(actor->state){func_00518DE0(actor,pos);return;}
func_00518DE0(actor,pos);
actor->anime->flags|=2;
PauseAnime(actor->anime->handle,1);
}

/* EventUnitPlayLoop with the actor set up and placed first, its depth moved by depthDelta every frame. */
void EventUnitPlaceAndPlayLoop(SlgActor* actor,int* pos,short depthDelta){int func_004CE3E0(...),EventPlaceActor(...),GetActorScreenOffset(...),EventUnitPlayLoop(...);if(!actor->state){func_004CE3E0(actor);EventPlaceActor(actor);GetActorScreenOffset(pos,actor);}actor->anime->depth+=depthDelta;EventUnitPlayLoop(actor,pos);}

void EventUnitPlaceAndPlayLoopProc(SlgActor* actor,int* pos) {
    int EventUnitPlaceAndPlayLoop(...);
    EventUnitPlaceAndPlayLoop(actor, pos, 0);
}

void EventUnitPlaceAndPlayLoopDepthDown(SlgActor* actor,int* pos) {
int EventUnitPlaceAndPlayLoop(...);
(void)EventUnitPlaceAndPlayLoop(actor,pos,-1);
}

void EventUnitPlaceAndPlayLoopDepthUp(SlgActor* actor,int* pos) {
    int EventUnitPlaceAndPlayLoop(...);
    EventUnitPlaceAndPlayLoop(actor, pos, 1);
}

void func_00518EF0(SlgActor* actor, int* pos)
{
  int func_00478F90(...);
  int GetActorScreenOffset(...);
  if (actor->state != 0) {
    EventUnitPlaceAndPlayLoopProc(actor,pos);
    func_00478F90(pos);
    return;
  }
  EventUnitPlaceAndPlayLoopProc(actor,pos);
  GetActorScreenOffset(pos,actor);
  func_00478F90(pos);
}

/* EventUnitPlaceAndPlayLoop, paused the first time. */
void EventUnitPlaceAndPlayLoopPaused(SlgActor* actor,int* pos,int depthDelta){
int EventUnitPlaceAndPlayLoop(...);
int PauseAnime(...);
if(actor->state){EventUnitPlaceAndPlayLoop(actor,pos,depthDelta);return;}
EventUnitPlaceAndPlayLoop(actor,pos,depthDelta);
actor->anime->flags|=2;
PauseAnime(actor->anime->handle,1);
}

void EventUnitPlaceAndPlayLoopPausedProc(SlgActor* actor,int* pos) {
    int EventUnitPlaceAndPlayLoopPaused(...);
    EventUnitPlaceAndPlayLoopPaused(actor, pos, 0);
}

void EventUnitPlaceAndPlayLoopPausedDepthDown(SlgActor* actor,int* pos) {
    int EventUnitPlaceAndPlayLoopPaused(...);
    EventUnitPlaceAndPlayLoopPaused(actor, pos, -1);
}

void EventUnitPlaceAndPlayLoopPausedDepthUp(SlgActor* actor,int* pos) {
    int EventUnitPlaceAndPlayLoopPaused(...);
    EventUnitPlaceAndPlayLoopPaused(actor, pos, 1);
}

void func_00518FE0(SlgActor* actor, int* pos)
{
  int EventUnitPlaceAndPlayLoopPausedProc(...);
  int func_00478F90(...);
  int GetActorScreenOffset(...);
  if (actor->state != 0) {
    EventUnitPlaceAndPlayLoopPausedProc(actor,pos);
    func_00478F90(pos);
    return;
  }
  EventUnitPlaceAndPlayLoopPausedProc(actor,pos);
  GetActorScreenOffset(pos,actor);
  func_00478F90(pos);
}

/* Shows the unit's animation (bank 2) as it is, without moving it with the screen. */
void func_00519020(SlgActor* actor,int* pos){int SlgSetAnimeBank(...),SlgSetAnimeFlags(...),SlgRestartActorAnime(...),SlgMoveAnime(...),SlgSetAnimeHandleDepth(...);SlgAnime* anime=actor->anime;switch(actor->state){case 0:SlgSetAnimeBank(anime,0);SlgSetAnimeFlags(anime,2);SlgRestartActorAnime(actor,4);actor->state=1;case 1:SlgMoveAnime(anime->handle,pos);SlgSetAnimeHandleDepth(anime->handle,(int)anime->depth);}}

void func_00519080(SlgActor* actor,int* pos){int SlgAddCellHeight(...),EventPlaceActor(...),SlgSetAnimeFlags(...),SlgRestartActorAnime(...),SlgMoveAnime(...),SlgSetAnimeHandleDepth(...);SlgAnime* anime=actor->anime;switch(actor->state){case 0:{short cell[2];SlgAddCellHeight(cell,(int)(short)(actor->x>>16),(int)(short)(actor->y>>16));actor->x=(int)cell[0]<<16;actor->y=(int)cell[1]<<16;EventPlaceActor(actor);}case 1:anime->field_1E=0;func_00519020(actor,pos);}}

void func_005190F0(SlgActor* actor,int* pos){void func_004CE3E0(SlgActor*),EventPlaceActor(SlgActor*),GetActorScreenOffset(int*,SlgActor*),func_00519020(SlgActor*,int*);if(actor->state==0){func_004CE3E0(actor);EventPlaceActor(actor);GetActorScreenOffset(pos,actor);}func_00519020(actor,pos);}

/* Bank 0 at the depth -1099 (in front of the map? unclear). */
void func_00519130(SlgActor* actor,int* pos){
int SlgSetAnimePos(...),SlgSetAnimeFlags(...),SlgRestartActorAnime(...),SlgMoveAnime(...),SlgSetAnimeHandleDepth(...);
SlgAnime* anime=actor->anime;
if(!actor->state){SlgSetAnimeFlags(anime,0);anime->depth=-1099;SlgRestartActorAnime(actor,4);actor->state=1;}
anime->field_1E=0;
anime->depth=-1099;
SlgSetAnimePos(anime,pos);
SlgMoveAnime(anime->handle,pos);
SlgSetAnimeHandleDepth(anime->handle,(int)anime->depth);
}

/* Bank 0 at the depth 259. */
void func_005191A0(SlgActor* actor,int* pos){
int SlgSetAnimeFlags(...),SlgRestartActorAnime(...),SlgMoveAnime(...),SlgSetAnimeHandleDepth(...);
SlgAnime* anime=actor->anime;
switch(actor->state){
case 0:SlgSetAnimeFlags(anime,0);anime->depth=259;actor->state=1;SlgRestartActorAnime(actor,4);
case 1:anime->depth=259;
}
anime->field_1E=0;
SlgMoveAnime(anime->handle,pos);
SlgSetAnimeHandleDepth(anime->handle,(int)anime->depth);
}

/* Bank 0 at the depth 258. */
void func_00519210(SlgActor* actor,int* pos){
int SlgSetAnimeFlags(...),SlgRestartActorAnime(...),SlgMoveAnime(...),SlgSetAnimeHandleDepth(...);
SlgAnime* anime=actor->anime;
switch(actor->state){
case 0:SlgSetAnimeFlags(anime,0);anime->depth=258;actor->state=1;SlgRestartActorAnime(actor,4);
case 1:anime->depth=258;
}
anime->field_1E=0;
SlgMoveAnime(anime->handle,pos);
SlgSetAnimeHandleDepth(anime->handle,(int)anime->depth);
}

void func_00519280(SlgActor* actor,int* pos){int SlgAddCellHeight(...),EventPlaceActor(...),SlgSetAnimeFlags(...),SlgRestartActorAnime(...),SlgMoveAnime(...),SlgSetAnimeHandleDepth(...);SlgAnime* anime=actor->anime;if(!actor->state){short cell[2];SlgAddCellHeight(cell,(int)(short)(actor->x>>16),(int)(short)(actor->y>>16));actor->x=(int)cell[0]<<16;actor->y=(int)cell[1]<<16;EventPlaceActor(actor);SlgSetAnimeFlags(anime,0);actor->state=1;SlgRestartActorAnime(actor,4);}anime->field_1E=0;SlgMoveAnime(anime->handle,pos);SlgSetAnimeHandleDepth(anime->handle,(int)anime->depth);}

void func_00519310(SlgActor* actor,int* pos){int SlgAddCellHeight(...),EventPlaceActor(...),SlgSetAnimeFlags(...),SlgRestartActorAnime(...),SlgMoveAnime(...),SlgSetAnimeHandleDepth(...);SlgAnime* anime=actor->anime;if(!actor->state){short cell[2];SlgAddCellHeight(cell,(int)(short)(actor->x>>16),(int)(short)(actor->y>>16));actor->x=(int)cell[0]<<16;actor->y=(int)cell[1]<<16;EventPlaceActor(actor);SlgSetAnimeFlags(anime,0);actor->state=1;SlgRestartActorAnime(actor,4);}anime->field_1E=0;SlgMoveAnime(anime->handle,pos);anime->depth-=1;SlgSetAnimeHandleDepth(anime->handle,(int)anime->depth);}

/* The unit's animation in the bank of its character number, shown. */
void func_005193A0(SlgActor* actor,int* pos){int SlgSetAnimeBank(SlgAnime*,unsigned short);int SlgRestartActorAnime(...),SlgPlayAnimeOnce(...),SlgMoveAnime(...);switch(actor->state){case 0:SlgSetAnimeBank(actor->anime,actor->character);actor->anime->flags=1;actor->state=1;SlgRestartActorAnime(actor,4);SlgPlayAnimeOnce(&actor->anime->handle);case 1:SlgMoveAnime(actor->anime->handle,pos);}}

void func_00519400(SlgActor* actor,int* pos){int func_005198D0(...),SlgMapPointToScreen(...),SlgSetAnimeBank(SlgAnime*,unsigned short),SlgRestartActorAnime(...),SlgSetAnimePos(...),SlgMoveAnime(...);switch(actor->state){case 0:func_005198D0(&actor->x,actor->x,actor->y);SlgMapPointToScreen(pos,&actor->x);SlgSetAnimeBank(actor->anime,actor->character);actor->anime->flags=1;SlgRestartActorAnime(actor,4);actor->state=1;case 1:SlgSetAnimePos(actor->anime,pos);SlgMoveAnime(actor->anime->handle,pos);}}

void func_00519480(SlgActor* actor,int* pos){int func_005198D0(...),SlgMapPointToScreen(...),SlgSetAnimeBank(SlgAnime*,unsigned short),SlgRestartActorAnime(...),SlgSetAnimePos(...),SlgMoveAnime(...);switch(actor->state){case 0:func_005198D0(&actor->x,actor->x,actor->y);SlgMapPointToScreen(pos,&actor->x);SlgSetAnimeBank(actor->anime,actor->character);actor->anime->flags=0;actor->state=1;SlgRestartActorAnime(actor,4);case 1:SlgSetAnimePos(actor->anime,pos);SlgMoveAnime(actor->anime->handle,pos);}}

void func_00519500(SlgActor* actor,int* pos){int func_005198D0(...),SlgMapPointToScreen(...),SlgSetAnimeBank(SlgAnime*,unsigned short),SlgRestartActorAnime(...),SlgSetAnimePos(...),SlgMoveAnime(...),SlgSetAnimeHandleDepth(...);switch(actor->state){case 0:func_005198D0(&actor->x,actor->x,actor->y);SlgMapPointToScreen(pos,&actor->x);SlgSetAnimeBank(actor->anime,actor->character);actor->anime->flags=0;actor->state=1;SlgRestartActorAnime(actor,4);case 1:SlgSetAnimePos(actor->anime,pos);SlgMoveAnime(actor->anime->handle,pos);actor->anime->depth-=1;SlgSetAnimeHandleDepth(actor->anime->handle,(int)actor->anime->depth);}}

void func_00519590(SlgActor* actor,int* pos){int func_005198D0(...),SlgMapPointToScreen(...),SlgSetAnimeBank(SlgAnime*,unsigned short),SlgRestartActorAnime(...),SlgSetAnimePos(...),SlgMoveAnime(...),SlgSetAnimeHandleDepth(...);switch(actor->state){case 0:func_005198D0(&actor->x,actor->x,actor->y);SlgMapPointToScreen(pos,&actor->x);SlgSetAnimeBank(actor->anime,actor->character);actor->anime->flags=0;actor->state=1;SlgRestartActorAnime(actor,4);case 1:SlgSetAnimePos(actor->anime,pos);SlgMoveAnime(actor->anime->handle,pos);actor->anime->depth+=-2;SlgSetAnimeHandleDepth(actor->anime->handle,(int)actor->anime->depth);}}

void SceneDebugNumber(const short *number)
{

int SlgDrawNumber(...);
short pos[2];
char buf[32];
pos[0]=0x40; pos[1]=0xc0;
wsprintfA(buf,"%d",(int)*number);
SlgDrawNumber(buf,7,pos);
}

int SceneMessage(int message)
{
  extern int D_00B2FEA4;
  int StartSlgMessage(...);
  int WaitSlgMessage(...);
  int result = 0;
  switch (D_00B2FEA4) {
  case 0:
    StartSlgMessage(result, -100, result, message);
    D_00B2FEA4++;
    break;
  case 1:
    if (WaitSlgMessage()) { D_00B2FEA4 = result; result = 1; }
    break;
  }
  return result;
}

void func_005196B0(void) {
}

void func_005196C0(void) {
}

void func_005196D0(void) {
}

void func_005196E0(void) {
}

void func_005196F0(void) {
}

void func_00519700(void) {
}

void func_00519710(void) {}

void func_00519720(void) {
}

void func_00519730(void) {
}

void func_00519740(void) {
}

int func_00519750(void) {
    return 0;
}

/* The first of the map's actors whose unit type is type (0 if none). */
unsigned int SceneFindActor(unsigned short type)
{
  int count = g_slgState.mapData->numUnits;
  short i;
  SlgActor *p = 0;
  for (i = 0; i < count; ++i) {
    p = &g_slgState.actors[i];
    if (p->unitType == type) break;
  }
  return ((int)i >= count) - 1 & (unsigned int)p;   /* (the game's: p, or 0 when the loop ran out) */
}

/* The same, of unit type type and character character. */
unsigned int SceneFindCharacterActor(unsigned short type, unsigned short character)
{
  int count = g_slgState.mapData->numUnits;
  short i;
  SlgActor *p = 0;
  for (i = 0; i < count; ++i) {
    p = &g_slgState.actors[i];
    if (p->unitType == type && p->character == character) break;
  }
  return ((int)i >= count) - 1 & (unsigned int)p;
}

void func_00519830(void) {
}

void func_00519840(void) {}

void func_00519850(void) {
}

void func_00519860(void) {
}

