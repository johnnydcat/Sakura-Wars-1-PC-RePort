/* 8 functions from 0x0049D3A0 to 0x0049DE30: one of the game's original objects (KoumaF's attack; its .data from
   0x5479B8: animation and motion tables, then its strings). The attack of a Kouma, the game's "KoumaF": its parts' animation,
   then a burst in the air above the targets ("KoumaF::JoukuBakuhatu") that throws four bullets ("KoumaF::Tama%d");
   when the first lands, a burst on the ground ("...ChijouBakuhatsu"), its hit ("...Hit") and waves of hit marks on
   every target ("KoumaF::Hit%d" ...). */
#include "common.h"
#include <windows.h>
#include "slg.h"
struct Anim8 { char c[8]; }; /* (8 bytes: a struct, so the object's .data is 8-aligned, as the game's is) */
/* the attack's two parts' animations, by the actor's kind (normal, critical, the others; see g_koumaMPartsNormal) */
Anim8 g_koumaFPartsNormal = {{0, 1, 0, 0, 0, 1, 0, 0}};
Anim8 g_koumaFPartsCritical = {{0, 1, 0, 0, 0, 1, 0, 0}};
Anim8 g_koumaFPartsSpecial = {{0, 1, 0, 0, 0, 1, 0, 0}};
/* the four bullets' flights: their speeds across (16.16 a frame), the gravity on them, their z offsets */
int g_koumaFBulletDX[4] = {0x10000, 0xc000, -0x10000, -0xc000};
int g_koumaFBulletGravity[4] = {0x4000, 0x3000, 0x4000, 0x3000};
short g_koumaFBulletZ[24] = {-5, 5, -5, 5, 0, 0, 0, 0, 0, 48, 0, 24, 0, 48, 0, -24, 0, -48, 0, 24, 0, -48, 0, -24};
SlgActor* g_koumaFActor = 0;
char g_koumaFDone = 0;              /* 1 once the hits are over (or nothing could start) */
char g_koumaFLanded = 0;            /* 1 once a bullet has reached the ground */
SlgPoint g_koumaFBulletSpeed[4] = {0};  /* the bullets' speeds at the start (0; only .y is read) */
SlgPoint g_koumaFBulletStart[4] = {0};  /* where they start (the air burst) */
int g_koumaFStart = 0;
int g_koumaFAirY = 0;               /* the air burst's height: the bullets land 176 pixels below it */
SlgAttackAnime* g_koumaFAnime = 0;
SlgPoint* g_koumaFTarget = 0;
int g_koumaFBulletDY[4] = {0};      /* the bullets' speeds down */
int g_koumaFHitMarks = 0;           /* the hit marks still running */
int D_00AFADCC[2] = {0}; /* (nothing refers to it by its address) */

void SlgEndTask(SlgTask*);
extern signed char g_slgDamageMembers[];    /* the targets' actors */
extern signed char g_slgDamageCount;      /* the number of targets */



void SlgMoveAnime(int, int*);
int SlgPlayAnime(int, int, SlgAnime*, int);
int SlgRand(...);
int IsAnimeFinished(int);
SlgTask* KoumaFStartTask(SlgTask* owner, void (*run)(SlgTask*), SlgAnime* from, SlgPoint* at, char* name);
void KoumaFAirBlast(SlgTask*);

int GetGameTime(...);
void SlgMapPointToScreen(SlgPoint*, int*);
unsigned int GetAnimeCurrentFrame(int);
void EndAnimeVar(int*);
void KoumaFBullet(SlgTask*);

void KoumaFGroundBlast(SlgTask*);

void KoumaFHitMark(SlgTask*);
int KoumaFStartTasks(SlgTask* owner, void (*run)(SlgTask*), SlgAnime* from, SlgPoint* at, int n, const char* name);


