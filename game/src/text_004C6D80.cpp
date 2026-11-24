/* 18 functions from 0x004C6D80 to 0x004C7A90: a task of the simulation (HyojinAi runs it; g_hyojinAiSteps is its
   steps). One original object: its data is its C's.

   Hyojin's AI (HYOJIN, unit 29; once flag 170 is set, before it the common AI): with its kiai full, a special attack
   at the unit its command names (the nearest of the player's), moving to it first if it must; else a normal one;
   after an attack it moves away (AiPickCellNearPlayers's cell); with none of the player's units in reach, mode 10 or 8 (its
   action 11), then a few cells at random. */
#include "common.h"
#include "stdlib.h"
#include <stdlib.h>
#include "slg.h"

/* The SLG's main task's state ("Slg::SlgMainTask"'s data, which the AI procs are called with): its +1 is the
   battle's mode (SlgSetMode sets it; the AI's own modes are 80, 81 ...). */

/* g_slgFlags as the modes' handlers get it (&g_slgFlags): the flags, then the mode's own step (g_slgModeStep: SlgSetMode
   zeroes it). */
struct SlgModeFlags {
    unsigned short flags;       /* +0x00 g_slgFlags */
    unsigned char step;         /* +0x02 g_slgModeStep */
};
LAYOUT_CHECK(SlgModeFlags, OFFSET_IS(SlgModeFlags, step, 2));

/* An AI command (g_aiCommand points at one; text_004BF210 follows it). */
struct AiCommand {
    char kind;                  /* +0x00 */
    char aim;                   /* +0x01 what it aims at */
    char whom;                  /* +0x02 'i' the nearest player unit ... */
    char field_03;              /* +0x03 */
    int field_04[4];            /* +0x04 points and areas (shorts; none here) */
};

typedef void (*AiStep)(SlgMainState* p);

extern unsigned short g_slgCellActors[];    /* the actor on each cell (22 a row), 0xFFFF none */
extern char g_slgModeStep;
extern char g_slgActionsDone;                     /* what the acting actor did this turn: 1 moved, 2 attacked, 4 ... */
extern unsigned short g_aiTarget;           /* the actor the AI found (text_004BF210's), 0xFFFF none */
extern char g_slgAttackKind;                     /* the attack is a special one */
extern short g_aiMoveX, g_aiMoveY;        /* where the AI moves to (pixels) */

void SlgSetMode(SlgMainState* p, unsigned char mode);
void SlgRunCommonMode(SlgMainState* p);       /* the common modes (the end of the acting unit's turn ...) */
void AiEndTurn(SlgMainState* p);       /* the common AI (text_004BF210) */
int SlgScrollStep(SlgState* slg);          /* scrolls the screen on: 1 once it is where it goes */
void SlgScrollToActor(int actor);              /* centres the screen on the actor */
void SlgSnapToCell(short* point, int x, int y);   /* the middle of the cell at a point, in pixels */
void SlgPixelToCell(short* cell, int x, int y);    /* the map's cell (column, row) at a point */
int SlgIsAnyActorInState(int state);               /* whether an actor is in that state */
int SlgGetEventFlag(int flag);                /* tests an event flag */
void SlgSetActorState(SlgActor* actor, int state);
int AiAttack(SlgMainState* p, SlgActor* actor, unsigned short* flags);   /* the attack (mode 2): 0 once over */
int AiMove(SlgMainState* p, SlgActor* actor, unsigned short* flags);   /* the move (mode 1): 0 once over */
int AiHeal(SlgMainState* p, SlgActor* actor, unsigned short* flags);   /* mode 9: 0 once over, 2 (unclear) */
int AiDefend(SlgMainState* p, SlgActor* actor, unsigned short* flags);   /* mode 10: 0 once over, 2 (unclear) */
void func_0047F630(int);
void SlgCommandDone(int);
int SlgRand();
void AiFindStrikeCells(int);       /* the cells the acting actor can move to (into D_00AF5040) */
void AiFindAttackCells(int);       /* the cells it can attack */
void AiFindMoveCells();
void AiFindStrikeTarget(int);       /* the cells it can move to, and the actor its command names */
short AiFindAttackPositions(int);      /* a move towards the actor found: 0 none */
short AiPickCellNearPlayers();         /* a cell to move away to (its index in D_00AF5040): 0 none */

