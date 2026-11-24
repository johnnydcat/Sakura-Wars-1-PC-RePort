/* 15 functions from 0x0049BA70 to 0x0049D3A0: one of the game's original objects (Kamui's attack, entry point
   KamuiAttack; its .data from 0x547920: the beams' corners, then its strings). The normal attack: Kamui's parts at
   the target for 48 frames, until they are over. The special: a picture loaded and the screen's lines scrolling
   ("Kamui::LineScroll"); five red beams drawn one after another, sweeping round the screen; the picture fades in and
   out; a flash grows; then rain falls over the screen ("Kamui::Rain") and every target is hit ("Kamui::Damage"). */
#include "common.h"
#include <windows.h>
#include "slgact.h"
#include <stdlib.h>
#include <string.h>

/* The object's data, in the order the game has it. */
/* each beam's two first corners where it starts (KamuiStartQuad); its other two sweep to the next one's (8-byte
   structs, so the object's .data is 8-aligned, as the game has it) */
SlgPoint g_kamuiQuad0[2] = {{0, -186}, {0, -109}};
SlgPoint g_kamuiQuad1[2] = {{-110, 150}, {-66, 90}};
SlgPoint g_kamuiQuad2[2] = {{172, -57}, {108, -38}};
SlgPoint g_kamuiQuad3[2] = {{-174, -57}, {-110, -38}};
SlgPoint g_kamuiQuad4[4] = {{108, 150}, {64, 90}, {0, -186}, {0, -109}};
int g_kamuiStart = 0;           /* when the special's step under way started (ms) */
int g_kamuiPicture = 0;         /* the special's picture (plane 12's) */
int g_kamuiFlashStart = 0;
int D_00AFAC2C = 0; /* (nothing refers to it by its address) */
int g_kamuiFlashScaleX = 0;     /* the flash's scale (16.16; SlgScaleAnime takes both) */
int g_kamuiFlashScaleY = 0;
short g_kamuiRainState = 0;     /* 1 the picture gone, 2 the rain and the hits end */
/* the five beams (a struct array, so it is 8-aligned, as the game has it) */
SlgPolygon g_kamuiQuads[5] = {0};
int D_00AFAD44 = 0; /* (nothing refers to it by its address) */
SlgAttackAnime* g_kamuiAnime = 0;
int g_kamuiLineScroll = 0;      /* "Kamui::LineScroll" (SlgStartLineScroll's) */
int g_kamuiPictureShown = 0;    /* the picture's drawn sprite (SlgPutSprite's) */
int D_00AFAD54[3] = {0}; /* (nothing refers to it by its address) */


extern int D_00AF2368, D_00AF236C;

void KamuiSpecialAttack(SlgActor*,SlgPoint*);void KamuiNormalAttack(SlgActor*,SlgPoint*);
/* The attack: the special (kind 1), or the others. */
void KamuiAttack(SlgActor* actor,SlgPoint* target) { if(actor->unit.attackKind==ATTACK_SPECIAL) { KamuiSpecialAttack(actor,target); return; } KamuiNormalAttack(actor,target); }

/* The normal attack: the anime, the parts, then their steps. */
void KamuiNormalAttack(SlgActor* actor, SlgPoint* target)
{
  SlgAttackAnime* SlgNewAttackFx(SlgActor*);
  void KamuiNormalParts(SlgActor*,SlgPoint*);
  void KamuiNormalSteps(SlgActor*,SlgPoint*);
  if (actor->step == 0) {
    g_kamuiAnime = SlgNewAttackFx(actor);
    if (g_kamuiAnime != 0) {
      ++actor->step;
      return;
    }
  }
  else {
    if (actor->step == 1) {
      KamuiNormalParts(actor,target);
      ++actor->step;
      return;
    }
    KamuiNormalSteps(actor,target);
  }
  return;
}

