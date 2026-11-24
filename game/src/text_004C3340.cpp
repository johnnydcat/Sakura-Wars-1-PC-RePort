/* 12 functions from 0x004C3340 to 0x004C3D90: the simulation's tasks by the kind of unit (RunUnitAi runs
   g_unitAiProcs's for a unit's kind) and a task of its own (JokidamaAi runs it). One original object: its data is its
   C's.

   The AI of the map's special units: the steam ball (JOKIDAMA: it goes for the nearest of the player's units in
   reach), the steam stand (JOKI_STAND: it marks who stands on it), the fake Wakiji (it turns into the unit the
   map places as its 12th, when flag 105 is set and one of the player's units is near), the Wakiji factory
   and the Kouma generator (every fourth turn they make a unit, on the cell below them to the right, while fewer than
   32 actors are on the map). The common part (the commands, the steps, the cells in reach) is text_004BF210's. The player's units
   are the actors whose field_07 is 0 (the main task runs the AI for the others: text_0046D500). */
#include "common.h"
#include "slg.h"
#include "stdlib.h"

/* The SLG's main task's state ("Slg::SlgMainTask"'s data, which the AI procs are called with): its +1 is the
   battle's mode (SlgSetMode sets it; the AI's own modes are 80, 81 ...). */

typedef void (*AiProc)(SlgMainState* p);

void JokidamaAi(SlgMainState* p);
void JokiStandAi(SlgMainState* p);
void FakeWakijiAi(SlgMainState* p);
void WakijiFactoryAi(SlgMainState* p);
void KoumaGenAi(SlgMainState* p);
void WakijiAi();
void DengekiBakoAi();
void SatanAi();
void KonoeAi();
void BenibachiAi();
void KamuiAAi();
void Kamui2Ai();
void ShidenAi();
void HyojinAi();
void KarinAi();
void AmaterasAiRun();
void KujyakuAiRun();
void GinkakuAiRun();
void SoukakuAiRun();
void SamuraiAiRun();
void KamuiAiRun();
void IrisAiRun();

/* An AI command (g_aiCommand points at one; text_004BF210 follows it). */
struct AiCommand {
    char kind;                  /* +0x00 */
    char aim;                   /* +0x01 what it aims at */
    char whom;                  /* +0x02 'i' the nearest player unit, 'k' the one with the most hit points, 'j' itself */
    char field_03;              /* +0x03 */
    int field_04[4];            /* +0x04 points and areas (shorts; none here) */
};
/* The enemies' AI by unit type (an actor's unitType: 52 types, as g_slgUnitTypes); 0: the common one, AiEndTurn.
   Each is called with the main task's state, whose mode is its step (80, 81 ...: its own; SlgSetMode sets it). */
AiProc g_unitAiProcs[52] = {
    0,
    0,
    0,
    0,
    (AiProc)IrisAiRun,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    (AiProc)WakijiAi,
    (AiProc)WakijiAi,
    (AiProc)WakijiAi,
    (AiProc)WakijiAi,
    (AiProc)WakijiAi,
    (AiProc)WakijiAi,
    (AiProc)KamuiAiRun,
    (AiProc)SamuraiAiRun,
    (AiProc)SamuraiAiRun,
    (AiProc)SoukakuAiRun,
    (AiProc)GinkakuAiRun,
    (AiProc)KujyakuAiRun,
    (AiProc)AmaterasAiRun,
    (AiProc)AmaterasAiRun,
    (AiProc)KarinAi,
    (AiProc)HyojinAi,
    (AiProc)ShidenAi,
    (AiProc)KamuiAAi,
    (AiProc)Kamui2Ai,
    (AiProc)SatanAi,
    (AiProc)BenibachiAi,
    (AiProc)KonoeAi,
    0,
    0,
    JokidamaAi,
    0,
    0,
    0,
    FakeWakijiAi,
    WakijiFactoryAi,
    KoumaGenAi,
    (AiProc)DengekiBakoAi,
    0,
    0,
    (AiProc)WakijiAi,
    (AiProc)WakijiAi,
    (AiProc)WakijiAi,
    JokiStandAi,
};
AiCommand g_jokidamaAiCommand = {1, 0, 'i', -1, {-1, -1, -1, -1}};   /* the steam ball's: aim at the nearest player unit */

