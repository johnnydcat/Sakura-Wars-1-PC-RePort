/* 29 functions from 0x004BDA40 to 0x004BF210: one of the game's original objects (Sakura and Oogami's pair attack,
   entry point GattaiSakura; its .data from 0x548B70: an 8-byte global, then its strings). Sakura's part of the pair
   attack, in the letterbox: Ogami's picture slides in from the right leaving afterimages ("Gattai::Sakura:
   OogamiZanzou"), Sakura's from the left ("...SakuraZanzou"), each with lines streaking across ("...YokoLine");
   the two drift in and turn ("...Furari") while lines rise ("...TateLine"); a fireball ("...Hinotama") grows, draws
   in balls ("...Tama") and throws out cherry blossoms ("...SakuraFubuki"); a fade to white. */
#include "common.h"
#include <windows.h>
#include "slgact.h"
#include "string.h"
#include <string.h>
#include <stdlib.h>
extern char D_0053C950;

/* The object's data, in the order the game has it. */
char D_00548B70[8] = {17, 17, 17, 17, 17, 17, 17, 17}; /* (nothing refers to it by its address) */
int g_gattaiSakuraYokoLinePicture = 0;  /* the lines' sprites: across (192 x 2, white), */
int g_gattaiSakuraTamas = 0;            /* the balls started (one each 2 frames) */
int g_gattaiSakuraTateLinePicture = 0;  /* up (2 x 80, light blue) */
int g_gattaiSakuraPicture1 = 0;         /* the sprites of the pictures (plane 12's images 1, Sakura's, and 0, Ogami's) */
int g_gattaiSakuraPicture0 = 0;
int g_gattaiSakuraOgamiLines = 0;       /* the lines across started with Ogami's picture (one each 8 frames) */
int g_gattaiSakuraImages = 0;           /* the attack's image set 13 */
int g_gattaiSakuraFubukis = 0;          /* the blossoms started (one each 4 frames) */
int g_gattaiSakuraTateLines = 0;        /* the lines up started (one each 4 frames) */
int g_gattaiSakuraOgamiZanzous = 0;     /* the afterimages started with Ogami's picture (one each 4 frames) */
int g_gattaiSakuraSakuraZanzous = 0;    /* with Sakura's */
int g_gattaiSakuraSakuraLines = 0;
int D_00AFF28C[3] = {0}; /* (nothing refers to it by its address) */

int RemoveSprBufVar(...),SetSprBufPos(...),SetRedraw(...),GetSpriteSize(...),SlgPutSprite(...);
SlgTask* SlgStartTask(...);
int SlgPlayAnime(int,int,SlgAnime*,int), SlgScaleAnime(int,int*), PauseAnime(int,int);
int StopAnime(int*);
int SlgSetAnimeHandleDepth(int,int),SlgMoveAnime(int,int*);

/* The partner's task (GattaiAttack's "Gattai::EachCharacter"). */
void GattaiSakura(SlgTask* task){
void GattaiSakuraOpen(SlgTask*),GattaiSakuraRun(SlgTask*);
int SlgPickAttackVoice(...),SlgPlayAttackVoice(...),FreeSpriteVar(...);
void SlgReleaseImages(int*);
char state=task->state;
switch(state){
case 0:g_gattaiEndParts=0;++task->state;return;
case 1:GattaiSakuraOpen(task);SlgStartTask(task,GattaiWindow,"Gattai::Sakura::Window");if(!g_gattaiSakuraImages)task->state=100;++task->state;return;
case 2:SlgPickAttackVoice(g_gattaiActor);SlgPlayAttackVoice();++task->state;
case 3:++task->state;return;
case 4:GattaiSakuraRun(task);return;
case 5:g_gattaiEndParts=1;state=task->state;
case 6:task->state=state+1;return;
default:SlgReleaseImages(&g_gattaiSakuraImages);FreeSpriteVar(&g_gattaiSakuraPicture0);FreeSpriteVar(&g_gattaiSakuraPicture1);FreeSpriteVar(&g_gattaiSakuraYokoLinePicture);FreeSpriteVar(&g_gattaiSakuraTateLinePicture);SlgEndTask(task);g_gattaiWindowClose=1;g_gattaiDone=1;return;
}}

