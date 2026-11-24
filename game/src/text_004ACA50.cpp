/* 23 functions from 0x004ACA50 to 0x004AEC90: one of the game's original objects (Iris's attacks, entry point
   IrisAttack; its .data from 0x548130: the attack table, offset, animation and motion tables, then its strings).
   The normal and critical attacks: Iris's parts, an arc of seven pieces drawn one by one over the target, and
   shells ("IRIS::LShell") flying out from her in a ring, homing on the targets and bursting on them. The special:
   the screen scrolls and a picture fades in, six big bears ("IRIS::BigBear") drop one after another, grow and fall
   with stars flying off them ("IRIS::star"), then four bears ("IRIS::Bear") round each target in turn. */
#include "common.h"
#include <windows.h>
#include "slgact.h"
#include <string.h>
extern signed char g_slgDamageMembers[];

/* A box on the map (SlgHitBoxesOverlap tells whether two meet): its middle (16.16) and half its size. */
struct IrisBox {
    SlgPoint pos;               /* +0x00 */
    short w, h;                 /* +0x08 pixels */
};

/* A scale following a table of (x, y, frames) steps, x and y divided by the two numbers given (SlgStartPath starts
   it, SlgMovePath moves it on a frame and says 0 when the table is over). */
struct IrisScaleMotion {
    short* next;                /* +0x00 the table's step under way */
    int scaleX, scaleY;         /* +0x04 16.16 */
    int dx, dy;                 /* +0x0C a frame */
    short xDiv, yDiv;           /* +0x14 */
    short x, y;                 /* +0x18 the step's values */
    short frames;               /* +0x1C left in the step */
    short index;                /* +0x1E the step's number */
};

/* The data of a shell's task (0x4C bytes; every task's data from SlgStartAnimeDataTask starts with its sprite). */
struct IrisShellData {
    SlgAnime* sprite;          /* +0x00 */
    IrisBox target;             /* +0x04 where it flies (64 pixels above the target's position) */
    IrisBox self;               /* +0x10 where it is */
    int vx, vy;                 /* +0x1C a frame, 16.16 */
    int scaleX, scaleY;         /* +0x24 */
    short angle;                /* +0x2C the way it flies (0-511) */
    short turn;                 /* +0x2E the way it turns (1, -1; 0: not chosen yet) */
    short targetActor;          /* +0x30 the target's actor */
    short duration;             /* +0x32 frames of the flight under way */
    short turns;                /* +0x34 the turns so far (60 at most) */
    short pad_36;               /* +0x36 */
    int mover;                  /* +0x38 the handle moving the sprite by vx, vy (StartMotion's) */
    SlgPoint start;             /* +0x3C where the flight under way started */
    int pad_44[2];              /* +0x44 */
};
LAYOUT_CHECK(IrisShellData, sizeof(IrisShellData) == 0x4C && OFFSET_IS(IrisShellData, targetActor, 0x30) &&
             OFFSET_IS(IrisShellData, start, 0x3C));

/* The data of a big bear's task (0x44 bytes). */
struct IrisBigBearData {
    SlgAnime* sprite;          /* +0x00 */
    IrisScaleMotion motion;     /* +0x04 its growing */
    int vx, vy;                 /* +0x24 */
    SlgPoint start;             /* +0x2C */
    int pad_34[2];              /* +0x34 */
    int time;                   /* +0x3C when the step under way started (ms) */
    int groundY;                /* +0x40 where its fall ends */
};
LAYOUT_CHECK(IrisBigBearData, sizeof(IrisBigBearData) == 0x44 && OFFSET_IS(IrisBigBearData, vx, 0x24) &&
             OFFSET_IS(IrisBigBearData, groundY, 0x40));

/* The data of a star's task (0x1C bytes). */
struct IrisStarData {
    SlgAnime* sprite;          /* +0x00 */
    int vx, vy;                 /* +0x04 */
    SlgPoint start;             /* +0x0C */
    short duration;             /* +0x14 frames */
    short angle;                /* +0x16 */
    int time;                   /* +0x18 when it started (ms) */
};
LAYOUT_CHECK(IrisStarData, sizeof(IrisStarData) == 0x1C && OFFSET_IS(IrisStarData, time, 0x18));

/* The data of a bear's task (0x44 bytes). */
struct IrisBearData {
    SlgAnime* sprite;          /* +0x00 */
    IrisScaleMotion motion;     /* +0x04 */
    int pad_24[6];              /* +0x24 */
    int time;                   /* +0x3C when it started to grow (ms) */
    int pad_40;                 /* +0x40 */
};
LAYOUT_CHECK(IrisBearData, sizeof(IrisBearData) == 0x44 && OFFSET_IS(IrisBearData, time, 0x3C));

/* The object's data, in the order the game has it. */
void IrisNormalAttack(SlgActor* actor, SlgPoint* target);
void IrisSpecialAttack(SlgActor* actor, SlgPoint* target);
/* the attacks, by the attack's kind (normal, special, critical, 3) */
SlgAttackFn g_irisAttacks[4] = {IrisNormalAttack, IrisSpecialAttack, IrisNormalAttack, IrisNormalAttack};
/* where the six big bears drop (pixels from the screen's middle) */
struct IrisPlace { short x, y; };
IrisPlace g_irisBigBearPlaces[6] = {{-272, -160}, {-176, -144}, {-80, -160}, {80, -160}, {176, -144}, {272, -160}};
/* the arc's seven pieces' heights (pixels above the target), right to left */
signed char g_irisArcHeights[8] = {-14, -6, -2, 0, -2, -6, -14, 0};
/* the normal attack's nine parts (the first two Iris's, then the arc's seven), then the first part's next two
   animations and the second part's two */