void HyojinAiPickAction();
void HyojinAiCheckTarget(void);
void HyojinAiApproachTarget(SlgMainState* p);
void HyojinAiScrollForAttack(void);
void HyojinAiStartAttack(SlgMainState* p);
void HyojinAiCheckSpecialTarget(void);
void HyojinAiApproachForSpecial(SlgMainState* p);
void HyojinAiScrollForSpecial(void);
void HyojinAiStartSpecial(SlgMainState* p);
void HyojinAiMoveNearPlayers(SlgMainState* p);
void HyojinAiScrollAndPickMode();
void HyojinAiEnd(SlgMainState* p);
void HyojinAiStartDefend(SlgMainState* p);
void HyojinAiStartMode8(SlgMainState* p);
void HyojinAiMoveRandomly(SlgMainState* p);

/* Its command (aim at the nearest player unit) and its steps, by g_aiStep. */
AiCommand g_hyojinAiCommand = {2, 0, 'i', -1, {-1, -1, -1, -1}};
AiStep g_hyojinAiSteps[15] = {
    (AiStep)HyojinAiPickAction,
    (AiStep)HyojinAiCheckTarget,
    HyojinAiApproachTarget,
    (AiStep)HyojinAiScrollForAttack,
    HyojinAiStartAttack,
    HyojinAiMoveNearPlayers,
    (AiStep)HyojinAiScrollAndPickMode,
    HyojinAiEnd,
    HyojinAiStartDefend,
    HyojinAiStartMode8,
    HyojinAiMoveRandomly,
    (AiStep)HyojinAiCheckSpecialTarget,
    HyojinAiApproachForSpecial,
    (AiStep)HyojinAiScrollForSpecial,
    HyojinAiStartSpecial,
};


/* Step 0: kiai full and one of the player's units in reach after a move, step 11; one in reach of a move: step 1;
   else step 6. */
void HyojinAiPickAction() {
short pos[2]; short i;
SlgActor* self=&g_slgState.actors[g_slgActorIndex];
if(self->unit.maxKiai==self->unit.kiai && self->unit.maxKiai!=0){
AiFindStrikeCells(1);
for(i=0;i<D_00AF5850;i++){
SlgPixelToCell(pos,(int)D_00AF5040[i*2],(int)D_00AF5040[i*2+1]);
unsigned short id=g_slgCellActors[pos[0]+pos[1]*22];
if(id!=65535 && !g_slgState.actors[id].field_07) {SlgScrollToActor(g_slgActorIndex);g_aiStep=11;return;}
}}
AiFindStrikeCells(0);
for(i=0;i<D_00AF5850;i++){
SlgPixelToCell(pos,(int)D_00AF5040[i*2],(int)D_00AF5040[i*2+1]);
unsigned short id=g_slgCellActors[pos[0]+pos[1]*22];
if(id!=65535 && !g_slgState.actors[id].field_07) {g_aiStep=1;return;}
}
g_aiStep=6;
}

/* Step 1: the unit its command names: if it can attack it from here, step 3; else step 2, then 3. */
void HyojinAiCheckTarget(void) {
 short cell[2];
 AiFindStrikeTarget(0);
 AiFindAttackCells(0);
 short i=0;
 for(;i<D_00AF5850;++i) {
  SlgPixelToCell(cell,D_00AF5040[i*2],D_00AF5040[i*2+1]);
  if(g_slgCellActors[cell[0]+cell[1]*22]==g_aiTarget) { g_aiStep=3; return; }
 }
 g_aiStep=2;
 g_aiReturnStep=3;
}

