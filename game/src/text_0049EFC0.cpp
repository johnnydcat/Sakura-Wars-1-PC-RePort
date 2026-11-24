/* 19 functions from 0x0049EFC0 to 0x004A0E50: one of the game's original objects (Gkanna's two attacks, entry points
   GkannaAttack2 and GkannaAttack; its .data from 0x547B18: animation tables, the attack table, the flight path, then
   its strings). Kanna's Koubu: the second attack (attacks 14, 34, 35) plays its two parts and a hit on every target;
   the first (attack 13) has a normal (and critical) attack, and the special: a charge ("Gkanna::Tame": plates and
   balls thrown up around her, lines flying in to the screen's middle), then a scene of pictures flying across the
   screen, then lines streaking across it while the parts end, the units' palette changing twice
   ("GKanna::unitPalChange"). */
#include "common.h"
#include <windows.h>
#include "slgact.h"

/* The charge's state (SlgTask::data of "Gkanna::Tame", 10 bytes). */
struct GkannaChargeState {
    short field_00;     /* +0x00 */
    short plates;       /* +0x02 the plates still flying */
    short balls;        /* +0x04 the balls still flying */
    short field_06;     /* +0x06 (1, then 2 once the balls start) */
    short pad_08;
};
LAYOUT_CHECK(GkannaChargeState, sizeof(GkannaChargeState) == 10 && OFFSET_IS(GkannaChargeState, balls, 4));

/* A line's state (SlgTask::data of "Gkanna::Line%d", 0x30 bytes): 16.16 from the screen's middle. */
struct GkannaLine {
    SlgPoint pos;       /* +0x00 */
    short z;            /* +0x08 */
    short angle;        /* +0x0A where it came from (0-511) */
    short left, top;    /* +0x0C its bounds, in pixels from pos: where it wraps around the screen */
    short right, bottom; /* +0x10 */
    SlgPoint start;     /* +0x14 where its motion started */
    SlgPoint v;         /* +0x1C a frame */
    int scale;          /* +0x24 */
    int image;          /* +0x28 the sprite it draws */
    int shown;          /* +0x2C its drawn sprite (SlgPutSprite's) */
};
LAYOUT_CHECK(GkannaLine, sizeof(GkannaLine) == 0x30 && OFFSET_IS(GkannaLine, start, 0x14) &&
             OFFSET_IS(GkannaLine, shown, 0x2C));

/* A plate's state (SlgTask::data of "Gkanna::Plate%d", 0x38 bytes, SlgStartAnimeDataTask's: its sprite first). The sprite's
   x is its distance from the centre (anime->target), its y a second distance (unclear) it falls along at the end. */
struct GkannaPlateState {
    SlgAnime* sprite;  /* +0x00 */
    int shape[4];       /* +0x04 SlgZoomAnime's (func_004A0C20 makes them) */
    int shapeScale;     /* +0x14 */
    int speed;          /* +0x18 a frame */
    int accel;          /* +0x1C */
    short* count;       /* +0x20 the charge's count of plates */
    short angle;        /* +0x24 around the centre (0-511) */
    short spin;         /* +0x26 a frame */
    int startX, startY; /* +0x28 where the motion started */
    int startSpeed;     /* +0x30 */
    short startAngle;   /* +0x34 */
    short pad_36;
};
LAYOUT_CHECK(GkannaPlateState, sizeof(GkannaPlateState) == 0x38 && OFFSET_IS(GkannaPlateState, count, 0x20) &&
             OFFSET_IS(GkannaPlateState, startAngle, 0x34));

/* A ball's state (SlgTask::data of "Gkanna::Ball%d", 0x30 bytes): as a plate's, its x and y rise together. */
struct GkannaBallState {
    SlgAnime* sprite;  /* +0x00 */
    int scale[2];       /* +0x04 */
    int scaleBase;      /* +0x0C */
    int speed;          /* +0x10 */
    int accel;          /* +0x14 */
    short* count;       /* +0x18 the charge's count of balls */
    short angle;        /* +0x1C */
    short spin;         /* +0x1E */
    int startX, startY; /* +0x20 */
    int startSpeed;     /* +0x28 */
    short startAngle;   /* +0x2C */
    short pad_2E;
};
LAYOUT_CHECK(GkannaBallState, sizeof(GkannaBallState) == 0x30 && OFFSET_IS(GkannaBallState, count, 0x18) &&
             OFFSET_IS(GkannaBallState, startAngle, 0x2C));

int GkannaSpecialScene(SlgActor* actor);
#include "string.h"
extern signed char g_slgDamageCount;
extern signed char g_slgDamageMembers[];

/* The object's data, in the order the game has it. */
void GkannaNormalAttack(SlgActor* actor, SlgPoint* target);
void GkannaSpecialAttack(SlgActor* actor, SlgPoint* target);
/* the second attack's two parts, by its kind (not critical, critical), then its hits */
char g_gkanna2PartsNormal[8] = {0, 1, 0, 0, 0, 1, 0, 0};
char g_gkanna2PartsCritical[8] = {2, 3, 0, 0, 2, 3, 0, 0};
char g_gkanna2Hit[4] = {4, 5, -1, -1};
char g_gkanna2HitCritical[4] = {6, 7, -1, -1};
/* the attacks, by the attack's kind (normal, special, critical, 3) */
SlgAttackFn g_gkannaAttacks[4] = {GkannaNormalAttack, GkannaSpecialAttack, GkannaNormalAttack, GkannaNormalAttack};
/* the normal attack's two parts, by the kind (normal, critical, the others), then the special's end's */
char g_gkannaPartsNormal[8] = {0, 1, 0, 0, 0, 1, 0, 0};
char g_gkannaPartsCritical[8] = {2, 3, 0, 0, 2, 3, 0, 0};
char g_gkannaPartsOther[8] = {6, 7, 0, 0, 6, 7, 0, 0};
char g_gkannaSpecialEnd[8] = {2, 3, 0, 0, 2, 3, -7, -7};
/* The special scene's flight path (GkannaFlight moves to the next point in .frames frames; .sprite >= 0 changes the
   picture). In pixels on the screen; flag and pal unclear (nothing here reads them). */
