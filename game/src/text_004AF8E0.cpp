/* 36 functions from 0x004AF8E0 to 0x004B3450: one of the game's original objects, two characters' attacks.
   The first 19 functions (to 0x4B1A00, with the .data 0x548260-0x54828F and the .bss 0xAFDF18-0xAFDF2F) are
   Maria's special (MariaAttack in text_004AEC90 calls MariaSpecialAttack for ATTACK_SPECIAL): over the scrolled
   background (the attack's image 0) snow falls and Maria's picture (its image 1) slides in and out, Maria fades in
   and out among her effects; then at the target an ice pillar rises among ice crystals, and every target is hit.
   From SumireAttack on it is Sumire's attacks (entry point SumireAttack; its .data from 0x548290: the attack
   table, animation tables, then its strings). */
#include "common.h"
#include <windows.h>
#include <string.h>
#include "slgact.h"

/* The object's data, in the order the game has it. */
void SumireNormalAttack(SlgActor* actor, SlgPoint* target);
void SumireSpecialAttack(SlgActor* actor, SlgPoint* target);
unsigned short g_mariaIceAnime0 = 9;    /* the ice's three parts' animations (of image set 8) */
unsigned short g_mariaIceAnime1 = 10;
unsigned short g_mariaIceAnime2 = 11;
short g_mariaIceZ[4] = {-1, -2, -1, 0}; /* the ice's parts' drawing order, from the target's */
SlgPoint g_mariaIceOffsets[3] = {{0, 0x400000}, {0, 0x400000}, {0, 0x400000}}; /* the ice's parts from the target (16.16) */
unsigned short g_mariaSpecialEndAnimes[4] = {4, 3, 3, 4}; /* Maria's last animation (image set 7), by her facing */
SlgAttackFn g_sumireAttacks[4] = {SumireNormalAttack, SumireSpecialAttack, SumireNormalAttack, SumireNormalAttack}; /* by the attack's kind */
/* the black squares' motions (SumireBlackpolyData::motion), 8 by 6 */
char g_sumireBlackpolyMotions[48] = {1, 5, 2, 5, 3, 5, 2, 4, 1, 2, 1, 1, 2, 2, 3, 1, 5, 1, 1, 1, 2, 2, 2, 5, 3, 4, 4, 4, 3, 3, 3, 1, 3, 4, 4, 4, 3, 3, 1, 4, 2, 3, 2, 1, 5, 2, 2, 5};
/* the normal's and the critical's parts (SlgStartFxParts's: a part, its animation ...) */
char g_sumireNormalParts[8] = {0, 3, 0, 0, 0, 6, -1, -1};
char g_sumireCriticalParts[20] = {1, 4, 0, 0, 1, 7, -1, -1, 2, 9, -1, -1, 3, 8, 1, 1, 4, 0, 1, 1};
char g_sumireFirePoleLengths[4] = {8, 8, 8, 8}; /* the fire poles' chains' lengths */
int g_mariaSpecialStart = 0;            /* when the special's current step started (ms) */
struct MariaSpecial* g_mariaSpecial = 0;
int g_mariaIceStart = 0;                /* when the last ice crystal appeared (ms) */
int D_00AFDF24[3] = {0}; /* (nothing refers to it by its address) */
int g_sumireFirePoleCount = 0;          /* the fire poles started (their names' numbers) */
int g_sumireSpecialStart = 0;           /* when the special's step (or the last rock) started (ms) */
SlgAttackAnime* g_sumireAnime = 0;
int g_sumireRockCount = 0;              /* the rocks started (their names' numbers) */
int g_sumireBlackpolySmall = 0;         /* a black square, 76 pixels (a sprite of surface 12) */
int g_sumireFadeStart = 0;              /* when SumireSpecialFade's step started (ms) */
int g_sumireBackPictures[3] = {0};      /* the background's flames (the attack's images 0-2) */
int g_sumireBlackpoly = 0;              /* a black square, 80 pixels */
int g_sumireFireRingStart = 0;          /* when the fire ring's step started (ms) */
int g_sumireBackShown[4] = {0};          /* the background's quarters' drawn sprites */
int D_00AFDF6C = 0;                     /* (g_sumireBackShown's end: the loops' bound) */
int D_00AFDF70[2] = {0}; /* (nothing refers to it by its address) */

/* Maria's special's state (0x1110 bytes, operator new'd). The snowflakes' members are arrays, one entry a flake. */
struct MariaSpecial {
    int field_00[6];                    /* +0x0000 */
    int images;                         /* +0x0018 image set 7: Maria's */
    int images2;                        /* +0x001C image set 8: the effects, the snow, the ice */
    SlgAnime* maria;                   /* +0x0020 */
    SlgAnime* effect;                  /* +0x0024 over Maria (image set 8's animations 1, 2) */
    SlgAnime* effects[2];              /* +0x0028 over Maria (animations 3-5) */
    SlgAnime* flakes[64];              /* +0x0030 the snowflakes; their state: 0 to (re)start, 1 falling */
    SlgAnime* field_130;               /* +0x0130 under Maria (animation 0), from her picture's slide in on */
    SlgAnime* ice[3];                  /* +0x0134 the ice at the target: ice[0]'s state is MariaSpecialIce's step */
    SlgAnime* crystals[32];            /* +0x0140 the ice crystals round it */
    SlgAnime* hits[7];                 /* +0x01C0 one on each target */
    SlgPoint picturePos;                /* +0x01DC Maria's picture's (16.16, the screen's) */
    SlgPoint pictureStart;              /* +0x01E4 */
    SlgPoint pictureVel;                /* +0x01EC a frame */
    SlgPoint pictureStartVel;           /* +0x01F4 */
    int pictureTime;                    /* +0x01FC when its motion started (ms) */
    int field_200[2];                   /* +0x0200 */
    int fadeSteps;                      /* +0x0208 Maria's fade takes fadeSteps * fadeStepFrames frames */
    int fadeStepFrames;                 /* +0x020C */
    int fadeTime;                       /* +0x0210 when it started (ms) */
    short flakeAnimes[64];              /* +0x0214 the animation (65-67) */
    SlgPoint flakeVel[64];              /* +0x0294 a frame */
    int flakeSpin[64];                  /* +0x0494 added to its angle each frame (of 512) */
    int flakeAngle[64];                 /* +0x0594 its sway's */
    int flakeStartAngle[64];            /* +0x0694 */
    int flakeSway[64];                  /* +0x0794 how far it sways (2 or 4) */
    int flakePeriod[64];                /* +0x0894 frames until its sway changes */
    int flakeTime[64];                  /* +0x0994 when its flight started (ms) */
    int field_A94[64];                  /* +0x0A94 */
    int field_B94[64];                  /* +0x0B94 */
    int flakeSwayTime[64];              /* +0x0C94 when its sway last changed (ms) */
    SlgPoint flakeStart[64];            /* +0x0D94 where its flight started */
    int flakeUnits[64];                 /* +0x0F94 unclear: freed (RemoveUnitVar) when the flake is gone */
    SlgPoint wind;                      /* +0x1094 added to every flake's motion each frame */
    SlgPoint drift;                     /* +0x109C pushes the flakes off the screen's diagonal */
    unsigned flakeCount;                /* +0x10A4 the flakes started so far */
    int field_10A8;                     /* +0x10A8 (1) */
    int flakeTicks;                     /* +0x10AC when the last one started (4-frame ticks since flakesStart) */
    int flakesStart;                    /* +0x10B0 (ms) */
    SlgPoint iceScale;                  /* +0x10B4 the ice's pillar's (ice[2]), 16.16 */
    int field_10BC;                     /* +0x10BC */
    int crystalFrames;                  /* +0x10C0 the crystals restart while the ice's step is younger */
    int iceTime;                        /* +0x10C4 when the ice's step started (ms) */
    unsigned crystalCount;              /* +0x10C8 the crystals started */
    int crystalWait;                    /* +0x10CC frames from the last one to the next */
    char field_10D0[0x14];              /* +0x10D0 */
    char target;                        /* +0x10E4 the target actor (MariaSpecialTargetAt's) */
    SlgPoint targetPos;                 /* +0x10E8 where it is drawn (the screen's) */
    short fade;                         /* +0x10F0 unclear: the screen's fade level (nothing here reads it) */
    char field_10F2[0x1100 - 0x10F2];   /* +0x10F2 */
    int scroll;                         /* +0x1100 the background's scroll (StartPlaneScroll's handle) */
    int field_1104;                     /* +0x1104 */
    int picture;                        /* +0x1108 Maria's picture (a sprite of the attack's image 1) */
    int shown;                          /* +0x110C its drawn sprite (SlgPutSprite's) */
};
LAYOUT_CHECK(MariaSpecial, sizeof(MariaSpecial) == 0x1110 && OFFSET_IS(MariaSpecial, hits, 0x1C0) &&
             OFFSET_IS(MariaSpecial, flakeAnimes, 0x214) && OFFSET_IS(MariaSpecial, flakeUnits, 0xF94) &&
             OFFSET_IS(MariaSpecial, target, 0x10E4) && OFFSET_IS(MariaSpecial, shown, 0x110C));

int GetGameTime(...);
int SlgLoadUnitImages(int, int);
void SlgReleaseImages(int*);
void SlgSaveAndShowPlane(int, int);
void func_004B0630(void);
void MariaSpecialLoadBackground(SlgActor*, SlgPoint*, MariaSpecial*);
void MariaSpecialStartPicture(SlgActor*, SlgPoint*, MariaSpecial*);
void SlgHideDamageMembers(short);
void SlgShowDamageMembers(short);
char MariaSpecialTargetAt(int*);
void SlgMapPointToScreen(SlgPoint*, int*);
void SlgNewAnimes(SlgAnime**, SlgAnime*, int);
void SlgFreeAnimes(SlgAnime**, int);
int SlgPlayAnime(int, int, SlgAnime*, int);
int SlgPlayAnimeFlip(int, int, SlgAnime*, int, short);
void SlgSkipAttack(SlgActor*);
void MariaSpecialStartSnow(SlgActor*, SlgPoint*, MariaSpecial*);
void MariaSpecialSnow(SlgActor*, SlgPoint*, MariaSpecial*);
void MariaSpecialStartFadeIn(SlgActor*, SlgPoint*, MariaSpecial*);
void MariaSpecialStartFadeOut(SlgActor*, SlgPoint*, MariaSpecial*);
int MariaSpecialFadeIn(SlgActor*, SlgPoint*, MariaSpecial*);
int MariaSpecialFadeOut(SlgActor*, SlgPoint*, MariaSpecial*);
int MariaSpecialPictureIn(SlgActor*, SlgPoint*, MariaSpecial*);
void MariaSpecialPictureOut(SlgActor*, SlgPoint*, MariaSpecial*);
void MariaSpecialHidePicture(SlgActor*, SlgPoint*, MariaSpecial*);
void MariaSpecialRestartSnow(SlgActor*, SlgPoint*, MariaSpecial*);
void MariaSpecialEndSnow(SlgActor*, SlgPoint*, MariaSpecial*);
void MariaSpecialStartIce(SlgActor*, SlgPoint*, MariaSpecial*);
int MariaSpecialIce(SlgActor*, SlgPoint*, MariaSpecial*);
int StartPlaneScroll(int, int, int, int, int);
void SetPlaneScrollWrap(int, int, int);
void SlgFadeFromBlack(int);
void SlgFadeToWhite(int);
void SlgFadeFromWhite(int);
void SlgPickAttackVoice(SlgActor*);
void SlgPlayAttackVoice(void);
int SlgIsFadeDone(void);
void PauseAnime(int, int);
int IsAnimeFinished(int);
void StopAnime(int*);
void SlgPlayAnimeOnce(int*);
void FreeSpriteVar(int*);
void SlgClearPlane(int);
void SlgRestorePlanes(void);
void func_0046BBA0(void);
void SlgMoveAnime(int, int*);
void SlgSetActorState(SlgActor*, int);
void SlgSetAnimePos(SlgAnime*, SlgPoint*);
extern unsigned short g_slgFlags;

