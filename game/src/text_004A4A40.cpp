/* 11 functions from 0x004A4A40 to 0x004A5810: one of the game's original objects (Gmaria's attacks, entry point
   GmariaAttack; its .data from 0x547D88: the attack table, animation tables, then its strings). Maria's Koubu: the
   normal (and critical) attack, a hit on the first target; the special, the screen flashing white over a picture
   ("Gmaria::PikaPika"), then on every target a hit mark that throws sparks both ways and shrinks away. */
#include "common.h"
#include <windows.h>
#include "slgact.h"

void GmariaHit(SlgTask*);

int GmariaStartTasks(SlgTask* owner, void (*run)(SlgTask*), SlgAnime* from, SlgPoint* at, int n, const char* name);

SlgTask* GmariaStartTask(SlgTask* owner, void (*run)(SlgTask*), SlgAnime* from, SlgPoint* at, const char* name);

void GmariaSpark(SlgTask*);
#include <string.h>

/* The data of the special's hit marks' tasks (SlgTask::data, 28 bytes). */
struct GmariaMark {
    SlgPoint pos;       /* +0x00 */
    int scaleX;         /* +0x08 (first the waves of sparks started) */
    int scaleY;         /* +0x0C */
    int field_10;       /* +0x10 */
    int field_14;       /* +0x14 */
    short field_18;     /* +0x18 */
    short pad_1A;
};
LAYOUT_CHECK(GmariaMark, sizeof(GmariaMark) == 28 && OFFSET_IS(GmariaMark, field_18, 0x18));

/* The object's data, in the order the game has it. */
void GmariaNormalAttack(SlgActor* actor,SlgPoint* target);
void GmariaSpecialAttack(SlgActor* actor,SlgPoint* target);
/* the attacks, by the attack's kind (normal, special, critical, 3) */
SlgAttackFn g_gmariaAttacks[4] = {GmariaNormalAttack, GmariaSpecialAttack, GmariaNormalAttack, GmariaNormalAttack};
/* the normal attack's two parts' animations, by the kind (normal, critical, the others; see g_koumaMPartsNormal) */
char g_gmariaPartsNormal[8] = {2, 3, 0, 0, 2, 3, 0, 0};
char g_gmariaPartsCritical[8] = {0, 1, 0, 0, 0, 1, 0, 0};
char g_gmariaPartsOther[8] = {2, 3, 0, 0, 2, 3, 0, 0};
/* the special's four parts, then its end's one (its last four bytes unclear) */
char g_gmariaSpecialParts[16] = {2, 2, 0, 0, 2, 2, 0, 0, 3, 3, 0, 0, 4, 4, 0, 0};
char g_gmariaSpecialEnd[8] = {1, 1, 0, 0, 16, 126, -1, 127};
int g_gmariaPictureShown = 0;       /* the drawn sprites (SlgPutSprite's) of the flash */
int g_gmariaFlashShown = 0;
SlgActor* g_gmariaActor = 0;
int g_gmariaFlashes = 0;            /* the pictures drawn (one each 8 frames) */
int g_gmariaPicture = 0;            /* the sprites: the picture (plane 12's image 1), the white screen */
int g_gmariaFlash = 0;
int g_gmariaSpecialStart = 0;
char g_gmariaFlashDone = 0;         /* 1: the flash ends */
int g_gmariaFlashStarted = 0;
int g_gmariaHitStarted = 0;
SlgAttackAnime* g_gmariaAnime = 0;
SlgPoint* g_gmariaTarget = 0;
int g_gmariaStart = 0;
int D_00AFAF48[2] = {0}; /* (nothing refers to it by its address) */

int GeneralManeger(...);


/* The attack: by its kind. */
void GmariaAttack(SlgActor* actor, SlgPoint* target)
{
  g_gmariaAttacks[actor->unit.attackKind](actor,target);
  return;
}
/* The normal (and critical) attack: the parts' animation, and at frame 84 (critical: the first part's frame 38) the
   hit; then it ends with the parts. */
