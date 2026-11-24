/* 28 functions from 0x004BA840 to 0x004BB9D0: one of the game's original objects (Iris and Oogami's pair attack,
   entry point GattaiIris; its .data is its strings only). Iris's part of the pair attack, in the letterbox: two
   cards, Iris's and Ogami's ("Gattai::Irisu::Card:..."), slide across in turn, spinning and shedding sparks, then
   fly together; a picture fades in; a ring ("...Wakka") and things flying out of it ("...MonoGen"); a fade to
   white. */
#include "common.h"
#include <windows.h>
#include <string.h>
#include "slgact.h"
#include "string.h"

/* The object's data, in the order the game has it. */
int g_gattaiIrisPicture1 = 0;   /* the sprites of the pictures (plane 12's images 1 and 0) */
int g_gattaiIrisPicture0 = 0;
SlgTask* g_gattaiIrisOgamiCard = 0;
int g_gattaiIrisAlpha = 0;      /* picture 0's, fading in (0-256) */
int g_gattaiIrisSparks = 0;     /* the sparks started (one each 4 frames) while a card slides, */
SlgTask* g_gattaiIrisCard = 0;  /* Iris's card */
int g_gattaiIrisImages = 0;     /* the attack's image set 13 */
int g_gattaiIrisSparks2 = 0;    /* and while they fly */
int D_00AFF1C0[2] = {0}; /* (nothing refers to it by its address) */


extern char D_0053C950;
int SlgRand(...),SlgPutSprite(...);
void StopAnime(int*);void SlgEndTask(SlgTask*);int SlgPlayAnime(int,int,SlgAnime*,int);int RemoveSprBufVar(...);

/* The partner's task (GattaiAttack's "Gattai::EachCharacter"). */
void GattaiIris(SlgTask* task){void GattaiIrisOpen(SlgTask*),GattaiIrisRun(SlgTask*);SlgTask* SlgStartTask(...);int SlgSaveAndShowPlane(...),SlgPickAttackVoice(...),SlgPlayAttackVoice(...);void SlgReleaseImages(int*);int FreeSpriteVar(...),SlgRestorePlanes(...);char state=task->state;switch(state){case 0:g_gattaiEndParts=0;++task->state;return;case 1:SlgStartTask(task,GattaiWindow,"Gattai::Irisu::Window");SlgSaveAndShowPlane(4,2);GattaiIrisOpen(task);if(!g_gattaiIrisImages)task->state=100;++task->state;return;case 2:SlgPickAttackVoice(g_gattaiActor);SlgPlayAttackVoice();++task->state;case 3:++task->state;return;case 4:GattaiIrisRun(task);return;case 5:g_gattaiEndParts=1;state=task->state;case 6:task->state=state+1;return;default:SlgReleaseImages(&g_gattaiIrisImages);FreeSpriteVar(&g_gattaiIrisPicture0);FreeSpriteVar(&g_gattaiIrisPicture1);SlgEndTask(task);g_gattaiWindowClose=1;g_gattaiDone=1;SlgRestorePlanes();return;}}

/* The data, the images and pictures, the two cards (Iris's numbered 0, Ogami's 1). */
void GattaiIrisOpen(SlgTask* task)
{
  void GattaiIrisLoadImages();
  void GattaiIrisLoadPictures();
  
  SlgTask* SlgStartTask(...);
  void GattaiIrisCard(SlgTask*);
  
  
  
  GattaiPart* data = (GattaiPart*)::operator new(0xb8);
  task->data[0] = data;
  memset(data, 0, sizeof(GattaiPart));
  GattaiIrisLoadImages();
  GattaiIrisLoadPictures();
  g_gattaiIrisCard = SlgStartTask(task,&GattaiIrisCard,"Gattai::Irisu::Card:Irisu");
  g_gattaiIrisOgamiCard = SlgStartTask(task,&GattaiIrisCard,"Gattai::Irisu::Card:Oogami");
  g_gattaiIrisOgamiCard->arg = 1;
  return;
}

