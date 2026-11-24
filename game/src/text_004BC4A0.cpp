/* 31 functions from 0x004BC4A0 to 0x004BDA40: one of the game's original objects (Sumire and Oogami's pair attack,
   entry point GattaiSumire; its .data is its strings only). Sumire's part of the pair attack, in the letterbox: over
   a wide picture scrolling left, Sumire ("Gattai::Sumire::Chara1:Sumire") with a burst flying out of her; scrolling
   right, Ogami ("...Chara1:Oogami") with his; over a tall picture scrolling down, the two jump in ("...Chara2:...")
   and slide together; the picture falls faster while flowers and lines rise ("...HanaAndHa"); a flower grows
   ("...Hana") and throws out balls ("...Tama"); a fade to white. */
#include "common.h"
#include <windows.h>
#include <string.h>
#include "slgact.h"
#include "string.h"

/* The object's data, in the order the game has it. The pictures' motions are StartMotion's (a position moved by
   a speed, the speed by an acceleration, every 60th of a second); picture 0's position is in pixels, picture 1's
   16.16. */
int g_gattaiSumireTamas = 0;        /* the balls started (one a frame once the flower has grown) */
int g_gattaiSumireLinePicture = 0;  /* the rising lines' sprite (2 x 128, plane 12 filled with 0xFF00) */
int g_gattaiSumirePicture1 = 0;     /* the sprites of the pictures: the tall one (plane 4's image 1, 640 x 1024) */
int g_gattaiSumirePicture0 = 0;     /* the wide one (image 0, 1536 x 480) */
SlgPoint g_gattaiSumireMinSpeed = {0};  /* picture 1's fall's speed limits (SetMotionVelLimits) */
SlgPoint g_gattaiSumireSpeed0Right = {0}; /* picture 0's speed in the second scene */
int g_gattaiSumireShown0 = 0;       /* the pictures' drawn sprites (SlgPutSprite's) */
int g_gattaiSumireShown1 = 0;
SlgPoint g_gattaiSumireSpeed1 = {0};    /* picture 1's speed in the third scene */
SlgPoint g_gattaiSumireFallSpeed = {0}; /* its fall's speed and acceleration */
int g_gattaiSumireImages = 0;       /* the attack's image set 13 */
int D_00AFF21C = 0; /* (nothing refers to it by its address) */
SlgPoint g_gattaiSumireFallAccel = {0};
SlgPoint g_gattaiSumireSpeed0Left = {0};  /* picture 0's speed in the first scene */
SlgPoint g_gattaiSumirePos0 = {0};      /* the pictures' positions */
SlgPoint g_gattaiSumirePos1 = {0};
SlgPoint g_gattaiSumireMaxSpeed = {0};
int g_gattaiSumireHanaAndHas = 0;   /* the flowers and lines started (one each 2 frames) */
int g_gattaiSumireMotion1 = 0;      /* the pictures' motions' handles */
int g_gattaiSumireMotion0 = 0;
int D_00AFF254[2] = {0}; /* (nothing refers to it by its address) */


int StopAnime(int*),SlgMoveAnime(int,int*),SlgPlayAnime(int,int,SlgAnime*,int);
extern char D_0053C950;
int RemoveSprBufVar(...), SlgPutSprite(...);

/* The partner's task (GattaiAttack's "Gattai::EachCharacter"). */
void GattaiSumire(SlgTask* task){
void GattaiSumireOpen(SlgTask*),GattaiSumireRun(SlgTask*);
SlgTask* SlgStartTask(...);
int SlgPickAttackVoice(...),SlgPlayAttackVoice(...),FreeSpriteVar(...),SlgSaveAndShowPlane(...),EndHandleVar(...),SlgRestorePlanes(...);
void SlgReleaseImages(int*);
char state=task->state;
switch(state){
case 0:g_gattaiEndParts=0;++task->state;return;
case 1:GattaiSumireOpen(task);SlgStartTask(task,GattaiWindow,"Gattai::Sumire::Window");SlgSaveAndShowPlane(4,2);if(!g_gattaiSumireImages)task->state=100;++task->state;return;
case 2:SlgPickAttackVoice(g_gattaiActor);SlgPlayAttackVoice();++task->state;
case 3:++task->state;return;
case 4:GattaiSumireRun(task);return;
case 5:g_gattaiEndParts=1;state=task->state;
case 6:task->state=state+1;return;
default:EndHandleVar(&g_gattaiSumireMotion1);RemoveSprBufVar(&g_gattaiSumireShown1);SlgReleaseImages(&g_gattaiSumireImages);FreeSpriteVar(&g_gattaiSumirePicture0);FreeSpriteVar(&g_gattaiSumirePicture1);FreeSpriteVar(&g_gattaiSumireLinePicture);SlgEndTask(task);g_gattaiWindowClose=1;g_gattaiDone=1;SlgRestorePlanes();return;
}}

