/* 103 functions from 0x004862C0 to 0x0048A830: one of the game's original objects (three map objects' and two
   Wakiji's handlers, then Satan's attacks; its .data from 0x545DB4: five handler tables, the thunder's points, then
   its strings; no string boundary or .bss order splits it).

   The map objects' handlers (region E's table at 0x545BAC, by the unit: UNITANM.TAB's names), each run every frame
   with the actor and where it is drawn; its sprites are made the first time (flags' 0x400), then its action
   (SlgActor::action) runs from its own table of 16 (ActMapObjDead ...: region E's common ones):
     the Kouma generator (44 KOUMA_GEN, KoumaGenRunAction): action 6 shows its two other bodies and makes a Kouma
       (unit 17, KAGIZUME) on the cell below it;
     the fake Wakiji (42 FAKE_WAKIJI, "maintenance parts", FakeWakijiRunAction): one of four bodies; action 6 blinks
       between it and a Benibachi (unit 34);
     the props (39 DRUMCAN, 40 BOX, 41 JOKI_3RIN, 46 CAR2, 47 ROCK: MapPropRunAction): one of three bodies;
     the steam rocket (38 JOKIDAMA, SteamRocketRunAction): its attack sends the rocket along the map, down to the
       left, up to the first unit of side 0, and blasts it there.
   The Wakiji Benibachi and Konoe (34, 35): their sprites made, the common actions (SlgRunAction).

   Satan (unit 33, SatanRunAction; its attack SatanAttack, g_attacks[33]) has three attacks, by D_00AF2360 (the
   game's names: "Satan::NormalAttack", "Satan::CriticalAttack", "Satan::Critical2Attack"; the tasks of the second
   are named "Saturn::"): each moves the view over to Satan, and its effects are SLG tasks drawn from one image set
   (g_satanImages). */
#include "common.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "slg.h"
#include "slgact.h"
extern signed char g_slgDamageCount;

/* A map object's action: called every frame with the actor and where it is drawn. */
typedef void (*MapObjectAction)(SlgActor* actor, SlgPoint* at);

/* Satan's attacks' tasks' state (SlgTask::data, 0xB8 bytes, operator new'd and mostly cleared): a part of the
   attack drawn from g_satanImages, or a step's state. Positions are on the map, 16.16. */
struct SatanPart {
    char field_00, field_01;    /* +0x00 */
    unsigned char anime;        /* +0x02 its animation (the thunder's: its lines grown) */
    char field_03;              /* +0x03 */
    unsigned char state;        /* +0x04 */
    unsigned char lastState;    /* +0x05 */
    unsigned char phase;        /* +0x06 within the state (0 when it changes) */
    char field_07;              /* +0x07 */
    SlgPoint pos;               /* +0x08 */
    SlgPoint start;             /* +0x10 where it started */
    SlgPoint speed;             /* +0x18 a frame (the view's while it moves) */
    SlgPoint startSpeed;        /* +0x20 */
    short z;                    /* +0x28 */
    short angle;                /* +0x2A 0-511 */
    short field_2C;             /* +0x2C */
    short field_2E;             /* +0x2E (0) */
    short field_30;             /* +0x30 */
    unsigned short color;       /* +0x32 RGB 5-5-5 (the polygons') */
    int scale;                  /* +0x34 16.16 */
    int startScale;             /* +0x38 */
    SlgAnime sprite;           /* +0x3C its animation (its x, y: from the screen's middle) */
    SlgPolygon polygon;         /* +0x84 a line's (the critical attack's) */
};
LAYOUT_CHECK(SatanPart, sizeof(SatanPart) == 0xB8 && OFFSET_IS(SatanPart, z, 0x28) &&
             OFFSET_IS(SatanPart, sprite, 0x3C) && OFFSET_IS(SatanPart, polygon, 0x84));

/* The object's data, in the order the game has it. */
void KoumaGenDraw(SlgActor* actor, SlgPoint* at);
void KoumaGenGenerate(SlgActor* actor, SlgPoint* at);
void KoumaGenDestroyed(SlgActor* actor, SlgPoint* at);
void FakeWakijiDraw(SlgActor* actor, SlgPoint* at);
void FakeWakijiTransform(SlgActor* actor, SlgPoint* at);
void ActMapObjDead(SlgActor*, SlgPoint*);   /* destroyed (action 15): region E's */
void MapPropDraw(SlgActor* actor, SlgPoint* at);
void SteamRocketDraw(SlgActor* actor, SlgPoint* at);
void SteamRocketAttackStart(SlgActor* actor, SlgPoint* at);
void SteamRocketAttack(SlgActor* actor, SlgPoint* at);
void SteamRocketAttackEnd(SlgActor* actor, SlgPoint* at);
void SatanIdle(SlgActor* actor, SlgPoint* at);
void SatanAttackStart(SlgActor*, SlgPoint*);   /* the attack's start (action 5): region E's */
void SatanAttack(SlgActor* actor, SlgPoint* target);
void SatanAttackEnd(SlgActor*, SlgPoint*);   /* its end (action 7) */
void SatanDamage(SlgActor* actor, SlgPoint* at);
void SatanDestroyed(SlgActor* actor, SlgPoint* at);
/* the Kouma generator's actions: drawn, but the generation (6) and being destroyed (15) */
MapObjectAction g_koumaGenActions[16] = {KoumaGenDraw, KoumaGenDraw, KoumaGenDraw, KoumaGenDraw, KoumaGenDraw, KoumaGenDraw, KoumaGenGenerate, KoumaGenDraw, KoumaGenDraw, KoumaGenDraw, KoumaGenDraw, KoumaGenDraw, KoumaGenDraw, KoumaGenDraw, KoumaGenDraw, KoumaGenDestroyed};
/* the fake Wakiji's: drawn, but its blinking (6) and being destroyed (15); 32 of them (the second 16 unclear: as the
   first, but 6) */
MapObjectAction g_fakeWakijiActions[32] = {FakeWakijiDraw, FakeWakijiDraw, FakeWakijiDraw, FakeWakijiDraw, FakeWakijiDraw, FakeWakijiDraw, FakeWakijiTransform, FakeWakijiDraw, FakeWakijiDraw, FakeWakijiDraw, FakeWakijiDraw, FakeWakijiDraw, FakeWakijiDraw, FakeWakijiDraw, FakeWakijiDraw, ActMapObjDead, FakeWakijiDraw, FakeWakijiDraw, FakeWakijiDraw, FakeWakijiDraw, FakeWakijiDraw, FakeWakijiDraw, FakeWakijiDraw, FakeWakijiDraw, FakeWakijiDraw, FakeWakijiDraw, FakeWakijiDraw, FakeWakijiDraw, FakeWakijiDraw, FakeWakijiDraw, FakeWakijiDraw, ActMapObjDead};
/* the props': drawn, but being destroyed (15) */
MapObjectAction g_mapPropActions[16] = {MapPropDraw, MapPropDraw, MapPropDraw, MapPropDraw, MapPropDraw, MapPropDraw, MapPropDraw, MapPropDraw, MapPropDraw, MapPropDraw, MapPropDraw, MapPropDraw, MapPropDraw, MapPropDraw, MapPropDraw, ActMapObjDead};
/* the steam rocket's attack's motions and flips by the facing (motion 3, not mirrored: region E's UnitMotion
   {short motion, flip}, four times) */
char g_steamRocketAttackMotions[16] = {3, 0, 0, 0, 3, 0, 0, 0, 3, 0, 0, 0, 3, 0, 0, 0};
/* the steam rocket's actions: drawn, but its attack's start (5), the attack (6), its end (7) and being destroyed */
MapObjectAction g_steamRocketActions[16] = {SteamRocketDraw, SteamRocketDraw, SteamRocketDraw, SteamRocketDraw, SteamRocketDraw, SteamRocketAttackStart, SteamRocketAttack, SteamRocketAttackEnd, SteamRocketDraw, SteamRocketDraw, SteamRocketDraw, SteamRocketDraw, SteamRocketDraw, SteamRocketDraw, SteamRocketDraw, ActMapObjDead};
int g_saturnEffectsEnd = 1;         /* set: the critical attack's effects' tasks end */
/* the critical attack's star's six vertices, each two points (x, y: a line's two edges; pixels from the screen's
   middle), up to D_00545F24[16] (SATURN_STAR: the code reads them through these names) */
int D_00545F08[1] = {-70};
int D_00545F0C[1] = {-78};
int D_00545F10[1] = {-70};
int D_00545F14[1] = {-28};
int D_00545F18[1] = {-138};
int D_00545F1C[1] = {102};
int D_00545F20[1] = {-112};
int D_00545F24[17] = {80, 42, 62, 0, 54, -180, -48, -138, -14, 0, 172, -28, 118, -70, -78, -70, -28};
/* Satan's actions: nothing, but its attack's start (5), the attack (6), its end (7) */
MapObjectAction g_satanActions[16] = {SatanIdle, SatanIdle, SatanIdle, SatanIdle, SatanIdle, SatanAttackStart, SatanAttack, SatanAttackEnd, SatanIdle, SatanDamage, SatanIdle, SatanIdle, SatanIdle, SatanIdle, 0, SatanDestroyed};
/* the Kouma generators': the Kouma made last; their two other bodies, by the generator's number (in pairs:
   g_koumaGenBody2's and g_koumaGenBody3's own, then D_00AF91C4's) */
SlgActor* g_koumaGenKouma = 0;
SlgAnime* g_koumaGenBody2 = 0;
SlgAnime* g_koumaGenBody3 = 0;
int D_00AF91C4[13] = {0}; /* (nothing refers to it by its address) */
char D_00AF91F8[12] = {0};    /* (the steam rocket's: passed to SlgNewAnime, which doesn't use it) */
SlgAnime* g_steamRocketBlast = 0;  /* the steam rocket's blast */
int D_00AF9208[6] = {0}; /* (nothing refers to it by its address) */
SlgActor* g_satanActor = 0;   /* Satan's actor, while it attacks */
/* the star's growing line: its two ends' growth a frame (16.16) */
int g_saturnStarStepX1 = 0;
int g_saturnStarStepX2 = 0;
int g_saturnStarStepY1 = 0;
int g_saturnStarStepY2 = 0;
int g_satanKazeHit[64] = {0};
char g_saturnHadouhouOut = 0;       /* 1 once the Hadouhou's head is out of the view */
int g_satanCritical2ScrollStart = 0;
int D_00AF933C[7] = {0}; /* (nothing refers to it by its address) */
SlgPolygon g_saturnStarLines[6] = {0};   /* the critical attack's star's lines */
SlgPoint g_satanKazeStartPos[64] = {0};  /* the second critical's: the actors' places when the first wind started */
short g_satanKazeChain[64] = {0};
int g_satanImages = 0;              /* the attack's image set (SlgLoadUnitImages's) */
int g_satanScrollX0 = 0;            /* the map's scroll when the view's move started (16.16; the Hadouhou's and the
                                       second critical's: in pixels) */
int g_satanScrollY0 = 0;
int D_00AF971C[64] = {0}; /* (nothing refers to it by its address) */
int g_satanScrollY = 0;             /* the map's scroll while the view moves (16.16) */
int g_satanScrollX = 0;
int g_satanTiriCount = 0;
int g_satanScrollStart = 0;         /* when the view's move started (ms) */
int D_00AF982C[64] = {0};           /* (the second critical's: cleared, never read here) */
int g_saturnLineCount = 0;          /* the lines started (their names' numbers) */
int g_satanKazeDistance0[64] = {0};
unsigned char D_00AF9A30 = 0;       /* (set 2 by the magic circles: unclear, read nowhere by its name) */
int g_satanKazeDistance[64] = {0};
/* how far the growing line's two ends are (16.16) */
int g_saturnStarGrowX1 = 0;
int g_saturnStarGrowX2 = 0;
int D_00AF9B3C = 0; /* (nothing refers to it by its address) */
SlgPoint g_satanKazeStartPos2[64] = {0}; /* the same again (set, never read here) */
int D_00AF9D40 = 0;                 /* 1 during the critical attack (with g_slgFlags' 0x80): unclear */
int g_saturnStarGrowY1 = 0;
int g_saturnStarGrowY2 = 0;
int D_00AF9D4C[3] = {0}; /* (nothing refers to it by its address) */


extern unsigned short g_slgCellActors[];     /* the map's cells' actors (22 a row; 0xFFFF none) */

/* Region E's (the SLG core's). */
void SlgSetAnimePos(SlgAnime*, SlgPoint* at);           /* moves a map sprite to */
void SlgMoveAnime(int anime, SlgPoint* at);            /* draws an animation at */

/* Drawn where it is (the Kouma generator's actions but two). */
void KoumaGenDraw(SlgActor* actor, SlgPoint* at)
{
  SlgSetAnimePos(actor->anime,at);
  SlgMoveAnime(actor->anime->handle,at);
}

/* The generation (action 6): its two other bodies shown on the cell below it (down to the right, behind it) until
   their animations end; then they are reset, its action is 0 again and a Kouma (KAGIZUME, unit 17) is made there,
   from the map's placement of one. */