struct GkannaPathPoint { short x, y, frames; signed char sprite; char flag; char pal[2]; };
GkannaPathPoint g_gkannaFlightPath[12] = {
    {256, 248, 10, 0, 1, {4, 5}},
    {224, 264, 5, 1, 0, {6, 6}},
    {192, 248, 5, 2, 1, {8, 8}},
    {144, 200, 5, 3, 0, {11, 11}},
    {6, 8, 2, 4, 1, {20, 24}},
    {0, 0, 40, -1, 1, {20, 24}},
    {0, 48, 4, -1, 1, {20, 24}},
    {0, 128, 4, -1, 1, {20, 24}},
    {0, 212, 4, -1, 1, {20, 24}},
    {-16, 48, 2, 5, 0, {23, 27}},
    {0, -16, 60, -1, 0, {23, 27}},
    {-100, -200, 0, -1, 0, {23, 27}},
};
int g_gkanna2Start = 0;
SlgAnime** g_gkanna2Hits = 0;      /* the second attack's hit sprites, one per target */
SlgAttackAnime* g_gkanna2Anime = 0;
int D_00AFAE40[2] = {0}; /* (nothing refers to it by its address) */
int g_gkannaFlightX = 0;            /* where the flight's segment starts */
int g_gkannaFlightY = 0;
int g_gkannaSpecialStart = 0;
int g_gkannaStart = 0;
int g_gkannaPictures[6] = {0};      /* the scene's pictures (sprites of the actor's images 0-5) */
int g_gkannaPictureShown = 0;       /* the one drawn (SlgPutSprite's) */
int g_gkannaBalls = 0;              /* the balls started (their names' numbers) */
int g_gkannaLastPicture = 0;        /* CopySprite of the last picture: drawn fading at the end */
int g_gkannaDot = 0;                /* a 4x4 sprite with a 2x2 dot of colour 0x4040FF: the lines' */
SlgAttackAnime* g_gkannaAnime = 0;
int g_gkannaShrinking = 0;          /* 1 once the picture shrinks */
int g_gkannaPlates = 0;             /* the plates started (their names' numbers) */
int g_gkannaPalNext = 0;            /* set: the palette's change goes on */
int g_gkannaStreak = 0;             /* a picture (the actor's image 6): the larger lines' */
int g_gkannaLines = 0;              /* the lines started (their names' numbers) */
int g_gkannaFadeStart = 0;
int g_gkannaSceneStart = 0;
int D_00AFAEA0[2] = {0}; /* (nothing refers to it by its address) */

void GkannaLineIn(SlgTask* task);
void GkannaLineAcross(SlgTask* task);
void SlgStartDataTask(void (*)(SlgTask*), int, char*);




void GkannaPlate(SlgTask* task);
void GkannaBall(SlgTask* task);
/* A plate's motion starts again from where it is (the next step). */
static inline void GkannaPlateRestart(SlgTask* task, GkannaPlateState* plate, SlgAnime* s)
{
    plate->startX = s->x;
    plate->startY = s->y;
    plate->startAngle = plate->angle;
    plate->startSpeed = plate->speed;
    task->startTime = task->now;
    ++task->state;
}


/* The second attack (attacks 14, 34, 35). */
void GkannaAttack2(SlgActor* actor, SlgPoint* target) {
    void GkannaAttack2Run(SlgActor*, SlgPoint*);
    GkannaAttack2Run(actor, target);
}

/* The second attack: its two parts and a hit on every target; it ends when the parts are over. */
void GkannaAttack2Run(SlgActor* actor, SlgPoint* target) {
int GetGameTime(...);SlgAttackAnime* SlgNewAttackFx(SlgActor*);void SlgNewAnimes(SlgAnime**,SlgAnime*,int);void GkannaStartHits(SlgActor*,char*);void SlgPlayAnimeOnce(int*);void GkannaFreeHits();void SlgFreeAnimes(SlgAnime**,int);void SlgFreeAttackFx(SlgAttackAnime*);void SlgSetActorState(SlgActor*,int);
int SlgStartFxParts(SlgAnime**,void*,int,char,SlgAttackAnime*,int);
short SlgCountFxParts(SlgPoint*,SlgAttackAnime*);


int now=GetGameTime();
int elapsed=now>=g_gkanna2Start?now-g_gkanna2Start:now-g_gkanna2Start;
int frames=elapsed*60/1000;
switch(actor->step){
case 0: g_gkanna2Anime=SlgNewAttackFx(actor);if(g_gkanna2Anime) ++actor->step;break;
case 1:
if(actor->unit.attackKind==ATTACK_CRITICAL){
SlgNewAnimes(g_gkanna2Anime->parts,actor->anime,2);
g_gkanna2Anime->partCount=2;
SlgStartFxParts(g_gkanna2Anime->parts,g_gkanna2PartsCritical,2,actor->facing,g_gkanna2Anime,4);
GkannaStartHits(actor,g_gkanna2HitCritical);
}else{
SlgNewAnimes(g_gkanna2Anime->parts,actor->anime,2);
g_gkanna2Anime->partCount=2;
SlgStartFxParts(g_gkanna2Anime->parts,g_gkanna2PartsNormal,2,actor->facing,g_gkanna2Anime,4);
GkannaStartHits(actor,g_gkanna2Hit);
}
g_gkanna2Anime->parts[1]->flags=1;
SlgPlayAnimeOnce(&g_gkanna2Anime->parts[1]->handle);
++actor->step;
case 2:if(!SlgCountFxParts(target,g_gkanna2Anime)){g_gkanna2Anime->wait=0;g_gkanna2Start=now;++actor->step;}break;
case 3:if(g_gkanna2Anime->wait<=frames){GkannaFreeHits();SlgFreeAnimes(g_gkanna2Anime->parts,(int)g_gkanna2Anime->partCount);SlgFreeAttackFx(g_gkanna2Anime);SlgSetActorState(actor,7);}break;
}
}

