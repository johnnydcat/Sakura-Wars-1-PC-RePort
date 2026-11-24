/* 17 functions from 0x004A0E50 to 0x004A2E20: one of the game's original objects (Gkoran's attacks, entry point
   GkoranAttack; its .data from 0x547C30: the attack table, animation and motion tables, then its strings). Kohran's
   Koubu: the normal (and critical) attack fires shells ("Gkoran::Shell%d") that home in on the screen's middle,
   then bursts on every target; the special: a scrolling picture, four lights and four pictures flying in
   ("Gkoran::Light%d", "Gkoran::Picture%d"), rocks falling ("Gkoran::rock%d"), then four beasts
   ("Gkoran::beast%d") circling the first target, and bursts on it. */
#include "common.h"
#include <windows.h>
#include "slgact.h"
#include "string.h"
#include "stdlib.h"

/* A point in pixels (the tables'). */
struct GkoranOffset { short x, y; };

/* A box on the map (SlgHitBoxesOverlap tests two for touching). */
struct GkoranBox { SlgPoint pos; short w, h; };

/* A shell's state (SlgTask::data of "Gkoran::Shell%d", 0x13C bytes, SlgStartAnimeDataTask's: its sprite first): it flies
   out for 10 frames, then turns towards the screen's middle (aim) every two frames, by random steps, until it gets
   there (or 60 turns), then flies on for 10 frames. */
struct GkoranShellState {
    SlgAnime* sprite;  /* +0x000 */
    GkoranBox aim;      /* +0x004 */
    GkoranBox at;       /* +0x010 where it is */
    SlgPoint v;         /* +0x01C a frame */
    short angle;        /* +0x024 its heading (0-511) */
    short turn;         /* +0x026 the way it turns (SlgTurnDirection's: 0 not chosen yet) */
    short field_28;     /* +0x028 */
    short timer;        /* +0x02A frames to the next turn (or the step's end) */
    short turns;        /* +0x02C */
    short startTimer;   /* +0x02E the values at the step's start, the motion replayed from them each frame: */
    short startTurns;   /* +0x030 */
    short pad_32;
    SlgPoint startV;    /* +0x034 */
    short startAngle;   /* +0x03C */
    short pad_3E;
    SlgPoint start;     /* +0x040 */
    short startTurn;    /* +0x048 */
    short pad_4A;
    int random[60];     /* +0x04C the turns' steps (their low bytes) */
};
LAYOUT_CHECK(GkoranShellState, sizeof(GkoranShellState) == 0x13C && OFFSET_IS(GkoranShellState, timer, 0x2A) &&
             OFFSET_IS(GkoranShellState, random, 0x4C));

/* A light's state (SlgTask::data of "Gkoran::Light%d", 0x20 bytes): on an ellipse around the middle, then rising
   in a spiral. */
struct GkoranLightState {
    SlgAnime* sprite;  /* +0x00 */
    int height;         /* +0x04 */
    int vy;             /* +0x08 a frame */
    short angle;        /* +0x0C */
    short spin;         /* +0x0E a frame */
    int startHeight;    /* +0x10 */
    short startAngle;   /* +0x14 */
    short pad_16;
    int startVy;        /* +0x18 */
    short startSpin;    /* +0x1C */
    short pad_1E;
};
LAYOUT_CHECK(GkoranLightState, sizeof(GkoranLightState) == 0x20 && OFFSET_IS(GkoranLightState, startSpin, 0x1C));

/* SlgZoomAnime's four values (unclear: a 2x2 transform?). */
struct GkoranQuad { int x, y, z, w; };

/* A picture's state (SlgTask::data of "Gkoran::Picture%d", 0x48 bytes): it flies in from a corner to the middle,
   flips over (narrowing, then widening as the other image), and flies on out. */
struct GkoranPictureState {
    SlgAnime* sprite;  /* +0x00 */
    GkoranQuad shape;   /* +0x04 */
    GkoranQuad baseShape; /* +0x14 */
    SlgPoint v;         /* +0x24 a frame */
    SlgPoint accel;     /* +0x2C (slowing down at the middle) */
    short frames1;      /* +0x34 frames to the middle (then the wait) */
    short frames2;      /* +0x36 frames to fly out */
    SlgPoint start;     /* +0x38 */
    SlgPoint startV;    /* +0x40 */
};
LAYOUT_CHECK(GkoranPictureState, sizeof(GkoranPictureState) == 0x48 && OFFSET_IS(GkoranPictureState, frames1, 0x34) &&
             OFFSET_IS(GkoranPictureState, startV, 0x40));

/* A beast's state (SlgTask::data of "Gkoran::beast%d", 0x38 bytes): three sprites (the beast, its beam's two)
   circling a target. */
struct GkoranBeastState {
    SlgAnime* sprites[3]; /* +0x00 */
    SlgPoint scale;     /* +0x0C the beam's: x its width, y its height */
    int radius;         /* +0x14 from the target */
    int radiusStep;     /* +0x18 a frame */
    short angle;        /* +0x1C around the target (0-511) */
    short spin;         /* +0x1E a frame */
    short spinAccel;    /* +0x20 */
    short target;       /* +0x22 the target's actor */
    short duration;     /* +0x24 the step's frames */
    short ticks;        /* +0x26 the frames it ran */
    short startAngle;   /* +0x28 */
    short startSpin;    /* +0x2A */
    int startRadius;    /* +0x2C */
    SlgPoint baseScale; /* +0x30 */
};
LAYOUT_CHECK(GkoranBeastState, sizeof(GkoranBeastState) == 0x38 && OFFSET_IS(GkoranBeastState, target, 0x22) &&
             OFFSET_IS(GkoranBeastState, baseScale, 0x30));

extern unsigned short g_slgFlags;

