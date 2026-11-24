/* 29 functions from 0x00491C00 to 0x004947A0: one of the game's original objects (Karin's attack, entry point
   KarinAttack; its .data from 0x547130: motion, sprite and point tables (8-aligned structs), then its string).
   The step is kept in the actor's sprite's state (not actor->step). The normal attack (KarinNormal): Karin's body
   and three parts, nine layered parts started a few frames apart, then a hit on every target. The special (kind 1,
   KarinSpecial and KarinSpecialFly): over a fade, a picture spins in and shrinks, a line scroll ("Karin::LineScroll"),
   bursts, a ring and sparkles; then Karin flies at the targets (the view follows her), hitting each as she passes. */
#include "common.h"
#include <string.h>
#include <stdlib.h>
#include "slg.h"
extern char D_0053C950;
extern signed char g_slgDamageCount;          /* the number of targets */

/* The object's data, in the order the game has it. */
int D_00547130 = -88;                   /* D_00547130..D_0054714C[0]: the spinning picture's four corners */
int D_00547134 = -136;
int D_00547138 = 86;
int D_0054713C = -136;
int D_00547140 = 86;
int D_00547144 = 134;
int D_00547148 = -88;
int D_0054714C[2] = {134, -0x4a0000};   /* [1] and D_00547154[0..2]: the two bursts' places (x, y), up to D_00547164 */
int D_00547154[3] = {-0x60000, 0xa0000, 0x200000};
/* KarinFlyPartsStart's, KarinFlyParts' and KarinFlyPartsEnd's tables: the two parts' animations (as shorts:
   5 6 / 7 8 / 9 10) and their z from Karin's (-1, 1); laid out three times over, each function reading its own. */
char D_00547160[4] = {5, 0, 6, 0};
int D_00547164[2] = {0x80007, 0xa0009};
char D_0054716C[16] = {-1, -1, 1, 0, -1, -1, 1, 0, -1, -1, 1, 0, 5, 0, 6, 0};
short D_0054717C[6] = {7, 8, 9, 10, -1, 1};
short D_00547188[8] = {-1, 1, -1, 1, 5, 6, 7, 8};
char D_00547198[12] = {9, 0, 10, 0, -1, -1, 1, 0, -1, -1, 1, 0};
char D_005471A4[4] = {-1, -1, 1, 0};
/* the body's animations during the flight, by facing: rising, flying, slowing down, the last pass */
unsigned short g_karinFlyAnimes1[4] = {2, 1, 1, 2};
unsigned short g_karinFlyAnimes2[4] = {4, 3, 3, 4};
unsigned short g_karinFlyAnimes3[4] = {6, 5, 5, 6};
unsigned short g_karinFlyAnimes4[4] = {8, 7, 7, 8};
/* the flight by facing (16.16): where it ends (times the distance), its first speed and acceleration, its top speed */
SlgPoint g_karinFlyTargets[4] = {{0x300000, -0x180000}, {0x300000, 0x180000}, {-0x300000, 0x180000}, {-0x300000, -0x180000}};
SlgPoint g_karinFlySpeeds[4] = {{0x8000, -0x4000}, {0x8000, 0x4000}, {-0x8000, 0x4000}, {-0x8000, -0x4000}};
SlgPoint g_karinFlyAccels[4] = {{0x4000, -0x2000}, {0x4000, 0x2000}, {-0x4000, 0x2000}, {-0x4000, -0x2000}};
SlgPoint g_karinFlyMaxSpeeds[4] = {{0x100000, -0x80000}, {0x100000, 0x80000}, {-0x100000, 0x80000}, {-0x100000, -0x80000}};
/* the normal attack's tables by facing: the nine layers' first animation, their z steps; the body's animation;
   the three parts' animations and z ([part * 4 + facing]); the frames before the hits */
unsigned short D_00547248[4] = {15, 3, 3, 15};
short D_00547250[4] = {1, -1, -1, 1};
unsigned short D_00547258[4] = {1, 0, 0, 1};
unsigned short D_00547260[12] = {12, 0, 0, 12, 13, 1, 1, 13, 14, 2, 2, 14};
short D_00547278[16] = {-1, -1, -1, -1, -1, -1, -1, -1, 1, 1, 1, 1, 1, -1, -1, 1};
int D_00547298[4] = {97, 91, 91, 97};

/* The special's picture: a quad drawn by SlgPutPolygon (unclear: the drawing's description, region E's). */
struct KarinQuad {
    int x, y;                           /* +0x00 */
    short flags;                        /* +0x08 (0x9409) */
    short z;                            /* +0x0A */
    int corners[8];                     /* +0x0C (x, y) four times, from D_00547130 */
    int field_2C;                       /* +0x2C */
    int field_30;                       /* +0x30 */
};

/* The special's state (0x2A8 bytes, operator new'd and cleared). Scales are 16.16 (x, y). */
struct KarinSpecialState {
    int images;                         /* +0x000 image set 7: Karin's */
    int images2;                        /* +0x004 image set 8: the effects' */
    SlgAnime* body;                    /* +0x008 */
    SlgAnime* spin;                    /* +0x00C the spinning picture (animation 11) */
    SlgAnime* fade;                    /* +0x010 animation 12 */
    SlgAnime* part0;                   /* +0x014 animation 0, over the body's */
    SlgAnime* bursts[2];               /* +0x018 */
    SlgAnime* ring;                    /* +0x020 */
    SlgAnime* sparkles[16];            /* +0x024 */
    SlgAnime* flyParts[2];             /* +0x064 */
    SlgAnime* follower;                /* +0x06C follows Karin in her flight */
    SlgAnime* hits[8];                 /* +0x070 one per target */
    KarinQuad quad;                     /* +0x090 */
    SlgPoint spinScale;                 /* +0x0C4 */
    SlgPoint spinStartScale;            /* +0x0CC */
    unsigned short spinAngle;           /* +0x0D4 0-511 */
    short spinStartAngle;               /* +0x0D6 */
    int spinStart;                      /* +0x0D8 */
    int field_0DC;                      /* +0x0DC */
    int fadeLevel;                      /* +0x0E0 0-16 */
    int fadeStart;                      /* +0x0E4 */
    SlgPoint burstScales[2];            /* +0x0E8 */
    SlgPoint burstStartScales[2];       /* +0x0F8 */
    int burstStarts[2];                 /* +0x108 */
    int field_110[2];                   /* +0x110 */
    int burstCount;                     /* +0x118 */
    int field_11C[4];                   /* +0x11C */
    int scrollLevel;                    /* +0x12C 0-31 */
    int scrollStart;                    /* +0x130 */
    SlgPoint ringScale;                 /* +0x134 */
    SlgPoint ringStartScale;            /* +0x13C */
    int ringStart;                      /* +0x144 */
    SlgPoint sparkleScales[16];         /* +0x148 */
    unsigned sparkleCount;              /* +0x1C8 shown so far */
    int sparkleWait;                    /* +0x1CC frames to the next */
    int sparkleStart;                   /* +0x1D0 */
    SlgPoint followerScale;             /* +0x1D4 */
    SlgPoint followerStartScale;        /* +0x1DC */
    int followerStart;                  /* +0x1E4 */
    SlgPoint hitScales[8];              /* +0x1E8 */
    int hitStarted[8];                  /* +0x228 1 once Karin has passed the target */
    int distance;                       /* +0x248 SlgCountSameTilesAhead's */
    SlgPoint pos;                       /* +0x24C Karin's in her flight */
    SlgPoint flyTarget;                 /* +0x254 where the flight goes */
    SlgPoint speed;                     /* +0x25C */
    SlgPoint accel;                     /* +0x264 */
    SlgPoint startPos;                  /* +0x26C the flight's, replayed from each frame */
    SlgPoint startSpeed;                /* +0x274 */
    SlgPoint startAccel;                /* +0x27C */
    int field_284[2];                   /* +0x284 */
    short field_28C;                    /* +0x28C 0 or 255 (set, never read here) */
    short field_28E;                    /* +0x28E */
    int field_290;                      /* +0x290 */
    int wait;                           /* +0x294 frames to wait */
    int picture;                        /* +0x298 sprites made from plane 12 (SlgLoadAttackBgRect's rectangles) */
    int picture2;                       /* +0x29C */
    int shown;                          /* +0x2A0 the picture drawn (SlgPutSprite's) */
    int lineScroll;                     /* +0x2A4 "Karin::LineScroll" */
};
LAYOUT_CHECK(KarinSpecialState, sizeof(KarinSpecialState) == 0x2A8 && OFFSET_IS(KarinSpecialState, quad, 0x90) &&
             OFFSET_IS(KarinSpecialState, hitStarted, 0x228) && OFFSET_IS(KarinSpecialState, lineScroll, 0x2A4));