char g_irisNormalParts[36] = {0, 5, 0, 0, 12, 12, 1, 1, 3, 3, 0, 0, 3, 3, 0, 0, 3, 3, 0, 0, 3, 3, 0, 0, 3, 3, 0, 0, 3, 3, 0, 0, 3, 3, 0, 0};
char g_irisNormalPart0B[4] = {4, 6, 0, 0};
char g_irisNormalPart0C[4] = {23, 24, 0, 0};
char g_irisNormalPart1B[4] = {13, 13, 0, 0};
char g_irisNormalPart1C[4] = {14, 14, 0, 0};
/* the critical's ten parts (three Iris's, then the arc's seven), then the second part's two animations */
char g_irisCriticalParts[40] = {0, 5, 0, 0, 15, 15, 1, 1, 17, 17, 0, 0, 3, 3, 0, 0, 3, 3, 0, 0, 3, 3, 0, 0, 3, 3, 0, 0, 3, 3, 0, 0, 3, 3, 0, 0, 3, 3, 0, 0};
char g_irisCriticalPart1B[4] = {16, 16, 0, 0};
char g_irisCriticalPart1C[4] = {14, 14, 0, 0};
/* the big bears' and the bears' growing: (x / 80, y / 96 of the scale, frames) steps (IrisScaleMotion) */
short g_irisBigBearScales[24] = {80, 32, 3, 80, 48, 3, 16, 96, 3, 48, 96, 3, 80, 64, 3, 80, 96, 1, 80, 96, 9, 0, 0, 0};
short g_irisBearScales[18] = {48, 64, 3, 48, 48, 3, 48, 32, 3, 16, 96, 3, 2, 112, 3, 0, 0, 0};
/* the big bears' order of dropping (shuffled by IrisShuffleBigBears) */
signed char g_irisBigBearOrder[8] = {2, 5, 3, 0, 4, 1, 0, 0};
int g_irisScroll = 0;           /* the special's plane scroll (StartPlaneScroll's handle) */
int D_00AFDED8 = 0; /* (nothing refers to it by its address) */
int g_irisPicture = 0;          /* the special's picture (plane 12's) */
int g_irisStart = 0;            /* when the normal attack's step under way started (ms) */
int g_irisSpecialStart = 0;     /* the special's */
int D_00AFDEE8 = 0; /* (nothing refers to it by its address) */
int g_irisArcStart = 0;         /* when the arc's last piece was shown */
int g_irisStars = 0;            /* the stars started (their tasks' numbers) */
SlgAttackAnime* g_irisAnime = 0;
int g_irisPictureShown = 0;     /* the picture's drawn sprite (SlgPutSprite's) */
int g_irisSceneStart = 0;       /* when the special's scene's step under way started */
int D_00AFDF00[3] = {0}; /* (nothing refers to it by its address) */


void IrisShellEnd(SlgTask*);
int GetGameTime();
void IrisPlaceArc();
void IrisStopArc();
void EndAnimeVar(int*);
void SlgMoveAnime(int,int*);
void SlgNewAnimes(SlgAnime**,SlgAnime*,int);
void SlgStartFxParts(SlgAnime**,void*,int,char,SlgAttackAnime*,int);
SlgTask* SlgStartAnimeDataTask(void (*run)(SlgTask*), int size, const char* name);   /* starts a task with its sprite */
void IrisBigBear(SlgTask* task);
void IrisStar(SlgTask* task);
extern signed char g_slgDamageCount;
void SlgMapPointToScreen(SlgPoint*,int*);
int SlgPlayAnime(int,int,SlgAnime*,int);
int SlgRand27();
void IrisBear(SlgTask* task);

/* The attack: by its kind. */
void IrisAttack(SlgActor* actor, SlgPoint* target) {
g_irisAttacks[actor->unit.attackKind](actor,target); return;
}

/* The normal and critical attacks: the parts (steps 0-1), the first part's next animation (2), the arc, then the
   shells (3), the first part's last animation once they are all over (4), then 30 frames to the end. */
void IrisNormalAttack(SlgActor* actor, SlgPoint* target){
SlgAttackAnime* SlgNewAttackFx(SlgActor*);int IsAnimeFinished(int);void SlgFreeAnimes(SlgAnime**,int);void SlgFreeAttackFx(SlgAttackAnime*);void SlgSetActorState(SlgActor*,int);
void IrisCriticalParts(SlgActor*,SlgPoint*);void IrisNormalParts(SlgActor*,SlgPoint*);void IrisNormalSecondPart();void IrisArc();void IrisCriticalSecondPart();void IrisStartShells();


int now=GetGameTime();
int elapsed=now>=g_irisStart?now-g_irisStart:now-g_irisStart;
int frames=elapsed*60/1000;
switch(actor->step){
case 0:
g_irisAnime=SlgNewAttackFx(actor);
if(g_irisAnime)++actor->step;
break;
case 1:
if(actor->unit.attackKind==ATTACK_CRITICAL)IrisCriticalParts(actor,target);else IrisNormalParts(actor,target);
++actor->step;
case 2:
if(IsAnimeFinished(g_irisAnime->parts[0]->handle)){
SlgStartFxParts(g_irisAnime->parts,g_irisNormalPart0B,1,actor->facing,g_irisAnime,4);
g_irisAnime->wait=3;
g_irisStart=now;
g_irisAnime->field_8C++;
++actor->step;
}
break;
case 3:
/* (wait: first 3 frames before the arc, then the shells still flying) */
if(IsAnimeFinished(g_irisAnime->parts[0]->handle)){
g_irisAnime->parts[0]->timer=0;
if(g_irisAnime->wait<=frames){
if(g_irisAnime->wait>0){++g_irisAnime->field_8D;g_irisAnime->wait=0;}
else{IrisStartShells();++actor->step;}
}
}
break;
case 4:
if(g_irisAnime->wait==0){
if(IsAnimeFinished(g_irisAnime->parts[0]->handle)){
SlgStartFxParts(g_irisAnime->parts,g_irisNormalPart0C,1,actor->facing,g_irisAnime,4);
g_irisAnime->field_8C++;
++g_irisAnime->field_8D;
++actor->step;
}
}else g_irisAnime->parts[0]->timer=0;
break;
case 5:
if(IsAnimeFinished(g_irisAnime->parts[0]->handle)){
g_irisAnime->wait=0x1e;
g_irisStart=now;
++actor->step;
}
break;
default:
if(g_irisAnime->wait<=frames){
SlgFreeAnimes(g_irisAnime->parts,g_irisAnime->partCount);
SlgFreeAttackFx(g_irisAnime);
SlgSetActorState(actor,7);
return;
}
break;
}
g_irisAnime->target.x=target->x;
g_irisAnime->target.y=target->y;
if(actor->unit.attackKind==ATTACK_CRITICAL){IrisCriticalSecondPart();IrisArc();return;}
IrisNormalSecondPart();IrisArc();
}

