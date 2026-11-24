/* 44 functions from 0x004B3450 to 0x004B6140: one of the game's original objects (Sakura's attacks and Oogami's,
   entry points SakuraAttack and OogamiAttack; its .data from 0x548344: the attack table, animation tables, then its
   strings. The second entry point's functions have strings but no globals of their own, so they may be an object
   of their own that the data can't tell apart).
   Sakura's: the normal and critical attacks (her parts' animations), and the special: petals fall
   ("SakuraSpecial::Hanabira%d") over her picture and its cut-ins, then her blade's wave runs along the way she faces,
   hitting every target on the tiles it crosses, slowing and fading at a change of level.
   Oogami's (from OogamiAttack on): the normal and critical attacks, his finishing move ("Oogami:HissatsuHontai":
   the map scrolls to the target, he dashes over it leaving afterimages, then the effect, sparks, lightning and hit
   marks), and his covering an ally ("Oogami::kabau": he dashes to stand by it, leaving afterimages). */
#include "common.h"
#include <windows.h>
#include "slgact.h"
extern char D_0053C950;
extern unsigned char D_00AE5294[];
extern unsigned short g_slgFlags;
extern SlgActor* g_slgAttacker;

/* The object's data, in the order the game has it. */
void SakuraNormalAttack(SlgActor* actor, SlgPoint* target);
void SakuraSpecialAttack(SlgActor* actor, SlgPoint* target);
SlgAttackFn g_sakuraAttacks[4] = {SakuraNormalAttack, SakuraSpecialAttack, SakuraNormalAttack, SakuraNormalAttack}; /* by the attack's kind */
/* the attacks' parts (SlgStartFxParts's: a part, its animation ...) */
char g_sakuraNormalParts[12] = {0, 1, 0, 0, 0, 1, 0, 1, 8, 9, 0, 1};
char g_sakuraCriticalParts[20] = {2, 3, 0, 0, 2, 3, 0, 0, 4, 5, 0, 0, 6, 7, 0, 0, 10, 11, 0, 0};
char g_sakuraSpecialEndParts[8] = {1, 2, 0, 0, 5, 6, 0, 0};
int g_sakuraWaveCell = 0;               /* the map's cell under the wave (SlgCellAt's) */
int g_sakuraScreenStart = 0;            /* when SakuraSpecialScreen's step started (ms) */
int g_sakuraPicture = 0;                /* Sakura's picture (the attack's image 0) */
int g_sakuraStart = 0;                  /* when the normal attack's wait started (ms) */
int g_sakuraPetalStart = 0;             /* when the petals started (ms) */
int D_00AFDF8C = 0; /* (nothing refers to it by its address) */
SlgPoint g_sakuraWaveScaleStart = {0};  /* the wave's scale when it started to fade */
SlgPoint g_sakuraWaveScaleSpeed = {0};  /* a frame */
int g_sakuraPictureShown = 0;           /* its drawn sprite */
int D_00AFDFA4 = 0; /* (nothing refers to it by its address) */
SlgPoint g_sakuraWaveStartVel = {0};    /* the wave's speed when it started to slow */
SlgAttackAnime* g_sakuraAnime = 0;
int g_sakuraCutinStart = 0;             /* when the cut-ins started (ms) */
int g_sakuraPetalCount = 0;             /* the petals started */
int g_sakuraCutinShown = 0;             /* the cut-in drawn */
SlgPoint g_sakuraWaveScale = {0};       /* the wave's (16.16) */
SlgPoint g_sakuraWaveTargetStart = {0}; /* where the wave's target point started */
SlgPoint g_sakuraWaveStart = {0};       /* where the wave started (its step's start) */
int D_00AFDFD8[28] = {0}; /* (nothing refers to it by its address) */
int g_sakuraCutins[3] = {0};            /* the cut-ins (the attack's images 1-3), drawn in turn */
int g_sakuraSpecialStart = 0;           /* when the special's step started (ms) */
int D_00AFE058[2] = {0}; /* (nothing refers to it by its address) */
int g_oogamiHissatsuStart = 0;          /* when the finishing move's step started (ms) */
int g_oogamiKabauStart = 0;             /* when the covering's step started (ms) */
int g_oogamiInazumaShown = 0;           /* the lightning's drawn picture */
int D_00AFE06C = 0; /* (nothing refers to it by its address) */
unsigned char g_oogamiStep = 0;         /* the attack's step */
char D_00AFE071 = 0;
int g_oogamiZanzouCount = 0;            /* the covering's afterimages started */
/* the members found (OogamiFindMembers): their count, then their numbers (65 bytes: a struct, so 8-aligned, as the game has it) */
struct Members_00AFE078 { char count; char list[64]; };
Members_00AFE078 g_oogamiMembers = {0};
unsigned char g_oogamiPartCount = 0;    /* Oogami's parts (3 the normal's, 5 the critical's) */
SlgAnime* g_oogamiParts[5] = {0};      /* Oogami's parts */
int D_00AFE0D0[7] = {0}; /* (nothing refers to it by its address) */
int g_oogamiImages = 0;                 /* the attack's image sets (5 and 6; the finishing move's 7 and 8) */
int g_oogamiImages2 = 0;
int g_oogamiKabauImages = 0;            /* image set 22: the covering's afterimages */
int g_oogamiHissatsuScroll = 0;         /* the finishing move's background scroll (StartPlaneScroll's handle) */
SlgAnime* g_oogamiSprite = 0;          /* Oogami's sprite */
SlgActor* g_oogamiActor = 0;
int g_oogamiKabauTargetX = 0;           /* where the covering goes */
int g_oogamiKabauTargetY = 0;
SlgAttackFn g_oogamiFrame = 0;          /* the attack's own, called every frame */
int g_oogamiCriticalStart = 0;          /* when the critical's wait started (ms) */
int D_00AFE114 = 0;                     /* the covering's drawing order (the two actors' middle) */
int g_oogamiHissatsuPicture = 0;        /* the lightning's picture (the attack's image 0) */
int D_00AFE11C = 0;                     /* Oogami's drawing order before the covering */
char g_oogamiHissatsuEnd = 0;           /* set: the finishing move's effect ends */
int D_00AFE124 = 0;                     /* the covering's motion a frame: z */
int g_oogamiInazumaCount = 0;           /* the lightnings started */
int g_oogamiHissatsuDone = 0;           /* set by the finishing move's task when it is over */
int D_00AFE130 = 0;                     /* Oogami's position before the covering: z, x, y */
int D_00AFE134 = 0;
int D_00AFE138 = 0;
int D_00AFE13C = 0;                     /* Oogami's sprite's flip before the covering */
int D_00AFE140 = 0;                     /* the covering's motion so far: z, y, x */
int D_00AFE144 = 0;
int D_00AFE148 = 0;
int D_00AFE14C = 0;                     /* the ally's position: z, x, y */
int D_00AFE150 = 0;
int D_00AFE154 = 0;
int g_oogamiHissatsuZanzouCount = 0;    /* the finishing move's afterimages started */
int g_oogamiInazumaStart = 0;           /* when the lightning started (ms) */
int D_00AFE160 = 0; /* (nothing refers to it by its address) */
int D_00AFE164 = 0;                     /* the covering's motion a frame: y */
int g_oogamiNormalStart = 0;            /* when the normal's wait started (ms) */
int g_oogamiHitmarkCount = 0;           /* the hit marks started */
int D_00AFE170 = 0;                     /* the covering's motion a frame: x */
int D_00AFE174[3] = {0}; /* (nothing refers to it by its address) */

/* A petal's task's data ("SakuraSpecial::Hanabira%d", 0x3C bytes). */
struct SakuraPetalData {
    SlgAnime* sprite;                  /* +0x00 */
    int time;                           /* +0x04 when its motion started (ms) */
    SlgPoint vel;                       /* +0x08 falling: x its sway's offset, y its speed; blown: a frame */
    SlgPoint accel;                     /* +0x10 falling: x its sway's width (2-8); blown: a frame */
    SlgPoint start;                     /* +0x18 where its motion started */
    SlgPoint startVel;                  /* +0x20 */
    SlgPoint scale;                     /* +0x28 16.16 */
    short turn;                         /* +0x30 added to its angle (0x80 once blown) */
    short sway;                         /* +0x32 its sway's angle (of 512) */
    short angle;                        /* +0x34 the way it points */
    short pad_36;                       /* +0x36 */
    short startSway;                    /* +0x38 */
    short pad_3A;                       /* +0x3A */
};
LAYOUT_CHECK(SakuraPetalData, sizeof(SakuraPetalData) == 0x3C && OFFSET_IS(SakuraPetalData, scale, 0x28) &&
             OFFSET_IS(SakuraPetalData, startSway, 0x38));


int GetGameTime(...), SlgPlayAnime(...), IsAnimeFinished(...), EndAnimeVar(...), SlgEndAnimeDataTask(...), SlgMoveAnime(...), SlgScaleAnime(...), SlgFxMul(...), SetAnimeFrame(...), SetAnimeLoop(...), SlgStartAnimeDataTask(...);

/* Sakura's attack: by the attack's kind (g_sakuraAttacks). */
void SakuraAttack(SlgActor* actor, SlgPoint* target)
{
  g_sakuraAttacks[actor->unit.attackKind](actor, target);
}

