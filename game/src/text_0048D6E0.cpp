/* 4 functions from 0x0048D6E0 to 0x0048DB20: one of the game's original objects (the battle action task,
   CSakuraSlgAct::Action; its .data from 0x546624: the actions' and attacks' tables, the default scene, then its
   strings). StartBattleAction (the debug commands' "Battle Noraml/Critical/Special/Gattai Action Task Start") puts
   an actor at the middle of the screen, facing a target, and plays one attack in a task until it ends. */
#include "common.h"
#include <windows.h>

#include "slgact.h"
#include "string.h"

/* The object's data, in the order the game has it. */
typedef void (*SlgActionFn)(int,int);
void SlgAttackAction5(int,int); void SlgAttackAction6(int,int); void SlgAttackAction7(int,int); void ActWakijiDead(int,int); void SlgUnitIdle(int,int); void SlgUnitWalk(int,int); void func_00485040(int,int); void func_004850B0(int,int); void SlgUnitWalkEnd(int,int); void SlgUnitClimb(int,int); void func_00485460(int,int); void func_004854B0(int,int); void func_00485560(int,int); void func_00485610(int,int); void func_00485670(int,int); void SlgUnitHit(int,int);
/* the battle actions' handlers, by the action (SlgRunAction) */
SlgActionFn g_slgActionHandlers[23] = {SlgUnitIdle, SlgUnitWalk, func_00485040, func_004850B0, SlgUnitWalkEnd, SlgAttackAction5, SlgAttackAction6, SlgAttackAction7, func_00485460, SlgUnitHit, SlgUnitClimb, func_004854B0, func_00485560, func_00485610, 0, ActWakijiDead, 0, 0, 0, 0, func_00485670, 0, 0};
/* the default map (StartBattleAction points g_slgState.mapData at it): its width and height 1,024 pixels, then unclear */
unsigned char g_battleDefaultMap[1300] = {0, 4, 0, 4, 0, 0, 0, 0, 103, 2, 120, 1, 6, 3, 4, 7};
void SatanAttack(SlgActor*,SlgPoint*); void HyojinAttack(SlgActor*,SlgPoint*); void HyojinAttack2(SlgActor*,SlgPoint*); void KarinAttack(SlgActor*,SlgPoint*); void AmaterasAttack(SlgActor*,SlgPoint*); void SamuraiAttack(SlgActor*,SlgPoint*); void SamuraiAttack2(SlgActor*,SlgPoint*); void SamuraiAttack3(SlgActor*,SlgPoint*); void SamuraiAttack4(SlgActor*,SlgPoint*); void SamuraiAttack5(SlgActor*,SlgPoint*); void KamuiAttack(SlgActor*,SlgPoint*); void KoumaFAttack(SlgActor*,SlgPoint*); void KoumaMAttack(SlgActor*,SlgPoint*); void WakijiFAttack(SlgActor*,SlgPoint*); void WakijiFAttack2(SlgActor*,SlgPoint*); void WakijiMAttack(SlgActor*,SlgPoint*); void GkannaAttack2(SlgActor*,SlgPoint*); void GkannaAttack(SlgActor*,SlgPoint*); void GkoranAttack(SlgActor*,SlgPoint*); void GirisuAttack(SlgActor*,SlgPoint*); void GmariaAttack(SlgActor*,SlgPoint*); void GsumireAttack(SlgActor*,SlgPoint*); void GsakuraAttack(SlgActor*,SlgPoint*); void Attack7(SlgActor*,SlgPoint*); void KannaAttack(SlgActor*,SlgPoint*); void KoranAttack(SlgActor*,SlgPoint*); void IrisAttack(SlgActor*,SlgPoint*); void MariaAttack(SlgActor*,SlgPoint*); void SumireAttack(SlgActor*,SlgPoint*); void SakuraAttack(SlgActor*,SlgPoint*); void OogamiAttack(SlgActor*,SlgPoint*); void GattaiAttack(SlgActor*,SlgPoint*);
/* the attacks' entry points, by the attack (StartBattleAction picks one table, BattleActionTask calls through it) */
SlgAttackFn g_attacks[52] = {OogamiAttack, SakuraAttack, SumireAttack, MariaAttack, IrisAttack, KoranAttack, KannaAttack, Attack7, GsakuraAttack, GsumireAttack, GmariaAttack, GirisuAttack, GkoranAttack, GkannaAttack, GkannaAttack2, WakijiMAttack, WakijiFAttack2, WakijiFAttack, KoumaMAttack, KoumaFAttack, KamuiAttack, SamuraiAttack5, SamuraiAttack4, SamuraiAttack3, SamuraiAttack2, SamuraiAttack, AmaterasAttack, AmaterasAttack, KarinAttack, HyojinAttack2, HyojinAttack, KamuiAttack, KamuiAttack, SatanAttack, GkannaAttack2, GkannaAttack2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, WakijiFAttack, KoumaMAttack, KoumaFAttack, 0};
SlgAttackFn g_gattaiAttacks[49] = {0, GattaiAttack, GattaiAttack, GattaiAttack, GattaiAttack, GattaiAttack, GattaiAttack, 0, GattaiAttack, GattaiAttack, GattaiAttack, GattaiAttack, GattaiAttack, GattaiAttack, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
/* where the actor stands (the screen's middle, 320, 240), then where the actor and the target are put (96 and 48
   pixels from those, along the actor's facing) */
int g_battleActorX = 0x1400000;
int g_battleActorY = 0xf00000;
int g_battleActorX2 = 0x1800000;
int g_battleActorY2 = 0x1300000;
int g_battleTargetX2 = 0x400000;
int g_battleTargetY2 = 0x400000;
/* the facings' directions (FACING_UP_RIGHT ...) */
int g_facingDX[4] = {1, 1, -1, -1};
int g_facingDY[4] = {-1, 1, 1, -1};
SlgPoint* g_battleTargetPtr = 0;
SlgActor* g_battleActorPtr = 0;
/* the acting unit's record (212 bytes, like g_slgState.actors's; a struct, so 8-aligned as the game has it) */
SlgActor g_battleActor = {0};
SlgAttackFn* g_battleAttacks = 0;       /* g_attacks or g_gattaiAttacks */
int D_00AFA7D8[2] = {0}; /* (nothing refers to it by its address) */
int g_battleAttack = 0;
int D_00AFA7E4 = 0; /* (nothing refers to it by its address) */
int g_battleTargetX = 0;                /* the target (never set: 0, 0) */
int g_battleTargetY = 0;
int g_battleInited = 0;


int func_00478F90(...), FreeIdleEffect(...), SlgInitActorAnime(...), SlgMakeActorAnime(...), SlgSumUnitValues(...), SlgFlowerUnitStep(...);

/* Runs an actor's action: its handler by actor->action. */
void SlgRunAction(SlgActor* actor,int b) { ((void (*)(SlgActor*,int))g_slgActionHandlers[actor->state])(actor,b); func_00478F90(b); }

/* unclear: an actor's handler (E's table at 0x545BAC): flag 0x400 resets its sprite first */
void func_0048D710(SlgActor* actor,int b) { if(actor->flags&0x400) { FreeIdleEffect(actor->character); actor->flags&=~0x400; SlgInitActorAnime(actor); SlgMakeActorAnime(actor,0); actor->anime->field_20=256; SlgSumUnitValues(&actor->unit); } SlgFlowerUnitStep(actor,b); }

/* The task: runs the attack every frame until the actor's action is no longer the attack. */
void BattleActionTask(){
int FindTask(...),DebugTrace0(...),EndTask(...);

extern SlgActor* g_slgAttacker;    /* the actor attacking */


if(g_battleActorPtr->state!=6){
int r=FindTask((int)"CSakuraSlgAct::Action");
if(r)EndTask(r);
DebugTrace0((int)"Battle Action Task End.\n\n");
return;
}
g_slgAttacker=g_battleActorPtr;
SlgAttackFn f=g_battleAttacks[g_battleAttack];
if(f)f(g_battleActorPtr,g_battleTargetPtr);
}

/* Starts an attack: param is the attack (its low 16 bits), the attack's kind (bits 16-23: ATTACK_NORMAL ...) and
   the actor's facing (bits 24-31). The first time, the default map. */
void StartBattleAction(unsigned param){
void SlgAnimeSoundCommand(),GeneralManeger();
int SlgLoadTables(...),SetAnimeCommandHook(...),FindTask(...),DebugTrace0(...),SlgUnitTypeCharacter(...),SlgRand(...),SlgFadeToBlack(...),StartTaskWithBuffer(...);
extern int D_00AEAF1C;


extern short D_00AF2360;
extern char D_00AF2362;

int v,i,code;
SlgAnime* mem;SlgAnime* obj;
int flags[2];
SlgActor* st;
if(g_battleInited==0){
*(int*)&g_slgState=(int)((char*)&g_battleDefaultMap);
D_00AEAF1C=0;
SlgLoadTables();
SetAnimeCommandHook((int)SlgAnimeSoundCommand);
g_battleInited=1;
}
if(FindTask((int)"CSakuraSlgAct::Action")!=0){
DebugTrace0((int)"Already Executing Battle Action Task. Please Wait to end.\n");
return;
}
code=param&0xffff;
flags[0]=((int)param>>24)&0xff;
flags[1]=(param>>16)&0xff;
/* attacks 0x24 and 0x25 are 0x21's, with D_00AF2360 2 and 3 */
if(code==0x21){D_00AF2360=1;code=0x21;}
else if(code==0x24){D_00AF2360=2;code=0x21;}
else if(code==0x25){D_00AF2360=3;code=0x21;}
if(flags[1]==ATTACK_GATTAI)g_battleAttacks=g_gattaiAttacks;
else g_battleAttacks=g_attacks;
if(g_battleAttacks[code]==0)return;
g_battleAttack=code;
g_battleActorPtr=&g_battleActor;
g_battleActor.step=0;
g_battleActor.state=6;
g_battleActor.x=g_battleActorX;
g_battleActor.y=g_battleActorY;
g_battleActor.unit.attackKind=flags[1];
mem=(SlgAnime*)::operator new(0x48);
g_battleActorPtr->anime=mem;
obj=g_battleActorPtr->anime;
for(i=0;i<0x12;i++)((int*)obj)[i]=0;   /* (the sprite cleared a word at a time, as the game's) */
g_battleActorPtr->anime->depth=0;
obj=g_battleActorPtr->anime;
obj->x=g_battleTargetX;
obj->y=g_battleTargetY;
g_battleActorPtr->character=SlgUnitTypeCharacter(code);
g_battleActorPtr->unitType=code;
g_battleActorPtr->facing=flags[0]&3;
if(flags[0]&2)g_battleActorPtr->anime->flip=0x10;
g_battleTargetPtr=(SlgPoint*)&g_battleTargetX;
D_00AF2362=0;
if(g_battleActorPtr->unitType==5){
v=SlgRand();
if((v&0x10)==0x10)D_00AF2362=1;
}
st=g_battleActorPtr;
g_battleActorX2=g_facingDX[st->facing]*0x600000+g_battleActorX;
g_battleActorY2=g_facingDY[st->facing]*0x300000+g_battleActorY;
g_battleTargetX2=g_facingDX[st->facing]*0x600000+g_battleTargetX;
g_battleTargetY2=g_facingDY[st->facing]*0x300000+g_battleTargetY;
/* one target: g_slgState.actors[0], a copy of the actor */
g_slgDamageCount=1;
g_slgDamageMembers[0]=0;
g_slgState.scrollX=0;
g_slgState.scrollY=0;
g_slgState.mapX=(short)(g_battleActorX2>>16);
g_slgState.mapY=(short)(g_battleActorY2>>16);
memcpy(g_slgState.actors,st,0xd4);
g_slgState.actors[0].x=g_battleActorX2;
g_slgState.actors[0].flags|=1;
g_slgState.actors[0].y=g_battleActorY2;
g_slgState.actors[0].flags|=0x2000;
mem=(SlgAnime*)::operator new(0x48);
g_slgState.actors[g_slgDamageMembers[0]].anime=mem;
obj=g_battleActorPtr->anime;
memcpy((void*)mem,(void*)obj,0x48);
*(SlgPoint*)&g_slgState.actors[g_slgDamageMembers[0]].anime->x=*(SlgPoint*)&g_battleTargetX2;
g_slgState.actors[g_slgDamageMembers[0]].side=1;
if(flags[1]==ATTACK_SPECIAL&&code!=0x21)SlgFadeToBlack(0);
StartTaskWithBuffer((int)GeneralManeger,(int)BattleActionTask,(int)"CSakuraSlgAct::Action");
}