/* The normal attack's state (0x94 bytes, operator new'd and cleared). */
struct KarinNormalState {
    int images;                         /* +0x00 image set 5 */
    int images2;                        /* +0x04 image set 6 */
    SlgAnime* body;                    /* +0x08 */
    SlgAnime* parts[3];                /* +0x0C */
    SlgAnime* layers[9];               /* +0x18 */
    SlgAnime* hits[2];                 /* +0x3C one per target (with more than two, on into layerDelays: the
                                           game's; the layers are past their delays by then) */
    int layerDelays[9];                 /* +0x44 frames */
    int layerStarts[9];                 /* +0x68 */
    int field_8C;                       /* +0x8C */
    int wait;                           /* +0x90 frames before the hits */
};
LAYOUT_CHECK(KarinNormalState, sizeof(KarinNormalState) == 0x94 && OFFSET_IS(KarinNormalState, layerDelays, 0x44) &&
             OFFSET_IS(KarinNormalState, wait, 0x90));

int g_karinStart = 0;
KarinNormalState* g_karinNormal = 0;
int g_karinNormalStart = 0;
KarinSpecialState* g_karinSpecial = 0;
int g_karinFlyStart = 0;
int D_00AFA874[34] = {0}; /* (nothing refers to it by its address) */

void KarinSpecial(SlgActor*, SlgPoint*);
void KarinNormal(SlgActor*, SlgPoint*);
int SlgLoadUnitImages(...), SlgReleaseImages(...), SlgSkipAttack(...), SlgNewAnimes(...), SlgMoveAnime(...),
    IsAnimeFinished(...), SlgSnapToCellHeightFx(...), SlgMapPointToScreen(...), SlgPlayAnimeOnce(...), PauseAnime(...),
    HideAnime(...), SlgFreeAnimes(...), SlgSetActorState(...);

/* The attack: the special (kind 1) or the normal. */
void KarinAttack(SlgActor* actor, SlgPoint* target) { if(actor->unit.attackKind==ATTACK_SPECIAL) { KarinSpecial(actor,target); return; } KarinNormal(actor,target); }

/* The special's first half (steps 0-13): the images and pictures; a fade (SlgFadeFromBlack ... SlgIsFadeDone: unclear,
   region E's) to the spinning picture; the first picture, the fading part; Karin's part over her body; the second
   picture with the bursts, the line scroll, the ring and the sparkles; then the flight (KarinSpecialFly). */
