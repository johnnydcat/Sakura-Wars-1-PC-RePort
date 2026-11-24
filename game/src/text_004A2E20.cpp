/* 20 functions from 0x004A2E20 to 0x004A4A40: one of the game's original objects (Girisu's attacks, entry point
   GirisuAttack; its .data from 0x547CF4: the attack table, the offset, animation and timing tables, then its
   strings). The normal (and critical) attack: Girisu's parts, then twelve bubbles ("Girisu::Bubble%d") rise round
   her, float to the target and burst on it (the critical's hit five times). The special: the screen fades, a
   picture zooms in with stars flying out of it ("Giris::Star%d"), the special's pictures follow one another, while
   hits go off at Girisu, round the screen and at the attacker. */
#include "common.h"
#include <windows.h>
#include <stdlib.h>
#include "slgact.h"
extern SlgActor* g_slgAttacker;

/* The object's data, in the order the game has it. */
void GirisuNormalAttack(SlgActor* actor, SlgPoint* target);
void GirisuSpecialAttack(SlgActor* actor, SlgPoint* target);
SlgAttackFn g_girisuAttacks[4] = {GirisuNormalAttack, GirisuSpecialAttack, GirisuNormalAttack, GirisuNormalAttack}; /* by the attack's kind */
struct GirisuOffset { short x, y; };
/* where the bubbles go, round the target (pixels) */
GirisuOffset g_girisuBubbleOffsets[12] = {{-96, -48}, {0, -48}, {96, -48}, {96, 0}, {96, 48}, {0, 48}, {-96, 48}, {-96, 0}, {-48, -24}, {48, -24}, {48, 24}, {-48, 24}};
char g_girisuNormalParts[12] = {0, 1, 0, 0, 6, 6, -1, -1, 7, 7, 1, 1}; /* the normal's parts (SlgStartFxParts's) */
short g_girisuBubbleWobble[10] = {1, 16, 1, 32, 80, 20, 0, 0, 0, 0}; /* a bursting bubble's scale's motion (SlgStartPath's) */
char g_girisuPictureOrder[8] = {0, 1, 2, 3, 4, 5, 6, 6};   /* the special's pictures, in turn */
char g_girisuPictureFrames[8] = {40, 4, 5, 6, 4, 4, -1, 1}; /* and how long each shows (-1 the end) */
int g_girisuBackShown = 0;              /* the black screen's drawn sprite */
int g_girisuHitsStart = 0;              /* when GirisuSpecialHits's wait started (ms) */
int g_girisuImages3 = 0;                /* the special's image set 9 */
int g_girisuPictures[6] = {0};          /* the special's pictures (the attack's images 0-5, centred) */
int g_girisuStart = 0;                  /* when the normal's wait started (ms) */
int g_girisuSpecialStart = 0;           /* when the special's wait started (ms) */
SlgAttackAnime* g_girisuAnime = 0;
int g_girisuBack = 0;                   /* the black screen (surface 12 cleared, 640 by 480) */
int g_girisuPictureShown = 0;           /* the picture drawn */
int g_girisuZoomPicture = 0;            /* the picture zooming in (the attack's image 7) */
int g_girisuScreenStart = 0;            /* when GirisuSpecialScreen's step started (ms) */
int D_00AFAF0C[2] = {0}; /* (nothing refers to it by its address) */

/* A bubble's task's data ("Girisu::Bubble%d", 0x5C bytes). Its height is drawn above its position, bobbing. */
struct GirisuBubbleData {
    SlgAnime* sprite;                  /* +0x00 */
    int wobble;                         /* +0x04 SlgStartPath's state, with the scale: */
    SlgPoint scale;                     /* +0x08 */
    int field_10[5];                    /* +0x10 */
    SlgPoint pos;                       /* +0x24 on the map, 16.16 */
    SlgPoint dest;                      /* +0x2C where it floats to (round the target) */
    SlgPoint vel;                       /* +0x34 a frame */
    SlgPoint start;                     /* +0x3C */
    int height;                         /* +0x44 above the map */
    int ground;                         /* +0x48 its tile's level's height (GirisuLevelHeight) */
    int bob;                            /* +0x4C how far it bobs (pixels) */
    int startHeight;                    /* +0x50 */
    short wait;                         /* +0x54 frames: of its step */
    short bobAngle;                     /* +0x56 (of 512, 8 a frame) */
    int time;                           /* +0x58 when its wait started (ms) */
};
LAYOUT_CHECK(GirisuBubbleData, sizeof(GirisuBubbleData) == 0x5C && OFFSET_IS(GirisuBubbleData, pos, 0x24) &&
             OFFSET_IS(GirisuBubbleData, height, 0x44) && OFFSET_IS(GirisuBubbleData, time, 0x58));

/* A star's task's data ("Giris::Star%d", 0x18 bytes): it flies out of the picture's middle, growing. */
struct GirisuStarData {
    SlgAnime* sprites[2];              /* +0x00 the star and its glow */
    SlgPoint scale;                     /* +0x08 */
    SlgPoint vel;                       /* +0x10 a frame */
};
LAYOUT_CHECK(GirisuStarData, sizeof(GirisuStarData) == 0x18 && OFFSET_IS(GirisuStarData, vel, 0x10));

