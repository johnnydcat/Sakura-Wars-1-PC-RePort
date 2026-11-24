/* 64 functions from 0x0048A830 to 0x0048D6E0: one of the game's original objects (the map units' actions: seven
   kinds' handler tables and motion tables, then the Kouma effects' strings; no string boundary or .bss order splits
   it).

   The bosses' and the Kouma's units on the battle map: an actor's handler (region E's table at 0x545BAC, by the unit,
   SlgActor::attack) runs its action (SlgActor::action) through its kind's table of 16 handlers, as
   SlgRunAction does for the others with the common ones (SlgUnitIdle ...: region E's). The kinds, by the unit
   (UNITANM.TAB's names):
     Karin (28 KARIN, 29 HYOJIN, 30 SHIDEN), Amateras (26 AMATERAS, 27 AMATERAS2), Kujaku (25 KUJYAKU),
     Ginkaku (24 GINKAKU), Soukaku (23 SOUKAKU), the Samurai (21 KAGE, 22 SAMURAI), Kamui (20 KAMUI, 31 KAMUI_A,
     32 KAMUI2), the Kouma (17 KAGIZUME, 18 EKISYA, 19 SANDAN and the SEIMAJO_ ones, 48-50).
   The actions, by the common handlers: 0 idle, 1 walk, 2 stop, 3 start walking, 4 stand, 5 the attack's start,
   6 the attack, 7 the attack's end, 8 stand still, 9 damage, 10 jump (to the next cell, up or down), 11-13 unclear,
   15 destroyed. Most bosses have a second sprite (SlgActor::sprite2, their *MakeSprites), some a third (an
   effect); a handler keeps where it is in its body's sprite's state. */
#include "common.h"

#include <string.h>
#include <windows.h>
#include <stdlib.h>
#include "slg.h"
extern int D_00AFE200;              /* 1 once a boss's sprites are made */

/* A motion and its flip (16: drawn mirrored), by the facing: the tables of the damage and attack handlers
   (SlgActorDamaged, func_00474CE0). */
struct UnitMotion { short motion, flip; };

/* An action's handler: called every frame with the actor and where it is drawn. */
typedef void (*SlgActionHandler)(SlgActor* actor, SlgPoint* at);

/* The object's data, in the order the game has it. */
void KarinIdle(SlgActor* actor, SlgPoint* at);
void SlgUnitWalk(SlgActor*, SlgPoint*);
void KarinStand(SlgActor* actor, SlgPoint* at);
void func_004850B0(SlgActor*, SlgPoint*);
void KarinAttackStart(SlgActor* actor, SlgPoint* at);
void SlgAttackAction6(SlgActor*, SlgPoint*);
void KarinAttackEnd(SlgActor* actor, SlgPoint* at);
void KarinDamage(SlgActor* actor, SlgPoint* at);
void KarinJump(SlgActor* actor, SlgPoint* at);
void func_004854B0(SlgActor*, SlgPoint*);
void func_00485560(SlgActor*, SlgPoint*);
void func_00485610(SlgActor*, SlgPoint*);
void KarinDestroyed(SlgActor* actor, SlgPoint* at);
void AmaterasIdle(SlgActor* actor, SlgPoint* at);
void AmaterasStand(SlgActor* actor, SlgPoint* at);
void AmaterasAttackStart(SlgActor* actor, SlgPoint* at);
void AmaterasAttackEnd(SlgActor* actor, SlgPoint* at);
void AmaterasDamage(SlgActor* actor, SlgPoint* at);
void AmaterasDestroyed(SlgActor* actor, SlgPoint* at);
void KujakuIdle(SlgActor* actor, SlgPoint* at);
void KujakuStand(SlgActor* actor, SlgPoint* at);
void KujakuWalkStart(SlgActor* actor, SlgPoint* at);
void KujakuAttackStart(SlgActor* actor, SlgPoint* at);
void KujakuAttackEnd(SlgActor* actor, SlgPoint* at);
void KujakuDamage(SlgActor* actor, SlgPoint* at);
void KujakuDestroyed(SlgActor* actor, SlgPoint* at);
void GinkakuIdle(SlgActor* actor, SlgPoint* at);
void GinkakuStand(SlgActor* actor, SlgPoint* at);
void GinkakuAttackStart(SlgActor* actor, SlgPoint* at);
void GinkakuAttackEnd(SlgActor* actor, SlgPoint* at);
void GinkakuDamage(SlgActor* actor, SlgPoint* at);
void GinkakuDestroyed(SlgActor* actor, SlgPoint* at);
void SoukakuIdle(SlgActor* actor, SlgPoint* at);
void SoukakuStand(SlgActor* actor, SlgPoint* at);
void SlgUnitWalkEnd(SlgActor*, SlgPoint*);
void SoukakuAttackStart(SlgActor* actor, SlgPoint* at);
void SoukakuAttackEnd(SlgActor* actor, SlgPoint* at);
void SoukakuDamage(SlgActor* actor, SlgPoint* at);
void SoukakuDestroyed(SlgActor* actor, SlgPoint* at);
void SlgUnitIdle(SlgActor*, SlgPoint*);
void func_00485040(SlgActor*, SlgPoint*);
void SamuraiAttackStart(SlgActor* actor, SlgPoint* at);
void SamuraiUnitAttack(SlgActor* actor, SlgPoint* at);
void SlgAttackAction7(SlgActor*, SlgPoint*);
void func_00485460(SlgActor*, SlgPoint*);
void SlgUnitHit(SlgActor*, SlgPoint*);
void SlgUnitClimb(SlgActor*, SlgPoint*);
void SamuraiDestroyed(SlgActor* actor, SlgPoint* at);
void KamuiStand(SlgActor* actor, SlgPoint* at);
void SlgAttackAction5(SlgActor*, SlgPoint*);
void KamuiUnitDamage(SlgActor* actor, SlgPoint* at);
void KamuiJump(SlgActor* actor, SlgPoint* at);
void KamuiDestroyed(SlgActor* actor, SlgPoint* at);
void KoumaIdle(SlgActor* actor, SlgPoint* at);
void KoumaWalk(SlgActor* actor, SlgPoint* at);
void KoumaLand(SlgActor* actor, SlgPoint* at);
void KoumaStand(SlgActor* actor, SlgPoint* at);
void KoumaDamage(SlgActor* actor, SlgPoint* at);
void KoumaClimb(SlgActor* actor, SlgPoint* at);
void ActKoumaDead(SlgActor*, SlgPoint*);

/* Karin's (KARIN, HYOJIN, SHIDEN): by the facing, the body's idle motion, its part's and the part's z (from the
   body's); the same for standing; the damage motions (normal, critical); the attack's start and end motions; the
   actions' handlers. */
unsigned char g_karinIdleMotions[4] = {3, 2, 2, 3};
unsigned char g_karinIdlePartMotions[4] = {1, 0, 0, 1};
short g_karinIdlePartZ[4] = {-1, 1, 1, -1};
unsigned char g_karinStandMotions[4] = {3, 2, 2, 3};
unsigned char g_karinStandPartMotions[4] = {1, 0, 0, 1};
short g_karinStandPartZ[4] = {-1, 1, 1, -1};
UnitMotion g_karinHitMotions[4] = {{13, 0}, {12, 0}, {12, 16}, {13, 16}};
UnitMotion g_karinCriticalHitMotions[4] = {{11, 0}, {10, 0}, {10, 16}, {11, 16}};
UnitMotion g_karinAttackMotions[4] = {{3, 0}, {2, 0}, {2, 16}, {3, 16}};
SlgActionHandler g_karinActions[16] = {KarinIdle, SlgUnitWalk, KarinStand, func_004850B0, KarinStand, KarinAttackStart, SlgAttackAction6, KarinAttackEnd, KarinStand, KarinDamage, KarinJump, func_004854B0, func_00485560, func_00485610, 0, KarinDestroyed};
/* Amateras's (AMATERAS, AMATERAS2): the same */
unsigned short g_amaterasIdleMotions[4] = {3, 2, 2, 3};
unsigned char g_amaterasIdlePartMotions[4] = {1, 0, 0, 1};
short g_amaterasIdlePartZ[4] = {-1, 1, 1, -1};
unsigned char g_amaterasStandMotions[4] = {10, 9, 9, 10};
unsigned char g_amaterasStandPartMotions[4] = {3, 2, 2, 3};
short g_amaterasStandPartZ[4] = {-1, 1, 1, -1};
UnitMotion g_amaterasHitMotions[4] = {{7, 0}, {6, 0}, {6, 16}, {7, 16}};
UnitMotion g_amaterasCriticalHitMotions[4] = {{5, 0}, {4, 0}, {4, 16}, {5, 16}};
UnitMotion g_amaterasAttackMotions[4] = {{3, 0}, {2, 0}, {2, 16}, {3, 16}};
SlgActionHandler g_amaterasActions[16] = {AmaterasIdle, SlgUnitWalk, AmaterasStand, func_004850B0, AmaterasStand, AmaterasAttackStart, SlgAttackAction6, AmaterasAttackEnd, AmaterasIdle, AmaterasDamage, 0, func_004854B0, func_00485560, func_00485610, 0, AmaterasDestroyed};
/* Kujaku's: the same, with an effect (its motion and z) when idle facing down, and the walk's start (its motions,
   and the frame of the body's animation that ends it) */
