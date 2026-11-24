/* 12 functions from 0x00483780 to 0x00484620: one original object (its .data from 0x545B50, its .bss from 0xAF8A80):
   the Flower Division's units' state handlers (the table of g_slgStateHandlers, by unit type and state), their idle
   animation, and Iris's teleport ("Iris::Move"). */
#include "common.h"
#include <windows.h>
#include <string.h>
#include "slg.h"


/* A unit's state handler: the actor and the position to draw it at. */
typedef void (*SlgStateProc)(SlgActor* actor, int* pos);
/* The handlers of the 14 unit types (the seven Koubu, then the same seven again: rows 4 and 11 are Iris's), by
   the actor's state (field_01). */
struct SlgStateRow { SlgStateProc state[24]; };

/* An actor's idle effect (12 bytes, by the actor's character): an animation that plays now and then over it. */
struct IdleEffect {
    short step;                     /* +0x00 0: playing, 1: waiting */
    short wait;                     /* +0x02 frames to wait */
    SlgAnime* anime;                /* +0x04 */
    int startTime;                  /* +0x08 */
};
LAYOUT_CHECK(IdleEffect, sizeof(IdleEffect) == 12 && OFFSET_IS(IdleEffect, startTime, 8));

/* Its data, in the order the game has it: the animations of the effects by the unit's facing (field_00): pairs of
   (bank, field_1C). */
short D_00545B50[8] = {3, 0, 2, 0, 2, 16, 3, 16};
short D_00545B60[8] = {19, 0, 21, 0, 21, 16, 19, 16};
short D_00545B70[8] = {20, 0, 22, 0, 22, 16, 20, 16};
short D_00545B80[8] = {19, 0, 21, 0, 21, 16, 19, 16};
short D_00545B90[8] = {20, 0, 22, 0, 22, 16, 20, 16};

SlgAnime* D_00AF8A80 = 0;       /* func_004841A0's two animations */
int D_00AF8A84 = 0;             /* when its wait started */
int D_00AF8A88 = 0;       /* (nothing refers to it by its address) */
SlgAnime* D_00AF8A8C = 0;
SlgStateRow g_slgStateHandlers[14] = {0};
IdleEffect* g_idleEffects[8] = {0};
SlgTask* g_irisMoveTask = 0;        /* the "Iris::Move" task */
int D_00AF8FF4[4] = {0};  /* (nothing refers to it by its address) */

struct Position4834E0 { int x, y; };

/* Free a character's idle effect. */
void FreeIdleEffect(int character) {
    if (g_idleEffects[character] != 0) {
        ::operator delete((void*)g_idleEffects[character]);
        g_idleEffects[character] = 0;
    }
}

/* A Flower Division unit's step: on flag 0x400 free its idle effect; then its state's handler. */
void SlgFlowerUnitStep(SlgActor* actor, int* pos) {
    int func_00478F90(...);
    if ((actor->flags & 0x400) != 0) {
        FreeIdleEffect((unsigned char)actor->character);
        actor->flags = actor->flags & 0xfffffbff;
    }
    if (g_slgStateHandlers[actor->unitType].state[(unsigned char)actor->state] != 0) {
        g_slgStateHandlers[actor->unitType].state[(unsigned char)actor->state](actor, pos);
    }
    if (actor->step != 0xff) {
        func_00478F90(pos);
    }
}

void func_00483CB0(unsigned char*, int);