void SakuraStartCritical(SlgActor*, SlgPoint*);
void SakuraStartNormal(SlgActor*, SlgPoint*);
/* The normal and critical attacks (and kind 3's), by the step: the animation made (0), its parts started (1), until
   they end (2), 30 frames (3). */
void SakuraNormalAttack(SlgActor* actor, SlgPoint* target) {
 SlgAttackAnime* SlgNewAttackFx(SlgActor*);
 void SlgFreeAnimes(SlgAnime**,int); void SlgFreeAttackFx(SlgAttackAnime*); void SlgSetActorState(SlgActor*,int); short SlgCountFxParts(SlgPoint*,SlgAttackAnime*);

 int now=GetGameTime();
 int elapsed=now>=g_sakuraStart ? now-g_sakuraStart : now-g_sakuraStart;
 int frames=elapsed*60/1000;
 switch(actor->step) {
 case 0: g_sakuraAnime=SlgNewAttackFx(actor); if(g_sakuraAnime) ++actor->step; break;
 case 1: if(actor->unit.attackKind==ATTACK_CRITICAL) SakuraStartCritical(actor,target); else SakuraStartNormal(actor,target); ++actor->step;
 case 2: if(SlgCountFxParts(target,g_sakuraAnime)==0) { g_sakuraAnime->wait=30; g_sakuraStart=now; ++actor->step; } break;
 case 3: if(g_sakuraAnime->wait<=frames) { SlgFreeAnimes(g_sakuraAnime->parts,g_sakuraAnime->partCount); SlgFreeAttackFx(g_sakuraAnime); ++actor->step; SlgSetActorState(actor,7); } break;
 }
}

/* The critical's five parts (the first one's animation drawn plain). */
void SakuraStartCritical(SlgActor *actor, SlgPoint*){void SlgNewAnimes(SlgAnime**,SlgAnime*,int);void SlgStartFxParts(SlgAnime**,char*,short,unsigned char,SlgAttackAnime*,int);void SetAnimeLoop(int,int);void SlgPlayAnimeOnce(int*);SlgNewAnimes(g_sakuraAnime->parts,actor->anime,5);g_sakuraAnime->partCount=5;SlgStartFxParts(g_sakuraAnime->parts,g_sakuraCriticalParts,5,actor->facing,g_sakuraAnime,4);
g_sakuraAnime->parts[4]->flags=1;g_sakuraAnime->parts[3]->flags=1;g_sakuraAnime->parts[2]->flags=1;g_sakuraAnime->parts[1]->flags=1;
SetAnimeLoop(g_sakuraAnime->parts[1]->handle,0);
SlgPlayAnimeOnce(&g_sakuraAnime->parts[2]->handle);SlgPlayAnimeOnce(&g_sakuraAnime->parts[3]->handle);SlgPlayAnimeOnce(&g_sakuraAnime->parts[4]->handle);}

/* The normal's three parts (kind 3's two). */
void SakuraStartNormal(SlgActor *actor, SlgPoint*){void SlgNewAnimes(SlgAnime**,SlgAnime*,int);void SlgStartFxParts(SlgAnime**,char*,short,unsigned char,SlgAttackAnime*,int);void SetAnimeLoop(int,int);void SlgPlayAnimeOnce(int*);short n;if(actor->unit.attackKind!=3){n=3;g_sakuraAnime->partCount=n;}else{n=2;g_sakuraAnime->partCount=n;}SlgNewAnimes(g_sakuraAnime->parts,actor->anime,n);SlgStartFxParts(g_sakuraAnime->parts,g_sakuraNormalParts,n,actor->facing,g_sakuraAnime,4);g_sakuraAnime->parts[1]->flags=1;SetAnimeLoop(g_sakuraAnime->parts[1]->handle,0);if(n!=2){g_sakuraAnime->parts[2]->flags=1;SlgPlayAnimeOnce(&g_sakuraAnime->parts[2]->handle);}}


/* Sakura's special, by its step: loaded (0), Sakura's parts and the first petal (1), the screen's steps
   (SakuraSpecialScreen) with the petals: her effects (2), the petals blown (3), the wave at her place (4), the wave
   running along her facing, hitting the targets on its tiles (5), slowing and shrinking at a change of level (6),
   until 30 frames have passed (7). (The anime's field_18/field_1C: the wave's speed; field_20: its slowing; field_8D
   the petals' signal: 1 blown, 2 gone.) */