/* Starts the shells (16 for the critical, 8 for the others), in a ring of angles from a random one: one on every
   target, the rest on random targets (or, with none, on none). */
void IrisStartShells() {
extern SlgActor* g_slgAttacker;extern signed char g_slgDamageCount;
void SlgRaiseByCellHeight(int*,int*);SlgTask* IrisStartShell(int);
int base[2],pos[2];
SlgRaiseByCellHeight(base,&g_slgAttacker->x);
int ang=SlgRand27()&0x1ff;
int step,limit;
if(g_slgAttacker->unit.attackKind==ATTACK_CRITICAL){step=0x20;limit=0x10;}else{step=0x40;limit=8;}
int i=0;
for(;i<g_slgDamageCount;i++) {
SlgTask* task=IrisStartShell(i);
if(task) {
((IrisShellData*)task->data[0])->targetActor=g_slgDamageMembers[i];
SlgRaiseByCellHeight(pos,&g_slgState.actors[g_slgDamageMembers[i]].x);
memcpy(&((IrisShellData*)task->data[0])->target.pos,pos,8);
task->number=i;
((IrisShellData*)task->data[0])->angle=ang;
memcpy(&((IrisShellData*)task->data[0])->sprite->x,base,8);
}
ang=(ang+step)&0x1ff;
}
if(limit>i) {
if(g_slgDamageCount) {
for(;i<limit;i++) {
SlgTask* task=IrisStartShell(i);
if(task) {
int r=SlgRand27()%g_slgDamageCount;
((IrisShellData*)task->data[0])->targetActor=g_slgDamageMembers[r];
SlgRaiseByCellHeight(pos,&g_slgState.actors[g_slgDamageMembers[r]].x);
memcpy(&((IrisShellData*)task->data[0])->target.pos,pos,8);
task->number=i;
((IrisShellData*)task->data[0])->angle=ang;
memcpy(&((IrisShellData*)task->data[0])->sprite->x,base,8);
}
ang=(ang+step)&0x1ff;
}
} else {
for(;i<limit;i++) {
SlgTask* task=IrisStartShell(i);
if(task) {
((IrisShellData*)task->data[0])->angle=ang;
memcpy(&((IrisShellData*)task->data[0])->sprite->x,base,8);
task->number=i;
}
ang=(ang+step)&0x1ff;
}
}
}
}

/* Starts a shell's task ("IRIS::LShell%d"), counted in the anime's wait. */
SlgTask* IrisStartShell(int n)
{
  void IrisShell(SlgTask*);
  char name[256];
  SlgTask* task;
  wsprintfA(name, "IRIS::LShell%d", n);
  task = SlgStartAnimeDataTask(IrisShell, 0x4c, name);
  if (task)
    ++g_irisAnime->wait;
  return task;
}

/* A shell: it flies out of Iris (the critical's after a delay, flying back first), turns towards its target for at
   most 60 turns, bursts on it (hit: the target's flag 4), and ends. Steps 0-6, the critical's 7-9 before them, the
   others' (kind 3) 10. */