/* The data, the images and the pictures. */
void GattaiSakuraOpen(SlgTask* task)
{
  void GattaiSakuraLoadImages();
  void GattaiSakuraLoadPictures();
  GattaiPart* data = (GattaiPart*)::operator new(0xb8);
  task->data[0] = data;
  memset(data, 0, sizeof(GattaiPart));
  GattaiSakuraLoadImages();
  GattaiSakuraLoadPictures();
}

/* The scenes, by the data's state (the last one ends the attack's part). */
void GattaiSakuraRun(SlgTask* task)
{
  void GattaiSakuraScene0(SlgTask*);
  void GattaiSakuraScene1(SlgTask*);
  void GattaiSakuraScene2(SlgTask*);
  void GattaiSakuraScene3(SlgTask*);
  void GattaiSakuraScene4(SlgTask*);
  GattaiPart* data = (GattaiPart*)task->data[0];
  unsigned char state = data->state;
  if (data->lastState != state) {
    data->phase = 0;
  }
  data->lastState = state;
  switch (data->state) {
  case 0:
    GattaiSakuraScene0(task);
    return;
  case 1:
    GattaiSakuraScene1(task);
    return;
  case 2:
    GattaiSakuraScene2(task);
    return;
  case 3:
    GattaiSakuraScene3(task);
    return;
  case 4:
    GattaiSakuraScene4(task);
    return;
  }
}

void GattaiSakuraZanzou(SlgTask*),GattaiSakuraYokoLine(SlgTask*);
int SlgStartTasks(...);
void GattaiSakuraTateLine(SlgTask*);
void GattaiSakuraFurari(SlgTask*);

/* Ogami's picture slides in from the right (16 pixels a frame), an afterimage each 4 frames; 88 frames on, it goes.
   A line across each 8 frames all the while. */
void GattaiSakuraScene0(SlgTask* task) {
int h,w;char name[256];GattaiPart* s=(GattaiPart*)task->data[0];
switch(s->phase){
case 0:
GetSpriteSize(g_gattaiSakuraPicture0,&w,&h);
s->x=640;s->y=416-h;
s->shown=SlgPutSprite(&D_0053C950,g_gattaiSakuraPicture0,s->x,s->y,4,1,-1536,0);
g_gattaiSakuraOgamiLines=0;g_gattaiSakuraOgamiZanzous=0;
task->startTime=task->now;task->frames=0;++s->phase;break;
case 1:
s->x=(40-task->frames)*16;
SetSprBufPos(s->shown,s->x,s->y);
if(s->x<=0){
s->x=0;SetSprBufPos(s->shown,0,s->y);
SetRedraw(4,1);task->field_10=0;task->startTime=task->now;++s->phase;
}
if(task->frames/4>g_gattaiSakuraOgamiZanzous){
wsprintfA(name,"Gattai::Sakura:OogamiZanzou%d",g_gattaiSakuraOgamiZanzous);SlgStartTask(task,GattaiSakuraZanzou,name);g_gattaiSakuraOgamiZanzous=task->frames/4;
}break;
case 2:if(task->frames>=88){task->field_10=0;++s->phase;}break;
default:RemoveSprBufVar(&s->shown);s->state=1;break;
}
int n=task->frames/8;
if(n>task->field_10){
task->field_10=n;wsprintfA(name,"Gattai::Sakura::OogamiYokoLine%d",g_gattaiSakuraOgamiLines);++g_gattaiSakuraOgamiLines;SlgStartTask(task,GattaiSakuraYokoLine,name);
}
}

