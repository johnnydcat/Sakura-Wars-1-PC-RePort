/* 20 functions from 0x004C5F80 to 0x004C6D80: a task of the simulation (ShidenAi runs it; g_shidenAiSteps is its
   steps). One original object: its data is its C's.

   Shiden's AI (SHIDEN, unit 30; once flag 160 is set, before it the common AI): as KAMUI2's (text_004C4D70): mode 9
   (unclear) when its hit points are low, a special attack when its kiai is full, else a normal one at the nearest of
   the player's units, moving to it first if it must; after an attack it moves away if it was hurt meanwhile
   (g_shidenAttackHp: its hit points when it attacked); with none in reach, mode 10 or 8 (its action 11). */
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
void AiFindMoveCells();
void AiPickTarget();          /* the actor its command names (g_aiTarget) */
void AiFindStrikeTarget(int);       /* the cells it can move to, and the actor its command names */
short AiFindAttackPositions(int);      /* a move towards the actor found: 0 none */
short AiPickMoveCell();         /* a cell to move to (its index in D_00AF5040): 0 none */
short AiPickCellNearPlayers();         /* a cell to move away to: 0 none */

void ShidenAiPickAction();
void ShidenAiStartHeal(SlgMainState* p);
void ShidenAiCheckTarget();
void ShidenAiCheckSpecialTarget();
void func_004C6300();
void ShidenAiTrySpecial();
void ShidenAiMoveIfHurt(SlgMainState* p);
short ShidenAiFindMoveAway();
void ShidenAiScrollForAttack();
void ShidenAiEnd(SlgMainState* p);
void ShidenAiStartAttack(SlgMainState* p);
void ShidenAiApproachTarget(SlgMainState* p);
void ShidenAiScrollForSpecial();
void ShidenAiStartSpecial(SlgMainState* p);
void ShidenAiApproachForSpecial(SlgMainState* p);
void ShidenAiMoveElseStay(SlgMainState* p);
void ShidenAiScrollAndPickMode();
short ShidenAiCountFarUnits();
void ShidenAiStartDefend(SlgMainState* p);
void ShidenAiStartMode8(SlgMainState* p);
void ShidenAi(SlgMainState* p);
int ShidenAiMode8(SlgMainState* p, SlgActor* actor, SlgModeFlags* flags);

/* Its command (aim at the nearest player unit) and its steps, by g_aiStep. */
AiCommand g_shidenAiCommand = {2, 0, 'i', -1, {-1, -1, -1, -1}};
AiStep g_shidenAiSteps[18] = {
    (AiStep)ShidenAiPickAction,
    ShidenAiStartHeal,
    (AiStep)ShidenAiCheckTarget,
    (AiStep)func_004C6300,
    (AiStep)ShidenAiTrySpecial,
    ShidenAiMoveIfHurt,
    (AiStep)ShidenAiScrollForAttack,
    ShidenAiEnd,
    ShidenAiStartAttack,
    ShidenAiApproachTarget,
    ShidenAiMoveElseStay,
    (AiStep)ShidenAiScrollAndPickMode,
    ShidenAiStartDefend,
    ShidenAiStartMode8,
    (AiStep)ShidenAiCheckSpecialTarget,
    (AiStep)ShidenAiScrollForSpecial,
    ShidenAiApproachForSpecial,
    ShidenAiStartSpecial,
};

short g_shidenAttackHp = 0;      /* its hit points when it last attacked */
int D_00B00868[14] = {0};   /* (nothing refers to it by its address) */


/* Step 0: hit points below a quarter (and heals left), mode 9 (step 1); kiai full and one of the
   player's units in reach after a move, step 14; one in reach of a move: step 2; else step 3. */
void ShidenAiPickAction() {
short xy[2]; SlgActor* self=&g_slgState.actors[g_slgActorIndex];
if(self->unit.hp<(short)(self->unit.maxHp>>2) && self->unit.heals) { g_aiStep=1; g_aiAlly=g_slgActorIndex; return; }
if(self->unit.maxKiai==self->unit.kiai && self->unit.maxKiai) {
AiFindStrikeCells(1);
for(short i=0;i<D_00AF5850;++i) { SlgPixelToCell(xy,D_00AF5040[i*2],D_00AF5040[i*2+1]); unsigned short id=g_slgCellActors[xy[0]+xy[1]*22]; if(id!=65535 && !g_slgState.actors[id].field_07) { SlgScrollToActor(g_slgActorIndex); g_aiStep=14; return; } }
}
AiFindStrikeCells(0);
for(short i=0;i<D_00AF5850;++i) { SlgPixelToCell(xy,D_00AF5040[i*2],D_00AF5040[i*2+1]); unsigned short id=g_slgCellActors[xy[0]+xy[1]*22]; if(id!=65535 && !g_slgState.actors[id].field_07) { g_aiStep=2; return; } }
g_aiStep=3;
}