/* Maria's special, by its step (kept in her sprite's state): loaded (0), the background scrolls and the snow starts
   as the screen fades in (1-2), Maria and her effects (3-4), her picture slides in (5) and out (6) as she fades
   out, the screen fades out (7) and back in on Maria at her place (8-9), the ice (10), the hits (11). */
void MariaSpecialAttack(SlgActor* actor, SlgPoint* target)
{
    int EndHandleVar(...);
    int now = GetGameTime();
    int elapsed = ((now >= g_mariaSpecialStart) ? now - g_mariaSpecialStart : now - g_mariaSpecialStart) * 60 / 1000;
    int i;
    char c;
    switch (actor->anime->userState) {
    case 0:
        g_mariaSpecial = (MariaSpecial*)::operator new(0x1110);
        g_mariaSpecial->images = SlgLoadUnitImages(actor->unitType, 7);
        g_mariaSpecial->images2 = SlgLoadUnitImages(actor->unitType, 8);
        if (g_mariaSpecial->images != 0 && g_mariaSpecial->images2 != 0) {
            SlgSaveAndShowPlane(4, 3);
            func_004B0630();
            MariaSpecialLoadBackground(actor, target, g_mariaSpecial);
            MariaSpecialStartPicture(actor, target, g_mariaSpecial);
            SlgHideDamageMembers(g_slgDamageCount);
            g_mariaSpecial->target = MariaSpecialTargetAt(&g_slgState.actors[actor->unit.targetIndex].x);
            SlgMapPointToScreen(&g_mariaSpecial->targetPos, &g_slgState.actors[actor->unit.targetIndex].x);
            SlgNewAnimes(&g_mariaSpecial->maria, actor->anime, 1);
            g_mariaSpecial->maria->flags = 2;
            g_mariaSpecial->maria->x = 0;
            g_mariaSpecial->maria->y = 0;
            g_mariaSpecial->maria->handle = SlgPlayAnime(g_mariaSpecial->images, 1, g_mariaSpecial->maria, 4);
            actor->anime->userState++;
            return;
        }
        SlgReleaseImages(&g_mariaSpecial->images);
        SlgReleaseImages(&g_mariaSpecial->images2);
        ::operator delete((void*)g_mariaSpecial);
        SlgSkipAttack(actor);
        return;
    case 1:
        MariaSpecialStartSnow(actor, target, g_mariaSpecial);
        g_mariaSpecial->scroll = StartPlaneScroll(4, 0x14, 10, 0x10, 0x7fffffff);
        SetPlaneScrollWrap(g_mariaSpecial->scroll, 0x400, 0x200);
        SlgFadeFromBlack(0x20);
        g_mariaSpecial->fade = (short)0xff01;
        SlgPickAttackVoice(actor);
        SlgPlayAttackVoice();
        actor->anime->userState++;
        g_mariaSpecialStart = GetGameTime();
    case 2:
        MariaSpecialSnow(actor, target, g_mariaSpecial);
        g_mariaSpecial->fade += 0x20;
        if (SlgIsFadeDone() != 0) {
            g_mariaSpecial->fade = 0;
            g_mariaSpecial->maria->flags = 1;
            PauseAnime(g_mariaSpecial->maria->handle, 0);
            SlgNewAnimes(&g_mariaSpecial->effect, actor->anime, 1);
            g_mariaSpecial->effect->flags = 1;
            g_mariaSpecial->effect->depth = actor->anime->depth + 1;
            g_mariaSpecial->effect->x = 0;
            g_mariaSpecial->effect->y = 0;
            g_mariaSpecial->effect->handle = SlgPlayAnime(g_mariaSpecial->images2, 1, g_mariaSpecial->effect, 4);
            SlgPlayAnimeOnce(&g_mariaSpecial->effect->handle);
            actor->anime->userState++;
            return;
        }
        break;
    case 3:
        MariaSpecialSnow(actor, target, g_mariaSpecial);
        if (IsAnimeFinished(g_mariaSpecial->maria->handle) != 0 && g_mariaSpecial->effect->handle == 0) {
            StopAnime(&g_mariaSpecial->maria->handle);
            g_mariaSpecial->maria->flags = 0;
            g_mariaSpecial->maria->x = 0;
            g_mariaSpecial->maria->y = 0;
            MariaSpecialStartFadeIn(actor, target, g_mariaSpecial);
            g_mariaSpecial->maria->handle = SlgPlayAnime(g_mariaSpecial->images, 2, g_mariaSpecial->maria, 4);
            g_mariaSpecial->effect->flags = 0;
            g_mariaSpecial->effect->depth = actor->anime->depth + 1;
            g_mariaSpecial->effect->x = 0;
            g_mariaSpecial->effect->y = 0;
            g_mariaSpecial->effect->handle = SlgPlayAnime(g_mariaSpecial->images2, 2, g_mariaSpecial->effect, 4);
            SlgNewAnimes(g_mariaSpecial->effects, actor->anime, 2);
            g_mariaSpecial->effects[0]->flags = 1;
            g_mariaSpecial->effects[0]->depth = actor->anime->depth + 1;
            g_mariaSpecial->effects[0]->x = 0;
            g_mariaSpecial->effects[0]->y = 0;
            g_mariaSpecial->effects[0]->handle = SlgPlayAnime(g_mariaSpecial->images2, 3, g_mariaSpecial->effects[0], 4);
            SlgPlayAnimeOnce(&g_mariaSpecial->effects[0]->handle);
            actor->anime->userState++;
            return;
        }
        break;
    case 4:
        MariaSpecialFadeIn(actor, target, g_mariaSpecial);
        MariaSpecialSnow(actor, target, g_mariaSpecial);
        if (g_mariaSpecial->effects[0]->handle == 0) {
            g_mariaSpecial->effects[0]->flags = 0;
            g_mariaSpecial->effects[0]->depth = actor->anime->depth + 1;
            g_mariaSpecial->effects[0]->x = 0;
            g_mariaSpecial->effects[0]->y = 0;
            g_mariaSpecial->effects[0]->handle = SlgPlayAnime(g_mariaSpecial->images2, 4, g_mariaSpecial->effects[0], 4);
            g_mariaSpecial->effects[1]->flags = 0;
            g_mariaSpecial->effects[1]->depth = actor->anime->depth + 1;
            g_mariaSpecial->effects[1]->x = 0;
            g_mariaSpecial->effects[1]->y = 0;
            g_mariaSpecial->effects[1]->handle = SlgPlayAnime(g_mariaSpecial->images2, 5, g_mariaSpecial->effects[1], 4);
            g_mariaSpecial->wind.x = 0x80000;
            g_mariaSpecial->wind.x = 0x40000;   /* (wind.x twice, wind.y left 0: the game's) */
            MariaSpecialRestartSnow(actor, target, g_mariaSpecial);
            g_mariaSpecial->pictureVel.x = 0xfffc0000;
            g_mariaSpecial->pictureVel.y = 0xfffe0000;
            g_mariaSpecial->pictureTime = now;
            actor->anime->userState++;
            return;
        }
        break;
    case 5:
        MariaSpecialFadeIn(actor, target, g_mariaSpecial);
        MariaSpecialSnow(actor, target, g_mariaSpecial);
        if (MariaSpecialPictureIn(actor, target, g_mariaSpecial) == 1) {
            StopAnime(&g_mariaSpecial->maria->handle);
            g_mariaSpecial->maria->flags = 1;
            g_mariaSpecial->maria->x = 0;
            g_mariaSpecial->maria->y = 0;
            MariaSpecialStartFadeOut(actor, target, g_mariaSpecial);
            g_mariaSpecial->maria->handle = SlgPlayAnime(g_mariaSpecial->images, 0, g_mariaSpecial->maria, 4);
            g_mariaSpecial->effect->flags = 1;
            for (i = 0; i < 2; i++) {
                g_mariaSpecial->effects[i]->flags = 1;
                SlgPlayAnimeOnce(&g_mariaSpecial->effects[i]->handle);
            }
            SlgNewAnimes(&g_mariaSpecial->field_130, actor->anime, 1);
            g_mariaSpecial->field_130->flags = 1;
            g_mariaSpecial->field_130->depth = actor->anime->depth - 1;
            g_mariaSpecial->field_130->x = 0;
            g_mariaSpecial->field_130->y = 0;
            g_mariaSpecial->field_130->handle = SlgPlayAnime(g_mariaSpecial->images2, 0, g_mariaSpecial->field_130, 4);
            g_mariaSpecial->drift.x = 0x40000;
            g_mariaSpecial->drift.y = 0x40000;
            MariaSpecialRestartSnow(actor, target, g_mariaSpecial);
            g_mariaSpecial->fade = 0;
            g_mariaSpecial->pictureStartVel = g_mariaSpecial->pictureVel;
            g_mariaSpecial->pictureStart = g_mariaSpecial->picturePos;
            g_mariaSpecial->pictureTime = now;
            actor->anime->userState++;
            return;
        }
        break;
    case 6:
        MariaSpecialFadeOut(actor, target, g_mariaSpecial);
        MariaSpecialSnow(actor, target, g_mariaSpecial);
        MariaSpecialPictureOut(actor, target, g_mariaSpecial);
        if (IsAnimeFinished(g_mariaSpecial->maria->handle) != 0) {
            SlgFadeToWhite(0x20);
            g_mariaSpecialStart = now;
            actor->anime->userState++;
            return;
        }
        break;
    case 7:
        MariaSpecialPictureOut(actor, target, g_mariaSpecial);
        g_mariaSpecial->fade = elapsed / 32;
        if (SlgIsFadeDone() != 0) {
            g_mariaSpecial->fade = 0xff;
            StopAnime(&g_mariaSpecial->maria->handle);
            StopAnime(&g_mariaSpecial->field_130->handle);
            StopAnime(&g_mariaSpecial->effect->handle);
            MariaSpecialEndSnow(actor, target, g_mariaSpecial);
            SlgFreeAnimes(&g_mariaSpecial->effect, 1);
            SlgFreeAnimes(g_mariaSpecial->effects, 2);
            SlgFreeAnimes(&g_mariaSpecial->field_130, 1);
            EndHandleVar(&g_mariaSpecial->scroll);
            MariaSpecialHidePicture(actor, target, g_mariaSpecial);
            SlgFadeFromWhite(0x20);
            g_mariaSpecialStart = now;
            actor->anime->userState++;
            return;
        }
        break;
    case 8:
        SlgClearPlane(4);
        SlgRestorePlanes();
        func_0046BBA0();
        g_slgFlags |= 6;
        SlgShowDamageMembers(g_slgDamageCount);
        g_mariaSpecial->maria->flags = 2;
        g_mariaSpecial->maria->depth = actor->anime->depth;
        SlgMapPointToScreen((SlgPoint*)&g_mariaSpecial->maria->x, &actor->x);
        SlgPlayAnimeFlip(g_mariaSpecial->images, g_mariaSpecialEndAnimes[actor->facing], g_mariaSpecial->maria, 4, actor->anime->flip);
        actor->anime->userState++;
    case 9:
        SlgMoveAnime(g_mariaSpecial->maria->handle, &g_mariaSpecial->maria->x);
        g_mariaSpecial->fade = elapsed / 32;
        if (SlgIsFadeDone() != 0) {
            g_mariaSpecial->fade = 0;
            g_mariaSpecial->maria->flags = 1;
            PauseAnime(g_mariaSpecial->maria->handle, 0);
            MariaSpecialStartIce(actor, target, g_mariaSpecial);
            actor->anime->userState++;
            return;
        }
        break;
    case 10:
        SlgMoveAnime(g_mariaSpecial->maria->handle, &g_mariaSpecial->maria->x);
        if (MariaSpecialIce(actor, target, g_mariaSpecial) == 1) {
            SlgFreeAnimes(g_mariaSpecial->ice, 3);
            SlgFreeAnimes(g_mariaSpecial->crystals, 0x20);
            SlgNewAnimes(g_mariaSpecial->hits, actor->anime, g_slgDamageCount);
            for (c = 0; c < g_slgDamageCount; c++) {
                char k = g_slgDamageMembers[c];
                g_mariaSpecial->hits[c]->flags = 1;
                g_mariaSpecial->hits[c]->depth = g_slgState.actors[k].anime->depth - 1;
                SlgMapPointToScreen((SlgPoint*)&g_mariaSpecial->hits[c]->x, &g_slgState.actors[k].x);
                g_mariaSpecial->hits[c]->handle = SlgPlayAnime(g_mariaSpecial->images2, 6, g_mariaSpecial->hits[c], 4);
                SlgPlayAnimeOnce(&g_mariaSpecial->hits[c]->handle);
            }
            actor->anime->userState++;
            return;
        }
        break;
    case 11:
        SlgMoveAnime(g_mariaSpecial->maria->handle, &g_mariaSpecial->maria->x);
        i = 0;
        for (c = 0; c < g_slgDamageCount; c++) {
            if (g_mariaSpecial->hits[c]->handle == 0)
                i++;
        }
        if (i == g_slgDamageCount) {
            StopAnime(&g_mariaSpecial->maria->handle);
            FreeSpriteVar(&g_mariaSpecial->picture);
            SlgReleaseImages(&g_mariaSpecial->images);
            SlgReleaseImages(&g_mariaSpecial->images2);
            SlgFreeAnimes(&g_mariaSpecial->maria, 1);
            SlgFreeAnimes(g_mariaSpecial->hits, g_slgDamageCount);
            actor->anime->userState++;
            SlgSetActorState(actor, 7);
            return;
        }
        break;
    case 12:
        SlgMoveAnime(actor->anime->handle, (int*)target);
        SlgSetAnimePos(actor->anime, target);
        SlgSetActorState(actor, 7);
        break;
    }
}