void SakuraSpecialAttack(SlgActor* actor, SlgPoint* target)
{
  SlgAttackAnime* SlgNewAttackFx(SlgActor*);
  int SlgSaveAndShowPlane(...),SakuraSpecialMakePictures(...),SlgPickAttackVoice(...),SlgPlayAttackVoice(...),PauseAnime(...),SlgRand27(...),SakuraSpecialScreen(...),SakuraSpecialPetals(...),SlgPlayAnimeOnce(...),SlgRestorePlanes(...),GetAnimeNumber(...),SetAnimeAlpha(...),SlgRaiseByCellHeight(...),SlgCellAt(...),SlgScrollTo(...),SlgScrollStep(...),SlgMapToScreen(...),SlgIsOnMap(...),func_004739C0(...),SlgFindDamageMember(...),SlgFreeAnimes(...),SlgFreeAttackFx(...),func_0046BBA0(...),SlgSetActorState(...);
  void SlgNewAnimes(SlgAnime**,SlgAnime*,int);
  void SakuraPetal(SlgTask*);
  int SlgStartUnitAutoPtnChg(int,int*,short,int,SlgActor*,int,int);
  int SlgStartFxParts(SlgAnime**,char*,int,char,SlgAttackAnime*,int);
  int SlgHideDamageMembers(short);
  int SlgShowDamageMembers(short);


  int now,frames,r,i;
  SlgPoint loc;
  char name[256];

  now = GetGameTime();
  frames = (now>=g_sakuraSpecialStart?now-g_sakuraSpecialStart:now-g_sakuraSpecialStart)*0x3c/1000;
  switch(actor->step) {
  case 0:
    g_sakuraAnime = SlgNewAttackFx(actor);
    if (g_sakuraAnime != 0) {
      SlgSaveAndShowPlane(4,2);
      SakuraSpecialMakePictures(actor);
      SlgPickAttackVoice(actor);
      SlgPlayAttackVoice();
      actor->step = actor->step + 1;
      return;
    }
    break;
  case 1:
    SlgHideDamageMembers(g_slgDamageCount);
    SlgNewAnimes(g_sakuraAnime->parts,actor->anime,4);
    g_sakuraAnime->partCount = 4;
    loc.x = 0;
    loc.y = 0;
    *(SlgPoint *)&g_sakuraAnime->parts[3]->x = loc;
    *(SlgPoint *)&g_sakuraAnime->parts[2]->x = *(SlgPoint *)&g_sakuraAnime->parts[3]->x;
    *(SlgPoint *)&g_sakuraAnime->parts[1]->x = *(SlgPoint *)&g_sakuraAnime->parts[2]->x;
    *(SlgPoint *)&g_sakuraAnime->parts[0]->x = *(SlgPoint *)&g_sakuraAnime->parts[1]->x;
    g_sakuraAnime->parts[3]->flags = 1;
    g_sakuraAnime->parts[2]->flags = 1;
    g_sakuraAnime->parts[1]->flags = 1;
    g_sakuraAnime->parts[0]->flags = 1;
    g_sakuraAnime->parts[0]->handle = SlgPlayAnime(g_sakuraAnime->images,0,g_sakuraAnime->parts[0],4);
    PauseAnime(g_sakuraAnime->parts[0]->handle,1);
    g_sakuraAnime->field_9E = (SlgRand27() & 1) ? 1 : -1;
    *(unsigned short *)&g_sakuraAnime->field_96 = 1;
    g_sakuraPetalCount = 0;
    wsprintfA(name,"SakuraSpecial::Hanabira%d",0);
    SlgStartAnimeDataTask(SakuraPetal,0x3c,name);
    g_sakuraPetalCount = g_sakuraPetalCount + 1;
    g_sakuraPetalStart = now;
    SakuraSpecialScreen(actor);
    actor->step = actor->step + 1;
    return;
  case 2:
    SakuraSpecialPetals(now);
    if (SakuraSpecialScreen(actor) != 0) {
      PauseAnime(g_sakuraAnime->parts[0]->handle,0);
      g_sakuraAnime->parts[1]->handle = SlgPlayAnime(g_sakuraAnime->images2,0,g_sakuraAnime->parts[1],4);
      g_sakuraAnime->parts[2]->handle = SlgPlayAnime(g_sakuraAnime->images2,1,g_sakuraAnime->parts[2],4);
      g_sakuraAnime->parts[3]->handle = SlgPlayAnime(g_sakuraAnime->images2,4,g_sakuraAnime->parts[3],4);
      SlgPlayAnimeOnce(&g_sakuraAnime->parts[2]->handle);
      SlgPlayAnimeOnce(&g_sakuraAnime->parts[3]->handle);
      actor->step = actor->step + 1;
      return;
    }
    break;
  case 3:
    SakuraSpecialPetals(now);
    if (SakuraSpecialScreen(actor) != 0) {
      g_sakuraAnime->field_8D = 1;
      actor->step = actor->step + 1;
      return;
    }
    break;
  case 4:
    SakuraSpecialPetals(now);
    if (SakuraSpecialScreen(actor) != 0) {
      SlgRestorePlanes();
      EndAnimeVar(&g_sakuraAnime->parts[0]->handle);
      EndAnimeVar(&g_sakuraAnime->parts[1]->handle);
      EndAnimeVar(&g_sakuraAnime->parts[2]->handle);
      EndAnimeVar(&g_sakuraAnime->parts[3]->handle);
      g_sakuraAnime->parts[1]->flags = 0;
      *(unsigned short *)&g_sakuraAnime->parts[1]->depth = 0xfbb6;
      SlgStartFxParts(g_sakuraAnime->parts,g_sakuraSpecialEndParts,2,actor->facing,g_sakuraAnime,4);
      SetAnimeAlpha(g_sakuraAnime->images2,GetAnimeNumber(g_sakuraAnime->parts[1]->handle),0x10100);
      switch(actor->facing) {
      case FACING_DOWN_RIGHT:
        g_sakuraAnime->field_18 = 0xc0000;
        g_sakuraAnime->field_1C = 0x60000;
        break;
      case FACING_DOWN_LEFT:
        g_sakuraAnime->field_18 = 0xfff40000;
        g_sakuraAnime->field_1C = 0x60000;
        break;
      case FACING_UP_RIGHT:
        g_sakuraAnime->field_18 = 0xc0000;
        g_sakuraAnime->field_1C = 0xfffa0000;
        break;
      case FACING_UP_LEFT:
        g_sakuraAnime->field_18 = 0xfff40000;
        g_sakuraAnime->field_1C = 0xfffa0000;
      }
      SlgRaiseByCellHeight(&g_sakuraAnime->parts[1]->x,&actor->x);
      g_sakuraAnime->target = *(SlgPoint *)&actor->x;
      g_sakuraWaveTargetStart = g_sakuraAnime->target;
      g_sakuraWaveStart = *(SlgPoint *)&g_sakuraAnime->parts[1]->x;
      g_sakuraSpecialStart = now;
      g_sakuraWaveCell = SlgCellAt(&g_sakuraAnime->target,0);
      SlgShowDamageMembers(g_slgDamageCount);
      g_sakuraAnime->field_8D = 2;
      SlgScrollTo(&g_sakuraAnime->parts[1]->x,0);
      SlgScrollStep(&g_slgState);
      actor->step = actor->step + 1;
      return;
    }
    break;
  case 5:
    SlgMoveAnime(g_sakuraAnime->parts[0]->handle,target);
    SlgScrollTo(&g_sakuraAnime->parts[1]->x,0);
    SlgScrollStep(&g_slgState);
    g_sakuraAnime->target.x = g_sakuraAnime->field_18 * frames + g_sakuraWaveTargetStart.x;
    g_sakuraAnime->target.y = g_sakuraAnime->field_1C * frames + g_sakuraWaveTargetStart.y;
    g_sakuraAnime->parts[1]->x = g_sakuraAnime->field_18 * frames + g_sakuraWaveStart.x;
    g_sakuraAnime->parts[1]->y = g_sakuraAnime->field_1C * frames + g_sakuraWaveStart.y;
    SlgMapToScreen((int*)&loc,&g_sakuraAnime->parts[1]->x);
    SlgMoveAnime(g_sakuraAnime->parts[1]->handle,(int*)&loc);
    r = SlgIsOnMap(&g_sakuraAnime->target);
    if (r != 0) {
    r = func_004739C0(&g_sakuraAnime->field_88,&g_sakuraAnime->target);
    if ((short)r >= 0) { short k = SlgFindDamageMember(r); if (k >= 0) {
      SlgStartUnitAutoPtnChg(3,&g_slgState.actors[g_slgDamageMembers[k]].x,(short)(g_sakuraAnime->parts[1]->depth - 1),0,actor,8,4);
      *(unsigned int *)((unsigned char*)&D_00AE5294 + g_slgDamageMembers[k] * 0xd4) |= 4;   /* (the target's flags, 4: hit) */
    }}
    r = SlgCellAt(&g_sakuraAnime->target,0);
    if (r != g_sakuraWaveCell) {
      if ((((g_sakuraWaveCell ^ r) & 0x1f) == 0) && ((r & 0xfffcffe0) == 0)) {
        g_sakuraWaveCell = r;
        return;
      }
      g_sakuraWaveScale.x = g_sakuraWaveScale.y = 0x10000;
      g_sakuraWaveScaleSpeed.x = g_sakuraWaveScaleSpeed.y = 0xfffff334;
      g_sakuraWaveScaleStart = g_sakuraWaveScale;
      g_sakuraAnime->field_20[0] = g_sakuraAnime->field_18 / -20;
      g_sakuraAnime->field_20[1] = g_sakuraAnime->field_1C / -20;
      *(unsigned short *)&g_sakuraAnime->wait = 0x14;
      g_sakuraWaveStart = *(SlgPoint *)&g_sakuraAnime->parts[1]->x;
      g_sakuraWaveStartVel.x = g_sakuraAnime->field_18;
      g_sakuraWaveStartVel.y = g_sakuraAnime->field_1C;
      g_sakuraSpecialStart = now;
      g_sakuraAnime->field_8D = 0;
      actor->step = actor->step + 1;
      return;
    }
    } else {
      g_sakuraWaveStart = *(SlgPoint *)&g_sakuraAnime->parts[1]->x;
      g_sakuraSpecialStart = now;
      *(unsigned short *)&g_sakuraAnime->wait = 0x1e;
      g_sakuraAnime->field_8D = 1;
      actor->step = 7;
      return;
    }
    break;
  case 6:
    SlgMoveAnime(g_sakuraAnime->parts[0]->handle,target);
    g_sakuraWaveScale.x = g_sakuraWaveScaleSpeed.x * frames + g_sakuraWaveScaleStart.x;
    g_sakuraWaveScale.y = g_sakuraWaveScaleSpeed.y * frames + g_sakuraWaveScaleStart.y;
    *(SlgPoint *)&g_sakuraAnime->parts[1]->x = g_sakuraWaveStart;
    *(SlgPoint *)&g_sakuraAnime->field_18 = g_sakuraWaveStartVel;
    for (i = frames; i > 0; i--) {
      g_sakuraAnime->field_18 += g_sakuraAnime->field_20[0];
      g_sakuraAnime->parts[1]->x += g_sakuraAnime->field_18;
      g_sakuraAnime->field_1C += g_sakuraAnime->field_20[1];
      g_sakuraAnime->parts[1]->y += g_sakuraAnime->field_1C;
    }
    SlgMapToScreen((int*)&loc,&g_sakuraAnime->parts[1]->x);
    if (g_sakuraAnime->wait <= frames) {
      g_sakuraWaveScale.y = 0;
      g_sakuraWaveScale.x = 0;
      g_sakuraWaveStart = *(SlgPoint *)&g_sakuraAnime->parts[1]->x;
      *(unsigned short *)&g_sakuraAnime->wait = 0x1e;
      g_sakuraSpecialStart = now;
      actor->step = actor->step + 1;
    }
    SlgMoveAnime(g_sakuraAnime->parts[1]->handle,(int*)&loc);
    SlgScaleAnime(g_sakuraAnime->parts[1]->handle,&g_sakuraWaveScale.x);
    return;
  default:
    SlgMoveAnime(g_sakuraAnime->parts[0]->handle,target);
    if (g_sakuraAnime->field_8D != 0) {
      g_sakuraAnime->parts[1]->x = g_sakuraAnime->field_18 * frames + g_sakuraWaveStart.x;
      g_sakuraAnime->parts[1]->y = g_sakuraAnime->field_1C * frames + g_sakuraWaveStart.y;
      SlgMapToScreen((int*)&loc,&g_sakuraAnime->parts[1]->x);
      SlgMoveAnime(g_sakuraAnime->parts[1]->handle,(int*)&loc);
    }
    if (g_sakuraAnime->wait <= frames) {
      SlgFreeAnimes(g_sakuraAnime->parts,g_sakuraAnime->partCount);
      SlgFreeAttackFx(g_sakuraAnime);
      func_0046BBA0();
      SlgSetActorState(actor,7);
    }
  }
  return;
}

/* Makes the special's pictures by surface 12: Sakura's (the attack's image 0, 96 by 144, drawn), and the three
   cut-ins (its images 1-3, 160 by 80, drawn half transparent). */
void SakuraSpecialMakePictures(SlgActor* actor)
{
  int SlgLoadAttackBgRect(SlgActor*,int,int,RECT*);
  int GetSurface(...);
  int NewSpriteFromSurface(...);
  int SlgPutSprite(...);
  int SetSpriteAlpha(...);



  RECT rect;
  int i;
  g_sakuraPicture = 0;
  g_sakuraPictureShown = 0;
  if (SlgLoadAttackBgRect(actor, 0, 0xc, &rect)) {
    g_sakuraPicture = NewSpriteFromSurface(0x60, 0x90, GetSurface(0xc), &rect, 0);
    g_sakuraPictureShown = SlgPutSprite(&D_0053C950, g_sakuraPicture, 0, 0, 4, 1, 0x1ff, 0);
  }
  for (i = 0; i < 3; i++) {
    g_sakuraCutins[i] = 0;
    if (SlgLoadAttackBgRect(actor, i + 1, 0xc, &rect)) {
      g_sakuraCutins[i] = NewSpriteFromSurface(0xa0, 0x50, GetSurface(0xc), &rect, 0);
      SetSpriteAlpha(g_sakuraCutins[i], 0x10080);
    }
  }
}