/* Fill the state handlers' table. */
void SlgInitStateHandlers() {
    void func_004841A0(...); void SlgUnitWalk(...); void func_00483FF0(...); void IrisMoveIn(...);
    int SlgFlowerUnitIdle(...);
    int func_004850B0(...);
    int SlgUnitWalkEnd(...);
    int SlgAttackAction5(...);
    int SlgAttackAction6(...);
    int SlgAttackAction7(...);
    int func_00485460(...);
    int SlgUnitHit(...);
    int SlgUnitClimb(...);
    int func_004854B0(...);
    int func_00485560(...);
    int func_00485610(...);
    int ActPlayerDead(...);
    int GattaiAttack(...);
    int func_00485670(...);
    int OogamiKabau(...);
    int IrisMoveOut(...);
    memset(g_slgStateHandlers, 0, 0x540);
    for (int i = 0; i < 14; i++) {
        g_slgStateHandlers[i].state[0] = (SlgStateProc)SlgFlowerUnitIdle;
        g_slgStateHandlers[i].state[1] = (SlgStateProc)&SlgUnitWalk;
        g_slgStateHandlers[i].state[2] = (SlgStateProc)func_00483CB0;
        g_slgStateHandlers[i].state[3] = (SlgStateProc)func_004850B0;
        g_slgStateHandlers[i].state[4] = (SlgStateProc)SlgUnitWalkEnd;
        g_slgStateHandlers[i].state[5] = (SlgStateProc)SlgAttackAction5;
        g_slgStateHandlers[i].state[6] = (SlgStateProc)SlgAttackAction6;
        g_slgStateHandlers[i].state[7] = (SlgStateProc)SlgAttackAction7;
        g_slgStateHandlers[i].state[8] = (SlgStateProc)func_00485460;
        g_slgStateHandlers[i].state[9] = (SlgStateProc)SlgUnitHit;
        g_slgStateHandlers[i].state[10] = (SlgStateProc)SlgUnitClimb;
        g_slgStateHandlers[i].state[11] = (SlgStateProc)func_004854B0;
        g_slgStateHandlers[i].state[12] = (SlgStateProc)func_00485560;
        g_slgStateHandlers[i].state[13] = (SlgStateProc)func_00485610;
        g_slgStateHandlers[i].state[15] = (SlgStateProc)ActPlayerDead;
        g_slgStateHandlers[i].state[19] = (SlgStateProc)GattaiAttack;
        g_slgStateHandlers[i].state[20] = (SlgStateProc)func_00485670;
        g_slgStateHandlers[i].state[21] = (SlgStateProc)&func_004841A0;
    }
    g_slgStateHandlers[0].state[14] = g_slgStateHandlers[7].state[14] = (SlgStateProc)OogamiKabau;
    g_slgStateHandlers[4].state[1] = g_slgStateHandlers[11].state[1] = (SlgStateProc)&func_00483FF0;
    g_slgStateHandlers[4].state[3] = g_slgStateHandlers[11].state[3] = (SlgStateProc)IrisMoveOut;
    g_slgStateHandlers[4].state[4] = g_slgStateHandlers[11].state[4] = (SlgStateProc)&IrisMoveIn;
}

/* State 0, standing: (re)start the idle effect and the unit's animation, then replay it after a random wait. */
void SlgFlowerUnitIdle(SlgActor* actor, int* pos) {
    int GetGameTime(...), func_00485670(...), RunIdleEffect(...), SlgRestartActorAnime(...), SlgRand(...),
        SlgFreeAnime(...), SlgFree(...), SlgAlloc(...), StartIdleEffect(...), SlgSetAnimeBank(...),
        SlgMoveAnime(...), SlgSetAnimePos(...);
    int now = GetGameTime();
    if (actor->flags & 0x4000) {
        func_00485670(actor, pos);
        return;
    }
    switch (actor->anime->userState) {
    case 1: {
        int start = actor->anime->userStartTime;
        int elapsed = now >= start ? now - start : now - start;
        RunIdleEffect(actor, now);
        if (actor->anime->wait <= elapsed * 60 / 1000) {
            actor->anime->flags = 1;
            SlgRestartActorAnime(actor, 4);
            actor->anime->wait = (SlgRand() >> 4) & 255;
            actor->anime->userStartTime = now;
        }
        break;
    }
    case 0:
        if (g_idleEffects[(unsigned char)actor->character]) {
            if (g_idleEffects[(unsigned char)actor->character]->anime)
                SlgFreeAnime(g_idleEffects[(unsigned char)actor->character]->anime);
            SlgFree(g_idleEffects[(unsigned char)actor->character]);
            g_idleEffects[(unsigned char)actor->character] = 0;
        }
        g_idleEffects[(unsigned char)actor->character] = (IdleEffect*)SlgAlloc(12);
        g_idleEffects[(unsigned char)actor->character]->step = 0;
        StartIdleEffect(actor, now);
        switch ((unsigned char)actor->facing) {
        case 1: SlgSetAnimeBank(actor->anime, 2); break;
        case 2: SlgSetAnimeBank(actor->anime, 2); break;
        case 0: SlgSetAnimeBank(actor->anime, 3); break;
        case 3: SlgSetAnimeBank(actor->anime, 3); break;
        }
        actor->anime->flags = 2;
        SlgRestartActorAnime(actor, 4);
        actor->anime->userState = 1;
        actor->anime->wait = 0;
        actor->anime->userStartTime = now;
    }
    SlgMoveAnime(actor->anime->handle, pos);
    SlgSetAnimePos(actor->anime, pos);
}