/* Step 1: once the screen is there, mode 9 at its own cell, then step 4. */
void ShidenAiStartHeal(SlgMainState* p){
 short point[2];
 if(SlgScrollStep(&g_slgState)==1){
 SlgSnapToCell(point,(int)(short)(g_slgState.actors[g_slgActorIndex].x>>16),(int)(short)(g_slgState.actors[g_slgActorIndex].y>>16));
 g_slgState.mapX=point[0];g_slgState.mapY=point[1];g_slgModeStep=0;SlgSetMode(p,9);g_aiStep=4;
 }
}

/* Step 2: the unit its command names: if it can attack it from here, step 6, then 5; else step 9, then 6. */
void ShidenAiCheckTarget() {
short xy[2];
AiFindStrikeTarget(0); AiFindAttackCells(0);
for(short i=0;i<D_00AF5850;++i) { SlgPixelToCell(xy,D_00AF5040[i*2],D_00AF5040[i*2+1]); if(g_slgCellActors[xy[0]+xy[1]*22]==g_aiTarget) { g_aiStep=6; g_aiReturnStep=5; return; } }
g_aiStep=9; g_aiReturnStep=6;
}

/* Step 14: the unit in reach of a special attack: step 15, then 5; else step 16, then 15. */
void ShidenAiCheckSpecialTarget() {
short xy[2];
AiFindStrikeTarget(1); AiFindAttackCells(1);
for(short i=0;i<D_00AF5850;++i) { SlgPixelToCell(xy,D_00AF5040[i*2],D_00AF5040[i*2+1]); if(g_slgCellActors[xy[0]+xy[1]*22]==g_aiTarget) { g_aiStep=15; g_aiReturnStep=5; return; } }
g_aiStep=16; g_aiReturnStep=15;
}

/* Step 3: step 5, then 11. */
void func_004C6300() { g_aiStep=5; g_aiReturnStep=11; }

/* Step 4: with its kiai full, the unit in reach of a special attack (step 15); else step 5; then the end. */
void ShidenAiTrySpecial() {
SlgActor* self=&g_slgState.actors[g_slgActorIndex];
if(self->unit.maxKiai==self->unit.kiai && self->unit.maxKiai) {
AiFindAttackCells(1); AiPickTarget();
if(g_aiTarget!=0xffff) { g_aiStep=15; g_aiReturnStep=7; return; }
}
AiFindAttackCells(0); AiPickTarget();
g_aiStep=5; g_aiReturnStep=7;
}

/* Step 5: hurt since it attacked, a move away (mode 1, ShidenAiFindMoveAway's cell); then the step to return to. */
void ShidenAiMoveIfHurt(SlgMainState* p){
 if(g_shidenAttackHp>g_slgState.actors[g_slgActorIndex].unit.hp){
  short i=ShidenAiFindMoveAway();
  if(i==0){ g_aiStep=g_aiReturnStep; g_aiReturnStep=7; return; }
  g_aiMoveX=D_00AF5040[i*2]; g_aiMoveY=D_00AF5040[i*2+1];
  SlgSetMode(p,1);
  g_aiStep=g_aiReturnStep; g_aiReturnStep=7; g_slgModeStep=0;
  return;
 }
 g_aiStep=g_aiReturnStep; g_aiReturnStep=7;
}

/* A cell to move away to (its index in D_00AF5040): 0 none. */
short ShidenAiFindMoveAway() { AiFindMoveCells(); return AiPickCellNearPlayers(); }

/* Step 6: shows the actor (its hit points kept), then step 8. */
void ShidenAiScrollForAttack() {
SlgScrollToActor((int)g_slgActorIndex);
g_aiStep=8;
g_shidenAttackHp=g_slgState.actors[g_slgActorIndex].unit.hp;
}
/* Step 7: the end (the common AI). */
void ShidenAiEnd(SlgMainState* p) { AiEndTurn(p); }