/* Step 2: a move towards the unit (mode 1), then the step to return to; none: the end. */
void HyojinAiApproachTarget(SlgMainState* p){
 if(AiFindAttackPositions(0)==0){ g_aiReturnStep=g_aiStep=7; return; }
 SlgSetMode(p,1);
 g_aiStep=g_aiReturnStep; g_aiReturnStep=7; g_slgModeStep=0;
}

/* Step 3: shows the actor, then step 4, then 5. */
void HyojinAiScrollForAttack(void) {
 SlgScrollToActor((int)g_slgActorIndex);
 g_aiStep=4;
 g_aiReturnStep=5;
}

/* Step 4: once the screen is there, a normal attack (mode 2), then the step to return to. */
void HyojinAiStartAttack(SlgMainState* p){
 short point[2];
 if(SlgScrollStep(&g_slgState)==1){
 SlgActor* self=&g_slgState.actors[g_slgActorIndex];
 SlgSnapToCell(point,(int)(short)(self->x>>16),(int)(short)(self->y>>16));
 g_slgState.mapX=point[0];g_slgState.mapY=point[1];self->unit.attackKind=ATTACK_NORMAL;g_slgAttackKind=0;g_slgModeStep=0;SlgSetMode(p,2);g_aiStep=g_aiReturnStep;g_aiReturnStep=7;
 }
}

/* Step 11: the unit in reach of a special attack: step 13; else step 12, then 13. */
void HyojinAiCheckSpecialTarget(void) {
 short cell[2];
 AiFindStrikeTarget(1);
 AiFindAttackCells(1);
 short i=0;
 for(;i<D_00AF5850;++i) {
  SlgPixelToCell(cell,D_00AF5040[i*2],D_00AF5040[i*2+1]);
  if(g_slgCellActors[cell[0]+cell[1]*22]==g_aiTarget) { g_aiStep=0xd; return; }
 }
 g_aiStep=0xc;
 g_aiReturnStep=0xd;
}

/* Step 12: a move towards the unit (mode 1, in reach of a special attack), then the step to return to; none: the
   end. */
void HyojinAiApproachForSpecial(SlgMainState* p){
 if(AiFindAttackPositions(1)==0){ g_aiStep=7; g_aiReturnStep=7; return; }
 SlgSetMode(p,1);
 g_aiStep=g_aiReturnStep; g_aiReturnStep=7; g_slgModeStep=0;
}

/* Step 13: shows the actor, then step 14, then 5. */
void HyojinAiScrollForSpecial(void) {
 SlgScrollToActor((int)g_slgActorIndex);
 g_aiStep=0xe;
 g_aiReturnStep=5;
}

/* Step 14: once the screen is there, the special attack (mode 2), then the step to return to. */
void HyojinAiStartSpecial(SlgMainState* p){
 short point[2];
 if(SlgScrollStep(&g_slgState)==1){
 SlgActor* self=&g_slgState.actors[g_slgActorIndex];
 SlgSnapToCell(point,(int)(short)(self->x>>16),(int)(short)(self->y>>16));
 g_slgState.mapX=point[0];g_slgState.mapY=point[1];self->unit.attackKind=ATTACK_SPECIAL;g_slgAttackKind=1;g_slgModeStep=0;SlgSetMode(p,2);g_aiStep=g_aiReturnStep;g_aiReturnStep=7;
 }
}

/* Step 5: a move away (mode 1, AiPickCellNearPlayers's cell), then the step to return to. */
void HyojinAiMoveNearPlayers(SlgMainState* p){
 short i=AiPickCellNearPlayers();
 if(i==0){ g_aiStep=g_aiReturnStep; g_aiReturnStep=7; return; }
 g_aiMoveX=D_00AF5040[i*2]; g_aiMoveY=D_00AF5040[i*2+1];
 SlgSetMode(p,1);
 g_aiStep=g_aiReturnStep; g_aiReturnStep=7; g_slgModeStep=0;
}

