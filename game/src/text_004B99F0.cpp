/* 20 functions from 0x004B99F0 to 0x004BA840: one of the game's original objects (Koran and Oogami's pair attack,
   entry point GattaiKoran; its .data from 0x548850: sprite numbers, a wave and colours, then its strings). Kohran's
   part of the pair attack: two backgrounds slide in from the left and the right ("Gattai::Koran:Haikei"), Ogami and
   Kohran ("...Chara:0", "...Chara:1"), a third background, the two pictures blinking faster and faster, then
   paper streamers of seven colours ("Gattai::Koran:Kami:%d") and a fade to white. */
#include "common.h"
#include <windows.h>
#include <string.h>
#include "slgact.h"

/* The object's data, in the order the game has it. */
/* the pictures: plane 12's images, for g_gattaiKoranPictures[0..5] */
int g_gattaiKoranPictureImages[6] = {0, 2, 1, 4, 5, 3};
/* the last scene's blinks: the frames each of pictures 3 and 4 shows, in turn (-1: the end) */
signed char g_gattaiKoranBlinks[24] = {23, 18, 13, 13, 8, 8, 8, 8, 8, 8, 6, 6, 6, 6, 6, 6, 5, 5, 5, 5, 3, 3, 3, -1};
/* the streamers' colours (one at random of the first eight words: the eighth is the next datum's) */
int g_gattaiKoranPaperColours[7] = {0xff0000, 0xff00, 255, 0xffff00, 0xff00ff, 0xffff, 0xffffff};
int g_gattaiKoranImages2 = 0;   /* the attack's image sets 14 (the backgrounds) and 13 (the characters) */
int g_gattaiKoranImages = 0;
int g_gattaiKoranBackX = 0;     /* the background picture's place, from the screen's middle (16.16) */
int g_gattaiKoranBackY = 0;
int g_gattaiKoranBlink = 0;     /* the picture showing in the blinks (3 or 4) */
int g_gattaiKoranPictures[6] = {0};
int D_00AFF198[2] = {0};


int StopAnime(...); void SlgEndTask(SlgTask*); SlgTask* SlgStartTask(...); int SlgFadeToWhite(...), SlgIsFadeDone(...); int SlgPlayAnime(int,int,SlgAnime*,int);
void GattaiKoranChara(SlgTask*);

void GattaiKoranOpen(SlgTask*),GattaiKoranRun(SlgTask*);
/* The partner's task (GattaiAttack's "Gattai::EachCharacter"). */
void GattaiKoran(SlgTask* task){
int SlgSaveAndShowPlane(...),SlgPickAttackVoice(...),SlgPlayAttackVoice(...);void SlgReleaseImages(int*);int FreeSpriteVar(...),SlgRestorePlanes(...);
char state=task->state;
switch(state){
case 0:g_gattaiEndParts=0;++task->state;return;
case 1:SlgSaveAndShowPlane(4,2);GattaiKoranOpen(task);if(!g_gattaiKoranImages||!g_gattaiKoranImages2)task->state=100;++task->state;return;
case 2:SlgPickAttackVoice(g_gattaiActor);SlgPlayAttackVoice();++task->state;
case 3:++task->state;return;
case 4:GattaiKoranRun(task);return;
case 5:g_gattaiEndParts=1;state=task->state;
case 6:task->state=state+1;return;
default:SlgReleaseImages(&g_gattaiKoranImages2);SlgReleaseImages(&g_gattaiKoranImages);
int* q=g_gattaiKoranPictures;do{FreeSpriteVar(q);++q;}while((int)q<(int)D_00AFF198);
SlgEndTask(task);g_gattaiWindowClose=1;g_gattaiDone=1;SlgRestorePlanes();return;
}}

void GattaiKoranOpen(SlgTask* task)
{
  void GattaiKoranLoadImages();
  void GattaiKoranLoadPictures();
  GattaiPart* data = (GattaiPart*)::operator new(0xb8);
  task->data[0] = data;
  memset(data, 0, sizeof(GattaiPart));
  GattaiKoranLoadImages();
  GattaiKoranLoadPictures();
  return;
}