int RemoveSprBufVar(int *callback);


/* Girisu's attack: by the attack's kind (g_girisuAttacks). */
void GirisuAttack(SlgActor* actor, SlgPoint* target)
{
  g_girisuAttacks[actor->unit.attackKind](actor, target);
}

/* The normal attack, by its step: the animation made (0), Girisu's three parts, the others' offset by her facing
   (1), 60 frames (2: then the bubbles), until the parts and the bubbles are over (3), 30 frames. */
void GirisuNormalAttack(SlgActor* actor, SlgPoint* target){

int GetGameTime(...),SlgSkipNormalAttack(...),SlgPlayAnimeOnce(...),GirisuStartBubbles(...),SlgFreeAttackFx(...),SlgSetActorState(...);
SlgAttackAnime* SlgNewAttackFx(SlgActor*);void SlgNewAnimes(SlgAnime**,SlgAnime*,int);void SlgFreeAnimes(SlgAnime**,int);
int SlgStartFxParts(SlgAnime**,char*,int,char,SlgAttackAnime*,int);short GirisuMoveParts(...);
int now=GetGameTime();int elapsed=now>=g_girisuStart?now-g_girisuStart:now-g_girisuStart;int frames=elapsed*60/1000;
switch(actor->step){
case 0:g_girisuAnime=SlgNewAttackFx(actor);if(g_girisuAnime)goto advance;SlgSkipNormalAttack(actor);break;
case 1:
g_girisuAnime->partCount=3;SlgNewAnimes(g_girisuAnime->parts,actor->anime,3);
g_girisuAnime->parts[2]->flags=1;g_girisuAnime->parts[1]->flags=1;
SlgStartFxParts(g_girisuAnime->parts,g_girisuNormalParts,3,actor->facing,g_girisuAnime,4);
SlgPlayAnimeOnce(&g_girisuAnime->parts[1]->handle);SlgPlayAnimeOnce(&g_girisuAnime->parts[2]->handle);
switch(actor->facing){
case FACING_DOWN_RIGHT:g_girisuAnime->target.x=0xffb40000;g_girisuAnime->target.y=0xff900000;break;
case FACING_DOWN_LEFT:g_girisuAnime->target.x=0x4C0000;g_girisuAnime->target.y=0xff900000;break;
case FACING_UP_RIGHT:g_girisuAnime->target.x=0xffbc0000;g_girisuAnime->target.y=0xff900000;break;
case FACING_UP_LEFT:g_girisuAnime->target.x=0x440000;g_girisuAnime->target.y=0xff900000;break;
}
g_girisuAnime->wait=60;g_girisuStart=now;++actor->step;break;
case 2:GirisuMoveParts(target);if(g_girisuAnime->wait<=frames){GirisuStartBubbles();++actor->step;}break;
case 3:if(!GirisuMoveParts(target)&&!g_girisuAnime->field_96){g_girisuAnime->wait=30;g_girisuStart=now;advance:++actor->step;}break;
default:if(g_girisuAnime->wait<=frames){SlgFreeAnimes(g_girisuAnime->parts,(int)g_girisuAnime->partCount);SlgFreeAttackFx(g_girisuAnime);SlgSetActorState(actor,7);}
}}

/* Starts the twelve bubbles' tasks (the anime's field_96 counts those alive). */
void GirisuStartBubbles()
{
  SlgTask* SlgStartAnimeDataTask(void (*)(SlgTask*),int,const char*); void GirisuBubble(SlgTask*);
  char buffer[256];
  int (__cdecl *format)(char*,const char*,...) = wsprintfA;
  g_girisuAnime->field_96 = 0;
  for (int i = 0; i < 12; ++i) {
    format(buffer, "Girisu::Bubble%d", i);
    SlgTask* task = SlgStartAnimeDataTask(GirisuBubble, 0x5c, buffer);
    if (task) {
      ++g_girisuAnime->field_96;
      task->number = i;
    }
  }
}

/* A bubble (the task's number picks where it goes), by its step: at the attacker, a random way off, its animation
   (0), a random wait (1), rising 4 pixels a frame to 128 above its level (2: its way to its place worked out),
   floating there (3), sinking (4) or, over a target, sinking onto it (5: its hit; the critical's bursts five
   times: 6), its last animation (7). */
void GirisuBubble(SlgTask* task)

