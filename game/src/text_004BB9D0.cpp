/* 19 functions from 0x004BB9D0 to 0x004BC4A0: one of the game's original objects (Maria and Oogami's pair attack,
   entry point GattaiMaria; its .data is its strings only). Maria's part of the pair attack, in the letterbox: in
   the snow, three pictures of Ogami slide across ("Gattai::Maria::Oogami1:%d"); a fade; Ogami and Maria
   ("...Oogami2", "...Maria2") over a picture; a fade to white. */
#include "common.h"
#include <windows.h>
#include "slgact.h"
#include "string.h"
#include <string.h>

/* The object's data, in the order the game has it. */
int g_gattaiMariaPicture1 = 0;  /* the sprites of the pictures (plane 12's images 1 and 0) */
int g_gattaiMariaPicture0 = 0;
int g_gattaiMariaSnows = 0;     /* the second snow's flakes started (one each 4 frames) */
int g_gattaiMariaImages = 0;    /* the attack's image set 13 */
int D_00AFF1D8[2] = {0}; /* (nothing refers to it by its address) */



void SlgMoveAnime(int,int*);

/* The partner's task (GattaiAttack's "Gattai::EachCharacter"). */
void GattaiMaria(SlgTask* task){void GattaiMariaOpen(SlgTask*),GattaiMariaRun(SlgTask*);int func_0046BC10(...);SlgTask* SlgStartTask(...);int SlgSaveAndShowPlane(...),SlgPickAttackVoice(...),SlgPlayAttackVoice(...);void SlgReleaseImages(int*);int FreeSpriteVar(...);void SlgEndTask(SlgTask*);int SlgRestorePlanes(...);char state=task->state;switch(state){case 0:func_0046BC10();g_gattaiEndParts=0;++task->state;return;case 1:SlgStartTask(task,GattaiWindow,"Gattai::Maira::Window");SlgSaveAndShowPlane(4,2);GattaiMariaOpen(task);if(!g_gattaiMariaImages)task->state=100;++task->state;return;case 2:SlgPickAttackVoice(g_gattaiActor);SlgPlayAttackVoice();++task->state;case 3:++task->state;return;case 4:GattaiMariaRun(task);return;case 5:g_gattaiEndParts=1;state=task->state;case 6:task->state=state+1;return;default:SlgReleaseImages(&g_gattaiMariaImages);FreeSpriteVar(&g_gattaiMariaPicture0);FreeSpriteVar(&g_gattaiMariaPicture1);SlgEndTask(task);g_gattaiWindowClose=1;g_gattaiDone=1;SlgRestorePlanes();return;}}

void GattaiMariaOpen(SlgTask* task)
{
  void GattaiMariaLoadImages();
  void GattaiMariaLoadPictures();
  GattaiPart* data = (GattaiPart*)::operator new(0xb8);
  task->data[0] = data;
  memset(data, 0, sizeof(GattaiPart));
  GattaiMariaLoadImages();
  GattaiMariaLoadPictures();
  return;
}

/* The scenes, by the data's state. */
void GattaiMariaRun(SlgTask* task) {
void GattaiMariaScene2(SlgTask*);
void GattaiMariaScene1(SlgTask*);
GattaiPart* p=(GattaiPart*)task->data[0];
if(p->lastState!=p->state) p->phase=0;
p->lastState=p->state;
switch(p->state) {
case 0: GattaiMariaScene1(task); break;
case 1: GattaiMariaScene2(task); break;
default: ++task->state; break;
}}

