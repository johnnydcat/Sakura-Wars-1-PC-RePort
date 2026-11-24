/* 24 functions from 0x004A8A60 to 0x004AAE10: one of the game's original objects (Kanna's attacks, entry points
   Attack7 and KannaAttack; its .data from 0x547F70: the attack tables, animation and motion tables, then its
   strings; its first entry point's functions use no strings, so they may be an object of their own that the data
   can't tell apart). Attack7 (g_attacks[7], whose unit is unclear): the normal (and critical) attack, its parts; the
   special: a white flash and a picture, sparks, a tall picture scrolling up. Kanna's (g_attacks[6], KannaAttack):
   the normal (and critical) attack; the special: dots flying in to the middle ("Kanna::Dot"), lines falling
   ("Kanna::line%d"), a shaking picture, the bombs ("Kanna::Bomb1/2", "Kanna::SmallBomb1/2"). */
#include "common.h"
#include <windows.h>
#include "slgact.h"



extern signed char g_slgDamageMembers[];





extern SlgActor* g_slgAttacker;    /* (unclear: the actor acting?) */
int GetGameTime(...);
int SlgSaveAndShowPlane(...);
int SlgPickAttackVoice(...);
int SlgPlayAttackVoice(...);
int SlgRaiseByCellHeight(...);
int SlgScrollJump(...);
int SlgScrollStep(...);
int SlgPlayAnime(...);
int PauseAnime(...);
int IsAnimeFinished(...);
int SlgRand27(...);
void Attack7StartSpark(SlgActor*);
int EndAnimeVar(...);
int SlgPlayAnimeOnce(...);
int RemoveSprBufVar(...);
int FreeSpriteVar(...);
int EndHandleVar(...);
int SlgScrollToCell(...);
int SlgFreeAnimes(...);
int SlgFreeAttackFx(...);
int SlgSetActorState(...);
int SlgRestorePlanes(...);

void Attack7LoadPictures(SlgActor*);
int Attack7SpecialScene(SlgActor*);
#include "stdlib.h"
#include "string.h"
extern char D_0053C950;
extern signed char g_slgDamageCount;

/* A dot of Kanna's special (24.8 pixels from the screen's middle): flying in from an edge to the middle. */
struct KannaDot {
    int active;         /* +0x00 */
    int x, y;           /* +0x04 */
    int startX, startY; /* +0x0C */
    int vx, vy;         /* +0x14 a frame */
    int angle;          /* +0x1C its heading (0-511) */
    int image;          /* +0x20 the sprite: g_kannaDotBig or g_kannaDotSmall */
    int shown;          /* +0x24 its drawn sprite */
    int time;           /* +0x28 when it started (ms) */
};
LAYOUT_CHECK(KannaDot, sizeof(KannaDot) == 0x2C && OFFSET_IS(KannaDot, shown, 0x24));

/* A falling line's state (SlgTask::data of "Kanna::line%d", 0x30 bytes): 24.8 pixels, its two ends. */
struct KannaLineState {
    SlgPoint pos, pos2;     /* +0x00 */
    SlgPoint start, start2; /* +0x10 */
    SlgPoint v;             /* +0x20 a frame */
    short field_28;         /* +0x28 */
    short field_2A;         /* +0x2A */
    int shown;              /* +0x2C its drawn sprite */
};
LAYOUT_CHECK(KannaLineState, sizeof(KannaLineState) == 0x30 && OFFSET_IS(KannaLineState, shown, 0x2C));

/* The object's data, in the order the game has it. */
void Attack7NormalAttack(SlgActor* actor,SlgPoint* target);
void Attack7SpecialAttack(SlgActor* actor,SlgPoint* target);
void KannaNormalAttack(SlgActor* actor,SlgPoint* target);
void KannaSpecialAttack(SlgActor* actor,SlgPoint* target);
/* Attack7's attacks, by the attack's kind (normal, special, critical, 3); the normal's five parts (kind 3: two),
   the critical's seven (facing down: six) */
SlgAttackFn g_attack7Attacks[4] = {Attack7NormalAttack, Attack7SpecialAttack, Attack7NormalAttack, Attack7NormalAttack};
char g_attack7PartsNormal[20] = {0, 1, 0, 0, 0, 1, 0, 1, 5, 9, 0, 0, 6, 10, 0, 0, 7, 11, 0, 0};
char g_attack7PartsCritical[28] = {2, 3, 0, 0, 2, 3, 0, 1, 5, 9, 0, 0, 6, 10, 0, 0, 7, 11, 0, 0, 8, 12, 0, 0, 1, 4, 0, 0};
/* Kanna's normal attack's two parts, by the kind (normal, critical, the others), the special's end's; the shaking
   picture's x by frame */