{
int GetGameTime(...);
int GirisuLevelHeight(...);
int SlgRand27(...);
int SlgPlayAnime(...);
int SlgHideAnime(...);
int SlgShowAnime(...);
int GirisuBubbleDraw(...);
int SlgAtan2(...);
int SlgVectorFromAngle(...);
int SlgGetActorAtPixel(...);
int SlgFindDamageMember(...);
int StopAnime(...);
int SlgMapToScreen(...);
int SlgMoveAnime(...);
int SlgStartAutoPtnChg(int, int*, short, int, int, int);
int SlgPlayAnimeFlip(int, int, SlgAnime*, int, short);
SlgTask* SlgStartAutoPtnChg2(int, int*, short, int, int, int);
int SlgStartPath(...);
int SlgMovePath(...);
int SlgScaleAnime(...);
int IsAnimeFinished(...);
int GirisuBubbleEnd(...);


  SlgPoint *pos;
  SlgPoint *dest;
  GirisuBubbleData *b;
  SlgPoint *src;
  SlgAnime* sprite;
  int now;
  int i;
  int r;
  int limit;
  int v[4];

  b = (GirisuBubbleData*)task->data[0];
  sprite = b->sprite;
  *(unsigned short *)&b->bobAngle = b->bobAngle + 8U & 0x1ff;
  now = GetGameTime();
  v[0] = ((now >= b->time ? now - b->time : now - b->time) * 0x3c) / 1000;
  switch(task->state) {
  case '\0':
    pos = &b->pos;
    dest = &b->dest;
    src = (SlgPoint*)&g_slgAttacker->x;
    *pos = *src;
    *dest = *src;
    b->dest.x += g_girisuBubbleOffsets[task->number].x * 0x10000;
    b->dest.y += g_girisuBubbleOffsets[task->number].y * 0x10000;
    b->height = GirisuLevelHeight(pos);
    b->ground = GirisuLevelHeight(dest);
    v[2] = SlgRand27() % 0x30 << 0x10;
    v[3] = SlgRand27() % 0x30 << 0x10;
    switch (*(unsigned char *)&task->number & 3) {
    case 0:
      v[2] = -v[2];
      v[3] = -v[3];
      break;
    case 1:
      v[3] = -v[3];
      break;
    case 2:
      break;
    default:
      v[2] = -v[2];
    }
    b->pos.x += v[2];
    b->pos.y += v[3];
    if (g_slgAttacker->unit.attackKind == ATTACK_CRITICAL)
      SlgPlayAnime(g_girisuAnime->images2,0xe,sprite,4);
    else
      SlgPlayAnime(g_girisuAnime->images2,9,sprite,4);
    SlgHideAnime(sprite->handle);
    b->height += (SlgRand27() % 0x60) * 0x10000;
    b->startHeight = b->height;
    i = SlgRand27();
    b->bob = 0x14;
    *(unsigned short *)&b->wait = i & 0xf;
    task->startTime = task->now;
    task->state = task->state + 1;
    return;
  case '\x01':
    if (b->wait > task->frames) {
      return;
    }
    task->startTime = task->now;
    task->frames = 0;
    task->state = task->state + 1;
    SlgShowAnime(sprite->handle);
  case '\x02':
    b->height = b->startHeight;
    i = 0;
    if (i < task->frames) {
    limit = (int)(0x800000 + b->ground);
    for (; i < task->frames; i++) {
      b->height += 0x40000;
      if (b->height >= limit) {
        r=SlgAtan2(b->dest.y - b->pos.y,b->dest.x - b->pos.x);
        SlgVectorFromAngle(&b->vel,0x10000,r);
        if ((b->vel.x | b->vel.y) != 0) {
          r = abs(b->vel.y);
          now = abs(b->vel.x);
          if (now > r) {
            b->wait = abs(b->dest.x - b->pos.x) / now;
          }
          else {
            b->wait = abs(b->dest.y - b->pos.y) / r;
          }
        }
        else {
          b->wait = 0;
        }
        b->start.x = b->pos.x;
        b->start.y = b->pos.y;
        task->state = task->state + 1;
        task->startTime = task->now;
        break;
      }
    }
    }
    GirisuBubbleDraw(sprite,b);
    return;
  case '\x03':
    if (b->wait <= task->frames) {
      b->pos=b->dest;
      b->wait=4;
      b->start=b->pos;
      b->startHeight = b->height;
      b->time = now;
      task->startTime = task->now;
      if (g_slgAttacker->unit.attackKind == 3) {
        task->state = task->state + 1;
      }
      else {
        i = (short)SlgGetActorAtPixel(b->dest.x,b->dest.y);
        if (i >= 0) {
          i = (short)SlgFindDamageMember(i);
        }
        if (i >= 0) {
          task->state = 5;
        }
        else {
          task->state = task->state + 1;
        }
      }
    }
    else {
      b->pos.x = b->vel.x * task->frames + b->start.x;
      b->pos.y = b->vel.y * task->frames + b->start.y;
    }
    GirisuBubbleDraw(sprite,b);
    return;
  case '\x04':
    i = b->startHeight - (task->frames << 16);
    b->height = i;
    if (i < b->ground) {
      b->height = b->ground;
    }
    GirisuBubbleDraw(sprite,b);
    if (b->wait <= v[0]) {
      b->wait = 4;
      b->time = now;
      b->bob = 0x14 - task->frames;
      if (b->bob < 0) {
        b->bob = 0;
      }
      if (b->bob <= 0 && b->height <= b->ground) {
        StopAnime(&sprite->handle);
        sprite->flags = 1;
        SlgPlayAnime(g_girisuAnime->images2,10,sprite,4);
        SlgMapToScreen(v+2,&b->pos);
        v[3] = v[3] - b->height;
        SlgMoveAnime(sprite->handle,v+2);
        task->state = 7;
        return;
      }
    }
    break;
  case '\x05':
    i = b->startHeight - (task->frames << 16);
    b->height = i;
    if (i < b->ground) {
      b->height = b->ground;
    }
    GirisuBubbleDraw(sprite,b);
    if (b->wait <= v[0]) {
      b->wait = 4;
      b->time = now;
      b->bob = 0x14 - task->frames;
      if (b->bob < 0) {
        b->bob = 0;
      }
      if (b->bob <= 0 && b->height <= (int)(0x400000 + b->ground)) {
        pos = &b->pos;
        SlgStartAutoPtnChg(10,(int*)pos,sprite->depth,0,g_girisuAnime->images2,4);
        StopAnime(&sprite->handle);
        if (g_slgAttacker->unit.attackKind == ATTACK_CRITICAL) {
          SlgPlayAnimeFlip(g_girisuAnime->images2,0xd,sprite,4,SlgRand27() & 0x10);
          task->param = 5;
          b->wait = 5;
          task->startTime = task->now;
          task->state = task->state + 1;
        }
        else {
          sprite->flags = 1;
          SlgPlayAnimeFlip(g_girisuAnime->images2,0xb,sprite,4,SlgRand27() & 0x10);
          b->start = b->pos;
          task->state = 7;
        }
        SlgMapToScreen(v+2,pos);
        SlgMoveAnime(sprite->handle,v+2);
        return;
      }
    }
    break;
  case '\x06':
    SlgMapToScreen(v+2,&b->pos);
    v[3] = v[3] - b->height;
    if (b->wait <= v[0]) {
      b->wait = 5;
      b->time = now;
      if (task->param != 0) {
        task->param = task->param - 1;
        SlgTask* hit = SlgStartAutoPtnChg2(10,v+2,sprite->depth,0,g_girisuAnime->images2,4);
        v[0] = v[2];
        v[1] = v[3];
        if (hit != 0) {
          v[1] = v[3] - 0x200000;
          if (SlgRand27() & 1) {
            v[0] += (SlgRand27() & 0x3f) * 0x10000;
          }
          else {
            v[0] += -(SlgRand27() & 0x3f) * 0x10000;
          }
          if (SlgRand27() & 1) {
            r = SlgRand27() & 0x3f;
          }
          else {
            r = -(SlgRand27() & 0x3f);
          }
          v[1] = v[1] + r * 0x10000;
          SlgMoveAnime(((SlgAnime*)hit->data[0])->handle,v);
        }
      }
    }
    SlgStartPath(&b->wobble,((char*)&g_girisuBubbleWobble),0x20,0x10);
    for (i = 0; i < task->frames; i++) {
      if (SlgMovePath(&b->wobble) == 0) {
        StopAnime(&sprite->handle);
        sprite->flags = 1;
        SlgPlayAnimeFlip(g_girisuAnime->images2,0xc,sprite,4,sprite->flip);
        SlgMoveAnime(sprite->handle,v+2);
        task->state = task->state + 1;
        break;
      }
    }
    if (i == task->frames) {
      SlgMoveAnime(sprite->handle,v+2);
      SlgScaleAnime(sprite->handle,&b->scale);
      return;
    }
    break;
  default:
    b->pos = b->start;
    SlgMapToScreen(v+2,&b->pos);
    v[3] = v[3] - b->height;
    SlgMoveAnime(sprite->handle,v+2);
    if (IsAnimeFinished(sprite->handle) != 0) {
      GirisuBubbleEnd(task);
    }
  }
}

