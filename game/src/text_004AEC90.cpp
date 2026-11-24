/* 6 functions from 0x004AEC90 to 0x004AF8E0: one of the game's original objects (an attack, entry point MariaAttack;
   it has no .data, only .bss). Maria's (attack 3 of g_attacks, whose first seven are Ogami, Sakura, Sumire, Maria,
   Iris, Kohran and Kanna, the Flower Division's order): her gun fires at the target (a muzzle flash on every
   target), and the spent casings fly out and bounce on the ground; the special (kind 1) is MariaSpecialAttack. */
#include "common.h"
#include <windows.h>
#include "slg.h"

/* A spent casing's flight: 16.16, per frame. */
struct MariaCasing {
    int duration;                       /* +0x00 frames (blinking in its second half) */
    int x, y;                           /* +0x04 */
    int ax, ay;                         /* +0x0C */
    int vx, vy;                         /* +0x14 */
    int startX, startY;                 /* +0x1C */
    int startVX, startVY;               /* +0x24 */
    int time;                           /* +0x2C when it was thrown (ms) */
};

/* The attack's state (0x388 bytes, operator new'd). */
struct MariaShot {
    int images;                         /* +0x000 image set 5: the gun's flash */
    int images2;                        /* +0x004 image set 6: the hits, the casings */
    MariaCasing casings[16];            /* +0x008 */
    SlgAnime* casingSprites[16];       /* +0x308 */
    int casingCount;                    /* +0x348 thrown so far */
    int waves;                          /* +0x34C the 8-frame periods counted */
    SlgPoint target;                    /* +0x350 (its y the ground the casings bounce on) */
    SlgAnime* parts[2];                /* +0x358 Maria's two parts */
    int field_360;                      /* +0x360 */
    int field_364;                      /* +0x364 */
    int targetCount;                    /* +0x368 */
    int field_36C[6];                   /* +0x36C */
    int start;                          /* +0x384 */
};
LAYOUT_CHECK(MariaShot, sizeof(MariaShot) == 0x388 && OFFSET_IS(MariaShot, casingSprites, 0x308) &&
             OFFSET_IS(MariaShot, targetCount, 0x368) && OFFSET_IS(MariaShot, start, 0x384));

/* The object's data, in the order the game has it. */
SlgAnime** g_mariaHits = 0;            /* the targets' hit sprites */
int D_00AFDF10 = 0; /* (nothing refers to it by its address) */
MariaShot* g_mariaShot = 0;



extern signed char g_slgDamageCount;
void SlgMapPointToScreen(SlgPoint*,int*);void SlgMoveAnime(int,int*);int SlgPlayAnime(int,int,SlgAnime*,int);int GetGameTime();
char MariaCriticalStep(unsigned char);
extern signed char g_slgDamageMembers[];

void MariaSpecialAttack(SlgActor*,SlgPoint*); void MariaNormalAttack(SlgActor*,SlgPoint*);



int GetGameTime();
int IsAnimeFinished(int);

/* The attack: the special (kind 1) is MariaSpecialAttack's. */
void MariaAttack(SlgActor* actor,SlgPoint* target) { if(actor->unit.attackKind==ATTACK_SPECIAL) { MariaSpecialAttack(actor,target); return; } MariaNormalAttack(actor,target); }
/* The normal and critical attacks: Maria's two parts and a hit on every target, then the casings (MariaNormalStep,
   MariaCriticalStep: steps 2-4), then the end (step 5). */