/* The scenes, by the data's state (field_07: the cards' motions over). */
void GattaiIrisRun(SlgTask* task)
{
  void GattaiIrisScene0(SlgTask*);
  void GattaiIrisScene1(SlgTask*);
  void GattaiIrisScene2(SlgTask*);
  void GattaiIrisScene3(SlgTask*);
  void GattaiIrisScene4(SlgTask*);
  GattaiPart* data = (GattaiPart*)task->data[0];
  unsigned char state = data->state;
  if (data->lastState != state) {
    data->phase = 0;
  }
  data->lastState = state;
  switch (data->state) {
  case 0:
    GattaiIrisScene0(task);
    return;
  case 1:
    GattaiIrisScene1(task);
    return;
  case 2:
    GattaiIrisScene2(task);
    return;
  case 3:
    GattaiIrisScene3(task);
    return;
  case 4:
    GattaiIrisScene4(task);
    return;
  default:
    task->state = task->state + 1;
    return;
  }
}

/* Iris's card slides across. */
void GattaiIrisScene0(SlgTask* task) {

GattaiPart* q=(GattaiPart*)task->data[0];
switch(q->phase){case 0: ((GattaiPart*)g_gattaiIrisCard->data[0])->state=1; q->field_07=0; ++q->phase;break;case 1:if(q->field_07)++q->phase;break;case 2:q->state=1;break;}
}

/* Ogami's. */
void GattaiIrisScene1(SlgTask* task) {

GattaiPart* q=(GattaiPart*)task->data[0];
switch(q->phase){case 0: ((GattaiPart*)g_gattaiIrisOgamiCard->data[0])->state=1; q->field_07=0; ++q->phase;break;case 1:if(q->field_07)++q->phase;break;case 2:q->state=2;break;}
}

/* Both fly to their places. */
void GattaiIrisScene2(SlgTask* task) {


GattaiPart* q=(GattaiPart*)task->data[0];
switch(q->phase){case 0: ((GattaiPart*)g_gattaiIrisCard->data[0])->state=2; ((GattaiPart*)g_gattaiIrisOgamiCard->data[0])->state=2; q->field_07=0; ++q->phase;break;case 1:if(q->field_07>=2)++q->phase;break;case 2:q->state=3;break;}
}

/* Picture 0 fades in (2 a frame); then the cards end and picture 1 stays. */
void GattaiIrisScene3(SlgTask* task){int SetSpriteAlpha(...),SetRedraw(...);GattaiPart* s=(GattaiPart*)task->data[0];switch(s->phase){case 0:s->shown=SlgPutSprite(&D_0053C950,g_gattaiIrisPicture0,0,0,4,1,-1100,0);task->startTime=task->now;++s->phase;g_gattaiIrisAlpha=0;break;case 1:{if(g_gattaiIrisAlpha<task->frames*2){int n=g_gattaiIrisAlpha=task->frames*2;if(n>256){++s->phase;g_gattaiIrisCard->state=100;g_gattaiIrisOgamiCard->state=100;g_gattaiIrisAlpha=256;RemoveSprBufVar(&s->shown);s->shown=SlgPutSprite(&D_0053C950,g_gattaiIrisPicture1,0,0,4,1,-1100,0);}else{SetSpriteAlpha(g_gattaiIrisPicture0,n);SetRedraw(4,1);}}break;}case 2:s->state=4;}}

/* The ring; when it has grown, the things flying out; after 90 frames, a fade to white. */
void GattaiIrisScene4(SlgTask* task){SlgTask* SlgStartTask(...);void GattaiIrisWakka(SlgTask*),GattaiIrisMonoGen(SlgTask*);int SlgFadeToWhite(...),SlgIsFadeDone(...);GattaiPart* s=(GattaiPart*)task->data[0];switch(s->phase){case 0:SlgStartTask(task,GattaiIrisWakka,"Gattai::Irisu:Wakka");s->field_07=0;++s->phase;return;case 1:if(s->field_07){SlgStartTask(task,GattaiIrisMonoGen,"Gattai::Irisu:MonoGen");++s->phase;task->startTime=task->now;}return;case 2:if(task->frames>=90){SlgFadeToWhite(64);++s->phase;}return;case 3:if(SlgIsFadeDone()){RemoveSprBufVar(&s->shown);++s->phase;}return;case 4:s->state=5;}}