/* Sakura's picture from the left (its afterimages and lines numbered 1), to x 352; 105 frames on, it goes. */
void GattaiSakuraScene1(SlgTask* task) {
int h,w;char name[256];GattaiPart* s=(GattaiPart*)task->data[0];
switch(s->phase){
case 0:
GetSpriteSize(g_gattaiSakuraPicture0,&w,&h);
s->x=-w;s->y=416-h;s->startX=s->x;s->startY=s->y;
s->shown=SlgPutSprite(&D_0053C950,g_gattaiSakuraPicture1,s->x,s->y,4,1,-1536,0);
g_gattaiSakuraSakuraLines=0;g_gattaiSakuraSakuraZanzous=0;
task->startTime=task->now;task->frames=0;++s->phase;break;
case 1:
s->x=task->frames*16+s->startX;
SetSprBufPos(s->shown,s->x,s->y);
if(s->x>=352){
s->x=352;SetSprBufPos(s->shown,352,s->y);
task->field_10=0;task->startTime=task->now;++s->phase;
}
if(task->frames/4>g_gattaiSakuraSakuraZanzous){
wsprintfA(name,"Gattai::Sakura:SakuraZanzou%d",g_gattaiSakuraSakuraZanzous);SlgStartTask(task,GattaiSakuraZanzou,name)->arg=1;g_gattaiSakuraSakuraZanzous=task->frames/4;
}break;
case 2:if(task->frames>=105){task->field_10=0;++s->phase;}break;
default:RemoveSprBufVar(&s->shown);s->state=2;break;
}
int n=task->frames/8;
if(n>task->field_10){
task->field_10=n;wsprintfA(name,"Gattai::Sakura::SakuraYokoLine%d",g_gattaiSakuraSakuraLines);++g_gattaiSakuraSakuraLines;SlgStartTask(task,GattaiSakuraYokoLine,name)->arg=1;
}
}

/* The two drift in (field_07: those done); 280 frames on, the next scene. A line up each 4 frames. */
void GattaiSakuraScene2(SlgTask* task) {
char name[256];GattaiPart* s=(GattaiPart*)task->data[0];
switch(s->phase){
case 0:
SlgStartTasks(task,GattaiSakuraFurari,2,"Gattai::Sakura::Furari");
task->field_10=0;s->field_07=0;++s->phase;g_gattaiSakuraTateLines=0;
task->startTime=task->now;task->frames=0;
case 1:if(s->field_07>=2){s->field_07=0;++s->phase;}break;
default:if(task->frames>=280){task->field_10=0;s->state=3;}break;
}
if(task->frames/4>g_gattaiSakuraTateLines){
wsprintfA(name,"Gattai::Sakura::TateLine%d",g_gattaiSakuraTateLines);
g_gattaiSakuraTateLines=task->frames/4;
SlgStartTask(task,GattaiSakuraTateLine,name);
}
}

/* The fireball (it moves the scene on when its blossoms are done). */
void GattaiSakuraScene3(SlgTask* task)
{
  void GattaiSakuraHinotama(SlgTask*);
  GattaiPart* s = (GattaiPart*)task->data[0];

  switch (s->phase) {
  case 0:
    SlgStartTask(task, GattaiSakuraHinotama, "Gattai::Sakura::Hinotama");
    ++s->phase;
    break;
  case 1:
    break;
  default:
    s->state = 4;
    break;
  }
}

/* A fade to white; then the attack goes on. */
void GattaiSakuraScene4(SlgTask* task)
{
  int SlgFadeToWhite(...);
  int SlgIsFadeDone(...);
  GattaiPart* s = (GattaiPart*)task->data[0];

  switch (s->phase) {
  case 0:
    SlgFadeToWhite(0x40);
    ++s->phase;
  case 1:
    if (SlgIsFadeDone())
      ++s->phase;
    break;
  default:
    ++task->state;
    break;
  }
}

void GattaiSakuraFurariMove(SlgTask*), GattaiSakuraFurariInit(SlgTask*);
/* Sakura (number 0) or Ogami (1) drifting in. */
void GattaiSakuraFurari(SlgTask* task) {
if(g_gattaiEndParts) task->state=100;
switch(task->state) {
case 0: GattaiSakuraFurariInit(task); ++task->state; break;
case 1: GattaiSakuraFurariMove(task); break;
default: if(task->data[0]) StopAnime(&((GattaiPart*)task->data[0])->sprite.handle); SlgEndTask(task); break;
}}

