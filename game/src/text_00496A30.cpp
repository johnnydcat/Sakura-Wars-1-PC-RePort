/* 42 functions from 0x00496A30 to 0x0049BA70: one of the game's original objects (the Samurai's attacks, entry points
   SamuraiAttack, SamuraiAttack2, SamuraiAttack3, SamuraiAttack4 and SamuraiAttack5: attacks 25, 24, 23, 22 and 21 of
   g_attacks; its .data from 0x5473F0: sprite, point and motion tables, then its strings). As Karin's, the steps of
   the first three are kept in the actor's sprite's state.
   SamuraiAttack: the normal slashes along the ground to the target; the special shows a picture with four turning
   fans and four flames, then two hits. SamuraiAttack2: the normal hits every target; the special raises pillars
   that fly up while the screen shakes and debris rains, then thirteen drops fall around the target. SamuraiAttack3:
   the normal is the body and five parts; the special rains sparks, gathers twelve orbs with trails that fly up,
   then thirteen meteors fall on the target. SamuraiAttack4 and 5 share their special (SamuraiSpecial4: the target
   moved aside, fire balls ("Samurai::Special:FireBall"), the screen in 240 lines crossfaded and waved
   ("Samurai::Special:CalcChange", "Samurai::Special:LineScroll")); their normal is GkannaAttack2Run, another file's. */
#include "common.h"
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "slg.h"
extern char D_0053C950;
extern unsigned short g_slgFlags;
extern int D_00AFE200;


/* The object's data, in the order the game has it. */
unsigned short D_005473F0[8] = {3, 4, 5, 6, 6, 5, 4, 3};
SlgPoint D_00547400[4] = {{-0x780000, 0x0}, {-0x280000, 0x0}, {0x280000, 0x0}, {0x780000, 0x0}};
unsigned short D_00547420[8] = {3, 4, 5, 6, 6, 5, 4, 3};
unsigned short D_00547430[4] = {1, 1, 8, 8};
unsigned short D_00547438[4] = {0, 16, 0, 16};
short D_00547440[4] = {-1, -1, -2, -2};
int D_00547448[4][2] = {{-0x500000, 0}, {0x500000, 0}, {-0x500000, 0}, {0x500000, 0}};
char D_00547468[4] = {0, 0, 1, 1};
int D_0054746C = 0x80001; /* (nothing refers to it by its address) */
char D_00547470[8] = {0, 0, 2, 0, 0, 0, 2, 0};
char D_00547478[8] = {2, 0, 1, 0, 1, 0, 2, 0};
unsigned short D_00547480[4] = {2, 9, 0xfffc, 0xfff8};
SlgPoint D_00547488[4] = {{0x300000, -0x180000}, {0x300000, 0x180000}, {-0x300000, 0x180000}, {-0x300000, -0x180000}};
int D_005474A8[2] = {-0xc00000, 0};
u8 D_005474B0[8] = {0, 0, 1, 0, 1, 0, 0, 0};
u8 D_005474B8[24] = {0, 0, 1, 0, 1, 0, 0, 0, 7, 0, 6, 0, 6, 0, 7, 0, 255, 255, 5, 0, 5, 0, 255, 255};
u8 D_005474D0[24] = {1, 0, 255, 255, 255, 255, 1, 0, 1, 0, 255, 255, 255, 255, 1, 0, 255, 255, 1, 0, 1, 0, 255, 255};
u8 D_005474E8[8] = {255, 255, 1, 0, 1, 0, 255, 255};
u8 D_005474F0[8] = {6, 0, 23, 0, 23, 0, 6, 0};
u8 D_005474F8[16] = {0, 0, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 232, 255};
u8 D_00547508[128] = {0, 0, 220, 255, 0, 0, 221, 255, 0, 0, 222, 255, 0, 0, 223, 255, 0, 0, 224, 255, 0, 0, 225, 255, 0, 0, 226, 255, 0, 0, 228, 255, 0, 0, 229, 255, 0, 0, 231, 255, 0, 0, 233, 255, 0, 0, 235, 255, 0, 0, 237, 255, 0, 0, 240, 255, 0, 0, 244, 255, 0, 0, 248, 255, 0, 0, 0, 0, 0, 0, 255, 255, 0, 0, 254, 255, 0, 0, 253, 255, 0, 0, 253, 255, 0, 0, 252, 255, 0, 0, 252, 255, 0, 0, 253, 255, 0, 0, 254, 255, 0, 0, 255, 255, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 2, 0, 0, 0, 3, 0, 0, 0, 5, 0, 0, 0, 7, 0};
u8 D_00547588[128] = {0, 0, 232, 255, 0, 0, 230, 255, 0, 0, 229, 255, 0, 0, 227, 255, 0, 0, 226, 255, 0, 0, 225, 255, 0, 0, 225, 255, 0, 0, 224, 255, 0, 0, 224, 255, 0, 0, 224, 255, 0, 0, 225, 255, 0, 0, 225, 255, 0, 0, 226, 255, 0, 0, 227, 255, 0, 0, 228, 255, 0, 0, 229, 255, 0, 0, 230, 255, 0, 0, 232, 255, 0, 0, 233, 255, 0, 0, 235, 255, 0, 0, 237, 255, 0, 0, 240, 255, 0, 0, 237, 255, 0, 0, 235, 255, 0, 0, 234, 255, 0, 0, 233, 255, 0, 0, 233, 255, 0, 0, 232, 255, 0, 0, 232, 255, 0, 0, 233, 255, 0, 0, 233, 255, 0, 0, 234, 255};
u8 D_00547608[8] = {9, 0, 8, 0, 3, 0, 10, 0};
u8 D_00547610[8] = {6, 0, 23, 0, 23, 0, 6, 0};
SlgPoint D_00547618[4] = {{0x180000, -0xc0000}, {0x180000, 0xc0000}, {-0x180000, 0xc0000}, {-0x180000, -0xc0000}};
unsigned short D_00547638[8] = {2, 3, 4, 5, 6, 10, 11, 12};
short D_00547648[8] = {-8, -12, 8, 16, 12, -16, -16, -16};
SlgPoint D_00547658[8] = {{-0x1000000, 0x500000}, {0x1000000, 0xb00000}, {0xe00000, 0x300000}, {0x200000, -0x400000}, {-0x600000, -0x200000}, {0x1100000, 0x1400000}, {0x700000, 0x1400000}, {-0xd00000, 0x1400000}};
unsigned short D_00547698[5] = {7, 8, 8, 9, 9};
short D_005476A4[5] = {-8, 12, 16, 12, 16};
SlgPoint D_005476B0[5] = {{0xf00000, 0x700000}, {-0x1000000, 0x100000}, {-0x1000000, -0x200000}, {0xe00000, 0x0}, {0xe00000, -0x400000}};
unsigned short D_005476D8[2] = {12, 10};
short D_005476DC[2] = {-16, -16};
int D_005476E0[4] = {0xc00000, 0x1400000, -0x300000, 0x1400000};
unsigned short D_005476F0[4] = {0, 1, 21, 22};
int D_005476F8[26] = {0x180000, 0xc0000, -0x180000, 0xc0000, -0x180000, -0xc0000, 0x180000, -0xc0000, 0, 0x180000, -0x300000, 0, 0, -0x180000, 0x300000, 0, 0x300000, 0x180000, -0x300000, 0x180000, -0x300000, -0x180000, 0x300000, -0x180000, 0, 0};
short D_00547760[12] = {-1, -1, 1, 1, -1, -1, 1, 1, -1, -1, 1, 1};
unsigned short D_00547778[4] = {3, 2, 2, 3};
unsigned short D_00547780[4] = {1, 0, 0, 1};
unsigned short D_00547788[4] = {1, 0, 0, 1};
short D_00547790[4] = {-1, -1, -1, -1};
short D_00547798[12] = {-4, -4, -4, -4, -4, -4, 4, 4, 4, 4, 4, 4};
int D_005477B0[26] = {0x180000, 0xc0000, -0x180000, 0xc0000, -0x180000, -0xc0000, 0x180000, -0xc0000, 0, 0x180000, -0x300000, 0, 0, -0x180000, 0x300000, 0, 0x300000, 0x180000, -0x300000, 0x180000, -0x300000, -0x180000, 0x300000, -0x180000, 0, 0};
short D_00547818[12] = {-1, -1, 1, 1, -1, -1, 1, 1, -1, -1, 1, 1};
short D_00547830[12] = {-1, -1, 1, 1, -1, -1, 1, 1, -1, -1, 1, 1};
char D_00547848[8] = {2, 0, 0, 0, 0, 0, 2, 0};
unsigned short D_00547850[4] = {1, 0, 0, 1};
unsigned short D_00547858[12] = {2, 0, 0, 2, 3, 1, 1, 3, 9, 8, 8, 9};
unsigned short D_00547870[12] = {0xffff, 0xffff, 0xffff, 0xffff, 1, 1, 1, 1, 0xffff, 0xffff, 0xffff, 0xffff};
unsigned short D_00547888[8] = {6, 4, 4, 6, 7, 5, 5, 7};
unsigned short D_00547898[8] = {1, 0xffff, 0xffff, 1, 1, 0xffff, 0xffff, 1};

/* The first attack's special's state (0xA8 bytes, operator new'd). */
struct SamuraiSpecialState {
    int images;                         /* +0x00 image set 7 */
    int images2;                        /* +0x04 image set 8 */
    SlgAnime* body;                    /* +0x08 */
    SlgAnime* part;                    /* +0x0C images2's animation 0, then 7 or 10 */
    SlgAnime* fans[4];                 /* +0x10 SamuraiFans' */
    SlgAnime* flames[4];               /* +0x20 SamuraiFlames' */
    SlgAnime* hits[2];                 /* +0x30 */
    unsigned short fanAngles[4];        /* +0x38 0-511 */
    short fanStates[4];                 /* +0x40 -1, then the side shown (0, 1); 100 when turned */
    int fanWait;                        /* +0x48 frames to the next fan */
    unsigned fanCount;                  /* +0x4C fans turning */
    int flameWait;                      /* +0x50 */
    unsigned flameCount;                /* +0x54 */
    int fanStart;                       /* +0x58 */
    int fanStarts[4];                   /* +0x5C */
    int flameStart;                     /* +0x6C */
    int field_70[8];                    /* +0x70 */
    short field_90;                     /* +0x90 0 (set, never read here) */
    char field_92;                      /* +0x92 0 (set, never read here) */
    char field_93;                      /* +0x93 */
    int field_94;                       /* +0x94 0 (set, never read here) */
    int field_98;                       /* +0x98 */
    int wait;                           /* +0x9C frames before the fans */
    int picture;                        /* +0xA0 a sprite made from plane 12 */
    int shown;                          /* +0xA4 the picture drawn */
};
LAYOUT_CHECK(SamuraiSpecialState, sizeof(SamuraiSpecialState) == 0xA8 && OFFSET_IS(SamuraiSpecialState, fanStarts, 0x5C) &&
             OFFSET_IS(SamuraiSpecialState, wait, 0x9C) && OFFSET_IS(SamuraiSpecialState, shown, 0xA4));

/* The first attack's normal's state (0xA8 bytes, operator new'd). */
struct SamuraiNormalState {
    int images;                         /* +0x00 image set 5 */
    int images2;                        /* +0x04 image set 6 */
    SlgAnime* body;                    /* +0x08 */
    SlgAnime* parts[3];                /* +0x0C */
    SlgAnime* slashes[5];              /* +0x18 along the ground */
    SlgAnime* hits[5];                 /* +0x2C on the tiles ahead (a target's, or the tile) */
    SlgAnime* hits2[5];                /* +0x40 */
    unsigned slashCount;                /* +0x54 started */
    int field_58;                       /* +0x58 */
    int slashFrames[5];                 /* +0x5C index in D_00547508 / D_00547588 (0) */
    int hitTarget[5];                   /* +0x70 1: a target on the tile */
    unsigned hitCount;                  /* +0x84 started */
    unsigned tiles;                     /* +0x88 SlgCountSameTilesAhead's: tiles ahead (up to 5) */
    int field_8C[2];                    /* +0x8C */
    int slashStarts[5];                 /* +0x94 */
};
LAYOUT_CHECK(SamuraiNormalState, sizeof(SamuraiNormalState) == 0xA8 && OFFSET_IS(SamuraiNormalState, slashCount, 0x54) &&
             OFFSET_IS(SamuraiNormalState, tiles, 0x88) && OFFSET_IS(SamuraiNormalState, slashStarts, 0x94));

int g_samuraiStart = 0;
SamuraiNormalState *g_samuraiNormal = 0;
SamuraiSpecialState *g_samuraiSpecial = 0;
int D_00AFA924[154] = {0}; /* (nothing refers to it by its address) */
int g_samuraiStart2 = 0;
struct SamuraiNormal2State *g_samuraiNormal2 = 0;
struct SamuraiSpecial2State *g_samuraiSpecial2 = 0;
int D_00AFAB98[2] = {0}; /* (nothing refers to it by its address) */
struct SamuraiNormal3State *g_samuraiNormal3 = 0;
struct SamuraiSpecial3State *g_samuraiSpecial3 = 0;
int D_00AFABA8[2] = {0}; /* (nothing refers to it by its address) */
int g_samuraiStart4 = 0;
int g_samuraiFireBalls = 0;
int g_samuraiTargetX = 0;
int g_samuraiTargetY = 0;
int g_samuraiTargetIndex = 0;
SlgAttackAnime* g_samuraiAnime = 0;
char g_samuraiDone = 0;
int* g_samuraiShown = 0;          /* the 240 lines shown (SlgPutSprite's) */
int g_samuraiScroll = 0;
int D_00AFABD4 = 0;
int D_00AFABD8 = 0;
int D_00AFABDC[13] = {0}; /* (nothing refers to it by its address) */
int D_00AFAC10 = 0;
int D_00AFAC14 = 0;
int D_00AFAC18[2] = {0}; /* (nothing refers to it by its address) */

int SlgNewAnimes(...);
void SamuraiSpecial(SlgActor*,SlgPoint*);
void SamuraiNormal(SlgActor*,SlgPoint*);

/* The first attack: the special (kind 1) or the normal. */
void SamuraiAttack(SlgActor* actor,SlgPoint* target) { if(actor->unit.attackKind==ATTACK_SPECIAL) { SamuraiSpecial(actor,target); return; } SamuraiNormal(actor,target); }

void SamuraiFansStart(SlgActor*,SlgPoint*,SamuraiSpecialState*);
void SamuraiFans(SlgActor*,SlgPoint*,SamuraiSpecialState*);
void SamuraiFlamesStart(SlgActor*,SlgPoint*,SamuraiSpecialState*);
int SamuraiFlames(SlgActor*,SlgPoint*,SamuraiSpecialState*);
/* The first attack's special (steps 0-9): the picture; the body and its part (shown mirrored, 48 pixels down) and
   the four fans over a fade; after 91 frames the part's animation 7 or 10 and the four flames, fading out
   (BakeAnimeAlpha); the picture faded in, then a fade to the body at the target and two hits on the tiles ahead. */