/* The second attack's hits: a sprite on every target, playing the hit (by the target's facing). */
void GkannaStartHits(SlgActor* actor,char* hit){
void SlgNewAnimes(SlgAnime**,SlgAnime*,int);void SlgMapPointToScreen(int*,int*);void SlgStartFxPart(SlgAnime*,char*,char,SlgAttackAnime*,int);
g_gkanna2Hits=(SlgAnime**)::operator new(g_slgDamageCount*4);
SlgNewAnimes(g_gkanna2Hits,actor->anime,(int)g_slgDamageCount);
for(int i=0;i<g_slgDamageCount;i++){
SlgActor* t=&g_slgState.actors[g_slgDamageMembers[i]];
SlgMapPointToScreen(&g_gkanna2Hits[i]->x,&t->x);
SlgStartFxPart(g_gkanna2Hits[i],hit,t->facing,g_gkanna2Anime,4);
}
}

/* Frees the second attack's hit sprites. */
void GkannaFreeHits(void)
{
  void SlgFreeAnimes(SlgAnime**,int);
  SlgFreeAnimes(g_gkanna2Hits,(int)g_slgDamageCount);
  ::operator delete((void*)g_gkanna2Hits);
}


/* The attack (attack 13): by its kind. */
void GkannaAttack(SlgActor* actor,SlgPoint* target) {
g_gkannaAttacks[actor->unit.attackKind](actor,target); return;
}

/* The normal (and critical) attack: the two parts; it ends 30 frames after them. */
void GkannaNormalAttack(SlgActor* actor,SlgPoint* target) {
 int GetGameTime(...); SlgAttackAnime* SlgNewAttackFx(SlgActor*); void SlgNewAnimes(SlgAnime**,SlgAnime*,int); int SlgStartFxParts(SlgAnime**,char*,int,char,SlgAttackAnime*,int); void SlgPlayAnimeOnce(int*);
 void SlgFreeAnimes(SlgAnime**,int); void SlgFreeAttackFx(SlgAttackAnime*); void SlgSetActorState(SlgActor*,int); short SlgCountFxParts(SlgPoint*,SlgAttackAnime*);

 int now=GetGameTime();
 int elapsed=now>=g_gkannaStart ? now-g_gkannaStart : now-g_gkannaStart;
 switch(actor->step) {
 case 0: g_gkannaAnime=SlgNewAttackFx(actor); if(g_gkannaAnime) ++actor->step; break;
 case 1:
  g_gkannaAnime->partCount=2;
  SlgNewAnimes(g_gkannaAnime->parts,actor->anime,2);
  if(actor->unit.attackKind==ATTACK_NORMAL) SlgStartFxParts(g_gkannaAnime->parts,g_gkannaPartsNormal,2,actor->facing,g_gkannaAnime,4);
  else if(actor->unit.attackKind==ATTACK_CRITICAL) SlgStartFxParts(g_gkannaAnime->parts,g_gkannaPartsCritical,2,actor->facing,g_gkannaAnime,4);
  else SlgStartFxParts(g_gkannaAnime->parts,g_gkannaPartsOther,2,actor->facing,g_gkannaAnime,4);
  g_gkannaAnime->parts[1]->flags=1;
  SlgPlayAnimeOnce(&g_gkannaAnime->parts[1]->handle);
  ++actor->step;
  break;
 case 2: if(SlgCountFxParts(target,g_gkannaAnime)==0) { g_gkannaAnime->wait=30; g_gkannaStart=now; ++actor->step; } break;
 default: if(g_gkannaAnime->wait<=elapsed*60/1000) { SlgFreeAnimes(g_gkannaAnime->parts,g_gkannaAnime->partCount); SlgFreeAttackFx(g_gkannaAnime); SlgSetActorState(actor,7); } break;
 }
}

/* The special: the map scrolled to the first target, the three parts drawn there; the charge ("Gkanna::Tame") and
   the scene (GkannaSpecialScene, run every frame from here on: anime->field_8C its step, field_8D the lines' kind:
   0 flying in, 1 across, 2 ending), the palette's change; when the parts and the scene are over, the end's parts on
   the target. */