/* (Empty.) */
void func_004B0630(void) {
}

int MariaSpecialSameTile(int*,int*);
/* The target on the tile of a position (16.16): the first target if none is. */
char MariaSpecialTargetAt(int* p){
 int a[2],b[2];
 a[0]=p[0];a[1]=p[1];
 signed char i=0;
 for(;i<g_slgDamageCount;++i){
  SlgMapPointToScreen((SlgPoint*)b,&g_slgState.actors[g_slgDamageMembers[i]].x);
  if(MariaSpecialSameTile(a,b)==1)break;
 }
 signed char index;
 if(i<g_slgDamageCount)index=i;else index=0;
 return g_slgDamageMembers[index];
}

int SlgSnapToCell(...);
/* Whether two map positions (16.16) are on one tile (SlgSnapToCell's; SlgSameTile's twin). */
int MariaSpecialSameTile(int* a,int* b) { SlgCell v; SlgCell& tile=*(SlgCell*)&a;   /* (a's tile in the parameter's own slot, as the game's) */
SlgSnapToCell(&tile,(int)(short)(a[0]>>16),(int)(short)(a[1]>>16)); SlgSnapToCell(&v,(int)(short)(b[0]>>16),(int)(short)(b[1]>>16)); return tile.x==v.x && tile.y==v.y; }

/* Loads the attack's image 0 into plane 4, tiled 2 by 2 (the background the special scrolls). */
void MariaSpecialLoadBackground(SlgActor* actor, SlgPoint*, MariaSpecial*) {
    int SlgLoadAttackBgTiled(SlgActor*,int,int,unsigned,unsigned,int,int);
    SlgLoadAttackBgTiled(actor, 0, 4, 1024, 512, 2, 2);
}

/* Makes Maria's picture (the attack's image 1, by surface 12), off the screen's top left. */
void MariaSpecialStartPicture(SlgActor* actor,SlgPoint*,MariaSpecial* s){
 int SlgLoadAttackBgRect(SlgActor*,int,int,RECT*),GetSurface(int),NewSpriteFromSurface(int,int,int,RECT*,int);void SetSpriteAlpha(int,int);
 RECT rect;
 s->picture=0;
 if(SlgLoadAttackBgRect(actor,1,0xc,&rect)){
  int h=NewSpriteFromSurface(0,0,GetSurface(0xc),&rect,0);
  s->picture=h;
  SetSpriteAlpha(h,0x10100);
 }
 s->picturePos.x=0xfd800000;
 s->picturePos.y=0xfe200000;
 s->shown=0;
 s->pictureStart=s->picturePos;
 s->pictureVel.x=0;
 s->pictureVel.y=0;
}

extern char D_0053C950;
/* Slides the picture in (at its speed, from its start) and draws it: 1 once it is 320 pixels left of the middle. */
int MariaSpecialPictureIn(SlgActor*, SlgPoint*, MariaSpecial* s)
{
  int RemoveSprBufVar(int*), SlgPutSprite(char*,int,int,int,int,int,int,int);
  int now = GetGameTime();
  int start = s->pictureTime;
  int t = (now >= start ? now - start : now - start) * 60 / 1000;
  s->picturePos.x = s->pictureStart.x - s->pictureVel.x * t;
  s->picturePos.y = s->pictureStart.y - s->pictureVel.y * t;
  RemoveSprBufVar(&s->shown);
  s->shown = SlgPutSprite(&D_0053C950, s->picture,
      (short)(s->picturePos.x >> 16), (short)(s->picturePos.y >> 16), 4, 1, -0x5ff, 0);
  return s->picturePos.x >= -0x1400000;
}

/* Slides the picture out, faster each frame (up to 12 and 6 pixels a frame), replayed from its start. */
void MariaSpecialPictureOut(SlgActor*, SlgPoint*, MariaSpecial* s) {
 int SetSprBufPos(int,int,int);
 int now=GetGameTime();
 int start=s->pictureTime;
 int n=(now>=start?now-start:now-start)*60/1000;
 SlgPoint* vel=&s->pictureVel;
 SlgPoint* pos=&s->picturePos;
 *vel=s->pictureStartVel;
 *pos=s->pictureStart;
 for(int i=0;i<n;i++) {
 vel->x+=-0x6000; vel->y+=-0x3000;
 if(vel->x<=-0xc0000) vel->x=-0xc0000;
 if(vel->y<=-0x60000) vel->y=-0x60000;
 pos->x-=vel->x;
 pos->y-=vel->y;
 }
 SetSprBufPos(s->shown,(int)(short)(pos->x>>16),(int)(short)(pos->y>>16));
}

/* Takes the picture's drawn sprite away. */
void MariaSpecialHidePicture(SlgActor*, SlgPoint*, MariaSpecial* s)
{
  int RemoveSprBufVar(int*);
  RemoveSprBufVar(&s->shown);
}

/* Starts Maria's fade in: 64 frames. */
void MariaSpecialStartFadeIn(SlgActor*, SlgPoint*, MariaSpecial* s)
{
  s->fadeSteps = 4;
  s->fadeStepFrames = 0x10;
  s->fadeTime = GetGameTime();
}

/* Starts Maria's fade out: 4 frames. */
void MariaSpecialStartFadeOut(SlgActor*, SlgPoint*, MariaSpecial* s)
{
  s->fadeSteps = 2;
  s->fadeStepFrames = 2;
  s->fadeTime = GetGameTime();
}

/* Fades Maria in (her sprite's blend 6, alpha 0-128): 1 once done. */
int MariaSpecialFadeIn(SlgActor*, SlgPoint*, MariaSpecial* s) {
 void SlgSetAnimeAlpha(SlgAnime*,int);
 int x=GetGameTime()<s->fadeTime ? GetGameTime() : GetGameTime();
 x=(((x-s->fadeTime)*60/1000)*128)/(s->fadeSteps)/(s->fadeStepFrames);
 if(x<128) {SlgSetAnimeAlpha(s->maria,x+0x60000); return 0;}
 SlgSetAnimeAlpha(s->maria,0x60080); return 1;
}