unsigned short g_kujakuIdleMotions[4] = {7, 6, 6, 7};
unsigned char g_kujakuIdlePartMotions[4] = {7, 6, 6, 7};
unsigned char g_kujakuIdleEffectMotions[4] = {8, 8, 8, 8};
short g_kujakuIdlePartZ[4] = {-1, -1, -1, -1};
short g_kujakuIdleEffectZ[8] = {1, 1, 1, 1, 1, 0, 0, 1};   /* (its second four unclear: nothing reads them) */
unsigned char g_kujakuStandPartMotions[4] = {9, 10, 10, 9};
short g_kujakuStandPartZ[4] = {-1, 1, 1, -1};
unsigned short g_kujakuWalkMotions[4] = {1, 0, 0, 1};
unsigned char g_kujakuWalkPartMotions[4] = {1, 0, 0, 1};
short g_kujakuWalkPartZ[4] = {-1, 1, 1, -1};
unsigned short g_kujakuWalkFrames[4] = {10, 10, 10, 10};
UnitMotion g_kujakuHitMotions[4] = {{4, 0}, {2, 0}, {2, 16}, {4, 16}};
UnitMotion g_kujakuCriticalHitMotions[4] = {{5, 0}, {3, 0}, {3, 16}, {5, 16}};
UnitMotion g_kujakuAttackMotions[4] = {{7, 0}, {6, 0}, {6, 16}, {7, 16}};
SlgActionHandler g_kujakuActions[16] = {KujakuIdle, SlgUnitWalk, KujakuStand, KujakuWalkStart, KujakuStand, KujakuAttackStart, SlgAttackAction6, KujakuAttackEnd, KujakuIdle, KujakuDamage, 0, func_004854B0, func_00485560, func_00485610, 0, KujakuDestroyed};
/* Ginkaku's: the same, with an effect (its motion and z) idle and standing */
unsigned short g_ginkakuIdleMotions[4] = {3, 2, 2, 3};
unsigned char g_ginkakuIdlePartMotions[4] = {2, 0, 0, 2};
unsigned char g_ginkakuIdleEffectMotions[4] = {3, 1, 1, 3};
short g_ginkakuIdlePartZ[4] = {1, 1, 1, 1};
short g_ginkakuIdleEffectZ[4] = {-1, -1, -1, -1};
unsigned short g_ginkakuStandMotions[4] = {3, 2, 2, 3};
unsigned char g_ginkakuStandPartMotions[4] = {2, 0, 0, 2};
unsigned char g_ginkakuStandEffectMotions[4] = {3, 1, 1, 3};
short g_ginkakuStandPartZ[4] = {1, 1, 1, 1};
short g_ginkakuStandEffectZ[4] = {-1, -1, -1, -1};
UnitMotion g_ginkakuHitMotions[4] = {{7, 0}, {6, 0}, {6, 16}, {7, 16}};
UnitMotion g_ginkakuCriticalHitMotions[4] = {{5, 0}, {4, 0}, {4, 16}, {5, 16}};
UnitMotion g_ginkakuAttackMotions[4] = {{3, 0}, {2, 0}, {2, 16}, {3, 16}};
SlgActionHandler g_ginkakuActions[16] = {GinkakuIdle, SlgUnitWalk, GinkakuStand, func_004850B0, GinkakuStand, GinkakuAttackStart, SlgAttackAction6, GinkakuAttackEnd, GinkakuIdle, GinkakuDamage, 0, func_004854B0, func_00485560, func_00485610, 0, GinkakuDestroyed};
/* Soukaku's: as Karin's */
unsigned char g_soukakuIdleMotions[4] = {3, 2, 2, 3};
unsigned char g_soukakuIdlePartMotions[4] = {3, 2, 2, 3};
short g_soukakuIdlePartZ[4] = {-1, 1, 1, -1};
unsigned char g_soukakuStandMotions[4] = {3, 2, 2, 3};
unsigned char g_soukakuStandPartMotions[4] = {1, 0, 0, 1};
short g_soukakuStandPartZ[4] = {-1, 1, 1, -1};
UnitMotion g_soukakuHitMotions[4] = {{7, 0}, {6, 0}, {6, 16}, {7, 16}};
UnitMotion g_soukakuCriticalHitMotions[4] = {{5, 0}, {4, 0}, {4, 16}, {5, 16}};
UnitMotion g_soukakuAttackMotions[4] = {{3, 0}, {2, 0}, {2, 16}, {3, 16}};
SlgActionHandler g_soukakuActions[16] = {SoukakuIdle, SlgUnitWalk, SoukakuStand, func_004850B0, SlgUnitWalkEnd, SoukakuAttackStart, SlgAttackAction6, SoukakuAttackEnd, SoukakuIdle, SoukakuDamage, 0, func_004854B0, func_00485560, func_00485610, 0, SoukakuDestroyed};
/* the Samurai's (KAGE, SAMURAI): the common handlers but the attack's and being destroyed */
SlgActionHandler g_samuraiActions[16] = {SlgUnitIdle, SlgUnitWalk, func_00485040, func_004850B0, SlgUnitWalkEnd, SamuraiAttackStart, SamuraiUnitAttack, SlgAttackAction7, func_00485460, SlgUnitHit, SlgUnitClimb, func_004854B0, func_00485560, func_00485610, 0, SamuraiDestroyed};
/* Kamui's: its damage motions (both kinds), its handlers */
UnitMotion g_kamuiHitMotions[4] = {{11, 0}, {10, 0}, {10, 16}, {11, 16}};
SlgActionHandler g_kamuiActions[16] = {SlgUnitIdle, SlgUnitWalk, KamuiStand, func_004850B0, SlgUnitWalkEnd, SlgAttackAction5, SlgAttackAction6, SlgAttackAction7, func_00485460, KamuiUnitDamage, KamuiJump, func_004854B0, func_00485560, func_00485610, 0, KamuiDestroyed};
/* the Kouma's: their handlers, their damage motions (normal, critical) */
SlgActionHandler g_koumaActions[16] = {KoumaIdle, KoumaWalk, KoumaLand, func_004850B0, KoumaStand, SlgAttackAction5, SlgAttackAction6, SlgAttackAction7, func_00485460, KoumaDamage, KoumaClimb, func_004854B0, func_00485560, func_00485610, 0, ActKoumaDead};
UnitMotion g_koumaHitMotions[4] = {{8, 0}, {6, 0}, {6, 16}, {8, 16}};
UnitMotion g_koumaCriticalHitMotions[4] = {{9, 0}, {7, 0}, {7, 16}, {9, 16}};
/* Karin's state: D_00AF9D58 unclear (the *MakeSprites pass each kind's such buffer to SlgNewAnime, which doesn't
   use it); the jump (where to: the next cell's height; the gravity, the speed; their values and the height when the
   jump's part started, and when); the effect sprite; the idle wait (frames) */
char D_00AF9D58[12] = {0};
int g_karinJumpTarget = 0;
int g_karinJumpGravity = 0;
int g_karinJumpSpeed = 0;
SlgAnime* g_karinEffect = 0;
int D_00AF9D74 = 0; /* (nothing refers to it by its address) */
int g_karinJumpGravity0 = 0;
int g_karinJumpSpeed0 = 0;
int g_karinJumpHeight0 = 0;
int g_karinIdleWait = 0;
int g_karinJumpStart = 0;
int D_00AF9D8C[3] = {0}; /* (nothing refers to it by its address) */
unsigned char D_00AF9D98[12] = {0};
int g_amaterasIdleWait = 0;
int D_00AF9DA8[2] = {0}; /* (nothing refers to it by its address) */
int g_kujakuEffectShown = 0;
int D_00AF9DB4 = 0; /* (nothing refers to it by its address) */
char D_00AF9DB8[12] = {0};
SlgAnime* g_kujakuEffect = 0;
int g_kujakuIdleWait = 0;
int D_00AF9DCC[3] = {0}; /* (nothing refers to it by its address) */
SlgAnime* g_ginkakuEffect = 0;
int D_00AF9DDC = 0; /* (nothing refers to it by its address) */
char D_00AF9DE0[12] = {0};
int g_ginkakuIdleWait = 0;
int D_00AF9DF0[2] = {0}; /* (nothing refers to it by its address) */
unsigned char D_00AF9DF8[16] = {0};
int g_soukakuIdleWait = 0;
int D_00AF9E0C[2] = {0}; /* (nothing refers to it by its address) */
unsigned char g_samuraiAttacks[12] = {0};   /* [0]: the attacks started since the Samurai's sprite was reset */
/* Kamui's: its standing effects, the jump (as Karin's), its part's own animation (where it is, the wait) */
SlgAnime* g_kamuiStandEffect1 = 0;
int g_kamuiJumpStart = 0;
short g_kamuiPartStep[4] = {0};
char D_00AF9E30[16] = {0};
int g_kamuiJumpGravity = 0;
int g_kamuiJumpSpeed = 0;
int g_kamuiJumpTarget = 0;
int D_00AF9E4C = 0; /* (nothing refers to it by its address) */
int g_kamuiJumpGravity0 = 0;
int g_kamuiJumpSpeed0 = 0;
short g_kamuiPartWait = 0;
SlgAnime* g_kamuiStandEffect2 = 0;
int g_kamuiJumpHeight0 = 0;
int D_00AF9E64[3] = {0}; /* (nothing refers to it by its address) */
/* the Kouma's: the landing (its height then), the climb (when, from what height, how fast, to where), the
   effects' image set, the walk's hop (when) */
int g_koumaLandHeight = 0;
int g_koumaClimbStart = 0;
int D_00AF9E78 = 0; /* (nothing refers to it by its address) */
int g_koumaClimbHeight0 = 0;
int D_00AF9E80[70] = {0}; /* (nothing refers to it by its address) */
int g_koumaClimbSpeed = 0;
int D_00AF9F9C[128] = {0}; /* (nothing refers to it by its address) */
int g_koumaClimbTarget = 0;
int g_koumaLandStart = 0;
int g_koumaEffectImages = 0;
int g_koumaWalkStart = 0;
int D_00AFA1AC[69] = {0}; /* (nothing refers to it by its address) */
char D_00AFA2C0[1080] = {0};    /* unclear (func_0048D6C0 clears its first 256 bytes) */