/* A bubble is gone. */
void GirisuBubbleEnd(SlgTask* task)
{
  void SlgEndAnimeDataTask(SlgTask*);
  g_girisuAnime->field_96 = g_girisuAnime->field_96 + -1;
  SlgEndAnimeDataTask(task);
}
/* The height of the level of a map position's tile (a level 24 pixels, 16.16). */
int GirisuLevelHeight(int* p) {int SlgSnapToCell(...);int SlgPixelToCell(...);
SlgCell& cell=*(SlgCell*)&p;   /* (the tile in the parameter's own slot, as the game's) */
SlgSnapToCell(&cell,(int)(short)(p[0]>>16),(int)(short)(p[1]>>16));SlgPixelToCell(&cell,cell.x,cell.y);return (g_slgState.mapCells[cell.y][cell.x]&31)*0x180000;}

/* Draws a bubble: its height above its position, bobbing; its drawing order by its place on the map. */
void GirisuBubbleDraw(SlgAnime* a,GirisuBubbleData* b) {
int SlgMapToScreen(...);int SlgSin(...);int SlgDepthOfY(...);int SlgMoveAnime(...);int SlgSetAnimeHandleDepth(...);
int v[2];int* p=&b->pos.x;SlgMapToScreen(v,p);v[1]-=b->height;v[1]+=SlgSin((int)b->bobAngle)*b->bob;
a->depth=SlgDepthOfY((int)(short)(p[0]>>16),(int)(short)(b->pos.y>>16))-16;
SlgMoveAnime(a->handle,v);SlgSetAnimeHandleDepth(a->handle,(int)a->depth);
}