void GmariaNormalAttack(SlgActor* actor,SlgPoint* target){
SlgTask* GmariaStartTask(SlgTask*,void (*)(SlgTask*),SlgAnime*,SlgPoint*,const char*);

int GetGameTime(...);SlgAttackAnime* SlgNewAttackFx(SlgActor*);void SlgFindDamageMembers();void SlgNewAnimes(SlgAnime**,SlgAnime*,int);void SetAnimeLoop(int,int);void SlgFreeAnimes(SlgAnime**,int);void SlgFreeAttackFx(SlgAttackAnime*);void SlgSetActorState(SlgActor*,int);
void SlgStartFxParts(SlgAnime**,void*,int,char,SlgAttackAnime*,int);short SlgCountFxParts(SlgPoint*,SlgAttackAnime*);unsigned int GetAnimeCurrentFrame(int);
int now=GetGameTime();int elapsed=now>=g_gmariaStart?now-g_gmariaStart:now-g_gmariaStart;int frames=elapsed*60/1000;
switch(actor->step){
case 0:g_gmariaAnime=SlgNewAttackFx(actor);if(g_gmariaAnime)++actor->step;break;
case 1:SlgFindDamageMembers();g_gmariaActor=actor;g_gmariaTarget=target;g_gmariaHitStarted=0;
if(actor->unit.attackKind==ATTACK_NORMAL){g_gmariaAnime->partCount=2;SlgNewAnimes(g_gmariaAnime->parts,actor->anime,2);SlgStartFxParts(g_gmariaAnime->parts,g_gmariaPartsNormal,2,actor->facing,g_gmariaAnime,4);}
else if(actor->unit.attackKind==ATTACK_CRITICAL){g_gmariaAnime->partCount=2;SlgNewAnimes(g_gmariaAnime->parts,actor->anime,2);SlgStartFxParts(g_gmariaAnime->parts,g_gmariaPartsCritical,2,actor->facing,g_gmariaAnime,4);}
else{g_gmariaAnime->partCount=2;SlgNewAnimes(g_gmariaAnime->parts,actor->anime,2);SlgStartFxParts(g_gmariaAnime->parts,g_gmariaPartsOther,2,actor->facing,g_gmariaAnime,4);}
g_gmariaAnime->parts[1]->flags=1;SetAnimeLoop(g_gmariaAnime->parts[1]->handle,0);
advance:g_gmariaAnime->wait=0;g_gmariaStart=now;++actor->step;return;
case 2:if(!SlgCountFxParts(target,g_gmariaAnime)){g_gmariaAnime->wait=0;g_gmariaStart=now;++actor->step;return;}
if(actor->unit.attackKind==ATTACK_NORMAL&&frames>=84&&!g_gmariaHitStarted)goto spawn;
if(actor->unit.attackKind==ATTACK_CRITICAL&&GetAnimeCurrentFrame(g_gmariaAnime->parts[0]->handle)>=38&&!g_gmariaHitStarted){
spawn:GmariaStartTask((SlgTask*)&GeneralManeger,&GmariaHit,actor->anime,target,"Gmaria::hit");g_gmariaHitStarted=1;return;}break;
default:if(frames>=g_gmariaAnime->wait){SlgFreeAnimes(g_gmariaAnime->parts,(int)g_gmariaAnime->partCount);SlgFreeAttackFx(g_gmariaAnime);SlgSetActorState(actor,7);}
}}

/* Starts one of the attack's tasks at a point, drawn at another sprite's z, with a GmariaMark for its data. */
SlgTask* GmariaStartTask(SlgTask* owner, void (*run)(SlgTask*), SlgAnime* from, SlgPoint* at, const char* name) {
SlgTask* SlgStartTask(...); void SlgEndTask(SlgTask*);
SlgTask* task=SlgStartTask(owner,run,name); if(!task) return 0;
SlgAnime* s=(SlgAnime*)::operator new(72); task->sprite=s;
if(!s) { SlgEndTask(task); return 0; }
GmariaMark* data=(GmariaMark*)::operator new(28); task->data[0]=data;
if(!data) { ::operator delete((void*)s); SlgEndTask(task); return 0; }
/* (cleared a word at a time, as the game's) */
unsigned int* q=(unsigned int*)s; for(int i=18;i;i--) *q++=0;
q=(unsigned int*)task->data[0]; for(i=7;i;i--) *q++=0;
s->x=at->x; s->y=at->y; s->depth=from->depth; s->flags=0; s->timer=0; s->userState=0; return task;
}