short HyojinAiCountFarUnits();
/* Step 6: shows the actor, the cursor on it, then step 10 after; kiai full, step 8 (mode 10); fewer than 3 of the
   player's units 3 cells or more from actor 0, step 9 (mode 8); else 9 below half its hit points, 8 from half up. */
void HyojinAiScrollAndPickMode(){
short pos[2];SlgScrollToActor((int)g_slgActorIndex);SlgActor* self=&g_slgState.actors[g_slgActorIndex];
SlgSnapToCell(pos,(int)(short)(self->x>>16),(int)(short)(self->y>>16));
g_slgState.mapX=pos[0];g_slgState.mapY=pos[1];g_aiReturnStep=10;
if(self->unit.maxKiai==self->unit.kiai){g_aiStep=8;return;}
if((unsigned short)HyojinAiCountFarUnits()<3){g_aiStep=9;return;}
g_aiStep=(self->unit.hp<(self->unit.maxHp>>1))+8;
}

/* How many of the player's units are 3 cells or more (rows + columns * 2) from actor 0. */
short HyojinAiCountFarUnits() {
 /* (the game's index form: it walks a pointer at each actor's y, from D_00AE5280, g_slgState.actors[0].y: field_07 at -17,
    x at -4; an SlgActor* or &g_slgState.actors[0].y schedules its registers differently) */
 extern int D_00AE5280;
 short a[2],b[2]; short count=0;
 SlgSnapToCell(b,(int)(short)(g_slgState.actors[0].x>>16),(int)(short)(g_slgState.actors[0].y>>16)); SlgPixelToCell(b,(int)b[0],(int)b[1]);
 if((short)*(int*)&g_slgState.actorCount>0) {
  unsigned p=(unsigned)&D_00AE5280; int n=(short)*(int*)&g_slgState.actorCount;
  do {
   if(!*(char*)(p-17u)){
    SlgSnapToCell(a,(int)(short)(*(int*)(p-4u)>>16),(int)(short)(*(int*)p>>16));SlgPixelToCell(a,(int)a[0],(int)a[1]);
    if(abs(b[1]-a[1])+2*abs(b[0]-a[0])>=3)++count;
   }
   p+=sizeof(SlgActor);
  }while(--n);
 }
 return count;
}

/* Step 7: the end (the common AI). */
void HyojinAiEnd(SlgMainState* p)
{
    AiEndTurn(p);
}

/* Step 8: once the screen is there, mode 10 at its own cell, then the step to return to. */
void HyojinAiStartDefend(SlgMainState* p){
 short point[2];
 if(SlgScrollStep(&g_slgState)==1){
 SlgSnapToCell(point,(int)(short)(g_slgState.actors[g_slgActorIndex].x>>16),(int)(short)(g_slgState.actors[g_slgActorIndex].y>>16));
 g_slgState.mapX=point[0];g_slgState.mapY=point[1];g_slgModeStep=0;SlgSetMode(p,10);g_aiStep=g_aiReturnStep;g_aiReturnStep=7;
 }
}

/* Step 9: once the screen is there, mode 8 (HyojinAiMode8) at its own cell, then the step to return to. */
void HyojinAiStartMode8(SlgMainState* p){
 short point[2];
 if(SlgScrollStep(&g_slgState)==1){
 SlgSnapToCell(point,(int)(short)(g_slgState.actors[g_slgActorIndex].x>>16),(int)(short)(g_slgState.actors[g_slgActorIndex].y>>16));
 g_slgState.mapX=point[0];g_slgState.mapY=point[1];g_slgModeStep=0;SlgSetMode(p,8);g_aiStep=g_aiReturnStep;g_aiReturnStep=7;
 }
}