/* The data, the images and the pictures. */
void GattaiSumireOpen(SlgTask* task)
{
  void GattaiSumireLoadImages();
  void GattaiSumireLoadPictures();
  GattaiPart* data = (GattaiPart*)::operator new(0xb8);
  task->data[0] = data;
  memset(data, 0, sizeof(GattaiPart));
  GattaiSumireLoadImages();
  GattaiSumireLoadPictures();
}

/* The scenes, by the data's state. */
void GattaiSumireRun(SlgTask* task)
{
  void GattaiSumireScene0(SlgTask*);
  void GattaiSumireScene1(SlgTask*);
  void GattaiSumireScene2(SlgTask*);
  void GattaiSumireScene3(SlgTask*);
  void GattaiSumireScene4(SlgTask*);
  GattaiPart* data = (GattaiPart*)task->data[0];
  unsigned char state = data->state;
  if (data->lastState != state) {
    data->phase = 0;
  }
  data->lastState = state;
  switch (data->state) {
  case 0:
    GattaiSumireScene0(task);
    return;
  case 1:
    GattaiSumireScene1(task);
    return;
  case 2:
    GattaiSumireScene2(task);
    return;
  case 3:
    GattaiSumireScene3(task);
    return;
  case 4:
    GattaiSumireScene4(task);
    return;
  default:
    task->state = task->state + 1;
    return;
  }
}

/* Picture 0 scrolls left; after 15 frames Sumire comes in; after 150 she goes. */
void GattaiSumireScene0(SlgTask* task){
SlgTask* SlgStartTask(...);int StartMotion(...),SetSprBufPos(...),SetRedraw(...);void GattaiSumireChara1(SlgTask*);

GattaiPart* s=(GattaiPart*)task->data[0];
switch(s->phase){
case 0:
++s->phase;task->startTime=task->now;
g_gattaiSumireSpeed0Left.x=-16;g_gattaiSumireSpeed0Left.y=0;g_gattaiSumirePos0.x=0;g_gattaiSumirePos0.y=0;
g_gattaiSumireMotion0=StartMotion(&g_gattaiSumirePos0,&g_gattaiSumireSpeed0Left,0,0);
g_gattaiSumireShown0=SlgPutSprite(&D_0053C950,g_gattaiSumirePicture0,g_gattaiSumirePos0.x,g_gattaiSumirePos0.y,4,1,510,0);break;
case 1:
if(task->frames>=15){task->child=SlgStartTask(task,GattaiSumireChara1,"Gattai::Sumire::Chara1:Sumire");++s->phase;}break;
case 2:
if(task->frames>=150){task->field_10=0;++((GattaiPart*)task->child->data[0])->state;s->state=1;}break;
}
SetSprBufPos(g_gattaiSumireShown0,g_gattaiSumirePos0.x%512,g_gattaiSumirePos0.y);SetRedraw(4,1);
}