void IrisShell(SlgTask* task) {
extern SlgActor* g_slgAttacker;
int SlgVectorFromAngle(int*,int,short);void PauseAnime(int,int);void HideAnime(int);void SlgScaleAnime(int,int*);void SlgRotateAnime(int,int);int StartMotion(int*,int*,int,int);void EndHandleVar(int*);int SlgAtan2(int,int);void SlgMapToScreen(int*,int*);int SlgHitBoxesOverlap(IrisBox*,IrisBox*);int IsAnimeFinished(int);int SlgPlayAnimeFlip(int,int,SlgAnime*,int,int);
short SlgTurnDirection(int,short);
IrisShellData* d=(IrisShellData*)task->data[0]; SlgAnime* o=d->sprite; int pos[2]; int angle; short turn; int flip;
switch(task->state) {
case 0:
d->scaleY=0x10000;d->scaleX=0x10000;d->target.pos.y-=0x400000;
d->target.h=32;d->target.w=32;
d->self.h=16;d->self.w=16;
o->y-=0x500000;
SlgVectorFromAngle(&d->vx,0x300000,d->angle);d->vy/=2;
o->x+=d->vx;o->y+=d->vy;
if(g_slgAttacker->unit.attackKind==ATTACK_CRITICAL) {
o->depth=0xfbb5;
o->handle=SlgPlayAnime(g_irisAnime->images2,7,o,4);
PauseAnime(o->handle,1);HideAnime(o->handle);
++task->number;task->startTime=task->now;task->param=26-task->number;task->state=7;return;
} ++task->state;
case 1:
o->depth=0xfbb5;o->handle=SlgPlayAnime(g_irisAnime->images2,8,o,4);
d->turn=0;SlgVectorFromAngle(&d->vx,0x100000,d->angle);
d->duration=3;task->startTime=task->now;
if(g_slgAttacker->unit.attackKind==3){task->state=10;return;}
SlgScaleAnime(o->handle,&d->scaleX);SlgRotateAnime(o->handle,d->angle+256);
d->mover=StartMotion(&o->x,&d->vx,0,0);++task->state;
case 2:
if(d->duration<=task->frames){
EndHandleVar(&d->mover);d->duration=1;d->turns=0;
d->start.x=o->x;d->start.y=o->y;task->startTime=task->now;++task->state;
}SlgMapToScreen(pos,&o->x);SlgMoveAnime(o->handle,pos);return;
case 3:
if(d->duration<=task->frames){
++d->turns;d->duration=2;d->start.x=o->x;d->start.y=o->y;task->startTime=task->now;
angle=SlgAtan2(d->target.pos.y-o->y,d->target.pos.x-o->x);
if(!d->turn)d->turn=SlgTurnDirection(angle,d->angle);
turn=(d->turn*16+d->angle)&511;
if(SlgTurnDirection(angle,turn)==d->turn)d->angle=turn;
else{d->turn=0;d->angle=angle;}
SlgVectorFromAngle(&d->vx,0x60000,d->angle);
}
o->x=d->vx*task->frames+d->start.x;o->y=d->vy*task->frames+d->start.y;
SlgMapToScreen(pos,&o->x);SlgMoveAnime(o->handle,pos);SlgRotateAnime(o->handle,d->angle+256);
d->self.pos=*(SlgPoint*)&o->x;
if(SlgHitBoxesOverlap(&d->target,&d->self)||d->turns>=60)++task->state;
break;
case 4:
EndAnimeVar(&o->handle);o->x+=d->vx;o->y+=d->vy;o->flags=1;
o->handle=SlgPlayAnime(g_irisAnime->images2,9,o,4);
SlgMapToScreen(pos,&o->x);SlgMoveAnime(o->handle,pos);SlgRotateAnime(o->handle,d->angle+256);SlgScaleAnime(o->handle,&d->scaleX);
d->start.x=o->x;d->start.y=o->y;task->startTime=task->now;task->frames=0;++task->state;
case 5:
o->x=d->vx*task->frames+d->start.x;o->y=d->vy*task->frames+d->start.y;
SlgMapToScreen(pos,&o->x);SlgMoveAnime(o->handle,pos);
if(IsAnimeFinished(o->handle)){
EndAnimeVar(&o->handle);o->x=d->target.pos.x;o->y=d->target.pos.y+0x200000;
d->angle=(d->angle-256)&511;
flip=(d->angle>128&&d->angle<=384)?32:0;
if(g_slgAttacker->unit.attackKind==ATTACK_NORMAL){o->flags=1;o->handle=SlgPlayAnimeFlip(g_irisAnime->images2,10,o,4,flip);g_slgState.actors[d->targetActor].flags|=4;}
else if(g_slgAttacker->unit.attackKind==ATTACK_CRITICAL){o->flags=1;o->handle=SlgPlayAnimeFlip(g_irisAnime->images2,11,o,4,flip);g_slgState.actors[d->targetActor].flags|=4;}else goto finish;
++task->state;SlgMapToScreen(pos,&o->x);SlgMoveAnime(o->handle,pos);SlgScaleAnime(o->handle,&d->scaleX);SlgRotateAnime(o->handle,(int)d->angle);}break;
case 6:
SlgMapToScreen(pos,&o->x);SlgMoveAnime(o->handle,pos);
if(IsAnimeFinished(o->handle)){finish:IrisShellEnd(task);}break;
case 7:
if(task->number<=task->frames){
SlgMapToScreen(pos,&o->x);SlgMoveAnime(o->handle,pos);PauseAnime(o->handle,0);task->startTime=task->now;++task->state;
}break;
case 8:
{int* xy=&o->x;
SlgMapToScreen(pos,xy);SlgMoveAnime(o->handle,pos);
if(task->param<=task->frames){
d->duration=10;d->vx=-(d->vx/16);d->vy=-(d->vy/16);
d->start.x=xy[0];d->start.y=xy[1];task->startTime=task->now;++task->state;
}}break;
case 9:
o->x=d->vx*task->frames+d->start.x;o->y=d->vy*task->frames+d->start.y;
SlgMapToScreen(pos,&o->x);SlgMoveAnime(o->handle,pos);
if(d->duration<=task->frames){EndAnimeVar(&o->handle);task->state=1;}break;
default:
if(d->duration<=task->frames)task->state=4;
o->x=d->vx*task->frames+d->start.x;o->y=d->vy*task->frames+d->start.y;
SlgMapToScreen(pos,&o->x);SlgMoveAnime(o->handle,pos);break;
}
}

/* A shell's end: one less to wait for. */
void IrisShellEnd(SlgTask* task)
{
  void SlgEndAnimeDataTask(SlgTask*);
  --g_irisAnime->wait;
  EndAnimeVar(&((IrisShellData*)task->data[0])->sprite->handle);
  SlgEndAnimeDataTask(task);
  return;
}

/* The normal attack's parts: nine (the arc from the third), its first piece shown. */
void IrisNormalParts(SlgActor* actor, SlgPoint* target)
{
  g_irisAnime->partCount = 9;
  SlgNewAnimes(g_irisAnime->parts, actor->anime, 9);
  SlgStartFxParts(g_irisAnime->parts, g_irisNormalParts, 9, actor->facing, g_irisAnime, 4);
  g_irisAnime->pattern = 2;     /* the arc's first part */
  g_irisAnime->field_9C = 1;    /* the arc's pieces shown */
  g_irisAnime->field_96 = 3;    /* frames to the next one */
}

/* The normal attack's second part: its next animation when the first one comes to its point, its last when the
   arc is over (field_8C, counted by IrisNormalAttack), then it stops. */
void IrisNormalSecondPart() {
 extern SlgActor* g_slgAttacker;
void SlgStartFxPart(SlgAnime*,char*,char,SlgAttackAnime*,int); void SetAnimeLoop(int,int);int IsAnimeFinished(int);int IsAnimeEnded(int);
switch(g_irisAnime->field_8C){
case 1: if(IsAnimeEnded(g_irisAnime->parts[1]->handle)) {SlgStartFxPart(g_irisAnime->parts[1],g_irisNormalPart1B,g_slgAttacker->facing,g_irisAnime,4); ++g_irisAnime->field_8C;} break;
case 3: SlgStartFxPart(g_irisAnime->parts[1],g_irisNormalPart1C,g_slgAttacker->facing,g_irisAnime,4); SetAnimeLoop(g_irisAnime->parts[1]->handle,0); ++g_irisAnime->field_8C;
case 4: if(IsAnimeFinished(g_irisAnime->parts[1]->handle)) {EndAnimeVar(&g_irisAnime->parts[1]->handle); ++g_irisAnime->field_8C;} break;
}}