void MariaNormalAttack(SlgActor *actor, SlgPoint *target)
{
  int SlgLoadUnitImages(...);
  void SlgReleaseImages(int*);
  void SlgSkipAttack(SlgActor*);
  void SlgNewAnimes(SlgAnime**,SlgAnime*,int);
  int SlgPlayAnimeFlip(int,int,SlgAnime*,int,int);
  void SlgFreeAnimes(SlgAnime**,int);
  void SlgSetActorState(SlgActor*,int);
  unsigned char MariaNormalStep(unsigned char);
  short notCritical;
  short i;
  int offset;
  int index;
  unsigned int target8;
  int anime;
  int flip;
  int animes[2];
  
  switch(actor->step) {case 0: {
    g_mariaShot = (MariaShot*)::operator new(0x388);
    g_mariaShot->targetCount = (int)g_slgDamageCount;
    index = SlgLoadUnitImages(actor->unitType,5);
    g_mariaShot->images = index;
    index = SlgLoadUnitImages(actor->unitType,6);
    g_mariaShot->images2 = index;
    if ((g_mariaShot->images != 0) && (g_mariaShot->images2 != 0)) {
      actor->step = actor->step + 1;
      return;
    }
    SlgReleaseImages(&g_mariaShot->images);
    SlgReleaseImages(&g_mariaShot->images2);
    ::operator delete((void*)g_mariaShot);
    SlgSkipAttack(actor);
    return;
  }
  case 1: {
    SlgNewAnimes(g_mariaShot->parts,actor->anime,2);
    notCritical = actor->unit.attackKind!=ATTACK_CRITICAL;
    g_mariaShot->parts[0]->flags = 1;
    flip = 0;
    g_mariaShot->parts[1]->flags = 1;
    g_mariaShot->parts[1]->depth = actor->anime->depth + -1;
    switch(actor->facing) {
      case FACING_DOWN_LEFT:
        flip = 0x10;
      case FACING_DOWN_RIGHT:
        animes[0] = notCritical; animes[1] = notCritical;
        break;
      case FACING_UP_LEFT:
        flip = 0x10;
      case FACING_UP_RIGHT:
        animes[0] = 2 + notCritical; animes[1] = 2 + notCritical;
    }
    anime = SlgPlayAnimeFlip(g_mariaShot->images,animes[0],g_mariaShot->parts[0],4,flip);
    g_mariaShot->parts[0]->handle = anime;
    flip = SlgPlayAnimeFlip(g_mariaShot->images2,animes[1],g_mariaShot->parts[1],4,flip);
    g_mariaShot->parts[1]->handle = flip;
    g_mariaShot->casingCount = 0;
    g_mariaShot->waves = 0;
    g_mariaShot->target.x = target->x;
    g_mariaShot->target.y = target->y;
    g_mariaShot->field_364 = 0;
    SlgMoveAnime(g_mariaShot->parts[0]->handle,&g_mariaShot->target.x);
    SlgMoveAnime(g_mariaShot->parts[1]->handle,&g_mariaShot->target.x);
    g_mariaHits = (SlgAnime**)::operator new(g_mariaShot->targetCount << 2);
    SlgNewAnimes(g_mariaHits,actor->anime,g_mariaShot->targetCount);
    i = 0;
    if (0 < g_mariaShot->targetCount) {
      index = 0;
      do {
        *(unsigned char*)&target8 = g_slgDamageMembers[index];   /* (the index's byte into a register's low byte: the game's) */
        offset = (target8 & 255) * 0xd4;
        SlgMapPointToScreen((SlgPoint*)&g_mariaHits[index]->x,(int*)((char *)&g_slgState.actors[0].x + offset));
        g_mariaHits[index]->flip = ((SlgActor*)((char*)g_slgState.actors + offset))->anime->flip;
        g_mariaHits[index]->depth = ((SlgActor*)((char*)g_slgState.actors + offset))->anime->depth + -1;
        g_mariaHits[index]->flags = 0;
        if (actor->unit.attackKind == ATTACK_CRITICAL) {
          g_mariaHits[index]->handle = SlgPlayAnime(g_mariaShot->images2,6,g_mariaHits[index],4);
        }
        else {
          g_mariaHits[index]->handle = SlgPlayAnime(g_mariaShot->images2,5,g_mariaHits[index],4);
        }
        {
        SlgAnime *o = g_mariaHits[index];
        SlgMoveAnime(o->handle,&o->x);
        }
        i = i + 1;
        index = (int)i;
      } while (index < g_mariaShot->targetCount);
    }
    SlgNewAnimes(g_mariaShot->casingSprites,g_mariaShot->parts[0],0x10);
    flip = GetGameTime();
    g_mariaShot->start = flip;
    actor->step = actor->step + 1;
    return;
  }
  case 5: {
    g_mariaShot->target.x = target->x;
    g_mariaShot->target.y = target->y;
    SlgMoveAnime(g_mariaShot->parts[0]->handle,&g_mariaShot->target.x);
    SlgFreeAnimes(g_mariaShot->casingSprites,0x10);
    SlgFreeAnimes(g_mariaHits,g_mariaShot->targetCount);
    SlgFreeAnimes(g_mariaShot->parts,2);
    SlgReleaseImages(&g_mariaShot->images);
    SlgReleaseImages(&g_mariaShot->images2);
    ::operator delete((void*)g_mariaHits);
    ::operator delete((void*)g_mariaShot);
    g_mariaShot = 0;
    SlgSetActorState(actor,7);
    return;
  }
  default: if (g_mariaShot != 0) {
    g_mariaShot->target.x = target->x;
    g_mariaShot->target.y = target->y;
  }
  if(actor->unit.attackKind==ATTACK_CRITICAL) *(unsigned*)&actor->step=(unsigned char)MariaCriticalStep(*(unsigned char*)&actor->step);
else *(unsigned*)&actor->step=(unsigned char)MariaNormalStep(*(unsigned char*)&actor->step);
}}
/* The critical's steps: 115 frames, then 50 frames throwing a casing every 8, then until the flash's end. */
char MariaCriticalStep(unsigned char state) {

int GetGameTime();void MariaThrowCasing();void MariaMoveCasings();int IsAnimeFinished(int);
int now=GetGameTime();
int start=g_mariaShot->start;
int elapsed=(now>=start ? now-start : now-start)*60/1000;
switch(state) {
case 2: if(elapsed>=115) { g_mariaShot->field_364=0; g_mariaShot->start=now; ++state; } break;
case 3: if(elapsed/8>g_mariaShot->waves) { g_mariaShot->waves=elapsed/8; if(g_mariaShot->casingCount<16) MariaThrowCasing(); }
MariaMoveCasings();
if(elapsed>=50) { g_mariaShot->field_364=0; g_mariaShot->start=now; ++state; } break;
case 4: if(IsAnimeFinished(g_mariaShot->parts[0]->handle)) state=5; MariaMoveCasings(); break;
}
return state;
}

