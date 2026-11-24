/* 27 functions from 0x004C4D70 to 0x004C5F80: two tasks of the simulation that share steps (KamuiAAi runs
   the one with g_kamuiAAiSteps's steps, Kamui2Ai the one with g_kamui2AiSteps's). One original object: its data is its
   C's.

   Kamui's AI, twice: KAMUI_A's (unit 31, KamuiAAi: once flag 110 is set) and KAMUI2's (unit 32, Kamui2Ai:
   once flag 120 is set; before, the common AI). Both go for the unit their command names (KAMUI_A's: actor 0; KAMUI2's:
   the nearest of the player's), attacking it from where they are or moving to it first; with none in reach they move
   (AiPickMoveCell's cell) or take mode 10 (unclear). KAMUI2 also takes mode 9 (unclear) when its hit points are low,
   a special attack when its kiai is full, and mode 8 (its action 11) when it is hurt and the player's units are near. */
#include "common.h"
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
    char whom;                  /* +0x02 'i' the nearest player unit ..., else an actor's number */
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
extern short g_aiAlly;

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
void AiFindStrikeCells(int);       /* the cells the acting actor can move to (into D_00AF5040) */
void AiFindAttackCells(int);       /* the cells it can attack */
void AiPickTarget();          /* the actor its command names (g_aiTarget) */
void AiFindStrikeTarget(int);       /* the cells it can move to, and the actor its command names */
short AiFindAttackPositions(int);      /* a move towards the actor found: 0 none */
short AiPickMoveCell();         /* a cell to move to (its index in D_00AF5040): 0 none */

void KamuiAAiFindPlayerInReach(void);
void func_004C4E10(void);
void KamuiAAiCheckTarget();
void func_004C4EC0();
void KamuiAAiPickAttack();
void KamuiAAiMove(SlgMainState* p);
void KamuiAAiScrollForAttack(void);
void KamuiAAiEnd(SlgMainState* p);
void KamuiAAiStartAttack(SlgMainState* p);
void KamuiAAiApproachTarget(SlgMainState* p);
void KamuiAAiMoveElseStay(SlgMainState* p);
void func_004C5170();
void KamuiAAiStartDefend(SlgMainState* p);
void KamuiAAi(SlgMainState* p);
void Kamui2AiPickAction();
void Kamui2AiStartHeal(SlgMainState* p);
void Kamui2AiCheckSpecialTarget();
void Kamui2AiScrollForSpecial(void);
void Kamui2AiStartSpecial(SlgMainState* p);
void Kamui2AiApproachForSpecial(SlgMainState* p);
void Kamui2AiStartAttack(SlgMainState* p);
void Kamui2AiScrollAndPickMode();
short Kamui2AiCountFarUnits();
void Kamui2AiStartDefend(SlgMainState* p);
void Kamui2AiStartMode8(SlgMainState* p);
void Kamui2Ai(SlgMainState* p);
int Kamui2AiMode8(SlgMainState* p, SlgActor* actor, SlgModeFlags* flags);

/* Their commands (KAMUI_A's: aim at actor 0; KAMUI2's: at the nearest player unit) and their steps, by g_aiStep. */
AiCommand g_kamuiAAiCommand = {2, 0, 0, -1, {-1, -1, -1, -1}};
AiCommand g_kamui2AiCommand = {2, 0, 'i', -1, {-1, -1, -1, -1}};
AiStep g_kamuiAAiSteps[13] = {
    (AiStep)KamuiAAiFindPlayerInReach,
    (AiStep)func_004C4E10,
    (AiStep)KamuiAAiCheckTarget,
    (AiStep)func_004C4EC0,
    (AiStep)KamuiAAiPickAttack,
    KamuiAAiMove,
    (AiStep)KamuiAAiScrollForAttack,
    KamuiAAiEnd,
    KamuiAAiStartAttack,
    KamuiAAiApproachTarget,
    KamuiAAiMoveElseStay,
    (AiStep)func_004C5170,
    KamuiAAiStartDefend,
};
AiStep g_kamui2AiSteps[18] = {
    (AiStep)Kamui2AiPickAction,
    Kamui2AiStartHeal,
    (AiStep)KamuiAAiCheckTarget,
    (AiStep)func_004C4EC0,
    (AiStep)KamuiAAiPickAttack,
    KamuiAAiMove,
    (AiStep)KamuiAAiScrollForAttack,
    KamuiAAiEnd,
    Kamui2AiStartAttack,
    KamuiAAiApproachTarget,
    KamuiAAiMoveElseStay,
    (AiStep)Kamui2AiScrollAndPickMode,
    Kamui2AiStartDefend,
    Kamui2AiStartMode8,
    (AiStep)Kamui2AiCheckSpecialTarget,
    (AiStep)Kamui2AiScrollForSpecial,
    Kamui2AiApproachForSpecial,
    Kamui2AiStartSpecial,
};