void SamuraiSpecial(SlgActor *actor, SlgPoint *target)
{
  int SlgLoadUnitImages(...);
  int SlgLoadAttackBgRect(...);
  int GetSurface(...);
  int NewSpriteFromSurface(...);
  int SlgPutSprite(...);
  int SlgSaveAndShowPlane(...);
  int SlgPickAttackVoice(...);
  int SlgPlayAttackVoice(...);
  int SlgReleaseImages(...);
  int SlgSkipAttack(...);
  int SlgHideDamageMembers(short);
  int SlgFadeFromBlack(...);
  int SlgIsFadeDone(...);
  int GetAnimeCurrentFrame(...);
  int StopAnime(...);
  int IsAnimeFinished(...);
  int GetAnimeCount(...);
  int GetAnimeNumber(...);
  int BakeAnimeAlpha(...);
  int RemoveSprBufVar(...);
  int SetSpriteAlpha(...);
  int SetRedraw(...);
  int SlgFreeAnimes(...);
  int SlgFadeToWhite(...);
  int SlgFadeFromWhite(...);
  int SlgRestorePlanes(...);
  int func_0046BBA0(...);
  int SlgShowDamageMembers(short);
  int FreeSpriteVar(...);
  int SlgSnapToCellHeightFx(...);
  signed char SlgTargetAt(...);
  int SlgMapPointToScreen(...);
  int SlgPlayAnimeOnce(...);
  int SlgSetActorState(...);
  int GetGameTime(...), SlgNewAnimes(...), SlgPlayAnimeFlip(int,int,SlgAnime*,int,short), PauseAnime(...), SlgPlayAnime(...);
  char k;
  int now;
  int frames;
  int i;
  int pos[2];
  int rect[4];

  now = GetGameTime();
  frames = (((now >= g_samuraiStart) ? now - g_samuraiStart : now - g_samuraiStart) * 0x3c) / 1000;
  switch(actor->anime->userState) {
  case 0:
    g_samuraiSpecial = (SamuraiSpecialState *)::operator new(0xa8);
    g_samuraiSpecial->images = SlgLoadUnitImages(actor->unitType,7);
    g_samuraiSpecial->images2 = SlgLoadUnitImages(actor->unitType,8);
    if ((g_samuraiSpecial->images != 0) && (g_samuraiSpecial->images2 != 0)) {
      g_samuraiSpecial->picture = 0;
      if (SlgLoadAttackBgRect(actor,0,0xc,rect) != 0) {
        g_samuraiSpecial->picture = NewSpriteFromSurface(0,0,GetSurface(0xc),rect,0);
      }
      g_samuraiSpecial->shown = SlgPutSprite(&D_0053C950,g_samuraiSpecial->picture,0,0,4,0,0x1ff,0);
      SlgSaveAndShowPlane(4,2);
      SlgPickAttackVoice(actor);
      SlgPlayAttackVoice();
      actor->anime->userState++;
      return;
    }
    SlgReleaseImages(&g_samuraiSpecial->images);
    SlgReleaseImages(&g_samuraiSpecial->images2);
    ::operator delete((void*)g_samuraiSpecial);
    SlgSkipAttack(actor);
    return;
  case 1:
    SlgNewAnimes(&g_samuraiSpecial->body,actor->anime,1);
    g_samuraiSpecial->body->flags = 2;
    g_samuraiSpecial->body->x = 0;
    g_samuraiSpecial->body->y = 0x300000;
    SlgPlayAnimeFlip(g_samuraiSpecial->images,0,g_samuraiSpecial->body,4,0x10);
    SlgNewAnimes(&g_samuraiSpecial->part,actor->anime,1);
    g_samuraiSpecial->part->flags = 2;
    g_samuraiSpecial->part->depth = actor->anime->depth + -1;
    g_samuraiSpecial->part->x = 0;
    g_samuraiSpecial->part->y = 0x300000;
    SlgPlayAnimeFlip(g_samuraiSpecial->images2,0,g_samuraiSpecial->part,4,0x10);
    SamuraiFansStart(actor,target,g_samuraiSpecial);
    SlgHideDamageMembers((short)g_slgDamageCount);
    D_00AFE200 = 0;
    SlgFadeFromBlack(0x20);
    g_samuraiSpecial->wait = 0x5b;
    g_samuraiStart = now;
    actor->anime->userState++;
    return;
  case 2:
    SamuraiFans(actor,target,g_samuraiSpecial);
    if (SlgIsFadeDone() != 0) {
      g_samuraiSpecial->body->flags = 1;
      g_samuraiSpecial->part->flags = 1;
      PauseAnime(g_samuraiSpecial->body->handle,0);
      PauseAnime(g_samuraiSpecial->part->handle,0);
      g_samuraiSpecial->field_90 = 0;
    }
    if (g_samuraiSpecial->wait <= frames) {
      actor->anime->userState++;
      return;
    }
    break;
  case 3:
    SamuraiFans(actor,target,g_samuraiSpecial);
    if ((unsigned)GetAnimeCurrentFrame(g_samuraiSpecial->part->handle) >= 0x17) {
      StopAnime(&g_samuraiSpecial->body->handle);
    }
    if (IsAnimeFinished(g_samuraiSpecial->part->handle) != 0) {
      StopAnime(&g_samuraiSpecial->part->handle);
      g_samuraiSpecial->part->flags = 0;
      g_samuraiSpecial->part->depth = actor->anime->depth + -1;
      g_samuraiSpecial->part->x = 0;
      g_samuraiSpecial->part->y = 0x300000;
      if ((unsigned)GetAnimeCount(g_samuraiSpecial->images2) >= 0xb) {
        SlgPlayAnimeFlip(g_samuraiSpecial->images2,10,g_samuraiSpecial->part,4,0x10);
      } else {
        SlgPlayAnimeFlip(g_samuraiSpecial->images2,7,g_samuraiSpecial->part,4,0x10);
      }
      SamuraiFlamesStart(actor,target,g_samuraiSpecial);
      for (i = 0; i < 4; i++) {
        BakeAnimeAlpha(g_samuraiSpecial->images2,GetAnimeNumber(g_samuraiSpecial->fans[i]->handle),0x80);
      }
      g_samuraiSpecial->field_94 = 0;
      g_samuraiStart = now;
      actor->anime->userState++;
      return;
    }
    break;
  case 4:
    SamuraiFans(actor,target,g_samuraiSpecial);
    if (SamuraiFlames(actor,target,g_samuraiSpecial) == 1) {
      RemoveSprBufVar(&g_samuraiSpecial->shown);
      g_samuraiSpecial->shown = SlgPutSprite(&D_0053C950,g_samuraiSpecial->picture,0,0,4,0,0xfffffa00,0);
      SetSpriteAlpha(g_samuraiSpecial->picture,0);
      g_samuraiSpecial->field_92 = 0;
      g_samuraiStart = now;
      actor->anime->userState++;
      SlgPlayAnimeFlip(g_samuraiSpecial->images2,7,g_samuraiSpecial->part,4,0x10);
      return;
    }
    break;
  case 5:
    SamuraiFans(actor,target,g_samuraiSpecial);
    SamuraiFlames(actor,target,g_samuraiSpecial);
    SetSpriteAlpha(g_samuraiSpecial->picture,(frames * 0x100) / 0x1f);
    SetRedraw(4,1);
    if (frames >= 0x1f) {
      SetSpriteAlpha(g_samuraiSpecial->picture,0x100);
      SlgFreeAnimes(&g_samuraiSpecial->part,1);
      SlgFreeAnimes(g_samuraiSpecial->fans,4);
      SlgFreeAnimes(g_samuraiSpecial->flames,4);
      SlgFadeToWhite(0x20);
      g_samuraiSpecial->field_90 = 0;
      actor->anime->userState++;
      return;
    }
    break;
  case 6:
    if (SlgIsFadeDone() != 0) {
      SlgFadeFromWhite(0x20);
      actor->anime->userState++;
      return;
    }
    break;
  case 7:
    SlgRestorePlanes();
    func_0046BBA0();
    g_slgFlags |= 6;
    SlgShowDamageMembers((short)g_slgDamageCount);
    RemoveSprBufVar(&g_samuraiSpecial->shown);
    FreeSpriteVar(&g_samuraiSpecial->picture);
    g_samuraiSpecial->body->flags = 1;
    g_samuraiSpecial->body->x = target->x;
    g_samuraiSpecial->body->y = target->y;
    SlgPlayAnimeFlip(g_samuraiSpecial->images,*(unsigned short *)(D_00547478 + (unsigned)actor->facing * 2),g_samuraiSpecial->body,
                   4,actor->anime->flip);
    actor->anime->userState++;
    return;
  case 8:
    if (SlgIsFadeDone() != 0) {
      D_00AFE200 = 1;
      SlgNewAnimes(g_samuraiSpecial->hits,actor->anime,2);
      for (i = 0; i < 2; i++) {
        SlgSnapToCellHeightFx(pos,D_00547488[actor->facing].x + actor->x,
                       D_00547488[actor->facing].y + actor->y);
        k = SlgTargetAt(pos);
        g_samuraiSpecial->hits[i]->flags = 1;
        g_samuraiSpecial->hits[i]->depth = g_slgState.actors[k].anime->depth + -1;
        SlgMapPointToScreen(&g_samuraiSpecial->hits[i]->x,&g_slgState.actors[k].x);
        g_samuraiSpecial->hits[i]->y = g_samuraiSpecial->hits[i]->y + D_005474A8[i];
        SlgPlayAnime(g_samuraiSpecial->images2,D_00547480[i],g_samuraiSpecial->hits[i],4);
        SlgPlayAnimeOnce(&g_samuraiSpecial->hits[i]->handle);
      }
      actor->anime->userState++;
      return;
    }
    break;
  case 9:
    {
    int count = 0;
    int n = 2;
    SlgAnime** hit = g_samuraiSpecial->hits;
    do {
      if ((*hit)->handle == 0) {
        count = count + 1;
      }
      hit = hit + 1;
      n = n + -1;
    } while (n != 0);
    if (count == 2) {
      SlgFreeAnimes(&g_samuraiSpecial->body,1);
      SlgFreeAnimes(g_samuraiSpecial->hits,2);
      SlgReleaseImages(&g_samuraiSpecial->images);
      SlgReleaseImages(&g_samuraiSpecial->images2);
      ::operator delete((void*)g_samuraiSpecial);
      SlgSetActorState(actor,7);
      actor->anime->userState++;
    }
    }
  }
  return;
}

/* The four fans (D_005473F0's animations) at their places (twice D_00547400's), in front; one starts turning
   every 32 frames (the first now). */
void SamuraiFansStart(SlgActor* actor, SlgPoint* target, SamuraiSpecialState* s)
{
  int SlgPlayAnime(...);
  int GetGameTime(...);
  SlgAnime **p = s->fans;
  SlgNewAnimes(p, actor->anime, 4);
  unsigned short *st = D_005473F0;
  int *it = &(D_00547400[0].y);
  int i = 0;
  do {
    (*p)->depth = actor->anime->depth + 2;
    (*p)->x = it[-1] << 1;
    (*p)->y = it[0] << 1;
    s->fanAngles[i] = 0;
    s->fanStates[i] = (short)0xffff;
    (*p)->flags = 1;
    SlgPlayAnime(s->images2, *st, *p, 4);
    it += 2;
    p++;
    i++;
    st++;
  } while ((int)it < (int)&(D_00547400[4].y));
  s->fanWait = 0x20;
  int t = GetGameTime();
  s->fanStarts[0] = t;
  s->fanStart = t;
  s->fanCount = 1;
}

/* Each fan turning a half turn in 32 frames about its edge (SlgTurnAnime), its side's animation (D_00547420) shown
   as it turns; then the other side, mirrored. */
void SamuraiFans(SlgActor* actor, SlgPoint* target, SamuraiSpecialState* s)
{
  int GetGameTime(...);
  int SlgPlayAnime(...);
  int SlgTurnAnime(...);
  int SlgPlayAnimeFlip(...);

  int t = GetGameTime();
  int last = s->fanStart;
  int frames = ((t >= last) ? (t - last) : (t - last)) * 0x3c / 1000;
  if (s->fanWait <= frames && s->fanCount < 4) {
    s->fanWait = 0x20;
    s->fanStart = t;
    s->fanStarts[s->fanCount] = t;
    s->fanCount += 1;
  }
  unsigned i = 0;
  short *ps = s->fanStates;
  SlgAnime **pi = s->fans;
  do {
    short cur = *ps;
    if (cur <= 1) {
      int val = ((unsigned short)ps[-4] < 0x80 || (unsigned short)ps[-4] > 0x180) ? 0 : 1;   /* (ps[-4]: fanAngles[i]) */
      if (val != cur) {
        *ps = val;
        SlgPlayAnime(s->images2, D_00547420[i + *ps * 4], *pi, 4);
      }
      if (i < s->fanCount) {
        int d = *(volatile int *)&pi[0x13];   /* (fanStarts[i], through the fan's pointer) */
        int f2 = (t - d) * 0x3c / 1000 * 0x200;
        int v = f2 / 64;
        ps[-4] = (short)v;
        if ((unsigned short)v < 0x100)
          SlgTurnAnime((*pi)->handle, v & 0xffff, 0xa0, 0x280);
        else {
          SlgPlayAnimeFlip(s->images2, D_00547420[i + *ps * 4], *pi, 4, 0x10);
          *ps = 100;
        }
      }
    }
    i++;
    pi++;
    ps++;
  } while (i < 4);
}

/* The four flames (D_00547430's animations, flipped by D_00547438), held hidden; the first starts now. */
void SamuraiFlamesStart(SlgActor* actor, SlgPoint* target, SamuraiSpecialState* s) {
 int PauseAnime(...),HideAnime(...),GetGameTime(...);
 int SlgPlayAnimeFlip(int,int,SlgAnime*,int,short);
 SlgAnime** slot=s->flames;
 SlgNewAnimes(slot,actor->anime,4);
 int i=0;
 do {
 (*slot)->flags=0;
 (*slot)->depth=D_00547440[i]+actor->anime->depth;
 (*slot)->x=D_00547448[i][0];
 (*slot)->y=D_00547448[i][1];
 (*slot)->userState=D_00547468[i];
 SlgPlayAnimeFlip(s->images2,D_00547430[i],*slot,4,D_00547438[i]);
 PauseAnime((*slot)->handle,1);
 HideAnime((*slot)->handle);
 ++i; ++slot;
 } while(i<4);
 s->flameWait=1; s->flameCount=0;
 s->flameStart=GetGameTime();
}

/* A flame starts every 20 frames; the flames whose state is set are scaled (D_00547470: 1.0, 2.0). 1 once all
   four have, 84 frames after. */
int SamuraiFlames(SlgActor* actor, SlgPoint* target, SamuraiSpecialState* s)
{
  int GetGameTime(...);
  int PauseAnime(...);
  int SlgScaleAnime(...);

  int t = GetGameTime();
  int last = s->flameStart;
  int frames = ((t >= last) ? (t - last) : (t - last)) * 0x3c / 1000;
  if (s->flameCount < 4) {
    if (s->flameWait < frames) {
      PauseAnime(s->flames[s->flameCount]->handle,0);
      s->flameWait = 0x14;
      s->flameStart = t;
      s->flameCount += 1;
    }
  } else {
    s->flameWait += 1;
  }
  for (unsigned i = 0; i < s->flameCount; i++) {
    SlgAnime* obj = s->flames[i];
    if (obj->userState) SlgScaleAnime(obj->handle,D_00547470);
  }
  if (s->flameCount == 4 && frames > 0x54) return 1;
  return 0;
}

