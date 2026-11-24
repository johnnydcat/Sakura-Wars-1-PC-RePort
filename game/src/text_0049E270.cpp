/* 6 functions from 0x0049E270 to 0x0049EBD0: one of the game's original objects (WakijiF's effect; its .data from
   0x547AA0: six animation tables, then its string). The two attacks of a Wakiji, "WakijiF": the first only its
   parts' animations, the second with effects on the targets ("WakijiF::Effect%d"), in two waves. */
#include "common.h"
#include <windows.h>
#include "slg.h"

/* the parts' animations (see g_koumaMPartsNormal): the first attack's, normal and critical, then the critical's second
   motion, then the others' (one part); the second attack's three parts, by the kind (normal, critical, the others) */
char g_wakijiFParts[8] = {0, 2, 0, 0, 0, 2, 0, 0};
char g_wakijiFPartsCritical2[8] = {1, 3, 0, 0, 1, 3, 0, 0};
char g_wakijiFPartSpecial[4] = {0, 2, 0, 0};
char g_wakijiF2PartsNormal[12] = {0, 2, 0, 0, 0, 2, 0, 0, 1, 3, 0, 0};
char g_wakijiF2PartsCritical[12] = {1, 3, 0, 0, 4, 6, 0, 0, 5, 7, 0, 0};
char g_wakijiF2PartsSpecial[12] = {0, 2, 0, 0, 0, 2, 0, 0, 1, 3, 0, 0};
int g_wakijiFStart = 0;
SlgAttackAnime* g_wakijiFAnime = 0;
int D_00AFADF4[2] = {0}; /* (nothing refers to it by its address) */
SlgActor* g_wakijiF2Actor = 0;
int g_wakijiF2Effects1 = 0;         /* the first wave's effects still running */
SlgAttackAnime* g_wakijiF2Anime = 0;
SlgPoint* g_wakijiF2Target = 0;
int g_wakijiF2Effects2 = 0;         /* the second wave's */
int g_wakijiF2Start = 0;
int D_00AFAE14[2] = {0}; /* (nothing refers to it by its address) */


SlgTask* WakijiFStartEffect(void (*run)(SlgTask*), SlgAnime* from, SlgPoint* at, char* name);



/* The first attack: the parts' animations (critical: a second motion after the first), then no wait. */
void WakijiFAttack(SlgActor* actor,SlgPoint* target){

int GetGameTime(...);SlgAttackAnime* SlgNewAttackFx(SlgActor*);void SlgFindDamageMembers();void SlgNewAnimes(SlgAnime**,SlgAnime*,int);void SetAnimeLoop(int,int);void SlgFreeAnimes(SlgAnime**,int);void SlgFreeAttackFx(SlgAttackAnime*);void SlgSetActorState(SlgActor*,int);
void SlgStartFxParts(SlgAnime**,void*,int,char,SlgAttackAnime*,int);short SlgCountFxParts(SlgPoint*,SlgAttackAnime*);
int now=GetGameTime();int elapsed=now>=g_wakijiFStart?now-g_wakijiFStart:now-g_wakijiFStart;int frames=elapsed*60/1000;
switch(actor->step){
case 0:g_wakijiFAnime=SlgNewAttackFx(actor);if(g_wakijiFAnime)++actor->step;break;
case 1:SlgFindDamageMembers();
if(actor->unit.attackKind==ATTACK_NORMAL||actor->unit.attackKind==ATTACK_CRITICAL){
g_wakijiFAnime->partCount=2;SlgNewAnimes(g_wakijiFAnime->parts,actor->anime,2);
SlgStartFxParts(g_wakijiFAnime->parts,g_wakijiFParts,2,actor->facing,g_wakijiFAnime,4);
g_wakijiFAnime->parts[1]->flags=1;SetAnimeLoop(g_wakijiFAnime->parts[1]->handle,0);
}else{
g_wakijiFAnime->partCount=1;SlgNewAnimes(g_wakijiFAnime->parts,actor->anime,1);SlgStartFxParts(g_wakijiFAnime->parts,g_wakijiFPartSpecial,1,actor->facing,g_wakijiFAnime,4);
}
g_wakijiFAnime->wait=0;actor->step=2;
case 2:if(!SlgCountFxParts(target,g_wakijiFAnime)){
if(actor->unit.attackKind==ATTACK_CRITICAL){g_wakijiFAnime->partCount=2;SlgStartFxParts(g_wakijiFAnime->parts,g_wakijiFPartsCritical2,2,actor->facing,g_wakijiFAnime,4);g_wakijiFAnime->parts[1]->flags=1;SetAnimeLoop(g_wakijiFAnime->parts[1]->handle,0);g_wakijiFAnime->parts[1]->timer=0;g_wakijiFAnime->parts[1]->userState=0;actor->step=3;return;}
goto done;}break;
case 3:if(SlgCountFxParts(target,g_wakijiFAnime))return;
done:actor->step=4;g_wakijiFStart=now;return;
default:if(g_wakijiFAnime->wait<=frames){SlgFreeAnimes(g_wakijiFAnime->parts,(int)g_wakijiFAnime->partCount);SlgFreeAttackFx(g_wakijiFAnime);SlgSetActorState(actor,7);}
}}

