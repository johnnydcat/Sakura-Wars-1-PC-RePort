/* 16 functions from 0x004A6C70 to 0x004A8A60: one of the game's original objects (Gsakura's attacks, entry point
   GsakuraAttack; its .data from 0x547EB4: the attack table, animation and motion tables, then its strings). Sakura's
   Koubu: the normal (and critical) attack, its parts; the special: a picture opening in two halves over the dark
   screen while petals fall ("Gsakura::Hanabira%d"), three flashing pictures, the shock ("Gsakura::Shogeki") and the
   sparkles ("Gsakura::KiraKira%d"); then the shot ("Gsakura::Shot") runs from Sakura along her facing and back,
   hitting every target on its way, and the targets' hits ("Gsakura::Hit"). */
#include "common.h"
#include <windows.h>
#include "slgact.h"
#include "stdlib.h"

/* A petal's state (SlgTask::data of "Gsakura::Hanabira%d", 0x40 bytes, SlgStartAnimeDataTask's: its sprite first). It falls
   swaying (step 1), sways where it is (step 2), then blows away (steps 3, 4: a motion, StartMotion's). */
struct GsakuraPetalState {
    SlgAnime* sprite;  /* +0x00 */
    SlgPoint v;         /* +0x04 x the sway, y the fall (a frame) */
    SlgPoint accel;     /* +0x0C (falling: x the sway's size) */
    int scale[2];       /* +0x14 */
    short field_1C;     /* +0x1C */
    short phase;        /* +0x1E the sway's (0-511) */
    short rotation;     /* +0x20 */
    short field_22;     /* +0x22 swaying: its y (pixels); blowing away: frames to wait */
    SlgPoint start;     /* +0x24 */
    SlgPoint startV;    /* +0x2C */
    short startPhase;   /* +0x34 */
    short pad_36;
    int time;           /* +0x38 when the step started */
    int motion;         /* +0x3C the motion's handle */
};
LAYOUT_CHECK(GsakuraPetalState, sizeof(GsakuraPetalState) == 0x40 && OFFSET_IS(GsakuraPetalState, start, 0x24) &&
             OFFSET_IS(GsakuraPetalState, motion, 0x3C));

/* The shock's state (SlgTask::data of "Gsakura::Shogeki", 0x14 bytes). */
struct GsakuraShockState {
    SlgAnime* sprite;  /* +0x00 */
    int scale[2];       /* +0x04 */
    short field_0C;     /* +0x0C (2) */
    short field_0E;     /* +0x0E */
    int frames;         /* +0x10 how long it lasts */
};
LAYOUT_CHECK(GsakuraShockState, sizeof(GsakuraShockState) == 0x14 && OFFSET_IS(GsakuraShockState, frames, 0x10));

/* A sparkle's state (SlgTask::data of "Gsakura::KiraKira%d", 0x18 bytes): circling Sakura, rising. */
struct GsakuraSparkleState {
    SlgAnime* sprite;  /* +0x00 */
    SlgPoint offset;    /* +0x04 */
    int vy;             /* +0x0C a frame */
    short angle;        /* +0x10 */
    short spin;         /* +0x12 a frame */
    short startAngle;   /* +0x14 */
    short pad_16;
};
LAYOUT_CHECK(GsakuraSparkleState, sizeof(GsakuraSparkleState) == 0x18 && OFFSET_IS(GsakuraSparkleState, startAngle, 0x14));

/* A scale's curve (SlgStartPath starts it from a table of {x, y, frames} over the divisors, SlgMovePath steps it
   a frame: 0 when it is over). */
struct GsakuraScaleCurve {
    short* table;       /* +0x00 the entry it is at */
    int scale[2];       /* +0x04 */
    int delta[2];       /* +0x0C a frame */
    short div[2];       /* +0x14 */
    short value[2];     /* +0x18 */
    short frames;       /* +0x1C left in the entry */
    short index;        /* +0x1E */
};
LAYOUT_CHECK(GsakuraScaleCurve, sizeof(GsakuraScaleCurve) == 0x20 && OFFSET_IS(GsakuraScaleCurve, frames, 0x1C));

/* The shot's state (SlgTask::data of "Gsakura::Shot", 0x70 bytes): four sprites in a row, moving on the map
   (anime->target, its map place) and on the screen (pos). */
struct GsakuraShotState {
    SlgAnime* sprites[4]; /* +0x00 */
    GsakuraScaleCurve curve; /* +0x10 the first sprite's, at the end */
    SlgPoint pos;       /* +0x30 */
    SlgPoint v;         /* +0x38 a frame */
    SlgPoint spacing;   /* +0x40 from one sprite to the next, at full spread */
    int field_48[2];    /* +0x48 */
    int spread;         /* +0x50 the spacing's scale (16.16) */
    int spreadRate;     /* +0x54 a frame */
    short tile[2];      /* +0x58 the tile it was on (func_004739C0's) */
    short shown;        /* +0x5C the sprites shown */
    short turnFrame;    /* +0x5E the frame it turned back at */
    SlgPoint targetStart; /* +0x60 anime->target at the start */
    SlgPoint start;     /* +0x68 pos at the start (and at the turn) */
};
LAYOUT_CHECK(GsakuraShotState, sizeof(GsakuraShotState) == 0x70 && OFFSET_IS(GsakuraShotState, tile, 0x58) &&
             OFFSET_IS(GsakuraShotState, start, 0x68));