/* Starts a petal every 12 frames (the anime's field_96: the petals due). */
void SakuraSpecialPetals(int now) {
SlgTask* SlgStartAnimeDataTask(void (*)(SlgTask*),int,const char*);void SakuraPetal(SlgTask*);
char buffer[256];
g_sakuraAnime->field_96=((now-g_sakuraPetalStart)*60/1000)/12;
if(g_sakuraAnime->field_96>g_sakuraPetalCount){g_sakuraPetalCount=*(volatile short*)&g_sakuraAnime->field_96;wsprintfA(buffer,((char*)&"SakuraSpecial::Hanabira%d"),g_sakuraPetalCount);SlgStartAnimeDataTask(SakuraPetal,60,buffer);}
}

/* The screen's part of the special, by its step (the anime's field_8C): the fade (0-1: 30 frames), the cut-ins
   (2: 60 frames), Sakura's picture fading out (3: 60 frames), until her first part's frame 12 (4: the cut-ins
   gone), 30 frames then a fade (5), 30 frames and the fade back (6), 30 frames (7). 1 when steps 1, 4, 6 and 7 end.
   (The anime's pattern: 62 counted down in step 2.) */
int SakuraSpecialScreen(){
void SakuraSpecialDrawCutin(int);


int SlgFadeFromBlack(...),SlgIsFadeDone(...),SetRedraw(...),FreeSpriteVar(...),RemoveSprBufVar(...),GetAnimeHandleFrame(...),SlgSetAnimeAlpha(...),SlgFadeToBlack(...),func_0046BBA0(...);
void SetSpriteAlpha(...);
int now=GetGameTime();int t=(now>=g_sakuraScreenStart?now-g_sakuraScreenStart:now-g_sakuraScreenStart)*60/1000;
switch(g_sakuraAnime->field_8C){
case 0:g_slgFlags&=0xfff9;g_sakuraScreenStart=now;SlgFadeFromBlack(30);g_sakuraAnime->wait=30;g_sakuraAnime->pattern=62;g_sakuraAnime->field_9C=0;++g_sakuraAnime->field_8C;break;
case 1:if(SlgIsFadeDone()){g_sakuraScreenStart=now;g_sakuraCutinStart=now;g_sakuraCutinShown=0;g_sakuraAnime->wait=60;++g_sakuraAnime->field_8C;return 1;
}break;
case 2:SakuraSpecialDrawCutin(g_sakuraCutinStart);if(g_sakuraAnime->pattern>0)--g_sakuraAnime->pattern;if(g_sakuraAnime->wait<=t){g_sakuraScreenStart=now;g_sakuraAnime->wait=60;++g_sakuraAnime->field_8C;}break;
case 3:{int n=g_sakuraAnime->wait;if(t<n){SetSpriteAlpha(g_sakuraPicture,((n-t)*256)/n);SetRedraw(4,1);}SakuraSpecialDrawCutin(g_sakuraCutinStart);if(g_sakuraAnime->wait<=t){RemoveSprBufVar(&g_sakuraPictureShown);FreeSpriteVar(&g_sakuraPicture);g_sakuraScreenStart=now;g_sakuraAnime->wait=40;++g_sakuraAnime->field_8C;}break;}
case 4:if((unsigned)GetAnimeHandleFrame(g_sakuraAnime->parts[0]->handle)>=12){RemoveSprBufVar(&g_sakuraCutinShown);for(int*p=g_sakuraCutins;(int)p<(int)&g_sakuraSpecialStart;++p)FreeSpriteVar(p);SlgSetAnimeAlpha(g_sakuraAnime->parts[0],0x30040);g_sakuraScreenStart=now;g_sakuraAnime->wait=30;++g_sakuraAnime->field_8C;return 1;}SakuraSpecialDrawCutin(g_sakuraCutinStart);break;
case 5:if(g_sakuraAnime->wait<=t){SlgFadeToBlack(30);g_sakuraScreenStart=now;g_sakuraAnime->wait=30;++g_sakuraAnime->field_8C;}break;
case 6:if(g_sakuraAnime->wait<=t){*(unsigned char*)&g_slgFlags|=6;func_0046BBA0();SlgFadeFromBlack(30);g_sakuraScreenStart=now;g_sakuraAnime->wait=30;++g_sakuraAnime->field_8C;return 1;}break;
case 7:if(g_sakuraAnime->wait<=t){++g_sakuraAnime->field_8C;return 1;}break;
default:return 1;
}
return 0;
}




/* Draws the cut-in of the moment (one a frame, in turn). */
void SakuraSpecialDrawCutin(int start)
{
  int RemoveSprBufVar(...);
  int SlgPutSprite(...);
  int t = GetGameTime();
  int elapsed = t >= start ? t - start : t - start;
  RemoveSprBufVar(&g_sakuraCutinShown);
  g_sakuraCutinShown = SlgPutSprite(((char*)&D_0053C950),g_sakuraCutins[(elapsed * 60 / 1000) % 3],0,0,4,1,0xfffffa00,0);
}

void OogamiHissatsu(SlgActor*,SlgPoint*);
void OogamiCritical(SlgActor*,SlgPoint*);
void OogamiNormal(SlgActor*,SlgPoint*);
/* A petal, by its step: from a random place over the screen's top, on the side opposite the last one's (0), falling
   and swaying (1) until blown (field_8D 1: 2), spinning faster, wrapping round the screen, until the special's end
   (field_8D 2). */
void SakuraPetal(SlgTask* task)
{

  int SlgRand27(...);
  int SlgCos(...), SlgIsOnScreen(...), SlgAtan2(...), SlgRotateAnime(...);
  if (g_sakuraAnime->field_8D == 2) {
    EndAnimeVar(&((SakuraPetalData*)task->data[0])->sprite->handle);
    SlgEndAnimeDataTask(task);
    return;
  }
  SakuraPetalData *w = (SakuraPetalData*)task->data[0];
  SlgAnime *o = w->sprite;
  unsigned int now = GetGameTime();
  u32 n = (now >= (unsigned int)w->time ? now - w->time : now - w->time) * 60 / 1000;
  switch (task->state) {
  case 0: {
    o->depth = g_sakuraAnime->parts[0]->depth - 1;
    g_sakuraAnime->field_9E = -g_sakuraAnime->field_9E;
    o->x = (SlgRand27() & 0xff) * g_sakuraAnime->field_9E << 16;
    o->y = 0xff000000;
    o->flags = 0;
    w->turn = 0;
    short r = SlgRand27();
    w->sway = r;
    w->startSway = r;
    w->vel.x = 0;
    w->angle = 0;
    w->vel.y = (SlgRand27() & 0x1ffff) * 2 + 0x30000;
    int t = (SlgRand27() & 0xffff) + 0x8000;
    w->scale.y = t;
    w->scale.x = t;
    w->accel.x = (SlgRand27() & 3) * 2 + 2;
    w->start = *(SlgPoint *)&o->x;
    w->startVel = w->vel;
    o->handle = SlgPlayAnime(g_sakuraAnime->images2, 2, o, 4);
    SlgScaleAnime(o->handle, &w->scale);
    w->time = now;
    task->state++;
    break;
  }
  case 1:
    o->x = w->start.x;
    o->y = n * w->vel.y + w->start.y;
    w->sway = w->startSway;
    for (; n > 0; n--) {
      w->sway += 0x10;
      w->vel.x = (SlgCos(*(unsigned short *)&w->sway & 0x1ff) << 4) * w->accel.x;
    }
    o->x += w->vel.x;
    if (!SlgIsOnScreen((short)(o->x >> 16), (short)(o->y >> 16))) {
      EndAnimeVar(&o->handle);
      SlgEndAnimeDataTask(task);
      return;
    }
    if (g_sakuraAnime->field_8D == 1) {
      w->start = *(SlgPoint *)&o->x;
      w->startVel = w->vel;
      w->accel.x = 0x4000;
      w->accel.y = 0x4000;
      w->turn = 0x80;
      w->time = now;
      task->state++;
    }
    w->angle = SlgAtan2((short)((w->vel.y + 0x10000) >> 16), (short)((w->vel.x + 0x10000) >> 16));
    break;
  case 2:
    *(SlgPoint *)&o->x = w->start;
    w->vel = w->startVel;
    for (; n > 0; n--) {
      w->vel.x += w->accel.x;
      o->x += w->vel.x;
      w->vel.y += w->accel.y;
      o->y += w->vel.y;
      if (w->accel.x != 0 && w->vel.x + 0x4000 > 0x200000) { w->vel.x = 0x200000; w->accel.x = 0; }
      if (w->accel.y != 0 && w->vel.y + 0x4000 > 0x200000) { w->vel.y = 0x200000; w->accel.y = 0; }
      if (o->x > 0x1680000) o->x = 0xfe980000;
      if (o->y > 0x1000000) o->y = 0xff000000;
    }
    w->angle = SlgAtan2((short)((w->vel.y + 0x10000) >> 16), (short)((w->vel.x + 0x10000) >> 16)) + w->turn;
    break;
  }
  SlgMoveAnime(o->handle, &o->x);
  SlgRotateAnime(o->handle, w->angle);
}

/* ---- Oogami's attacks ---- */

