/* 8 functions from 0x00519870 to 0x00519B90: helpers of the scenes' units (a table of their kinds, a move); its .bss holds the state of the shared code's SceneMessage too (D_00B2FEA4). One original object: its data is its C's. */
#include "common.h"
#include "slg.h"

/* Its data, in the order the game has it: four words nothing refers to by its address first, then the tables. */
int D_00551238[4] = {0x25E66000, 0x25E68000, 0x25E66000, 0x25E68000};
short D_00551248[8] = {
    0, 1, 2, 3, 6, 4, 5, 0,
};
short D_00551258[8] = {
    0, 1, 2, 3, 5, 6, 4, 0,
};
int D_00B2FE74[4] = {0};   /* (nothing refers to it by its address) */
int D_00B2FE84 = 0;
int D_00B2FE88 = 0;
int D_00B2FE8C = 0;
int D_00B2FE90 = 0;
int D_00B2FE94 = 0;
int D_00B2FE98[3] = {0};   /* (nothing refers to it by its address) */
int D_00B2FEA4 = 0;
int D_00B2FEA8 = 0;
int D_00B2FEAC = 0;   /* (nothing refers to it by its address) */

/* The game's variable 0x53 (SlgGetMacroVar) through D_00551248, 1 where the table has 0 (as Map15GetCharacter
   does with its own copy; which character it gives isn't sure: unclear). */
int func_00519870(void)
{
  int SlgGetMacroVar(...);

  if (D_00551248[SlgGetMacroVar(0x53) & 0xffff] == 0) {
    return 1;
  }
  return D_00551248[SlgGetMacroVar(0x53) & 0xffff];
}

/* The other way: sets the variable 0x53 to D_00551258[a]. */
int SlgSetMacroVar(int, short);

void func_005198B0(short a)
{
    SlgSetMacroVar(0x53, D_00551258[a]);
}

/* A point (x, y, 16.16) through SlgSnapToCellHeight, which takes and gives whole pixels as two shorts. */
void SlgSnapToCellHeight(int *, int, int);
void func_005198D0(int *point, int x, int y)
{
  short *p;

  SlgSnapToCellHeight(&y, (short)(x >> 16), (short)(y >> 16));
  p = (short *)&y;      /* (the result is written over y: two shorts) */
  point[0] = p[0] << 16;
  point[1] = p[1] << 16;
}

extern int D_00AF2390;
extern int D_00AF2394;

/* The events' own attack: attacker attacks target with the attack's kind (ATTACK_NORMAL ...). */
void SceneStartAttack(SlgActor* attacker, SlgActor* target, char kind)
{
    int SlgSetActorsFlag8(...);
    char index;
    D_00AF2390 = 1;
    D_00AF2394 = 1;
    attacker->unit.attackKind = kind;
    index = target->index;
    attacker->unit.field_25 = 0;
    attacker->unit.targetIndex = index;
    target->flags |= 1;
    SlgSetActorsFlag8();
}

void ScenePlayAttack(SlgActor* attacker, SlgActor* target)
{
  int SlgSetActorState(...);
  SlgSetActorState(attacker, 5);
  SlgSetActorState(target, 9);
}

/* The attack's end (SceneStartAttack's flags back). */
void SceneEndAttack(SlgActor* attacker, SlgActor* target)
{
  int func_0047AC10(...);
  D_00AF2390 = 0;
  D_00AF2394 = 0;
  func_0047AC10();
  target->flags &= ~1u;
}

int SceneMovePoint(int *p,int *end,int *v,int *acc){
int GetGameTime(...);

int now=GetGameTime();int elapsed=now>=D_00B2FE84?now-D_00B2FE84:now-D_00B2FE84;int steps=elapsed*60/1000;
switch(D_00B2FEA8){case 0:D_00B2FE90=p[0];D_00B2FE94=p[1];D_00B2FE88=v[0];D_00B2FE8C=v[1];D_00B2FE84=now;D_00B2FEA8=1;break;
case 1:
p[0]=D_00B2FE90;p[1]=D_00B2FE94;v[0]=D_00B2FE88;v[1]=D_00B2FE8C;
for(int i=0;i<steps;++i){
if(acc){v[0]+=acc[0];v[1]+=acc[1];}
if(v[0]>=0){p[0]+=v[0];if(p[0]>end[0])p[0]=end[0];}else{p[0]+=v[0];if(p[0]<end[0])p[0]=end[0];}
if(v[1]>=0){p[1]+=v[1];if(p[1]>end[1])p[1]=end[1];}else{p[1]+=v[1];if(p[1]<end[1])p[1]=end[1];}
if(p[0]==end[0]&&p[1]==end[1]){D_00B2FEA8=0;return 1;}
}break;}return 0;}