extern signed char g_slgDamageCount;
int SlgFadeFromBlack(int);
int SlgFadeToWhite(int);
int SlgIsFadeDone();
int func_0046BBA0();
int EndHandleVar(void*);
int SlgClearPlane(int);
int SlgRestorePlanes();
int SlgFadeFromWhite(int);
int SlgShowDamageMembers(short);
#include <stdlib.h>
extern signed char g_slgDamageMembers[];

/* The object's data, in the order the game has it. */
void GkoranNormalAttack(SlgActor* actor,SlgPoint* target);
void GkoranSpecialAttack(SlgActor* actor,SlgPoint* target);
/* the attacks, by the attack's kind (normal, special, critical, 3) */
SlgAttackFn g_gkoranAttacks[4] = {GkoranNormalAttack, GkoranSpecialAttack, GkoranNormalAttack, GkoranNormalAttack};
/* by the actor's facing: where the shells start (from the actor), their heading, the frames before the first */
GkoranOffset g_gkoranShellFrom[4] = {{56, -80}, {56, 8}, {-56, 8}, {-56, -80}};
short g_gkoranShellAngles[4] = {474, 38, 218, 294};
short g_gkoranNormalWaits[4] = {78, 76, 76, 78};
short g_gkoranCriticalWaits[4] = {132, 138, 138, 132};
/* the normal attack's two parts ({0, 1, 0, 0} twice), the critical's ({2, 3, 0, 0}), the special's end's */
int g_gkoranPartsNormal[2] = {256, 256};
int g_gkoranPartsCritical[2] = {770, 770};
char g_gkoranSpecialEnd[4] = {13, 14, 0, 0};
/* the pictures' start (pixels from the middle), the beasts' angles around the target, the animations */
GkoranOffset g_gkoranPictureFrom[4] = {{384, -368}, {-384, -368}, {384, 0}, {0, 496}};
short g_gkoranBeastAngles[4] = {64, 192, 320, 448};
signed char g_gkoranPictureAnimes[4] = {4, 6, 3, 5};
signed char g_gkoranPictureAnimes2[4] = {8, 10, 7, 9};
char g_gkoranBeastAnimes[4] = {13, 15, 12, 14};
int g_gkoranScroll = 0;             /* the scrolling picture (StartPlaneScroll's handle) */
int g_gkoranRocks = 0;              /* the rocks started */
int g_gkoranSpecialStart = 0;
int g_gkoranImages = 0;             /* the special's image set (SlgLoadUnitImages's 9) */
SlgAttackAnime* g_gkoranAnime = 0;
int g_gkoranStart = 0;
int g_gkoranEffects = 0;            /* the bursts still playing */
int D_00AFAEC4[2] = {0}; /* (nothing refers to it by its address) */


void SlgEndTask(SlgTask *);
void SlgMapPointToScreen(SlgPoint *, int *);
int SlgVectorFromAngle(SlgPoint*,int,short);
int SlgPlayAnime(int, int, SlgAnime *, int);
void SetAnimeBlink(int, int);
void SlgMoveAnime(int, SlgPoint *);
void SlgScaleAnime(int, SlgPoint *);
void func_00478F90(SlgPoint *);
int StopAnime(int *);
void SlgSetAnimeHandleDepth(int, int);
void SlgSetAnimeAlpha(SlgAnime *, unsigned);
void SlgFreeAnimes(SlgAnime **, int);
void SlgNewAnimes(SlgAnime **, SlgAnime *, int);


/* The attack: by its kind. */
void GkoranAttack(SlgActor* actor,SlgPoint* target) {
g_gkoranAttacks[actor->unit.attackKind](actor,target); return;
}

/* The normal (and critical) attack: the parts; after the facing's wait a shell every 15 frames (critical: 5), 3
   (critical: 5) of them; when they are over (kind 3: at once) bursts on every target for 3 frames; it ends 30
   frames after, when the bursts are over. */
void GkoranNormalAttack(SlgActor* actor,SlgPoint* target){
int GetGameTime();
void SlgStartFxParts(SlgAnime**,int*,short,char,SlgAttackAnime*,int);
void SlgPlayAnimeOnce(int*);
void GkoranStartShell();
void SlgFreeAttackFx(SlgAttackAnime*);
void SlgSetActorState(SlgActor*,unsigned char);
void GkoranHitEffects(int,short,short,unsigned short,unsigned short,unsigned short,unsigned short);
SlgAttackAnime* SlgNewAttackFx(...);
short SlgCountFxParts(SlgPoint*,SlgAttackAnime*);
int now=GetGameTime();
int t=(now>=g_gkoranStart?now-g_gkoranStart:now-g_gkoranStart)*60/1000;
switch(actor->step){
case 0:
g_gkoranAnime=SlgNewAttackFx(actor);
if(!g_gkoranAnime)break;
++actor->step;
return;
case 1:
g_gkoranAnime->partCount=2;
SlgNewAnimes(g_gkoranAnime->parts,actor->anime,2);
if(actor->unit.attackKind==ATTACK_CRITICAL){
SlgStartFxParts(g_gkoranAnime->parts,g_gkoranPartsCritical,2,actor->facing,g_gkoranAnime,4);
g_gkoranAnime->wait=g_gkoranCriticalWaits[actor->facing];
}else{
SlgStartFxParts(g_gkoranAnime->parts,g_gkoranPartsNormal,2,actor->facing,g_gkoranAnime,4);
g_gkoranAnime->wait=g_gkoranNormalWaits[actor->facing];
}
g_gkoranAnime->parts[1]->flags=1;
SlgPlayAnimeOnce(&g_gkoranAnime->parts[1]->handle);
g_gkoranAnime->pattern=0;       /* (the shells started) */
g_gkoranAnime->field_96=0;      /* (the shells flying) */
g_gkoranStart=now;
++actor->step;
return;
case 2:
if(g_gkoranAnime->wait<=t){
GkoranStartShell();
if(actor->unit.attackKind==ATTACK_CRITICAL){
if(g_gkoranAnime->pattern==5)++actor->step;
else g_gkoranAnime->wait=5;
}else{
if(g_gkoranAnime->pattern==3)++actor->step;
else g_gkoranAnime->wait=15;
}
g_gkoranStart=now;
}
SlgCountFxParts(target,g_gkoranAnime);
return;
case 3:
SlgCountFxParts(target,g_gkoranAnime);
if(g_gkoranAnime->field_96)break;
if(actor->unit.attackKind!=3){
g_gkoranAnime->wait=3;
g_gkoranEffects=0;
++actor->step;
g_gkoranStart=now;
return;
}else {actor->step=5;g_gkoranStart=now;return;}
case 4:{
SlgCountFxParts(target,g_gkoranAnime);
if(g_gkoranAnime->wait<=t)++actor->step;
int animeNo=(actor->unit.attackKind==ATTACK_CRITICAL)+4;
for(short i=0;i<g_slgDamageCount;i++)GkoranHitEffects(animeNo,5,g_slgDamageMembers[i],60,40,40,15);
return;}
case 5:
if(SlgCountFxParts(target,g_gkoranAnime)==0 && g_gkoranAnime->field_96==0){
g_gkoranAnime->wait=30;
g_gkoranStart=now;
++actor->step;
return;
}
break;
default:
SlgCountFxParts(target,g_gkoranAnime);
if(g_gkoranAnime->wait<=t && !g_gkoranEffects){
SlgFreeAnimes(g_gkoranAnime->parts,g_gkoranAnime->partCount);
SlgFreeAttackFx(g_gkoranAnime);
SlgSetActorState(actor,7);
}
return;
}
}

