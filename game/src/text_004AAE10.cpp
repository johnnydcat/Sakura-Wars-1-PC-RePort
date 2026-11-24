/* 12 functions from 0x004AAE10 to 0x004ACA50: one of the game's original objects (Koran's attacks, entry point
   KoranAttack; its .data from 0x548060: the attack table, the robot's motion tables, animation tables, then its
   strings). Kohran's Koubu (g_attacks[5]): the normal (and critical) attack, four hit marks on every target
   ("Koran::HitMark%d%d"); the special: a scrolling picture, eight robots ("Koran::Robo%d") dropped in, bobbing,
   then (one surprised, "Koran::Robo Bikkuri") they run to the target and swarm it ("Koran::Takari%d"), and scatter;
   one time in 16 (D_00AF2362, the battle action's) the first robot is a rare one that chases the target. */
#include "common.h"
#include <windows.h>
#include "slgact.h"



int SlgRand27(...),SlgStartAnimeTask(...),GetGameTime(...),SlgPlayAnime(...),PauseAnime(...),HideAnime(...);
void KoranHitMark(SlgTask*);
extern char D_00AFB08C[],D_0053C950[];
int RemoveSprBufVar(...),SlgEndTask(...),SlgRand(...),SlgPutSprite(...),SetSprBufPos(...),SetRedraw(...);

int SetSprBufPos(...);
int SetRedraw(...);

void KoranStartHitMarks(short anime,int delay,int* at,short z,int index);
#include <math.h>

#pragma intrinsic(sqrt)
#include "string.h"
extern signed char g_slgDamageMembers[];

/* A robot's state (SlgTask::data of "Koran::Robo%d", 0x68 bytes, SlgStartAnimeDataTask's: its sprite first): dropped in
   from the top (steps 0, 1: two motions, StartMotion's, its place and its scale), bobbing (2-5), then (6) on the
   map from Kohran to its place around the target (7, 8), jittering there (9), and away (the rest). The sprite's
   field_30 is the rare robot's heading, its state the rare robot's sub-step. */
struct KoranRoboState {
    SlgAnime* sprite;  /* +0x00 */
    SlgPoint scale;     /* +0x04 */
    SlgPoint v;         /* +0x0C a frame */
    SlgPoint accel;     /* +0x14 */
    SlgPoint start;     /* +0x1C where the motion started */
    SlgPoint dest;      /* +0x24 where it goes */
    short destW, destH; /* +0x2C */
    SlgPoint pos;       /* +0x30 on the map (dropping in: x the scale's speed, y the bobbing's middle) */
    short posW, posH;   /* +0x38 */
    short angle;        /* +0x3C its heading (bobbing: the phase) */
    short startAngle;   /* +0x3E */
    short frames;       /* +0x40 the step's */
    short shown;        /* +0x42 the blinking at the end */
    short count;        /* +0x44 (jittering: its pause; at the end: the blinks) */
    short pad_46;
    int motion;         /* +0x48 the place's motion's handle */
    int scaleMotion;    /* +0x4C the scale's */
    int time;           /* +0x50 when the step started */
    SlgPoint start2;    /* +0x54 the rare robot's */
    short frames2;      /* +0x5C */
    short pad_5E;
    int time2;          /* +0x60 */
    short heading;      /* +0x64 the rare robot's goal heading */
    short pad_66;
};
LAYOUT_CHECK(KoranRoboState, sizeof(KoranRoboState) == 0x68 && OFFSET_IS(KoranRoboState, pos, 0x30) &&
             OFFSET_IS(KoranRoboState, time, 0x50) && OFFSET_IS(KoranRoboState, heading, 0x64));

/* The object's data, in the order the game has it. */
void KoranNormalAttack(SlgActor* actor,SlgPoint* target);
void KoranSpecialAttack(SlgActor* actor,SlgPoint* target);
/* the attacks, by the attack's kind (normal, special, critical, 3) */
SlgAttackFn g_koranAttacks[4] = {KoranNormalAttack, KoranSpecialAttack, KoranNormalAttack, KoranNormalAttack};
/* by the robot: its scale; where it drops in (pixels from the middle); its place around the target (pixels) */
int g_koranRoboScales[8] = {0x13333, 0x13333, 0x10ccc, 0xe666, 0x10000, 0xb333, 0x11999, 0xcccc};
struct KoranOffset { short x, y; };
KoranOffset g_koranRoboFrom[8] = {{-200, -160}, {-152, 64}, {-80, -180}, {60, -150}, {130, 0}, {190, -170}, {-180, -100}, {160, -120}};
KoranOffset g_koranRoboAt[8] = {{-16, -68}, {-38, -2}, {-32, -48}, {20, -32}, {2, -16}, {40, -40}, {10, -20}, {0, -38}};
/* the normal attack's two parts (normal, critical), the special's end's, the robots' on the map */
char g_koranPartsNormal[8] = {0, 1, 0, 0, 0, 1, 0, 0};
char g_koranPartsCritical[8] = {2, 3, 0, 0, 2, 3, 0, 0};
char g_koranSpecialEnd[4] = {7, 8, 0, 0};
char g_koranRoboAnimes[4] = {5, 6, 0, 0};
int g_koranPicture = 0;             /* the actor's image 1 */
int g_koranScroll = 0;              /* the scrolling picture (StartPlaneScroll's handle) */
SlgAttackAnime* g_koranAnime = 0;
int g_koranPictureShown = 0;
int g_koranStart = 0;
int g_koranSceneStart = 0;
int g_koranSpecialStart = 0;
int D_00AFDECC[2] = {0}; /* (nothing refers to it by its address) */