void GkannaSpecialAttack(SlgActor* actor,SlgPoint* target) {
 int GetGameTime(...),SlgSaveAndShowPlane(...),SlgPickAttackVoice(...),SlgPlayAttackVoice(...),SlgRaiseByCellHeight(SlgPoint*,int*),SlgScrollJump(SlgPoint*),SlgScrollStep(...),SlgPlayAnime(int,int,SlgAnime*,int),PauseAnime(...),SlgMoveAnime(int,int*),SlgStartTask(...),SlgStartDataTask(...),StopAnime(int*),SlgScrollToCell(int*),SlgStartFxParts(SlgAnime**,char*,int,char,SlgAttackAnime*,int),SlgPlayAnimeOnce(int*),SlgSetAnimeHandleDepth(...),SlgMapPointToScreen(int*,int*),SlgFreeAnimes(SlgAnime**,int),SlgFreeAttackFx(SlgAttackAnime*),SlgSetActorState(SlgActor*,int);
 SlgAttackAnime* SlgNewAttackFx(SlgActor*); void GkannaLoadPictures(SlgActor*); void SlgNewAnimes(SlgAnime**,SlgAnime*,int); void GkannaPalChange(SlgTask*); void GkannaCharge(SlgTask*); void GkannaStartLine();
 short SlgMoveFxParts(SlgAnime**,short);
 void SlgHideDamageMembers(short),SlgShowDamageMembers(short);
 extern int g_slgTaskOwner; extern SlgActor* g_slgAttacker;

 int now=GetGameTime();
 int elapsed=(now>=g_gkannaSpecialStart ? now-g_gkannaSpecialStart : now-g_gkannaSpecialStart)*60/1000;
 SlgPoint pt;
 switch(actor->step) {
 case 0:
  g_gkannaAnime=SlgNewAttackFx(actor);
  if(g_gkannaAnime){SlgSaveAndShowPlane(4,2);GkannaLoadPictures(actor);SlgPickAttackVoice(actor);SlgPlayAttackVoice();++actor->step;}
  return;
 case 1:
  g_gkannaLines=0;
  SlgNewAnimes(g_gkannaAnime->parts,actor->anime,3);
  g_gkannaAnime->partCount=3;
  if(g_slgDamageCount){
   SlgRaiseByCellHeight(&pt,&g_slgState.actors[g_slgDamageMembers[0]].x);
   pt.x-=0x800000;pt.y-=0x400000;
   SlgScrollJump(&pt);
   SlgScrollStep(&g_slgState);
   g_gkannaAnime->parts[0]->depth=g_slgState.actors[g_slgDamageMembers[0]].anime->depth+2;
   g_gkannaAnime->parts[1]->depth=g_slgState.actors[g_slgDamageMembers[0]].anime->depth+1;
   g_gkannaAnime->parts[2]->depth=g_slgState.actors[g_slgDamageMembers[0]].anime->depth-1;
   SlgHideDamageMembers(g_slgDamageCount);
  }
  g_gkannaAnime->parts[2]->flags=1;
  g_gkannaAnime->parts[1]->flags=1;
  g_gkannaAnime->parts[0]->flags=1;
  pt.y=0;pt.x=0;
  *(SlgPoint*)&g_gkannaAnime->parts[2]->x=pt;
  *(SlgPoint*)&g_gkannaAnime->parts[1]->x=*(SlgPoint*)&g_gkannaAnime->parts[2]->x;
  *(SlgPoint*)&g_gkannaAnime->parts[0]->x=*(SlgPoint*)&g_gkannaAnime->parts[1]->x;
  g_gkannaAnime->target.x=-0x3c0000;     /* the plates' and balls' centre: (-60, -34) from the middle */
  g_gkannaAnime->target.y=-0x220000;
  SlgPlayAnime(g_gkannaAnime->images,0,g_gkannaAnime->parts[0],4);
  PauseAnime(g_gkannaAnime->parts[0]->handle,1);
  GkannaSpecialScene(actor);
  SlgMoveAnime(g_gkannaAnime->parts[0]->handle,&pt.x);
  SlgStartTask(g_slgTaskOwner,GkannaPalChange,"GKanna::unitPalChange");
  ++actor->step;
  return;
 case 2:
  SlgMoveAnime(g_gkannaAnime->parts[0]->handle,&g_gkannaAnime->parts[0]->x);
  if(GkannaSpecialScene(actor)){
   SlgStartDataTask(GkannaCharge,10,"Gkanna::Tame");
   PauseAnime(g_gkannaAnime->parts[0]->handle,0);
   SlgPlayAnime(g_gkannaAnime->images2,0,g_gkannaAnime->parts[1],4);
   SlgPlayAnime(g_gkannaAnime->images2,1,g_gkannaAnime->parts[2],4);
   ++actor->step;
  }
  return;
 case 3:
  SlgMoveAnime(g_gkannaAnime->parts[0]->handle,&g_gkannaAnime->parts[0]->x);
  if(GkannaSpecialScene(actor)){
   g_gkannaAnime->field_96=60;
   g_gkannaSpecialStart=now;
   ++actor->step;
  }
  return;
 case 4:
  GkannaSpecialScene(actor);
  if(g_gkannaAnime->field_96<=elapsed){
   g_gkannaAnime->field_8D=1;
   g_gkannaAnime->field_96=30;
   g_gkannaSpecialStart=now;
   ++actor->step;
  }
  return;
 case 5:
  GkannaSpecialScene(actor);
  GkannaStartLine();
  if(g_gkannaAnime->field_96<=elapsed) ++actor->step;
  return;
 case 6:{
  int sceneOver=GkannaSpecialScene(actor);
  if(SlgMoveFxParts(g_gkannaAnime->parts,g_gkannaAnime->partCount)==0&&sceneOver){
   StopAnime(&g_gkannaAnime->parts[0]->handle);
   StopAnime(&g_gkannaAnime->parts[1]->handle);
   StopAnime(&g_gkannaAnime->parts[2]->handle);
   if(g_slgDamageCount){
    int i;
    SlgScrollToCell(&g_slgAttacker->x);
    i=16;
    do SlgScrollStep(&g_slgState); while(--i);
    g_gkannaAnime->parts[1]->depth=g_slgAttacker->anime->depth;
    g_gkannaAnime->parts[0]->depth=g_gkannaAnime->parts[1]->depth;
    SlgShowDamageMembers(g_slgDamageCount);
   }
   SlgStartFxParts(g_gkannaAnime->parts,g_gkannaSpecialEnd,2,actor->facing,g_gkannaAnime,4);
   SlgPlayAnimeOnce(&g_gkannaAnime->parts[1]->handle);
   ++g_gkannaAnime->field_8C;
   g_gkannaAnime->field_8D=2;
   ++actor->step;
  }
  return;}
 default:
  GkannaSpecialScene(actor);
  g_gkannaAnime->parts[0]->depth=g_slgAttacker->anime->depth;
  g_gkannaAnime->parts[1]->depth=-1099;
  SlgSetAnimeHandleDepth(g_gkannaAnime->parts[1]->handle,(int)g_gkannaAnime->parts[1]->depth);
  *(SlgPoint*)&g_gkannaAnime->parts[0]->x=*target;
  if(g_slgDamageCount) SlgMapPointToScreen(&g_gkannaAnime->parts[1]->x,&g_slgState.actors[g_slgDamageMembers[0]].x);
  else *(SlgPoint*)&g_gkannaAnime->parts[1]->x=*target;
  if(SlgMoveFxParts(g_gkannaAnime->parts,2)==0){
   SlgFreeAnimes(g_gkannaAnime->parts,(int)g_gkannaAnime->partCount);
   SlgFreeAttackFx(g_gkannaAnime);
   SlgSetActorState(actor,7);
  }
  return;
 }
}