/* The normal attack's hit, on the first target: 50 frames. */
void GmariaHit(SlgTask* task) {
extern signed char g_slgDamageMembers[];void SlgMapPointToScreen(SlgPoint*,int*); int SlgPlayAnime(int,int,SlgAnime*,int); void StopAnime(int*); void SlgEndTask(SlgTask*);
SlgPoint at; SlgAnime* s=task->sprite;
switch(task->state) {
case 0: {SlgActor* t=&g_slgState.actors[g_slgDamageMembers[0]]; SlgMapPointToScreen(&at,&t->x); s->x=at.x; s->y=at.y; s->depth=t->anime->depth-10; s->flags=0;
if(g_gmariaActor->unit.attackKind==ATTACK_CRITICAL) SlgPlayAnime(g_gmariaAnime->images2,4,s,4); else SlgPlayAnime(g_gmariaAnime->images2,4,s,4);
++task->state; task->startTime=task->now; break; }
case 1: if(task->frames>=50) ++task->state; break;
case 2: StopAnime(&s->handle); SlgEndTask(task); break;
}
}

/* The special: the four parts (at the screen's corner, drawn over everything) and the flash; when the first part's
   animation is over, the end's part, and the hits on the targets ("Gmaria::Hit2Gen"). */
void GmariaSpecialAttack(SlgActor* actor,SlgPoint* target){
void GmariaHit2Gen(SlgTask*);void GmariaLoadFlash(SlgActor*);

extern unsigned short g_slgFlags;extern signed char g_slgDamageCount;
int GetGameTime(...);SlgAttackAnime* SlgNewAttackFx(SlgActor*);int SlgSaveAndShowPlane(...),SlgPickAttackVoice(...),SlgPlayAttackVoice(...),SlgFadeFromBlack(...);void SlgFindDamageMembers();void SlgNewAnimes(SlgAnime**,SlgAnime*,int);void SlgPlayAnimeOnce(int*);SlgTask* SlgStartTask(...);int IsAnimeFinished(int);int SlgClearPlane(...),SlgRestorePlanes(...),func_0046BBA0(...);void SlgFreeAnimes(SlgAnime**,int);void SlgFreeAttackFx(SlgAttackAnime*);void SlgSetActorState(SlgActor*,int);void GmariaPikaPika(SlgTask*);
int SlgHideDamageMembers(short),SlgShowDamageMembers(short);
unsigned GetAnimeCurrentFrame(int);
void SlgStartFxParts(SlgAnime**,void*,int,char,SlgAttackAnime*,int);
int now=GetGameTime();int elapsed=now>=g_gmariaSpecialStart?now-g_gmariaSpecialStart:now-g_gmariaSpecialStart;int frames=elapsed*60/1000;
switch(actor->step){
case 0:
g_gmariaAnime=SlgNewAttackFx(actor);
if(g_gmariaAnime){SlgSaveAndShowPlane(4,3);GmariaLoadFlash(actor);SlgPickAttackVoice(actor);SlgPlayAttackVoice();++actor->step;}
break;
case 1:
SlgFadeFromBlack(0);
g_gmariaActor=actor;g_gmariaTarget=target;
SlgFindDamageMembers();
g_gmariaAnime->partCount=4;
SlgNewAnimes(g_gmariaAnime->parts,actor->anime,4);
g_gmariaAnime->parts[0]->x=0;g_gmariaAnime->parts[0]->y=0;g_gmariaAnime->parts[0]->flags=1;
g_gmariaAnime->parts[1]->x=0;g_gmariaAnime->parts[1]->y=0;g_gmariaAnime->parts[1]->flags=1;
g_gmariaAnime->parts[2]->x=0;g_gmariaAnime->parts[2]->y=0;g_gmariaAnime->parts[2]->flags=1;
g_gmariaAnime->parts[3]->x=0;g_gmariaAnime->parts[3]->y=0;g_gmariaAnime->parts[3]->flags=1;
SlgStartFxParts(g_gmariaAnime->parts,g_gmariaSpecialParts,4,0,g_gmariaAnime,4);
SlgPlayAnimeOnce(&g_gmariaAnime->parts[1]->handle);
SlgPlayAnimeOnce(&g_gmariaAnime->parts[2]->handle);
SlgPlayAnimeOnce(&g_gmariaAnime->parts[3]->handle);
g_gmariaAnime->wait=0;
SlgHideDamageMembers((short)g_slgDamageCount);
g_slgFlags&=0xfff9;
actor->step=2;
g_gmariaFlashStarted=0;
break;
case 2:
if(GetAnimeCurrentFrame(g_gmariaAnime->parts[1]->handle)>=0x1e&&!g_gmariaFlashStarted){
SlgStartTask((int)&GeneralManeger,(int)&GmariaPikaPika,(int)"Gmaria::PikaPika");
g_gmariaFlashStarted=1;break;}
if(IsAnimeFinished(g_gmariaAnime->parts[0]->handle)){
g_gmariaFlashDone=1;actor->step=3;}
break;
case 3:
SlgClearPlane(4);
SlgRestorePlanes();
func_0046BBA0();
SlgShowDamageMembers((short)g_slgDamageCount);
g_slgFlags|=6;
SlgFreeAnimes(g_gmariaAnime->parts,(int)g_gmariaAnime->partCount);
g_gmariaAnime->partCount=1;
SlgNewAnimes(g_gmariaAnime->parts,actor->anime,1);
SlgStartFxParts(g_gmariaAnime->parts,g_gmariaSpecialEnd,1,actor->facing,g_gmariaAnime,4);
g_gmariaAnime->wait=0;
g_gmariaSpecialStart=now;
actor->step=GmariaStartTask((SlgTask*)&GeneralManeger,&GmariaHit2Gen,actor->anime,target,"Gmaria::Hit2Gen")?4:5;
break;
case 4:break;  /* (GmariaHit2Gen moves it on) */
default:
if(g_gmariaAnime->wait<=frames){
SlgFreeAnimes(g_gmariaAnime->parts,(int)g_gmariaAnime->partCount);
SlgFreeAttackFx(g_gmariaAnime);
SlgSetActorState(actor,7);}
break;
}}
/* The special's hits: a hit mark on every target ("Gmaria::HitMart2%d"); when they are over, the attack goes on. */
void GmariaHit2Gen(SlgTask* task) {
void GmariaHitMark2(SlgTask*); void SlgEndTask(SlgTask*);
  extern signed char g_slgDamageCount; 
GmariaMark* data=(GmariaMark*)task->data[0];
switch(task->state) {
case 0:
task->children=GmariaStartTasks(task,&GmariaHitMark2,g_gmariaActor->anime,g_gmariaTarget,(int)g_slgDamageCount,"Gmaria::HitMart2");
data->pos.y=0; data->field_18=0; ++task->state;
case 1: if(!task->children) { task->field_10=0; ++task->state; } break;
default: ++g_gmariaActor->step; SlgEndTask(task);
}
}
/* Starts n of the attack's tasks ("name0" ...), numbered; returns how many started. */
int GmariaStartTasks(SlgTask* owner, void (*run)(SlgTask*), SlgAnime* from, SlgPoint* at, int n, const char* name) {  char buf[256]; int count=0; for(int i=0;i<n;++i) { wsprintfA(buf,"%s%d",name,i); SlgTask* r=GmariaStartTask(owner,run,from,at,buf); if(r) { r->arg=(char)i; ++count; } } return count; }
/* A hit mark on a target (the task's number picks it): after 30 frames, every 16 frames up to the 64th two sparks
   (one each way); when they are over it squeezes away (narrower and taller) and ends. */