/* Region E's (the SLG core's). */
void SlgTakeActorOffCell(SlgActor*);
int GetGameTime();                                    /* the time (ms) */
int SlgRand();                                    /* a random number */
void SlgSetAnimeBank(SlgAnime*, unsigned short motion);  /* sets a sprite's motion */
SlgAnime* SlgNewAnime(short motion, int flip, void* unused);    /* makes a map sprite */
void SlgSetAnimePos(SlgAnime*, SlgPoint* at);
int SlgFreeAnime(SlgAnime*);                          /* frees a map sprite */
void SlgSetAnimeFlags(SlgAnime*, unsigned char bits);     /* sets bits of its field_37 */
void SlgRestartActorAnime(SlgActor*, int);                 /* starts the body's motion */
void SlgStartActorEffect(SlgActor*, int);                 /* starts its part's */
void SlgPlayAnimeOnce(int* anime);
void SlgMoveAnime(int anime, SlgPoint* at);            /* draws an animation at */
int SlgPlayAnime(int images, int anime, SlgAnime*, int);
int SlgPlayAnimeFlip(int images, int anime, SlgAnime*, int, short flip);
int IsAnimeFinished(int anime);
void SlgSetActorState(SlgActor*, int action);          /* sets the actor's action */
void SlgSetEventFlag(int flag);                           /* sets an event flag */
int SlgGetEventFlag(int flag);                            /* tests one */
void func_00478F90(SlgPoint*);
void StartActorSmoke(SlgActor*, SlgPoint*);
void RunActorSmoke(SlgActor*, SlgPoint*);
void SlgActorDamaged(SlgActor*, SlgPoint*, UnitMotion* normal, UnitMotion* critical);    /* the damage */
void func_00474CE0(SlgActor*, SlgPoint*, UnitMotion*);  /* the attack's start */
void func_00474D30(SlgActor*, SlgPoint*, UnitMotion*);  /* its end */
void SlgPixelToCell(short* cell, int x, int y);          /* the map's cell at a point */
void SetAnimeSpeed(int anime, int speed);
extern int g_slgWalkFast;                                  /* unclear: the units move fast (4 times) */
                     /* the map's scroll */
void SlgEndTask(SlgTask*);

/* Idle (action 0): the body's and its part's idle motions, then a random wait (1 to 449 frames) and again. */
void KarinIdle(SlgActor* actor, SlgPoint* at) {
 switch(actor->anime->userState) {
 case 0:
  StartActorSmoke(actor,at);
  ++actor->anime->userState;
 case 1:
  SlgSetAnimeBank(actor->anime,g_karinIdleMotions[actor->facing]);
  actor->anime->flags=1;
  SlgRestartActorAnime(actor,4);
  actor->effect->bank=g_karinIdlePartMotions[actor->facing];
  actor->effect->flip=actor->anime->flip;
  actor->effect->flags=1;
  actor->effect->depth=g_karinIdlePartZ[actor->facing]+actor->anime->depth;
  SlgStartActorEffect(actor,4);
  SlgPlayAnimeOnce(&actor->effect->handle);
  g_karinIdleWait=((SlgRand()>>16)&0x1c0)+1;
  actor->effect->userStartTime=GetGameTime();
  ++actor->anime->userState;
 case 2: {
  int elapsed;
  SlgMoveAnime(actor->anime->handle,at);
  SlgMoveAnime(actor->effect->handle,at);
  RunActorSmoke(actor,at);
  /* (an unsigned comparison, both ways the same: the game's) */
  elapsed=(GetGameTime()<(unsigned)actor->effect->userStartTime ? GetGameTime()-actor->effect->userStartTime : GetGameTime()-actor->effect->userStartTime)*60/1000;
  if(g_karinIdleWait<=elapsed) --actor->anime->userState;
  break; }
 }
}

/* Stop, stand, stand still (actions 2, 4, 8): the standing motions once, then action 8. */
void KarinStand(SlgActor* actor, SlgPoint* at) {
switch(actor->anime->userState) {
case 0:
SlgSetAnimeBank(actor->anime,g_karinStandMotions[actor->facing]);
actor->anime->flags=1;
SlgRestartActorAnime(actor,4);
actor->effect->bank=g_karinStandPartMotions[actor->facing];
actor->effect->flip=actor->anime->flip;
actor->effect->flags=1;
actor->effect->depth=g_karinStandPartZ[actor->facing]+actor->anime->depth;
SlgStartActorEffect(actor,4);
SlgPlayAnimeOnce(&actor->effect->handle);
++actor->anime->userState;
case 1:
SlgMoveAnime(actor->anime->handle,at);
SlgMoveAnime(actor->effect->handle,at);
if(IsAnimeFinished(actor->anime->handle) && IsAnimeFinished(actor->effect->handle)) SlgSetActorState(actor,8);
break;
}
}

/* Damage (action 9); event flag 199 once it is over. */
void KarinDamage(SlgActor* actor, SlgPoint* at) { SlgActorDamaged(actor,at,g_karinHitMotions,g_karinCriticalHitMotions); if(!actor->state) SlgSetEventFlag(199); }

/* Jump (action 10) to the next cell along the facing: up (speed 5 pixels a frame, gravity 1/4) or down, the body
   moving at most a cell's width ahead of where it started; the landing's dust (the effect), then action 1. */
void KarinJump(SlgActor* actor, SlgPoint* at){
int now;int t,d,e;short pt[2];
now=GetGameTime();
t=(now<g_karinJumpStart?now-g_karinJumpStart:now-g_karinJumpStart)*60/1000;
switch(actor->anime->userState){
case 0:
pt[0]=actor->x>>16;pt[1]=actor->y>>16;
if(actor->facing!=FACING_UP_RIGHT&&actor->facing!=FACING_UP_LEFT){
SlgSetAnimeBank(actor->anime,4);
if(actor->facing==FACING_DOWN_RIGHT){pt[0]+=0x30;pt[1]+=0x18;}else{pt[0]-=0x30;pt[1]+=0x18;}
}else{
SlgSetAnimeBank(actor->anime,5);
if(actor->facing==FACING_UP_RIGHT)pt[0]+=0x30;else pt[0]-=0x30;
pt[1]-=0x18;
}
SlgPixelToCell(pt,pt[0],pt[1]);
g_karinJumpTarget=(((unsigned*)g_slgState.mapCells)[pt[1]*22+pt[0]]&0x1f)*0x300000;
g_karinJumpSpeed=g_karinJumpTarget<actor->height?0:0x50000;
g_karinJumpGravity=0x4000;
actor->flags|=0x200;
actor->anime->wait=1;
actor->anime->flags=1;
++actor->anime->userState;
SlgRestartActorAnime(actor,4);
if(g_slgWalkFast)SetAnimeSpeed(actor->anime->handle,0x400);
break;
case 1:
if(IsAnimeFinished(actor->anime->handle)){
if(actor->facing!=FACING_UP_RIGHT&&actor->facing!=FACING_UP_LEFT)SlgSetAnimeBank(actor->anime,6);else SlgSetAnimeBank(actor->anime,7);
actor->anime->wait=0;
++actor->anime->userState;
SlgRestartActorAnime(actor,4);
if(g_slgWalkFast)SetAnimeSpeed(actor->anime->handle,0x400);
actor->moveFrom[0]=actor->x;
actor->moveStart=now;
actor->moveFrom[1]=actor->y;
actor->moveFrom[2]=actor->lift;
actor->flags&=~0x200;
g_karinJumpStart=now;g_karinJumpGravity0=g_karinJumpGravity;g_karinJumpSpeed0=g_karinJumpSpeed;g_karinJumpHeight0=actor->height;
}
else ++actor->anime->wait;
break;
case 2:
e=actor->moveFrom[0];d=e-actor->x;
if(abs(d)>=0x300000){actor->flags|=0x200;actor->x=d>0?e-0x300000:e+0x300000;}
actor->height=g_karinJumpHeight0;g_karinJumpGravity=g_karinJumpGravity0;g_karinJumpSpeed=g_karinJumpSpeed0;
for(;t>0;t--){g_karinJumpSpeed-=g_karinJumpGravity;actor->height+=g_karinJumpSpeed;}
if(g_karinJumpSpeed>0)break;
++actor->anime->userState;
g_karinJumpStart=now;g_karinJumpGravity0=g_karinJumpGravity;g_karinJumpSpeed0=g_karinJumpSpeed;g_karinJumpHeight0=actor->height;
break;
case 3:
e=actor->moveFrom[0];d=e-actor->x;
if(abs(d)>=0x300000){actor->flags|=0x200;actor->x=d>0?e+-0x300000:e+0x300000;}
actor->height=g_karinJumpHeight0;g_karinJumpGravity=g_karinJumpGravity0;g_karinJumpSpeed=g_karinJumpSpeed0;
for(;t>0;t--){g_karinJumpSpeed-=g_karinJumpGravity;actor->height+=g_karinJumpSpeed;}
if(actor->height>g_karinJumpTarget)break;
if(actor->facing!=FACING_UP_RIGHT&&actor->facing!=FACING_UP_LEFT)SlgSetAnimeBank(actor->anime,8);else SlgSetAnimeBank(actor->anime,9);
SlgRestartActorAnime(actor,4);
if(g_slgWalkFast)SetAnimeSpeed(actor->anime->handle,0x400);
actor->effect->bank=2;
actor->effect->flip=actor->anime->flip;
actor->effect->flags=1;
actor->effect->depth=actor->anime->depth-1;
SlgStartActorEffect(actor,4);
SlgPlayAnimeOnce(&actor->effect->handle);
g_karinEffect->flags=1;
g_karinEffect->depth=actor->anime->depth+1;
SlgPlayAnimeFlip(actor->animes[4],3,g_karinEffect,4,actor->anime->flip);
SlgPlayAnimeOnce(&g_karinEffect->handle);
++actor->anime->userState;
actor->flags|=0x200;
break;
case 4:
SlgMoveAnime(actor->effect->handle,at);
SlgMoveAnime(g_karinEffect->handle,at);
if(IsAnimeFinished(actor->anime->handle)){
actor->moveFrom[0]=actor->x;
actor->moveStart=now;
actor->moveFrom[1]=actor->y;
actor->flags&=~0x200;
actor->moveFrom[2]=actor->lift;
actor->anime->userState=0;
actor->height=g_karinJumpTarget;
actor->state=1;
}
break;
}
SlgMoveAnime(actor->anime->handle,at);
}