/* The object's data, in the order the game has it. */
void GsakuraNormalAttack(SlgActor* actor,SlgPoint* target);
void GsakuraSpecialAttack(SlgActor* actor,SlgPoint* target);
/* the attacks, by the attack's kind (normal, special, critical, 3) */
SlgAttackFn g_gsakuraAttacks[4] = {GsakuraNormalAttack, GsakuraSpecialAttack, GsakuraNormalAttack, GsakuraNormalAttack};
/* the normal attack's three parts (kind 3: two), the critical's five, the special's end's one */
char g_gsakuraPartsNormal[12] = {0, 1, 0, 0, 0, 1, 0, 1, 6, 7, 0, 0};
char g_gsakuraPartsCritical[20] = {2, 3, 0, 0, 2, 3, 0, 1, 4, 5, 1, 0, 6, 7, 0, 0, 8, 9, 0, 0};
char g_gsakuraSpecialEnd[4] = {7, 8, 0, 0};
char g_gsakuraShotAnimes[4] = {3, 4, 0, 0}; /* the shot's sprites' entry */
short g_gsakuraShotSqueeze[10] = {64, 64, 1, 1, 192, 5, 0, 0, 0, 0}; /* the shot's end: to 1/64 by 3 in 5 frames */
int g_gsakuraPicture = 0;           /* the picture (the actor's image 0), opening in two halves */
int g_gsakuraPictureMotion = 0;     /* its motion's handle */
int g_gsakuraSceneStart = 0;
int g_gsakuraPictureShown = 0;      /* its two halves drawn (SlgPutSprite's) */
int g_gsakuraPictureShown2 = 0;
int g_gsakuraStart = 0;
int g_gsakuraSparkles = 0;          /* the sparkles started */
SlgAttackAnime* g_gsakuraAnime = 0;
int g_gsakuraFlashStart = 0;
int g_gsakuraPetals = 0;            /* the petals started */
int g_gsakuraFlashShown = 0;        /* the flashing picture drawn */
int g_gsakuraSpecialStart = 0;
int g_gsakuraFlashes[3] = {0};      /* the flashing pictures (the actor's images 1-3) */
int D_00AFB010 = 0;
int D_00AFB014 = 0; /* (nothing refers to it by its address) */

static inline int Elapsed(int now,int start) { return now>=start ? now-start : now-start; }


extern char D_0053C950[];
int GetGameTime();
void RemoveSprBufVar(int*);
int SlgPutSprite(const char*,int,int,int,int,int,int,int);
void SetRedraw(int,int);
void GsakuraPetal(SlgTask*);
void GsakuraSparkle(SlgTask*);
void SlgStartAnimeDataTask(void(*)(SlgTask*),int,const char*);

void GsakuraDrawFlash(int);

int SlgPlayAnime(...),SlgMoveAnime(...),SlgScaleAnime(...),EndAnimeVar(...),SlgEndAnimeDataTask(...);
extern signed char g_slgDamageCount, g_slgDamageMembers[];
extern SlgActor* g_slgAttacker;    /* (unclear: the actor acting?) */


/* The attack: by its kind. */
void GsakuraAttack(SlgActor* actor,SlgPoint* target) {
g_gsakuraAttacks[actor->unit.attackKind](actor,target); return;
}

/* The normal (and critical) attack: the parts; it ends 30 frames after them. */
void GsakuraNormalAttack(SlgActor* actor,SlgPoint* target) {
 SlgAttackAnime* SlgNewAttackFx(SlgActor*); void GsakuraCriticalParts(SlgActor*,SlgPoint*); void GsakuraNormalParts(SlgActor*,SlgPoint*);
 void SlgFreeAnimes(SlgAnime**,int); void SlgFreeAttackFx(SlgAttackAnime*); void SlgSetActorState(SlgActor*,int); short SlgCountFxParts(SlgPoint*,SlgAttackAnime*);

 int now=GetGameTime();
 int elapsed=now>=g_gsakuraStart ? now-g_gsakuraStart : now-g_gsakuraStart;
 switch(actor->step) {
 case 0: g_gsakuraAnime=SlgNewAttackFx(actor); if(g_gsakuraAnime) ++actor->step; break;
 case 1: if(actor->unit.attackKind==ATTACK_CRITICAL) GsakuraCriticalParts(actor,target); else GsakuraNormalParts(actor,target); ++actor->step;
 case 2: if(SlgCountFxParts(target,g_gsakuraAnime)==0) { g_gsakuraAnime->wait=30; g_gsakuraStart=now; ++actor->step; } break;
 default: if(g_gsakuraAnime->wait<=elapsed*60/1000) { SlgFreeAnimes(g_gsakuraAnime->parts,g_gsakuraAnime->partCount); SlgFreeAttackFx(g_gsakuraAnime); SlgSetActorState(actor,7); } break;
 }
}

/* The critical attack's five parts (the first stopped at its start, the last three drawn). */
void GsakuraCriticalParts(SlgActor* actor,SlgPoint*){void SlgNewAnimes(SlgAnime**,SlgAnime*,int);int SlgStartFxParts(SlgAnime**,void*,short,unsigned char,SlgAttackAnime*,int);int SetAnimeLoop(...);void SlgPlayAnimeOnce(int*);
SlgNewAnimes(g_gsakuraAnime->parts,actor->anime,5);g_gsakuraAnime->partCount=5;SlgStartFxParts(g_gsakuraAnime->parts,g_gsakuraPartsCritical,5,actor->facing,g_gsakuraAnime,4);SetAnimeLoop(g_gsakuraAnime->parts[1]->handle,0);
g_gsakuraAnime->parts[4]->flags=1;g_gsakuraAnime->parts[3]->flags=1;g_gsakuraAnime->parts[2]->flags=1;
SlgPlayAnimeOnce(&g_gsakuraAnime->parts[2]->handle);SlgPlayAnimeOnce(&g_gsakuraAnime->parts[3]->handle);SlgPlayAnimeOnce(&g_gsakuraAnime->parts[4]->handle);}