/* The state of the finishing move's tasks (0x24 bytes, in their SlgTask::sprite: their data is their sprite). */
struct OogamiHissatsuState {
    signed char step;                   /* +0x00 the main task's (OogamiHissatsuHontaiRun) */
    char field_01;                      /* +0x01 */
    char pad_02[2];                     /* +0x02 */
    SlgPoint scroll;                    /* +0x04 the map's scroll (16.16; g_slgState.scrollX's) */
    SlgPoint scrollVel;                 /* +0x0C a frame */
    unsigned zanzou;                    /* +0x14 the afterimages started */
    int anime;                          /* +0x18 Oogami's animation */
    SlgPoint start;                     /* +0x1C where the scroll or the dash started */
};
LAYOUT_CHECK(OogamiHissatsuState, sizeof(OogamiHissatsuState) == 0x24 && OFFSET_IS(OogamiHissatsuState, anime, 0x18));

int OogamiStartAttack(SlgActor*, SlgPoint*);
int SlgSkipAttack(...);
/* Oogami's attack: the start (OogamiStartAttack, or SlgSkipAttack if it fails), then the attack's own every frame. */
void OogamiAttack(SlgActor* actor, SlgPoint* target)
{
    if (actor->step == 0) {
        if (OogamiStartAttack(actor, target) == 1) {
            actor->step += 1;
            return;
        }
        SlgSkipAttack(actor);
        return;
    }
    if (g_oogamiFrame) g_oogamiFrame(actor, target);
}

/* Starts an attack: the members found; the finishing move (kind 1: image sets 7 and 8, its pictures) or the
   critical or the normal (image sets 5 and 6). 0 if an image set is missing. */
int OogamiStartAttack(SlgActor* actor, SlgPoint* target) {
int OogamiFindMembers(...),SlgFindDamageMembers(...),SlgLoadUnitImages(...),SlgSaveAndShowPlane(...),OogamiHissatsuLoad(...),SlgPickAttackVoice(...),SlgPlayAttackVoice(...),SlgReleaseImages(...);


OogamiFindMembers();SlgFindDamageMembers();
if(actor->unit.attackKind==ATTACK_SPECIAL){
g_oogamiImages=SlgLoadUnitImages(actor->unitType,7);
g_oogamiImages2=SlgLoadUnitImages(actor->unitType,8);
if(!g_oogamiImages||!g_oogamiImages2)goto fail;
SlgSaveAndShowPlane(4,3);OogamiHissatsuLoad(actor,target);SlgPickAttackVoice(actor);SlgPlayAttackVoice();
g_oogamiFrame=OogamiHissatsu;
}else{
g_oogamiImages=SlgLoadUnitImages(actor->unitType,5);
g_oogamiImages2=SlgLoadUnitImages(actor->unitType,6);
if(!g_oogamiImages||!g_oogamiImages2)goto fail;
char mode=actor->unit.attackKind;
g_oogamiFrame=OogamiCritical;
if(mode!=ATTACK_CRITICAL)g_oogamiFrame=OogamiNormal;
}
g_oogamiSprite=actor->anime;g_oogamiActor=actor;D_00AFE071=0;*(char*)&g_oogamiStep=0;g_oogamiZanzouCount=0;return 1;
fail:SlgReleaseImages(&g_oogamiImages);SlgReleaseImages(&g_oogamiImages2);return 0;
}

/* Finds the members (the actors whose flags have bit 1) for g_oogamiMembers. */
void OogamiFindMembers(void)
{

  int i = 0;
  unsigned char *p = D_00AE5294;   /* (g_slgState.actors[0].flags, to the actors' end) */
  (*(volatile char*)&g_oogamiMembers.count) = 0;
  do {
    if (*p & 1) {
      g_oogamiMembers.list[(*(volatile char*)&g_oogamiMembers.count)] = i;
      (*(volatile char*)&g_oogamiMembers.count)++;
    }
    p += 0xd4;
    i++;
  } while ((int)p < (int)&g_slgState.actors[64].flags);   /* (the actors' end) */
}

/* The normal attack, by its step (read as a dword's low byte, as the game's): the parts started (0), until they end
   (1), 20 frames (3). */
void OogamiNormal(SlgActor* actor, SlgPoint* target)
{
  short OogamiPartsLeft(...);
  void OogamiStartNormal(SlgActor*,SlgPoint*);
  void OogamiEndAttack(SlgActor*,SlgPoint*);


  int now;
  int elapsed;

  now = GetGameTime();
  elapsed = (now >= g_oogamiNormalStart) ? now - g_oogamiNormalStart : now - g_oogamiNormalStart;
  switch ((*(unsigned int*)&g_oogamiStep) & 0xff) {
  case 0:
    OogamiStartNormal(actor, target);
    *(char *)&g_oogamiStep = 1;
    break;
  case 1:
    if (OogamiPartsLeft() <= 0) {
      g_oogamiNormalStart = now;
      *(char *)&g_oogamiStep = 3;
    }
    break;
  case 3:
    if (elapsed * 60 / 1000 >= 20) {
      OogamiEndAttack(actor, target);
    }
    break;
  }
  return;
}

/* The parts whose animations are not over (the first one counts as over once its animation is; the others with
   state bit 1 never count). */
short OogamiPartsLeft(void)
{
    int IsAnimeFinished(int);


    short n = g_oogamiPartCount;
    short r = n;
    if (IsAnimeFinished(g_oogamiParts[0]->handle)) {
        r = n - 1;
        g_oogamiParts[0]->userState |= 0x80;
    }
    int total = n;
    if (total > 1) {
        SlgAnime** p = &g_oogamiParts[1];
        int count = total - 1;
        do {
            unsigned char f = (*p)->userState;
            if (!(f & 1)) {
                if (f & 0x80) --r;
                else if (IsAnimeFinished((*p)->handle))
                    (*p)->userState |= 0x80;
            }
            ++p;
        } while (--count);
    }
    return r;
}

/* The normal's three parts at Oogami, their animations by his facing. */
void OogamiStartNormal(SlgActor* actor,SlgPoint* target){
void SlgNewAnimes(SlgAnime**,SlgAnime*,int);int SlgPlayAnimeFlip(int,int,SlgAnime*,int,int);void SlgPlayAnimeOnce(int*);


int flags; int one; int v[8];
g_oogamiPartCount=3;SlgNewAnimes(g_oogamiParts,actor->anime,3);
one=1; g_oogamiParts[1]->userState = 2 | g_oogamiParts[1]->userState;
int i; for(i=0;i<g_oogamiPartCount;++i){ SlgAnime **v=&g_oogamiParts[i];

(*v)->flags=one;
*(SlgPoint*)&(*v)->x=*target;
}
flags=0; switch(actor->facing){case FACING_DOWN_LEFT:flags=16;case FACING_DOWN_RIGHT:v[0]=0;v[1]=0;v[2]=6;break;case FACING_UP_LEFT:flags=16;case FACING_UP_RIGHT:v[0]=one;v[2]=7;v[1]=one;break;}

g_oogamiParts[0]->handle=SlgPlayAnimeFlip(g_oogamiImages,v[0],g_oogamiParts[0],4,flags);
g_oogamiParts[1]->handle=SlgPlayAnimeFlip(g_oogamiImages2,v[1],g_oogamiParts[1],4,flags);
g_oogamiParts[2]->handle=SlgPlayAnimeFlip(g_oogamiImages2,v[2],g_oogamiParts[2],4,flags);
SlgPlayAnimeOnce(&g_oogamiParts[2]->handle);
}

/* The attack's end: its parts and image sets freed. */
void OogamiEndAttack(SlgActor* actor, SlgPoint*)
{
  void SlgFreeAnimes(SlgAnime**,int);


  void SlgReleaseImages(int*);


  void SlgSetActorState(SlgActor*,int);
  SlgFreeAnimes(g_oogamiParts,g_oogamiPartCount);
  SlgReleaseImages(&g_oogamiImages);
  SlgReleaseImages(&g_oogamiImages2);
  SlgSetActorState(actor,7);
}

/* The critical, by its step: as the normal's, with five parts. */
void OogamiCritical(SlgActor* actor, SlgPoint* target)
{
  short OogamiPartsLeft(...);
  void OogamiStartCritical(SlgActor*,SlgPoint*);
  void OogamiEndAttack(SlgActor*,SlgPoint*);


  int now;
  int elapsed;

  now = GetGameTime();
  elapsed = (now >= g_oogamiCriticalStart) ? now - g_oogamiCriticalStart : now - g_oogamiCriticalStart;
  switch ((*(unsigned int*)&g_oogamiStep) & 0xff) {
  case 0:
    OogamiStartCritical(actor, target);
    *(char *)&g_oogamiStep = 1;
    break;
  case 1:
    if (OogamiPartsLeft() <= 0) {
      g_oogamiCriticalStart = now;
      *(char *)&g_oogamiStep = 3;
    }
    break;
  case 3:
    if (elapsed * 60 / 1000 >= 20) {
      OogamiEndAttack(actor, target);
    }
    break;
  }
  return;
}