char g_wakijiFactoryMaking = 0;    /* the Wakiji factory is making a unit */
char g_koumaGenMaking = 0;    /* the Kouma generator is */
int D_00B00840[2] = {0};   /* (nothing refers to it by its address) */



/* Runs the acting actor's (g_slgActorIndex) AI. */
void AiEndTurn(SlgMainState* p);       /* the common AI (text_004BF210) */
void RunUnitAi(SlgMainState* p)
{
 int type=g_slgState.actors[g_slgActorIndex].unitType;
 if(g_unitAiProcs[type])g_unitAiProcs[type](p);else AiEndTurn(p);
}
extern short g_slgOrderCount;
extern unsigned short g_slgOrder[];         /* the action order: {actor, key} pairs */
extern char g_slgModeStep;
extern char g_slgActionsDone;                     /* what the acting actor did this turn: 1 moved, 2 attacked */
extern unsigned short g_aiTarget;           /* the actor found (text_004BF210's), 0xFFFF none */
extern unsigned short g_slgCellActors[];    /* the actor on each cell (22 a row), 0xFFFF none */
extern char g_slgAttackKind;                     /* the attack is a special one */

void SlgSetMode(SlgMainState* p, unsigned char mode);
void SlgRunCommonMode(SlgMainState* p);       /* the common modes (the end of the acting unit's turn ...) */
int SlgScrollStep(SlgState* slg);          /* scrolls the screen on: 1 once it is where it goes */
void SlgScrollToActor(int actor);              /* centres the screen on the actor */
void SlgSnapToCell(short* point, int x, int y);   /* the middle of the cell at a point, in pixels */
void SlgPixelToCell(short* cell, int x, int y);    /* the map's cell (column, row) at a point */
int SlgIsAnyActorInState(int state);               /* whether an actor is in that state */
int SlgGetEventFlag(int flag);                /* tests an event flag */
void SlgSetActorState(SlgActor* actor, int state);
int AiAttack(SlgMainState* p, SlgActor* actor, unsigned short* flags);   /* the attack (mode 2): 0 once over */
void AiFindAttackCells(int);
void AiFindNearestPlayerUnit();
void JokidamaAiAttack(SlgMainState* p);
/* The steam ball's AI (JOKIDAMA): it goes for the nearest of the player's units it can reach, else the
   common AI. */
void JokidamaAi(SlgMainState* p){
switch(p->mode){
case 2:if(!AiAttack(p,&g_slgState.actors[g_slgActorIndex],&g_slgFlags)){g_slgActionsDone|=2;SlgSetActorState(&g_slgState.actors[g_slgActorIndex],0);g_aiReturnStep=7;SlgSetMode(p,81);}break;
case 80:JokidamaAiAttack(p);g_aiReturnStep=7;break;
case 81:if(!SlgIsAnyActorInState(15))AiEndTurn(p);break;
default:g_aiCommand = (char*)&g_jokidamaAiCommand;AiFindAttackCells(0);AiFindNearestPlayerUnit();if(g_aiTarget==65535){AiEndTurn(p);return;}if(p->mode==0){p->mode=80;g_aiStep=0;SlgScrollToActor(g_slgActorIndex);return;}SlgRunCommonMode(p);
}}

/* Finds (into g_aiTarget) the nearest of the player's units on the cells the acting actor can reach (the
   distance: rows + columns * 2). */
void AiFindNearestPlayerUnit(void){
short cell[2],self[2];
unsigned short distance=100;
g_aiTarget=0xffff;
SlgSnapToCell(self,(short)(g_slgState.actors[g_slgActorIndex].x>>16),(short)(g_slgState.actors[g_slgActorIndex].y>>16));
SlgPixelToCell(self,self[0],self[1]);
signed char i=0;
if(D_00AF5850>0) do {
 SlgPixelToCell(cell,(short)D_00AF5040[i*2],(short)D_00AF5040[i*2+1]);
 unsigned short id=g_slgCellActors[cell[0]+cell[1]*22];
 if(id!=0xffff && !g_slgState.actors[id].field_07){
  SlgPixelToCell(cell,(short)(g_slgState.actors[id].x>>16),(short)(g_slgState.actors[id].y>>16));
  int dx=abs(cell[0]-self[0]);
  int dy=abs(cell[1]-self[1]);
  if(distance>dy+dx*2){distance=dy+dx*2;g_aiTarget=id;}
 }
 ++i;
}while(i<D_00AF5850);
}