/* The first scene: three pictures of Ogami slide across, in two snows; after 210 frames, a fade out. */
void GattaiMariaScene1(SlgTask* task){
int SlgStartTasks(...);void GattaiMariaOogami1(SlgTask*);SlgTask* SlgStartTask(...);void GattaiMariaSnow(SlgTask*);int SlgFadeFromBlack(...),SlgIsFadeDone(...),SlgFadeToBlack(...);

char name[256];GattaiPart* q=(GattaiPart*)task->data[0];
switch(q->phase){
case 0:{
task->field_10=0;SlgStartTasks(task,GattaiMariaOogami1,3,"Gattai::Maria::Oogami1:");g_gattaiMariaSnows=0;
for(int i=0;i<30;++i){wsprintfA(name,"Gattai::Maria:Snow%d",i);SlgTask* c=SlgStartTask(task,GattaiMariaSnow,name);if(c)c->arg=1;}
SlgFadeFromBlack(64);task->startTime=task->now;++q->phase;break;
}
case 1:++task->field_10;
case 3:if(SlgIsFadeDone())++q->phase;break;
case 2:if(task->frames>=210){++q->phase;SlgFadeToBlack(32);}break;
case 4:q->state=1;break;
}
if(task->frames/4>g_gattaiMariaSnows){
wsprintfA(name,"Gattai::Maria:Snow2:%d",g_gattaiMariaSnows);g_gattaiMariaSnows=task->frames/4;SlgStartTask(task,GattaiMariaSnow,name);
}
}

/* The second scene: picture 0 over the screen, Ogami and Maria; after 150 frames, a fade to white. */
void GattaiMariaScene2(SlgTask* task) {
int SlgPutSprite(...),SlgFadeFromBlack(...);SlgTask* SlgStartTask(...);void GattaiMariaOogami2(SlgTask*),GattaiMariaMaria2(SlgTask*);int SlgIsFadeDone(...),SlgFadeToWhite(...),RemoveSprBufVar(...);
extern char D_0053C950;
GattaiPart* s=(GattaiPart*)task->data[0];
switch(s->phase){
case 0:
s->shown=SlgPutSprite(&D_0053C950,g_gattaiMariaPicture0,0,0,4,0,-1090,0);
SlgFadeFromBlack(16);SlgStartTask(task,GattaiMariaOogami2,"Gattai::Maria:Oogami2");SlgStartTask(task,GattaiMariaMaria2,"Gattai::Maria:Maria2");
task->field_10=0;++s->phase;task->startTime=task->now;return;
case 1:++task->field_10;
case 3:if(SlgIsFadeDone())++s->phase;break;
case 2:if(task->frames>=150){++s->phase;SlgFadeToWhite(32);}break;
case 4:RemoveSprBufVar(&s->shown);++task->state;break;
}}

void StopAnime(int*);
void SlgEndTask(SlgTask*);
void GattaiMariaOogami1Move(SlgTask*);
void GattaiMariaOogami1Init(SlgTask*);
/* One of the three pictures of Ogami (its number the task's): until the scene changes. */
void GattaiMariaOogami1(SlgTask* task) {
if(((GattaiPart*)task->owner->data[0])->state) task->state=100;
switch(task->state) {
case 0: GattaiMariaOogami1Init(task); ++task->state; break;
case 1: GattaiMariaOogami1Move(task); break;
default: if(task->data[0]) StopAnime(&((GattaiPart*)task->data[0])->sprite.handle); SlgEndTask(task); break;
}}



int SlgPlayAnime(int,int,SlgAnime*,int);
void GattaiMariaOogami2Move(SlgTask*),GattaiMariaOogami2Init(SlgTask*);

extern char D_0053C950;
void GattaiMariaMaria2Move(SlgTask*), GattaiMariaMaria2Init(SlgTask*);
int RemoveSprBufVar(...), SlgPutSprite(...);

void GattaiMariaSnowMove(SlgTask*);
void GattaiMariaSnowInit(SlgTask*);
/* Its place and motion, by its number: animations 0, 1 and 3. */
void GattaiMariaOogami1Init(SlgTask* task){GattaiPart* s=(GattaiPart*)::operator new(184);task->data[0]=s;memset(s,0,184);switch(task->arg){case 0:s->anime=0;s->x=0xfec00000;s->y=0xff500000;s->vx=0;s->vy=0x4444;s->z=-1098;break;case 1:s->anime=1;s->x=0xfff00000;s->y=0xffd00000;s->vx=0x4000;s->z=-1097;break;default:s->anime=3;s->x=0xfec00000;s->y=0xff600000;s->vx=0xffffaaab;s->vy=0;s->z=-1096;break;}s->sprite.x=s->x;s->sprite.y=s->y;s->sprite.depth=s->z;s->sprite.handle=SlgPlayAnime(g_gattaiMariaImages,s->anime,&s->sprite,4);s->startX=s->x;s->startY=s->y;task->startTime=task->now;}