/* Step 10: a move to a random cell in reach, 3 to 7 away (rows + columns * 2; 20 tries), then the end. */
void HyojinAiMoveRandomly(SlgMainState* p){
short a[2],b[2];
short i,n;
SlgSnapToCell(a,(int)(short)(g_slgState.actors[g_slgActorIndex].x>>16),(int)(short)(g_slgState.actors[g_slgActorIndex].y>>16));
SlgPixelToCell(a,(int)a[0],(int)a[1]);
AiFindMoveCells();
n=20;
while(n-->0) {
 i=(short)(SlgRand()%D_00AF5850);
 SlgPixelToCell(b,(int)D_00AF5040[i*2],(int)D_00AF5040[i*2+1]);
 int d=abs(a[0]-b[0])*2+abs(a[1]-b[1]);
 if(d<8 && d>2) {
  g_aiMoveX=D_00AF5040[i*2];g_aiMoveY=D_00AF5040[i*2+1];
  SlgSetMode(p,1);
  g_aiReturnStep=g_aiStep=7;g_slgModeStep=0;
  return;
 }
}
g_aiReturnStep=g_aiStep=7;
}

int HyojinAiMode8(SlgMainState* p, SlgActor* actor, SlgModeFlags* flags);
/* Hyojin's AI (once flag 170 is set; before, the common AI): the modes 1 (its move), 2 (its attack), 8, 9, 10, 81
   (waits for the destroyed), 80 (its steps) and 0 (its turn's start); the others, the common ones. */
void HyojinAi(SlgMainState* p){
if(!SlgGetEventFlag(0xaa)){AiEndTurn(p);return;}
switch(p->mode){
case 2:{int r=AiAttack(p,&g_slgState.actors[g_slgActorIndex],&g_slgFlags);if(!r){g_slgActionsDone|=2;SlgSetActorState(&g_slgState.actors[g_slgActorIndex],r);g_aiReturnStep=7;SlgSetMode(p,81);}break;}
case 1:{int r=AiMove(p,&g_slgState.actors[g_slgActorIndex],&g_slgFlags);if(!r){g_slgActionsDone|=1;SlgSetActorState(&g_slgState.actors[g_slgActorIndex],r);g_aiReturnStep=7;SlgSetMode(p,80);}SlgScrollStep(&g_slgState);break;}
case 9:{int r=AiHeal(p,&g_slgState.actors[g_slgActorIndex],&g_slgFlags);if(!r){g_slgActionsDone|=4;SlgSetActorState(&g_slgState.actors[g_slgActorIndex],0);SlgSetMode(p,80);return;}if(r==2){func_0047F630(0);SlgSetMode(p,17);}break;}
case 10:{int r=AiDefend(p,&g_slgState.actors[g_slgActorIndex],&g_slgFlags);if(!r){g_slgActionsDone|=4;SlgSetActorState(&g_slgState.actors[g_slgActorIndex],0);SlgSetMode(p,80);return;}if(r==2){func_0047F630(0);SlgSetMode(p,17);}break;}
case 8:{int r=HyojinAiMode8(p,&g_slgState.actors[g_slgActorIndex],(SlgModeFlags*)&g_slgFlags);if(!r){SlgCommandDone(17);g_slgActionsDone|=4;SlgSetMode(p,80);return;}if(r==2){func_0047F630(0);SlgSetMode(p,17);}break;}
case 81:if(!SlgIsAnyActorInState(15))SlgSetMode(p,80);break;
case 80:g_aiCommand = (char*)&g_hyojinAiCommand;g_hyojinAiSteps[g_aiStep](p);break;
case 0:p->mode=80;g_aiStep=0;SlgScrollToActor((int)g_slgActorIndex);break;
default:SlgRunCommonMode(p);break;
}}

/* Mode 8: the actor's action 11, until it is in state 8; 0 then. */
int HyojinAiMode8(SlgMainState* p, SlgActor* actor, SlgModeFlags* flags) {
switch(flags->step) {
case 0: SlgSetActorState(actor,11); flags->step=1; flags->flags=(flags->flags&0xfff7)|1; break;
case 1: if(actor->state==8) { flags->flags=(flags->flags&0xfffe)|8; return 0; } break;
} return 1;
}