/* The normal attack's parts at the target: three (two for kind 3), their animations by the facing. */
void KamuiNormalParts(SlgActor* actor,SlgPoint* pos){
void SlgNewAnimes(SlgAnime**,SlgAnime*,int);int SlgPlayAnime(int,int,SlgAnime*,int);int SlgPlayAnimeFlip(int,int,SlgAnime*,int,int);void SlgPlayAnimeOnce(int*);
short n;
if(actor->unit.attackKind!=3){n=3;g_kamuiAnime->partCount=n;}else{n=2;g_kamuiAnime->partCount=n;}
SlgNewAnimes(g_kamuiAnime->parts,actor->anime,n);
*(SlgPoint*)&g_kamuiAnime->parts[1]->x=*pos;
*(SlgPoint*)&g_kamuiAnime->parts[0]->x=*(SlgPoint*)&g_kamuiAnime->parts[1]->x;
g_kamuiAnime->target=*(SlgPoint*)&g_kamuiAnime->parts[0]->x;
g_kamuiAnime->parts[0]->flags=1;
g_kamuiAnime->parts[1]->depth=g_kamuiAnime->parts[0]->depth-1;
g_kamuiAnime->parts[1]->flags=1;
if(n!=2){*(SlgPoint*)&g_kamuiAnime->parts[2]->x=*pos;g_kamuiAnime->parts[2]->flags=1;g_kamuiAnime->parts[2]->depth=-1084;}
switch(actor->facing){
case FACING_DOWN_RIGHT: SlgPlayAnime(g_kamuiAnime->images,0,g_kamuiAnime->parts[0],4);SlgPlayAnime(g_kamuiAnime->images2,0,g_kamuiAnime->parts[1],4);if(n!=2)SlgPlayAnime(g_kamuiAnime->images2,2,g_kamuiAnime->parts[2],4);break;
case FACING_DOWN_LEFT: SlgPlayAnimeFlip(g_kamuiAnime->images,0,g_kamuiAnime->parts[0],4,16);SlgPlayAnimeFlip(g_kamuiAnime->images2,0,g_kamuiAnime->parts[1],4,16);if(n!=2)SlgPlayAnimeFlip(g_kamuiAnime->images2,2,g_kamuiAnime->parts[2],4,16);break;
case FACING_UP_RIGHT: SlgPlayAnime(g_kamuiAnime->images,1,g_kamuiAnime->parts[0],4);SlgPlayAnime(g_kamuiAnime->images2,1,g_kamuiAnime->parts[1],4);if(n!=2)SlgPlayAnime(g_kamuiAnime->images2,3,g_kamuiAnime->parts[2],4);break;
case FACING_UP_LEFT: SlgPlayAnimeFlip(g_kamuiAnime->images,1,g_kamuiAnime->parts[0],4,16);SlgPlayAnimeFlip(g_kamuiAnime->images2,1,g_kamuiAnime->parts[1],4,16);if(n!=2)SlgPlayAnimeFlip(g_kamuiAnime->images2,3,g_kamuiAnime->parts[2],4,16);break;
}if(n!=2)SlgPlayAnimeOnce(&g_kamuiAnime->parts[2]->handle);g_kamuiAnime->wait=0x30;}

int GetGameTime();
short SlgMoveFxParts(SlgAnime**, short);
void SlgFreeAnimes(SlgAnime**,int);
void SlgFreeAttackFx(SlgAttackAnime*);
void SlgSetActorState(SlgActor*,int);
/* Keeps the parts at the target (moved by D_00AF2368/D_00AF236C: unclear). */
#define KAMUI_PLACE_PARTS(p) { \
  *(SlgPoint*)&g_kamuiAnime->parts[1]->x=*p; \
  *(SlgPoint*)&g_kamuiAnime->parts[0]->x=*(SlgPoint*)&g_kamuiAnime->parts[1]->x; \
  if(g_kamuiAnime->partCount!=2) *(SlgPoint*)&g_kamuiAnime->parts[2]->x=*p; }
/* The normal attack's steps: 48 frames (step 3), until the parts are over (4), then the end. */
void KamuiNormalSteps(SlgActor* actor,SlgPoint *p) {
int now=GetGameTime(); int start=g_kamuiAnime->start; int elapsed=(now>=start ? now-start : now-start)*60/1000;
p->x+=D_00AF2368; p->y+=D_00AF236C;
switch(actor->step){
case 2: g_kamuiAnime->start=GetGameTime(); ++actor->step; break;
case 3: KAMUI_PLACE_PARTS(p) SlgMoveFxParts(g_kamuiAnime->parts,g_kamuiAnime->partCount); if(g_kamuiAnime->wait<=elapsed) ++actor->step; break;
case 4: KAMUI_PLACE_PARTS(p) if(!SlgMoveFxParts(g_kamuiAnime->parts,g_kamuiAnime->partCount)) ++actor->step; break;
default: KAMUI_PLACE_PARTS(p) SlgMoveFxParts(g_kamuiAnime->parts,g_kamuiAnime->partCount); SlgFreeAnimes(g_kamuiAnime->parts,(int)g_kamuiAnime->partCount); SlgFreeAttackFx(g_kamuiAnime); SlgSetActorState(actor,7);
}}
#undef KAMUI_PLACE_PARTS


