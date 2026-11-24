/* 23 functions from 0x004741B0 to 0x00474EF0: one original object (its .data from 0x544E40, its .bss from 0xAF2358).
   An attack's three actions on the battle map (the actor's action 5, 6 and 7: the attacker steps towards its target,
   plays its unit type's attack, steps back), the lunge's movement (g_slgLunge) and the tables they choose by. */
#include "common.h"
#include <stdlib.h>
#include <string.h>
#include "slg.h"


struct SlgFxPoint { int x, y; };

/* The lunge of the attacking actor (0xAF2358): its offset from where it stands, 16.16, towards target. */
struct SlgLunge {
    int targetX, targetY;           /* +0x00 the full step (SlgLungeStart) */
    union {
        int attackKind;             /* +0x08 ("SaturnAttackKind: %d") */
        struct { short pad_08; unsigned char field_0A; char pad_0B; };   /* +0x0A (1: a type 5 unit's random 1 in 4: unclear) */
    };
    int field_0C;                   /* +0x0C 1 while the attack's anime is to be shown at its first frame (unclear) */
    SlgFxPoint offset;              /* +0x10 the offset now */
    SlgFxPoint field_18;            /* +0x18 the step, once done (unclear) */
    int startTime;                  /* +0x20 when the step started (GetGameTime's ms) */
    int pad_24;
    int velocityX, velocityY;       /* +0x28 a fifth of the step per frame */
};
LAYOUT_CHECK(SlgLunge, sizeof(SlgLunge) == 0x30 && OFFSET_IS(SlgLunge, startTime, 0x20) &&
             OFFSET_IS(SlgLunge, velocityX, 0x28));

/* A step's procs: (the actor, its position 16.16, the poses by direction: SlgPoses). */
typedef void (*SlgStepProc)();

void SlgAttackStepIn();
void SlgAttackStepBack();
void SlgSpecialStepIn();
void SlgSpecialStepBack();
void HyojinAttack();
void HyojinAttack2();
void KarinAttack();
void AmaterasAttack();
void SamuraiAttack();
void SamuraiAttack2();
void SamuraiAttack3();
void SamuraiAttack4();
void SamuraiAttack5();
void KamuiAttack();
void KoumaFAttack();
void KoumaMAttack();
void WakijiFAttack();
void WakijiFAttack2();
void WakijiMAttack();
void GkannaAttack2();
void GkannaAttack();
void GkoranAttack();
void GirisuAttack();
void GmariaAttack();
void GsumireAttack();
void GsakuraAttack();
void Attack7();
void KannaAttack();
void KoranAttack();
void IrisAttack();
void MariaAttack();
void SumireAttack();
void SakuraAttack();
void OogamiAttack();

