/* 32 functions from 0x0048DB20 to 0x00491C00: one of the game's original objects (Hyojin's attacks, entry points
   HyojinAttack and HyojinAttack2 (attacks 30 and 29 of g_attacks); its .data from 0x546DD0: motion, sprite and point
   tables, then its string). As Karin's, the steps are kept in the actor's sprite's state.
   HyojinAttack: the normal (HyojinNormal) throws a bolt that arcs to the target; the special (HyojinSpecial) spins
   a picture in over a fade, then ten flickering parts, a part that rises off the screen and a strike on the target
   with thirteen bursts around it, hitting what stands there. HyojinAttack2: the normal (HyojinNormal2) hits five
   places around the target one after the other; the special (HyojinSpecial2) spins a picture in, then a line
   scroll ("Hyojin::LineScroll"), sparkles and rising parts, and 32 streaks falling on the target. */
#include "common.h"
#include <windows.h>
#include <string.h>
#include "slg.h"
extern unsigned char D_0053C950;
extern signed char g_slgDamageCount;          /* the number of targets */
extern int D_00AFE200;

/* The object's data, in the order the game has it. */
int D_00546DD0 = -88;                   /* D_00546DD0..D_00546DEC: HyojinSpin's quad's four corners */
int D_00546DD4 = -136;
int D_00546DD8 = 86;
int D_00546DDC = -136;
int D_00546DE0 = 86;
int D_00546DE4 = 134;
int D_00546DE8 = -88;
int D_00546DEC = 134;
short D_00546DF0[2][5] = {{1, 15, 2, 4, 5}, {17, 18, 19, 20, 21}};  /* HyojinParts' animations: first, again */
short D_00546E04[10] = {-2, -2, 1, 1, 1, 1, 1, 1, 1, 1};            /* their z from Hyojin's */
/* the strike's bursts' z from the target's ([0..12]); from D_00546E18[16] on (D_00546E38) the bursts' places from
   the target, (x, y) 16.16 thirteen times */
short D_00546E18[18] = {-1, -1, 2, 2, 0, -3, 0, 3, 0, -3, -3, 3, 3, 0, 0, 0, 0, 48};
int D_00546E3C[25] = {0x180000, -0x300000, 0x180000, -0x300000, -0x180000, 0x300000, -0x180000, 0x600000, 0, 0, 0x300000, -0x600000, 0, 0, -0x300000, 0, 0, 0x600000, 0x300000, -0x600000, 0x300000, -0x600000, -0x300000, 0x600000, -0x300000};
unsigned short D_00546EA0[4] = {2, 1, 1, 2};    /* the special's body's last animation, by facing */
/* the normal's by facing: the body's animation; the two pairs of parts' animations and z ([part * 4 + facing]);
   the bolt's animation and z; the frames before the bolt */
unsigned short D_00546EA8[4] = {1, 0, 0, 1};
unsigned short D_00546EB0[8] = {2, 0, 0, 2, 3, 1, 1, 3};
unsigned short D_00546EC0[8] = {0xffff, 0xffff, 0xffff, 0xffff, 1, 1, 1, 1};
unsigned short D_00546ED0[8] = {6, 4, 4, 6, 7, 5, 5, 7};
unsigned short D_00546EE0[8] = {0xffff, 0xffff, 0xffff, 0xffff, 1, 1, 1, 1};
unsigned short D_00546EF0[4] = {8, 11, 11, 8};
unsigned short D_00546EF8[4] = {1, 0xffff, 0xffff, 1};
int D_00546F00[4] = {63, 63, 63, 63};
int D_00546F10 = -88;                   /* D_00546F10..D_00546F2C: HyojinSpin2's quad's corners */
int D_00546F14 = -136;
int D_00546F18 = 86;
int D_00546F1C = -136;
int D_00546F20 = 86;
int D_00546F24 = 134;
int D_00546F28 = -88;
int D_00546F2C = 134;
short D_00546F30[4] = {0, 16, 0, 0};    /* the sparkles' flips */
struct IPt_00546F38 { int x, y; };
/* the falling streaks by facing: where they start from their target, their speed (a frame); the width of their
   quads by frame, falling (D_00546F78) and ending (D_00547020) */
IPt_00546F38 D_00546F38[4] = {{-0xf00000, -0x1e00000}, {0xf00000, -0x1e00000}, {0xf00000, -0x1e00000}, {-0xf00000, -0x1e00000}};
IPt_00546F38 D_00546F58[4] = {{0x70000, 0xe0000}, {-0x70000, 0xe0000}, {-0x70000, 0xe0000}, {0x70000, 0xe0000}};
short D_00546F78[68] = {0, 0, 0, 0, 2, 2, 2, 2, 2, 2, 2, 2, 4, 4, 4, 4, 4, 4, 4, 4, 6, 6, 6, 6, 6, 6, 6, 6, 8, 8, 8, 8, 8, 8, 8, 8, 6, 6, 6, 6, 6, 6, 6, 6, 4, 4, 4, 4, 4, 4, 4, 4, 2, 2, 2, 2, 2, 2, 2, 2, 0, 0, 0, 0, -1, 0, 0, 0};
IPt_00546F38 D_00547000[4] = {{0x70000, 0xe0000}, {-0x70000, 0xe0000}, {-0x70000, 0xe0000}, {0x70000, 0xe0000}};
short D_00547020[66] = {0, 0, 0, 0, 2, 2, 2, 2, 2, 2, 2, 2, 4, 4, 4, 4, 4, 4, 4, 4, 6, 6, 6, 6, 6, 6, 6, 6, 8, 8, 8, 8, 8, 8, 8, 8, 6, 6, 6, 6, 6, 6, 6, 6, 4, 4, 4, 4, 4, 4, 4, 4, 2, 2, 2, 2, 2, 2, 2, 2, 0, 0, 0, 0, -1, 0};
char D_005470A4[8] = {2, 0, 1, 0, 1, 0, 2, 0};  /* the special 2's body's last animation by facing (shorts) */
/* the normal 2's by facing: the body's animation, the parts' animations and z ([part * 4 + facing]); each place's
   three hits' animations and z; the five places from the target (x, y) */
unsigned short D_005470AC[4] = {1, 0, 0, 1};
unsigned short D_005470B4[8] = {1, 0, 0, 1, 3, 2, 2, 3};
unsigned short D_005470C4[8] = {0xffff, 0xffff, 0xffff, 0xffff, 1, 1, 1, 1};
unsigned short D_005470D4[4] = {4, 5, 6, 0};
short D_005470DC[6] = {-1, 1, -2, 0, 0, 0};
int D_005470E8[13] = {0, 0, -0x300000, 0x180000, -0x300000, -0x180000, 0x300000, -0x180000, 0x300000, 0x180000, -0x100000, 0x100010, 0xfff0};

/* A quad drawn by SlgPutPolygon (unclear: the drawing's description, region E's; as Karin's). */
struct HyojinQuad {
    int x, y;                           /* +0x00 */
    short flags;                        /* +0x08 */
    short z;                            /* +0x0A */
    int corners[8];                     /* +0x0C (x, y) four times */
    int field_2C;                       /* +0x2C */
    int field_30;                       /* +0x30 */
};
LAYOUT_CHECK(HyojinQuad, sizeof(HyojinQuad) == 0x34 && OFFSET_IS(HyojinQuad, corners, 0x0C));

/* HyojinAttack's special's state (0x284 bytes, operator new'd and cleared). Scales are 16.16 (x, y). */
struct HyojinSpecialState {
    int images;                         /* +0x000 image set 7 */
    int images2;                        /* +0x004 image set 8 */
    SlgAnime* body;                    /* +0x008 */
    SlgAnime* spin;                    /* +0x00C the spinning picture (animation 12) */
    SlgAnime* fade;                    /* +0x010 animation 11 */
    SlgAnime* part0;                   /* +0x014 animation 0 */
    SlgAnime* parts[10];               /* +0x018 HyojinParts' */
    SlgAnime* part13;                  /* +0x040 animation 13 */
    SlgAnime* riser;                   /* +0x044 HyojinRise's (animation 3) */
    SlgAnime* strike;                  /* +0x048 on the target (animation 6) */
    SlgAnime* bursts[13];              /* +0x04C around it (animation 7) */
    SlgAnime* hits[13];                /* +0x080 on what a burst hits (animation 8; or the burst's end) */
    SlgAnime* hits2[13];               /* +0x0B4 (animation 9) */
    HyojinQuad quad;                    /* +0x0E8 */
    SlgPoint spinScale;                 /* +0x11C */
    SlgPoint spinStartScale;            /* +0x124 */
    unsigned short spinAngle;           /* +0x12C 0-511 */
    short spinStartAngle;               /* +0x12E */
    int spinStart;                      /* +0x130 */
    int field_134;                      /* +0x134 */
    int fadeLevel;                      /* +0x138 0-16 */
    int fadeStart;                      /* +0x13C */
    int countdown;                      /* +0x140 frames to the part 13 (counted down) */
    int partDelays[10];                 /* +0x144 */
    int partStarts[10];                 /* +0x16C */
    SlgPoint risePos;                   /* +0x194 */
    SlgPoint riseScale;                 /* +0x19C */
    SlgPoint riseStartScale;            /* +0x1A4 */
    SlgPoint riseSpeed;                 /* +0x1AC */
    SlgPoint riseStartSpeed;            /* +0x1B4 */
    int wait2;                          /* +0x1BC frames from the part 13 to the riser */
    int riseStart;                      /* +0x1C0 */
    SlgPoint burstScales[13];           /* +0x1C4 */
    short burstAngles[13];              /* +0x22C */
    short field_246;                    /* +0x246 */
    unsigned burstCount;                /* +0x248 started so far */
    int burstWait;                      /* +0x24C frames to the next */
    SlgPoint strikeScale;               /* +0x250 */
    SlgPoint strikeStartScale;          /* +0x258 */
    int strikeStart;                    /* +0x260 */
    int field_264[2];                   /* +0x264 */
    unsigned short field_26C;           /* +0x26C 0 or 255 (set, never read here) */
    short field_26E;                    /* +0x26E */
    int field_270;                      /* +0x270 */
    int wait;                           /* +0x274 frames to wait */
    int picture;                        /* +0x278 sprites made from plane 12 (SlgLoadAttackBgRect's rectangles) */
    int picture2;                       /* +0x27C */
    int shown;                          /* +0x280 the picture drawn (SlgPutSprite's) */
};
LAYOUT_CHECK(HyojinSpecialState, sizeof(HyojinSpecialState) == 0x284 && OFFSET_IS(HyojinSpecialState, quad, 0xE8) &&
             OFFSET_IS(HyojinSpecialState, burstCount, 0x248) && OFFSET_IS(HyojinSpecialState, shown, 0x280));

/* HyojinAttack's normal's state (80 bytes, operator new'd and cleared). */
struct HyojinNormalState {
    int images;                         /* +0x00 image set 5 */
    int images2;                        /* +0x04 image set 6 */
    SlgAnime* body;                    /* +0x08 */
    SlgAnime* parts[2];                /* +0x0C */
    SlgAnime* parts2[2];               /* +0x14 */
    SlgAnime* bolt;                    /* +0x1C */
    SlgAnime* hit;                     /* +0x20 */
    SlgPoint pos;                       /* +0x24 the bolt's, 16.16 */
    SlgPoint startPos;                  /* +0x2C */
    SlgPoint targetPos;                 /* +0x34 */
    SlgPoint speed;                     /* +0x3C a frame: 1/32 of the way */
    short field_44;                     /* +0x44 */
    short field_46;                     /* +0x46 */
    int field_48;                       /* +0x48 */
    int wait;                           /* +0x4C frames before the bolt */
};
LAYOUT_CHECK(HyojinNormalState, sizeof(HyojinNormalState) == 80 && OFFSET_IS(HyojinNormalState, wait, 0x4C));