int GetGameTime(...);
int SlgLoadUnitImages(...);
int SlgReleaseImages(...);
int SlgSkipAttack(...);
int SlgPlayAnimeFlip(int, int, SlgAnime*, int, u16);
int SlgCountSameTilesAhead(SlgActor *, u8, int);
int SlgSnapToCellHeightFx(...);
int SlgIsTargetAt(...);
signed char SlgTargetAt(...);
int SlgMapPointToScreen(...);
int SlgPlayAnimeOnce(...);
u16 SlgAnimeFrame(...);
int StopAnime(...);
int SlgMoveAnime(...);
int SlgFreeAnimes(...);
int SlgSetActorState(...);
/* The first attack's normal: the body and three parts by facing; five slashes at the target's place, each
   started at the body's frame D_005474F0 and run 32 frames across (2 pixels a frame, its y along D_00547508 or
   D_00547588); a hit on each of the tiles ahead (SlgCountSameTilesAhead's count, up to 5), a target's or the tile's, from
   the body's frame D_00547610 on. */
void SamuraiNormal(SlgActor *actor,SlgPoint *target)
{
  unsigned index;
  u8 step;
  int i;
  int now;
  int count;
  int tile[2];

  now = GetGameTime();
  count = 0;
  step = actor->anime->userState;
  switch (step) {
case 0: {
    g_samuraiNormal = (SamuraiNormalState *)::operator new(0xa8);
    g_samuraiNormal->images = SlgLoadUnitImages(actor->unitType,5);
    g_samuraiNormal->images2 = SlgLoadUnitImages(actor->unitType,6);
    if ((g_samuraiNormal->images != 0) && (g_samuraiNormal->images2 != 0)) {
      actor->anime->userState++;
      return;
    }
    SlgReleaseImages(&g_samuraiNormal->images);
    SlgReleaseImages(&g_samuraiNormal->images2);
    ::operator delete((void*)g_samuraiNormal);
    SlgSkipAttack(actor);
  }
  break;
    case 1: {
      SlgNewAnimes(&g_samuraiNormal->body,actor->anime,1);
      SlgPlayAnimeFlip(g_samuraiNormal->images,*(u16 *)(D_005474B0 + (u32)actor->facing * 2),
                     g_samuraiNormal->body,4,
                     *(u16 *)&actor->anime->flip);
      SlgNewAnimes(g_samuraiNormal->parts,actor->anime,3);
      do {
        i = ((u32)actor->facing + count * 4) * 2;
        if (*(u16 *)(D_005474B8 + i) != 0xffff) {
          g_samuraiNormal->parts[count]->depth =
               *(short *)(D_005474D0 + i) + actor->anime->depth;
          SlgPlayAnimeFlip(g_samuraiNormal->images2,
                         *(u16 *)(D_005474B8 + ((u32)actor->facing + count * 4) * 2),
                         g_samuraiNormal->parts[count],4,
                         *(u16 *)&actor->anime->flip);
        }
        count = count + 1;
      } while (count < 3);
      SlgNewAnimes(g_samuraiNormal->slashes,actor->anime,5);
      i = 6;
      do {
        ++i;
        g_samuraiNormal->slashes[i-7]->depth =
             *(short *)(D_005474E8 + (u32)actor->facing * 2) +
             actor->anime->depth;
        g_samuraiNormal->slashes[i-7]->x = target->x + *(int *)(D_005474F8 + (u32)actor->facing * 4) * 2;
      } while (i < 11);
      g_samuraiNormal->slashCount = 0;
      g_samuraiNormal->field_58 = 0;
      g_samuraiNormal->tiles = SlgCountSameTilesAhead(actor,actor->facing,5);
      SlgNewAnimes(g_samuraiNormal->hits,actor->anime,5);
      SlgNewAnimes(g_samuraiNormal->hits2,actor->anime,5);
      SlgSnapToCellHeightFx(tile,actor->x,actor->y);
      for (index = 0; index < g_samuraiNormal->tiles; index++) {
          g_samuraiNormal->hits[index]->flags = 1;
          g_samuraiNormal->hits2[index]->flags = 1;
          SlgSnapToCellHeightFx(tile,tile[0] + D_00547618[actor->facing].x * 2,
                         tile[1] + D_00547618[actor->facing].y * 2);
          if (SlgIsTargetAt(tile) == 1) {
            i = (char)SlgTargetAt(tile);
            g_samuraiNormal->hits[index]->depth = g_slgState.actors[i].anime->depth + 1;
            SlgMapPointToScreen(&g_samuraiNormal->hits[index]->x,&g_slgState.actors[i].x);
            g_samuraiNormal->hits2[index]->depth = g_slgState.actors[i].anime->depth + -1;
            SlgMapPointToScreen(&g_samuraiNormal->hits2[index]->x,&g_slgState.actors[i].x);
            g_samuraiNormal->hitTarget[index] = 1;
          }
          else {
            *(u16 *)&g_samuraiNormal->hits[index]->depth = *(u16 *)&actor->anime->depth;
            SlgMapPointToScreen(&g_samuraiNormal->hits[index]->x,tile);
            g_samuraiNormal->hitTarget[index] = 0;
          }
          SlgPlayAnimeFlip(g_samuraiNormal->images2,*(u16 *)(D_00547608 + (u32)actor->facing * 2),
                         g_samuraiNormal->hits2[index],4,0);
          SlgPlayAnimeOnce(&g_samuraiNormal->hits2[index]->handle);
      }
      g_samuraiNormal->hitCount = 0;
      actor->anime->userState++;
      return;
    }
    case 2: {
      count = 0;
      if ((SlgAnimeFrame(g_samuraiNormal->body) >= *(u16 *)(D_005474F0 + (u32)actor->facing * 2)) &&
         (g_samuraiNormal->slashCount < 5)) {
        SlgPlayAnimeFlip(g_samuraiNormal->images2,2,g_samuraiNormal->slashes[g_samuraiNormal->slashCount],4,
                       *(u16 *)&actor->anime->flip);
        g_samuraiNormal->slashFrames[g_samuraiNormal->slashCount] = 0;
        g_samuraiNormal->slashStarts[g_samuraiNormal->slashCount] = now;
        g_samuraiNormal->slashCount = g_samuraiNormal->slashCount + 1;
      }
      for (index = 0; index < g_samuraiNormal->slashCount; index++) {
          if (((now >= g_samuraiNormal->slashStarts[index] ? now - g_samuraiNormal->slashStarts[index] : now - g_samuraiNormal->slashStarts[index]) * 60) / 1000 < 32) {
          switch(actor->facing) {
          case 0:
            g_samuraiNormal->slashes[index]->x += -0x20000;
            g_samuraiNormal->slashes[index]->y = target->y + *(int *)(D_00547508 + g_samuraiNormal->slashFrames[index]*4)*2;
            break;
          case 1:
            g_samuraiNormal->slashes[index]->x += -0x20000;
            g_samuraiNormal->slashes[index]->y = target->y + *(int *)(D_00547588 + g_samuraiNormal->slashFrames[index]*4)*2;
            break;
          case 2:
            g_samuraiNormal->slashes[index]->x += 0x20000;
            g_samuraiNormal->slashes[index]->y = target->y + *(int *)(D_00547588 + g_samuraiNormal->slashFrames[index]*4)*2;
            break;
          case 3:
            g_samuraiNormal->slashes[index]->x += 0x20000;
            g_samuraiNormal->slashes[index]->y = target->y + *(int *)(D_00547508 + g_samuraiNormal->slashFrames[index]*4)*2;
            break;
          }
          SlgMoveAnime(g_samuraiNormal->slashes[index]->handle,
                         &g_samuraiNormal->slashes[index]->x);
          } else { StopAnime(&g_samuraiNormal->slashes[index]->handle); count++; }
      }
      if ((SlgAnimeFrame(g_samuraiNormal->body) >= *(u16 *)(D_00547610 + (u32)actor->facing * 2)) &&
         (g_samuraiNormal->hitCount < g_samuraiNormal->tiles)) {
        SlgPlayAnimeFlip(g_samuraiNormal->images2,4,g_samuraiNormal->hits[g_samuraiNormal->hitCount],4,
                       *(u16 *)&actor->anime->flip);
        SlgPlayAnimeOnce(&g_samuraiNormal->hits[g_samuraiNormal->hitCount]->handle);
        g_samuraiNormal->hitCount = g_samuraiNormal->hitCount + 1;
      }
      for (index = 0; index < g_samuraiNormal->hitCount; index++) {
        if (g_samuraiNormal->hits[index]->handle == 0) count++;
      }
      if (count == g_samuraiNormal->tiles + 5) {
        SlgFreeAnimes(&g_samuraiNormal->body,1);
        SlgFreeAnimes(g_samuraiNormal->parts,3);
        SlgFreeAnimes(g_samuraiNormal->slashes,5);
        SlgFreeAnimes(g_samuraiNormal->hits,5);
        SlgFreeAnimes(g_samuraiNormal->hits2,5);
        SlgReleaseImages(&g_samuraiNormal->images);
        SlgReleaseImages(&g_samuraiNormal->images2);
        ::operator delete((void*)g_samuraiNormal);
        SlgSetActorState(actor,7);
        actor->anime->userState++;
        return;
      }
    }
  }
  return;
}


void SamuraiSpecial2(SlgActor*,SlgPoint*);
void SamuraiNormal2(SlgActor*,SlgPoint*);
/* The second attack's special's state (0x3C0 bytes, operator new'd). */
struct SamuraiSpecial2State {
    int images;                         /* +0x000 image set 7 */
    int images2;                        /* +0x004 image set 8 */
    SlgAnime* body;                    /* +0x008 */
    SlgAnime* part;                    /* +0x00C images2's animations 13, 19 */
    SlgAnime* pillars[8];              /* +0x010 SamuraiPillars' */
    SlgAnime* pillars2[5];             /* +0x030 */
    SlgAnime* pillars3[2];             /* +0x044 SamuraiPillars2's */
    SlgAnime* rain[12];                /* +0x04C SamuraiRain's */
    SlgAnime* big;                     /* +0x07C animation 14, at the right */
    SlgAnime* drops[13];               /* +0x080 SamuraiDrops' */
    int pillarSpeeds[8];                /* +0x0B4 upwards, a frame */
    int pillarDelays[8];                /* +0x0D4 frames before each shows (0 once shown) */
    int pillarStarts[8];                /* +0x0F4 */
    SlgPoint pillarPos[8];              /* +0x114 */
    int pillar2Speeds[5];               /* +0x154 */
    int pillar2Delays[5];               /* +0x168 */
    int pillar2Starts[5];               /* +0x17C */
    SlgPoint pillar2Pos[5];             /* +0x190 */
    int pillar3Speeds[2];               /* +0x1B8 */
    int pillar3Delays[2];               /* +0x1C0 */
    int pillar3Starts[2];               /* +0x1C8 */
    SlgPoint pillar3Pos[2];             /* +0x1D0 */
    unsigned rainCount;                 /* +0x1E0 */
    int rainWait;                       /* +0x1E4 */
    int rainStart;                      /* +0x1E8 */
    int field_1EC;                      /* +0x1EC */
    int shakeX;                         /* +0x1F0 the screen's offset (16.16), swinging */
    int shakeStep;                      /* +0x1F4 */
    int shakeWait;                      /* +0x1F8 */
    int shakeStart;                     /* +0x1FC */
    SlgPoint dropTargets[13];           /* +0x200 the tiles they fall on */
    int dropSpeeds[13];                 /* +0x268 */
    int dropHits[13];                   /* +0x29C 1: a target on the tile */
    int dropWaits[13];                  /* +0x2D0 */
    int dropWait;                       /* +0x304 */
    unsigned dropCount;                 /* +0x308 */
    int dropStart;                      /* +0x30C */
    int dropStarts[13];                 /* +0x310 */
    SlgPoint dropStartPos[13];          /* +0x344 */
    unsigned short field_3AC;           /* +0x3AC 0 or 255 (set, never read here) */
    short field_3AE;                    /* +0x3AE */
    int field_3B0;                      /* +0x3B0 */
    int wait;                           /* +0x3B4 */
    int picture;                        /* +0x3B8 a sprite made from plane 4 */
    int shown;                          /* +0x3BC */
};
LAYOUT_CHECK(SamuraiSpecial2State, sizeof(SamuraiSpecial2State) == 0x3C0 && OFFSET_IS(SamuraiSpecial2State, pillarSpeeds, 0xB4) &&
             OFFSET_IS(SamuraiSpecial2State, rainCount, 0x1E0) && OFFSET_IS(SamuraiSpecial2State, dropTargets, 0x200) &&
             OFFSET_IS(SamuraiSpecial2State, dropStartPos, 0x344) && OFFSET_IS(SamuraiSpecial2State, shown, 0x3BC));

/* The second attack's normal's state (24 bytes, operator new'd). */
struct SamuraiNormal2State {
    int images;                         /* +0x00 image set 5 */
    int images2;                        /* +0x04 image set 6 */
    SlgAnime* body;                    /* +0x08 */
    SlgAnime* part;                    /* +0x0C */
    SlgAnime* hits[2];                 /* +0x10 one per target (more than two run past the state: the game's) */
};
LAYOUT_CHECK(SamuraiNormal2State, sizeof(SamuraiNormal2State) == 24 && OFFSET_IS(SamuraiNormal2State, hits, 0x10));

/* The second attack: the special (kind 1) or the normal. */
void SamuraiAttack2(SlgActor* actor,SlgPoint* target) { if(actor->unit.attackKind==ATTACK_SPECIAL) { SamuraiSpecial2(actor,target); return; } SamuraiNormal2(actor,target); }

/* The second attack's special (steps 0-10): the picture; the body and its part (mirrored, 96 pixels down) over a
   fade; the debris rains; the pillars, the big part and the shaking screen; the pillars fly up; then over a fade
   the body at the target and the thirteen drops. */