/* The scenes, by the data's state. */
void GattaiKoranRun(SlgTask* task)
{
  void GattaiKoranScene0(SlgTask*);
  void GattaiKoranScene1(SlgTask*);
  void GattaiKoranScene2(SlgTask*);
  void GattaiKoranScene3(SlgTask*);
  void GattaiKoranScene4(SlgTask*);
  void GattaiKoranScene5(SlgTask*);
  GattaiPart* data = (GattaiPart*)task->data[0];
  unsigned char state = data->state;
  if (data->lastState != state) {
    data->phase = 0;
  }
  data->lastState = state;
  switch (data->state) {
  case 0:
    GattaiKoranScene0(task);
    return;
  case 1:
    GattaiKoranScene1(task);
    return;
  case 2:
    GattaiKoranScene2(task);
    return;
  case 3:
    GattaiKoranScene3(task);
    return;
  case 4:
    GattaiKoranScene4(task);
    return;
  case 5:
    GattaiKoranScene5(task);
    return;
  default:
    task->state = task->state + 1;
    return;
  }
}

/* A background (picture 0, and the backgrounds' animation 1) slides in from the left in 30 frames; 132 frames. */
void GattaiKoranScene0(SlgTask* task) {
void GattaiKoranBack(SlgTask*);int SetSprBufPos(...),SetRedraw(...),SlgPutSprite(...),RemoveSprBufVar(...);
extern char D_0053C950;
GattaiPart* q=(GattaiPart*)task->data[0];switch(q->phase){
case 0:
task->child=SlgStartTask(task,GattaiKoranBack,"Gattai::Koran:Haikei");
g_gattaiKoranBackX=-0x1400000;g_gattaiKoranBackY=-0x280000;++q->phase;
q->shown=SlgPutSprite(&D_0053C950,g_gattaiKoranPictures[0],(short)(g_gattaiKoranBackX>>16)+320,(short)(g_gattaiKoranBackY>>16)+240,4,1,-1099,0);
task->startTime=task->now;break;
case 1:
g_gattaiKoranBackX=(task->frames*0x1400000)/30-0x1400000;
if(task->frames>=30){g_gattaiKoranBackX=0;++q->phase;}
SetSprBufPos(q->shown,(short)(g_gattaiKoranBackX>>16)+320,(short)(g_gattaiKoranBackY>>16)+240);SetRedraw(4,1);break;
case 2:if(task->frames>=132){task->field_10=0;task->child->state=100;RemoveSprBufVar(&q->shown);q->state=1;}break;
}}

/* Another (picture 1, animation 0) from the right. */
void GattaiKoranScene1(SlgTask* task) {
void GattaiKoranBack(SlgTask*);int SetSprBufPos(...),SetRedraw(...),SlgPutSprite(...),RemoveSprBufVar(...);
extern char D_0053C950;
GattaiPart* q=(GattaiPart*)task->data[0];switch(q->phase){
case 0:{
SlgTask* child=SlgStartTask(task,GattaiKoranBack,"Gattai::Koran:Haikei:1");task->child=child;child->arg=1;
g_gattaiKoranBackX=0x1400000;g_gattaiKoranBackY=-0x280000;++q->phase;
task->startTime=task->now;
q->shown=SlgPutSprite(&D_0053C950,g_gattaiKoranPictures[1],(short)(g_gattaiKoranBackX>>16)+320,(short)(g_gattaiKoranBackY>>16)+240,4,1,-1099,0);break;}
case 1:
g_gattaiKoranBackX=0x1400000-(task->frames*0x1400000)/30;
if(task->frames>=30){g_gattaiKoranBackX=0;++q->phase;}
SetSprBufPos(q->shown,(short)(g_gattaiKoranBackX>>16)+320,(short)(g_gattaiKoranBackY>>16)+240);SetRedraw(4,1);break;
case 2:if(task->frames>=132){task->child->state=100;RemoveSprBufVar(&q->shown);q->state=2;}break;
}}