extern signed char g_slgDamageCount;
void SlgNewAnimes(SlgAnime**,SlgAnime*,int);
int SlgPlayAnime(int,int,SlgAnime*,int);
void SlgScaleAnime(int,int*);
void PauseAnime(int,int);
void HideAnime(int);
int SlgHideDamageMembers(short);

/* The special: the picture and the line scroll (step 0), the parts (1), 60 frames (2-3), until the first part's
   animation is over (4), the five beams, 20 frames each (5-9), 10 frames (10), the picture fading in (11), 50 frames
   (12), the flash growing and the picture fading out (13), 60 frames (14), the first part's end (15), 35 frames
   (16), the rain and the hits (17: 240 frames), 160 frames (18), the end. */
void KamuiSpecialAttack(SlgActor* actor, SlgPoint* target)
{
  void func_0046BC10();
  SlgAttackAnime* SlgNewAttackFx(SlgActor*);
  void SlgSaveAndShowPlane(int,int);
  void KamuiLoadPicture(SlgActor*);
  void SlgPickAttackVoice(SlgActor*);
  void SlgPlayAttackVoice();
  void SlgFadeFromBlack(int);
  void func_0046BC00();
  int IsAnimeFinished(int);
  void KamuiStartQuad(unsigned int,SlgPoint*);
  void KamuiDrawQuads(int);
  void SetSpriteAlpha(int,int);
  int SlgPutSprite(char*,int,int,int,int,int,int,int);
  extern char D_0053C950;
  void KamuiEraseQuads(short);
  void KamuiGrowFlash(SlgActor*,SlgPoint*);
  void SlgNextTaskState(int);
  void RemoveSprBufVar(int*);
  void FreeSpriteVar(int*);
  void SetRedraw(int,int);
  void SlgFadeToWhite(int);
  void SlgStopTask(int);
  void SlgRestorePlanes();
  void func_0046BBA0();
  extern unsigned short g_slgFlags;
  void StopAnime(int*);
  int SlgShowDamageMembers(short);
  int KamuiStartDamage();
  void SlgFadeFromWhite(int);
  void KamuiSpecialParts(SlgActor*,SlgPoint*);
  int now;
  int frames;

  now = GetGameTime();
  frames = ((now >= g_kamuiStart ? now - g_kamuiStart : now - g_kamuiStart) * 60) / 1000;
  switch(actor->step) {
  case 0:
    func_0046BC10();
    g_kamuiAnime = SlgNewAttackFx(actor);
    if (g_kamuiAnime == 0) {
      return;
    }
    g_kamuiAnime->frame = 0;
    SlgSaveAndShowPlane(4,2);
    KamuiLoadPicture(actor);
    SlgPickAttackVoice(actor);
    SlgPlayAttackVoice();
    goto advance;
  case 1:
    KamuiSpecialParts(actor,target);
    g_kamuiAnime->wait = 1;
    g_kamuiStart = now;
    SlgFadeFromBlack(0x3c);
    g_kamuiAnime->frame = 0;
    goto advance;
  case 2:
    if (g_kamuiAnime->wait > frames) break;
    func_0046BC00();
    g_kamuiAnime->wait = 0x3c;
    g_kamuiStart = now;
advance:
    ++actor->step;
    break;
  case 3:
    if (g_kamuiAnime->wait <= frames) {
      actor->step = 4;
    }
    break;
  case 4:
    frames = IsAnimeFinished(g_kamuiAnime->parts[0]->handle);
    if (frames == 0) break;
    KamuiStartQuad(0,g_kamuiQuad0);
    g_kamuiAnime->wait = 0;
    g_kamuiStart = now;
    goto advance;
  case 5:
    g_kamuiQuads[0].corners[1].x = (frames * -0x6e) / 0x14;
    g_kamuiQuads[0].corners[1].y = (frames * 0x150) / 0x14 + -0xba;
    g_kamuiQuads[0].corners[2].x = (frames * -0x42) / 0x14;
    g_kamuiQuads[0].corners[2].y = (frames * 199) / 0x14 + -0x6d;
    if (frames >= 0x14) {
      g_kamuiQuads[0].corners[1].x = -0x6e;
      g_kamuiQuads[0].corners[1].y = 0x96;
      g_kamuiQuads[0].corners[2].x = -0x42;
      g_kamuiQuads[0].corners[2].y = 0x5a;
      ++actor->step;
      KamuiStartQuad(1,g_kamuiQuad1);
      g_kamuiAnime->wait = 0;
      g_kamuiStart = now;
    }
    KamuiDrawQuads(1);
    break;
  case 6:
    g_kamuiQuads[1].corners[1].x = (frames * 0x11a) / 0x14 + -0x6e;
    g_kamuiQuads[1].corners[1].y = 0x96 - (frames * 0xcf) / 0x14;
    g_kamuiQuads[1].corners[2].x = (frames * 0xae) / 0x14 + -0x42;
    g_kamuiQuads[1].corners[2].y = 0x5a - (frames * 0x80) / 0x14;
    if (frames >= 0x14) {
      g_kamuiQuads[1].corners[1].x = 0xac;
      g_kamuiQuads[1].corners[1].y = -0x39;
      g_kamuiQuads[1].corners[2].x = 0x6c;
      g_kamuiQuads[1].corners[2].y = -0x26;
      ++actor->step;
      KamuiStartQuad(2,g_kamuiQuad2);
      g_kamuiAnime->wait = 0;
      g_kamuiStart = now;
    }
    KamuiDrawQuads(2);
    break;
  case 7:
    g_kamuiQuads[2].corners[1].y = 0xffffffc7;
    g_kamuiQuads[2].corners[1].x = 0xac - (frames * 0x15a) / 0x14;
    g_kamuiQuads[2].corners[2].x = 0x6c - (frames * 0xda) / 0x14;
    g_kamuiQuads[2].corners[2].y = 0xffffffda;
    if (frames >= 0x14) {
      g_kamuiQuads[2].corners[1].x = -0xae;
      g_kamuiQuads[2].corners[1].y = 0xffffffc7;
      g_kamuiQuads[2].corners[2].x = -0x6e;
      g_kamuiQuads[2].corners[2].y = 0xffffffda;
      ++actor->step;
      KamuiStartQuad(3,g_kamuiQuad3);
      g_kamuiAnime->wait = 0;
      g_kamuiStart = now;
    }
    KamuiDrawQuads(3);
    break;
  case 8:
    g_kamuiQuads[3].corners[1].x = (frames * 0x11a) / 0x14 + -0xae;
    g_kamuiQuads[3].corners[1].y = (frames * 0xcf) / 0x14 + -0x39;
    g_kamuiQuads[3].corners[2].x = (frames * 0xae) / 0x14 + -0x6e;
    g_kamuiQuads[3].corners[2].y = (frames * 0x80) / 0x14 + -0x26;
    if (frames >= 0x14) {
      g_kamuiQuads[3].corners[1].x = 0x6c;
      g_kamuiQuads[3].corners[1].y = 0x96;
      g_kamuiQuads[3].corners[2].x = 0x40;
      g_kamuiQuads[3].corners[2].y = 0x5a;
      ++actor->step;
      KamuiStartQuad(4,g_kamuiQuad4);
      g_kamuiAnime->wait = 0;
      g_kamuiStart = now;
    }
    KamuiDrawQuads(4);
    break;
  case 9:
    g_kamuiQuads[4].corners[1].x = 0x6c - (frames * 0x6c) / 0x14;
    g_kamuiQuads[4].corners[1].y = 0x96 - (frames * 0x150) / 0x14;
    g_kamuiQuads[4].corners[2].x = 0x40 - (frames * 0x40) / 0x14;
    g_kamuiQuads[4].corners[2].y = 0x5a - (frames * 199) / 0x14;
    if (frames >= 0x14) {
      g_kamuiQuads[4].corners[1].y = -0xba;
      g_kamuiQuads[4].corners[1].x = 0;
      g_kamuiQuads[4].corners[2].x = 0;
      g_kamuiQuads[4].corners[2].y = -0x6d;
      ++actor->step;
      g_kamuiAnime->wait = 10;
      g_kamuiStart = now;
    }
    KamuiDrawQuads(5);
    break;
  case 10:
    if (g_kamuiAnime->wait <= frames) {
      actor->step = 0xb;
      g_kamuiAnime->field_96 = 0;         /* the fade's thirds of a frame so far */
      g_kamuiAnime->pattern = 0x1f;       /* and its length */
      g_kamuiRainState = 0;
      g_kamuiStart = now;
      SetSpriteAlpha(g_kamuiPicture,0);
      g_kamuiPictureShown = SlgPutSprite(&D_0053C950,g_kamuiPicture,0,0,4,0,
                                    g_kamuiAnime->parts[0]->depth + 1,0);
    }
    KamuiDrawQuads(5);
    break;
  case 0xb:
    KamuiDrawQuads(5);
    if (frames / 3 <= (int)g_kamuiAnime->field_96) break;
    g_kamuiAnime->field_96 = (short)(frames / 3);
    SetSpriteAlpha(g_kamuiPicture,
                   ((int)g_kamuiAnime->field_96 << 8) /
                   (int)g_kamuiAnime->pattern);
    if (g_kamuiAnime->pattern <= g_kamuiAnime->field_96) {
      KamuiEraseQuads(5);
      ++actor->step;
      SetSpriteAlpha(g_kamuiPicture,0x100);
      g_kamuiAnime->wait = 0x32;
      g_kamuiStart = now;
    }
    goto redraw;
  case 0xc:
    if (g_kamuiAnime->wait <= frames) {
      actor->step = 0xd;
      g_kamuiAnime->field_96 = 0;
      g_kamuiAnime->pattern = 0x1f;
      g_kamuiStart = now;
      g_kamuiAnime->partCount = 3;
      PauseAnime(g_kamuiAnime->parts[1]->handle,0);
      PauseAnime(g_kamuiAnime->parts[2]->handle,0);
      g_kamuiAnime->frame = KamuiGrowFlash;
      g_kamuiAnime->field_8D = 0;
      SlgNextTaskState(g_kamuiLineScroll);
    }
    break;
  case 0xd:
    if (frames / 3 <= (int)g_kamuiAnime->field_96) break;
    g_kamuiAnime->field_96 = (short)(frames / 3);
    SetSpriteAlpha(g_kamuiPicture,
                   (((int)g_kamuiAnime->pattern -
                    (int)g_kamuiAnime->field_96) * 0x100) /
                   (int)g_kamuiAnime->pattern);
    if (g_kamuiAnime->pattern <= g_kamuiAnime->field_96) {
      ++actor->step;
      RemoveSprBufVar(&g_kamuiPictureShown);
      FreeSpriteVar(&g_kamuiPicture);
      g_kamuiAnime->wait = 0x3c;
      g_kamuiRainState = 1;
      g_kamuiStart = now;
    }
redraw:
    SetRedraw(4,1);
    break;
  case 0xe:
    if (g_kamuiAnime->wait > frames) break;
    g_kamuiAnime->parts[0]->flags = 1;
    SlgPlayAnime(g_kamuiAnime->images,1,g_kamuiAnime->parts[0],4);
    g_kamuiAnime->parts[2]->flags = 1;
    g_kamuiAnime->parts[2]->x = 0;
    g_kamuiAnime->parts[2]->y = 0;
    SlgPlayAnime(g_kamuiAnime->images2,6,g_kamuiAnime->parts[2],4);
    g_kamuiAnime->frame = 0;
    g_kamuiAnime->partCount = 3;
    goto advance;
  case 0xf:
    frames = IsAnimeFinished(g_kamuiAnime->parts[0]->handle);
    if (frames == 0) break;
    SlgFadeToWhite(0x1e);
    g_kamuiAnime->wait = 0x23;
    g_kamuiStart = now;
    goto advance;
  case 0x10:
    if (g_kamuiAnime->wait > frames) break;
    SlgStopTask(g_kamuiLineScroll);
    SlgRestorePlanes();
    func_0046BBA0();
    g_slgFlags = g_slgFlags | 6;
    g_kamuiAnime->partCount = 1;
    StopAnime(&g_kamuiAnime->parts[1]->handle);
    StopAnime(&g_kamuiAnime->parts[2]->handle);
    g_kamuiAnime->parts[0]->flags = 0;
    g_kamuiAnime->parts[0]->x = target->x;
    g_kamuiAnime->parts[0]->y = target->y;
    SlgPlayAnime(g_kamuiAnime->images,2,g_kamuiAnime->parts[0],4);
    SlgShowDamageMembers(g_slgDamageCount);
    KamuiStartDamage();
    SlgFadeFromWhite(0x1e);
    g_kamuiAnime->wait = 0xf0;
    g_kamuiStart = now;
    ++actor->step;
    break;
  case 0x11:
    if (g_kamuiAnime->wait <= frames) {
      g_kamuiAnime->wait = 0xa0;
      g_kamuiStart = now;
      ++actor->step;
      g_kamuiRainState = 2;
    }
    break;
  case 0x12:
    if (g_kamuiAnime->wait <= frames) {
      SlgFreeAnimes(g_kamuiAnime->parts,4);
      SlgFreeAttackFx(g_kamuiAnime);
      SlgSetActorState(actor,7);
      return;
    }
  }
  if ((g_kamuiAnime != 0) && (g_kamuiAnime->frame != 0)) {
    g_kamuiAnime->frame(actor,target);
  }
  return;
}

