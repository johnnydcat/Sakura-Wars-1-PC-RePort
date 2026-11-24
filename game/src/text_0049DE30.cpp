/* 4 functions from 0x0049DE30 to 0x0049E270: one of the game's original objects (KoumaM's effect; its .data from
   0x547A74: three animation tables, then its string). The attack of a Kouma (the Black Demon Society's steam
   robots), the game's "KoumaM": its body's two parts play their attack animation, an effect plays on each target, then the
   attack waits for the parts to end. */
#include "common.h"
#include <windows.h>
#include "slg.h"

extern signed char g_slgDamageMembers[];    /* the targets' actors (their indices in g_slgState.actors) */

int GetGameTime(...);
SlgAttackAnime* SlgNewAttackFx(SlgActor*);
void SlgFindDamageMembers();
void SlgNewAnimes(SlgAnime** parts, SlgAnime* from, int count);
void SlgStartFxParts(SlgAnime** parts, char* motion, int count, char facing, SlgAttackAnime* anime, int flags);
void SetAnimeLoop(int, int);
short SlgCountFxParts(SlgPoint*, SlgAttackAnime*);
void SlgFreeAnimes(SlgAnime** parts, int count);
void SlgFreeAttackFx(SlgAttackAnime*);
void SlgSetActorState(SlgActor*, int);
SlgTask* SlgStartTask(...);
int GeneralManeger(...);
void SlgEndTask(SlgTask*);
void SlgMapPointToScreen(SlgPoint*, int*);
int SlgLoadUnitImages(int, int);
int SlgPlayAnimeFlip(int images, int anime, SlgAnime*, int, int flip);
int IsAnimeFinished(int);
void EndAnimeVar(int*);
void SlgReleaseImages(int*);

/* The object's data, in the order the game has it (.data from 0x547A74, .bss from 0xAFADD4). */
/* the attack's two parts' animations, by the attack's kind (normal, critical, the others): SlgStartFxParts's tables, per part
   its animation facing down, facing up, then the z offsets */
char g_koumaMPartsNormal[8] = {1, 2, 0, 0, 1, 2, 0, 0};
char g_koumaMPartsCritical[8] = {0, 3, 0, 0, 0, 3, 0, 0};
char g_koumaMPartsSpecial[8] = {1, 2, 0, 0, 1, 2, 0, 0};
SlgActor* g_koumaMActor = 0;
int g_koumaMStart = 0;              /* when the parts ended (ms) */
SlgAttackAnime* g_koumaMAnime = 0;
SlgPoint* g_koumaMTarget = 0;
int D_00AFADE4[2] = {0}; /* (nothing refers to it by its address) */

SlgTask* KoumaMStartEffect(void (*run)(SlgTask*), SlgAnime* from, SlgPoint* at, char* name);

int KoumaMStartEffects(void (*run)(SlgTask*), SlgAnime* from, SlgPoint* at, int count);
void KoumaMEffect(SlgTask* task);