/* Step 8: once the screen is there, a normal attack (mode 2), then the step to return to. */
void ShidenAiStartAttack(SlgMainState* p){
 short point[2];
 if(SlgScrollStep(&g_slgState)==1){
 SlgActor* self=&g_slgState.actors[g_slgActorIndex];
 SlgSnapToCell(point,(int)(short)(self->x>>16),(int)(short)(self->y>>16));
 g_slgState.mapX=point[0];g_slgState.mapY=point[1];g_slgModeStep=0;self->unit.attackKind=ATTACK_NORMAL;g_slgAttackKind=0;SlgSetMode(p,2);g_aiStep=g_aiReturnStep;g_aiReturnStep=7;
 }
}

/* Step 9: a move towards the unit (mode 1), then the step to return to; none: the end. */
void ShidenAiApproachTarget(SlgMainState* p){
 if(AiFindAttackPositions(0)==0){ g_aiStep=7; g_aiReturnStep=7; return; }
 SlgSetMode(p,1);
 g_aiStep=g_aiReturnStep; g_aiReturnStep=7; g_slgModeStep=0;
}

/* Step 15: shows the actor (its hit points kept), then step 17. */
void ShidenAiScrollForSpecial() {
SlgScrollToActor((int)g_slgActorIndex);
g_aiStep=0x11;
g_shidenAttackHp=g_slgState.actors[g_slgActorIndex].unit.hp;
}

/* Step 17: once the screen is there, the special attack (mode 2), then the step to return to. */
void ShidenAiStartSpecial(SlgMainState* p){
 short point[2];
 if(SlgScrollStep(&g_slgState)==1){
 SlgActor* self=&g_slgState.actors[g_slgActorIndex];
 SlgSnapToCell(point,(int)(short)(self->x>>16),(int)(short)(self->y>>16));
 g_slgState.mapX=point[0];g_slgState.mapY=point[1];g_slgModeStep=0;self->unit.attackKind=ATTACK_SPECIAL;g_slgAttackKind=1;SlgSetMode(p,2);g_aiStep=g_aiReturnStep;g_aiReturnStep=7;
 }
}

/* Step 16: a move towards the unit (mode 1, in reach of a special attack), then the step to return to; none: the
   end. */
void ShidenAiApproachForSpecial(SlgMainState* p){
 if(AiFindAttackPositions(1)==0){ g_aiStep=7; g_aiReturnStep=7; return; }
 SlgSetMode(p,1);
 g_aiStep=g_aiReturnStep; g_aiReturnStep=7; g_slgModeStep=0;
}

/* Step 10: a move (mode 1) to AiPickMoveCell's cell, then the step to return to; none: step 11. */
void ShidenAiMoveElseStay(SlgMainState* p){
 short i=AiPickMoveCell();
 if(i==0){ g_aiStep=11; g_aiReturnStep=7; return; }
 g_aiMoveX=D_00AF5040[i*2]; g_aiMoveY=D_00AF5040[i*2+1];
 SlgSetMode(p,1);
 g_aiStep=g_aiReturnStep; g_aiReturnStep=7; g_slgModeStep=0;
}

/* Step 11: shows the actor, the cursor on it; kiai full, step 12 (mode 10); fewer than 3 of the player's units
   3 cells or more from actor 0, step 13 (mode 8); else 13 below half its hit points, 12 from half up. */
void ShidenAiScrollAndPickMode(){
short pos[2];SlgScrollToActor((int)g_slgActorIndex);SlgActor* self=&g_slgState.actors[g_slgActorIndex];
SlgSnapToCell(pos,(int)(short)(self->x>>16),(int)(short)(self->y>>16));
g_slgState.mapX=pos[0];g_slgState.mapY=pos[1];
if(self->unit.maxKiai==self->unit.kiai){g_aiStep=12;return;}
if((unsigned short)ShidenAiCountFarUnits()<3){g_aiStep=13;return;}
g_aiStep=(self->unit.hp>=(self->unit.maxHp>>1))+12;
}