/* Destroyed (action 15): SlgDestroyedFx2's (unclear). */
void KarinDestroyed(SlgActor* actor, SlgPoint* at) { void SlgDestroyedFx2(SlgActor*,SlgPoint*); SlgDestroyedFx2(actor,at); }

/* The attack's start and end (actions 5, 7), with Karin's motions. */
void KarinAttackStart(SlgActor* actor, SlgPoint* at) {
    func_00474CE0(actor, at, g_karinAttackMotions);
}

void KarinAttackEnd(SlgActor* actor, SlgPoint* at) {
    func_00474D30(actor, at, g_karinAttackMotions);
}

void KarinMakeSprites(SlgActor* actor, SlgPoint* at);

/* Karin's actor's handler (units 28-30): its sprites made first, then the action's handler. */
void KarinRunAction(SlgActor* actor, SlgPoint* at)
{
  if (actor->effect == 0) {
    KarinMakeSprites(actor,at);
  }
  if (g_karinActions[actor->state] != 0) {
    g_karinActions[actor->state](actor,at);
  }
  if ((actor->step != 0xff) && (D_00AFE200 == 1)) {
    func_00478F90(at);
  }
}

/* Makes the part's sprite and the effect's, with the idle motion by the facing (at: unused). */
void KarinMakeSprites(SlgActor* actor, SlgPoint* at) {
short table[4]; table[0]=3; table[1]=2; table[2]=2; table[3]=3;
actor->effect=SlgNewAnime(table[actor->facing],0,D_00AF9D58);
g_karinEffect=SlgNewAnime(table[actor->facing],0,D_00AF9D58); D_00AFE200=1;
}

/* Amateras's idle (actions 0, 8): as Karin's. */
void AmaterasIdle(SlgActor* actor, SlgPoint* at){
switch(actor->anime->userState){
case 0:StartActorSmoke(actor,at);++actor->anime->userState;
case 1:SlgSetAnimeBank(actor->anime,g_amaterasIdleMotions[actor->facing]);
actor->anime->flags=1;SlgRestartActorAnime(actor,4);
actor->effect->bank=g_amaterasIdlePartMotions[actor->facing];
actor->effect->flip=actor->anime->flip;
actor->effect->flags=1;
actor->effect->depth=g_amaterasIdlePartZ[actor->facing]+actor->anime->depth;
SlgStartActorEffect(actor,4);SlgPlayAnimeOnce(&actor->effect->handle);
g_amaterasIdleWait=((SlgRand()>>16)&0x1c0)+1;
actor->effect->userStartTime=GetGameTime();
++actor->anime->userState;
case 2:{int elapsed;SlgMoveAnime(actor->anime->handle,at);SlgMoveAnime(actor->effect->handle,at);RunActorSmoke(actor,at);
elapsed=(GetGameTime()<(unsigned)actor->effect->userStartTime?GetGameTime()-actor->effect->userStartTime:GetGameTime()-actor->effect->userStartTime)*60/1000;
if(g_amaterasIdleWait<=elapsed)--actor->anime->userState;break;}
}}

/* Stop, stand (actions 2, 4): as Karin's. */
void AmaterasStand(SlgActor* actor, SlgPoint* at) {
switch(actor->anime->userState) {
case 0:
SlgSetAnimeBank(actor->anime,g_amaterasStandMotions[actor->facing]);
actor->anime->flags=1;
SlgRestartActorAnime(actor,4);
actor->effect->bank=g_amaterasStandPartMotions[actor->facing];
actor->effect->flip=actor->anime->flip;
actor->effect->flags=1;
actor->effect->depth=g_amaterasStandPartZ[actor->facing]+actor->anime->depth;
SlgStartActorEffect(actor,4);
SlgPlayAnimeOnce(&actor->effect->handle);
++actor->anime->userState;
case 1:
SlgMoveAnime(actor->anime->handle,at);
SlgMoveAnime(actor->effect->handle,at);
if(IsAnimeFinished(actor->anime->handle) && IsAnimeFinished(actor->effect->handle)) SlgSetActorState(actor,8);
break;
}
}

/* Damage (action 9); event flag 199 once it is over. */
void AmaterasDamage(SlgActor* actor, SlgPoint* at) { SlgActorDamaged(actor,at,g_amaterasHitMotions,g_amaterasCriticalHitMotions); if(!actor->state) SlgSetEventFlag(199); }

void SlgDestroyedFx(SlgActor*, SlgPoint*);

/* Destroyed (action 15): SlgDestroyedFx's (unclear). */
void AmaterasDestroyed(SlgActor* actor, SlgPoint* at) {
    SlgDestroyedFx(actor, at);
}

/* The attack's start and end (actions 5, 7), with Amateras's motions. */
void AmaterasAttackStart(SlgActor* actor, SlgPoint* at) {
    func_00474CE0(actor, at, g_amaterasAttackMotions);
}

void AmaterasAttackEnd(SlgActor* actor, SlgPoint* at) {
    func_00474D30(actor, at, g_amaterasAttackMotions);
}

void AmaterasMakeSprites(SlgActor* actor, SlgPoint* at);

/* Amateras's actor's handler (units 26, 27): as Karin's. */
void AmaterasRunAction(SlgActor* actor, SlgPoint* at)
{
  if (actor->effect == 0) {
    AmaterasMakeSprites(actor,at);
  }
  if (g_amaterasActions[actor->state] != 0) {
    g_amaterasActions[actor->state](actor,at);
  }
  if ((actor->step != 0xff) && (D_00AFE200 == 1)) {
    func_00478F90(at);
  }
}

/* Makes the part's sprite (at: unused). */
void AmaterasMakeSprites(SlgActor* actor, SlgPoint* at) { short table[4]; table[0]=3; table[1]=2; table[2]=2; table[3]=3; actor->effect=SlgNewAnime(table[actor->facing],0,D_00AF9D98); D_00AFE200=1; }

/* Kujaku's idle (actions 0, 8): as Karin's, with its effect when facing down. */
void KujakuIdle(SlgActor* actor, SlgPoint* at){
switch(actor->anime->userState){
case 0:StartActorSmoke(actor,at);++actor->anime->userState;
case 1:SlgSetAnimeBank(actor->anime,g_kujakuIdleMotions[actor->facing]);
actor->anime->flags=1;SlgRestartActorAnime(actor,4);
actor->effect->bank=g_kujakuIdlePartMotions[actor->facing];
actor->effect->flip=actor->anime->flip;
actor->effect->flags=1;
actor->effect->depth=g_kujakuIdlePartZ[actor->facing]+actor->anime->depth;
SlgStartActorEffect(actor,4);SlgPlayAnimeOnce(&actor->effect->handle);
if(actor->facing==FACING_DOWN_RIGHT||actor->facing==FACING_DOWN_LEFT){
g_kujakuEffect->flags=1;
g_kujakuEffect->depth=g_kujakuIdleEffectZ[actor->facing]+actor->anime->depth;
SlgPlayAnimeFlip(actor->animes[4],g_kujakuIdleEffectMotions[actor->facing],g_kujakuEffect,4,actor->anime->flip);
SlgPlayAnimeOnce(&g_kujakuEffect->handle);g_kujakuEffectShown=1;
}else g_kujakuEffectShown=0;
g_kujakuIdleWait=((SlgRand()>>16)&0x1c0)+1;
actor->effect->userStartTime=GetGameTime();
++actor->anime->userState;
case 2:{int elapsed;SlgMoveAnime(actor->anime->handle,at);SlgMoveAnime(actor->effect->handle,at);if(g_kujakuEffectShown==1)SlgMoveAnime(g_kujakuEffect->handle,at);RunActorSmoke(actor,at);
elapsed=(GetGameTime()<(unsigned)actor->effect->userStartTime?GetGameTime()-actor->effect->userStartTime:GetGameTime()-actor->effect->userStartTime)*60/1000;
if(g_kujakuIdleWait<=elapsed)--actor->anime->userState;break;}
}}

/* Stop, stand (actions 2, 4): the body's animation goes on (no loop, unpaused), its part's standing motion; then
   action 8. */
void KujakuStand(SlgActor* actor, SlgPoint* at){void SetAnimeLoop(int,int),PauseAnime(int,int);switch(actor->anime->userState){case 0:actor->anime->flags=1;SetAnimeLoop(actor->anime->handle,0);PauseAnime(actor->anime->handle,0);actor->effect->bank=g_kujakuStandPartMotions[actor->facing];actor->effect->flip=actor->anime->flip;actor->effect->flags=1;actor->effect->depth=g_kujakuStandPartZ[actor->facing]+actor->anime->depth;SlgStartActorEffect(actor,4);SlgPlayAnimeOnce(&actor->effect->handle);++actor->anime->userState;case 1:SlgMoveAnime(actor->anime->handle,at);SlgMoveAnime(actor->effect->handle,at);if(IsAnimeFinished(actor->anime->handle)&&IsAnimeFinished(actor->effect->handle))SlgSetActorState(actor,8);break;}}

/* Start walking (action 3): the walk's motions up to the body's frame 10, the body paused there; then action 1. */
void KujakuWalkStart(SlgActor* actor, SlgPoint* at){void PauseAnime(int,int);unsigned GetAnimeCurrentFrame(int);switch(actor->anime->userState){case 0:SlgSetAnimeBank(actor->anime,g_kujakuWalkMotions[actor->facing]);actor->anime->flags=1;SlgRestartActorAnime(actor,4);actor->effect->bank=g_kujakuWalkPartMotions[actor->facing];actor->effect->flip=actor->anime->flip;actor->effect->flags=1;actor->effect->depth=g_kujakuWalkPartZ[actor->facing]+actor->anime->depth;SlgStartActorEffect(actor,4);SlgPlayAnimeOnce(&actor->effect->handle);++actor->anime->userState;case 1:SlgMoveAnime(actor->anime->handle,at);SlgMoveAnime(actor->effect->handle,at);if(GetAnimeCurrentFrame(actor->anime->handle)>=g_kujakuWalkFrames[actor->facing]){actor->anime->flags=2;PauseAnime(actor->anime->handle,1);SlgSetActorState(actor,1);}break;}}