void SamuraiSpecial2(SlgActor *actor, SlgPoint *target)
{
  int SlgLoadUnitImages(...),SlgLoadAttackBgRect(...),NewSpriteFromSurface(...),SlgClearPlane(...),SlgPutSprite(...),SlgSaveAndShowPlane(...),SlgPickAttackVoice(...),SlgPlayAttackVoice(...),SlgReleaseImages(...),SlgSkipAttack(...),SlgFadeFromBlack(...),SlgIsFadeDone(...),PauseAnime(...),IsAnimeFinished(...),SamuraiRainStart(...),SamuraiRain(...),SamuraiPillarsStart(...),SamuraiShakeStart(...),SlgPlayAnime(...),SamuraiShake(...),SamuraiPillarsHold(...),SamuraiPillars2Start(...),SamuraiPillars2(...),SamuraiPillars(...),SlgFadeToWhite(...),RemoveSprBufVar(...),FreeSpriteVar(...),SlgRestorePlanes(...),func_0046BBA0(...),SlgShowDamageMembers(short),SamuraiDropsStart(...),SamuraiDrops(...),SlgFadeFromWhite(...);
  int SlgHideDamageMembers(short);
  int GetSurface(int);
  int rect[4];
  int pos[2];
  int now;
  int frames;

  now = GetGameTime();
  frames = (now >= g_samuraiStart2 ? now - g_samuraiStart2 : now - g_samuraiStart2) * 0x3c / 1000;
  switch(actor->anime->userState) {
  case 0:
    g_samuraiSpecial2 = (SamuraiSpecial2State *)::operator new(0x3c0);
    g_samuraiSpecial2->images = SlgLoadUnitImages(actor->unitType,7);
    g_samuraiSpecial2->images2 = SlgLoadUnitImages(actor->unitType,8);
    if ((g_samuraiSpecial2->images != 0) && (g_samuraiSpecial2->images2 != 0)) {
      g_samuraiSpecial2->picture = 0;
      if (SlgLoadAttackBgRect(actor,0,4,rect) != 0) {
        g_samuraiSpecial2->picture = NewSpriteFromSurface(0,0,GetSurface(4),rect,0);
      }
      SlgClearPlane(4);
      g_samuraiSpecial2->shown = SlgPutSprite(&D_0053C950,g_samuraiSpecial2->picture,0,0,4,0,0x1ff,0);
      SlgSaveAndShowPlane(4,2);
      SlgPickAttackVoice(actor);
      SlgPlayAttackVoice();
      actor->anime->userState = actor->anime->userState + 1;
      return;
    }
    SlgReleaseImages(&g_samuraiSpecial2->images);
    SlgReleaseImages(&g_samuraiSpecial2->images2);
    ::operator delete((void*)g_samuraiSpecial2);
    SlgSkipAttack(actor);
    return;
  case 1:
    SlgNewAnimes(&g_samuraiSpecial2->body,actor->anime,1);
    g_samuraiSpecial2->body->flags = 2;
    g_samuraiSpecial2->body->x = 0;
    g_samuraiSpecial2->body->y = 0x600000;
    SlgPlayAnimeFlip(g_samuraiSpecial2->images,0,g_samuraiSpecial2->body,4,0x10);
    SlgNewAnimes(&g_samuraiSpecial2->part,actor->anime,1);
    g_samuraiSpecial2->part->flags = 2;
    g_samuraiSpecial2->part->depth = actor->anime->depth - 1;
    g_samuraiSpecial2->part->x = 0;
    g_samuraiSpecial2->part->y = 0x600000;
    SlgPlayAnimeFlip(g_samuraiSpecial2->images2,0xd,g_samuraiSpecial2->part,4,0x10);
    SlgHideDamageMembers((short)g_slgDamageCount);
    D_00AFE200 = 0;
    SlgFadeFromBlack(0x20);
    actor->anime->userState = actor->anime->userState + 1;
  case 2:
    if (SlgIsFadeDone() != 0) {
      g_samuraiSpecial2->field_3AC = 0;
      g_samuraiSpecial2->body->flags = 1;
      g_samuraiSpecial2->part->flags = 1;
      PauseAnime(g_samuraiSpecial2->body->handle,0);
      PauseAnime(g_samuraiSpecial2->part->handle,0);
      actor->anime->userState = actor->anime->userState + 1;
      return;
    }
    break;
  case 3:
    if ((IsAnimeFinished(g_samuraiSpecial2->body->handle) != 0) &&
       (IsAnimeFinished(g_samuraiSpecial2->part->handle) != 0)) {
      StopAnime(&g_samuraiSpecial2->body->handle);
      g_samuraiSpecial2->body->flags = 0;
      g_samuraiSpecial2->body->x = 0;
      g_samuraiSpecial2->body->y = 0x600000;
      SlgPlayAnimeFlip(g_samuraiSpecial2->images,1,g_samuraiSpecial2->body,4,0x10);
      StopAnime(&g_samuraiSpecial2->part->handle);
      g_samuraiSpecial2->part->flags = 0;
      g_samuraiSpecial2->part->depth = actor->anime->depth - 1;
      g_samuraiSpecial2->part->x = 0;
      g_samuraiSpecial2->part->y = 0x600000;
      SlgPlayAnimeFlip(g_samuraiSpecial2->images2,0x13,g_samuraiSpecial2->part,4,0x10);
      SamuraiRainStart(actor,target,g_samuraiSpecial2);
      g_samuraiSpecial2->wait = 0x40;
      g_samuraiStart2 = now;
      actor->anime->userState = actor->anime->userState + 1;
      return;
    }
    break;
  case 4:
    SamuraiRain(actor,target,g_samuraiSpecial2);
    if (g_samuraiSpecial2->wait <= frames) {
      SamuraiPillarsStart(actor,target,g_samuraiSpecial2);
      SamuraiShakeStart(actor,target,g_samuraiSpecial2);
      SlgNewAnimes(&g_samuraiSpecial2->big,actor->anime,1);
      g_samuraiSpecial2->big->flags = 1;
      g_samuraiSpecial2->big->depth = 0x1ff;
      g_samuraiSpecial2->big->x = 0x1100000;
      g_samuraiSpecial2->big->y = 0xe00000;
      SlgPlayAnime(g_samuraiSpecial2->images2,0xe,g_samuraiSpecial2->big,4);
      g_samuraiSpecial2->wait = 0x40;
      g_samuraiStart2 = now;
      actor->anime->userState = actor->anime->userState + 1;
      return;
    }
    break;
  case 5:
    SamuraiShake(actor,target,g_samuraiSpecial2);
    pos[0] = g_samuraiSpecial2->big->x + g_samuraiSpecial2->shakeX;
    pos[1] = g_samuraiSpecial2->big->y;
    SlgMoveAnime(g_samuraiSpecial2->big->handle,pos);
    SamuraiPillarsHold(actor,target,g_samuraiSpecial2);
    SamuraiRain(actor,target,g_samuraiSpecial2);
    if (g_samuraiSpecial2->wait <= frames) {
      SamuraiPillars2Start(actor,target,g_samuraiSpecial2);
      actor->anime->userState = actor->anime->userState + 1;
      return;
    }
    break;
  case 6:
    SamuraiShake(actor,target,g_samuraiSpecial2);
    pos[0] = g_samuraiSpecial2->big->x + g_samuraiSpecial2->shakeX;
    pos[1] = g_samuraiSpecial2->big->y;
    SlgMoveAnime(g_samuraiSpecial2->big->handle,pos);
    SamuraiRain(actor,target,g_samuraiSpecial2);
    SamuraiPillars2(actor,target,g_samuraiSpecial2);
    if (SamuraiPillars(actor,target,g_samuraiSpecial2) == 1) {
      SlgFreeAnimes(g_samuraiSpecial2->pillars,8);
      SlgFreeAnimes(g_samuraiSpecial2->pillars2,5);
      SlgFadeToWhite(0x20);
      actor->anime->userState = actor->anime->userState + 1;
      return;
    }
    break;
  case 7:
    SamuraiShake(actor,target,g_samuraiSpecial2);
    pos[0] = g_samuraiSpecial2->big->x + g_samuraiSpecial2->shakeX;
    pos[1] = g_samuraiSpecial2->big->y;
    SlgMoveAnime(g_samuraiSpecial2->big->handle,pos);
    SamuraiRain(actor,target,g_samuraiSpecial2);
    SamuraiPillars2(actor,target,g_samuraiSpecial2);
    if (SlgIsFadeDone() != 0) {
      SlgFreeAnimes(&g_samuraiSpecial2->part,1);
      SlgFreeAnimes(&g_samuraiSpecial2->big,1);
      SlgFreeAnimes(g_samuraiSpecial2->rain,0xc);
      SlgFreeAnimes(g_samuraiSpecial2->pillars3,2);
      RemoveSprBufVar(&g_samuraiSpecial2->shown);
      FreeSpriteVar(&g_samuraiSpecial2->picture);
      g_samuraiSpecial2->field_3AC = 0xff;
      actor->anime->userState = actor->anime->userState + 1;
      return;
    }
    break;
  case 8:
    SlgRestorePlanes();
    func_0046BBA0();
    g_slgFlags |= 6;
    SlgShowDamageMembers((short)g_slgDamageCount);
    StopAnime(&g_samuraiSpecial2->body->handle);
    g_samuraiSpecial2->body->flags = 1;
    g_samuraiSpecial2->body->x = target->x;
    g_samuraiSpecial2->body->y = target->y;
    SlgPlayAnimeFlip(g_samuraiSpecial2->images,D_00547778[actor->facing],g_samuraiSpecial2->body,4,*(unsigned short *)&actor->anime->flip);
    SlgFadeFromWhite(0x20);
    actor->anime->userState = actor->anime->userState + 1;
    return;
  case 9:
    if (SlgIsFadeDone() != 0) {
      D_00AFE200 = 1;
      SamuraiDropsStart(actor,target,g_samuraiSpecial2);
      actor->anime->userState = actor->anime->userState + 1;
      return;
    }
    break;
  case 10:
    if (SamuraiDrops(actor,target,g_samuraiSpecial2) == 1) {
      SlgFreeAnimes(&g_samuraiSpecial2->body,1);
      SlgFreeAnimes(g_samuraiSpecial2->drops,0xd);
      SlgReleaseImages(&g_samuraiSpecial2->images);
      SlgReleaseImages(&g_samuraiSpecial2->images2);
      ::operator delete((void*)g_samuraiSpecial2);
      SlgSetActorState(actor,7);
      actor->anime->userState = actor->anime->userState + 1;
    }
  }
  return;
}

void SamuraiSpecial3(SlgActor*,SlgPoint*);
void SamuraiNormal3(SlgActor*,SlgPoint*);
/* The pillars (D_00547638's animations at D_00547658's places) and the five others (D_00547698's, D_005476B0's),
   each hidden for 4 + 8i frames, rising at their height + 240 pixels / 64 a frame. */
void SamuraiPillarsStart(SlgActor* actor,SlgPoint* target,SamuraiSpecial2State* s){
int SlgPlayAnime(...),GetGameTime(...);
int i;
SlgNewAnimes(s->pillars,actor->anime,8);
i=0;do{s->pillars[i]->flags=2;s->pillars[i]->depth=D_00547648[i]+actor->anime->depth;s->pillars[i]->x=D_00547658[i].x;s->pillars[i]->y=D_00547658[i].y;
SlgPlayAnime(s->images2,D_00547638[i],s->pillars[i],4);s->pillarSpeeds[i]=(D_00547658[i].y+0xf00000)/64;s->pillarDelays[i]=i*8+4;s->pillarStarts[i]=GetGameTime();i++;}while(i<8);
SlgNewAnimes(s->pillars2,actor->anime,5);
i=0;do{s->pillars2[i]->flags=1;s->pillars2[i]->depth=D_005476A4[i]+actor->anime->depth;s->pillars2[i]->x=D_005476B0[i].x;s->pillars2[i]->y=D_005476B0[i].y;
SlgPlayAnime(s->images2,D_00547698[i],s->pillars2[i],4);s->pillar2Speeds[i]=(D_005476B0[i].y+0xf00000)/64;s->pillar2Delays[i]=i*8+4;s->pillar2Starts[i]=GetGameTime();i++;}while(i<5);
}

/* The pillars held at their places (with the shake), their delays counted from now. */
void SamuraiPillarsHold(SlgActor* actor, SlgPoint* target, SamuraiSpecial2State* s)
{
  int GetGameTime(...);
  int i;
  SlgAnime **p;
  int *start;
  int pos[2];

  p = s->pillars;
  for (i = 8; i != 0; i--) {
    SlgAnime* o = *p;
    pos[0] = o->x + s->shakeX;
    pos[1] = o->y;
    SlgMoveAnime(o->handle, pos);
    *(int*)(p + 0x39) = GetGameTime();   /* (pillarStarts[i], through the pillar's pointer, as the game's: by index the loop changes) */
    p++;
  }
  start = s->pillar2Starts;
  for (i = 5; i != 0; i--) {
    *start = GetGameTime();
    start++;
  }
}

/* Each pillar shows when its delay is over, then rises off the top. 1 when all thirteen are gone. */
int SamuraiPillars(SlgActor* actor,SlgPoint* target,SamuraiSpecial2State* s){
int GetGameTime(...),PauseAnime(...);
/* (the pillars' arrays read through the pointer that walks the sprites: p[57] pillarStarts[i], p[49] pillarDelays[i],
   p[41] pillarSpeeds[i]; in the second loop p walks pillar2Starts: p[-5] the delays, p[-10] the speeds, p[-83]
   the sprites) */
int now=GetGameTime();int cnt=0;int pt[2];int n=8;int* p=(int*)s->pillars;int* q=&s->pillarPos[0].x;
do{int start=p[57];int t=(now>=start?now-start:now-start)*60/1000;
if(!p[49]){
if(((SlgAnime*)*p)->y>=-0x1800000){((SlgAnime*)*p)->y=q[1]-p[41]*t;}
else{++cnt;}
pt[0]=((SlgAnime*)*p)->x;
pt[1]=((SlgAnime*)*p)->y;SlgMoveAnime(((SlgAnime*)*p)->handle,pt);
}else{
if(p[49]<=t){((SlgAnime*)*p)->flags=1;PauseAnime(((SlgAnime*)*p)->handle,0);int* d=p+49;d[0]=0;d[8]=now;SlgAnime* obj=(SlgAnime*)*p;q[0]=obj->x;q[1]=obj->y;}
pt[0]=((SlgAnime*)*p)->x+s->shakeX;
pt[1]=((SlgAnime*)*p)->y;SlgMoveAnime(((SlgAnime*)*p)->handle,pt);
}++p;q+=2;
}while(--n);
q=&s->pillar2Pos[0].x;p=s->pillar2Starts;n=5;
do{int start=*p;int t=(now>=start?now-start:now-start)*60/1000;
if(!p[-5]){
if(((SlgAnime*)p[-83])->y>=-0x1800000){((SlgAnime*)p[-83])->y=q[1]-p[-10]*t;SlgMoveAnime(((SlgAnime*)p[-83])->handle,&((SlgAnime*)p[-83])->x);}else ++cnt;
}else if(p[-5]<=t){((SlgAnime*)p[-83])->flags=1;PauseAnime(((SlgAnime*)p[-83])->handle,0);int* d=p-5;d[0]=0;d[5]=now;SlgAnime* obj=(SlgAnime*)p[-83];q[0]=obj->x;q[1]=obj->y;}
++p;q+=2;}while(--n);return cnt==13;
}

/* Two more pillars (D_005476D8's animations), hidden for 92 + 8i frames. */
void SamuraiPillars2Start(SlgActor* actor, SlgPoint* target, SamuraiSpecial2State* s) {
int SlgPlayAnime(...); int GetGameTime(...);
SlgAnime **p=s->pillars3; SlgNewAnimes(p,actor->anime,2);
for(int i=0;i<2;i++){
(*p)->flags=2;
(*p)->depth=D_005476DC[i]+actor->anime->depth;
(*p)->x=D_005476E0[i*2];
(*p)->y=D_005476E0[i*2+1];
SlgPlayAnime(s->images2,D_005476D8[i],*p,4);
*(int*)(p+0x5d)=(D_005476E0[i*2+1]+0xe00000)/64;   /* (pillar3Speeds[i], through the pillar's pointer, as the game's: by index the loop changes) */
((volatile int*)p)[0x5f]=i*8+0x5c;   /* (pillar3Delays[i]) */
*(int*)(p+0x61)=GetGameTime(); p++;   /* (pillar3Starts[i]) */
}}

/* As SamuraiPillars, for the two. 1 when both are gone. */
bool SamuraiPillars2(SlgActor* actor,SlgPoint* target,SamuraiSpecial2State* s)
{
  int GetGameTime(...),PauseAnime(...);
  int now=GetGameTime();
  int count=0;
  int i=2;
  int* q=(int*)s->pillars3;   /* (q[0x5D], q[0x5F], q[0x61]: pillar3Speeds, pillar3Delays, pillar3Starts) */
  int* r=&s->pillar3Pos[0].x;
  int pos[2];
  do {
    int last=q[0x61];
    int d=now>=last?now-last:now-last;
    int e=d*60/1000;
    if(q[0x5f]==0) {
      if(((SlgAnime*)*q)->y>= -0x1800000) ((SlgAnime*)*q)->y=r[1]-q[0x5d]*e;
      else ++count;
      pos[0]=((SlgAnime*)*q)->x;
      pos[1]=((SlgAnime*)*q)->y;
    } else {
      if(q[0x5f]<=e) {
        ((SlgAnime*)*q)->flags=1;
        PauseAnime(((SlgAnime*)*q)->handle,0);
        int* reset=(int*)((char*)q+0x17c); *reset=0;
        int* stamp=(int*)((char*)q+0x184); *stamp=now;
        *(SlgPoint*)r=*(SlgPoint*)&((SlgAnime*)*q)->x;
      }
      pos[0]=((SlgAnime*)*q)->x;
      pos[0]+=s->shakeX;
      pos[1]=((SlgAnime*)*q)->y;
    }
    SlgMoveAnime(((SlgAnime*)*q)->handle,pos);
    q++;
    r+=2;
  } while(--i);
  return count==2;
}

