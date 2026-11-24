/* 16 functions from 0x004C7A90 to 0x004C88F0: a task of the simulation (KarinAi runs it; g_karinAiSteps is its
   steps). One original object: its data is its C's.

   Karin's AI (KARIN, unit 28; once flag 101 is set, before it the common AI): mode 9 (unclear) when its hit points are
   low, then an attack if it can; with its kiai full, a special attack at the unit its command names (the nearest of
   the player's; once flag 902 is set, g_karinAiCommand2's), else a normal one, moving to it first if it must; with none in
   reach, mode 10 or 8 (its action 11). */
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

void KarinAiPickAction();
void func_004C7C60(void);
void KarinAiCheckSpecialTarget();
void KarinAiCheckTarget();
void KarinAiScrollAndPickMode();
void KarinAiStartHeal(SlgMainState* p);
void KarinAiStartSpecial(SlgMainState* p);
void KarinAiStartAttack(SlgMainState* p);
void KarinAiEnd(SlgMainState* p);
void KarinAiApproachTarget(SlgMainState* p);
void KarinAiStartDefend(SlgMainState* p);
void KarinAiStartMode8(SlgMainState* p);

/* Its commands (aim at the nearest player unit; once flag 902 is set, kind 0 at actor 0) and its steps, by
   g_aiStep. */
AiCommand g_karinAiCommand = {2, 0, 'i', -1, {-1, -1, -1, -1}};
AiCommand g_karinAiCommand2 = {0, 0, 0, -1, {-1, -1, -1, -1}};
AiStep g_karinAiSteps[12] = {
    (AiStep)KarinAiPickAction,
    (AiStep)func_004C7C60,
    (AiStep)KarinAiCheckSpecialTarget,
    (AiStep)KarinAiCheckTarget,
    (AiStep)KarinAiScrollAndPickMode,
    KarinAiStartHeal,
    KarinAiStartSpecial,
    KarinAiStartAttack,
    KarinAiEnd,
    KarinAiApproachTarget,
    KarinAiStartDefend,
    KarinAiStartMode8,
};

extern unsigned short g_slgCellActors[];    /* the actor on each cell (22 a row), 0xFFFF none */
extern char g_slgModeStep;
extern char g_slgActionsDone;                     /* what the acting actor did this turn: 1 moved, 2 attacked, 4 ... */
extern unsigned short g_aiTarget;           /* the actor the AI found (text_004BF210's), 0xFFFF none */
extern char g_slgAttackKind;                     /* the attack is a special one */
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
void AiFindAttackCells(short);     /* the cells it can attack (this file passes a short) */
void AiPickTarget();          /* the actor its command names (g_aiTarget) */
void AiFindStrikeTarget(int);       /* the cells it can move to, and the actor its command names */
short AiFindAttackPositions(int);      /* a move towards the actor found: 0 none */

/* Step 0: hit points below a quarter (and heals left), step 1 (mode 9); kiai full and the unit its
   command names in reach of a special attack, step 2; that unit in reach of a move: step 3; else step 4. */
void KarinAiPickAction(){
short a[2];SlgActor* self=&g_slgState.actors[g_slgActorIndex];
if(self->unit.hp<(self->unit.maxHp>>2)&&self->unit.heals){g_aiStep=1;g_aiAlly=g_slgActorIndex;return;}
if(self->unit.maxKiai==self->unit.kiai&&self->unit.maxKiai){
AiFindAttackCells(1);AiPickTarget();
for(short i=0;i<D_00AF5850;++i){SlgPixelToCell(a,(int)D_00AF5040[i*2],(int)D_00AF5040[i*2+1]);unsigned short n=g_slgCellActors[a[0]+a[1]*22];if(n!=65535&&!g_slgState.actors[n].field_07&&n==g_aiTarget){SlgScrollToActor((int)g_slgActorIndex);g_aiStep=2;return;}}}
AiFindStrikeCells(0);AiPickTarget();
/* (step 4 is set inside the loop, as the game has it: only a cell after a miss can still choose step 3) */
for(short i=0;i<D_00AF5850;++i){SlgPixelToCell(a,(int)D_00AF5040[i*2],(int)D_00AF5040[i*2+1]);unsigned short n=g_slgCellActors[a[0]+a[1]*22];if(n!=65535&&!g_slgState.actors[n].field_07&&n==g_aiTarget){SlgScrollToActor(g_slgActorIndex);g_aiStep=3;return;}g_aiStep=4;}
}