/* Puts Girisu's parts at a position (the others at the anime's target offset) and runs them: SlgMoveFxParts's
   (0 once they are over). */
short GirisuMoveParts(SlgPoint *p) {
 int SlgMoveAnime(...);short SlgMoveFxParts(SlgAnime**,short);
SlgAnime* q=g_girisuAnime->parts[0]; int i; *(SlgPoint*)&q->x=*p;
for(i=1;i<g_girisuAnime->partCount;i++){
q=g_girisuAnime->parts[i];*(SlgPoint*)&q->x=*p;
g_girisuAnime->parts[i]->x+=g_girisuAnime->target.x;
g_girisuAnime->parts[i]->y+=g_girisuAnime->target.y;
q=g_girisuAnime->parts[i];SlgMoveAnime(q->handle,&q->x);
}
return SlgMoveFxParts(g_girisuAnime->parts,g_girisuAnime->partCount);
}

/* The special, by its step: loaded (0), Girisu's parts (1), the screen's steps (GirisuSpecialScreen) with the
   parts' animations (2-6), Girisu at the target (7), 120 frames (8), 120 more; the hits (GirisuSpecialHits) all
   along. */
void GirisuSpecialAttack(SlgActor* actor,SlgPoint* target) {
void GirisuSpecialMakePictures(SlgActor*),GirisuSpecialHits(SlgActor*);int GirisuSpecialScreen();
extern signed char g_slgDamageCount;extern unsigned short g_slgFlags;
int GetGameTime(...),SlgLoadUnitImages(...),SlgSkipAttack(...),SlgSaveAndShowPlane(...),SlgPickAttackVoice(...),SlgPlayAttackVoice(...),SlgPlayAnime(...),PauseAnime(...),IsAnimeFinished(...),StopAnime(...),SlgMoveAnime(...),SlgFreeAttackFx(...),SlgReleaseImages(...),func_0046BBA0(...),SlgSetActorState(...);
SlgAttackAnime* SlgNewAttackFx(SlgActor*);void SlgNewAnimes(SlgAnime**,SlgAnime*,int);void SlgFreeAnimes(SlgAnime**,int);
int SlgHideDamageMembers(short),SlgShowDamageMembers(short),SlgMoveFxParts(SlgAnime**,short);
int now=GetGameTime();int ticks=(now>=g_girisuSpecialStart?now-g_girisuSpecialStart:now-g_girisuSpecialStart)*60/1000;
switch(actor->step){
case 0:
g_girisuAnime=SlgNewAttackFx(actor);if(!g_girisuAnime)break;
g_girisuImages3=SlgLoadUnitImages(actor->unitType,9);
if(!g_girisuImages3){SlgSkipAttack(actor);break;}
SlgSaveAndShowPlane(4,3);GirisuSpecialMakePictures(actor);SlgPickAttackVoice(actor);SlgPlayAttackVoice();goto advance;
case 1:
SlgHideDamageMembers(g_slgDamageCount);SlgNewAnimes(g_girisuAnime->parts,actor->anime,3);
g_girisuAnime->partCount=3;
g_girisuAnime->parts[1]->depth+=3;
g_girisuAnime->parts[2]->depth+=4;
g_girisuAnime->parts[0]->x=0xfff00000;
g_girisuAnime->parts[0]->y=0xB00000;
g_girisuAnime->parts[1]->x=0xff700000;
g_girisuAnime->parts[1]->y=0xff700000;
*(SlgPoint*)&g_girisuAnime->parts[2]->x=*(SlgPoint*)&g_girisuAnime->parts[1]->x;
g_girisuAnime->parts[0]->flags=1;
g_girisuAnime->parts[1]->flags=1;
g_girisuAnime->parts[2]->flags=1;
SlgPlayAnime(g_girisuAnime->images,0,g_girisuAnime->parts[0],4);
PauseAnime(g_girisuAnime->parts[0]->handle,1);
((int(*)(SlgActor*))GirisuSpecialScreen)(actor);++actor->step;break;
case 2:
if(((int(*)(SlgActor*))GirisuSpecialScreen)(actor)){PauseAnime(g_girisuAnime->parts[0]->handle,0);SlgPlayAnime(g_girisuImages3,1,g_girisuAnime->parts[1],4);goto advance2;}break;
case 3:
if(((int(*)(SlgActor*))GirisuSpecialScreen)(actor)){SlgPlayAnime(g_girisuAnime->images2,4,g_girisuAnime->parts[2],4);++actor->step;break;}break;
case 4:
((int(*)(SlgActor*))GirisuSpecialScreen)(actor);SlgMoveFxParts(g_girisuAnime->parts,g_girisuAnime->partCount);
if(IsAnimeFinished(g_girisuAnime->parts[2]->handle)){StopAnime(&g_girisuAnime->parts[2]->handle);SlgPlayAnime(g_girisuImages3,0,g_girisuAnime->parts[2],4);++actor->step;break;}break;
case 5:
if(IsAnimeFinished(g_girisuAnime->parts[2]->handle)){++g_girisuAnime->field_8C;++g_girisuAnime->field_8D;++actor->step;}
((int(*)(SlgActor*))GirisuSpecialScreen)(actor);break;
case 6:
if(((int(*)(SlgActor*))GirisuSpecialScreen)(actor))goto advance;
SlgMoveFxParts(g_girisuAnime->parts,g_girisuAnime->partCount);break;
advance:++actor->step;break;
case 7:
StopAnime(&g_girisuAnime->parts[0]->handle);StopAnime(&g_girisuAnime->parts[1]->handle);StopAnime(&g_girisuAnime->parts[2]->handle);
SlgPlayAnime(g_girisuAnime->images,1,g_girisuAnime->parts[0],4);
SlgMoveAnime(g_girisuAnime->parts[0]->handle,target);
g_girisuAnime->parts[0]->field_1E=actor->anime->field_1E;
g_girisuAnime->parts[0]->depth=actor->anime->depth;
((int(*)(SlgActor*))GirisuSpecialScreen)(actor);SlgShowDamageMembers(g_slgDamageCount);
g_girisuAnime->wait=120;g_girisuSpecialStart=now;
advance2:++g_girisuAnime->field_8D;++actor->step;break;
case 8:g_slgFlags&=0xffbf;if(g_girisuAnime->wait<=ticks){g_girisuAnime->wait=120;g_girisuSpecialStart=now;goto advance2;}break;
default:if(g_girisuAnime->wait<=ticks){SlgFreeAnimes(g_girisuAnime->parts,(int)g_girisuAnime->partCount);SlgFreeAttackFx(g_girisuAnime);SlgReleaseImages(&g_girisuImages3);func_0046BBA0();SlgSetActorState(actor,7);return;}
}
GirisuSpecialHits(actor);
}