/* Animation 1 from the left, 0 from the right, fast, slowed by half a pixel a frame (baseX here: vx's change). */
void GattaiSakuraFurariInit(SlgTask* task) {
GattaiPart* s=(GattaiPart*)::operator new(184);
task->data[0]=s;memset(s,0,184);
s->field_03=0;s->field_00[1]=0;s->field_00[0]=0;s->phase=0;s->lastState=0;s->state=0;
s->angle=0;s->y=0xffff1c00;s->radius=0;
s->vy=0;s->speed=0;s->gravity=0;s->accel=0;
if(!task->arg){
s->anime=1;s->x=0xfe100000;s->vx=0x180000;s->baseX=0xffff8000;s->z=-1103;
}else{
s->anime=0;s->x=0x1400000;s->vx=0xffe80000;s->baseX=0x8000;s->z=-1102;
}
s->y=0xff1c0000;
s->sprite.x=s->x;s->sprite.y=s->y;
s->sprite.depth=s->z;
s->startX=s->x;s->startY=s->y;
s->startVx=s->vx;
SlgPlayAnime(g_gattaiSakuraImages,s->anime,&s->sprite,4);
task->startTime=task->now;
}

/* Slows, turns back (and goes behind or in front of the other: its z) and stops at its place; then counts for the
   scene. */
void GattaiSakuraFurariMove(SlgTask* task) {
GattaiPart* s=(GattaiPart*)task->data[0];
switch(s->state){
case 0:{
s->x=s->startX;
int old=s->startVx;
s->vx=old;
for(int i=0;i<task->frames;++i){s->vx+=s->baseX;s->x+=s->vx;}
if((s->vx^old)<0){short z=task->arg ? -1103 : -1102;s->z=z;SlgSetAnimeHandleDepth(s->sprite.handle,(int)z);}
if(!task->arg&&s->vx<0&&s->x<-0x100000){s->x=-0x100000;++s->state;}
else if(task->arg==1&&s->vx>0&&s->x>-0xa00000){s->x=-0xa00000;++s->state;}
s->sprite.x=s->x;s->sprite.y=s->y;
SlgMoveAnime(s->sprite.handle,&s->sprite.x);break;}
case 1:++((GattaiPart*)task->owner->data[0])->field_07;++s->state;break;
}}

void GattaiSakuraHinotamaRun(SlgTask*), GattaiSakuraHinotamaInit(SlgTask*);
/* The fireball. */
void GattaiSakuraHinotama(SlgTask* task) {
if(g_gattaiEndParts) task->state=100;
switch(task->state) {
case 0: GattaiSakuraHinotamaInit(task); ++task->state; break;
case 1: GattaiSakuraHinotamaRun(task); break;
default: if(task->data[0]) StopAnime(&((GattaiPart*)task->data[0])->sprite.handle); SlgEndTask(task); break;
}}

/* Animation 9 (held: PauseAnime) a tenth of its size, above the middle. */
void GattaiSakuraHinotamaInit(SlgTask* task) {
GattaiPart* s=(GattaiPart*)::operator new(0xb8);
task->data[0]=s;
memset(s,0,0xb8);
s->anime=9;
s->scaleY=0x1999;s->scaleX=0x1999;
s->x=0xfffa0000;s->y=0xff960000;
s->z=-1104;
s->sprite.x=0xfffa0000;s->sprite.y=0xff960000;
s->sprite.depth=-1104;
SlgPlayAnime(g_gattaiSakuraImages,9,&s->sprite,4);
SlgScaleAnime(s->sprite.handle,&s->scaleX);
PauseAnime(s->sprite.handle,1);
task->startTime=task->now;
}

/* Grows to its size (a tenth a frame) and plays; draws in a ball each 2 frames for 127 frames; then turns, throwing
   out a blossom each 4 frames (61 frames on, the scene goes on; it keeps on). */