/* Fades Maria out: 1 once done (then drawn plain). */
int MariaSpecialFadeOut(SlgActor*, SlgPoint*, MariaSpecial* s) {
 void SlgSetAnimeAlpha(SlgAnime*,int);
 int x=GetGameTime()<s->fadeTime ? GetGameTime()-s->fadeTime : GetGameTime()-s->fadeTime;
 x=((x*60/1000)*128)/(s->fadeSteps)/(s->fadeStepFrames);
 x=128-x;
 if(x>0) {SlgSetAnimeAlpha(s->maria,x+0x60000); return 0;}
 SlgSetAnimeAlpha(s->maria,0x100); return 1;
}

/* A flake's int member (MariaSpecial's arrays), reached from where p points in the flakes' array `from`: the
   flakes' loops walk one or two arrays and reach the others from them, as the game's. */
#define MARIA_FLAKE(p, from, member) \
    (*(int*)((char*)(p) + OFFSET_OF(MariaSpecial, member) - OFFSET_OF(MariaSpecial, from)))

/* Makes the 64 snowflakes, behind Maria and hidden, and starts the snow (no wind). */
void MariaSpecialStartSnow(SlgActor* actor, SlgPoint*, MariaSpecial* s){
int i;
SlgNewAnimes(s->flakes,actor->anime,0x40);
for(i=0;i<0x40;i++){s->flakes[i]->depth=actor->anime->depth-2;s->flakes[i]->flags=0;s->flakeUnits[i]=0;}
s->wind.x=0;s->wind.y=0;s->drift.x=0;s->drift.y=0;s->flakeCount=0;s->field_10A8=1;s->flakeTicks=0;
s->flakesStart=GetGameTime();
}

/* The snow, every frame: a flake more every 4 frames (up to 64); each one falls from a random place over the
   screen's top, swaying, blown by the wind and the drift, replayed from its flight's start, and starts again once
   it is past the screen's bottom. */
void MariaSpecialSnow(SlgActor*, SlgPoint*, MariaSpecial* s){
 int SlgRand(...),SlgDrawUnit(...),SlgSin(...),RemoveUnitVar(...);
 const int now=GetGameTime();
 int start=s->flakesStart;
 int elapsed=(now>=start?now-start:now-start)*60/1000/4;
 if(elapsed>s->flakeTicks&&s->flakeCount<64){
 s->flakes[s->flakeCount]->userState=0;
 ++s->flakeCount;s->flakeTicks=elapsed;
 }
 /* p walks flakeSway[], vy flakeVel[].y, kind flakeAnimes[]; the rest are reached from p and vy (the volatile
    accesses and register variables steer the order of the game's loads and stores) */
#define FLAKE (*(SlgAnime**)&MARIA_FLAKE(p, flakeSway, flakes))
#define AT(member) MARIA_FLAKE(p, flakeSway, member)
#define VAT(member) (*(volatile int*)&AT(member))
#define VX MARIA_FLAKE(vy, flakeVel[0].y, flakeVel[0].x)
#define START (*(__int64*)&MARIA_FLAKE(vy, flakeVel[0].y, flakeStart[0].x))
 unsigned i=0;if(s->flakeCount>0){int*p=s->flakeSway;int*vy=&s->flakeVel[0].y;short*kind=s->flakeAnimes;
 do {
 switch(FLAKE->userState){
 case 1:
 SlgDrawUnit(s->images2,(int)*kind,0,&FLAKE->x,4,1);
 if(FLAKE->y>=0xf00000){FLAKE->userState=0;RemoveUnitVar(&AT(flakeUnits));break;}
 start=AT(flakeSwayTime);
 if((unsigned)AT(flakePeriod)<=(unsigned)((now>=start?now-start:now-start)*60/1000)){
 *p=((SlgRand()>>16)%2)*2+2;VAT(flakePeriod)=(SlgRand()>>16)%64+18;AT(flakeSwayTime)=now;
 }
 start=AT(flakeTime);
 {int count=(now>=start?now-start:now-start)*60/1000;
 *(__int64*)&FLAKE->x=START;AT(flakeAngle)=AT(flakeStartAngle);
 for(;count>0;--count){
 VAT(flakeAngle)=(VAT(flakeAngle)+AT(flakeSpin))&511;
 {register SlgAnime*obj=FLAKE;obj->x+=(SlgSin(AT(flakeAngle))<<2)**p;}
 FLAKE->x+=*(volatile int*)&VX+s->wind.x;
 FLAKE->y+=*(volatile int*)vy+s->wind.y;
 {register SlgAnime*obj=FLAKE;
 if(obj->x*7/10>=obj->y){obj->x+=s->drift.x;FLAKE->y-=s->drift.y;}
 else {obj->x-=s->drift.x;FLAKE->y+=s->drift.y;}}
 }break;}
 case 0:
 FLAKE->x=((SlgRand()>>16)%960-640)<<16;
 FLAKE->y=0xff200000;
 *kind=(SlgRand()>>16)%3+65;VX=0;
 *vy=((((SlgRand()>>16)%8)<<16)>>1)+0x20000;
 VAT(flakeSpin)=512/((SlgRand()>>16)%32+15);AT(flakeAngle)=0;
 *p=((SlgRand()>>16)%2)*2+2;VAT(flakePeriod)=(SlgRand()>>16)%64+18;
 AT(flakeTime)=now;VAT(field_A94)=0;VAT(field_B94)=0;VAT(flakeSwayTime)=now;
 START=*(__int64*)&FLAKE->x;
 AT(flakeStartAngle)=AT(flakeAngle);VAT(flakeUnits)=0;++FLAKE->userState;break;
 }
 ++i;++kind;++p;vy+=2;
 }while(i<s->flakeCount);}
#undef FLAKE
#undef AT
#undef VAT
#undef VX
#undef START
}

/* Restarts every falling flake's flight from where it is now (the wind or the drift changed). */
void MariaSpecialRestartSnow(SlgActor*, SlgPoint*, MariaSpecial* s) {
int t=GetGameTime(); unsigned i=0;
if (0 < s->flakeCount) {
SlgPoint* start=s->flakeStart; SlgAnime** flake=s->flakes;
do { SlgAnime* f=*flake; if (f->userState==1) { start->x=f->x; start->y=f->y; MARIA_FLAKE(flake, flakes, flakeStartAngle)=MARIA_FLAKE(flake, flakes, flakeAngle); MARIA_FLAKE(flake, flakes, flakeTime)=t; } ++i; ++flake; ++start; } while(i<s->flakeCount);
}}

/* Ends the snow: frees what the flakes hold, and their sprites. */
void MariaSpecialEndSnow(SlgActor*, SlgPoint*, MariaSpecial* s)
{
  void RemoveUnitVar(int*);
  int i;
  for (i = 0; i < 0x40; i++) {
    if (s->flakeUnits[i] != 0)
      RemoveUnitVar(&s->flakeUnits[i]);
  }
  SlgFreeAnimes(s->flakes,0x40);
}

/* Makes the ice's three parts at the target, hidden (the first one's animation started, drawn plain), and its 32
   crystals. */
void MariaSpecialStartIce(SlgActor* actor, SlgPoint*, MariaSpecial* s)
{
  void SlgSetAnimeAlpha(SlgAnime*,int);
  unsigned i;

  SlgNewAnimes(s->ice,actor->anime,3);
  for (i = 0; i < 3; i++) {
    s->ice[i]->flags = 0;
    s->ice[i]->depth = g_slgState.actors[s->target].anime->depth + (unsigned short)g_mariaIceZ[i];
    s->ice[i]->x = g_mariaIceOffsets[i].x + s->targetPos.x;
    s->ice[i]->y = g_mariaIceOffsets[i].y + s->targetPos.y;
    s->ice[i]->userState = 0;
    if (i == 0) {
      SlgPlayAnime(s->images2,(*(unsigned int*)&g_mariaIceAnime0) & 0xffff,s->ice[0],4);   /* (read as a dword and masked, as the game's) */
      SlgSetAnimeAlpha(s->ice[0],0x10100);
    }
  }
  SlgNewAnimes(s->crystals,actor->anime,0x20);
}

/* The ice, every frame, by its step (ice[0]'s state): the crystals appear, one every 8 frames, for 64 frames (1),
   the pillar grows (2-3) as the crystals rise along it, shrinks (4) as they scatter down, until they are over (5):
   then 1 (6). */