/* KAMUI_A's step 0: one of the player's units on a cell it can move to: step 2; else step 3. */
void KamuiAAiFindPlayerInReach(void) {
 short cell[2];
 AiFindStrikeCells(0);
 short i=0;
 for(;i<D_00AF5850;++i) {
  SlgPixelToCell(cell,D_00AF5040[i*2],D_00AF5040[i*2+1]);
  unsigned short id=g_slgCellActors[cell[0]+cell[1]*22];
  if(id!=0xffff && !g_slgState.actors[id].field_07) { g_aiStep=2; return; }
 }
 g_aiStep=3;
}

/* KAMUI_A's step 1: nothing. */
void func_004C4E10(void) {
}

/* Step 2: the unit its command names: if it can attack it from here, step 6, then 10; else step 9, then 6. */
void KamuiAAiCheckTarget() {
short xy[2];
AiFindStrikeTarget(0); AiFindAttackCells(0);
for(short i=0;i<D_00AF5850;++i) { SlgPixelToCell(xy,D_00AF5040[i*2],D_00AF5040[i*2+1]); if(g_slgCellActors[xy[0]+xy[1]*22]==g_aiTarget) { g_aiStep=6; g_aiReturnStep=10; return; } }
g_aiStep=9; g_aiReturnStep=6;
}

/* Step 3: step 9, then 11. */
void func_004C4EC0() { g_aiStep=9; g_aiReturnStep=11; }

/* Step 4: with its kiai full, the unit in reach of a special attack (step 15); else in reach of one (step 6), or
   none (step 5); then the end. */
void KamuiAAiPickAttack() {
SlgActor* self=&g_slgState.actors[g_slgActorIndex];
if(self->unit.maxKiai==self->unit.kiai && self->unit.maxKiai) {
AiFindAttackCells(1); AiPickTarget();
if(g_aiTarget!=0xffff) { g_aiStep=15; g_aiReturnStep=7; return; }
}
AiFindAttackCells(0); AiPickTarget();
g_aiStep=6;
if(g_aiTarget==0xffff) g_aiStep=5;
g_aiReturnStep=7;
}

/* Step 5: a move (mode 1) to AiPickMoveCell's cell, if any, then the step to return to. */
void KamuiAAiMove(SlgMainState* p){
 short i=AiPickMoveCell();
 if(i==0){ g_aiStep=g_aiReturnStep; g_aiReturnStep=7; return; }
 g_aiMoveX=D_00AF5040[i*2]; g_aiMoveY=D_00AF5040[i*2+1];
 SlgSetMode(p,1);
 g_aiStep=g_aiReturnStep; g_aiReturnStep=7; g_slgModeStep=0;
}

/* Step 6: shows the actor, then step 8. */
void KamuiAAiScrollForAttack(void) {
    SlgScrollToActor(g_slgActorIndex);
    g_aiStep = 8;
}
/* Step 7: the end (the common AI). */
void KamuiAAiEnd(SlgMainState* p) { AiEndTurn(p); }

/* KAMUI_A's step 8: once the screen is there, the attack (mode 2, not a special one), then the step to return to. */
void KamuiAAiStartAttack(SlgMainState* p){
 short point[2];
 if(SlgScrollStep(&g_slgState)==1){
 SlgSnapToCell(point,(int)(short)(g_slgState.actors[g_slgActorIndex].x>>16),(int)(short)(g_slgState.actors[g_slgActorIndex].y>>16));
 g_slgState.mapX=point[0];g_slgState.mapY=point[1];g_slgModeStep=0;g_slgAttackKind=0;SlgSetMode(p,2);g_aiStep=g_aiReturnStep;g_aiReturnStep=7;
 }
}