void FakeWakijiUnmask(SlgMainState* p);
/* The steam ball's attack: once the screen is there, aims at its own cell (a special attack when its kiai is full)
   and starts it. */
void JokidamaAiAttack(SlgMainState* p){
 short point[2];
 if(SlgScrollStep(&g_slgState)==1){
 SlgActor* self=&g_slgState.actors[g_slgActorIndex];
 SlgSnapToCell(point,(int)(short)(self->x>>16),(int)(short)(self->y>>16));
 g_slgState.mapX=point[0];g_slgState.mapY=point[1];
 if(self->unit.maxKiai==self->unit.kiai && self->unit.maxKiai){self->unit.attackKind=ATTACK_SPECIAL;g_slgAttackKind=1;}
 else{self->unit.attackKind=ATTACK_NORMAL;g_slgAttackKind=0;}
 g_slgModeStep=0;SlgSetMode(p,2);g_aiStep=g_aiReturnStep;g_aiReturnStep=7;
 }
}

/* The steam stand's AI (JOKI_STAND): marks every other actor on its cell (its attackKind: the stand's index; flags
   0x800), then the common AI. */
void JokiStandAi(SlgMainState* p) {
 short pos[2], pos2[2];
 SlgActor* self=&g_slgState.actors[g_slgActorIndex];
 short n=SLG_ACTOR_COUNT32;
 short i;
 SlgSnapToCell(pos,(int)(short)(self->x>>16),(int)(short)(self->y>>16));
 SlgPixelToCell(pos,(int)pos[0],(int)pos[1]);
 for(i=0;i<n;i++) {
   SlgActor* other=&g_slgState.actors[i];
   if(self!=other) {
    SlgSnapToCell(pos2,(int)(short)(other->x>>16),(int)(short)(other->y>>16));
    SlgPixelToCell(pos2,(int)pos2[0],(int)pos2[1]);
    if(pos[0]==pos2[0] && pos[1]==pos2[1]) { other->unit.attackKind=self->index; other->flags|=0x800; }
   }
 }
 AiEndTurn(p);
}

/* The fake Wakiji's AI (FAKE_WAKIJI): by its placement's group, 0 and 1 the unmasking (FakeWakijiUnmask), 2 and 3 the
   common AI. */
void FakeWakijiAi(SlgMainState* p){
 int group=(unsigned int)(signed char)g_slgState.mapData->units[g_slgState.actors[g_slgActorIndex].kind].group&255u;  /* (the game's: sign-extended, then masked) */
 switch(group){
 case 0: case 1: FakeWakijiUnmask(p); break;
 case 2: case 3: AiEndTurn(p); break;
 }
}
void SlgPutActorAt(SlgActor* actor, int x, int y);
void SlgPlaceActor(SlgActor* actor, int);
int SlgNewActor(SlgPlacement* placement, int kind);    /* an actor of the placement: its index */
void BenibachiReset(SlgActor* actor);
void SlgFindAreaCells(short* point, short range);          /* the cells within range of the point (into D_00AF5040) */
void SlgSumUnitValues(SlgUnitData* unit);
/* The fake Wakiji unmasks: once flag 105 is set and one of the player's units is within 5 cells, it plays
   its action 6 and turns into a new actor of the map's 12th unit, in its place and facing its way, that acts next. */
void FakeWakijiUnmask(SlgMainState* p) {
char temp[12];
SlgActor* self=&g_slgState.actors[g_slgActorIndex];
SlgMainState* original=p;
switch((char)original->mode) { case 80:
if(SlgScrollStep(&g_slgState)==1) {self->state=6;SlgSetMode(original,85);}
break; case 85:
if(!self->state) {
self->step=255;
int id=SlgNewActor(&g_slgState.mapData->units[11],11);
SlgActor* next=&g_slgState.actors[id];
next->x=self->x;
next->y=self->y;
next->facing=self->facing;
((void (*)(SlgActor*,int,int,void*))SlgPutActorAt)(next,next->x,next->y,temp);   /* (the game passes a fourth argument) */
next->field_08=0; next->flags&=~1024u;
BenibachiReset(next);SlgSumUnitValues(&next->unit);
g_slgOrder[g_slgOrderCount++*2]=next->index;
g_slgActorIndex=(short)id;SlgSetMode(original,80);
g_aiStep=0;AiEndTurn(original);
}
break; default:
if(SlgGetEventFlag(105)==1) {
short* cell=(short*)&p;     /* (the game reuses the parameter's slot) */
SlgSnapToCell(cell,(int)(short)(self->x>>16),(int)(short)(self->y>>16));
SlgFindAreaCells(cell,5);
for(short i=0;i<D_00AF5850;i++) {
SlgPixelToCell(cell,(int)D_00AF5040[i*2],(int)D_00AF5040[i*2+1]);
unsigned short id=g_slgCellActors[cell[0]+cell[1]*22];
if(id!=65535 && !g_slgState.actors[id].field_07) {SlgSetMode(original,80);SlgScrollToActor((int)g_slgActorIndex);return;}
}}
AiEndTurn(original);
}
}

