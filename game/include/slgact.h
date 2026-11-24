/* The strategy battles' attacks (region F's files, 0x4862C0-0x4C3340): the battle action (src/auto/text_0048D6E0.cpp,
 * the game's "CSakuraSlgAct::Action" task) and each character's attacks, one file each (Satan and Saturn, the
 * Kouma and Wakiji, Hyojin, Karin, Amateras, the Samurai, Kamui, the Flower Division's (Gkanna, Gsakura ...: the
 * Koubu's attacks), Oogami's, the pair attacks ("Gattai")).
 *
 * An attack is a function called every frame with the attacking actor and the target point until it calls
 * SlgSetActorState(actor, 7): it keeps where it is in actor->step, makes its animation (SlgAttackAnime, SlgNewAttackFx)
 * and starts SLG tasks (slg.h's SlgTask) for its effects, one per target (g_slgState.actors[g_slgDamageMembers[i]], i below
 * g_slgDamageCount). The SLG core's types are in slg.h (region E's). */
#ifndef SLGACT_H
#define SLGACT_H
#include "slg.h"

/* An attack: called every frame with the actor attacking and its target. */
typedef void (*SlgAttackFn)(SlgActor* actor, SlgPoint* target);

/* The battle action (text_0048D6E0). */
extern SlgAttackFn g_attacks[52];           /* by the attack (SlgActor::unitType) */
extern SlgAttackFn g_gattaiAttacks[49];     /* the pair attacks' (ATTACK_GATTAI), by the attack */
void StartBattleAction(unsigned param);

/* The data of the pairs' tasks (SlgTask::data, 0xB8 bytes, operator new'd and cleared): a scene's state, or a
 * picture's or an animation's place and motion, with its own sprite. Members' uses differ by task. */
struct GattaiPart {
    char field_00[2];           /* +0x00 */
    unsigned char anime;        /* +0x02 the animation (of the pair's image set) */
    char field_03;              /* +0x03 */
    unsigned char state;        /* +0x04 a scene's: the scene; a part's: 1 when its motion is over */
    unsigned char lastState;    /* +0x05 */
    unsigned char phase;        /* +0x06 within the scene (0 when it changes) */
    unsigned char field_07;     /* +0x07 */
    int scaleX, scaleY;         /* +0x08 */
    int startScaleX, startScaleY; /* +0x10 */
    int angle, startAngle;      /* +0x18 a swaying part's (0-511) */
    short field_20;             /* +0x20 */
    short z;                    /* +0x22 */
    int x, y;                   /* +0x24 16.16 from the screen's middle (the letterbox: its bands' offset) */
    int radius;                 /* +0x2C a petal's distance from the middle (Sakura's pair) */
    int startX, startY;         /* +0x30 */
    int field_38;               /* +0x38 */
    int vx, vy;                 /* +0x3C a frame (a swaying part's vx: its middle) */
    int speed;                  /* +0x44 */
    int startVx, startVy;       /* +0x48 */
    int startSpeed;             /* +0x50 */
    int baseX;                  /* +0x54 */
    int gravity;                /* +0x58 added to vy each frame (Sumire's pair's jumps) */
    int accel;                  /* +0x5C */
    short animated;             /* +0x60 a line drawn as an animation (sprite), not a picture (shown) */
    short field_62;             /* +0x62 */
    int field_64;               /* +0x64 */
    int picture;                /* +0x68 a sprite made for it (FreeSpriteVar) */
    int shown;                  /* +0x6C a picture's drawn sprite (SlgPutSprite's) */
    SlgAnime sprite;           /* +0x70 an animation's */
};
LAYOUT_CHECK(GattaiPart, sizeof(GattaiPart) == 0xB8 && OFFSET_IS(GattaiPart, x, 0x24) &&
             OFFSET_IS(GattaiPart, shown, 0x6C) && OFFSET_IS(GattaiPart, sprite, 0x70));

/* A polygon drawn on the map (SlgPutPolygon draws it, SlgRemovePolygon takes it away): four corners round a position,
   in a colour (Kamui's beams, Amateras's lines). */
struct SlgPolygon {
    SlgPoint pos;               /* +0x00 16.16 */
    unsigned short color;       /* +0x08 RGB 5-5-5 */
    short z;                    /* +0x0A */
    SlgPoint corners[4];        /* +0x0C pixels from pos */
    int plane;                  /* +0x2C (SlgPutPolygon's) */
    int shown;                  /* +0x30 the drawn sprite */
};
LAYOUT_CHECK(SlgPolygon, sizeof(SlgPolygon) == 0x34 && OFFSET_IS(SlgPolygon, shown, 0x30));

/* The pair attacks' common part (text_004B6140), for the pairs' files. */
extern SlgActor* g_gattaiActor;
extern unsigned char g_gattaiDone;          /* a partner's task sets it when its part is over */
extern unsigned char g_gattaiWindowClose;   /* set: the letterbox closes */
extern unsigned char g_gattaiEndParts;      /* set by a partner: its tasks end */
void GattaiWindow(SlgTask* task);           /* the letterbox's task */

/* Helpers there that other attacks use. */
int SlgAnimeFrame(SlgAnime* s);           /* its animation's frame */
void SlgSnapToCellHeightFx(int* out, int x, int y); /* unclear: SlgSnapToCellHeight of the position */
char SlgTargetAt(int* pos);                 /* the target on the tile (its actor's index) */
int SlgIsTargetAt(int* pos);

#endif