/* The special's four parts: the first Kamui's, the second a flash over it (its scale 1, 1.07: stopped at its start),
   the third 16 pixels right and 114 up (stopped too). */
void KamuiSpecialParts(SlgActor* actor, SlgPoint* target) {
  int i; int scale[2];
  SlgNewAnimes(g_kamuiAnime->parts,actor->anime,4);
  for (i = 0; i < 4; i++) {
    g_kamuiAnime->parts[i]->x = 0;
    g_kamuiAnime->parts[i]->y = 0;
  }
  g_kamuiAnime->target.x = 0;
  g_kamuiAnime->target.y = 0;
  g_kamuiAnime->parts[0]->flags = 1;
  SlgPlayAnime(g_kamuiAnime->images,0,g_kamuiAnime->parts[0],4);
  g_kamuiAnime->parts[1]->depth = g_kamuiAnime->parts[0]->depth + 2;
  SlgPlayAnime(g_kamuiAnime->images2,0xc,g_kamuiAnime->parts[1],4);
  scale[0] = 0x10000; scale[1] = 0x11249;
  SlgScaleAnime(g_kamuiAnime->parts[1]->handle,scale);
  PauseAnime(g_kamuiAnime->parts[1]->handle,1);
  HideAnime(g_kamuiAnime->parts[1]->handle);
  g_kamuiAnime->parts[2]->flags = 0;
  g_kamuiAnime->parts[2]->depth = g_kamuiAnime->parts[0]->depth - 1;
  g_kamuiAnime->parts[2]->x = 0x100000;
  g_kamuiAnime->parts[2]->y = 0xff8e0000;
  SlgPlayAnime(g_kamuiAnime->images2,5,g_kamuiAnime->parts[2],4);
  PauseAnime(g_kamuiAnime->parts[2]->handle,1);
  HideAnime(g_kamuiAnime->parts[2]->handle);
  g_kamuiAnime->partCount = 1;
  SlgHideDamageMembers((short)g_slgDamageCount);
}