void KoumaGenGenerate(SlgActor* actor, SlgPoint* at){
short KoumaGenFindUnit(unsigned short);
int SlgShowAnime(...),SlgSetAnimeHandleDepth(...),IsAnimeFinished(...),SlgPlayAnime(...),SlgHideAnime(...),SlgSetActorState(...),SlgPlaceActor(...),SlgSumUnitValues(...),SlgPixelToCell(...);
int SlgNewActor(int,short);

extern short g_slgOrderCount; extern int g_slgOrder[];
short cell[2]; SlgPoint below;
short placement=KoumaGenFindUnit(17);
signed char number=(signed char)g_slgState.mapData->units[actor->kind].group;
below.x=at->x+0x300000;below.y=at->y+0x180000;

(&g_koumaGenBody3)[number*2]->depth=actor->anime->depth-1;
(&g_koumaGenBody2)[number*2]->depth=actor->anime->depth-2;
SlgShowAnime((&g_koumaGenBody3)[number*2]->handle);
SlgShowAnime((&g_koumaGenBody2)[number*2]->handle);
SlgSetAnimePos((&g_koumaGenBody3)[number*2],&below);
SlgSetAnimePos((&g_koumaGenBody2)[number*2],&below);
SlgMoveAnime((&g_koumaGenBody3)[number*2]->handle,&below);
SlgMoveAnime((&g_koumaGenBody2)[number*2]->handle,&below);
SlgSetAnimeHandleDepth((&g_koumaGenBody3)[number*2]->handle,(int)(&g_koumaGenBody3)[number*2]->depth);
SlgSetAnimeHandleDepth((&g_koumaGenBody2)[number*2]->handle,(int)(&g_koumaGenBody2)[number*2]->depth);
if(IsAnimeFinished((&g_koumaGenBody2)[number*2]->handle)){
(&g_koumaGenBody2)[number*2]->timer=0;
SlgPlayAnime(actor->animes[1],(unsigned char)(&g_koumaGenBody2)[number*2]->bank,(&g_koumaGenBody2)[number*2],4);
SlgPlayAnime(actor->animes[2],(unsigned char)(&g_koumaGenBody3)[number*2]->bank,(&g_koumaGenBody3)[number*2],4);
SlgHideAnime((&g_koumaGenBody3)[number*2]->handle);
SlgHideAnime((&g_koumaGenBody2)[number*2]->handle);
SlgSetActorState(actor,0);

int made=SlgNewActor((int)&g_slgState.mapData->units[placement],placement);
g_koumaGenKouma=&g_slgState.actors[made];
g_koumaGenKouma->x=actor->x+0x300000;
g_koumaGenKouma->y=actor->y+0x180000;
SlgPlaceActor(g_koumaGenKouma,&g_slgState.mapData->units[placement]);
SlgSumUnitValues(&g_koumaGenKouma->unit);
*(unsigned short*)&g_slgOrder[g_slgOrderCount++]=g_koumaGenKouma->index;
++actor->step;
SlgPixelToCell(cell,(int)(short)(g_koumaGenKouma->x>>16),(int)(short)(g_koumaGenKouma->y>>16));
g_slgCellActors[cell[0]+cell[1]*22]=g_koumaGenKouma->index;
}
KoumaGenDraw(actor,at);
}

/* The map's placement of a unit (its number; 0xFF none). */
short KoumaGenFindUnit(unsigned short unit)
{
  SlgMapData *map = g_slgState.mapData;
  int n = map->numUnits;
  short i;

  for (i = 0; i < n; i = i + 1) {
    int k = (signed char)map->units[i].unitEntry;
    if (map->unitTable[k].unitType == unit) {
      return i;
    }
  }
  return 0xff;
}

/* Destroyed (action 15): the common action, and once it is over its two other bodies freed and event flag 0x83
   set. */
void KoumaGenDestroyed(SlgActor* actor, SlgPoint* at) {
  int SlgFreeAnime(...), SlgSetEventFlag(...);

  ActMapObjDead(actor, at);
  if (actor->step == 0xff) {
    int i = (signed char)g_slgState.mapData->units[actor->kind].group * 8;
    SlgAnime* body2=*(SlgAnime**)((char *)&g_koumaGenBody2+i);SlgFreeAnime(body2);
    SlgAnime* body3=*(SlgAnime**)((char *)&g_koumaGenBody3+i);SlgFreeAnime(body3);
    SlgSetEventFlag(0x83);
  }
}

/* The Kouma generator's handler (unit 44, KOUMA_GEN): the first time its image sets loaded (its three bodies and
   being destroyed), its sprite and its two other bodies' made (hidden, stopped; by its number); then its action. */
void KoumaGenRunAction(SlgActor* actor,SlgPoint* at) {


 int SlgLoadActorAnime(...),SlgInitActorAnime(...),SlgSetAnimeBank(...),SlgRestartActorAnime(...),SlgPlayAnime(...),SlgHideAnime(...);
 SlgAnime* SlgNewAnime(...);
 char buffer[12];
 if(actor->flags&0x400){
 actor->flags^=0x400;
 SlgLoadActorAnime(actor,0);SlgLoadActorAnime(actor,1);SlgLoadActorAnime(actor,2);SlgLoadActorAnime(actor,0x15);
 short number=(unsigned int)(signed char)g_slgState.mapData->units[actor->kind].group&255u;
 actor->facing=FACING_UP_RIGHT;
 actor->anime=SlgNewAnime(0,0,buffer);
 SlgInitActorAnime(actor);
 actor->step=0;
 actor->anime->flags=0;
 SlgSetAnimeBank(actor->anime,0);
 SlgRestartActorAnime(actor,4);
 SlgAnime* body=SlgNewAnime(0,0,buffer);
 *(SlgAnime**)(((char*)&g_koumaGenBody2)+number*8)=body;
 body->flags=1;
 SlgPlayAnime(actor->animes[1],(unsigned char)body->bank,body,4);
 SlgHideAnime(body->handle);
 body=SlgNewAnime(0,0,buffer);
 *(SlgAnime**)(((char*)&g_koumaGenBody3)+number*8)=body;
 body->flags=1;
 SlgPlayAnime(actor->animes[2],(unsigned char)body->bank,body,4);
 SlgHideAnime(body->handle);
 actor->anime->wait=0;
 }
 g_koumaGenActions[actor->state](actor,at);
}

/* Drawn where it is (the fake Wakiji's actions but two). */
void FakeWakijiDraw(SlgActor* actor, SlgPoint* at) { SlgSetAnimePos(actor->anime,at); SlgMoveAnime(actor->anime->handle,at); }

/* Its blinking (action 6), by its sprite's state: 0 its body shown, a Benibachi (unit 34's first image set) on its
   second sprite, stopped; 1 its body shown for its sprite's wait (10 frames, one less each time), then the
   Benibachi; 2 the Benibachi for its second sprite's wait (0, one more each time), then the body again, until that
   wait has reached 10: then the Benibachi's images freed, its flags cleared, its action 0 and both sprites freed
   (unclear: what it becomes then). */
void FakeWakijiTransform(SlgActor* actor,SlgPoint* at){
int GetGameTime(...),SlgLoadUnitImages(...),SlgPlayAnime(...),SlgHideAnime(...),SlgShowAnime(...),SlgReleaseImages(...),SlgFreeAnime(...);
int now=GetGameTime();SlgAnime* sprite=actor->anime;int start=sprite->userStartTime;int elapsed=(now>=start?now-start:now-start)*60/1000;
switch(sprite->userState){
case 0:
sprite->wait=10;actor->effect->wait=0;
actor->anime->userState=1;actor->anime->userStartTime=now;
SlgSetAnimePos(actor->anime,at);SlgMoveAnime(actor->anime->handle,at);
SlgPlayAnime(SlgLoadUnitImages(34,0),(unsigned)(unsigned char)actor->effect->bank,actor->effect,4);
SlgHideAnime(actor->effect->handle);break;
case 1:
if(sprite->wait<=elapsed){
sprite->userState=2;--actor->anime->wait;actor->anime->userStartTime=now;
SlgHideAnime(actor->anime->handle);SlgShowAnime(actor->effect->handle);return;
}
SlgMoveAnime(sprite->handle,at);SlgSetAnimePos(actor->anime,at);return;
case 2:
sprite=actor->effect;short wait=sprite->wait;
if(wait<=elapsed){
sprite->wait=wait+1;if(wait>=10){
SlgReleaseImages(&actor->effect->resource);actor->flags=0;actor->state=0;SlgFreeAnime(actor->anime);SlgFreeAnime(actor->effect);return;
}
actor->anime->userState=1;actor->anime->userStartTime=now;
SlgShowAnime(actor->anime->handle);SlgHideAnime(actor->effect->handle);return;
}
SlgSetAnimePos(sprite,at);SlgMoveAnime(actor->effect->handle,at);return;
}
}

/* The fake Wakiji's handler (unit 42, FAKE_WAKIJI): the first time its body (one of four, by its number) and being
   destroyed loaded, its sprites made; then its action. */
void FakeWakijiRunAction(SlgActor* actor,SlgPoint* at) {
int SlgLoadActorAnime(...),SlgInitActorAnime(...),SlgPlayAnime(...),FakeWakijiMakeSprite2(...);
SlgAnime* SlgNewAnime(...);
char buffer[12];
if(actor->flags&0x400){
actor->flags^=0x400;
int kind;
switch((unsigned)*(volatile unsigned char*)&g_slgState.mapData->units[actor->kind].group){
default:kind=*(volatile int*)&actor;break;  /* (steering: the game's kind is whatever its register held) */
case 0:kind=0;break;case 1:kind=1;break;case 2:kind=2;break;case 3:kind=3;break;
}
SlgLoadActorAnime(actor,kind);SlgLoadActorAnime(actor,21);actor->facing=FACING_UP_RIGHT;
actor->anime=SlgNewAnime(0,0,buffer);
SlgInitActorAnime(actor);
SlgAnime* sprite=actor->anime;
SlgPlayAnime(actor->animes[kind],(unsigned char)sprite->bank,sprite,4);
FakeWakijiMakeSprite2(actor,at);  /* (the game passes both) */
}
g_fakeWakijiActions[actor->state](actor,at);
}

/* Its second sprite (the Benibachi it blinks to): its motion and flip by the facing. */
void FakeWakijiMakeSprite2(SlgActor* actor) {
SlgAnime* SlgNewAnime(...);
char buffer[12];
switch(actor->facing){
case FACING_UP_RIGHT:actor->effect=SlgNewAnime(3,0,buffer);break;
case FACING_DOWN_RIGHT:actor->effect=SlgNewAnime(2,0,buffer);break;
case FACING_DOWN_LEFT:actor->effect=SlgNewAnime(2,0x10,buffer);break;
case FACING_UP_LEFT:actor->effect=SlgNewAnime(3,0x10,buffer);break;
}
actor->effect->field_20=0x200;
actor->effect->field_2E=0x10;
}

/* Drawn where it is (the props' actions but being destroyed). */
void MapPropDraw(SlgActor* actor, SlgPoint* at) { SlgSetAnimePos(actor->anime,at); SlgMoveAnime(actor->anime->handle,at); }

/* The props' handler (units 39-41, 46, 47: DRUMCAN, BOX, JOKI_3RIN, CAR2, ROCK): the first time its body (one of
   three, by its number) and being destroyed loaded, its sprite made; then its action. */
void MapPropRunAction(SlgActor* actor,SlgPoint* at) {
int SlgLoadActorAnime(...),SlgInitActorAnime(...),SlgPlayAnime(...);
SlgAnime* SlgNewAnime(...);

char buffer[12];
if(actor->flags&0x400){
actor->flags^=0x400;
int kind;
switch((unsigned)*(volatile unsigned char*)&g_slgState.mapData->units[actor->kind].group){
case 2:kind=2;break;
case 1:kind=1;break;
case 0:kind=0;break;
default:goto D;
}
if(0){D:kind=*(volatile int*)&actor;}  /* (steering: the game's kind is whatever its register held) */
SlgLoadActorAnime(actor,kind);SlgLoadActorAnime(actor,21);actor->facing=FACING_UP_RIGHT;
actor->anime=SlgNewAnime(0,0,buffer);
SlgInitActorAnime(actor);
SlgAnime* sprite=actor->anime;
SlgPlayAnime(actor->animes[kind],(unsigned char)sprite->bank,sprite,4);
}
g_mapPropActions[actor->state](actor,at);
}

/* Drawn where it is (the steam rocket's actions but four). */
void SteamRocketDraw(SlgActor* actor, SlgPoint* at) { SlgSetAnimePos(actor->anime,at); SlgMoveAnime(actor->anime->handle,at); }

/* Its attack's start (action 5): region E's, with its motions. */
void SteamRocketAttackStart(SlgActor* actor,SlgPoint* at){int SlgAttackStartInPlace(...);SlgAttackStartInPlace(actor,at,g_steamRocketAttackMotions);}

int SteamRocketFly(SlgAnime* rocket);
/* The attack (action 6), by the actor's step: 0 its launch motion, the rocket (its second sprite) started from
   where the actor is; 1 the rocket flies until it hits a unit, then a blast (from its effects' image set) is shown
   there and its body's motion 0; 2 the blast until its animation ends (then action 7), its body's motion 3 once
   motion 0 is over. */
void SteamRocketAttack(SlgActor* actor, SlgPoint* at)
{
  int SteamRocketBlast(...),SlgSetActorState(...),IsAnimeFinished(...),SlgSetAnimeBank(...),SlgRestartActorAnime(...),SlgHideAnime(...),SlgPlayAnime(...),SlgPlayAnimeOnce(...),SlgMapPointToScreen(...),GetGameTime(...),SlgShowAnime(...);
  SlgAnime* SlgNewAnime(...);

  extern unsigned short g_slgFlags;
  SlgPoint on;
  switch (actor->step) {
  case 0:
    SlgSetAnimeBank(actor->anime, 2);
    SlgRestartActorAnime(actor, 4);
    *(SlgPoint*)&actor->effect->x = *(SlgPoint*)&actor->x;
    g_slgFlags |= 2;
    actor->effect->userStartTime = GetGameTime();
    *(SlgPoint*)&actor->effect->fromX = *(SlgPoint*)&actor->effect->x;   /* (copied as a pair, as the game does) */
    SlgShowAnime(actor->effect->handle);
    ++actor->step;
    break;
  case 1:
    if (SteamRocketFly(actor->effect)) {
      SlgHideAnime(actor->effect->handle);
      ++actor->step;
      g_steamRocketBlast = SlgNewAnime(0, 0, 0);
      g_steamRocketBlast->depth = -1084;
      g_steamRocketBlast->flags = 1;
      SlgPlayAnime(actor->animes[4], (unsigned char)g_steamRocketBlast->bank, g_steamRocketBlast, 4);
      SlgPlayAnimeOnce(&g_steamRocketBlast->handle);
      SlgMapPointToScreen(&on, &actor->effect->x);
      SlgMoveAnime(g_steamRocketBlast->handle, &on);
      actor->anime->flags = 1;
      SlgSetAnimeBank(actor->anime, 0);
      SlgRestartActorAnime(actor, 4);
    }
    break;
  case 2:
    if (SteamRocketBlast(&actor->effect->x))
      SlgSetActorState(actor, 7);
    if (IsAnimeFinished(actor->anime->handle)) {
      SlgSetAnimeBank(actor->anime, 3);
      SlgRestartActorAnime(actor, 4);
    }
    break;
  }
  SlgSetAnimePos(actor->anime, at);
  SlgMoveAnime(actor->anime->handle, at);
}