void GattaiSakuraHinotamaRun(SlgTask* task){
void GattaiSakuraTama(SlgTask*),GattaiSakuraFubuki(SlgTask*);

char name[256];GattaiPart* s=(GattaiPart*)task->data[0];
switch(s->state){
case 0:++s->state;
case 1:{int t=(task->frames+1)*0x1999;int lim=0x10000;
s->scaleY=t;s->scaleX=t;
if(t>=lim){s->scaleY=lim;s->scaleX=lim;PauseAnime(s->sprite.handle,0);task->startTime=task->now;g_gattaiSakuraTamas=0;++s->state;}
}break;
case 2:
if(task->frames/2>g_gattaiSakuraTamas&&g_gattaiSakuraTamas>-1){
wsprintfA(name,"Gattai::Sakura::Tama%d",g_gattaiSakuraTamas);SlgStartTask(task,GattaiSakuraTama,name);
g_gattaiSakuraTamas=task->frames/2;}
if(task->frames>=0x7f){task->field_10=0;g_gattaiSakuraFubukis=0;task->startTime=task->now;++s->state;}break;
case 3:
s->angle=(task->frames*32)&0x1ff;
++task->field_10;
if(task->frames/4>g_gattaiSakuraFubukis){
wsprintfA(name,"Gattai::Sakura::SakuraFubuki%d",g_gattaiSakuraFubukis);SlgStartTask(task,GattaiSakuraFubuki,name);
g_gattaiSakuraFubukis=task->frames/4;}
if(task->frames>=0x3d){
++((GattaiPart*)task->owner->data[0])->phase;
task->startTime=task->now;g_gattaiSakuraFubukis=0;
s->startAngle=s->angle;++s->state;}break;
case 4:
s->angle=((task->frames<<5)+s->startAngle)&0x1ff;
++task->field_10;
if(task->frames/4>g_gattaiSakuraFubukis){
wsprintfA(name,"Gattai::Sakura::SakuraFubuki2%d",g_gattaiSakuraFubukis);SlgStartTask(task,GattaiSakuraFubuki,name);
g_gattaiSakuraFubukis=task->frames/4;}
}
SlgScaleAnime(s->sprite.handle,&s->scaleX);
}

/* A ball drawn into the fireball. */
void GattaiSakuraTama(SlgTask* task) {
void GattaiSakuraTamaInit(SlgTask*),GattaiSakuraTamaMove(SlgTask*);
switch(task->state) {
case 0:
 GattaiSakuraTamaInit(task);
 ++task->state;
 break;
case 1:
 GattaiSakuraTamaMove(task);
 break;
default:
 if(task->data[0]) StopAnime(&((GattaiPart*)task->data[0])->sprite.handle);
 SlgEndTask(task);
 break;
}
}

/* Animation 6 or 7 anywhere on one of the screen's edges, headed a quarter turn off the fireball (SlgAtan2:
   the angle towards it). */
void GattaiSakuraTamaInit(SlgTask* task) {
int SlgRand(...); int SlgAtan2(int,int);
GattaiPart* s=(GattaiPart*)::operator new(184);
task->data[0]=s;memset(s,0,184);
s->anime=((unsigned int)SlgRand()>>12)&1|6;
switch((SlgRand()>>8)&3){
case 0: {int r=SlgRand()>>8;s->y=0xfe560000;s->x=((r%640)-320)<<16;break;}
case 1: {int r=SlgRand()>>8;s->y=0xd60000;s->x=((r%640)-320)<<16;break;}
case 2: s->x=0xfeb00000;goto side;
case 3: s->x=0x1500000;
side: s->y=(((SlgRand()>>8)%480)-240)<<16;
}
int a=SlgAtan2(-106-(short)(s->y>>16),-6-(short)(s->x>>16));
int xy[2]; memcpy(xy,&s->y,4); memcpy(xy+1,&s->x,4); int x=xy[1],y=xy[0];  /* (steering: the game's code copies them through memory) */
s->angle=(a+64)&511;
s->vx=0x140000;s->vy=0x140000;
s->sprite.x=x;
s->speed=0;s->baseX=0;s->gravity=0;s->accel=0;
s->z=-1104;s->sprite.depth=-1104;
s->sprite.y=y;
SlgPlayAnime(g_gattaiSakuraImages,s->anime,&s->sprite,4);
s->startX=s->x;s->startY=s->y;s->startAngle=s->angle;
task->startTime=task->now;
}