/* Start the actor's idle effect's animation (by its facing), over the unit. */
void StartIdleEffect(SlgActor* actor) {
    int func_004814D0(unsigned char);
    int SlgNewAnime(short, short, int);
    int SlgPlayAnime(...), SlgPlayAnimeOnce(...);
    int kind = func_004814D0(actor->unitType);
    short bank = D_00545B50[(unsigned char)actor->facing * 2], flip = (D_00545B50 + 1)[(unsigned char)actor->facing * 2];
#define effect (&g_idleEffects[(unsigned char)actor->character])
    (*effect)->anime = (SlgAnime*)SlgNewAnime(bank, flip, kind);
    (*effect)->anime->flip = actor->anime->flip;
    (*effect)->anime->field_1E = actor->anime->field_1E;
    (*effect)->anime->depth = actor->anime->depth - 1;
    (*effect)->anime->field_2E = 0;
    (*effect)->anime->flags = 1;
    (*effect)->anime->field_20 = 0;
    *(Position4834E0*)&(*effect)->anime->x = *(Position4834E0*)&actor->x;
    SlgPlayAnime(actor->animes[4], (*effect)->anime->bank, (*effect)->anime, 4);
    SlgPlayAnimeOnce(&(*effect)->anime->handle);
#undef effect
}

/* Run the actor's idle effect: draw it until its animation ends, then wait a random time (not for state 8) and
   start it again. */
void RunIdleEffect(SlgActor* actor, int now) {
    int SlgMapPointToScreen(...), SlgRand(...), StartIdleEffect(...), SlgMoveAnime(...), SlgFreeAnime(...);
    int at[2];
    IdleEffect* effect = g_idleEffects[(unsigned char)actor->character];
    switch (effect->step) {
    case 0:
        SlgMapPointToScreen(at, &actor->x);
        if (!((unsigned char)actor->flags & 8)) SlgMoveAnime(effect->anime->handle, at);
        if (!effect->anime->handle) {
            SlgFreeAnime(effect->anime);
            effect->anime = 0;
            if ((unsigned char)actor->state == 8) effect->wait = 0;
            else {
                int r = (SlgRand() >> 3) & 0x380;
                *(volatile short*)&effect->step = 1;
                *(volatile short*)&effect->wait = r;
            }
            effect->startTime = now;
            if ((unsigned char)actor->state == 8) return;
        }
        break;
    case 1:
        int start = effect->startTime;
        int elapsed = now >= start ? now - start : now - start;
        if (effect->wait <= elapsed * 60 / 1000) {
            StartIdleEffect(actor, now);
            effect->step = 0;
            return;
        }
    }
}

/* State 2: play the unit's animation once (by its facing), then go to state 8 (StartCtrlStopEffect decides). */
void func_00483CB0(unsigned char* p, int pos) {
    int SlgSetActorState(...), SlgSetAnimeBank(...), SlgSetAnimeFlags(...), SlgRestartActorAnime(...), SlgMoveAnime(...),
        SlgSetAnimePos(...), StartCtrlStopEffect(...);
    SlgActor* actor = (SlgActor*)p;
    SlgAnime* anime = actor->anime;
    switch (anime->userState) {
    case 2: SlgSetActorState(actor, 8); break;
    case 0:
        switch ((unsigned char)actor->facing) {
        case 1: SlgSetAnimeBank(anime, 2); break;
        case 2: SlgSetAnimeBank(anime, 2); break;
        case 0: SlgSetAnimeBank(anime, 3); break;
        case 3: SlgSetAnimeBank(anime, 3); break;
        }
        SlgSetAnimeFlags(actor->anime, 1);
        SlgRestartActorAnime(actor, 4);
        SlgMoveAnime(actor->anime->handle, pos);
        SlgSetAnimePos(actor->anime, pos);
        if (StartCtrlStopEffect(actor) == 1) ++actor->anime->userState;
        else actor->anime->userState = 2;
        break;
    }
    SlgMoveAnime(actor->anime->handle, pos);
    SlgSetAnimePos(actor->anime, pos);
}

/* Start the "Iris::Move" task's two animations (banks from `banks` by the unit's facing; the unit type's
   animations 18 and 19), over Iris. (The two copies below differ in what they do with Iris's own animation.) */
#define IRIS_MOVE_TASK_ANIME(task, i) ((SlgAnime*)(task)->data[i])