/* The rocket's flight: drawn where it is (its z by its height on the map), moved on from where it started (8 pixels
   to the left and 4 down a frame) and kept on the map; 1 once it is on a cell with an actor of side 0
   (SlgActor::field_06). */
int SteamRocketFly(SlgAnime* rocket) {
int GetGameTime(...),SlgMapPointToScreen(...),SlgSnapToCell(...),SlgPixelToCell(...),SlgScrollToPoint(...),SlgScrollStep(...);
SlgPoint on;short cell[2];
int elapsed=(GetGameTime()<(unsigned)rocket->userStartTime?GetGameTime()-rocket->userStartTime:GetGameTime()-rocket->userStartTime)*60/1000;
int* pos=&rocket->x;
SlgMapPointToScreen(&on,pos);
rocket->depth=-(short)((rocket->y/2)>>16);
SlgSetAnimePos(rocket,&on);SlgMoveAnime(rocket->handle,&on);
SlgPoint moved,now;moved.x=elapsed*0x80000;moved.y=elapsed*0x40000;
now.x=rocket->fromX;now.y=rocket->fromY;now.x-=moved.x;now.y+=moved.y;
rocket->y=now.y;*pos=now.x;
SlgSnapToCell(cell,(short)(now.x>>16),(short)(now.y>>16));
SlgPixelToCell(cell,cell[0],cell[1]);
SlgScrollToPoint(pos);SlgScrollStep(&g_slgState);
SlgSnapToCell(cell,(short)(*pos>>16),(short)(rocket->y>>16));
SlgPixelToCell(cell,cell[0],cell[1]);
unsigned short id=g_slgCellActors[cell[0]+cell[1]*22];
if(id!=65535 && !g_slgState.actors[id].side)return 1;return 0;
}

SlgTask* SlgStartTask(SlgTask* owner, void (*run)(SlgTask*), const char* name);   /* starts an SLG task */
void SatanTsuno(SlgTask*);
void SatanMahoujin(SlgTask*);
void SatanMahoujinMulti(SlgTask*);
void SatanMahoujinBomb(SlgTask*);
void SatanTsunoStart(SlgTask*);
void SatanMahoujinStart(SlgTask*);
void SatanMahoujinMultiStart(SlgTask*);
void SatanMahoujinBombStart(SlgTask*);
int SlgEndTask(...);
int SlgMapPointToScreen(...);
int SlgFreeAnime(...);
int SlgLoadActorAnime(...);
SlgAnime* SlgNewAnime(...);
int SlgInitActorAnime(...);
int SlgRestartActorAnime(...);
int SlgPlayAnime(...);
int SlgHideAnime(...);
int SlgRunAction(...);
extern unsigned short g_slgFlags;

void* SlgAlloc(int);
void SatanOutOfMemory(void);

/* The blast: drawn where the rocket is; once its animation is over (its handle 0) freed, and 1. */
int SteamRocketBlast(int* pos) {
 SlgPoint on;SlgMapPointToScreen(&on,pos);SlgSetAnimePos(g_steamRocketBlast,&on);
 SlgMoveAnime(g_steamRocketBlast->handle,&on);
 if(!g_steamRocketBlast->handle) { SlgFreeAnime(g_steamRocketBlast);g_steamRocketBlast=0;return 1; }return 0;
}

/* Its attack's end (action 7): region E's, with its motions. */
void SteamRocketAttackEnd(SlgActor* actor, SlgPoint* at) {

    int SlgAttackEndInPlace(...);
    SlgAttackEndInPlace(actor, at, (int)((int*)&g_steamRocketAttackMotions));
}

/* The steam rocket's handler (unit 38, JOKIDAMA): the first time its body, its effects and being destroyed loaded,
   its sprites made (its body, motion 3; the rocket, motion 1, stopped); then its action, always facing down to the
   left. */
void SteamRocketRunAction(SlgActor* actor,SlgPoint* at) {
 if(actor->flags&0x400) {
 actor->flags^=0x400;
 SlgLoadActorAnime(actor,0);SlgLoadActorAnime(actor,4);SlgLoadActorAnime(actor,21);
 actor->facing=FACING_UP_RIGHT;
 actor->anime=SlgNewAnime(3,0,D_00AF91F8);
 SlgInitActorAnime(actor);SlgRestartActorAnime(actor,4);
 SlgAnime* rocket=SlgNewAnime(1,0,D_00AF91F8);actor->effect=rocket;
 SlgPlayAnime(actor->animes[0],(unsigned char)rocket->bank,rocket,4);
 SlgHideAnime(actor->effect->handle);
 }
 g_steamRocketActions[actor->state](actor,at);actor->facing=FACING_DOWN_LEFT;
}

/* Konoe's sprites (region E's: its image sets, its sprite, its motion). */
void KonoeReset(SlgActor* actor)
{
  int SlgLoadActorAnimes(...);
  int SlgInitActorAnime(...);
  int SlgMakeActorAnime(...);
  int SlgRestartActorAnime(...);
  SlgLoadActorAnimes(actor);
  SlgInitActorAnime(actor);
  SlgMakeActorAnime(actor,0);
  SlgRestartActorAnime(actor,4);
  return;
}

/* Konoe's handler (unit 35, the Wakiji KONOE): the first time its sprites made (and, with flags' 0x40000, its
   animation stopped); then the common actions. */
void KonoeRunAction(SlgActor* actor,SlgPoint* at) {
 if(actor->flags&0x400) {
 actor->flags^=0x400;KonoeReset(actor);
 if(actor->flags&0x40000) {
 actor->flags&=0xfffbff7f;SlgHideAnime(actor->anime->handle); }
 } else SlgRunAction(actor,at);
}

/* Benibachi's sprites (as Konoe's). */
void BenibachiReset(SlgActor* actor)
{
  int SlgLoadActorAnimes(...);
  int SlgInitActorAnime(...);
  int SlgMakeActorAnime(...);
  int SlgRestartActorAnime(...);
  SlgLoadActorAnimes(actor);
  SlgInitActorAnime(actor);
  SlgMakeActorAnime(actor,0);
  SlgRestartActorAnime(actor,4);
  return;
}

/* Benibachi's handler (unit 34, the Wakiji BENIBACHI): as Konoe's. */
void BenibachiRunAction(SlgActor* actor,SlgPoint* at) {
 if(actor->flags&0x400) {
 actor->flags^=0x400;BenibachiReset(actor);
 if(actor->flags&0x40000) {
 actor->flags&=0xfffbff7f;SlgHideAnime(actor->anime->handle); }
 } else SlgRunAction(actor,at);
}

/* Satan's actions but its attack (Satan isn't drawn on the map): nothing. */
void SatanIdle(SlgActor* actor, SlgPoint* at)
{
}

void SatanDamage(SlgActor* actor, SlgPoint* at) {
}

void SatanDestroyed(SlgActor* actor, SlgPoint* at) {
}

/* Satan's attack (g_attacks[33], and its action 6), by the actor's step: 0 the attack's task started, by
   D_00AF2360 (1 the normal, 3 the critical, else the second critical), with its image set (6 ATTACK_EFFECT,
   8 SPECIAL_EFFECT, 9 SPECIAL_EFFECT2); 1 while it runs (it counts the step on when it ends); 2 (3) the image set
   freed, the attack over (action 7). */
void SatanAttack(SlgActor* actor, SlgPoint* target){
extern unsigned short D_00AF2360;extern SlgTask* g_slgTaskOwner;

void SatanCritical2(SlgTask*),SatanCritical(SlgTask*),SatanNormal(SlgTask*);
int SlgLoadUnitImages(...),SlgReleaseImages(...),SlgSetActorState(...),SlgFindDamageMembers(...);
switch(actor->step){
case 0:
switch(D_00AF2360){
case 1:g_satanImages=SlgLoadUnitImages(actor->unitType,6);SlgStartTask(g_slgTaskOwner,SatanNormal,"Satan::NormalAttack");break;
case 3:g_satanImages=SlgLoadUnitImages(actor->unitType,8);SlgStartTask(g_slgTaskOwner,SatanCritical,"Satan::CriticalAttack");break;
default:g_satanImages=SlgLoadUnitImages(actor->unitType,9);SlgStartTask(g_slgTaskOwner,SatanCritical2,"Satan::Critical2Attack");break;
}
g_satanActor=actor;SlgFindDamageMembers();g_slgFlags|=6;++actor->step;break;
case 2:SlgReleaseImages(&g_satanImages);SlgSetActorState(actor,7);return;
case 3:SlgReleaseImages(&g_satanImages);SlgSetActorState(actor,7);return;
}
}


void SatanNormalStart(SlgTask*);
void SatanNormalRun(SlgTask*);
/* The normal attack ("Satan::NormalAttack"): its state made, then run until it is over; then the attack's step
   on. */
void SatanNormal(SlgTask* task) {
switch(task->state) { case 0: SatanNormalStart(task); break; case 1: SatanNormalRun(task); break; default: ++g_satanActor->step; SlgEndTask(task); }
}

/* Its state (not cleared: its first bytes). */
void SatanNormalStart(SlgTask* task)
{
  SatanPart *s;
  s = (SatanPart *)SlgAlloc(sizeof(SatanPart));
  task->data[0] = s;
  if (s == 0) {
    SatanOutOfMemory();
  }
  s->field_01 = 0;
  s->field_00 = 0;
  s->anime = 0;
  s->field_03 = 0;
  s->phase = 0;
  s->lastState = 0;
  s->state = 0;
  ++task->state;
}

/* Called when operator new fails: nothing (the state is used anyway). */
void SatanOutOfMemory(void) {
}

void SatanNormalScroll(SlgTask*);
void SatanNormalTsuno(SlgTask*);
void SatanNormalScrollToTargets(SlgTask*);
void SatanNormalMahoujin(SlgTask*);
/* The normal attack by its state (its phase 0 when it changes): the view moved to Satan, the horns ("Tsuno"), the
   view moved to the targets, the magic circles ("Mahoujin"); then it is over. */
void SatanNormalRun(SlgTask* task)
{
  SatanPart* s = (SatanPart*)task->data[0];
  unsigned char state = s->state;
  if (s->lastState != state) {
    s->phase = 0;
  }
  s->lastState = state;
  switch (s->state) {
  case 0:
    SatanNormalScroll(task);
    return;
  case 1:
    SatanNormalTsuno(task);
    return;
  case 2:
    SatanNormalScrollToTargets(task);
    return;
  case 3:
    SatanNormalMahoujin(task);
    return;
  default:
    ++task->state;
    return;
  }
}

/* The view moved to Satan (the map's scroll to 0x53C, 0xA0) in 60 frames; then state 1. */
void SatanNormalScroll(SlgTask* task) {
 int GetGameTime(...);

 SatanPart* s=(SatanPart*)task->data[0];
 switch(s->phase) {
 case 0: {
  int x=g_slgState.scrollX;
  int y=g_slgState.scrollY;
  int x16=x<<16, y16=y<<16;
  g_satanScrollY=y16; g_satanScrollY0=y16;
  g_satanScrollX=x16; g_satanScrollX0=x16;
  s->speed.x=((0x53c-x)<<16)/0x3c;
  s->speed.y=((0xa0-g_slgState.scrollY)<<16)/0x3c;
  ++s->phase;
  g_satanScrollStart=GetGameTime();
 }
 case 1: {
  int elapsed=(GetGameTime()<g_satanScrollStart ? GetGameTime()-g_satanScrollStart : GetGameTime()-g_satanScrollStart)*60/1000;
  g_satanScrollX=s->speed.x*elapsed+g_satanScrollX0;
  g_satanScrollY=s->speed.y*elapsed+g_satanScrollY0;
  g_slgState.scrollX=(short)(g_satanScrollX>>16);
  g_slgState.scrollY=(short)(g_satanScrollY>>16);
  if(elapsed>=60) { task->field_10=0; g_slgState.scrollX=0x53c; g_slgState.scrollY=0xa0; ++s->phase; }
  break; }
 case 2: s->state=1; break;
 }
}

/* The horns: their task started; once it is over (phase 2), state 2. */
void SatanNormalTsuno(SlgTask* task)
{
  SatanPart* s = (SatanPart*)task->data[0];

  switch (s->phase) {
  case 0:
    SlgStartTask(task, SatanTsuno, "Satan::NormalAttack:Tsuno");
    ++s->phase;
    break;
  case 2:
    s->state = 2;
    break;
  }
}