/* The attack (the attacks' table's entry). */
void KoumaFAttack(SlgActor* actor,SlgPoint* target) {
int GeneralManeger(...);SlgAttackAnime* SlgNewAttackFx(SlgActor*);void SlgFindDamageMembers();void SlgNewAnimes(SlgAnime**,SlgAnime*,int);void SetAnimeLoop(int,int);void SlgFreeAnimes(SlgAnime**,int);void SlgFreeAttackFx(SlgAttackAnime*);void SlgSetActorState(SlgActor*,int);
void SlgStartFxParts(SlgAnime**,void*,int,char,SlgAttackAnime*,int);
short SlgCountFxParts(SlgPoint*,SlgAttackAnime*);
int now=GetGameTime();
int elapsed=now>=g_koumaFStart?now-g_koumaFStart:now-g_koumaFStart;
int frames=elapsed*60/1000;
switch(actor->step){
case 0: g_koumaFAnime=SlgNewAttackFx(actor);if(g_koumaFAnime) ++actor->step;break;
case 1:
g_koumaFActor=actor;g_koumaFTarget=target;g_koumaFDone=0;SlgFindDamageMembers();
if(actor->unit.attackKind==ATTACK_NORMAL){
g_koumaFAnime->partCount=2;
SlgNewAnimes(g_koumaFAnime->parts,actor->anime,2);
SlgStartFxParts(g_koumaFAnime->parts,g_koumaFPartsNormal.c,2,actor->facing,g_koumaFAnime,4);
}else if(actor->unit.attackKind==ATTACK_CRITICAL){
g_koumaFAnime->partCount=2;
SlgNewAnimes(g_koumaFAnime->parts,actor->anime,2);
SlgStartFxParts(g_koumaFAnime->parts,g_koumaFPartsCritical.c,2,actor->facing,g_koumaFAnime,4);
}else{
g_koumaFAnime->partCount=2;
SlgNewAnimes(g_koumaFAnime->parts,actor->anime,2);
SlgStartFxParts(g_koumaFAnime->parts,g_koumaFPartsSpecial.c,2,actor->facing,g_koumaFAnime,4);
}
g_koumaFAnime->parts[1]->flags=1;
SetAnimeLoop(g_koumaFAnime->parts[1]->handle,0);
g_koumaFAnime->wait=0;
actor->step=2;
case 2: if(!SlgCountFxParts(target,g_koumaFAnime)){SlgTask* r=KoumaFStartTask((SlgTask*)&GeneralManeger,KoumaFAirBlast,actor->anime,target,"KoumaF::JoukuBakuhatu");if(!r) g_koumaFDone=1;actor->step=3;return;}break;
case 3: if(g_koumaFDone==1){g_koumaFStart=now;actor->step=4;return;}break;
default: if(g_koumaFAnime->wait<=frames){SlgFreeAnimes(g_koumaFAnime->parts,(int)g_koumaFAnime->partCount);SlgFreeAttackFx(g_koumaFAnime);SlgSetActorState(actor,7);}
}}

/* Starts one of the attack's tasks at a point, drawn at another sprite's z. */
SlgTask* KoumaFStartTask(SlgTask* owner, void (*run)(SlgTask*), SlgAnime* from, SlgPoint* at, char* name)
{
  SlgTask* SlgStartTask(...);
  SlgTask* task = SlgStartTask(owner, run, name);
  if (task == 0) {
    return 0;
  }
  SlgAnime* sprite = (SlgAnime*)::operator new(0x48);
  task->sprite = sprite;
  if (sprite == 0) {
    SlgEndTask(task);
    return 0;
  }
  memset(sprite, 0, sizeof(SlgAnime));
  sprite->x = at->x;
  sprite->y = at->y;
  sprite->depth = from->depth;
  sprite->flags = 0;
  sprite->timer = 0;
  sprite->userState = 0;
  return task;
}
/* The burst in the air: 176 pixels above the targets' middle; at its animation's frame 5 it throws the four
   bullets; it ends half a second after its animation. */