/* Iris's state 3: start the teleport ("Iris::Move": she vanishes), then go to state 1 when both animations end. */
void IrisMoveOut(SlgActor* actor, int* pos) {
    extern int g_slgTaskOwner;
    int SlgStartTask(...), IrisMoveTask(...), SlgMoveAnime(...), SlgSetAnimePos(...), SlgHideAnime(...),
        SlgLoadUnitImages(...), SlgPlayAnime(...), IsAnimeFinished(...), SlgSetActorState(...);
    int SlgNewAnime(short, short, int);
    if (actor->anime->userState == 0) {
        SlgTask* task = (SlgTask*)SlgStartTask(g_slgTaskOwner, IrisMoveTask, "Iris::Move");
        g_irisMoveTask = task;
        task->data[0] = actor;
        task->data[1] = (void*)SlgNewAnime(D_00545B60[(unsigned char)actor->facing * 2], (D_00545B60 + 1)[(unsigned char)actor->facing * 2], 0);
        task->data[2] = (void*)SlgNewAnime(D_00545B60[(unsigned char)actor->facing * 2], (D_00545B60 + 1)[(unsigned char)actor->facing * 2], 0);
        IRIS_MOVE_TASK_ANIME(task, 2)->flags = 1;
        IRIS_MOVE_TASK_ANIME(task, 1)->flags = 1;
        IRIS_MOVE_TASK_ANIME(task, 2)->depth = actor->anime->depth - 1;
        IRIS_MOVE_TASK_ANIME(task, 1)->depth = IRIS_MOVE_TASK_ANIME(task, 2)->depth;
        IRIS_MOVE_TASK_ANIME(task, 1)->field_2E = 16;
        IRIS_MOVE_TASK_ANIME(task, 1)->field_20 = actor->anime->field_20;
        IRIS_MOVE_TASK_ANIME(task, 2)->field_1E = actor->anime->field_1E;
        IRIS_MOVE_TASK_ANIME(task, 1)->field_1E = IRIS_MOVE_TASK_ANIME(task, 2)->field_1E;
        IRIS_MOVE_TASK_ANIME(task, 2)->field_2E = 0;
        IRIS_MOVE_TASK_ANIME(task, 2)->field_20 = 0x300;
        SlgMoveAnime(actor->anime->handle, pos);
        SlgSetAnimePos(actor->anime, pos);
        SlgHideAnime(actor->anime->handle);
        SlgPlayAnime(SlgLoadUnitImages(actor->unitType, 18), IRIS_MOVE_TASK_ANIME(task, 1)->bank, task->data[1], 4);
        SlgPlayAnime(SlgLoadUnitImages(actor->unitType, 19), IRIS_MOVE_TASK_ANIME(task, 2)->bank, task->data[2], 4);
        ++actor->anime->userState;
    }
    if (IsAnimeFinished(IRIS_MOVE_TASK_ANIME(g_irisMoveTask, 1)->handle) &&
        IsAnimeFinished(IRIS_MOVE_TASK_ANIME(g_irisMoveTask, 2)->handle))
        SlgSetActorState(actor, 1);
}

/* The "Iris::Move" task: draw its two animations over Iris (data[0]) until both end, then free them and end. */
void IrisMoveTask(SlgTask* task) {
    int IsAnimeFinished(...), SlgFreeAnime(...), SlgReleaseImages(...), SlgEndTask(...), SlgActorScreenPos(...),
        SlgMoveAnime(...), SlgSetAnimePos(...);
    char pos[8];
    if (IsAnimeFinished(IRIS_MOVE_TASK_ANIME(task, 1)->handle) && IsAnimeFinished(IRIS_MOVE_TASK_ANIME(task, 2)->handle)) {
        SlgAnime* anime = IRIS_MOVE_TASK_ANIME(task, 2);
        int copy = anime->resource;
        SlgFreeAnime(anime);
        SlgReleaseImages(&copy);
        anime = IRIS_MOVE_TASK_ANIME(task, 1);
        copy = anime->resource;
        SlgFreeAnime(anime);
        SlgReleaseImages(&copy);
        task->data[0] = 0;
        task->data[1] = 0;
        task->data[2] = 0;
        SlgEndTask(task);
        return;
    }
    SlgActorScreenPos(pos, task->data[0]);
    SlgMoveAnime(IRIS_MOVE_TASK_ANIME(task, 2)->handle, pos);
    SlgMoveAnime(IRIS_MOVE_TASK_ANIME(task, 1)->handle, pos);
    SlgSetAnimePos(task->data[2], pos);
    SlgSetAnimePos(task->data[1], pos);
}