/* The view moved in 60 frames to the targets' middle (centred: the screen is 640 x 480); then state 3. */
void SatanNormalScrollToTargets(SlgTask* task){
int GetGameTime(...);
extern signed char g_slgDamageMembers[];

SatanPart* s=(SatanPart*)task->data[0];SlgPoint middle,on;
switch(s->phase){
case 0:{
int x=g_slgState.scrollX,y=g_slgState.scrollY;int n=g_slgDamageCount;int x16=x<<16,y16=y<<16;
g_satanScrollX=x16;g_satanScrollX0=x16;g_satanScrollY=y16;g_satanScrollY0=y16;
int sumY=0,sumX=0;for(int i=0;i<n;++i){sumX+=g_slgState.actors[g_slgDamageMembers[i]].x;sumY+=g_slgState.actors[g_slgDamageMembers[i]].y;}
middle.x=sumX/n;middle.y=sumY/n;SlgMapPointToScreen(&on,&middle);
s->speed.x=(int)((middle.x&~65535)+(g_slgState.scrollX+320)*-65536)/60;
s->speed.y=(int)((middle.y&~65535)+(g_slgState.scrollY+240)*-65536)/60;
g_satanScrollStart=GetGameTime();++s->phase;
}
case 1:{
int elapsed=(GetGameTime()<g_satanScrollStart?GetGameTime()-g_satanScrollStart:GetGameTime()-g_satanScrollStart)*60/1000;
g_satanScrollX=s->speed.x*elapsed+g_satanScrollX0;g_satanScrollY=s->speed.y*elapsed+g_satanScrollY0;
g_slgState.scrollX=(short)(g_satanScrollX>>16);g_slgState.scrollY=(short)(g_satanScrollY>>16);
if(elapsed>=60){task->field_10=0;s->state=3;}break;
}}
}

/* The magic circles: one at the targets' middle (on the cell's corner); once it is over (phase 2), five more
   ("MahoujinMulti"); once they are (phase 4), state 4: the attack is over. */
void SatanNormalMahoujin(SlgTask* task){
int SlgStartTasks(...);
extern signed char g_slgDamageMembers[];


SatanPart* s=(SatanPart*)task->data[0];
switch(s->phase){
case 0:{
int n=g_slgDamageCount,sumY=0,sumX=0,i=0;
if(n>0)do{sumX+=g_slgState.actors[g_slgDamageMembers[i]].x;sumY+=g_slgState.actors[g_slgDamageMembers[i]].y;i++;}while(i<n);
SlgPoint middle;
middle.x=sumX/n;middle.y=sumY/n;
middle.x&=0xffff0000;middle.y&=0xffff0000;
s->pos=middle;
SlgStartTask(task,SatanMahoujin,"Satan::NormalAttack:Mahoujin");++s->phase;
break;}
case 1:
break;
case 2:
SlgStartTasks(task,SatanMahoujinMulti,5,"Satan::NormalAttack:MahoujinMulti");++s->phase;break;
case 3:
break;
default:
s->state=4;
}
}

void SatanTsunoRun(SlgTask*);
/* The horns ("Satan::NormalAttack:Tsuno"): shown until their animation ends. */
void SatanTsuno(SlgTask* task) {
 switch(task->state) { case 0:SatanTsunoStart(task);++task->state;
 case 1:SatanTsunoRun(task);break;
 default:SlgEndTask(task); }
}

/* Their state: animation 0, at 0x640, 0x190 on the map (Satan's place), drawn in front (z -1000). */
void SatanTsunoStart(SlgTask* task){
int SlgPlayAnime(...),SlgPlayAnimeOnce(...);
SatanPart* s=(SatanPart*)SlgAlloc(sizeof(SatanPart));task->data[0]=s;if(!s)SatanOutOfMemory();memset(s,0,sizeof(SatanPart));
s->field_01=0;s->field_00=0;s->anime=0;s->field_03=0;s->phase=0;s->lastState=0;s->state=0;
s->pos.x=0x6400000;
s->pos.y=0x1900000;
s->field_2E=0;s->z=-1000;
s->sprite.x=(0x500-g_slgState.scrollX)*65536;
s->sprite.y=(0xa0-g_slgState.scrollY)*65536;
s->sprite.depth=-1000;
s->sprite.flags=1;SlgPlayAnime(g_satanImages,0,&s->sprite,4);SlgPlayAnimeOnce(&s->sprite.handle);
}

/* Once their animation is over (its handle 0): the owner's phase on, and the task ends. */
void SatanTsunoRun(SlgTask* task)
{
  if (((SatanPart*)task->data[0])->sprite.handle == 0) {
    SatanPart* owner = (SatanPart*)task->owner->data[0];
    ++owner->phase;
    ++task->state;
  }
  return;
}

void SatanMahoujinRun(SlgTask*);
/* A magic circle ("Satan::NormalAttack:Mahoujin"): shown until its animation ends. */
void SatanMahoujin(SlgTask* task) {
 switch(task->state) { case 0:SatanMahoujinStart(task);++task->state;
 case 1:SatanMahoujinRun(task);break;
 default:SlgEndTask(task); }
}

/* Its state: animation 6 at the owner's place (on the screen: from its middle), behind (z 300). */
void SatanMahoujinStart(SlgTask* task){
int SlgPlayAnimeOnce(...);
SatanPart* s=(SatanPart*)SlgAlloc(sizeof(SatanPart));task->data[0]=s;if(!s)SatanOutOfMemory();
memset(s,0,sizeof(SatanPart));
s->field_01=0;s->field_00=0;s->anime=6;s->phase=0;s->lastState=0;s->state=0;
s->pos.x=((SatanPart*)task->owner->data[0])->pos.x;
s->pos.y=((SatanPart*)task->owner->data[0])->pos.y;
s->field_2E=0;s->scale=0;s->z=300;
s->sprite.x=((s->pos.x>>16)-g_slgState.scrollX-320)*65536;
s->sprite.y=((s->pos.y>>16)-g_slgState.scrollY-240)*65536;
s->sprite.depth=300;s->sprite.flags=1;
SlgPlayAnime(g_satanImages,6,&s->sprite,4);SlgPlayAnimeOnce(&s->sprite.handle);
}

/* Once its animation is over: the owner's phase on, and the task ends. */
void SatanMahoujinRun(SlgTask* task)
{
    SatanPart *s = (SatanPart *)task->data[0];
    switch (s->state) {
    case 0:
        ++s->state;
    case 1:
        if (s->sprite.handle == 0)
            ++s->state;
        break;
    default:
        ++((SatanPart *)task->owner->data[0])->phase;
        ++task->state;
        break;
    }
}

void SatanMahoujinMultiRun(SlgTask*);
/* The five magic circles ("Satan::NormalAttack:MahoujinMulti", task->index 0-4). */
void SatanMahoujinMulti(SlgTask* task) {
 switch(task->state) { case 0:SatanMahoujinMultiStart(task);++task->state;
 case 1:SatanMahoujinMultiRun(task);break;
 default:SlgEndTask(task); }
}

/* A circle's state: animation index + 1 (1-5) at the owner's place, hidden (its scale grows from 0); the second in
   front (z -1000), the others behind (300). */
void SatanMahoujinMultiStart(SlgTask* task){
int SlgPlayAnimeOnce(...);
SatanPart* s=(SatanPart*)SlgAlloc(sizeof(SatanPart));task->data[0]=s;if(!s)SatanOutOfMemory();
memset(s,0,sizeof(SatanPart));
s->field_01=0;s->field_00=0;s->anime=task->arg+1;s->field_03=0;s->phase=0;s->lastState=0;s->state=0;
s->pos.x=((SatanPart*)task->owner->data[0])->pos.x;
s->pos.y=((SatanPart*)task->owner->data[0])->pos.y;
s->field_2E=0;s->scale=0;if(task->arg==1)s->z=-1000;else s->z=300;
s->sprite.x=((s->pos.x>>16)-g_slgState.scrollX-320)*65536;
s->sprite.y=((s->pos.y>>16)-g_slgState.scrollY-240)*65536;
s->sprite.depth=s->z;s->sprite.flags=0;
SlgPlayAnime(g_satanImages,s->anime,&s->sprite,4);
}

/* A circle, by its state: 0 (the first's: D_00AF9A30 set 2, unclear); 1 grows in 128 frames; 2 shown 90 frames
   (the first starts the bomb then); 3 shrinks in 128 frames (the others end then); 4 (the first) waits for the
   bomb's end (task->field_10 set); then the owner's phase on (the first's) and the task ends. Its scale every
   frame. */
void SatanMahoujinMultiRun(SlgTask* task) {
int GetGameTime(...),StopAnime(...),SlgScaleAnime(...);
int scale[2];SatanPart* s=(SatanPart*)task->data[0];
switch(s->state) {
case 0:if(!task->arg){D_00AF9A30=2;task->startTime=GetGameTime();}++s->state;
case 1:s->scale=(task->frames<<16)>>7;if(s->scale>=65536){s->scale=65536;task->startTime=GetGameTime();++s->state;}break;
case 2:if(task->frames<90)break;task->field_10=0;if(!task->arg)SlgStartTask(task,SatanMahoujinBomb,"Satan::NormalAttack:Mahoujin:Bomb");task->startTime=GetGameTime();++s->state;break;
case 3:s->scale=((task->frames*-65536)+65536)>>7;if(s->scale<=0){s->scale=0;if(!task->arg)++s->state;else s->state=100;}break;
case 4:if(!task->field_10)break;task->field_10=0;++s->state;break;
default:if(!task->arg)++((SatanPart*)task->owner->data[0])->phase;StopAnime(&s->sprite.handle);SlgEndTask(task);return;
}
scale[0]=scale[1]=s->scale;SlgScaleAnime(s->sprite.handle,scale);
}

void SatanMahoujinBombRun(SlgTask*);
/* The bomb ("Satan::NormalAttack:Mahoujin:Bomb"): shown until its animation ends. */
void SatanMahoujinBomb(SlgTask* task) {
 switch(task->state) { case 0:SatanMahoujinBombStart(task);++task->state;
 case 1:SatanMahoujinBombRun(task);break;
 default:SlgEndTask(task); }
}

/* Its state: animation 4 at the circle's place, in front. */
void SatanMahoujinBombStart(SlgTask* task){
int SlgPlayAnime(...),SlgPlayAnimeOnce(...);
SatanPart* s=(SatanPart*)SlgAlloc(sizeof(SatanPart));task->data[0]=s;if(!s)SatanOutOfMemory();memset(s,0,sizeof(SatanPart));
s->field_01=0;s->field_00=0;s->anime=4;s->phase=0;s->lastState=0;s->state=0;
s->pos.x=((SatanPart*)task->owner->data[0])->pos.x;
s->pos.y=((SatanPart*)task->owner->data[0])->pos.y;
s->field_2E=0;s->z=-1000;
s->sprite.x=((s->pos.x>>16)-g_slgState.scrollX-320)*65536;
s->sprite.y=((s->pos.y>>16)-g_slgState.scrollY-240)*65536;
s->sprite.depth=-1000;
s->sprite.flags=1;SlgPlayAnime(g_satanImages,4,&s->sprite,4);SlgPlayAnimeOnce(&s->sprite.handle);
}

/* Once its animation is over: the owner's field_10 counted (the circle waits for it), and the task ends. */
void SatanMahoujinBombRun(SlgTask* task)
{
    if (((SatanPart*)task->data[0])->sprite.handle == 0) {
        ++task->owner->field_10;
        SlgEndTask(task);
    }
}


int GetGameTime(...);
void SatanCriticalStart(SlgTask*);
void SatanCriticalRun(SlgTask*);
/* The critical attack ("Satan::CriticalAttack"): its state made, then run until it is over; then g_slgFlags' 0x80
   and D_00AF9D40 cleared, and the attack's step on. */
void SatanCritical(SlgTask* task) {
switch(task->state) { case 0: SatanCriticalStart(task); break; case 1: SatanCriticalRun(task); break; default: g_slgFlags &= 0xff7f; D_00AF9D40 = 0; ++g_satanActor->step; SlgEndTask(task); }
}

/* Its state; g_slgFlags' 0x80 and D_00AF9D40 set, the effects on. */
void SatanCriticalStart(SlgTask* task)
{
  SatanPart *s;
  s = (SatanPart *)SlgAlloc(sizeof(SatanPart));
  task->data[0] = s;
  if (s == 0) {
    SatanOutOfMemory();
  }
  memset(s, 0, sizeof(SatanPart));
  s->field_01 = 0;
  s->field_00 = 0;
  s->anime = 0;
  s->field_03 = 0;
  s->phase = 0;
  s->lastState = 0;
  s->state = 0;
  g_slgFlags |= 0x80;
  D_00AF9D40 = 1;
  ++task->state;
  g_saturnEffectsEnd = 0;
}

void SatanCriticalScroll(SlgTask*);
void SatanCriticalEye(SlgTask*);
void SatanCriticalStar(SlgTask*);
void SatanCriticalThunder(SlgTask*);
void SatanCriticalEnergy(SlgTask*);
void SatanCriticalFadeOut(SlgTask*);
void SatanCriticalHadouhou(SlgTask*);
/* The critical attack by its state (its phase 0 when it changes): the view moved to Satan, the eye, the star, the
   thunder, the lines and the energy, the fade, the Hadouhou (a beam: "wave cannon"); then it is over. */
void SatanCriticalRun(SlgTask* task)
{
  SatanPart* s = (SatanPart*)task->data[0];
  unsigned char state = s->state;
  if (s->lastState != state) {
    s->phase = 0;
  }
  s->lastState = state;
  switch (s->state) {
  case 0: SatanCriticalScroll(task); return;
  case 1: SatanCriticalEye(task); return;
  case 2: SatanCriticalStar(task); return;
  case 3: SatanCriticalThunder(task); return;
  case 4: SatanCriticalEnergy(task); return;
  case 5: SatanCriticalFadeOut(task); return;
  case 6: SatanCriticalHadouhou(task); return;
  default:
    ++task->state;
    return;
  }
}