/* Moves the casings thrown: replays each one's flight from its start (bouncing on the target's y, at 5/8 of its
   speed), blinking in the second half of its time, gone after it. */
void MariaMoveCasings(){

void StopAnime(int*);void PauseAnime(int,int);void HideAnime(int);int SlgFxMul(int,int);
int now=GetGameTime();
for(short i=0;i<g_mariaShot->casingCount;i++){
int start=g_mariaShot->casings[i].time;
int elapsed=now>=start?now-start:now-start;elapsed*=60;elapsed/=1000;
int duration=g_mariaShot->casings[i].duration;
if(duration<elapsed)StopAnime(&g_mariaShot->casingSprites[i]->handle);
else{
if(elapsed>=duration/2){
if(!(elapsed&1)){PauseAnime(g_mariaShot->casingSprites[i]->handle,1);HideAnime(g_mariaShot->casingSprites[i]->handle);}
else PauseAnime(g_mariaShot->casingSprites[i]->handle,0);
}
g_mariaShot->casings[i].x=g_mariaShot->casings[i].startX;
g_mariaShot->casings[i].y=g_mariaShot->casings[i].startY;
g_mariaShot->casings[i].vx=g_mariaShot->casings[i].startVX;
g_mariaShot->casings[i].vy=g_mariaShot->casings[i].startVY;
for(short j=0;j<elapsed;j++){
if(g_mariaShot->casings[i].y>g_mariaShot->target.y){
int velocity=-g_mariaShot->casings[i].vy;int bounced=SlgFxMul(velocity,0xa000);g_mariaShot->casings[i].vy=bounced&0xffff0000;}
g_mariaShot->casings[i].vx+=g_mariaShot->casings[i].ax;
g_mariaShot->casings[i].x+=g_mariaShot->casings[i].vx;
g_mariaShot->casings[i].vy+=g_mariaShot->casings[i].ay;
g_mariaShot->casings[i].y+=g_mariaShot->casings[i].vy;
g_mariaShot->casings[i].y+=65536;
}
g_mariaShot->casingSprites[i]->x=g_mariaShot->casings[i].x;
g_mariaShot->casingSprites[i]->y=g_mariaShot->casings[i].y;
SlgAnime* obj=g_mariaShot->casingSprites[i];SlgMoveAnime(obj->handle,&obj->x);
}
}
}
/* Throws the next casing: from 32 pixels beside the target and 72 above (the side by the way Maria faces), at a
   random speed, falling at 1/4 pixel a frame per frame, for 40 frames. (Every access re-reads g_mariaShot and the
   count, as the game's: CASING is the casing being thrown.) */