/* Picture 0 scrolls right, with Ogami; after 144 frames he goes. */
void GattaiSumireScene1(SlgTask* task){
SlgTask* SlgStartTask(...);void GattaiSumireChara1(SlgTask*);int EndHandleVar(...),StartMotion(...),SetSprBufPos(...),SetRedraw(...);
GattaiPart* s=(GattaiPart*)task->data[0];
++task->field_10;
switch(s->phase){
case 0:{SlgTask* child=SlgStartTask(task,GattaiSumireChara1,"Gattai::Sumire::Chara1:Oogami");task->child=child;child->arg=1;task->startTime=task->now;++s->phase;
EndHandleVar(&g_gattaiSumireMotion0);g_gattaiSumireSpeed0Right.x=16;g_gattaiSumireSpeed0Right.y=0;
g_gattaiSumireMotion0=StartMotion(&g_gattaiSumirePos0,&g_gattaiSumireSpeed0Right,0,0);break;}
case 1:if(task->frames>=144){task->field_10=0;++((GattaiPart*)task->child->data[0])->state;s->state=2;}break;
}
SetSprBufPos(g_gattaiSumireShown0,(g_gattaiSumirePos0.x%512-512)%512,g_gattaiSumirePos0.y);SetRedraw(4,1);
}

/* Picture 1 instead, scrolling down; the two jump in (field_07: those landed). */
void GattaiSumireScene2(SlgTask* task){
SlgTask* SlgStartTask(...);void GattaiSumireChara2(SlgTask*);int EndHandleVar(...),StartMotion(...),SetSprBufPos(...),SetRedraw(...);

GattaiPart* s=(GattaiPart*)task->data[0];
++task->field_10;
switch(s->phase){
case 0:SlgStartTask(task,GattaiSumireChara2,"Gattai::Sumire::Chara2:Sumire");s->field_07=0;++s->phase;
EndHandleVar(&g_gattaiSumireMotion0);RemoveSprBufVar(&g_gattaiSumireShown0);
g_gattaiSumirePos1.y=0;g_gattaiSumirePos1.x=0;g_gattaiSumireSpeed1.x=0;g_gattaiSumireSpeed1.y=0x100000;
g_gattaiSumireMotion1=StartMotion(&g_gattaiSumirePos1,&g_gattaiSumireSpeed1,0,0);
g_gattaiSumireShown1=SlgPutSprite(&D_0053C950,g_gattaiSumirePicture1,g_gattaiSumirePos1.x,g_gattaiSumirePos1.y,4,1,510,0);break;
case 1:if(s->field_07>=2)s->state=3;break;
}
SetSprBufPos(g_gattaiSumireShown1,(int)(short)(g_gattaiSumirePos1.x>>16),((int)(short)(g_gattaiSumirePos1.y>>16)%512-512)%512);SetRedraw(4,1);
}

/* When the two are done, picture 1 falls ever faster (up to 48 pixels a frame) while flowers and lines rise, one
   each 2 frames (a line one in four); 213 frames on, the next scene. */
void GattaiSumireScene3(SlgTask* task){
int EndHandleVar(...),StartMotion(...),SetMotionVelLimits(...),SlgRand(...),SetSprBufPos(...),SetRedraw(...);
SlgTask* SlgStartTask(...);void GattaiSumireLine(SlgTask*),GattaiSumireHanaAndHa(SlgTask*);

GattaiPart* s=(GattaiPart*)task->data[0];
char name[256];
switch(s->phase){
case 0:s->field_07=0;task->field_10=0;++s->phase;g_gattaiSumireHanaAndHas=0;break;
case 1:if(s->field_07>=2){
++s->phase;task->startTime=task->now;
EndHandleVar(&g_gattaiSumireMotion1);
g_gattaiSumireFallSpeed.y=0x100000;g_gattaiSumireFallSpeed.x=0;g_gattaiSumireFallAccel.x=0;g_gattaiSumireFallAccel.y=0x8000;
g_gattaiSumireMinSpeed.y=0;g_gattaiSumireMinSpeed.x=0;g_gattaiSumireMaxSpeed.x=0;g_gattaiSumireMaxSpeed.y=0x300000;
g_gattaiSumireMotion1=StartMotion(&g_gattaiSumirePos1,&g_gattaiSumireFallSpeed,&g_gattaiSumireFallAccel,0);
SetMotionVelLimits(g_gattaiSumireMotion1,&g_gattaiSumireMinSpeed,&g_gattaiSumireMaxSpeed);}break;
case 2:++task->field_10;if(task->frames>0x40)++s->phase;
if(task->frames/2>g_gattaiSumireHanaAndHas){
wsprintfA(name,"Gattai::Sumire:HanaAndHa%d",g_gattaiSumireHanaAndHas);
if((SlgRand()&0x30)==0)SlgStartTask(task,GattaiSumireLine,name);
else SlgStartTask(task,GattaiSumireHanaAndHa,name);
g_gattaiSumireHanaAndHas=task->frames/2;}break;
case 3:++task->field_10;
if(task->frames/2>g_gattaiSumireHanaAndHas){
wsprintfA(name,"Gattai::Sumire:HanaAndHa%d",g_gattaiSumireHanaAndHas);
if((SlgRand()&0x30)==0)SlgStartTask(task,GattaiSumireLine,name);
else SlgStartTask(task,GattaiSumireHanaAndHa,name);
g_gattaiSumireHanaAndHas=task->frames/2;}
if(task->frames>=0xd5)s->state=4;break;}
SetSprBufPos(g_gattaiSumireShown1,(int)(short)(g_gattaiSumirePos1.x>>16),((int)(short)(g_gattaiSumirePos1.y>>16)%512-512)%512);
SetRedraw(4,1);
}