/* HyojinAttack2's normal's state (0x70 bytes, operator new'd and cleared). */
struct HyojinNormal2State {
    int images;                         /* +0x00 image set 5 */
    int images2;                        /* +0x04 image set 6 */
    SlgAnime* sprites[18];             /* +0x08 the body, its two parts, then three hits at each of five places */
    int hitTarget[5];                   /* +0x50 1: a target stands at the place (three hits, not two) */
    char started;                       /* +0x64 the places started */
    char pad_65[11];                    /* +0x65 */
};
LAYOUT_CHECK(HyojinNormal2State, sizeof(HyojinNormal2State) == 0x70 && OFFSET_IS(HyojinNormal2State, started, 0x64));

/* HyojinAttack2's special's state (0x117C bytes, operator new'd and cleared). */
struct HyojinSpecial2State {
    int images;                         /* +0x0000 image set 7 */
    int images2;                        /* +0x0004 image set 8 */
    SlgAnime* body;                    /* +0x0008 */
    SlgAnime* spin;                    /* +0x000C the spinning picture (animation 11) */
    SlgAnime* fade;                    /* +0x0010 animation 10 */
    SlgAnime* part0;                   /* +0x0014 animations 0, 2, 3 */
    SlgAnime* sparkles[32];            /* +0x0018 */
    SlgAnime* risers[32];              /* +0x0098 */
    SlgAnime* field_118[32];           /* +0x0118 */
    SlgAnime* falls[32];               /* +0x0198 the falling streaks */
    SlgAnime* hits[13];                /* +0x0218 one per target */
    HyojinQuad quad;                    /* +0x024C */
    SlgPoint spinScale;                 /* +0x0280 */
    SlgPoint spinStartScale;            /* +0x0288 */
    unsigned short spinAngle;           /* +0x0290 */
    short spinStartAngle;               /* +0x0292 */
    int spinStart;                      /* +0x0294 */
    int field_298;                      /* +0x0298 */
    int fadeLevel;                      /* +0x029C */
    int fadeStart;                      /* +0x02A0 */
    int field_2A4[3];                   /* +0x02A4 */
    int scrollLevel;                    /* +0x02B0 */
    int scrollStart;                    /* +0x02B4 */
    unsigned sparkleCount;              /* +0x02B8 */
    int sparkleWait;                    /* +0x02BC */
    int sparkleStart;                   /* +0x02C0 */
    SlgPoint riserScales[32];           /* +0x02C4 */
    SlgPoint riserStartScales[32];      /* +0x03C4 */
    SlgPoint riserPos[32];              /* +0x04C4 */
    int riserSpeeds[32];                /* +0x05C4 upwards */
    int riserStartSpeeds[32];           /* +0x0644 */
    unsigned riserCount;                /* +0x06C4 */
    int riserWait;                      /* +0x06C8 */
    int riserStart;                     /* +0x06CC */
    int riserStarts[32];                /* +0x06D0 */
    SlgPoint fallStartPos[32];          /* +0x0750 */
    HyojinQuad fallQuads[32];           /* +0x0850 their trails */
    SlgPoint fallFrom[32];              /* +0x0ED0 */
    SlgPoint fallTargets[32];           /* +0x0FD0 */
    int fallStarts[32];                 /* +0x10D0 */
    unsigned fallCount;                 /* +0x1150 */
    int fallWait;                       /* +0x1154 */
    int fallStart;                      /* +0x1158 */
    int field_115C[2];                  /* +0x115C */
    unsigned short field_1164;          /* +0x1164 0 or 255 (set, never read here) */
    short field_1166;                   /* +0x1166 */
    int field_1168;                     /* +0x1168 */
    int wait;                           /* +0x116C */
    int picture;                        /* +0x1170 */
    int shown;                          /* +0x1174 */
    int lineScroll;                     /* +0x1178 "Hyojin::LineScroll" */
};
LAYOUT_CHECK(HyojinSpecial2State, sizeof(HyojinSpecial2State) == 0x117C && OFFSET_IS(HyojinSpecial2State, quad, 0x24C) &&
             OFFSET_IS(HyojinSpecial2State, fallQuads, 0x850) && OFFSET_IS(HyojinSpecial2State, fallCount, 0x1150) &&
             OFFSET_IS(HyojinSpecial2State, lineScroll, 0x1178));

int g_hyojinStart = 0;
HyojinNormalState *g_hyojinNormal = 0;
int g_hyojinNormalStart = 0;
int D_00AFA800[18] = {0}; /* (nothing refers to it by its address) */
HyojinSpecialState *g_hyojinSpecial = 0;
int g_hyojinStart2 = 0;
HyojinNormal2State *g_hyojinNormal2 = 0;
HyojinSpecial2State *g_hyojinSpecial2 = 0;
int D_00AFA858[2] = {0}; /* (nothing refers to it by its address) */

void HyojinSpecial(SlgActor*,SlgPoint*);
void HyojinNormal(SlgActor*,SlgPoint*);

/* The first attack: the special (kind 1) or the normal. */
void HyojinAttack(SlgActor* actor,SlgPoint* target) { if(actor->unit.attackKind==ATTACK_SPECIAL) { HyojinSpecial(actor,target); return; } HyojinNormal(actor,target); }

/* The first attack's special (steps 0-15): the images and pictures; over a fade the spinning picture; the first
   picture with the fading part; the second faded in (SetSpriteAlpha) with the body, its part and the ten flickering
   parts; after 120 frames part 13, after 270 more the riser; then the strike on the target. */
void HyojinSpecial(SlgActor* actor,SlgPoint* target){
int GetGameTime(...),SlgLoadUnitImages(...),SlgLoadAttackBgRect(...),GetSurface(...),NewSpriteFromSurface(...),SlgSaveAndShowPlane(...),SlgPickAttackVoice(...),SlgPlayAttackVoice(...),SlgReleaseImages(...),SlgSkipAttack(...),SlgFadeFromBlack(...),SlgIsFadeDone(...),HyojinSpinStart(...),HyojinSpin(...),SlgFadeToWhite(...),SlgFreeAnimes(...),SlgPutSprite(...),HyojinFadeStart(...),SlgFadeFromWhite(...),HyojinFade(...),RemoveSprBufVar(...),FreeSpriteVar(...),SetSpriteAlpha(...),SetRedraw(...),PauseAnime(...),SlgPlayAnimeOnce(...),HyojinPartsStart(...),HyojinParts(...),HyojinRiseStart(...),HyojinRise(...),func_0046BBA0(...),HyojinStrikeStart(...),HyojinStrike(...),SlgSetEventFlag(...),SlgSetActorState(...),SlgNewAnimes(...),SlgPlayAnime(...);
int SlgPlayAnimeFlip(int,int,SlgAnime*,int,short);
int SlgHideDamageMembers(short);
int SlgShowDamageMembers(short);
extern unsigned short g_slgFlags;

int xy[4];
int now=GetGameTime();
int dt=(now>=g_hyojinStart?now-g_hyojinStart:now-g_hyojinStart)*0x3c/1000;
SlgAnime* sprite=actor->anime;
switch(sprite->userState){
case 0: {
g_hyojinSpecial=(HyojinSpecialState*)::operator new(0x284);
memset(g_hyojinSpecial,0,0x284);
g_hyojinSpecial->images=SlgLoadUnitImages(actor->unitType,7);
g_hyojinSpecial->images2=SlgLoadUnitImages(actor->unitType,8);
if(g_hyojinSpecial->images&&g_hyojinSpecial->images2){
g_hyojinSpecial->picture=0;
if(SlgLoadAttackBgRect(actor,0,0xc,xy)){
int w=xy[2]-xy[0];
int h=xy[3]-xy[1];
g_hyojinSpecial->picture=NewSpriteFromSurface(-(w/2),-(h/2),GetSurface(0xc),xy,0);
}
g_hyojinSpecial->picture2=0;
if(SlgLoadAttackBgRect(actor,1,0xc,xy)){
g_hyojinSpecial->picture2=NewSpriteFromSurface(0,0,GetSurface(0xc),xy,0);
}
SlgSaveAndShowPlane(4,2);
SlgPickAttackVoice(actor);
SlgPlayAttackVoice();
actor->anime->userState++;
return;
}
SlgReleaseImages(&g_hyojinSpecial->images);
SlgReleaseImages(&g_hyojinSpecial->images2);
::operator delete((void*)g_hyojinSpecial);
SlgSkipAttack(actor);
return; }
case 1:
SlgHideDamageMembers((short)g_slgDamageCount);
D_00AFE200=0;
SlgFadeFromBlack(0x20);
actor->anime->userState++;
return;
case 2:
if(SlgIsFadeDone()){
HyojinSpinStart(actor,target,g_hyojinSpecial);
actor->anime->userState++;
return;}
break;
case 3:
if(HyojinSpin(actor,target,g_hyojinSpecial)==1){
SlgFadeToWhite(0x20);
g_hyojinSpecial->field_26C=0;
actor->anime->userState++;
return;}
break;
case 4:
HyojinSpin(actor,target,g_hyojinSpecial);
if(SlgIsFadeDone()){
SlgFreeAnimes(&g_hyojinSpecial->spin,1);
g_hyojinSpecial->shown=SlgPutSprite(((char*)&D_0053C950),g_hyojinSpecial->picture,0x140,0xf0,4,0,0x1ff,0);
HyojinFadeStart(actor,target,g_hyojinSpecial);
SlgFadeFromWhite(0x20);
actor->anime->userState++;
return;}
break;
case 5:
if(SlgIsFadeDone()){
g_hyojinSpecial->fadeStart=now;
actor->anime->userState++;
return;}
break;
case 6:
if(HyojinFade(actor,target,g_hyojinSpecial)==1){
SlgFreeAnimes(&g_hyojinSpecial->fade,1);
SlgNewAnimes(&g_hyojinSpecial->body,actor->anime,1);
g_hyojinSpecial->body->flags=2;
g_hyojinSpecial->body->x=0;
g_hyojinSpecial->body->y=0;
SlgPlayAnime(g_hyojinSpecial->images,0,g_hyojinSpecial->body,4);
g_hyojinSpecial->wait=2;
g_hyojinStart=now;
actor->anime->userState++;
return;
}
break;
case 7:
if(g_hyojinSpecial->wait<=dt){
sprite->userState++;
return;}
break;
case 8:
RemoveSprBufVar(&g_hyojinSpecial->shown);
FreeSpriteVar(&g_hyojinSpecial->picture);
g_hyojinSpecial->shown=SlgPutSprite(((char*)&D_0053C950),g_hyojinSpecial->picture2,0,0,4,0,0x1ff,0);
SetSpriteAlpha(g_hyojinSpecial->picture2,0);
g_hyojinStart=now;
actor->anime->userState++;
break;
case 9:
if(dt>=0x20){
SetSpriteAlpha(g_hyojinSpecial->picture2,0x100);
g_hyojinSpecial->body->flags=1;
PauseAnime(g_hyojinSpecial->body->handle,0);
SlgNewAnimes(&g_hyojinSpecial->part0,actor->anime,1);
g_hyojinSpecial->part0->flags=1;
g_hyojinSpecial->part0->depth=actor->anime->depth-1;
g_hyojinSpecial->part0->x=0;
g_hyojinSpecial->part0->y=0;
SlgPlayAnime(g_hyojinSpecial->images2,0,g_hyojinSpecial->part0,4);
SlgPlayAnimeOnce(&g_hyojinSpecial->part0->handle);
HyojinPartsStart(actor,target,g_hyojinSpecial);
g_hyojinSpecial->countdown=0x78;
actor->anime->userState++;
return;}
SetSpriteAlpha(g_hyojinSpecial->picture2,dt*0x100/0x20);
SetRedraw(4,1);
return;
case 10:
HyojinParts(actor,target,g_hyojinSpecial);
g_hyojinSpecial->countdown--;
if(g_hyojinSpecial->countdown==0){
SlgNewAnimes(&g_hyojinSpecial->part13,actor->anime,1);
g_hyojinSpecial->part13->flags=0;
g_hyojinSpecial->part13->depth=actor->anime->depth-1;
g_hyojinSpecial->part13->x=0;
g_hyojinSpecial->part13->y=0;
SlgPlayAnime(g_hyojinSpecial->images2,0xd,g_hyojinSpecial->part13,4);
g_hyojinSpecial->wait2=0x10e;
g_hyojinStart=now;
actor->anime->userState++;
break;
}
break;
case 11:
HyojinParts(actor,target,g_hyojinSpecial);
if(g_hyojinSpecial->wait2<=dt){
HyojinRiseStart(actor,target,g_hyojinSpecial);
actor->anime->userState++;
return;}
break;
case 12:
HyojinParts(actor,target,g_hyojinSpecial);
if(HyojinRise(actor,target,g_hyojinSpecial)==1){
SlgFreeAnimes(&g_hyojinSpecial->riser,1);
SlgFadeToWhite(0x20);
actor->anime->userState++;
return;}
break;
case 13:
HyojinParts(actor,target,g_hyojinSpecial);
if(SlgIsFadeDone()){
SlgFreeAnimes(&g_hyojinSpecial->part0,1);
SlgFreeAnimes(g_hyojinSpecial->parts,10);
SlgFreeAnimes(&g_hyojinSpecial->part13,1);
RemoveSprBufVar(&g_hyojinSpecial->shown);
FreeSpriteVar(&g_hyojinSpecial->picture2);
actor->anime->userState++;
return;}
break;
case 14:
func_0046BBA0();
g_slgFlags|=6;
SlgShowDamageMembers((short)g_slgDamageCount);
g_hyojinSpecial->body->flags=1;
g_hyojinSpecial->body->x=target->x;
g_hyojinSpecial->body->y=target->y;
SlgPlayAnimeFlip(g_hyojinSpecial->images,D_00546EA0[actor->facing],g_hyojinSpecial->body,4,*(unsigned short*)&actor->anime->flip);
SlgFadeFromWhite(0x20);
HyojinStrikeStart(actor,target,g_hyojinSpecial);
actor->anime->userState++;
return;
case 15:
if(HyojinStrike(actor,target,g_hyojinSpecial)==1){
SlgFreeAnimes(&g_hyojinSpecial->body,1);
SlgFreeAnimes(&g_hyojinSpecial->strike,1);
SlgFreeAnimes(g_hyojinSpecial->bursts,0xd);
SlgFreeAnimes(g_hyojinSpecial->hits,0xd);
SlgFreeAnimes(g_hyojinSpecial->hits2,0xd);
SlgReleaseImages(&g_hyojinSpecial->images);
SlgReleaseImages(&g_hyojinSpecial->images2);
SlgSetEventFlag(0x389);
::operator delete((void*)g_hyojinSpecial);
g_hyojinSpecial=0;
SlgSetActorState(actor,7);
actor->anime->userState++;
}
if(SlgIsFadeDone()){
if(g_hyojinSpecial)g_hyojinSpecial->field_26C=0;
D_00AFE200=1;
}
}
}