/* Step 9: a move towards the unit found (mode 1), then the step to return to; none: step 12. */
void KamuiAAiApproachTarget(SlgMainState* p){
 if(AiFindAttackPositions(0)==0){ g_aiStep=12; g_aiReturnStep=7; return; }
 SlgSetMode(p,1);
 g_aiStep=g_aiReturnStep; g_aiReturnStep=7; g_slgModeStep=0;
}

/* Step 10: a move (mode 1) to AiPickMoveCell's cell, then the step to return to; none: step 11. */
void KamuiAAiMoveElseStay(SlgMainState* p){
 short i=AiPickMoveCell();
 if(i==0){ g_aiStep=11; g_aiReturnStep=7; return; }
 g_aiMoveX=D_00AF5040[i*2]; g_aiMoveY=D_00AF5040[i*2+1];
 SlgSetMode(p,1);
 g_aiStep=g_aiReturnStep; g_aiReturnStep=7; g_slgModeStep=0;
}

/* KAMUI_A's step 11: step 12. */
void func_004C5170(){ g_aiStep=12; }

/* KAMUI_A's step 12: once the screen is there, mode 10 at its own cell, then the step to return to. */
void KamuiAAiStartDefend(SlgMainState* p){
 short point[2];
 if(SlgScrollStep(&g_slgState)==1){
 SlgSnapToCell(point,(int)(short)(g_slgState.actors[g_slgActorIndex].x>>16),(int)(short)(g_slgState.actors[g_slgActorIndex].y>>16));
 g_slgState.mapX=point[0];g_slgState.mapY=point[1];g_slgModeStep=0;SlgSetMode(p,10);g_aiStep=g_aiReturnStep;g_aiReturnStep=7;
 }
}

/* KAMUI_A's AI (once flag 110 is set; before, the common AI): the modes 1 (its move), 2 (its attack), 10, 81 (waits
   for the destroyed), 80 (its steps) and 0 (its turn's start); the others, the common ones. */