#pragma optimize("", on)


/* The attack: by its kind. */
void KoranAttack(SlgActor* actor,SlgPoint* target) {
g_koranAttacks[actor->unit.attackKind](actor,target); return;
}
/* The normal (and critical) attack: the parts; the hit marks on every target (kind 3: none); it ends 30 frames
   after the parts and the marks. */
void KoranNormalAttack(SlgActor* actor,SlgPoint* target) {
 SlgAttackAnime* SlgNewAttackFx(SlgActor*); void SlgNewAnimes(SlgAnime**,SlgAnime*,int); int SlgStartFxParts(SlgAnime**,char*,int,char,SlgAttackAnime*,int); int SetAnimeLoop(...);
 void SlgFreeAnimes(SlgAnime**,int); void SlgFreeAttackFx(SlgAttackAnime*); void SlgSetActorState(SlgActor*,int); short SlgCountFxParts(SlgPoint*,SlgAttackAnime*);
   extern signed char g_slgDamageCount;
 int now=GetGameTime();
 int elapsed=now>=g_koranStart ? now-g_koranStart : now-g_koranStart;
 int anime,delay; short i;
 switch(actor->step) {
 case 0: g_koranAnime=SlgNewAttackFx(actor); if(g_koranAnime) ++actor->step; break;
 case 1:
  g_koranAnime->partCount=2;
  SlgNewAnimes(g_koranAnime->parts,actor->anime,2);
  if(actor->unit.attackKind==ATTACK_CRITICAL) { SlgStartFxParts(g_koranAnime->parts,g_koranPartsCritical,2,actor->facing,g_koranAnime,4); anime=5; delay=132; }
  else { SlgStartFxParts(g_koranAnime->parts,g_koranPartsNormal,2,actor->facing,g_koranAnime,4); anime=4; delay=94; }
  g_koranAnime->parts[1]->flags=1;
  SetAnimeLoop(g_koranAnime->parts[1]->handle,0);
  g_koranAnime->field_96=0;     /* (the hit marks running) */
  if(actor->unit.attackKind!=3) for(i=0;i<g_slgDamageCount;i++) {
   int k=g_slgDamageMembers[i];
   KoranStartHitMarks(anime,delay,&g_slgState.actors[k].x,g_slgState.actors[k].anime->depth-1,i);
  }
  ++actor->step;
 case 2: if(SlgCountFxParts(target,g_koranAnime)==0 && g_koranAnime->field_96==0) { g_koranAnime->wait=30; g_koranStart=now; ++actor->step; } break;
 default:
  SlgCountFxParts(target,g_koranAnime);
  if(g_koranAnime->wait<=elapsed*60/1000) { SlgFreeAnimes(g_koranAnime->parts,g_koranAnime->partCount); SlgFreeAttackFx(g_koranAnime); SlgSetActorState(actor,7); } break;
 }
}

/* Four hit marks on a target ("Koran::HitMark%d%d"), up to 31 pixels to either side in turn and up, starting
   after delay frames, 6 apart. */
void KoranStartHitMarks(short anime,int delay,int* at,short z,int index){
 char buffer[256]; SlgPoint pos;
 int side=SlgRand27()&1;
 for(int i=0;i<4;i++){
 pos=*(SlgPoint*)at;
 int offset;
 if(side)offset=SlgRand27()&31;else offset=-(SlgRand27()&31);
 pos.x+=offset*65536;
 int rise=-(SlgRand27()&31);side^=1;
 wsprintfA(buffer,"Koran::HitMark%d%d",index,i);
 SlgTask* task=(SlgTask*)SlgStartAnimeTask(KoranHitMark,buffer);
 if(!task)return;
 task->startTime=GetGameTime();
 ++g_koranAnime->field_96;
 SlgAnime* sprite=(SlgAnime*)task->data[0];
 sprite->depth=z;*(SlgPoint*)&sprite->x=pos;sprite->flags=1;
 int handle=SlgPlayAnime(g_koranAnime->images2,(int)anime,sprite,4);
 sprite->handle=handle;PauseAnime(handle,1);HideAnime(sprite->handle);
 task->field_10s=delay;task->field_12=rise;delay+=6;
 }
}