/* Moves at its speed for 240 frames. */
void GattaiMariaOogami1Move(SlgTask* task)
{
  GattaiPart* s = (GattaiPart*)task->data[0];
  if (s->state == 0) {
    s->x =
         s->vx * task->frames + s->startX;
    s->y =
         s->vy * task->frames + s->startY;
    if (task->frames >= 0xf0) {
      s->state = 1;
    }
  }
  s->sprite.x = s->x;
  s->sprite.y = s->y;
  SlgMoveAnime(s->sprite.handle,&s->sprite.x);
  return;
}

/* Ogami in the second scene (animation 2). */
void GattaiMariaOogami2(SlgTask* task) {
if(g_gattaiEndParts) task->state=100;
switch(task->state) {
case 0: GattaiMariaOogami2Init(task); ++task->state; break;
case 1: GattaiMariaOogami2Move(task); break;
default: if(task->data[0]) StopAnime(&((GattaiPart*)task->data[0])->sprite.handle); SlgEndTask(task); break;
}}

void GattaiMariaOogami2Init(SlgTask* task) {
GattaiPart* q=(GattaiPart*)::operator new(0xb8);
task->data[0]=q;
memset(q,0,0xb8);
q->anime=2;
q->x=0xff300000;q->y=0xff400000;
q->z=-1098;
q->vx=-8738;q->vy=-17476;
q->sprite.x=0xff300000;q->sprite.y=0xff400000;
q->sprite.depth=-1098;
q->sprite.handle=SlgPlayAnime(g_gattaiMariaImages,2,&q->sprite,4);
q->startX=q->x;
q->startY=q->y;
task->startTime=task->now;
}

void GattaiMariaOogami2Move(SlgTask* task)
{
  GattaiPart* s = (GattaiPart*)task->data[0];
  if (s->state == 0) {
    s->x =
         s->vx * task->frames + s->startX;
    s->y =
         s->vy * task->frames + s->startY;
    if (task->frames >= 0xf0) {
      s->state = 1;
    }
  }
  s->sprite.x = s->x;
  s->sprite.y = s->y;
  SlgMoveAnime(s->sprite.handle,&s->sprite.x);
  return;
}

/* Maria in the second scene: picture 1. */
void GattaiMariaMaria2(SlgTask* task) {
if(g_gattaiEndParts) task->state=100;
switch(task->state) {
case 0: GattaiMariaMaria2Init(task); ++task->state; break;
case 1: GattaiMariaMaria2Move(task); break;
default: if(task->data[0]) RemoveSprBufVar(&((GattaiPart*)task->data[0])->shown); SlgEndTask(task); break;
}}

void GattaiMariaMaria2Init(SlgTask* task) {
GattaiPart* s=(GattaiPart*)::operator new(184);
task->data[0]=s;
memset(s,0,184);
s->x=0xff900000;
s->y=0xff380000;
s->vx=0x2222;
s->vy=0x4444;
s->sprite.x=s->x;
s->sprite.y=s->y;
s->sprite.depth=s->z;
s->shown=SlgPutSprite(&D_0053C950,g_gattaiMariaPicture1,0xd0,0x28,4,1,0xfffffbb5,0);
s->startX=s->x;
s->startY=s->y;
task->startTime=task->now;
}

void GattaiMariaMaria2Move(SlgTask* task)
{
  int SetSprBufPos(...);
  GattaiPart* s = (GattaiPart*)task->data[0];
  if (s->state == 0) {
    s->x =
         s->vx * task->frames + s->startX;
    s->y =
         s->vy * task->frames + s->startY;
    if (task->frames >= 0xf0) {
      s->state = 1;
    }
  }
  SetSprBufPos(s->shown,
       (short)(s->x >> 16) + 0x140,
       (short)(s->y >> 16) + 0xf0);
}