/* Flies at its speed (vx, vy here), turning towards the fireball 8 a frame, until in it. */
void GattaiSakuraTamaMove(SlgTask* task) {
int SlgAtan2(...),SlgCos(...),SlgSin(...),SlgFxMul(...);
int xy[2];int count=0;GattaiPart* s=(GattaiPart*)task->data[0];
s->x=s->startX;s->y=s->startY;s->angle=s->startAngle;
for(;count<task->frames;++count){
int a=(short)SlgAtan2(-106-(short)(s->y>>16),-6-(short)(s->x>>16));
if(a<s->angle){if(abs(a-s->angle)>=256)s->angle+=8;else s->angle-=8;}
else {if(abs(a-s->angle)<256)s->angle+=8;else s->angle-=8;}
s->angle&=511;
s->x+=SlgFxMul(s->vx,SlgCos(s->angle)<<2);
s->y+=SlgFxMul(s->vy,SlgSin(s->angle)<<2);
int y=s->y;
if(s->x>-0x160000&&s->x<0xa0000&&y>-0x7a0000&&y<-0x5a0000){++task->state;break;}
}
xy[0]=s->x;xy[1]=s->y;SlgMoveAnime(s->sprite.handle,xy);
}

void GattaiSakuraFubukiMove(SlgTask*), GattaiSakuraFubukiInit(SlgTask*);
/* A cherry blossom out of the fireball. */
void GattaiSakuraFubuki(SlgTask* task) {
if(g_gattaiEndParts) task->state=100;
switch(task->state) {
case 0: GattaiSakuraFubukiInit(task); ++task->state; break;
case 1: GattaiSakuraFubukiMove(task); break;
default: if(task->data[0]) StopAnime(&((GattaiPart*)task->data[0])->sprite.handle); SlgEndTask(task); break;
}}

/* Animation 4, a quarter of its size, at the fireball, along its angle. */
void GattaiSakuraFubukiInit(SlgTask* task) {
GattaiPart* s=(GattaiPart*)::operator new(0xb8);
task->data[0]=s;
memset(s,0,0xb8);
s->angle=((GattaiPart*)task->owner->data[0])->angle;
s->x=0xfffa0000;s->y=0xff960000;
s->z=-1104;
s->scaleY=0x4000;s->scaleX=0x4000;
s->sprite.x=0xfffa0000;s->sprite.y=0xff960000;
s->sprite.depth=-1104;
SlgPlayAnime(g_gattaiSakuraImages,4,&s->sprite,4);
SlgScaleAnime(s->sprite.handle,&s->scaleX);
s->startX=s->x;s->startY=s->y;
s->startAngle=s->angle;
task->startTime=task->now;
}

/* Spirals out of the fireball, growing, until out of the screen. */
void GattaiSakuraFubukiMove(SlgTask* task) {
int SlgCos(...),SlgSin(...),SlgRotateAnime(...);
int xy[2];GattaiPart* s=(GattaiPart*)task->data[0];int count=0;
s->angle=s->startAngle;
s->x=s->startX;s->y=s->startY;
s->radius=0;s->scaleY=0x4000;s->scaleX=0x4000;
for(;(short)count<task->frames;++count) {
s->angle=(s->angle+4)&511;
s->scaleY=s->scaleX+=0xccc;
s->radius+=10;
s->x=SlgCos(s->angle)*(s->radius)*4-0x360000;
s->y=SlgSin(s->angle)*(s->radius)*4-0x9a0000;
if(s->x<-0x2800000||s->x>0x2800000||s->y<-0x1e00000||s->y>0x1e00000){++task->state;break;}
}
xy[0]=s->x;xy[1]=s->y;
SlgMoveAnime(s->sprite.handle,xy);SlgScaleAnime(s->sprite.handle,&s->scaleX);SlgRotateAnime(s->sprite.handle,s->angle);
}