/* The critical's five parts at Oogami, their animations by his facing. */
void OogamiStartCritical(SlgActor* actor,SlgPoint* target){
void SlgNewAnimes(SlgAnime**,SlgAnime*,int);int SlgPlayAnimeFlip(int,int,SlgAnime*,int,int);void SlgPlayAnimeOnce(int*);


int flags;int one;int v[8];
g_oogamiPartCount=5;SlgNewAnimes(g_oogamiParts,actor->anime,5);
one=1;g_oogamiParts[2]->userState=2|g_oogamiParts[2]->userState;
int i;for(i=0;i<g_oogamiPartCount;++i){SlgAnime**t=&g_oogamiParts[i];(*t)->flags=one;*(SlgPoint*)&(*t)->x=*target;}
flags=0;switch(actor->facing){case FACING_DOWN_LEFT:flags=16;case FACING_DOWN_RIGHT:v[0]=2;v[1]=2;v[2]=4;v[3]=8;v[4]=0;break;case FACING_UP_LEFT:flags=16;case FACING_UP_RIGHT:v[0]=3;v[1]=3;v[2]=5;v[3]=9;v[4]=one;break;}
g_oogamiParts[0]->handle=SlgPlayAnimeFlip(g_oogamiImages,v[0],g_oogamiParts[0],4,flags);
g_oogamiParts[1]->handle=SlgPlayAnimeFlip(g_oogamiImages2,v[1],g_oogamiParts[1],4,flags);
g_oogamiParts[2]->handle=SlgPlayAnimeFlip(g_oogamiImages2,v[2],g_oogamiParts[2],4,flags);
g_oogamiParts[3]->handle=SlgPlayAnimeFlip(g_oogamiImages2,v[3],g_oogamiParts[3],4,flags);
g_oogamiParts[4]->handle=SlgPlayAnimeFlip(g_oogamiImages2,v[4],g_oogamiParts[4],4,flags);
SlgPlayAnimeOnce(&g_oogamiParts[3]->handle);SlgPlayAnimeOnce(&g_oogamiParts[4]->handle);
}

/* The finishing move, by its step: its main task started ("Oogami:HissatsuHontai", 0), until it is over (1: its
   pictures and scroll freed), the end (2). */
void OogamiHissatsu(SlgActor* actor, SlgPoint*) {




int SlgHideDamagedMapObjects(...),SlgStartTask(...),GeneralManeger(...),OogamiHissatsuHontai(...),FreeSpriteVar(...),EndHandleVar(...),SlgReleaseImages(...),SlgClearPlane(...),SlgRestorePlanes(...),SlgFadeFromBlack(...),func_0046BBA0(...),SlgSetActorState(...);
int SlgShowDamageMembers(short);
switch((*(unsigned*)&g_oogamiStep)&255) {
case 0:g_oogamiHissatsuDone=0;g_oogamiHissatsuEnd=0;SlgHideDamagedMapObjects();g_slgFlags&=0xfff9;SlgStartTask(GeneralManeger,OogamiHissatsuHontai,"Oogami:HissatsuHontai");*(char*)&g_oogamiStep=1;break;
case 1:if(g_oogamiHissatsuDone==1){*(char*)&g_oogamiStep=2;FreeSpriteVar(&g_oogamiHissatsuPicture);EndHandleVar(&g_oogamiHissatsuScroll);SlgReleaseImages(&g_oogamiImages);SlgReleaseImages(&g_oogamiImages2);SlgClearPlane(4);SlgRestorePlanes();}break;
case 2:SlgFadeFromBlack(0);func_0046BBA0();SlgShowDamageMembers(g_slgDamageCount);g_slgFlags|=6;SlgSetActorState(actor,7);break;
}
}

/* The finishing move's main task ("Oogami:HissatsuHontai"): started (0), run (1), ended. */
void OogamiHissatsuHontai(SlgTask* task) {
void SlgEndTask(SlgTask*); void OogamiHissatsuHontaiRun(SlgTask*); void EndAnimeVar(int*); void OogamiHissatsuHontaiStart(SlgTask*);
switch(task->state) {
case 0: OogamiHissatsuHontaiStart(task); ++task->state;
case 1: OogamiHissatsuHontaiRun(task); break;
default: EndAnimeVar(&((OogamiHissatsuState*)task->sprite)->anime); SlgEndTask(task); break;
}
}

/* Its start: its sprite and state; no lightning nor hit mark yet. */
void OogamiHissatsuHontaiStart(SlgTask* task)
{
  void OogamiHissatsuNewSprite(SlgTask*);


  OogamiHissatsuNewSprite(task);
  g_oogamiHitmarkCount = 0;
  g_oogamiInazumaCount = 0;
  ((SlgAnime*)task->data[0])->depth = 2;
}

/* Makes a finishing move's task's sprite (its data) over Oogami, hidden, and its state (in its sprite's place). */
void OogamiHissatsuNewSprite(SlgTask* task)
{

  SlgAnime *a;
  OogamiHissatsuState *b;
  a = (SlgAnime *)::operator new(0x48);
  task->data[0] = a;
  a->depth = g_oogamiSprite->depth;
  a->flags = 0;
  a->timer = 0;
  a->userState = 0;
  a->flip = 0;
  b = (OogamiHissatsuState *)::operator new(0x24);
  task->sprite = (SlgAnime*)b;
  b->field_01 = 0;
  b->step = 0;
  b->zanzou = 0;
  b->anime = 0;
}

static inline int elapsed_time(int now,int start) { return now>=start ? now-start : now-start; }

/* The finishing move's main task, by its state's step: the map scrolls to the first member (2-3: a frame), the
   screen fades (1), Oogami appears left of it (4) and dashes right over it leaving afterimages (5: every 4 frames),
   the effect and the sparks (6: lightning at his animation's frames 12 and 29, hit marks at 15 and 31), the fade (7-8),
   the scroll back (9), done (10). */
void OogamiHissatsuHontaiRun(SlgTask* task)
{
    int SlgIsFadeDone(...); int SlgFadeFromBlack(...);
    int PauseAnime(...); int SlgStartTask(...); int IsAnimeFinished(...); unsigned int GetAnimeHandleFrame(...);
    int SlgFadeToBlack(...);




    void OogamiHissatsuZanzou(); void OogamiHissatsuEffect(); void OogamiHissatsuHibana(); void OogamiHissatsuInazuma(); void OogamiHissatsuHitmark();
    char buf[256];
    int now = GetGameTime();
    int frames = elapsed_time(now, g_oogamiHissatsuStart) * 60 / 1000;
    OogamiHissatsuState *s = (OogamiHissatsuState*)task->sprite;
    SlgAnime* obj = (SlgAnime*)task->data[0];
    switch (s->step) {
    case 0:
        s->step = 2;
        break;
    case 2: {
        s->scroll.x = g_slgState.scrollX << 16;
        s->scroll.y = g_slgState.scrollY << 16;
        SlgActor *e = &g_slgState.actors[g_oogamiMembers.list[0]];
        s->scrollVel.x = e->x - s->scroll.x - 0x1900000;
        s->scrollVel.y=e->y-e->height-s->scroll.y-0x1680000;
        s->zanzou=0;
        s->step=3;
        s->start.x=s->scroll.x;
        s->start.y=s->scroll.y;
        g_oogamiHissatsuStart = now;
        break;
    }
    case 3:
        s->scroll.x = s->scrollVel.x * frames + s->start.x;
        s->scroll.y = s->scrollVel.y * frames + s->start.y;
        if (frames >= 1) {
            s->zanzou = 0;
            s->scroll.x = s->start.x + s->scrollVel.x;
            s->scroll.y = s->start.y + s->scrollVel.y;
            SlgFadeFromBlack(0x20);
            s->step = 1;
        }
        g_slgState.scrollX = s->scroll.x >> 16;
        g_slgState.scrollY = s->scroll.y >> 16;
        break;
    case 1:
        if (SlgIsFadeDone()) s->step = 4;
        break;
    case 4: {
        SlgActor *e = &g_slgState.actors[g_oogamiMembers.list[0]];
        obj->x = ((short)(e->x >> 16) - g_slgState.scrollX - 0x2ea) << 16;
        obj->y=((short)((e->y-e->height)>>16)-g_slgState.scrollY-0x230)<<16;
        obj->flags=1;
        s->start=*(SlgPoint*)&obj->x;
        g_oogamiHissatsuStart = now;
        frames = 0;
        s->anime = SlgPlayAnime(g_oogamiImages, frames, obj, 4);
        PauseAnime(s->anime, 1);
        s->step = 5;
        s->zanzou = frames;
        g_oogamiHissatsuZanzouCount=frames;
    }
    case 5:
        obj->x = s->start.x + frames * 0xc0000;
        obj->y = ((frames * 0x1680) / 0x280 << 16) + s->start.y;
        g_oogamiHissatsuZanzouCount = frames / 4;
        if ((unsigned int)g_oogamiHissatsuZanzouCount > s->zanzou) {
            s->zanzou = g_oogamiHissatsuZanzouCount;
            wsprintfA(buf, "Oogami:HissatsuZanzou%d", g_oogamiHissatsuZanzouCount);
            SlgStartTask(task, OogamiHissatsuZanzou, buf);
        }
        if (obj->x >= (((short)(g_slgState.actors[g_oogamiMembers.list[0]].x >> 16) - g_slgState.scrollX - 0x1c0) << 16)) {
            PauseAnime(s->anime, 0);
            SlgStartTask(task, OogamiHissatsuEffect, "Oogami:HissatsuEffect");
            SlgStartTask(task, OogamiHissatsuHibana, "Oogami:HissatsuHibana");
            s->step = 6;
        }
        break;
case 6:
if(IsAnimeFinished(s->anime)){s->step=7;break;}
if((GetAnimeHandleFrame(s->anime)>=12 && g_oogamiInazumaCount==0)||(GetAnimeHandleFrame(s->anime)>=29 && g_oogamiInazumaCount==1)){
SlgStartTask(task,OogamiHissatsuInazuma,"Oogami::HissatsuInazuma");break;}
if(GetAnimeHandleFrame(s->anime)>=15 && g_oogamiHitmarkCount==0){
SlgTask* r=(SlgTask*)SlgStartTask(task,OogamiHissatsuHitmark,"Oogami:HissatsuHitmark");r->arg=3;break;}
if(GetAnimeHandleFrame(s->anime)>=31 && g_oogamiHitmarkCount==1){
SlgTask* r=(SlgTask*)SlgStartTask(task,OogamiHissatsuHitmark,"Oogami:HissatsuHitmark2");r->arg=4;}
break;
    case 7:
        SlgFadeToBlack(1);
        s->step = 8;
    case 8:
        if (SlgIsFadeDone()) {
            g_oogamiHissatsuEnd = 1;
            s->zanzou = 0;
            s->step = 9;
            g_oogamiHissatsuStart = now;
            s->start.x = s->scroll.x;
            s->start.y = s->scroll.y;
        }
        break;
    case 9:
        s->scroll.x = s->start.x - s->scrollVel.x * frames;
        s->scroll.y = s->start.y - s->scrollVel.y * frames;
        if (frames >= 1) {
            s->zanzou = 0;
            s->step = 10;
            s->scroll.x = s->start.x - s->scrollVel.x;
            s->scroll.y = s->start.y - s->scrollVel.y;
        }
        g_slgState.scrollX = s->scroll.x >> 16;
        g_slgState.scrollY = s->scroll.y >> 16;
        break;
    case 10:
        g_oogamiHissatsuDone = 1;
        ++task->state;
    }
    SlgMoveAnime(s->anime, &obj->x);
}