/* Makes the special's pictures by surface 12: the attack's images 0-5 (centred at 296, 206), the black screen,
   drawn behind Girisu, and the zooming picture (its image 7). */
void GirisuSpecialMakePictures(SlgActor* actor) {
int SlgLoadAttackBg(...),SlgLoadAttackBgRect(...),GetSurface(...),NewSpriteFromSurface(...),ClearSurface(...),SlgPutSprite(...);
extern char D_0053C950;
RECT r;SlgLoadAttackBg(actor,6,4);
int i=0;int* q=g_girisuPictures;
do{*q=0;if(SlgLoadAttackBgRect(actor,i,12,&r)){int w=r.right-r.left;int h=r.bottom-r.top;*q=NewSpriteFromSurface(296-w/2,206-h/2,GetSurface(12),&r,0);}++q;++i;}while((int)q<(int)&g_girisuStart);
SetRect(&r,0,0,640,480);ClearSurface(12,0);
g_girisuBack=NewSpriteFromSurface(0,0,GetSurface(12),&r,0);
g_girisuBackShown=SlgPutSprite(&D_0053C950,g_girisuBack,0,0,4,1,g_slgAttacker->anime->depth+2,0);
g_girisuZoomPicture=0;if(SlgLoadAttackBgRect(actor,7,12,&r))g_girisuZoomPicture=NewSpriteFromSurface(0,0,GetSurface(12),&r,0);
}

/* The screen's part of the special, by its step (the anime's field_8C): the fade (0-1: 30 frames), 59 frames (2:
   then the stars and the first picture), the picture zooming in for 30 frames (3), the pictures in turn (4-5),
   until the attack's step 5 (6), a fade (7-8: 90 frames), the fade back (9-10: 60 frames). 1 when steps 1, 8 and 10
   end. */
int GirisuSpecialScreen(){
extern char D_0053C950;extern unsigned short g_slgFlags;
int GetGameTime(...),SlgPutSprite(...),FreeSpriteVar(...),SlgFadeFromBlack(...),SlgIsFadeDone(...),GetSpriteSurface(...),DrawSpriteScaled(...),SetRedraw(...),SlgFadeToWhite(...),func_0046BBA0(...),SlgRestorePlanes(...),SlgFadeFromWhite(...);
void GirisuStartStars(),GirisuSpecialPictures(),GirisuSpecialHidePicture(),GirisuSpecialFreePictures();
int now=GetGameTime();int ticks=(now>=g_girisuScreenStart?now-g_girisuScreenStart:now-g_girisuScreenStart)*60/1000;
switch(g_girisuAnime->field_8C){
case 0:g_slgFlags&=0xfff9;g_girisuAnime->wait=30;SlgFadeFromBlack(30);++g_girisuAnime->field_8C;goto zero;
case 1:if(SlgIsFadeDone()){g_girisuAnime->wait=59;g_girisuScreenStart=now;++g_girisuAnime->field_8C;return 1;}goto zero;
case 2:if(g_girisuAnime->wait<=ticks){GirisuStartStars();g_girisuAnime->wait=30;g_girisuAnime->field_20[2]=0;++g_girisuAnime->field_8C;g_girisuScreenStart=now;g_girisuPictureShown=SlgPutSprite(&D_0053C950,g_girisuPictures[0],0,0,4,0,511,0);}zero:return 0;
case 3:if(g_girisuAnime->wait<=ticks){RemoveSprBufVar(&g_girisuBackShown);FreeSpriteVar(&g_girisuBack);FreeSpriteVar(&g_girisuZoomPicture);g_girisuAnime->wait=1;g_girisuAnime->pattern=0;g_girisuAnime->start=now;++g_girisuAnime->field_8D;++g_girisuAnime->field_8C;}
else {g_girisuAnime->field_20[2]=ticks*0xd5555;int scale=((short)(g_girisuAnime->field_20[2]>>16)*65536)/140;int off=scale*120/65536;DrawSpriteScaled(g_girisuZoomPicture,320-off,384-off,GetSpriteSurface(g_girisuBack),0,scale,scale);SetRedraw(4,1);}goto zero;
case 4:GirisuSpecialPictures();if(g_girisuAnime->wait>=0)goto zero;++g_girisuAnime->field_8C;break;
case 5:GirisuSpecialHidePicture();++g_girisuAnime->field_8C;goto zero;
case 6:goto zero;
case 7:SlgFadeToWhite(90);g_girisuAnime->wait=90;++g_girisuAnime->field_8C;goto zero;
case 9:func_0046BBA0();*(unsigned char*)&g_slgFlags|=0x46;SlgRestorePlanes();GirisuSpecialFreePictures();SlgFadeFromWhite(60);g_girisuAnime->wait=60;++g_girisuAnime->field_8C;goto zero;
case 8:case 10:if(SlgIsFadeDone()){++g_girisuAnime->field_8C;return 1;}goto zero;
default:break;
}return 1;}