/* Picture 3 and the first character (animation 1): 72 frames. */
void GattaiKoranScene2(SlgTask* task) {
int SlgPutSprite(...), RemoveSprBufVar(...);
 extern char D_0053C950;
GattaiPart* q=(GattaiPart*)task->data[0];
switch(q->phase) {
case 0:
  q->shown=SlgPutSprite(&D_0053C950,g_gattaiKoranPictures[3],0x140,0xf0,4,1,0xfffffbb7,0);
  task->child=SlgStartTask(task,&GattaiKoranChara,"Gattai::Koran::Chara:0");
  task->child->arg=0;
  ++q->phase; task->startTime=task->now; break;
case 1:
  if(task->frames>=0x48) {
    task->child->state=100;
    RemoveSprBufVar(&q->shown);
    q->state=3;
  } break;
}}


extern char D_0053C950;
int SlgRand(...),SlgPutSprite(...);

int FreeSpriteVar(...),RemoveSprBufVar(...);
void GattaiKoranCharaInit(SlgTask*),GattaiKoranCharaMove(SlgTask*);

void GattaiKoranBackInit(SlgTask*);
void GattaiKoranBackMove(void);
void GattaiKoranChara(SlgTask*);
void GattaiKoranPaper(SlgTask*);
/* Picture 4 and the second (animation 2): 84 frames. */
void GattaiKoranScene3(SlgTask* task) {
int SlgPutSprite(...), RemoveSprBufVar(...);
 extern char D_0053C950;
GattaiPart* q=(GattaiPart*)task->data[0];
switch(q->phase) {
case 0:
  q->shown=SlgPutSprite(&D_0053C950,g_gattaiKoranPictures[4],0x140,0xf0,4,1,0xfffffbb7,0);
  task->child=SlgStartTask(task,&GattaiKoranChara,"Gattai::Koran::Chara:1");
  task->child->arg=1;
  task->startTime=task->now; ++q->phase; break;
case 1:
  if(task->frames>=0x54) {
    task->child->state=100;
    RemoveSprBufVar(&q->shown);
    q->state=4;
  } break;
}}

void GattaiKoranBack(SlgTask*);
/* The third background (picture 2, animation 2): 60 frames. */
void GattaiKoranScene4(SlgTask* task) {
int SlgPutSprite(...), RemoveSprBufVar(...);
 extern char D_0053C950;
GattaiPart* q=(GattaiPart*)task->data[0];
switch(q->phase) {
case 0:
  task->child=SlgStartTask(task,&GattaiKoranBack,"Gattai::Koran::Haikei:2");
  q->shown=SlgPutSprite(&D_0053C950,g_gattaiKoranPictures[2],(short)(g_gattaiKoranBackX>>16)+0x140,(short)(g_gattaiKoranBackY>>16)+0xf0,4,1,0xfffffbb5,0);
  task->child->arg=2;
  ++q->phase;
  task->startTime=task->now; break;
case 1:
  if(task->frames>=0x3c) {
    task->child->state=100;
    RemoveSprBufVar(&q->shown);
    q->state=5;
  } break;
}}

/* The last: the characters' animation 0 and pictures 3 and 4 blinking (g_gattaiKoranBlinks), then picture 5,
   80 streamers, and after 150 frames a fade to white. */