/* Its data, in the order the game has it. */
/* Each unit type's lunge (x, y in pixels, the signs by direction). */
signed char g_slgLungeSteps[104] = {
    0, 0, 32, 16, 4, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    32, 16, 16, 8, 16, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 16, 8, 16, 8, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 4, 8, 4, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
/* Each unit type's attack (action 6; region F's). */
void (*g_slgUnitAttacks[52])() = {
    OogamiAttack, SakuraAttack, SumireAttack, MariaAttack, IrisAttack, KoranAttack,
    KannaAttack, Attack7, GsakuraAttack, GsumireAttack, GmariaAttack, GirisuAttack,
    GkoranAttack, GkannaAttack, GkannaAttack2, WakijiMAttack, WakijiFAttack2, WakijiFAttack,
    KoumaMAttack, KoumaFAttack, KamuiAttack, SamuraiAttack5, SamuraiAttack4, SamuraiAttack3,
    SamuraiAttack2, SamuraiAttack, AmaterasAttack, AmaterasAttack, KarinAttack, HyojinAttack2,
    HyojinAttack, KamuiAttack, KamuiAttack, 0, GkannaAttack2, GkannaAttack2,
    0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
    WakijiFAttack, KoumaMAttack, KoumaFAttack, 0};
/* The step towards the target (action 5) and back (7) by the attack's kind (the unit's attackKind). */
void (*g_slgStepInProcs[6])() = {SlgAttackStepIn, SlgSpecialStepIn, SlgAttackStepIn, SlgAttackStepIn, SlgAttackStepIn, SlgAttackStepIn};
void (*g_slgStepBackProcs[6])() = {SlgAttackStepBack, SlgSpecialStepBack, SlgAttackStepBack, SlgAttackStepBack, SlgAttackStepBack, SlgAttackStepBack};
/* The poses by direction (the anime's pose, then its field_1C: shorts, two to a direction): the attacker's, the
   target's and the counterattacker's (unclear which is which beyond the first). */
int D_00544FA8[4] = {3, 2, 0x100002, 0x100003};
int D_00544FB8[4] = {1, 0, 0x100000, 0x100001};
int D_00544FC8[4] = {3, 2, 0x100002, 0x100003};
void (*D_00544FD8[4])() = {SlgAttackStepIn, SlgSpecialStepIn, SlgAttackStepIn, SlgAttackStepIn};
void (*D_00544FE8[4])() = {SlgAttackStepBack, SlgSpecialStepBack, SlgAttackStepBack, SlgAttackStepBack};

SlgLunge g_slgLunge = {0};
int D_00AF2388[2] = {0};  /* (nothing refers to it by its address) */
int D_00AF2390 = 0;       /* set: the step back doesn't wait for SlgIsDamageGageRunning (unclear) */
int D_00AF2394 = 0;       /* set: the map isn't toned down for the attack (unclear) */
int D_00AF2398 = 0;       /* D_00AE8EF4 saved while the attack sets it */
int D_00AF239C = 0;       /* (nothing refers to it by its address) */

extern int D_00AE8EF4;
extern int D_00AEAD38;
extern SlgActor* g_slgAttacker;

unsigned int GetGameTime();
int IsButtonHeld(int button);
void SlgMoveAnime(int anime, int* pos);
void SlgHideAnime(int anime);
void SlgShowAnime(int anime);
void SlgFadeToBlack(int frames);
int SlgRand();
void SlgPlaySe(int se);
void SlgPlayAttackVoice();
void SlgSelectAttackVoice(SlgActor* actor, short index);
void SlgFadeBgmTo87();
void SlgFadeBgmToFull();
void func_0046BBA0();
void SlgToneDown(int frames);
void SlgToneUp(int frames);
short SlgFindDamageMembers();
void SlgStartDamageGage();
int SlgIsDamageGageRunning();
void SlgHideActor(SlgActor* actor);
void SlgSkipNormalAttack(SlgActor* actor);
void SlgSkipSpecialAttack(SlgActor* actor);
void SlgSetEventFlag(int);
void SlgSetActorState(SlgActor* actor, int action);
short SlgFindCharacterActor(int);
void SlgRestartActorAnime(SlgActor* actor, int mode);
int SlgSetAnimeBank(SlgAnime* anime, short pose);
void SlgSetAnimePos(SlgAnime* anime, int* pos);
int DebugTrace1(const char* format, ...);
void SlgStartLunge(short unitType, short direction);
void SlgMoveLunge(int frames);
void func_00474620(SlgActor* actor);
void func_004747B0();

/* Action 5, the step towards the target: turns the actor to its direction, starts the lunge and moves it there. */
void SlgAttackStepIn(SlgActor* actor, int* pos, short* poses)
{
    int lunge[2];
    int now = GetGameTime();
    int frames = now >= g_slgLunge.startTime ? now - g_slgLunge.startTime : now - g_slgLunge.startTime;
    frames = frames * 60 / 1000;
    if (!actor->step) {
        SlgSetAnimeBank(actor->anime, poses[(actor->facing & 3) * 2]);
        actor->anime->flip = poses[(actor->facing & 3) * 2 + 1];
        SlgRestartActorAnime(actor, 4);
        if (!D_00AF2394) SlgToneDown(32);
        SlgStartLunge(actor->unitType, (unsigned char)actor->facing);
        g_slgLunge.startTime = now;
        frames = 0;
        actor->anime->wait = 7;
        g_slgAttacker = actor;
        SlgFindDamageMembers();
        ++actor->step;
    }
    SlgMoveLunge(frames);
    lunge[0] = pos[0] + g_slgLunge.offset.x;
    lunge[1] = pos[1] + g_slgLunge.offset.y;
    SlgMoveAnime(actor->anime->handle, lunge);
    SlgSetAnimePos(actor->anime, lunge);
    if (actor->anime->wait <= frames) {
        SlgSetActorState(actor, 6);
        if (IsButtonHeld(2) && !D_00AEAD38 && (unsigned char)g_slgState.actors[SlgFindCharacterActor(0)].state != 14) SlgSkipNormalAttack(actor);
    }
}

/* Sets the lunge of a unit type facing a direction: its step, a fifth of it a frame. */
void SlgStartLunge(short unitType, short direction)
{
    switch (direction) {
    case 1: g_slgLunge.targetX = -g_slgLungeSteps[unitType * 2] << 16; g_slgLunge.targetY = -(g_slgLungeSteps + 1)[unitType * 2] << 16; break;
    case 2: g_slgLunge.targetX = g_slgLungeSteps[unitType * 2] << 16; g_slgLunge.targetY = -(g_slgLungeSteps + 1)[unitType * 2] << 16; break;
    case 0: g_slgLunge.targetX = -g_slgLungeSteps[unitType * 2] << 16; g_slgLunge.targetY = (g_slgLungeSteps + 1)[unitType * 2] << 16; break;
    case 3: g_slgLunge.targetX = g_slgLungeSteps[unitType * 2] << 16; g_slgLunge.targetY = (g_slgLungeSteps + 1)[unitType * 2] << 16; break;
    }
    int vx = g_slgLunge.targetX / 5, vy = g_slgLunge.targetY / 5;
    SlgFxPoint zero;
    zero.y = 0;
    zero.x = 0;
    g_slgLunge.velocityX = vx;
    g_slgLunge.offset = zero;
    g_slgLunge.velocityY = vy;
    g_slgLunge.field_18 = zero;
}

/* Moves the lunge on to its frame, stopping at its step. */
void SlgMoveLunge(int frames)
{
    SlgFxPoint limit, distance;
    limit.x = abs(g_slgLunge.targetX);
    limit.y = abs(g_slgLunge.targetY);
    g_slgLunge.offset.x += g_slgLunge.velocityX * frames;
    g_slgLunge.offset.y += g_slgLunge.velocityY * frames;
    distance.x = abs(g_slgLunge.offset.x);
    distance.y = abs(g_slgLunge.offset.y);
    if (distance.x > limit.x) { g_slgLunge.offset.x = g_slgLunge.targetX; g_slgLunge.field_18.x = g_slgLunge.targetX; g_slgLunge.velocityX = 0; }
    if (distance.y > limit.y) { g_slgLunge.velocityY = 0; g_slgLunge.offset.y = g_slgLunge.targetY; g_slgLunge.field_18.y = g_slgLunge.targetY; }
}

/* Action 7, the step back: waits for SlgIsDamageGageRunning (unless D_00AF2390), then 30 frames, then the actor is idle. */
void SlgAttackStepBack(SlgActor* actor, int* pos, short* poses)
{
    int now = GetGameTime();
    int elapsed = now >= g_slgLunge.startTime ? now - g_slgLunge.startTime : now - g_slgLunge.startTime;
    switch (actor->step) {
    case 0:
        if (!D_00AF2394) SlgToneUp(32);
        SlgSetAnimeBank(actor->anime, poses[(actor->facing & 3) * 2]);
        actor->anime->flip = poses[(actor->facing & 3) * 2 + 1];
        SlgRestartActorAnime(actor, 4);
        g_slgLunge.offset.y = 0;
        g_slgLunge.offset.x = 0;
        if (D_00AF2390) {
            SlgMoveAnime(actor->anime->handle, pos);
            SlgSetAnimePos(actor->anime, pos);
            actor->anime->wait = 30;
            g_slgLunge.startTime = now;
            actor->step = 2;
            return;
        }
        SlgStartDamageGage();
        ++actor->step;
        break;
    case 1:
        break;
    default:
        SlgMoveAnime(actor->anime->handle, pos);
        SlgSetAnimePos(actor->anime, pos);
        if (actor->anime->wait <= elapsed * 60 / 1000) { func_00474620(actor); SlgSetActorState(actor, 0); }
        return;
    }
    if (!SlgIsDamageGageRunning()) { actor->anime->wait = 30; g_slgLunge.startTime = now; ++actor->step; }
    SlgMoveAnime(actor->anime->handle, pos);
    SlgSetAnimePos(actor->anime, pos);
}

/* After the attack: the sound effect of the Flower Division's characters 0 to 6 (SE 951 + the character). */
void func_00474620(SlgActor* actor) { if ((unsigned char)actor->character <= 6) SlgSetEventFlag((unsigned char)actor->character + 951); }

/* Action 5 of a kind 1 attack (the special attack, unclear): the BGM lowered, the screen faded, the other actors
   hidden (func_004747B0), then the step. */
void SlgSpecialStepIn(SlgActor* actor, int* pos, short* poses)
{
    int now = GetGameTime();
    int frames = now >= g_slgLunge.startTime ? now - g_slgLunge.startTime : now - g_slgLunge.startTime;
    frames = frames * 60 / 1000;
    if (!actor->step) {
        g_slgFlags |= 128;
        SlgFadeBgmTo87();
        SlgSetAnimeBank(actor->anime, poses[(actor->facing & 3) * 2]);
        actor->anime->flip = poses[(actor->facing & 3) * 2 + 1];
        SlgRestartActorAnime(actor, 4);
        SlgFadeToBlack(18);
        SlgToneDown(1);
        frames = 0;
        actor->anime->wait = 18;
        g_slgLunge.startTime = now;
        g_slgAttacker = actor;
        SlgFindDamageMembers();
        g_slgLunge.offset.y = 0;
        g_slgLunge.offset.x = 0;
        g_slgLunge.field_0A = 0;
        if (actor->unitType == 5 && (SlgRand() & 48) == 48) g_slgLunge.field_0A = 1;
        ++actor->step;
    }
    SlgMoveAnime(actor->anime->handle, pos);
    SlgSetAnimePos(actor->anime, pos);
    if (actor->anime->wait <= frames) {
        D_00AF2398 = D_00AE8EF4;
        D_00AE8EF4 = 1;
        func_004747B0();
        g_slgFlags = (*(unsigned int*)&g_slgFlags & 0xfff9) | 0x60;
        SlgSetActorState(actor, 6);
        if (IsButtonHeld(2) && !D_00AEAD38 && !actor->side) SlgSkipSpecialAttack(actor);
    }
}

/* Hides every actor with flag 0x8000 that the attack doesn't hit (flag 1 clear): flag 0x80 cleared, SlgHideActor
   (unclear what 0x8000 is; func_0046BBA0 shows them again). */
void func_004747B0()
{
    struct Flags { unsigned bit0 : 1, x : 6, bit7 : 1, y : 7, bit15 : 1; };
    struct Actor { char pad[0x2c]; Flags flags; char rest[0xd4 - 0x30]; };   /* (bit fields: the game's tests) */
    Actor* o = (Actor*)g_slgState.actors;
    int i;
    for (i = 0; i < 64; i++, o++) {
        if (o->flags.bit15 && 0 == o->flags.bit0) { o->flags.bit7 = 0; SlgHideActor((SlgActor*)o); }
    }
}

/* Action 7 of a kind 1 attack: the BGM back, the screen back, then as SlgAttackStepBack. */
void SlgSpecialStepBack(SlgActor* actor, int* pos, short* poses)
{
    int now = GetGameTime();
    int elapsed = now >= g_slgLunge.startTime ? now - g_slgLunge.startTime : now - g_slgLunge.startTime;
    switch (actor->step) {
    case 0:
        func_0046BBA0();
        SlgFadeBgmToFull();
        SlgToneUp(0x20);
        SlgSetAnimeBank(actor->anime, poses[(actor->facing & 3) * 2]);
        actor->anime->flip = poses[(actor->facing & 3) * 2 + 1];
        SlgRestartActorAnime(actor, 4);
        g_slgFlags &= 0xff7f;
        if (D_00AF2390) {
            SlgMoveAnime(actor->anime->handle, pos);
            SlgSetAnimePos(actor->anime, pos);
            actor->anime->wait = 0x1e;
            g_slgLunge.startTime = now;
            actor->step = 2;
            return;
        }
        SlgStartDamageGage();
        ++actor->step;
    case 1:
        if (SlgIsDamageGageRunning() == 0) {
            actor->anime->wait = 0x1e;
            g_slgLunge.startTime = now;
            ++actor->step;
        }
        SlgMoveAnime(actor->anime->handle, pos);
        SlgSetAnimePos(actor->anime, pos);
        return;
    default:
        SlgMoveAnime(actor->anime->handle, pos);
        SlgSetAnimePos(actor->anime, pos);
        if (actor->anime->wait > elapsed * 60 / 1000) return;
        D_00AE8EF4 = D_00AF2398;
        func_00474620(actor);
        SlgSetActorState(actor, 0);
        return;
    }
}

/* The attacker's action 5 (the handlers' table, text_0048D6E0): its kind's step towards the target. */
void SlgAttackAction5(SlgActor* actor, int* pos)
{
    g_slgLunge.field_0C = 1;
    ((void (*)(SlgActor*, int*, short*))g_slgStepInProcs[actor->unit.attackKind])(actor, pos, (short*)D_00544FA8);
}

/* The same with the poses of D_00544FB8 (unclear whose). */
void func_00474990(SlgActor* actor, int* pos)
{
    g_slgLunge.field_0C = 0;
    ((void (*)(SlgActor*, int*, short*))g_slgStepInProcs[actor->unit.attackKind])(actor, pos, (short*)D_00544FB8);
}

/* The attacker's action 6: its unit type's attack, at the lunge's offset. */
void SlgAttackAction6(SlgActor* actor, int* pos)
{
    pos[0] += g_slgLunge.offset.x;
    pos[1] += g_slgLunge.offset.y;
    if (g_slgLunge.field_0C && ((unsigned)actor->step > 0 || actor->anime->userState > 0)) {
        SlgHideAnime(actor->anime->handle);
        g_slgLunge.field_0C = 0;
    }
    if (g_slgUnitAttacks[actor->unitType]) ((void (*)(SlgActor*, int*))g_slgUnitAttacks[actor->unitType])(actor, pos);
    if (actor->state != 6) {
        SlgShowAnime(actor->anime->handle);
        SlgMoveAnime(actor->anime->handle, pos);
    }
}

/* The attacker's action 7: its kind's step back. */
void SlgAttackAction7(SlgActor* actor, int* pos)
{
    ((void (*)(SlgActor*, int*, short*))g_slgStepBackProcs[actor->unit.attackKind])(actor, pos, (short*)D_00544FA8);
}

void func_00474A80(SlgActor* actor, int* pos)
{
    ((void (*)(SlgActor*, int*, short*))g_slgStepBackProcs[actor->unit.attackKind])(actor, pos, (short*)D_00544FB8);
}

/* A step without the lunge: the pose, 7 frames, then action 6. */
void SlgAttackStartInPlace(SlgActor* actor, int* pos, short* poses)
{
    int now = GetGameTime();
    int frames = now >= g_slgLunge.startTime ? now - g_slgLunge.startTime : now - g_slgLunge.startTime;
    frames = frames * 60 / 1000;
    if (!actor->step) {
        SlgSetAnimeBank(actor->anime, poses[(actor->facing & 3) * 2]);
        actor->anime->flip = poses[(actor->facing & 3) * 2 + 1];
        SlgRestartActorAnime(actor, 4);
        g_slgLunge.startTime = now;
        frames = 0;
        actor->anime->wait = 7;
        g_slgAttacker = actor;
        SlgFindDamageMembers();
        ++actor->step;
    }
    SlgMoveAnime(actor->anime->handle, pos);
    SlgSetAnimePos(actor->anime, pos);
    if (actor->anime->wait <= frames) SlgSetActorState(actor, 6);
}

/* The step back without the lunge (as SlgAttackStepBack, without its tone and sound). */
void SlgAttackEndInPlace(SlgActor* actor, int* pos, short* poses)
{
    int now = GetGameTime();
    int elapsed = now >= g_slgLunge.startTime ? now - g_slgLunge.startTime : now - g_slgLunge.startTime;
    switch (actor->step) {
    case 0:
        SlgSetAnimeBank(actor->anime, poses[(actor->facing & 3) * 2]);
        actor->anime->flip = poses[(actor->facing & 3) * 2 + 1];
        SlgRestartActorAnime(actor, 4);
        if (D_00AF2390) {
            SlgMoveAnime(actor->anime->handle, pos);
            SlgSetAnimePos(actor->anime, pos);
            actor->anime->wait = 0x1e;
            actor->step = 2;
            g_slgLunge.startTime = now;
            return;
        }
        SlgStartDamageGage();
        ++actor->step;
        break;
    case 1:
        break;
    default:
        SlgMoveAnime(actor->anime->handle, pos);
        SlgSetAnimePos(actor->anime, pos);
        {
            int frames = elapsed * 60 / 1000;
            if (actor->anime->wait <= frames) SlgSetActorState(actor, 0);
        }
        return;
    }
    if (SlgIsDamageGageRunning() == 0) {
        actor->anime->wait = 0x1e;
        g_slgLunge.startTime = now;
        ++actor->step;
    }
    SlgMoveAnime(actor->anime->handle, pos);
    SlgSetAnimePos(actor->anime, pos);
}

/* The steps of the second tables (D_00544FD8, D_00544FE8), with the poses of D_00544FC8 or the caller's. */
void func_00474CB0(SlgActor* actor, int* pos)
{
    g_slgLunge.field_0C = 1;
    ((void (*)(SlgActor*, int*, short*))D_00544FD8[actor->unit.attackKind])(actor, pos, (short*)D_00544FC8);
}

void func_00474CE0(SlgActor* actor, int* pos, short* poses)
{
    g_slgLunge.field_0C = 1;
    ((void (*)(SlgActor*, int*, short*))D_00544FD8[actor->unit.attackKind])(actor, pos, poses);
}

void func_00474D10(SlgActor* actor, int* pos)
{
    ((void (*)(SlgActor*, int*, short*))D_00544FE8[actor->unit.attackKind])(actor, pos, (short*)D_00544FC8);
}

void func_00474D30(SlgActor* actor, int* pos, short* poses)
{
    ((void (*)(SlgActor*, int*, short*))D_00544FE8[actor->unit.attackKind])(actor, pos, poses);
}

/* The "Saturn" attack's step (unclear: its kind is g_slgLunge's attackKind): 7 frames, then its attack voice, then
   action 6. */
void SatanAttackStart(SlgActor* actor)
{
    int now;
    int frames;
    now = GetGameTime();
    frames = now >= g_slgLunge.startTime ? now - g_slgLunge.startTime : now - g_slgLunge.startTime;
    frames = frames * 60 / 1000;
    if (actor->step == 0) {
        frames = 0;
        actor->anime->wait = 7;
        g_slgLunge.startTime = now;
        g_slgAttacker = actor;
        SlgFindDamageMembers();
        ++actor->step;
    }
    if (actor->anime->wait > frames) return;
    D_00AF2398 = D_00AE8EF4;
    D_00AE8EF4 = 1;
    SlgSelectAttackVoice(actor, g_slgLunge.attackKind - 1);
    SlgPlayAttackVoice();
    DebugTrace1("SaturnAttackKind: %d\n", g_slgLunge.attackKind & 0xffff);
    SlgSetActorState(actor, 6);
}

/* Its step back: as SlgAttackStepBack without the anime. */
void SatanAttackEnd(SlgActor* actor)
{
    int now;
    int elapsed;
    now = GetGameTime();
    elapsed = now >= g_slgLunge.startTime ? now - g_slgLunge.startTime : now - g_slgLunge.startTime;
    switch (actor->step) {
    case 0:
        if (D_00AF2390 != 0) {
            actor->anime->wait = 0x1e;
            g_slgLunge.startTime = now;
            actor->step = 2;
            return;
        }
        SlgStartDamageGage();
        ++actor->step;
    case 1:
        if (SlgIsDamageGageRunning() == 0) {
            actor->anime->wait = 0x1e;
            g_slgLunge.startTime = now;
            ++actor->step;
        }
        return;
    default:
        if (actor->anime->wait > elapsed * 60 / 1000) return;
        D_00AE8EF4 = D_00AF2398;
        SlgSetActorState(actor, 0);
        return;
    }
}

/* Plays the sound effect 400 + n (the scenes' calls); 1. */
int SlgPlaySe400(short n)
{
    SlgPlaySe(n + 400);
    return 1;
}

#pragma optimize("", off)   /* PORT: its callers use what it leaves in eax (tools/void_check.py) */
void SlgIsSeStopped(void)
{
    int SeIsStopped(...);
    SeIsStopped();
}
#pragma optimize("", on)