/* Puts the actor at (x, y) (16.16) and places it on the map. */
void SlgPutActorAt(SlgActor* actor, int x, int y)
{
  actor->x = x;
  actor->y = y;
  SlgPlaceActor(actor,0);
}

void WakijiFactoryMake(SlgMainState* p);
/* The Wakiji factory's AI (WAKIJI_FACTORY): every fourth turn (its anime's wait counts them), while fewer than 32
   actors are on the map and the cell below it to the right is free (or it is already making one), it makes a unit
   (WakijiFactoryMake); else the common AI. */
void WakijiFactoryAi(SlgMainState* p) {
 short pos[2];
 SlgActor* self=&g_slgState.actors[g_slgActorIndex];
 if((unsigned short)g_slgState.actorCount<32) {
 SlgAnime* counter=self->anime;
 if(counter->wait++>=3) {
 SlgSnapToCell(pos,(int)(short)(self->x>>16)+48,(int)(short)(self->y>>16)+24);
 SlgPixelToCell(pos,(int)pos[0],(int)pos[1]);
 if(g_slgCellActors[pos[0]+pos[1]*22]==65535 || g_wakijiFactoryMaking==1) {
 g_wakijiFactoryMaking=1; WakijiFactoryMake(p); return;
 }
 }
 }
 g_wakijiFactoryMaking=0; AiEndTurn(p);
}

/* The Wakiji factory makes a unit: its action 6, then the count starts again. */
void WakijiFactoryMake(SlgMainState* p) {
switch(p->mode) {
case 0: if(SlgScrollStep(&g_slgState)) { p->mode=80; g_aiStep=0; } break;
case 2: if(!g_slgState.actors[g_slgActorIndex].state) { g_slgState.actors[g_slgActorIndex].anime->wait=0; g_wakijiFactoryMaking=0; AiEndTurn(p); } break;
case 80: SlgSetMode(p,2); g_slgModeStep=0; SlgSetActorState(&g_slgState.actors[g_slgActorIndex],6); break;
default: SlgRunCommonMode(p); return;
}
}

void KoumaGenMake(SlgMainState* p);
/* The Kouma generator's AI (KOUMA_GEN): as the Wakiji factory's. */
void KoumaGenAi(SlgMainState* p) {
 short pos[2];
 SlgActor* self=&g_slgState.actors[g_slgActorIndex];
 if((unsigned short)g_slgState.actorCount<32) {
 SlgAnime* counter=self->anime;
 if(counter->wait++>=3) {
 if(g_koumaGenMaking==1) {KoumaGenMake(p);return;}
 SlgSnapToCell(pos,(int)(short)(self->x>>16)+48,(int)(short)(self->y>>16)+24);
 SlgPixelToCell(pos,(int)pos[0],(int)pos[1]);
 if(g_slgCellActors[pos[0]+pos[1]*22]==65535) {
 g_koumaGenMaking=1; KoumaGenMake(p); return;
 }
 }
 }
 g_koumaGenMaking=0; AiEndTurn(p);
}

/* The Kouma generator makes a unit. */
void KoumaGenMake(SlgMainState* p) {
switch(p->mode) {
case 0: if(SlgScrollStep(&g_slgState)) { p->mode=80; g_aiStep=0; } break;
case 2: if(!g_slgState.actors[g_slgActorIndex].state) { g_slgState.actors[g_slgActorIndex].anime->wait=0; g_koumaGenMaking=0; AiEndTurn(p); } break;
case 80: SlgSetMode(p,2); g_slgModeStep=0; SlgSetActorState(&g_slgState.actors[g_slgActorIndex],6); break;
default: SlgRunCommonMode(p); return;
}
}