/* A hit mark (SlgTask::data its sprite; field_10s its delay, field_12 how far up): plays once after its delay. */
void KoranHitMark(SlgTask* task){
int SlgMapPointToScreen(...),SlgMoveAnime(...),IsAnimeFinished(...),EndAnimeVar(...),SlgEndAnimeTask(...);
SlgPoint xy;int t=GetGameTime(); int elapsed=t>=task->startTime?t-task->startTime:t-task->startTime;
if(!task->state){if(task->field_10s>elapsed*60/1000)return;PauseAnime(((SlgAnime*)task->data[0])->handle,0);++task->state;}
SlgMapPointToScreen(&xy,&((SlgAnime*)task->data[0])->x);xy.y+=task->field_12*65536;
SlgMoveAnime(((SlgAnime*)task->data[0])->handle,&xy);
if(IsAnimeFinished(((SlgAnime*)task->data[0])->handle)){EndAnimeVar(&((SlgAnime*)task->data[0])->handle);--g_koranAnime->field_96;SlgEndAnimeTask(task);}
}

/* The special: the scrolling picture and the picture (the actor's image 1), the scene (KoranSpecialScene:
   anime->field_8C its step); Kohran's parts; after 96 frames the robots (anime->field_8D 1: they go on the map, 2:
   to the target, 3: away; field_96 counts them); the end's part on the target, the hit on the first target. */