void KarinSpecial(SlgActor* actor, SlgPoint* target)
{
  int GetGameTime(...);
  int SlgPlayAnime(...);
  int SlgLoadAttackBgRect(...);
  int GetSurface(...);
  int NewSpriteFromSurface(...);
  int SlgLoadAttackBg(...);
  int SlgStartLineScroll(...);
  int SlgSetLineScrollAmplitude(...);
  int SlgSetLineScrollScroll(...);
  int SlgSetLineScrollWave(...);
  int SlgSetLineScrollAlpha(...);
  int SlgClearPlane(...);
  int SlgSaveAndShowPlane(...);
  int SlgPickAttackVoice(...);
  int SlgPlayAttackVoice(...);
  extern unsigned short g_slgFlags;
  int SlgHideDamageMembers(short);
  extern int D_00AFE200;
  int SlgFadeFromBlack(...);
  int SlgIsFadeDone(...);
  int SlgFadeToWhite(...);
  int SlgPutSprite(...);
  int SlgFadeFromWhite(...);
  int RemoveSprBufVar(...);
  int SlgNextTaskState(...);
  void KarinSpinStart(SlgActor*, SlgPoint*, KarinSpecialState*);
  int KarinSpin(SlgActor*, SlgPoint*, KarinSpecialState*);
  void KarinFadeStart(SlgActor*, SlgPoint*, KarinSpecialState*);
  int KarinFade(SlgActor*, SlgPoint*, KarinSpecialState*);
  void KarinBurstsStart(SlgActor*, SlgPoint*, KarinSpecialState*);
  int KarinBursts(SlgActor*, SlgPoint*, KarinSpecialState*);
  void KarinScrollStart(SlgActor*, SlgPoint*, KarinSpecialState*);
  int KarinScroll(SlgActor*, SlgPoint*, KarinSpecialState*);
  void KarinRingStart(SlgActor*, SlgPoint*, KarinSpecialState*);
  void KarinSparklesStart(SlgActor*, SlgPoint*, KarinSpecialState*);
  bool KarinRing(SlgActor*, SlgPoint*, KarinSpecialState*);
  int KarinSparkles(SlgActor*, SlgPoint*, KarinSpecialState*);
  int SlgStopTask(...);
  int FreeSpriteVar(...);
  void KarinSpecialFly(SlgActor*, SlgPoint*, KarinSpecialState*);
  int now;
  int elapsed;
  int w, h;
  int rect[4];

  now = GetGameTime();
  elapsed = ((now >= g_karinStart ? now - g_karinStart : now - g_karinStart) * 0x3c) / 1000;
  switch(actor->anime->userState) {
  case 0:
    g_karinSpecial = (KarinSpecialState *)::operator new(0x2a8);
    memset(g_karinSpecial, 0, 0x2a8);
    g_karinSpecial->images = SlgLoadUnitImages(actor->unitType,7);
    g_karinSpecial->images2 = SlgLoadUnitImages(actor->unitType,8);
    if (g_karinSpecial->images != 0 && g_karinSpecial->images2 != 0) {
      g_karinSpecial->picture = 0;
      if (SlgLoadAttackBgRect(actor,0,0xc,rect) != 0) {
        w = rect[2] - rect[0];
        h = rect[3] - rect[1];
        g_karinSpecial->picture = NewSpriteFromSurface(-(w / 2),-(h / 2),GetSurface(0xc),rect,0);
      }
      g_karinSpecial->picture2 = 0;
      if (SlgLoadAttackBgRect(actor,1,0xc,rect) != 0) {
        w = rect[2] - rect[0];
        h = rect[3] - rect[1];
        g_karinSpecial->picture2 = NewSpriteFromSurface(-(w / 2),-(h / 2),GetSurface(0xc),rect,0);
      }
      g_karinSpecial->lineScroll = 0;
      if (SlgLoadAttackBg(actor,2,4) != 0) {
        g_karinSpecial->lineScroll = SlgStartLineScroll(4,0x20,-1,0x280,0x200,1,4,0,0x1ff,"Karin::LineScroll");
        SlgSetLineScrollAmplitude(g_karinSpecial->lineScroll,0x20000,0x200000,0x10000);
        SlgSetLineScrollScroll(g_karinSpecial->lineScroll,0x200,0x200,0x40000);
        SlgSetLineScrollWave(g_karinSpecial->lineScroll,2,4);
        SlgSetLineScrollAlpha(g_karinSpecial->lineScroll,0);
      }
      SlgClearPlane(4);
      SlgSaveAndShowPlane(4,2);
      SlgPickAttackVoice(actor);
      SlgPlayAttackVoice();
      actor->anime->userState++;
      return;
    }
    SlgReleaseImages(&g_karinSpecial->images);
    SlgReleaseImages(&g_karinSpecial->images2);
    ::operator delete((void*)g_karinSpecial);
    SlgSkipAttack(actor);
    return;
  case 1:
    g_slgFlags &= 0xfff9;
    SlgHideDamageMembers((short)g_slgDamageCount);
    D_00AFE200 = 0;
    SlgFadeFromBlack(0x20);
    actor->anime->userState++;
    return;
  case 2:
    if (SlgIsFadeDone() != 0) {
      KarinSpinStart(actor,target,g_karinSpecial);
      actor->anime->userState++;
      return;
    }
    break;
  case 3:
    if (KarinSpin(actor,target,g_karinSpecial) == 1) {
      SlgFadeToWhite(0x20);
      actor->anime->userState++;
      return;
    }
    break;
  case 4:
    KarinSpin(actor,target,g_karinSpecial);
    if (SlgIsFadeDone() != 0) {
      g_karinSpecial->shown = SlgPutSprite(&D_0053C950,g_karinSpecial->picture,0x140,0xf0,4,1,0x1fd,0);
      SlgFreeAnimes(&g_karinSpecial->spin,1);
      KarinFadeStart(actor,target,g_karinSpecial);
      SlgFadeFromWhite(0x20);
      actor->anime->userState++;
      return;
    }
    break;
  case 5:
    if (SlgIsFadeDone() != 0) {
      g_karinSpecial->fadeStart = now;
      actor->anime->userState++;
      return;
    }
    break;
  case 6:
    if (KarinFade(actor,target,g_karinSpecial) == 1) {
      SlgFreeAnimes(&g_karinSpecial->fade,1);
      SlgNewAnimes(&g_karinSpecial->body,actor->anime,1);
      g_karinSpecial->body->flags = 2;
      g_karinSpecial->body->x = 0;
      g_karinSpecial->body->y = 0;
      g_karinSpecial->wait = 2;
      g_karinStart = now;
      SlgPlayAnime(g_karinSpecial->images,0,g_karinSpecial->body,4);
      actor->anime->userState++;
      return;
    }
    break;
  case 7:
    if (g_karinSpecial->wait < elapsed) {
      RemoveSprBufVar(&g_karinSpecial->shown);
      g_karinSpecial->body->flags = 1;
      PauseAnime(g_karinSpecial->body->handle,0);
      SlgNewAnimes(&g_karinSpecial->part0,actor->anime,1);
      g_karinSpecial->part0->flags = 1;
      g_karinSpecial->part0->depth = actor->anime->depth + 1;
      g_karinSpecial->part0->x = 0;
      g_karinSpecial->part0->y = 0;
      SlgPlayAnime(g_karinSpecial->images2,0,g_karinSpecial->part0,4);
      actor->anime->userState++;
      return;
    }
    break;
  case 8:
    if (IsAnimeFinished(g_karinSpecial->body->handle) != 0 &&
        IsAnimeFinished(g_karinSpecial->part0->handle) != 0) {
      SlgFreeAnimes(&g_karinSpecial->body,1);
      SlgFreeAnimes(&g_karinSpecial->part0,1);
      g_karinSpecial->shown = SlgPutSprite(&D_0053C950,g_karinSpecial->picture2,0x140,0xf0,4,1,0x1fd,0);
      KarinBurstsStart(actor,target,g_karinSpecial);
      KarinScrollStart(actor,target,g_karinSpecial);
      SlgNextTaskState(g_karinSpecial->lineScroll);
      g_karinSpecial->wait = 0x60;
      g_karinStart = now;
      actor->anime->userState++;
      return;
    }
    break;
  case 9:
    KarinBursts(actor,target,g_karinSpecial);
    KarinScroll(actor,target,g_karinSpecial);
    if (g_karinSpecial->wait <= elapsed) {
      SlgFadeToWhite(8);
      g_karinSpecial->field_28C = 0;
      actor->anime->userState++;
      return;
    }
    break;
  case 10:
    KarinBursts(actor,target,g_karinSpecial);
    KarinScroll(actor,target,g_karinSpecial);
    if (SlgIsFadeDone() != 0) {
      g_karinSpecial->field_28C = 0xff;
      SlgFadeFromWhite(8);
      KarinRingStart(actor,target,g_karinSpecial);
      KarinSparklesStart(actor,target,g_karinSpecial);
      actor->anime->userState++;
      return;
    }
    break;
  case 0xb:
    KarinBursts(actor,target,g_karinSpecial);
    KarinScroll(actor,target,g_karinSpecial);
    KarinRing(actor,target,g_karinSpecial);
    KarinSparkles(actor,target,g_karinSpecial);
    if (SlgIsFadeDone() != 0) {
      g_karinSpecial->field_28C = 0;
      g_karinSpecial->wait = 0x20;
      g_karinStart = now;
      actor->anime->userState++;
      return;
    }
    break;
  case 0xc:
    KarinBursts(actor,target,g_karinSpecial);
    KarinScroll(actor,target,g_karinSpecial);
    KarinRing(actor,target,g_karinSpecial);
    KarinSparkles(actor,target,g_karinSpecial);
    if (g_karinSpecial->wait <= elapsed) {
      SlgFadeToWhite(0x20);
      g_karinSpecial->field_28C = 0;
      actor->anime->userState++;
      return;
    }
    break;
  case 0xd:
    KarinBursts(actor,target,g_karinSpecial);
    KarinScroll(actor,target,g_karinSpecial);
    KarinRing(actor,target,g_karinSpecial);
    KarinSparkles(actor,target,g_karinSpecial);
    if (SlgIsFadeDone() != 0) {
      g_karinSpecial->field_28C = 0xff;
      SlgStopTask(g_karinSpecial->lineScroll);
      RemoveSprBufVar(&g_karinSpecial->shown);
      FreeSpriteVar(&g_karinSpecial->picture2);
      FreeSpriteVar(&g_karinSpecial->picture);
      SlgFreeAnimes(g_karinSpecial->bursts,2);
      SlgFreeAnimes(&g_karinSpecial->ring,1);
      SlgFreeAnimes(g_karinSpecial->sparkles,0x10);
      actor->anime->userState++;
      return;
    }
    break;
  default:
    KarinSpecialFly(actor,target,g_karinSpecial);
  }
}

/* The spinning picture (images2's animation 11): five times its size, unturned; its quad's corners. */
void KarinSpinStart(SlgActor* actor,SlgPoint* target,KarinSpecialState* s){

int SlgPlayAnime(...),GetGameTime(...),SlgScaleAnime(...);
SlgNewAnimes(&s->spin,actor->anime,1);
s->spin->depth=actor->anime->depth-1;
s->spin->flags=0;s->spin->x=0;s->spin->y=0;
SlgPlayAnime(s->images2,11,s->spin,4);
SlgAnime* o=s->spin;
s->quad.x=o->x;s->quad.y=o->y;s->quad.flags=(short)0x9409;s->quad.z=o->depth-1;
s->quad.corners[0]=D_00547130;s->quad.corners[1]=D_00547134;s->quad.corners[2]=D_00547138;s->quad.corners[3]=D_0054713C;s->quad.corners[4]=D_00547140;s->quad.corners[5]=D_00547144;s->quad.corners[6]=D_00547148;s->quad.corners[7]=D_0054714C[0];
s->quad.field_30=0;s->spinScale.x=0x50000;s->spinScale.y=0x50000;s->spinStartScale=s->spinScale;s->spinAngle=0;s->spinStartAngle=0;
s->spinStart=GetGameTime();
SlgScaleAnime(s->spin->handle,&s->spinScale);
}

