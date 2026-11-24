/* 12 functions from 0x004C4590 to 0x004C4D70: a task of the simulation (BenibachiAi runs it; g_benibachiAiSteps is its
   steps). One original object: its data is its C's.

   Benibachi's AI (BENIBACHI, unit 34): with one of the player's units in reach of a move, it goes for the one its
   command names (the nearest): it attacks it, moving to it first if it must (a special attack when its kiai is full),
   then moves away (AiPickCellNearPlayers's cell); with none in reach, mode 10 (unclear) and a few cells at random. */
#include "common.h"
#include <stdlib.h>
#include "slg.h"

/* The SLG's main task's state ("Slg::SlgMainTask"'s data, which the AI procs are called with): its +1 is the
   battle's mode (SlgSetMode sets it; the AI's own modes are 80, 81 ...). */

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
void SlgSetActorState(SlgActor* actor, int state);
int AiAttack(SlgMainState* p, SlgActor* actor, unsigned short* flags);   /* the attack (mode 2): 0 once over */
int AiMove(SlgMainState* p, SlgActor* actor, unsigned short* flags);   /* the move (mode 1): 0 once over */
int AiDefend(SlgMainState* p, SlgActor* actor, unsigned short* flags);   /* mode 10: 0 once over, 2 (unclear) */
int SlgRand();
void AiFindStrikeCells(int);       /* the cells the acting actor can move to (into D_00AF5040) */
void AiFindAttackCells(int);       /* the cells it can attack */
void AiFindMoveCells();
void AiPickTarget();          /* the actor its command names (g_aiTarget) */
void AiFindStrikeTarget(int);       /* the cells it can move to, and the actor its command names */
short AiFindAttackPositions(int);      /* a move towards the actor found: 0 none */
short AiPickCellNearPlayers();         /* a cell to move away to (its index in D_00AF5040): 0 none */

void BenibachiAiFindPlayerInReach(void);
void BenibachiAiCheckTarget(void);
void BenibachiAiApproachTarget(SlgMainState* p);
void BenibachiAiScrollForAttack(void);
void BenibachiAiStartAttack(SlgMainState* p);
void BenibachiAiMoveNearPlayers(SlgMainState* p);
void BenibachiAiScrollForDefend();
void BenibachiAiEnd(SlgMainState* p);
void BenibachiAiStartDefend(SlgMainState* p);
void func_004C49C0(void);
void BenibachiAiMoveRandomly(SlgMainState* p);
void BenibachiAi(SlgMainState* p);

/* Its command (aim at the nearest player unit) and its steps, by g_aiStep. */
AiCommand g_benibachiAiCommand = {2, 0, 'i', -1, {-1, -1, -1, -1}};
AiStep g_benibachiAiSteps[11] = {
    (AiStep)BenibachiAiFindPlayerInReach,
    (AiStep)BenibachiAiCheckTarget,
    BenibachiAiApproachTarget,
    (AiStep)BenibachiAiScrollForAttack,
    BenibachiAiStartAttack,
    BenibachiAiMoveNearPlayers,
    (AiStep)BenibachiAiScrollForDefend,
    BenibachiAiEnd,
    BenibachiAiStartDefend,
    (AiStep)func_004C49C0,
    BenibachiAiMoveRandomly,
};


/* Step 0: one of the player's units on a cell it can move to: step 1; else step 6. */
void BenibachiAiFindPlayerInReach(void) {
 short cell[2];
 AiFindStrikeCells(0);
 short i=0;
 for(;i<D_00AF5850;++i) {
  SlgPixelToCell(cell,D_00AF5040[i*2],D_00AF5040[i*2+1]);
  unsigned short id=g_slgCellActors[cell[0]+cell[1]*22];
  if(id!=0xffff && !g_slgState.actors[id].field_07) { g_aiStep=1; return; }
 }
 g_aiStep=6;
}