/* The flower; after 60 frames, a fade to white; then the attack goes on. */
void GattaiSumireScene4(SlgTask* task){
SlgTask* SlgStartTask(...);void GattaiSumireHana(SlgTask*);int SlgIsFadeDone(...),SlgFadeToWhite(...),SetSprBufPos(...),SetRedraw(...);

GattaiPart* s=(GattaiPart*)task->data[0];
switch(s->phase){
case 0:SlgStartTask(task,GattaiSumireHana,"Gattai::Sumire::Hana");task->field_10=0;task->startTime=task->now;++s->phase;break;
case 1:if(task->frames>=0x3c){SlgFadeToWhite(0x40);task->field_10=0;task->startTime=task->now;++s->phase;}break;
case 2:if(SlgIsFadeDone())++task->state;break;
}
SetSprBufPos(g_gattaiSumireShown1,(int)(short)(g_gattaiSumirePos1.x>>16),((int)(short)(g_gattaiSumirePos1.y>>16)%512-512)%512);
SetRedraw(4,1);
}

/* Sumire (number 0) or Ogami (1) in the first scenes, until the scene's end sets the data's state. */
void GattaiSumireChara1(SlgTask* task) {
void GattaiSumireChara1Init(SlgTask*),GattaiSumireChara1Run(SlgTask*);
switch(task->state) {
case 0:
 GattaiSumireChara1Init(task);
 ++task->state;
 break;
case 1:
 GattaiSumireChara1Run(task);
 break;
default:
 StopAnime(&((GattaiPart*)task->data[0])->sprite.handle);
 SlgEndTask(task);
 break;
}
}

/* Sumire's animation 5 on the left, Ogami's 3 on the right; and the burst out of them (33 tasks named after it). */
void GattaiSumireChara1Init(SlgTask* task) {
int SlgSetAnimeAlpha(SlgAnime*,int);
int SlgStartTasks(...);
void GattaiSumireBurst(SlgTask*);
GattaiPart* s=(GattaiPart*)::operator new(0xb8);
task->data[0]=s;
memset(s,0,0xb8);
switch(task->arg){
case 0: s->anime=5; s->x=0xff300000; break;
case 1: s->anime=3; s->x=0xc00000; break;
}
s->y=0xb00000;
s->z=-1098;
s->sprite.x=s->x;
s->sprite.depth=-1098;
s->sprite.y=0xb00000;
SlgAnime* sprite=&s->sprite;
s->sprite.handle=SlgPlayAnime(g_gattaiSumireImages,s->anime,sprite,4);
SlgSetAnimeAlpha(sprite,0x30100);
SlgStartTasks(task,GattaiSumireBurst,0x21,task->name);
}

/* Comes in over 8 frames (SlgSetAnimeAlpha: unclear, its animation's SetAnimeObjectAlpha value: 0x30000 and a 256th more
   each frame, then 256). */