/* The picture shrinks to its size in 64 frames, turning a full turn every 32; while it shows its back (angle
   128-384) the sprite is stopped and the quad drawn instead. 1 at its size. */
int KarinSpin(SlgActor* actor,SlgPoint* target,KarinSpecialState* s){
int GetGameTime(...),SlgPutPolygon(...),SlgScalePolygon(...),SlgTurnPolygonCorner(...),SlgSetPolygonDepth(...),SlgRemovePolygon(...),SlgScaleAnime(...),SlgTurnAnime(...);

int now=GetGameTime(); SlgPoint *scale=&s->spinScale;
int start=s->spinStart;
int t=(now>=start?now-start:now-start)*60/1000;
if(scale->x>65536) {
int delta=t*262144/64;
scale->x=s->spinStartScale.x-delta;
s->spinScale.y=s->spinStartScale.y-delta;
s->spinAngle=t*512/32+s->spinStartAngle;
}else{scale->x=65536;s->spinScale.y=65536;s->spinAngle=0;}
s->spinAngle&=511;
if(s->spinAngle>128 && s->spinAngle<384) {
PauseAnime(s->spin->handle,1);
HideAnime(s->spin->handle);
KarinQuad* q=&s->quad;
SlgPutPolygon(((unsigned char*)&D_0053C950),q,4);SlgScalePolygon(q,scale);SlgTurnPolygonCorner(q,1,s->spinAngle);SlgSetPolygonDepth(q,176);
return scale->x==65536;
}
SlgRemovePolygon(&s->quad);SlgScaleAnime(s->spin->handle,scale);
SlgTurnAnime(s->spin->handle,s->spinAngle,176,176);
return scale->x==65536;
}

/* The fading part (images2's animation 12), behind Karin. */
void KarinFadeStart(SlgActor* actor, SlgPoint* target, KarinSpecialState* s)
{
  int SlgPlayAnime(...);
  SlgAnime** fade;

  fade = &s->fade;
  SlgNewAnimes(fade,actor->anime,1);
  (*fade)->flags = 1;
  (*fade)->depth = actor->anime->depth + -1;
  (*fade)->x = 0;
  (*fade)->y = 0;
  SlgPlayAnime(s->images2,0xc,*fade,4);
  s->fadeLevel = 0;
}

/* The fade's level counts up to 16 a step every 2 frames, passed to SetAnimeAlpha (unclear: animation 12's
   colours, 1.0 to 2.0 down to 1.0). 1 at 16. */
int KarinFade(SlgActor* actor,SlgPoint* target,KarinSpecialState* s){int GetGameTime(...);int SetAnimeAlpha(...);int SetRedraw(...);int now=GetGameTime();int start=s->fadeStart;int t=(now>=start?now-start:now-start)*60/1000; if(s->fadeLevel<t/2){s->fadeLevel=t/2;if(t/2>16)s->fadeLevel=16;SetAnimeAlpha(s->images2,12,(16-s->fadeLevel)*256/16+65536);SetRedraw(4,1);}return s->fadeLevel==16;}

/* The two bursts (images2's animation 2) at their places (D_0054714C[1] ...), from 1/32 of their size. */
void KarinBurstsStart(SlgActor* actor,SlgPoint* target,KarinSpecialState* s){int SlgPlayAnime(...);int SlgScaleAnime(...);int GetGameTime(...);int SlgSetAnimeAlpha(...);SlgAnime **q=s->bursts;SlgNewAnimes(q,actor->anime,2);int *t=D_00547154;int i=0;do{SlgPoint *v=&s->burstScales[i];(*q)->flags=0;(*q)->depth=actor->anime->depth-1;(*q)->x=t[-1];(*q)->y=*t;SlgPlayAnime(s->images2,2,*q,4);v->x=2048;v->y=2048;s->burstStartScales[i]=*v;SlgScaleAnime((*q)->handle,v);*(volatile int*)(q+60)=GetGameTime();/* (burstStarts[i], through the burst's pointer: the game's) */SlgSetAnimeAlpha(*q,65536);t+=2;q++;i++;}while((int)t<(int)D_00547164);s->burstCount=2;}

/* The bursts grow to their size in 32 frames, SlgSetAnimeAlpha's value 1.0 to 2.0 (unclear). 1 when both are. */
int KarinBursts(SlgActor* actor,SlgPoint* target,KarinSpecialState* s){int GetGameTime(...);int SlgSetAnimeAlpha(...);int SlgScaleAnime(...);int now=GetGameTime();int count=16;int n=2;int i=0;do{SlgAnime **q=&s->bursts[i];SlgPoint *v=&s->burstScales[i];int start=*(int*)(q+60);/* (burstStarts[i], through the burst's pointer: by index the loop changes) */int t=(now>=start?now-start:now-start)*60/1000;if(t<=32)SlgSetAnimeAlpha(*q,t*256/32+65536);else SlgSetAnimeAlpha(*q,65792);int delta=t*65536/32;v->x=v[2].x+delta;/* (v[2]: burstStartScales[i], through v: the game's) */if(v->x>=65536){v->x=65536;++count;}v->y=delta+v[2].y;if(v->y>=65536){v->y=65536;++count;}SlgScaleAnime((*q)->handle,v);++i;--n;}while(n);return count==18;}
/* The line scroll's ramp from now. */
void KarinScrollStart(SlgActor* actor, SlgPoint* target, KarinSpecialState* s)
{
  int GetGameTime(...);

  s->scrollLevel = 0;
  s->scrollStart = GetGameTime();
}

/* The line scroll's amount (SlgSetLineScrollAlpha) ramps up a step every 2 frames for 31 steps, then 256. 1 once over. */
int KarinScroll(SlgActor* actor,SlgPoint* target,KarinSpecialState* s){int GetGameTime(...);int SlgSetLineScrollAlpha(...);int now=GetGameTime();int start=s->scrollStart;int t=(now>=start?now-start:now-start)*60/1000;if(s->scrollLevel>=31)return 1;if(s->scrollLevel<t/2){s->scrollLevel=t/2;if(t/2>=31){s->scrollLevel=31;SlgSetLineScrollAlpha(s->lineScroll,256);return 0;}SlgSetLineScrollAlpha(s->lineScroll,(t/2)*256/31+131072);}return 0;}

/* The ring (images2's animation 1) at the screen's middle, 32 pixels down, from 1/32 of its size. */
void KarinRingStart(SlgActor* actor,SlgPoint* target,KarinSpecialState* s){
int SlgPlayAnime(...);int SlgSetAnimeAlpha(...);int SlgScaleAnime(...);int GetGameTime(...);
SlgNewAnimes(&s->ring,actor->anime,1);
s->ring->flags=0;
s->ring->depth=actor->anime->depth-1;
s->ring->x=0;
s->ring->y=0x200000;
SlgAnime* o=s->ring;
s->ringScale.x=0x800;s->ringScale.y=0x800;
*(__int64*)&s->ringStartScale=*(__int64*)&s->ringScale;
SlgPlayAnime(s->images2,1,o,4);
SlgSetAnimeAlpha(s->ring,0x90000);
SlgScaleAnime(s->ring->handle,&s->ringScale);
s->ringStart=GetGameTime();
}