/* Iris's state 1 (no handler). */
void func_00483FF0(void) {
}

/* Iris's state 4: the teleport's second half ("Iris::Move": she appears), then state 2. */
void IrisMoveIn(SlgActor* actor, int* pos) {
    extern int g_slgTaskOwner;
    int SlgStartTask(...), IrisMoveTask(...), SlgMoveAnime(...), SlgSetAnimePos(...), SlgShowAnime(...),
        SlgLoadUnitImages(...), SlgPlayAnime(...), IsAnimeFinished(...), SlgSetActorState(...);
    int SlgNewAnime(short, short, int);
    if (actor->anime->userState == 0) {
        SlgTask* task = (SlgTask*)SlgStartTask(g_slgTaskOwner, IrisMoveTask, "Iris::Move");
        g_irisMoveTask = task;
        task->data[0] = actor;
        task->data[1] = (void*)SlgNewAnime(D_00545B70[(unsigned char)actor->facing * 2], (D_00545B70 + 1)[(unsigned char)actor->facing * 2], 0);
        task->data[2] = (void*)SlgNewAnime(D_00545B70[(unsigned char)actor->facing * 2], (D_00545B70 + 1)[(unsigned char)actor->facing * 2], 0);
        IRIS_MOVE_TASK_ANIME(task, 2)->flags = 1;
        IRIS_MOVE_TASK_ANIME(task, 1)->flags = 1;
        IRIS_MOVE_TASK_ANIME(task, 2)->depth = actor->anime->depth - 1;
        IRIS_MOVE_TASK_ANIME(task, 1)->depth = IRIS_MOVE_TASK_ANIME(task, 2)->depth;
        IRIS_MOVE_TASK_ANIME(task, 1)->field_2E = 16;
        IRIS_MOVE_TASK_ANIME(task, 1)->field_20 = actor->anime->field_20;
        IRIS_MOVE_TASK_ANIME(task, 2)->field_1E = actor->anime->field_1E;
        IRIS_MOVE_TASK_ANIME(task, 1)->field_1E = IRIS_MOVE_TASK_ANIME(task, 2)->field_1E;
        IRIS_MOVE_TASK_ANIME(task, 2)->field_2E = 0;
        IRIS_MOVE_TASK_ANIME(task, 2)->field_20 = 0x300;
        SlgPlayAnime(SlgLoadUnitImages(actor->unitType, 18), IRIS_MOVE_TASK_ANIME(task, 1)->bank, task->data[1], 4);
        SlgPlayAnime(SlgLoadUnitImages(actor->unitType, 19), IRIS_MOVE_TASK_ANIME(task, 2)->bank, task->data[2], 4);
        ++actor->anime->userState;
    }
    if (IsAnimeFinished(IRIS_MOVE_TASK_ANIME(g_irisMoveTask, 1)->handle) &&
        IsAnimeFinished(IRIS_MOVE_TASK_ANIME(g_irisMoveTask, 2)->handle)) {
        SlgShowAnime(actor->anime->handle);
        SlgMoveAnime(actor->anime->handle, pos);
        SlgSetAnimePos(actor->anime, pos);
        SlgSetActorState(actor, 2);
    }
}

/* State 21: a two-part effect over the unit (its type's animations 18 and 19, banks by its facing), a wait of 60
   frames, a second two-part effect, then state 2. */