/* Loads the special's pictures as sprites: the actor's image 6 (the larger lines'), the dot, images 0-5 (the
   scene's). */
void GkannaLoadPictures(SlgActor* actor) {
int SlgLoadAttackBgRect(...),GetSurface(...),NewSpriteFromSurface(...),ClearSurfaceRect(...),PaintRect(...),CopySprite(...);
RECT a,b;
g_gkannaStreak=0;
if(SlgLoadAttackBgRect(actor,6,12,&a)) g_gkannaStreak=NewSpriteFromSurface(0,0,GetSurface(12),&a,0);
SetRect(&a,0,0,4,4);
ClearSurfaceRect(12,a,1);
SetRect(&b,0,0,2,2);
PaintRect(12,0x4040FF,b,0);
g_gkannaDot=NewSpriteFromSurface(0,0,GetSurface(12),&a,0);
int i=0; int *q=g_gkannaPictures;
do {
*q=0;
if(SlgLoadAttackBgRect(actor,i,12,&a)) *q=NewSpriteFromSurface(0,0,GetSurface(12),&a,0);
++q; ++i;
}while((int)q<(int)&g_gkannaPictureShown);   /* (up to the next global, a signed comparison: as the game's) */
g_gkannaLastPicture=CopySprite(g_gkannaPictures[g_gkannaFlightPath[9].sprite],0);
}

/* The special's scene, a step a call (anime->field_8C): the screen darkens (SlgFadeFromBlack, SlgIsFadeDone), after
   182 frames the palette changes, then the pictures fly along g_gkannaFlightPath (GkannaFlight), the last one
   shrinking; then the screen comes back and the pictures are freed. Returns nonzero when a step is done (1 from
   step 6 on). */
int GkannaSpecialScene(SlgActor* actor){
int GetGameTime(...),SlgFadeFromBlack(...),SlgIsFadeDone(...),SlgFxDiv(int,int),SetSprBufScale(...),SlgFadeToBlack(...),RemoveSprBufVar(...),FreeSpriteVar(...),func_0046BBA0(...),SlgRestorePlanes(...);
void GkannaFlight();

extern unsigned short g_slgFlags;
int now=GetGameTime();
int t=(now>=g_gkannaSceneStart?now-g_gkannaSceneStart:now-g_gkannaSceneStart)*60/1000;
int r=1;
switch(g_gkannaAnime->field_8C){
case 0:
g_slgFlags&=0xfff9;
SlgFadeFromBlack(30);
g_gkannaAnime->wait=30;
g_gkannaAnime->pattern=0;       /* (the flight's point) */
++g_gkannaAnime->field_8C;
g_gkannaShrinking=0;
return 0;
case 1:
if(SlgIsFadeDone()){
g_gkannaSceneStart=now;
g_gkannaAnime->wait=182;
++g_gkannaAnime->field_8C;
case 6:
return r;
}
return 0;
case 2:
if(g_gkannaAnime->wait<=t){
g_gkannaPalNext=1;
g_gkannaAnime->wait=20;
g_gkannaSceneStart=now;
++g_gkannaAnime->field_8C;
return r;
}
return 0;
case 3:
if(g_gkannaAnime->wait<=t){
g_gkannaPictureShown=0;
g_gkannaAnime->wait=g_gkannaFlightPath[0].frames;
g_gkannaAnime->start=now;            /* (the flight point's time) */
g_gkannaAnime->field_20[2]=0x10000;             /* (the picture's scale) */
break;
}
return 0;
case 4:
GkannaFlight();
if(g_gkannaAnime->pattern>9){
if(g_gkannaShrinking==0){g_gkannaShrinking=1;g_gkannaSceneStart=now;t=0;}
g_gkannaAnime->field_20[2]=0x10000-t*0x7ae;
if(g_gkannaAnime->field_20[2]<0x1999)g_gkannaAnime->field_20[2]=0x1999;
int scale=SlgFxDiv(g_gkannaAnime->field_20[2],0x10000);
SetSprBufScale(g_gkannaPictureShown,scale,scale);
}
if(g_gkannaAnime->wait==0){
SlgFadeToBlack(30);
g_gkannaAnime->wait=30;
g_gkannaSceneStart=now;
break;
}
return 0;
case 5:
if(g_gkannaAnime->wait<=t){
++g_gkannaAnime->field_8C;
return 0;
}
return 0;
case 7:
RemoveSprBufVar(&g_gkannaPictureShown);
FreeSpriteVar(&g_gkannaDot);
FreeSpriteVar(&g_gkannaStreak);
{int* p=g_gkannaPictures;do{FreeSpriteVar(p);++p;}while((int)p<(int)&g_gkannaPictureShown);}
FreeSpriteVar(&g_gkannaLastPicture);
g_slgFlags|=6;
func_0046BBA0();
SlgRestorePlanes();
SlgFadeFromBlack(4);
break;
default:return 1;
}
++g_gkannaAnime->field_8C;
return 0;
}

/* The scene's flight: at each point of g_gkannaFlightPath the picture changes (when the point says) and moves on to
   the next in its frames; the pictures fade in from the second point, the last fades out from the tenth. */