/* Damage (action 9); event flag 199 once it is over. */
void KujakuDamage(SlgActor* actor, SlgPoint* at) { SlgActorDamaged(actor,at,g_kujakuHitMotions,g_kujakuCriticalHitMotions); if(!actor->state) SlgSetEventFlag(199); }

/* Destroyed (action 15): SlgDestroyedFx's. */
void KujakuDestroyed(SlgActor* actor, SlgPoint* at) {
    SlgDestroyedFx(actor, at);
}

/* The attack's start and end (actions 5, 7), with Kujaku's motions. */
void KujakuAttackStart(SlgActor* actor, SlgPoint* at) {
    func_00474CE0(actor, at, g_kujakuAttackMotions);
}

void KujakuAttackEnd(SlgActor* actor, SlgPoint* at) {
    func_00474D30(actor, at, g_kujakuAttackMotions);
}

void KujakuMakeSprites(SlgActor* actor, SlgPoint* at);

/* Kujaku's actor's handler (unit 25): as Karin's. */
void KujakuRunAction(SlgActor* actor, SlgPoint* at)
{
  if (actor->effect == 0) {
    KujakuMakeSprites(actor,at);
  }
  if (g_kujakuActions[actor->state] != 0) {
    g_kujakuActions[actor->state](actor,at);
  }
  if ((actor->step != 0xff) && (D_00AFE200 == 1)) {
    func_00478F90(at);
  }
}

/* Makes the part's sprite and the effect's (at: unused). */
void KujakuMakeSprites(SlgActor* actor, SlgPoint* at) {
 short table[4]; table[0]=1; table[1]=0; table[2]=0; table[3]=1;
 actor->effect=SlgNewAnime(table[actor->facing],0,D_00AF9DB8);
 g_kujakuEffect=SlgNewAnime(table[actor->facing],0,D_00AF9DB8); D_00AFE200=1;
}

/* Ginkaku's idle (actions 0, 8): as Karin's, with its effect. */
void GinkakuIdle(SlgActor* actor, SlgPoint* at){
switch(actor->anime->userState){
case 0:StartActorSmoke(actor,at);++actor->anime->userState;
case 1:SlgSetAnimeBank(actor->anime,g_ginkakuIdleMotions[actor->facing]);
actor->anime->flags=1;SlgRestartActorAnime(actor,4);
actor->effect->bank=g_ginkakuIdlePartMotions[actor->facing];
actor->effect->flip=actor->anime->flip;
actor->effect->flags=1;
actor->effect->depth=g_ginkakuIdlePartZ[actor->facing]+actor->anime->depth;
SlgStartActorEffect(actor,4);SlgPlayAnimeOnce(&actor->effect->handle);
g_ginkakuEffect->flags=1;
g_ginkakuEffect->depth=g_ginkakuIdleEffectZ[actor->facing]+actor->anime->depth;
SlgPlayAnimeFlip(actor->animes[4],g_ginkakuIdleEffectMotions[actor->facing],g_ginkakuEffect,4,actor->anime->flip);
SlgPlayAnimeOnce(&g_ginkakuEffect->handle);
g_ginkakuIdleWait=((SlgRand()>>16)&0x1c0)+1;
actor->effect->userStartTime=GetGameTime();
++actor->anime->userState;
case 2:{int elapsed;SlgMoveAnime(actor->anime->handle,at);SlgMoveAnime(actor->effect->handle,at);SlgMoveAnime(g_ginkakuEffect->handle,at);RunActorSmoke(actor,at);
elapsed=(GetGameTime()<(unsigned)actor->effect->userStartTime?GetGameTime()-actor->effect->userStartTime:GetGameTime()-actor->effect->userStartTime)*60/1000;
if(g_ginkakuIdleWait<=elapsed)--actor->anime->userState;break;}
}}

/* Stop, stand (actions 2, 4): as Karin's, with its effect. */
void GinkakuStand(SlgActor* actor, SlgPoint* at) {
switch(actor->anime->userState) {
case 0:
SlgSetAnimeBank(actor->anime,g_ginkakuStandMotions[actor->facing]);
actor->anime->flags=1;
SlgRestartActorAnime(actor,4);
actor->effect->bank=g_ginkakuStandPartMotions[actor->facing];
actor->effect->flip=actor->anime->flip;
actor->effect->flags=1;
actor->effect->depth=g_ginkakuStandPartZ[actor->facing]+actor->anime->depth;
SlgStartActorEffect(actor,4);
SlgPlayAnimeOnce(&actor->effect->handle);
g_ginkakuEffect->flags=1;
g_ginkakuEffect->depth=g_ginkakuStandEffectZ[actor->facing]+actor->anime->depth;
SlgPlayAnimeFlip(actor->animes[4],g_ginkakuStandEffectMotions[actor->facing],g_ginkakuEffect,4,actor->anime->flip);
SlgPlayAnimeOnce(&g_ginkakuEffect->handle);
++actor->anime->userState;
case 1:
SlgMoveAnime(actor->anime->handle,at);
SlgMoveAnime(actor->effect->handle,at);
SlgMoveAnime(g_ginkakuEffect->handle,at);
if(IsAnimeFinished(actor->anime->handle) && IsAnimeFinished(actor->effect->handle) && IsAnimeFinished(g_ginkakuEffect->handle))SlgSetActorState(actor,8);
break;
}
}

/* Damage (action 9); event flag 199 once it is over. */
void GinkakuDamage(SlgActor* actor, SlgPoint* at)
{
  SlgActorDamaged(actor,at,g_ginkakuHitMotions,g_ginkakuCriticalHitMotions);
  if (actor->state==0) SlgSetEventFlag(0xc7);
}

/* The attack's start and end (actions 5, 7), with Ginkaku's motions. */
void GinkakuAttackStart(SlgActor* actor, SlgPoint* at) {
    func_00474CE0(actor, at, g_ginkakuAttackMotions);
}

void GinkakuAttackEnd(SlgActor* actor, SlgPoint* at) {
    func_00474D30(actor, at, g_ginkakuAttackMotions);
}

/* Destroyed (action 15): event flag 408 at its start, then SlgDestroyedFx's. */
void GinkakuDestroyed(SlgActor* actor, SlgPoint* at)
{
  if (!actor->anime->userState) SlgSetEventFlag(0x198);
  SlgDestroyedFx(actor,at);
}

void GinkakuMakeSprites(SlgActor* actor, SlgPoint* at);

/* Ginkaku's actor's handler (unit 24): as Karin's. */
void GinkakuRunAction(SlgActor* actor, SlgPoint* at)
{
  if (actor->effect == 0) {
    GinkakuMakeSprites(actor,at);
  }
  if (g_ginkakuActions[actor->state] != 0) {
    g_ginkakuActions[actor->state](actor,at);
  }
  if ((actor->step != 0xff) && (D_00AFE200 == 1)) {
    func_00478F90(at);
  }
}

/* Makes the part's sprite and the effect's (at: unused). */
void GinkakuMakeSprites(SlgActor* actor, SlgPoint* at) {
short table[4]; table[0]=3; table[1]=2; table[2]=2; table[3]=3;
actor->effect=SlgNewAnime(table[actor->facing],0,D_00AF9DE0);
g_ginkakuEffect=SlgNewAnime(table[actor->facing],0,D_00AF9DE0); D_00AFE200=1;
}

/* Soukaku's idle (actions 0, 8): as Karin's. */
void SoukakuIdle(SlgActor* actor, SlgPoint* at){
switch(actor->anime->userState){
case 0:StartActorSmoke(actor,at);++actor->anime->userState;
case 1:SlgSetAnimeBank(actor->anime,g_soukakuIdleMotions[actor->facing]);
actor->anime->flags=1;SlgRestartActorAnime(actor,4);
actor->effect->bank=g_soukakuIdlePartMotions[actor->facing];
actor->effect->flip=actor->anime->flip;
actor->effect->flags=1;
actor->effect->depth=g_soukakuIdlePartZ[actor->facing]+actor->anime->depth;
SlgStartActorEffect(actor,4);SlgPlayAnimeOnce(&actor->effect->handle);
g_soukakuIdleWait=((SlgRand()>>16)&0x1c0)+1;
actor->effect->userStartTime=GetGameTime();
++actor->anime->userState;
case 2:{int elapsed;SlgMoveAnime(actor->anime->handle,at);SlgMoveAnime(actor->effect->handle,at);RunActorSmoke(actor,at);
elapsed=(GetGameTime()<(unsigned)actor->effect->userStartTime?GetGameTime()-actor->effect->userStartTime:GetGameTime()-actor->effect->userStartTime)*60/1000;
if(g_soukakuIdleWait<=elapsed)--actor->anime->userState;break;}
}}

/* Stop (action 2): as Karin's. */
void SoukakuStand(SlgActor* actor, SlgPoint* at) {
switch(actor->anime->userState) {
case 0:
SlgSetAnimeBank(actor->anime,g_soukakuStandMotions[actor->facing]);
actor->anime->flags=1;
SlgRestartActorAnime(actor,4);
actor->effect->bank=g_soukakuStandPartMotions[actor->facing];
actor->effect->flip=actor->anime->flip;
actor->effect->flags=1;
actor->effect->depth=g_soukakuStandPartZ[actor->facing]+actor->anime->depth;
SlgStartActorEffect(actor,4);
SlgPlayAnimeOnce(&actor->effect->handle);
++actor->anime->userState;
case 1:
SlgMoveAnime(actor->anime->handle,at);
SlgMoveAnime(actor->effect->handle,at);
if(IsAnimeFinished(actor->anime->handle) && IsAnimeFinished(actor->effect->handle)) SlgSetActorState(actor,8);
break;
}
}