/* A card (its number: 0 Iris's, 1 Ogami's), moved by its state: 1 sliding, 2 flying. */
void GattaiIrisCard(SlgTask* task) {
void GattaiIrisCardInit(SlgTask*),GattaiIrisCardRun(SlgTask*);
switch(task->state) {
case 0:
 GattaiIrisCardInit(task);
 ++task->state;
 break;
case 1:
 GattaiIrisCardRun(task);
 break;
default:
 if(task->data[0]) StopAnime(&((GattaiPart*)task->data[0])->sprite.handle);
 SlgEndTask(task);
 break;
}
}

/* Iris's from the right (animation 1), Ogami's from the left (0), out of the screen. */
void GattaiIrisCardInit(SlgTask* task){GattaiPart* s=(GattaiPart*)::operator new(184);task->data[0]=s;memset(s,0,184);if(task->arg==0){s->anime=1;s->x=0x2400000;s->y=0;s->vx=0xfff851ec;s->vy=0;s->z=-1097;}else{s->anime=0;s->x=0xfdc00000;s->y=0;s->vx=0x7ae14;s->vy=0;s->z=-1098;}s->sprite.x=s->x;s->sprite.y=s->y;s->sprite.depth=s->z;s->sprite.handle=SlgPlayAnime(g_gattaiIrisImages,s->anime,&s->sprite,4);s->startX=s->x;s->startY=s->y;s->startAngle=s->angle;task->startTime=task->now;}

void GattaiIrisCardRun(SlgTask* task)
{
  void GattaiIrisCardSlide(SlgTask*);
  void GattaiIrisCardFly(SlgTask*);
  void SlgMoveAnime(int,int*);
  void SlgTurnAnime(int,int,int,int);
  GattaiPart* q = (GattaiPart*)task->data[0];
  if (q->lastState != q->state) {
    q->phase = 0;
  }
  q->lastState = q->state;
  switch (q->state) {
  case 1:
    GattaiIrisCardSlide(task);
    break;
  case 2:
    GattaiIrisCardFly(task);
    break;
  }
  int lo = *(volatile int *)&q->x;
  int hi = q->y;
  int *dst = &q->sprite.x;
  q->sprite.y = hi;
  *dst = lo;
  SlgMoveAnime(q->sprite.handle, dst);
  SlgTurnAnime(q->sprite.handle, q->angle, 0x100, 0x400);   /* (turned by its angle) */
}


/* Slides across for 150 frames, a spark every 4 frames; then the scene goes on. It turns all the while (16 a
   frame, Ogami's the other way). */
void GattaiIrisCardSlide(SlgTask* task){
SlgTask* SlgStartTask(...);void GattaiIrisSpark2(SlgTask*),GattaiIrisSpark(SlgTask*);

char name[256];GattaiPart* q=(GattaiPart*)task->data[0];
switch(q->phase){
case 0:g_gattaiIrisSparks=0;++q->phase;task->startTime=task->now;break;
case 1:
q->x=q->vx*task->frames+q->startX;
if(task->frames>=150){
task->field_10=0;++((GattaiPart*)task->owner->data[0])->field_07;q->state=0;
}else if(task->frames/4>g_gattaiIrisSparks){
wsprintfA(name,"Gattai:Irisu:Effect:%d:%d",(int)task->arg,g_gattaiIrisSparks);
g_gattaiIrisSparks=task->frames/4;
if(SlgRand()&0x10000)SlgStartTask(task,GattaiIrisSpark2,name);
else SlgStartTask(task,GattaiIrisSpark,name);
}break;
}
if(task->arg==0)q->angle=(task->frames*16+q->startAngle)&511;
else q->angle=(q->startAngle-task->frames*16)&511;
}