void GkannaFlight(void) {
int GetGameTime(...),SetSprBufPos(...),RemoveSprBufVar(...),SlgPutSprite(...),GetSpriteSurface(...),DrawSpriteEx(...),SetSprBufAlpha(...);

extern char D_0053C950;
int now=GetGameTime();
int start=g_gkannaAnime->start;
int t=(now>=start?now-start:now-start)*60/1000;
/* (field_20[6], [7]: the picture's place; [8], [9]: its motion a frame; pattern: the point it is at) */
if(g_gkannaAnime->wait<=t){
if(g_gkannaFlightPath[g_gkannaAnime->pattern].sprite>=0){
RemoveSprBufVar(&g_gkannaPictureShown);
g_gkannaPictureShown=SlgPutSprite(&D_0053C950,g_gkannaPictures[g_gkannaFlightPath[g_gkannaAnime->pattern].sprite],0,0,4,0,511,0);
}
++g_gkannaAnime->pattern;
g_gkannaAnime->field_20[6]=g_gkannaFlightPath[g_gkannaAnime->pattern].x<<16;
g_gkannaAnime->field_20[7]=g_gkannaFlightPath[g_gkannaAnime->pattern].y<<16;
g_gkannaFlightX=g_gkannaAnime->field_20[6];
g_gkannaFlightY=g_gkannaAnime->field_20[7];
SetSprBufPos(g_gkannaPictureShown,(int)(short)(g_gkannaAnime->field_20[6]>>16),(int)(short)(g_gkannaAnime->field_20[7]>>16));
g_gkannaAnime->wait=g_gkannaFlightPath[g_gkannaAnime->pattern].frames;
g_gkannaAnime->start=now;
if(g_gkannaAnime->wait){
g_gkannaAnime->field_20[8]=((g_gkannaFlightPath[g_gkannaAnime->pattern+1].x<<16)-g_gkannaAnime->field_20[6])/g_gkannaAnime->wait;
g_gkannaAnime->field_20[9]=((g_gkannaFlightPath[g_gkannaAnime->pattern+1].y<<16)-g_gkannaAnime->field_20[7])/g_gkannaAnime->wait;
}else{
g_gkannaAnime->field_20[9]=0;
g_gkannaAnime->field_20[8]=0;
}
if(g_gkannaAnime->pattern==1)g_gkannaFadeStart=now;
else if(g_gkannaAnime->pattern==10){g_gkannaPalNext=1;g_gkannaFadeStart=now;}
}else{
g_gkannaAnime->field_20[6]=g_gkannaAnime->field_20[8]*t+g_gkannaFlightX;
g_gkannaAnime->field_20[7]=g_gkannaAnime->field_20[9]*t+g_gkannaFlightY;
SetSprBufPos(g_gkannaPictureShown,(int)(short)(g_gkannaAnime->field_20[6]>>16),(int)(short)(g_gkannaAnime->field_20[7]>>16));
}
t=now>=g_gkannaFadeStart?now-g_gkannaFadeStart:now-g_gkannaFadeStart;
t=t*60/1000;
if(g_gkannaAnime->pattern>=10){
if(t<=30){
DrawSpriteEx(g_gkannaLastPicture,0,0,GetSpriteSurface(g_gkannaPictures[g_gkannaFlightPath[9].sprite]),0,0,0,65536,65536,0,0,0,0,(30-t)*256/30+0x20000);
}else RemoveSprBufVar(&g_gkannaPictureShown);
}else if(g_gkannaAnime->pattern>=1){
if(t<=60)SetSprBufAlpha(g_gkannaPictureShown,t*256/60+0x20000);
else SetSprBufAlpha(g_gkannaPictureShown,256);
}
}

/* The units' palette change ("GKanna::unitPalChange"): at the scene's signal it goes over 60 frames, at the next it
   comes back over 30 (SlgSetAnimeAlpha on the first part; unclear what the values are). */
void GkannaPalChange(SlgTask* task){
int SlgSetAnimeAlpha(...);void SlgEndTask(SlgTask*);
char state=task->state;
switch(state){
case 0:if(g_gkannaPalNext){g_gkannaPalNext=0;task->startTime=task->now;++task->state;}break;
case 1:if(task->frames>=60){task->frames=60;task->state=state+1;}SlgSetAnimeAlpha(g_gkannaAnime->parts[0],(unsigned)(task->frames*102)/60+0x40000);break;
case 2:if(g_gkannaPalNext){g_gkannaPalNext=0;task->startTime=task->now;++task->state;}break;
case 3:{unsigned v=(3060U-task->frames*102)/30+0x40000;if(task->frames>=30){v=256;task->state=state+1;}SlgSetAnimeAlpha(g_gkannaAnime->parts[0],v);break;}
default:SlgEndTask(task);
}
}

/* Starts a line ("Gkanna::Line%d"): flying in to the middle, or (anime->field_8D) across the screen. */
void GkannaStartLine()
{
 char buf[256];
 wsprintfA(buf, "Gkanna::Line%d", g_gkannaLines);
 g_gkannaLines++;
 if (g_gkannaAnime->field_8D == 0)
  SlgStartDataTask(GkannaLineIn, 0x30, buf);
 else
  SlgStartDataTask(GkannaLineAcross, 0x30, buf);
}

/* A line flying in: from 320 pixels away in a random direction to the screen's middle (until a coordinate changes
   sign), drawn just over the first part. */
void GkannaLineIn(SlgTask* task){
int SlgRand27(...);int SlgVectorFromAngle(SlgPoint*,int,short);int SlgPutSprite(...);int SetSprBufPos(...);int SetRedraw(...);void GkannaLineEnd(SlgTask*);
extern char D_0053C950;
GkannaLine* line=(GkannaLine*)task->data[0];
switch(task->state){
case 0:{
line->z=g_gkannaAnime->parts[0]->depth+1;
line->bottom=0;line->right=0;line->top=0;line->left=0;
short angle=SlgRand27()&511;
SlgVectorFromAngle(&line->pos,0x1400000,angle);
angle+=256;
SlgVectorFromAngle(&line->v,0x100000,angle);
line->start.x=line->pos.x;line->angle=angle;line->start.y=line->pos.y;
++task->state;task->startTime=task->now;
line->image=g_gkannaDot;
line->shown=SlgPutSprite(&D_0053C950,g_gkannaDot,(short)(line->pos.x>>16)+320,(short)(line->pos.y>>16)+240,4,1,(int)line->z,0);
break;}
case 1:{
SlgPoint old=line->pos;
line->pos.x=line->v.x*task->frames+line->start.x;
line->pos.y=line->start.y+line->v.y*task->frames;
if((line->pos.x^old.x)>=0&&(line->pos.y^old.y)>=0){SetSprBufPos(line->shown,(short)(line->pos.x>>16)+320,(short)(line->pos.y>>16)+240);SetRedraw(4,1);return;}
GkannaLineEnd(task);return;}
}
}