/* The arc (by field_8D): from 1 a piece more every 3 frames up to seven, kept over the target; at 3 it goes. */
void IrisArc(void)
{
  int now = GetGameTime();
  int elapsed = now >= g_irisArcStart ? now - g_irisArcStart : now - g_irisArcStart;
  switch (g_irisAnime->field_8D) {
  case 0:
    g_irisArcStart = now;
    return;
  case 1:
    IrisPlaceArc();
    if (g_irisAnime->field_96 > elapsed * 60 / 1000) return;
    ++g_irisAnime->field_9C;
    if (g_irisAnime->field_9C != 7) {
      g_irisAnime->field_96 = 3;
      g_irisArcStart = now;
      return;
    }
    break;
  case 2:
    IrisPlaceArc();
    return;
  case 3:
    IrisStopArc();
    break;
  default:
    return;
  }
  ++g_irisAnime->field_8D;
}

/* Places the arc's pieces shown: from 48 pixels right of the target, 16 apart leftwards, at their heights. */
void IrisPlaceArc(void)
{
  SlgPoint pos;
  int i;
  int start;

  pos.x = g_irisAnime->target.x + 0x300000;
  start = g_irisAnime->pattern;
  for (i = 0; i < g_irisAnime->field_9C; i++) {
    pos.y = g_irisArcHeights[i] * 0x10000 + g_irisAnime->target.y;
    SlgMoveAnime(g_irisAnime->parts[start + i]->handle, &pos.x);
    pos.x -= 0x100000;
  }
}

/* Stops the arc's pieces. */
void IrisStopArc(void)
{
  int i;
  int start = g_irisAnime->pattern;
  for (i = 0; i < g_irisAnime->field_9C; i++) {
    EndAnimeVar(&g_irisAnime->parts[start + i]->handle);
  }
}

/* The critical's parts: ten (the arc from the fourth), its first piece shown. */
void IrisCriticalParts(SlgActor* actor, SlgPoint* target)
{
  g_irisAnime->partCount = 10;
  SlgNewAnimes(g_irisAnime->parts, actor->anime, 10);
  SlgStartFxParts(g_irisAnime->parts, g_irisCriticalParts, 10, actor->facing, g_irisAnime, 4);
  g_irisAnime->pattern = 3;
  g_irisAnime->field_9C = 1;
  g_irisAnime->field_96 = 3;
  g_irisAnime->start = GetGameTime();
}

/* The critical's second part, as IrisNormalSecondPart's; the third part stops with its last animation. */
void IrisCriticalSecondPart() {
extern SlgActor* g_slgAttacker;
void SlgStartFxPart(SlgAnime*,char*,char,SlgAttackAnime*,int); void SetAnimeLoop(int,int);int IsAnimeFinished(int);int IsAnimeEnded(int);
switch(g_irisAnime->field_8C){
case 1: if(IsAnimeEnded(g_irisAnime->parts[1]->handle)) {SlgStartFxPart(g_irisAnime->parts[1],g_irisCriticalPart1B,g_slgAttacker->facing,g_irisAnime,4); ++g_irisAnime->field_8C;} break;
case 3: SlgStartFxPart(g_irisAnime->parts[1],g_irisCriticalPart1C,g_slgAttacker->facing,g_irisAnime,4); SetAnimeLoop(g_irisAnime->parts[1]->handle,0);EndAnimeVar(&g_irisAnime->parts[2]->handle); ++g_irisAnime->field_8C;
case 4: if(IsAnimeFinished(g_irisAnime->parts[1]->handle)) {EndAnimeVar(&g_irisAnime->parts[1]->handle); ++g_irisAnime->field_8C;} break;
}}

/* The special: the picture loaded (step 0), the parts and the scene (1-2), Iris's animations (3-5), the big bears
   (6: until the parts are over), the scene's end (7), then the bears on each target in turn (8-10), and 30 frames
   to the end (11). */