void SaturnCriticalEye(SlgTask*);
void SaturnCriticalStar(SlgTask*);
void SaturnCriticalThunder(SlgTask*);
void SaturnCriticalLine(SlgTask*);
void SaturnCriticalEnergy(SlgTask*);
void SaturnCriticalHadouhou(SlgTask*);
/* The view moved to Satan in 60 frames, as the normal's (a frame further on each time); then state 1. */
void SatanCriticalScroll(SlgTask* task) {
 int GetGameTime(...);

 SatanPart* s=(SatanPart*)task->data[0];
 switch(s->phase) {
 case 0: {
  int x=g_slgState.scrollX;
  int y=g_slgState.scrollY;
  int x16=x<<16, y16=y<<16;
  g_satanScrollY=y16; g_satanScrollY0=y16;
  g_satanScrollX=x16; g_satanScrollX0=x16;
  s->speed.x=((0x53c-x)<<16)/0x3c;
  s->speed.y=((0xa0-g_slgState.scrollY)<<16)/0x3c;
  g_satanScrollStart=GetGameTime();
  ++s->phase;
 }
 case 1: {
  int elapsed=(GetGameTime()<g_satanScrollStart ? GetGameTime()-g_satanScrollStart : GetGameTime()-g_satanScrollStart)*60/1000;
  g_satanScrollX=s->speed.x*elapsed+g_satanScrollX0;
  g_satanScrollY=s->speed.y*elapsed+g_satanScrollY0;
  g_satanScrollX+=s->speed.x;
  g_satanScrollY+=s->speed.y;
  g_slgState.scrollX=(short)(g_satanScrollX>>16);
  g_slgState.scrollY=(short)(g_satanScrollY>>16);
  if(elapsed>=60) { task->field_10=0; g_slgState.scrollX=0x53c; g_slgState.scrollY=0xa0; ++s->phase; }
  break; }
 case 2: s->state=1; break;
 }
}

/* The eye: its task started; once it is shown (phase 2), state 2. */
void SatanCriticalEye(SlgTask* task)
{
  SatanPart* s = (SatanPart*)task->data[0];

  switch (s->phase) {
  case 0:
    SlgStartTask(task, SaturnCriticalEye, "Saturn::CriticalAttack:Eye");
    ++s->phase;
    break;
  case 2:
    s->state = 2;
    break;
  }
}


/* The star: its task started; once it is drawn (phase 2), state 3. */
void SatanCriticalStar(SlgTask* task)
{
  SatanPart* s = (SatanPart*)task->data[0];

  switch (s->phase) {
  case 0:
    SlgStartTask(task, SaturnCriticalStar, "Saturn::CriticalAttack:Star");
    ++s->phase;
    break;
  case 2:
    s->state = 3;
    break;
  }
}


/* The thunder: its task started; once it is over (phase 2), state 4. */
void SatanCriticalThunder(SlgTask* task)
{
  SatanPart* s = (SatanPart*)task->data[0];

  switch (s->phase) {
  case 0:
    SlgStartTask(task, SaturnCriticalThunder, "Saturn::CriticalAttack:Thunder");
    ++s->phase;
    break;
  case 2:
    s->state = 4;
    break;
  }
}

/* The lines and the energy: a line started every frame ("Line%d"); after 60 frames the energy's task; once it has
   grown (phase 4), state 5. */
void SatanCriticalEnergy(SlgTask* task){
int GetGameTime(...);

char name[256];SatanPart* s=(SatanPart*)task->data[0];
switch(s->phase){
case 0:g_saturnLineCount=0;++s->phase;task->startTime=GetGameTime();break;
case 1:if(task->frames>=60){task->field_10=0;++s->phase;}break;
case 2:SlgStartTask(task,SaturnCriticalEnergy,"Saturn::CriticalAttack:Energy");++s->phase;break;
case 3:break;
default:s->state=5;
}
wsprintfA(name,"Saturn::CriticalAttack:Line%d",g_saturnLineCount++);SlgStartTask(task,SaturnCriticalLine,name);
}


int SlgFadeToWhite(...);
int SlgIsFadeDone(...);
/* The fade (SlgFadeToWhite(32), unclear: over 32 frames); once it is over (SlgIsFadeDone), the effects end and
   state 6. */
void SatanCriticalFadeOut(SlgTask* task)
{
  SatanPart* s = (SatanPart*)task->data[0];

  switch (s->phase) {
  case 0:
    SlgFadeToWhite(0x20);
    ++s->phase;
  case 1:
    if (SlgIsFadeDone())
      ++s->phase;
    break;
  case 2:
    g_saturnEffectsEnd = 1;
    s->state = 6;
    break;
  }
}

/* The Hadouhou: the fade back (SlgFadeFromWhite(0)), the effects on again and its task started; once it is over
   (phase 2), the effects end and state 7: the attack is over. */
void SatanCriticalHadouhou(SlgTask* task)
{

    int SlgFadeFromWhite(...);
    SatanPart *s = (SatanPart *)task->data[0];
    switch (s->phase) {
    case 0:
        SlgFadeFromWhite(0);
        g_saturnEffectsEnd = 0;
        SlgStartTask(task, SaturnCriticalHadouhou, "Saturn::CriticalAttack:Hadouhou");
        ++s->phase;
        break;
    case 2:
        g_saturnEffectsEnd = 1;
        s->state = 7;
        break;
    }
}

void SaturnCriticalEyeStart(SlgTask*);
void SaturnCriticalEyeRun(SlgTask*);
/* The eye ("Saturn::CriticalAttack:Eye"): shown until the effects end. */
void SaturnCriticalEye(SlgTask* task) {
if(g_saturnEffectsEnd) task->state=100;
switch(task->state) {
case 0: SaturnCriticalEyeStart(task); ++task->state;
case 1: SaturnCriticalEyeRun(task); break;
default: SlgEndTask(task); break;
}
}

/* Its state: animation 0 at Satan's place, z -500. */
void SaturnCriticalEyeStart(SlgTask* task){
int SlgPlayAnime(...),SlgPlayAnimeOnce(...);
SatanPart* s=(SatanPart*)SlgAlloc(sizeof(SatanPart));task->data[0]=s;if(!s)SatanOutOfMemory();memset(s,0,sizeof(SatanPart));
s->field_01=0;s->field_00=0;s->anime=0;s->phase=0;s->lastState=0;s->state=0;
s->pos.x=0x6400000;
s->pos.y=0x1900000;
s->field_2E=0;s->z=-500;
s->sprite.x=(0x500-g_slgState.scrollX)*65536;
s->sprite.y=(0xa0-g_slgState.scrollY)*65536;
s->sprite.depth=-500;
s->sprite.flags=1;SlgPlayAnime(g_satanImages,0,&s->sprite,4);SlgPlayAnimeOnce(&s->sprite.handle);
}

/* Once its animation is over (its last frame stays): the owner's phase on. */
void SaturnCriticalEyeRun(SlgTask* task)
{
    SatanPart *s = (SatanPart *)task->data[0];
    switch (s->state) {
    case 0:
        ++s->state;
    case 1:
        if (s->sprite.handle == 0) {
            ++((SatanPart *)task->owner->data[0])->phase;
            ++s->state;
        }
        break;
    }
}

void SaturnCriticalStarStart(SlgTask*);
void SaturnCriticalStarRun(SlgTask*);
/* The star ("Saturn::CriticalAttack:Star"): drawn until the effects end. */
void SaturnCriticalStar(SlgTask* task) {
if(g_saturnEffectsEnd) task->state=100;
switch(task->state) {
case 0: SaturnCriticalStarStart(task); ++task->state;
case 1: SaturnCriticalStarRun(task); break;
default: SlgEndTask(task); break;
}
}

/* Its state: no line drawn yet (anime: the lines drawn), red (0x7C08), z -610. */
void SaturnCriticalStarStart(SlgTask* task)
{
  SatanPart *s;

  s = (SatanPart *)SlgAlloc(sizeof(SatanPart));
  task->data[0] = s;
  if (s == 0) {
    SatanOutOfMemory();
  }
  memset(s, 0, sizeof(SatanPart));
  s->field_01 = 0;
  s->field_00 = 0;
  s->anime = 0;
  s->field_03 = 0;
  s->phase = 0;
  s->lastState = 0;
  s->state = 0;
  s->pos.x = 0x1040000;
  s->pos.y = 0xf00000;
  s->color = 0x7c08;
  s->z = -610;
  return;
}

void SaturnCriticalStarDraw(SatanPart*);
/* The star, by its state: 0 the first line's growth a frame (to the next vertex in 15 frames); 1 the line grows,
   then the next, five of them; 2 the owner's phase on; 3 it blinks (red, then light red, every other frame). Drawn
   every frame. */
void SaturnCriticalStarRun(SlgTask* task) {
SatanPart *s=(SatanPart*)task->data[0];
switch(s->state) {
case 0:
g_saturnStarGrowX1=0;g_saturnStarGrowY1=0;g_saturnStarGrowX2=0;g_saturnStarGrowY2=0;
g_saturnStarStepX1=((D_00545F18[0]-D_00545F08[0])<<16)/15;
g_saturnStarStepY1=((D_00545F1C[0]-D_00545F0C[0])<<16)/15;
g_saturnStarStepX2=((D_00545F20[0]-D_00545F10[0])<<16)/15;
g_saturnStarStepY2=((D_00545F24[0]-D_00545F14[0])<<16)/15;
++s->state;task->startTime=GetGameTime();break;
case 1:
g_saturnStarGrowX1=task->frames*g_saturnStarStepX1;
g_saturnStarGrowY1=task->frames*g_saturnStarStepY1;
g_saturnStarGrowX2=task->frames*g_saturnStarStepX2;
g_saturnStarGrowY2=task->frames*g_saturnStarStepY2;
if(task->frames>=15) {
g_saturnStarGrowX1=D_00545F18[s->anime*4];
g_saturnStarGrowY1=D_00545F1C[s->anime*4];
g_saturnStarGrowX2=D_00545F20[s->anime*4];
g_saturnStarGrowY2=D_00545F24[s->anime*4];
task->field_10=0;
++s->anime;
if(s->anime>=5) {++s->state;break;}
g_saturnStarGrowX1=0;g_saturnStarGrowY1=0;g_saturnStarGrowX2=0;g_saturnStarGrowY2=0;
g_saturnStarStepX1=((D_00545F18[s->anime*4]-D_00545F08[s->anime*4])<<16)/15;
g_saturnStarStepY1=((D_00545F1C[s->anime*4]-D_00545F0C[s->anime*4])<<16)/15;
g_saturnStarStepX2=((D_00545F20[s->anime*4]-D_00545F10[s->anime*4])<<16)/15;
g_saturnStarStepY2=((D_00545F24[s->anime*4]-D_00545F14[s->anime*4])<<16)/15;
task->startTime=GetGameTime();
}break;
case 2:
++((SatanPart*)task->owner->data[0])->phase;
task->field_10=0;++s->state;
case 3:
task->field_10^=1;
if(!task->field_10) s->color=0x7c00;
else s->color=0x7fec;
}SaturnCriticalStarDraw(s);
}

/* The star's vertices (D_00545F08 on: six, each two points, a line's two edges; pixels from the screen's
   middle). */
struct SaturnStarVertex { SlgPoint edges[2]; };
#define SATURN_STAR ((SaturnStarVertex*)D_00545F08)

/* The star's lines drawn (polygons): those done from a vertex to the next, then the one growing. */
void SaturnCriticalStarDraw(SatanPart* s) {
int SlgPutPolygon(...);

int i;
for(i=0;i<s->anime;++i){
g_saturnStarLines[i].color=s->color;
g_saturnStarLines[i].z=s->z;
g_saturnStarLines[i].pos.x=0;
g_saturnStarLines[i].pos.y=0;
g_saturnStarLines[i].corners[0].x=SATURN_STAR[i].edges[0].x;
g_saturnStarLines[i].corners[0].y=SATURN_STAR[i].edges[0].y;
g_saturnStarLines[i].corners[1].x=SATURN_STAR[i+1].edges[0].x;
g_saturnStarLines[i].corners[1].y=SATURN_STAR[i+1].edges[0].y;
g_saturnStarLines[i].corners[2].x=SATURN_STAR[i+1].edges[1].x;
g_saturnStarLines[i].corners[2].y=SATURN_STAR[i+1].edges[1].y;
g_saturnStarLines[i].corners[3].x=SATURN_STAR[i].edges[1].x;
g_saturnStarLines[i].corners[3].y=SATURN_STAR[i].edges[1].y;
SlgPutPolygon(0,&g_saturnStarLines[i],4);
}
if(s->anime<5){
g_saturnStarLines[i].color=s->color;
g_saturnStarLines[i].z=s->z;
g_saturnStarLines[i].pos.x=0;
g_saturnStarLines[i].pos.y=0;
g_saturnStarLines[i].corners[0].x=SATURN_STAR[i].edges[0].x;   /* (stored twice: the game's) */
g_saturnStarLines[i].corners[0].x=SATURN_STAR[s->anime].edges[0].x;
g_saturnStarLines[i].corners[0].y=SATURN_STAR[s->anime].edges[0].y;
g_saturnStarLines[i].corners[1].x=SATURN_STAR[s->anime].edges[0].x+(g_saturnStarGrowX1>>16);
g_saturnStarLines[i].corners[1].y=SATURN_STAR[s->anime].edges[0].y+(g_saturnStarGrowY1>>16);
g_saturnStarLines[i].corners[2].x=SATURN_STAR[s->anime].edges[1].x+(g_saturnStarGrowX2>>16);
g_saturnStarLines[i].corners[2].y=SATURN_STAR[s->anime].edges[1].y+(g_saturnStarGrowY2>>16);
g_saturnStarLines[i].corners[3].x=SATURN_STAR[s->anime].edges[1].x;
g_saturnStarLines[i].corners[3].y=SATURN_STAR[s->anime].edges[1].y;
SlgPutPolygon(0,&g_saturnStarLines[i],4);
}
}