/* The twelve pieces of debris, none falling yet. */
void SamuraiRainStart(SlgActor* actor, SlgPoint* target, SamuraiSpecial2State* s)
{
  int GetGameTime(...);

  SlgNewAnimes(s->rain,actor->anime,0xc);
  s->rainWait = 1;
  s->rainCount = 0;
  s->rainStart = GetGameTime();
}

/* One more piece every 12 frames (D_005476F0's animations), from above the screen at random; each one over falls
   again elsewhere (animation 0 or 1). */
void SamuraiRain(SlgActor* actor,SlgPoint* target,SamuraiSpecial2State* s) {
int GetGameTime(...),SlgRand(...),SlgPlayAnime(...);
int now=GetGameTime();int start=s->rainStart;int elapsed=now>=start?now-start:now-start;
if(s->rainWait<=elapsed*60/1000){
unsigned i=s->rainCount;if(i<12){
unsigned short n=D_005476F0[(SlgRand()>>16)&3];
s->rain[i]->depth=actor->anime->depth+n+16;
s->rain[i]->x=((SlgRand()>>16)%640-320)<<16;
s->rain[i]->y=0xff700000;
SlgPlayAnime(s->images2,(unsigned)n,s->rain[i],4);
SlgPlayAnimeOnce(&s->rain[i]->handle);
s->rainWait=12;s->rainStart=now;++s->rainCount;
}}
unsigned k=0;if(k<s->rainCount){SlgAnime** q=s->rain;do{
if(!(*q)->handle){
unsigned short n=(SlgRand()>>16)&1;
(*q)->depth=actor->anime->depth+n+16;
(*q)->x=((SlgRand()>>16)%640-320)<<16;
(*q)->y=0xff700000;
SlgPlayAnime(s->images2,(unsigned)n,*q,4);SlgPlayAnimeOnce(&(*q)->handle);
}++k;++q;}while(k<s->rainCount);}
}

/* The shake from rest. */
void SamuraiShakeStart(SlgActor* actor, SlgPoint* target, SamuraiSpecial2State* s)
{
  int GetGameTime(...);

  s->shakeX = 0;
  s->shakeStep = 0x10000;
  s->shakeWait = 4;
  s->shakeStart = GetGameTime();
}

/* The picture drawn at the shake's offset (SetSprBufPos); every 4 frames the offset swings the other way, a
   pixel wider each time up to 4, then between -4 and 4. */
void SamuraiShake(SlgActor* actor,SlgPoint* target,SamuraiSpecial2State* s) {
int GetGameTime(...),SetSprBufPos(...);
int now=GetGameTime(); int start=s->shakeStart;
int elapsed=now>=start?now-start:now-start;
SetSprBufPos(s->shown,(int)(short)((s->shakeX<<1)>>16),0);
if(s->shakeWait<=elapsed*60/1000) {
int step=s->shakeStep;
if(step<0x40000) {
int x=s->shakeX;
if(x>=0) { s->shakeX=x-step; s->shakeStep+=0x10000; s->shakeWait=4; s->shakeStart=now; return; }
s->shakeX=s->shakeStep+s->shakeX;
s->shakeStep+=0x10000;
s->shakeWait=4; s->shakeStart=now;
} else {
int x=s->shakeX; int v=x<0?0x40000:-0x40000;
s->shakeX=v;
s->shakeWait=4; s->shakeStart=now;
}
}
}

/* The thirteen drops (animations 15-18 at random) above the tiles around the target (D_005476F8's, twice), each
   remembering whether a target stands there. */
void SamuraiDropsStart(SlgActor* actor,SlgPoint* target,SamuraiSpecial2State* s){
int SlgSnapToCellHeightFx(...),SlgRand(...),SlgPlayAnime(...),GetGameTime(...);
SlgPoint pos;
SlgNewAnimes(s->drops,actor->anime,13);
for(int i=0;i<13;i++){
SlgAnime **q=&s->drops[i];
(*q)->flags=1;
(*q)->depth=actor->anime->depth+D_00547760[i];
(*q)->userState=0;
unsigned index=actor->unit.targetIndex;
SlgSnapToCellHeightFx(&pos,g_slgState.actors[index].x+D_005476F8[i*2]*2,g_slgState.actors[index].y+D_005476F8[i*2+1]*2);
SlgMapPointToScreen(&(*q)->x,&pos);
(*q)->y+=-0xf00000-target->y;
s->dropTargets[i].x=pos.x;
s->dropTargets[i].y=pos.y;
SlgPlayAnime(s->images2,((SlgRand()>>16)&3)+15,*q,4);
s->dropHits[i]=SlgIsTargetAt(&pos);
}
s->dropWait=1;s->dropCount=0;s->dropStart=GetGameTime();
}

/* One more drop every 8 frames falls, faster and faster, to its tile: on a target, a hit (animation 20); on the
   ground it shows a while (20 frames). 1 when all thirteen are over. */
int SamuraiDrops(SlgActor* actor,SlgPoint* target,SamuraiSpecial2State* c){
int SetAnimeBlink(...);
int SlgPlayAnimeFlip(int,int,SlgAnime*,int,short);

int now=GetGameTime();
int t=(now>=c->dropStart?now-c->dropStart:now-c->dropStart);
t=t*60/1000;
if(c->dropWait<=t && c->dropCount<13){
c->drops[c->dropCount]->userState=0;
c->dropSpeeds[c->dropCount]=0;
c->dropStarts[c->dropCount]=now;
c->dropStartPos[c->dropCount]=*(SlgPoint*)&c->drops[c->dropCount]->x;
c->dropWait=8;
c->dropStart=now;
c->dropCount++;
}
int cnt=0;
for(unsigned i=0;i<c->dropCount;i++){
int el=(now>=c->dropStarts[i]?now-c->dropStarts[i]:now-c->dropStarts[i])*60/1000;
switch(c->drops[i]->userState){
case 0:
{
SlgPoint pos;
SlgMapPointToScreen(&pos,&c->dropTargets[i]);
c->dropSpeeds[i]=0;
*(SlgPoint*)&c->drops[i]->x=c->dropStartPos[i];
while(el>0){
c->dropSpeeds[i]+=0x10000;
c->drops[i]->y+=c->dropSpeeds[i];
--el;
}
if(c->drops[i]->y>=pos.y){
if(c->dropHits[i]==1){
StopAnime(&c->drops[i]->handle);
char k=SlgTargetAt(&c->dropTargets[i]);
c->drops[i]->flags=1;
c->drops[i]->depth=g_slgState.actors[k].anime->depth-1;
SlgMapPointToScreen(&c->drops[i]->x,&c->dropTargets[i]);
SlgPlayAnimeFlip(c->images2,0x14,c->drops[i],4,actor->anime->flip);
SlgPlayAnimeOnce(&c->drops[i]->handle);
c->drops[i]->userState=1;
}else{
c->dropWaits[i]=0x14;
c->drops[i]->userState=2;
SetAnimeBlink(c->drops[i]->handle,2);
c->dropStarts[i]=now;
}
}
SlgMoveAnime(c->drops[i]->handle,&c->drops[i]->x);
}
break;
case 1:
if(c->drops[i]->handle==0)++cnt;
break;
case 2:
if(c->dropWaits[i]<=el){StopAnime(&c->drops[i]->handle);++cnt;}
break;
}
}
return cnt==0xd;
}

/* The second attack's normal: the body and its part by facing, a hit on every target. */
void SamuraiNormal2(SlgActor* actor,SlgPoint* target){
int IsAnimeFinished(...);
signed char i,n;
switch(actor->anime->userState){
case 0:
g_samuraiNormal2=(SamuraiNormal2State*)::operator new(24);
g_samuraiNormal2->images=SlgLoadUnitImages(actor->unitType,5);g_samuraiNormal2->images2=SlgLoadUnitImages(actor->unitType,6);
if(g_samuraiNormal2->images&&g_samuraiNormal2->images2){++actor->anime->userState;return;}
SlgReleaseImages(&g_samuraiNormal2->images);SlgReleaseImages(&g_samuraiNormal2->images2);::operator delete((void*)g_samuraiNormal2);SlgSkipAttack(actor);break;
case 1:
SlgNewAnimes(&g_samuraiNormal2->body,actor->anime,1);g_samuraiNormal2->body->flags=1;
SlgPlayAnimeFlip(g_samuraiNormal2->images,D_00547780[actor->facing],g_samuraiNormal2->body,4,actor->anime->flip);
SlgNewAnimes(&g_samuraiNormal2->part,actor->anime,1);g_samuraiNormal2->part->flags=1;
g_samuraiNormal2->part->depth=D_00547790[actor->facing]+actor->anime->depth;
SlgPlayAnimeFlip(g_samuraiNormal2->images2,D_00547788[actor->facing],g_samuraiNormal2->part,4,actor->anime->flip);
SlgNewAnimes(g_samuraiNormal2->hits,actor->anime,(int)g_slgDamageCount);
for(i=0;i<g_slgDamageCount;++i){
signed char k=g_slgDamageMembers[i];
g_samuraiNormal2->hits[i]->flags=1;
g_samuraiNormal2->hits[i]->depth=g_slgState.actors[k].anime->depth-1;
SlgMapPointToScreen(&g_samuraiNormal2->hits[i]->x,&g_slgState.actors[k].x);
SlgPlayAnimeFlip(g_samuraiNormal2->images2,2,g_samuraiNormal2->hits[i],4,actor->anime->flip);
SlgPlayAnimeOnce(&g_samuraiNormal2->hits[i]->handle);
}
++actor->anime->userState;return;
case 2:
n=0;
if(g_slgDamageCount>0){SlgAnime **q=g_samuraiNormal2->hits;int count=g_slgDamageCount;do{if(!(*q)->handle)++n;++q;}while(--count);}
if(IsAnimeFinished(g_samuraiNormal2->body->handle)&&IsAnimeFinished(g_samuraiNormal2->part->handle)&&n==g_slgDamageCount){
SlgFreeAnimes(&g_samuraiNormal2->body,1);SlgFreeAnimes(&g_samuraiNormal2->part,1);SlgFreeAnimes(g_samuraiNormal2->hits,(int)g_slgDamageCount);
SlgReleaseImages(&g_samuraiNormal2->images);SlgReleaseImages(&g_samuraiNormal2->images2);::operator delete((void*)g_samuraiNormal2);SlgSetActorState(actor,7);
++actor->anime->userState;return;
}break;
}
}


/* The third attack's special's state (0x800 bytes, operator new'd). */
struct SamuraiSpecial3State {
    int images;                         /* +0x000 image set 7 */
    int images2;                        /* +0x004 image set 8 */
    SlgAnime* body;                    /* +0x008 */
    SlgAnime* sparks[12];              /* +0x00C SamuraiSparks' */
    SlgAnime* aura[3];                 /* +0x03C SamuraiAura's (animations 14, 15; 16, 18) */
    SlgAnime* orbs[12];                /* +0x048 SamuraiOrbs' */
    SlgAnime* orbTrails[12][4];        /* +0x078 */
    SlgAnime* meteors[13];             /* +0x138 SamuraiMeteors' */
    SlgAnime* meteorTrails[13][4];     /* +0x16C */
    int sparkWait;                      /* +0x23C */
    unsigned sparkCount;                /* +0x240 */
    SlgPoint auraScale;                 /* +0x244 */
    int orbSpeeds[12];                  /* +0x24C upwards */
    unsigned orbCount;                  /* +0x27C */
    int orbWait;                        /* +0x280 */
    int orbTrailDelays[12][4];          /* +0x284 */
    SlgPoint meteorTargets[13];         /* +0x344 the tiles they fall on */
    int meteorSpeeds[13];               /* +0x3AC */
    unsigned meteorCount;               /* +0x3E0 */
    int meteorWait;                     /* +0x3E4 */
    int meteorTrailDelays[13][4];       /* +0x3E8 */
    SlgPoint target;                    /* +0x4B8 the attack's target (copied) */
    int field_4C0;                      /* +0x4C0 */
    unsigned short field_4C4;           /* +0x4C4 0 or 255 (set, never read here) */
    short field_4C6;                    /* +0x4C6 */
    int field_4C8[2];                   /* +0x4C8 */
    int sparkStart;                     /* +0x4D0 */
    int auraStart;                      /* +0x4D4 */
    int orbStart;                       /* +0x4D8 */
    int orbStarts[12];                  /* +0x4DC */
    SlgPoint orbStartPos[12];           /* +0x50C */
    int orbStartSpeeds[12];             /* +0x56C */
    int orbTrailStarts[12][4];          /* +0x59C */
    int meteorStart;                    /* +0x65C */
    int meteorStarts[13];               /* +0x660 */
    SlgPoint meteorStartPos[13];        /* +0x694 */
    int meteorStartSpeeds[13];          /* +0x6FC */
    int meteorTrailStarts[13][4];       /* +0x730 */
};
LAYOUT_CHECK(SamuraiSpecial3State, sizeof(SamuraiSpecial3State) == 0x800 && OFFSET_IS(SamuraiSpecial3State, sparkWait, 0x23C) &&
             OFFSET_IS(SamuraiSpecial3State, orbTrailDelays, 0x284) && OFFSET_IS(SamuraiSpecial3State, meteorTrailDelays, 0x3E8) &&
             OFFSET_IS(SamuraiSpecial3State, target, 0x4B8) && OFFSET_IS(SamuraiSpecial3State, meteorStart, 0x65C) &&
             OFFSET_IS(SamuraiSpecial3State, meteorTrailStarts, 0x730));

/* The third attack's normal's state (40 bytes, operator new'd). */
struct SamuraiNormal3State {
    int images;                         /* +0x00 image set 5 */
    int images2;                        /* +0x04 image set 6 */
    SlgAnime* body;                    /* +0x08 */
    SlgAnime* parts[3];                /* +0x0C */
    SlgAnime* parts2[2];               /* +0x18 */
    int field_20[2];                    /* +0x20 */
};
LAYOUT_CHECK(SamuraiNormal3State, sizeof(SamuraiNormal3State) == 40 && OFFSET_IS(SamuraiNormal3State, parts2, 0x18));

/* The third attack: the special (kind 1) or the normal. */
void SamuraiAttack3(SlgActor* actor,SlgPoint* target) { if(actor->unit.attackKind==ATTACK_SPECIAL) { SamuraiSpecial3(actor,target); return; } SamuraiNormal3(actor,target); }


#pragma optimize("a", off)
/* The third attack's special (steps 0-9): over a fade the body (mirrored) with the sparks and the aura; the orbs
   gather and fly up with their trails; over a fade the body at the target and the thirteen meteors. */