void IrisSpecialAttack(SlgActor* actor, SlgPoint* target)
{
  SlgAttackAnime* SlgNewAttackFx(SlgActor*);
  void SlgSaveAndShowPlane(int,int);
  void SlgLoadAttackBg(SlgActor*,int,int);
  int SlgLoadAttackBgRect(SlgActor*,int,int,RECT*);
  int GetSurface(int);
  int NewSpriteFromSurface(int,int,int,RECT*,int);
  void SlgPickAttackVoice(SlgActor*);
  void SlgPlayAttackVoice();
  int SlgHideDamageMembers(short);
  void SlgPlayAnimeOnce(int*);
  void PauseAnime(int,int);
  void IrisStartBigBears();
  int SlgMoveFxParts(SlgAnime**,short);
  void SlgClearPlane(int);
  void SlgRestorePlanes();
  int SlgShowDamageMembers(short);
  void IrisStartBears();
  int PlayHealEffect(SlgActor*,SlgPoint*);
  void FreeSpriteVar(int*);
  void SlgFreeAnimes(SlgAnime**,int);
  void SlgFreeAttackFx(SlgAttackAnime*);
  void SlgSetActorState(SlgActor*,int);
  void SetSpriteAlpha(int,int);int IsAnimeFinished(int);void func_0046BBA0();
  int IrisSpecialScene(SlgActor*);
  short done;
  int result;
  int frames;
  SlgPoint pos;
  RECT rect;

  int now = GetGameTime();
  frames = (now >= g_irisSpecialStart ? now - g_irisSpecialStart : now - g_irisSpecialStart) * 60 / 1000;
  switch(actor->step) {
  case 0:
    g_irisAnime = SlgNewAttackFx(actor);
    if (g_irisAnime != 0) {
      SlgSaveAndShowPlane(4,3);
      SlgLoadAttackBg(actor,0,4);
      g_irisPicture = 0;
      result = SlgLoadAttackBgRect(actor,1,0xc,&rect);
      if (result != 0) {
        g_irisPicture = NewSpriteFromSurface(0,0,GetSurface(0xc),&rect,0);
        SetSpriteAlpha(g_irisPicture,1);
      }
      SlgPickAttackVoice(actor);
      SlgPlayAttackVoice();
      ++actor->step;
      return;
    }
    break;
  case 1:
    SlgHideDamageMembers((short)g_slgDamageCount);
    SlgNewAnimes(g_irisAnime->parts,actor->anime,2);
    g_irisAnime->partCount = 2;
    g_irisAnime->parts[1]->flags = 1;
    --g_irisAnime->parts[1]->depth;
    g_irisAnime->parts[0]->flags = 2;
    g_irisAnime->parts[0]->x = 0;
    g_irisAnime->parts[0]->y = 0x600000;
    *(SlgPoint*)&g_irisAnime->parts[1]->x = *(SlgPoint*)&g_irisAnime->parts[0]->x;
    g_irisAnime->parts[0]->handle = SlgPlayAnime(g_irisAnime->images,0,g_irisAnime->parts[0],4);
    g_irisAnime->parts[1]->handle = SlgPlayAnime(g_irisAnime->images2,2,g_irisAnime->parts[1],4);
    SlgPlayAnimeOnce(&g_irisAnime->parts[1]->handle);
    IrisSpecialScene(actor);
    g_irisStars = 0;
    ++actor->step;
    return;
  case 2:
    result = IrisSpecialScene(actor);
    if (result != 0) {
      g_irisAnime->parts[0]->flags = 1;
      PauseAnime(g_irisAnime->parts[0]->handle,0);
      ++actor->step;
      return;
    }
    break;
  case 3:
    IrisSpecialScene(actor);
    result = IsAnimeFinished(g_irisAnime->parts[0]->handle);
    if (result != 0) {
      EndAnimeVar(&g_irisAnime->parts[0]->handle);
      g_irisAnime->parts[0]->handle = SlgPlayAnime(g_irisAnime->images,1,g_irisAnime->parts[0],4);
      g_irisAnime->field_96 = 0;
      IrisStartBigBears();
      ++actor->step;
      return;
    }
    break;
  case 4:
    IrisSpecialScene(actor);
    result = IsAnimeFinished(g_irisAnime->parts[0]->handle);
    if (result != 0) {
      ++actor->step;
      return;
    }
    break;
  case 5:
    result = IrisSpecialScene(actor);
    if (result != 0) {
      g_irisAnime->parts[1]->flags = 1;
      g_irisAnime->parts[1]->depth = (short)0xfa01;
      g_irisAnime->parts[1]->x = 0xff990000;
      g_irisAnime->parts[1]->y = 0xff620000;
      g_irisAnime->parts[1]->handle = SlgPlayAnime(g_irisAnime->images2,0xc,g_irisAnime->parts[1],4);
      ++actor->step;
      return;
    }
    break;
  case 6:
    done = SlgMoveFxParts(g_irisAnime->parts,g_irisAnime->partCount);
    if (done == 0) {
      ++g_irisAnime->field_8C;
      ++actor->step;
    }
    IrisSpecialScene(actor);
    return;
  case 7:
    result = IrisSpecialScene(actor);
    if (result != 0) {
      SlgClearPlane(4);
      SlgRestorePlanes();
      EndAnimeVar(&g_irisAnime->parts[0]->handle);
      EndAnimeVar(&g_irisAnime->parts[1]->handle);
      *(SlgPoint*)&g_irisAnime->parts[0]->x = *target;
      g_irisAnime->parts[0]->handle = SlgPlayAnime(g_irisAnime->images,0xc,g_irisAnime->parts[0],4);
      SlgShowDamageMembers((short)g_slgDamageCount);
      g_irisAnime->field_8D = 1;      /* (the big bears end) */
      g_irisAnime->field_9C = 0;      /* the target the bears are on */
      ++actor->step;
      return;
    }
    break;
  case 8:
    if (g_irisAnime->field_9C >= (short)g_slgDamageCount) {
      g_irisAnime->wait = 0x1e;
      g_irisSpecialStart = now;
      actor->step = 0xb;
      return;
    }
    IrisStartBears();
    g_irisAnime->field_9E = 0;
    ++actor->step;
  case 9:
    SlgMapPointToScreen(&pos,&g_slgState.actors[g_slgDamageMembers[g_irisAnime->field_9C]].x);
    result = PlayHealEffect(&g_slgState.actors[g_slgDamageMembers[g_irisAnime->field_9C]],&pos);
    if (result == 0) {
      ++g_irisAnime->field_9C;
      g_irisAnime->field_9E = 1;      /* the bears grow */
      ++actor->step;
      return;
    }
    break;
  case 10:
    if (g_irisAnime->field_96 == 0) {
      actor->step = 8;
      return;
    }
    break;
  case 0xb:
    if (g_irisAnime->wait <= frames) {
      FreeSpriteVar(&g_irisPicture);
      SlgFreeAnimes(g_irisAnime->parts,g_irisAnime->partCount);
      SlgFreeAttackFx(g_irisAnime);
      func_0046BBA0();
      SlgSetActorState(actor,7);
    }
  }
  return;
}

/* The special's scene (by field_8C): the screen scrolls in (1-2), 120 frames, the picture fading in over 34 frames
   (3-4), until field_8C is moved on (6), 120 frames out (7), the picture gone (8). Says 1 when a step is over. (The
   actor is passed, unused.) */