/* Damage (action 9); event flag 199 once it is over. */
void SoukakuDamage(SlgActor* actor, SlgPoint* at) {
SlgActorDamaged(actor,at,g_soukakuHitMotions,g_soukakuCriticalHitMotions);
if(!actor->state)SlgSetEventFlag(199);
}

/* Destroyed (action 15): SlgDestroyedFx's. */
void SoukakuDestroyed(SlgActor* actor, SlgPoint* at) {
    SlgDestroyedFx(actor, at);
}

/* The attack's start and end (actions 5, 7), with Soukaku's motions. */
void SoukakuAttackStart(SlgActor* actor, SlgPoint* at) {
    func_00474CE0(actor, at, g_soukakuAttackMotions);
}

void SoukakuAttackEnd(SlgActor* actor, SlgPoint* at) {
    func_00474D30(actor, at, g_soukakuAttackMotions);
}

void SoukakuMakeSprites(SlgActor* actor, SlgPoint* at);

/* Soukaku's actor's handler (unit 23): as Karin's. */
void SoukakuRunAction(SlgActor* actor, SlgPoint* at)
{
  if (actor->effect == 0) {
    SoukakuMakeSprites(actor,at);
  }
  if (g_soukakuActions[actor->state] != 0) {
    g_soukakuActions[actor->state](actor,at);
  }
  if ((actor->step != 0xff) && (D_00AFE200 == 1)) {
    func_00478F90(at);
  }
}

/* Makes the part's sprite (at: unused). */
void SoukakuMakeSprites(SlgActor* actor, SlgPoint* at) { short table[4]; table[0]=3; table[1]=2; table[2]=2; table[3]=3; actor->effect=SlgNewAnime(table[actor->facing],0,D_00AF9DF8); D_00AFE200=1; }

/* The unit's hit points (the first of SlgActor::unit). */
struct UnitHp { short hp, hpMax; };

/* The Samurai's destroyed (action 15): Kage comes back (its hit points full, idle) until event flag 107 is set; the
   others, and Kage then, as the common one (ActWakijiDead). */
void SamuraiDestroyed(SlgActor* actor, SlgPoint* at)
{
  void ActWakijiDead(SlgActor*,SlgPoint*);
  if (actor->unitType == 0x15) {
    if (SlgGetEventFlag(0x6b) == 0) {
      ((UnitHp*)&actor->unit)->hp = ((UnitHp*)&actor->unit)->hpMax;
      SlgSetActorState(actor, 0);
      return;
    }
    ActWakijiDead(actor, at);
    return;
  }
  ActWakijiDead(actor, at);
}

/* The attack (action 6): but for the special attack, the target moved by D_00AF2368/D_00AF236C (unclear: an offset
   that SlgAttackAction6 adds too). */
void SamuraiUnitAttack(SlgActor* actor, SlgPoint* at)
{
  extern int D_00AF2368;
  extern int D_00AF236C;
  if (actor->unit.attackKind == ATTACK_SPECIAL) {
    SlgAttackAction6(actor,at);
    return;
  }
  at->x = at->x + D_00AF2368;
  at->y = at->y + D_00AF236C;
  SlgAttackAction6(actor,at);
  return;
}

/* The attack's start (action 5): event flag 197, and 199 from its second attack on. */
void SamuraiAttackStart(SlgActor* actor, SlgPoint* at)
{
  if (actor->step == 0) {
    SlgSetEventFlag(0xc5);
    if (++g_samuraiAttacks[0] >= 2)
      SlgSetEventFlag(199);
  }
  SlgAttackAction5(actor, at);
}

/* The Samurai's actor's handler (units 21, 22): its sprite reset first when flags has 0x400, then the action's
   handler. */
void SamuraiRunAction(SlgActor* actor, SlgPoint* at)
{
 void SlgLoadActorAnimes(SlgActor*); void SlgInitActorAnime(SlgActor*); void SlgMakeActorAnime(SlgActor*,int);
 if ((actor->flags&0x400)!=0) {
 actor->flags^=0x400;
 if (actor->unitType==0x16) SlgLoadActorAnimes(actor);
 SlgInitActorAnime(actor); SlgMakeActorAnime(actor,0); SlgRestartActorAnime(actor,4); g_samuraiAttacks[0]=0;
 }
 g_samuraiActions[actor->state](actor,at);
 func_00478F90(at);
}


/* Kamui's stop (action 2): its two standing effects (motions 4, 5 facing down, 2, 3 up) on either side of the
   body until they end, then action 8. */
void KamuiStand(SlgActor* actor, SlgPoint* at){
SlgAnime* body=actor->anime;
switch((unsigned int)body->userState){
case 2:SlgFreeAnime(g_kamuiStandEffect2);SlgFreeAnime(g_kamuiStandEffect1);SlgSetActorState(actor,8);break;
case 1:
if(IsAnimeFinished(g_kamuiStandEffect1->handle) && IsAnimeFinished(g_kamuiStandEffect2->handle)) ++actor->anime->userState;
SlgMoveAnime(g_kamuiStandEffect1->handle,at);SlgMoveAnime(g_kamuiStandEffect2->handle,at);break;
case 0:
switch((unsigned int)actor->facing){
case FACING_DOWN_RIGHT:SlgSetAnimeBank(body,2);g_kamuiStandEffect1=SlgNewAnime(4,0,D_00AF9E30);g_kamuiStandEffect1->flip=16;g_kamuiStandEffect1->depth=actor->anime->depth-1;g_kamuiStandEffect2=SlgNewAnime(5,0,D_00AF9E30);g_kamuiStandEffect2->flip=16;g_kamuiStandEffect2->depth=actor->anime->depth+1;break;
case FACING_DOWN_LEFT:SlgSetAnimeBank(body,2);g_kamuiStandEffect1=SlgNewAnime(4,0,D_00AF9E30);g_kamuiStandEffect1->flip=0;g_kamuiStandEffect1->depth=actor->anime->depth-1;g_kamuiStandEffect2=SlgNewAnime(5,0,D_00AF9E30);g_kamuiStandEffect2->flip=0;g_kamuiStandEffect2->depth=actor->anime->depth+1;break;
case FACING_UP_RIGHT:SlgSetAnimeBank(body,3);g_kamuiStandEffect1=SlgNewAnime(2,0,D_00AF9E30);g_kamuiStandEffect1->flip=16;g_kamuiStandEffect1->depth=actor->anime->depth-1;g_kamuiStandEffect2=SlgNewAnime(3,0,D_00AF9E30);g_kamuiStandEffect2->flip=16;g_kamuiStandEffect2->depth=actor->anime->depth+1;break;
case FACING_UP_LEFT:SlgSetAnimeBank(body,3);g_kamuiStandEffect1=SlgNewAnime(2,0,D_00AF9E30);g_kamuiStandEffect1->flip=0;g_kamuiStandEffect1->depth=actor->anime->depth-1;g_kamuiStandEffect2=SlgNewAnime(3,0,D_00AF9E30);g_kamuiStandEffect2->flip=0;g_kamuiStandEffect2->depth=actor->anime->depth+1;break;
 }
g_kamuiStandEffect1->field_1E=actor->anime->field_1E;
g_kamuiStandEffect1->field_2E=0;g_kamuiStandEffect1->flags=1;g_kamuiStandEffect1->field_20=0x5d0;
g_kamuiStandEffect2->field_1E=actor->anime->field_1E;
g_kamuiStandEffect2->field_2E=0;g_kamuiStandEffect2->flags=1;g_kamuiStandEffect2->field_20=0x5d0;
SlgPlayAnime(actor->animes[4],(unsigned char)g_kamuiStandEffect1->bank,g_kamuiStandEffect1,4);
SlgPlayAnime(actor->animes[4],(unsigned char)g_kamuiStandEffect2->bank,g_kamuiStandEffect2,4);
SlgSetAnimeFlags(actor->anime,1);++actor->anime->userState;break;
}
SlgMoveAnime(actor->anime->handle,at);
}