/* An afterimage ("Oogami:HissatsuZanzou%d"): started (0), until its animation ends (1), freed. */
void OogamiHissatsuZanzou(SlgTask* task)
{
  int OogamiHissatsuZanzouStart(...), SlgReleaseImages(...), SlgEndTask(...), OogamiHissatsuZanzouWait(...);
  switch (task->state) {
  case 0: OogamiHissatsuZanzouStart(task); ++task->state; break;
  case 1: OogamiHissatsuZanzouWait(task); break;
  default:
    SlgReleaseImages(&((SlgAnime*)task->data[0])->resource);
    SlgEndTask(task);
    break;
  }
}

/* An afterimage's start: at Oogami (its starter's sprite), behind him, image set 8's animation 2. */
void OogamiHissatsuZanzouStart(SlgTask* task)
{
  int OogamiHissatsuNewSprite(...);
  int SlgLoadUnitImages(...);

  int SlgPlayAnimeOnce(...);

  OogamiHissatsuNewSprite(task);
  ((SlgAnime*)task->data[0])->x = ((SlgAnime*)task->owner->data[0])->x;
  ((SlgAnime*)task->data[0])->y = ((SlgAnime*)task->owner->data[0])->y;
  ((SlgAnime*)task->data[0])->depth = ((SlgAnime*)task->owner->data[0])->depth + 8;
  ((SlgAnime*)task->data[0])->flags = 1;
  ((SlgAnime*)task->data[0])->resource = SlgLoadUnitImages(g_slgAttacker->unitType,8);
  SlgPlayAnime(((SlgAnime*)task->data[0])->resource,2,(SlgAnime*)task->data[0],4);
  SlgPlayAnimeOnce(&((SlgAnime*)task->data[0])->handle);
}

/* Until its animation ends. */
void OogamiHissatsuZanzouWait(SlgTask* task)
{
  if (IsAnimeFinished(((SlgAnime*)task->data[0])->handle) != 0)
    task->state = task->state + 1;
}

/* The effect ("Oogami:HissatsuEffect"): started (0), shown (1) until the move's end (g_oogamiHissatsuEnd). */
void OogamiHissatsuEffect(SlgTask* task) {

int StopAnime(...); int SlgReleaseImages(...); int SlgEndTask(...); int OogamiHissatsuEffectRun(...); int OogamiHissatsuEffectStart(...);
if(g_oogamiHissatsuEnd==1) task->state=100;
switch(task->state) {
case 0: OogamiHissatsuEffectStart(task); ++task->state; break;
case 1: OogamiHissatsuEffectRun(task); break;
default: StopAnime(&((SlgAnime*)task->data[0])->handle); SlgReleaseImages(&((SlgAnime*)task->data[0])->resource); SlgEndTask(task); break;
}}

/* The effect's start: at Oogami, image set 8's animation 0. */
void OogamiHissatsuEffectStart(SlgTask* task)
{
  int OogamiHissatsuNewSprite(...);
  int SlgLoadUnitImages(...);



  OogamiHissatsuNewSprite(task);
  ((SlgAnime*)task->data[0])->x = ((SlgAnime*)task->owner->data[0])->x;
  ((SlgAnime*)task->data[0])->y = ((SlgAnime*)task->owner->data[0])->y;
  ((SlgAnime*)task->data[0])->flags = 1;
  ((SlgAnime*)task->data[0])->resource = SlgLoadUnitImages(g_slgAttacker->unitType,8);
  SlgPlayAnime(((SlgAnime*)task->data[0])->resource,0,(SlgAnime*)task->data[0],4);
  g_oogamiHissatsuEnd = 0;
}

/* (Empty.) */
void OogamiHissatsuEffectRun(void) {
}

/* The sparks ("Oogami:HissatsuHibana"): started (0), until their animation ends (1), freed. */
void OogamiHissatsuHibana(SlgTask* task)
{
  int OogamiHissatsuHibanaStart(...), SlgReleaseImages(...), SlgEndTask(...), OogamiHissatsuHibanaWait(...);
  switch (task->state) {
  case 0: OogamiHissatsuHibanaStart(task); ++task->state; break;
  case 1: OogamiHissatsuHibanaWait(task); break;
  default:
    SlgReleaseImages(&((SlgAnime*)task->data[0])->resource);
    SlgEndTask(task);
    break;
  }
}

/* The sparks' start: at Oogami, image set 8's animation 1. */
void OogamiHissatsuHibanaStart(SlgTask* task)
{
  int OogamiHissatsuNewSprite(...);
  int SlgLoadUnitImages(...);

  int SlgPlayAnimeOnce(...);

  OogamiHissatsuNewSprite(task);
  ((SlgAnime*)task->data[0])->x = ((SlgAnime*)task->owner->data[0])->x;
  ((SlgAnime*)task->data[0])->y = ((SlgAnime*)task->owner->data[0])->y;
  ((SlgAnime*)task->data[0])->flags = 1;
  ((SlgAnime*)task->data[0])->resource = SlgLoadUnitImages(g_slgAttacker->unitType,8);
  SlgPlayAnime(((SlgAnime*)task->data[0])->resource,1,(SlgAnime*)task->data[0],4);
  SlgPlayAnimeOnce(&((SlgAnime*)task->data[0])->handle);
}

/* Until their animation ends. */
void OogamiHissatsuHibanaWait(SlgTask* task)
{
  if (IsAnimeFinished(((SlgAnime*)task->data[0])->handle) != 0)
    task->state = task->state + 1;
}

void OogamiHissatsuHitmarkWait(SlgTask*);
/* A hit mark ("Oogami:HissatsuHitmark", "...2": its animation the task's index, 3 or 4): started (0, the first member
   hit), until its animation ends (1), freed. */
void OogamiHissatsuHitmark(SlgTask* task) { int OogamiHissatsuHitmarkStart(...); int SlgReleaseImages(...); int SlgEndTask(...);  switch(task->state) { case 0:OogamiHissatsuHitmarkStart(task); ++task->state; ++g_oogamiHitmarkCount; break; case 1:OogamiHissatsuHitmarkWait(task); break; default:SlgReleaseImages(&((SlgAnime*)task->data[0])->resource); SlgEndTask(task); } }

/* A hit mark's start: at Oogami; the first member's flags get 4 (hit). */
void OogamiHissatsuHitmarkStart(SlgTask* task) { int OogamiHissatsuNewSprite(...); int SlgLoadUnitImages(...); int SlgPlayAnimeOnce(...);    OogamiHissatsuNewSprite(task); ((SlgAnime*)task->data[0])->x=((SlgAnime*)task->owner->data[0])->x; ((SlgAnime*)task->data[0])->y=((SlgAnime*)task->owner->data[0])->y; ((SlgAnime*)task->data[0])->flags=1; unsigned int v=SlgLoadUnitImages(g_slgAttacker->unitType,8); ((SlgAnime*)task->data[0])->resource=v; SlgPlayAnime(((SlgAnime*)task->data[0])->resource,(int)task->arg,(SlgAnime*)task->data[0],4); SlgPlayAnimeOnce(&((SlgAnime*)task->data[0])->handle); *(unsigned int*)(D_00AE5294+g_oogamiMembers.list[0]*212)|=4; }

/* Until its animation ends. */
void OogamiHissatsuHitmarkWait(SlgTask* task)
{
  if (IsAnimeFinished(((SlgAnime*)task->data[0])->handle) != 0)
    task->state = task->state + 1;
}