/* Step 1: step 5. */
void func_004C7C60(void) { g_aiStep = 5; }

/* Step 2: the unit in reach of a special attack: step 6, then the end; else the end. */
void KarinAiCheckSpecialTarget() {
 short a[2];
 AiFindAttackCells(1);
 AiPickTarget();
 for(short i=0;i<D_00AF5850;++i) {
  SlgPixelToCell(a,D_00AF5040[i*2],D_00AF5040[i*2+1]);
  unsigned short id=g_slgCellActors[a[0]+a[1]*22];
  if(id!=0xffff && !g_slgState.actors[id].field_07 && id==g_aiTarget) { g_aiStep=6; g_aiReturnStep=8; return; }
 }
 g_aiStep=8;
}

/* Step 3: the unit its command names in reach of an attack: step 7, then the end; else step 9 (a move), then 7. */
void KarinAiCheckTarget() {
 short a[2];
 AiFindStrikeTarget(0);
 AiFindAttackCells(0);
 for(short i=0;i<D_00AF5850;++i) {
  SlgPixelToCell(a,D_00AF5040[i*2],D_00AF5040[i*2+1]);
  unsigned short id=g_slgCellActors[a[0]+a[1]*22];
  if(id!=0xffff && !g_slgState.actors[id].field_07 && id==g_aiTarget) { g_aiStep=7; g_aiReturnStep=8; return; }
 }
 g_aiStep=9; g_aiReturnStep=7;
}

short KarinAiCountFarUnits();
/* Step 4: shows the actor, the cursor on it; kiai full, step 10 (mode 10); fewer than 3 of the player's units 3 cells
   or more from actor 0, or from half its hit points up, step 11 (mode 8); else 10; then the end. */
void KarinAiScrollAndPickMode(){
short pos[2];SlgScrollToActor((int)g_slgActorIndex);SlgActor* self=&g_slgState.actors[g_slgActorIndex];
SlgSnapToCell(pos,(int)(short)(self->x>>16),(int)(short)(self->y>>16));
g_slgState.mapX=pos[0];g_slgState.mapY=pos[1];
if(self->unit.maxKiai==self->unit.kiai){g_aiStep=10;g_aiReturnStep=8;return;}
if((unsigned short)KarinAiCountFarUnits()<3 || self->unit.hp>=(self->unit.maxHp>>1)) g_aiStep=11; else g_aiStep=10;
g_aiReturnStep=8;
}