void GmariaHitMark2(SlgTask* task) {
extern signed char g_slgDamageMembers[];void SlgMapPointToScreen(SlgPoint*,int*); int SlgPlayAnime(int,int,SlgAnime*,int); void SetAnimeBlink(int,int); void SlgMoveAnime(int,int*); void SlgScaleAnime(int,int*); void StopAnime(int*); void SlgEndTask(SlgTask*);
SlgPoint a; int b[2]; SlgAnime* s=task->sprite; GmariaMark* r=(GmariaMark*)task->data[0];
switch(task->state){
case 0:{ SlgActor* t=&g_slgState.actors[g_slgDamageMembers[task->arg]];
SlgMapPointToScreen(&a,&t->x); r->pos.x=a.x;r->pos.y=a.y;s->x=r->pos.x;s->y=r->pos.y;
s->depth=t->anime->depth+2;s->flags=1;
SlgPlayAnime(g_gmariaAnime->images2,5,s,4);
r->field_14=0;r->field_10=0;r->scaleY=0;r->scaleX=0; ++task->state;
SetAnimeBlink(s->handle,2);SlgMoveAnime(s->handle,&s->x);task->startTime=task->now;return;}
case 1:if(task->frames>=30){task->startTime=task->now;r->scaleX=0;++task->state;}break;
case 2:{int n=task->frames/16;if(r->scaleX<n){r->scaleX=n;task->children+=GmariaStartTasks(task,&GmariaSpark,g_gmariaActor->anime,g_gmariaTarget,2,task->name);}if(task->frames>=64)++task->state;break;}
case 3:if(!task->children){r->scaleX=65536;r->scaleY=65536;task->startTime=task->now;++task->state;}break;
case 4:{int elapsed=task->frames;r->scaleX=65536-elapsed*3276;r->scaleY=task->frames*6553+65536;if(r->scaleX<=0){++task->state;return;} b[0]=r->scaleX;b[1]=r->scaleY;SlgScaleAnime(s->handle,b);return;}
default:--task->owner->children;StopAnime(&s->handle);SlgEndTask(task);
}
}