/* Starts a shell ("Gkoran::Shell%d"), on a random side, by g_slgAttacker's facing. */
void GkoranStartShell(void)
{
  extern SlgActor* g_slgAttacker;
  SlgTask* SlgStartAnimeDataTask(...);
  unsigned short SlgRand27(void);
  void GkoranShell(SlgTask*);
  char name[256];
  SlgTask* o;
  wsprintfA(name, "Gkoran::Shell%d", g_gkoranAnime->pattern);
  o = SlgStartAnimeDataTask(GkoranShell, 0x13c, name);
  if (o) {
    ++g_gkoranAnime->field_96;
    o->variant = SlgRand27() & 1;
    o->field_12 = g_slgAttacker->facing;
  }
  ++g_gkoranAnime->pattern;
}

/* A shell (task->variant its side, field_12 the facing; see GkoranShellState). */
void GkoranShell(SlgTask* task)
{
  int SlgRaiseByCellHeight(...);
  extern SlgActor* g_slgAttacker;
  void SlgVectorFromAngle(void*,int,short);
  int SlgPlayAnime(...);
  int SlgMapToScreen(...);
  int SlgMoveAnime(...);
  int SlgAtan2(...);
  short SlgTurnDirection(int,short);
  int SlgHitBoxesOverlap(...);
  int SlgEndAnimeDataTask(...);

  unsigned SlgRand27(...);
  int *pos;
  char step;
  GkoranShellState *q;
  SlgAnime *s;
  short turn;
  unsigned angle;
  int toward;
  int i;
  int frame;
  SlgPoint point;

  step = task->state;
  q = (GkoranShellState*)task->data[0];
  s = q->sprite;
  switch(step) {
case 0: {
    pos = &s->x;
    SlgRaiseByCellHeight(pos,&g_slgAttacker->x);
    point.x = (int)g_slgState.mapX << 16;
    point.y = (int)g_slgState.mapY << 16;
    SlgRaiseByCellHeight(&q->aim,&point);
    q->aim.h = 16;
    q->aim.w = 16;
    q->aim.pos.y = q->aim.pos.y - 0x200000;
    q->at.h = 8;
    q->at.w = 8;
    q->angle = g_gkoranShellAngles[task->field_12];
    if ((task->variant & 1) != 0) {
      angle = SlgRand27();
      q->angle += (angle & 15) + 16;
    } else {
      angle = SlgRand27();
      q->angle += -16 - (angle & 15);
    }
    s->x = s->x + g_gkoranShellFrom[task->field_12].x * 0x10000;
    s->y += g_gkoranShellFrom[task->field_12].y * 0x10000;
    s->depth = -1099;
    q->turn = 0;
    SlgVectorFromAngle(&q->v,0x100000,q->angle);
    int dx = q->v.x; int x = s->x; int y = s->y;
    s->x = x - dx;
    s->y = y - q->v.y;
    SlgPlayAnime(g_gkoranAnime->images2,9,s,4);
    q->timer = 10;
    task->startTime = task->now;
    q->start.x = s->x;
    q->start.y = pos[1];
    task->state = task->state + 1;
  break;}
case 1: {
      pos = &s->x;
      *pos = task->frames * q->v.x + q->start.x;
      s->y = q->v.y * task->frames + q->start.y;
      if ((int)q->timer <= task->frames) {
        if (g_slgAttacker->unit.attackKind == 3) {
          q->timer = 10;
          task->startTime = task->now;
          q->start.x = *pos;
          q->start.y = pos[1];
          g_gkoranAnime->field_96 = g_gkoranAnime->field_96 - 1;
          task->state = 4;
        }
        else {
          q->timer = 1;
          q->turns = 0;

          task->startTime = task->now;
          q->start.x = *pos;
          q->start.y = pos[1];
          q->startV.x = q->v.x;
          q->startV.y = q->v.y;
          q->startAngle = q->angle;
          q->startTimer = q->timer;
          q->startTurns = q->turns;
          q->startTurn = q->turn;
          int* r = q->random;
          i = 60;
          do {
            *r = SlgRand27();
            r = r + 1;
            i = i - 1;
          } while (i != 0);
          task->state = task->state + 1;
        }
      }
      SlgMapToScreen(&point,pos);
      SlgMoveAnime(s->handle,&point);
      return;
    }
case 2: {
      frame = 0;
      s->x = q->start.x;
      s->y = q->start.y;
      q->v.x = q->startV.x;
      q->v.y = q->startV.y;
      q->angle = q->startAngle;
      q->timer = q->startTimer;
      q->turns = q->startTurns;
      q->turn = q->startTurn;

      for (i = 0; frame < task->frames; frame++, i++) {
          if (i >= 60) {
            i = 0;
          }
          if (--q->timer == 0) {
            q->turns = q->turns + 1;
            q->timer = 2;
            toward = SlgAtan2(q->aim.pos.y - s->y,q->aim.pos.x - s->x);
            if (q->turn == 0) {
              turn = SlgTurnDirection(toward,q->angle);
              q->turn = turn;
            }
            angle = ((unsigned)*(signed char*)&q->random[i] & 15) + 16;
            angle = (unsigned short)((short)angle * q->turn);
            angle = (unsigned short)((short)angle + q->angle);
            angle &= 511;
            if (SlgTurnDirection(toward,(short)angle) == q->turn) {
              q->angle = (short)angle;
            }
            else {
              q->angle = (short)toward;
              q->turn = 0;
            }
            SlgVectorFromAngle(&q->v,0x60000,q->angle);
          }
          s->x = q->v.x + s->x;
          s->y = s->y + q->v.y;
          int* at = &q->at.pos.x;   /* (through a pointer: as the game's) */
          at[0] = s->x;
          at[1] = s->y;
          if ((SlgHitBoxesOverlap(&q->aim,at) != 0) || (q->turns >= 60)) {
            q->timer = 10;
            g_gkoranAnime->field_96 = g_gkoranAnime->field_96 - 1;
            task->state = task->state + 1;
            break;
          }
      }
      SlgMapToScreen(&point,&s->x);
      SlgMoveAnime(s->handle,&point);
      return;
    }
default: {    s->x = q->v.x * task->frames + q->start.x;
    s->y = q->v.y * task->frames + q->start.y;
    SlgMapToScreen(&point,&s->x);
    SlgMoveAnime(s->handle,&point);
    if ((int)q->timer <= task->frames) {
      SlgEndAnimeDataTask(task);
      return;
    }
}
}
}