/* Loads the special's picture (plane 12's image 0) and starts the line scroll (with image 1), and clears the SLG's
   flags 2 and 4 (unclear). */
void KamuiLoadPicture(SlgActor* actor)
{
  extern unsigned short g_slgFlags;
  int SlgLoadAttackBgRect(SlgActor*,int,int,RECT*);
  int GetSurface(unsigned);
  int NewSpriteFromSurface(int,int,int,RECT*,int);
  int SlgLoadAttackBg(SlgActor*,int,int);
  int SlgStartLineScroll(int,int,int,int,int,int,int,int,int,const char*);
  void SlgSetLineScrollAmplitude(int,int,int,int);
  void SlgSetLineScrollWave(int,int,int);
  RECT rect;
  g_kamuiPicture = 0;
  if (SlgLoadAttackBgRect(actor, 0, 12, &rect))
    g_kamuiPicture = NewSpriteFromSurface(0, 0, GetSurface(12), &rect, 0);
  g_kamuiLineScroll = 0;
  if (SlgLoadAttackBg(actor, 1, 12)) {
    g_kamuiLineScroll = SlgStartLineScroll(12, 0, 0, 0x280, 0x1e0, 2, 4, 0, 0x1ff, "Kamui::LineScroll");
    SlgSetLineScrollAmplitude(g_kamuiLineScroll, 0xc0000, 0xc0000, 0);
    SlgSetLineScrollWave(g_kamuiLineScroll, 4, 8);
  }
  g_slgFlags &= 0xfff9;
}