void SaturnCriticalThunderStart(SlgTask*);
void SaturnCriticalThunderRun(SlgTask*);
/* The thunder ("Saturn::CriticalAttack:Thunder"): shown until the effects end. */
void SaturnCriticalThunder(SlgTask* task) {
if(g_saturnEffectsEnd) task->state=100;
switch(task->state) {
case 0: SaturnCriticalThunderStart(task); ++task->state;
case 1: SaturnCriticalThunderRun(task); break;
default: SlgEndTask(task); break;
}
}

/* Its state: animation 1 at 0x638, 0x1BE on the map (Satan's chest; the lines and the energy gather there), z
   -650. */
void SaturnCriticalThunderStart(SlgTask* task) {
int SlgPlayAnime(...),SlgPlayAnimeOnce(...);
SatanPart* s=(SatanPart*)SlgAlloc(sizeof(SatanPart));
task->data[0]=s;
if(!s)SatanOutOfMemory();
memset(s,0,sizeof(SatanPart));
s->field_01=0;s->field_00=0;s->anime=1;s->phase=0;s->lastState=0;s->state=0;
s->pos.x=0x6380000;
s->pos.y=0x1be0000;
s->field_2E=0;
s->z=-650;
s->sprite.x=(0x4f8-g_slgState.scrollX)<<16;
s->sprite.y=(0xce-g_slgState.scrollY)<<16;
s->sprite.depth=-650;
s->sprite.flags=1;
SlgPlayAnime(g_satanImages,1,&s->sprite,4);
SlgPlayAnimeOnce(&s->sprite.handle);
}

/* Animations 1, 2 and 3 in turn; then the owner's phase on. */
void SaturnCriticalThunderRun(SlgTask* task){
int SlgPlayAnime(...),SlgPlayAnimeOnce(...);
SatanPart* s=(SatanPart*)task->data[0];
switch(s->state){
case 0:++s->state;
case 1:if(!s->sprite.handle){s->field_01=0;s->field_00=0;s->anime=2;++s->state;SlgPlayAnime(g_satanImages,2,&s->sprite,4);SlgPlayAnimeOnce(&s->sprite.handle);}break;
case 2:if(!s->sprite.handle){s->field_01=0;s->field_00=0;s->anime=3;++s->state;SlgPlayAnime(g_satanImages,3,&s->sprite,4);SlgPlayAnimeOnce(&s->sprite.handle);}break;
case 3:++((SatanPart*)task->owner->data[0])->phase;++s->state;break;
}}

void SaturnCriticalLineStart(SlgTask*);
void SaturnCriticalLineRun(SlgTask*);
/* A line ("Saturn::CriticalAttack:Line%d"): flies until it reaches the middle or the effects end. */
void SaturnCriticalLine(SlgTask* task) {
if(g_saturnEffectsEnd) task->state=100;
switch(task->state) {
case 0: SaturnCriticalLineStart(task); ++task->state;
case 1: SaturnCriticalLineRun(task); break;
default: SlgEndTask(task); break;
}
}

/* Its state (not cleared): from a random place 0x3C0 pixels round the middle (0x638, 0x1BE), heading to it at 24
   pixels a frame; white, z -620. */
void SaturnCriticalLineStart(SlgTask* task){
int SlgRand(...),SlgCos(...),SlgSin(...),SlgFxMul(...),SlgAtan2(...),GetGameTime(...);
SatanPart* s=(SatanPart*)SlgAlloc(sizeof(SatanPart));task->data[0]=s;if(!s)SatanOutOfMemory();
s->field_01=0;s->field_00=0;s->anime=1;s->phase=0;s->lastState=0;s->state=0;
s->angle=(SlgRand()>>4)&511;
s->pos.x=SlgFxMul(0x3c00000,SlgCos((int)s->angle)<<2)+0x6380000;
s->pos.y=SlgFxMul(0x3c00000,SlgSin((int)s->angle)<<2)+0x1be0000;
s->start.x=s->pos.x;s->start.y=s->pos.y;
s->angle=SlgAtan2(0x1be0000-s->pos.y,0x6380000-s->pos.x);
s->speed.x=SlgFxMul(0x180000,SlgCos((int)s->angle)<<2);
s->speed.y=SlgFxMul(0x180000,SlgSin((int)s->angle)<<2);
s->color=0xffff;s->z=-620;task->startTime=GetGameTime();
}

void SaturnCriticalLineDraw(SatanPart*);
/* The line moved on from where it started, frame by frame (turning to the middle each frame), until it is within
   16 pixels of it (then the task ends); drawn every frame. */
void SaturnCriticalLineRun(SlgTask* task){
int SlgAtan2(...),SlgCos(...),SlgSin(...),SlgFxMul(...);
SatanPart* s=(SatanPart*)task->data[0];
switch(s->state){
case 0:++s->state;
case 1:
s->pos.x=s->start.x;s->pos.y=s->start.y;
for(int i=0;i<task->frames;++i){
s->angle=SlgAtan2(0x1be0000-s->pos.y,0x6380000-s->pos.x);
s->speed.x=SlgFxMul(0x180000,SlgCos((int)s->angle)<<2);
s->speed.y=SlgFxMul(0x180000,SlgSin((int)s->angle)<<2);
s->pos.x+=s->speed.x;s->pos.y+=s->speed.y;
if(s->pos.x>0x6280000&&s->pos.x<0x6480000&&s->pos.y>0x1ae0000&&s->pos.y<0x1ce0000){++task->state;break;}
}
break;
}
SaturnCriticalLineDraw(s);
}

/* The line drawn: a polygon at its place (on the screen: from its middle), 96 pixels along its heading and 2 wide
   (the corners' offsets: 2 across the heading's sign). */
void SaturnCriticalLineDraw(SatanPart* s){
int SlgCos(...),SlgSin(...),SlgPutPolygon(...);
int u,v,b,r,d,x,y;
x=s->pos.x>>16;
y=s->pos.y>>16;
x-=g_slgState.scrollX+320;
y-=g_slgState.scrollY+240;
u=SlgCos((s->angle-256)&511)*96;
v=SlgSin((s->angle-256)&511)*96;
u>>=14;
v>>=14;
if(u==0){d=abs(v);r=(-v*2)/d;b=0;}
else {if(v==0)d=v;else{d=abs(v);d=(-v*2)/d;}b=(-u*2)/abs(u);r=d;}
s->polygon.corners[1].x=u;
s->polygon.color=s->color;
s->polygon.z=s->z;
s->polygon.pos.x=x<<16;s->polygon.pos.y=y<<16;
s->polygon.corners[0].x=0;s->polygon.corners[0].y=0;
s->polygon.corners[1].y=v;
u+=r;
s->polygon.corners[2].x=u;
s->polygon.corners[2].y=b+v;
s->polygon.corners[3].x=r;s->polygon.corners[3].y=b;
SlgPutPolygon(0,&s->polygon,4);
}

void StopAnime(int* anime);
int SlgScaleAnime(...);

void SaturnCriticalEnergyStart(SlgTask*);
void SaturnCriticalEnergyRun(SlgTask*);
/* The energy ("Saturn::CriticalAttack:Energy"): grows until the effects end. */
void SaturnCriticalEnergy(SlgTask* task) {
if(g_saturnEffectsEnd) task->state=100;
switch(task->state) {
case 0: SaturnCriticalEnergyStart(task); ++task->state;
case 1: SaturnCriticalEnergyRun(task); break;
default: StopAnime(&((SatanPart*)task->data[0])->sprite.handle); SlgEndTask(task); break;
}
}

/* Its state: animation 6 at the middle, scaled to 0, z -600. */
void SaturnCriticalEnergyStart(SlgTask* task)
{
  int SlgPlayAnime(...);
  int SlgScaleAnime(...);
  int GetGameTime(...);
  SatanPart *s;
  int scale[2];

  s = (SatanPart *)SlgAlloc(sizeof(SatanPart));
  task->data[0] = s;
  if (s == 0) {
    SatanOutOfMemory();
  }
  memset(s, 0, sizeof(SatanPart));
  s->field_01 = 0;
  s->field_00 = 0;
  s->anime = 6;
  s->field_03 = 0;
  s->phase = 0;
  s->lastState = 0;
  s->state = 0;
  s->pos.x = 0x6380000;
  s->pos.y = 0x1be0000;
  s->field_2E = 0;
  s->z = -600;
  s->scale = 0;
  s->sprite.x = (0x4f8 - g_slgState.scrollX) * 65536;
  s->sprite.y = (0xce - g_slgState.scrollY) * 65536;
  s->sprite.depth = -600;
  s->sprite.flags = 0;
  SlgPlayAnime(g_satanImages,6,&s->sprite,4);
  task->startTime = GetGameTime();
  scale[0] = scale[1] = s->scale;
  SlgScaleAnime(s->sprite.handle,scale);
}

/* It grows in 128 frames; then the owner's phase on. */
void SaturnCriticalEnergyRun(SlgTask* task) {
SatanPart* s=(SatanPart*)task->data[0]; int scale[2];
switch(s->state) {
case 0: ++s->state;
case 1: s->scale=(task->frames<<16)>>7; if(s->scale<65536) break; s->scale=65536; ++s->state; break;
case 2: ++((SatanPart*)task->owner->data[0])->phase; ++s->state; break;
}
scale[0]=scale[1]=s->scale; SlgScaleAnime(s->sprite.handle,scale);
}

void SaturnCriticalHadouhouStart(SlgTask*);
void SaturnCriticalHadouhouRun(SlgTask*);
/* The Hadouhou ("Saturn::CriticalAttack:Hadouhou"): the beam's head, until the effects end. */
void SaturnCriticalHadouhou(SlgTask* task) {
if(g_saturnEffectsEnd) task->state=100;
switch(task->state) {
case 0: SaturnCriticalHadouhouStart(task); ++task->state;
case 1: SaturnCriticalHadouhouRun(task); break;
default: StopAnime(&((SatanPart*)task->data[0])->sprite.handle); SlgEndTask(task); break;
}
}

void SaturnCriticalHadouhou2(SlgTask*);
void SaturnCriticalHadouhou3(SlgTask*);
/* Its state: animation 6 at the middle, z -600; its two other parts' tasks started (the head's glow, the beam);
   the map's scroll kept (in pixels). */
void SaturnCriticalHadouhouStart(SlgTask* task){
int SlgPlayAnime(...),GetGameTime(...);
SatanPart* s=(SatanPart*)SlgAlloc(sizeof(SatanPart));task->data[0]=s;if(!s)SatanOutOfMemory();memset(s,0,sizeof(SatanPart));
s->field_01=0;s->field_00=0;s->anime=6;s->field_03=0;s->phase=0;s->lastState=0;s->state=0;
s->pos.x=0x6380000;s->pos.y=0x1be0000;s->field_2E=0;s->z=-600;s->scale=0;
g_saturnHadouhouOut=0;SlgStartTask(task,SaturnCriticalHadouhou2,"Saturn::CriticalAttack:Hadouhou2");SlgStartTask(task,SaturnCriticalHadouhou3,"Saturn::CriticalAttack:Hadouhou3");
s->sprite.x=((s->pos.x>>16)-g_slgState.scrollX-320)*65536;
s->sprite.y=((s->pos.y>>16)-g_slgState.scrollY-240)*65536;
s->sprite.depth=s->z;s->sprite.flags=0;SlgPlayAnime(g_satanImages,s->anime,&s->sprite,4);
task->startTime=GetGameTime();s->start.x=s->pos.x;s->start.y=s->pos.y;g_satanScrollX0=g_slgState.scrollX;g_satanScrollY0=g_slgState.scrollY;
}

/* The head flies down to the left (20 pixels to the left and 10 down a frame), the view following (down to 384,
   then to the left down to 0), until it is past y 0x460: then g_saturnHadouhouOut. Drawn every frame. */
void SaturnCriticalHadouhouRun(SlgTask* task){
SatanPart* s=(SatanPart*)task->data[0];
switch(s->state){
case 0:++s->state;
case 1:g_slgState.scrollY=(short)task->frames*10+g_satanScrollY0;
if(g_slgState.scrollY>384)g_slgState.scrollY=384;
else{g_slgState.scrollX=g_satanScrollX0-(short)task->frames*20;if(g_slgState.scrollX<0)g_slgState.scrollX=0;}
s->pos.x=s->start.x-task->frames*0x140000;
s->pos.y=s->start.y+task->frames*0xa0000;
if(s->pos.y>0x4600000){g_saturnHadouhouOut=1;++s->state;}break;
case 3:++((SatanPart*)task->owner->data[0])->phase;++s->state;break;
}
s->sprite.x=((s->pos.x>>16)-g_slgState.scrollX-320)*65536;
s->sprite.y=((s->pos.y>>16)-g_slgState.scrollY-240)*65536;
SlgMoveAnime(s->sprite.handle,(SlgPoint*)&s->sprite.x);
}

void SaturnCriticalHadouhou2Start(SlgTask*);
void SaturnCriticalHadouhou2Run(SlgTask*);
/* The head's glow ("Saturn::CriticalAttack:Hadouhou2"): follows it until the effects end. */
void SaturnCriticalHadouhou2(SlgTask* task) {
if(g_saturnEffectsEnd) task->state=100;
switch(task->state) {
case 0: SaturnCriticalHadouhou2Start(task); ++task->state;
case 1: SaturnCriticalHadouhou2Run(task); break;
default: StopAnime(&((SatanPart*)task->data[0])->sprite.handle); SlgEndTask(task); break;
}
}