/* The spinning picture (images2's animation 12): five times its size, unturned; its quad's corners. */
void HyojinSpinStart(SlgActor* actor,SlgPoint* target,HyojinSpecialState* s) {
int SlgNewAnimes(...),SlgPlayAnime(...),GetGameTime(...),SlgScaleAnime(...);

SlgNewAnimes(&s->spin,actor->anime,1);
s->spin->depth=actor->anime->depth-1;
s->spin->flags=0;s->spin->x=0;s->spin->y=0;
SlgPlayAnime(s->images2,12,s->spin,4);
SlgAnime* o=s->spin;
s->quad.x=o->x;s->quad.y=o->y;s->quad.flags=(short)0x9409;s->quad.z=o->depth-1;
s->quad.corners[0]=D_00546DD0;s->quad.corners[1]=D_00546DD4;s->quad.corners[2]=D_00546DD8;s->quad.corners[3]=D_00546DDC;s->quad.corners[4]=D_00546DE0;s->quad.corners[5]=D_00546DE4;s->quad.corners[6]=D_00546DE8;s->quad.corners[7]=D_00546DEC;
s->quad.field_30=0;s->spinScale.x=0x50000;s->spinScale.y=0x50000;s->spinStartScale=s->spinScale;s->spinAngle=0;s->spinStartAngle=0;
s->spinStart=GetGameTime();
SlgScaleAnime(s->spin->handle,&s->spinScale);
}

/* The picture shrinks to its size in 64 frames, turning a full turn every 32; while it shows its back the quad is
   drawn instead. 1 at its size. (As KarinSpin.) */
int HyojinSpin(SlgActor* actor,SlgPoint* target,HyojinSpecialState* s){
int GetGameTime(...),PauseAnime(...),HideAnime(...),SlgPutPolygon(...),SlgScalePolygon(...),SlgTurnPolygonCorner(...),SlgSetPolygonDepth(...),SlgRemovePolygon(...),SlgScaleAnime(...),SlgTurnAnime(...);

int now=GetGameTime(); SlgPoint *scale=&s->spinScale;
int start=s->spinStart;
int t=(now>=start?now-start:now-start)*60/1000;
if(scale->x>0x10000) {
int delta=t*262144/64;
scale->x=s->spinStartScale.x-delta;
s->spinScale.y=s->spinStartScale.y-delta;
s->spinAngle=t*512/32+s->spinStartAngle;
}else{scale->x=0x10000;s->spinScale.y=0x10000;s->spinAngle=0;}
s->spinAngle&=511;
if(s->spinAngle>0x80 && s->spinAngle<0x180) {
PauseAnime(s->spin->handle,1);
HideAnime(s->spin->handle);
HyojinQuad* q=&s->quad;
SlgPutPolygon(&D_0053C950,q,4);SlgScalePolygon(q,scale);SlgTurnPolygonCorner(q,1,s->spinAngle);SlgSetPolygonDepth(q,0xb0);
return scale->x==0x10000;
}
SlgRemovePolygon(&s->quad);SlgScaleAnime(s->spin->handle,scale);
SlgTurnAnime(s->spin->handle,s->spinAngle,0xb0,0xb0);
return scale->x==0x10000;
}

/* The fading part (images2's animation 11). */
void HyojinFadeStart(SlgActor* actor, SlgPoint* target, HyojinSpecialState* s)
{
  int SlgNewAnimes(...);
  int SlgPlayAnime(...);
  SlgAnime** fade;

  fade = &s->fade;
  SlgNewAnimes(fade,actor->anime,1);
  (*fade)->flags = 1;
  (*fade)->depth = actor->anime->depth + -1;
  (*fade)->x = 0;
  (*fade)->y = 0;
  SlgPlayAnime(s->images2,0xb,*fade,4);
  s->fadeLevel = 0;
}

/* The fade's level counts up to 16 a step every 2 frames, passed to SetAnimeAlpha (unclear). 1 at 16. */
int HyojinFade(SlgActor* actor,SlgPoint* target,HyojinSpecialState* s){int GetGameTime(...);int SetAnimeAlpha(...);int SetRedraw(...);int now=GetGameTime();int start=s->fadeStart;int t=(now>=start?now-start:now-start)*60/1000; if(s->fadeLevel<t/2){s->fadeLevel=t/2;if(t/2>16)s->fadeLevel=16;SetAnimeAlpha(s->images2,11,(16-s->fadeLevel)*256/16+65536);SetRedraw(4,1);}return s->fadeLevel==16;}

/* The ten parts (D_00546DF0[0]'s animations), each with a random delay (0-63 frames); parts 1 and 5-9 held. */
void HyojinPartsStart(SlgActor* actor, SlgPoint* target, HyojinSpecialState* s)
{
  int SlgNewAnimes(...), SlgPlayAnime(...), SlgRand(), SlgPlayAnimeOnce(...);
  int PauseAnime(...), HideAnime(...), GetGameTime();
  SlgAnime** part;
  int offset;

  SlgNewAnimes(s->parts,actor->anime,10);
  part = s->parts;
  offset = 0;
  do {
    (*part)->flags = 1;
    (*part)->depth = *(short *)((char*)D_00546E04 + offset) + actor->anime->depth;
    (*part)->x = 0;
    (*part)->y = 0;
    SlgPlayAnime(s->images2,*(unsigned short *)((char*)D_00546DF0 + offset),*part,4);
    *(int*)(part + 0x4b) = (SlgRand() >> 0x10) % 64;   /* (partDelays[i], through the part's pointer, as the game's: by index the loop changes) */
    if (((offset == 0) || (offset == 6)) || (offset == 8)) {
      SlgPlayAnimeOnce(&(*part)->handle);
    }
    if ((offset == 2) || (offset >= 0xa)) {
      PauseAnime((*part)->handle,1);
      HideAnime((*part)->handle);
    }
    *(int*)(part + 0x55) = GetGameTime();   /* (partStarts[i]) */
    offset = offset + 2;
    part = part + 1;
  } while (offset < 0x14);
}

/* Part 1 starts when part 0 is over; parts 5-9 each play (D_00546DF0[1]'s animations) when their delay is over,
   and again after a new random delay. */
void HyojinParts(SlgActor* actor,SlgPoint* target,HyojinSpecialState* s) {
int GetGameTime(),SetAnimeLoop(...),PauseAnime(...),IsAnimeFinished(...),SlgRand(),SlgPlayAnime(...),HideAnime(...);

int now=GetGameTime();
if(!s->parts[0]->handle){SetAnimeLoop(s->parts[1]->handle,1);PauseAnime(s->parts[1]->handle,0);}
short* id=(short*)((unsigned char*)&(D_00546DF0[1][0]));
int* t=&s->partStarts[5];   /* (t[-10]: partDelays[i], t[-85]: parts[i]) */
do {int start=*t; int elapsed=(now>=start?now-start:now-start)*60/1000;
if(t[-10]<=elapsed){PauseAnime(((SlgAnime*)t[-85])->handle,0);if(IsAnimeFinished(((SlgAnime*)t[-85])->handle)){*(volatile int*)&t[-10]=(SlgRand()>>16)%64;*(volatile int*)t=now;SlgPlayAnime(s->images2,(unsigned short)*id,t[-85],4);PauseAnime(((SlgAnime*)t[-85])->handle,1);HideAnime(((SlgAnime*)t[-85])->handle);}}
++id;++t;}while((int)id<(int)((unsigned char*)&D_00546E04));
}