/* The normal attack's three parts (kind 3: two). */
void GsakuraNormalParts(SlgActor* actor,SlgPoint*){void SlgNewAnimes(SlgAnime**,SlgAnime*,int);int SlgStartFxParts(SlgAnime**,void*,short,unsigned char,SlgAttackAnime*,int);int SetAnimeLoop(...);void SlgPlayAnimeOnce(int*);
short n;if(actor->unit.attackKind!=3){n=3;g_gsakuraAnime->partCount=n;}else{n=2;g_gsakuraAnime->partCount=n;}
SlgNewAnimes(g_gsakuraAnime->parts,actor->anime,n);SlgStartFxParts(g_gsakuraAnime->parts,g_gsakuraPartsNormal,n,actor->facing,g_gsakuraAnime,4);SetAnimeLoop(g_gsakuraAnime->parts[1]->handle,0);
if(n!=2){g_gsakuraAnime->parts[2]->flags=1;SlgPlayAnimeOnce(&g_gsakuraAnime->parts[2]->handle);}}

/* The special: the map scrolled to Sakura, her part and the scene (GsakuraSpecialScene: anime->field_8C its step),
   petals every 10 frames (anime->start, field_96 their time and interval; field_9E the side they come from); then
   the shock, sparkles (anime->field_8D: 0, 1 the shock, 2, 3 the shot: the petals and sparkles end), the shot and
   the hits (anime->field_96 then counts them), the end's part on the target. */
void GsakuraSpecialAttack(SlgActor* actor,SlgPoint* target)
{
int SlgSaveAndShowPlane(...),SlgPickAttackVoice(...),SlgPlayAttackVoice(...),SlgScrollToCell(int*),SlgScrollStep(...),PauseAnime(...),IsAnimeFinished(int),SlgStartDataTask(...),SlgStartTask(...),SlgIsTaskAlive(...),func_0046BBA0(...);
SlgAttackAnime* SlgNewAttackFx(SlgActor*);void SlgNewAnimes(SlgAnime**,SlgAnime*,int);void GsakuraLoadPictures(SlgActor*);int GsakuraSpecialScene(SlgActor*);void GsakuraStartPetal();void GsakuraStartSparkle();
void SlgFreeAnimes(SlgAnime**,int);void SlgFreeAttackFx(SlgAttackAnime*);void SlgSetActorState(SlgActor*,int);
unsigned char SlgRand27(...);void SlgHideDamageMembers(short),SlgShowDamageMembers(short);
int SlgStartFxParts(SlgAnime**,void*,short,unsigned char,SlgAttackAnime*,int);
void GsakuraShock(SlgTask*),GsakuraShot(SlgTask*),GsakuraHit(SlgTask*),GeneralManeger();
  int now;
  int frames;
  int i;
  SlgAnime* end;
  char name[256];

  now = GetGameTime();
  frames = (now>=g_gsakuraSpecialStart?now-g_gsakuraSpecialStart:now-g_gsakuraSpecialStart)*60/1000;
  switch(actor->step) {
  case 0:
    g_gsakuraAnime = SlgNewAttackFx(actor);
    if (g_gsakuraAnime != 0) {
      SlgSaveAndShowPlane(4,2);
      GsakuraLoadPictures(actor);
      SlgPickAttackVoice(actor);
      SlgPlayAttackVoice();
      ++actor->step;
      return;
    }
    break;
  case 1:
    SlgHideDamageMembers((short)g_slgDamageCount);
    SlgScrollToCell(&actor->x);
    i = 16;
    do {
      SlgScrollStep(&g_slgState);
    } while (--i);
    SlgNewAnimes(g_gsakuraAnime->parts,actor->anime,2);
    g_gsakuraAnime->partCount = 2;
    g_gsakuraAnime->parts[0]->y = 0;
    g_gsakuraAnime->parts[0]->x = 0;
    g_gsakuraAnime->parts[0]->flags = 2;
    *(SlgPoint*)&g_gsakuraAnime->parts[1]->x = *(SlgPoint*)&g_gsakuraAnime->parts[0]->x;
    g_gsakuraAnime->parts[1]->flags = 1;
    SlgPlayAnime(g_gsakuraAnime->images,0,g_gsakuraAnime->parts[0],4);
    g_gsakuraAnime->field_9E = (SlgRand27() & 1) ? 1 : -1;
    g_gsakuraAnime->field_96 = 1;
    g_gsakuraAnime->start = now;
    SlgStartAnimeDataTask(&GsakuraPetal,0x40,"Gsakura::Hanabira0");
    g_gsakuraSparkles = 0;
    g_gsakuraPetals = 1;
    GsakuraSpecialScene(actor);
    ++actor->step;
    return;
  case 2:
    GsakuraStartPetal();
    if (GsakuraSpecialScene(actor)) {
      PauseAnime(g_gsakuraAnime->parts[0]->handle,0);
      SlgPlayAnime(g_gsakuraAnime->images2,0,g_gsakuraAnime->parts[1],4);
      g_gsakuraAnime->wait=30;g_gsakuraSpecialStart=now;++actor->step;return;
    }
    break;
  case 3:
    GsakuraStartPetal();
    if (g_gsakuraAnime->wait <= frames) {
      g_gsakuraAnime->field_8D = 1;
      SlgStartAnimeDataTask(&GsakuraShock,0x14,"Gsakura::Shogeki");
      g_gsakuraAnime->wait = 30;
      g_gsakuraSpecialStart = now;
      ++actor->step;
      return;
    }
    break;
  case 4:
    if (frames / 2 > g_gsakuraSparkles) {
      wsprintfA(name,"Gsakura::KiraKira%d",g_gsakuraSparkles);
      SlgStartAnimeDataTask(&GsakuraSparkle,0x18,name);
      g_gsakuraSparkles = frames / 2;
    }
    if (g_gsakuraAnime->wait <= frames) {
      g_gsakuraAnime->field_8D = 2;
      ++actor->step;
      return;
    }
    break;
  case 5:
    GsakuraStartPetal();
    GsakuraStartSparkle();
    if (IsAnimeFinished(g_gsakuraAnime->parts[0]->handle)) {
      ++g_gsakuraAnime->field_8C;
      ++actor->step;
      return;
    }
    break;
  case 6:
    if(GsakuraSpecialScene(actor)){
    EndAnimeVar(&g_gsakuraAnime->parts[0]->handle);
    EndAnimeVar(&g_gsakuraAnime->parts[1]->handle);
    g_gsakuraAnime->target.x = actor->x;
    g_gsakuraAnime->target.y = actor->y;
    SlgShowDamageMembers((short)g_slgDamageCount);
    g_gsakuraAnime->field_8D = 3;
    if (SlgStartDataTask(&GsakuraShot,0x70,"Gsakura::Shot")) {
      g_gsakuraAnime->field_96 = 2;
      ++actor->step;
      return;
    }
    g_gsakuraAnime->field_96 = 0;
    ++actor->step;
    return;
    }GsakuraStartPetal();GsakuraStartSparkle();return;
  case 7:
    SlgMoveAnime(g_gsakuraAnime->parts[0]->handle,target);
    if ((g_gsakuraAnime->field_96 < 2) && (end = g_gsakuraAnime->parts[0], end->handle == 0)) {
      end->x = target->x;
      end->y = target->y;
      SlgStartFxParts(g_gsakuraAnime->parts,g_gsakuraSpecialEnd,1,actor->facing,g_gsakuraAnime,4);
    }
    if (g_gsakuraAnime->field_96 == 0) {
      if (SlgIsTaskAlive(SlgStartTask(&GeneralManeger,&GsakuraHit,"Gsakura::Hit"))) {
        g_gsakuraAnime->field_96 = 1;
        ++actor->step;
        return;
      }
      g_gsakuraAnime->field_96 = 0;
      ++actor->step;
      return;
    }
    break;
  case 8:
    SlgMoveAnime(g_gsakuraAnime->parts[0]->handle,target);
    if (g_gsakuraAnime->field_96 == 0) {
      g_gsakuraAnime->wait = 30;
      g_gsakuraSpecialStart = now;
      ++actor->step;
      return;
    }
    break;
  default:
    SlgMoveAnime(g_gsakuraAnime->parts[0]->handle,target);
    if (g_gsakuraAnime->wait <= frames) {
      SlgFreeAnimes(g_gsakuraAnime->parts,(int)g_gsakuraAnime->partCount);
      SlgFreeAttackFx(g_gsakuraAnime);
      func_0046BBA0();
      SlgSetActorState(actor,7);
    }
  }
  return;
}