void GattaiKoranScene5(SlgTask* task) {
int SlgStartTasks(...),SlgPutSprite(...),RemoveSprBufVar(...),SetRedraw(...),SlgFadeToWhite(...),SlgIsFadeDone(...);


extern char D_0053C950;
GattaiPart* s=(GattaiPart*)task->data[0];
switch(s->phase) {
case 0:{
SlgTask* anim=SlgStartTask(task,GattaiKoranChara,"Gattai::Koran::Chara:2");
task->child=anim;
anim->arg=2;
g_gattaiKoranBlink=3;
s->shown=SlgPutSprite(&D_0053C950,g_gattaiKoranPictures[3],0x140,0xf0,4,1,-1097,0);
++s->phase;
task->startTime=task->now;
task->nextFrame=g_gattaiKoranBlinks[0];
return;}
case 1:
if(task->frames>=(int)task->nextFrame){
++task->changes;
task->nextFrame=((short)g_gattaiKoranBlinks[task->changes]-(short)task->frames)+task->nextFrame;
RemoveSprBufVar(&s->shown);
if(g_gattaiKoranBlinks[task->changes]<0){
task->startTime=task->now;
s->shown=SlgPutSprite(&D_0053C950,g_gattaiKoranPictures[5],0x140,0xf0,4,1,-1097,0);
SetRedraw(4,1);
++s->phase;
task->startTime=task->now;
return;
}
g_gattaiKoranBlink=(g_gattaiKoranBlink==3)+3;
s->shown=SlgPutSprite(&D_0053C950,g_gattaiKoranPictures[g_gattaiKoranBlink],0x140,0xf0,4,1,-1097,0);
SetRedraw(4,1);
task->startTime=task->now;
}
return;
case 2:
SlgStartTasks(task,GattaiKoranPaper,0x50,"Gattai::Koran:Kami:");
++s->phase;
return;
case 3:
if(task->frames>=0x96){SlgFadeToWhite(0x40);++s->phase;}
return;
case 4:
if(SlgIsFadeDone()){RemoveSprBufVar(&s->shown);++task->state;}
return;
}
}

/* A background's animation (of image set 14: 1, 0, 2 by its number), until its scene ends it. */
void GattaiKoranBack(SlgTask* task) {
if(g_gattaiEndParts) task->state=100;
switch(task->state) {
case 0: GattaiKoranBackInit(task); ++task->state; break;
case 1: ((void (*)(SlgTask*))GattaiKoranBackMove)(task); break;
default: if(task->data[0]) StopAnime(&((GattaiPart*)task->data[0])->sprite.handle); SlgEndTask(task); break;
}}

void GattaiKoranBackInit(SlgTask* task){GattaiPart* s=(GattaiPart*)::operator new(184);task->data[0]=s;memset(s,0,184);switch(task->arg){case 0:s->anime=1;break;case 1:s->anime=0;break;case 2:s->anime=2;break;}s->x=0x100000;s->y=0xffd80000;s->z=-1098;s->sprite.x=0x100000;s->sprite.y=0xffd80000;s->sprite.depth=-1098;s->sprite.handle=SlgPlayAnime(g_gattaiKoranImages2,s->anime,&s->sprite,4);}

void GattaiKoranBackMove(void) {
}

/* A character's animation (of image set 13: 1, 2, 0 by its number), until its scene ends it. */
void GattaiKoranChara(SlgTask* task) {
if(g_gattaiEndParts) task->state=100;
switch(task->state) {
case 0: GattaiKoranCharaInit(task); ++task->state; break;
case 1: ((void (*)(SlgTask*))GattaiKoranCharaMove)(task); break;
default: if(task->data[0]) StopAnime(&((GattaiPart*)task->data[0])->sprite.handle); SlgEndTask(task); break;
}}

void GattaiKoranCharaInit(SlgTask* task){GattaiPart* s=(GattaiPart*)::operator new(184);task->data[0]=s;memset(s,0,184);
switch(task->arg){case 0:s->anime=1;break;case 1:s->anime=2;break;case 2:s->anime=0;break;}
s->x=0x100000;s->y=0xffd00000;s->z=-1098;
s->sprite.y=s->y;s->sprite.depth=s->z;s->sprite.x=s->x;s->sprite.flags=1;
s->sprite.handle=SlgPlayAnime(g_gattaiKoranImages,s->anime,&s->sprite,4);}

void GattaiKoranCharaMove(void) {
}

void GattaiKoranPaperInit(SlgTask*);
void GattaiKoranPaperMove(SlgTask*);
/* A streamer: shot up from a bottom corner (the first 40 the left one), then it flutters down. */
void GattaiKoranPaper(SlgTask* task) {
if(g_gattaiEndParts) task->state=100;
switch(task->state) {
case 0: GattaiKoranPaperInit(task); ++task->state; break;
case 1: task->startTime=task->now; ++task->state; break;
case 2: GattaiKoranPaperMove(task); break;
default: if(task->data[0]) FreeSpriteVar(&((GattaiPart*)task->data[0])->picture); if(task->data[0]) RemoveSprBufVar(&((GattaiPart*)task->data[0])->shown); SlgEndTask(task); break;
}}