/* The riser (images2's animation 3) 128 pixels above the middle, from nothing. */
void HyojinRiseStart(SlgActor* actor,SlgPoint* target,HyojinSpecialState* s) {
int SlgNewAnimes(...),SlgPlayAnime(...),SlgScaleAnime(...),GetGameTime();
SlgAnime** q=&s->riser; SlgNewAnimes(q,actor->anime,1); (*q)->flags=0;
(*q)->depth=actor->anime->depth-3; SlgPoint* v=&s->riseScale;
(*q)->x=0; (*q)->y=0xff800000; (*q)->userState=0;
v->x=0; s->riseScale.y=0; s->riseSpeed.x=0;
SlgAnime* obj=*q; s->riseSpeed.y=0xfffe0000;
s->risePos.x=obj->x;
int vx=v->x; int py=obj->y;
s->riseStartScale.x=vx; s->risePos.y=py;
s->riseStartScale.y=v->y;
*(__int64*)&s->riseStartSpeed=*(__int64*)&s->riseSpeed;
SlgPlayAnime(s->images2,3,obj,4); SlgScaleAnime((*q)->handle,v); s->riseStart=GetGameTime();
}

/* The riser grows to its size in 32 frames, then rises faster and faster off the top. 1 once gone. */
int HyojinRise(SlgActor* actor,SlgPoint* target,HyojinSpecialState* s) {
 int GetGameTime(),SlgMoveAnime(...),SlgScaleAnime(...);
 int v=0;
 int now=GetGameTime();
 int start=s->riseStart;
 int elapsed=(now>=start?now-start:now-start)*60/1000;
 SlgAnime* obj=s->riser;
 switch(obj->userState) {
 case 0:{
 int delta=elapsed*0x10000/32;
 s->riseScale.x=s->riseStartScale.x+delta;
 s->riseScale.y=s->riseStartScale.y+delta;
 if(s->riseScale.x>=0x10000){s->riseScale.y=0x10000;s->riseScale.x=0x10000;
 s->riseStart=now;
 ++obj->userState;}
 SlgScaleAnime(s->riser->handle,&s->riseScale);
 break;}
 case 1:{
 obj->x=s->risePos.x;
 obj->y=s->risePos.y;
 s->riseSpeed.x=s->riseStartSpeed.x;
 s->riseSpeed.y=s->riseStartSpeed.y;
 for(v=0;v<elapsed;++v){
 s->riser->y+=s->riseSpeed.y;
 s->riseSpeed.y-=0x10000;
 if(s->riser->y<=-0x1000000){++s->riser->userState;break;}
 }
 SlgMoveAnime(s->riser->handle,&s->riser->x);
 v=0;break;}
 case 2:v=1;break;
 }
 return v;
}

/* The strike (images2's animation 6) 176 pixels above the target, at twice its size. */
void HyojinStrikeStart(SlgActor* actor,SlgPoint* target,HyojinSpecialState* s) {
 int SlgNewAnimes(...), SlgMapPointToScreen(...), SlgPlayAnime(...), SlgScaleAnime(...);
 SlgAnime** strike=&s->strike;
 SlgNewAnimes(strike,actor->anime,1);
 (*strike)->flags=0;
 (*strike)->depth=actor->anime->depth-1;
 SlgMapPointToScreen(&(*strike)->x,&g_slgState.actors[actor->unit.targetIndex].x);
 (*strike)->y+=-0xb00000;
 SlgPlayAnime(s->images2,6,*strike,4);
 (*strike)->userState=0;
 SlgAnime* d=s->strike;
 s->strikeScale.x=0x20000;
 s->strikeScale.y=s->strikeScale.x;
 SlgScaleAnime(d->handle,&s->strikeScale);
}

/* The strike comes down; at its animation's end (IsAnimeEnded) the thirteen bursts around the target, turned and
   stretched from the strike to their place, each with its hits where a target stands (or its end there);
   one more burst every 8 frames; when all are over the strike shrinks to nothing. 1 then. */
int HyojinStrike(SlgActor* actor,SlgPoint* target,HyojinSpecialState* s)
{
int GetGameTime(),SlgScaleAnime(...),SlgRotateAnime(...),PauseAnime(...),HideAnime(...),IsAnimeEnded(...),SlgNewAnimes(...),SlgPlayAnime(...),SlgPlayAnimeOnce(...),SlgCos(...),SlgAtan2(...),SlgMapPointToScreen(...),SlgSnapToCellHeightFx(...),SlgIsTargetAt(...),SlgTargetAt(...),StopAnime(...);
int SlgPlayAnimeFlip(int,int,SlgAnime*,int,short);

extern int D_00546E38[][2];   /* the bursts' places from the target (D_00546E18[16] on) */
int v=0;
int now=GetGameTime();
int start=s->strikeStart;
int t=(now>=start?now-start:now-start)*60/1000;
switch(s->strike->userState){
case 0:{
int i;
SlgPoint pos;
SlgScaleAnime(s->strike->handle,&s->strikeScale);
if(!IsAnimeEnded(s->strike->handle))break;
SlgNewAnimes(s->bursts,actor->anime,13);
SlgNewAnimes(s->hits,actor->anime,13);
SlgNewAnimes(s->hits2,actor->anime,13);
for(i=0;i<13;i++){
s->bursts[i]->flags=1;
s->bursts[i]->depth=g_slgState.actors[actor->unit.targetIndex].anime->depth+D_00546E18[i];
s->bursts[i]->x=s->strike->x;
s->bursts[i]->y=s->strike->y;
SlgPlayAnime(s->images2,7,s->bursts[i],4);
s->burstAngles[i]=(short)SlgAtan2((short)(-D_00546E38[i][0]>>16),(short)((D_00546E38[i][1]+0x800000)>>16));
s->burstScales[i].x=0x10000;
s->burstScales[i].y=((D_00546E38[i][1]+0xB00000)/SlgCos(*(unsigned short*)&s->burstAngles[i])<<14)/0xc0;
SlgRotateAnime(s->bursts[i]->handle,*(unsigned short*)&s->burstAngles[i]);
SlgScaleAnime(s->bursts[i]->handle,&s->burstScales[i]);
PauseAnime(s->bursts[i]->handle,1);
HideAnime(s->bursts[i]->handle);
SlgPlayAnimeOnce(&s->bursts[i]->handle);
SlgSnapToCellHeightFx((int*)&pos,g_slgState.actors[actor->unit.targetIndex].x+D_00546E38[i][0],g_slgState.actors[actor->unit.targetIndex].y+D_00546E38[i][1]);
if(SlgIsTargetAt((int*)&pos)==1){
int k=(char)SlgTargetAt((int*)&pos);
s->hits[i]->flags=1;
s->hits[i]->depth=g_slgState.actors[k].anime->depth-1;
SlgMapPointToScreen(&s->hits[i]->x,&g_slgState.actors[k].x);
SlgPlayAnimeFlip(s->images2,8,s->hits[i],4,actor->anime->flip);
s->hits2[i]->flags=1;
s->hits2[i]->depth=g_slgState.actors[k].anime->depth-2;
SlgMapPointToScreen(&s->hits2[i]->x,&g_slgState.actors[k].x);
SlgPlayAnimeFlip(s->images2,9,s->hits2[i],4,actor->anime->flip);
s->hits2[i]->userState=1;
PauseAnime(s->hits2[i]->handle,1);
HideAnime(s->hits2[i]->handle);
SlgPlayAnimeOnce(&s->hits2[i]->handle);
}else{
s->hits[i]->flags=1;
s->hits[i]->depth=actor->anime->depth+D_00546E18[i];
pos.x=g_slgState.actors[actor->unit.targetIndex].x+D_00546E38[i][0];
pos.y=g_slgState.actors[actor->unit.targetIndex].y+D_00546E38[i][1];
SlgMapPointToScreen(&s->hits[i]->x,(int*)&pos);
s->hits2[i]->userState=0;
}
PauseAnime(s->hits[i]->handle,1);
HideAnime(s->hits[i]->handle);
SlgPlayAnimeOnce(&s->hits[i]->handle);

}
s->burstCount=0;
s->burstWait=0x20;
s->strikeStart=now;
++s->strike->userState;
break;
}
case 1:{
unsigned i; int cnt; SlgAnime** qq;
SlgScaleAnime(s->strike->handle,&s->strikeScale);
if(s->burstWait<=t&&s->burstCount<13){
PauseAnime(s->bursts[s->burstCount]->handle,0);
PauseAnime(s->hits[s->burstCount]->handle,0);
PauseAnime(s->hits2[s->burstCount]->handle,0);
s->burstWait=8;
s->strikeStart=now;
s->burstCount=s->burstCount+1;
}
i=s->burstCount;
cnt=0;
if(i>0){
qq=s->bursts;
do{ if((*qq)->handle==0)++cnt; ++qq; }while(--i);
if(cnt==13){
s->strikeStart=now;
s->strikeStartScale=s->strikeScale;
++s->strike->userState;
}
}
break;
}
case 2:{
SlgScaleAnime(s->strike->handle,&s->strikeScale);
int scale=s->strikeStartScale.x-t*0x20000/32;
s->strikeScale.x=scale;
s->strikeScale.y=scale;
if(scale>0)break;
++s->strike->userState;
StopAnime(&s->strike->handle);
v=1;break;
}
}
return v;
}

int GetGameTime(),SlgLoadUnitImages(int,int),SlgReleaseImages(int*),SlgSkipAttack(void*),SlgNewAnimes(SlgAnime**,SlgAnime*,int),SlgFreeAnimes(SlgAnime**,int),SlgPlayAnimeOnce(int*),StopAnime(int*),SlgSetActorState(void*,int),SlgSin(int);
int SlgPlayAnimeFlip(int,int,SlgAnime*,int,short),SlgMoveAnime(int,void*),SlgMapPointToScreen(void*,void*);

void HyojinSpecial2(SlgActor*,SlgPoint*);
void HyojinNormal2(SlgActor*,SlgPoint*);
/* The first attack's normal: the body and two pairs of parts by facing; after D_00546F00's frames the bolt from
   Hyojin to the target in 32 frames, bobbing (SlgSin); at the target the hit. */