void KoranSpecialAttack(SlgActor* actor,SlgPoint* target){

extern signed char g_slgDamageCount, D_00AF2362;

SlgAttackAnime* SlgNewAttackFx(SlgActor*);int SlgSaveAndShowPlane(...),SlgLoadAttackBgTiled(...),StartPlaneScroll(...),SetPlaneScrollWrap(...),SlgLoadAttackBgRect(...),SlgPickAttackVoice(...),SlgPlayAttackVoice(...),SlgHideDamageMembers(short),KoranSpecialScene(SlgActor*),IsAnimeFinished(...),EndAnimeVar(...),EndHandleVar(...),FreeSpriteVar(...),SlgRaiseByCellHeight(...),SlgMoveAnime(...),SlgShowDamageMembers(short),SlgMapPointToScreen(...),SlgPlayAnimeOnce(...),func_0046BBA0(...);
void SlgNewAnimes(SlgAnime**,SlgAnime*,int);void KoranStartRobos();void SlgFreeAnimes(SlgAnime**,int);void SlgFreeAttackFx(SlgAttackAnime*);void SlgSetActorState(SlgActor*,int);
int SlgStartFxParts(SlgAnime**,char*,int,char,SlgAttackAnime*,int);
int GetSurface(int),NewSpriteFromSurface(int,int,int,RECT*,int);
RECT r;
int now=GetGameTime();int elapsed=now>=g_koranSpecialStart?now-g_koranSpecialStart:now-g_koranSpecialStart;int frames=elapsed*60/1000;
switch(actor->step){
case 0:
g_koranAnime=SlgNewAttackFx(actor);
if(g_koranAnime){
SlgSaveAndShowPlane(4,3);
g_koranScroll=0;
if(SlgLoadAttackBgTiled(actor,0,4,256,256,4,4)){
g_koranScroll=StartPlaneScroll(4,16,16,16,0x7fffffff);
SetPlaneScrollWrap(g_koranScroll,256,256);}
g_koranPicture=0;
g_koranPictureShown=0;
if(SlgLoadAttackBgRect(actor,1,12,&r)){
g_koranPicture=NewSpriteFromSurface(0,0,GetSurface(12),&r,0);
g_koranPictureShown=SlgPutSprite(D_0053C950,g_koranPicture,128,208,4,1,0x1ff,0);}
SlgPickAttackVoice(actor);
SlgPlayAttackVoice();
++actor->step;
return;}
break;
case 1:{
SlgHideDamageMembers((short)g_slgDamageCount);
SlgNewAnimes(g_koranAnime->parts,actor->anime,2);
g_koranAnime->partCount=2;
g_koranAnime->parts[1]->flags=1;
--g_koranAnime->parts[1]->depth;
g_koranAnime->parts[0]->y=0;
g_koranAnime->parts[0]->x=0;
g_koranAnime->parts[0]->flags=1;
*(SlgPoint*)&g_koranAnime->parts[1]->x=*(SlgPoint*)&g_koranAnime->parts[0]->x;
g_koranAnime->parts[0]->handle=SlgPlayAnime(g_koranAnime->images,0,g_koranAnime->parts[0],4);
KoranSpecialScene(actor);
g_koranAnime->field_96=0;
g_koranAnime->field_9E=(short)D_00AF2362;  /* (the rare robot) */
++actor->step;
return;}
case 2:
if(KoranSpecialScene(actor)){
g_koranAnime->wait=96;
g_koranSpecialStart=now;
++actor->step;
return;}
break;
case 3:
KoranSpecialScene(actor);
if(g_koranAnime->wait<=frames){
KoranStartRobos();
g_koranAnime->wait=60;
g_koranSpecialStart=now;
++actor->step;
return;}
break;
case 4:
KoranSpecialScene(actor);
if(g_koranAnime->wait<=frames){
g_koranAnime->field_8D=1;
if(g_koranAnime->field_9E!=0){
g_koranAnime->wait=160;
g_koranSpecialStart=now;
++actor->step;
return;}
g_koranAnime->wait=130;
g_koranSpecialStart=now;
++actor->step;
return;}
break;
case 5:
KoranSpecialScene(actor);
if(g_koranAnime->wait<=frames){
if(g_koranAnime->field_9E!=0){
g_koranAnime->parts[1]->handle=SlgPlayAnime(g_koranAnime->images2,14,g_koranAnime->parts[1],4);
SlgPlayAnimeOnce(&g_koranAnime->parts[1]->handle);
++actor->step;
return;}
actor->step=7;
return;}
break;
case 6:
KoranSpecialScene(actor);
if(IsAnimeFinished(g_koranAnime->parts[1]->handle)){
++actor->step;
return;}
break;
case 7:
KoranSpecialScene(actor);
EndAnimeVar(&g_koranAnime->parts[0]->handle);
EndHandleVar(&g_koranScroll);
RemoveSprBufVar(&g_koranPictureShown);
FreeSpriteVar(&g_koranPicture);
SlgStartFxParts(g_koranAnime->parts,g_koranSpecialEnd,1,actor->facing,g_koranAnime,4);
/* the robots' motion on the map, and their heading, by Kohran's facing */
switch(actor->facing){
case FACING_DOWN_RIGHT:g_koranAnime->field_18=0x60000;g_koranAnime->field_1C=0x30000;g_koranAnime->pattern=0;break;
case FACING_DOWN_LEFT:g_koranAnime->field_18=-0x60000;g_koranAnime->field_1C=0x30000;g_koranAnime->pattern=0x26;break;
case FACING_UP_RIGHT:g_koranAnime->field_18=0x60000;g_koranAnime->field_1C=-0x30000;g_koranAnime->pattern=0x126;break;
case FACING_UP_LEFT:g_koranAnime->field_18=-0x60000;g_koranAnime->field_1C=-0x30000;g_koranAnime->pattern=0x100;break;}
SlgRaiseByCellHeight(&g_koranAnime->target,&actor->x);
SlgMoveAnime(g_koranAnime->parts[0]->handle,target);
SlgShowDamageMembers((short)g_slgDamageCount);
g_koranAnime->field_8D=2;
g_koranAnime->wait=180;
g_koranSpecialStart=now;
++g_koranAnime->field_8C;
++actor->step;
return;
case 8:
KoranSpecialScene(actor);
SlgMoveAnime(g_koranAnime->parts[0]->handle,target);
if(g_koranAnime->wait<=frames)g_koranAnime->field_8D=3;
if(g_koranAnime->field_96==0){
g_koranAnime->parts[1]->depth=-1099;
g_koranAnime->wait=15;
g_koranSpecialStart=now;
++actor->step;
return;}
break;
case 9:
SlgMoveAnime(g_koranAnime->parts[0]->handle,target);
if(g_koranAnime->wait<=frames){
SlgMapPointToScreen(&g_koranAnime->parts[1]->x,&g_slgState.actors[g_slgDamageMembers[0]].x);
g_koranAnime->parts[1]->handle=SlgPlayAnime(g_koranAnime->images2,13,g_koranAnime->parts[1],4);
++actor->step;
return;}
break;
case 10:
SlgMoveAnime(g_koranAnime->parts[0]->handle,target);
if(IsAnimeFinished(g_koranAnime->parts[1]->handle)){
g_koranAnime->wait=30;
g_koranSpecialStart=now;
++actor->step;
return;}
break;
default:
SlgMoveAnime(g_koranAnime->parts[0]->handle,target);
if(g_koranAnime->wait<=frames){
SlgFreeAnimes(g_koranAnime->parts,(int)g_koranAnime->partCount);
SlgFreeAttackFx(g_koranAnime);
func_0046BBA0();
SlgSetActorState(actor,7);}
break;
}}

/* The special's scene, a step a call (anime->field_8C): the screen darkens; (2: until the special moves it on) the
   map's units back. Returns 1 when a step is done. */
int KoranSpecialScene(SlgActor* actor) {
 int SlgFadeFromBlack(...), SlgIsFadeDone(...), func_0046BBA0(...);
 extern unsigned short g_slgFlags;
 int now=GetGameTime();
 SlgAttackAnime* g=g_koranAnime;
 switch(g->field_8C) {
 case 0:
   g_slgFlags&=0xfff9;
   g->wait=30;
   SlgFadeFromBlack(30);
   g_koranSceneStart=now;
   goto next;
 case 1:
   if(SlgIsFadeDone()) {
 next:
     g_koranAnime->field_8C++;
   }
   break;
 case 2:
   return 1;
 case 3:
   *(unsigned char*)&g_slgFlags|=6;
   func_0046BBA0();
   g_koranAnime->field_8C++;
   return 1;
 default:
   return 1;
 }
 return 0;
}