/* Frees the pictures (and hides plane 4). */
void GirisuSpecialFreePictures() {int SlgClearPlane(...);int FreeSpriteVar(...);SlgClearPlane(4);int *p=g_girisuPictures;do{FreeSpriteVar(p);p+=1;}while((int)p<(int)&g_girisuStart);}

/* The pictures in turn (g_girisuPictureOrder, each its frames: the anime's pattern the one shown, wait the frames
   left; below 0 at the end). */
void GirisuSpecialPictures() {
  extern char D_0053C950;
int GetGameTime(...); int SlgPutSprite(...);
int now=GetGameTime(); SlgAttackAnime* p=g_girisuAnime;
int elapsed=now>=p->start?now-p->start:now-p->start;
int ticks=elapsed*60/1000;
if(p->wait<=ticks) {
int delay=(g_girisuPictureFrames)[p->pattern];
p->wait=p->wait-ticks+delay;
while(delay>=0) {
if(g_girisuAnime->wait>0) {
RemoveSprBufVar(&g_girisuPictureShown);
g_girisuPictureShown=SlgPutSprite(&D_0053C950,g_girisuPictures[(g_girisuPictureOrder)[g_girisuAnime->pattern]],0,0,4,0,511,0);
g_girisuAnime->start=now;
}
++g_girisuAnime->pattern;
if(g_girisuAnime->wait>0)break;
delay=(g_girisuPictureFrames)[g_girisuAnime->pattern];
g_girisuAnime->wait=g_girisuAnime->wait-ticks+delay;
}
}
}

/* Takes the picture away. */
void GirisuSpecialHidePicture(void) { RemoveSprBufVar(&g_girisuPictureShown); }

/* The special's hits, by the anime's field_8D (the anime's field_96 the frames between): at Girisu every 25 frames
   (2), and round the screen every 7 (3-4), and at the attacker every 10 (6-7). */
void GirisuSpecialHits(SlgActor* actor) {
int GetGameTime(...);void GirisuHitAtGirisu(SlgActor*),GirisuHitAround(SlgActor*),GirisuHitAtAttacker(SlgActor*);

int now=GetGameTime();int elapsed=now>=g_girisuHitsStart?now-g_girisuHitsStart:now-g_girisuHitsStart;int frames=elapsed*60/1000;
switch(g_girisuAnime->field_8D){
case 0:g_girisuAnime->field_96=1;g_girisuHitsStart=now;++g_girisuAnime->field_8D;return;
case 2:if(g_girisuAnime->field_96<=frames){g_girisuAnime->field_96=25;g_girisuHitsStart=now;GirisuHitAtGirisu(actor);}break;
case 3:g_girisuAnime->field_96=1;++g_girisuAnime->field_8D;
case 4:if(g_girisuAnime->field_96<=frames){g_girisuAnime->field_96=7;GirisuHitAtGirisu(actor);g_girisuHitsStart=now;GirisuHitAround(actor);}break;
case 6:g_girisuAnime->field_96=1;++g_girisuAnime->field_8D;
case 7:if(g_girisuAnime->field_96<=frames){g_girisuAnime->field_96=10;g_girisuHitsStart=now;GirisuHitAtAttacker(actor);}break;
}}