/* Ends a line: its drawn sprite, its task. */
void GkannaLineEnd(SlgTask* task)
{
  int RemoveSprBufVar(...);
  void SlgEndTask(SlgTask*);
  RemoveSprBufVar(&((GkannaLine*)task->data[0])->shown);
  SlgEndTask(task);
}

/* A line across the screen, from its left or top edge in turn (anime->field_9E counts them), wrapping
   around; every other two the larger picture, at a random size. It ends with the scene (anime->field_8D 2). */
void GkannaLineAcross(SlgTask* task){
void GkannaLineEnd(SlgTask*);int SetSprBufPos(...),SetRedraw(...),SlgRand27(...),SlgPutSprite(...),SetSprBufScale(...);

extern char D_0053C950;
GkannaLine* line=(GkannaLine*)task->data[0];
if(g_gkannaAnime->field_8D==2){GkannaLineEnd(task);return;}
if(task->state){
line->pos.x=line->v.x*task->frames+line->start.x;
line->pos.y=line->v.y*task->frames+line->start.y;
if(line->left*0x10000+line->pos.x>0x1680000){
line->pos.x=(-360-line->right)<<16;
line->start=line->pos;task->startTime=task->now;
}
if(line->top*0x10000+line->pos.y>0x1000000){
line->pos.y=(-256-line->bottom)<<16;
line->start=line->pos;task->startTime=task->now;
}
SetSprBufPos(line->shown,(short)(line->pos.x>>16)+320,(short)(line->pos.y>>16)+240);
SetRedraw(4,1);
return;
}
line->z=-1099;
unsigned short *counter=(unsigned short*)&g_gkannaAnime->field_9E;
unsigned short n=*counter;
unsigned side=n%2U;
++*counter;
if(side){int random=SlgRand27();line->pos.y=-256<<16;line->pos.x=(random%640-320)<<16;}
else{line->pos.x=-360<<16;line->pos.y=(SlgRand27()%480-240)<<16;}
int fast=SlgRand27()&1;
if((unsigned short)g_gkannaAnime->field_9E&2){
if(!fast){line->v.x=0x300000;line->v.y=0x180000;}else{line->v.x=0x200000;line->v.y=0x100000;}
int size=SlgRand27()&0x1ff;size+=4;
int half=size>>1;
line->left=-(short)half;
int quarter=size>>2;
line->top=-(short)quarter;
line->right=(short)half-1;
line->bottom=(short)quarter-1;
line->image=g_gkannaStreak;
line->scale=((size<<16)/0x1ff*0x1ff)/0x100;
}else{
if(!fast){line->v.x=0x140000;line->v.y=0xa0000;}else{line->v.x=0xc0000;line->v.y=0x60000;}
line->bottom=0;
line->right=0;
line->top=0;
line->left=0;
line->image=g_gkannaDot;
line->scale=0x10000;
}
line->start=line->pos;task->startTime=task->now;
line->shown=SlgPutSprite(&D_0053C950,line->image,(short)(line->pos.x>>16)+320,(short)(line->pos.y>>16)+240,4,1,line->z,0);
SetSprBufScale(line->shown,line->scale,line->scale);
++task->state;
}

/* The charge ("Gkanna::Tame"): lines flying in until the second part's frame 25, then each frame a plate (up to 15)
   and a ball (up to 20) until its frame 60; it ends when they are over. */
void GkannaCharge(SlgTask* task){
void SlgEndTask(SlgTask*),GkannaStartLine();SlgTask* SlgStartAnimeDataTask(void (*)(SlgTask*),int,char*);int SlgRand27(...);unsigned GetAnimeCurrentFrame(int);

char buf[256];
GkannaChargeState* s=(GkannaChargeState*)task->data[0];
SlgTask* o;
switch(task->state){
case 0:s->balls=0;s->plates=0;s->field_00=0;s->field_06=1;g_gkannaBalls=0;g_gkannaPlates=0;++task->state;break;
case 1:GkannaStartLine();
if(GetAnimeCurrentFrame(g_gkannaAnime->parts[1]->handle)>=25){task->startTime=task->now;++task->state;}
break;
case 2:
if(GetAnimeCurrentFrame(g_gkannaAnime->parts[1]->handle)>=60){++task->state;break;}
if(s->plates<15){
wsprintfA(buf,"Gkanna::Plate%d",g_gkannaPlates);++g_gkannaPlates;
o=SlgStartAnimeDataTask(GkannaPlate,0x38,buf);
if(o){++s->plates;((GkannaPlateState*)o->data[0])->count=&s->plates;o->variant=SlgRand27()&1;o->field_12=*(short*)&task->frames;}
}
if(s->balls<20){
wsprintfA(buf,"Gkanna::Ball%d",g_gkannaBalls);++g_gkannaBalls;s->field_06=2;
o=SlgStartAnimeDataTask(GkannaBall,0x30,buf);
if(o){++s->balls;((GkannaBallState*)o->data[0])->count=&s->balls;o->variant=SlgRand27()&1;o->field_12=*(short*)&task->frames;}
}
break;
default:if(s->plates==0&&s->balls==0)SlgEndTask(task);
}
}

/* A plate thrown up around the centre (anime->target), spinning: it flies out and falls back to it, waits for the
   second part's frame 60, then falls away. */