/* Starts the eight robots ("Koran::Robo%d"). */
void KoranStartRobos()
{
  SlgTask* SlgStartAnimeDataTask(...); void KoranRobo(SlgTask*);
  char buffer[256];
  int (__cdecl *format)(char*,const char*,...) = wsprintfA;     /* (called through a pointer: as the game's) */
  for (int i = 0; i < 8; ++i) {
    format(buffer, "Koran::Robo%d", i);
    SlgTask* p = SlgStartAnimeDataTask(KoranRobo, 0x68, buffer);
    if (!p) return;
    p->field_10s = i;
  }
}
/* A robot (task->field_10s its number; see KoranRoboState). */
void KoranRobo(SlgTask* task)
{



  extern SlgActor* g_slgAttacker;

  int StartMotion(...),SetHandleAutoClear(...),SlgMoveAnime(...),SlgScaleAnime(...),EndHandleVar(...),SlgSin(...),IsAnimeFinished(...),EndAnimeVar(...),SetMotionVelLimits(...),SlgPlayAnimeOnce(...),SlgClearPlane(...),SlgRestorePlanes(...),SlgRaiseByCellHeight(...),SlgMapToScreen(...),SlgAtan2(...),SlgIsOnScreen(...);
  SlgTask* SlgStartAnimeDataTask(...);
  void KoranSurprise(SlgTask*),KoranTakari(SlgTask*),KoranRoboEnd(SlgTask*);
  int KoranAccelFor(int,int,int);
  void SlgStartFxPart(SlgAnime*,void*,signed char,SlgAttackAnime*,int);
  void SlgRotatePoint(int*,short);
  int SlgTurnDirection(short,short);
  int SlgRand27();
  void SlgVectorFromAngle(SlgPoint*,int,unsigned short);
  int* anime;
  KoranRoboState* r;
  KoranRoboState* other;
  int random;
  int handle;
  unsigned short angle;
  short turn;
  int now;
  int dx,dy;
  int elapsed;
  SlgPoint delta;
  int value;
  int distance;
  SlgAnime* s;
  SlgAnime* o;
  int frames;
  int deltaX,deltaY;
  SlgPoint *scale;
  int frame;
  SlgPoint limits;
  SlgPoint point;
  SlgPoint origin;
  char name[256];

  r = (KoranRoboState*)task->data[0];
  origin.x = 0;
  origin.y = 0;
  s = r->sprite;
  now = GetGameTime();
  elapsed = now >= r->time ? now - r->time : now - r->time;
  elapsed *= 60;
  frames=elapsed/1000;
  turn = (short)frames;
  switch(task->state) {
  case 0:
    r->dest.x = (int)g_koranRoboFrom[task->field_10s].x << 16;
    r->dest.y = (int)g_koranRoboFrom[task->field_10s].y << 16;
    s->x = -0x200000;
    s->y = -0x800000;
    s->flags = 1;
    {int* reset=&r->accel.x; *reset=0;}   /* (through a pointer: as the game's) */
    value = (r->dest.x + 0x200000) / 30;
    r->v.y = -0x140000;
    r->v.x = value;
    value = KoranAccelFor(-0x140000,0x800000 + r->dest.y,30);
    r->accel.y = value;
    r->frames = 30;
    r->scale.y = 0x10000;
    r->scale.x = 0x10000;
    r->pos.x = (g_koranRoboScales[task->field_10s] - 0x10000) / 30;
    if ((task->field_10s == 0) && (g_koranAnime->field_9E != 0)) {
      handle = SlgPlayAnime(g_koranAnime->images2,9,s,4);
    }
    else {
      handle = SlgPlayAnime(g_koranAnime->images2,1,s,4);
    }
    s->handle = handle;
    s->depth = g_koranAnime->parts[0]->depth - 1;
    handle = StartMotion(&s->x,&r->v,&r->accel,(int)r->frames);
    r->motion = handle;
    SetHandleAutoClear(&r->motion);
    handle = StartMotion(&r->scale,&r->pos,0,0);
    r->scaleMotion = handle;
    g_koranAnime->field_96 = g_koranAnime->field_96 + 1;
    task->state = task->state + 1;
    return;
  case 1:
    r->scale.y = r->scale.x;
    SlgMoveAnime(s->handle,&s->x);
    SlgScaleAnime(s->handle,&r->scale);
    if (r->motion == 0) {
      EndHandleVar(&r->scaleMotion);
      r->pos.y = s->y;
      r->angle = 0;
      value = g_koranRoboScales[task->field_10s];
      r->time = now;
      r->scale.y = value;
      r->scale.x = value;
      task->state = task->state + 1;
      return;
    }
    break;
  case 2:
    angle = (frames * 16) & 0x1ff;
    r->angle = angle;
    value = SlgSin((short)angle);
    s->y = value * 16 + r->pos.y;
    anime = &s->handle;
    SlgMoveAnime(s->handle,&s->x);
    SlgScaleAnime(*anime,&r->scale);
    value = IsAnimeFinished(*anime);
    if (value != 0) {
      if ((task->field_10s == 0) && (g_koranAnime->field_9E != 0)) {
        EndAnimeVar(anime);
        handle = SlgPlayAnime(g_koranAnime->images2,4,s,4);
      }
      else {
        EndAnimeVar(anime);
        handle = SlgPlayAnime(g_koranAnime->images2,2,s,4);
      }
      *anime = handle;
      task->state = task->state + 1;
      return;
    }
    break;
  case 3:
    angle = (frames * 16) & 0x1ff;
    r->angle = angle;
    value = SlgSin((short)angle);
    s->y = value * 16 + r->pos.y;
    SlgMoveAnime(s->handle,&s->x);
    SlgScaleAnime(s->handle,&r->scale);
    if (g_koranAnime->field_8D == '\x01') {
      r->accel.x = 0x10000;
      r->accel.y = 0x8000;
      if ((task->field_10s == 0) && (g_koranAnime->field_9E != 0)) {
        r->frames = 40;
        r->time = now;
        r->v.y = 0;
        r->v.x = 0;
        task->state = task->state + 1;
        return;
      }
      r->v.x = 0;
      frames = SlgRand27();
      r->v.y = (frames & 7) << 16;
      frames = SlgRand27();
      if ((frames & 1) != 0) {
        r->v.y = -r->v.y;
      }
      task->state = 6;
      handle = StartMotion(&s->x,&r->v,&r->accel,0);
      r->motion = handle;
      limits.x = 0xc0000;
      limits.y = 0x60000;
      SetMotionVelLimits(r->motion,&origin,&limits);
      return;
    }
    break;
  case 4:
    r->angle = (frames * 16) & 0x1ff;
    value = SlgSin(r->angle);
    s->y = value * 16 + r->pos.y;
    SlgMoveAnime(s->handle,&s->x);
    scale=&r->scale;
    SlgScaleAnime(s->handle,scale);
    if ((int)r->frames <= (int)frames) {
      SlgTask* surprise = SlgStartAnimeDataTask(&KoranSurprise,0xc,"Koran::Robo Bikkuri");
      if (surprise != 0) {
        r = (KoranRoboState*)surprise->data[0];    /* (the surprise's data: its sprite, then its scale) */
        other=r;
        o = other->sprite;
        *(SlgPoint*)&o->x=*(SlgPoint*)&s->x;
        other->sprite->depth = s->depth - 1;
        other->scale=*scale;
        other->sprite->flags = 1;
        handle = SlgPlayAnime(g_koranAnime->images2,10,other->sprite,4);
        other->sprite->handle = handle;
        SlgPlayAnimeOnce(&other->sprite->handle);
        g_koranAnime->field_9C = 1;
      } else { g_koranAnime->field_9C=0; }
      PauseAnime(s->handle,1);
      task->state = task->state + 1;
      return;
    }
    break;
  case 5:
    SlgMoveAnime(s->handle,&s->x);
    SlgScaleAnime(s->handle,&r->scale);
    if (g_koranAnime->field_9C == 0) {
      value = StartMotion(&s->x,&r->v,&r->accel,0);
      r->motion = value;
      limits.x = 0x180000;
      limits.y = 0xc0000;
      SetMotionVelLimits(r->motion,&origin,&limits);
      s->flags = 0;
      task->state = task->state + 1;
      return;
    }
    break;
  case 6:
    SlgMoveAnime(s->handle,&s->x);
    SlgScaleAnime(s->handle,&r->scale);
    if (g_koranAnime->field_8D == '\x02') {
      SlgClearPlane(4);
      SlgRestorePlanes();
      EndAnimeVar(&s->handle);
      EndHandleVar(&r->motion);
      SlgStartFxPart(s,g_koranRoboAnimes,g_slgAttacker->facing,g_koranAnime,4);
      s->depth = -1099;
      int* pos = &r->pos.x;
      r->pos.x = (int)g_koranRoboFrom[task->field_10s].x << 16;
      r->pos.y = (int)g_koranRoboFrom[task->field_10s].y << 16;
      r->pos.x >>= 1; r->pos.y >>= 1;
      SlgRotatePoint(pos,g_koranAnime->pattern);
      SlgRaiseByCellHeight(&point,&g_slgAttacker->x);
      r->pos.x += point.x; r->pos.y += point.y;
      r->dest.x = (int)g_koranRoboAt[task->field_10s].x << 16;

      r->dest.y = (int)g_koranRoboAt[task->field_10s].y << 16;
      SlgRaiseByCellHeight(&point,&g_slgState.actors[g_slgDamageMembers[0]].x);
      r->dest.x = r->dest.x + point.x;
      r->dest.y = r->dest.y + point.y;
      r->start=r->pos;
      r->posH = 4;
      r->posW = 4;
      r->destH = 4;
      r->destW = 4;
      r->v=*(SlgPoint*)&g_koranAnime->field_18;
      r->frames = 30;
      r->time = now;
      task->state = task->state + 1;
      return;
    }
    break;
  case 7:
    if ((int)r->frames <= frames) {
    deltaX=r->dest.x-r->pos.x;
    deltaY=r->dest.y-r->pos.y;
    dy=(short)(deltaY>>16);
    dx=(short)(deltaX>>16);
    distance=(int)(sqrt((double)(dy*dy+dx*dx))*65536.0);
    r->frames=distance/0x60000;
    r->start=r->pos;
    r->time = now;
    value = SlgAtan2(deltaY,deltaX);
    r->angle = (short)value;
    SlgVectorFromAngle(&r->v,0x60000,value);
    task->state = task->state + 1;
    return;
    }
    else {
      r->pos.x = r->v.x * frames + r->start.x;
      r->pos.y = r->v.y * frames + r->start.y;
      SlgMapToScreen(&s->x,&r->pos);
      SlgMoveAnime(s->handle,&s->x);
      return;
    }
  case 8:
    if ((int)r->frames <= (int)frames) {
      r->pos.x = r->dest.x;
      r->pos.y = r->dest.y;
    } else {
      r->pos.x = r->v.x * frames + r->start.x;
      r->pos.y = r->v.y * frames + r->start.y;
    }
    SlgMapToScreen(&s->x,&r->pos);
    SlgMoveAnime(s->handle,&s->x);
    if ((int)r->frames <= (int)frames) {
      frames = SlgRand27();
      if (frames & 1) {
        r->v.x = 0;
        r->v.y = 0x30000;
      } else {
        r->v.x = 0x30000;
        r->v.y = 0;
      }
      random = SlgRand27();
      r->start.x = r->pos.x;
      r->frames = (random & 7) + 1;
      r->count = 0;
      r->start.y = r->pos.y;
      r->startAngle = r->angle;
      r->time = now;
      wsprintfA(name,"Koran::Takari%d",(int)task->field_10s);
      SlgStartAnimeTask(&KoranTakari,name);
      task->state = task->state + 1;
      return;
    }
    break;
  case 9:
    if ((task->field_10s == 0) && (g_koranAnime->field_9E != 0)) {
      value = SlgAtan2(r->dest.y - r->pos.y,r->dest.x - r->pos.x);
      turn = SlgTurnDirection(value,r->angle);
      random = SlgRand27();
      random = (short)(((random & 7) + 16) * turn + r->angle) & 0x1ff;
      r->angle = random;
      SlgVectorFromAngle(&r->v,((SlgRand27() & 1) + 2) * 0x60000,random);
      r->pos.x = r->pos.x + r->v.x;
      r->pos.y = r->pos.y + r->v.y;
    }
    else if (r->count == 0) {
      if (frames & 1) {
        r->pos.x = r->start.x + r->v.x;
        r->pos.y = r->start.y + r->v.y;
      } else {
        r->pos.x = r->start.x - r->v.x;
        r->pos.y = r->start.y - r->v.y;
      }
      if ((int)r->frames <= (int)frames) {
        random = SlgRand27();
        r->time = now;
        r->count = (random & 7) + 1;
      }
    }
    else if ((int)r->count <= (int)frames) {
      random = SlgRand27();
      r->count = 0;
      r->frames = (random & 7) + 1;
      r->time = now;
    }
    scale = &r->pos;
    SlgMapToScreen(&s->x,scale);
    SlgMoveAnime(s->handle,&s->x);
    if (g_koranAnime->field_8D == '\x03') {
      if ((task->field_10s == 0) && (g_koranAnime->field_9E != 0)) {
        r->angle = SlgAtan2(g_koranAnime->target.y - r->pos.y,
                               g_koranAnime->target.x - scale->x);
        r->dest=g_koranAnime->target;
        r->destH = 8; r->destW = 8;
        delta.x=r->dest.x-r->pos.x;delta.y=r->dest.y-r->pos.y;
        dx=(short)(delta.x>>16);dy=(short)(delta.y>>16);
        distance=(int)(sqrt((double)(dx*dx+dy*dy))*65536.0);
        r->frames2=distance/0x60000;
        r->start2=r->pos;
        r->time2 = now;
        s->userState = 0;
      }
      else {
        r->angle = SlgAtan2((int)g_koranRoboAt[task->field_10s].y << 16,
                               (int)g_koranRoboAt[task->field_10s].x << 16);
      }
      SlgVectorFromAngle(&r->v,0xc0000,r->angle);
      r->frames = 10;
      r->start=r->pos;
      r->time = now;
      r->shown = 1;
      r->count = 0;
      task->state = task->state + 1;
      return;
    }
    break;
  default:
    if ((task->field_10s == 0) && (g_koranAnime->field_9E != 0)) {
      switch(s->userState) {
      case 1:
        r->angle = r->startAngle;
        r->pos.x = r->start2.x;
        r->pos.y = r->start2.y;
        s->wait = r->heading;
        for (frame = 0; frame < (int)frames; frame++) {
          turn = SlgTurnDirection(r->angle,s->wait);
          if (turn == 0) {
            r->start2.x = r->pos.x;
            r->start2.y = r->pos.y;
            r->time2 = now;
            s->userState++;
            break;
          }
          angle = (short)(turn * 16 + s->wait) & 0x1ff;
          s->wait = angle;
          SlgVectorFromAngle(&r->v,0xc0000,angle);
        }
        break;
      case 0:
        frame = ((now >= r->time2 ? now-r->time2 : now-r->time2) * 60) / 1000;
        if (r->frames2 <= frame) {
          if ((r->angle <= 0x80) || (0x180 <= r->angle)) {
            s->wait = 0x140;
          }
          else {
            s->wait = 0x1c0;
          }
          r->heading = s->wait;
          SlgVectorFromAngle(&r->v,0x180000,s->wait);
          r->startAngle = r->angle;
          r->start2=r->pos;
          r->time2 = now;
          s->userState++;
        }
        break;
      }
      r->pos.x = r->v.x * frame + r->start2.x;
      r->pos.y = r->v.y * frame + r->start2.y;
    }
    else {
      r->pos.x = r->v.x * frames + r->start.x;
      r->pos.y = r->v.y * frames + r->start.y;
    }
    if (r->shown != 0) {
      SlgMapToScreen(&s->x,&r->pos);
      SlgMoveAnime(s->handle,&s->x);
    }
    if ((int)r->frames <= (int)frames) {
      r->shown ^= 1;
      if (r->shown != 0) {
        r->frames = 1;
        r->start=r->pos;
        r->time = now;
      }
      else {
        r->frames = r->count >> 1;
        r->start.x = r->pos.x;
        r->start.y = r->pos.y;
        r->time = now;
        if (++r->count >= 20) {
          KoranRoboEnd(task);

        }
      }
    }
    else if (SlgIsOnScreen((int)(short)(s->x >> 16),
                            (int)(short)(s->y >> 16)) == 0) {
      KoranRoboEnd(task);
    }
  }
  return;
}
/* The acceleration that takes a motion from speed v over distance d in n frames. */
int KoranAccelFor(int v, int d, int n)
{
  return ((d - v * n) * 2) / (n * n);
}