void SamuraiSpecial3(SlgActor *actor, SlgPoint *target)
{
  int SlgLoadAttackBg(...);
  int SlgSaveAndShowPlane(...);
  int SlgPickAttackVoice(...);
  int SlgPlayAttackVoice(...);
  int SlgHideDamageMembers(short);
  int SlgFadeFromBlack(...);
  int SlgIsFadeDone(...);
  int PauseAnime(...);
  int SlgFadeToWhite(...);
  int SlgClearPlane(...);
  int SlgRestorePlanes(...);
  int func_0046BBA0(...);
  int SlgShowDamageMembers(short);
  int SlgFadeFromWhite(...);
  int SamuraiMeteors(SlgActor*,SlgPoint*,SamuraiSpecial3State*);
  void SamuraiSparksStart(SlgActor*,SlgPoint*,SamuraiSpecial3State*);
  void SamuraiSparks(SlgActor*,SlgPoint*,SamuraiSpecial3State*);
  void SamuraiAuraStart(SlgActor*,SlgPoint*,SamuraiSpecial3State*);
  int SamuraiAura(SlgActor*,SlgPoint*,SamuraiSpecial3State*);
  void SamuraiOrbsStart(SlgActor*,SlgPoint*,SamuraiSpecial3State*);
  int SamuraiOrbs(SlgActor*,SlgPoint*,SamuraiSpecial3State*);
  void SamuraiMeteorsStart(SlgActor*,SlgPoint*,SamuraiSpecial3State*);
  int SamuraiOrbsWait(...);

  switch(actor->anime->userState) {
  case 0:
    g_samuraiSpecial3 = (SamuraiSpecial3State *)::operator new(0x800);
    g_samuraiSpecial3->images = SlgLoadUnitImages(actor->unitType,7);
    g_samuraiSpecial3->images2 = SlgLoadUnitImages(actor->unitType,8);
    if ((g_samuraiSpecial3->images != 0) && (g_samuraiSpecial3->images2 != 0)) {
      SlgLoadAttackBg(actor,0,4);
      SlgSaveAndShowPlane(4,3);
      SlgPickAttackVoice(actor);
      SlgPlayAttackVoice();
      actor->anime->userState++;
      return;
    }
    SlgReleaseImages(&g_samuraiSpecial3->images);
    SlgReleaseImages(&g_samuraiSpecial3->images2);
    ::operator delete((void*)g_samuraiSpecial3);
    SlgSkipAttack(actor);
    return;
  case 1:
    g_samuraiSpecial3->target.x = target->x;
    g_samuraiSpecial3->target.y = target->y;
    SlgNewAnimes(&g_samuraiSpecial3->body,actor->anime,1);
    g_samuraiSpecial3->body->flags = 2;
    g_samuraiSpecial3->body->x = 0;
    g_samuraiSpecial3->body->y = 0;
    SlgPlayAnimeFlip(g_samuraiSpecial3->images,1,g_samuraiSpecial3->body,4,0x10);
    SlgHideDamageMembers((short)g_slgDamageCount);
    D_00AFE200 = 0;
    SlgFadeFromBlack(0x20);
    actor->anime->userState++;
    return;
  case 2:
    if (SlgIsFadeDone() != 0) {
      g_samuraiSpecial3->field_4C4 = 0;
      g_samuraiSpecial3->body->flags = 1;
      PauseAnime(g_samuraiSpecial3->body->handle,0);
      SamuraiSparksStart(actor,target,g_samuraiSpecial3);
      SamuraiAuraStart(actor,target,g_samuraiSpecial3);
      actor->anime->userState++;
      return;
    }
    break;
  case 3:
    SamuraiSparks(actor,target,g_samuraiSpecial3);
    if (SamuraiAura(actor,target,g_samuraiSpecial3) == 1) {
      SamuraiOrbsStart(actor,target,g_samuraiSpecial3);
      actor->anime->userState++;
      return;
    }
    break;
  case 4:
    SamuraiSparks(actor,target,g_samuraiSpecial3);
    SamuraiAura(actor,target,g_samuraiSpecial3);
    if (SamuraiOrbsWait(actor,target,g_samuraiSpecial3) == 1) {
      actor->anime->userState++;
      return;
    }
    break;
  case 5:
    SamuraiSparks(actor,target,g_samuraiSpecial3);
    SamuraiAura(actor,target,g_samuraiSpecial3);
    if (SamuraiOrbs(actor,target,g_samuraiSpecial3) == 1) {
      SlgFreeAnimes(g_samuraiSpecial3->sparks,0xc);
      SlgFreeAnimes(g_samuraiSpecial3->orbs,0xc);
      SlgFreeAnimes(g_samuraiSpecial3->orbTrails,0x30);
      SlgFadeToWhite(0x20);
      g_samuraiSpecial3->field_4C4 = 0;
      actor->anime->userState++;
      return;
    }
    break;
  case 6:
    SamuraiAura(actor,target,g_samuraiSpecial3);
    if (SlgIsFadeDone() != 0) {
      SlgFreeAnimes(g_samuraiSpecial3->aura,3);
      StopAnime(&g_samuraiSpecial3->body->handle);
      SlgClearPlane(4);
      g_samuraiSpecial3->field_4C4 = 0xff;
      actor->anime->userState++;
      return;
    }
    break;
  case 7:
    SlgRestorePlanes();
    func_0046BBA0();
    g_slgFlags |= 6;
    SlgShowDamageMembers((short)g_slgDamageCount);
    g_samuraiSpecial3->body->flags = 1;
    g_samuraiSpecial3->body->x = target->x;
    g_samuraiSpecial3->body->y = target->y;
    SlgPlayAnimeFlip(g_samuraiSpecial3->images,*(unsigned short *)(D_00547848 + (unsigned)actor->facing * 2),g_samuraiSpecial3->body,
                   4,actor->anime->flip);
    SlgFadeFromWhite(0x20);
    actor->anime->userState++;
    return;
  case 8:
    if (SlgIsFadeDone() != 0) {
      D_00AFE200 = 1;
      SamuraiMeteorsStart(actor,&g_samuraiSpecial3->target,g_samuraiSpecial3);
      actor->anime->userState++;
      return;
    }
    break;
  case 9:
    if (SamuraiMeteors(actor,target,g_samuraiSpecial3) == 1) {
      SlgFreeAnimes(&g_samuraiSpecial3->body,1);
      SlgFreeAnimes(g_samuraiSpecial3->meteors,0xd);
      SlgFreeAnimes(g_samuraiSpecial3->meteorTrails,0x34);
      SlgReleaseImages(&g_samuraiSpecial3->images);
      SlgReleaseImages(&g_samuraiSpecial3->images2);
      ::operator delete((void*)g_samuraiSpecial3);
      SlgSetActorState(actor,7);
      actor->anime->userState++;
    }
  }
  return;
}
#pragma optimize("", on)
/* The twelve sparks, none shown yet. */
void SamuraiSparksStart(SlgActor* actor, SlgPoint* target, SamuraiSpecial3State* s)
{
  int GetGameTime(...);

  SlgNewAnimes(s->sparks,actor->anime,0xc);
  s->sparkWait = 1;
  s->sparkCount = 0;
  s->sparkStart = GetGameTime();
}

/* One more spark every 12 frames (animations 9-13 at random) on the screen's middle line at random; each one over
   starts again elsewhere. */
void SamuraiSparks(SlgActor* actor,SlgPoint* target,SamuraiSpecial3State* s){
int GetGameTime(...),SlgRand(...),SlgPlayAnime(...);
int now=GetGameTime();int start=s->sparkStart;int el=now>=start?now-start:now-start;unsigned i;
if(el*60/1000>=s->sparkWait&&(i=s->sparkCount)<12){
int v=(SlgRand()>>16)%5+9;
s->sparks[i]->flags=1;
s->sparks[i]->depth=actor->anime->depth+v;
s->sparks[i]->x=(((SlgRand()>>16)%640)-320)*65536;
s->sparks[i]->y=0;
SlgPlayAnime(s->images2,v&65535,s->sparks[i],4);
SlgPlayAnimeOnce(&s->sparks[i]->handle);
s->sparkWait=12;s->sparkStart=now;++s->sparkCount;
}
unsigned k=0;
if(k<s->sparkCount){SlgAnime** q=s->sparks;do{
if(!(*q)->handle){
int v=(SlgRand()>>16)%5+9;
(*q)->flags=1;(*q)->depth=actor->anime->depth+v;
(*q)->x=(((SlgRand()>>16)%640)-320)*65536;(*q)->y=0;
SlgPlayAnime(s->images2,v&65535,*q,4);SlgPlayAnimeOnce(&(*q)->handle);
}
++k;++q;
}while(k<s->sparkCount);
}
}

/* The aura: two parts (animations 14 and 15, mirrored) behind the body. */
void SamuraiAuraStart(SlgActor* actor,SlgPoint* target,SamuraiSpecial3State* s){int SlgPlayAnimeFlip(...);SlgAnime **q=s->aura;SlgNewAnimes(q,actor->anime,3);(*q)->flags=1;(*q)->depth=actor->anime->depth-2;(*q)->x=0;(*q)->y=0;SlgPlayAnimeFlip(s->images2,14,*q,4,16);SlgPlayAnimeOnce(&(*q)->handle);s->aura[1]->flags=1;s->aura[1]->depth=actor->anime->depth-1;s->aura[1]->x=0;s->aura[1]->y=0;SlgPlayAnimeFlip(s->images2,15,s->aura[1],4,16);SlgPlayAnimeOnce(&s->aura[1]->handle);(*q)->userState=0;}

/* When the first part is over, animation 16 (80 pixels left, 64 down) and the third part (animation 18), which
   grows to 1.5 times its size in 64 frames. 1 at that change. */
int SamuraiAura(SlgActor* actor,SlgPoint* target,SamuraiSpecial3State* s) {
 int GetGameTime(...),SlgScaleAnime(...),SlgPlayAnimeFlip(...);
 int result=0;
 int now=GetGameTime();
 int start=s->auraStart;
 int elapsed=now>=start?now-start:now-start;
 elapsed=elapsed*60/1000;
 SlgAnime** q=s->aura;
 switch((*q)->userState) {
 case 0:
  if((*q)->handle!=0)break;
  (*q)->flags=0;
  (*q)->depth=actor->anime->depth-2;
  (*q)->x=0xffb00000;
  (*q)->y=0x400000;
  SlgPlayAnimeFlip(s->images2,0x10,*q,4,0x10);
  s->aura[2]->flags=0;
  s->aura[2]->depth=actor->anime->depth-1;
  s->aura[2]->x=0;
  s->aura[2]->y=0;
  s->auraScale.x=0x10000;
  s->auraScale.y=0x10000;
  SlgPlayAnimeFlip(s->images2,0x12,s->aura[2],4,0x10);
  ++(*q)->userState;
  s->auraStart=now;
  result=1;
  break;
 case 1:
  SlgScaleAnime((*q)->handle,&s->auraScale);
  if(s->auraScale.x<0x18000){
   s->auraScale.x=(elapsed<<15)/64+0x10000;
   s->auraScale.y=(elapsed<<15)/64+0x10000;
  }
  break;
 }
 return result;
}

/* The twelve orbs on a circle around the body (every 42 of 512), each with four trails started 1, 5, 9, 13 frames
   after it. */
void SamuraiOrbsStart(SlgActor* actor,SlgPoint* target,SamuraiSpecial3State* s){int SlgCos(...);int SlgSin(...);int GetGameTime(...);SlgAnime** q=s->orbs;SlgNewAnimes(q,actor->anime,12);int i=0;short* z=D_00547798;int* v=(int*)s->orbTrails;do{(*q)->flags=1;(*q)->depth=actor->anime->depth+*z;unsigned short angle=(i*42+21)&511;(*q)->x=SlgCos((unsigned)angle)*768;(*q)->y=(SlgSin((unsigned)angle)+0x3000)*256;int* next=v;(*q)->userState=0;SlgNewAnimes(next,actor->anime,4);int j=1;int* t=next;do{++t;((SlgAnime*)t[-1])->flags=1;((SlgAnime*)t[-1])->depth=actor->anime->depth+*z;SlgAnime *src=*q,*dst=(SlgAnime*)t[-1];dst->x=src->x;dst->y=src->y;t[130]=j;/* (orbTrailDelays[i][j]) */j+=4;}while(j<17);++z;++i;++q;v=t;}while((int)z<(int)((short*)&D_005477B0));s->orbCount=0;s->orbWait=8;s->orbStart=GetGameTime();}

/* (Nothing to wait for.) */
int SamuraiOrbsWait(void) {
    return 1;
}

#pragma optimize("l", off)
/* One more orb every 8 frames plays (animation 0), then flies up, faster and faster, its trails following it
   (animation 1) each after its delay. 1 when all twelve are off the top. */
int SamuraiOrbs(SlgActor* actor,SlgPoint* target,SamuraiSpecial3State* s){
int GetGameTime(...),SlgPlayAnime(...),IsAnimeFinished(...);
int now=GetGameTime();int start=s->orbStart;int elapsed=now>=start?now-start:now-start;
if(s->orbWait<=elapsed*60/1000&&s->orbCount<12){s->orbWait=8;++s->orbCount;s->orbStart=now;}
int done=0;
for(unsigned i=0;i<s->orbCount;i++){
SlgAnime* o=s->orbs[i];
switch(o->userState){
case 0:SlgPlayAnime(s->images2,0,o,4);++s->orbs[i]->userState;break;
case 1:if(IsAnimeFinished(o->handle)){
s->orbSpeeds[i]=-65536;s->orbStarts[i]=now;
s->orbStartPos[i]=*(SlgPoint*)&s->orbs[i]->x;
s->orbStartSpeeds[i]=s->orbSpeeds[i];
for(int k=0;k<4;k++)s->orbTrailStarts[i][k]=now;
++s->orbs[i]->userState;
}break;
case 2:{SlgMoveAnime(o->handle,&o->x);
unsigned j;int* d;SlgAnime** c;
for(j=0,d=s->orbTrailDelays[i];j<4;++j,++d){
if(!*d){c=(SlgAnime**)((char*)s+(0x1e+(int)i*4+(int)j)*4);if(!(*c)->handle){   /* (orbTrails[i][j]) */
(*c)->x=s->orbs[i]->x;(*c)->y=s->orbs[i]->y;SlgPlayAnime(s->images2,1,*c,4);SlgPlayAnimeOnce(&(*c)->handle);
}}else{int t=s->orbTrailStarts[i][j];if(*d<=(now>=t?now-t:now-t)*60/1000){
*d=0;c=(SlgAnime**)((char*)s+(0x1e+(int)i*4+(int)j)*4);
*(SlgPoint*)&(*c)->x=*(SlgPoint*)&s->orbs[i]->x;SlgPlayAnime(s->images2,1,*c,4);SlgPlayAnimeOnce(&(*c)->handle);
}}}
o=s->orbs[i];if(o->y>-0x1400000){int t0=s->orbStarts[i];int ticks=(now>=t0?now-t0:now-t0)*60/1000;*(SlgPoint*)&o->x=s->orbStartPos[i];s->orbSpeeds[i]=s->orbStartSpeeds[i];
while(ticks>0){s->orbs[i]->y+=s->orbSpeeds[i];s->orbSpeeds[i]-=0x8000;--ticks;}}
else ++o->userState;
break;}case 3:++done;break;
}}
return done==12;
}
#pragma optimize("", on)
/* The thirteen meteors (animation 2) far up and to the side (by facing) of the tiles around the target
   (D_005477B0's, twice), each with four trails after 1, 5, 9, 13 frames. */