void GkannaPlate(SlgTask* task){
int SlgRand27(...);int SlgPlayAnime(int,int,SlgAnime*,int);int GetAnimeFrameCount(int,int);int SetAnimeFrame(int,int);void SlgEndAnimeDataTask(SlgTask*);void func_004A0C20(int*,int,int,int);int SlgVectorFromAngle(SlgPoint*,int,short);int SlgMoveAnime(int,int*);int SlgZoomAnime(int,int*);int SlgRotateAnime(int,int);unsigned GetAnimeCurrentFrame(int);
SlgPoint xy;GkannaPlateState* plate=(GkannaPlateState*)task->data[0];SlgAnime* s=plate->sprite;int i;
plate->angle=*(short*)&task->frames*plate->spin+plate->startAngle;
switch(task->state){
case 0:{
s->depth=-1093;plate->speed=0;plate->accel=-0x13333-(SlgRand27()&0xffff);s->y=0x17c0000;s->x=0x17c0000;
plate->shapeScale=(((SlgRand27()&0x1f)+0x20)<<16)/0x2f80;
plate->spin=(SlgRand27()&3)+1;
if(SlgRand27()&1)plate->spin=-plate->spin;
plate->angle=SlgRand27()&0x1ff;
SlgPlayAnime(g_gkannaAnime->images2,task->variant+4,s,4);
int n=GetAnimeFrameCount(s->resource,(unsigned char)s->bank);if(n>0)SetAnimeFrame(s->handle,task->variant%n);
GkannaPlateRestart(task,plate,s);
break;}
case 1:
s->x=plate->startX;s->y=plate->startY;plate->speed=plate->startSpeed;
for(i=0;i<task->frames;++i){plate->speed+=plate->accel;s->x+=plate->speed;}
if(s->x<=0){
plate->accel<<=1;s->x=0;plate->speed=0;
GkannaPlateRestart(task,plate,s);
}
func_004A0C20(plate->shape,s->x,s->y,plate->shapeScale);
SlgVectorFromAngle(&xy,s->x,plate->angle);
xy.x+=g_gkannaAnime->target.x;xy.y+=g_gkannaAnime->target.y;
break;
case 2:
if(GetAnimeCurrentFrame(g_gkannaAnime->parts[1]->handle)>=60){
GkannaPlateRestart(task,plate,s);
}
xy.x=g_gkannaAnime->target.x;xy.y=g_gkannaAnime->target.y;
break;
default:
s->x=plate->startX;s->y=plate->startY;plate->speed=plate->startSpeed;
for(i=0;i<task->frames;++i){plate->speed+=plate->accel;s->y+=plate->speed;}
if(s->y<=0){--*plate->count;SlgEndAnimeDataTask(task);return;}
func_004A0C20(plate->shape,s->x,s->y,plate->shapeScale);
xy.x=g_gkannaAnime->target.x;xy.y=g_gkannaAnime->target.y;
break;
}
SlgMoveAnime(s->handle,&xy.x);SlgZoomAnime(s->handle,plate->shape);SlgRotateAnime(s->handle,plate->angle+0x80);
}

/* Unclear: a plate's SlgZoomAnime values from its two distances (SlgFxMul of each by the scale). */
void func_004A0C20(int* shape, int x, int y, int scale)
{
  int SlgFxMul(int,int);
  int d;

  shape[0] = SlgFxMul(y,scale);
  shape[2] = SlgFxMul(x,scale) + 0x28f;
  d = (y - x) / 0xd1;
  shape[3] = d;
  shape[1] = d;
}

/* A ball thrown up around the centre, spinning (8 a frame), until it falls back to it. */
void GkannaBall(SlgTask* task){
int SlgRand27(...);int SlgPlayAnime(int,int,SlgAnime*,int);int GetAnimeFrameCount(int,int);int SetAnimeFrame(int,int);void SlgEndAnimeDataTask(SlgTask*);int SlgFxMul(int,int);int SlgVectorFromAngle(SlgPoint*,int,short);int SlgMoveAnime(int,int*);int SlgScaleAnime(int,int*);int SlgRotateAnime(int,int);
SlgPoint xy;GkannaBallState* ball=(GkannaBallState*)task->data[0];SlgAnime* s=ball->sprite;
ball->angle=*(short*)&task->frames*ball->spin+ball->startAngle;
switch(task->state){case 0: {
s->depth=-1093;ball->speed=0;ball->accel=-65536-(SlgRand27()&65535);s->x=0x1480000;s->y=0x1680000;
int r=((SlgRand27()&3)+32)<<16;ball->spin=8;ball->scaleBase=r/11520;
short a=SlgRand27()&511;ball->angle=a;ball->startX=s->x;ball->startY=s->y;ball->startSpeed=ball->speed;ball->startAngle=a;
SlgPlayAnime(g_gkannaAnime->images2,task->variant+6,s,4);
int n=GetAnimeFrameCount(s->resource,(unsigned char)s->bank);if(n>0)SetAnimeFrame(s->handle,task->variant%n);
task->startTime=task->now;task->frames=0;++task->state;
}break;default:break;}
s->x=ball->startX;s->y=ball->startY;ball->speed=ball->startSpeed;
for(int i=0;i<task->frames;++i){ball->speed+=ball->accel;s->x+=ball->speed;s->y+=ball->speed;}
if(s->x<=0){--*ball->count;SlgEndAnimeDataTask(task);return;}
ball->scale[1]=SlgFxMul(s->x,ball->scaleBase);ball->scale[0]=ball->scale[1];
SlgVectorFromAngle(&xy,s->x,ball->angle);xy.x+=g_gkannaAnime->target.x;xy.y+=g_gkannaAnime->target.y;
SlgMoveAnime(s->handle,&xy.x);SlgScaleAnime(s->handle,ball->scale);SlgRotateAnime(s->handle,(int)ball->angle);
}