/* Loads the special's pictures as sprites (the actor's image 0, the flashes 1-3 at half size), and starts the
   picture in the middle (anime->field_20[2], [3]: its place; [4], [5]: its motion, 16 pixels a frame). */
void GsakuraLoadPictures(SlgActor* actor) {
 int SlgLoadAttackBgRect(...); int GetSurface(...); int NewSpriteFromSurface(...); int SetSpriteAlpha(...);
 RECT r;
 g_gsakuraPicture=0;
 if(SlgLoadAttackBgRect(actor,0,12,&r)) g_gsakuraPicture=NewSpriteFromSurface(0,0,GetSurface(12),&r,0);
 g_gsakuraPictureShown=0; g_gsakuraPictureShown2=0;
 int i=0; int* p=g_gsakuraFlashes;
 do { i++; *p=0;
  if(SlgLoadAttackBgRect(actor,i,12,&r)) { int sprite=NewSpriteFromSurface(0x100,0x60,GetSurface(12),&r,0); *p=sprite; SetSpriteAlpha(sprite,0x10080); }
  p++;
 } while((int)p<(int)&D_00AFB010);  /* (up to the next global, a signed comparison: as the game's) */
 g_gsakuraAnime->field_20[7]=0;
 g_gsakuraAnime->field_20[6]=0;
 g_gsakuraAnime->field_20[2]=0x1400000;
 g_gsakuraAnime->field_20[3]=0;
 g_gsakuraAnime->field_20[4]=0x100000;
 g_gsakuraAnime->field_20[5]=0;
}

/* Starts a petal ("Gsakura::Hanabira%d") when its interval (anime->field_96, then 10 frames) is over. */
void GsakuraStartPetal(void)
{
    char buf[256];
    int now = GetGameTime();
    SlgAttackAnime* a = g_gsakuraAnime;
    if (a->field_96 <= Elapsed(now, a->start) * 60 / 1000) {
        a->field_96 = 10;
        g_gsakuraAnime->start = now;
        wsprintfA(buf, "Gsakura::Hanabira%d", g_gsakuraPetals);
        g_gsakuraPetals++;
        SlgStartAnimeDataTask(GsakuraPetal, 0x40, buf);
    }
}

/* Starts a sparkle ("Gsakura::KiraKira%d") from a frame before the next petal on. */
void GsakuraStartSparkle(void)
{
    char buf[256];
    int now = GetGameTime();
    SlgAttackAnime* a = g_gsakuraAnime;
    int start = a->start;
    int el = now >= start ? now - start : now - start;
    if (a->field_96 - 1 <= el * 60 / 1000) {
        wsprintfA(buf, "Gsakura::KiraKira%d", g_gsakuraSparkles);
        SlgStartAnimeDataTask(GsakuraSparkle, 0x18, buf);
        g_gsakuraSparkles++;
    }
}
/* The special's scene, a step a call (anime->field_8C): the screen darkens, the picture opens (its halves move
   apart until 640 pixels), the flashes for 60 frames, then fade out (28 frames); (step 6: the special moves it on)
   the screen comes back. Returns 1 when a step is done, from step 6 on. */