void KamuiAAi(SlgMainState* p)
{
  int r;

  if (SlgGetEventFlag(110) == 0) {
    AiEndTurn(p);
    return;
  }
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
      func_0047F630(0);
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
    g_aiCommand = (char*)&g_kamuiAAiCommand;
    g_kamuiAAiSteps[g_aiStep](p);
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

/* func_004C5420 was a jump table of the function before it, not a function */

/* KAMUI2's step 0: hit points below a quarter (and heals left), mode 9 (step 1); kiai full, and
   the unit its command names in reach of a special attack after a move, step 14; that unit in reach of a move: step 2;
   else step 3. */
void Kamui2AiPickAction() {
short xy[2]; SlgActor* self=&g_slgState.actors[g_slgActorIndex];
if(self->unit.hp<(short)(self->unit.maxHp>>2) && self->unit.heals) { g_aiStep=1; g_aiAlly=g_slgActorIndex; return; }
if(self->unit.maxKiai==self->unit.kiai && self->unit.maxKiai) {
AiFindStrikeCells(1); AiPickTarget();
for(short i=0;i<D_00AF5850;++i) { SlgPixelToCell(xy,D_00AF5040[i*2],D_00AF5040[i*2+1]); unsigned short id=g_slgCellActors[xy[0]+xy[1]*22]; if(id!=65535 && !g_slgState.actors[id].field_07 && id==g_aiTarget) { SlgScrollToActor(g_slgActorIndex); g_aiStep=0xe; return; } }
}
AiFindStrikeCells(0); AiPickTarget();
for(short i=0;i<D_00AF5850;++i) { SlgPixelToCell(xy,D_00AF5040[i*2],D_00AF5040[i*2+1]); unsigned short id=g_slgCellActors[xy[0]+xy[1]*22]; if(id!=65535 && !g_slgState.actors[id].field_07 && id==g_aiTarget) { g_aiStep=2; return; } }
g_aiStep=3;
}

/* KAMUI2's step 1: once the screen is there, mode 9 at its own cell, then step 4. */
void Kamui2AiStartHeal(SlgMainState* p){
 short point[2];
 if(SlgScrollStep(&g_slgState)==1){
 SlgSnapToCell(point,(int)(short)(g_slgState.actors[g_slgActorIndex].x>>16),(int)(short)(g_slgState.actors[g_slgActorIndex].y>>16));
 g_slgState.mapX=point[0];g_slgState.mapY=point[1];g_slgModeStep=0;SlgSetMode(p,9);g_aiStep=4;
 }
}

/* KAMUI2's step 14: the unit in reach of a special attack: step 15, then 10; else step 16, then 15. */
void Kamui2AiCheckSpecialTarget() {
short xy[2];
AiFindStrikeTarget(1); AiFindAttackCells(1);
for(short i=0;i<D_00AF5850;++i) { SlgPixelToCell(xy,D_00AF5040[i*2],D_00AF5040[i*2+1]); if(g_slgCellActors[xy[0]+xy[1]*22]==g_aiTarget) { g_aiStep=15; g_aiReturnStep=10; return; } }
g_aiStep=16; g_aiReturnStep=15;
}

/* KAMUI2's step 15: shows the actor, then step 17. */
void Kamui2AiScrollForSpecial(void) {
    SlgScrollToActor(g_slgActorIndex);
    g_aiStep = 0x11;
}

/* KAMUI2's step 17: once the screen is there, the special attack (mode 2), then the step to return to. */
void Kamui2AiStartSpecial(SlgMainState* p){
 short point[2];
 if(SlgScrollStep(&g_slgState)==1){
 SlgSnapToCell(point,(int)(short)(g_slgState.actors[g_slgActorIndex].x>>16),(int)(short)(g_slgState.actors[g_slgActorIndex].y>>16));
 g_slgState.mapX=point[0];g_slgState.mapY=point[1];g_slgModeStep=0;g_slgAttackKind=1;SlgSetMode(p,2);g_aiStep=g_aiReturnStep;g_aiReturnStep=7;
 }
}

/* KAMUI2's step 16: a move towards the unit (mode 1, in reach of a special attack), then the step to return to;
   none: step 11. */
void Kamui2AiApproachForSpecial(SlgMainState* p) {
 AiFindStrikeCells(1);
 AiPickTarget();
 if(!AiFindAttackPositions(1)) { g_aiStep=0xb; g_aiReturnStep=7; return; }
 SlgSetMode(p,1);
 g_aiStep=g_aiReturnStep;
 g_aiReturnStep=7;
 g_slgModeStep=0;
}

/* KAMUI2's step 8: once the screen is there, the attack (mode 2: a special one when its kiai is full), then the step
   to return to. */
void Kamui2AiStartAttack(SlgMainState* p){
 short point[2];
 SlgActor* self=&g_slgState.actors[g_slgActorIndex];
 if(SlgScrollStep(&g_slgState)==1){
 SlgSnapToCell(point,(int)(short)(self->x>>16),(int)(short)(self->y>>16));
 g_slgState.mapX=point[0];g_slgState.mapY=point[1];g_slgModeStep=0;g_slgAttackKind=(self->unit.maxKiai==self->unit.kiai);SlgSetMode(p,2);g_aiStep=g_aiReturnStep;g_aiReturnStep=7;
 }
}

/* KAMUI2's step 11: shows the actor, the cursor on it; kiai full, step 12 (mode 10); fewer than 3 of the player's units
   3 cells or more from actor 0, step 13 (mode 8); else 13 below half its hit points, 12 from half up. */
void Kamui2AiScrollAndPickMode(){
short pos[2];SlgScrollToActor((int)g_slgActorIndex);SlgActor* self=&g_slgState.actors[g_slgActorIndex];
SlgSnapToCell(pos,(int)(short)(self->x>>16),(int)(short)(self->y>>16));
g_slgState.mapX=pos[0];g_slgState.mapY=pos[1];
if(self->unit.maxKiai==self->unit.kiai){g_aiStep=12;return;}
if((unsigned short)Kamui2AiCountFarUnits()<3){g_aiStep=13;return;}
g_aiStep=(self->unit.hp>=(self->unit.maxHp>>1))+12;
}

/* How many of the player's units are 3 cells or more (rows + columns * 2) from actor 0. */
short Kamui2AiCountFarUnits() {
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
/* KAMUI2's step 12: once the screen is there, mode 10 at its own cell, then the step to return to. */
void Kamui2AiStartDefend(SlgMainState* p){
 short point[2];
 if(SlgScrollStep(&g_slgState)==1){
 SlgSnapToCell(point,(int)(short)(g_slgState.actors[g_slgActorIndex].x>>16),(int)(short)(g_slgState.actors[g_slgActorIndex].y>>16));
 g_slgState.mapX=point[0];g_slgState.mapY=point[1];g_slgModeStep=0;SlgSetMode(p,10);g_aiStep=g_aiReturnStep;g_aiReturnStep=7;
 }
}
/* KAMUI2's step 13: once the screen is there, mode 8 (Kamui2AiMode8) at its own cell, then the step to return to. */
void Kamui2AiStartMode8(SlgMainState* p){
 short point[2];
 if(SlgScrollStep(&g_slgState)==1){
 SlgSnapToCell(point,(int)(short)(g_slgState.actors[g_slgActorIndex].x>>16),(int)(short)(g_slgState.actors[g_slgActorIndex].y>>16));
 g_slgState.mapX=point[0];g_slgState.mapY=point[1];g_slgModeStep=0;SlgSetMode(p,8);g_aiStep=g_aiReturnStep;g_aiReturnStep=7;
 }
}

/* KAMUI2's AI (once flag 120 is set; before, the common AI): the modes 1 (its move), 2 (its attack), 8, 9, 10, 81
   (waits for the destroyed), 80 (its steps) and 0 (its turn's start); the others, the common ones. */
void Kamui2Ai(SlgMainState* p){
if(!SlgGetEventFlag(0x78)){AiEndTurn(p);return;}
switch(p->mode){
case 2:{int r=AiAttack(p,&g_slgState.actors[g_slgActorIndex],&g_slgFlags);if(!r){g_slgActionsDone|=2;SlgSetActorState(&g_slgState.actors[g_slgActorIndex],r);g_aiReturnStep=7;SlgSetMode(p,81);}break;}
case 1:{int r=AiMove(p,&g_slgState.actors[g_slgActorIndex],&g_slgFlags);if(!r){g_slgActionsDone|=1;SlgSetActorState(&g_slgState.actors[g_slgActorIndex],r);g_aiReturnStep=7;SlgSetMode(p,80);}SlgScrollStep(&g_slgState);break;}
case 9:{int r=AiHeal(p,&g_slgState.actors[g_slgActorIndex],&g_slgFlags);if(!r){g_slgActionsDone|=4;SlgSetActorState(&g_slgState.actors[g_slgActorIndex],0);SlgSetMode(p,80);return;}if(r==2){func_0047F630(0);SlgSetMode(p,17);}break;}
case 10:{int r=AiDefend(p,&g_slgState.actors[g_slgActorIndex],&g_slgFlags);if(!r){g_slgActionsDone|=4;SlgSetActorState(&g_slgState.actors[g_slgActorIndex],0);SlgSetMode(p,80);return;}if(r==2){func_0047F630(0);SlgSetMode(p,17);}break;}
case 8:{int r=Kamui2AiMode8(p,&g_slgState.actors[g_slgActorIndex],(SlgModeFlags*)&g_slgFlags);if(!r){SlgCommandDone(17);g_slgActionsDone|=4;SlgSetMode(p,80);return;}if(r==2){func_0047F630(0);SlgSetMode(p,17);}break;}
case 81:if(!SlgIsAnyActorInState(15))SlgSetMode(p,80);break;
case 80:g_aiCommand = (char*)&g_kamui2AiCommand;g_kamui2AiSteps[g_aiStep](p);break;
case 0:p->mode=80;g_aiStep=0;SlgScrollToActor((int)g_slgActorIndex);break;
default:SlgRunCommonMode(p);break;
}}
/* Mode 8: the actor's action 11, until it is in state 8; 0 then. */
int Kamui2AiMode8(SlgMainState* p, SlgActor* actor, SlgModeFlags* flags) {
switch(flags->step) {
case 0: SlgSetActorState(actor,11); flags->step=1; flags->flags=(flags->flags&0xfff7)|1; break;
case 1: if(actor->state==8) { flags->flags=(flags->flags&0xfffe)|8; return 0; } break;
} return 1;
}