void MariaThrowCasing() {
 int SlgRand(...);
#define CASING g_mariaShot->casings[g_mariaShot->casingCount]
#define SPRITE g_mariaShot->casingSprites[g_mariaShot->casingCount]
 CASING.vx=(((SlgRand()>>3)&3)-5)*0x8000;
 CASING.vy=(((SlgRand()>>3)&3)-6)*0x8000;
 {
  char c=g_mariaShot->parts[0]->bank;
  if(c==2||c==3){
   CASING.x=0x200000;
   CASING.y=0xffb80000;
   if(g_mariaShot->parts[0]->flip==0)
    CASING.vx=-CASING.vx;
   else
    CASING.x=-CASING.x;
  } else {
   CASING.x=0xfff00000;
   CASING.y=0xffc80000;
   if(g_mariaShot->parts[0]->flip==0x10){
   CASING.x=-CASING.x;
   CASING.vx=-CASING.vx;
   }
  }
 }
 CASING.x+=g_mariaShot->target.x;
 CASING.y+=g_mariaShot->target.y;
 CASING.ax=0;
 CASING.ay=0x4000;
 CASING.duration=0x28;
 CASING.time=GetGameTime();
 CASING.startX=CASING.x;
 CASING.startY=CASING.y;
 CASING.startVX=CASING.vx;
 CASING.startVY=CASING.vy;
 SPRITE->flags=1;
 SPRITE->depth=(short)0xfa00;
 SPRITE->x=CASING.x;
 SPRITE->y=CASING.y;
 SPRITE->handle=SlgPlayAnime(g_mariaShot->images2,4,SPRITE,4);
 ++g_mariaShot->casingCount;
#undef CASING
#undef SPRITE
}

/* The normal's steps: 35 frames, then 20 frames throwing a casing every 8, then until the flash's end. */
char MariaNormalStep(unsigned char state) {
void MariaThrowCasing();void MariaMoveCasings();
int now=GetGameTime();
int start=g_mariaShot->start;
int elapsed=(now>=start ? now-start : now-start)*60/1000;
switch(state) {
case 2: if(elapsed>=35) { g_mariaShot->start=now; g_mariaShot->field_364=0; ++state; } break;
case 3: if(elapsed/8>g_mariaShot->waves) { g_mariaShot->waves=elapsed/8; if(g_mariaShot->casingCount<16) MariaThrowCasing(); }
MariaMoveCasings();
if(elapsed>=20) { g_mariaShot->start=now; g_mariaShot->field_364=0; ++state; } break;
case 4: if(IsAnimeFinished(g_mariaShot->parts[0]->handle)) state=5; MariaMoveCasings(); break;
}
return state;
}