int GsakuraSpecialScene(SlgActor* actor){
extern unsigned short g_slgFlags;
int SlgFadeFromBlack(...),SlgIsFadeDone(...),StartMotion(...),EndHandleVar(...),FreeSpriteVar(...),SetSpriteAlpha(...),SlgFadeToWhite(...),SlgRestorePlanes(...),func_0046BBA0(...),SlgFadeFromWhite(...);
void GsakuraDrawPicture();
int* p;int elapsed;int now=GetGameTime();elapsed=Elapsed(now,g_gsakuraSceneStart)*60/1000;
switch(g_gsakuraAnime->field_8C){
case 0:g_slgFlags&=0xfff9;SlgFadeFromBlack(60);GsakuraDrawPicture();g_gsakuraAnime->wait=60;g_gsakuraSceneStart=now;g_gsakuraAnime->pattern=62;g_gsakuraAnime->field_9C=0;g_gsakuraAnime->field_8C++;break;
case 1:if(SlgIsFadeDone()){g_gsakuraPictureMotion=StartMotion(&g_gsakuraAnime->field_20[2],&g_gsakuraAnime->field_20[4],0,0);g_gsakuraAnime->field_8C++;}break;
case 2:GsakuraDrawPicture();if(g_gsakuraAnime->field_20[2]>=0x2800000){EndHandleVar(&g_gsakuraPictureMotion);RemoveSprBufVar(&g_gsakuraPictureShown);RemoveSprBufVar(&g_gsakuraPictureShown2);FreeSpriteVar(&g_gsakuraPicture);g_gsakuraAnime->wait=60;g_gsakuraSceneStart=now;g_gsakuraFlashStart=now;g_gsakuraAnime->field_8C++;}break;
case 3:g_gsakuraAnime->field_8C++;
case 4:GsakuraDrawFlash(g_gsakuraFlashStart);if(g_gsakuraAnime->wait<=elapsed){g_gsakuraSceneStart=now;g_gsakuraAnime->field_8C++;}break;
case 5:GsakuraDrawFlash(g_gsakuraFlashStart);if(elapsed<28){elapsed=(28-elapsed)*128/28+65536;for(p=g_gsakuraFlashes;(int)p<(int)&D_00AFB010;++p)SetSpriteAlpha(*p,elapsed);}else{RemoveSprBufVar(&g_gsakuraFlashShown);for(p=g_gsakuraFlashes;(int)p<(int)&D_00AFB010;++p)FreeSpriteVar(p);g_gsakuraAnime->field_8C++;}break;
case 7:SlgFadeToWhite(30);g_gsakuraAnime->wait=30;g_gsakuraSceneStart=now;g_gsakuraAnime->field_8C++;break;
case 8:if(SlgIsFadeDone()){SlgRestorePlanes();g_slgFlags|=6;func_0046BBA0();SlgFadeFromWhite(0);g_gsakuraAnime->field_8C++;return 1;}break;
default:return 1;
}
return 0;
}

/* Draws the picture's two halves: at its place, and mirrored at the other side of the middle. */
void GsakuraDrawPicture(void){
RemoveSprBufVar(&g_gsakuraPictureShown);RemoveSprBufVar(&g_gsakuraPictureShown2);
int x=(short)(g_gsakuraAnime->field_20[2]>>16),y=(short)(g_gsakuraAnime->field_20[3]>>16);
g_gsakuraPictureShown=SlgPutSprite(D_0053C950,g_gsakuraPicture,x,y,4,1,-1536,0x10);
int x2=(short)((0x1400000-g_gsakuraAnime->field_20[2])>>16);
g_gsakuraPictureShown2=SlgPutSprite(D_0053C950,g_gsakuraPicture,x2,y,4,1,-1536,0);
SetRedraw(4,1);
}

/* Draws the flash: the three pictures in turn, a frame each. */
void GsakuraDrawFlash(int start)
{
  int GetGameTime(...);
  int RemoveSprBufVar(...);
  int SlgPutSprite(...);
  int now = GetGameTime();
  int elapsed = now >= start ? now - start : now - start;
  RemoveSprBufVar(&g_gsakuraFlashShown);
  g_gsakuraFlashShown = SlgPutSprite(D_0053C950,g_gsakuraFlashes[(elapsed * 60 / 1000) % 3],0,0,4,1,-1536,0);
}

/* A petal: from the top it falls swaying, turned along its motion, until the shock (anime->field_8D 1); then it
   sways where it is until 2, and blows away (its own motion) while its animation lasts. Started at 2 it comes from
   the bottom and blows away after a few frames. It ends off the screen (SlgIsOnScreen), or at 3. */