void HyojinNormal(SlgActor *actor,SlgPoint *target) {
 int now=GetGameTime();
 int elapsed=(now>=g_hyojinNormalStart?now-g_hyojinNormalStart:now-g_hyojinNormalStart)*60/1000;
 SlgAnime* sprite=actor->anime;int i;
 SlgPoint xy;
 switch(sprite->userState) {
 case 0:
 g_hyojinNormal=(HyojinNormalState*)::operator new(80); memset(g_hyojinNormal,0,80);
 g_hyojinNormal->images=SlgLoadUnitImages(actor->unitType,5);
 g_hyojinNormal->images2=SlgLoadUnitImages(actor->unitType,6);
 if(!g_hyojinNormal->images||!g_hyojinNormal->images2) {
 SlgReleaseImages(&g_hyojinNormal->images);SlgReleaseImages(&g_hyojinNormal->images2);::operator delete((void*)g_hyojinNormal);SlgSkipAttack(actor);return;
 } break;
 case 1:
 SlgNewAnimes(&g_hyojinNormal->body,sprite,1);
 g_hyojinNormal->body->flags=1;
 SlgPlayAnimeFlip(g_hyojinNormal->images,D_00546EA8[actor->facing],g_hyojinNormal->body,4,actor->anime->flip);
 SlgNewAnimes(g_hyojinNormal->parts,actor->anime,2);
 for(i=3;i<5;i++) {
 g_hyojinNormal->parts[i-3]->flags=1;
 g_hyojinNormal->parts[i-3]->depth=D_00546EC0[actor->facing+(i-3)*4]+actor->anime->depth;
 SlgPlayAnimeFlip(g_hyojinNormal->images2,D_00546EB0[actor->facing+(i-3)*4],g_hyojinNormal->parts[i-3],4,actor->anime->flip);
 SlgPlayAnimeOnce(&g_hyojinNormal->parts[i-3]->handle);
 }
 SlgNewAnimes(g_hyojinNormal->parts2,actor->anime,2);
 for(i=5;i<7;i++) {
 g_hyojinNormal->parts2[i-5]->flags=1;
 g_hyojinNormal->parts2[i-5]->depth=D_00546EE0[actor->facing+(i-5)*4]+actor->anime->depth;
 SlgPlayAnimeFlip(g_hyojinNormal->images2,D_00546ED0[actor->facing+(i-5)*4],g_hyojinNormal->parts2[i-5],4,actor->anime->flip);
 SlgPlayAnimeOnce(&g_hyojinNormal->parts2[i-5]->handle);
 }
 g_hyojinNormal->wait=D_00546F00[actor->facing]; g_hyojinNormalStart=now;break;
 case 2:
 SlgMoveAnime(g_hyojinNormal->body->handle,target);
 /* (steering: a loop that does nothing, and a test whose branches read the same: the game's code has them) */
 {SlgAnime **q=g_hyojinNormal->parts2; i=2;do{if(i)++q;else ++q;}while(--i);sprite=(SlgAnime*)q;
 if((q==0 ? g_hyojinNormal : g_hyojinNormal)->wait>elapsed)return;
 SlgNewAnimes(&g_hyojinNormal->bolt,actor->anime,1);
 g_hyojinNormal->bolt->flags=0;
 g_hyojinNormal->bolt->depth=D_00546EF8[actor->facing]+actor->anime->depth;
 g_hyojinNormal->bolt->x=target->x;g_hyojinNormal->bolt->y=target->y;
 SlgPlayAnimeFlip(g_hyojinNormal->images2,D_00546EF0[actor->facing],g_hyojinNormal->bolt,4,actor->anime->flip);}break;
 case 3:
 SlgMoveAnime(g_hyojinNormal->body->handle,target);
 if(g_hyojinNormal->parts[0]->handle||g_hyojinNormal->parts2[0]->handle)return;
 SlgFreeAnimes(g_hyojinNormal->parts,2);SlgFreeAnimes(g_hyojinNormal->parts2,2);
 g_hyojinNormal->pos.x=actor->x;g_hyojinNormal->pos.y=actor->y;
 g_hyojinNormal->targetPos.x=g_slgState.actors[actor->unit.targetIndex].x;g_hyojinNormal->targetPos.y=g_slgState.actors[actor->unit.targetIndex].y;
 g_hyojinNormal->speed.x=(g_hyojinNormal->targetPos.x-actor->x)/32;
 g_hyojinNormal->speed.y=(g_hyojinNormal->targetPos.y-actor->y)/32;
 g_hyojinNormal->field_44=0;g_hyojinNormalStart=now;
 g_hyojinNormal->startPos=g_hyojinNormal->pos;break;
 case 4:
 SlgMoveAnime(g_hyojinNormal->body->handle,target);
 xy.x=g_hyojinNormal->pos.x;xy.y=SlgSin((elapsed*256)/32)*256+g_hyojinNormal->pos.y;
 SlgMapPointToScreen(&g_hyojinNormal->bolt->x,&xy);
 SlgMoveAnime(g_hyojinNormal->bolt->handle,(void*)&g_hyojinNormal->bolt->x);
 g_hyojinNormal->pos.x=g_hyojinNormal->speed.x*elapsed+g_hyojinNormal->startPos.x;
 g_hyojinNormal->pos.y=g_hyojinNormal->speed.y*elapsed+g_hyojinNormal->startPos.y;
 g_hyojinNormal->pos.x=g_hyojinNormal->speed.x*elapsed+g_hyojinNormal->startPos.x;
 g_hyojinNormal->pos.y=g_hyojinNormal->speed.y*elapsed+g_hyojinNormal->startPos.y;
 {SlgPoint *src=&g_hyojinNormal->targetPos;
 SlgPoint delta,remaining;
 delta.x=g_hyojinNormal->targetPos.x-g_hyojinNormal->startPos.x;delta.y=g_hyojinNormal->targetPos.y-g_hyojinNormal->startPos.y;
 remaining.x=g_hyojinNormal->targetPos.x-g_hyojinNormal->pos.x;remaining.y=g_hyojinNormal->targetPos.y-g_hyojinNormal->pos.y;
 SlgPoint *dst=&g_hyojinNormal->pos;
 if((short)(remaining.x>>16)*(short)(delta.x>>16)>=0 && (short)(remaining.y>>16)*(short)(delta.y>>16)>=0)return;
 *dst=*src;}
 SlgNewAnimes(&g_hyojinNormal->hit,actor->anime,1);
 g_hyojinNormal->hit->flags=1;
 g_hyojinNormal->hit->depth=g_slgState.actors[actor->unit.targetIndex].anime->depth-1;
 SlgMapPointToScreen(&g_hyojinNormal->hit->x,&g_slgState.actors[actor->unit.targetIndex].x);
 SlgPlayAnimeFlip(g_hyojinNormal->images2,10,g_hyojinNormal->hit,4,actor->anime->flip);
 SlgPlayAnimeOnce(&g_hyojinNormal->hit->handle);StopAnime(&g_hyojinNormal->bolt->handle);break;
 case 5:
 SlgMoveAnime(g_hyojinNormal->body->handle,target);
 if(g_hyojinNormal->hit->handle)return;
 SlgFreeAnimes(&g_hyojinNormal->body,1);SlgFreeAnimes(&g_hyojinNormal->bolt,1);SlgFreeAnimes(&g_hyojinNormal->hit,1);
 SlgReleaseImages(&g_hyojinNormal->images);SlgReleaseImages(&g_hyojinNormal->images2);::operator delete((void*)g_hyojinNormal);
 SlgSetActorState(actor,7);break;
 default:return;
 }
 ++actor->anime->userState;
}
/* The second attack: the special (kind 1) or the normal. */
void HyojinAttack2(SlgActor* actor,SlgPoint* target) { if(actor->unit.attackKind==ATTACK_SPECIAL) { HyojinSpecial2(actor,target); return; } HyojinNormal2(actor,target); }

void HyojinSpin2Start(SlgActor*,SlgPoint*,HyojinSpecial2State*);
int HyojinSpin2(SlgActor*,SlgPoint*,HyojinSpecial2State*);
void HyojinFade2Start(SlgActor*,SlgPoint*,HyojinSpecial2State*);
void HyojinScrollStart(SlgActor*,SlgPoint*,HyojinSpecial2State*);
/* The second attack's special (steps 0-18): the images, the picture and the line scroll; the spinning picture
   (no fade before it); the picture with the fading part; the body and part 0 (animations 0, 2, 3); the line scroll,
   the sparkles and the risers; then over a fade the body at the target, the falling streaks and the hits. */