int MariaSpecialIce(SlgActor*, SlgPoint*, MariaSpecial* s)
{
  int SlgRand(...);
  void SlgSetAnimeAlpha(SlgAnime*,int);
  void SlgScaleAnime(int,SlgPoint*);
  int done;
  int now;
  unsigned i;
  int r;
  int ticks;
  int frames;
  int count;
  int y;

  done = 0;
  now = GetGameTime();
  ticks = ((now >= g_mariaIceStart ? now - g_mariaIceStart : now - g_mariaIceStart) * 0x3c) / 1000;
  frames = (now >= s->iceTime ? now - s->iceTime : now - s->iceTime);
  frames = frames * 0x3c / 1000;
  switch(s->ice[0]->userState) {
  case 0:
    for (i = 0; i < 0x20; i++) {
      s->crystals[i]->flags = 1;
      s->crystals[i]->depth = g_slgState.actors[s->target].anime->depth + -4;
      r = SlgRand();
      s->crystals[i]->x = ((r >> 0x10) % 0x30 - 0x18) * 0x20000 + s->targetPos.x;
      r = SlgRand();
      s->crystals[i]->y = ((r >> 0x10) % 0x50 - 0x30) * 0x20000 + s->targetPos.y;
    }
    ticks = 0;
    s->crystalFrames = 0x40;
    s->crystalWait = 0;
    s->crystalCount = 0;
    s->iceTime = now;
    s->ice[0]->userState++;
    g_mariaIceStart = now;
    frames = 0;
  case 1:
    if ((s->crystalWait <= ticks) && (s->crystalCount < 0x20)) {
      s->crystals[s->crystalCount]->handle = SlgPlayAnime(s->images2,8,s->crystals[s->crystalCount],4);
      s->crystalWait = 8;
      s->crystalCount++;
      g_mariaIceStart = now;
    }
    for (i = 0; i < s->crystalCount; i++) {
      if (IsAnimeFinished(s->crystals[i]->handle) != 0 && s->crystalFrames > frames) {
        StopAnime(&s->crystals[i]->handle);
        s->crystals[i]->flags = 1;
        s->crystals[i]->depth = g_slgState.actors[s->target].anime->depth + -8;
        r = SlgRand();
        s->crystals[i]->x = ((r >> 0x10) % 0x30 - 0x18) * 0x20000 + s->targetPos.x;
        r = SlgRand();
        s->crystals[i]->y = ((r >> 0x10) % 0x50 - 0x30) * 0x20000 + s->targetPos.y;
        s->crystals[i]->handle = SlgPlayAnime(s->images2,8,s->crystals[i],4);
      }
    }
    if (s->crystalFrames <= frames) {
      StopAnime(&s->ice[0]->handle);
      s->iceScale.x = 0x10000;
      s->iceScale.y = 0x10000;
      SlgPlayAnime(s->images2,g_mariaIceAnime1,s->ice[1],4);
      SlgPlayAnime(s->images2,(*(unsigned int*)&g_mariaIceAnime2) & 0xffff,s->ice[2],4);   /* (read as a dword and masked, as the game's) */
      SlgSetAnimeAlpha(s->ice[1],0x10100);
      SlgSetAnimeAlpha(s->ice[2],0x10100);
      s->ice[0]->userState++;
      goto finish;
    }
    break;
  case 2:
    s->ice[1]->y = 0x400000 + s->targetPos.y + s->iceScale.y * -0x60;
    SlgMoveAnime(s->ice[1]->handle,&s->ice[1]->x);
    SlgScaleAnime(s->ice[2]->handle,&s->iceScale);
    count = 0;
    for (i = 0; i < s->crystalCount; i++) {
      if (IsAnimeFinished(s->crystals[i]->handle) != 0)
        count++;
    }
    if (count == (int)s->crystalCount) {
      for (i = 0; i < 0x20; i++) {
        StopAnime(&s->crystals[i]->handle);
        s->crystals[i]->flags = 1;
        s->crystals[i]->depth = g_slgState.actors[s->target].anime->depth + -8;
        s->crystals[i]->handle = SlgPlayAnime(s->images2,7,s->crystals[i],4);
      }
      s->crystalCount = 0;
      s->crystalWait = 1;
      g_mariaIceStart = now;
      s->iceTime = now;
      s->ice[0]->userState++;
      goto finish;
    }
    break;
  case 3:
    SlgMoveAnime(s->ice[1]->handle,&s->ice[1]->x);
    SlgScaleAnime(s->ice[2]->handle,&s->iceScale);
    if (s->crystalWait <= ticks && (i = s->crystalCount, i < 0x20)) {
      r = SlgRand();
      s->crystals[i]->x = ((r >> 0x10) % 0x30 - 0x18) * 0x20000 + s->targetPos.x;
      r = SlgRand();
      s->crystals[i]->y = ((r >> 16) % 32 << 16) + s->ice[1]->y;
      s->crystalWait = 1;
      s->crystalCount++;
      g_mariaIceStart = now;
    }
    for (i = 0; i < s->crystalCount; i++) {
      SlgMoveAnime(s->crystals[1]->handle,&s->crystals[1]->x);   /* (always the second crystal's: the game's) */
      if (IsAnimeFinished(s->crystals[i]->handle) != 0) {
        StopAnime(&s->crystals[i]->handle);
        s->crystals[i]->flags = 1;
        s->crystals[i]->depth = g_slgState.actors[s->target].anime->depth + -8;
        r = SlgRand();
        s->crystals[i]->x = ((r >> 0x10) % 0x30 - 0x18) * 0x20000 + s->targetPos.x;
        r = SlgRand();
        s->crystals[i]->y = ((r >> 16) % 16) * 0x20000 + s->ice[1]->y;
        s->crystals[i]->handle = SlgPlayAnime(s->images2,7,s->crystals[i],4);
      }
    }
    s->iceScale.y = (frames * 0x60000 / 64) + 0x10000;
    count = 0;
    if (s->iceScale.y >= 0x60000) {
      s->iceScale.y = 0x60000;
      count = 1;
    }
    s->ice[1]->y = s->targetPos.y - s->iceScale.y * 0x60 + 0x400000;
    if (s->crystalCount == 0x20)
      count++;
    if (count == 2) {
      s->iceTime = now;
      s->ice[0]->userState++;
      goto finish;
    }
    break;
  case 4:
    SlgMoveAnime(s->ice[1]->handle,&s->ice[1]->x);
    SlgScaleAnime(s->ice[2]->handle,&s->iceScale);
    for (i = 0; i < 0x20; i++) {
      if (IsAnimeFinished(s->crystals[i]->handle) != 0) {
        StopAnime(&s->crystals[i]->handle);
        s->crystals[i]->flags = 1;
        s->crystals[i]->depth = g_slgState.actors[s->target].anime->depth + -8;
        r = SlgRand();
        s->crystals[i]->x = ((r >> 0x10) % 0x30 - 0x18) * 0x20000 + s->targetPos.x;
        y = s->targetPos.y;     /* (read before the random number, as the game's) */
        r = SlgRand();
        s->crystals[i]->y = (((r >> 16) % ((short)(y >> 16) + 0xf0)) - 0xf0) * 0x10000 + y;   /* (from the screen's top to the target) */
        s->crystals[i]->handle = SlgPlayAnime(s->images2,7,s->crystals[i],4);
        SlgPlayAnimeOnce(&s->crystals[i]->handle);
      }
    }
    s->iceScale.x = 0x10000 - (frames * 0x10000 / 32);
    if (s->iceScale.x <= 0) {
      s->ice[0]->userState++;
      goto finish;
    }
    break;
  case 5:
    count = 0;
    for (i = 0; i < 0x20; i++) {
      if (s->crystals[i]->handle == 0)
        count++;
    }
    if (count == 0x20) {
      StopAnime(&s->ice[1]->handle);
      StopAnime(&s->ice[2]->handle);
      s->ice[0]->userState = s->ice[0]->userState + 1;
      goto finish;
    }
    break;
  case 6:
    done = 1;
  }
finish:
  return done;
}

/* ---- Sumire's attacks ---- */

/* Sumire's attack: by the attack's kind (g_sumireAttacks). */
void SumireAttack(SlgActor* actor, SlgPoint* target)
{
  g_sumireAttacks[actor->unit.attackKind](actor, target);
}

/* The normal and critical attacks (and kind 3's): the animation made, the critical's or the normal's own run every
   frame (the animation's frame). */
void SumireNormalAttack(SlgActor* actor, SlgPoint* target)
{
  SlgAttackAnime* SlgNewAttackFx(SlgActor*);
  void SumireStartCritical(SlgActor*,SlgPoint*);
  void SumireCritical(SlgActor*,SlgPoint*);
  void SumireStartNormal(SlgActor*,SlgPoint*);
  void SumireNormal(SlgActor*,SlgPoint*);
  if (actor->step == 0) {
    g_sumireAnime = SlgNewAttackFx(actor);
    if (g_sumireAnime) {
      if (actor->unit.attackKind == ATTACK_CRITICAL) {
        g_sumireAnime->frame = SumireCritical;
        SumireStartCritical(actor,target);
        actor->step += 1;
        return;
      }
      g_sumireAnime->frame = SumireNormal;
      SumireStartNormal(actor,target);
      actor->step += 1;
      return;
    }
  }
  else {
    g_sumireAnime->frame(actor,target);
  }
}

/* The critical's start: its parts (5 facing down, 4 up), the target, 60 frames' wait. */
void SumireStartCritical(SlgActor* actor, SlgPoint* target)
{
  void SlgNewAnimes(SlgAnime**,SlgAnime*,int);
  if (actor->facing == FACING_DOWN_RIGHT || actor->facing == FACING_DOWN_LEFT)
    g_sumireAnime->partCount = 5;
  else
    g_sumireAnime->partCount = 4;
  SlgNewAnimes(g_sumireAnime->parts,actor->anime,(int)g_sumireAnime->partCount);
  g_sumireAnime->target.x = target->x;
  g_sumireAnime->target.y = target->y;
  g_sumireAnime->wait = 0x3c;
}

/* The critical, by its step: two hits on every target and the parts started (1), 60 frames (2), 60 more (3), until
   the parts end (4), a frame (5). */
void SumireCritical(SlgActor* actor,SlgPoint* target){
int GetGameTime(...);void SlgPlayAnimeOnce(int*);void SlgFreeAnimes(SlgAnime**,int);void SlgFreeAttackFx(SlgAttackAnime*);void SlgSetActorState(SlgActor*,int);
void SlgStartAutoPtnChg(int,int*,short,int,int,int);void SlgStartFxParts(SlgAnime**,char*,short,char,SlgAttackAnime*,int);short SlgCountFxParts(SlgPoint*,SlgAttackAnime*);

int now=GetGameTime();
int elapsed=now>=g_sumireAnime->start?now-g_sumireAnime->start:now-g_sumireAnime->start;
int frames=elapsed*60/1000;
switch(actor->step){
case 1:{
g_sumireAnime->start=now;
for(short i=0;i<(signed char)g_slgDamageCount;++i){
SlgStartAutoPtnChg(11,&g_slgState.actors[(signed char)g_slgDamageMembers[i]].x,g_slgState.actors[(signed char)g_slgDamageMembers[i]].anime->depth-1,0,g_sumireAnime->images2,4);
SlgStartAutoPtnChg(12,&g_slgState.actors[(signed char)g_slgDamageMembers[i]].x,g_slgState.actors[(signed char)g_slgDamageMembers[i]].anime->depth-1,0,g_sumireAnime->images2,4);
}
SlgStartFxParts(g_sumireAnime->parts,g_sumireCriticalParts,g_sumireAnime->partCount,actor->facing,g_sumireAnime,4);
g_sumireAnime->parts[3]->flags=1;
g_sumireAnime->parts[2]->flags=1;
g_sumireAnime->parts[1]->flags=1;
SlgPlayAnimeOnce(&g_sumireAnime->parts[1]->handle);
SlgPlayAnimeOnce(&g_sumireAnime->parts[2]->handle);
SlgPlayAnimeOnce(&g_sumireAnime->parts[3]->handle);
if(g_sumireAnime->partCount==5){g_sumireAnime->parts[4]->flags=1;SlgPlayAnimeOnce(&g_sumireAnime->parts[4]->handle);}
++actor->step;
break;
}
case 2:SlgCountFxParts(target,g_sumireAnime);if(g_sumireAnime->wait<=frames){g_sumireAnime->wait=60;g_sumireAnime->start=now;++actor->step;}break;
case 3:SlgCountFxParts(target,g_sumireAnime);if(g_sumireAnime->wait<=frames)++actor->step;break;
case 4:if(!SlgCountFxParts(target,g_sumireAnime)){g_sumireAnime->wait=1;g_sumireAnime->start=now;++actor->step;}break;
case 5:SlgCountFxParts(target,g_sumireAnime);if(g_sumireAnime->wait<=frames){SlgFreeAnimes(g_sumireAnime->parts,(int)g_sumireAnime->partCount);SlgFreeAttackFx(g_sumireAnime);++actor->step;SlgSetActorState(actor,7);}break;
}
}