/* Flies from a corner for 120 frames, sparking, to its place by the other; then ends its turn. */
void GattaiIrisCardFly(SlgTask* task){
SlgTask* SlgStartTask(...);void GattaiIrisSpark2(SlgTask*),GattaiIrisSpark(SlgTask*);

char name[256];GattaiPart* q=(GattaiPart*)task->data[0];int old=q->angle;
if(task->arg==0)q->angle=(task->frames*16+q->startAngle)&511;
else q->angle=(q->startAngle-task->frames*16)&511;
switch(q->phase){
case 0:
if(!task->arg){q->x=0xfde80000;q->y=0xfe250000;q->vx=0x55555;}
else{q->x=0x2120000;q->y=0xfddb0000;q->vx=0xfffaaaab;}
q->vy=0x40000;++q->phase;task->startTime=task->now;
q->startAngle=q->angle;q->startX=q->x;q->startY=q->y;g_gattaiIrisSparks2=0;break;
case 1:
q->x=q->vx*task->frames+q->startX;
q->y=q->vy*task->frames+q->startY;
if(task->frames>=120){
if(!task->arg){q->x=0x680000;q->y=0x50000;++q->phase;}
else{q->x=0xff920000;q->y=0xffbb0000;++q->phase;}
}else if(task->frames/4>g_gattaiIrisSparks2){
wsprintfA(name,"Gattai:Irisu:Effect2:%d:%d",(int)task->arg,g_gattaiIrisSparks2);g_gattaiIrisSparks2=task->frames/4;
if(SlgRand()&0x10000)SlgStartTask(task,GattaiIrisSpark2,name);else SlgStartTask(task,GattaiIrisSpark,name);
}break;
case 2:if(old>q->angle){++((GattaiPart*)task->owner->data[0])->field_07;q->angle=0;q->state=0;}break;
}
}

/* A spark (animation 11) up to 80 pixels above or below its card, drifting back at a quarter of its speed and
   shrinking. */
void GattaiIrisSpark(SlgTask* task) {
void GattaiIrisSparkInit(SlgTask*),GattaiIrisSparkMove(SlgTask*);
switch(task->state) {
case 0:
 GattaiIrisSparkInit(task);
 ++task->state;
 break;
case 1:
 GattaiIrisSparkMove(task);
 break;
default:
 if(task->data[0]) StopAnime(&((GattaiPart*)task->data[0])->sprite.handle);
 SlgEndTask(task);
 break;
}
}

void GattaiIrisSparkInit(SlgTask* task) {

GattaiPart* s=(GattaiPart*)::operator new(184);
task->data[0]=s; memset(s,0,184);
s->anime=11;s->scaleY=0x10000;s->scaleX=0x10000;
s->x=((GattaiPart*)task->owner->data[0])->x;
s->y=(((SlgRand()>>8)%160-80)<<16)+((GattaiPart*)task->owner->data[0])->y;
s->vx=-((GattaiPart*)task->owner->data[0])->vx>>2;
s->vy=-((GattaiPart*)task->owner->data[0])->vy>>2;
s->z=-1098;
s->sprite.x=s->x;s->sprite.y=s->y;s->sprite.depth=s->z;
s->sprite.handle=SlgPlayAnime(g_gattaiIrisImages,s->anime,&s->sprite,4);
s->startX=s->x; s->startY=s->y; *(__int64*)&s->startScaleX=*(__int64*)&s->scaleX;  /* (both at once, as the game's) */
task->startTime=task->now;
}

void SlgMoveAnime(int,int*);
void SlgScaleAnime(int,int*);
void GattaiIrisSparkMove(SlgTask *task)
{
  GattaiPart* s = (GattaiPart*)task->data[0];
  s->x = s->vx * task->frames + s->startX;
  s->y = s->vy * task->frames + s->startY;
  s->scaleX = s->startScaleX - task->frames * 1310;
  s->scaleY = s->startScaleY - task->frames * 1310;
  if (s->scaleX <= 0) {
    task->state++;
    return;
  }
  s->sprite.x = s->x;
  s->sprite.y = s->y;
  SlgMoveAnime(s->sprite.handle, &s->sprite.x);
  SlgScaleAnime(s->sprite.handle, &s->scaleX);
}