/* Bursts around an actor: count of animation animeNo (SlgStartAutoPtnChg2's), at random places within width x depth
   pixels of a point height pixels over it, one in each quarter in turn, just over or under it; each starts at a
   random frame (below frames) and is counted in g_gkoranEffects until it ends. */
void GkoranHitEffects(int animeNo,short count,short id,unsigned height,unsigned short width,unsigned short depth,unsigned short frames){
int SlgMapPointToScreen(...),SetAnimeOverrideDuration(...),SetHandleCallback(...);void GkoranEffectDone(int*);
SlgTask* SlgStartAutoPtnChg2(int,SlgPoint*,short,int,int,int);
unsigned SlgRand27();
SlgPoint pos,base;
SlgMapPointToScreen(&base,&g_slgState.actors[id].x);
base.y+=-(height&65535)<<16;
unsigned quarter=SlgRand27()&3;
int total=(int)count;
if(total>0){int n=total;do{
pos.x=width?(SlgRand27()%width)<<16:0;
pos.y=depth?(SlgRand27()%depth)<<16:0;
switch(quarter){case 2:pos.x=-pos.x;case 0:pos.y=-pos.y;break;case 1:pos.x=-pos.x;break;}
pos.x+=base.x;pos.y+=base.y;quarter=(quarter+1)&3;
int delta=(SlgRand27()&1)?1:-1;
SlgTask* p=SlgStartAutoPtnChg2(animeNo,&pos,g_slgState.actors[id].anime->depth+delta,0,g_gkoranAnime->images2,4);
if(p&&frames){SetAnimeOverrideDuration(((SlgAnime*)p->data[0])->handle,SlgRand27()%frames);SetHandleCallback(((SlgAnime*)p->data[0])->handle,GkoranEffectDone,&((SlgAnime*)p->data[0])->handle);g_gkoranEffects++;}
}while(--n);}
}

/* A burst's animation is over (its handle's callback). */
void GkoranEffectDone(int *anime) {  *anime = 0; --g_gkoranEffects; }

/* The special: the scene (GkoranSpecialScene: anime->field_8C its step), the picture's scroll, the parts and the
   lights and pictures (anime->pattern the picture flying, field_96 the tasks running); rocks every 10 frames while
   they fly (anime->field_8D 1 ends them); then the end's part on the target and the beasts one after the other
   (anime->pattern counts them; field_8D 2: they turn, 3: they end), the bursts on the first target. */