int IrisSpecialScene(SlgActor* actor){

extern unsigned short g_slgFlags;

extern char D_0053C950;
void SlgFadeFromBlack(int);int SlgIsFadeDone();int StartPlaneScroll(int,int,int,int,int);void SetPlaneScrollScale(int,int,int);void SetHandleAutoClear(int*);int SlgPutSprite(char*,int,int,int,int,int,int,int);void SetSpriteAlpha(int,int);void SetRedraw(int,int);void SlgFadeToWhite(int);void func_0046BBA0();void RemoveSprBufVar(int*);void SlgFadeFromWhite(int);
int now=GetGameTime();
int t=(now>=g_irisSceneStart?now-g_irisSceneStart:now-g_irisSceneStart)*60/1000;
switch(g_irisAnime->field_8C){
case 0:g_slgFlags&=0xfff9;SlgFadeFromBlack(30);g_irisAnime->wait=30;goto advance;
case 1:if(SlgIsFadeDone()){g_irisScroll=StartPlaneScroll(4,0x28000,0,0x10,0x100);SetPlaneScrollScale(g_irisScroll,0xffff,0xffff);SetHandleAutoClear(&g_irisScroll);++g_irisAnime->field_8C;return 1;}break;
case 2:if(!g_irisScroll){g_irisAnime->wait=0x78;goto advance;}break;
case 3:if(g_irisAnime->wait<=t){g_irisAnime->wait=0;g_irisSceneStart=now;g_irisPictureShown=SlgPutSprite(&D_0053C950,g_irisPicture,0,0,4,0,0xfffffa02,0);goto next;}break;
case 4:{g_irisAnime->wait=(short)(t*256/34);short v=g_irisAnime->wait;if(v==0)g_irisAnime->wait=1;else if(v>0x100)g_irisAnime->wait=0x100;SetSpriteAlpha(g_irisPicture,g_irisAnime->wait);SetRedraw(4,1);if(t>=0x22){SetSpriteAlpha(g_irisPicture,0x100);SetRedraw(4,1);g_irisSceneStart=now;g_irisAnime->wait=0x22;goto next;}}break;
case 5:if(g_irisAnime->wait<=t){++g_irisAnime->field_8C;return 1;}break;
case 6:break;
case 7:SlgFadeToWhite(0x78);g_irisAnime->wait=0x78;
advance:g_irisSceneStart=now;
next:++g_irisAnime->field_8C;
break;
case 8:if(SlgIsFadeDone()){*(unsigned char*)&g_slgFlags|=6;func_0046BBA0();RemoveSprBufVar(&g_irisPictureShown);SlgFadeFromWhite(0x3c);g_irisAnime->wait=0x3c;g_irisSceneStart=now;++g_irisAnime->field_8C;return 1;}break;
case 9:if(SlgIsFadeDone()){++g_irisAnime->field_8C;return 1;}break;
default:return 1;
}
return 0;
}

/* Starts the six big bears ("IRIS::BigBear%d", counted in field_96), in a shuffled order: each 30 frames after the
   one before, drawn by it in front. */
void IrisStartBigBears(void)
{
  void IrisShuffleBigBears();
  char buffer[256];
  IrisShuffleBigBears();
  int (__cdecl *format)(char*,const char*,...) = wsprintfA;
  for (int i = 0; i < 6; ++i) {
    format(buffer, "IRIS::BigBear%d", i);
    SlgTask* task = SlgStartAnimeDataTask(IrisBigBear, 0x44, buffer);
    if (task) {
      ++g_irisAnime->field_96;
      task->number = i;
      task->param = ((short)g_irisBigBearOrder[i] + 2) * 30;   /* its delay, frames */
      (*(SlgAnime**)task->data[0])->depth = g_irisAnime->parts[0]->depth + (short)g_irisBigBearOrder[i] - 6;
    }
  }
}

/* A big bear: at its place, after its delay it appears (with a burst and stars), grows, falls with a bounce and
   flies away. It ends when the special's big bears end (field_8D 1). */
void IrisBigBear(SlgTask* task){

int IsAnimeFinished(int);void IrisBearEnd(SlgTask*);void IrisStartStars(SlgAnime*);
void SlgStartAutoPtnChg2(int,int*,short,int,int,int);
int SlgStartPath(IrisScaleMotion*,short*,short,short);
int SlgMovePath(IrisScaleMotion*);
void SlgScaleAnime(int,int*);
if(g_irisAnime->field_8D==1){IrisBearEnd(task);return;}
IrisBigBearData* p=(IrisBigBearData*)task->data[0];
SlgAnime* o=p->sprite;
int now=GetGameTime();
int elapsed=now>=p->time?now-p->time:now-p->time;
int t=elapsed*60/1000;
int i;
switch(task->state){
case 0:
o->x=g_irisBigBearPlaces[task->number].x<<16;
o->y=g_irisBigBearPlaces[task->number].y<<16;
p->groundY=o->y+0xf00000;
++task->state;t=0;p->time=now;
case 1:
if(task->param<=t){
o->handle=SlgPlayAnime(g_irisAnime->images2,3,o,4);
SlgStartAutoPtnChg2(9,&o->x,o->depth-1,0,g_irisAnime->images2,4);
IrisStartStars(o);
p->time=now;++task->state;}
return;
case 2:{
int ok=1;
SlgStartPath(&p->motion,g_irisBigBearScales,0x50,0x60);
for(i=0;i<t;++i){ok=SlgMovePath(&p->motion);if(!ok)goto fail;}
if(ok)SlgScaleAnime(o->handle,&p->motion.scaleX);
return;
fail:
EndAnimeVar(&o->handle);
p->vy=0;p->vx=0;p->start.x=o->x;p->start.y=o->y;p->time=now;
++task->state;
o->handle=SlgPlayAnime(g_irisAnime->images2,4,o,4);
return;}
case 3:{
i=0;p->vy=0;o->y=p->start.y;
for(;i<t;++i){
p->vy+=0x1999;if(p->vy>0xc0000)p->vy=0xc0000;
o->y+=p->vy;
if(o->y>=p->groundY){EndAnimeVar(&o->handle);o->flags=1;
o->y=p->groundY;
o->handle=SlgPlayAnime(g_irisAnime->images2,5,o,4);
++task->state;break;
}}
SlgMoveAnime(o->handle,&o->x);return;}
case 4:{
if(IsAnimeFinished(o->handle)){
EndAnimeVar(&o->handle);
p->vx=0x20000;p->vy=0x10000;p->start.x=o->x;p->start.y=o->y;p->time=now;
o->flags=0;
o->handle=SlgPlayAnime(g_irisAnime->images2,6,o,4);
++task->state;}
return;}
default:
o->x=t*p->vx+p->start.x;
o->y=t*p->vy+p->start.y;
SlgMoveAnime(o->handle,&o->x);
return;
}}

/* Starts four stars ("IRIS::star%d") at a sprite, drawn behind it. */
void IrisStartStars(SlgAnime* from)
{
  char buf[256];
  int i;
  SlgTask* task;
  for (i = 0; i < 4; i++) {
    wsprintfA(buf, "IRIS::star%d", g_irisStars);
    g_irisStars++;
    task = SlgStartAnimeDataTask(IrisStar, 0x1c, buf);
    if (task != 0) {
      task->number = (short)i;
      *(__int64 *)&(*(SlgAnime**)task->data[0])->x = *(__int64 *)&from->x;
      (*(SlgAnime**)task->data[0])->depth = from->depth - 1;
    }
  }
}