/* Jump (action 10): as Karin's, without the effects. */
void KamuiJump(SlgActor* actor, SlgPoint* at){
int now;int t,d,e;short pt[2];
now=GetGameTime();
t=(now<g_kamuiJumpStart?now-g_kamuiJumpStart:now-g_kamuiJumpStart)*60/1000;
switch(actor->anime->userState){
case 0:
pt[0]=actor->x>>16;pt[1]=actor->y>>16;
if(actor->facing!=FACING_UP_RIGHT&&actor->facing!=FACING_UP_LEFT){
SlgSetAnimeBank(actor->anime,4);
if(actor->facing==FACING_DOWN_RIGHT){pt[0]+=0x30;pt[1]+=0x18;}else{pt[0]-=0x30;pt[1]+=0x18;}
}else{
SlgSetAnimeBank(actor->anime,5);
if(actor->facing==FACING_UP_RIGHT)pt[0]+=0x30;else pt[0]-=0x30;
pt[1]-=0x18;
}
SlgPixelToCell(pt,pt[0],pt[1]);
g_kamuiJumpTarget=(((unsigned*)g_slgState.mapCells)[pt[1]*22+pt[0]]&0x1f)*0x300000;
g_kamuiJumpSpeed=g_kamuiJumpTarget<actor->height?0:0x50000;
g_kamuiJumpGravity=0x4000;
actor->flags|=0x200;
actor->anime->wait=1;
actor->anime->flags=1;
++actor->anime->userState;
SlgRestartActorAnime(actor,4);
if(g_slgWalkFast)SetAnimeSpeed(actor->anime->handle,0x400);
break;
case 1:
if(IsAnimeFinished(actor->anime->handle)){
if(actor->facing!=FACING_UP_RIGHT&&actor->facing!=FACING_UP_LEFT)SlgSetAnimeBank(actor->anime,6);else SlgSetAnimeBank(actor->anime,7);
actor->anime->wait=0;
++actor->anime->userState;
SlgRestartActorAnime(actor,4);
if(g_slgWalkFast)SetAnimeSpeed(actor->anime->handle,0x400);
actor->moveFrom[0]=actor->x;
actor->moveStart=now;
actor->moveFrom[1]=actor->y;
actor->moveFrom[2]=actor->lift;
actor->flags&=~0x200;
g_kamuiJumpStart=now;g_kamuiJumpGravity0=g_kamuiJumpGravity;g_kamuiJumpSpeed0=g_kamuiJumpSpeed;g_kamuiJumpHeight0=actor->height;
}else ++actor->anime->wait;
break;
case 2:
e=actor->moveFrom[0];d=e-actor->x;
if(abs(d)>=0x300000){actor->flags|=0x200;actor->x=d>0?e-0x300000:e+0x300000;}
actor->height=g_kamuiJumpHeight0;g_kamuiJumpGravity=g_kamuiJumpGravity0;g_kamuiJumpSpeed=g_kamuiJumpSpeed0;
while(t>0){g_kamuiJumpSpeed-=g_kamuiJumpGravity;actor->height+=g_kamuiJumpSpeed;t--;}
if(g_kamuiJumpSpeed>0)break;
++actor->anime->userState;
g_kamuiJumpStart=now;g_kamuiJumpGravity0=g_kamuiJumpGravity;g_kamuiJumpSpeed0=g_kamuiJumpSpeed;g_kamuiJumpHeight0=actor->height;
break;
case 3:
e=actor->moveFrom[0];d=e-actor->x;
if(abs(d)>=0x300000){actor->flags|=0x200;actor->x=d>0?e-0x300000:e+0x300000;}
actor->height=g_kamuiJumpHeight0;g_kamuiJumpGravity=g_kamuiJumpGravity0;g_kamuiJumpSpeed=g_kamuiJumpSpeed0;
while(t>0){g_kamuiJumpSpeed-=g_kamuiJumpGravity;actor->height+=g_kamuiJumpSpeed;t--;}
if(actor->height>g_kamuiJumpTarget)break;
if(actor->facing!=FACING_UP_RIGHT&&actor->facing!=FACING_UP_LEFT)SlgSetAnimeBank(actor->anime,8);else SlgSetAnimeBank(actor->anime,9);
SlgRestartActorAnime(actor,4);
if(g_slgWalkFast)SetAnimeSpeed(actor->anime->handle,0x400);
++actor->anime->userState;
actor->flags|=0x200;
break;
case 4:
if(IsAnimeFinished(actor->anime->handle)){
actor->moveFrom[0]=actor->x;
actor->moveStart=now;
actor->moveFrom[1]=actor->y;
actor->moveFrom[2]=actor->lift;
actor->flags&=~0x200;
actor->anime->userState=0;
actor->height=g_kamuiJumpTarget;
actor->state=1;
}
break;
}
SlgMoveAnime(actor->anime->handle,at);
}

int KamuiFadeOut(SlgActor* actor);

/* Destroyed (action 15): Kamui2 sets event flag 196 and, once flag 195 is, goes as SlgDestroyedFx2 has it; Kamui_A
   the same with flags 198, 197; Kamui fades out in 128 frames and leaves the map (its step 255, its sprites
   freed). */
void KamuiDestroyed(SlgActor* actor, SlgPoint* at){
void SlgDestroyedFx2(SlgActor*,SlgPoint*);
switch(actor->unitType){
case 0x20:
SlgSetEventFlag(0xc4);
if(SlgGetEventFlag(0xc3)==1)SlgDestroyedFx2(actor,at);
else SlgMoveAnime(actor->anime->handle,at);
return;
case 0x1f:
SlgSetEventFlag(0xc6);
if(SlgGetEventFlag(0xc5)==1){SlgDestroyedFx2(actor,at);return;}
break;
case 0x14:
actor->anime->field_1E=0x6000;
switch(actor->anime->userState){
case 2: {
actor->step=255;actor->flags=0;actor->state=0;
SlgTakeActorOffCell(actor);SlgFreeAnime(actor->anime);
SlgAnime* part=actor->effect;if(part)SlgFreeAnime(part);return; }
case 0:
++actor->anime->userState;
actor->anime->userStartTime=GetGameTime();
case 1:
if(KamuiFadeOut(actor)){++actor->anime->userState;return;}
break;
}
break;
default:return;
}
SlgMoveAnime(actor->anime->handle,at);
}

/* The fade (SetAnimeAlpha: from 256 down by 2 a frame); 1 once 128 frames are over. */
int KamuiFadeOut(SlgActor* actor){int SetAnimeAlpha(int,int,int);int el;
if(GetGameTime()<(unsigned)actor->anime->userStartTime)el=GetGameTime()-actor->anime->userStartTime;else el=GetGameTime()-actor->anime->userStartTime;
el=el*60/1000;
if(el>=128)return 1;
SetAnimeAlpha(actor->animes[0],(unsigned char)actor->anime->bank,0x100-(el<<1));
return 0;}

/* Damage (action 9); event flag 199 once it is over. */
void KamuiUnitDamage(SlgActor* actor, SlgPoint* at){
SlgActorDamaged(actor,at,g_kamuiHitMotions,g_kamuiHitMotions);
if(!actor->state)SlgSetEventFlag(199);}

void KamuiMakeSprites(SlgActor* actor, SlgPoint* at);
void KamuiAnimatePart(SlgActor* actor, SlgPoint* at);

/* Kamui's actor's handler (units 20, 31, 32): as Karin's, then its part's own animation. */
void KamuiRunAction(SlgActor* actor, SlgPoint* at)
{
  if (actor->effect == 0) {
    KamuiMakeSprites(actor,at);
  }
  if (g_kamuiActions[actor->state] != 0) {
    g_kamuiActions[actor->state](actor,at);
  }
  if (actor->step != 0xff) {
    func_00478F90(at);
    KamuiAnimatePart(actor,at);
  }
}

/* Makes the part's sprite (at: unused). */
void KamuiMakeSprites(SlgActor* actor, SlgPoint* at)
{
  g_kamuiPartStep[0] = 0;
  switch (actor->facing) {
  case FACING_DOWN_RIGHT:
  case FACING_DOWN_LEFT:
    actor->effect = SlgNewAnime(0, 0, D_00AF9E30);
    break;
  case FACING_UP_RIGHT:
  case FACING_UP_LEFT:
    actor->effect = SlgNewAnime(1, 0, D_00AF9E30);
    break;
  }
}

/* The part's own animation, while the actor is idle, walking or standing still: at the actor's place (drawn from
   the screen's middle and the cell's level), then a random wait (up to 896 frames) and again. */
void KamuiAnimatePart(SlgActor* actor, SlgPoint* at) {
  SlgPoint pos;
  if ((unsigned char)actor->flags & 8) return;
  switch (g_kamuiPartStep[0]) {
  case 0: {
    unsigned char action = actor->state;
    if (action != 0 && action != 8 && action != 1) return;
    switch (actor->facing) {
    case FACING_DOWN_RIGHT:
      actor->effect->bank = 0;
      actor->effect->depth = actor->anime->depth + 1;
      break;
    case FACING_DOWN_LEFT:
      actor->effect->bank = 0;
      actor->effect->depth = actor->anime->depth + 1;
      break;
    case FACING_UP_RIGHT:
      actor->effect->bank = 1;
      actor->effect->depth = actor->anime->depth - 1;
      break;
    case FACING_UP_LEFT:
      actor->effect->bank = 1;
      actor->effect->depth = actor->anime->depth - 1;
      break;
    }
    actor->effect->flip = actor->anime->flip;
    actor->effect->field_1E = actor->anime->field_1E;
    actor->effect->field_2E = 0;
    actor->effect->flags = 1;
    actor->effect->field_20 = 0x5d0;
    memcpy(&actor->effect->x,&actor->x,8);
    SlgPlayAnime(actor->animes[4], (unsigned char)actor->effect->bank, actor->effect, 4);
    SlgPlayAnimeOnce(&actor->effect->handle);
    g_kamuiPartStep[0]++;
  }
  case 1: {
    pos.x = actor->effect->x - (g_slgState.scrollX + 0x140) * 0x10000;
    pos.y = actor->effect->y - ((actor->cell & 0x1f) * 0x30 + 0xd8 + g_slgState.scrollY) * 0x10000;
    SlgMoveAnime(actor->effect->handle, &pos);
    if (actor->effect->handle == 0) {
      g_kamuiPartWait = (SlgRand() >> 3) & 0x380;
      actor->effect->userStartTime = GetGameTime();
      g_kamuiPartStep[0]++;
    }
    return;
  }
  case 2: {
    int elapsed;
    if (GetGameTime() < (unsigned)actor->effect->userStartTime)
      elapsed = GetGameTime() - actor->effect->userStartTime;
    else
      elapsed = GetGameTime() - actor->effect->userStartTime;
    if (g_kamuiPartWait < elapsed * 60 / 1000) g_kamuiPartStep[0] = 0;
    return;
  }
  }
}

/* The Kouma's stand (action 4): the standing motion where it is (its hop's height), then action 2 (8 when fast). */
void KoumaStand(SlgActor* actor, SlgPoint* at){
SlgPoint pos;pos.x=at->x;pos.y=at->y;SlgAnime* body=actor->anime;
switch(actor->facing){case FACING_DOWN_RIGHT:case FACING_DOWN_LEFT:SlgSetAnimeBank(body,11);break;case FACING_UP_RIGHT:case FACING_UP_LEFT:SlgSetAnimeBank(body,10);break;}
SlgRestartActorAnime(actor,4);pos.y-=(body->wait<<8);SlgMoveAnime(body->handle,&pos);SlgSetAnimePos(body,&pos);
if(!g_slgWalkFast)SlgSetActorState(actor,2);else SlgSetActorState(actor,8);
}