/* Starts a beam: red, in front of Kamui, its four corners at two points (the first two at the first, the others at
   the second). */
void KamuiStartQuad(unsigned int n, SlgPoint *r)
{
    int i = n & 0xffff;
    g_kamuiQuads[i].pos.x = 0;
    g_kamuiQuads[i].pos.y = 0;
    g_kamuiQuads[i].color = 0x7c08;
    g_kamuiQuads[i].corners[0].x = r[0].x;
    g_kamuiQuads[i].corners[0].y = r[0].y;
    g_kamuiQuads[i].corners[1].x = r[0].x;
    g_kamuiQuads[i].corners[1].y = r[0].y;
    r += 1;
    g_kamuiQuads[i].corners[2].x = r[0].x;
    g_kamuiQuads[i].corners[2].y = r[0].y;
    g_kamuiQuads[i].corners[3].x = r[0].x;
    g_kamuiQuads[i].corners[3].y = r[0].y;
    short *z = &g_kamuiQuads[i].z;
    *z = g_kamuiAnime->parts[0]->depth;
    *z += 2;
    g_kamuiQuads[i].shown = 0;
}

/* Draws the first n beams, the last first. */
void KamuiDrawQuads(int n)
{
    int SlgPutPolygon(char*,SlgPolygon*,int);
    extern char D_0053C950;
    short last = n - 1;
    if (last < 0) return;
    int count = last + 1;
    SlgPolygon* p = &g_kamuiQuads[last];
    do {
        SlgPutPolygon(&D_0053C950, p, 4);
        p--;
    } while (--count);
}