/* A star: flies off diagonally (by its number), spinning, for 60 frames. */
void IrisStar(SlgTask* task) {
 void SlgRotateAnime(int,int);void SlgEndAnimeDataTask(SlgTask*);
 IrisStarData* q=(IrisStarData*)task->data[0]; SlgAnime* obj=q->sprite;
 int now=GetGameTime(); int start=q->time;
 int elapsed=(now>=start?now-start:now-start)*60/1000;
 switch(task->state) {
 case 0:
 q->duration=60;q->time=now;q->start.x=obj->x;q->start.y=obj->y;
 obj->handle=SlgPlayAnime(g_irisAnime->images2,10,obj,4);
 switch(task->number) {
 case 0:q->vx=0x80000;q->vy=0x80000;break;
 case 1:q->vx=-0x80000;q->vy=0x80000;break;
 case 2:q->vx=0x80000;q->vy=-0x80000;break;
 default:q->vx=-0x80000;q->vy=-0x80000;break;
 }++task->state;break;
 case 1:
 q->angle=(short)(elapsed*32);
 obj->x=q->vx*elapsed+q->start.x;obj->y=q->vy*elapsed+q->start.y;
 SlgMoveAnime(obj->handle,&obj->x);SlgRotateAnime(obj->handle,(int)q->angle);
 if(q->duration<=elapsed){EndAnimeVar(&obj->handle);SlgEndAnimeDataTask(task);return;}
 }
}

/* A bear's (or big bear's) end: one less to wait for (field_96). */
void IrisBearEnd(SlgTask* task)
{
  void SlgEndAnimeDataTask(SlgTask*);
  --g_irisAnime->field_96;
  EndAnimeVar(&(*(SlgAnime**)task->data[0])->handle);
  SlgEndAnimeDataTask(task);
  return;
}

/* Shuffles the big bears' order: one to four random swaps. */
void IrisShuffleBigBears(void)
{
  int i;
  for (i = (SlgRand27() & 3) + 1; i > 0; i--) {
    int a = SlgRand27() % 6;
    int b = SlgRand27() % 6;
    char t = g_irisBigBearOrder[a];
    g_irisBigBearOrder[a] = g_irisBigBearOrder[b];
    g_irisBigBearOrder[b] = t;
  }
}

/* Starts the four bears ("IRIS::Bear%d%d": the target's number, the bear's) round the target under way. */
void IrisStartBears(void)
{
  char buffer[256];
  int (__cdecl *format)(char*,const char*,...) = wsprintfA;
  for (int i = 0; i < 4; ++i) {
    format(buffer, "IRIS::Bear%d%d", (int)g_irisAnime->field_9C, i);
    SlgTask* task = SlgStartAnimeDataTask(IrisBear, 0x44, buffer);
    if (task) {
      ++g_irisAnime->field_96;
      task->number = i;
      task->param = (short)g_slgDamageMembers[g_irisAnime->field_9C];   /* the target's actor */
    }
  }
}

/* A bear: placed at one of the target's four corners (the front two in front of it), it waits for the bears to
   grow (field_9E), grows, then plays its end. Not shown on a tile where SlgFindDamageMember says so. */
void IrisBear(SlgTask* task){
int SlgStartPath(IrisScaleMotion*,short*,short,short),SlgMovePath(IrisScaleMotion*);void SlgScaleAnime(int,int*);int IsAnimeFinished(int);void IrisBearEnd(SlgTask*);
int SlgGetActorAtPixel(int,int);short SlgFindDamageMember(short);
int i;int pos[2];
IrisBearData *q=(IrisBearData*)task->data[0];SlgAnime* o=q->sprite;int now=GetGameTime();int start=q->time;
int t=(now>=start?now-start:now-start)*60/1000;
switch(task->state){
case 0:{
int index=task->param;
switch(task->number){
case 0:o->y=-0x180000;o->x=-0x300000;o->depth=g_slgState.actors[index].anime->depth+1;o->flip=16;o->handle=SlgPlayAnime(g_irisAnime->images2,7,o,4);break;
case 1:o->y=-0x180000;o->x=0x300000;o->depth=g_slgState.actors[index].anime->depth+1;o->handle=SlgPlayAnime(g_irisAnime->images2,7,o,4);break;
case 2:o->x=0x300000;o->y=0x180000;o->depth=g_slgState.actors[index].anime->depth-1;o->flip=16;o->handle=SlgPlayAnime(g_irisAnime->images2,8,o,4);break;
default:o->x=-0x300000;o->y=0x180000;o->depth=g_slgState.actors[index].anime->depth-1;o->handle=SlgPlayAnime(g_irisAnime->images2,8,o,4);break;
}

o->x+=g_slgState.actors[index].x;o->y+=g_slgState.actors[index].y;
SlgMapPointToScreen((SlgPoint*)pos,&o->x);SlgMoveAnime(o->handle,pos);
int v=SlgGetActorAtPixel(o->x,o->y);
if((short)v>=0 && SlgFindDamageMember(v)>=0)IrisBearEnd(task);
o->field_1E=g_slgState.actors[index].anime->field_1E;
++task->state;break;
}
case 1:if(g_irisAnime->field_9E==1){q->time=now;++task->state;}break;
case 2:{
SlgStartPath(&q->motion,g_irisBearScales,48,96);
int ok=1;
for(i=0;i<t;i++){ok=SlgMovePath(&q->motion);if(!ok){
EndAnimeVar(&o->handle);o->flags=1;o->handle=SlgPlayAnime(g_irisAnime->images2,11,o,4);++task->state;return;
}}
if(ok)SlgScaleAnime(o->handle,&q->motion.scaleX);break;}
default:SlgMapPointToScreen((SlgPoint*)pos,&o->x);SlgMoveAnime(o->handle,pos);if(IsAnimeFinished(o->handle))IrisBearEnd(task);
}
}