/* The attack (the attacks' table's entry, called every frame until SlgSetActorState ends it). */
void KoumaMAttack(SlgActor* actor, SlgPoint* target) {
 int now=GetGameTime();
 int elapsed=now>=g_koumaMStart ? now-g_koumaMStart : now-g_koumaMStart;  /* (both ways the same: the game's) */
 switch(actor->step) {
 case 0: g_koumaMAnime=SlgNewAttackFx(actor); if(g_koumaMAnime) ++actor->step; break;
 case 1:
  g_koumaMActor=actor; g_koumaMTarget=target;
  SlgFindDamageMembers();
  if(actor->unit.attackKind==ATTACK_NORMAL){
   g_koumaMAnime->partCount=2;
   SlgNewAnimes(g_koumaMAnime->parts,actor->anime,2);
   SlgStartFxParts(g_koumaMAnime->parts,g_koumaMPartsNormal,2,actor->facing,g_koumaMAnime,4);
   KoumaMStartEffects(KoumaMEffect,actor->anime,target,g_slgDamageCount);
  } else if(actor->unit.attackKind==ATTACK_CRITICAL){
   g_koumaMAnime->partCount=2;
   SlgNewAnimes(g_koumaMAnime->parts,actor->anime,2);
   SlgStartFxParts(g_koumaMAnime->parts,g_koumaMPartsCritical,2,actor->facing,g_koumaMAnime,4);
   KoumaMStartEffects(KoumaMEffect,actor->anime,target,g_slgDamageCount);
  } else {
   g_koumaMAnime->partCount=2;
   SlgNewAnimes(g_koumaMAnime->parts,actor->anime,2);
   SlgStartFxParts(g_koumaMAnime->parts,g_koumaMPartsSpecial,2,actor->facing,g_koumaMAnime,4);
  }
  g_koumaMAnime->parts[1]->flags=1;
  SetAnimeLoop(g_koumaMAnime->parts[1]->handle,0);
  g_koumaMAnime->wait=0;
  actor->step=2;
 case 2: if(SlgCountFxParts(target,g_koumaMAnime)==0) { g_koumaMStart=now; actor->step=3; } break;
 default: if(g_koumaMAnime->wait<=elapsed*60/1000) { SlgFreeAnimes(g_koumaMAnime->parts,g_koumaMAnime->partCount); SlgFreeAttackFx(g_koumaMAnime); SlgSetActorState(actor,7); } break;
 }
}

/* Starts an effect task ("KoumaM::Effect0" ...) per target; returns how many started. */
int KoumaMStartEffects(void (*run)(SlgTask*), SlgAnime* from, SlgPoint* at, int count)
{
  char name[256];
  int started = 0;
  int i;

  for (i = 0; i < count; i = i + 1) {
    wsprintfA(name, "KoumaM::Effect%d", i);
    SlgTask* task = KoumaMStartEffect(run, from, at, name);
    if (task != 0) {
      task->arg = (char)i;
      started = started + 1;
    }
  }
  return started;
}

/* Starts one effect task at the target, drawn just in front of the attacker (its sprite's z). */
SlgTask* KoumaMStartEffect(void (*run)(SlgTask*), SlgAnime* from, SlgPoint* at, char* name)
{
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

/* An effect task: on its target (the task's number picks it), animation 4/5 (critical: 6/7) facing down/up, drawn
   10 in front of the target; ends with its animation. */
void KoumaMEffect(SlgTask* task)
{
 SlgPoint at; SlgAnime* s=task->sprite;
 switch(task->state) {
 case 0: {
 SlgActor *target=&g_slgState.actors[g_slgDamageMembers[task->arg]];
 SlgMapPointToScreen(&at,&target->x);
 s->x=at.x; s->y=at.y;
 SlgAnime* q=target->anime; short z=q->depth-10;
 s->depth=z; s->flags=1;
 SlgActor *g=g_koumaMActor; int h=SlgLoadUnitImages(g->unitType,6);
 s->resource=h;
 if(g_koumaMActor->unit.attackKind==ATTACK_CRITICAL) {
 switch(g_koumaMActor->facing) {
 case FACING_DOWN_RIGHT: s->handle=SlgPlayAnimeFlip(h,6,s,4,0); break;
 case FACING_DOWN_LEFT: s->handle=SlgPlayAnimeFlip(h,6,s,4,16); break;
 case FACING_UP_RIGHT: s->handle=SlgPlayAnimeFlip(h,7,s,4,0); break;
 case FACING_UP_LEFT: s->handle=SlgPlayAnimeFlip(h,7,s,4,16); break;
 }
 }else{
 switch(g_koumaMActor->facing) {
 case FACING_DOWN_RIGHT: s->handle=SlgPlayAnimeFlip(h,4,s,4,0); break;
 case FACING_DOWN_LEFT: s->handle=SlgPlayAnimeFlip(h,4,s,4,16); break;
 case FACING_UP_RIGHT: s->handle=SlgPlayAnimeFlip(h,5,s,4,0); break;
 case FACING_UP_LEFT: s->handle=SlgPlayAnimeFlip(h,5,s,4,16); break;
 }}
 ++task->state;
 }
 case 1:
 if(IsAnimeFinished(s->handle)) {
 EndAnimeVar(&s->handle); SlgReleaseImages(&s->resource); SlgEndTask(task);
 }
 }
}