void GsakuraPetal(SlgTask* task)
{
    int SlgRand27(...); int StartMotion(...); int SetMotionVelLimits(...); int SlgCos(...);
    int SlgAtan2(...); int SlgSin(...); int IsAnimeEnded(...); int EndAnimeVar(...);
    int SlgPlayAnime(...); int SlgMoveAnime(...); int SlgScaleAnime(...); int SlgRotateAnime(...);
    int SlgIsOnScreen(...); int IsAnimeFinished(...); int EndHandleVar(...); int SlgEndAnimeDataTask(...);
    GsakuraPetalState *q = (GsakuraPetalState*)task->data[0];
    int a[2], b[2];
    SlgAnime* s;
    int now, frames, i;
    b[0] = 0; b[1] = 0xffe00000;
    a[0] = 0; a[1] = 0x200000;
    s = q->sprite;
    if (g_gsakuraAnime->field_8D == 3) {
        EndHandleVar(&q->motion);
        SlgEndAnimeDataTask(task);
        return;
    }
    now = GetGameTime();
    frames = Elapsed(now, q->time) * 60 / 1000;
    switch (task->state) {
    case 0: {
        int *pos = &s->x;
        int *v;
        s->depth = -1099;
        g_gsakuraAnime->field_9E = -g_gsakuraAnime->field_9E;
        *pos = (SlgRand27() & 0xff) * g_gsakuraAnime->field_9E << 16;
        q->field_1C = 0;
        q->phase = SlgRand27();
        v = &q->v.x;
        q->startPhase = q->phase;
        q->rotation = 0;
        *v = 0;
        q->scale[0] = q->scale[1] = (SlgRand27() & 0xffff) + 0x8000;
        q->motion = 0;
        if (g_gsakuraAnime->field_8D != 2) {
            s->y = -256 << 16;
            q->accel.x = (SlgRand27() & 7) + 1;
            q->field_22 = *pos >> 16;
            q->v.y = (SlgRand27() & 0x3ffff) + 0x30000;
            ++task->state;
        } else {
            s->y = 256 << 16;
            *v = q->v.y = q->accel.x = 0;
            q->phase = 0;
            q->accel.y = -0x4000;
            q->field_22 = SlgRand27() & 0x1f;
            q->time = now;
            task->state = 3;
            q->motion = StartMotion(pos, v, &q->accel.x, 0);
            SetMotionVelLimits(q->motion, b, a);
        }
        *(__int64*)&q->startV = *(volatile __int64*)v;     /* (read as one 64-bit value: as the game's) */
        q->start.x = *pos;
        q->start.y = pos[1];
        q->time = now;
        SlgPlayAnime(g_gsakuraAnime->images2, 1, s, 4);
        break;
    }
    case 1:
        s->x = q->start.x;
        s->y = q->v.y * frames + q->start.y;
        q->v.x = q->startV.x;
        q->v.y = q->startV.y;
        q->phase = q->startPhase;
        for (i = frames; i > 0; i--) {
            q->phase += 16;
            q->v.x = (SlgCos((unsigned short)q->phase & 0x1ff) << 4) * q->accel.x;
        }
        s->x += q->v.x;
        if (g_gsakuraAnime->field_8D == 1) {
            q->rotation = 0;
            q->phase = 0;
            q->field_22 = s->y >> 16;
            q->startPhase = 0;
            q->time = now;
            goto next;
        }
        q->rotation = SlgAtan2((short)((q->v.y + 0x10000) >> 16), (short)((q->v.x + 0x10000) >> 16));
        break;
    case 2:
        s->y = q->field_22 << 16;
        q->phase = q->startPhase;
        for (i = frames; i > 0; i--) {
            q->phase = (q->phase + 16) & 0x1ff;
            q->v.y = (SlgSin(q->phase) << 4) * ((short)(q->scale[0] >> 16) + 1);
        }
        s->y += q->v.y;
        if (g_gsakuraAnime->field_8D == 2) {
            EndAnimeVar(&s->handle);
            q->accel.y = -0x4000;
            q->accel.x = 0;
            q->v.x = 0;
            s->flags = 1;
            SlgPlayAnime(g_gsakuraAnime->images2, 2, s, 4);
            q->motion = StartMotion(&s->x, &q->v.x, &q->accel.x, 0);
            SetMotionVelLimits(q->motion, b, a);
            task->state = 4;
        }
        break;
    case 3:
        if (q->field_22 > frames) break;
        if (IsAnimeEnded(s->handle) == 0) break;
        EndAnimeVar(&s->handle);
        s->flags = 1;
        SlgPlayAnime(g_gsakuraAnime->images2, 2, s, 4);
    next:
        ++task->state;
    }
    if (task->state < 4) {
        SlgMoveAnime(s->handle, &s->x);
        SlgScaleAnime(s->handle, q->scale);
        SlgRotateAnime(s->handle, q->rotation);
        if (SlgIsOnScreen((short)(s->x >> 16), (short)(s->y >> 16)) == 0) {
            SlgEndAnimeDataTask(task);
            return;
        }
    } else {
        SlgMoveAnime(s->handle, &s->x);
        SlgScaleAnime(s->handle, q->scale);
        SlgRotateAnime(s->handle, q->rotation);
        if (IsAnimeFinished(s->handle) != 0) {
            EndHandleVar(&q->motion);
            SlgEndAnimeDataTask(task);
        }
    }
}
/* The shock: over Sakura's part, growing taller for 30 frames. */
void GsakuraShock(SlgTask* task) {
 int now=GetGameTime();
 GsakuraShockState* q=(GsakuraShockState*)task->data[0];
 int elapsed=now>=task->startTime?now-task->startTime:now-task->startTime;
 SlgAnime* r=q->sprite;
 if(task->state!=0) {
 int* handle=&r->handle;
 SlgMoveAnime(*handle,&r->x);
 int* scale=q->scale;
 SlgScaleAnime(*handle,scale);
 if(q->frames<=(q->frames ? elapsed : elapsed)*60/1000) {EndAnimeVar(handle);SlgEndAnimeDataTask(task);return;}  /* (a test with one outcome: steering) */
 q->scale[1]+=0x888; *scale=q->scale[1];
 return;
 }
 r->depth=g_gsakuraAnime->parts[0]->depth+1; r->y=0; r->x=0;
 q->scale[1]=0x10000; q->scale[0]=0x10000; q->frames=30; q->field_0C=2; q->field_0E=0;
 task->startTime=now;
 SlgPlayAnime(g_gsakuraAnime->images2,10,r,4); ++task->state;
}

/* A sparkle: on an ellipse around Sakura (80 pixels across, half as tall), circling and rising, until it is off
   the screen (SlgIsOnScreen) or the shot starts. */