void SamuraiMeteorsStart(SlgActor* actor,SlgPoint* target,SamuraiSpecial3State* s){
int SlgSnapToCellHeightFx(...),GetGameTime(...);
int SlgPlayAnimeFlip(int,int,SlgAnime*,int,short);

SlgPoint pos;
SlgAnime** q=s->meteors;
SlgNewAnimes(q,actor->anime,13);
short* z=D_00547818;int* tab=D_005477B0;int* v=(int*)s->meteorTrails;unsigned o=(unsigned)&s->meteorTargets[0].y;
do{
(*q)->flags=1;(*q)->depth=actor->anime->depth+*z;(*q)->userState=0;
SlgSnapToCellHeightFx(&pos,g_slgState.actors[actor->unit.targetIndex].x+tab[0]*2,g_slgState.actors[actor->unit.targetIndex].y+tab[1]*2);
SlgMapPointToScreen(&(*q)->x,&pos);
switch(actor->facing){
case 0:
(*q)->x+=-0x1680000-target->y;
(*q)->y+=-0x1680000-target->y;break;
case 1:
(*q)->x+=-0x1680000-target->y;
(*q)->y+=-0x1680000-target->y;break;
case 2:
(*q)->x+=target->y+0x1680000;
(*q)->y+=-0x1680000-target->y;break;
case 3:
(*q)->x+=target->y+0x1680000;
(*q)->y+=-0x1680000-target->y;break;
}
((SlgPoint*)(o-4))->x=pos.x;((SlgPoint*)(o-4))->y=pos.y;   /* (meteorTargets[i]: o holds its y's address, as the game's; a SlgPoint* changes the loop) */
SlgPlayAnimeFlip(s->images2,2,*q,4,actor->anime->flip);
SlgNewAnimes(v,actor->anime,4);
int j=1;int* t=v;
do{((SlgAnime*)*t)->flags=1;++t;((SlgAnime*)t[-1])->depth=actor->anime->depth+*z;t[158]=j;/* (meteorTrailDelays[i][j]) */j+=4;}while(j<17);
++q;tab+=2;o+=8;++z;v=t;
}while((int)tab<(int)D_00547818);
s->meteorCount=0;s->meteorWait=8;s->meteorStart=GetGameTime();
}

/* One more meteor every 8 frames falls diagonally, faster and faster, to its tile, its trails following; there a
   hit (on a target animations 6 then 7, or 4 then 8 when its actor's field_06 is set (unclear); on the ground 4
   then 8), then its end. 1 when all thirteen are over. */
int SamuraiMeteors(SlgActor* actor, SlgPoint* target, SamuraiSpecial3State* stateArg)
{
  int GetGameTime(...);
  
  int SlgMapPointToScreen(...);
  int SlgMoveAnime(...);
  int StopAnime(...);
  int SlgIsTargetAt(...);
  signed char SlgTargetAt(...);
  int SlgPlayAnimeFlip(int, int, SlgAnime*, int, short);
  int SlgPlayAnime(...);
  int SlgPlayAnimeOnce(...);
  int IsAnimeFinished(...);
  SamuraiSpecial3State* ctx = stateArg;   /* (a copy of the parameter: the game's registers need it) */
  int result = 0;
  int done;
  int now = GetGameTime();
  int el = (now >= ctx->meteorStart ? now - ctx->meteorStart : now - ctx->meteorStart) * 60 / 1000;
  if (ctx->meteorWait <= el && ctx->meteorCount < 13) {
    ctx->meteorSpeeds[ctx->meteorCount] = 0x20000;
    ctx->meteorStartPos[ctx->meteorCount] = *(SlgPoint*)&ctx->meteors[ctx->meteorCount]->x;
    ctx->meteorStartSpeeds[ctx->meteorCount] = ctx->meteorSpeeds[ctx->meteorCount];
    ctx->meteorStarts[ctx->meteorCount] = now;
    ctx->meteorWait = 8;
    ctx->meteorCount++;
    ctx->meteorStart = now;
  }
  done = 0;
  unsigned i=0;
  if (ctx->meteorCount > 0) {
  for (; i < ctx->meteorCount; i++) {
    SlgAnime* o = ctx->meteors[i];
    switch (o->userState) {
    case 0: {
      SlgPoint t;
      unsigned j;
      SlgMapPointToScreen(&t, &ctx->meteorTargets[i]);
      o = ctx->meteors[i];
      if (o->y < t.y) {
        o->x = ctx->meteorStartPos[i].x;
        o->y = ctx->meteorStartPos[i].y;
        ctx->meteorSpeeds[i] = ctx->meteorStartSpeeds[i];
        int start=ctx->meteorStarts[i]; int n = (now >= start ? now-start : now-start) * 60 / 1000;
        for (int k = 0; k < n; k++) {
          switch (actor->facing) {
          case 0:
            ctx->meteors[i]->x += ctx->meteorSpeeds[i];
            ctx->meteors[i]->y += ctx->meteorSpeeds[i];
            break;
          case 1:
            ctx->meteors[i]->x += ctx->meteorSpeeds[i];
            ctx->meteors[i]->y += ctx->meteorSpeeds[i];
            break;
          case 2: case 3:
            ctx->meteors[i]->x -= ctx->meteorSpeeds[i];
            ctx->meteors[i]->y += ctx->meteorSpeeds[i];
            break;
          }
          ctx->meteorSpeeds[i] += 0x10000;
        }
        SlgMoveAnime(ctx->meteors[i]->handle, &ctx->meteors[i]->x);
      } else {
        StopAnime(&o->handle);
        if (SlgIsTargetAt(&ctx->meteorTargets[i]) == 1) {
          char c = SlgTargetAt(&ctx->meteorTargets[i]);
          if (!g_slgState.actors[c].side) {
            ctx->meteors[i]->flags = 1;
            ctx->meteors[i]->depth = g_slgState.actors[c].anime->depth - 1;
            SlgPlayAnimeFlip(ctx->images2, 6, ctx->meteors[i], 4, actor->anime->flip);
          } else {
            ctx->meteors[i]->flags = 1;
            ctx->meteors[i]->depth = g_slgState.actors[c].anime->depth - 1;
            SlgPlayAnimeFlip(ctx->images2, 4, ctx->meteors[i], 4, actor->anime->flip);
          }
        } else {
          ctx->meteors[i]->flags = 1;
          ctx->meteors[i]->depth = actor->anime->depth + D_00547830[i];
          SlgPlayAnimeFlip(ctx->images2, 4, ctx->meteors[i], 4, actor->anime->flip);
        }
        SlgMapPointToScreen(&ctx->meteors[i]->x, &ctx->meteorTargets[i]);
        SlgMoveAnime(ctx->meteors[i]->handle, &ctx->meteors[i]->x);
        ctx->meteors[i]->userState++;
      }
      for (j = 0; j < 4; j++) {
        if (ctx->meteorTrailDelays[i][j] == 0) {
          SlgAnime **sb = &ctx->meteorTrails[i][j];
          if ((*sb)->handle == 0) {
            (*sb)->x = ctx->meteors[i]->x;
            (*sb)->y = ctx->meteors[i]->y;
            SlgPlayAnime(ctx->images2, 1, *sb, 4);
            SlgPlayAnimeOnce(&(*sb)->handle);
          }
        } else {
          int t=ctx->meteorTrailStarts[i][j];
          if (ctx->meteorTrailDelays[i][j] <= (now>=t ? now-t : now-t) * 60 / 1000) {
            ctx->meteorTrailDelays[i][j] = 0;
            SlgAnime **sb = &ctx->meteorTrails[i][j];
            (*sb)->x = ctx->meteors[i]->x;
            (*sb)->y = ctx->meteors[i]->y;
            SlgPlayAnime(ctx->images2, 1, *sb, 4);
            SlgPlayAnimeOnce(&(*sb)->handle);
          }
        }
      }
      break;
    }
    case 1:
      SlgMoveAnime(o->handle, &o->x);
      if (IsAnimeFinished(ctx->meteors[i]->handle)) {
        StopAnime(&ctx->meteors[i]->handle);
        if (SlgIsTargetAt(&ctx->meteorTargets[i]) == 1) {
          char c = SlgTargetAt(&ctx->meteorTargets[i]);
          if (!g_slgState.actors[c].side) {
            ctx->meteors[i]->flags = 1;
            ctx->meteors[i]->depth = g_slgState.actors[c].anime->depth - 1;
            SlgPlayAnimeFlip(ctx->images2, 7, ctx->meteors[i], 4, actor->anime->flip);
          } else {
            ctx->meteors[i]->flags = 1;
            ctx->meteors[i]->depth = g_slgState.actors[c].anime->depth - 1;
            SlgPlayAnimeFlip(ctx->images2, 8, ctx->meteors[i], 4, actor->anime->flip);
          }
        } else {
          ctx->meteors[i]->flags = 1;
          ctx->meteors[i]->depth = actor->anime->depth + D_00547830[i];
          SlgPlayAnimeFlip(ctx->images2, 8, ctx->meteors[i], 4, actor->anime->flip);
        }
        SlgMapPointToScreen(&ctx->meteors[i]->x, &ctx->meteorTargets[i]);
        SlgMoveAnime(ctx->meteors[i]->handle, &ctx->meteors[i]->x);
        ctx->meteors[i]->userState++;
      }
      break;
    case 2:
      if (IsAnimeFinished(o->handle)) {
        StopAnime(&ctx->meteors[i]->handle);
        ctx->meteors[i]->userState++;
      }
      break;
    case 3:
      done++;
      break;
    }
  }
  if (done == 13) result=1;
  }
  return result;
}
/* The third attack's normal: the body, three parts and two more by facing. */
void SamuraiNormal3(SlgActor *actor, SlgPoint *target) {
 int IsAnimeFinished(...);
 int i,n;
 switch(actor->anime->userState) {
 case 0:
 g_samuraiNormal3=(SamuraiNormal3State*)::operator new(40);
 g_samuraiNormal3->images=SlgLoadUnitImages(actor->unitType,5);
 g_samuraiNormal3->images2=SlgLoadUnitImages(actor->unitType,6);
 if(g_samuraiNormal3->images && g_samuraiNormal3->images2) { ++actor->anime->userState; return; }
 SlgReleaseImages(&g_samuraiNormal3->images); SlgReleaseImages(&g_samuraiNormal3->images2);::operator delete((void*)g_samuraiNormal3);SlgSkipAttack(actor);break;
 case 1:
 SlgNewAnimes(&g_samuraiNormal3->body,actor->anime,1);
 g_samuraiNormal3->body->flags=1;
 SlgPlayAnimeFlip(g_samuraiNormal3->images,D_00547850[actor->facing],g_samuraiNormal3->body,4,actor->anime->flip);
 SlgNewAnimes(g_samuraiNormal3->parts,actor->anime,3);
 for(i=0;i<3;++i) {
 g_samuraiNormal3->parts[i]->flags=1;
 g_samuraiNormal3->parts[i]->depth=D_00547870[actor->facing+i*4]+actor->anime->depth;
 SlgPlayAnimeFlip(g_samuraiNormal3->images2,D_00547858[actor->facing+i*4],g_samuraiNormal3->parts[i],4,actor->anime->flip);
 SlgPlayAnimeOnce(&g_samuraiNormal3->parts[i]->handle);
 }
 SlgNewAnimes(g_samuraiNormal3->parts2,actor->anime,2);
 for(i=0;i<2;++i) {
 g_samuraiNormal3->parts2[i]->flags=1;
 g_samuraiNormal3->parts2[i]->depth=D_00547898[actor->facing+i*4]+actor->anime->depth;
 SlgPlayAnimeFlip(g_samuraiNormal3->images2,D_00547888[actor->facing+i*4],g_samuraiNormal3->parts2[i],4,actor->anime->flip);
 SlgPlayAnimeOnce(&g_samuraiNormal3->parts2[i]->handle);
 }
 ++actor->anime->userState;return;
 case 2:
 n=0;
 for(i=3;i<6;++i) if(IsAnimeFinished(g_samuraiNormal3->parts[i-3]->handle)) ++n;
 for(i=6;i<8;++i) if(IsAnimeFinished(g_samuraiNormal3->parts2[i-6]->handle)) ++n;
 if(n==5) {
 SlgFreeAnimes(&g_samuraiNormal3->body,1);SlgFreeAnimes(g_samuraiNormal3->parts,3);SlgFreeAnimes(g_samuraiNormal3->parts2,2);
 SlgReleaseImages(&g_samuraiNormal3->images);SlgReleaseImages(&g_samuraiNormal3->images2);::operator delete((void*)g_samuraiNormal3);SlgSetActorState(actor,7);
 ++actor->anime->userState;return;
 }break;
 }
}

int SlgPlayAnime(...); int SlgStartDataTask(...); int IsAnimeFinished(...);
void SamuraiFireBall(SlgTask*);

#pragma optimize("a", off)
/* The fourth and fifth attacks' special (actor->step 0-7): the attack's animation; the screen cut into 240 line
   pictures (SamuraiMakeLines); the target moved aside (SamuraiFireStart) and the fire balls; over a fade the lines
   crossfade and wave (SamuraiCalcChange, SamuraiLineScroll); the parts' animations 1, 2, 4; after the fade back,
   the lines freed and the target put back. */