int PaintRect(int,int,RECT,int);
int GetSurface(int);
int NewSpriteFromSurface(int,int,int,RECT*,int);
/* Its angle (up and to the middle, at random), its speed (2 to 3 pixels a frame, slowing by 1 a frame), and an
   8x8 square of a random colour. */
void GattaiKoranPaperInit(SlgTask* task) {
GattaiPart *s=(GattaiPart*)::operator new(184); task->data[0]=s; memset(s,0,184);
int n;
if(task->arg<40){s->x=-0x1400000;s->y=0xf00000;n=((SlgRand()>>8)&63)-96;}
else{s->x=0x1400000;s->y=0xf00000;n=((SlgRand()>>8)&63)-224;}
s->angle=n&511; s->z=-1098;
n=((SlgRand()>>4)&0xfffff)+0x200000;
s->startX=s->x;s->speed=n;s->accel=-65536;s->startY=s->y;s->startSpeed=n;
task->startTime=task->now;
RECT r; ((int (__stdcall*)(RECT*,int,int,int,int))SetRect)(&r,0,0,8,8);
PaintRect(12,g_gattaiKoranPaperColours[(SlgRand()>>4)&7],r,0);
int a=NewSpriteFromSurface(0,0,GetSurface(12),&r,0);s->picture=a;
s->shown=SlgPutSprite(&D_0053C950,a,(short)(s->x>>16)+320,(short)(s->y>>16)+240,4,0,(int)s->z,0);
}

/* The flight (replayed from the start each frame, SlgCos / SlgSin the angle's cosine and sine);
   when it stops rising, it falls swaying until below the screen. */
void GattaiKoranPaperMove(SlgTask* task){
int SlgCos(int),SlgFxMul(int,int),SlgSin(int),SetSprBufPos(...),SetRedraw(...);
GattaiPart* s=(GattaiPart*)task->data[0];
switch(s->state){
case 0:{
s->speed=s->startSpeed;s->x=s->startX;s->y=s->startY;
for(int i=0;i<task->frames;++i){
s->speed+=s->accel;
s->x+=SlgFxMul(s->speed,SlgCos(s->angle)<<2);
s->y+=SlgFxMul(s->speed,SlgSin(s->angle)<<2);
if(s->speed<=0){int n=SlgRand();s->baseX=s->x;s->vy=((n>>4)&0x3ffff)+0x20000;
n=(SlgRand()>>8)&511;s->startX=s->x;s->angle=n;s->startY=s->y;s->startAngle=n;
task->startTime=task->now;++s->state;break;
}}break;}
case 1:
s->y=s->vy*task->frames+s->startY;
s->x=SlgSin(s->angle)*32+s->baseX;
s->angle=(s->startAngle+task->frames*8)&511;
if(s->y>0x1100000)++task->state;
break;
}
SetSprBufPos(s->shown,(short)(s->x>>16)+320,(short)(s->y>>16)+240);
SetRedraw(4,1);
}

/* The attack's image sets 13 and 14. */
void GattaiKoranLoadImages(void)
{
  
  int SlgLoadUnitImages(...);
  
  
  g_gattaiKoranImages = SlgLoadUnitImages(g_gattaiActor->unitType,0xd);
  g_gattaiKoranImages2 = SlgLoadUnitImages(g_gattaiActor->unitType,0xe);
  return;
}

/* The six pictures, centred on their middles. */
void GattaiKoranLoadPictures(void)
{
    
    
    
    int SlgLoadAttackBgRect(...);
    RECT r;
    for (int i = 0; i < 6; ++i) {
        g_gattaiKoranPictures[i] = 0;
        if (SlgLoadAttackBgRect(g_gattaiActor, g_gattaiKoranPictureImages[i], 12, &r)) {
            int w = r.right - r.left;
            int h = r.bottom - r.top;
            g_gattaiKoranPictures[i] = NewSpriteFromSurface(-(w / 2), -(h / 2), GetSurface(12), &r, 0);
        }
    }
}