void GsakuraSparkle(SlgTask* task)
{
  int GetGameTime(void); int SlgEndAnimeDataTask(SlgTask*); int SlgRand27(void); int SlgVectorFromAngle(int*,int,short);
  int SlgPlayAnime(int,int,SlgAnime*,int); int SlgMoveAnime(int,int*); int SlgIsOnScreen(int,int);
  int now, t, y;
  short r;
  GsakuraSparkleState* s;
  SlgAnime* o;
  now = GetGameTime();
  t = (now >= task->startTime ? now - task->startTime : now - task->startTime) * 60 / 1000;
  if (g_gsakuraAnime->field_8D == 3) { SlgEndAnimeDataTask(task); return; }
  s = (GsakuraSparkleState*)task->data[0];
  o = s->sprite;
  if (task->state != 0) {
    s->offset.y = s->vy * t;
    s->angle = s->spin * (short)t + s->startAngle;
    SlgVectorFromAngle(&o->x, 0x500000, s->angle);
    y = o->y / 2;
    o->y = y;
    o->depth = g_gsakuraAnime->parts[0]->depth - (short)(y >> 16) / 8;
    o->x += s->offset.x;
    y += s->offset.y;
    o->y = y;
    if (!SlgIsOnScreen((short)(s->offset.x >> 16), (short)(s->offset.y >> 16))) { SlgEndAnimeDataTask(task); return; }
  } else {
    s->angle = SlgRand27() & 0x1ff;
    SlgVectorFromAngle(&o->x, 0x500000, s->angle);
    o->y /= 2;
    s->vy = -0x40000;
    r = SlgRand27() & 3;
    s->vy += -r << 16;
    s->spin = r + 16;
    if (SlgRand27() & 1) s->spin = -s->spin;
    s->offset.y = 0;
    s->offset.x = 0;
    o->depth = g_gsakuraAnime->parts[0]->depth - (short)(o->y >> 16) / 8;
    SlgPlayAnime(g_gsakuraAnime->images2, 9, o, 4);
    s->startAngle = s->angle;
    task->startTime = now;
    task->state++;
  }
  SlgMoveAnime(o->handle, &o->x);
}

/* The shot: its four sprites come out one a frame and run along g_slgAttacker's facing, spreading, a hit on every
   target whose tile they pass (SlgStartAutoPtnChg 5, its flags |= 4), until they leave the screen; they turn round,
   wait 30 frames, come back to where they turned... back to the start, then the first squeezes away. */
void GsakuraShot(SlgTask* task){
 int GetGameTime(void),SlgNewAnimes(...),SetAnimeAlpha(...),SlgStartFxPart(SlgAnime*,int,char,SlgAttackAnime*,int),PauseAnime(...),SlgRaiseByCellHeight(SlgPoint*,int*),SlgMapToScreen(SlgPoint*,SlgPoint*),SlgFxMul(...),EndAnimeVar(...),func_004739C0(...),SlgFindDamageMember(...),SlgStartAutoPtnChg(...),SlgStartPath(...),SlgMovePath(...),SlgFreeAnimes(...),SlgEndTask(...),SlgScaleAnime(...),SlgMoveAnime(...),SlgIsOnScreen(...);
 GsakuraShotState* s; SlgAnime** q;
 int now,t,i,j;
 SlgPoint pos;
 SlgPoint d;
 now=GetGameTime();
 t=(now>=task->startTime?now-task->startTime:now-task->startTime)*60/1000;
 s=(GsakuraShotState*)task->data[0];
 switch(task->state){
 case 0:
  SlgNewAnimes(s->sprites,g_slgAttacker->anime,4);
  SetAnimeAlpha(g_gsakuraAnime->images2,(unsigned char)g_gsakuraShotAnimes[0],0x10100);
  SetAnimeAlpha(g_gsakuraAnime->images2,(unsigned char)g_gsakuraShotAnimes[1],0x10100);
  for(i=0;i<4;i++){
   SlgStartFxPart(s->sprites[i],(int)g_gsakuraShotAnimes,g_slgAttacker->facing,g_gsakuraAnime,4);
   PauseAnime(s->sprites[i]->handle,1);
   s->sprites[i]->depth=i-1099;
  }
  switch(g_slgAttacker->facing){
  case FACING_DOWN_RIGHT:
   s->v.x=0x180000;s->v.y=0xc0000;s->spacing.x=-0x300000;s->spacing.y=-0x180000;break;
  case FACING_DOWN_LEFT:
   s->v.x=-0x180000;s->v.y=0xc0000;s->spacing.x=0x300000;s->spacing.y=-0x180000;break;
  case FACING_UP_RIGHT:
   s->v.x=0x180000;s->v.y=-0xc0000;s->spacing.x=-0x300000;s->spacing.y=0x180000;break;
  case FACING_UP_LEFT:
   s->v.x=-0x180000;s->v.y=-0xc0000;s->spacing.x=0x300000;s->spacing.y=0x180000;break;
  }
  SlgRaiseByCellHeight(&s->pos,&g_gsakuraAnime->target.x);
  s->turnFrame=0;
  s->shown=0;
  s->spread=0;
  s->spreadRate=0x1999;
  s->tile[1]=-1;
  s->tile[0]=-1;
  s->targetStart=g_gsakuraAnime->target;
  s->start=s->pos;
  task->startTime=now;
  task->state++;
 case 1:
  PauseAnime(s->sprites[s->shown]->handle,0);
  ++s->shown;
  if(s->shown==4)task->state++;
 out: {
  g_gsakuraAnime->target.x=t*s->v.x+s->targetStart.x;
  g_gsakuraAnime->target.y=s->v.y*t+s->targetStart.y;
  s->pos.x=t*s->v.x+s->start.x;
  s->pos.y=s->v.y*t+s->start.y;
  SlgMapToScreen(&pos,&s->pos);
  d.x=SlgFxMul(s->spacing.x,s->spread);
  d.y=SlgFxMul(s->spacing.y,s->spread);
  for(i=0;i<s->shown;i++){
    SlgMoveAnime(s->sprites[i]->handle,&pos);
    pos.x+=d.x;pos.y+=d.y;
  }
  }
  s->spread=s->spreadRate*t;
  if(s->spreadRate*t>0x10000)s->spread=0x10000;
  if(SlgIsOnScreen((short)(pos.x>>16),(short)(pos.y>>16))==0&&task->state==2){
   s->turnFrame=t;
   i=4;q=s->sprites;
   do{
    EndAnimeVar(&(*q)->handle);
    SlgStartFxPart(*q,(int)g_gsakuraShotAnimes,(g_slgAttacker->facing-2)&3,g_gsakuraAnime,4);
    SlgMoveAnime((*q)->handle,&pos);
    PauseAnime((*q)->handle,1);
    q++;i--;
   }while(i!=0);
   s->shown=0;
   s->v.x=-s->v.x;s->v.y=-s->v.y;s->spacing.x=-s->spacing.x;s->spacing.y=-s->spacing.y;
   task->field_10s=30;     /* (the wait) */
   task->startTime=now;
   task->state++;
  }
  {
   int target=(short)func_004739C0(s->tile,&g_gsakuraAnime->target);
   if(target>=0){
    target=(short)SlgFindDamageMember(target);
    if(target>=0){
     int index=g_slgDamageMembers[target];
     SlgStartAutoPtnChg(5,&g_slgState.actors[index].x,-1099,0,g_gsakuraAnime->images2,4);
     g_slgState.actors[index].flags|=4;
     return;
    }
   }
  }
  break;
 case 2:
  goto out;
 case 3:
  if(task->field_10s<=t){
   s->start.x=s->pos.x;s->start.y=s->pos.y;
   task->startTime=now;
   task->state++;
   return;
  }
  break;
 case 4:
  PauseAnime(s->sprites[s->shown]->handle,0);
  ++s->shown;
  if(s->shown==4)task->state++;
 case 5: {
  s->pos.x=s->v.x*t+s->start.x;
  s->pos.y=s->v.y*t+s->start.y;
  SlgMapToScreen(&pos,&s->pos);
  d.x=SlgFxMul(s->spacing.x,s->spread);
  d.y=SlgFxMul(s->spacing.y,s->spread);
  for(i=0;i<s->shown;i++){
    SlgMoveAnime(s->sprites[i]->handle,&pos);
    pos.x+=d.x;pos.y+=d.y;
  }
  }
  if(s->turnFrame<=t&&task->state==5){
   SlgStartPath(&s->curve,g_gsakuraShotSqueeze,0x40,0x40);
   s->spreadRate=0x1999;
   s->shown=4;
   for(i=0;i<4;i++)s->sprites[i]->depth=g_gsakuraAnime->parts[0]->depth+i+1;
   --g_gsakuraAnime->field_96;
   task->startTime=now;
   task->state++;
   return;
  }
  break;
 default: {
  int spread=0x10000-s->spreadRate*t;
  s->spread=spread;
  if(spread<0){
   s->spread=0;
   s->shown=1;
   q=s->sprites+1;i=3;
   do{EndAnimeVar(&(*q)->handle);q++;}while(--i);
  }
  SlgMapToScreen(&pos,&s->pos);
  SlgMoveAnime(s->sprites[0]->handle,&pos);
  SlgScaleAnime(s->sprites[0]->handle,s->curve.scale);
  d.x=SlgFxMul(s->spacing.x,s->spread);
  d.y=SlgFxMul(s->spacing.y,s->spread);
  i=1;q=s->sprites;
  if(s->shown>1){
   do{
    SlgMoveAnime(q[1]->handle,&pos);
    pos.x+=d.x;pos.y+=d.y;
    i++;q++;
   }while(i<s->shown);
  }
  SlgStartPath(&s->curve,g_gsakuraShotSqueeze,0x40,0x40);
  for(j=0;j<t;j++){
   if(SlgMovePath(&s->curve)==0){
    EndAnimeVar(&s->sprites[0]->handle);
    --g_gsakuraAnime->field_96;
    SlgFreeAnimes(s->sprites,4);
    SlgEndTask(task);
    return;
   }
  }
 }
 }
}