void SamuraiSpecial4(SlgActor* actor,SlgPoint* target){
int SlgNewAttackFx(...),SlgSaveAndShowPlane(...),SlgPickAttackVoice(...),SlgPlayAttackVoice(...),func_0046BC00(...),SlgFadeFromBlack(...),SlgStartTask(...),GeneralManeger(...),SetAnimeFrame(...),SlgFadeToBlack(...),SlgRestorePlanes(...),func_0046BBA0(...),RemoveSprBufVar(...),FreeSpriteVar(...),SlgFreeAttackFx(...);
int SlgHideDamageMembers(short),SlgShowDamageMembers(short);
void SamuraiLineScroll(SlgTask*);
void SamuraiMakeLines(SlgActor*);
void SamuraiFireStart(SlgActor*,SlgPoint*);
void SamuraiCalcChange(SlgTask*);

int now=GetGameTime();
int elapsed=now>=g_samuraiStart4?now-g_samuraiStart4:now-g_samuraiStart4;
elapsed=elapsed*60/1000;
switch(actor->step){
case 0:g_samuraiAnime=(SlgAttackAnime*)SlgNewAttackFx(actor);if(g_samuraiAnime){SlgSaveAndShowPlane(4,2);SamuraiMakeLines(actor);SlgPickAttackVoice(actor);SlgPlayAttackVoice();++actor->step;}break;
case 1:g_samuraiDone=0;SamuraiFireStart(actor,target);func_0046BC00();++actor->step;SlgFadeFromBlack(30);g_samuraiAnime->wait=60;g_samuraiStart4=now;SlgHideDamageMembers((short)g_slgDamageCount);SlgStartDataTask(SamuraiCalcChange,8,"Samurai::Special:CalcChange");SlgStartTask(GeneralManeger,SamuraiLineScroll,"Samurai::Special:LineScroll");break;
case 2:if(g_samuraiAnime->wait<elapsed){actor->step=3;SlgAnime *from=g_samuraiAnime->parts[0],*to=g_samuraiAnime->parts[1];
*(SlgPoint*)&to->x=*(SlgPoint*)&from->x;
g_samuraiAnime->parts[1]->depth=g_samuraiAnime->parts[0]->depth-1;
g_samuraiAnime->parts[1]->flags=1;g_samuraiAnime->wait=5;g_samuraiAnime->partCount=2;SlgPlayAnime(g_samuraiAnime->images2,1,g_samuraiAnime->parts[1],4);SlgPlayAnimeOnce(&g_samuraiAnime->parts[1]->handle);g_samuraiStart4=now;}break;
case 3:if(g_samuraiAnime->wait<elapsed){actor->step=4;SlgAnime *from=g_samuraiAnime->parts[0],*to=g_samuraiAnime->parts[2];
*(SlgPoint*)&to->x=*(SlgPoint*)&from->x;
g_samuraiAnime->parts[2]->depth=g_samuraiAnime->parts[0]->depth-1;
g_samuraiAnime->parts[2]->flags=1;g_samuraiAnime->partCount=3;g_samuraiStart4=now;SlgPlayAnime(g_samuraiAnime->images2,2,g_samuraiAnime->parts[2],4);}break;
case 4:if(IsAnimeFinished(g_samuraiAnime->parts[1]->handle)){StopAnime(&g_samuraiAnime->parts[0]->handle);g_samuraiAnime->parts[0]->flags=1;g_samuraiAnime->wait=35;++actor->step;g_samuraiStart4=now;SlgPlayAnime(g_samuraiAnime->images,2,g_samuraiAnime->parts[0],4);SetAnimeFrame(g_samuraiAnime->parts[2]->handle,1);}break;
case 5:if(g_samuraiAnime->wait<elapsed){SlgAnime *from=g_samuraiAnime->parts[0],*to=g_samuraiAnime->parts[3];
*(SlgPoint*)&to->x=*(SlgPoint*)&from->x;
g_samuraiAnime->parts[3]->depth=g_samuraiAnime->parts[0]->depth-1;
g_samuraiAnime->parts[3]->flags=1;SlgPlayAnime(g_samuraiAnime->images2,4,g_samuraiAnime->parts[3],4);g_samuraiAnime->partCount=4;++actor->step;}break;
case 6:if(IsAnimeFinished(g_samuraiAnime->parts[0]->handle)){SlgFadeToBlack(30);g_samuraiAnime->wait=60;g_samuraiStart4=now;++actor->step;}break;
case 7:if(g_samuraiAnime->wait<elapsed){g_samuraiDone=1;SlgRestorePlanes();func_0046BBA0();g_slgFlags|=6;
int i=0;do{RemoveSprBufVar(&g_samuraiShown[i]);++i;}while(i<240);::operator delete((void*)g_samuraiShown);
int* q=((int*)&D_00AFABD4);do{for(int j=0;j<240;++j){FreeSpriteVar(j*4+*q);};::operator delete((void*)(*q));++q;}while((int)q<(int)&D_00AFAC14);
SlgFreeAnimes(g_samuraiAnime->parts,4);SlgFreeAttackFx(g_samuraiAnime);SlgSetActorState(actor,7);
int y=g_samuraiTargetY;int k=g_samuraiTargetIndex&255;g_slgState.actors[k].x=g_samuraiTargetX;g_slgState.actors[k].y=y;SlgShowDamageMembers((short)g_slgDamageCount);SlgFadeFromBlack(30);
}break;
}}
#pragma optimize("", on)
/* The attack's four parts (from the actor's sprite, at the screen's origin); the first target moved to the view's
   right edge, its place kept; the first part's animation 0 and the fire balls' task. */
void SamuraiFireStart(SlgActor* actor,SlgPoint* target) {
 SlgAnime* a=actor->anime; __int64 s=*(__int64*)&a->x;
 a->x=0; actor->anime->y=0;
 SlgNewAnimes(g_samuraiAnime->parts,actor->anime,4);
 *(__int64*)&actor->anime->x=s;
 g_samuraiAnime->partCount=1;
 *(unsigned char*)&g_samuraiTargetIndex=g_slgDamageMembers[0];
 SlgActor* e=&g_slgState.actors[g_samuraiTargetIndex&255];
 g_samuraiTargetX=e->x;
 g_samuraiTargetY=e->y;
 int z=e->height;
 e->x=(g_slgState.scrollX+448)<<16;
 e->y=((g_slgState.scrollY+320)<<16)+z;
 g_samuraiAnime->target.x=0; g_samuraiAnime->target.y=0;
 g_samuraiAnime->parts[0]->flags=0;
 SlgPlayAnime(g_samuraiAnime->images,0,g_samuraiAnime->parts[0],4);
 SlgStartDataTask(SamuraiFireBall,64,"Samurai::Special:FireBall");
}

/* A frame count (SlgTask::data's shorts 3 and 4: 128, 132, unclear) and every 4 frames a fire ball
   ("Samurai::Special:ActFireBall%d") until frame 128. */
void SamuraiFireBall(SlgTask* task){int SlgEndDataTask(...);int SlgStartAnimeDataTask(...);void SamuraiActFireBall(SlgTask*);char buffer[256];switch(task->state){case 0:((short*)task->data[0])[3]=128;((short*)task->data[0])[4]=132;++task->state;task->startTime=task->now;g_samuraiFireBalls=0;break;case 1:int t=task->frames;if(((short*)task->data[0])[3]<=t){SlgEndDataTask(task);return;}t/=4;if(t>g_samuraiFireBalls){g_samuraiFireBalls=t;wsprintfA(buffer,"Samurai::Special:ActFireBall%d",t);SlgStartAnimeDataTask(SamuraiActFireBall,64,buffer);return;}break;}}

/* A fire ball's state (SlgTask::data). */
struct SamuraiBall {
    SlgAnime* sprite;                  /* +0x00 */
    int field_04, field_08;             /* +0x04 */
    SlgPoint pos;                       /* +0x0C 16.16 from the screen's middle */
    SlgPoint startPos;                  /* +0x14 */
    SlgPoint speed;                     /* +0x1C */
    SlgPoint startSpeed;                /* +0x24 */
    SlgPoint scale;                     /* +0x2C */
    SlgPoint startScale;                /* +0x34 */
};
LAYOUT_CHECK(SamuraiBall, sizeof(SamuraiBall) == 0x3C && OFFSET_IS(SamuraiBall, scale, 0x2C));

/* A fire ball (images2's animation 5) from a random direction 2048 * 8 away, its speed towards the middle slowing
   (SlgFxMul: unclear, by 0xE000) with its scale, replayed from its start each frame; over at the middle. */
void SamuraiActFireBall(SlgTask* task){
int SlgRand(...),SlgSin(int),SlgCos(int),SlgFxMul(...),SlgScaleAnime(...),SlgEndAnimeDataTask(...);
SamuraiBall* q;int i;
switch(task->state){
case 0:{
unsigned short angle=SlgRand()&511;
((SamuraiBall*)task->data[0])->pos.y=SlgSin(angle)<<11;
((SamuraiBall*)task->data[0])->pos.x=SlgCos(angle)<<11;
((SamuraiBall*)task->data[0])->speed.y=-(SlgSin(angle)<<8);
((SamuraiBall*)task->data[0])->speed.x=-(SlgCos(angle)<<8);
((SamuraiBall*)task->data[0])->scale.x=131072;((SamuraiBall*)task->data[0])->scale.y=131072;
q=(SamuraiBall*)task->data[0];{int*s=&q->pos.x,*t=&q->startPos.x;t[0]=s[0];t[1]=s[1];}
q=(SamuraiBall*)task->data[0];{int*s=&q->speed.x,*t=&q->startSpeed.x;t[0]=s[0];t[1]=s[1];}
q=(SamuraiBall*)task->data[0];{int*s=&q->scale.x,*t=&q->startScale.x;t[0]=s[0];t[1]=s[1];}
((SamuraiBall*)task->data[0])->sprite->depth=-1084;((SamuraiBall*)task->data[0])->sprite->flags=0;
q=(SamuraiBall*)task->data[0];SlgAnime* obj=q->sprite;obj->x=q->pos.x;obj->y=q->pos.y;
SlgPlayAnime(g_samuraiAnime->images2,5,((SamuraiBall*)task->data[0])->sprite,4);
task->startTime=task->now;++task->state;break;}
case 1:
/* (the volatile copies: the game's code reads and stores each word in turn) */
i=0;q=(SamuraiBall*)task->data[0];*(volatile int*)&q->pos.x=*(volatile int*)&q->startPos.x;*(volatile int*)&q->pos.y=*(volatile int*)&q->startPos.y;
q=(SamuraiBall*)task->data[0];*(volatile int*)&q->speed.x=*(volatile int*)&q->startSpeed.x;*(volatile int*)&q->speed.y=*(volatile int*)&q->startSpeed.y;
q=(SamuraiBall*)task->data[0];*(volatile int*)&q->scale.x=*(volatile int*)&q->startScale.x;*(volatile int*)&q->scale.y=*(volatile int*)&q->startScale.y;
for(;i<task->frames;++i){
q=(SamuraiBall*)task->data[0];q->pos.x+=q->speed.x;
q=(SamuraiBall*)task->data[0];q->pos.y+=q->speed.y;
((SamuraiBall*)task->data[0])->speed.x=SlgFxMul(((SamuraiBall*)task->data[0])->speed.x,0xe000);
((SamuraiBall*)task->data[0])->speed.y=SlgFxMul(((SamuraiBall*)task->data[0])->speed.y,0xe000);
((SamuraiBall*)task->data[0])->scale.x=SlgFxMul(((SamuraiBall*)task->data[0])->scale.x,0xe000);
((SamuraiBall*)task->data[0])->scale.y=SlgFxMul(((SamuraiBall*)task->data[0])->scale.y,0xe000);
}
SlgMoveAnime(((SamuraiBall*)task->data[0])->sprite->handle,&((SamuraiBall*)task->data[0])->pos);
SlgScaleAnime(((SamuraiBall*)task->data[0])->sprite->handle,&((SamuraiBall*)task->data[0])->scale);
q=(SamuraiBall*)task->data[0];q->pos.y+=q->speed.y;
q=(SamuraiBall*)task->data[0];
short d[2];d[0]=abs((short)(q->pos.x>>16));d[1]=abs((short)(q->pos.y>>16));
if(d[0]<16&&d[1]<16){StopAnime(&q->sprite->handle);SlgEndAnimeDataTask(task);}break;
}}

/* The 240 line pictures (2 pixels high, 672 wide) of the two pictures (planes 4's, SlgLoadAttackBg's), and fifteen
   crossfades between them (D_00AFABD8 ...: the first drawn on the second at 1/15 more each), the lines of the second
   shown (g_samuraiShown). D_00AFABD4 .. D_00AFAC10 are the sixteen tables' pointers, the second picture's first. */
void SamuraiMakeLines(SlgActor* a){
int SlgLoadAttackBg(...),GetSurface(...),NewSpriteFromSurface(...),DrawSpriteOn(...),SetSpriteAlpha(...),SlgPutSprite(...),SlgClearPlane(...);

int* p;int pp;int q;int r[4];int j,k,step;
p=(int*)::operator new(0x3c0);
g_samuraiShown=p;
memset(p,0,0x3c0);
pp=(int)&D_00AFABD4;
do{
p=(int*)::operator new(0x3c0);
*(int*)pp=(int)p;
memset(p,0,0x3c0);
pp+=4;
}while(pp<(int)&D_00AFAC14);
if(SlgLoadAttackBg(a,0,4)){
for(j=0;j<240;j++){
((int(__stdcall*)(int*,int,int,int,int))SetRect)(r,0,j*2,0x2a0,j*2+2);
*(int*)(D_00AFAC10+j*4)=NewSpriteFromSurface(-16,j*2,GetSurface(4),r,0);
}
}
if(SlgLoadAttackBg(a,1,4)){
for(j=0;j<240;j++){
((int(__stdcall*)(int*,int,int,int,int))SetRect)(r,0,j*2,0x2a0,j*2+2);
*(int*)(D_00AFABD4+j*4)=NewSpriteFromSurface(-16,j*2,GetSurface(4),r,0);
}
}
pp=(int)&D_00AFABD8;
step=0x100;
do{
q=step/15;
for(k=0;k<240;k++){
DrawSpriteOn(*(int*)(D_00AFABD4+k*4),0x10,0,4,0);
SetSpriteAlpha(*(int*)(D_00AFAC10+k*4),q);
DrawSpriteOn(*(int*)(D_00AFAC10+k*4),0x10,0,4,0);
SetSpriteAlpha(*(int*)(D_00AFAC10+k*4),0x100);
((int(__stdcall*)(int*,int,int,int,int))SetRect)(r,0,k*2,0x2a0,k*2+2);
*(int*)(*(int*)pp+k*4)=NewSpriteFromSurface(-16,k*2,GetSurface(4),r,0);
}
step+=0x100;
pp+=4;
}while(pp<(int)&D_00AFAC10);
for(j=0;j<240;j++){
g_samuraiShown[j]=SlgPutSprite(&D_0053C950,*(int*)(j*4+D_00AFABD4),0,0,4,1,0x1ff,0);
}
SlgClearPlane(4);
g_slgFlags&=0xfff9;
}

/* The crossfade's state (SlgTask::data's shorts). */
struct SamuraiChange {
    short state;                        /* +0x00 */
    short count;                        /* +0x02 steps left (31) */
    short step;                         /* +0x04 frames a step */
    short next;                         /* +0x06 the frame of the next */
};

/* Every 8 frames one step further through the crossfades' tables (31 steps over the 16), the shown lines redrawn. */
void SamuraiCalcChange(SlgTask* task){

int SlgEndTask(...),RemoveSprBufVar(...),SlgPutSprite(...);
if(g_samuraiDone){SlgEndTask(task);return;}
SamuraiChange* q=(SamuraiChange*)task->data[0];
switch(q->state){case 0:q->count=31;q->step=8;q->next=8;q->state=1;task->startTime=task->now;break;
case 1:if(q->next<=task->frames){q->next+=q->step-(short)task->frames;task->startTime=task->now;--q->count;if(q->count<=0){q->state=2;q->count=0;}
for(int i=0;i<240;++i){RemoveSprBufVar(&g_samuraiShown[i]);g_samuraiShown[i]=SlgPutSprite(&D_0053C950,*(int*)((&D_00AFABD4)[(32-q->count)*15/32]+i*4),0,0,4,0,511,0);}
}break;
}}

/* The lines waved sideways (a sine, 12 pixels, its phase 8 a frame) until the attack is done. */
void SamuraiLineScroll(SlgTask* task){
 int SlgEndTask(...),SlgSin(...),SetSprBufPos(...),SetRedraw(...);
 if(g_samuraiDone) task->state=100;
 switch(task->state){
 case 0:
  g_samuraiScroll=0;
  task->state=task->state+1;
  task->startTime=task->now;
  return;
 case 1:{
  int k;
  g_samuraiScroll=(task->frames*8)&0x1ff;
  for(k=0;k<0xf0;k++){
   SetSprBufPos(g_samuraiShown[k],SlgSin((g_samuraiScroll+(k*8/2)*2)&0x1ff)*12>>14,0);
  }
  SetRedraw(4,1);
  return;}
 }
 SlgEndTask(task);
}

int GkannaAttack2Run(...);
/* The fourth attack: the special (kind 1, shared with the fifth) or the normal (another file's). */
void SamuraiAttack4(SlgActor* actor,SlgPoint* target) { if(actor->unit.attackKind==ATTACK_SPECIAL) { SamuraiSpecial4(actor,target); return; } GkannaAttack2Run(actor,target); }

/* The fifth attack: as the fourth. */
void SamuraiAttack5(SlgActor* actor,SlgPoint* target) { if(actor->unit.attackKind==ATTACK_SPECIAL) { SamuraiSpecial4(actor,target); return; } GkannaAttack2Run(actor,target); }