/* Ends a robot: its animation, its task (counted in anime->field_96). */
void KoranRoboEnd(SlgTask* task)
{
  int EndAnimeVar(...);

  int SlgEndAnimeDataTask(...);
  EndAnimeVar(&((KoranRoboState*)task->data[0])->sprite->handle);
  g_koranAnime->field_96 = g_koranAnime->field_96 + -1;
  SlgEndAnimeDataTask(task);
  return;
}

/* The surprise mark over a robot ("Koran::Robo Bikkuri"): until its animation ends (anime->field_9C 0). */
void KoranSurprise(SlgTask* task){int SlgEndAnimeDataTask(...);if((*(SlgAnime**)task->data[0])->handle==0){--g_koranAnime->field_9C;SlgEndAnimeDataTask(task);}}

/* A robot's swarming over the first target ("Koran::Takari%d", SlgTask::data its sprite): one of two animations
   at a random place within 15 pixels of a point 48 up, again and again until the robots go away (anime->field_8D
   3). */
void KoranTakari(SlgTask* task){

int SlgMapPointToScreen(...),SlgMoveAnime(...),IsAnimeFinished(...),EndAnimeVar(...),SlgEndAnimeTask(...),SlgPlayAnime(...);unsigned int SlgRand27();
SlgPoint pos;short id;
SlgAnime* o=(SlgAnime*)task->data[0];
switch(task->state){
case 0:
o->depth=-1098;
task->state++;
case 1:
id=(SlgRand27()&1)?11:12;
SlgRand27();
o->x=(SlgRand27()&0xf)<<16;
if(SlgRand27()&1)o->x=-o->x;
o->y=(SlgRand27()&0xf)<<16;
if(SlgRand27()&1)o->y=-o->y;
o->flags=1;
o->y+=-0x300000;
o->handle=SlgPlayAnime(g_koranAnime->images2,id,o,4);
task->state++;
case 2:
SlgMapPointToScreen(&pos,&g_slgState.actors[g_slgDamageMembers[0]].x);
pos.x+=o->x;
pos.y+=o->y;
SlgMoveAnime(o->handle,&pos);
if(g_koranAnime->field_8D==3){task->state++;return;}
if(IsAnimeFinished(o->handle)){EndAnimeVar(&o->handle);task->state=1;}
break;
default:
SlgMapPointToScreen(&pos,&g_slgState.actors[g_slgDamageMembers[0]].x);
pos.x+=o->x;
pos.y+=o->y;
SlgMoveAnime(o->handle,&pos);
if(IsAnimeFinished(o->handle)){EndAnimeVar(&o->handle);SlgEndAnimeTask(task);}
break;
}}