char g_kannaPartsNormal[8] = {0, 1, 0, 0, 0, 1, 0, 0};
char g_kannaPartsCritical[8] = {2, 3, 0, 0, 2, 3, 0, 0};
char g_kannaPartsOther[8] = {6, 7, 0, 0, 6, 7, 0, 0};
char g_kannaSpecialEnd[4] = {4, 5, 0, 0};
signed char g_kannaShake[32] = {-32, 32, -32, 32, -32, 32, -32, 32, -32, 32, -32, 32, -24, 24, -16, 16, -12, 12, -8, 8, -4, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
/* Kanna's attacks, by the attack's kind */
SlgAttackFn g_kannaAttacks[4] = {KannaNormalAttack, KannaSpecialAttack, KannaNormalAttack, KannaNormalAttack};
int g_attack7Tall = 0;              /* the tall picture (the actor's image 1, 256 x 1024) */
int g_attack7Picture = 0;           /* the actor's image 0 */
int g_attack7Motion[2] = {0};       /* the tall picture's motion's handle ([0]) */
int g_attack7TallX = 0;             /* the tall picture's place and motion (StartMotion's) */
int g_attack7TallY = 0;
int g_attack7TallVX = 0;
int g_attack7TallVY = 0;
int g_attack7White = 0;             /* a white screen */
int g_attack7SpecialStart = 0;
int g_attack7SceneStart = 0;
int g_attack7WhiteShown = 0;        /* the drawn sprites (SlgPutSprite's) */
int g_attack7PictureShown = 0;
SlgAttackAnime* g_attack7Anime = 0;
int g_attack7TallShown = 0;
int g_attack7Start = 0;
int D_00AFB058[2] = {0}; /* (nothing refers to it by its address) */
SlgActor* g_kannaActor = 0;
int D_00AFB064 = 0; /* (nothing refers to it by its address) */
KannaDot g_kannaDots[256] = {0};
int g_kannaEvents = 0;              /* the special's timed events done (in its step) */
int g_kannaStart = 0;
int g_kannaSpecialStart = 0;
int g_kannaPictureShown = 0;        /* the picture drawn (SlgPutSprite's) */
int g_kannaDotCount = 0;            /* the dots started */
int g_kannaPictures[3] = {0};       /* the special's three pictures (parts of the actor's image 0) */
int g_kannaDotBig = 0;              /* the dots' two sprites (10 x 4, 6 x 4) */
int g_kannaDotSmall = 0;
SlgAttackAnime* g_kannaAnime = 0;
int g_kannaDotTask = 0;             /* "Kanna::Dot" */
SlgPoint* g_kannaTarget = 0;
int g_kannaLineSprite = 0;          /* the lines' sprite (2 x 256) */
int D_00AFDCA0[130] = {0}; /* (nothing refers to it by its address) */
char g_kannaSpecialParts[8] = {0};  /* the special's two parts (animations 0) */


void KannaLoadPictures(SlgActor*);
void KannaNewDot();
SlgTask* KannaStartTask(void (*)(SlgTask*),SlgAnime*,SlgPoint*,const char*);

int SlgRand27(...),SlgStartAnimeTask(...),GetGameTime(...),SlgPlayAnime(...),PauseAnime(...),HideAnime(...);


int RemoveSprBufVar(...),SlgEndTask(...),SlgRand(...),SlgPutSprite(...),SetSprBufPos(...),SetRedraw(...);
void KannaLineStart(SlgTask*);
void KannaLineMove(SlgTask*);

int SetSprBufPos(...);
int SetRedraw(...);


/* Attack7 (g_attacks[7]): by its kind. */
void Attack7(SlgActor* actor,SlgPoint* target) {
g_attack7Attacks[actor->unit.attackKind](actor,target); return;
}

/* Attack7's normal (and critical) attack: the parts; it ends 30 frames after them. */
void Attack7NormalAttack(SlgActor* actor,SlgPoint* target) {
 SlgAttackAnime* SlgNewAttackFx(SlgActor*); void Attack7CriticalParts(SlgActor*,SlgPoint*); void Attack7NormalParts(SlgActor*,SlgPoint*);
 short SlgCountFxParts(SlgPoint*,SlgAttackAnime*);

 int now=GetGameTime();
 int elapsed=now>=g_attack7Start ? now-g_attack7Start : now-g_attack7Start;
 switch(actor->step) {
 case 0: g_attack7Anime=SlgNewAttackFx(actor); if(g_attack7Anime) ++actor->step; break;
 case 1: if(actor->unit.attackKind==ATTACK_CRITICAL) Attack7CriticalParts(actor,target); else Attack7NormalParts(actor,target); ++actor->step;
 case 2: if(SlgCountFxParts(target,g_attack7Anime)==0) { g_attack7Anime->wait=30; g_attack7Start=now; ++actor->step; } break;
 default: if(g_attack7Anime->wait<=elapsed*60/1000) { SlgFreeAnimes(g_attack7Anime->parts,g_attack7Anime->partCount); SlgFreeAttackFx(g_attack7Anime); SlgSetActorState(actor,7); } break;
 }
}

/* The critical attack's parts: seven (facing down: six), the first stopped at its start, the others from the
   third drawn. */
void Attack7CriticalParts(SlgActor* actor,SlgPoint*) {
void SlgNewAnimes(SlgAnime**,SlgAnime*,int); int SlgStartFxParts(SlgAnime**,void*,short,unsigned char,SlgAttackAnime*,int); int SetAnimeLoop(...);

if (actor->facing!=FACING_DOWN_RIGHT && actor->facing!=FACING_DOWN_LEFT) {
SlgNewAnimes(g_attack7Anime->parts,actor->anime,7);
g_attack7Anime->partCount=7;
SlgStartFxParts(g_attack7Anime->parts,g_attack7PartsCritical,7,actor->facing,g_attack7Anime,4);
g_attack7Anime->parts[6]->flags=1;
g_attack7Anime->parts[5]->flags=1;
g_attack7Anime->parts[4]->flags=1;
g_attack7Anime->parts[3]->flags=1;
g_attack7Anime->parts[2]->flags=1;
SetAnimeLoop(g_attack7Anime->parts[1]->handle,0);
SlgPlayAnimeOnce(&g_attack7Anime->parts[2]->handle);
SlgPlayAnimeOnce(&g_attack7Anime->parts[3]->handle);
SlgPlayAnimeOnce(&g_attack7Anime->parts[4]->handle);
SlgPlayAnimeOnce(&g_attack7Anime->parts[5]->handle);
SlgPlayAnimeOnce(&g_attack7Anime->parts[6]->handle);
return;
}
SlgNewAnimes(g_attack7Anime->parts,actor->anime,6);
g_attack7Anime->partCount=6;
SlgStartFxParts(g_attack7Anime->parts,g_attack7PartsCritical,6,actor->facing,g_attack7Anime,4);
g_attack7Anime->parts[5]->flags=1;
g_attack7Anime->parts[4]->flags=1;
g_attack7Anime->parts[3]->flags=1;
g_attack7Anime->parts[2]->flags=1;
SetAnimeLoop(g_attack7Anime->parts[1]->handle,0);
SlgPlayAnimeOnce(&g_attack7Anime->parts[2]->handle);
SlgPlayAnimeOnce(&g_attack7Anime->parts[3]->handle);
SlgPlayAnimeOnce(&g_attack7Anime->parts[4]->handle);
SlgPlayAnimeOnce(&g_attack7Anime->parts[5]->handle);
}

/* The normal attack's parts: five (kind 3: two). */
void Attack7NormalParts(SlgActor* actor,SlgPoint*) {
void SlgNewAnimes(SlgAnime**,SlgAnime*,int); int SlgStartFxParts(SlgAnime**,void*,short,unsigned char,SlgAttackAnime*,int); int SetAnimeLoop(...);

short n;
if(actor->unit.attackKind!=3) {n=5;g_attack7Anime->partCount=n;}
else {n=2;g_attack7Anime->partCount=n;}
SlgNewAnimes(g_attack7Anime->parts,actor->anime,n);
SlgStartFxParts(g_attack7Anime->parts,g_attack7PartsNormal,n,actor->facing,g_attack7Anime,4);
if(n!=2) {
g_attack7Anime->parts[4]->flags=1;
g_attack7Anime->parts[3]->flags=1;
g_attack7Anime->parts[2]->flags=1;
SetAnimeLoop(g_attack7Anime->parts[1]->handle,0);
SlgPlayAnimeOnce(&g_attack7Anime->parts[2]->handle);
SlgPlayAnimeOnce(&g_attack7Anime->parts[3]->handle);
SlgPlayAnimeOnce(&g_attack7Anime->parts[4]->handle);
}
}

/* Attack7's special: the map scrolled to the first target, the scene (Attack7SpecialScene: anime->field_8C its
   step); sparks every 5-12 frames around the first part while the second plays; then the four parts at their
   places, the third replaced when it ends (anime->field_8D: the tall picture's scroll starts); it ends with the
   scene, the map scrolled back to g_slgAttacker. */
void Attack7SpecialAttack(SlgActor* actor,SlgPoint* target)
{
  SlgAttackAnime* SlgNewAttackFx(SlgActor*);
  void SlgNewAnimes(SlgAnime**,SlgAnime*,int);
  short SlgMoveFxParts(SlgAnime**,short);
  unsigned short random;
  short running;
  short wait;
  int now;
  int frames;
  int finished;
  int done;
  int i;
  SlgPoint pos;

  now = GetGameTime();
  frames = (now >= g_attack7SpecialStart ? now-g_attack7SpecialStart : now-g_attack7SpecialStart)*60/1000;
  switch(actor->step) {
  case 0:
    g_attack7Anime = SlgNewAttackFx(actor);
    if (g_attack7Anime != 0) {
      SlgSaveAndShowPlane(4,2);
      Attack7LoadPictures(actor);
      SlgPickAttackVoice(actor);
      SlgPlayAttackVoice();
      ++actor->step;
      return;
    }
    break;
  case 1:
    SlgNewAnimes(g_attack7Anime->parts,actor->anime,4);
    g_attack7Anime->partCount = 4;
    if (g_slgDamageCount != '\0') {
      SlgRaiseByCellHeight(&pos,&g_slgState.actors[g_slgDamageMembers[0]].x);
      pos.x -= 0x800000;
      pos.y -= 0x700000;
      SlgScrollJump(&pos);
      SlgScrollStep(&g_slgState);
    }
    g_attack7Anime->parts[0]->x = 0;
    g_attack7Anime->parts[0]->y = 0x500000;
    *(SlgPoint*)&g_attack7Anime->parts[2]->x=*(SlgPoint*)&g_attack7Anime->parts[0]->x;
    *(SlgPoint*)&g_attack7Anime->parts[1]->x=*(SlgPoint*)&g_attack7Anime->parts[2]->x;
    g_attack7Anime->parts[2]->flags = 1;
    g_attack7Anime->parts[1]->flags = 1;
    g_attack7Anime->parts[0]->flags = 1;
    g_attack7Anime->parts[1]->depth++;
    g_attack7Anime->parts[2]->depth++;
    g_attack7Anime->parts[0]->handle = SlgPlayAnime(g_attack7Anime->images,0,g_attack7Anime->parts[0],4);
    PauseAnime(g_attack7Anime->parts[0]->handle,1);
    Attack7SpecialScene(actor);
    ++actor->step;
    return;
  case 2:
    done = Attack7SpecialScene(actor);
    if (done != 0) {
      PauseAnime(g_attack7Anime->parts[0]->handle,0);
      g_attack7Anime->parts[1]->handle = SlgPlayAnime(g_attack7Anime->images2,0,g_attack7Anime->parts[1],4);
      g_attack7Anime->parts[2]->handle = SlgPlayAnime(g_attack7Anime->images2,3,g_attack7Anime->parts[2],4);
      g_attack7Anime->field_96 = 1;     /* (the next spark's wait) */
      g_attack7SpecialStart = now;
      ++actor->step;
      return;
    }
    break;
  case 3:
    finished = IsAnimeFinished(g_attack7Anime->parts[1]->handle);
    wait = g_attack7Anime->field_96;
    if ((finished == 0) && (wait <= frames)) {
      random = SlgRand27();
      g_attack7Anime->field_96 = (random & 7) + 5;
      g_attack7SpecialStart = now;
      Attack7StartSpark(actor);
    }
    running = SlgMoveFxParts(g_attack7Anime->parts,(short)(g_attack7Anime->partCount - 1));
    if (running == 0) {
      EndAnimeVar(&g_attack7Anime->parts[0]->handle);
      EndAnimeVar(&g_attack7Anime->parts[1]->handle);
      EndAnimeVar(&g_attack7Anime->parts[2]->handle);
      g_attack7Anime->parts[0]->x = 0x200000;
      g_attack7Anime->parts[0]->y = 0x700000;
      *(SlgPoint*)&g_attack7Anime->parts[2]->x=*(SlgPoint*)&g_attack7Anime->parts[0]->x;
      *(SlgPoint*)&g_attack7Anime->parts[1]->x=*(SlgPoint*)&g_attack7Anime->parts[2]->x;
      g_attack7Anime->parts[3]->x = 0x800000;
      g_attack7Anime->parts[3]->y = 0x900000;
      g_attack7Anime->parts[3]->flags = 1;
      g_attack7Anime->parts[2]->flags = 1;
      g_attack7Anime->parts[1]->flags = 1;
      g_attack7Anime->parts[0]->depth = -1099;
      g_attack7Anime->parts[3]->depth = -1098;
      g_attack7Anime->parts[2]->depth = -1098;
      g_attack7Anime->parts[1]->depth = -1098;
      g_attack7Anime->parts[3]->userState = 0;
      g_attack7Anime->parts[2]->userState = 0;
      g_attack7Anime->parts[1]->userState = 0;
      g_attack7Anime->parts[0]->userState = 0;
      g_attack7Anime->parts[0]->handle = SlgPlayAnime(g_attack7Anime->images,1,g_attack7Anime->parts[0],4);
      g_attack7Anime->parts[1]->handle = SlgPlayAnime(g_attack7Anime->images2,5,g_attack7Anime->parts[1],4);
      g_attack7Anime->parts[2]->handle = SlgPlayAnime(g_attack7Anime->images2,6,g_attack7Anime->parts[2],4);
      g_attack7Anime->parts[3]->handle = SlgPlayAnime(g_attack7Anime->images2,2,g_attack7Anime->parts[3],4);
      SlgPlayAnimeOnce(&g_attack7Anime->parts[1]->handle);
      SlgPlayAnimeOnce(&g_attack7Anime->parts[2]->handle);
      SlgPlayAnimeOnce(&g_attack7Anime->parts[3]->handle);
      g_attack7Anime->field_8C = g_attack7Anime->field_8C + '\x01';
      ++actor->step;
    }
    Attack7SpecialScene(actor);
    return;
  case 4:
    Attack7SpecialScene(actor);
    if (g_attack7Anime->parts[2]->handle == 0) {
      g_attack7Anime->parts[2]->x = 0x700000;
      g_attack7Anime->parts[2]->y = 0xb00000;
      g_attack7Anime->parts[2]->flags = 2;
      g_attack7Anime->parts[2]->userState = 0;
      g_attack7Anime->parts[2]->depth = -1536;
      g_attack7Anime->parts[2]->handle = SlgPlayAnime(g_attack7Anime->images2,4,g_attack7Anime->parts[2],4);
      g_attack7Anime->field_8D = g_attack7Anime->field_8D + '\x01';
      ++actor->step;
      return;
    }
    break;
  default:
    done = Attack7SpecialScene(actor);
    if (done != 0) {
      RemoveSprBufVar(&g_attack7TallShown);
      FreeSpriteVar(&g_attack7Tall);
      FreeSpriteVar(&g_attack7Picture);
      FreeSpriteVar(&g_attack7White);
      EndHandleVar(g_attack7Motion);
      SlgMoveFxParts(g_attack7Anime->parts,1);
      if (g_slgDamageCount != '\0') {
        SlgScrollToCell(&g_slgAttacker->x);
        i = 16;
        do {
          SlgScrollStep(&g_slgState);
        } while (--i);
      }
      SlgFreeAnimes(g_attack7Anime->parts,(int)g_attack7Anime->partCount);
      SlgFreeAttackFx(g_attack7Anime);
      SlgSetActorState(actor,7);
      SlgRestorePlanes();
      return;
    }
    SlgMoveFxParts(g_attack7Anime->parts,g_attack7Anime->partCount);
  }
  return;
}

/* Loads Attack7's pictures as sprites: the tall one (the actor's image 1 on plane 4), image 0, a white screen. */
void Attack7LoadPictures(SlgActor* actor){int SlgLoadAttackBgTiled(...);int SlgLoadAttackBgRect(...);int GetSurface(int);int NewSpriteFromSurface(...);int SetSpriteAlpha(...);int SlgClearPlane(...);int PaintRect(...);RECT r;g_attack7Tall=0;if(SlgLoadAttackBgTiled(actor,1,4,256,512,1,2)){SetRect(&r,0,0,256,1024);g_attack7Tall=NewSpriteFromSurface(316,0,GetSurface(4),&r,0);SetSpriteAlpha(g_attack7Tall,0x10100);SlgClearPlane(4);}g_attack7Picture=0;if(SlgLoadAttackBgRect(actor,0,12,&r))g_attack7Picture=NewSpriteFromSurface(0,0,GetSurface(12),&r,0);PaintRect(12,0xffffff,r,0);g_attack7White=NewSpriteFromSurface(0,0,GetSurface(12),&r,0);}

/* A spark (SlgStartUnitAutoPtnChg2's animation 1) at a random place around the first part, mirrored at random. */
void Attack7StartSpark(SlgActor* actor)
{
  int SlgStartUnitAutoPtnChg2(int, SlgPoint *, short, int, SlgActor*, int, int);
  SlgPoint p;
  short z;
  p.x = SlgRand27() % 150 << 17;
  p.y = SlgRand27() % 48 << 17;
  if (SlgRand27() & 1) p.x = -p.x;
  if (SlgRand27() & 1) p.y = -p.y;
  z = g_attack7Anime->parts[0]->depth - (short)(p.y >> 16) / 8;
  p.x += g_attack7Anime->parts[0]->x;
  p.y += g_attack7Anime->parts[0]->y;
  SlgStartUnitAutoPtnChg2(1, &p, z, SlgRand27() & 0x10, actor, 8, 4);
}

/* Attack7's scene, a step a call (anime->field_8C): the screen darkens (0, 1); (2: until the special moves it on)
   the white flash, then the picture (3-7: anime->pattern, field_9C, field_9E step down and up, unclear what reads
   them); (8: when anime->field_8D is set) the tall picture scrolls up for 60 frames, the screen comes back (9, 10).
   Returns 1 when a step is done. */
int Attack7SpecialScene(SlgActor* actor){
int SlgFadeFromBlack(...),SlgIsFadeDone(...),StartMotion(...),SlgFadeToWhite(...),func_0046BBA0(...),SlgFadeFromWhite(...);
void Attack7DrawTall();

extern unsigned short g_slgFlags;

int now=GetGameTime();
int el=(now>=g_attack7SceneStart?now-g_attack7SceneStart:now-g_attack7SceneStart)*60/1000;
switch(g_attack7Anime->field_8C){
case 0:
g_slgFlags&=0xfff9;
g_attack7Anime->wait=30;
SlgFadeFromBlack(30);
g_attack7SceneStart=now;
++g_attack7Anime->field_8C;
break;
case 1:
if(SlgIsFadeDone()!=0)break;
++g_attack7Anime->field_8C;
return 1;
case 2:
return 1;
case 3:
g_attack7Anime->pattern=0xff;
g_attack7Anime->field_9C=(short)0xff01;
g_attack7Anime->field_9E=0x1f;
g_attack7Anime->wait=5;
g_attack7SceneStart=now;
++g_attack7Anime->field_8C;
break;
case 4:
if(g_attack7Anime->wait>el)break;
g_attack7WhiteShown=SlgPutSprite(&D_0053C950,g_attack7White,0,0,4,1,-1536,0);
g_attack7Anime->wait=4;
g_attack7SceneStart=now;
++g_attack7Anime->field_8C;
break;
case 5:
if(g_attack7Anime->wait<=el){
RemoveSprBufVar(&g_attack7WhiteShown);
g_attack7PictureShown=SlgPutSprite(&D_0053C950,g_attack7Picture,0,0,4,1,-1536,0);
g_attack7Anime->field_9E=0;
g_attack7Anime->wait=4;
g_attack7SceneStart=now;
++g_attack7Anime->field_8C;
return 1;

}

g_attack7Anime->pattern+=-0x3f;
g_attack7Anime->field_9C+=0x3f;
g_attack7Anime->field_9E+=-7;
break;
case 6:
if(g_attack7Anime->wait>el)break;
g_attack7Anime->wait=4;
g_attack7SceneStart=now;
++g_attack7Anime->field_8C;
break;
case 7:
if(g_attack7Anime->wait<=el){
RemoveSprBufVar(&g_attack7PictureShown);
++g_attack7Anime->field_8C;
break;

}

g_attack7Anime->field_9E+=7;
break;
case 8:
if(g_attack7Anime->field_8D==0)break;
g_attack7Anime->field_9E=0x1f;
g_attack7TallX=0;g_attack7TallY=0;g_attack7TallVX=0;g_attack7TallVY=0x20;
g_attack7Motion[0]=StartMotion(&g_attack7TallX,&g_attack7TallVX,0,0);
g_attack7TallShown=0;
g_attack7Anime->wait=60;
g_attack7SceneStart=now;
++g_attack7Anime->field_8C;
case 9:
Attack7DrawTall();
if(g_attack7Anime->wait<=el){
g_attack7Anime->wait=60;
SlgFadeToWhite(60);
g_attack7SceneStart=now;
++g_attack7Anime->field_8C;
break;

}

if(g_attack7Anime->field_9E==8)break;
g_attack7Anime->field_9E+=-1;
break;
case 10:
Attack7DrawTall();
if(SlgIsFadeDone()!=0){
g_slgFlags|=6;
func_0046BBA0();
SlgFadeFromWhite(0);
++g_attack7Anime->field_8C;
}else break;
return 1;
default: return 1;
}
return 0;
}

/* Draws the tall picture where its motion has it (wrapping every 512 pixels). */
void Attack7DrawTall(void)
{
  RemoveSprBufVar(&g_attack7TallShown);
  g_attack7TallShown = SlgPutSprite(&D_0053C950, g_attack7Tall, g_attack7TallX, -(g_attack7TallY % 512), 4, 1, -1535, 0);
  SetRedraw(4, 1);
}

/* Kanna's attack (g_attacks[6]): by its kind. */
void KannaAttack(SlgActor* actor,SlgPoint* target) {
g_kannaAttacks[actor->unit.attackKind](actor,target);
}

/* Kanna's normal (and critical) attack: the two parts; it ends 30 frames after them. */
void KannaNormalAttack(SlgActor* actor,SlgPoint* target) {
 SlgAttackAnime* SlgNewAttackFx(SlgActor*); void SlgNewAnimes(SlgAnime**,SlgAnime*,int); int SlgStartFxParts(SlgAnime**,char*,int,char,SlgAttackAnime*,int);
 short SlgCountFxParts(SlgPoint*,SlgAttackAnime*);

 int now=GetGameTime();
 int elapsed=now>=g_kannaStart ? now-g_kannaStart : now-g_kannaStart;
 switch(actor->step) {
 case 0: g_kannaAnime=SlgNewAttackFx(actor); if(g_kannaAnime) ++actor->step; break;
 case 1:
  g_kannaAnime->partCount=2;
  SlgNewAnimes(g_kannaAnime->parts,actor->anime,2);
  if(actor->unit.attackKind==ATTACK_NORMAL) SlgStartFxParts(g_kannaAnime->parts,g_kannaPartsNormal,2,actor->facing,g_kannaAnime,4);
  else if(actor->unit.attackKind==ATTACK_CRITICAL) SlgStartFxParts(g_kannaAnime->parts,g_kannaPartsCritical,2,actor->facing,g_kannaAnime,4);
  else SlgStartFxParts(g_kannaAnime->parts,g_kannaPartsOther,2,actor->facing,g_kannaAnime,4);
  g_kannaAnime->parts[1]->flags=1;
  SlgPlayAnimeOnce(&g_kannaAnime->parts[1]->handle);
  ++actor->step;
 case 2: if(SlgCountFxParts(target,g_kannaAnime)==0) { g_kannaAnime->wait=30; g_kannaStart=now; ++actor->step; } break;
 default: if(g_kannaAnime->wait<=elapsed*60/1000) { SlgFreeAnimes(g_kannaAnime->parts,g_kannaAnime->partCount); SlgFreeAttackFx(g_kannaAnime); SlgSetActorState(actor,7); } break;
 }
}

/* Kanna's special: the picture; her two parts (stopped, then from frame 60 played) while the dots fly in (one a
   frame, anime->wait counts them) until the first part's frame 23; lines every 4 frames until its frame 69; the
   second picture, then the third shaking, the plane scrolling, the two bombs; when the parts are over the end's
   part and the two small bombs; it ends 30 frames after. */
void KannaSpecialAttack(SlgActor* actor,SlgPoint* target) {
SlgAttackAnime* SlgNewAttackFx(SlgActor*);int SlgShowPlaneMode(...),SlgFadeFromBlack(...);void SlgNewAnimes(SlgAnime**,SlgAnime*,int);
int SlgStartFxParts(SlgAnime**,char*,int,char,SlgAttackAnime*,int);
int SlgHideDamageMembers(short),SlgStartTask(...),GeneralManeger(...),SetAnimeLoop(...),StartPlaneScroll(...);
void KannaDots(SlgTask*),KannaLine(SlgTask*),KannaBomb(SlgTask*),KannaSmallBomb(SlgTask*);
unsigned GetAnimeCurrentFrame(...);
int SlgClearPlane(...),func_0046BBA0(...),SlgShowDamageMembers(short);
short SlgCountFxParts(SlgPoint*,SlgAttackAnime*);






extern unsigned short g_slgFlags;
char buf[256];
int now,t;
SlgTask* r;
now=GetGameTime();
t=(now<g_kannaSpecialStart?now-g_kannaSpecialStart:now-g_kannaSpecialStart)*60/1000;
switch(actor->step){
case 0:
g_kannaAnime=SlgNewAttackFx(actor);
if(g_kannaAnime){
SlgSaveAndShowPlane(4,3);SlgShowPlaneMode(4,3);
g_kannaActor=actor;g_kannaTarget=target;
KannaLoadPictures(actor);
g_kannaPictureShown=SlgPutSprite(&D_0053C950,g_kannaPictures[0],0,0,4,1,0x1ff,0);
SlgPickAttackVoice(actor);SlgPlayAttackVoice();
actor->step=1;
}
break;
case 1:
SlgFadeFromBlack(30);
g_kannaAnime->partCount=2;
SlgNewAnimes(g_kannaAnime->parts,actor->anime,2);
g_kannaAnime->parts[0]->x=-0x200000;
g_kannaAnime->parts[0]->y=0x400000;
*(SlgPoint*)&g_kannaAnime->parts[1]->x=*(SlgPoint*)&g_kannaAnime->parts[0]->x;
SlgStartFxParts(g_kannaAnime->parts,g_kannaSpecialParts,2,0,g_kannaAnime,4);
g_kannaAnime->parts[0]->flags=2;
g_kannaAnime->parts[1]->flags=2;
PauseAnime(g_kannaAnime->parts[0]->handle,1);
PauseAnime(g_kannaAnime->parts[1]->handle,1);
g_kannaAnime->wait=0;
g_kannaSpecialStart=now;
SlgHideDamageMembers((short)g_slgDamageCount);
g_slgFlags&=~6;
g_kannaEvents=0;
actor->step=2;
t=0;
case 2:
if(g_kannaAnime->wait==0)g_kannaDotTask=SlgStartTask(GeneralManeger,KannaDots,"Kanna::Dot");
KannaNewDot();
++g_kannaAnime->wait;
g_kannaDotCount=g_kannaAnime->wait;
if(t>=60&&g_kannaEvents==0){
g_kannaAnime->parts[0]->flags=1;
g_kannaAnime->parts[1]->flags=1;
PauseAnime(g_kannaAnime->parts[0]->handle,0);
PauseAnime(g_kannaAnime->parts[1]->handle,0);
SetAnimeLoop(g_kannaAnime->parts[1]->handle,0);
g_kannaEvents++;
return;
}
if(GetAnimeCurrentFrame(g_kannaAnime->parts[0]->handle)>=23){
g_kannaAnime->wait=0;
g_kannaSpecialStart=now;
actor->step=3;
}
break;
case 3:
if(t/4>g_kannaAnime->wait){
g_kannaAnime->wait=t/4;
wsprintfA(buf,"Kanna::line%d",g_kannaAnime->wait);
SlgStartTask(GeneralManeger,KannaLine,buf);
}
if(GetAnimeCurrentFrame(g_kannaAnime->parts[0]->handle)>=69){
RemoveSprBufVar(&g_kannaPictureShown);
g_kannaPictureShown=SlgPutSprite(&D_0053C950,g_kannaPictures[1],0,0,4,1,0x1ff,0);
g_kannaAnime->wait=0;
actor->step=4;
}
break;
case 4:
g_kannaAnime->wait=0;
g_kannaSpecialStart=now;
g_kannaEvents=0;
StartPlaneScroll(4,0,0x31,0x10,0x20);
actor->step=5;
t=0;
case 5:
if(t>=6&&g_kannaEvents<=0){
RemoveSprBufVar(&g_kannaPictureShown);
g_kannaPictureShown=SlgPutSprite(&D_0053C950,g_kannaPictures[2],0,0,4,1,0x1ff,0);
g_kannaEvents++;
}else if(t>=15&&g_kannaEvents<=1){
KannaStartTask(KannaBomb,g_kannaAnime->parts[0],target,"Kanna::Bomb1");
g_kannaEvents++;
}else if(t>=20&&g_kannaEvents<=2){
r=KannaStartTask(KannaBomb,g_kannaAnime->parts[0],target,"Kanna::Bomb2");
if(r)r->arg=1;
g_kannaEvents++;
}
if(t<32)SetSprBufPos(g_kannaPictureShown,g_kannaShake[t],0);
else SetSprBufPos(g_kannaPictureShown,0,0);
if(t>=32)actor->step=6;
break;
case 6:
if(SlgCountFxParts((SlgPoint*)&g_kannaAnime->parts[0]->x,g_kannaAnime)==0){
int i;
SlgClearPlane(4);
RemoveSprBufVar(&g_kannaPictureShown);
for(i=(int)g_kannaPictures;i<(int)&g_kannaDotBig;i+=4)FreeSpriteVar(i);
SlgRestorePlanes();
func_0046BBA0();
SlgShowDamageMembers((short)g_slgDamageCount);
SlgFreeAnimes(g_kannaAnime->parts,g_kannaAnime->partCount);
g_kannaAnime->partCount=1;
SlgNewAnimes(g_kannaAnime->parts,actor->anime,1);
SlgStartFxParts(g_kannaAnime->parts,g_kannaSpecialEnd,1,actor->facing,g_kannaAnime,4);
g_kannaAnime->wait=0;
g_kannaEvents=0;
g_kannaSpecialStart=now;
actor->step=7;
}
break;
case 7:
if(t>=30&&g_kannaEvents<=0){
KannaStartTask(KannaSmallBomb,actor->anime,target,"Kanna::SmallBomb1");
g_kannaEvents++;
}else if(t>=40&&g_kannaEvents<=1){
r=KannaStartTask(KannaSmallBomb,actor->anime,target,"Kanna::SmallBomb2");
if(r){r->arg=1;g_kannaEvents++;}
}else if(t>=120&&g_kannaEvents<=2){
g_kannaAnime->wait=30;
g_kannaSpecialStart=now;
++actor->step;
}
break;
default:
if(g_kannaAnime->wait<=t){
SlgFreeAnimes(g_kannaAnime->parts,g_kannaAnime->partCount);
SlgFreeAttackFx(g_kannaAnime);
FreeSpriteVar(&g_kannaLineSprite);
FreeSpriteVar(&g_kannaDotBig);
FreeSpriteVar(&g_kannaDotSmall);
SlgSetActorState(actor,7);
g_slgFlags|=6;
}
break;
}
}

/* Loads Kanna's special's pictures: three parts of the actor's image 0 (on plane 4, then made a green gradient
   2048 tall), the lines' sprite, the dots' two. */
void KannaLoadPictures(SlgActor* actor){
extern char D_0073CD19;
int SlgLoadAttackBgRect(...),GetSurface(...),NewSpriteFromSurface(...),ResizePlane(...),PaintRect(...),ClearSurfaceRect(...),func_0046BC00(...);
RECT a,b;
memset(g_kannaPictures,0,12);
if(SlgLoadAttackBgRect(actor,0,4,&a)){
SetRect(&a,0,a.top,640,a.bottom);
g_kannaPictures[0]=NewSpriteFromSurface(0,0,GetSurface(4),&a,0);
SetRect(&a,608,a.top,1312,a.bottom);
g_kannaPictures[1]=NewSpriteFromSurface(-32,0,GetSurface(4),&a,0);
SetRect(&a,1248,a.top,1952,a.bottom);
g_kannaPictures[2]=NewSpriteFromSurface(-32,0,GetSurface(4),&a,0);
}
ResizePlane(4,0,640,2048);
int color=0;int y=0;
do{
int next=y+8;
SetRect(&a,0,y,640,next);
PaintRect(4,(0xff00-(unsigned)color)|0xff,a,0);
y+=8;color+=256;
}while(y<2048);
SetRect(&a,0,0,2,256);
ClearSurfaceRect(12,a,1);
b=a;PaintRect(12,&D_0073CD19,b,0);     /* (a colour, 0x73CD19, as an address: as the source had it) */
g_kannaLineSprite=NewSpriteFromSurface(0,0,GetSurface(12),&a,0);
SetRect(&a,0,0,10,4);
ClearSurfaceRect(12,a,1);
SetRect(&b,0,0,8,2);
PaintRect(12,0xb9ff19,b,0);
g_kannaDotBig=NewSpriteFromSurface(0,0,GetSurface(12),&a,0);
SetRect(&a,0,0,6,4);
ClearSurfaceRect(12,a,1);
SetRect(&b,0,0,4,2);
PaintRect(12,0x18cd18,b,0);
g_kannaDotSmall=NewSpriteFromSurface(0,0,GetSurface(12),&a,0);
func_0046BC00();
}

/* Starts one of the special's tasks with a sprite at a point, drawn at another sprite's z. */
SlgTask* KannaStartTask(void (*run)(SlgTask*), SlgAnime* from, SlgPoint* at, const char* name)
{
  SlgTask* SlgStartTask(...);
  int GeneralManeger(...);
  void SlgEndTask(SlgTask*);
  SlgTask* task;
  SlgAnime* s;
  unsigned* q;
  int i;
  short z;

  task = SlgStartTask(&GeneralManeger,run,name);
  if (task == 0) {
    return 0;
  }
  s = (SlgAnime*)::operator new(0x48);
  task->sprite = s;
  if (s == 0) {
    SlgEndTask(task);
    return 0;
  }
  q = (unsigned*)s;     /* (cleared a word at a time, as the game's) */
  for (i = 18; i != 0; i--) {
    *q++ = 0;
  }
  s->x = at->x;
  s->y = at->y;
  z = from->depth;
  s->flags = 0;
  s->depth = z;
  s->timer = 0;
  s->userState = 0;
  return task;
}

/* Starts a dot (the next of g_kannaDots, anime->wait its number) on a random edge, flying to the middle, fast
   (the big sprite) or slow (the small). */
void KannaNewDot(){

int SlgAtan2(...),SlgCos(...),SlgSin(...),SetSprBufRotation(...);
int n=g_kannaAnime->wait;if(n>=256)return;g_kannaDots[n].active=1;
switch((SlgRand()>>8)&3){
case 0:g_kannaDots[n].x=(((SlgRand()>>8)%640)-320)<<8;g_kannaDots[n].y=-61440;break;
case 1:g_kannaDots[n].x=(((SlgRand()>>8)%640)-320)<<8;g_kannaDots[n].y=61440;break;
case 2:g_kannaDots[n].x=-81920;g_kannaDots[n].y=(((SlgRand()>>8)%480)-240)<<8;break;
case 3:g_kannaDots[n].x=81920;g_kannaDots[n].y=(((SlgRand()>>8)%480)-240)<<8;break;
}
int angle=(short)SlgAtan2(-g_kannaDots[n].y,-g_kannaDots[n].x);g_kannaDots[n].angle=angle;
switch((SlgRand()>>8)&1){
case 1:g_kannaDots[n].vx=(SlgCos(angle)*1536)>>14;g_kannaDots[n].vy=(SlgSin(angle)*1536)>>14;g_kannaDots[n].image=g_kannaDotSmall;break;
case 0:g_kannaDots[n].vx=(SlgCos(angle)*3072)>>14;g_kannaDots[n].vy=(SlgSin(angle)*3072)>>14;g_kannaDots[n].image=g_kannaDotBig;break;
}
g_kannaDots[n].startX=g_kannaDots[n].x;g_kannaDots[n].startY=g_kannaDots[n].y;
int shown=SlgPutSprite(&D_0053C950,g_kannaDots[n].image,(g_kannaDots[n].x>>8)+320,(g_kannaDots[n].y>>8)+240,4,1,510,0);g_kannaDots[n].shown=shown;
SetSprBufRotation(shown,g_kannaDots[n].angle*804/256);g_kannaDots[n].time=GetGameTime();
}

/* The dots' task ("Kanna::Dot"): moves them until the special's step 7. */
void KannaDots(SlgTask* task) {

void KannaDotsEnd(SlgTask*),KannaMoveDots(SlgTask*),KannaDotsStart(SlgTask*);
if(g_kannaActor->step==7) { KannaDotsEnd(task); return; }
switch(task->state) {
case 0:
 KannaDotsStart(task);
 ++task->state;
 break;
case 1:
 KannaMoveDots(task);
 break;
default:
 KannaDotsEnd(task);
 break;
}
}

/* The dots' task's data (0x30 bytes, unused); without it the task ends. */
void KannaDotsStart(SlgTask* task)
{
  void* data;

  data = ::operator new(0x30);
  task->data[0] = data;
  if (data == 0) {
    SlgEndTask(task);
    g_kannaDotCount = 0;
  }
}

/* Moves the dots; a dot at the middle (within 32 pixels across) is over. */
void KannaMoveDots(SlgTask*) {
 int now=GetGameTime();
 for(int i=0;i<(int)(unsigned)g_kannaDotCount;i++) {
 if(g_kannaDots[i].active) {
 int elapsed=now>=g_kannaDots[i].time?now-g_kannaDots[i].time:now-g_kannaDots[i].time;
 int t=elapsed*60/1000;
 g_kannaDots[i].x=g_kannaDots[i].startX+g_kannaDots[i].vx*t;
 g_kannaDots[i].y=g_kannaDots[i].startY+g_kannaDots[i].vy*t;
 if(abs(g_kannaDots[i].x)<=8192) {RemoveSprBufVar(&g_kannaDots[i].shown);g_kannaDots[i].active=0;}
 else {SetSprBufPos(g_kannaDots[i].shown,(g_kannaDots[i].x>>8)+320,(g_kannaDots[i].y>>8)+240);SetRedraw(4,1);}
 }
 }
}

/* Ends the dots: their drawn sprites, the task. */
void KannaDotsEnd(SlgTask* task)
{
  int i = 0;

  if (0 < g_kannaDotCount) {
    int *shown = &g_kannaDots[0].shown;     /* (through its shown member: as the game's) */
    do {
      if (((KannaDot*)((char*)shown - OFFSET_OF(KannaDot, shown)))->active != 0)
        RemoveSprBufVar(shown);
      i++;
      shown = (int*)((char*)shown + sizeof(KannaDot));
    } while (i < g_kannaDotCount);
  }
  SlgEndTask(task);
}

/* A falling line ("Kanna::line%d"), until it is off the bottom (or the special's step 7). */
void KannaLine(SlgTask* task)
{
  if (g_kannaActor->step == 7) {
    RemoveSprBufVar(&((KannaLineState*)task->data[0])->shown);
    SlgEndTask(task);
    return;
  }
  switch (task->state) {
  case 0: KannaLineStart(task); ++task->state; break;
  case 1: KannaLineMove(task); break;
  default:
    RemoveSprBufVar(&((KannaLineState*)task->data[0])->shown);
    SlgEndTask(task);
    break;
  }
}

/* A line's start: at a random x at the top, falling 32 pixels a frame. */
void KannaLineStart(SlgTask* task)
{
  KannaLineState *p=(KannaLineState*)::operator new(0x30);
  task->data[0]=p;
  if(p==0){SlgEndTask(task);return;}
  int x=((SlgRand()>>8)%0x280-0x140)<<8;
  p->pos.y=-0xf000;
  p->pos2.y=-0x1f000;
  p->field_28=(short)0xa640;
  p->v.x=0;
  p->v.y=0x2000;
  p->start.y=-0xf000;
  p->start2.y=-0x1f000;
  p->pos.x=x;p->pos2.x=x;p->start.x=x;p->start2.x=x;
  p->shown=SlgPutSprite(&D_0053C950,g_kannaLineSprite,(x>>8)+0x140,0,4,0,-0x600,0);
  task->startTime=task->now;
  p->field_2A=(short)0xfc18;
}
/* A line's motion. */
void KannaLineMove(SlgTask* task)
{
  KannaLineState *p = (KannaLineState*)task->data[0];
  p->pos.x = p->v.x * task->frames + p->start.x;
  p->pos.y = p->v.y * task->frames + p->start.y;
  p->pos2.x = p->v.x * task->frames + p->start2.x;
  p->pos2.y = p->v.y * task->frames + p->start2.y;
  if (p->pos.y >= 0x2e000) {
    task->state++;
  }
  SetSprBufPos(p->shown, (p->pos.x >> 8) + 0x140, (p->pos.y >> 8) + 0xf0);
  SetRedraw(4, 1);
}

/* A bomb (the second, task->index 1, further away) on the screen, 1.5 times the size, while the special is at step
   5; it ends with its animation. */
void KannaBomb(SlgTask* task)
{

  void SlgFindDamageMembers(); int SlgScaleAnime(int,int*);
  int scale[2];
  SlgAnime* s = task->sprite;
  if (g_kannaActor->step == 5) {
    switch (task->state) {
    case 0: {
      int x, y;
      SlgFindDamageMembers();
      s->x = -0x200000;
      s->y = 0x400000;
      if (!task->arg) { x = 0x380000; y = 0x600000; }
      else { x = 0x800000; y = x; }
      s->x = x - 0x200000;
      s->y = y + 0x400000;
      s->depth = g_slgState.actors[g_slgDamageMembers[0]].anime->depth - 10;
      s->flags = 1;
      s->handle = SlgPlayAnime(g_kannaAnime->images2, 3, s, 4);
      SlgPlayAnimeOnce(&s->handle);
      scale[1] = scale[0] = 0x18000;
      SlgScaleAnime(s->handle, scale);
      ++task->state;
      }
    case 1:
      if (!IsAnimeFinished(s->handle)) return;
      break;
    default:
      return;
    }
  }
  SlgEndTask(task);
}

/* A small bomb (the second further away) by Kanna, along her facing, while the special is at step 7. */
void KannaSmallBomb(SlgTask* task)
{
  void SlgFindDamageMembers();
  int x, y;
  char facing;
  SlgAnime* s = task->sprite;
  if (g_kannaActor->step == 7) {
    switch (task->state) {
    case 0:
      SlgFindDamageMembers();
      if (!task->arg) { x = 0x200000; y = 0x300000; }
      else { x = 0x400000; y = x; }
      facing = g_kannaActor->facing;
      if (facing == FACING_DOWN_RIGHT) {}
      else if (facing == FACING_DOWN_LEFT) x = -x;
      else if (facing == FACING_UP_LEFT) { x = -x; y = 0x280000 - y; }
      else if (facing == FACING_UP_RIGHT) y = 0x280000 - y;
      s->x += x;
      s->y += y;
      s->depth = g_slgState.actors[g_slgDamageMembers[0]].anime->depth - 10;
      s->flags = 1;
      s->handle = SlgPlayAnime(g_kannaAnime->images2, 3, s, 4);
      SlgPlayAnimeOnce(&s->handle);
      ++task->state;
    case 1:
      if (!IsAnimeFinished(s->handle)) return;
      break;
    default:
      return;
    }
  }
  SlgEndTask(task);
}