/* The second attack: three parts; at a frame (critical: three waves, at frames 144, 162 and 180) an effect on each
   target, then after those (but for the other variants) a second effect on each; then 30 frames' wait. */
void WakijiFAttack2(SlgActor *actor, SlgPoint* target) {
int GetGameTime(...); SlgAttackAnime* SlgNewAttackFx(SlgActor*); void SlgFindDamageMembers(); void SlgNewAnimes(SlgAnime**,SlgAnime*,int); void SlgPlayAnimeOnce(int*); int WakijiFStartEffects(void (*)(SlgTask*),SlgAnime*,SlgPoint*,int); void SlgFreeAnimes(SlgAnime**,int); void SlgFreeAttackFx(SlgAttackAnime*); void SlgSetActorState(SlgActor*,int);
void SlgStartFxParts(SlgAnime**, char*, int, char, SlgAttackAnime*, int);
void WakijiFEffect1(SlgTask*);
 
void WakijiFEffect2(SlgTask*);
int now = GetGameTime();
int elapsed = now >= g_wakijiF2Start ? now - g_wakijiF2Start : now - g_wakijiF2Start;
int t = elapsed * 60 / 1000;
switch (actor->step) {
case 0:
  g_wakijiF2Anime = SlgNewAttackFx(actor);
  if (g_wakijiF2Anime) actor->step++;
  return;
case 1:
  g_wakijiF2Actor = actor;
  g_wakijiF2Target = target;
  SlgFindDamageMembers();
  if (actor->unit.attackKind == ATTACK_NORMAL) {
    g_wakijiF2Anime->partCount = 3;
    SlgNewAnimes(g_wakijiF2Anime->parts, actor->anime, 3);
    g_wakijiF2Anime->parts[1]->depth += -4;
    g_wakijiF2Anime->parts[2]->depth += 4;
    SlgStartFxParts(g_wakijiF2Anime->parts, g_wakijiF2PartsNormal, 3, actor->facing, g_wakijiF2Anime, 4);
    g_wakijiF2Anime->pattern = 0;
  } else if (actor->unit.attackKind == ATTACK_CRITICAL) {
    g_wakijiF2Anime->partCount = 3;
    SlgNewAnimes(g_wakijiF2Anime->parts, actor->anime, 3);
    g_wakijiF2Anime->parts[1]->depth += -4;
    g_wakijiF2Anime->parts[2]->depth += 4;
    SlgStartFxParts(g_wakijiF2Anime->parts, g_wakijiF2PartsCritical, 3, actor->facing, g_wakijiF2Anime, 4);
    g_wakijiF2Anime->pattern = 1;
  } else {
    g_wakijiF2Anime->partCount = 3;
    SlgNewAnimes(g_wakijiF2Anime->parts, actor->anime, 3);
    g_wakijiF2Anime->parts[1]->depth += -4;
    g_wakijiF2Anime->parts[2]->depth += 4;
    SlgStartFxParts(g_wakijiF2Anime->parts, g_wakijiF2PartsSpecial, 3, actor->facing, g_wakijiF2Anime, 4);
    g_wakijiF2Anime->pattern = 2;
  }
  g_wakijiF2Anime->parts[1]->flags = 1;
  g_wakijiF2Anime->parts[2]->flags = 1;
  SlgPlayAnimeOnce(&g_wakijiF2Anime->parts[1]->handle);
  SlgPlayAnimeOnce(&g_wakijiF2Anime->parts[2]->handle);
  g_wakijiF2Anime->wait = 0;   /* (here the count of waves started) */
  g_wakijiF2Start = now;
  g_wakijiF2Effects1 = 0;
  g_wakijiF2Effects2 = 0;
  actor->step = 2;
  return;
case 2:
  switch (g_wakijiF2Anime->pattern) {
  case 1:
    if (t >= 144 && g_wakijiF2Anime->wait == 0) {
      g_wakijiF2Effects1 = WakijiFStartEffects(WakijiFEffect1, actor->anime, target, (int)g_slgDamageCount);
      g_wakijiF2Anime->wait++;
      return;
    }
    if (t >= 162 && g_wakijiF2Anime->wait == 1) {
      g_wakijiF2Effects1 += WakijiFStartEffects(WakijiFEffect1, actor->anime, target, (int)g_slgDamageCount);
      g_wakijiF2Anime->wait++;
      return;
    }
    if (t >= 180 && g_wakijiF2Anime->wait == 2) {
      g_wakijiF2Effects1 += WakijiFStartEffects(WakijiFEffect1, actor->anime, target, (int)g_slgDamageCount);
      actor->step = 3;
    }
    return;
  case 0:
  case 2:
    if (t >= 54) {
      g_wakijiF2Effects1 = WakijiFStartEffects(WakijiFEffect1, actor->anime, target, (int)g_slgDamageCount);
      actor->step = 3;
    }
    return;
  }
  return;
case 3:
  if (g_wakijiF2Effects1 == 0) actor->step = 4;
  return;
case 4:
  if (g_wakijiF2Anime->pattern == 2) {
    g_wakijiF2Anime->wait = 30;
    g_wakijiF2Start = now;
    actor->step = 6;
    return;
  }
  g_wakijiF2Effects2 = WakijiFStartEffects(&WakijiFEffect2, actor->anime, target, (int)g_slgDamageCount);
  g_wakijiF2Anime->wait = 30;
  g_wakijiF2Start = now;
  actor->step = 5;
  return;
case 5:
  if (g_wakijiF2Effects2 == 0) actor->step = 6;
  return;
default:
  if (g_wakijiF2Anime->wait <= t) {
    SlgFreeAnimes(g_wakijiF2Anime->parts, (int)g_wakijiF2Anime->partCount);
    SlgFreeAttackFx(g_wakijiF2Anime);
    SlgSetActorState(actor, 7);
  }
}
}
/* Starts an effect task ("WakijiF::Effect0" ...) per target; returns how many started. */
int WakijiFStartEffects(void (*run)(SlgTask*), SlgAnime* from, SlgPoint* at, int count)
{
char name[256]; int started=0; int i;
for(i=0;i<count;i=i+1){
wsprintfA(name,"WakijiF::Effect%d",i);
SlgTask* task=WakijiFStartEffect(run,from,at,name);
if(task!=0){task->arg=(char)i;started=started+1;}
}
return started;
}