/* How many of the player's units are 3 cells or more (rows + columns * 2) from actor 0. */
short KarinAiCountFarUnits() {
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

/* Step 5: once the screen is there, mode 9 at its own cell; then, as steps 2 and 3, a special attack (step 6) or a
   normal one (step 7) at the unit if it can reach it, else the end. */
void KarinAiStartHeal(SlgMainState* p) {
 short buf[2];
 SlgActor* self=&g_slgState.actors[g_slgActorIndex];
 if(SlgScrollStep(&g_slgState)!=1) return;
 SlgSnapToCell(buf,(int)(short)(g_slgState.actors[g_slgActorIndex].x>>16),(int)(short)(g_slgState.actors[g_slgActorIndex].y>>16));
 g_slgState.mapX=buf[0]; g_slgState.mapY=buf[1]; g_slgModeStep=0;
 SlgSetMode(p,9);
 if(self->unit.maxKiai==self->unit.kiai && self->unit.maxKiai) {
  AiFindAttackCells(1); AiPickTarget();
  for(short j=0;j<D_00AF5850;j++) {
   SlgPixelToCell(buf,D_00AF5040[j*2],D_00AF5040[j*2+1]);
   unsigned short id=g_slgCellActors[buf[0]+buf[1]*22];
   if(id!=0xffff && !g_slgState.actors[id].field_07 && id==g_aiTarget) { g_aiStep=6; g_aiReturnStep=8; return; }
  }
 }
 AiFindAttackCells(0); AiPickTarget();
 for(short j=0;j<D_00AF5850;j++) {
  SlgPixelToCell(buf,D_00AF5040[j*2],D_00AF5040[j*2+1]);
  unsigned short id=g_slgCellActors[buf[0]+buf[1]*22];
  if(id!=0xffff && !g_slgState.actors[id].field_07 && id==g_aiTarget) { g_aiStep=7; g_aiReturnStep=8; return; }
 }
 g_aiStep=8;
}

int KarinAiTargetInReach(int range);
/* Step 6: the unit still in reach of a special attack: once the screen is there, the special attack (mode 2), then the
   step to return to; else step 10. */
void KarinAiStartSpecial(SlgMainState* p) {
short pos[2];
if(!KarinAiTargetInReach(1)){g_aiStep=10;g_aiReturnStep=8;return;}
if(SlgScrollStep(&g_slgState)==1) {
SlgSnapToCell(pos,(int)(short)(g_slgState.actors[g_slgActorIndex].x>>16),(int)(short)(g_slgState.actors[g_slgActorIndex].y>>16));
g_slgState.mapX=pos[0];g_slgState.mapY=pos[1];g_slgModeStep=0;g_slgAttackKind=1;
SlgSetMode(p,2);g_aiStep=g_aiReturnStep;g_aiReturnStep=8;
}
}

/* Whether the unit found (g_aiTarget), one of the player's, is on a cell it can attack (range 1: a special attack's). */
int KarinAiTargetInReach(int range) {
 AiFindAttackCells((signed char)range);
 short* cell=(short*)&range;     /* (the game reuses the parameter's slot) */
 short i=0;
 for(;i<D_00AF5850;++i) {
  SlgPixelToCell(cell,D_00AF5040[i*2],D_00AF5040[i*2+1]);
  unsigned short id=g_slgCellActors[cell[0]+cell[1]*22];
  if(id==g_aiTarget && !g_slgState.actors[id].field_07) return 1;
 }
 return 0;
}

/* Step 7: the unit still in reach of an attack: once the screen is there, a normal attack (mode 2), then the step to
   return to; else step 10. */
void KarinAiStartAttack(SlgMainState* p){
short xy[2];
if(!KarinAiTargetInReach(0)){g_aiStep=10;g_aiReturnStep=8;return;}
if(SlgScrollStep(&g_slgState)==1){
SlgSnapToCell(xy,(int)(short)(g_slgState.actors[g_slgActorIndex].x>>16),(int)(short)(g_slgState.actors[g_slgActorIndex].y>>16));
g_slgState.mapX=xy[0];g_slgState.mapY=xy[1];g_slgModeStep=0;g_slgAttackKind=0;
SlgSetMode(p,2);g_aiStep=g_aiReturnStep;g_aiReturnStep=8;
}}

/* Step 8: the end (the common AI). */
void KarinAiEnd(SlgMainState* p) { AiEndTurn(p); }

/* Step 9: a move towards the unit its command names (mode 1), then the step to return to. */
void KarinAiApproachTarget(SlgMainState* p) {
 AiFindStrikeCells(0);
 AiPickTarget();
 if(!AiFindAttackPositions(0)) { g_aiStep=g_aiReturnStep; g_aiReturnStep=8; return; }
 SlgSetMode(p,1);
 g_aiStep=g_aiReturnStep;
 g_aiReturnStep=8;
 g_slgModeStep=0;
}

/* Step 10: once the screen is there, mode 10 at its own cell, then the step to return to. */
void KarinAiStartDefend(SlgMainState* p){
 short point[2];
 if(SlgScrollStep(&g_slgState)==1){
 SlgSnapToCell(point,(int)(short)(g_slgState.actors[g_slgActorIndex].x>>16),(int)(short)(g_slgState.actors[g_slgActorIndex].y>>16));
 g_slgState.mapX=point[0];g_slgState.mapY=point[1];g_slgModeStep=0;SlgSetMode(p,10);g_aiStep=g_aiReturnStep;g_aiReturnStep=8;
 }
}

/* Step 11: once the screen is there, mode 8 (KarinAiMode8) at its own cell, then the step to return to. */
void KarinAiStartMode8(SlgMainState* p){
 short point[2];
 if(SlgScrollStep(&g_slgState)==1){
 SlgSnapToCell(point,(int)(short)(g_slgState.actors[g_slgActorIndex].x>>16),(int)(short)(g_slgState.actors[g_slgActorIndex].y>>16));
 g_slgState.mapX=point[0];g_slgState.mapY=point[1];g_slgModeStep=0;SlgSetMode(p,8);g_aiStep=g_aiReturnStep;g_aiReturnStep=8;
 }
}

int KarinAiMode8(SlgMainState* p, SlgActor* actor, SlgModeFlags* flags);
/* Karin's AI (once flag 101 is set; before, the common AI): the modes 1 (its move), 2 (its attack), 8, 9, 10, 81
   (waits for the destroyed), 80 (its steps) and 0 (its turn's start); the others, the common ones. */
void KarinAi(SlgMainState* p){
if(!SlgGetEventFlag(0x65)){AiEndTurn(p);return;}
switch(p->mode){
case 2:{int r=AiAttack(p,&g_slgState.actors[g_slgActorIndex],&g_slgFlags);if(!r){g_slgActionsDone|=2;SlgSetActorState(&g_slgState.actors[g_slgActorIndex],r);SlgSetMode(p,81);g_aiReturnStep=8;}break;}
case 1:{int r=AiMove(p,&g_slgState.actors[g_slgActorIndex],&g_slgFlags);if(!r){g_slgActionsDone|=1;SlgSetActorState(&g_slgState.actors[g_slgActorIndex],r);SlgSetMode(p,80);g_aiReturnStep=8;}SlgScrollStep(&g_slgState);break;}
case 9:{int r=AiHeal(p,&g_slgState.actors[g_slgActorIndex],&g_slgFlags);if(!r){g_slgActionsDone|=4;SlgSetActorState(&g_slgState.actors[g_slgActorIndex],0);SlgSetMode(p,80);return;}if(r==2){func_0047F630(0);SlgSetMode(p,17);}break;}
case 10:{int r=AiDefend(p,&g_slgState.actors[g_slgActorIndex],&g_slgFlags);if(!r){g_slgActionsDone|=4;SlgSetActorState(&g_slgState.actors[g_slgActorIndex],0);SlgSetMode(p,80);return;}if(r==2){func_0047F630(0);SlgSetMode(p,17);}break;}
case 8:{int r=KarinAiMode8(p,&g_slgState.actors[g_slgActorIndex],(SlgModeFlags*)&g_slgFlags);if(!r){SlgCommandDone(17);g_slgActionsDone|=4;SlgSetMode(p,80);return;}if(r==2){func_0047F630(0);SlgSetMode(p,17);}break;}
case 81:if(!SlgIsAnyActorInState(15))SlgSetMode(p,80);break;
case 80:g_aiCommand=(char*)&g_karinAiCommand;if(SlgGetEventFlag(0x386))g_aiCommand=(char*)&g_karinAiCommand2;g_karinAiSteps[g_aiStep](p);break;
case 0:p->mode=80;g_aiStep=0;SlgScrollToActor((int)g_slgActorIndex);break;
default:SlgRunCommonMode(p);break;
}}
/* Mode 8: the actor's action 11, until it is in state 8; 0 then. */
int KarinAiMode8(SlgMainState* p, SlgActor* actor, SlgModeFlags* flags) {
switch(flags->step) {
case 0: SlgSetActorState(actor,11); flags->step=1; flags->flags=(flags->flags&0xfff7)|1; break;
case 1: if(actor->state==8) { flags->flags=(flags->flags&0xfffe)|8; return 0; } break;
} return 1;
}