/* The normal's start: its two parts, the target, 57 frames' wait. */
void SumireStartNormal(SlgActor* actor, SlgPoint* target)
{
  void SlgNewAnimes(SlgAnime**,SlgAnime*,int);
  g_sumireAnime->partCount = 2;
  SlgNewAnimes(g_sumireAnime->parts,actor->anime,2);
  g_sumireAnime->target.x = target->x;
  g_sumireAnime->target.y = target->y;
  g_sumireAnime->wait = 0x39;
}

/* The normal, by its step: a hit on every target (not kind 3's) and the parts started (1), 57 frames (2), until the
   parts end (3), a frame (4). */
void SumireNormal(SlgActor* actor,SlgPoint* target){
int GetGameTime(...);void SlgPlayAnimeOnce(int*);void SlgFreeAnimes(SlgAnime**,int);void SlgFreeAttackFx(SlgAttackAnime*);void SlgSetActorState(SlgActor*,int);
void SlgStartAutoPtnChg(int,int*,short,int,int,int);void SlgStartFxParts(SlgAnime**,char*,int,char,SlgAttackAnime*,int);short SlgCountFxParts(SlgPoint*,SlgAttackAnime*);

int now=GetGameTime();
int elapsed=now>=g_sumireAnime->start?now-g_sumireAnime->start:now-g_sumireAnime->start;
int frames=elapsed*60/1000;
switch(actor->step){
case 1:
g_sumireAnime->start=now;
if(actor->unit.attackKind!=3){for(short i=0;i<(signed char)g_slgDamageCount;++i)
SlgStartAutoPtnChg(10,&g_slgState.actors[(signed char)g_slgDamageMembers[i]].x,g_slgState.actors[(signed char)g_slgDamageMembers[i]].anime->depth-1,0,g_sumireAnime->images2,4);
}
SlgStartFxParts(g_sumireAnime->parts,g_sumireNormalParts,2,actor->facing,g_sumireAnime,4);
g_sumireAnime->parts[1]->flags=1;SlgPlayAnimeOnce(&g_sumireAnime->parts[1]->handle);++actor->step;break;
case 2:SlgCountFxParts(target,g_sumireAnime);if(g_sumireAnime->wait<=frames)++actor->step;break;
case 3:if(!SlgCountFxParts(target,g_sumireAnime)){g_sumireAnime->wait=1;g_sumireAnime->start=now;++actor->step;}break;
case 4:SlgCountFxParts(target,g_sumireAnime);if(g_sumireAnime->wait<=frames){SlgFreeAnimes(g_sumireAnime->parts,(int)g_sumireAnime->partCount);SlgFreeAttackFx(g_sumireAnime);++actor->step;SlgSetActorState(actor,7);}break;
}
}

/* A black square's task's data ("Sumire::Blackpoly%d%d", 0x40 bytes): the squares covering the screen fly off it
   or shrink and spin away, each its own way. */
struct SumireBlackpolyData {
    SlgPoint pos;                       /* +0x00 16.16, the screen's */
    SlgPoint start;                     /* +0x08 where its motion started */
    int picture;                        /* +0x10 g_sumireBlackpoly, then g_sumireBlackpolySmall */
    int shown;                          /* +0x14 its drawn sprite (SlgPutSprite's) */
    int z;                              /* +0x18 */
    int angle;                          /* +0x1C its spin (of 0x40: a turn's eighth) */
    int time;                           /* +0x20 when its motion started (ms) */
    SlgPoint vel;                       /* +0x24 a frame */
    SlgPoint startVel;                  /* +0x2C */
    SlgPoint accel;                     /* +0x34 */
    short motion;                       /* +0x3C 0 stays, 1-4 flies off (up left, up right, right, left), 5 spins */
    short order;                        /* +0x3E its row and column's sum (unclear: nothing reads it) */
};
LAYOUT_CHECK(SumireBlackpolyData, sizeof(SumireBlackpolyData) == 0x40 && OFFSET_IS(SumireBlackpolyData, vel, 0x24) &&
             OFFSET_IS(SumireBlackpolyData, motion, 0x3C));

/* A rock's task's data ("Sumire::Rock%d", 0x28 bytes): it flies in to the screen's middle from a random way,
   shrinking and turning. */
struct SumireRockData {
    SlgAnime* sprite;                  /* +0x00 */
    SlgPoint vel;                       /* +0x04 */
    SlgPoint start;                     /* +0x0C 340 pixels out */
    int scale;                          /* +0x14 16.16 */
    int shrink;                         /* +0x18 a frame */
    short angle;                        /* +0x1C */
    short spin;                         /* +0x1E a frame (8 or -8) */
    int time;                           /* +0x20 when it started (ms) */
    int mover;                          /* +0x24 the handle moving it (StartMotion's) */
};
LAYOUT_CHECK(SumireRockData, sizeof(SumireRockData) == 0x28 && OFFSET_IS(SumireRockData, angle, 0x1C) &&
             OFFSET_IS(SumireRockData, mover, 0x24));

/* A fire pole's task's data ("Sumire::actFirePole%d", 0x20 bytes): four chains of poles grow out of Sumire along
   the diagonals, each pole starting the next one, then blow apart. */
struct SumireFirePoleData {
    SlgAnime* sprite;                  /* +0x00 */
    SumireFirePoleData* next;           /* +0x04 the next pole's of its chain */
    SlgPoint offset;                    /* +0x08 a pole's step along its diagonal (36 by 18 pixels) */
    SlgPoint scale;                     /* +0x10 */
    short flags;                        /* +0x18 & 15 its number in its chain, >> 4 & 3 the chain, 0x8000 the chain's last */
    short wait;                         /* +0x1A frames before it shows (its number) */
    int time;                           /* +0x1C (ms) */
};
LAYOUT_CHECK(SumireFirePoleData, sizeof(SumireFirePoleData) == 0x20 && OFFSET_IS(SumireFirePoleData, flags, 0x18) &&
             OFFSET_IS(SumireFirePoleData, time, 0x1C));

extern char D_0053C950;
int RemoveSprBufVar(...), SlgPutSprite(...);

/* Sumire's special, by its step: loaded (0), the screen fades and the squares cover it, Sumire's parts (1), the
   background's flames under the squares (2: the fire ring then), rocks fly in (3), the fire poles (4), Sumire at
   the target (5-6), a frame (7). (The anime's field_8C is SumireSpecialFade's step, field_8D the squares' and the
   poles' signal, field_96 the frames to the next rock, field_9C the poles alive.) */
void SumireSpecialAttack(SlgActor* actor, SlgPoint* target) {
int GetGameTime(...); SlgAttackAnime* SlgNewAttackFx(SlgActor*); void SlgSaveAndShowPlane(int,int); void SumireSpecialMakePictures(SlgActor*);
void SlgPickAttackVoice(SlgActor*); void SlgPlayAttackVoice(); int SumireSpecialFade(SlgActor*); void SlgHideDamageMembers(short);
void SlgNewAnimes(SlgAnime**,SlgAnime*,int); int SlgPlayAnime(int,int,SlgAnime*,int); void PauseAnime(int,int); void SumireStartBlackpolys();
void SlgPlayAnimeOnce(int*); int SlgStartAnimeTask(...); int SlgScrollToCell(...); int SlgScrollStep(...);
int SlgRand27(...); int SlgStartAnimeDataTask(...); void SumireStartFirePoles(); void SlgRestorePlanes();
int RemoveSprBufVar(...); void EndAnimeVar(int*); void SlgShowDamageMembers(short); void SlgMoveAnime(int,int*);
int IsAnimeFinished(int); void func_0046BBA0(); short SlgCountFxParts(SlgPoint*,SlgAttackAnime*); void FreeSpriteVar(int*);
void SlgFreeAnimes(SlgAnime**,int); void SlgFreeAttackFx(SlgAttackAnime*); void SlgSetActorState(SlgActor*,int);
void SumireFireRing(SlgTask*); void SumireRock(SlgTask*);



char buf[256];
int* p;
int now=GetGameTime();
int elapsed=(now>=g_sumireSpecialStart?now-g_sumireSpecialStart:now-g_sumireSpecialStart)*60/1000;
switch(actor->step) {
case 0:
 g_sumireAnime=SlgNewAttackFx(actor);
 if(!g_sumireAnime) break;
 SlgSaveAndShowPlane(4,2);
 SumireSpecialMakePictures(actor);
 SlgPickAttackVoice(actor);
 SlgPlayAttackVoice();
 g_sumireRockCount=0;
 g_sumireFirePoleCount=0;
 ++actor->step;
 return;
case 1:
 {
 SumireSpecialFade(actor);
 SlgHideDamageMembers(g_slgDamageCount);
 SlgNewAnimes(g_sumireAnime->parts,actor->anime,2);
 g_sumireAnime->partCount=2;
 SlgPoint z; z.x=0; z.y=0;
 *(SlgPoint*)&g_sumireAnime->parts[1]->x=z;
 *(SlgPoint*)&g_sumireAnime->parts[0]->x=*(SlgPoint*)&g_sumireAnime->parts[1]->x;
 g_sumireAnime->parts[1]->flags=1;
 g_sumireAnime->parts[0]->flags=1;
 g_sumireAnime->parts[0]->handle=SlgPlayAnime(g_sumireAnime->images,0,g_sumireAnime->parts[0],4);
 PauseAnime(g_sumireAnime->parts[0]->handle,1);
 SumireStartBlackpolys();
 g_sumireAnime->field_96=1;
 g_sumireSpecialStart=now;
 ++actor->step;
 return;
 }
case 2:
 if(SumireSpecialFade(actor)) {
  PauseAnime(g_sumireAnime->parts[0]->handle,0);
  g_sumireAnime->parts[1]->handle=SlgPlayAnime(g_sumireAnime->images2,0,g_sumireAnime->parts[1],4);
  SlgPlayAnimeOnce(&g_sumireAnime->parts[1]->handle);
  SlgStartAnimeTask(SumireFireRing,"Sumire::actFireRing");
  ++actor->step;
  return;
 }
 SlgScrollToCell(&actor->x);
 SlgScrollStep(&g_slgState);
 return;
case 3:
 if(g_sumireAnime->field_96<=elapsed) {
  wsprintfA(buf,"Sumire::Rock%d",g_sumireRockCount);
  ++g_sumireRockCount;
  g_sumireAnime->field_96=(SlgRand27()&7)+8;
  g_sumireSpecialStart=now;
  SlgStartAnimeDataTask(SumireRock,0x28,buf);
 }
 if(SumireSpecialFade(actor)) {
  g_sumireAnime->field_8D=2;
  g_sumireAnime->field_9C=0;
  SumireStartFirePoles();
  ++actor->step;
  return;
 }
 break;
case 4:
 if(SumireSpecialFade(actor)) {
  SlgRestorePlanes();
  g_sumireAnime->field_8D=1;
  for(p=g_sumireBackShown;(int)p<(int)&D_00AFDF6C;++p) RemoveSprBufVar(p);
  EndAnimeVar(&g_sumireAnime->parts[0]->handle);
  g_sumireAnime->parts[0]->handle=SlgPlayAnime(g_sumireAnime->images,1,g_sumireAnime->parts[0],4);
  g_sumireAnime->parts[1]->handle=SlgPlayAnime(g_sumireAnime->images2,4,g_sumireAnime->parts[1],4);
  SlgShowDamageMembers(g_slgDamageCount);
  g_sumireSpecialStart=now;
  g_sumireAnime->wait=0x1e;
  ++actor->step;
  return;
 }
 break;
case 5:
 *(SlgPoint*)&g_sumireAnime->parts[0]->x=*target;
 SlgMoveAnime(g_sumireAnime->parts[0]->handle,(int*)target);
 if(g_sumireAnime->wait<=elapsed) { ++actor->step; return; }
 break;
case 6:
 *(SlgPoint*)&g_sumireAnime->parts[0]->x=*target;
 SlgMoveAnime(g_sumireAnime->parts[0]->handle,(int*)target);
 if(IsAnimeFinished(g_sumireAnime->parts[0]->handle) && g_sumireAnime->field_9C==0) {
  func_0046BBA0();
  g_sumireSpecialStart=now;
  g_sumireAnime->wait=1;
  ++actor->step;
  return;
 }
 break;
case 7:
 SlgCountFxParts(target,g_sumireAnime);
 if(g_sumireAnime->wait<=elapsed) {
  FreeSpriteVar(&g_sumireBlackpoly);
  FreeSpriteVar(&g_sumireBlackpolySmall);
  for(p=g_sumireBackPictures;(int)p<(int)&g_sumireBlackpoly;++p) FreeSpriteVar(p);
  SlgFreeAnimes(g_sumireAnime->parts,g_sumireAnime->partCount);
  SlgFreeAttackFx(g_sumireAnime);
  ++actor->step;
  SlgSetActorState(actor,7);
  return;
 }
 break;
}
}