/* An afterimage of a sliding picture (number 0 Ogami's: animation 2; 1 Sakura's: 3) where it is; it sinks back and
   fades for 23 frames. */
void GattaiSakuraZanzou(SlgTask* task){
int SlgSetAnimeAlpha(...);
GattaiPart* s=(GattaiPart*)task->data[0];
switch(task->state){
case 0:
s=(GattaiPart*)::operator new(184);task->data[0]=s;memset(s,0,184);
if(!task->arg){s->anime=2;s->sprite.x=(((GattaiPart*)task->owner->data[0])->x-320)<<16;}
else {s->anime=3;s->sprite.x=(((GattaiPart*)task->owner->data[0])->x-320)<<16;}
s->sprite.y=0xff710000;s->sprite.depth=-1090;
SlgPlayAnime(g_gattaiSakuraImages,s->anime,&s->sprite,4);
task->startTime=task->now;task->field_10=0;++task->state;break;
case 1:{
++s->sprite.depth;SlgSetAnimeHandleDepth(s->sprite.handle,s->sprite.depth);
if(task->frames>=23){StopAnime(&s->sprite.handle);++task->state;}
int n=task->frames/8;if(n>task->field_10){task->field_10=n;SlgSetAnimeAlpha(&s->sprite,((3-n)<<8)/3+0x20000);}
break;}
default:SlgEndTask(task);break;
}
}

/* A line across (number 0 with Ogami's picture: left to right; 1 with Sakura's), until out of the screen. */
void GattaiSakuraYokoLine(SlgTask* task)
{
  void GattaiSakuraYokoLineInit(SlgTask*), GattaiSakuraYokoLineMove(SlgTask*);
  switch (task->state) {
  case 0: GattaiSakuraYokoLineInit(task); ++task->state; break;
  case 1: GattaiSakuraYokoLineMove(task); break;
  default:
    RemoveSprBufVar(&((GattaiPart*)task->data[0])->shown);
    SlgEndTask(task);
    break;
  }
}

/* 32 pixels a frame, at a random height. */
void GattaiSakuraYokoLineInit(SlgTask* task) {
  int SlgRand(...);
  GattaiPart* s=(GattaiPart*)::operator new(0xb8);
  task->data[0]=s;
  memset(s,0,0xb8);
  s->field_03=0;
  s->field_00[1]=0;
  s->field_00[0]=0;
  s->phase=0;
  s->lastState=0;
  s->state=0;
  s->angle=0;
  if(task->arg==0){
    s->x=0xfe000000;
    s->vx=0x200000;
  } else {
    s->x=0x1400000;
    s->vx=0xffe00000;
  }
  int r=SlgRand();
  int y=((r>>8)&0xff)-0xa0;
  y*=0x10000;
  s->startX=s->x;
  s->radius=0;
  s->y=y;
  s->startY=y;
  s->vy=0;
  s->speed=0;
  s->baseX=0;
  s->gravity=0;
  s->accel=0;
  if(!(SlgRand()&0x1000))s->z=-1091;
  else s->z=-1089;
  s->shown=SlgPutSprite(&D_0053C950,g_gattaiSakuraYokoLinePicture,(short)(s->x>>16)+0x140,(short)(s->y>>16)+0x140,4,1,s->z,0);
  task->startTime=task->now;
}

void GattaiSakuraYokoLineMove(SlgTask* task)
{
  GattaiPart* s = (GattaiPart*)task->data[0];
  s->x = task->frames * s->vx + s->startX;
  if ((s->vx > 0 && s->x > 0x2400000) || (s->vx < 0 && s->x < -0x2400000)) {
    task->state++;
  }
  SetSprBufPos(s->shown, (short)(s->x >> 16) + 0x140, (short)(s->y >> 16) + 0x140);
  SetRedraw(4, 1);
}