void SlgRemovePolygon(SlgPolygon*);
/* Takes the first n beams away. */
void KamuiEraseQuads(short n)
{
    for (short i = n - 1; i >= 0; i--)
        SlgRemovePolygon(&g_kamuiQuads[i]);
}

/* The special's frame function from step 13: the flash (the third part) grows to its size in 100 frames. */
void KamuiGrowFlash(SlgActor* actor, SlgPoint* target){
int now=GetGameTime();
int t=(now>=g_kamuiFlashStart?now-g_kamuiFlashStart:now-g_kamuiFlashStart)*60/1000;
/* (the test on t chooses nothing: steering) */
switch(t>=0 ? (int)g_kamuiAnime->field_8D : (int)g_kamuiAnime->field_8D){
case 0:g_kamuiFlashStart=now;t=1;g_kamuiFlashScaleY=t*0x28f;g_kamuiFlashScaleX=t*0x28f;break;
case 1:g_kamuiFlashScaleX=t*0x28f;g_kamuiFlashScaleY=g_kamuiFlashScaleX;if(g_kamuiFlashScaleX<0x10000)goto done;g_kamuiFlashScaleY=0x10000;g_kamuiFlashScaleX=0x10000;break;
default:goto done;
}
++g_kamuiAnime->field_8D;
done:SlgScaleAnime(g_kamuiAnime->parts[2]->handle,&g_kamuiFlashScaleX);
}

SlgTask* SlgStartAnimeDataTask(void (*run)(SlgTask*), int size, const char* name);   /* starts a task with its sprite */
void KamuiRain(SlgTask*);
/* Starts a hit on every target ("Kamui::Damage%d", the task's index the target's number), then the rain. */
int KamuiStartDamage()
{
  void KamuiDamage(SlgTask*); void KamuiStartRain();
  char buffer[256];
  int (__cdecl *format)(char*,const char*,...) = wsprintfA;
  for (short i = 0; i < g_slgDamageCount; ++i) {
    format(buffer, "Kamui::Damage%d", i);
    SlgTask* task = SlgStartAnimeDataTask(KamuiDamage, 0x40, buffer);
    task->arg = (char)i;
  }
  KamuiStartRain();
  return 1;
}

/* Starts the rain: 20 drops ("Kamui::Rain%d"). */
void KamuiStartRain()
{
  char buffer[256];
  int (__cdecl *format)(char*,const char*,...) = wsprintfA;
  for (int i = 0; i < 20; ++i) {
    format(buffer, "Kamui::Rain%d", i);
    SlgStartAnimeDataTask(KamuiRain, 0x40, buffer);
  }
}

extern signed char g_slgDamageMembers[];

/* The data of a drop's task and of a hit's (0x40 bytes). */
struct KamuiRainData {
    SlgAnime* sprite;          /* +0x00 */
    int pad_04[2];              /* +0x04 */
    SlgPoint pos;               /* +0x0C 16.16 from the screen's middle */
    SlgPoint start;             /* +0x14 where its fall started */
    int vx, vy;                 /* +0x1C a frame */
    int pad_24[2];              /* +0x24 */
    int scaleX, scaleY;         /* +0x2C */
    int pad_34[2];              /* +0x34 */
    char targetActor;           /* +0x3C a hit's: the target's actor */
    char pad_3D[3];             /* +0x3D */
};
LAYOUT_CHECK(KamuiRainData, sizeof(KamuiRainData) == 0x40 && OFFSET_IS(KamuiRainData, vx, 0x1C) &&
             OFFSET_IS(KamuiRainData, targetActor, 0x3C));