/* Its state: animation 5 at the head, z -610. */
void SaturnCriticalHadouhou2Start(SlgTask* task)
{
  int SlgPlayAnime(...);
  int GetGameTime(...);
  SatanPart *s;

  s = (SatanPart *)SlgAlloc(sizeof(SatanPart));
  task->data[0] = s;
  if (s == 0) {
    SatanOutOfMemory();
  }
  memset(s, 0, sizeof(SatanPart));
  s->field_01 = 0;
  s->field_00 = 0;
  s->anime = 5;
  s->field_03 = 0;
  s->phase = 0;
  s->lastState = 0;
  s->state = 0;
  s->pos.x = ((SatanPart*)task->owner->data[0])->pos.x;
  s->pos.y = ((SatanPart*)task->owner->data[0])->pos.y;
  s->field_2E = 0;
  s->z = -610;
  s->scale = 0;
  s->sprite.x = ((s->pos.x >> 16) - g_slgState.scrollX - 0x140) * 65536;
  s->sprite.y = ((s->pos.y >> 16) - g_slgState.scrollY - 0xf0) * 65536;
  s->sprite.depth = -610;
  s->sprite.flags = 0;
  SlgPlayAnime(g_satanImages,5,&s->sprite,4);
  task->startTime = GetGameTime();
}

/* At the head, drawn. */
void SaturnCriticalHadouhou2Run(SlgTask* task) { SatanPart* s=(SatanPart*)task->data[0]; s->pos.x=((SatanPart*)task->owner->data[0])->pos.x; s->pos.y=((SatanPart*)task->owner->data[0])->pos.y; s->sprite.x=((s->pos.x>>16)-g_slgState.scrollX-320)*65536; s->sprite.y=((s->pos.y>>16)-g_slgState.scrollY-240)*65536; SlgMoveAnime(s->sprite.handle,(SlgPoint*)&s->sprite.x); }

void SaturnCriticalHadouhou3Start(SlgTask*);
void SaturnCriticalHadouhou3Run(SlgTask*);
/* The beam ("Saturn::CriticalAttack:Hadouhou3"): stretched from the middle to the head until the effects end. */
void SaturnCriticalHadouhou3(SlgTask* task) {
if(g_saturnEffectsEnd) task->state=100;
switch(task->state) {
case 0: SaturnCriticalHadouhou3Start(task); ++task->state;
case 1: SaturnCriticalHadouhou3Run(task); break;
default: StopAnime(&((SatanPart*)task->data[0])->sprite.handle); SlgEndTask(task); break;
}
}

/* Its state: animation 7 at the head, turned along its way (SlgAtan2(-50, 100)), z -605. */
void SaturnCriticalHadouhou3Start(SlgTask* task){
int SlgPlayAnime(...),GetGameTime(...),SlgAtan2(...),SlgRotateAnime(...);
SatanPart* s=(SatanPart*)SlgAlloc(sizeof(SatanPart));task->data[0]=s;if(!s)SatanOutOfMemory();memset(s,0,sizeof(SatanPart));
s->field_01=0;s->field_00=0;s->anime=7;s->field_03=0;s->phase=0;s->lastState=0;s->state=0;
s->pos.x=((SatanPart*)task->owner->data[0])->pos.x;
s->pos.y=((SatanPart*)task->owner->data[0])->pos.y;
s->start.x=s->pos.x;s->start.y=s->pos.y;
s->field_2E=0;s->z=-605;s->scale=65536;
s->sprite.x=((s->pos.x>>16)-g_slgState.scrollX-320)*65536;
s->sprite.y=((s->pos.y>>16)-g_slgState.scrollY-240)*65536;
s->sprite.depth=-605;s->sprite.flags=0;SlgPlayAnime(g_satanImages,7,&s->sprite,4);
SlgRotateAnime(s->sprite.handle,SlgAtan2(-50,100));task->startTime=GetGameTime();
}

#pragma intrinsic(sqrt)
/* The beam, by its state: 0 its end moves as the head does while on the screen, its length (x scale) the distance
   from its start (16 pixels: 1); once the head is out, 1: it narrows in 32 frames (its y scale; its x scale as the
   game leaves it: unset), then the owner's state on. Drawn every frame. */
void SaturnCriticalHadouhou3Run(SlgTask* task){
int GetGameTime(...);
SatanPart* s=(SatanPart*)task->data[0];int scale[2];
switch(s->state){
case 0:
if(s->pos.x>=(g_slgState.scrollX-64)*65536){s->pos.x=s->start.x-task->frames*0x140000;s->pos.y=task->frames*0xa0000+s->start.y;}
{int dx=(short)((s->pos.x-s->start.x)>>16),dy=(short)((s->pos.y-s->start.y)>>16);
s->scale=((int)sqrt((double)(dx*dx+dy*dy))<<16)/16;}
if(g_saturnHadouhouOut==1){++s->state;task->startTime=GetGameTime();s->start.x=s->pos.x;}
scale[0]=s->scale;scale[1]=65536;SlgScaleAnime(s->sprite.handle,scale);break;
case 1:
s->scale=65536-((task->frames*65536)>>5);
if(s->scale<=0){s->scale=0;++((SatanPart*)task->owner->data[0])->state;++s->state;}
scale[1]=s->scale;SlgScaleAnime(s->sprite.handle,scale);break;
}
s->sprite.x=((s->pos.x>>16)-g_slgState.scrollX-320)*65536;
s->sprite.y=((s->pos.y>>16)-g_slgState.scrollY-240)*65536;
SlgMoveAnime(s->sprite.handle,(SlgPoint*)&s->sprite.x);
}
void SatanCritical2Start(SlgTask*);
void SatanCritical2Run(SlgTask*);
/* The second critical attack ("Satan::Critical2Attack"): the effects on, its state made, then run until it is over;
   then the effects end and the attack's step on. */
void SatanCritical2(SlgTask* task) {
switch(task->state) { case 0: g_saturnEffectsEnd=0; SatanCritical2Start(task); break; case 1: SatanCritical2Run(task); break; default: g_saturnEffectsEnd=1; ++g_satanActor->step; SlgEndTask(task); }
}

/* Its state. */
void SatanCritical2Start(SlgTask* task)
{
  SatanPart *s;

  s = (SatanPart *)SlgAlloc(sizeof(SatanPart));
  task->data[0] = s;
  if (s == 0) {
    SatanOutOfMemory();
  }
  memset(s, 0, sizeof(SatanPart));
  s->field_01 = 0;
  s->field_00 = 0;
  s->anime = 0;
  s->field_03 = 0;
  s->phase = 0;
  s->lastState = 0;
  s->state = 0;
  ++task->state;
  return;
}

void SatanCritical2Scroll(SlgTask*);
void SatanCritical2Houseki(SlgTask*);
void SatanCritical2Winds(SlgTask*);
/* The second critical attack by its state (its phase 0 when it changes): the view moved to Satan, the jewel
   ("Houseki") and the clouds ("KumoByuu"), the winds ("Kaze") and the dust ("Tiri"); then it is over. */
void SatanCritical2Run(SlgTask* task) {
SatanPart *s=(SatanPart*)task->data[0];
if(s->lastState!=s->state) s->phase=0;
s->lastState=s->state;
switch(s->state) {
case 0: SatanCritical2Scroll(task); break;
case 1: SatanCritical2Houseki(task); break;
case 2: SatanCritical2Winds(task); break;
default: ++task->state; break;
}}

/* The view moved to Satan in 60 frames (as the normal's); then state 1. */
void SatanCritical2Scroll(SlgTask* task) {
 int GetGameTime(...);

 SatanPart* s=(SatanPart*)task->data[0];
 switch(s->phase) {
 case 0: {
  int x=g_slgState.scrollX;
  int y=g_slgState.scrollY;
  int x16=x<<16, y16=y<<16;
  g_satanScrollY=y16; g_satanScrollY0=y16;
  g_satanScrollX=x16; g_satanScrollX0=x16;
  s->speed.x=((0x53c-x)<<16)/0x3c;
  s->speed.y=((0xa0-g_slgState.scrollY)<<16)/0x3c;
  ++s->phase;
  g_satanScrollStart=GetGameTime();
 }
 case 1: {
  int elapsed=(GetGameTime()<g_satanScrollStart ? GetGameTime()-g_satanScrollStart : GetGameTime()-g_satanScrollStart)*60/1000;
  g_satanScrollX=s->speed.x*elapsed+g_satanScrollX0;
  g_satanScrollY=s->speed.y*elapsed+g_satanScrollY0;
  g_slgState.scrollX=(short)(g_satanScrollX>>16);
  g_slgState.scrollY=(short)(g_satanScrollY>>16);
  if(elapsed>=60) { task->field_10=0; g_slgState.scrollX=0x53c; g_slgState.scrollY=0xa0; ++s->phase; }
  break; }
 case 2: s->state=1; break;
 }
}

void SaturnCritical2Houseki(SlgTask*);
void SaturnCritical2KumoByuu(SlgTask*);
/* The jewel and the clouds: their tasks started; once the jewel is shown (phase 2), state 2. */
void SatanCritical2Houseki(SlgTask* task)
{
  SatanPart* s = (SatanPart*)task->data[0];

  switch (s->phase) {
  case 0:
    SlgStartTask(task, SaturnCritical2Houseki, "Saturn::Critical2:Houseki");
    SlgStartTask(task, SaturnCritical2KumoByuu, "Saturn::Critical2:KumoByuu");
    ++s->phase;
    break;
  case 2:
    s->state = 2;
    break;
  }
}

/* The winds: after 120 frames four winds ("Kaze:%d", 16 frames apart: task->children counts those running), the
   view moving down to the left meanwhile (6 and 12 pixels a frame, to 0x180 and 0x140); once they are over, state 7.
   A dust's task every frame ("Tiri:%d"). */
void SatanCritical2Winds(SlgTask* task) {
int GetGameTime(...);
void SatanCritical2Kaze(SlgTask*);void SatanCritical2Tiri(SlgTask*);


char name[256];
SatanPart* s=(SatanPart*)task->data[0];
switch(s->phase) {
case 0:
g_satanTiriCount=0;
task->startTime=GetGameTime();
task->frames=0;
++s->phase;
case 1:
if(task->frames>=0x78) {
task->field_10=0;
task->startTime=GetGameTime();
g_satanScrollX0=g_slgState.scrollX;
g_satanScrollY0=g_slgState.scrollY;
g_satanCritical2ScrollStart=GetGameTime();
++s->phase;
}
break;
case 2:
if(task->frames>=0x10) {
task->startTime=GetGameTime();
wsprintfA(name,"Satan::Critical2:Kaze:%d",task->children);
SlgTask* wind=SlgStartTask(task,SatanCritical2Kaze,name);
if(wind) {
wind->arg=(char)task->children;
++task->children;
if(task->children>=4) ++s->phase;
}
}
break;
case 3:
if(task->children==0) ++s->phase;
break;
default:
s->state=7;
}
int n=g_satanTiriCount++;
wsprintfA(name,"Satan::Critical2:Tiri:%d",n);
SlgStartTask(task,SatanCritical2Tiri,name);
if(s->phase==2 || s->phase==3) {
int elapsed=(GetGameTime()<g_satanCritical2ScrollStart?GetGameTime()-g_satanCritical2ScrollStart:GetGameTime()-g_satanCritical2ScrollStart)*60/1000;
g_slgState.scrollY=g_satanScrollY0+elapsed*6;
if(g_slgState.scrollY>0x180) g_slgState.scrollY=0x180;
g_slgState.scrollX=g_satanScrollX0-elapsed*12;
if(g_slgState.scrollX<0x140) g_slgState.scrollX=0x140;
}
}

void SaturnCritical2HousekiStart(SlgTask*);
void SaturnCritical2HousekiRun(SlgTask*);
/* The jewel ("Saturn::Critical2:Houseki"): shown until the effects end. */
void SaturnCritical2Houseki(SlgTask* task) {
if(g_saturnEffectsEnd) task->state=100;
switch(task->state) {
case 0: SaturnCritical2HousekiStart(task); ++task->state;
case 1: SaturnCritical2HousekiRun(task); break;
default: StopAnime(&((SatanPart*)task->data[0])->sprite.handle); SlgEndTask(task); break;
}
}

/* Its state: animation 0 at Satan's place, z -500. */
void SaturnCritical2HousekiStart(SlgTask* task){
int SlgPlayAnime(...),SlgPlayAnimeOnce(...);
SatanPart* s=(SatanPart*)SlgAlloc(sizeof(SatanPart));task->data[0]=s;if(!s)SatanOutOfMemory();memset(s,0,sizeof(SatanPart));
s->field_01=0;s->field_00=0;s->anime=0;s->phase=0;s->lastState=0;s->state=0;
s->pos.x=0x6400000;
s->pos.y=0x1900000;
s->field_2E=0;s->z=-500;
s->sprite.x=(0x500-g_slgState.scrollX)*65536;
s->sprite.y=(0xa0-g_slgState.scrollY)*65536;
s->sprite.depth=-500;
s->sprite.flags=1;SlgPlayAnime(g_satanImages,0,&s->sprite,4);SlgPlayAnimeOnce(&s->sprite.handle);
}

/* Once its animation is over, the owner's phase on; drawn where it is (the view moves). */
void SaturnCritical2HousekiRun(SlgTask* task) {
  SatanPart* s=(SatanPart*)task->data[0];
  switch(s->state) {
  case 0: ++s->state;
  case 1: if(!s->sprite.handle) { ++((SatanPart*)task->owner->data[0])->phase; ++s->state; } break;
  }
  s->sprite.x=((s->pos.x>>16)-g_slgState.scrollX-320)*65536;
  s->sprite.y=((s->pos.y>>16)-g_slgState.scrollY-240)*65536;
  SlgMoveAnime(s->sprite.handle,(SlgPoint*)&s->sprite.x);
}

void SatanCritical2TiriStart(SlgTask*);
void SatanCritical2TiriRun(SlgTask*);
/* A dust ("Satan::Critical2:Tiri:%d"): blows across the view until it is out of it, or the effects end. */
void SatanCritical2Tiri(SlgTask* task) {
if(g_saturnEffectsEnd) task->state=100;
switch(task->state) {
case 0: SatanCritical2TiriStart(task); ++task->state;
case 1: SatanCritical2TiriRun(task); break;
default: StopAnime(&((SatanPart*)task->data[0])->sprite.handle); SlgEndTask(task); break;
}
}