void GkoranSpecialAttack(SlgActor* actor,SlgPoint* target){


extern signed char g_slgDamageCount;
extern unsigned short g_slgFlags;

int GetGameTime();
SlgAttackAnime* SlgNewAttackFx(void*);int SlgLoadUnitImages(int,int);int SlgSkipAttack(void*);int SlgSaveAndShowPlane(int,int);void GkoranStartScroll(SlgActor*);int SlgPickAttackVoice(void*);int SlgPlayAttackVoice();
int SlgHideDamageMembers(short);int SlgPlayAnime(int,int,SlgAnime*,int);int GkoranSpecialScene(SlgActor*);int GkoranStartPictures();int GkoranStartLights();int SlgStartAnimeTask(void (*)(SlgTask*),char*);
short SlgMoveFxParts(SlgAnime**,short);int SlgStartFxParts(SlgAnime**,char*,short,char,SlgAttackAnime*,int);int GkoranStartBeast();int SlgFreeAttackFx(SlgAttackAnime*);int SlgReleaseImages(int*);int SlgSetActorState(SlgActor*,unsigned char);int SlgFadeFromWhite(int);
int func_00473050(int,short,short,unsigned,unsigned short,unsigned short,unsigned short,int,int);
void GkoranRock(SlgTask*);
char name[256];
int now=GetGameTime();
int t=(now>=g_gkoranSpecialStart?now-g_gkoranSpecialStart:now-g_gkoranSpecialStart)*60/1000;
switch(actor->step){
case 0:
 g_gkoranAnime=SlgNewAttackFx(actor);
 if(!g_gkoranAnime)break;
 g_gkoranImages=SlgLoadUnitImages(actor->unitType,9);
 if(!g_gkoranImages){SlgSkipAttack(actor);return;}
 SlgSaveAndShowPlane(4,3);
 GkoranStartScroll(actor);
 SlgPickAttackVoice(actor);
 SlgPlayAttackVoice();
 ++actor->step;
 return;
case 1:
 SlgHideDamageMembers(g_slgDamageCount);
 SlgNewAnimes(g_gkoranAnime->parts,actor->anime,2);
 g_gkoranAnime->partCount=2;
 g_gkoranAnime->parts[0]->x=0;
 g_gkoranAnime->parts[0]->y=0x500000;
 g_gkoranAnime->parts[0]->flags=1;
 *(SlgPoint*)&g_gkoranAnime->parts[1]->x=*(SlgPoint*)&g_gkoranAnime->parts[0]->x;
 ++g_gkoranAnime->parts[1]->depth;
 g_gkoranAnime->parts[1]->flags=1;
 SlgPlayAnime(g_gkoranAnime->images,0,g_gkoranAnime->parts[0],4);
 SlgPlayAnime(g_gkoranAnime->images2,20,g_gkoranAnime->parts[1],4);
 GkoranSpecialScene(actor);
 g_gkoranAnime->field_96=0;
 g_gkoranAnime->pattern=0;
 g_gkoranAnime->field_9E=1;     /* (the rocks' side) */
 GkoranStartPictures();
 ++actor->step;
 return;
case 2:
 if(!GkoranSpecialScene(actor))break;
 GkoranStartLights();
 g_gkoranAnime->wait=10;
 g_gkoranSpecialStart=now;
 g_gkoranRocks=0;
 ++actor->step;
 return;
case 3:
 GkoranSpecialScene(actor);
 if(g_gkoranAnime->wait<=t){
  wsprintfA(name,"Gkoran::rock%d",g_gkoranRocks++);
  g_gkoranAnime->wait=10;
  g_gkoranSpecialStart=now;
  SlgStartAnimeTask(GkoranRock,name);
 }
 if(g_gkoranAnime->field_96==0){++g_gkoranAnime->field_8C;++actor->step;return;}
 break;
case 4:
 if(GkoranSpecialScene(actor)){++actor->step;break;}
 SlgMoveFxParts(g_gkoranAnime->parts,g_gkoranAnime->partCount);
 return;
case 5:
 GkoranSpecialScene(actor);
 SlgStartFxParts(g_gkoranAnime->parts,g_gkoranSpecialEnd,1,actor->facing,g_gkoranAnime,4);
 g_gkoranAnime->pattern=0;
 ++actor->step;
 return;
case 6:
 SlgMoveAnime(g_gkoranAnime->parts[0]->handle,target);
 GkoranSpecialScene(actor);
 g_slgFlags&=0xffbf;
 GkoranStartBeast();
 g_gkoranAnime->field_8D=1;
 ++actor->step;
case 7:
 SlgMoveAnime(g_gkoranAnime->parts[0]->handle,target);
 if(g_gkoranAnime->field_96!=0)break;
 if(g_gkoranAnime->pattern==4){
  g_gkoranAnime->wait=60;
  g_gkoranSpecialStart=now;
  ++actor->step;
  break;
 }
 GkoranStartBeast();
 return;
case 8:
 SlgMoveAnime(g_gkoranAnime->parts[0]->handle,target);
 if(g_gkoranAnime->wait>t)break;
 g_gkoranAnime->field_8D=2;
 g_gkoranAnime->wait=60;
 g_gkoranSpecialStart=now;
 ++actor->step;
 return;
case 9:
 SlgMoveAnime(g_gkoranAnime->parts[0]->handle,target);
 if(g_gkoranAnime->wait>t)break;
 SlgFadeFromWhite(30);
 func_00473050(11,14,g_slgDamageMembers[0],20,40,40,20,g_gkoranAnime->images2,4);
 g_gkoranAnime->field_8D=3;
 g_gkoranAnime->wait=150;
 g_gkoranSpecialStart=now;
 ++actor->step;
 return;
default:
 SlgMoveAnime(g_gkoranAnime->parts[0]->handle,target);
 if(g_gkoranAnime->wait>t)break;
 SlgFreeAnimes(g_gkoranAnime->parts,g_gkoranAnime->partCount);
 SlgFreeAttackFx(g_gkoranAnime);
 SlgReleaseImages(&g_gkoranImages);
 SlgSetActorState(actor,7);
 return;
} }

/* Starts the special's picture (the actor's image 0 on plane 4) scrolling. */
void GkoranStartScroll(SlgActor* actor)
{
  int SlgLoadAttackBgTiled(...);
  int StartPlaneScroll(...);
  int SetPlaneScrollWrap(...);

  g_gkoranScroll = 0;
  if (SlgLoadAttackBgTiled(actor,0,4,640,480,1,2) != 0) {
    g_gkoranScroll = StartPlaneScroll(4,0,20,16,0x7fffffff);
    SetPlaneScrollWrap(g_gkoranScroll,0x400,0x1e0);
  }
}

/* The special's scene, a step a call (anime->field_8C): the screen darkens (steps 0, 1), (2: until the special
   moves it on) it comes back (3, 4), the scroll ends (5), (6) the map's units back. Returns 1 when a step is done
   (from 7 on). */
int GkoranSpecialScene(SlgActor* actor){switch(g_gkoranAnime->field_8C){case 0:g_slgFlags&=0xfff9;SlgFadeFromBlack(30);g_gkoranAnime->wait=30;goto advance;case 3:SlgFadeToWhite(30);g_gkoranAnime->wait=30;goto advance;case 1:case 4:if(SlgIsFadeDone()==0)break;goto next;case 2:goto zero;case 5:func_0046BBA0();g_slgFlags|=0x46;EndHandleVar(&g_gkoranScroll);SlgClearPlane(4);SlgRestorePlanes();SlgFadeFromWhite(20);advance:++g_gkoranAnime->field_8C;break;case 6:SlgShowDamageMembers(g_slgDamageCount);next:++g_gkoranAnime->field_8C;default:return 1;}zero:return 0;}