/* Makes the special's pictures by surface 12: the black square (80 pixels) and a smaller one (76), and the
   background's three flames (the attack's images 0-2, 320 by 240). */
void SumireSpecialMakePictures(SlgActor* actor) {
int ClearSurface(int,int),SlgLoadAttackBgRect(SlgActor*,int,int,RECT*),GetSurface(int),NewSpriteFromSurface(int,int,int,RECT*,int);
RECT a;
ClearSurface(12,0);
SetRect(&a,0,0,80,80);
g_sumireBlackpoly=NewSpriteFromSurface(0,0,GetSurface(12),&a,0);
SetRect(&a,2,2,78,78);
g_sumireBlackpolySmall=NewSpriteFromSurface(0,0,GetSurface(12),&a,0);
SetRect(&a,0,0,320,240);
int i=0; int *q=g_sumireBackPictures;
do { *q=0;
if(SlgLoadAttackBgRect(actor,i,12,&a)) *q=NewSpriteFromSurface(0,0,GetSurface(12),&a,0);
++q; ++i; }while((int)q<(int)&g_sumireBlackpoly);
memset(g_sumireBackShown,0,16);
}

/* The screen's part of the special, by its step (the anime's field_8C): the fade (0-1: 30 frames), 156 frames (2),
   90 frames of the background's flames, a picture every 2 frames (3). 1 when a step ends. */
int SumireSpecialFade(SlgActor*) {
int GetGameTime(...);void SlgFadeFromBlack(int);int SlgIsFadeDone();void func_0046BBA0();
void SumireSpecialDrawBack();

extern unsigned short g_slgFlags;
int now=GetGameTime();
int elapsed=now>=g_sumireFadeStart ? now-g_sumireFadeStart : now-g_sumireFadeStart;
int ticks=elapsed*60/1000;
switch(g_sumireAnime->field_8C){
case 0:
g_slgFlags &= 0xfff9; g_sumireFadeStart=now;
SlgFadeFromBlack(30);
g_sumireAnime->wait=30;
g_sumireAnime->pattern=15;
++g_sumireAnime->field_8C;
return 0;
case 1:
g_sumireAnime->field_9C+=8;
if(!SlgIsFadeDone()) goto done;
g_sumireFadeStart=now; g_sumireAnime->wait=156;
break;
case 2:
if(g_sumireAnime->wait<=ticks){
g_sumireAnime->field_96=0;
g_sumireAnime->pattern=0;
g_sumireFadeStart=now; g_sumireAnime->wait=90;
break;
}
g_sumireAnime->field_9C+=8; return 0;
case 3:
if(g_sumireAnime->wait<=ticks){
*(unsigned char*)&g_slgFlags |=6; func_0046BBA0(); break;
}
if(ticks/2>=g_sumireAnime->field_96){
g_sumireAnime->field_96=(short)(ticks/2); SumireSpecialDrawBack();
}
goto done;
default:return 1;
}
++g_sumireAnime->field_8C;
return 1;
done:return 0;
}

/* Draws the background's flame picture of the moment (field_96 % 3) over the screen's four quarters, behind
   Sumire. */
void SumireSpecialDrawBack() {
int index=g_sumireAnime->field_96%3;
int *p=g_sumireBackShown;
int y=g_sumireAnime->parts[0]->depth+10;
do {RemoveSprBufVar(p);++p;} while((int)p<(int)&D_00AFDF6C);
g_sumireBackShown[0]=SlgPutSprite(&D_0053C950,g_sumireBackPictures[index],0,0,4,0,y,0);
g_sumireBackShown[1]=SlgPutSprite(&D_0053C950,g_sumireBackPictures[index],320,0,4,0,y,16);
g_sumireBackShown[2]=SlgPutSprite(&D_0053C950,g_sumireBackPictures[index],0,240,4,0,y,32);
g_sumireBackShown[3]=SlgPutSprite(&D_0053C950,g_sumireBackPictures[index],320,240,4,0,y,48);
}

/* Starts the 48 black squares' tasks: 8 by 6 over the screen, each its motion (g_sumireBlackpolyMotions). */
void SumireStartBlackpolys(){SlgTask* SlgStartDataTask(void (*)(SlgTask*),int,const char*);void SumireBlackpoly(SlgTask*);char buf[256];int y=0;int row=0;char *table=g_sumireBlackpolyMotions;do{int x=0;int col=0;do{wsprintfA(buf,"Sumire::Blackpoly%d%d",row,col);SlgTask* task=SlgStartDataTask(SumireBlackpoly,64,buf);if(task){((SumireBlackpolyData*)task->data[0])->pos.x=x;((SumireBlackpolyData*)task->data[0])->pos.y=y;SumireBlackpolyData *d=(SumireBlackpolyData*)task->data[0];d->start.x=d->pos.x;d->start.y=d->pos.y;((SumireBlackpolyData*)task->data[0])->motion=(char)table[col];((SumireBlackpolyData*)task->data[0])->order=(short)(row+col);}x+=0x500000;++col;}while(col<8);y+=0x500000;table+=8;++row;}while((int)table<(int)g_sumireNormalParts);}

/* A black square, by its step: drawn over Sumire (0), until the signal (1: field_8D 2) to go its way (motion 0
   stays: 5), flying off (2) or spinning larger (3) then flying off (4); gone off the screen, or at the signal's
   end (field_8D 1). */
void SumireBlackpoly(SlgTask* task) {
int GetGameTime(...); void SlgEndTask(SlgTask*); int SlgIsOnScreen(int,int); void SetSprBufRotation(int,int); void SumireBlackpolyShrink(SumireBlackpolyData*);
SumireBlackpolyData *o=(SumireBlackpolyData*)task->data[0];
int now=GetGameTime();
int elapsed=now>=o->time?now-o->time:now-o->time;
int t=elapsed*60/1000;
int i;
if(g_sumireAnime->field_8D==1){RemoveSprBufVar(&o->shown);SlgEndTask(task);return;}
switch(task->state){
case 0:
o->z=g_sumireAnime->parts[0]->depth+2;
o->picture=g_sumireBlackpoly;
o->shown=SlgPutSprite(&D_0053C950,g_sumireBlackpoly,o->pos.x>>16,o->pos.y>>16,4,0,o->z,0);
++task->state;
return;
case 1:
if(g_sumireAnime->field_8D==2){
switch(o->motion){
case 0:task->state=5;break;
case 1:o->vel.x=0xfffa0000;o->vel.y=0xfff00000;o->accel.y=0xf333;o->accel.x=0;SumireBlackpolyShrink(o);task->state=2;break;
case 2:o->vel.x=0x60000;o->vel.y=0xfff00000;o->accel.y=0xf333;o->accel.x=0;SumireBlackpolyShrink(o);task->state=2;break;
case 3:o->vel.x=0x30000;o->accel.y=0xf333;o->accel.x=0;o->vel.y=0;SumireBlackpolyShrink(o);task->state=2;break;
case 4:o->vel.x=0xfffd0000;o->accel.y=0xf333;o->accel.x=0;o->vel.y=0;SumireBlackpolyShrink(o);task->state=2;break;
case 5:o->angle=0;SumireBlackpolyShrink(o);o->accel.y=0xf333;o->accel.x=0;o->vel.y=0;o->vel.x=0;task->state=3;break;
}
o->startVel.x=o->vel.x;o->time=now;o->startVel.y=o->vel.y;
}
RemoveSprBufVar(&o->shown);
o->shown=SlgPutSprite(&D_0053C950,o->picture,o->pos.x>>16,o->pos.y>>16,4,0,o->z,0);
return;
case 2:
o->pos=o->start;o->vel=o->startVel;
for(i=0;i<t;i++){o->vel.x+=o->accel.x;o->pos.x+=o->vel.x;o->vel.y+=o->accel.y;o->pos.y+=o->vel.y;}
RemoveSprBufVar(&o->shown);
if(t&1)o->shown=SlgPutSprite(&D_0053C950,o->picture,o->pos.x>>16,o->pos.y>>16,4,0,o->z,0);
if(!SlgIsOnScreen(o->pos.x>>16,o->pos.x>>16)){RemoveSprBufVar(&o->shown);SlgEndTask(task);}   /* (x twice: the game's) */
return;
case 3:
o->angle=t*8;
RemoveSprBufVar(&o->shown);
o->shown=SlgPutSprite(&D_0053C950,o->picture,o->pos.x>>16,o->pos.y>>16,4,0,o->z,0);
SetSprBufRotation(o->shown,o->angle*0x324/256);
if(o->angle>0x40)task->state=4;
return;
case 4:
o->pos=o->start;o->vel=o->startVel;
for(;t>0;--t){o->vel.x+=o->accel.x;o->pos.x+=o->vel.x;o->vel.y+=o->accel.y;o->pos.y+=o->vel.y;}
RemoveSprBufVar(&o->shown);
o->shown=SlgPutSprite(&D_0053C950,o->picture,o->pos.x>>16,o->pos.y>>16,4,0,o->z,0);
SetSprBufRotation(o->shown,o->angle*0x324/256);
if(!SlgIsOnScreen(o->pos.x>>16,o->pos.x>>16)){RemoveSprBufVar(&o->shown);SlgEndTask(task);}
}
}