/* How many of the player's units are 3 cells or more (rows + columns * 2) from actor 0. */
short ShidenAiCountFarUnits() {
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
/* Step 12: once the screen is there, mode 10 at its own cell, then the step to return to. */
void ShidenAiStartDefend(SlgMainState* p){
 short pos[2];
 if(SlgScrollStep(&g_slgState)==1){
 SlgSnapToCell(pos,(int)(short)(g_slgState.actors[g_slgActorIndex].x>>16),(int)(short)(g_slgState.actors[g_slgActorIndex].y>>16));
 g_slgState.mapX=pos[0];g_slgState.mapY=pos[1];g_slgModeStep=0;SlgSetMode(p,10);g_aiStep=g_aiReturnStep;g_aiReturnStep=7;
 }
}

/* Step 13: once the screen is there, mode 8 (ShidenAiMode8) at its own cell, then the step to return to. */
void ShidenAiStartMode8(SlgMainState* p){
 short point[2];
 if(SlgScrollStep(&g_slgState)==1){
 SlgSnapToCell(point,(int)(short)(g_slgState.actors[g_slgActorIndex].x>>16),(int)(short)(g_slgState.actors[g_slgActorIndex].y>>16));
 g_slgState.mapX=point[0];g_slgState.mapY=point[1];g_slgModeStep=0;SlgSetMode(p,8);g_aiStep=g_aiReturnStep;g_aiReturnStep=7;
 }
}

/* Shiden's AI (once flag 160 is set; before, the common AI): the modes 1 (its move), 2 (its attack), 8, 9, 10, 81
   (waits for the destroyed), 80 (its steps) and 0 (its turn's start); the others, the common ones. */
void ShidenAi(SlgMainState* p){
if(!SlgGetEventFlag(0xa0)){AiEndTurn(p);return;}
switch(p->mode){
case 2:{int r=AiAttack(p,&g_slgState.actors[g_slgActorIndex],&g_slgFlags);if(!r){g_slgActionsDone|=2;SlgSetActorState(&g_slgState.actors[g_slgActorIndex],r);g_aiReturnStep=7;SlgSetMode(p,81);}break;}
case 1:{int r=AiMove(p,&g_slgState.actors[g_slgActorIndex],&g_slgFlags);if(!r){g_slgActionsDone|=1;SlgSetActorState(&g_slgState.actors[g_slgActorIndex],r);g_aiReturnStep=7;SlgSetMode(p,80);}SlgScrollStep(&g_slgState);break;}
case 9:{int r=AiHeal(p,&g_slgState.actors[g_slgActorIndex],&g_slgFlags);if(!r){g_slgActionsDone|=4;SlgSetActorState(&g_slgState.actors[g_slgActorIndex],0);SlgSetMode(p,80);return;}if(r==2){func_0047F630(0);SlgSetMode(p,17);}break;}
case 10:{int r=AiDefend(p,&g_slgState.actors[g_slgActorIndex],&g_slgFlags);if(!r){g_slgActionsDone|=4;SlgSetActorState(&g_slgState.actors[g_slgActorIndex],0);SlgSetMode(p,80);return;}if(r==2){func_0047F630(0);SlgSetMode(p,17);}break;}
case 8:{int r=ShidenAiMode8(p,&g_slgState.actors[g_slgActorIndex],(SlgModeFlags*)&g_slgFlags);if(!r){SlgCommandDone(17);g_slgActionsDone|=4;SlgSetMode(p,80);return;}if(r==2){func_0047F630(0);SlgSetMode(p,17);}break;}
case 81:if(!SlgIsAnyActorInState(15))SlgSetMode(p,80);break;
case 80:g_aiCommand = (char*)&g_shidenAiCommand;g_shidenAiSteps[g_aiStep](p);break;
case 0:p->mode=80;g_aiStep=0;SlgScrollToActor((int)g_slgActorIndex);break;
default:SlgRunCommonMode(p);break;
}}

/* Mode 8: the actor's action 11, until it is in state 8; 0 then. */
int ShidenAiMode8(SlgMainState* p, SlgActor* actor, SlgModeFlags* flags) {
switch(flags->step) {
case 0: SlgSetActorState(actor,11); flags->step=1; flags->flags=(flags->flags&0xfff7)|1; break;
case 1: if(actor->state==8) { flags->flags=(flags->flags&0xfffe)|8; return 0; } break;
} return 1;
}