/* region E's: an actor taken off the map's cells (SlgTakeActorOffCell), put back on them (SlgPutActorOnCell); EventPlaceActor
   unclear (region G's, of the actor blown) */
void SlgTakeActorOffCell(...),EventPlaceActor(...),SlgPutActorOnCell(...);

void SatanCritical2KazeStart(SlgTask*);
void SatanCritical2KazeRun(SlgTask*);
void SaturnCritical2KumoByuuStart(SlgTask*);
void SaturnCritical2KumoByuuRun(SlgTask*);
void SlgSetPlanePos(int,int,int);       /* unclear */

/* Its state: animation 2, from a random place on the view's top edge (64 pixels above it) or right edge (64
   pixels right of it), z -700. */
void SatanCritical2TiriStart(SlgTask* task){
int SlgRand(...),SlgPlayAnime(...),GetGameTime(...);

SatanPart* s=(SatanPart*)SlgAlloc(sizeof(SatanPart));task->data[0]=s;if(!s)SatanOutOfMemory();memset(s,0,sizeof(SatanPart));
s->field_01=0;s->field_00=0;s->anime=2;s->field_03=0;s->phase=0;s->lastState=0;s->state=0;
switch((SlgRand()>>8)&1){
case 0:
s->pos.x=((SlgRand()>>8)%640+g_slgState.scrollX)*65536;
s->pos.y=(g_slgState.scrollY-64)*65536;break;
case 1:
s->pos.x=(g_slgState.scrollX+704)*65536;
s->pos.y=((SlgRand()>>8)%480+g_slgState.scrollY)*65536;break;
}
s->field_2E=0;s->z=-700;
s->sprite.x=((s->pos.x>>16)-g_slgState.scrollX-320)*65536;
s->sprite.y=((s->pos.y>>16)-g_slgState.scrollY-240)*65536;
s->sprite.depth=-700;s->sprite.flags=0;
SlgPlayAnime(g_satanImages,s->anime,&s->sprite,4);
task->startTime=GetGameTime();
s->start.x=s->pos.x;s->start.y=s->pos.y;
}

/* It moves 32 pixels to the left and 16 down a frame, until it is out of the view (the task ends then); drawn. */
void SatanCritical2TiriRun(SlgTask* task) {
  SatanPart* s=(SatanPart*)task->data[0];
  switch(s->state) {
  case 0: ++s->state;
  case 1:
    s->pos.x=s->start.x-(task->frames<<21);
    s->pos.y=(task->frames<<20)+s->start.y;
    if(s->pos.x<g_slgState.scrollX<<16||s->pos.y>(g_slgState.scrollY+480)<<16) ++task->state;
  }
  s->sprite.x=((s->pos.x>>16)-g_slgState.scrollX-320)*65536;
  s->sprite.y=((s->pos.y>>16)-g_slgState.scrollY-240)*65536;
  SlgMoveAnime(s->sprite.handle,(SlgPoint*)&s->sprite.x);
}

/* A wind ("Satan::Critical2:Kaze:%d"): sweeps across the map until it is past it, or the effects end; then the
   owner's count of winds down. */
void SatanCritical2Kaze(SlgTask* task) {
if(g_saturnEffectsEnd) task->state=100;
switch(task->state) {
case 0: SatanCritical2KazeStart(task); ++task->state;
case 1: SatanCritical2KazeRun(task); break;
default: StopAnime(&((SatanPart*)task->data[0])->sprite.handle); SlgEndTask(task); break;
}
}

/* Its state: animation 1 at the middle (Satan's chest), half its size, z -600. The first wind (index 0) keeps
   every actor's place and how far it may be blown (0x150 pixels: g_satanKazeStartPos, g_satanKazeDistance0). */
void SatanCritical2KazeStart(SlgTask* task){
int SlgPlayAnime(...),GetGameTime(...);


SatanPart* s=(SatanPart*)SlgAlloc(sizeof(SatanPart));task->data[0]=s;if(!s)SatanOutOfMemory();memset(s,0,sizeof(SatanPart));
s->field_01=0;s->field_00=0;s->anime=1;s->field_03=0;s->phase=0;s->lastState=0;s->state=0;
s->pos.x=0x6380000;s->pos.y=0x1be0000;
s->field_2E=0;s->z=-600;s->scale=0x8000;
s->sprite.x=(0x4f8-g_slgState.scrollX)*65536;
s->sprite.y=(0xce-g_slgState.scrollY)*65536;
s->sprite.depth=-600;s->sprite.flags=0;
SlgPlayAnime(g_satanImages,1,&s->sprite,4);task->startTime=GetGameTime();
s->start.x=s->pos.x;s->start.y=s->pos.y;s->startScale=s->scale;
if(task->arg==0){
 for(int i=0;i<(int)((*(int*)&g_slgState.actorCount)&65535);i++){
 g_satanKazeDistance[i]=0x1500000;g_satanKazeDistance0[i]=0x1500000;g_satanKazeHit[i]=0;D_00AF982C[i]=0;
 SlgPoint* pos=(SlgPoint*)&g_slgState.actors[i].x;
 g_satanKazeStartPos[i]=*pos;g_satanKazeStartPos2[i]=*pos;
 }
}
}

/* The wind, replayed from its start each frame: it moves 12 pixels to the left and 6 down a frame, growing to its
   full size, until it is past y 0x3E0 (then state 2: the owner's count down, the task ends). The first wind puts
   every actor back first (and takes the units of sides 0 and 1 off the map's cells), blows them each frame
   (SatanCritical2KazePush), then puts the units back on the cells. Drawn every frame. */
void SatanCritical2KazeRun(SlgTask* task){

void SatanCritical2KazePush(SatanPart*);
SatanPart* s=(SatanPart*)task->data[0];int scale[2];
switch(s->state){
case 0:++s->state;
case 1:{
if(!task->arg){int i=0;if((unsigned short)(*(int*)&g_slgState.actorCount)>0){do{*(SlgPoint*)&g_slgState.actors[i].x=g_satanKazeStartPos[i];g_satanKazeDistance[i]=g_satanKazeDistance0[i];if(g_slgState.actors[i].side==0||g_slgState.actors[i].side==1)if(g_slgState.actors[i].step!=255)SlgTakeActorOffCell(&g_slgState.actors[i]);++i;}while(i<(int)((*(int*)&g_slgState.actorCount)&65535));}}
s->pos.x=s->start.x;s->pos.y=s->start.y;s->scale=s->startScale;
for(int i=0;i<task->frames;++i){s->pos.x-=0xc0000;s->pos.y+=0x60000;if(s->pos.y>0x3e00000){++s->state;i=task->frames;}s->scale+=1024;if(s->scale>65536)s->scale=65536;if(!task->arg)SatanCritical2KazePush(s);}
if(!task->arg){int i=0;if((unsigned short)(*(int*)&g_slgState.actorCount)>0){do{SlgActor* a=&g_slgState.actors[i];if(a->side==0||a->side==1)if(a->step!=255)SlgPutActorOnCell(a);i += 1;}while(i<(int)((*(int*)&g_slgState.actorCount)&65535));}}break;}
case 2:--task->owner->children;++task->state;break;
}
s->sprite.x=((s->pos.x>>16)-g_slgState.scrollX-320)*65536;
s->sprite.y=((s->pos.y>>16)-g_slgState.scrollY-240)*65536;
SlgMoveAnime(s->sprite.handle,(SlgPoint*)&s->sprite.x);
scale[1]=s->scale;scale[0]=scale[1];SlgScaleAnime(s->sprite.handle,scale);
}

/* A frame of the wind: each unit of side 0 or 1 still standing (step not 255) it reaches (its left edge within 128
   pixels left of the unit, along the map's diagonal) and that may still be blown, with the units in a line behind
   it (each the cell down to the left of the one before: g_satanKazeChain), is blown 12 pixels to the left and 6
   down (taken off the map's cells and put back; once it has been blown its distance, onto the cell it is on) if the
   last of them is still on the map; else they all stay on their cells and are blown no more. */
void SatanCritical2KazePush(SatanPart* s){

int i;SlgActor *a;int k;
if((int)((*(int*)&g_slgState.actorCount)&65535)>0)memset(g_satanKazeHit,0,((*(int*)&g_slgState.actorCount)&65535)*4);
for(i=0,a=g_slgState.actors;i<(int)((*(int*)&g_slgState.actorCount)&65535);i++,a++){
if(g_satanKazeHit[i]||a->step==255||(a->side!=0&&a->side!=1))continue;
int distance=g_satanKazeDistance[i];if(distance<=0)continue;
int edge=(s->pos.x>>16)+((short)(a->y>>16)-(s->pos.y>>16))*2;
int x=(short)(a->x>>16);
if(edge>x||edge+128<x)continue;
int n=(*(int*)&g_slgState.actorCount)&65535;
g_satanKazeChain[0]=(short)i;g_satanKazeHit[g_satanKazeChain[0]]=1;int count=1;
int j;
do{SlgActor* b=g_slgState.actors;
for(j=0;j<n;++j,++b){
if(g_satanKazeHit[j]||b->step==255||(b->side!=0&&b->side!=1)||g_satanKazeDistance[i]<=0)continue;
if(g_slgState.actors[g_satanKazeChain[count-1]].x-0x300000==b->x&&g_slgState.actors[g_satanKazeChain[count-1]].y+0x180000==b->y){
g_satanKazeChain[count]=(short)j;g_satanKazeHit[(short)j]=1;++count;break;
}}}while(j!=n);
g_satanKazeChain[count]=-1;
int last=g_satanKazeChain[count-1]*212;  /* (the last actor by its byte offset, as the game's code has it) */
if(((SlgActor*)((char*)g_slgState.actors+last))->x>=0x300000&&((SlgActor*)((char*)g_slgState.actors+last))->y<=0x3480000){
for(k=0;k<count;k++){
SlgTakeActorOffCell(&g_slgState.actors[g_satanKazeChain[k]]);
int id=g_satanKazeChain[k];
g_slgState.actors[id].x-=0xc0000;g_slgState.actors[id].y+=0x60000;g_satanKazeDistance[id]-=0xc0000;
if(g_satanKazeDistance[id]<0){
g_slgState.actors[id].y=((g_slgState.actors[id].y>>16)/24)*0x180000;
g_slgState.actors[id].x=((g_slgState.actors[id].x>>16)/48+1)*0x300000;
}
EventPlaceActor(&g_slgState.actors[id]);SlgPutActorOnCell(&g_slgState.actors[g_satanKazeChain[k]]);
}}else{
for(k=0;k<count;k++){
int id=g_satanKazeChain[k];g_satanKazeDistance[id]=-100;
g_slgState.actors[id].y=((g_slgState.actors[id].y>>16)/24)*0x180000;
g_slgState.actors[id].x=((g_slgState.actors[id].x>>16)/48+1)*0x300000;
}}
}}

/* The clouds ("Saturn::Critical2:KumoByuu"): until the effects end or its owner has (its run function 0). */
void SaturnCritical2KumoByuu(SlgTask* task) {
if(g_saturnEffectsEnd) task->state=100;
if(task->owner->proc==0){ SlgEndTask(task); return; }
switch(task->state) {
case 0: SaturnCritical2KumoByuuStart(task); ++task->state;
case 1: SaturnCritical2KumoByuuRun(task); break;
default: SlgEndTask(task); break;
}
}

/* Its state: all 0. */
void SaturnCritical2KumoByuuStart(SlgTask* task)
{
  int GetGameTime(...);
  SatanPart *s;

  s = (SatanPart *)SlgAlloc(sizeof(SatanPart));
  task->data[0] = s;
  if (s == 0) {
    SatanOutOfMemory();
  }
  memset(s, 0, sizeof(SatanPart));
  s->field_01 = 0;
  s->field_00 = 0;
  s->anime = 0;
  s->field_03 = 0;
  s->phase = 0;
  s->lastState = 0;
  s->state = 0;
  s->speed.x = 0;
  s->speed.y = 0;
  s->pos.x = 0;
  s->pos.y = 0;
  s->start.x = 0;
  s->start.y = 0;
  s->startSpeed.x = 0;
  s->startSpeed.y = 0;
  task->startTime = GetGameTime();
  return;
}

/* A point replayed from its start each frame, sped up to the right (to 32 pixels a frame) and up; SlgSetPlanePos(1,
   its x, its y) every frame (unclear: the clouds' scroll). */
void SaturnCritical2KumoByuuRun(SlgTask* task){
SatanPart* s=(SatanPart*)task->data[0];
switch(s->state){
case 0: s->state++;
case 1:
s->speed.x=s->startSpeed.x;
s->speed.y=s->startSpeed.y;
s->pos.x=s->start.x;
s->pos.y=s->start.y;
for(int i=0;i<task->frames;i++){
int vx=s->speed.x+0x3000;
s->speed.y-=0x1800;
s->speed.x=vx;
if(vx>=0x200000){s->speed.x=0x200000;s->speed.y=0xfff00000;}
s->pos.x+=s->speed.x;
s->pos.y+=s->speed.y;
}
}
SlgSetPlanePos(1,(short)(s->pos.x>>16),(short)(s->pos.y>>16));
}

/* Satan's handler (unit 33, SATAN): the first time reset (SatanReset), then its action (if it has one). */
void SatanRunAction(SlgActor* actor,SlgPoint* at) {

int SatanReset(...);   /* (declared so: the game passes it both) */
if(actor->flags&0x400){
SatanReset(actor,at);  /* (the game passes both) */
actor->flags&=0xfffffbff;
}
MapObjectAction run=g_satanActions[actor->state];
if(run)run(actor,at);
}

/* Its reset: D_00AF9D40 cleared, then SatanAiReset (unclear). */
void SatanReset(void) {

    int SatanAiReset(...);
    D_00AF9D40 = 0;
    SatanAiReset();
}