/* Starts the four lights ("Gkoran::Light%d"). */
void GkoranStartLights()
{
  SlgTask* SlgStartAnimeDataTask(...); void GkoranLight(SlgTask*);
  char buffer[256];
  int (__cdecl *format)(char*,const char*,...) = wsprintfA;     /* (called through a pointer: as the game's) */
  for (int i = 0; i < 4; ++i) {
    format(buffer, "Gkoran::Light%d", i);
    SlgTask* p = SlgStartAnimeDataTask(GkoranLight, 0x20, buffer);
    if (p) p->field_10s = i;
  }
}

/* A light (task->field_10s its number: a quarter of the ellipse each): its first animation, then the second while
   it rises in a spiral, faster and faster, until 360 pixels up. */
void GkoranLight(SlgTask* task){
int SlgVectorFromAngle(void*,int,short);
int SlgPlayAnime(...),SlgMoveAnime(...),SlgEndAnimeDataTask(...),IsAnimeFinished(...),StopAnime(...);
GkoranLightState* s=(GkoranLightState*)task->data[0];SlgAnime* o=s->sprite;SlgPoint pos;
switch(task->state){
case 0:{
s->vy=0;s->spin=0;s->height=0;
task->field_12=18;short a=task->field_10s<<7;
task->startTime=task->now;s->angle=a;
SlgVectorFromAngle(&o->x,0x800000,a);
o->y>>=1;
{int y=o->y;
o->depth=g_gkoranAnime->parts[0]->depth-((y/2)>>16);
o->y=y+0x500000;}
o->flags=1;
SlgPlayAnime(g_gkoranAnime->images2,task->field_10s+21,o,4);
++task->state;break;}
case 1:
if(task->field_12<=task->frames)return;     /* (waits while it is past its 18 frames: as the game's) */
++task->state;
case 2:
if(IsAnimeFinished(o->handle)){
StopAnime(&o->handle);o->flags=0;
SlgPlayAnime(g_gkoranAnime->images2,task->field_10s+25,o,4);
s->startHeight=s->height;s->startAngle=s->angle;
s->startVy=s->vy;s->startSpin=s->spin;
task->startTime=task->now;++task->state;
}break;
default:
s->height=s->startHeight;s->angle=s->startAngle;
s->vy=s->startVy;s->spin=s->startSpin;
for(int i=0;i<task->frames;++i){
if(s->spin<16)++s->spin;
if(s->vy>-0x100000)s->vy-=0x4000;
s->height+=s->vy;s->angle+=s->spin;
}
SlgVectorFromAngle(&pos,0x800000,s->angle);
pos.y>>=1;
o->depth=g_gkoranAnime->parts[0]->depth-((pos.y/2)>>16);
pos.y+=s->height+0x500000;
SlgMoveAnime(o->handle,&pos);
if(s->height<=-0x1680000)SlgEndAnimeDataTask(task);
}
}

/* Starts the four pictures ("Gkoran::Picture%d"), the first after 120 frames. */
void GkoranStartPictures()
{
  SlgTask* SlgStartAnimeDataTask(...); void GkoranPicture(SlgTask*);
  char buffer[256];
  int (__cdecl *format)(char*,const char*,...) = wsprintfA;     /* (called through a pointer: as the game's) */
  for (int i = 0; i < 4; ++i) {
    format(buffer, "Gkoran::Picture%d", i);
    SlgTask* p = SlgStartAnimeDataTask(GkoranPicture, 0x48, buffer);
    if (p) {
      ++g_gkoranAnime->field_96;
      p->field_10s = i;
      if (i == 0) p->field_12 = 120;
      else p->field_12 = 0;
    }
  }
}

/* A picture (task->field_10s its number; it waits for its turn, anime->pattern, and field_12 frames): see
   GkoranPictureState; when it has turned, the next one's turn. */