/* The other spark (animation 12, in place, until its animation ends). */
void GattaiIrisSpark2(SlgTask* task) {
void GattaiIrisSpark2Init(SlgTask*),GattaiIrisSpark2Move(SlgTask*);
switch(task->state) {
case 0:
 GattaiIrisSpark2Init(task);
 ++task->state;
 break;
case 1:
 GattaiIrisSpark2Move(task);
 break;
default:
 if(task->data[0]) StopAnime(&((GattaiPart*)task->data[0])->sprite.handle);
 SlgEndTask(task);
 break;
}
}

void GattaiIrisSpark2Init(SlgTask* task){

GattaiPart* s=(GattaiPart*)::operator new(184);task->data[0]=s;memset(s,0,184);
s->anime=12;
s->x=((GattaiPart*)task->owner->data[0])->x;
s->y=(((SlgRand()>>8)%160)-80)*0x10000+((GattaiPart*)task->owner->data[0])->y;
s->vx=0;s->vy=0;
s->z=-1098;s->sprite.depth=-1098;
s->sprite.flags=1;
unsigned int anime=s->anime;
s->sprite.x=s->x;s->sprite.y=s->y;
unsigned int images=g_gattaiIrisImages;
s->sprite.handle=SlgPlayAnime(images,anime,&s->sprite,4);
}

void GattaiIrisSpark2Move(SlgTask* task)
{
  int IsAnimeFinished(int);
  GattaiPart* s = (GattaiPart*)task->data[0];
  int over = IsAnimeFinished(s->sprite.handle);
  if (over != 0) {
    task->state = task->state + '\x01';
  }
}

void GattaiIrisWakkaInit(SlgTask* task);
void GattaiIrisWakkaMove(SlgTask* task);
/* The ring (animation 2): grows from nothing to 1.5, turning; then the scene goes on. */
void GattaiIrisWakka(SlgTask* task) {


if(g_gattaiEndParts) task->state=100;
switch(task->state) {
case 0: GattaiIrisWakkaInit(task); ++task->state; break;
case 1: GattaiIrisWakkaMove(task); break;
default: if(task->data[0]) StopAnime(&((GattaiPart*)task->data[0])->sprite.handle); SlgEndTask(task); break;
}}

void GattaiIrisWakkaInit(SlgTask* task) {
void SlgScaleAnime(int,int*);

GattaiPart* s=(GattaiPart*)::operator new(184);task->data[0]=s;memset(s,0,184);
s->vx=0;s->vy=0;s->angle=0;s->scaleY=0;s->scaleX=0;
s->anime=2;
s->x=0xfff60000;s->y=0xffae0000;
s->z=-1101;s->sprite.depth=-1101;
s->sprite.x=0xfff60000;s->sprite.y=0xffae0000;
s->sprite.handle=SlgPlayAnime(g_gattaiIrisImages,2,&s->sprite,4);
SlgScaleAnime(s->sprite.handle,&s->scaleX);
s->startAngle=s->angle;*(__int64*)&s->startScaleX=*(__int64*)&s->scaleX;task->startTime=task->now;
}

void GattaiIrisWakkaMove(SlgTask* task){void SlgMoveAnime(int,int*),SlgScaleAnime(int,int*),SlgRotateAnime(int,int);GattaiPart* s=(GattaiPart*)task->data[0];s->angle=(task->frames*16+s->startAngle)&511;if(s->state==0){s->scaleX=task->frames*0xccc+s->startScaleX;s->scaleY=task->frames*0xccc+s->startScaleY;if(s->scaleX>=0x18000){++((GattaiPart*)task->owner->data[0])->field_07;++s->state;}}s->sprite.x=s->x;s->sprite.y=s->y;SlgMoveAnime(s->sprite.handle,&s->sprite.x);SlgScaleAnime(s->sprite.handle,&s->scaleX);SlgRotateAnime(s->sprite.handle,s->angle);}

/* Every 4 frames a thing ("...MonoGen %d") out of the ring, until the pair's part ends. */
void GattaiIrisMonoGen(SlgTask* task)
{
 SlgTask* SlgStartTask(...);
 
 
 void GattaiIrisMono();
 char name[256];
 int count;
 if (g_gattaiEndParts != 0) {
   SlgEndTask(task);
   return;
 }
 if (task->frames/4 > task->field_10) {
   wsprintfA(name,"%s %d",task->name,task->field_10);
   SlgStartTask(task,(char*)GattaiIrisMono,name);
   count=task->frames; task->field_10 = count/4;
 }
}