void KoumaFAirBlast(SlgTask* task) {
int now=GetGameTime();
SlgAnime* s=task->sprite;
int start=task->startTime; int elapsed=(now>=start?now-start:now-start)*60/1000;
SlgPoint pos; char name[256];
switch(task->state){
case 0: {SlgActor* first=&g_slgState.actors[g_slgDamageMembers[0]]; int y=0,x=0;
for(int i=0;i<g_slgDamageCount;++i){SlgMapPointToScreen(&pos,&g_slgState.actors[g_slgDamageMembers[i]].x);x+=pos.x;y+=pos.y;}
int count=g_slgDamageCount;
SlgPoint center; center.x=x/count; center.y=y/count;
s->x=center.x; s->y=center.y; s->y-=0xb00000;
s->depth=first->anime->depth-10; s->flags=1;
if(g_koumaFActor->unit.attackKind==ATTACK_CRITICAL) s->handle=SlgPlayAnime(g_koumaFAnime->images2,3,s,4);
else s->handle=SlgPlayAnime(g_koumaFAnime->images2,4,s,4);
++task->state;}
case 1:
if(GetAnimeCurrentFrame(s->handle)>=5){
for(int j=0;j<4;++j){wsprintfA(name,"KoumaF::Tama%d",j); SlgTask* r=KoumaFStartTask(task,KoumaFBullet,s,(SlgPoint*)&s->x,name); r->arg=(char)j;}
++task->state;}
case 2: if(IsAnimeFinished(s->handle)){task->startTime=now;++task->state;} break;
case 3: if(elapsed>=30){EndAnimeVar(&s->handle);SlgEndTask(task);} break;
}}
/* A bullet (its number the task's): it falls from the air burst along its curve; the first to reach the ground
   (176 pixels below) makes the burst on the ground, and the others end with it. */
void KoumaFBullet(SlgTask* task){
 
 
 
 register int now=GetGameTime(); register SlgAnime* s=task->sprite; register int start=task->startTime;
 int frames=(now>=start?now-start:now-start)*60/1000;
 char name[256];
 switch(task->state){
 case 0:
 s->x=task->owner->sprite->x;
 s->y=task->owner->sprite->y;
 s->depth=g_koumaFBulletZ[task->arg]+task->owner->sprite->depth;
 s->flags=0;
 if(g_koumaFActor->unit.attackKind==ATTACK_CRITICAL)s->handle=SlgPlayAnime(g_koumaFAnime->images2,6,s,4);
 else s->handle=SlgPlayAnime(g_koumaFAnime->images2,7,s,4);
 /* (a pointer compared with the end's address, as the game's loop) */
 {int* dy=g_koumaFBulletDY;int i=0;do{*dy=0;g_koumaFBulletStart[i].x=s->x;{int y=s->y;g_koumaFBulletSpeed[i].x=0;g_koumaFBulletStart[i].y=y;}g_koumaFBulletSpeed[i].y=0;++dy;++i;}while((int)dy<(int)&g_koumaFHitMarks);}
 if(task->arg==0){g_koumaFAirY=s->y;g_koumaFLanded=0;}
 s->wait=0;task->startTime=now;++task->state;break;
 case 1:
 *(SlgPoint*)&s->x=g_koumaFBulletStart[task->arg];
 g_koumaFBulletDY[task->arg]=g_koumaFBulletSpeed[task->arg].y;
 if(frames>0)do{
 s->x+=g_koumaFBulletDX[task->arg];
 g_koumaFBulletDY[task->arg]+=g_koumaFBulletGravity[task->arg];
 s->y+=g_koumaFBulletDY[task->arg];
 }while(--frames);
 SlgMoveAnime(s->handle,&s->x);
 if(g_koumaFLanded==1||s->y>=(*(volatile int*)&g_koumaFAirY+0xB00000)){g_koumaFLanded=1;wsprintfA(name,"%sChijouBakuhatsu",task->name);KoumaFStartTask(task,KoumaFGroundBlast,s,(SlgPoint*)&s->x,name);++task->state;}break;
 case 2:EndAnimeVar(&s->handle);SlgEndTask(task);break;
 }
}