/* The lightning ("Oogami::HissatsuInazuma"): its picture over the screen for 8 frames. */
void OogamiHissatsuInazuma(SlgTask* task) { int OogamiHissatsuNewSprite(...); int SlgPutSprite(...); int RemoveSprBufVar(...); int SlgEndTask(...);   int now=GetGameTime(); int elapsed=now>=g_oogamiInazumaStart ? now-g_oogamiInazumaStart : now-g_oogamiInazumaStart; switch(task->state) { case 0:OogamiHissatsuNewSprite(task); g_oogamiInazumaShown=SlgPutSprite(&D_0053C950,g_oogamiHissatsuPicture,0,0,4,1,511,0); ++task->state; ++g_oogamiInazumaCount; g_oogamiInazumaStart=now; break; case 1: if(elapsed*60/1000>=8) {RemoveSprBufVar(&g_oogamiInazumaShown); SlgEndTask(task);} break; } }

/* Loads the finishing move's background (the attack's image 1 into plane 4, tiled 2 by 2, scrolled) and the
   lightning's picture (its image 0, by surface 12). */
void OogamiHissatsuLoad(SlgActor* actor, SlgPoint*) {  int SlgLoadAttackBgTiled(...); int StartPlaneScroll(...); int SetPlaneScrollWrap(...); int SlgLoadAttackBgRect(...); int GetSurface(...); int NewSpriteFromSurface(...); RECT rect; g_oogamiHissatsuScroll=0; if(SlgLoadAttackBgTiled(actor,1,4,1024,512,2,2)) {g_oogamiHissatsuScroll=StartPlaneScroll(4,-48,-24,16,0x7fffffff); SetPlaneScrollWrap(g_oogamiHissatsuScroll,1024,512);} g_oogamiHissatsuPicture=0; if(SlgLoadAttackBgRect(actor,0,12,&rect)) g_oogamiHissatsuPicture=NewSpriteFromSurface(224,0,GetSurface(12),&rect,0); }

/* Oogami covering an ally (an action): started once, then run every frame. */
void OogamiKabau(SlgActor* actor,SlgPoint* target) { int OogamiKabauStart(...); if(actor->step==0) {OogamiKabauStart(actor,target); ++actor->step;} if(g_oogamiFrame) g_oogamiFrame(actor,target); }

/* The covering's start: where to, image set 22. */
void OogamiKabauStart(SlgActor* actor,SlgPoint* target) { void OogamiKabauRun(SlgActor*,SlgPoint*);   int SlgLoadUnitImages(...); g_oogamiFrame=OogamiKabauRun; g_oogamiSprite=actor->anime; g_oogamiActor=actor; g_oogamiKabauTargetX=target->x; g_oogamiKabauTargetY=target->y; D_00AFE071=0; g_oogamiStep=0; g_oogamiZanzouCount=0; g_oogamiKabauImages=SlgLoadUnitImages(actor->unitType,22); }

/* The covering, by its step: the way to the ally (from the attacker, actor->unit.attackKind's actor), a 32nd a frame (0), the
   dash leaving 8 afterimages ("Oogami::kabau::zanzou:%d", every 4 frames: 1), Oogami at the ally's place, facing
   the attacker (2), until field_55 is cleared (3: then back where he was). */
void OogamiKabauRun(SlgActor* actor, SlgPoint* target)
{
    int SlgAtan2(...); int SlgSetAnimePos(...);
    int SlgStartTask(...); int SlgSetAnimeBank(...); int SlgRestartActorAnime(...); int SlgShowAnime(...);
    int SlgReleaseImages(...); int SlgSetActorState(...); void GeneralManeger(); void OogamiKabauZanzou(SlgTask*);





    char buf[256];
    int now = GetGameTime();
    int frames = now >= g_oogamiKabauStart ? now-g_oogamiKabauStart : now-g_oogamiKabauStart;
    frames = frames*60/1000;
    switch (*(int*)&g_oogamiStep & 255) {
    case 0: {
        int x, y, z, bx, by;
        D_00AFE148 = 0; D_00AFE144 = 0; D_00AFE140 = 0;
        x = g_slgState.actors[actor->unit.covered].x;
        y = g_slgState.actors[actor->unit.covered].y;
        bx = g_slgState.actors[actor->unit.attackKind].x;
        by = g_slgState.actors[actor->unit.attackKind].y;
        SlgAtan2(by - y, bx - x);
        D_00AFE150 = x; D_00AFE154 = y;
        z = g_slgState.actors[actor->unit.covered].height;
        D_00AFE14C = z;
        D_00AFE170 = (x - actor->x) / 32;
        D_00AFE164 = (y - actor->y) / 32;
        D_00AFE124 = (z - actor->height) / 32;
        D_00AFE114 = (g_slgState.actors[actor->unit.covered].anime->depth + g_slgState.actors[actor->unit.attackKind].anime->depth) >> 1;
        g_oogamiKabauStart = now;
        frames = 0;
        g_oogamiStep = 1;
    }
    case 1:
        SlgMoveAnime(actor->anime->handle, target);
        SlgSetAnimePos(actor->anime, target);
        D_00AFE148 = D_00AFE170 * frames;
        D_00AFE144 = D_00AFE164 * frames;
        D_00AFE140 = D_00AFE124 * frames;
        frames /= 4;
        if (frames > g_oogamiZanzouCount) {
            g_oogamiZanzouCount = frames;
            wsprintfA(buf, "Oogami::kabau::zanzou:%d", frames);
            SlgStartTask(GeneralManeger, OogamiKabauZanzou, buf);
        }
        if (g_oogamiZanzouCount >= 8) { g_oogamiStep = 2; return; }
        break;
    case 2:
        D_00AFE13C = (unsigned short)actor->anime->flip;
        switch (g_slgState.actors[actor->unit.attackKind].facing) {
        case FACING_DOWN_RIGHT: SlgSetAnimeBank(actor->anime, 13); actor->anime->flip = 16; break;
        case FACING_DOWN_LEFT: SlgSetAnimeBank(actor->anime, 13); actor->anime->flip = 0; break;
        case FACING_UP_RIGHT: SlgSetAnimeBank(actor->anime, 12); actor->anime->flip = 16; break;
        case FACING_UP_LEFT: SlgSetAnimeBank(actor->anime, 12); actor->anime->flip = 0; break;
        }
        actor->anime->flags = 2;
        D_00AFE134 = actor->x; D_00AFE138 = actor->y; D_00AFE130 = actor->height;
        actor->x = D_00AFE150; actor->y = D_00AFE154; actor->height = D_00AFE14C;
        D_00AFE11C = actor->anime->depth;
        actor->anime->depth = (short)D_00AFE114;
        actor->unit.field_25 = 1;
        g_oogamiZanzouCount = 0;
        g_oogamiStep = 3;
        SlgRestartActorAnime(actor, 4);
    case 3:
        if (!((*(unsigned char*)&g_slgFlags) & 0x20)) {
            SlgMoveAnime(actor->anime->handle, target);
            SlgSetAnimePos(actor->anime, target);
        }
        if (*(unsigned int*)&actor->flags & 4) {
            *(unsigned int*)&actor->flags &= ~4u;
            actor->anime->flags = 1;
            SlgShowAnime(actor->anime->handle);
            actor->anime->frame = 0;
            actor->anime->field_32 = 0;
        }
        if (actor->unit.field_25 == 0) {
            actor->x = D_00AFE134; actor->y = D_00AFE138; actor->height = D_00AFE130;
            *(unsigned short*)&actor->anime->flip = D_00AFE13C;
            SlgReleaseImages(&g_oogamiKabauImages);
            SlgSetActorState(actor, 0);
        }
    }
}

/* A covering's afterimage, by its step: started (0), drawn for 10 frames (1), stopped (2), a frame (3), ended. */
void OogamiKabauZanzou(SlgTask* task)
{
  int OogamiKabauZanzouStart(...);
  int OogamiKabauZanzouRun(...);
  int StopAnime(...);
  int SlgEndTask(...);
  char step;

  step = task->state;
  switch(step) {
  case '\0':
    OogamiKabauZanzouStart(task);
    task->state = task->state + '\x01';
    return;
  case '\x01':
    OogamiKabauZanzouRun(task);
    return;
  case '\x02':
    StopAnime(&((SlgAnime*)task->data[0])->handle);
    step = task->state;
next:
    task->state = step + '\x01';
    return;
  case '\x03':
    goto next;
  default:
    SlgEndTask(task);
    return;
  }
}

/* An afterimage's start: where Oogami is on his dash (from the ally's place, the motion so far), image set 22. */
void OogamiKabauZanzouStart(SlgTask* task) { int OogamiHissatsuNewSprite(...); int SlgFindCharacterActor(...);   OogamiHissatsuNewSprite(task); ((SlgAnime*)task->data[0])->flags=1; SlgAnime* obj=(SlgAnime*)task->data[0]; SlgFindCharacterActor(0); obj->x=g_oogamiKabauTargetX+D_00AFE148; int y=g_oogamiKabauTargetY+D_00AFE144; obj->y=y; obj->y=y-D_00AFE140; obj->depth=(*(short*)&D_00AFE114); SlgPlayAnime(g_oogamiKabauImages,0,(SlgAnime*)task->data[0],4); task->startTime=task->now; }

/* Draws it; 10 frames. */
void OogamiKabauZanzouRun(SlgTask* task) { int func_00481360(...); SlgMoveAnime(((SlgAnime*)task->data[0])->handle,&((SlgAnime*)task->data[0])->x); func_00481360((SlgAnime*)task->data[0],&((SlgAnime*)task->data[0])->x); if(task->frames>=10) ++task->state; }