void HyojinSpecial2(SlgActor *actor, SlgPoint *target)
{
  int SlgLoadUnitImages(...);
  int SlgLoadAttackBgRect(...);
  int GetSurface(...);
  int NewSpriteFromSurface(...);
  int SlgLoadAttackBg(...);
  int SlgStartLineScroll(...);
  int SlgSetLineScrollAmplitude(...);
  int SlgSetLineScrollWave(...);
  int SlgSetLineScrollAlpha(...);
  int SlgSaveAndShowPlane(...);
  int SlgPickAttackVoice(...);
  int SlgPlayAttackVoice(...);
  int SlgReleaseImages(...);
  int SlgSkipAttack(...);
  extern unsigned short g_slgFlags;
  int SlgHideDamageMembers(short);
  int SlgFadeFromBlack(...);
  int SlgFadeToWhite(...);
  int SlgIsFadeDone(...);
  int SlgFreeAnimes(...);
  int SlgPutSprite(...);
  int SlgFadeFromWhite(...);
  int HyojinFade2(...);
  int SlgPlayAnimeOnce(...);
  int RemoveSprBufVar(...);
  int FreeSpriteVar(...);
  int GetAnimeNumber(...);
  int SetAnimeAlpha(...);
  int SlgNextTaskState(...);
  int HyojinSparklesStart(...);
  int HyojinRisingStart(...);
  int HyojinScroll(...);
  int HyojinSparkles(...);
  int HyojinRising(...);
  int SlgRestorePlanes(...);
  int SlgStopTask(...);
  int func_0046BBA0(...);
  int SlgShowDamageMembers(short);
  int SlgPlayAnimeFlip(int,int,SlgAnime*,int,short);
  int HyojinFallsStart(...);
  int HyojinHitsStart(...);
  int HyojinFalls(...);
  int HyojinHits(...);
  int HyojinFallsEnd(...);
  int HyojinHitsOver(...);
  int SlgSetEventFlag(...);
  int SlgSetActorState(...);
  int GetGameTime(...),SlgNewAnimes(...),SlgPlayAnime(...);
  int now;
  int frames;
  int n;
  int rect[4];

  now = GetGameTime();
  frames = ((now >= g_hyojinStart2 ? now - g_hyojinStart2 : now - g_hyojinStart2) * 0x3c) / 1000;
  switch(actor->anime->userState) {
  case 0:
    g_hyojinSpecial2 = (HyojinSpecial2State *)::operator new(0x117c);
    memset(g_hyojinSpecial2,0,0x117c);
    g_hyojinSpecial2->images = SlgLoadUnitImages(actor->unitType,7);
    g_hyojinSpecial2->images2 = SlgLoadUnitImages(actor->unitType,8);
    if ((g_hyojinSpecial2->images != 0) && (g_hyojinSpecial2->images2 != 0)) {
      g_hyojinSpecial2->picture = 0;
      if (SlgLoadAttackBgRect(actor,0,0xc,rect) != 0) {
        int width=rect[2]-rect[0];
        int height=rect[3]-rect[1];
        g_hyojinSpecial2->picture = NewSpriteFromSurface(-(width / 2),-(height / 2),GetSurface(0xc),rect,0);
      }
      g_hyojinSpecial2->lineScroll = 0;
      if (SlgLoadAttackBg(actor,1,0xc) != 0) {
        g_hyojinSpecial2->lineScroll = SlgStartLineScroll(0xc,0,0xc0,0x280,0x100,2,4,0,0x1ff,"Hyojin::LineScroll");
        SlgSetLineScrollAmplitude(g_hyojinSpecial2->lineScroll,0x20000,0x80000,0x4000);
        SlgSetLineScrollWave(g_hyojinSpecial2->lineScroll,2,4);
        SlgSetLineScrollAlpha(g_hyojinSpecial2->lineScroll,0);
      }
      SlgSaveAndShowPlane(4,2);
      SlgPickAttackVoice(actor);
      SlgPlayAttackVoice();
      actor->anime->userState++;
      return;
    }
    SlgReleaseImages(&g_hyojinSpecial2->images);
    SlgReleaseImages(&g_hyojinSpecial2->images2);
    ::operator delete((void*)g_hyojinSpecial2);
    SlgSkipAttack(actor);
    return;
  case 1:
    g_slgFlags = g_slgFlags & 0xfff9;
    HyojinSpin2Start(actor,target,g_hyojinSpecial2);
    SlgHideDamageMembers((short)g_slgDamageCount);
    D_00AFE200 = 0;
    SlgFadeFromBlack(0);
    actor->anime->userState++;
    return;
  case 2:
    if (HyojinSpin2(actor,target,g_hyojinSpecial2) == 1) {
      SlgFadeToWhite(0x20);
      g_hyojinSpecial2->field_1164 = 0;
      actor->anime->userState++;
      return;
    }
    break;
  case 3:
    HyojinSpin2(actor,target,g_hyojinSpecial2);
    if (SlgIsFadeDone() != 0) {
      SlgFreeAnimes(&g_hyojinSpecial2->spin,1);
      g_hyojinSpecial2->field_1164 = 0xff;
      actor->anime->userState++;
      return;
    }
    break;
  case 4:
    g_hyojinSpecial2->shown = SlgPutSprite(&D_0053C950,g_hyojinSpecial2->picture,0x140,0xf0,4,1,0x1ff,0);
    HyojinFade2Start(actor,target,g_hyojinSpecial2);
    SlgFadeFromWhite(0x20);
    goto next;
  case 5:
    if (SlgIsFadeDone() != 0) {
      g_hyojinSpecial2->fadeStart = now;
      actor->anime->userState++;
      return;
    }
    break;
  case 6:
    if (HyojinFade2(actor,target,g_hyojinSpecial2) == 1) {
      SlgFreeAnimes(&g_hyojinSpecial2->fade,1);
      actor->anime->userState++;
      return;
    }
    break;
  case 7:
    SlgNewAnimes(&g_hyojinSpecial2->body,actor->anime,1);
    g_hyojinSpecial2->body->flags = 1;
    g_hyojinSpecial2->body->x = 0;
    g_hyojinSpecial2->body->y = 0;
    SlgPlayAnime(g_hyojinSpecial2->images,0,g_hyojinSpecial2->body,4);
    SlgNewAnimes(&g_hyojinSpecial2->part0,actor->anime,1);
    g_hyojinSpecial2->part0->flags = 1;
    g_hyojinSpecial2->part0->depth = actor->anime->depth + -1;
    g_hyojinSpecial2->part0->x = 0;
    g_hyojinSpecial2->part0->y = 0;
    SlgPlayAnime(g_hyojinSpecial2->images2,0,g_hyojinSpecial2->part0,4);
    SlgPlayAnimeOnce(&g_hyojinSpecial2->part0->handle);
    g_hyojinSpecial2->wait = 2;
    g_hyojinStart2 = now;
    actor->anime->userState++;
  case 8:
    if (g_hyojinSpecial2->wait <= frames) {
      actor->anime->userState++;
      return;
    }
    break;
  case 9:
    RemoveSprBufVar(&g_hyojinSpecial2->shown);
    FreeSpriteVar(&g_hyojinSpecial2->picture);
    actor->anime->userState++;
    return;
  case 10:
    if (g_hyojinSpecial2->part0->handle == 0) {
      g_hyojinSpecial2->part0->flags = 0;
      g_hyojinSpecial2->part0->depth = actor->anime->depth + -1;
      g_hyojinSpecial2->part0->x = 0;
      g_hyojinSpecial2->part0->y = 0;
      SlgPlayAnime(g_hyojinSpecial2->images2,2,g_hyojinSpecial2->part0,4);
      SetAnimeAlpha(g_hyojinSpecial2->images2,GetAnimeNumber(g_hyojinSpecial2->part0->handle),0x10100);
      g_hyojinSpecial2->wait = 0x20;
      g_hyojinStart2 = now;
      actor->anime->userState++;
      return;
    }
    break;
  case 0xb:
    if (g_hyojinSpecial2->wait <= frames) {
      SlgNextTaskState(g_hyojinSpecial2->lineScroll);
      HyojinScrollStart(actor,target,g_hyojinSpecial2);
      HyojinSparklesStart(actor,target,g_hyojinSpecial2);
      HyojinRisingStart(actor,target,g_hyojinSpecial2);
      actor->anime->userState++;
      return;
    }
    break;
  case 0xc:
    HyojinScroll(actor,target,g_hyojinSpecial2);
    HyojinSparkles(actor,target,g_hyojinSpecial2);
    if (HyojinRising(actor,target,g_hyojinSpecial2) == 1) {
      SlgFreeAnimes(g_hyojinSpecial2->risers,0x20);
      g_hyojinSpecial2->part0->flags = 1;
      g_hyojinSpecial2->part0->depth = actor->anime->depth + -1;
      g_hyojinSpecial2->part0->x = 0;
      g_hyojinSpecial2->part0->y = 0;
      SlgPlayAnime(g_hyojinSpecial2->images2,3,g_hyojinSpecial2->part0,4);
      SetAnimeAlpha(g_hyojinSpecial2->images2,GetAnimeNumber(g_hyojinSpecial2->part0->handle),0x10100);
      SlgPlayAnimeOnce(&g_hyojinSpecial2->part0->handle);
      actor->anime->userState++;
      return;
    }
    break;
  case 0xd:
    HyojinScroll(actor,target,g_hyojinSpecial2);
    HyojinSparkles(actor,target,g_hyojinSpecial2);
    if (g_hyojinSpecial2->part0->handle == 0) {
      SlgFreeAnimes(&g_hyojinSpecial2->part0,1);
      SlgFadeToWhite(0x40);
      actor->anime->userState++;
      return;
    }
    break;
  case 0xe:
    HyojinScroll(actor,target,g_hyojinSpecial2);
    HyojinSparkles(actor,target,g_hyojinSpecial2);
    if (SlgIsFadeDone() != 0) {
      SlgFreeAnimes(g_hyojinSpecial2->sparkles,0x20);
      g_hyojinSpecial2->field_1164 = 0xff;
      actor->anime->userState++;
      return;
    }
    break;
  case 0xf:
    SlgRestorePlanes();
    SlgStopTask(g_hyojinSpecial2->lineScroll);
    func_0046BBA0();
    g_slgFlags = g_slgFlags | 6;
    SlgShowDamageMembers((short)g_slgDamageCount);
    g_hyojinSpecial2->body->flags = 1;
    g_hyojinSpecial2->body->x = target->x;
    g_hyojinSpecial2->body->y = target->y;
    SlgPlayAnimeFlip(g_hyojinSpecial2->images,*(unsigned short *)(D_005470A4 + (unsigned)actor->facing * 2),g_hyojinSpecial2->body,
                   4,actor->anime->flip);
    HyojinFallsStart(actor,target,g_hyojinSpecial2);
    HyojinHitsStart(actor,target,g_hyojinSpecial2);
    SlgFadeFromWhite(0x20);
    actor->anime->userState++;
    return;
  case 0x10:
    HyojinFalls(actor,target,g_hyojinSpecial2);
    HyojinHits(actor,target,g_hyojinSpecial2);
    if (SlgIsFadeDone() != 0) {
      D_00AFE200 = 1;
      g_hyojinSpecial2->wait = 0x80;
      g_hyojinStart2 = now;
      actor->anime->userState++;
      return;
    }
    break;
  case 0x11:
    HyojinFalls(actor,target,g_hyojinSpecial2);
    HyojinHits(actor,target,g_hyojinSpecial2);
    if (g_hyojinSpecial2->wait <= frames) {
      actor->anime->userState++;
      return;
    }
    break;
  case 0x12:
    n = 0;
    if (HyojinFallsEnd(actor,target,g_hyojinSpecial2) == 1) ++n;
    if (HyojinHitsOver(actor,target,g_hyojinSpecial2) == 1) {
      n = n + 1;
    }
    if (n != 2) {
      return;
    }
    SlgFreeAnimes(&g_hyojinSpecial2->body,1);
    SlgFreeAnimes(g_hyojinSpecial2->falls,0x20);
    SlgFreeAnimes(g_hyojinSpecial2->hits,(int)g_slgDamageCount);
    SlgReleaseImages(&g_hyojinSpecial2->images);
    SlgReleaseImages(&g_hyojinSpecial2->images2);
    SlgSetEventFlag(0x387);
    ::operator delete((void*)g_hyojinSpecial2);
    SlgSetActorState(actor,7);
next:
    actor->anime->userState++;
  }
  return;
}

/* The spinning picture (images2's animation 11), as HyojinSpinStart's. */
void HyojinSpin2Start(SlgActor* actor,SlgPoint* target,HyojinSpecial2State* s){int SlgNewAnimes(...);int SlgPlayAnime(...);int GetGameTime(...);int SlgScaleAnime(...);
SlgNewAnimes(&s->spin,actor->anime,1);
s->spin->depth=actor->anime->depth-1;
s->spin->flags=0;s->spin->x=0;s->spin->y=0;
SlgPlayAnime(s->images2,11,s->spin,4);
SlgAnime* o=s->spin;
s->quad.x=o->x;s->quad.y=o->y;s->quad.flags=(short)0x9409;s->quad.z=o->depth-1;
s->quad.corners[0]=D_00546F10;s->quad.corners[1]=D_00546F14;s->quad.corners[2]=D_00546F18;s->quad.corners[3]=D_00546F1C;s->quad.corners[4]=D_00546F20;s->quad.corners[5]=D_00546F24;s->quad.corners[6]=D_00546F28;s->quad.corners[7]=D_00546F2C;
s->quad.field_30=0;s->spinScale.x=0x50000;s->spinScale.y=0x50000;s->spinStartScale=s->spinScale;s->spinAngle=0;s->spinStartAngle=0;
s->spinStart=GetGameTime();
SlgScaleAnime(s->spin->handle,&s->spinScale);}

/* As HyojinSpin. */
int HyojinSpin2(SlgActor* actor,SlgPoint* target,HyojinSpecial2State* s){
int GetGameTime(...),PauseAnime(...),HideAnime(...),SlgPutPolygon(...),SlgScalePolygon(...),SlgTurnPolygonCorner(...),SlgSetPolygonDepth(...),SlgRemovePolygon(...),SlgScaleAnime(...),SlgTurnAnime(...);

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
HyojinQuad* q=&s->quad;
SlgPutPolygon(&D_0053C950,q,4);SlgScalePolygon(q,scale);SlgTurnPolygonCorner(q,1,s->spinAngle);SlgSetPolygonDepth(q,176);
return scale->x==65536;
}
SlgRemovePolygon(&s->quad);SlgScaleAnime(s->spin->handle,scale);
SlgTurnAnime(s->spin->handle,s->spinAngle,176,176);
return scale->x==65536;
}

/* The fading part (images2's animation 10). */
void HyojinFade2Start(SlgActor* actor, SlgPoint* target, HyojinSpecial2State* s)
{
  int SlgNewAnimes(...);
  int SlgPlayAnime(...);
  SlgAnime** fade;

  fade = &s->fade;
  SlgNewAnimes(fade,actor->anime,1);
  (*fade)->flags = 1;
  (*fade)->depth = actor->anime->depth + -1;
  (*fade)->x = 0;
  (*fade)->y = 0;
  SlgPlayAnime(s->images2,10,*fade,4);
  s->fadeLevel = 0;
}

/* As HyojinFade, of animation 10. */
int HyojinFade2(SlgActor* actor,SlgPoint* target,HyojinSpecial2State* s){int GetGameTime(...);int SetAnimeAlpha(...);int SetRedraw(...);int now=GetGameTime();int start=s->fadeStart;int t=(now>=start?now-start:now-start)*60/1000; if(s->fadeLevel<t/2){s->fadeLevel=t/2;if(t/2>16)s->fadeLevel=16;SetAnimeAlpha(s->images2,10,(16-s->fadeLevel)*256/16+65536);SetRedraw(4,1);}return s->fadeLevel==16;}

/* The line scroll's ramp from now. */
void HyojinScrollStart(SlgActor* actor, SlgPoint* target, HyojinSpecial2State* s)
{
  int GetGameTime(...);

  s->scrollLevel = 0;
  s->scrollStart = GetGameTime();
}

/* The line scroll's amount ramps up a step every 2 frames for 31 steps, then 256. Always 1. */
int HyojinScroll(SlgActor* actor,SlgPoint* target,HyojinSpecial2State* s){int GetGameTime(...);int SlgSetLineScrollAlpha(...);int now=GetGameTime();int start=s->scrollStart;int t=(now>=start?now-start:now-start)*60/1000;if(s->scrollLevel>=31)return 1;if(s->scrollLevel<t/2){s->scrollLevel=t/2;if(t/2>=31){s->scrollLevel=31;SlgSetLineScrollAlpha(s->lineScroll,256);return 1;}SlgSetLineScrollAlpha(s->lineScroll,(t/2)*256/31+131072);}return 1;}