/* The burst on the ground, where the bullet landed (drawn behind everything); at its animation's frame 8 the hit. */
void KoumaFGroundBlast(SlgTask* task){
  void SetAnimeLoop(int,int);
  void GeneralManeger(),KoumaFHit(SlgTask*);
  SlgAnime* s=task->sprite;
  char name[256];
  switch(task->state) {
  case 2:
    if(IsAnimeFinished(s->handle)) { EndAnimeVar(&s->handle); SlgEndTask(task); }
    return;
  case 0:
    s->x = task->owner->sprite->x;
    s->y = task->owner->sprite->y;
    s->depth=0;
    s->flags=1;
    if(g_koumaFActor->unit.attackKind==ATTACK_CRITICAL) s->handle=SlgPlayAnime(g_koumaFAnime->images2,9,s,4);
    else s->handle=SlgPlayAnime(g_koumaFAnime->images2,8,s,4);
    SetAnimeLoop(s->handle,0);
    s->wait=0;
    task->state++;
  case 1:
    if(GetAnimeCurrentFrame(s->handle)>=8) {
      wsprintfA(name,"%sHit",task->name);
      KoumaFStartTask((SlgTask*)GeneralManeger,KoumaFHit,s,(SlgPoint*)&s->x,name);
      task->state++;
    }
    return;
  }
}
/* The hit: every 8 frames a wave of hit marks on every target ("KoumaF::Hit0" ...; critical eight waves, normal four; kind 3
   none), then it waits for the marks to end and ends the attack. */
void KoumaFHit(SlgTask* task){

char name[256];
int t=GetGameTime();
int f=(t>=task->startTime?t-task->startTime:t-task->startTime)*60/1000;
if(t<task->startTime){}  /* (does nothing: the game's) */
switch(task->state){
case 1:
f/=8;
if(task->field_10<f){task->field_10=f;wsprintfA(name,"KoumaF::Hit%d",f);
g_koumaFHitMarks+=KoumaFStartTasks(task,KoumaFHitMark,g_koumaFActor->anime,g_koumaFTarget,g_slgDamageCount,name);}
if(g_koumaFActor->unit.attackKind==ATTACK_CRITICAL&&task->field_10>=8||g_koumaFActor->unit.attackKind==ATTACK_NORMAL&&task->field_10>=4)++task->state;
break;
case 0:
if(g_koumaFActor->unit.attackKind==3){
done:
g_koumaFDone=1;SlgEndTask(task);return;}
g_koumaFHitMarks=0;task->startTime=t;++task->state;break;
case 2:
if(g_koumaFHitMarks)break;
goto done;
}
}

/* Starts n of the attack's tasks ("name0" ...), numbered; returns how many started. */
int KoumaFStartTasks(SlgTask* owner, void (*run)(SlgTask*), SlgAnime* from, SlgPoint* at, int n, const char* name) {  char buf[256]; int count=0; for(int i=0;i<n;++i) { wsprintfA(buf,"%s%d",name,i); SlgTask* r=KoumaFStartTask(owner,run,from,at,buf); if(r) { r->arg=(char)i; ++count; } } return count; }
/* A hit mark on a target (the task's number picks it), up to 32 pixels off its middle each way, at random. */
void KoumaFHitMark(SlgTask* task){

SlgPoint at;SlgAnime* s=task->sprite;
switch(task->state){
case 0:{SlgActor* target=&g_slgState.actors[g_slgDamageMembers[task->arg]];
SlgMapPointToScreen(&at,&target->x);
s->x=(((SlgRand()>>8)&31)-16)*131072+at.x;
s->y=(((SlgRand()>>8)&31)-16)*131072+at.y;
s->depth=target->anime->depth;s->flags=1;
s->handle=SlgPlayAnime(g_koumaFAnime->images2,10,s,4);
s->wait=0;++task->state;}
case 1:if(IsAnimeFinished(s->handle)){EndAnimeVar(&s->handle);SlgEndTask(task);--g_koumaFHitMarks;}break;
}
}