void GkoranPicture(SlgTask* t) {


  int SlgAtan2(...),SlgVectorFromAngle(...),SlgPlayAnime(...),SlgMoveAnime(...),StopAnime(...),SlgEndAnimeDataTask(...),SlgZoomAnime(...);
  GkoranPictureState* w=(GkoranPictureState*)t->data[0];
  SlgAnime* o=w->sprite;
  GkoranOffset d;
  int x,y,angle,ax,ay,i;
  switch(t->state) {
  case 0:
    if(t->field_10s==g_gkoranAnime->pattern&&t->field_12<=t->frames) {
      ++t->state;
      return;
    }
    break;
  case 1:
    d=g_gkoranPictureFrom[t->field_10s];
    o->x=d.x<<16;
    o->y=d.y<<16;
    o->depth=(g_gkoranAnime->parts[0]->depth-t->field_10s)-1;
    d.x=-d.x;
    d.y=-d.y;
    SlgPlayAnime(g_gkoranAnime->images2,g_gkoranPictureAnimes[t->field_10s],o,4);
    x=d.x;
    y=d.y;
    angle=SlgAtan2(y,x);
    SlgVectorFromAngle(&w->v,0x280000,angle);
    SlgVectorFromAngle(&w->accel,0x20000,angle+0x100);
    ax=abs(w->v.x);
    ay=abs(w->v.y);
    if(ax>=ay) w->frames1=((short)abs(x)<<16)/ax;
    else w->frames1=((short)abs(y)<<16)/ay;
    w->frames1+=10;
    w->frames2=w->frames1+10;
    w->start=*(SlgPoint*)&o->x;
    w->startV=w->v;
    t->startTime=t->now;
    ++t->state;
    return;
  case 2:
    *(SlgPoint*)&o->x=w->start;
    w->v=w->startV;
    for(i=0;i<t->frames;i++) {
      if(i>=w->frames1) break;
      if(i>w->frames1-20) {
        w->v.x+=w->accel.x;
        o->x+=w->v.x;
        w->v.y+=w->accel.y;
        o->y+=w->v.y;
      } else {
        o->x+=w->v.x;
        o->y+=w->v.y;
      }
    }
    if(w->frames1<=t->frames) {
      w->frames1=11;
      w->accel.x=-w->accel.x;
      w->accel.y=-w->accel.y;
      t->startTime=t->now;
      ++t->state;
    }
    SlgMoveAnime(o->handle,&o->x);
    return;
  case 3:
    if(w->frames1<=t->frames) {
      w->shape.w=0x10000;
      w->shape.z=0x10000;
      w->shape.y=0x10000;
      w->shape.x=0x10000;
      t->startTime=t->now;
      ++t->state;
    }
    SlgMoveAnime(o->handle,&o->x);
    return;
  case 4:
    w->shape.y=t->frames*0x51e+0x10000;
    w->shape.w=t->frames*-0x51e+0x10000;
    w->shape.x=t->frames*-0x1111+0x10000;
    w->shape.z=t->frames*-0x1111+0x10000;
    if(w->shape.z<=0) {
      StopAnime(&o->handle);
      i=w->shape.w;
      w->shape.w=w->shape.y;
      w->shape.y=i;
      w->shape.z=0;
      w->shape.x=0;
      w->baseShape=w->shape;
      t->startTime=t->now;
      SlgPlayAnime(g_gkoranImages,g_gkoranPictureAnimes2[t->field_10s],o,4);
      ++t->state;
    }
    SlgZoomAnime(o->handle,&w->shape);
    return;
  case 5:
    w->shape.y=w->baseShape.y+t->frames*0x51e;
    w->shape.w=w->baseShape.w+t->frames*-0x51e;
    w->shape.x=t->frames*0x1111+w->baseShape.x;
    w->shape.z=w->baseShape.z+t->frames*0x1111;
    if(0x10000<=w->shape.z) {
      w->shape.w=0x10000;
      w->shape.y=0x10000;
      w->shape.z=0x10000;
      w->shape.x=0x10000;
      w->frames1=15;
      t->startTime=t->now;
      g_gkoranAnime->pattern=g_gkoranAnime->pattern+1;
      ++t->state;
    }
    SlgZoomAnime(o->handle,&w->shape);
    return;
  case 6:
    if(w->frames1<=t->frames) {
      w->start=*(SlgPoint*)&o->x;
      w->startV=w->v;
      t->startTime=t->now;
      ++t->state;
      return;
    }
    break;
  default:
    *(SlgPoint*)&o->x=w->start;
    w->v=w->startV;
    for(i=0;i<t->frames;i++) {
      if(i>=w->frames2) break;
      if(i>w->frames2-20) {
        o->x+=w->v.x;
        o->y+=w->v.y;
      } else {
        w->v.x+=w->accel.x;
        o->x+=w->v.x;
        w->v.y+=w->accel.y;
        o->y+=w->v.y;
      }
    }
    o->x+=w->v.x;
    o->y+=w->v.y;
    SlgMoveAnime(o->handle,&o->x);
    if(w->frames2<=t->frames) {
      g_gkoranAnime->field_96=g_gkoranAnime->field_96-1;
      SlgEndAnimeDataTask(t);
    }
  }
}

/* A rock (SlgTask::data its sprite): from the top at a random place (alternate sides), falling in front or behind
   (task->field_10s), until it is off the screen or the lights end (anime->field_8D 1). */
void GkoranRock(SlgTask* task)
{
  int SlgEndAnimeTask(...);
  int SlgIsOnScreen(...);
  int SlgMoveAnime(...);
  int SlgPlayAnime(...);
  int SlgRand27(...);
  SlgAnime* o = (SlgAnime*)task->data[0];
  if (g_gkoranAnime->field_8D == 1) {
    SlgEndAnimeTask(task);
    return;
  }
  if (task->state != 0) {
    if (task->field_10s != 0)
      o->y = (15 - task->frames) << 20;
    else
      o->y = ((20 - task->frames) * 3) << 18;
    if (SlgIsOnScreen((short)(o->x >> 16), (short)(o->y >> 16)) != 0) {
      SlgMoveAnime(o->handle, &o->x);
      return;
    }
    SlgEndAnimeTask(task);
    return;
  }
  o->y = 0xf00000;
  o->x = ((SlgRand27() & 0xff) * g_gkoranAnime->field_9E) << 16;
  g_gkoranAnime->field_9E = -g_gkoranAnime->field_9E;
  task->field_10s = SlgRand27() & 1;
  if (task->field_10s != 0) {
    o->depth = g_gkoranAnime->parts[0]->depth + 7;
    SlgPlayAnime(g_gkoranImages, 1, o, 4);
  } else {
    o->depth = g_gkoranAnime->parts[0]->depth - 7;
    SlgPlayAnime(g_gkoranImages, 2, o, 4);
  }
  task->startTime = task->now;
  task->state = task->state + 1;
}

/* Starts the next beast ("Gkoran::beast%d", anime->pattern its number) on the first target. */
void GkoranStartBeast()
{
  SlgTask* GkoranNewBeast(char*);
  char buffer[256];
  wsprintfA(buffer, "Gkoran::beast%d", g_gkoranAnime->pattern);
  SlgTask* p = GkoranNewBeast(buffer);
  if (p) {
    GkoranBeastState* s = (GkoranBeastState*)p->data[0];
    p->field_10s = g_gkoranAnime->pattern;
    s->target = g_slgDamageMembers[0];
    s->angle = g_gkoranBeastAngles[g_gkoranAnime->pattern];
    s->spinAccel = 0;
    s->spin = 0;
    s->radius = 0x600000;
    s->radiusStep = 0;
    s->startAngle = s->angle;
    s->startSpin = 0;
    s->startRadius = 0x600000;
  }
  ++g_gkoranAnime->pattern;
}

