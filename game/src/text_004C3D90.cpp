/* 10 functions from 0x004C3D90 to 0x004C4590: a task of the simulation (KonoeAi runs it; g_konoeAiSteps is its
   steps). One original object: its data is its C's.

   The Konoe's AI (KONOE, unit 35): it attacks the unit its command names (the nearest of the player's) if it can
   reach it, then looks for another, of another unit type, to attack in the same turn (g_konoeAttackedType: the type it
   attacked, 0x80 none yet); else it moves towards one, or a few cells at random. */
#include "common.h"
#include "slg.h"
#include "stdlib.h"

/* The SLG's main task's state ("Slg::SlgMainTask"'s data, which the AI procs are called with): its +1 is the
   battle's mode (SlgSetMode sets it; the AI's own modes are 80, 81 ...). */

/* An AI command (g_aiCommand points at one; text_004BF210 follows it). */
struct AiCommand {
    char kind;                  /* +0x00 */
    char aim;                   /* +0x01 what it aims at */
    char whom;                  /* +0x02 'i' the nearest player unit ... (this AI puts a unit type there) */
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
void func_0047F630(int);
int SlgRand();
void AiFindStrikeCells(int);       /* the cells the acting actor can move to (into D_00AF5040) */
void AiFindAttackCells(int);       /* the cells it can attack */
void AiFindMoveCells();
void AiFindStrikeTarget(int);       /* the cells it can move to, and the actor its command names (g_aiTarget) */
short AiFindAttackPositions(int);      /* a move towards the actor found: 0 none */

void KonoeAiCheckTarget(void);
void KonoeAiScrollForAttack(void);
void KonoeAiStartAttack(SlgMainState* p);
void KonoeAiStartAttackThenEnd(SlgMainState* p);
void KonoeAiFindNextTarget();
void KonoeAiMoveRandomly(SlgMainState* p);
void KonoeAiEnd(SlgMainState* p);
void KonoeAiCheckNextTarget();
void KonoeAiApproachTarget(SlgMainState* p);

/* Its command (g_aiCommand points at it: aim at the nearest player unit; its whom then gets the unit type attacked)
   and its steps, by g_aiStep. */
AiCommand g_konoeAiCommand = {2, 0, 'i', -1, {-1, -1, -1, -1}};
AiStep g_konoeAiSteps[9] = {
    (AiStep)KonoeAiCheckTarget, (AiStep)KonoeAiScrollForAttack,
    KonoeAiStartAttack, (AiStep)KonoeAiFindNextTarget,
    KonoeAiMoveRandomly, KonoeAiEnd,
    (AiStep)KonoeAiCheckNextTarget, KonoeAiApproachTarget,
    KonoeAiStartAttackThenEnd,
};

char g_konoeAttackedType = 0;       /* the unit type it attacked this turn (0x80: none yet) */
int D_00B0084C[6] = {0};   /* (nothing refers to it by its address) */


/* Step 0: the unit its command names, if it can reach it: then aim at it (step 1, then 3), else step 3. */
void KonoeAiCheckTarget(void) {
 short pos[2];
 short i;
 g_konoeAttackedType=0x80;
 AiFindStrikeTarget(0);
 AiFindAttackCells(0);
 if(g_aiTarget!=0xffff) {
 for(i=0;i<D_00AF5850;i++) {
 SlgPixelToCell(pos,(int)D_00AF5040[i*2],(int)D_00AF5040[i*2+1]);
 if(g_slgCellActors[pos[0]+pos[1]*22]==g_aiTarget) {
 g_aiStep=1;
 g_aiReturnStep=3;
 g_aiCommand[2]=g_slgState.actors[g_aiTarget].unitType;
 g_konoeAttackedType=g_aiCommand[2];
 return;
 }
 }
 }
 g_aiStep=3;
}

/* Step 1: shows the actor, then step 2. */
void KonoeAiScrollForAttack(void) {
    SlgScrollToActor(g_slgActorIndex);
    g_aiStep = 2;
}

/* Step 2: once the screen is there, the attack (mode 2, a normal one at its own cell), then the step to return to. */
void KonoeAiStartAttack(SlgMainState* p){
 short point[2];
 if(SlgScrollStep(&g_slgState)==1){
 SlgActor* self=&g_slgState.actors[g_slgActorIndex];
 SlgSnapToCell(point,(int)(short)(self->x>>16),(int)(short)(self->y>>16));
 g_slgState.mapX=point[0];g_slgState.mapY=point[1];self->unit.attackKind=ATTACK_NORMAL;g_slgAttackKind=0;g_slgModeStep=0;SlgSetMode(p,2);g_aiStep=g_aiReturnStep;
 }
}

/* Step 8: as step 2, then step 5 (the end). */
void KonoeAiStartAttackThenEnd(SlgMainState* p){
short xy[2];
if(SlgScrollStep(&g_slgState)==1){
SlgActor* self=&g_slgState.actors[g_slgActorIndex];
SlgSnapToCell(xy,(int)(short)(self->x>>16),(int)(short)(self->y>>16));
g_slgState.mapX=xy[0];g_slgState.mapY=xy[1];self->unit.attackKind=ATTACK_NORMAL;g_slgAttackKind=0;g_slgModeStep=0;
SlgSetMode(p,2);g_aiStep=5;
}
}

/* Step 3: a unit to attack after moving: none attacked yet, the one the command names; else another of the player's
   units in reach, of another type than the one attacked (step 6, then 8); else step 4. */
void KonoeAiFindNextTarget() {
 short a[2];
 AiFindStrikeCells(0);
 AiFindStrikeTarget(0);
 if(g_konoeAttackedType==(char)0x80) {
  AiFindStrikeTarget(0);
  if(g_aiTarget!=0xffff) { g_aiStep=6; g_aiReturnStep=8; return; }
 } else {
  for(short i=0;i<D_00AF5850;++i) {
   SlgPixelToCell(a,D_00AF5040[i*2],D_00AF5040[i*2+1]);
   unsigned short id=g_slgCellActors[a[0]+a[1]*22];
   if(id!=0xffff && !g_slgState.actors[id].field_07 && (char)g_slgState.actors[id].unitType!=g_konoeAttackedType) {
    g_aiTarget=id;
    g_aiCommand[2]=g_slgState.actors[id].unitType;
    g_konoeAttackedType=g_aiCommand[2];
    g_aiStep=6; g_aiReturnStep=8; return;
   }
  }
 }
 g_aiStep=4;
}

/* Step 4: a move to a random cell in reach, 3 to 7 away (rows + columns * 2; 20 tries), then step 5. */
void KonoeAiMoveRandomly(SlgMainState* p){
short a[2],b[2];
short i,n;
SlgSnapToCell(a,(int)(short)(g_slgState.actors[g_slgActorIndex].x>>16),(int)(short)(g_slgState.actors[g_slgActorIndex].y>>16));
SlgPixelToCell(a,(int)a[0],(int)a[1]);
AiFindMoveCells();
n=0x14;
while(n-->0) {
 i=(short)(SlgRand()%D_00AF5850);
 SlgPixelToCell(b,(int)D_00AF5040[i*2],(int)D_00AF5040[i*2+1]);
 int d=abs(a[0]-b[0])*2+abs(a[1]-b[1]);
 if(d<8 && d>2) {
  g_aiMoveX=D_00AF5040[i*2];g_aiMoveY=D_00AF5040[i*2+1];
  SlgSetMode(p,1);
  g_aiStep=5;g_slgModeStep=0;
  return;
 }
}
g_aiStep=5;
}

/* Step 5: the end (the common AI). */
void KonoeAiEnd(SlgMainState* p) { AiEndTurn(p); }

/* Step 6: the unit found, if it can reach it now: aim at it (step 1, then 5), else step 7. */
void KonoeAiCheckNextTarget() {
short xy[2];
AiFindStrikeCells(0); AiFindStrikeTarget(0); AiFindAttackCells(0);
for(short i=0;i<D_00AF5850;++i) { SlgPixelToCell(xy,D_00AF5040[i*2],D_00AF5040[i*2+1]); if(g_slgCellActors[xy[0]+xy[1]*22]==g_aiTarget) { g_aiStep=1; g_aiReturnStep=5; return; } }
g_aiStep=7;
}

/* Step 7: a move towards the unit found (mode 1), if there is one, then the step to return to. */
void KonoeAiApproachTarget(SlgMainState* p) {
 AiFindStrikeCells(0);
 AiFindStrikeTarget(0);
 if(!AiFindAttackPositions(0)) { g_aiStep=g_aiReturnStep; g_aiReturnStep=5; return; }
 SlgSetMode(p,1);
 g_aiStep=g_aiReturnStep;
 g_slgModeStep=0;
}

/* The Konoe's AI: the modes 1 (its move), 2 (its attack), 10, 81 (waits for the destroyed), 80 (its steps) and 0
   (its turn's start); the others, the common ones. */
void KonoeAi(SlgMainState* p) {
int r;
switch(p->mode){
case 2:
r=AiAttack(p,&g_slgState.actors[g_slgActorIndex],&g_slgFlags);
if(!r){g_slgActionsDone|=2;SlgSetActorState(&g_slgState.actors[g_slgActorIndex],0);g_aiReturnStep=5;SlgSetMode(p,81);}break;
case 1:
r=AiMove(p,&g_slgState.actors[g_slgActorIndex],&g_slgFlags);
if(!r){g_slgActionsDone|=1;SlgSetActorState(&g_slgState.actors[g_slgActorIndex],0);g_aiReturnStep=5;SlgSetMode(p,80);}
SlgScrollStep(&g_slgState);break;
case 10:
r=AiDefend(p,&g_slgState.actors[g_slgActorIndex],&g_slgFlags);
if(!r){g_slgActionsDone|=4;SlgSetActorState(&g_slgState.actors[g_slgActorIndex],0);SlgSetMode(p,80);return;}
if(r==2){func_0047F630(0);SlgSetMode(p,17);}break;
case 81:if(!SlgIsAnyActorInState(15))SlgSetMode(p,80);break;
case 80:g_aiCommand=(char*)&g_konoeAiCommand;g_konoeAiSteps[g_aiStep](p);break;
case 0:p->mode=80;g_aiStep=0;SlgScrollToActor((int)g_slgActorIndex);break;
default:SlgRunCommonMode(p);break;
}}