void GattaiIrisMonoInit(SlgTask*),GattaiIrisMonoMove(SlgTask*);
/* A thing (animations 3-10 at random; the last four twice as fast): flies out of the ring at a random angle,
   growing and turning, until off the screen. */
void GattaiIrisMono(SlgTask* task) {


if(g_gattaiEndParts) task->state=100;
switch(task->state) {
case 0: GattaiIrisMonoInit(task); ++task->state; break;
case 1: GattaiIrisMonoMove(task); break;
default: if(task->data[0]) StopAnime(&((GattaiPart*)task->data[0])->sprite.handle); SlgEndTask(task); break;
}}

void GattaiIrisMonoInit(SlgTask* task){
int SlgCos(int),SlgSin(int);void SlgScaleAnime(int,int*);

GattaiPart* s=(GattaiPart*)::operator new(184);task->data[0]=s;memset(s,0,184);
s->anime=((SlgRand()>>8)&7)+3;
s->x=0xfff60000;s->y=0xffae0000;
short angle=(SlgRand()>>8)&511;
s->vx=SlgCos((int)angle)<<5;s->vy=SlgSin((int)angle)<<5;
if(s->anime>=7){s->vx<<=1;s->vy<<=1;}
s->angle=0;s->scaleY=0;s->scaleX=0;
s->z=-1102;s->sprite.x=s->x;s->sprite.y=s->y;s->sprite.depth=s->z;
s->sprite.handle=SlgPlayAnime(g_gattaiIrisImages,s->anime,&s->sprite,4);
SlgScaleAnime(s->sprite.handle,&s->scaleX);
s->startX=s->x;s->startY=s->y;*(__int64*)&s->startScaleX=*(__int64*)&s->scaleX;s->startAngle=s->angle;task->startTime=task->now;
}

void GattaiIrisMonoMove(SlgTask* task){void SlgMoveAnime(int,int*),SlgScaleAnime(int,int*),SlgRotateAnime(int,int);GattaiPart* s=(GattaiPart*)task->data[0];s->angle=(s->angle+task->frames*8)&511;s->scaleX=task->frames*0x1999+s->startScaleX;s->scaleY=task->frames*0x1999+s->startScaleY;s->x=s->vx*task->frames+s->startX;s->y=s->vy*task->frames+s->startY;if(s->x<-0x1c00000||s->x>0x1c00000||s->y<-0x1700000||s->y>0x1700000)++task->state;s->sprite.x=s->x;s->sprite.y=s->y;SlgMoveAnime(s->sprite.handle,&s->sprite.x);SlgScaleAnime(s->sprite.handle,&s->scaleX);SlgRotateAnime(s->sprite.handle,s->angle);}

/* The attack's image set 13. */
void GattaiIrisLoadImages(void)
{
  
  int SlgLoadUnitImages(...);
  
  g_gattaiIrisImages = SlgLoadUnitImages(g_gattaiActor->unitType,0xd);
  return;
}

/* The pictures, plane 12's images 0 (transparent at first) and 1. */
void GattaiIrisLoadPictures(void){
int SlgLoadAttackBgRect(...),GetSurface(...),NewSpriteFromSurface(...),SetSpriteAlpha(...);

char rect[16];
g_gattaiIrisPicture0=0;
if(SlgLoadAttackBgRect(g_gattaiActor,0,0xc,rect)){
g_gattaiIrisPicture0=NewSpriteFromSurface(0,0,GetSurface(0xc),rect,0);
SetSpriteAlpha(g_gattaiIrisPicture0,0);
}
g_gattaiIrisPicture1=0;
if(SlgLoadAttackBgRect(g_gattaiActor,1,0xc,rect)){
g_gattaiIrisPicture1=NewSpriteFromSurface(0,0,GetSurface(0xc),rect,0);
}
}