/* Starts one effect task at the target, drawn at the attacker's z. */
SlgTask* WakijiFStartEffect(void (*run)(SlgTask*), SlgAnime* from, SlgPoint* at, char* name)
{
  SlgTask* SlgStartTask(...);
  int GeneralManeger(...);
  void SlgEndTask(SlgTask*);
  SlgTask* task = SlgStartTask(&GeneralManeger, run, name);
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
/* The second attack's effects on a target (the task's number picks it), 10 in front of it: the first wave's
   animation 8 (critical: 10), the second's 9 (11), of the attack's second image set. */
void WakijiFEffect1(SlgTask* task){
 extern signed char g_slgDamageMembers[]; void SlgMapPointToScreen(SlgPoint*,int*);int SlgPlayAnime(int,int,SlgAnime*,int);int IsAnimeFinished(int);void EndAnimeVar(int*);void SlgEndTask(SlgTask*);
 SlgPoint at;SlgAnime* s=task->sprite;
 switch((int)task->state){
 case 0:{SlgActor* target=&g_slgState.actors[g_slgDamageMembers[task->arg]];
 SlgMapPointToScreen(&at,&target->x);s->x=at.x;s->y=at.y;
 s->depth=target->anime->depth-10;s->flags=1;
 if(g_wakijiF2Actor->unit.attackKind==ATTACK_CRITICAL)s->handle=SlgPlayAnime(g_wakijiF2Anime->images2,10,s,4);
 else s->handle=SlgPlayAnime(g_wakijiF2Anime->images2,8,s,4);
 ++task->state;}
 case 1:if(IsAnimeFinished(s->handle)){--g_wakijiF2Effects1;EndAnimeVar(&s->handle);SlgEndTask(task);}break;
 }
}

void WakijiFEffect2(SlgTask* task){
 extern signed char g_slgDamageMembers[]; void SlgMapPointToScreen(SlgPoint*,int*);int SlgPlayAnime(int,int,SlgAnime*,int);int IsAnimeFinished(int);void EndAnimeVar(int*);void SlgEndTask(SlgTask*);
 SlgPoint at;SlgAnime* s=task->sprite;
 switch((int)task->state){
 case 0:{SlgActor* target=&g_slgState.actors[g_slgDamageMembers[task->arg]];
 SlgMapPointToScreen(&at,&target->x);s->x=at.x;s->y=at.y;
 s->depth=target->anime->depth-10;s->flags=1;
 if(g_wakijiF2Actor->unit.attackKind==ATTACK_CRITICAL)s->handle=SlgPlayAnime(g_wakijiF2Anime->images2,11,s,4);
 else s->handle=SlgPlayAnime(g_wakijiF2Anime->images2,9,s,4);
 ++task->state;}
 case 1:if(IsAnimeFinished(s->handle)){--g_wakijiF2Effects2;EndAnimeVar(&s->handle);SlgEndTask(task);}break;
 }
}