void GattaiSumireChara1Run(SlgTask* task)
{
  int SlgSetAnimeAlpha(SlgAnime*,int);
  GattaiPart* s = (GattaiPart*)task->data[0];
  int v;
  if (s->state != 0) {
    StopAnime(&s->sprite.handle);
    SlgEndTask(task);
    return;
  }
  v = (8 - task->frames) * 0x100 / 8;
  if (v < 0)
    SlgSetAnimeAlpha(&s->sprite, 0x100);
  else
    SlgSetAnimeAlpha(&s->sprite, v + 0x30000);
}

/* Sumire (number 0) and Ogami (1) jumping in, then sliding together. */
void GattaiSumireChara2(SlgTask* task) {
void GattaiSumireChara2Init(SlgTask*),GattaiSumireChara2Move(SlgTask*);
if(g_gattaiEndParts) task->state=100;
switch(task->state) {
case 0: GattaiSumireChara2Init(task); ++task->state; break;
case 1: GattaiSumireChara2Move(task); break;
default: StopAnime(&((GattaiPart*)task->data[0])->sprite.handle); SlgEndTask(task); break;
}}

/* Sumire's animation 6 from the right, Ogami's 4 from the left, both from above, jumping (a gravity of 1 pixel a
   frame). */
void GattaiSumireChara2Init(SlgTask* task){
GattaiPart* s=(GattaiPart*)::operator new(184);task->data[0]=s;memset(s,0,184);
switch(task->arg){
case 0:s->anime=6;s->x=0x1800000;s->vx=0xfff62763;s->y=0xfe420000;s->vy=0x1a0000;s->gravity=0xffff0000;s->z=-1101;break;
case 1:s->anime=4;s->x=0xfe000000;s->vx=0xb6db6;s->y=0xfe6e0000;s->vy=0x1a0000;s->gravity=0xffff0000;s->z=-1102;break;
}
s->sprite.x=s->x;s->sprite.y=s->y;s->sprite.depth=s->z;
s->sprite.handle=SlgPlayAnime(g_gattaiSumireImages,s->anime,&s->sprite,4);
s->startX=s->x;s->startY=s->y;s->startVx=s->vx;s->startVy=s->vy;task->startTime=task->now;}

/* By its state: 0 the jump, Sumire landing after 39 frames (and Ogami starting), Ogami after 42; 1 waiting for the
   next scene; 2 sliding to x -16 in 16 frames; 3 done (for the scene's count) 108 frames on. */
void GattaiSumireChara2Move(SlgTask* task)
{
  SlgTask* SlgStartTask(...);
  GattaiPart* s = (GattaiPart*)task->data[0];
  int i;
  int *v;

  switch(s->state) {
  case 0:
    s->x = s->startX;
    s->y = s->startY;
    s->vx = s->startVx;
    s->vy = s->startVy;
    v = &s->vx;   /* (as the game's code: it reads vx through a pointer) */
    for (i = 0; i < task->frames; i = i + 1) {
      s->x += *v;
      s->y += (s->vy += s->gravity);
    }
    if ((task->arg == 0) && (task->frames >= 0x27)) {
      s->x = 0;
      s->y = 0xff400000;
      SlgStartTask(task->owner,&GattaiSumireChara2,"Gattai::Sumire::Chara2:Oogami")->arg = 1;
      ++((GattaiPart*)task->owner->data[0])->field_07;
    }
    else if ((task->arg == 1) && (task->frames >= 0x2a)) {
      s->x = 0xffe00000;
      s->y = 0xff400000;
      ++((GattaiPart*)task->owner->data[0])->field_07;
    }
    else break;
    ++s->state;
    break;
  case 1:
    if (((GattaiPart*)task->owner->data[0])->state == 2)
    break;
    i = (int)(0xfff00000 - s->x) / 16;
    s->startX = s->x;
    s->startY = s->y;
    s->vx = i;
    s->startVx = i;
    s->startVy = s->vy;
    task->startTime = task->now;
    task->field_10 = 0;
    ++s->state;
    break;
  case 2:
    s->x = s->vx * task->frames + s->startX;
    if (task->frames >= 0x10) {
      s->x = 0xfff00000;
      s->state = s->state + 1;
    }
    break;
  case 3:
    if (task->frames >= 0x6c) {
      ++((GattaiPart*)task->owner->data[0])->field_07;
      ++s->state;
    }
    break;
  }
  s->sprite.x = s->x;
  s->sprite.y = s->y;
  SlgMoveAnime(s->sprite.handle,&s->sprite.x);
}