/* The ring grows 1/32 of its size a frame, up to ten times. 1 from its size on. */
bool KarinRing(SlgActor* actor,SlgPoint* target,KarinSpecialState* s) {
int GetGameTime(...),SlgScaleAnime(...);
int now=GetGameTime();
int start=s->ringStart;
int elapsed=now>=start?now-start:now-start;
int n=elapsed*60/1000;
int d=((n>=0?n:n)*65536)/32;
s->ringScale.x=s->ringStartScale.x+d;
s->ringScale.y=s->ringStartScale.y+d;
if(s->ringScale.x>=0xa0000){s->ringScale.y=0xa0000;s->ringScale.x=0xa0000;}
SlgScaleAnime(s->ring->handle,&s->ringScale);
return s->ringScale.x>=0x10000;
}

/* A sparkle on the screen, at random, of a random size (0.5-1.5). */
#define KARIN_SPARKLE(o, scale) \
  (o)->x=((SlgRand()>>16)%640-320)<<16; \
  (o)->y=((SlgRand()>>16)%480-240)<<16; \
  {int r=((SlgRand()>>16)&65535)+32768; \
  (scale)->x=r;(scale)->y=r;} \
  SlgPlayAnime(s->images2,4,o,4);SlgScaleAnime((o)->handle,scale);

/* The sixteen sparkles (images2's animation 4), far in front. */
void KarinSparklesStart(SlgActor* actor,SlgPoint* target,KarinSpecialState* s){
int SlgRand(...),SlgPlayAnime(...),SlgScaleAnime(...),GetGameTime(...);
SlgAnime** obj=s->sparkles;SlgNewAnimes(obj,actor->anime,16);
SlgPoint* scale=s->sparkleScales;int n=16;
do{
(*obj)->flags=1;
(*obj)->depth=actor->anime->depth-32;
KARIN_SPARKLE(*obj, scale)
++obj;++scale;
}while(--n);
s->sparkleCount=0;s->sparkleWait=1;s->sparkleStart=GetGameTime();
}

/* One more sparkle shown every 8 frames; each one over starts again elsewhere. 1 when all sixteen are shown. */
int KarinSparkles(SlgActor* actor,SlgPoint* target,KarinSpecialState* s){
int GetGameTime(...),SlgScaleAnime(...),SlgRand(...),SlgPlayAnime(...);
int now=GetGameTime();int start=s->sparkleStart;
int elapsed=now>=start?now-start:now-start;
if(s->sparkleWait<=elapsed*60/1000 && s->sparkleCount<16){
s->sparkleWait=8;++s->sparkleCount;s->sparkleStart=now;
}
unsigned i=0;if(i<s->sparkleCount){SlgAnime** obj=s->sparkles;SlgPoint* scale=s->sparkleScales;
do{
SlgScaleAnime((*obj)->handle,scale);
SlgMoveAnime((*obj)->handle,&(*obj)->x);
if(IsAnimeFinished((*obj)->handle)){
KARIN_SPARKLE(*obj, scale)
}
++i;++obj;++scale;
}while(i<s->sparkleCount);}return s->sparkleCount>=16;
}
#undef KARIN_SPARKLE

/* The view's top left (g_slgState.scrollX, g_slgState.scrollY: region E's) on Karin's flight, kept on the map. */
#define KARIN_FOLLOW_VIEW() \
    g_slgState.scrollX = (short)(q->pos.x >> 0x10) - 0x140; \
    g_slgState.scrollY = (short)(q->pos.y >> 0x10) - 0xf0; \
    if (g_slgState.scrollX < 0) g_slgState.scrollX = 0; \
    else if (g_slgState.scrollX > g_slgState.mapData->width - 0x280) g_slgState.scrollX = g_slgState.mapData->width - 0x280; \
    if (g_slgState.scrollY < 0) g_slgState.scrollY = 0; \
    else if (g_slgState.scrollY > g_slgState.mapData->height - 0x1e0) g_slgState.scrollY = g_slgState.mapData->height - 0x1e0;

/* The flight replayed from its start, a frame at a time: the speed grows by the acceleration up to the top speed. */
#define KARIN_FLY() \
    q->pos = q->startPos; \
    q->speed = q->startSpeed; \
    q->accel = q->startAccel; \
    for (; elapsed > 0; elapsed--) { \
      if (abs(q->speed.x) >= abs(g_karinFlyMaxSpeeds[actor->facing].x)) q->accel.x = 0; \
      if (abs(q->speed.y) >= abs(g_karinFlyMaxSpeeds[actor->facing].y)) q->accel.y = 0; \
      q->speed.x += q->accel.x; \
      q->pos.x += q->speed.x; \
      q->speed.y += q->accel.y; \
      q->pos.y += q->speed.y; \
    }

/* Whether Karin has passed the flight's target: the signs of her offsets from it now and at the start differ. */
static __inline int KarinFlyPassed(KarinSpecialState *q){
  SlgPoint a, b;
  a.x = q->flyTarget.x - q->startPos.x; a.y = q->flyTarget.y - q->startPos.y;
  b.x = q->flyTarget.x - q->pos.x; b.y = q->flyTarget.y - q->pos.y;
  return (short)(a.x >> 16) * (short)(b.x >> 16) < 0 || (short)(a.y >> 16) * (short)(b.y >> 16) < 0;
}

/* The special's second half (steps 14-21): Karin rises at her place, her two parts and the follower; she flies
   past the targets (hitting each as she passes) and back to her place, the view following; then the end. */