/* A spark of a hit mark: 40 pixels to its left (odd numbers) or right, until its animation ends. */
void GmariaSpark(SlgTask* task) {
extern signed char g_slgDamageMembers[];void SlgMapPointToScreen(SlgPoint*,int*);int SlgPlayAnime(int,int,SlgAnime*,int);void StopAnime(int*);void SlgEndTask(SlgTask*);int IsAnimeFinished(int);
SlgPoint a;SlgAnime* s=task->sprite;GmariaMark* r=(GmariaMark*)task->data[0];
switch(task->state){
case 0:{
int index=g_slgDamageMembers[task->owner->arg];
SlgActor* t=&g_slgState.actors[index];
s->depth=t->anime->depth-10;s->flags=1;
r->pos.y=((GmariaMark*)task->owner->data[0])->scaleX;
r->field_18=(short)((GmariaMark*)task->owner->data[0])->scaleY;
SlgMapPointToScreen(&a,&t->x);
s->x=a.x+((task->arg&1)?-0x280000:0x280000);
s->y=a.y;
s->depth=t->anime->depth-2;
if(!(task->arg&1))SlgPlayAnime(g_gmariaAnime->images2,7,s,4);
else SlgPlayAnime(g_gmariaAnime->images2,8,s,4);
++task->state;
}
case 1:if(IsAnimeFinished(s->handle))++task->state;break;
case 2:--task->owner->children;StopAnime(&s->handle);SlgEndTask(task);break;
}
}

/* Loads the special's flash: the picture (plane 12's image 1) and a white screen, as sprites. */
void GmariaLoadFlash(SlgActor* actor) { int SlgLoadAttackBg(...); int SlgLoadAttackBgRect(...); int GetSurface(int); int NewSpriteFromSurface(...); int PaintRect(...); void func_0046BC00();  RECT r; SlgLoadAttackBg(actor,0,4); g_gmariaPicture=0; if(SlgLoadAttackBgRect(actor,1,12,&r)) g_gmariaPicture=NewSpriteFromSurface(0,0,GetSurface(12),&r,0); ((int (__stdcall *)(RECT*,int,int,int,int))SetRect)(&r,0,0,640,480); PaintRect(12,0xffffff,r,0); g_gmariaFlash=NewSpriteFromSurface(0,0,GetSurface(12),&r,0); func_0046BC00(); }

/* The flash: the white screen every other frame, the picture for 2 frames of every 8, until the special ends it. */
void GmariaPikaPika(SlgTask* task){
int RemoveSprBufVar(...),FreeSpriteVar(...),SlgPutSprite(...),SetRedraw(...);void SlgEndTask(SlgTask*);
extern char D_0053C950;
switch(task->state){
case 0:g_gmariaFlashDone=0;g_gmariaPictureShown=0;g_gmariaFlashShown=0;g_gmariaFlashes=0;task->startTime=task->now;++task->state;break;
case 1:
RemoveSprBufVar(&g_gmariaFlashShown);
if(task->frames&2)g_gmariaFlashShown=SlgPutSprite(&D_0053C950,g_gmariaFlash,0,0,4,0,511,0);
if(task->frames%8>=2)RemoveSprBufVar(&g_gmariaPictureShown);
if(task->frames/8>g_gmariaFlashes){g_gmariaFlashes=task->frames/8;RemoveSprBufVar(&g_gmariaPictureShown);g_gmariaPictureShown=SlgPutSprite(&D_0053C950,g_gmariaPicture,0,0,4,1,511,0);}
if(1==g_gmariaFlashDone)++task->state;
SetRedraw(4,1);break;
default:RemoveSprBufVar(&g_gmariaFlashShown);RemoveSprBufVar(&g_gmariaPictureShown);FreeSpriteVar(&g_gmariaFlash);FreeSpriteVar(&g_gmariaPicture);SlgEndTask(task);
}
}
