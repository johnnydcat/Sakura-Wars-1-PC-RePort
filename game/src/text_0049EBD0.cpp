/* 4 functions from 0x0049EBD0 to 0x0049EFC0: one of the game's original objects (WakijiM's effect; its .data from
   0x547AEC: three animation tables, then its string). The attack of a Wakiji (the demons' foot soldiers), the game's
   "WakijiM": as KoumaM's (text_0049DE30), its effects drawn from the attack's second image set. */
#include "common.h"
#include <windows.h>
#include "slg.h"

/* the attack's two parts' animations, by the actor's kind (normal, critical, the others; see g_koumaMPartsNormal) */
char g_wakijiMPartsNormal[8] = {0, 1, 0, 0, 0, 1, 0, 0};
char g_wakijiMPartsCritical[8] = {2, 3, 0, 0, 2, 3, 0, 0};
char g_wakijiMPartsSpecial[8] = {0, 1, 0, 0, 0, 1, 0, 0};
SlgActor* g_wakijiMActor = 0;
int g_wakijiMStart = 0;             /* when the parts ended (ms) */
SlgAttackAnime* g_wakijiMAnime = 0;
SlgPoint* g_wakijiMTarget = 0;
int D_00AFAE2C[2] = {0}; /* (nothing refers to it by its address) */


SlgTask* WakijiMStartEffect(void (*run)(SlgTask*), SlgAnime* from, SlgPoint* at, char* name);

int WakijiMStartEffects(void (*run)(SlgTask*), SlgAnime* from, SlgPoint* at, int count);
void WakijiMEffect(SlgTask* task);

/* The attack (the attacks' table's entry, called every frame until SlgSetActorState ends it). */
void WakijiMAttack(SlgActor* actor, SlgPoint* target) {
 int GetGameTime(...); SlgAttackAnime* SlgNewAttackFx(SlgActor*); void SlgNewAnimes(SlgAnime**,SlgAnime*,int);
 void SlgStartFxParts(SlgAnime**,char*,int,char,SlgAttackAnime*,int); void SetAnimeLoop(int,int); void SlgFindDamageMembers();
 void SlgFreeAnimes(SlgAnime**,int); void SlgFreeAttackFx(SlgAttackAnime*); void SlgSetActorState(SlgActor*,int);
 short SlgCountFxParts(SlgPoint*,SlgAttackAnime*);
    extern signed char g_slgDamageCount;  /* the number of targets */
 int now=GetGameTime();
 int elapsed=now>=g_wakijiMStart ? now-g_wakijiMStart : now-g_wakijiMStart;  /* (both ways the same: the game's) */
 switch(actor->step) {
 case 0: g_wakijiMAnime=SlgNewAttackFx(actor); if(g_wakijiMAnime) ++actor->step; break;
 case 1:
  g_wakijiMActor=actor; g_wakijiMTarget=target;
  SlgFindDamageMembers();
  if(actor->unit.attackKind==ATTACK_NORMAL){
   g_wakijiMAnime->partCount=2;
   SlgNewAnimes(g_wakijiMAnime->parts,actor->anime,2);
   SlgStartFxParts(g_wakijiMAnime->parts,g_wakijiMPartsNormal,2,actor->facing,g_wakijiMAnime,4);
   WakijiMStartEffects(WakijiMEffect,actor->anime,target,g_slgDamageCount);
  } else if(actor->unit.attackKind==ATTACK_CRITICAL){
   g_wakijiMAnime->partCount=2;
   SlgNewAnimes(g_wakijiMAnime->parts,actor->anime,2);
   SlgStartFxParts(g_wakijiMAnime->parts,g_wakijiMPartsCritical,2,actor->facing,g_wakijiMAnime,4);
   WakijiMStartEffects(WakijiMEffect,actor->anime,target,g_slgDamageCount);
  } else {
   g_wakijiMAnime->partCount=2;
   SlgNewAnimes(g_wakijiMAnime->parts,actor->anime,2);
   SlgStartFxParts(g_wakijiMAnime->parts,g_wakijiMPartsSpecial,2,actor->facing,g_wakijiMAnime,4);
  }
  g_wakijiMAnime->parts[1]->flags=1;
  SetAnimeLoop(g_wakijiMAnime->parts[1]->handle,0);
  actor->step=2;
 case 2: if(SlgCountFxParts(target,g_wakijiMAnime)==0) { g_wakijiMAnime->wait=30; g_wakijiMStart=now; ++actor->step; } break;
 default: if(g_wakijiMAnime->wait<=elapsed*60/1000) { SlgFreeAnimes(g_wakijiMAnime->parts,g_wakijiMAnime->partCount); SlgFreeAttackFx(g_wakijiMAnime); SlgSetActorState(actor,7); } break;
 }
}

/* Starts an effect task ("WakijiM::Effect0" ...) per target; returns how many started. */
int WakijiMStartEffects(void (*run)(SlgTask*), SlgAnime* from, SlgPoint* at, int count)
{
char name[256]; int started=0; int i;
for(i=0;i<count;i=i+1){
wsprintfA(name,"WakijiM::Effect%d",i);
SlgTask* task=WakijiMStartEffect(run,from,at,name);
if(task!=0){task->arg=(char)i;started=started+1;}
}
return started;
}

/* Starts one effect task at the target, drawn at the attacker's z. */
SlgTask* WakijiMStartEffect(void (*run)(SlgTask*), SlgAnime* from, SlgPoint* at, char* name)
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

/* An effect task: on its target (the task's number picks it), drawn 10 in front of it; the animation (of the
   attack's second image set) by the attack's kind and by the way the target faces; ends with its animation. */
void WakijiMEffect(SlgTask* task){extern signed char g_slgDamageMembers[];void SlgMapPointToScreen(SlgPoint*,int*);int SlgPlayAnime(int,int,SlgAnime*,int);int IsAnimeFinished(int);void EndAnimeVar(int*);void SlgEndTask(SlgTask*);
SlgPoint at;SlgAnime* s=task->sprite;SlgActor* target=&g_slgState.actors[g_slgDamageMembers[task->arg]];
switch(task->state){
case 0:{SlgMapPointToScreen(&at,&target->x);s->x=at.x;s->y=at.y;s->depth=target->anime->depth-10;s->flags=1;
if(g_wakijiMActor->unit.attackKind==ATTACK_CRITICAL){if(target->facing==FACING_DOWN_RIGHT||target->facing==FACING_DOWN_LEFT)s->handle=SlgPlayAnime(g_wakijiMAnime->images2,5,s,4);else s->handle=SlgPlayAnime(g_wakijiMAnime->images2,7,s,4);}
else{if(target->facing==FACING_DOWN_RIGHT||target->facing==FACING_DOWN_LEFT)s->handle=SlgPlayAnime(g_wakijiMAnime->images2,4,s,4);else s->handle=SlgPlayAnime(g_wakijiMAnime->images2,6,s,4);}
++task->state;}
case 1:if(IsAnimeFinished(s->handle)){EndAnimeVar(&s->handle);SlgEndTask(task);}break;}}