void KarinSpecialFly(SlgActor *actor, SlgPoint *target, KarinSpecialState *q)
{
  extern unsigned short g_slgFlags;
  extern int D_00AFE200;
  int GetGameTime(...);
  int SlgRestorePlanes(...);
  int func_0046BBA0(...);
  int SlgShowDamageMembers(short);
  int SlgCountSameTilesAhead(SlgActor *, unsigned char, int);
  int SlgPlayAnimeFlip(int, int, SlgAnime*, int, short);
  int SlgFadeFromWhite(...);
  int SlgIsFadeDone(...);
  void KarinFlyPartsStart(SlgActor*, SlgPoint*, KarinSpecialState*);
  void KarinFollowerStart(SlgActor*, SlgPoint*, KarinSpecialState*);
  int KarinFlyParts(SlgActor*, SlgPoint*, KarinSpecialState*);
  /* (these three are bool functions read here as int, as the game's caller did: declared unprototyped) */
  int KarinFollowerGrow(...);
  void KarinHitsStart(SlgActor*, SlgPoint*, KarinSpecialState*);
  void KarinHits(SlgActor*, SlgPoint*, KarinSpecialState*);
  int KarinFollowerShrink(...);
  int KarinHitsOver(SlgActor*, SlgPoint*, KarinSpecialState*);
  int KarinFlyPartsOver(...);
  void KarinFlyPartsEnd(SlgActor*, SlgPoint*, KarinSpecialState*);
  int SlgGetEventFlag(...);
  int SlgSetEventFlag(...);
  int now;
  int elapsed;
  int cnt;
  int r;

  now = GetGameTime();
  elapsed = ((now >= g_karinFlyStart ? now - g_karinFlyStart : now - g_karinFlyStart) * 0x3c) / 1000;
  switch(actor->anime->userState) {
  case 0xe:
    SlgRestorePlanes();
    func_0046BBA0();
    g_slgFlags |= 6;
    SlgShowDamageMembers((short)g_slgDamageCount);
    q->distance = SlgCountSameTilesAhead(actor,actor->facing,0x100);
    SlgSnapToCellHeightFx(&q->pos,actor->x,actor->y);
    SlgSnapToCellHeightFx(&q->flyTarget,
                  g_karinFlyTargets[actor->facing].x * q->distance + actor->x,
                  g_karinFlyTargets[actor->facing].y * q->distance + actor->y);
    SlgNewAnimes(&q->body,actor->anime,1);
    q->body->flags = 0;
    q->body->depth = actor->anime->depth;
    SlgPlayAnimeFlip(q->images,g_karinFlyAnimes1[actor->facing],q->body,4,actor->anime->flip);
    SlgMoveAnime(q->body->handle,target);
    g_slgState.scrollX = (short)(q->pos.x >> 0x10) - 0x140;
    g_slgState.scrollY = (short)(q->pos.y >> 0x10) - 0xf0;
    SlgFadeFromWhite(0x20);
    actor->anime->userState++;
    return;
  case 0xf:
    SlgMoveAnime(q->body->handle,target);
    if (SlgIsFadeDone() != 0) {
      q->field_28C = 0;
      q->body->flags = 1;
      q->body->depth = actor->anime->depth;
      SlgPlayAnimeFlip(q->images,g_karinFlyAnimes2[actor->facing],q->body,4,actor->anime->flip);
      SlgMoveAnime(q->body->handle,target);
      KarinFlyPartsStart(actor,target,q);
      KarinFollowerStart(actor,target,q);
      actor->anime->userState++;
      return;
    }
    break;
  case 0x10:
    SlgMoveAnime(q->body->handle,target);
    cnt = 0;
    if (IsAnimeFinished(q->body->handle) != 0) cnt = 1;
    if (KarinFlyParts(actor,target,q) == 1) cnt++;
    if (KarinFollowerGrow(actor,target,q) == 1) cnt++;
    if (cnt == 3) {
      q->body->flags = 0;
      q->body->depth = actor->anime->depth;
      SlgPlayAnimeFlip(q->images,g_karinFlyAnimes3[actor->facing],q->body,4,actor->anime->flip);
      SlgMoveAnime(q->body->handle,target);
      q->wait = 0x10;
      g_karinFlyStart = now;
      actor->anime->userState++;
      return;
    }
    break;
  case 0x11:
    SlgMoveAnime(q->body->handle,target);
    KarinFlyParts(actor,target,q);
    KarinFollowerGrow(actor,target,q);
    if (q->wait <= elapsed) {
      KarinHitsStart(actor,target,q);
      q->speed.x = g_karinFlySpeeds[actor->facing].x;
      q->speed.y = g_karinFlySpeeds[actor->facing].y;
      q->accel.x = g_karinFlyAccels[actor->facing].x;
      q->accel.y = g_karinFlyAccels[actor->facing].y;
      q->startPos.x = q->pos.x;
      q->startPos.y = q->pos.y;
      q->startSpeed.x = q->speed.x;
      q->startSpeed.y = q->speed.y;
      q->startAccel.x = q->accel.x;
      q->startAccel.y = q->accel.y;
      g_karinFlyStart = now;
      actor->anime->userState++;
      return;
    }
    break;
  case 0x12:
    KARIN_FLY()
    if (KarinFlyPassed(q)) {
      q->followerStartScale.x = q->followerScale.x;
      q->followerStart = now;
      q->followerStartScale.y = q->followerScale.y;
      actor->anime->userState++;
    }
    SlgMoveAnime(q->body->handle,target);
    KarinFlyParts(actor,target,q);
    KarinFollowerGrow(actor,target,q);
    KarinHits(actor,target,q);
    KARIN_FOLLOW_VIEW()
    goto done;
  case 0x13:
    SlgMoveAnime(q->body->handle,target);
    cnt = 0;
    KarinFlyParts(actor,target,q);
    if (KarinFollowerShrink(actor,target,q) == 1) cnt = 1;
    if (KarinHitsOver(actor,target,q) == 1) cnt++;
    if (cnt == 2) {
      SlgFreeAnimes(&q->follower,1);
      SlgFreeAnimes(q->hits,(int)g_slgDamageCount);
      SlgSnapToCellHeightFx(&q->flyTarget,actor->x,actor->y);
      q->speed.x = g_karinFlySpeeds[((actor->facing - cnt) & 3)].x;
      q->speed.y = g_karinFlySpeeds[((actor->facing - cnt) & 3)].y;
      q->accel.x = g_karinFlyAccels[((actor->facing - cnt) & 3)].x;
      q->accel.y = g_karinFlyAccels[((actor->facing - cnt) & 3)].y;
      q->startPos.x = q->pos.x;
      q->startPos.y = q->pos.y;
      q->startSpeed.x = q->speed.x;
      q->startSpeed.y = q->speed.y;
      q->startAccel.x = q->accel.x;
      q->startAccel.y = q->accel.y;
      g_karinFlyStart = now;
      actor->anime->userState++;
      return;
    }
    KARIN_FOLLOW_VIEW()
    goto done;
  case 0x14:
    SlgMoveAnime(q->body->handle,target);
    KarinFlyParts(actor,target,q);
    KARIN_FLY()
    if (KarinFlyPassed(q)) {
      q->body->flags = 1;
      q->body->depth = actor->anime->depth;
      SlgPlayAnimeFlip(q->images,g_karinFlyAnimes4[actor->facing],q->body,4,actor->anime->flip);
      KarinFlyPartsEnd(actor,target,q);
      actor->anime->userState++;
    }
    KARIN_FOLLOW_VIEW()
    goto done;
  case 0x15:
    SlgMoveAnime(q->body->handle,target);
    r = 0;
    if (KarinFlyPartsOver(actor,target,q) == 1) r = 1;
    if (IsAnimeFinished(q->body->handle) != 0 && r == 1) {
      SlgFreeAnimes(&q->body,r);
      SlgFreeAnimes(q->flyParts,2);
      SlgReleaseImages(&q->images);
      SlgReleaseImages(&q->images2);
      D_00AFE200 = r;
      SlgSetEventFlag(SlgGetEventFlag(0x385) == 1 ? 0x38e : 0x385);
      ::operator delete((void*)q);
      SlgSetActorState(actor,7);
      actor->anime->userState++;
    }
    break;
  }
done:;
}
#undef KARIN_FLY
#undef KARIN_FOLLOW_VIEW

/* Karin's two parts in flight (images2's animations 5 and 6, z -1 and +1). */
void KarinFlyPartsStart(SlgActor* actor, SlgPoint* target, KarinSpecialState* s)
{
  int SlgPlayAnime(...);
  SlgAnime** part;
  int offset;

  SlgNewAnimes(s->flyParts,actor->anime,2);
  part = s->flyParts;
  offset = 0;
  do {
    (*part)->flags = 1;
    (*part)->depth = *(short *)((char*)D_0054716C + offset) + actor->anime->depth;
    (*part)->userState = 0;
    SlgPlayAnime(s->images2,*(unsigned short *)((char*)D_00547160 + offset),*part,4);
    SlgMoveAnime((*part)->handle,target);
    offset = offset + 2;
    part = part + 1;
  } while (offset < 4);
}

/* The parts follow; each one over goes on with animations 7 and 8. 1 when both have. */
int KarinFlyParts(SlgActor* actor,SlgPoint* target,KarinSpecialState* s) {

int SlgPlayAnime(...);
int count=0;int i;SlgAnime** p=s->flyParts;
for(i=0;i<2;i++,p++) {SlgAnime* obj=*p;switch(obj->userState){
case 0:
SlgMoveAnime(obj->handle,target);
if(IsAnimeFinished((*p)->handle)){
(*p)->flags=0;
(*p)->depth=D_00547188[i]+actor->anime->depth;
SlgPlayAnime(s->images2,(unsigned short)D_0054717C[i],*p,4);
SlgMoveAnime((*p)->handle,target);++(*p)->userState;
}break;
case 1:SlgMoveAnime(obj->handle,target);++count;break;
}
}
return count==2;
}