/* The 32 sparkles, none shown yet. */
void HyojinSparklesStart(SlgActor* actor, SlgPoint* target, HyojinSpecial2State* s)
{
  int SlgNewAnimes(...);
  int GetGameTime(...);

  SlgNewAnimes(s->sparkles,actor->anime,0x20);
  s->sparkleCount = 0;
  s->sparkleWait = 1;
  s->sparkleStart = GetGameTime();
}

/* One more sparkle every 4 frames, at random on the screen (animation 6 or 7, flipped at random). 1 at 32. */
int HyojinSparkles(SlgActor* actor,SlgPoint* target,HyojinSpecial2State* s){
int GetGameTime(...),SlgRand(...);int SlgPlayAnimeFlip(int,int,SlgAnime*,int,short);
int now=GetGameTime();int start=s->sparkleStart;int elapsed=now>=start?now-start:now-start;
if(s->sparkleWait<=elapsed*60/1000){unsigned i=s->sparkleCount;if(i<32){
s->sparkles[i]->flags=0;
s->sparkles[i]->depth=actor->anime->depth-16;
s->sparkles[i]->x=((SlgRand()>>16)%640-320)<<16;
s->sparkles[i]->y=((SlgRand()>>16)%480-240)<<16;
SlgPlayAnimeFlip(s->images2,((SlgRand()>>16)&1)+6,s->sparkles[i],4,D_00546F30[(SlgRand()>>16)&1]);
s->sparkleWait=4;++s->sparkleCount;s->sparkleStart=now;
}}return s->sparkleCount==32;
}

/* The 32 risers, none shown yet. */
void HyojinRisingStart(SlgActor* actor, SlgPoint* target, HyojinSpecial2State* s)
{
  int SlgNewAnimes(...);
  int GetGameTime(...);

  SlgNewAnimes(s->risers,actor->anime,0x20);
  s->riserCount = 0;
  s->riserWait = 1;
  s->riserStart = GetGameTime();
}

/* One more riser every 4 frames (animation 4) at random on the screen, from 1/32 of its size; each grows to its
   size in 32 frames (then a random size a little over), then rises faster and faster off the top. 1 when all 32
   are gone. */
int HyojinRising(SlgActor* actor, SlgPoint* target, HyojinSpecial2State* s)
{
  int GetGameTime(...),SlgRand(...),StopAnime(...),SlgMoveAnime(...);
  int SlgPlayAnime(...);
  int SlgScaleAnime(...);
  int i;
  int now;
  SlgPoint *scale;
  unsigned n;
  SlgPoint *p;
  SlgAnime **obj;

  now = GetGameTime();
  if ((s->riserWait <= ((now >= s->riserStart ? now-s->riserStart : now-s->riserStart)*60) / 1000) &&
     (n = s->riserCount, n < 0x20)) {
    s->risers[n]->depth = actor->anime->depth + -0x10;
    s->risers[n]->flags = 0;
    s->risers[n]->x = ((int)((SlgRand() >> 16) % 0x280) + -0x140) * 0x10000;
    s->risers[n]->y = ((int)((SlgRand() >> 16) % 0x1e0) + -0xf0) * 0x10000;
    s->risers[n]->userState = 0;
    SlgPlayAnime(s->images2,4,s->risers[n],4);
    scale = &s->riserScales[n];
    scale->x = 0x800;
    s->riserScales[n].y = 0x800;
    SlgScaleAnime(s->risers[n]->handle,scale);
    s->riserSpeeds[n] = 0x10000;
    s->riserCount = s->riserCount + 1;
    s->riserWait = 4;
    s->riserStart = now;
    s->riserStartScales[n].x = scale->x;
    s->riserStartScales[n].y = scale->y;
    s->riserPos[n]=*(SlgPoint*)&s->risers[n]->x;
    s->riserStartSpeeds[n] = s->riserSpeeds[n];
    s->riserStarts[n] = now;
  }
  int done = 0;
  unsigned index = 0;
  if (s->riserCount > 0) {
    obj = s->risers;
    p = s->riserScales;
    do {
      int *o = (int*)obj;   /* (o[0x18E]: riserStarts[i], o[0x14B]: riserSpeeds[i], o[0x16B]: riserStartSpeeds[i]) */
      int ticks = ((now >= o[0x18e] ? now-o[0x18e] : now-o[0x18e])*60) / 1000;
      switch((unsigned char)(*obj)->userState) {
      case 0:
        p->x += (ticks << 16)/32;
        if (p->x >= 0x10000) {
          p->x = (SlgRand() >> 4 & 0xf000U) + 0x10000;
          (*obj)->userState++;
          o[0x18e] = now;
        }
        p->y = p->x;
        SlgScaleAnime((*obj)->handle,p);
        break;
      case 1:
        *(SlgPoint*)&(*obj)->x=p[0x40];   /* (riserPos[i]) */
        o[0x14b] = o[0x16b];
        for (i = 0; i < ticks; i++) {
          o[0x14b] += 0x4000;
          (*obj)->y -= o[0x14b];
          if ((*obj)->y < -0x1600000) {
            StopAnime(&(*obj)->handle);
            (*obj)->userState++;
            break;
          }
        }
        SlgMoveAnime((*obj)->handle,&(*obj)->x);
        break;
      case 2: done++; break;
      }
      index++;
      obj++;
      p++;
    } while (index < s->riserCount);
  }
  return done == 0x20;
}

/* The 32 falling streaks, none started yet. */
void HyojinFallsStart(SlgActor* actor, SlgPoint* target, HyojinSpecial2State* s)
{
  int SlgNewAnimes(...);
  int GetGameTime(...);
  SlgNewAnimes(s->falls,actor->anime,0x20);
  s->fallCount = 0;
  s->fallWait = 1;
  s->fallStart = GetGameTime();
}

/* One more streak every 8 frames (animation 8), aimed at a random tile near the target (up to 4 tiles each way),
   falling from D_00546F38's offset along D_00546F58 with its trail drawn as a quad (widths by frame, D_00546F78);
   at the tile or after 63 frames it starts again at another. */
void HyojinFalls(SlgActor *actor, SlgPoint *target, HyojinSpecial2State *s) {
  int GetGameTime(...),SlgRand(...),SlgSnapToCellHeightFx(...),SlgMapPointToScreen(...),SlgPlayAnime(...),SlgMoveAnime(...),SlgPutPolygon(...);
  int pos[2];
  int now=GetGameTime();
  int i;
  if(s->fallWait<=((now>=s->fallStart?now-s->fallStart:now-s->fallStart)*60)/1000) {
    unsigned n=s->fallCount;
    if(n<0x20) {
      SlgSnapToCellHeightFx(pos,((SlgRand()>>16)%9-4)*0x300000+g_slgState.actors[actor->unit.targetIndex].x,((SlgRand()>>16)%9-4)*0x180000+g_slgState.actors[actor->unit.targetIndex].y);
      SlgMapPointToScreen(&s->fallTargets[n],pos);
      s->fallFrom[n].x=D_00546F38[actor->facing].x+s->fallTargets[n].x;
      s->fallFrom[n].y=D_00546F38[actor->facing].y+s->fallTargets[n].y;
      s->falls[n]->flags=0;
      s->falls[n]->x=s->fallFrom[n].x;
      s->falls[n]->y=s->fallFrom[n].y;
      s->falls[n]->depth=(s->fallTargets[n].y>=target->y?-2:2)+actor->anime->depth;
      SlgPlayAnime(s->images2,8,s->falls[n],4);
      s->fallQuads[n].x=0;
      s->fallQuads[n].y=0;
      s->fallQuads[n].flags=(short)0xffff;
      s->fallQuads[n].z=s->falls[n]->depth+1;
      s->fallQuads[n].field_30=0;
      s->fallStarts[n]=now;
      *(__int64*)&s->fallStartPos[n]=*(__int64*)&s->falls[n]->x;
      s->fallStart=now;
      s->fallWait=8;
      s->fallCount=s->fallCount+1;
    }
  }
  i=0;
  if((unsigned)i<s->fallCount) {
    SlgAnime **obj=s->falls;
    int *v=&s->fallTargets[0].x;   /* (v[-0x40]: fallFrom[i], v[-0x220]: fallStartPos[i]) */
    int *q=&s->fallQuads[0].corners[6];   /* (q[-9]: the quad, q[-6..1]: its corners) */
    do {
      int ts=*(int*)((char*)obj+0xf38);   /* (fallStarts[i], through the falls' pointer: by index the loop changes) */
      int t=((now>=ts?now-ts:now-ts)*60)/1000;

      SlgMoveAnime((*obj)->handle,&(*obj)->x);
      if(t>=0x3f)t=0x3f;
      q[-6]=(short)(v[-0x40]>>16)+D_00546F78[t];
      q[0]=(short)(v[-0x40]>>16)-D_00546F78[t];
      q[-5]=(short)(v[-0x3f]>>16);
      q[1]=(short)(v[-0x3f]>>16);
      q[-4]=(short)((*obj)->x>>16)+D_00546F78[t];
      q[-2]=(short)((*obj)->x>>16)-D_00546F78[t];
      q[-3]=(short)((*obj)->y>>16);
      q[-1]=(short)((*obj)->y>>16);
      SlgPutPolygon((int)&D_0053C950,q-9,4);
      (*obj)->x=D_00546F58[actor->facing].x*t+v[-0x220];
      (*obj)->y=D_00546F58[actor->facing].y*t+v[-0x21f];
      int delta[2],remaining[2];
      delta[0]=v[0]-v[-0x220];delta[1]=v[1]-v[-0x21f];
      remaining[0]=v[0]-(*obj)->x;remaining[1]=v[1]-(*obj)->y;
      if((short)(remaining[0]>>16)*(short)(delta[0]>>16)<0 || (short)(remaining[1]>>16)*(short)(delta[1]>>16)<0) {
        *(__int64*)&(*obj)->x=*(__int64*)v;
      }
      if(t>=0x3f) {
        SlgSnapToCellHeightFx(pos,((SlgRand()>>16)%9-4)*0x300000+actor->x,((SlgRand()>>16)%9-4)*0x180000+actor->y);
        SlgMapPointToScreen(v,pos);
        v[-0x40]=D_00546F38[actor->facing].x+v[0];
        *(volatile int*)(v-0x3f)=D_00546F38[actor->facing].y+v[1];
        (*obj)->x=v[-0x40];
        (*obj)->y=v[-0x3f];
        (*obj)->depth=(v[1]>=target->y?-2:2)+actor->anime->depth;
        *(short*)((char*)q-0x1a)=(*obj)->depth+1;   /* (the quad's z) */
        *(volatile int*)((char*)obj+0xf38)=now;
        *(__int64*)(v-0x220)=*(__int64*)&(*obj)->x;
      }
      i++;
      obj++;
      v+=2;
      q+=13;
    } while(i<s->fallCount);
  }
}