/* Starts a beast's task, counted in anime->field_96. */
SlgTask* GkoranNewBeast(char* name){SlgTask* SlgStartDataTask(...);void GkoranBeast(SlgTask*);SlgTask* r=SlgStartDataTask(GkoranBeast,0x38,name);if(r)++g_gkoranAnime->field_96;return r;}

/* A beast (task->field_10s its number) circling its target: its beam comes down (widening over 20 frames), the
   beast appears in it, the beam narrows away; (anime->field_8D 2) it spirals in, fading; it ends at 3. */
void GkoranBeast(SlgTask *task)
{
  GkoranBeastState *st;
  SlgAnime **objs;
  int i;
  unsigned alpha;
  SlgPoint *sc;
  SlgPoint pos, scale, delta;

  st = (GkoranBeastState*)task->data[0];
  objs = st->sprites;
  if (g_gkoranAnime->field_8D == 3) {
    SlgFreeAnimes(objs, 3);
    SlgEndTask(task);
    return;
  }
  SlgMapPointToScreen(&pos, &g_slgState.actors[st->target].x);
  st->angle = st->startAngle;
  st->spin = st->startSpin;
  st->radius = st->startRadius;
  for (i = 0; i < task->frames; i++) {
    st->spin += st->spinAccel;
    st->angle += st->spin;
    st->radius += st->radiusStep;
  }
  SlgVectorFromAngle(&delta, st->radius, st->angle);
  delta.y >>= 1;
  pos.x += delta.x;
  pos.y += delta.y;
  st->ticks++;
  switch (task->state) {
  case 0:
    SlgNewAnimes(objs, g_gkoranAnime->parts[0], 3);
    SlgPlayAnime(g_gkoranAnime->images2, 16, objs[1], 4);
    SlgPlayAnime(g_gkoranAnime->images2, 17, objs[2], 4);
    SetAnimeBlink(objs[2]->handle, 2);
    objs[2]->depth = g_slgState.actors[st->target].anime->depth - (short)((delta.y / 2) >> 16);
    objs[1]->depth = objs[2]->depth;
    objs[0]->depth = objs[1]->depth;
    st->scale.x = 1;
    st->duration = 10;
    st->baseScale = st->scale;
    task->startTime = task->now;
    task->frames = 0;
    task->state++;
  case 1:
    if (st->duration <= task->frames) {
      st->duration = 20;
      task->startTime = task->now;
      task->state++;
    }
    st->scale.y = abs((int)0xfee80000 - pos.y) / 16;
    scale.y = st->scale.x;
    scale.x = scale.y;
    SlgMoveAnime(objs[1]->handle, &pos);
    SlgScaleAnime(objs[1]->handle, &scale);
    SlgMoveAnime(objs[2]->handle, &pos);
    SlgScaleAnime(objs[2]->handle, &scale);
    return;
  case 2:
    sc = &st->scale;
    st->scale.y = abs((int)0xfee80000 - pos.y) / 16;
    st->scale.x = st->baseScale.x + task->frames * 0xccc;
    if (st->duration <= task->frames) {
      st->scale.x = 0x10000;
      st->baseScale = st->scale;
      st->duration = 20;
      task->startTime = task->now;
      SlgPlayAnime(g_gkoranAnime->images2, g_gkoranBeastAnimes[task->field_10s], objs[0], 4);
      *(SlgPoint*)&objs[0]->x = pos;
      objs[0]->y += -0x100000;
      SlgMoveAnime(objs[0]->handle, (SlgPoint*)&objs[0]->x);
      task->state++;
    }
    scale.y = st->scale.x;
    break;
  case 3:
    func_00478F90(&pos);
    *(SlgPoint*)&objs[0]->x = pos;
    objs[0]->y += -0x100000;
    SlgMoveAnime(objs[0]->handle, (SlgPoint*)&objs[0]->x);
    sc = &st->scale;
    st->scale.y = abs((int)0xfee80000 - pos.y) / 16;
    st->scale.x = st->baseScale.x - task->frames * 0xccc;
    if (st->duration <= task->frames) {
      StopAnime(&objs[1]->handle);
      StopAnime(&objs[2]->handle);
      st->scale.x = 0x10000;
      g_gkoranAnime->field_96--;
      task->state++;
      return;
    }
    scale.y = st->scale.x;
    scale.x = scale.y;
    SlgMoveAnime(objs[1]->handle, &pos);
    SlgScaleAnime(objs[1]->handle, &scale);
    SlgMoveAnime(objs[2]->handle, &pos);
    SlgScaleAnime(objs[2]->handle, sc);
    return;
  case 4:
    if (g_gkoranAnime->field_8D == 2) {
      st->spinAccel = 1;
      st->radiusStep = -0x1999;
      task->startTime = task->now;
      st->startAngle = st->angle;
      st->startSpin = st->spin;
      st->startRadius = st->radius;
      task->state++;
      task->startTime = task->now;
      task->frames = 0;
    }
  default:
    func_00478F90(&pos);
    objs[0]->depth = g_slgState.actors[st->target].anime->depth - (short)((delta.y / 2) >> 16);
    SlgSetAnimeHandleDepth(objs[0]->handle, objs[0]->depth);
    pos.y += -0x100000;
    SlgMoveAnime(objs[0]->handle, &pos);
    if (task->state == 5) {
      alpha = task->frames * 0x100 / 0x3c;
      if (alpha >= 0x100) alpha = 0x100;
      SlgSetAnimeAlpha(objs[0], alpha + 0x30000);
    }
    return;
  }
  scale.x = scale.y;
  SlgMoveAnime(objs[1]->handle, &pos);
  SlgScaleAnime(objs[1]->handle, &scale);
  SlgMoveAnime(objs[2]->handle, &pos);
  SlgScaleAnime(objs[2]->handle, sc);
}