/* The hits: the map scrolls to the last target (SlgScrollToward); while it scrolls, a hit (SlgStartAutoPtnChg 6) on each
   target as it comes on the screen; 60 frames after, the map scrolls back to g_slgAttacker, then it ends. */
void GsakuraHit(SlgTask* task) {
int SlgScrollStep(...); void SlgEndTask(SlgTask*); int SlgScrollToward(...); int SlgScrollToCell(int*); int SlgMapPointToScreen(SlgPoint*,int*); int SlgIsOnScreen(...); int SlgStartAutoPtnChg(...);
SlgPoint xy;
int now=GetGameTime();
int elapsed=now>=task->startTime?now-task->startTime:now-task->startTime;
int ticks=elapsed*60/1000;
if (ticks < 0) ticks=ticks;     /* (does nothing: steering) */
switch(task->state) {
case 0:
if(g_slgDamageCount==0) {
--g_gsakuraAnime->field_96;SlgEndTask(task);
break;
}
task->field_10s=0; ++task->state;    /* (the next target to hit) */
SlgScrollToward(&g_slgState.actors[g_slgDamageMembers[g_slgDamageCount-1]].x,0xc0000);
return;
case 1:
if(SlgScrollStep(&g_slgState)) {task->field_12=60; task->startTime=now; ++task->state;}
{for(int i=task->field_10s;i<g_slgDamageCount;i++) {
SlgMapPointToScreen(&xy,&g_slgState.actors[g_slgDamageMembers[i]].x);
if(SlgIsOnScreen((short)(xy.x>>16),(short)(xy.y>>16))) {
SlgStartAutoPtnChg(6,&g_slgState.actors[g_slgDamageMembers[i]].x,-1099,0,g_gsakuraAnime->images2,4);
task->field_10s=i+1;
}}}
return;
case 2:
if(task->field_12<=ticks) {SlgScrollToCell(&g_slgAttacker->x);++task->state;}
return;
default:
if(!SlgScrollStep(&g_slgState)) return;
--g_gsakuraAnime->field_96;SlgEndTask(task);
break;
}
}