/* The streaks fall on to their tiles and end (their trails' widths D_00547020's). 1 when all are over. */
int HyojinFallsEnd(SlgActor* actor, SlgPoint* target, HyojinSpecial2State* s)
{
  int GetGameTime(...), StopAnime(...), SlgRemovePolygon(...);
  int SlgMoveAnime(...), SlgPutPolygon(...);
  int now = GetGameTime();
  unsigned done = 0;
  unsigned i = 0;
  if (s->fallCount > 0) {
    SlgAnime **obj = s->falls;
    int *v = &s->fallFrom[0].y;   /* (v[-1]: fallFrom[i].x, v[-0x1E1]: fallStartPos[i], v[0x3F]: fallTargets[i]) */
    int *q = &s->fallQuads[0].corners[6];
    do {
      int start=*(int *)((char *)obj + 0xf38);   /* (fallStarts[i], through the falls' pointer as the game has it: by index the loop changes) */
      int t = (now>=start ? now-start : now-start) * 60 / 1000;
      if (t >= 0x3f) {
        StopAnime(&(*obj)->handle);
        SlgRemovePolygon(q - 9);
        done++;
      } else {
        SlgMoveAnime((*obj)->handle, &(*obj)->x);
        q[-6] = (short)(v[-1] >> 16) + D_00547020[t];
        q[0] = (short)(v[-1] >> 16) - D_00547020[t];
        q[-5] = (short)(v[0] >> 16);
        q[1] = (short)(v[0] >> 16);
        q[-4] = (short)((*obj)->x >> 16) + D_00547020[t];
        q[-2] = (short)((*obj)->x >> 16) - D_00547020[t];
        q[-3] = (short)((*obj)->y >> 16);
        q[-1] = (short)((*obj)->y >> 16);
        SlgPutPolygon(&D_0053C950, q - 9, 4);
        (*obj)->x = v[-0x1e1] + D_00547000[actor->facing].x * t;
        (*obj)->y = v[-0x1e0] + D_00547000[actor->facing].y * t;
        int delta[2], rest[2];
        delta[0]=v[0x3f]-v[-0x1e1];
        delta[1]=v[0x40]-v[-0x1e0];
        SlgAnime *point=*obj;
        rest[0]=v[0x3f]-point->x;
        rest[1]=v[0x40]-point->y;
        if ((short)(rest[0] >> 16) *
                (short)(delta[0] >> 16) < 0 ||
            (short)(rest[1] >> 16) *
                (short)(delta[1] >> 16) < 0) {
          *(SlgPoint *)&point->x = *(SlgPoint *)&v[0x3f];   /* (fallTargets[i]) */
        }
      }
      i++;
      obj++;
      q += 13;
      v += 2;
    } while (i < s->fallCount);
  }
  return done == s->fallCount;
}

extern signed char g_slgDamageMembers[];        /* the targets' actors */
/* A hit (images2's animation 9) on every target, hidden. */
void HyojinHitsStart(SlgActor* actor,SlgPoint* target,HyojinSpecial2State* s){
SlgNewAnimes(s->hits,actor->anime,(int)g_slgDamageCount);
for(char i=0;i<g_slgDamageCount;i++){
char k=g_slgDamageMembers[i];
s->hits[i]->flags=0;
s->hits[i]->depth=g_slgState.actors[k].anime->depth-1;
SlgMapPointToScreen(&s->hits[i]->x,&g_slgState.actors[k].x);
SlgPlayAnimeFlip(s->images2,9,s->hits[i],4,actor->anime->flip);
}
}

/* (Does nothing: the hits run by themselves.) */
void HyojinHits(void) {
}

/* The hits shown (SetAnimeLoop), each stopped once over. 1 when every one is. */
int HyojinHitsOver(SlgActor* actor, SlgPoint* target, HyojinSpecial2State* s)
{
  int SetAnimeLoop(...);
  int IsAnimeFinished(...);
  char i;
  char n = 0;
  for (i = 0; i < g_slgDamageCount; i++) {
    SlgAnime **p = &s->hits[i];
    SetAnimeLoop((*p)->handle, 0);
    if (IsAnimeFinished((*p)->handle)) {
      StopAnime(&(*p)->handle);
      n++;
    }
  }
  return n == g_slgDamageCount;
}

int SlgSnapToCellHeightFx(...), SlgIsTargetAt(...), PauseAnime(...), HideAnime(...), SlgSetAnimeDepth(...), IsAnimeFinished(...);
char SlgTargetAt(...);
/* The second attack's normal: the body and two parts by facing; when the parts are over, the five places around
   the target (D_005470E8), each with three hits on a target standing there or two on the tile; each place starts
   when the one before is over. */
void HyojinNormal2(SlgActor* actor, SlgPoint* target)
{
    char k, n;
    int i, j, idx;
    int pt[2];
    switch (actor->anime->userState) {
    case 0:
        g_hyojinNormal2 = (HyojinNormal2State*)::operator new(0x70);
        memset(g_hyojinNormal2, 0, 0x70);
        g_hyojinNormal2->images = SlgLoadUnitImages(actor->unitType, 5);
        g_hyojinNormal2->images2 = SlgLoadUnitImages(actor->unitType, 6);
        if (g_hyojinNormal2->images == 0 || g_hyojinNormal2->images2 == 0) {
            SlgReleaseImages(&g_hyojinNormal2->images);
            SlgReleaseImages(&g_hyojinNormal2->images2);
            ::operator delete((void*)g_hyojinNormal2);
            SlgSkipAttack(actor);
            return;
        }
        actor->anime->userState++;
        break;
    case 1:
        SlgNewAnimes(&g_hyojinNormal2->sprites[0], actor->anime, 1);
        g_hyojinNormal2->sprites[0]->flags = 1;
        SlgPlayAnimeFlip(g_hyojinNormal2->images, D_005470AC[actor->facing], g_hyojinNormal2->sprites[0], 4, *(unsigned short*)&actor->anime->flip);
        SlgNewAnimes(&g_hyojinNormal2->sprites[1], actor->anime, 2);
        for (i = 0; i < 2; i++) {
            g_hyojinNormal2->sprites[i + 1]->flags = 1;
            g_hyojinNormal2->sprites[i + 1]->depth = D_005470C4[actor->facing + i * 4] + actor->anime->depth;
            SlgPlayAnimeFlip(g_hyojinNormal2->images2, D_005470B4[actor->facing + i * 4], g_hyojinNormal2->sprites[i + 1], 4, *(unsigned short*)&actor->anime->flip);
        }
        actor->anime->userState++;
        break;
    case 2:
        SlgMoveAnime(g_hyojinNormal2->sprites[0]->handle, target);
        n = 0;
        for (i = 0; i < 2; i++) {
            SlgMoveAnime(g_hyojinNormal2->sprites[i + 1]->handle, target);
            if (IsAnimeFinished(g_hyojinNormal2->sprites[i + 1]->handle))
                n++;
        }
        if (n != 2)
            return;
        for (k = 0; k < 5; k++) {
            SlgNewAnimes(&g_hyojinNormal2->sprites[k * 3 + 3], actor->anime, 3);
            SlgSnapToCellHeightFx(pt, g_slgState.actors[actor->unit.targetIndex].x + D_005470E8[k * 2 + 0], g_slgState.actors[actor->unit.targetIndex].y + D_005470E8[k * 2 + 1]);
            if (SlgIsTargetAt(pt) == 1) {
                idx = (char)SlgTargetAt(pt);
                for (j = 0; j < 3; j++) {
                    g_hyojinNormal2->sprites[k * 3 + 3 + j]->flags = 1;
                    g_hyojinNormal2->sprites[k * 3 + 3 + j]->depth = D_005470DC[j] + g_slgState.actors[idx].anime->depth;
                    SlgMapPointToScreen(&g_hyojinNormal2->sprites[k * 3 + 3 + j]->x, &g_slgState.actors[idx].x);
                    SlgPlayAnimeFlip(g_hyojinNormal2->images2, D_005470D4[j], g_hyojinNormal2->sprites[k * 3 + 3 + j], 4, *(unsigned short*)&actor->anime->flip);
                    SlgPlayAnimeOnce(&g_hyojinNormal2->sprites[k * 3 + 3 + j]->handle);
                    if (k > 0) {
                        PauseAnime(g_hyojinNormal2->sprites[k * 3 + 3 + j]->handle, 1);
                        HideAnime(g_hyojinNormal2->sprites[k * 3 + 3 + j]->handle);
                    }
                }
                g_hyojinNormal2->hitTarget[k] = 1;
            } else {
                for (j = 0; j < 2; j++) {
                    g_hyojinNormal2->sprites[k * 3 + 3 + j]->flags = 1;
                    SlgSetAnimeDepth(g_hyojinNormal2->sprites[k * 3 + 3 + j], pt);
                    g_hyojinNormal2->sprites[k * 3 + 3 + j]->depth += D_005470DC[j];
                    SlgMapPointToScreen(&g_hyojinNormal2->sprites[k * 3 + 3 + j]->x, pt);
                    SlgPlayAnimeFlip(g_hyojinNormal2->images2, D_005470D4[j], g_hyojinNormal2->sprites[k * 3 + 3 + j], 4, *(unsigned short*)&actor->anime->flip);
                    SlgPlayAnimeOnce(&g_hyojinNormal2->sprites[k * 3 + 3 + j]->handle);
                    if (k > 0) {
                        PauseAnime(g_hyojinNormal2->sprites[k * 3 + 3 + j]->handle, 1);
                        HideAnime(g_hyojinNormal2->sprites[k * 3 + 3 + j]->handle);
                    }
                }
                g_hyojinNormal2->hitTarget[k] = 0;
            }
        }
        g_hyojinNormal2->started = 1;
        actor->anime->userState++;
        break;
    case 3:
        SlgMoveAnime(g_hyojinNormal2->sprites[0]->handle, target);
        for (i = 0; i < 2; i++)
            SlgMoveAnime(g_hyojinNormal2->sprites[i + 1]->handle, target);
        n = 0;
        for (k = 0; k < g_hyojinNormal2->started; k++) {
            if (g_hyojinNormal2->hitTarget[k] == 1) {
                for (j = 0; j < 3; j++) {
                    SlgAnime* p = g_hyojinNormal2->sprites[k * 3 + 3 + j];
                    SlgMoveAnime(p->handle, &p->x);
                }
                if (g_hyojinNormal2->sprites[k * 3 + 5]->handle == 0)
                    n++;
            } else {
                for (j = 0; j < 2; j++) {
                    SlgAnime* p = g_hyojinNormal2->sprites[k * 3 + 3 + j];
                    SlgMoveAnime(p->handle, &p->x);
                }
                if (g_hyojinNormal2->sprites[k * 3 + 4]->handle == 0)
                    n++;
            }
        }
        if (g_hyojinNormal2->sprites[g_hyojinNormal2->started * 3]->handle == 0 && g_hyojinNormal2->started < 5) {
            unsigned int u;
            if (g_hyojinNormal2->hitTarget[g_hyojinNormal2->started] == 1) {
                for (u = 0; u < 3; u++)
                    PauseAnime(g_hyojinNormal2->sprites[g_hyojinNormal2->started * 3 + 3 + u]->handle, 0);
            } else {
                for (u = 0; u < 2; u++)
                    PauseAnime(g_hyojinNormal2->sprites[g_hyojinNormal2->started * 3 + 3 + u]->handle, 0);
            }
            g_hyojinNormal2->started++;
        }
        if (n != 5)
            return;
        SlgFreeAnimes(&g_hyojinNormal2->sprites[0], 1);
        SlgFreeAnimes(&g_hyojinNormal2->sprites[1], 2);
        for (k = 0; k < 5; k++)
            SlgFreeAnimes(&g_hyojinNormal2->sprites[k * 3 + 3], 3);
        SlgReleaseImages(&g_hyojinNormal2->images);
        SlgReleaseImages(&g_hyojinNormal2->images2);
        ::operator delete((void*)g_hyojinNormal2);
        SlgSetActorState(actor, 7);
        actor->anime->userState++;
        break;
    default:
        return;
    }
}