/* A square's picture becomes the smaller one. */
void SumireBlackpolyShrink(SumireBlackpolyData* o)
{
  o->picture = g_sumireBlackpolySmall;
}

/* The fire ring ("Sumire::actFireRing"; its data is its sprite), by its step: 117 frames hidden over Sumire (0),
   from her effect's frame 28 (1), 12 frames (2), then growing to 3 times its size and gone (3). */
void SumireFireRing(SlgTask* task) {

int GetGameTime(...); unsigned GetAnimeHandleFrame(int); int SlgPlayAnime(int,int,SlgAnime*,int); void EndAnimeVar(int*); void SlgScaleAnime(int,int*); void SlgEndAnimeTask(SlgTask*);
int now=GetGameTime(); SlgAnime* obj=(SlgAnime*)task->data[0]; int elapsed=now>=g_sumireFireRingStart?now-g_sumireFireRingStart:now-g_sumireFireRingStart; int t=elapsed*60/1000;int scale[2];
switch(task->state) {
case 0:{
task->field_10=117; SlgAttackAnime* root=g_sumireAnime;g_sumireFireRingStart=now;obj->depth=root->parts[1]->depth-1;obj->x=0x100000;obj->y=0xff900000;obj->flags=0;++task->state;return;}
case 1:if(GetAnimeHandleFrame(g_sumireAnime->parts[1]->handle)>=28) {
obj->handle=SlgPlayAnime(g_sumireAnime->images2,1,obj,4);task->field_10=12;g_sumireFireRingStart=now;++task->state;return;}break;
case 2:if(task->field_10<=t) {EndAnimeVar(&obj->handle);obj->handle=SlgPlayAnime(g_sumireAnime->images2,7,obj,4);task->field_10=65536;g_sumireFireRingStart=now;++task->state;return;}break;
case 3:task->field_10=t*0x1111+65536;scale[1]=task->field_10;scale[0]=task->field_10;SlgScaleAnime(obj->handle,scale);if(task->field_10>0x30000) {EndAnimeVar(&obj->handle);SlgEndAnimeTask(task);}
}}


void SumireFirePole(SlgTask*);


int GetGameTime(...), SlgPlayAnime(...), IsAnimeFinished(...), EndAnimeVar(...), SlgEndAnimeDataTask(...), SlgMoveAnime(...), SlgScaleAnime(...), SlgFxMul(...), SetAnimeFrame(...), SetAnimeLoop(...), SlgStartAnimeDataTask(...);
/* A rock, by its step: from 340 pixels out a random way (0), flying in, shrinking and turning, until it crosses the
   middle (1). (The anime's field_9E counts the rocks: they turn each way in turn.) */
void SumireRock(SlgTask* task) {

int GetGameTime(...); int SlgRand27(...); void SlgVectorFromAngle(SlgPoint*,int,int); int SlgPlayAnime(int,int,SlgAnime*,int); int StartMotion(SlgPoint*,SlgPoint*,int,int); void SlgMoveAnime(int,int*); void SlgScaleAnime(int,int*); void SlgRotateAnime(int,int); void EndHandleVar(int*); void EndAnimeVar(int*); void SlgEndAnimeDataTask(SlgTask*);
SumireRockData* q=(SumireRockData*)task->data[0]; SlgAnime* obj=q->sprite; int now=GetGameTime(); int t=(now-q->time)*60/1000; int scale[2];
switch(task->state) {
case 1:
{
int a=*(volatile int*)&q->start.x;int d=obj->x;
if(((d^a)>=0) && ((obj->y^q->start.y)>=0)) {
int s=q->shrink*t+65536; q->angle=q->spin*(short)t; q->scale=s; scale[1]=s;scale[0]=s;
SlgMoveAnime(obj->handle,&obj->x);SlgScaleAnime(obj->handle,scale);SlgRotateAnime(obj->handle,(int)q->angle);return;
}
}
EndHandleVar(&q->mover);EndAnimeVar(&obj->handle);SlgEndAnimeDataTask(task);return;
case 0:
++g_sumireAnime->field_9E;
obj->depth=g_sumireAnime->parts[0]->depth+1; obj->flags=0;
int angle=SlgRand27()>>1;
SlgVectorFromAngle(&q->start,0x1540000,angle);
SlgPoint* pos=(SlgPoint*)&obj->x;SlgPoint* src=&q->start; pos->x=src->x;pos->y=src->y;
SlgVectorFromAngle(&q->vel,0x80000,angle+256);
q->shrink=-1404;q->scale=65536;q->angle=0;
if(*(unsigned char*)&g_sumireAnime->field_9E&1) {obj->handle=SlgPlayAnime(g_sumireAnime->images2,5,obj,4);q->spin=8;}
else {obj->handle=SlgPlayAnime(g_sumireAnime->images2,6,obj,4);q->spin=-8;}
q->time=now;q->mover=StartMotion(pos,&q->vel,0,0);++task->state;
}}

/* Starts the four chains' first poles, one along each diagonal. */
void SumireStartFirePoles() {


SlgTask* SlgStartAnimeDataTask(void (*)(SlgTask*),int,const char*);
char buf[256]; SlgTask* task; SumireFirePoleData* p;
wsprintfA(buf,"Sumire::actFirePole%d",g_sumireFirePoleCount); ++g_sumireFirePoleCount;
task=SlgStartAnimeDataTask(SumireFirePole,32,buf);
if(task){p=(SumireFirePoleData*)task->data[0];p->flags=0;p->offset.x=2359296;p->offset.y=1179648;}
wsprintfA(buf,"Sumire::actFirePole%d",g_sumireFirePoleCount); ++g_sumireFirePoleCount;
task=SlgStartAnimeDataTask(SumireFirePole,32,buf);
if(task){p=(SumireFirePoleData*)task->data[0];p->flags=16;p->offset.x=-2359296;p->offset.y=1179648;}
wsprintfA(buf,"Sumire::actFirePole%d",g_sumireFirePoleCount); ++g_sumireFirePoleCount;
task=SlgStartAnimeDataTask(SumireFirePole,32,buf);
if(task){p=(SumireFirePoleData*)task->data[0];p->flags=32;p->offset.x=-2359296;p->offset.y=-1179648;}
wsprintfA(buf,"Sumire::actFirePole%d",g_sumireFirePoleCount); ++g_sumireFirePoleCount;
task=SlgStartAnimeDataTask(SumireFirePole,32,buf);
if(task){p=(SumireFirePoleData*)task->data[0];p->flags=48;p->offset.x=2359296;p->offset.y=-1179648;}
}

/* A fire pole, by its step: placed along its chain, starting the next pole unless its chain is long enough (0),
   its wait (1), shown until the signal (2: field_8D 1), then flying apart (with Sumire's part) until its animation
   ends. */
void SumireFirePole(SlgTask* task) {
SumireFirePoleData* q=(SumireFirePoleData*)task->data[0]; SlgAnime* obj=q->sprite; int now=GetGameTime(); int t=(now-q->time)*60/1000; char buf[256];
switch(task->state) {
default:
obj->x=g_sumireAnime->parts[0]->x+q->offset.x;
obj->y=g_sumireAnime->parts[0]->y+q->offset.y;
if(IsAnimeFinished(obj->handle)) {--g_sumireAnime->field_9C;EndAnimeVar(&obj->handle);SlgEndAnimeDataTask(task);return;}
SlgMoveAnime(obj->handle,&obj->x);SlgScaleAnime(obj->handle,&q->scale);return;
case 1:
if(q->wait>t)return;
if((((char)q->flags-1)&1)==0) obj->handle=SlgPlayAnime(g_sumireAnime->images2,2,obj,4);
else obj->handle=SlgPlayAnime(g_sumireAnime->images2,3,obj,4);
q->scale.y=65536;q->scale.x=65536;++task->state;
case 2: {
if(g_sumireAnime->field_8D!=1)return;
q->scale.y=0x9999;q->scale.x=0x9999; int n=(*(unsigned char*)&q->flags&15)+2;
q->offset.x=SlgFxMul(q->offset.x,0x9999)*n;q->offset.y=SlgFxMul(q->offset.y,0x9999)*n;
SetAnimeFrame(obj->handle,0);SetAnimeLoop(obj->handle,0);
obj->flags=0;obj->timer=0;++task->state;return;
}
case 0: {
/* Steering, no code: the three `if (kind == ...) goto J/break; goto J/break;` tests below have both arms reach the
   same place, so VC6 drops them only after register allocation; their uses of kind give it ebx in this case (and the
   parameter task a reload from its stack slot), as in the game. Measured: kind needs ~5 more top-level uses; r24-3. */
short flags=q->flags; int n=flags; int kind=n; n &= 15; kind >>= 4; kind &= 3;
if(n<g_sumireFirePoleLengths[kind]) {
wsprintfA(buf,"Sumire::actFirePole%d",g_sumireFirePoleCount);++g_sumireFirePoleCount;
SlgTask* child=(SlgTask*)SlgStartAnimeDataTask(SumireFirePole,32,buf);
if(child) {q->next=(SumireFirePoleData*)child->data[0];SumireFirePoleData* r=(SumireFirePoleData*)child->data[0];r->offset.x=q->offset.x;r->offset.y=q->offset.y;((SumireFirePoleData*)child->data[0])->flags=q->flags+1;if(kind==0||kind==1||kind==2) goto J; goto J;}
else {q->flags|=0x8000;if(kind==0||kind==1||kind==2) goto J; goto J;}
} else q->flags=flags|0x8000;
J:++n;
switch(kind) {case 0:case 1:obj->depth=g_sumireAnime->parts[0]->depth-(short)n;if(kind==0||kind==1) break; break;case 2:case 3:obj->depth=g_sumireAnime->parts[0]->depth+(short)n;break;}
q->wait=n;q->time=now;++g_sumireAnime->field_9C;
obj->x=0x400000+q->offset.x*n;obj->y=0x580000+q->offset.y*n;obj->flags=0;++task->state;
return;}
}
}