/* One of the burst out of a character in the first scenes (its number its direction), until out of the screen. */
void GattaiSumireBurst(SlgTask* task) {
void GattaiSumireBurstInit(SlgTask*),GattaiSumireBurstMove(SlgTask*);
switch(task->state) {
case 0:
 GattaiSumireBurstInit(task);
 ++task->state;
 break;
case 1:
 GattaiSumireBurstMove(task);
 break;
default:
 StopAnime(&((GattaiPart*)task->data[0])->sprite.handle);
 SlgEndTask(task);
 break;
}
}

/* Animation 12 out of Sumire (the first scene), 11 out of Ogami; 48 a frame along its direction (a 64th of a turn
   by its number). */
void GattaiSumireBurstInit(SlgTask* task){
int SlgCos(...),SlgSin(...);
GattaiPart* s=(GattaiPart*)::operator new(184);task->data[0]=s;memset(s,0,184);
if(!((GattaiPart*)task->owner->owner->data[0])->state){s->anime=12;s->x=0x600000;}else{s->anime=11;s->x=0xffe00000;}
s->y=0x900000;
short angle=(task->arg*8-256)&511;
s->vx=SlgCos((int)angle)*48;s->vy=SlgSin((int)angle)*48;s->z=-1095;
s->sprite.x=s->x;s->sprite.y=s->y;s->sprite.depth=s->z;
s->sprite.handle=SlgPlayAnime(g_gattaiSumireImages,s->anime,&s->sprite,4);
s->startX=s->x;s->startY=s->y;s->startVx=s->vx;s->startVy=s->vy;task->startTime=task->now;}

void GattaiSumireBurstMove(SlgTask* task)
{
  GattaiPart* s = (GattaiPart*)task->data[0];
  if (s->state != 0) return;
  s->x = s->vx * task->frames + s->startX;
  s->y = s->vy * task->frames + s->startY;
  if (s->x < -0x1800000 || 0x1800000 < s->x || s->y < -0xf00000 || 0xf00000 < s->y) {
    task->state = task->state + 1;
  }
  s->sprite.x = s->x;
  s->sprite.y = s->y;
  SlgMoveAnime(s->sprite.handle,&s->sprite.x);
}

/* A flower (or a leaf) rising in the fourth scene. */
void GattaiSumireHanaAndHa(SlgTask* task) {
void GattaiSumireHanaAndHaInit(SlgTask*),GattaiSumireHanaAndHaMove(SlgTask*);
if(g_gattaiEndParts) task->state=100;
switch(task->state) {
case 0: GattaiSumireHanaAndHaInit(task); ++task->state; break;
case 1: GattaiSumireHanaAndHaMove(task); break;
default: StopAnime(&((GattaiPart*)task->data[0])->sprite.handle); SlgEndTask(task); break;
}}

/* Animation 7 or 8, anywhere across, from the bottom. */
void GattaiSumireHanaAndHaInit(SlgTask* task) {
int SlgRand(...);
GattaiPart* s=(GattaiPart*)::operator new(0xb8);
task->data[0]=s;
memset(s,0,0xb8);
if(SlgRand()&0x10) s->anime=7; else s->anime=8;
int x=((SlgRand()>>4)%640-320)<<16;
s->x=x;s->y=0xf00000;
s->z=-1097;
s->sprite.x=x;s->sprite.y=0xf00000;
s->sprite.depth=-1097;
s->sprite.handle=SlgPlayAnime(g_gattaiSumireImages,s->anime,&s->sprite,4);
s->startX=s->x;s->startY=s->y;
s->startVx=s->vx;s->startVy=s->vy;
task->startTime=task->now;
}