/* The parts' last animations (9 and 10). */
void KarinFlyPartsEnd(SlgActor* actor, SlgPoint* target, KarinSpecialState* s)
{
  int SlgPlayAnime(...);
  SlgAnime** part;
  int offset;

  part = s->flyParts;
  offset = 0;
  do {
    (*part)->flags = 1;
    (*part)->depth = *(short *)((char*)D_005471A4 + offset) + actor->anime->depth;
    (*part)->userState = 0;
    SlgPlayAnime(s->images2,*(unsigned short *)((char*)D_00547198 + offset),*part,4);
    SlgMoveAnime((*part)->handle,target);
    SlgPlayAnimeOnce(&(*part)->handle);
    offset = offset + 2;
    part = part + 1;
  } while (offset < 4);
}

extern signed char g_slgDamageMembers[];        /* the targets' actors */

/* Whether both parts' animations are gone. */
bool KarinFlyPartsOver(SlgActor* actor, SlgPoint* target, KarinSpecialState* s)
{
  int count;
  SlgAnime** part;
  int n;

  count = 0;
  part = s->flyParts;
  n = 2;
  do {
    SlgMoveAnime((*part)->handle,target);
    if ((*part)->handle == 0) {
      count = count + 1;
    }
    part = part + 1;
    n = n + -1;
  } while (n != 0);
  return count == 2;
}

/* The follower (images2's animation 1) on Karin, from 1/32 of its size. */
void KarinFollowerStart(SlgActor* actor, SlgPoint* target, KarinSpecialState* s)
{
  int SlgPlayAnime(...);
  int SlgSetAnimeAlpha(...);
  int SlgScaleAnime(...);
  int GetGameTime();
  SlgAnime* o;

  SlgNewAnimes(&s->follower,actor->anime,1);
  s->follower->flags = 0;
  s->follower->depth = actor->anime->depth - 1;
  o = s->follower;
  s->followerScale.x = 0x800;
  s->followerScale.y = 0x800;
  SlgPlayAnime(s->images2,1,o,4);
  SlgMoveAnime(s->follower->handle,target);
  SlgScaleAnime(s->follower->handle,&s->followerScale);
  SlgSetAnimeAlpha(s->follower,0x90000);
  *(__int64 *)&s->followerStartScale = *(__int64 *)&s->followerScale;
  s->followerStart = GetGameTime();
}

/* The follower at Karin's place grows to its size in 32 frames. 1 at its size. */
bool KarinFollowerGrow(SlgActor* actor,SlgPoint* target,KarinSpecialState* s) {
int GetGameTime(...),SlgScaleAnime(...);
int now=GetGameTime();
int start=s->followerStart;
int elapsed=now>=start?now-start:now-start;
SlgMapPointToScreen(&s->follower->x,&s->pos);
s->followerScale.x=((elapsed*60/1000)*65536)/32+s->followerStartScale.x;
if(s->followerScale.x>=0x10000)s->followerScale.x=0x10000;
s->followerScale.y=s->followerScale.x;
SlgScaleAnime(s->follower->handle,&s->followerScale);
SlgMoveAnime(s->follower->handle,&s->follower->x);
return s->followerScale.x>=0x10000;
}

/* The follower shrinks to nothing in 32 frames, and stops. 1 when it has. */
bool KarinFollowerShrink(SlgActor* actor,SlgPoint* target,KarinSpecialState* s) {
int GetGameTime(...),StopAnime(...),SlgScaleAnime(...);
int now=GetGameTime();
int start=s->followerStart;
int elapsed=now>=start?now-start:now-start;
SlgMapPointToScreen(&s->follower->x,&s->pos);

int value=s->followerStartScale.x-((elapsed*60/1000)*65536)/32;
s->followerScale.x=value;
if(value<=0){s->followerScale.x=0;s->followerScale.y=0;StopAnime(&s->follower->handle);return s->followerScale.x<=0;}
s->followerScale.y=value;
SlgMoveAnime(s->follower->handle,&s->follower->x);
SlgScaleAnime(s->follower->handle,&s->followerScale);
return s->followerScale.x<=0;
}

int SlgPlayAnime(...), SlgScaleAnime(...), SlgRand(...);
/* A hit (images2's animation 4) on every target, held until Karin passes it; half of them at random flipped
   (unclear: the scale's top bit). */
void KarinHitsStart(SlgActor* actor,SlgPoint* target,KarinSpecialState* s)
{
  SlgNewAnimes(s->hits,actor->anime,g_slgDamageCount);
  for(signed char i=0;i<g_slgDamageCount;i++){
    signed char c=g_slgDamageMembers[i];
    s->hits[i]->flags=1;
    s->hits[i]->depth=g_slgState.actors[c].anime->depth-1;
    SlgPlayAnime(s->images2,4,s->hits[i],4);
    int t=SlgRand();
    int v=((t>>16)&3)*-0x80000000+0x8000;
    SlgPoint* scale=&s->hitScales[i];
    scale->x=v;
    s->hitScales[i].y=v;
    s->hitStarted[i]=0;
    SlgScaleAnime(s->hits[i]->handle,scale);
    PauseAnime(s->hits[i]->handle,1);
    HideAnime(s->hits[i]->handle);
    SlgPlayAnimeOnce(&s->hits[i]->handle);
  }
}

/* Each target's hit starts when Karin's x passes the target's (the way she faces), then follows the target. */
void KarinHits(SlgActor* actor,SlgPoint* target,KarinSpecialState* s){
 for(signed char i=0;i<g_slgDamageCount;i++){
 signed char c=g_slgDamageMembers[i];
 if(s->hitStarted[i]==0){
 switch(actor->facing){
 case FACING_UP_RIGHT:case FACING_DOWN_RIGHT:
 if(g_slgState.actors[c].x<=s->pos.x){
 s->hitStarted[i]=1;PauseAnime(s->hits[i]->handle,0);
 }break;
 case FACING_DOWN_LEFT:case FACING_UP_LEFT:
 if(g_slgState.actors[c].x>=s->pos.x){
 s->hitStarted[i]=1;PauseAnime(s->hits[i]->handle,0);
 }break;
 }}
 if(s->hitStarted[i]==1){
 SlgMapPointToScreen(&s->hits[i]->x,&g_slgState.actors[c].x);
 SlgAnime* obj=s->hits[i];
 SlgMoveAnime(obj->handle,&obj->x);
 }
 }
}

/* The hits follow their targets. 1 when every one's animation is gone. */
int KarinHitsOver(SlgActor* actor, SlgPoint* target, KarinSpecialState* s)
{
  char i;
  char n = 0;
  for (i = 0; i < g_slgDamageCount; i++) {
    SlgMapPointToScreen(&s->hits[i]->x, &g_slgState.actors[g_slgDamageMembers[i]].x);
    SlgMoveAnime(s->hits[i]->handle, &s->hits[i]->x);
    if (s->hits[i]->handle == 0) n++;
  }
  return n >= g_slgDamageCount;
}

/* The normal attack: the body and three parts by facing, the nine layers (KarinNormalPartsStart ...), after
   D_00547298's frames a hit on every target (images2's animation 24); when the hits are over, the layers end. */