/* A line rising, drawn as animation 8 or as the picture. */
void GattaiSakuraTateLine(SlgTask* task) {
void GattaiSakuraTateLineInit(SlgTask*),GattaiSakuraTateLineMove(SlgTask*);
GattaiPart* s;
switch(task->state) {
case 0:
 GattaiSakuraTateLineInit(task);
 ++task->state;
 break;
case 1:
 GattaiSakuraTateLineMove(task);
 break;
default:
 s=(GattaiPart*)task->data[0];
 if(s) {
  if(s->animated) StopAnime(&s->sprite.handle);
  else RemoveSprBufVar(&s->shown);
 }
 SlgEndTask(task);
 break;
}
}

/* Anywhere across, from the bottom, 1 to 3 times its height (scaleY), 16 pixels a frame. */
void GattaiSakuraTateLineInit(SlgTask* task){
int SlgRand(...);

GattaiPart* s=(GattaiPart*)::operator new(184);
task->data[0]=s;memset(s,0,184);
int r=SlgRand()>>8;
s->y=0xf00000;s->vy=0xfff00000;s->anime=8;s->scaleX=0x10000;
s->x=((r%640)-320)<<16;
r=SlgRand();
s->z=-1101;s->startX=s->x;
s->scaleY=((r>>8)&0x1ffff)+0x10000;s->startY=s->y;
short animated=SlgRand()&1;s->animated=animated;
if(animated){
s->sprite.x=s->x;s->sprite.y=s->y;s->sprite.depth=s->z;
SlgPlayAnime(g_gattaiSakuraImages,s->anime,&s->sprite,4);
}else{
s->shown=SlgPutSprite(&D_0053C950,g_gattaiSakuraTateLinePicture,(short)(s->x>>16)+320,(short)(s->y>>16)+320,4,1,s->z,0);
}
task->startTime=task->now;
}

/* Until well above the screen. */
void GattaiSakuraTateLineMove(SlgTask* task)
{
  int SetSprBufScale(...);
  GattaiPart* s = (GattaiPart*)task->data[0];
  int y = s->vy * task->frames + s->startY;
  s->y = y;
  if (y < -0x1f00000)
    task->state++;
  int x = *(volatile int *)&s->x;   /* (steering: the game's code reads it before the y) */
  int z = s->y;
  int *v = &s->sprite.x;
  if (s->animated != 0) {
    s->sprite.y = z; v[0] = x;
    SlgMoveAnime(s->sprite.handle, v);
    SlgScaleAnime(s->sprite.handle, &s->scaleX);
    return;
  }
  s->sprite.y = z; v[0] = x;
  SetSprBufPos(s->shown, (short)(x >> 16) + 0x140, (short)(s->y >> 16) + 0x140);
  SetSprBufScale(s->shown, 0x10000, s->scaleY);
  SetRedraw(4, 1);
}

/* The attack's image set 13. */
void GattaiSakuraLoadImages(void)
{
  int SlgLoadUnitImages(...);
  g_gattaiSakuraImages = SlgLoadUnitImages(g_gattaiActor->unitType, 0xd);
}

/* The pictures (plane 12's images 0 and 1) and the lines'. */
void GattaiSakuraLoadPictures(){
int SlgLoadAttackBgRect(...),GetSurface(...),NewSpriteFromSurface(...),PaintRect(int,int,RECT,int);

RECT r;
g_gattaiSakuraPicture0=0;
if(SlgLoadAttackBgRect(g_gattaiActor,0,12,&r))g_gattaiSakuraPicture0=NewSpriteFromSurface(0,0,GetSurface(12),&r,0);
g_gattaiSakuraPicture1=0;
if(SlgLoadAttackBgRect(g_gattaiActor,1,12,&r))g_gattaiSakuraPicture1=NewSpriteFromSurface(0,0,GetSurface(12),&r,0);
SetRect(&r,0,0,192,2);
PaintRect(12,0xffffff,r,0);
g_gattaiSakuraYokoLinePicture=NewSpriteFromSurface(0,0,GetSurface(12),&r,0);
SetRect(&r,0,0,2,80);
PaintRect(12,0xbfbfff,r,0);
g_gattaiSakuraTateLinePicture=NewSpriteFromSurface(0,0,GetSurface(12),&r,0);
}