/* Rises 16 pixels a frame, until above the screen. */
void GattaiSumireHanaAndHaMove(SlgTask* task)
{
  GattaiPart* s = (GattaiPart*)task->data[0];
  if (s->state != 0 || (s->y = s->startY - (task->frames << 20)) < -0xf00000) {
    ++task->state;
  }
  s->sprite.x = s->x;
  s->sprite.y = s->y;
  SlgMoveAnime(s->sprite.handle, &s->sprite.x);
}

/* A line rising in the fourth scene (one of the "HanaAndHa"). */
void GattaiSumireLine(SlgTask* task) {
void GattaiSumireLineInit(SlgTask*),GattaiSumireLineMove(SlgTask*);
if(g_gattaiEndParts) task->state=100;
switch(task->state) {
case 0: GattaiSumireLineInit(task); ++task->state; break;
case 1: GattaiSumireLineMove(task); break;
default: if(task->data[0]) RemoveSprBufVar(&((GattaiPart*)task->data[0])->shown); SlgEndTask(task); break;
}}

/* Anywhere across, from the bottom. */
void GattaiSumireLineInit(SlgTask* task) {
int SlgRand(...);
GattaiPart* s=(GattaiPart*)::operator new(184);
task->data[0]=s;
memset(s,0,184);
int x=(SlgRand()>>8)%0x280-0x140;
s->z=-1095;
s->y=0xf00000;
s->startY=0xf00000;
s->x=x<<16;
s->startX=x<<16;
task->startTime=task->now;
s->shown=SlgPutSprite(&D_0053C950,g_gattaiSumireLinePicture,(short)(s->x>>16)+0x140,(short)(s->y>>16)+0x140,4,1,s->z,0);
}

/* Rises 16 pixels a frame, until well above the screen. */
void GattaiSumireLineMove(SlgTask* task)
{
  int SetSprBufPos(...);
  GattaiPart* s = (GattaiPart*)task->data[0];
  s->y = s->startY - (task->frames << 20);
  if (s->y <= -0x1f00000) {
    task->state++;
  }
  SetSprBufPos(s->shown, (short)(s->x >> 16) + 0x140,
                (short)(s->y >> 16) + 0x140);
}

/* The flower of the last scene. */
void GattaiSumireHana(SlgTask* task) {
void GattaiSumireHanaInit(SlgTask*),GattaiSumireHanaRun(SlgTask*);
if(g_gattaiEndParts) task->state=100;
switch(task->state) {
case 0: GattaiSumireHanaInit(task); ++task->state; break;
case 1: GattaiSumireHanaRun(task); break;
default: if(task->data[0]) StopAnime(&((GattaiPart*)task->data[0])->sprite.handle); SlgEndTask(task); break;
}}

/* Animation 2 in the middle, a tenth of its size. */
void GattaiSumireHanaInit(SlgTask* task) {
int SlgScaleAnime(int,int*);
GattaiPart* s=(GattaiPart*)::operator new(0xb8);
task->data[0]=s;
memset(s,0,0xb8);
s->anime=2;
s->x=0xfff80000;s->y=0xffe60000;
s->z=-1103;
s->scaleX=0x1999;s->scaleY=0x1999;
s->sprite.x=0xfff80000;s->sprite.y=0xffe60000;
s->sprite.depth=-1103;
s->sprite.handle=SlgPlayAnime(g_gattaiSumireImages,2,&s->sprite,4);
SlgScaleAnime(s->sprite.handle,&s->scaleX);
s->startAngle=s->angle;
*(__int64*)&s->startScaleX=*(__int64*)&s->scaleX;  /* (the game copies the two at once) */
task->startTime=task->now;
}