void SlgMoveAnime(int,int*);
int SlgRand();
int IsAnimeFinished(int);
void SlgEndAnimeDataTask(SlgTask*);
/* (every access re-reads task->data, as the game's) */
#define DROP ((KamuiRainData*)task->data[0])
/* A drop of rain: from a random place above, falling at one of four speeds (the slower, the smaller), over and
   over from the top, until the rain ends (g_kamuiRainState 2). */
void KamuiRain(SlgTask* task) {
switch(task->state){
case 1: {
DROP->pos.x=DROP->vx*task->frames+DROP->start.x;
DROP->pos.y=DROP->vy*task->frames+DROP->start.y;
SlgMoveAnime(DROP->sprite->handle,&DROP->pos.x);
if(DROP->pos.y>0x1000000){
if(g_kamuiRainState==2){SlgEndAnimeDataTask(task);return;}
DROP->pos.y=0xfe000000;
task->startTime=task->now;
DROP->start=DROP->pos;
task->startTime=task->now;}
return;}
case 0: {
DROP->sprite->depth=0xfbc4;
DROP->sprite->flags=0;
DROP->pos.x=((SlgRand()&0x3ff)-0x100)<<16;
DROP->pos.y=((SlgRand()&0x1ff)-0x100)<<16;
SlgPlayAnime(g_kamuiAnime->images2,0xa,DROP->sprite,4);
switch(SlgRand()&7){
case 0:
DROP->vx=0xfff88000;
DROP->vy=0xf0000;
DROP->scaleX=0x20000;
DROP->scaleY=0x20000;break;
case 1: case 7:
DROP->vx=0xfffa0000;
DROP->vy=0xc0000;
DROP->scaleX=0x10000;
DROP->scaleY=0x10000;break;
case 2: case 4:
DROP->vx=0xfffb8000;
DROP->vy=0x80000;
DROP->scaleX=0x8000;
DROP->scaleY=0x8000;break;
case 3: case 5: case 6:
DROP->vx=0xfffd0000;
DROP->vy=0x60000;
DROP->scaleX=0x4000;
DROP->scaleY=0x4000;break;}
SlgScaleAnime(DROP->sprite->handle,&DROP->scaleX);
DROP->vx<<=1;
DROP->vy<<=1;
task->startTime=task->now;
DROP->start=DROP->pos;
++task->state;return;}
}}

/* A hit on a target: drawn over it (on the screen), its first animation, until the rain ends (g_kamuiRainState 2)
   its second, then two more. */
void KamuiDamage(SlgTask* task) {
switch(task->state){
case 0:{
signed char id=g_slgDamageMembers[task->arg];
SlgActor* t=&g_slgState.actors[id];
DROP->targetActor=id;
DROP->pos.x=t->x-((g_slgState.scrollX+320)*65536);
DROP->pos.y=t->y-((g_slgState.scrollY+216)*65536)-t->height;
DROP->sprite->depth=t->anime->depth-1;
DROP->sprite->flags=1;
SlgPlayAnime(g_kamuiAnime->images2,7,DROP->sprite,4);
++task->state;return;}
case 1: SlgMoveAnime(DROP->sprite->handle,&DROP->pos.x); if(IsAnimeFinished(DROP->sprite->handle)){DROP->sprite->flags=0; SlgPlayAnime(g_kamuiAnime->images2,8,DROP->sprite,4); SlgMoveAnime(DROP->sprite->handle,&DROP->pos.x); ++task->state;} break;
case 2: SlgMoveAnime(DROP->sprite->handle,&DROP->pos.x); if(g_kamuiRainState==2){DROP->sprite->flags=1; SlgPlayAnime(g_kamuiAnime->images2,9,DROP->sprite,4); SlgMoveAnime(DROP->sprite->handle,&DROP->pos.x); ++task->state;} break;
case 3: SlgMoveAnime(DROP->sprite->handle,&DROP->pos.x); if(IsAnimeFinished(DROP->sprite->handle)){DROP->sprite->flags=1; SlgPlayAnime(g_kamuiAnime->images2,11,DROP->sprite,4); SlgMoveAnime(DROP->sprite->handle,&DROP->pos.x); ++task->state;} break;
case 4: SlgMoveAnime(DROP->sprite->handle,&DROP->pos.x); if(IsAnimeFinished(DROP->sprite->handle))SlgEndAnimeDataTask(task); break;
}}
#undef DROP