void KoumaEffect(SlgTask* task);
SlgTask* KoumaStartEffect(void (*run)(SlgTask*), SlgAnime* from, SlgPoint* at, char motion, char* name);

/* Idle (action 0): the idle motion again after a random wait (up to 255 frames); facing down right, now and then
   an effect ("ActKoumaStayEffect:<actor>"). */
void KoumaIdle(SlgActor* actor, SlgPoint* at){
 int now=GetGameTime();
 SlgAnime* body=actor->anime;
 char name[256];
 switch(body->userState){
 case 1:{
  int start=body->userStartTime;
  int elapsed=now>=start?now-start:now-start;
  if(body->wait<=elapsed*60/1000){
   body->flags=1;
   SlgRestartActorAnime(actor,4);
   body->wait=(SlgRand()>>4)&0xff;
   if((body->flags&2) && actor->facing==FACING_DOWN_RIGHT && (SlgRand()&0x300)==0){
    wsprintfA(name,"ActKoumaStayEffect:%d",actor->kind);
    g_koumaEffectImages=actor->animes[4];
    KoumaStartEffect(KoumaEffect,body,at,0,name);
   }
   actor->anime->userStartTime=now;
  }
  if(IsAnimeFinished(body->handle)) body->flags=2;
 }break;
 case 0:
  switch(actor->facing){
   case FACING_DOWN_RIGHT:SlgSetAnimeBank(actor->anime,0);break;
   case FACING_DOWN_LEFT:SlgSetAnimeBank(actor->anime,0);break;
   case FACING_UP_RIGHT:SlgSetAnimeBank(actor->anime,1);break;
   case FACING_UP_LEFT:SlgSetAnimeBank(actor->anime,1);break;
  }
  actor->anime->flags=2;
  actor->anime->wait=0;
  actor->anime->userStartTime=now;
  SlgRestartActorAnime(actor,4);
  body->userState=body->userState+1;
  break;
 }
 SlgMoveAnime(body->handle,at);
 SlgSetAnimePos(body,at);
}

/* func_0048D0A8 was its predecessor's jump table, not a function */

/* Starts an effect task: its sprite (the task's data) at a point, with a motion, drawn as the sprite from. */
SlgTask* KoumaStartEffect(void (*run)(SlgTask*), SlgAnime* from, SlgPoint* at, char motion, char* name)
{
  SlgTask* SlgStartTask(...);
  int GeneralManeger(...);
  void SlgSetUpAnime(SlgAnime*, short, int, int);
  SlgTask* task;
  SlgAnime* sprite;
  short field_1E;

  task = SlgStartTask(GeneralManeger,run,name);
  sprite = (SlgAnime*)::operator new(0x48);
  task->data[0] = sprite;
  SlgSetUpAnime(sprite,motion,0,0);
  field_1E = from->field_1E;
  sprite->field_1E = field_1E;
  sprite->field_2E = 0;
  sprite->depth = from->depth;
  sprite->flags = 1;
  sprite->field_20 = 0;
  sprite->x = at->x;
  sprite->y = at->y;
  sprite->userState = 0;
  return task;
}

static __inline int elapsed_ms(int now,int start){return now>=start?now-start:now-start;}
static __inline int ms_to_frames(int ms){return ms*60/1000;}

/* An effect task: its animation from the Kouma's image set (its sprite's motion), until it ends. */
void KoumaEffect(SlgTask* task) {
void func_00481360(SlgAnime*,SlgPoint*);
SlgAnime* s=(SlgAnime*)task->data[0];
switch(task->state) {
case 0: SlgPlayAnime(g_koumaEffectImages,(unsigned char)s->bank,s,4); SlgPlayAnimeOnce(&s->handle); ++task->state;
case 1: break;
default: SlgEndTask(task); return;
}
SlgMoveAnime(s->handle,(SlgPoint*)&s->x); func_00481360(s,(SlgPoint*)&s->x);
if(!s->handle) ++task->state;
}

/* Walk (action 1): a hop (motions 2/3, rising a pixel a frame, with an effect "ActKoumaWalkEffect:<actor>"), then
   motions 4/5 in the air. */
void KoumaWalk(SlgActor* actor, SlgPoint* at){
  SlgPoint pos=*at;
  char name[256];
  SlgAnime* body=actor->anime;
  int now=GetGameTime();
  int frames=ms_to_frames(elapsed_ms(now,g_koumaWalkStart));
  switch(body->userState) {
  case 2:
    body->flags=0;
    switch(actor->facing) {
    case FACING_DOWN_RIGHT: case FACING_DOWN_LEFT: SlgSetAnimeBank(body,4); break;
    case FACING_UP_RIGHT: case FACING_UP_LEFT: SlgSetAnimeBank(body,5); break;
    }
    SlgRestartActorAnime(actor,4);
    body->userState++;
    break;
  case 1:
    body->wait=frames*256;
    if(IsAnimeFinished(body->handle)) body->userState++;
    break;
  case 0:
    body->flags=1;
    body->wait=0;
    switch(actor->facing) {
    case FACING_DOWN_RIGHT: case FACING_DOWN_LEFT: SlgSetAnimeBank(body,2); break;
    case FACING_UP_RIGHT: case FACING_UP_LEFT: SlgSetAnimeBank(body,3); break;
    }
    SlgRestartActorAnime(actor,4);
    if(g_slgWalkFast) SetAnimeSpeed(actor->anime->handle,0x400);
    wsprintfA(name,"ActKoumaWalkEffect:%d",actor->kind);
    g_koumaEffectImages=actor->animes[4];
    KoumaStartEffect(KoumaEffect,body,at,1,name);
    g_koumaWalkStart=now;
    body->userState++;
    break;
  }
  pos.y-=body->wait<<8;
  SlgMoveAnime(body->handle,&pos);
  SlgSetAnimePos(body,&pos);
}

/* Land (action 2): down from the hop (a pixel a frame) with motions 10/11, then action 8. */
void KoumaLand(SlgActor* actor, SlgPoint* at){
  int now=GetGameTime();
  int frames=ms_to_frames(elapsed_ms(now,g_koumaLandStart));
  SlgAnime* body=actor->anime;
  SlgPoint pos=*at;
  switch(body->userState) {
  case 2:
    SlgSetActorState(actor,8);
    break;
  case 1:
    if(body->wait>0) body->wait=g_koumaLandHeight-(frames<<8);
    if(body->wait>0) break;
    body->wait=0;
    if(IsAnimeFinished(body->handle)) body->userState++;
    break;
  case 0:
    body->flags=1;
    switch(actor->facing) {
    case FACING_DOWN_RIGHT: case FACING_DOWN_LEFT: SlgSetAnimeBank(body,11); break;
    case FACING_UP_RIGHT: case FACING_UP_LEFT: SlgSetAnimeBank(body,10); break;
    }
    SlgRestartActorAnime(actor,4);
    body->userState++;
    g_koumaLandStart=now;
    g_koumaLandHeight=body->wait;
    break;
  }
  pos.y-=body->wait<<8;
  SlgMoveAnime(body->handle,&pos);
  SlgSetAnimePos(body,&pos);
}

/* func_0048D654 was part of KoumaClimb (the analysis cut it off) */

/* Damage (action 9). */
void KoumaDamage(SlgActor* actor, SlgPoint* at) {
    SlgActorDamaged(actor, at, g_koumaHitMotions, g_koumaCriticalHitMotions);
}

/* Climb (action 10): to the next cell's height along the facing, evenly in 24 frames; then action 1. */
void KoumaClimb(SlgActor* actor, SlgPoint* at){
  int now=GetGameTime();
  int elapsed=(now>=g_koumaClimbStart?now-g_koumaClimbStart:now-g_koumaClimbStart);
  SlgPoint pos;
  short pt[2];
  pos.x=at->x; pos.y=at->y;
  switch(actor->anime->userState) {
  case 1:
    actor->height=(elapsed*60/1000)*g_koumaClimbSpeed+g_koumaClimbHeight0;
    if(g_koumaClimbSpeed>=0) {
      if(actor->height>=g_koumaClimbTarget) goto set;
    } else if(actor->height<=g_koumaClimbTarget) {
    set:
      actor->height=g_koumaClimbTarget;
      actor->state=1;
    }
    break;
  case 0:
    pt[0]=actor->x>>16;
    pt[1]=actor->y>>16;
    switch(actor->facing) {
    case FACING_UP_RIGHT: pt[0]+=0x30; pt[1]-=0x18; break;
    case FACING_DOWN_RIGHT: pt[0]+=0x30; pt[1]+=0x18; break;
    case FACING_UP_LEFT: pt[0]-=0x30; pt[1]-=0x18; break;
    case FACING_DOWN_LEFT: pt[0]-=0x30; pt[1]+=0x18; break;
    }
    SlgPixelToCell(pt,pt[0],pt[1]);
    g_koumaClimbTarget=(((int(*)[22])g_slgState.mapCells)[pt[1]][pt[0]]&0x1f)*0x300000;
    g_koumaClimbSpeed=(g_koumaClimbTarget-actor->height)/24;
    actor->anime->userState++;
    g_koumaClimbStart=now;
    g_koumaClimbHeight0=actor->height;
    break;
  }
  pos.y-=actor->anime->wait<<8;
  SlgMoveAnime(actor->anime->handle,&pos);
  SlgSetAnimePos(actor->anime,&pos);
}

void SlgHideAnime(int anime);

/* The Kouma's actor's handler (units 17-19, 48-50): the action's handler; flags' 0x40000 (once) calls
   SlgHideAnime on the body's animation. */
void KoumaRunAction(SlgActor* actor, SlgPoint* at) { g_koumaActions[actor->state](actor,at); if(actor->flags&0x40000) { actor->flags&=~0x40000; if(actor->anime) SlgHideAnime(actor->anime->handle); } func_00478F90(at); }

/* unclear: clears D_00AFA2C0's first 256 bytes. */
void func_0048D6C0(void)
{
  memset(D_00AFA2C0, 0, 0x100);
}