void func_004841A0(SlgActor* actor, int* pos) {
    int GetGameTime(...), SlgMoveAnime(...), SlgSetAnimePos(...), SlgHideAnime(...), SlgShowAnime(...),
        SlgLoadUnitImages(...), SlgPlayAnime(...), IsAnimeFinished(...), SlgFreeAnime(...), SlgReleaseImages(...),
        SlgSetActorState(...);
    int SlgNewAnime(short, short, int);
    int now = GetGameTime();
    int t = now >= D_00AF8A84 ? now - D_00AF8A84 : now - D_00AF8A84;
    t = t * 60 / 1000;
    switch (actor->anime->userState) {
    case 0:
        if (D_00AF8A8C == 0 && D_00AF8A80 == 0) {
            D_00AF8A8C = (SlgAnime*)SlgNewAnime(D_00545B80[(unsigned char)actor->facing * 2], (D_00545B80 + 1)[(unsigned char)actor->facing * 2], 0);
            D_00AF8A80 = (SlgAnime*)SlgNewAnime(D_00545B80[(unsigned char)actor->facing * 2], (D_00545B80 + 1)[(unsigned char)actor->facing * 2], 0);
            D_00AF8A80->flags = 1;
            D_00AF8A8C->flags = 1;
            D_00AF8A80->depth = actor->anime->depth - 1;
            D_00AF8A8C->depth = D_00AF8A80->depth;
            D_00AF8A8C->field_2E = 16;
            D_00AF8A8C->field_20 = actor->anime->field_20;
            SlgMoveAnime(actor->anime->handle, pos);
            SlgSetAnimePos(actor->anime, pos);
            SlgHideAnime(actor->anime->handle);
            SlgPlayAnime(SlgLoadUnitImages(actor->unitType, 18), D_00AF8A8C->bank, D_00AF8A8C, 4);
            SlgPlayAnime(SlgLoadUnitImages(actor->unitType, 19), D_00AF8A80->bank, D_00AF8A80, 4);
        }
        ++actor->anime->userState;
    case 1:
        if (IsAnimeFinished(D_00AF8A8C->handle)) {
            SlgFreeAnime(D_00AF8A80);
            SlgFreeAnime(D_00AF8A8C);
            D_00AF8A80 = 0;
            D_00AF8A8C = 0;
            D_00AF8A84 = now;
            actor->anime->wait = 0x3c;
            ++actor->anime->userState;
            return;
        }
        SlgMoveAnime(D_00AF8A80->handle, pos);
        SlgMoveAnime(D_00AF8A8C->handle, pos);
        SlgSetAnimePos(D_00AF8A80, pos);
        SlgSetAnimePos(D_00AF8A8C, pos);
        return;
    case 2:
        if (actor->anime->wait <= t) {
            actor->anime->wait = 0;
            ++actor->anime->userState;
        }
        return;
    case 3:
        if (D_00AF8A8C == 0 && D_00AF8A80 == 0) {
            D_00AF8A8C = (SlgAnime*)SlgNewAnime(D_00545B90[(unsigned char)actor->facing * 2], (D_00545B90 + 1)[(unsigned char)actor->facing * 2], 0);
            D_00AF8A80 = (SlgAnime*)SlgNewAnime(D_00545B90[(unsigned char)actor->facing * 2], (D_00545B90 + 1)[(unsigned char)actor->facing * 2], 0);
            D_00AF8A80->flags = 1;
            D_00AF8A8C->flags = 1;
            D_00AF8A80->depth = actor->anime->depth - 1;
            D_00AF8A8C->depth = D_00AF8A80->depth;
            D_00AF8A8C->field_2E = 16;
            D_00AF8A8C->field_20 = actor->anime->field_20;
            SlgPlayAnime(SlgLoadUnitImages(actor->unitType, 18), D_00AF8A8C->bank, D_00AF8A8C, 4);
            SlgPlayAnime(SlgLoadUnitImages(actor->unitType, 19), D_00AF8A80->bank, D_00AF8A80, 4);
            SlgMoveAnime(D_00AF8A80->handle, pos);
            SlgMoveAnime(D_00AF8A8C->handle, pos);
            SlgSetAnimePos(D_00AF8A80, pos);
            SlgSetAnimePos(D_00AF8A8C, pos);
        }
        ++actor->anime->userState;
        return;
    case 4:
        if (IsAnimeFinished(D_00AF8A8C->handle)) {
            int copy = D_00AF8A80->resource;
            SlgFreeAnime(D_00AF8A80);
            D_00AF8A80 = 0;
            SlgReleaseImages(&copy);
            copy = D_00AF8A8C->resource;
            SlgFreeAnime(D_00AF8A8C);
            D_00AF8A8C = 0;
            SlgReleaseImages(&copy);
            SlgShowAnime(actor->anime->handle);
            SlgMoveAnime(actor->anime->handle, pos);
            SlgSetAnimePos(actor->anime, pos);
            SlgSetActorState(actor, 2);
            return;
        }
        SlgMoveAnime(D_00AF8A80->handle, pos);
        SlgMoveAnime(D_00AF8A8C->handle, pos);
        SlgSetAnimePos(D_00AF8A80, pos);
        SlgSetAnimePos(D_00AF8A8C, pos);
        return;
    }
}

#pragma optimize("", on)