/* A hit at Girisu's first part, 40 pixels up, a random way off. */
void GirisuHitAtGirisu(SlgActor* actor) {
  SlgTask* SlgStartUnitAutoPtnChg2(int,int*,short,int,SlgActor*,int,int); int SlgRand27(...); int SlgMoveAnime(...);
 SlgAnime* obj=g_girisuAnime->parts[0];
 SlgTask* r=SlgStartUnitAutoPtnChg2(3,&obj->x,obj->depth-1,0,actor,8,4);
 int v[2];
 if(r) {
 v[0]=(SlgRand27()&63)<<16; v[1]=(SlgRand27()&63)<<16;
 if(SlgRand27()&1)v[0]=-v[0];
 if(SlgRand27()&1)v[1]=-v[1];
 v[1]-=0x280000;
 v[0]+=g_girisuAnime->parts[0]->x;
 v[1]+=g_girisuAnime->parts[0]->y;
 SlgMoveAnime(((SlgAnime*)r->data[0])->handle,v);
 }
}

/* A hit somewhere over the screen. */
void GirisuHitAround(SlgActor* actor) {

int SlgRand27(...); SlgTask* SlgStartUnitAutoPtnChg2(int,int*,short,int,SlgActor*,int,int); int SlgMoveAnime(...);
int index=(SlgRand27()-2+g_girisuAnime->parts[0]->depth)&3;
SlgTask* r=SlgStartUnitAutoPtnChg2(2,&g_girisuAnime->parts[0]->x,index,SlgRand27()&16,actor,8,4);
int v[2];
if(r) {v[0]=(SlgRand27()%300)<<16;v[1]=(SlgRand27()%220)<<16;
if(SlgRand27()&1)v[0]=-v[0];
if(SlgRand27()&1)v[1]=-v[1];
v[0]-=0x280000;v[1]-=0x700000;
SlgMoveAnime(((SlgAnime*)r->data[0])->handle,v);
}}

/* A hit at the attacker (g_slgAttacker), a random way off. */
void GirisuHitAtAttacker(SlgActor* actor) {

int SlgMapPointToScreen(...),SlgRand27(...),SlgMoveAnime(...);SlgTask* SlgStartUnitAutoPtnChg2(int,int*,int,int,SlgActor*,int,int);
int v[2];SlgMapPointToScreen(v,&g_slgAttacker->x);
int layer=g_slgAttacker->anime->depth-(short)((v[1]/2)>>16);
SlgTask* r=SlgStartUnitAutoPtnChg2(2,v,layer,SlgRand27()&16,actor,8,4);
if(r){int x=(SlgRand27()%96)<<16;int y=(SlgRand27()%48)<<16;
if(SlgRand27()&1)x=-x;if(SlgRand27()&1)y=-y;
v[0]=v[0]-0x280000+x;v[1]=v[1]-0x700000+y;
SlgMoveAnime(((SlgAnime*)r->data[0])->handle,v);
}}

/* Starts the 32 stars' tasks, a 32nd of a turn apart. */
void GirisuStartStars() {
 SlgTask* SlgStartDataTask(void (*)(SlgTask*),int,const char*); void GirisuStar(SlgTask*);
 char buffer[256]; int (__cdecl *format)(char*,const char*,...)=wsprintfA; short offset=0;
 for(int i=0;i<32;offset+=16,++i) {
 format(buffer,"Giris::Star%d",i);
 SlgTask* task=SlgStartDataTask(GirisuStar,24,buffer);
 if(task)task->number=offset;
 }
}

/* A star: from the picture's middle (144 pixels down) out its way (the task's number), growing, until it leaves
   the screen. */
void GirisuStar(SlgTask* task){

int SlgVectorFromAngle(SlgPoint*,int,short);int SlgPlayAnime(...);int SlgIsOnScreen(...);int SlgMoveAnime(...);int SlgScaleAnime(...);int SlgEndTask(...);
void SlgNewAnimes(SlgAnime**,SlgAnime*,int);void SlgFreeAnimes(SlgAnime**,int);
GirisuStarData* q=(GirisuStarData*)task->data[0];
switch(task->state){
case 0:
SlgNewAnimes(q->sprites,g_girisuAnime->parts[0],2);
q->sprites[0]->x=0;q->sprites[0]->y=0x900000;
q->sprites[0]->depth+=2;++q->sprites[1]->depth;
q->scale.y=65536;q->scale.x=65536;
SlgVectorFromAngle(&q->vel,0xd5555,task->number);
SlgPlayAnime(g_girisuAnime->images2,1,q->sprites[0],4);
SlgPlayAnime(g_girisuAnime->images2,0,q->sprites[1],4);
task->startTime=task->now;task->frames=0;++task->state;
case 1:
if(SlgIsOnScreen((short)(q->sprites[0]->x>>16),(short)(q->sprites[0]->y>>16))){
SlgMoveAnime(q->sprites[0]->handle,&q->sprites[0]->x);
SlgMoveAnime(q->sprites[1]->handle,&q->sprites[0]->x);
SlgPoint* scale=&q->scale;
SlgScaleAnime(q->sprites[0]->handle,scale);
SlgScaleAnime(q->sprites[1]->handle,scale);
q->sprites[0]->x=q->vel.x*task->frames;
q->sprites[0]->y=q->vel.y*task->frames+0x900000;
int value=task->frames*0x1111+65536;
q->scale.y=value;scale->x=value;
}else{SlgFreeAnimes(q->sprites,2);SlgEndTask(task);}
break;
}
}