void KarinNormal(SlgActor *actor,SlgPoint *target)
{
  int GetGameTime(...);
  void KarinNormalPartsStart(SlgActor*, SlgPoint*, KarinNormalState*);
  void KarinNormalParts(SlgActor*, SlgPoint*, KarinNormalState*);
  int KarinNormalPartsEnd(SlgActor*, SlgPoint*, KarinNormalState*);
  int SlgPlayAnimeFlip(int,int,SlgAnime*,int,short);
  char c;
  int now;
  int frames;
  int i;
  char t;

  now = GetGameTime();
  frames = (now>=g_karinNormalStart?now-g_karinNormalStart:now-g_karinNormalStart)*60/1000;
  switch(actor->anime->userState) {
  case 0:
    g_karinNormal = (KarinNormalState *)::operator new(0x94);
    memset(g_karinNormal,0,0x94);
    g_karinNormal->images = SlgLoadUnitImages(actor->unitType,5);
    g_karinNormal->images2 = SlgLoadUnitImages(actor->unitType,6);
    if ((g_karinNormal->images == 0) || (g_karinNormal->images2 == 0)) {
      SlgReleaseImages(&g_karinNormal->images);
      SlgReleaseImages(&g_karinNormal->images2);
      ::operator delete((void*)g_karinNormal);
      SlgSkipAttack(actor);
      return;
    }
    break;
  case 1:
    SlgNewAnimes(&g_karinNormal->body,actor->anime,1);
    g_karinNormal->body->flags = 1;
    SlgPlayAnimeFlip(g_karinNormal->images,D_00547258[actor->facing],g_karinNormal->body,
                   4,actor->anime->flip);
    SlgNewAnimes(g_karinNormal->parts,actor->anime,3);
    i = 0;
    do {
      g_karinNormal->parts[i]->flags = 1;
      SlgAnime* part = g_karinNormal->parts[i];
      part->depth = D_00547278[actor->facing+i*4] + actor->anime->depth;
      SlgPlayAnimeFlip(g_karinNormal->images2,
                     D_00547260[actor->facing+i*4],
                     g_karinNormal->parts[i],4,
                     actor->anime->flip);
      i = i + 1;
    } while (i < 3);
    KarinNormalPartsStart(actor,target,g_karinNormal);
    g_karinNormal->wait = D_00547298[actor->facing];
    g_karinNormalStart = now;
    actor->anime->userState++;
    return;
  case 2:
    SlgMoveAnime(g_karinNormal->body->handle,target);
    i = 0;
    do {
      SlgMoveAnime(g_karinNormal->parts[i]->handle,target);
      i = i + 1;
    } while (i < 3);
    KarinNormalParts(actor,target,g_karinNormal);
    if (g_karinNormal->wait > frames) {
      return;
    }
    SlgNewAnimes(g_karinNormal->hits,actor->anime,(int)g_slgDamageCount);
    t = 0;
    if (0 < g_slgDamageCount) {
      do {
        c = g_slgDamageMembers[t];
        g_karinNormal->hits[t]->flags = 1;
        g_karinNormal->hits[t]->depth = g_slgState.actors[c].anime->depth + -1;
        SlgMapPointToScreen(&g_karinNormal->hits[t]->x,&g_slgState.actors[c].x);
        SlgPlayAnimeFlip(g_karinNormal->images2,0x18,g_karinNormal->hits[t],4,
                       actor->anime->flip);
        SlgPlayAnimeOnce(&g_karinNormal->hits[t]->handle);
        t = t + 1;
      } while (t < g_slgDamageCount);
      actor->anime->userState++;
      return;
    }
    break;
  case 3:
    SlgMoveAnime(g_karinNormal->body->handle,target);
    i = 0;
    do {
      SlgMoveAnime(g_karinNormal->parts[i]->handle,target);
      i = i + 1;
    } while (i < 3);
    KarinNormalParts(actor,target,g_karinNormal);
    t = 0;
    if (0 < g_slgDamageCount) {
      do {
        SlgMoveAnime(g_karinNormal->hits[t]->handle,&g_karinNormal->hits[t]->x);
        t = t + 1;
      } while (t < g_slgDamageCount);
      if ((0 < g_slgDamageCount) && (g_karinNormal->hits[g_slgDamageCount - 1]->handle != 0)) {
        return;
      }
    }
    SlgFreeAnimes(g_karinNormal->hits,(int)g_slgDamageCount);
    actor->anime->userState++;
    return;
  case 4:
    SlgMoveAnime(g_karinNormal->body->handle,target);
    i = 0;
    do {
      SlgMoveAnime(g_karinNormal->parts[i]->handle,target);
      i = i + 1;
    } while (i < 3);
    if (KarinNormalPartsEnd(actor,target,g_karinNormal) != 1) {
      return;
    }
    SlgFreeAnimes(&g_karinNormal->body,1);
    SlgFreeAnimes(g_karinNormal->parts,3);
    SlgFreeAnimes(g_karinNormal->layers,9);
    SlgReleaseImages(&g_karinNormal->images);
    SlgReleaseImages(&g_karinNormal->images2);
    ::operator delete((void*)g_karinNormal);
    SlgSetActorState(actor,7);
    break;
  default:
    return;
  }
  actor->anime->userState++;
}

/* The nine layers (images2's animations from D_00547248's, z a step apart), held hidden; layer i starts after
   1 + 3i frames. */
void KarinNormalPartsStart(SlgActor* actor, SlgPoint* target, KarinNormalState* s) {
 int GetGameTime(...);
 int SlgPlayAnimeFlip(int,int,SlgAnime*,int,short);
 SlgAnime** layer=s->layers;
 SlgNewAnimes(layer,actor->anime,9);
 int i=0;
 int delay=1;
 for(;delay<0x1c;delay+=3) {
 (*layer)->flags=1;
 (*layer)->depth=D_00547250[actor->facing]*(short)i+actor->anime->depth;
 (*layer)->userState=0;
 *(volatile int*)&layer[0xb]=delay;   /* (layerDelays[i], through the layer's pointer: the game's) */
 (*layer)->flags=0;
 SlgPlayAnimeFlip(s->images2,D_00547248[actor->facing]+i,*layer,4,actor->anime->flip);
 PauseAnime((*layer)->handle,1);
 HideAnime((*layer)->handle);
 *(int*)&layer[0x14]=GetGameTime();   /* (layerStarts[i]) */
 ++i; ++layer;
 }
}

/* Each layer starts when its delay is over, then follows Karin. */
void KarinNormalParts(SlgActor* actor,SlgPoint* target,KarinNormalState* s)
{
  int GetGameTime();
  int now=GetGameTime();
  SlgAnime** layer=s->layers;
  int n=9;
  do {
    SlgAnime* obj=*layer;
    switch(obj->userState) {
    case 0:
      {
        int start=*(int*)&layer[0x14];   /* (layerStarts[i] and layerDelays[i], through the layer's pointer) */
        int elapsed=(now>=start?now-start:now-start)*60/1000;
        if(*(int*)&layer[0xb]<=elapsed){
          PauseAnime(obj->handle,0);
          ++(*layer)->userState;
        }
      }
      break;
    case 1:
      SlgMoveAnime(obj->handle,target);
      break;
    }
    ++layer;
  } while(--n);
}

/* The layers stop in the other order, 25 - 3i frames from now. 1 when all have. */
int KarinNormalPartsEnd(SlgActor* actor,SlgPoint* target,KarinNormalState* s)
{
  int GetGameTime();
  int StopAnime(...);
  int now=GetGameTime();
  int cnt=0;
  int delay=0x19;
  SlgAnime** layer=s->layers;
  int n=9;
  do {
    SlgAnime* obj=*layer;
    switch(obj->userState) {
    case 1:
      *(int*)&layer[0x14]=GetGameTime();   /* (layerStarts[i], layerDelays[i]) */
      *(int*)&layer[0xb]=delay;
      ++(*layer)->userState;
      break;
    case 2:
      {
        int start=*(int*)&layer[0x14];
        int elapsed=(now>=start?now-start:now-start)*60/1000;
        if(*(int*)&layer[0xb]<=elapsed){
          StopAnime(&obj->handle);
          ++(*layer)->userState;
        }
      }
      break;
    case 3:
      cnt++;
      break;
    }
    ++layer;
    delay-=3;
  } while(--n);
  return cnt==9;
}