/* Step 1: the unit its command names: if it can attack it from here, step 3; else step 2, then 3. */
void BenibachiAiCheckTarget(void) {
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

/* Step 2: a move towards it (mode 1), if there is one, then the step to return to. */
void BenibachiAiApproachTarget(SlgMainState* p) {
 AiFindStrikeCells(0);
 AiPickTarget();
 if(!AiFindAttackPositions(0)) { g_aiStep=g_aiReturnStep; g_aiReturnStep=7; return; }
 SlgSetMode(p,1);
 g_aiStep=g_aiReturnStep;
 g_aiReturnStep=7;
 g_slgModeStep=0;
}

/* Step 3: shows the actor, then step 4, then 5. */
void BenibachiAiScrollForAttack(void) {
 SlgScrollToActor((int)g_slgActorIndex);
 g_aiStep=4;
 g_aiReturnStep=5;
}

/* Step 4: once the screen is there, the attack (mode 2; a special one when its kiai is full). */
void BenibachiAiStartAttack(SlgMainState* p){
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

/* Step 5: a move away (mode 1), if AiPickCellNearPlayers finds a cell, then the end. */
void BenibachiAiMoveNearPlayers(SlgMainState* p){
 short i=AiPickCellNearPlayers();
 if(i==0){ g_aiStep=g_aiReturnStep; g_aiReturnStep=7; return; }
 g_aiMoveX=D_00AF5040[i*2]; g_aiMoveY=D_00AF5040[i*2+1];
 SlgSetMode(p,1);
 g_aiStep=g_aiReturnStep; g_aiReturnStep=7; g_slgModeStep=0;
}

/* Step 6: shows the actor, the cursor on it, then step 8, then 10. */
void BenibachiAiScrollForDefend(){
short pos[2];SlgScrollToActor((int)g_slgActorIndex);SlgActor* self=&g_slgState.actors[g_slgActorIndex];
SlgSnapToCell(pos,(int)(short)(self->x>>16),(int)(short)(self->y>>16));
g_slgState.mapX=pos[0];g_slgState.mapY=pos[1];g_aiReturnStep=10;g_aiStep=8;
}
/* Step 7: the end (the common AI). */
void BenibachiAiEnd(SlgMainState* p) { AiEndTurn(p); }

/* Step 8: once the screen is there, mode 10 at its own cell, then the step to return to. */
void BenibachiAiStartDefend(SlgMainState* p){
 short point[2];
 if(SlgScrollStep(&g_slgState)==1){
 SlgSnapToCell(point,(int)(short)(g_slgState.actors[g_slgActorIndex].x>>16),(int)(short)(g_slgState.actors[g_slgActorIndex].y>>16));
 g_slgState.mapX=point[0];g_slgState.mapY=point[1];g_slgModeStep=0;SlgSetMode(p,10);g_aiStep=g_aiReturnStep;g_aiReturnStep=7;
 }
}

/* Step 9: nothing. */
void func_004C49C0(void) {
}

/* Step 10: a move to a random cell in reach, 3 to 7 away (rows + columns * 2; 20 tries), then the end. */
void BenibachiAiMoveRandomly(SlgMainState* p){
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
  g_aiStep=7;g_aiReturnStep=7;g_slgModeStep=0;
  return;
 }
}
g_aiStep=7;g_aiReturnStep=7;
}

/* Benibachi's AI: the modes 1 (its move), 2 (its attack), 10, 81 (waits for the destroyed), 80 (its steps) and 0
   (its turn's start); the others, the common ones. */
void BenibachiAi(SlgMainState* p)
{
  int r;
  switch (p->mode) {
  case 2:
    r = AiAttack(p,&g_slgState.actors[g_slgActorIndex],&g_slgFlags);
    if (r == 0) {
      g_slgActionsDone |= 2;
      SlgSetActorState(&g_slgState.actors[g_slgActorIndex],0);
      g_aiReturnStep = 7;
      SlgSetMode(p,81);
      return;
    }
    break;
  case 1:
    r = AiMove(p,&g_slgState.actors[g_slgActorIndex],&g_slgFlags);
    if (r == 0) {
      g_slgActionsDone |= 1;
      SlgSetActorState(&g_slgState.actors[g_slgActorIndex],0);
      g_aiReturnStep = 7;
      SlgSetMode(p,80);
    }
    SlgScrollStep(&g_slgState);
    return;
  case 10:
    r = AiDefend(p,&g_slgState.actors[g_slgActorIndex],&g_slgFlags);
    if (r == 0) {
      g_slgActionsDone |= 4;
      SlgSetActorState(&g_slgState.actors[g_slgActorIndex],0);
      SlgSetMode(p,80);
      return;
    }
    if (r == 2) {
      SlgSetMode(p,17);
      return;
    }
    break;
  case 81:
    if (SlgIsAnyActorInState(15) == 0) {
      SlgSetMode(p,80);
      return;
    }
    break;
  case 80:
    g_aiCommand = (char*)&g_benibachiAiCommand;
    g_benibachiAiSteps[g_aiStep](p);
    return;
  case 0:
    p->mode = 80;
    g_aiStep = 0;
    SlgScrollToActor(g_slgActorIndex);
    return;
  default:
    SlgRunCommonMode(p);
    break;
  }
}