/* Turns (16 a frame) and grows (a tenth a frame) to twice its size; then throws out a ball each frame. */
void GattaiSumireHanaRun(SlgTask* task){
void GattaiSumireTama(SlgTask*);SlgTask* SlgStartTask(...);int SlgScaleAnime(int,int*),SlgRotateAnime(int,int);
char name[256];GattaiPart* s=(GattaiPart*)task->data[0];
if(s->state){wsprintfA(name,"Gattai::Sumire:Tama%d",g_gattaiSumireTamas);SlgStartTask(task,GattaiSumireTama,name);++g_gattaiSumireTamas;}
else{s->scaleX=task->frames*0x1999+s->startScaleX;if(s->scaleX>=0x20000){s->scaleX=0x20000;s->state=1;g_gattaiSumireTamas=0;}s->scaleY=s->scaleX;}
s->angle=(task->frames*16+s->startAngle)&511;
SlgScaleAnime(s->sprite.handle,&s->scaleX);SlgRotateAnime(s->sprite.handle,s->angle);}

/* A ball out of the flower. */
void GattaiSumireTama(SlgTask* task) {
    void GattaiSumireTamaInit(SlgTask*),GattaiSumireTamaMove(SlgTask*);
    if(g_gattaiEndParts) task->state=100;
    switch(task->state) {
    case 0: GattaiSumireTamaInit(task); ++task->state; break;
    case 1: GattaiSumireTamaMove(task); break;
    default: if(task->data[0]) StopAnime(&((GattaiPart*)task->data[0])->sprite.handle); SlgEndTask(task); break;
    }}

/* Animation 7 to 10, at a random angle on the flower's edge, flying off across it (a quarter turn on). */
void GattaiSumireTamaInit(SlgTask* task){
int SlgRand(...),SlgCos(...),SlgSin(...);
GattaiPart* s=(GattaiPart*)::operator new(184);task->data[0]=s;memset(s,0,184);
s->anime=((SlgRand()>>4)&3)+7;
int angle=(SlgRand()>>4)&511;
s->x=SlgCos((short)angle)<<9;s->y=SlgSin((short)angle)<<9;
short a=(angle+128)&511;
s->vx=SlgCos(a)<<6;s->vy=SlgSin(a)<<6;s->z=-1102;
s->sprite.x=s->x;s->angle=a;s->sprite.y=s->y;s->sprite.depth=-1102;
s->sprite.handle=SlgPlayAnime(g_gattaiSumireImages,s->anime,&s->sprite,4);
s->startX=s->x;s->startY=s->y;task->startTime=task->now;}

/* Until out of the screen. */
void GattaiSumireTamaMove(SlgTask* task)
{
  GattaiPart* s = (GattaiPart*)task->data[0];
  s->x = s->vx * task->frames + s->startX;
  s->y = s->vy * task->frames + s->startY;
  if (s->x < -0x1800000 || 0x1800000 < s->x || s->y < -0x1300000 || 0x1300000 < s->y) {
    task->state = task->state + 1;
  }
  s->sprite.x = s->x;
  s->sprite.y = s->y;
  SlgMoveAnime(s->sprite.handle,&s->sprite.x);
}

/* The attack's image set 13. */
void GattaiSumireLoadImages(void)
{
  int SlgLoadUnitImages(...);
  g_gattaiSumireImages = SlgLoadUnitImages(g_gattaiActor->unitType,0xd);
}

/* The pictures: plane 4's images 0 (512 x 480, three across) and 1 (640 x 512, two down); the lines' (plane 12,
   filled). */
void GattaiSumireLoadPictures(){
int SlgLoadAttackBgTiled(...),GetSurface(...),NewSpriteFromSurface(...),SlgClearPlane(...),PaintRect(int,int,RECT,int);

RECT r;
g_gattaiSumirePicture0=0;
if(SlgLoadAttackBgTiled(g_gattaiActor,0,4,512,480,3,1)){
SetRect(&r,0,0,1536,480);
g_gattaiSumirePicture0=NewSpriteFromSurface(0,0,GetSurface(4),&r,0);
}
g_gattaiSumirePicture1=0;
if(SlgLoadAttackBgTiled(g_gattaiActor,1,4,640,512,1,2)){
SetRect(&r,0,0,640,1024);
g_gattaiSumirePicture1=NewSpriteFromSurface(0,0,GetSurface(4),&r,0);
}
SlgClearPlane(4);
SetRect(&r,0,0,2,128);
PaintRect(12,0xff00,r,0);
g_gattaiSumireLinePicture=NewSpriteFromSurface(0,0,GetSurface(12),&r,0);
}