/* A snowflake (the first snow's are numbered 1, start anywhere up; the second's from the top), until the scene
   changes. */
void GattaiMariaSnow(SlgTask* task) {
if(((GattaiPart*)task->owner->data[0])->state) task->state=100;
switch(task->state) {
case 0: GattaiMariaSnowInit(task); ++task->state; break;
case 1: GattaiMariaSnowMove(task); break;
default: if(task->data[0]) StopAnime(&((GattaiPart*)task->data[0])->sprite.handle); SlgEndTask(task); break;
}}

/* Anywhere across, one of three sizes (animations 6, 5, 4: falling faster the bigger), swaying from a random
   angle. */
void GattaiMariaSnowInit(SlgTask* task){
int SlgRand(...);
GattaiPart* s=(GattaiPart*)::operator new(184);task->data[0]=s;memset(s,0,184);
s->startAngle=s->angle=(SlgRand()>>8)&511;
s->x=s->vx=(((SlgRand()>>8)%640)-320)<<16;
if(!task->arg)s->y=0xfef00000;
else s->y=(((SlgRand()>>8)%20)-11)<<20;
switch((SlgRand()>>8)%3){
case 0:s->anime=6;s->vy=0x40000;s->z=-1099;break;
case 1:s->anime=5;s->vy=0x2cccc;s->z=-1098;break;
case 2:s->anime=4;s->vy=0x26666;s->z=-1097;break;
}
s->sprite.x=s->x;s->sprite.y=s->y;s->sprite.depth=s->z;
s->sprite.handle=SlgPlayAnime(g_gattaiMariaImages,s->anime,&s->sprite,4);
s->startX=s->x;s->startY=s->y;task->startTime=task->now;
}

/* Falls, swaying 32 pixels each way (SlgSin: a sine), until below the screen. */
void GattaiMariaSnowMove(SlgTask* task)
{
  int SlgSin(int);
  GattaiPart* s = (GattaiPart*)task->data[0];
  if (s->state == 0) {
    s->x =
         SlgSin(s->angle) * 0x20 + s->vx;
    s->y =
         s->vy * task->frames + s->startY;
    s->angle =
         (s->startAngle + task->frames * 4) & 0x1ff;
    if (s->y >= 0xf00000) {
      ++task->state;
    }
  }
  s->sprite.x = s->x;
  s->sprite.y = s->y;
  SlgMoveAnime(s->sprite.handle,&s->sprite.x);
}

/* The attack's image set 13. */
void GattaiMariaLoadImages(void)
{
  
  int SlgLoadUnitImages(...);
  
  g_gattaiMariaImages = SlgLoadUnitImages(g_gattaiActor->unitType,0xd);
  return;
}

/* The pictures, plane 12's images 0 and 1 (half transparent). */
void GattaiMariaLoadPictures(void)
{
  int SlgLoadAttackBgRect(...);
  int GetSurface(...);
  int NewSpriteFromSurface(...);
  int SetSpriteAlpha(...);
  int func_0046BC10(...);
  int func_0046BC00(...);
  
  char rect[16];
  g_gattaiMariaPicture0 = 0;
  if (SlgLoadAttackBgRect(g_gattaiActor, 0, 0xc, rect)) {
    g_gattaiMariaPicture0 = NewSpriteFromSurface(0, 0, GetSurface(0xc), rect, 0);
  }
  g_gattaiMariaPicture1 = 0;
  if (SlgLoadAttackBgRect(g_gattaiActor, 1, 0xc, rect)) {
    g_gattaiMariaPicture1 = NewSpriteFromSurface(0, 0, GetSurface(0xc), rect, 0);
    SetSpriteAlpha(g_gattaiMariaPicture1, 0x80);
  }
  func_0046BC10();
  func_0046BC00();
}
